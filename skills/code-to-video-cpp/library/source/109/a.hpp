#pragma once
#include "liquid.hpp"
namespace capillary {
using namespace liquid;
enum { BORE=20,PAPER,THREAD,DYE,CHROME,CUP,POOL,REAR,FLOOR,SHADOW };
const V cobalt=rgb(0x233f4a), nickel=rgb(0x9eaeb6), bronze=rgb(0xbc7845);
struct Tube {
 V root,T,U;
 float r,R,height,length,surface;
};
struct Rig{
 Stage&A;
 float f,t,bath,cue=999,wet=0;
 array<Tube,8> tube;
 static constexpr float r[8]={.288f,.224f,.182f,.154f,.131f,.111f,.094f,.08f};
 static constexpr float toe=-1.53f,rest=-1.42f,end=2.075f;
 Rig(Stage& stage):A(stage),f(A.frame),t(f/143.f){
   bath=rest-.338f*(1-s(1,20,f));
   for(int i=0;i<8;i++){
     float slope=(i-3.5f)*.093f;
     auto& a=tube[i];
     a.root={(i-3.5f)*.666f,toe,0};a.T=norm(V{slope,1,0});a.U=cross(a.T,Z);
     a.length=(end-toe)/a.T.y;a.r=r[i];a.R=r[i]+.048f;
     float w=.0432f*powf(a.r/.08f,.74f),H=control?2.25f:.296f/a.r;
     float h=0,v=0;
     // Damped capillary head in vertical coordinates. Stop flow at the wetting paper.
     for(int j=0;j<=int(f);j++){
       float level=rest-.338f*(1-s(1,20,j));
       if(level<toe)continue;
       v+=w*w*(H-h)-1.44f*w*v;h+=v;
       if(level+h>=end-.011f&&i==7)cue=min(cue,float(j));
     }
     a.height=clamp((bath+h-toe)/a.T.y,-.34f,a.length);
     a.surface=toe+a.height*a.T.y;
   }
   wet=s(cue,cue+66,f);
 }
 void hardware(){
    A.block(FLOOR,{0,-2.395f,0},{25,.16f,15},gray(1));
    A.block(REAR,{0,0,-3.2f},{22,13,.1f},gray(1));
    for(int i=-3;i<=3;i++){
       A.block(METAL,{i*3.06f-.96f,.3f,-3.06f},{.063f,13,.092f},nickel,.018f);
    }
    for(int i=0;i<12;i++){
      float x=6.55f*bipolar(i*17),height=.44f+1.33f*rnd(i*53);
      V p{x,-2.31f,-2.286f+.16f*rnd(i*211)};
      float r=.29f+.21f*rnd(i*311);
      A.disc(SHADOW,p,Y,r,height,V{33,61,72},36,.089f);
      A.disc(SHADOW,p+Y*(height-.087f),Y,r*.49f,.38f,nickel);
      A.disc(SHADOW,p+Y*(height+.18f),Y,r*.62f,.158f,cobalt,26,.055f);
    }
    for(int i=0;i<3;i++)A.block(MATTE,{0,2.38f*i-1.7f,-3.09f},{23,.021f,.074f},gray(129),.009f);
    A.block(METAL,{0,-2.174f,-.21f},{7.71f,.273f,2.17f},cobalt,.071f);
    A.block(GOLD,{0,-2.077f,.775f},{7.38f,.019f,.221f},bronze,.006f);
    A.block(METAL,{0,-.96f,-.454f},{6.46f,.118f,.174f},cobalt,.029f);
    for(float side:{-1.f,1.f}){
       V p{3.167f*side,-2.08f,-.454f};
       A.disc(STEEL,p,Y,.089f,1.38f,nickel,32);
       A.disc(METAL,p,Y,.243f,.398f,cobalt,36);
       for(int j=0;j<9;j++)A.ring(STEEL,p+Y*(.089f+j*.031f),orient(Y),.243f,.008f,nickel*.88f,32,6);
       A.disc(GOLD,p+Y*.389f,Y,.154f,.082f,bronze,32);
       A.disc(METAL,p+Y*.92f,Y,.167f,.333f,cobalt,32);
       A.disc(STEEL,p+Y*1.11f,Z,.082f,.202f,nickel,24);
       A.disc(GOLD,p+Y*1.33f,Y,.15f,.11f,bronze,32);
       A.ell(METAL,p+Y*1.432f,V{.088f,.05f,.088f},cobalt);
    }
    for(int i=0;i<8;i++){
      auto& a=tube[i];V p=a.root+a.T*((-.96f-toe)/a.T.y);
      A.bar(STEEL,p-Z*.483f,p-Z*a.r,.052f,nickel,16);
      for(int j:{-1,1})A.ring(METAL,p+a.T*(.029f*j),orient(a.T),a.R+.011f,.017f,cobalt,43,8);
      A.ring(GOLD,p,orient(a.T),a.R+.012f,.019f,bronze,48,8);
    }
 }
 V paperPoint(float x,float y)const{
    auto& a=tube.back();
    float size=.043f+.76f*s(0,1,y);
    float side=x*size;
    float z=.022f*sinf(19*x+.47f*y)+.122f*sq(x)*y-.158f*sq(y);
    float top=.701f*y-.131f*sq(x)*y+.021f*noise2(x*26,y*4)*sq(y);
    return a.root+a.T*(a.length-.068f)+V{side-.126f*y,top,z};
 }
 void wick(){
    A.grid(PAPER,102,32,[&](float u,float v){
      float x=2*u-1;V p=paperPoint(x,v);
      return Vertex{p,rgb(0xeee8d0),V{x,v,0}};
    });
    for(int j=0;j<173;j++){
      float x=bipolar(j*37),size=rnd(17*j);
      V p=paperPoint(x,1),q=p+V{.041f*x,.014f+.052f*size,.009f*bipolar(j)};
      A.bar(THREAD,p-Y*.01f,q,.002f+.003f*rnd(j),V{x,1,0},5,.001f);
    }
 }
 float coverage(float x,float y)const{
    if(wet<=0)return 0;
    float p=y*(.81f+.244f*sq(x)+.151f*noise2(x*4,1.4f*y)+.037f*noise2(x*18,y*24));
    return s(p-.061f,p+.012f,1.16f*sqrtf(wet));
 }
 V backdrop(Hit h)const{
   auto [m,p,n,v,c,q,z,x,y]=h;
   if(m==FLOOR){
      float band=bell((p.z-.12f)*1.3f)*s(4.47f,3.48f,abs(p.x));
      return V{156,188,192}*(.94f-.73f*band+.032f*noise2(3*p.x,p.z*21));
   }
   if(m==SHADOW){
     float l=sat(dot(n,A.lamp))+.46f*pow4(1-dot(v,n));
     return V{75,106,113}+V{38,65,72}*l+c*.16f;
   }
   if(m==REAR){
     float window= .64f-.26f*sinf(.86f*p.x)+.08f*noise2(.9f*p.x,.77f*p.y);
     return mix(V{93,132,144},V{236,244,231},window*s(-3.8f,1.94f,p.y))+V{11,16,15}*s(0,1.7f,p.y);
   }
   if(m==PAPER||m==THREAD){
      if(m==THREAD)q=c;
      float n0=noise2(q.x*162,q.y*25),k=coverage(q.x,q.y);
      float occ=.8f+.17f*sat(dot(n,A.lamp))+.09f*n0+.06f*noise2(11*q.x,72*q.y);
      if(m==THREAD)occ=1.044f;
      return mix(rgb(0xfff4d7),mix(rgb(0xa4121e),rgb(0xfb4431),sat(.44f+.43f*q.y+.27f*n0)),k)*occ;
   }
   return A.surface(h,.19f);
 }
 void glass(){
    for(int i=0;i<8;i++){
      auto& a=tube[i];
      A.grid(BORE,68,4,[&](float u,float v){
        V N=a.U*cosf(tau*u)+Z*sinf(tau*u);
        return Vertex{a.root+a.T*(a.length*v)+N*a.R,gray(float(i)),{cosf(tau*u),a.length*v,sinf(tau*u)},N};
      },true);
      for(int side=0;side<=1;side++){
        A.grid(BORE,60,12,[&](float u,float v){
           V n=a.U*cosf(tau*u)+Z*sinf(tau*u);
           float w=.024f, len=a.length*side+w*sinf(tau*v);
           float radius=.5f*(a.r+a.R)+w*cosf(tau*v);
           return Vertex{a.root+n*radius+a.T*len,gray(float(i)),{cosf(tau*u),len,sinf(tau*u)}};
        },true,true);
      }
    }
 }
 V shell(Hit h,Plate& env)const{
   auto [m,p,n,v,c,q,z,x,y]=h;
   auto& a=tube[int(c.x+.5f)];
   float u=q.x,top=q.y;
   int i=env.index(h);
   V bg=env.background[i];
   V reflected=softbox(reflect(-v,n));
   float cosA=sat(dot(n,v)),F=schlick(cosA);
   V glassDir=refract(-v,n,1/1.516f);
   V r0=p-a.root-a.T*top;
   V plane=glassDir-a.T*dot(glassDir,a.T);
   float B=dot(r0,plane),aa=len2(plane),det=B*B-aa*(len2(r0)-a.r*a.r);
   float px=float(x)*.5f,py=float(y)*.5f;
   float scale=A.cam.focal/(2*z);
   V body=bg*.31f+V{6,13,14};
   float dist=max(0.f,-B/aa);
   if(det>0){
     dist=(-B-sqrtf(det))/aa;
     V pin=p+glassDir*dist;
     V normal=norm(r0+plane*dist);
     float height=top+dist*dot(glassDir,a.T);
     float k=dot(normal,a.U);
     // The curved contact line reaches the wall before the centre of the fluid plug.
     float men=a.height+.31f*a.r*(sq(k)*1.7f-.48f)-a.r*dot(a.T,v)*k;
     float liquid=s(-.008f,.008f,men-height)*s(.0f,.034f,a.height);
     V ray=refract(glassDir,normal,1.516f/mix(1.f,1.34f,liquid));
     float through=max(0.f,-2*a.r*dot(ray,normal)/max(.1f,1-sq(dot(ray,a.T))));
     V exit=pin+ray*through;
     V N2=norm(exit-a.root-a.T*dot(exit-a.root,a.T));
     V o=refract(ray,-N2,mix(1.f,1.34f,liquid)/1.516f);
     V out=refract(o,-N2,1.516f);
     float bend=dot(out+v,a.U);
     float dx=clamp(bend*1.33f,-1.91f,1.91f)*scale;
     V image=env.at(px+dx*a.U.x,py-dx*a.U.y);
     float inner=schlick(abs(dot(glassDir,normal)),.033f);
     V air=image*(.97f-.39f*inner)+softbox(reflect(glassDir,normal))*(.13f+.37f*inner);
     // Spectral attenuation through the refracted chord, plus transmitted red light at the meniscus.
     V dye=(image*V{.96f,.79f,.64f}+V{91,0,3})*density(V{.86f,16.f,11.5f}*(through+.07f));
     dye+=V{16,3,5}+V{47,12,3}*sq(cosA);
     float seam=s(a.r/a.R-.04f,a.r/a.R+.046f,abs(u));
     dye=dye*(.8f+.12f*cosf(7*u+.5f))*(1-.38f*seam);
     float distanceToSurface=abs(height-men);
     dye=dye*mix(.41f,1.f,s(0,a.r*.26f,distanceToSurface));
     body=mix(air,dye,liquid);
     body+=V{114,92,83}*(bell((height-men-.011f)/.009f)*s(.025f,.1f,a.height));
     if(abs(dot(glassDir,normal))<.72f&&liquid<.5f)body=body*.31f+V{12,23,27};
     body=mix(body,bg*V{.42f,.54f,.56f}+reflected*.31f,seam*(.52f+.24f*liquid));
     body+=V{89,98,101}*bell((abs(u)-a.r/a.R)*43);
   }
   float side=s(.83f,.96f,abs(u)),lip=min(abs(top),abs(top-a.length));
   V col=mix(body,reflected,min(.86f,F+.051f));
   col+=V{224,239,251}*(.83f*bell((u+.44f)*26)+.26f*bell((u-.58f)*42)+.39f*bell((u+.72f)*83));
   col=mix(col,V{21,39,43},.49f*side);
   col+=reflected*(.47f*side);
   if(lip<.03f)col=mix(col,reflected*.64f+body*.47f,s(.03f,.005f,lip));
   float h0=top*a.T.y-.11f;
   float ticks=abs(frac(h0*10+.5f)-.5f);
   float wide=s(.032f,.0f,abs(frac(h0*2+.5f)-.5f));
   float mark=s(.085f,.031f,ticks)*s(.63f,.74f,u+wide*.49f)*s(.99f,.94f,u);
   col=mix(col,V{24,41,43},.92f*mark*s(.08f,.19f,h0)*s(3.46f,3.31f,h0));
   return col;
 }
 void tray(){
   // Pale optical glass outer box and a rounded red free surface.
   A.block(CUP,{0,bath-.218f,0},{5.79f,.613f,1.13f},gray(1),.073f);
   for(int i:{-1,1}){
     A.block(CHROME,{i*2.835f,bath-.20f,0},{.135f,.622f,1.17f},nickel,.033f);
     A.block(CHROME,{i*2.986f,bath-.27f,-.326f},{.334f,.16f,.281f},cobalt,.033f);
   }
 }
 V reservoir(Hit h,Plate& env){
    if(h.m==CHROME){h.m=METAL;return h.c*.62f+A.studioWindow(reflect(-h.v,h.n),.09f)*93;}
    V p=h.p,n=h.n,v=h.v;
    auto view=env.background[env.index(h)];
    // Enter the liquid box through the front pane or through the rippled top. March the
    // free-surface crossing twice to register the contact line against the fixed pipes.
    float x0=-2.77f,x1=2.77f,z0=-.488f,z1=.488f;
    auto outside=[&](float p,float d,float lo,float hi){
       return d>.000001f?(p-hi)/d:d<-.000001f?(p-lo)/d:-100.f;
    };
    auto surface=[&](V q){
       float edge=min(x1-abs(q.x),z1-abs(q.z));
       float wav=s(5,21,f)*expf(-max(0.f,f-20)*.052f);
       float ripple=wav*sinf(7*q.x+f*.58f)*cosf(4*q.z-.16f*f);
       return bath+.043f*bell(max(0.f,edge)*16)+.016f*ripple;
    };
    float side=max(0.f,max(outside(p.x,v.x,x0,x1),outside(p.z,v.z,z0,z1)));
    float hit=side;
    for(int i=0;i<3;i++)hit=max(side,(p.y-surface(p-v*hit))/max(.02f,v.y));
    V q=p-v*hit;float depth=surface(q)-q.y;
    float edge=min(x1-abs(q.x),z1-abs(q.z));
    V red=mix(V{95,2,10},V{214,15,17},sat(.72f+.31f*sinf(2.21f*q.x)+.07f*cosf(9.17f*q.x)));
    red+=V{69,13,5}*bell((depth-.416f)/.041f);
    float outline=0;
    for(auto& a:tube){
       float dx=q.x-a.root.x;float d=abs(dx)-a.r;
       outline+=bell(d/.032f);
    }
    red+=V{32,13,5}*outline+view*V{.101f,.023f,.018f};
    if(hit>side+.0001f){
      V dx=X*.012f,dz=Z*.012f;
      V normal=norm(V{surface(q-dx)-surface(q+dx),.024f,surface(q-dz)-surface(q+dz)});
      V r=reflect(-v,normal);
      red=V{148,5,7}+V{62,11,5}*(.6f+.4f*cosf(3.3f*q.x+4*q.z))+
          softbox(r)*(.086f+.34f*pow4(1-sat(dot(n,v))))+V{66,16,13}*outline;
      if(env.depth[env.index(h)].z<h.z+hit&&q.y>toe)red=view;
    }
    float inside=s(-.012f,.002f,edge)*s(-.001f,.012f,q.y-bath+.459f);
    V glass=mix(view*.78f+V{22,32,34},red,inside);
    glass+=softbox(reflect(-v,n))*(.047f+.39f*pow4(1-sat(dot(n,v))));
    float lip=bath+.085f-p.y;
    glass+=V{147,162,165}*(bell((lip-.031f)*113)+.29f*bell((lip-.48f)*86));
    return glass;
 }
 void shoot(){
    float k=s(23,142,f);
    V center{.008f+.194f*k,.27f+.126f*k,0};
    A.view(center+V{2.31f-3.18f*t,2.18f+1.39f*k,14.8f},center,10.72f-.659f*k,center,81,-.034f+.027f*t);
    A.keep=.78f;
    A.sun({-.61f,.74f,.77f},center,10);
    A.bounceTint={.61f,.9f,.96f};A.lampTint={1,.94f,.86f};
    A.vignette=.25f;A.bloom=.047f;
    hardware();wick();
    A.expose([&](Hit h){return backdrop(h);},[&](int x,int y){return V{147,188,194};});
    A.develop();
    {
      Plate env(A);glass();env.overlay([&](Hit h){return shell(h,env);});
    }
    {
      Plate env(A);tray();env.overlay([&](Hit h){return reservoir(h,env);});
    }
    A.write();
 }
};
}
void shoot_a(Stage&A){capillary::Rig(A).shoot();}
