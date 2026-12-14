#pragma once
#include "camera.hpp"
// Defocus gather and print adapted from Unit 04 light.hpp.
V Stage::background(float x,float y){
 float u=x/rw,v=y/rh;
 return mix(zenith,horizon,s(.0f,.61f,v))*(1+.12f*noise2(6*u,4*v));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return col;
 if(dot(n,eye)<0)n=-n;
 float aoF=ao(x,y,n,z);
 float sh=shade(p,n),spec=.06f,gloss=.31f,scatter=0.f;
 float nv=sat(dot(n,eye)),back=pow4(1-nv);
 V emission{},hot{1,.95f,.87f};
 if(m==GRANITE){
    float fine=noise(uv*98),swirl=noise(uv*8),grain=noise(uv*24);
    col=col*(1+.091f*fine+.046f*swirl+.071f*grain);
    n=norm(n+V{.133f*grain,.049f*fine,.076f*swirl});spec=.031f;
 }
 if(m==JEWEL){
   V r=reflect(-eye,n);
   float u=abs(uv.z),bore=s(.623f,.397f,len(V{uv.x,uv.y,0}));
   float bar=s(.274f,.07f,abs(r.x+.433f))*s(-.71f,.21f,r.z);
   float lamp=pow8(sat(1-.67f*abs(r.y-.487f)));
   V glint=V{.662f,.918f,1};
   V border=mix(col,rgb(0xadf8ff),.16f+.33f*s(.84f,1.f,u));
   float shift=0;
   int k=x+int(7.f*n.x*(w/512.f));
   if(k>=0&&k<rw){
      auto next=samples[y*rw+k];
      if(next.i>=0&&faces[next.i].m!=JEWEL)shift=verts[faces[next.i].a].col.x*.00171f;
   }
   return (border*(.39f+.531f*sat(r.y)+.381f*back+shift)+glint*(238.f*bar+143.f*lamp+128.f*s(.921f,.997f,u)+68*back))*(1-.754f*bore);
 }
 if(m==LACE){
    float v=noise(uv*112),a=sin(439.f*uv.z+17*uv.y);
    col=col*(1+.11f*v+.081f*a);
    spec=.19f;gloss=.49f;scatter=.29f;
    emission=col*((.049f+.146f*back)*aoF);
 }
 if(m==TWINE){
   float strand=sin(134.f*uv.z-3*atan2f(uv.x,uv.y));
   col=col*(1+.14f*strand+.12f*noise(uv*69));
   spec=.089f;gloss=.21f;scatter=.13f;
 }
 if(m==FLESH){
   spec=.063f;scatter=.24f;col=col*(1+.023f*noise(uv*86));
 }
 if(m==PLASTIC||m==GLAZE||m==LENS||m==EYE){
   V d=reflect(-eye,n);
   float win=s(-.71f,-.63f,d.x)*s(.07f,.03f,d.x)*s(.22f,.28f,d.y)*s(.87f,.82f,d.y)*s(.05f,.33f,d.z);
   float pin=s(.012f,.002f,len2(d-norm(V{.44f,.59f,1.f})));
   emission=V{.94f,.99f,1}*(win*(m==EYE?157:49)+pin*148+19*back)*(m==PLASTIC?.52f:1.f);
   spec=(m==PLASTIC?.22f:.33f);gloss=.85f;
 }
 if(m==WOOD||m==MASK){
   float cut=noise2(uv.x*38+31*uv.z+1.2f*noise(uv*6),uv.y*4);
   col=col*(1+.09f*cut+.043f*noise(uv*136));
   spec=m==MASK?.164f:.094f;gloss=.31f;
 }
 if(m==CLOTH||m==THREAD||m==LINEN||m==VELVET||m==HAIR||m==SILK){
   float w=sinf(uv.x*257+uv.z*67),v=sinf(uv.y*242+uv.z*133);
   col=col*(1+.051f*w+.069f*v+.103f*noise(uv*126));
   spec=m==VELVET?.011f:.042f;gloss=.05f;
   emission=col*(back*(m==VELVET?.41f:.14f)*aoF);
 }
 if(m==METAL||m==GOLD||m==STEEL||m==METALDARK){
   V d=reflect(-eye,n);
   float j=d.y+.12f*d.x;
   float win=s(.06f,.11f,j)*s(.79f,.73f,j)*s(.76f,.69f,abs(d.x+.34f));
   float glint=s(.16f,.07f,abs(d.x-.67f))*s(.05f,.29f,d.y);
   float bar=s(-.34f,-.26f,j)*s(-.036f,-.087f,j);
   col=col*(.62f+.27f*sat(j*1.65f)+.43f*bar+.35f*win+.29f*glint+.043f*noise(uv*89));
   emission=col*(.64f*win+.6f*glint+.35f*back+.21f*bar+.18f)*aoF;
   spec=.69f;gloss=.9f;
 }
 if(m==LAMP)return col*(.89f+.56f*nv);
 float wrap=.17f+.45f*scatter,ndl=dot(n,lamp);
 float diffuse=sh*sat((ndl+wrap)/(1+wrap))+scatter*sh*sat(-ndl)*.5f;
 float bounce=sat(n.y*.5f+.5f);
 V soft=mix(ground,sky,bounce)*(ambient/142.f)+gray(fill*sat(.2f+.74f*nv));
 float sp=pow16(sat(dot(norm(lamp+eye),n)));
 float shine=mix(.65f*sp+.35f*sp*sp,pow8(sp),gloss);
 float rim=sq(sat(dot(n,norm(V{.83f,.52f,-.58f}))))*(.53f+.47f*back);
 V light=soft*sq(aoF)+key*(diffuse*(.23f+.77f*aoF))+edge*(rim*aoF);
 V specular=hot*(255*spec*sqrtf(max(0.f,shine*sh))*aoF)+edge*(44.f*back*aoF);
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
 bytes.resize(3*w*h);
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
     bytes[(y*w+x)*3]=convert(c.x);bytes[(y*w+x)*3+1]=convert(c.y);bytes[(y*w+x)*3+2]=convert(c.z);
   }
 }
}
