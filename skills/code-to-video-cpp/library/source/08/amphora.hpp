// B. A red-figure galley breaks its fired-clay sea.
#pragma once
#include "media.hpp"
namespace garum {
enum {Vase=1,Glaze,Earth,Sail,Wave,Oar,Water,Glint,Far,Stone,Wall,Twin,Cord,Keel,Motif,Timbers,Table,Blade};
const V red=col(0xc96433),ochre=col(0xffb35f),clay=col(0xe3874d),whitewash=col(0xffd799),slip=col(0x19131b),smoke=col(0x21161a);
inline float stripe(float f,float a,float w){return abs(f-a)<w?1.f:0.f;}
inline float inside(float x,float lo,float hi){return (x>=lo&&x<=hi)?1.f:0.f;}
inline float box(float x,float y,float a,float b,float c,float d){return inside(x,a,c)*inside(y,b,d);}
inline bool meander(float a,float v){
 float u=fract(a);
 return box(u,v,0,.853f,.862f,1)||box(u,v,.708f,.28f,.862f,1)||box(u,v,.29f,.28f,.862f,.43f)
  ||box(u,v,.29f,.28f,.425f,.70f)||box(u,v,.29f,.55f,.569f,.70f)||box(u,v,.0f,.0f,.144f,1)
  ||box(u,v,.0f,.0f,.571f,.14f)||box(u,v,.86f,.0f,1,.14f);
}
constexpr float R=2.29f;
inline float radius(float y){
 float a=max(y-1.15f,0.f),b=min(y+1.1f,0.f);
 return max(.745f,R+.037f*y-.159f*sq(y)-.378f*sq(a)-.105f*sq(b));
}
inline V drum(float x,float y,float high){
 float rad=radius(y)+high,angle=x/R;
 return {rad*s(angle),y,rad*c(angle)-R};
}
// The salvos of curling black arms are painted directly on the moving slip.
struct Kraken {
 static constexpr int N=512;
 vector<unsigned char> ink;
 void blob(float x,float y,float rad,int tone=255){
  x*=N;y*=N;rad*=N;
  for(int j=max(0,int(y-rad));j<=min(N-1,int(y+rad));j++)
   for(int i=max(0,int(x-rad));i<=min(N-1,int(x+rad));i++)
    if(sq(j-y)+sq(i-x)<sq(rad)) ink[i+j*N]=tone;
 }
 Kraken():ink(N*N){
  for(int h:{-1,1})for(int j=0;j<4;j++){
   float k=j*1.f;
   V a={.5f+.044f*h,.42f,0};
   V b={.5f+h*(.09f+.05f*k),.61f-.04f*k,0};
   V center={.5f+h*(.113f+.086f*k),.787f-.188f*k,0};
   float rad=.077f-.007f*k;
   V d=center+V(.0f,rad,0);
   V start=mix(a,center,.68f)+V(.02f*h,.224f-.031f*k,0);
   for(int i=0;i<280;i++){
    float u=i/279.f;
    V pt=bez(a,b,start,d,u);blob(pt.x,pt.y,.031f-.015f*u);
   }
   for(int i=0;i<430;i++){
    float u=i/429.f;
    V pt=center+V{h*s(8.22f*u),c(8.22f*u),0}*(rad*(1-.89f*u));
    blob(pt.x,pt.y,.016f-.011f*u);
   }
  }
  for(int i=0;i<89;i++){
   float u=i/88.f;
   blob(.50f,.245f+.217f*u,.08f+.037f*s(u*pi));
  }
  for(float x:{.432f,.568f}){
   blob(x,.428f,.054f);blob(x,.428f,.034f,0);blob(x,.428f,.023f);blob(x-.004f,.422f,.007f,0);
  }
  for(int i=0;i<7;i++)blob(.454f+.0155f*i,.279f+.046f*s(i*pi/6),.0047f,0);
 }
 float operator()(float u,float v)const{
  if(u<0||u>=1||v<0||v>=1)return 0;
  return float(ink[int(u*N)+int(v*N)*N])/255.f;
 }
};
void vessel(Screen&r){
 r.patch(Vase,172,91,[&](float u,float v){
  float x=(u-.5f)*tau*R,y=mix(-2.73f,2.58f,v);
  V p=drum(x,y,.0016f*s(y*132)+.003f*s(27*y));
  return Sample{p,slip,x,y};
 },true);
 auto ring=[&](float y,float rad,float w,V pigment){
  r.pipe(Glaze,[&](float u){return V{rad*s(tau*u),y,rad*c(tau*u)-R};},[&](float u){return w;},pigment,116,14);
 };
 for(int h:{-1,1}){
  V a={h*.94f,2.33f,-R},b={h*3.54f,3.15f,-R},c={h*2.84f,.66f,-R},d={h*2.02f,.52f,-R};
  auto arch=[&](float u){return bez(a,b,c,d,u);};
  r.pipe(Glaze,arch,[&](float u){return .176f+.093f*pow4(2*u-1);},slip,68,19);
  for(int g:{-1,1})r.pipe(Glaze,[&](float u){
   V p=arch(u),t=unit(arch(u+.002f)-arch(u-.002f));
   return p+(.176f+.093f*pow4(2*u-1))*(.948f*Z+.323f*cross(t,Z)*g);
  },[&](float u){return g>0?.012f:.025f;},g>0?red:clay,68,8);
 }
 for(float y:{-2.67f,-2.36f,2.2f,2.41f,2.54f})ring(y,radius(y),.036f,clay);
 ring(2.63f,.845f,.131f,slip);ring(-2.77f,.897f,.121f,slip);
 r.patch(Glaze,112,9,[&](float u,float v){
  float rad=.024f+.871f*v;
  return Sample{V{rad*s(tau*u),2.63f-.048f*(1-v),rad*c(tau*u)-R},slip,u,v};
 },true);
 r.patch(Table,110,12,[&](float u,float v){
  float rad=.02f+v*2.4f;
  return Sample{V{rad*s(tau*u),-2.875f,rad*c(tau*u)-R},smoke,u,v};
 },true);
 ring(-2.931f,2.4f,.067f,clay);
 r.pipe(Glaze,[&](float u){return V{0,-2.947f-2.35f*u,-R};},[&](float u){return 2.385f;},slip,5,90);
}
struct Journey{
 float t,breaks,run,roll,pitch,yaw;
 V origin;
 Journey(float t):t(t){
  breaks=smooth(.214f,.72f,t);run=smooth(.47f,1.18f,t);
  roll=.083f*s(19*t+1)*breaks;
  pitch=.11f*bell(.451f,.14f,t)-.064f*bell(.62f,.09f,t)+breaks*.034f*s(21*t);
  yaw=-.84f*breaks+.32f*run;
  origin={-.24f*breaks+1.854f*run,-.067f*breaks+.066f*s(22*t)*breaks+.091f*bell(.46f,.184f,t),.07f+1.55f*breaks+1.52f*run};
 }
 V vesselPoint(V p)const{
  return origin+rot(rot(rot(p,X,roll),Z,pitch),Y,yaw);
 }
 V operator()(V p)const{
  float b=smooth(.22f-.042f*p.x,.664f-.032f*p.x,t);
  V q=drum(p.x,p.y,.054f+.052f*p.z);
  return mix(q,vesselPoint(p),b);
 }
};
void galley(Screen&r,const Journey& J){
 float t=J.t,wind=smooth(.14f,.432f,t);
 auto path=[&](int id,auto curve,float rad,V pigment,int N=37){
  r.pipe(id,[&](float u){return J(curve(u));},[&](float){return rad;},pigment,N,7);
 };
 auto line=[&](int id,V a,V b,float rad,V pigment){
  path(id,[&](float u){return mix(a,b,u);},rad,pigment);
 };
 auto half=[&](float u){return .47f*powf(.001f+hump(u),.592f)*(.96f+.12f*u);};
 auto top=[&](float u){return -.273f+.438f*pow4(2*u-1)-.088f*u;};
 auto hull=[&](float u,float v,float h){
  float x=-1.62f+3.24f*u;
  float y=top(u)-(.467f+.109f*hump(u))*v+.105f*s(pi*v)*pow4(2*u-1);
  float z=h*half(u)*s((.155f+.845f*(1-v))*1.54f);
  x+=s(pi*v)*(.092f*pow4(1-u)+.173f*pow4(u));
  return V{x,y,z};
 };
 for(int h:{-1,1}){
  r.patch(Keel,80,21,[&](float u,float v){
   return Sample{J(hull(u,v,h)),clay,u,v};
  });
  path(Glaze,[&](float u){return hull(u,0,h);},.037f,ochre);
  path(Glaze,[&](float u){return hull(u,.112f,h);},.012f,slip);
  path(Glaze,[&](float u){return hull(u,.82f,h);},.021f,red);
  for(int i=0;i<10;i++){
   float u=.155f+i*.073f;
   float phase=t*29.5f+1.28f+.08f*i;
   V port=hull(u,.28f,h);
   float heave=smooth(.255f,.608f,t);
   V p=V{-.358f-.31f*c(phase)*heave,-.51f-.237f*s(phase)*heave,.91f*h};
   p=unit(p)*1.27f;
   float oarOpen=smooth(.426f,.710f,t);
   p.z*=.21f+.79f*oarOpen;
   p.y*=.71f+.29f*oarOpen;
   V blade=port+p;
   V crossB=unit(cross(p,Z+Y*.46f));
   line(Oar,port-.17f*p,port+.795f*p,.016f,ochre);
   r.patch(Blade,12,8,[&](float v,float w){
    float l=(w-.5f)*.123f*sqr(.1f+hump(v));
    V q=port+p*(.73f+.27f*v)+crossB*l+Y*(.016f*hump(w));
    return Sample{J(q),mix(red,ochre,hump(w)),v,w};
   });
   // Port collars and round red shields.
   {
    V center=hull(u-.018f,.036f,h);center.z+=.017f*h;
    r.patch(Twin,21,5,[&](float a,float b){
     V delta={s(a*tau)*b*.093f,c(a*tau)*b*.093f,.053f*(1-b*b)*h};
     return Sample{J(center+delta),red,a,b};
    },true);
   }
  }
 }
 r.patch(Timbers,64,10,[&](float u,float v){
   return Sample{J(mix(hull(u,0,-1),hull(u,0,1),v)-Y*.012f),smoke,u,v};
 });
 for(int j=0;j<13;j++){
  float u=.084f+.069f*j;
  V a=hull(u,0,.96f),b=hull(u,0,-.96f);
  path(Glaze,[&](float v){return mix(a,b,v)+Y*(.041f+.027f*hump(v));},.017f,red);
 }
 // Eye to ward off the waves.
 for(float h:{-1.f,1.f}){
  V center=hull(.914f,.40f,h);
  auto eye=[&](float a,float b){
   float x=c(a*tau)*.162f*b,y=s(a*tau)*.09f*b;
   V p=hull(.914f+x/3.24f,.411f-y/.569f,h);
   p.z+=h*(.011f+.019f*(1-b*b));
   return p;
  };
  r.patch(Twin,33,8,[&](float u,float v){
   return Sample{J(eye(u,v)),whitewash,u,v};
  },true);
  path(Glaze,[&](float u){return eye(u,.97f);},.015f,slip);
 }
 auto stern=[&](float u){
  return bez(V{-1.568f,.029f,0},V{-1.983f,.479f,0},V{-1.369f,.631f,0},V{-1.379f,.294f,0},u);
 };
 auto prow=[&](float u){
  return bez(V{1.57f,-.067f,0},V{1.685f,.217f,0},V{1.49f,.226f,0},V{1.79f,.465f,0},u);
 };
 path(Glaze,stern,.074f,clay);path(Glaze,prow,.073f,clay);
 for(auto point:{stern(1),prow(1)}){
  V p=J(point);
  r.ball(Glaze,p,V(.073f,.076f,.072f),clay,{},17);
  r.ball(Glaze,p+rot(Z,Y,J.yaw)*.071f,V(.033f),slip,{},14);
 }
 for(float h:{-1.f,1.f}){
  path(Glaze,[&](float u){return stern(u)+h*.071f*Z;},.013f,slip);
  path(Glaze,[&](float u){return prow(u)+h*.071f*Z;},.013f,slip);
 }
 for(int j=0;j<3;j++){
  V a={1.568f,-.201f-j*.09f,0},b={1.864f+j*.058f,-.279f-j*.072f,0};
  r.pipe(Earth,[&](float u){return J(mix(a,b,u));},[&](float u){return .092f-.089f*u;},clay,8,8);
 }
 float behind=-.059f;
 V foot={-.19f,-.34f,behind},tip={-.193f,1.396f,behind};
 r.pipe(Glaze,[&](float u){
  return J(mix(foot,tip,u))-Z*(.021f*(1-J.breaks));
 },[&](float u){return .014f+.024f*J.breaks;},clay,47,8);
 float billow=.044f+.321f*wind;
 auto sail=[&](float u,float v){
  float x=-1.12f+1.99f*u+.12f*v*(1-2*u);
  float fl=s(23*u-6*v+22*t);
  float y=1.151f-v*(1.212f-.107f*(1-wind))+(.073f+.017f*s(t*14))*hump(u)-.029f*sq(v)*s(19*u+9*t);
  float z=.082f+billow*hump(v)*(.43f+.57f*hump(u))+.019f*fl*v;
  x+=hump(v)*(.018f+.137f*wind)+.019f*v*fl;
  x+=.026f*wind*s(15*t)*v;
  return V{x,y,z};
 };
 for(float h:{0.f,1.f}){
  V end=sail(h,0);
  line(Cord,tip,end,.012f,ochre);
  line(Cord,end,hull(h,.0f,1),.011f,ochre);
  line(Cord,sail(h,1),hull(h==0?.067f:.91f,.02f,1),.010f,ochre);
  line(Cord,tip,hull(h,.0f,-1),.01f,clay);
 }
 path(Glaze,[&](float u){return sail(u*1.132f-.066f,0);},.037f,clay);
 path(Cord,[&](float u){return sail(u,1);},.012f,slip);
 r.patch(Sail,101,51,[&](float u,float v){return Sample{J(sail(u,v)),ochre,u,v};});
 // Forked streamer.
 r.patch(Earth,21,7,[&](float u,float v){
  float x=u*(.708f-.187f*hump(v));
  V p=tip+V{-x,-.135f*v+.037f*x+.053f*u*s(x*13-24*t),.062f*c(x*12-24*t)*u};
  return Sample{J(p),red,u,v};
 });
}
void tide(Screen&r,const Journey&J){
 float t=J.t,sea=smooth(.227f,.676f,t),spread=smooth(.312f,.84f,t);
 // Release the belt of black clay with the ship.
 auto P=[&](float x,float y,float z){
  V wall=drum(x,y,.124f+z*.049f);
  float edge=J.origin.z+3.43f*sea;
  float q=sat((z+1.8f)/4.18f);
  float f=sea*smooth(.0f,.288f,q);
  float tip=smooth(.931f,1,q);
  V dest={x+.31f*J.origin.x,y-.485f*tip*sea,edge*q-.12f};
  return mix(wall,dest,f);
 };
 auto level=[&](float x,float z){
  return -.823f+sea*(.064f*s(5.8f*x+12*t+3*z)+.066f*s(4*z+2.8f*x-7*t)+.064f*s(3.2f*x+14*t-4.6f*z));
 };
 r.patch(Water,211,93,[&](float u,float v){
  float x=(u-.5f)*11.6f,z=(v-.5f)*4.10f;
  float w=.071f*s(7*x+13*t+3*z)+.075f*s(4*z+3*x-7*t)+.084f*s(3.2f*x+15*t-4.6f*z);
  float y=level(x,z);
  return Sample{P(x,y,z),slip,x,z};
 });
 for(int j=0;j<3;j++){
  float z=-1.487f+j*1.522f;
  float k=smooth(.25f,1.08f,t)*1.04f;
  for(int i=0;i<13;i++){
   float base=(i-6)*.765f+.315f*(j%2)+.081f*s(t*8+j)-k;
   float high=.159f+.037f*s(9*t+i+j)+.055f*smooth(.43f,1,t)+.039f*c(2*i);
   float y0= (j<2?-.475f*(1-sea):0.f)-.083f;
   auto wave=[&](float u){
    float x=base-.413f+.801f*u;
    float zz=z+.047f*s(6*u+t*6);
    float y=level(x,zz)+y0+high*(.31f*s(pi*u)+.94f*pow4(u));
    return V{x,y,zz};
   };
   auto curl=[&](float u){
    float rad0=.107f+.25f*(high-.113f);
    float a=u*7.82f,rad=rad0*(1-.88f*u);
    return wave(1)+V{rad*c(a)-rad0,rad*s(a),.037f*u};
   };
   r.patch(Wave,17,6,[&](float u,float v){
    V p=wave(u);
    p.y=mix(p.y,-1.374f-.026f*j-.052f*s(3*p.x)*hump(sea),v);p.z+=.048f*hump(v);
    p.z-=.238f*pow4(v);
    return Sample{P(p.x,p.y,p.z),slip,u,v};
   });
   for(int l=0;l<2;l++){
    r.pipe(Glaze,[&](float u){
     V p=l?curl(u):wave(u);
     return P(p.x,p.y,p.z+.047f);
    },[&](float u){return l?.032f-.025f*u:.002f+u*.030f;},j==2?ochre:clay,l?25:12,6);
   }
  }
 }
 for(float line:{.0f,.081f}){
  r.pipe(Glaze,[&](float u){
   float x=9.39f*(u-.5f);
   return P(x,-1.15f-line+.023f*s(4*x+8*t)+sea*.063f*s(6*x+11*t),1.73f);
  },[&](float){return .014f-.097f*line;},clay,131,6);
 }
 // Stroke splashes leave the tips of the oars and fall back into the wake.
 for(int i=0;i<10;i++){
  float phase=t*29.5f+1.28f+.08f*i;
  for(float h:{-1.f,1.f})for(int j=0;j<5;j++){
   float f=fract((phase-1.14f)/tau+.073f*j);
   float q=smooth(.36f,.72f,t)*hump(f);
   if(q<.02f)continue;
   V pl={-1.51f+.236f*i-.52f*f,-.85f+(.267f+.32f*hsh(i,j))*q,h*(1.29f+.326f*f)};
   V at=J(pl);
   r.ball(Glint,at,V(.014f,.031f,.018f)*q,whitewash,Basis{}.turn(Z,.91f*(1-2*f)),8);
  }
 }
}
void chamber(Screen&r){
 r.casts=false;
 for(float z:{-6.4f,-10.2f,-14.2f}){
  for(int j=-6;j<=6;j++){
   float x=j*2.66f+z*.097f;
   r.patch(Stone,74,20,[&](float a,float u){
    float phi=a*tau,rad=.52f+.078f*sq(c(9*phi))-.081f*u;
    V p={x+rad*s(phi),u*24-12,z+rad*c(phi)};
    return Sample{p,col(0x583126),a,u};
   },true);
  }
 }
 r.patch(Wall,37,23,[&](float a,float b){return Sample{V{(a-.5f)*68,(b-.5f)*32,-18},col(0x9d5534),a,b};});
 r.casts=true;
}
V design(const Hit&f,float grit,float grain){
 float u=f.u,v=f.v;
 V a=f.a;
 switch(f.id){
 case Vase:{
  u+=.0031f*grit;v+=.0039f*grain;
  float d=abs(v);
  a=slip;
  if(stripe(d,1.47f,.019f)||stripe(d,1.535f,.009f)||stripe(d,1.871f,.023f)||stripe(d,1.954f,.009f)||stripe(d,2.041f,.017f))a=clay;
  if(inside(d,1.575f,1.79f)&&meander(u*3.14f,(d-1.575f)/.215f))a=clay;
  if(inside(d,2.068f,2.23f)&&fract(u*4.4f)<.73f)a=red;
  if(v<-1.14f&&v>-1.386f){
   float g=v+1.376f;
   if(abs(g-.084f-.04f*s(18*u))<.023f||abs(g-.178f-.04f*s(18*u))<.008f)a=clay;
  }
  if(abs(u)>1.82f&&d<1.37f){
   float x=abs(u)-2.18f;
   float phi=v*16;
   if(abs(x+.069f*c(phi))<.014f)a=red;
   float q=fract(v*2.44f);
   float sign=q<.5f?1:-1;
   q=fract(q*2);
   if(abs(x-(sign*.214f*q-.069f*c(phi)))<.073f*hump(q))a=clay;
   if(abs(abs(u)-2.54f)<.018f)a=clay;
  }
  break;
 }
 case Sail:{
  static Kraken kraken;
  float x=u+.002f*grain,y=v+.002f*grit;
  a=mix(clay,ochre,.56f+.093f*s(50*x)+.05f*c(23*y));
  if(stripe(x,.026f,.009f)||stripe(x,.974f,.009f)||stripe(y,.061f,.012f)||stripe(y,.93f,.009f))a=slip;
  if((y<.042f||y>.961f)&&fract(46*x)<.58f)a=red;
  if(kraken((x-.5f)*1.19f+.5f,(y-.5f)*.99f+.5f)>.51f)a=smoke;
  break;
 }
 case Twin:{
  float x=fract(16*u);
  if(v>.9f||v<.44f||(v>.71f&&v<.79f&&x<.5f))a=slip;
  if(v<.17f)a=ochre;
  break;
 }
 case Keel:{
  if(stripe(v,.115f,.051f)||stripe(v,.776f,.032f)||stripe(v,.664f,.021f)||v>.909f)a=slip;
  if(stripe(v,.53f+.031f*s(144*u),.036f))a=red;
  if(abs(v-.302f)<.075f&&abs(fract((u-.155f)/.073f+.5f)-.5f)<.146f)a=slip;
  break;
 }
 case Blade:{
  // Frame each reserved face in slip so the oars still read over a
  // bright wave curl. Leave the small ochre channel down its centre.
  a=mix(red,ochre,hump(v));
  if(v<.139f||v>.861f||u>.937f||u<.061f)a=slip;
  else if(stripe(v,.5f,.081f))a=whitewash;
  break;
 }
 case Timbers:{
  if(fract(v*6)<.08f||abs(v-.5f)<.035f)a=red;
  break;
 }
 case Water:{
  float f=fract(v*3.16f+.157f*s(3.4f*u+2.02f*v)+.103f*s(7*u+1.2f*v));
  if(f<.092f||stripe(f,.21f,.022f))a=red;
  break;
 }
 
 }
 return a;
}
void draw(Screen&r){
 float t=r.t;Journey J(t);
 float push=smooth(-.03f,.368f,t),travel=smooth(.30f,.95f,t);
 V at=V{.0f,.006f,-.48f*(1-push)}+J.origin*V{1,.5f,.95f};
 V eye=at+V{-.81f+1.10f*push+.26f*travel-.96f*smooth(.766f,1.08f,t), .841f-.67f*push+.353f*travel,7.82f-travel*2.492f};
 // Parallax opens space between the rising ship and both handles.
 eye.x-=.688f*bell(.604f,.158f,t);
 at.y+=.063f*push+.120f*bell(.415f,.124f,t);
 r.lens(eye,at,5.961f-2.441f*push-.31f*travel-.678f*bell(.428f,.139f,t)-.23f*smooth(.823f,1.f,t),V{-1.21f,.87f,.905f},8.01f);
 chamber(r);vessel(r);galley(r,J);tide(r,J);
 V lamp=unit(r.light+r.view.z);
 r.print([&](const Hit&f,V n,V p,V dir,int i,int x,int y){
   if(f.id==0)return col(0x221312);
   float grit=noise(73*f.u,84*f.v),grain=noise(174*f.u+12,171*f.v-23);
   V a=control?f.a:design(f,grit,grain);
   float h=sat(dot(n,r.light));
   float sh=f.id==Stone||f.id==Wall?1:r.shadow(p,.009f+.026f*(1-h));
   float cav=r.cavity(i,r.F/(f.z*4.52f));
   float edge=1-abs(dot(n,unit(dir)));
   float spec=pow4(pow4(sat(dot(n,lamp)+.012f*grit)));
   float m=sat((a.x-49)/114);
   V q=a*mix(V(.558f,.328f,.289f),V(1.33f,1.17f,.98f),h*sh);
   q+=V(9,6,6)+V(56,23,9)*pow4(edge);
   q+=V(79,66,52)*spec*sh*(.91f-.72f*m);
   q+=V(13,10,8)*grain*(.26f+.61f*m)*sh;
   q*=1-.47f*cav;
   if(f.id==Stone||f.id==Wall){
    float dark=sat(.98f-.85f*h);
    q=mix(col(0x140e14),q,.25f+.117f*dark);
    if(f.id==Wall)q+=V(107,46,20)*bell(.537f,.113f,f.v);
   }
   float vign=sat(sq(dir.x)+sq(dir.y));
   return q*(1-.56f*vign);
 },2.8f);
}
}
