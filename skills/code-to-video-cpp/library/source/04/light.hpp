#pragma once
#include "burnish.hpp"
#include "crumb.hpp"
// The lamps work on linear light. Artist colours are stored approximately perceptually.
V Stage::background(float x,float y){
  float u=x/rw,v=y/rh;
  return mix(zenith,horizon,s(.04f,.76f,v))*(.94f+.09f*noise2(u*5,v*4));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return col;
 if(dot(n,eye)<0)n=-n;
 float aoF=ao(x,y,n,z);
 float sh=shade(p,n),spec=.10f,gloss=.3f,scatter=.0f;
 float ndl=dot(n,lamp),nv=sat(dot(n,eye)),back=pow4(1-nv);
 V emission{},hot{1,.94f,.83f};
 if(m==HAIR&&!control){
   // Fine filaments run with the swept lock, even as it bends at the blade.
   float strand=noise2(uv.x*92+uv.z,uv.y*4.8f+uv.z);
   float light=noise2(uv.x*35+uv.z,uv.y*2.2f+uv.z);
   col=col*(.94f+.13f*strand+.12f*light+.063f*sinf(uv.y*14+uv.z));
   n=norm(n+V{strand*.29f,.034f*light,.036f*strand});ndl=dot(n,lamp);
   spec=.078f;gloss=.48f;scatter=.11f;
   float silky=pow16(sat(1-sq(n.y+.16f*strand-.24f)));
   emission=V{.99f,.88f,.68f}*(aoF*silky*(.51f+.49f*sh)*17+11*back);
 }
 if(m==HIDE){
   float spot=noise(uv*122),pale=noise(uv*7);
   col=col*(1+.034f*spot+.042f*pale-.071f*s(.52f,.75f,spot));
   n=norm(n+V{.032f*spot,.028f*pale,.021f*spot});ndl=dot(n,lamp);
   spec=.071f;scatter=.28f;
 }
 if(m==RUBBER){
   float bump=noise(uv*51),fine=noise(uv*121);
   col=col*(1+.12f*bump+.083f*fine);
   n=norm(n+V{.066f*fine,.105f*bump,.021f*fine});ndl=dot(n,lamp);
   spec=.171f;gloss=.37f;
 }
 if(m==IRIS){
   V d=reflect(-eye,n);float u=len(V{uv.x,uv.y,0});
   float rad=atan2f(uv.x,uv.y);
   float fibres=.099f*sin(rad*73)+.079f*sin(rad*39)+.14f*noise(uv*31);
   V c=mix(rgb(0xa4652f),rgb(0x532913),s(.36f,.78f,u))*(1+fibres);
   c=mix(rgb(0x0c0910),c,s(col.x-.019f,col.x+.009f,u));
   c=mix(c,rgb(0x1c1210),s(col.y-.081f,col.y-.031f,u));
   col=mix(c,rgb(0xffe5c2),s(col.y-.016f,col.y+.026f,u));
   float key=s(.056f,.036f,len2(d-norm(V{-.51f,.74f,1})));
   float other=s(.014f,.009f,len2(d-norm(V{.72f,.62f,1})));
   emission=V{.93f,.99f,1.f}*(243*key+124*other+28*sat(d.y)+16*back);
   spec=.15f;gloss=.96f;
 }
 if(m==TILE){
   spec=.29f;gloss=.67f;
   V d=reflect(-eye,n);
   float a=pow4(sat(1-1.36f*abs(d.y-.25f)));
   emission=V{.61f,.88f,.93f}*(a*46);
 }
 if(m==CAPE){
   float u=uv.x,v=uv.y;
   float stripe=s(.081f,.112f,abs(frac(u*33+.017f*sinf(v*14))-.5f));
   float trim=s(.012f,.026f,abs(frac(u*33+.197f+.017f*sinf(v*14))-.5f));
   col=mix(rgb(0x277483),rgb(0xfaf1d1),stripe*trim)*(1+.055f*noise(uv*75));
   spec=.061f;gloss=.37f;
 }
 if(m==DOUGH){
    V c=bake::crust(uv,col,p,n,eye,lamp,sh,aoF);
    return mix(c,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
 }
 if(m==CRUMB){
    float c=noise(uv*26),a=noise(uv*117),b=noise(uv*8);
    col=col*(1+.14f*c+.13f*a+.11f*b-.31f*s(.43f,.75f,c+a*.23f));
    n=norm(n+V{.16f*c,.11f*a,.12f*b});
    ndl=dot(n,lamp);spec=.11f;gloss=.41f;
 }
 if(m==FLOUR){
    float fl=noise2(uv.x*4,uv.z*4)+.53f*noise2(uv.x*14,uv.z*14)+.39f*noise2(uv.x*72,uv.z*72);
    float powder=s(.04f,.62f,fl+noise2(uv.x*145,uv.z*141)*.56f);
    col=mix(col,rgb(0xffd9a3),powder*.7f)*(1+.12f*noise(uv*113));spec=.017f;
 }
 if(m==METAL||m==STEEL||m==GOLD||m==METALDARK){
   V light=lathe::metal(m,p,n,eye,col,uv,aoF,sh,lamp);
   return mix(light,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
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
 if(m==CLAY&&!control){
   // Pressed arcuate ridge trains sharing the deformed patch's model coordinates.
   V a=uv*3.12f+V{.0f,.55f,.97f};
   V b=a+V{.21f*sinf(a.y*1.4f+1),.31f*sinf(a.z*1.5f+a.x),.09f*sinf(a.x*2.f)};
   float w=noise(a*2.7f),r=noise(a*12),fine=noise(a*41);
   float x=b.x+.76f*b.z,y=b.y-.31f*b.x+.08f*w;
   float phase=68.f*sqrtf(x*x+1.9f*y*y+.08f)+3.7f*w;
   float ridges=sinf(phase)+.26f*sinf(2*phase);
   float fingers=ridges*(.5f+.5f*noise(a*1.4f));
   n=norm(n+V{.022f*fingers+.045f*r,.079f*fingers+.045f*w+.035f*fine,.008f*w});
   ndl=dot(n,lamp);
   col=col*(1+.037f*w+.024f*r+.018f*fingers+.031f*fine);
   spec=.13f;gloss=.49f;scatter=.10f;
 }
 if(m==GLAZE){spec=.34f;gloss=.94f;}
 if(m==EYE){
    V q=norm(uv);
    float r=sqrtf(sq(q.x)+sq(q.y)),a=atan2f(q.y,q.x);
    float vein=.11f*sinf(45*a+4*r)+.06f*sinf(72*a+r*10)+.16f*noise(q*18);
    float iris=col.z;
    float pupil=sq(q.x/col.x)+sq(q.y/col.y);
    col=mix(rgb(0xffd764),rgb(0xe68923),s(.39f,.72f,r))*(1+vein);
    col=mix(col,rgb(0x572211),s(iris-.081f,iris-.02f,r));
    col=mix(col,rgb(0x291416),s(iris-.024f,iris+.014f,r));
    col=mix(col,rgb(0xffdf94),s(iris+.038f,iris+.07f,r));
    col=mix(rgb(0x0c090b),col,s(.96f,1.065f,pupil));

    V d=reflect(-eye,n);
    float pane=s(-.39f,-.355f,d.x)*s(.05f,.01f,d.x)*s(.16f,.20f,d.y)*s(.72f,.66f,d.y)*s(.2f,.7f,d.z);
    float spot=s(.0125f,.007f,len2(d-norm(V{.62f,.49f,1})));
    float g=pow16(sat(dot(d,lamp)));
    emission=V{.88f,.94f,1}*(122.f*pane+320.f*spot+92*g+max(0.f,d.y)*24+19*back);
    gloss=.96f;spec=.62f;
 }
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
 return mix(res,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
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
