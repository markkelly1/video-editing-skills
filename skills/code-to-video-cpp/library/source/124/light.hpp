#pragma once
#include "burnish.hpp"

// The lamps work on linear light. Artist colours are stored approximately perceptually.
V Stage::background(float x,float y){
  float u=x/rw,v=y/rh;
  return mix(zenith,horizon,s(.04f,.76f,v))*(.94f+.09f*noise2(u*5,v*4));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return atmosphere(col,p,z,m);
 if(m>=SPECIAL)return custom(m,p,dot(n,eye)<0?-n:n,eye,col,uv,x,y,z);
 if(dot(n,eye)<0)n=-n;
 float aoF=ao(x,y,n,z);
 float sh=shade(p,n),spec=.10f,gloss=.3f,scatter=.0f;
 float ndl=dot(n,lamp),nv=sat(dot(n,eye)),back=pow4(1-nv);
 V emission{},hot{1,.94f,.83f};
 if(m==HIDE){
   float spot=noise(uv*122),pale=noise(uv*7);
   col=col*(1+.034f*spot+.042f*pale-.071f*s(.52f,.75f,spot));
   n=norm(n+V{.032f*spot,.028f*pale,.021f*spot});ndl=dot(n,lamp);
   spec=.071f;scatter=.28f;
 }
 if(m==METAL||m==STEEL||m==GOLD||m==METALDARK){
   V light=lathe::metal(m,p,n,eye,col,uv,aoF,sh,lamp);
   return atmosphere(light,p,z,m);
 }
 if(m==WOOD){
   col=lathe::walnut(uv,col);
   spec=.21f;gloss=.43f;
 }
 if(m==THREAD){
   float warp=sinf(uv.x*297.f+uv.z*146.f),weft=cosf(uv.y*272.f+uv.z*26.f);
   col=col*(1+.088f*warp+.057f*weft+.082f*noise(uv*88));
   spec=.055f;gloss=.61f;
   emission=V{1,.62f,.54f}*(.34f*255.f*back);
 }
 if(m==GLAZE){spec=.34f;gloss=.94f;}
 if(m==LEAF){spec=.085f;gloss=.36f;scatter=.48f;}
 if(m==SEED){spec=.12f;scatter=.81f;emission=col*.135f;}
 if(m==WATER){
   V vv=reflect(-eye,n);
   col=mix(col,horizon,pow4(1-nv)*.65f);
   emission=V{1,.76f,.38f}*(250.f*pow16(pow8(sat(dot(vv,lamp)))));
   spec=.4f;gloss=.95f;
 }
 if(m==CLOTH){
  float rib=cosf(uv.z*209.f),weft=sinf(uv.x*389+uv.y*410);
  col=col*(1+.068f*rib+.065f*weft+.045f*noise(uv*120));
  spec=.02f;scatter=.13f;
 }
 float wrap=.14f+.27f*scatter;
 float diffuse=sh*sat((ndl+wrap)/(1+wrap))+scatter*sh*sat(-ndl)*.63f;
 float bounce=sat(n.y*.5f+.5f);
 V soft=mix(ground,sky,bounce)*(ambient/142.f)+gray(fill*sat(.2f+.72f*nv));
 V H=norm(lamp+eye);
 float sp=pow16(sat(dot(H,n)));
 float shine=mix(sp*.5f+.5f*sp*sp,pow8(sp),gloss);
 float rim=sq(sat(dot(n,norm(V{.85f,.52f,-.46f}))))*(.4f+.6f*back);
 V light=soft*sq(aoF)+key*(diffuse*(.36f+.64f*aoF))+edge*(rim*aoF);
 V specular=hot*(255*spec*sqrtf(max(0.f,shine*sh))*aoF)+edge*(55.f*back*aoF);
 V res=col*sqrt3(light)+specular+emission;
 return atmosphere(res,p,z,m);
}
void Stage::resolve(){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int base=(y*rw+x)*2;
   Sample arr[4]={samples[base],samples[base+1],samples[base+rw],samples[base+rw+1]};
   V sum{};float closest=1000;
   for(int k=0;k<4;k++){
    const Sample& a=arr[k];if(a.i==-2)continue;
    int f=a.i;
    float u=a.u,v=a.v;int n=1;
    for(int j=k+1;j<4;j++)if(arr[j].i==f){n++;u+=arr[j].u;v+=arr[j].v;arr[j].i=-2;}
    int px=2*x+(k&1),py=2*y+(k>>1);
    if(f<0){sum+=background(px,py)*float(n);continue;}
    u/=n;v/=n;
    auto face=faces[f];const Vertex&A=verts[face.a],&B=verts[face.b],&C=verts[face.c];
    auto interp=[&](V aa,V bb,V cc){return aa*(1-u-v)+bb*u+cc*v;};
    V p=interp(A.p,B.p,C.p),N=norm(interp(A.n,B.n,C.n)),uv=interp(A.uv,B.uv,C.uv),col=interp(A.col,B.col,C.col);
    float z=1/a.w;closest=min(closest,z);
    sum+=material(face.m,p,N,norm(cam.eye-p),col,uv,px,py,z)*n;
   }
   float defocus=max(0.f,abs(closest-focus)-keep);
   float blur=min(w*(29.f/1024.f),defocus/closest*aperture);
   depths[y*w+x]={closest,blur,sum*.25f};
 }
 mist();
 // Gather far field light with a pupil disc. Keep foreground silhouettes clean.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   auto a=depths[i];float rad=a.coc;
   V c=a.light;
   if(rad>.56f){
     float wt=1;
     V b=c*c;
     for(int j=0;j<(rad<4?16:32);j++){
       V t=taps[j&15];if(j>=16)t={-.843f*t.y+.537f*t.x,.843f*t.x+.537f*t.y,0};
       int dx=roundf(t.x*rad),dy=roundf(t.y*rad);
       const auto& src=depths[clamp(y+dy,0,h-1)*w+clamp(x+dx,0,w-1)];
       if(src.z<a.z-1&&src.coc<rad*.65f)continue;
       float mass=1+max(0.f,src.light.y-210.f)*.005f;
       b+=src.light*src.light*mass;wt+=mass;
     }
     c=mix(c,sqrt3(b/wt),s(.56f,1.63f,rad));
   }
   image[i]=c;
 }
 // Two separable light-diffusion passes for the background only.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float r=depths[i].coc;
   V c=image[i];
   if(r>2){
     float wt=1;
     for(int j=-5;j<=5;j++)if(j!=0){
       int k=y*w+clamp(x+int(roundf(j*r*.092f)),0,w-1);
       if(depths[k].coc>r*.5f){float q=1-.027f*j*j;c+=image[k]*q;wt+=q;}
     }
     c=c/wt;
   }
   work[i]=c;
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float r=depths[i].coc;
   V c=work[i];
   if(r>2){
     float wt=1;
     for(int j=-5;j<=5;j++)if(j!=0){
       int k=clamp(y+int(roundf(j*r*.092f)),0,h-1)*w+x;
       if(depths[k].coc>r*.5f){float q=1-.027f*j*j;c+=work[k]*q;wt+=q;}
     }
     c=c/wt;
   }
   image[i]=c;
 }
}
void Stage::print(){
 finish();
 vector<unsigned char> row(3*w);
 for(int y=0;y<h;y++){
   for(int x=0;x<w;x++){
     int i=y*w+x;V c=image[i];
     if(bloom>0){
       V a{};
       for(auto d:taps){
         V e=image[clamp(y+int(d.y*h*.025f),0,h-1)*w+clamp(x+int(d.x*h*.025f),0,w-1)];
         a+=e*s(158,265,e.y);
       }
       c+=a*(bloom/16.f);
     }
     float vign=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
     c=c*(exposure*(1-vignette*vign));
     float noise=bipolar(i+uint32_t(frame)*HZ)*grain;
     auto convert=[&](float v){
       if(v>220)v=220+35*(1-expf(-(v-220)/35));
       return (unsigned char)clamp(v+noise+.5f,0.f,255.f);
     };
     row[x*3]=convert(c.x);row[x*3+1]=convert(c.y);row[x*3+2]=convert(c.z);
   }
   fwrite(row.data(),1,3*w,stdout);
 }
}
