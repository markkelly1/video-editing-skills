#pragma once
#include "strings.hpp"
#include "exposure.hpp"
namespace bridge{
const V bronze=rgb(0xd19548),gold=rgb(0xf9c373),brass=rgb(0xa46126),dark=rgb(0x1b1320),nickel=rgb(0xadbcd1);
V stringPoint(int id,const Wave& wave,float u,float contact,float correction){
  float a=wave.at(u)+correction*min(u/contact,(1-u)/(1-contact));
  return {half(id)*(2*u-1),level(id)+a,plane(id)+a*.031f*sinf(tau*u)};
}
void expose(Stage& d){
 Exposure e(d);
 const auto& a=action();
 for(int id:{0,1}){
   float f=timeAt(d.frame);
   float spread=id?s(70,83,d.frame):s(47,59,d.frame);
   int count=control||spread<.0003f?1:246;
   float radius=id?r1:r0;
   float shutter=tau/freq(id)*1.004f*spread;
   for(int j=0;j<count;j++){
     float t=count==1?f:f-((j+.5f)/count-.512f)*shutter;
     t=max(t,id?a.tap-1.21f:0.f);
     if(id&&f<a.tap)t=f;
     float contact=unit(id,head(id,a.rocker(t)).x);
     float correction=0;
     Wave w=a.wave(id,t);
     if(!id&&t>a.hit&&t<a.tap){
        float gap=head(0,a.rocker(t)).y+.087f+r0-level(0)-w.at(contact);
        correction=max(0.f,gap);
     }
     int divisions=152;
     V p=e.project(stringPoint(id,w,0,contact,correction));
     for(int k=1;k<=divisions;k++){
       V q=e.project(stringPoint(id,w,float(k)/divisions,contact,correction));
       float dx=q.x-p.x;
       if(dx<=.00001f){p=q;continue;}
       float slope=(q.y-p.y)/dx;
       float slopeK=sqrtf(1+sq(slope));
       int left=max(0,int(ceilf(p.x))),right=min(d.w,int(ceilf(q.x)));
       for(int x=left;x<right;x++){
         float u=(x-p.x)/dx;
         float z=mix(p.z,q.z,u),y=mix(p.y,q.y,u);
         float R=slopeK*radius*e.lens/z;
         float wind=sin((k-1+u)*12.867f);
         V c=id?v(396,170,105):v(151,300,375);
         float h=sin(3.59f*(k-1+u)/divisions);
         float sheen=1.021f+.068f*h+.027f*wind;
         int lo=max(0,int(ceilf(y-R-.55f))),hi=min(d.h-1,int(floorf(y+R+.55f)));
         for(int l=lo;l<=hi;l++){
           float dist=l-y;
           float coverage=sat(R+.5f-abs(dist));
           float n=clamp(dist/R,-1.f,1.f);
           float front=sqrtf(1-sq(n));
           float gl=bell(4.7f*(n+.3f-.13f*slope));
           float back=bell(6.3f*(n-.69f));
           V light=c*((.51f+.32f*front+.72f*gl+.19f*back)*sheen)+v(192,171,126)*gl;
           e.add(l*d.w+x,light,z-radius*front,coverage/count);
         }
       }
       p=q;
     }
   }
 }
 e.develop();
}
// Curved bookmatched rosewood. A deep opening behind the wires sets the exposure.
enum{SOUND=101, BODY,TEAL};
V coat(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 float sh=d.shade(p,n),ao=d.ao(x,y,n,z),nv=sat(dot(eye,n)),graze=sq(1-nv);
 V reflected=strip(reflect(-eye,n),d.sky,d.ground);
 float gl=pow16(sat(dot(n,norm(d.lamp+eye))));
 if(m==TEAL){
   float swirls=noise2(6*uv.x,4*uv.y+noise2(6*uv.x,8*uv.y));
   V c=mix(rgb(0x016b8b),rgb(0x36ddbc),sat(swirls+.42f+.33f*uv.x));
   return c*(.77f+.26f*ao)+reflected*(.237f+.611f*graze)+gray(90*gl*sh);
 }
 float coord=abs(p.y+.129f)+.059f*sin(1.481f*p.x+.38f*p.y)+.021f*noise2(.75f*p.x,2.9f*p.y);
 float w=noise2(1.61f*p.x,92.f*coord);
 float q=noise2(.47f*p.x,14.6f*coord+.32f*w);
 float curls=sin(26*p.x+2.1f*p.y+.81f*q);
 float variation=.91f+.183f*w+.11f*q+.066f*curls;
 if(m==SOUND){
   float cavity=s(2.87f,4.14f,abs(p.x))+.12f*s(-1.1f,-2.17f,p.y);
   return (v(23,11,17)+v(55,14,4)*cavity)*variation+reflected*.013f;
 }
 V wood=col*(variation*ao*(.71f+.34f*sh));
 return wood+reflected*(ao*(.096f+.41f*graze))+v(122,71,26)*(gl*sh);
}
float axis(float a,float w){
 return spow(cosf(a),w);
}
V ellipse(float a,float r){
 return {4.37f*axis(a,.728f)*r,1.921f*axis(a-.5f*pi,.728f)*r-.139f,-.688f-.184f*sq(1-r)};
}
void soundBox(Rig g){
 // Large open oval with an arched surround and inset binding.
 g.box(SOUND,{0,0,-1.663f},{22.f,17.f,.228f},dark);
 for(float z:{-.799f,-1.307f}){
    g.hose(BODY,184,14,[&](float t){return ellipse(tau*t,1)+Z*(z+.72f);},.091f,rgb(0x5d1f13));
 }
 g.d.grid(BODY,184,5,[&](float u,float w){
   V p=ellipse(tau*u,1)+Z*(-.76f*w);
   return Vertex{p,rgb(0x411619),p};
 },true);
 g.d.grid(BODY,184,23,[&](float u,float w){
    float r=1.f+1.781f*w;
    V p=ellipse(tau*u,r);
    p.z+=.178f*sinf(pi*w*3)*expf(-1.69f*w);
    return Vertex{p,rgb(0x7a2611),p};
 },true);
 for(float r:{1.f,1.024f,1.071f,1.127f,1.139f,1.19f}){
   int m=r==1.071f?GRAPHITE:r>1.08f?BRASS:CUT;
   g.hose(m,216,7,[&](float t){
     return ellipse(tau*t,r)+Z*(.011f+.178f*sinf((r-1)*5.2915f));
   },r==1.071f?.045f:.016f,m==GRAPHITE?dark:m==BRASS?bronze:rgb(0xffd293));
 }
 for(int j=0;j<160;j++){
   float a=tau*j/160;
   V p=ellipse(a,1.071f)+Z*.11f;
   g.orb(BRASS,p,{.027f,.027f,.023f},j%2?gold:brass,7);
 }
 for(float s:{-1,1}){
   for(int i=0;i<8;i++){
     float x=s*(3.31f+.091f*i);
     g.beam(WOOD,{x,-1.79f,-1.438f},{x+.049f*s,1.64f,-1.438f},.079f,.136f,rgb(0x4e1b13));
   }
 }
}
void pin(Rig g,float r){
 g.cyl(GRAPHITE,{0,0,-.169f},{0,0,.062f},1.19f*r,dark,28);
 g.cyl(BRASS,{0,0,.052f},{0,0,.134f},r,bronze,32,-1,true,.028f);
 g.sweep(BRASS,Z*.132f,X,Y,.799f*r,.061f*r,gold,28);
 g.cyl(STEEL,Z*.138f,Z*.167f,.551f*r,nickel,18,-1,true,.012f);
 g.box(GRAPHITE,Z*.166f,{.727f*r,.172f*r,.013f},dark,0,rz(.28f));
}
void anchor(Rig base,int id,int sign,float f){
 float x=sign*half(id),y=level(id),z=plane(id);
 Rig g=base.at({x,y,z});
 V dye=id?rgb(0xce4916):rgb(0x276a73);
 g.box(BODY,{.197f*sign,0,-.816f},{.936f,.817f,.731f},rgb(0x582411),.064f);
 g.box(BRASS,{.149f*sign,0,-.469f},{.719f,.653f,.117f},bronze,.045f);
 for(int i:{-1,1}){
   g.bolt({sign*.331f,i*.219f,-.407f},.059f,nickel);
   g.bolt({-sign*.113f,i*.219f,-.407f},.048f,brass);
 }
 g.cyl(BRASS,-Z*.441f,Z*.031f,.17f,brass,35);
 g.sweep(BRASS,-Z*.22f,X,Y,.164f,.021f,gold,32);
 g.sweep(BRASS,-Z*.278f,X,Y,.164f,.016f,gold,32);
 pin(g.at(O),.198f);
 g.cyl(BRASS,O,X*(sign*.55f),.101f,bronze,26,-1,true,.024f);
 for(int i=1;i<=6;i++){
   g.sweep(i%2?BRASS:GRAPHITE,X*(sign*(.224f+.034f*i)),Y,Z,.1f,.021f,i%2?gold:dark,14);
 }
 g.cyl(PLATE,O,X*(-sign*.226f),.061f,nickel);
 for(int j=0;j<8;j++){
   float radius=.06f-.002f*j;
   g.sweep(j==0?BRASS:PAINT,X*(-sign*(.17f+.023f*j)),Y,Z,radius,.019f,j==0?gold:dye,16);
 }
}
void rocker(Rig g,float f){
 auto& a=action();
 float turn=a.rocker(f);
 float retreat=s(a.tap+.3f,a.tap+3.71f,f)*s(135,114,f);
 g.cyl(BRASS,pivot-Z*1.49f,pivot+Z*.651f,.099f,brass);
 g.cyl(BRASS,pivot-Z*.98f,pivot-Z*.113f,.16f,bronze);
 for(float r:{.203f,.231f,.279f}){
   g.sweep(BRASS,pivot+Z*.283f,X,Y,r,.023f,bronze);
 }
 Rig k=g.at(pivot+Z*.474f,rz(turn));
 k.beam(BRASS,O,-X*stick,.131f,.081f,gold,Z,.025f);
 k.box(BRASS,{.205f,0,0},{.502f,.246f,.131f},bronze,.05f);
 for(int l:{0,1,2})k.sweep(BRASS,{.291f+.054f*l,0,0},Y,Z,.127f,.019f,brass,22);
 // Enamel pennant with curled edges, mounted across both spring-loaded contact pads.
 auto forme=[&](float t,float u,float depth=0.f){
    float x=mix(-.128f,-stick+.315f,t);
    float r=.074f+.176f*sqrtf(t);
    return v(x,r*(2*u-1),depth+.17f+.032f*sinf(pi*t)+.027f*sq(2*u-1));
 };
 k.d.grid(PAINT,43,9,[&](float t,float u){
    V p=forme(t,u);
    return Vertex{k(p),rgb(0xe6270a),p};
 });
 for(int j:{0,1}){
    k.hose(BRASS,32,7,[&](float t){return forme(t,j);},.023f,gold);
    k.hose(BRASS,32,6,[&](float t){return forme(t,.08f+.84f*j,.007f);},.0073f,gold);
    V p=v(-stick,j?-.133f:.133f);
    V q=p+Z*(plane(j)-.474f+retreat*(.484f-plane(j)));
    k.beam(BRASS,p+Z*.025f,v(-stick+.513f,.063f*(j?-1:1),.025f),.08f,.084f,gold,Z,.017f);
    k.cyl(STEEL,q,p+Z*.18f,.036f,nickel);
    k.orb(BRASS,q,gray(.092f),gold,19);
    k.cyl(BRASS,p-Z*.022f,p+Z*.238f,.061f,bronze);
    k.orb(BRASS,p+Z*.232f,gray(.053f),gold,14);
 }
 k.cyl(BRASS,forme(1,0),forme(1,1),.036f,gold);
 k.orb(BRASS,forme(.79f,.5f,.008f),{.084f,.084f,.028f},gold);
 pin(k.at(Z*.153f),.173f);
}
void pick(Rig g,float f){
 auto& a=action();
 float loaded=min(f,release);
 float h=level(0)+a.wave(0,loaded).at(unit(0,contactX))-r0+.011f;
 float retreat=s(release-.62f,release+1.39f,f);
 V p=v(contactX-.79f*(1-s(-10,11,f))-.369f*retreat,
    h-.834f*(1-s(-8,11,f))-.09f*(1-s(5,11,f))-4.662f*s(release+1,release+18,f),
    plane(0)+.871f*retreat);
 Rig k=g.at(p,rz(.36f-.337f*load(f)-.491f*retreat)*ry(-.186f));
 auto shape=[&](float u,float t){
   float r=.436f*powf(t,.693f)*(1-.1f*s(.93f,1.f,t));
   float x=(u*2-1)*r;
   return v(x,-.911f*t+.146f*sq(2*u-1)*sq(sq(t)),.18f*t+.12f*t*t-.036f*sq(u-.5f));
 };
 k.d.grid(TEAL,23,24,[&](float u,float t){
    V q=shape(u,t);
    return Vertex{k(q),rgb(0x119ca2),q};
 });
 for(int j:{0,1}){
    k.hose(BRASS,26,7,[&](float t){return shape(j,t);},.016f,gold);
    k.hose(BRASS,26,7,[&](float t){return shape(.12f+.76f*j,t)+Z*.002f;},.0067f,bronze);
 }
 k.hose(BRASS,24,7,[&](float t){return shape(t,1);},.018f,gold);
 k.orb(BRASS,v(0,-.013f,0),gray(.021f),gold,10);
 k.box(BRASS,{0,-.826f,.197f},{.583f,.32f,.121f},bronze,.037f);
 k.rod(STEEL,{0,-.84f,.283f},{0,-3.91f,.641f},.103f,nickel);
 k.rod(BRASS,{0,-1.1f,.32f},{0,-1.42f,.351f},.163f,bronze);
 pin(k.at(v(0,-.723f,.321f)),.156f);
 for(float i:{-.19f,.19f})k.orb(BRASS,v(i,-.662f,.231f),gray(.046f),gold);
}
}
void stringing(Stage& d){
 using namespace bridge;
 float f=d.frame;
 d.method=coat;d.expose=expose;
 float pop=s(9,81,f),linger=s(91,156,f),hold=pulse(24,43,65,87,f);
 float ang=mix(-.598f,.038f,pop)+.392f*linger+.233f*hold;
 V target=mix(mix(v(-1.064f,.456f,.13f),v(0,-.021f,0),pop),v(.067f,-.058f,.241f),hold)+Y*(.091f*pulse(17,31,35,44,f));
 V axis=norm(v(sin(ang),.131f-.324f*linger-.1f*hold,cos(ang)));
 float distance=mix(7.12f,15.24f,pop)-4.41f*linger;
 d.view(target+axis*distance,target,mix(mix(5.362f,9.916f,pop),5.71f,hold)-2.58f*linger+.871f*pulse(17,31,35,46,f),target,32.f-.21f*pop,.119f-.197f*pop-.168f*linger);
 d.keep=.38f;d.sun(v(-.538f,.721f,1.16f),O,11.88f);
 d.sky=rgb(0xba9290);d.ground=rgb(0x4c231d);d.key=v(1.072f,.93f,.786f);d.edge=v(.553f,.421f,.286f);
 d.fill=.14f;d.ambient=.247f;d.bloom=.058f;d.vignette=.706f;d.grain=2.3f;
 Rig g{d};soundBox(g);
 for(int id:{0,1})for(int sign:{-1,1})anchor(g,id,sign,f);
 rocker(g,timeAt(f));pick(g,timeAt(f)+9.86f*s(34,47,f));
}
