#pragma once
#include "optics.hpp"
namespace backing{
const V plum=rgb(0x501a32),tarnish=rgb(0x40363f),soap=rgb(0x264c67),flesh=rgb(0xffb980),bone=rgb(0xffcf89);
struct Act{
 float t,turn,peer,wake,startle,aside,exit;
 Frame glass;
 Act(float f):t(f){
  turn=S(9,77,t);
  peer=S(6,48,t);
  wake=S(72,78,t);
  startle=S(80,94,t)-.65f*S(99,119,t);
  aside=S(95,104,t);
  exit=S(121,142,t);
  float yaw=-.47f+.54f*turn+.017f*sn(.17f*t)-.046f*startle-.04f*exit;
  glass=pose({16-12*turn+6*startle,-12+12*peer-7*startle,7*sn(t*.041f)},yaw,-.014f+.038f*sn(.097f*t),-.28f+.31f*turn-.08f*startle);
 }
};
void hair(Studio&s,Player&p,bool client){
 for(float k:{-1.f,1.f}){
  V c=p.brow;
  for(int i=0;i<11;i++){
   float f=i/10.f;
   V a(k*(65-33*f),54+41*f,22+35*f),d(k*(70+4*f),5+23*f,3+12*f);
   s.sweep(a,a+V(k*23,31,32),d+V(k*11,28,14),d,[&](float u){return 1.32f+9.7f*sn(pi*u);},c*(.74f+.3f*noise(i)),HAIR,13,8);
  }
 }
 for(int i=0;i<24;i++){
  float u=i/23.f;
  V a(-58+114*u,46+15*sn(pi*u),50+17*sn(pi*u));
  V b=V(-83+134*u,61+26*sn(pi*u),87);
  V c=V(-49+121*u,126,71);
  V d=V(14+40*u,89,-25);
  s.sweep(a,b,c,d,[&](float v){return 5.3f+9.7f*sn(v*pi);},p.brow*(.77f+.43f*noise(i)),HAIR,19,9);
  for(int k=0;k<5;k++){
   float h=(k-2)*.88f;
   V off(h,0,8.4f+noise(i,k));
   s.sweep(a+off,b+Y*5+Z*17+X*h,c+Y*14+Z*12+X*h,d+Y*9+X*h,.52f,p.brow*(1.06f+noise(k,i)*1.45f),HAIR,21,5);
  }
 }
 if(!client){
  for(float k:{-1.f,1.f}){
   for(int j=0;j<15;j++){
    float z=j*.47f;
    V a(k*(3+j*.58f),-39+j*.18f,71),d(k*(32+j*.6f),-49+z*.89f,48+z);
    s.sweep(a,a+V(k*12,4,5),d+V(0,14,8),d,[&](float u){return .87f+3.44f*sn(pi*u);},p.brow*(.77f+.42f*noise(j)),HAIR,11,6);
   }
  }
 }
}
void sitter(Studio&s,Act A,bool client){
 float t=A.t;
 Player p{s};p.wide=client?.77f:.16f;p.makeup=.08f;p.age=client?.8f:1.2f;p.rouge=rgb(0x973331);
 if(client){
  p.skin=rgb(0xd68558);p.flush=rgb(0xb4453b);p.iris=rgb(0x3de4ca);p.brow=rgb(0x555068);
  p.skull=pose({75-3*A.aside,1+1.8f*sn(t*.089f),208-12*A.wake},pi+.014f+.051f*A.aside,-.066f+.056f*A.wake,.043f-.084f*A.aside);
  p.gaze=mix(V(4,4,-91),V(-164,1,-112),A.aside);
  p.frown=.28f+.69f*A.aside;p.open=.07f+1.54f*A.wake-.71f*A.exit;p.blink=.23f*g(t,32,3)+g(t,118,1.88f);
  p.arch=.84f*A.wake-.21f*A.aside;p.aside=.51f*A.aside;p.smile=.49f*A.exit;
 }else{
  p.skin=rgb(0xe5935f);p.flush=rgb(0xd53924);p.iris=rgb(0x8b481c);p.brow=rgb(0x241526);
  p.skull=pose({-96+29*A.peer-13*A.startle,-9+8*A.peer+12*A.startle,-312+93*A.peer-35*A.startle},.31f+.12f*A.peer,-.077f*A.peer,-.22f+.21f*A.turn+.09f*A.startle);
  p.gaze={44,6,11};
  p.arch=.17f+.85f*A.startle;p.aside=.71f*A.peer;p.frown=.47f-.42f*A.startle;
  p.open=.87f-.29f*A.peer+.89f*A.startle+.31f*A.exit;
  p.blink=g(t,17,1.9f)+g(t,81,1.45f)+g(t,127,2);
  p.pout=.64f*A.startle;p.smile=.24f*A.exit;
 }
 {
  Local l(s,p.skull);
  p.head();hair(s,p,client);
  if(!client){
   for(int i:{-1,1}){
    s.ring({31.f*i,3,74},Z,25,1.56f,brass,GOLD,37,8);
    s.stick({i*56.f,5,74},{i*74.f,1,4},1.57f,brass,GOLD,10);
   }
   s.sweep({-6,3,74},{-6,20,87},{6,20,87},{6,3,74},1.57f,brass,GOLD);
  }
  s.egg({0,-161,0},{171,72,96},client?chalk:plum,CLOTH,29,14);
 }
 float side=client?1:-1;
 s.box({0,0,side*688},{4300,1560,14},client?soap:plum,WALL);
 for(int j=-14;j<=10;j++){
  s.box({j*61.f,0,side*647},{8,583,9},brass,GOLD);
  for(int i=0;i<4;i++){
   V p(j*61.f+31,i*69.f-126,side*621);
   s.box(p,{46,52,7},client?jade:plum,WALL);
   s.ring(p-Z*12,Z,18,2,brass,GOLD,19,6);
  }
 }
 if(client){
  V p(-361,6,344);
  s.grid(57,89,LACQUER,[&](float u,float v){
   float a=frac(3*u+4*v);
   V c=a<.27f?scarlet:a>.51f&&a<.79f?soap:chalk;
   return Point(p+xz(u*tau)*33+Y*(v*236-118),c,a,v);
  },true);
  for(float k:{-1.f,1.f}){
   s.ring(p+Y*(k*118),Y,33,7,brass,GOLD);
   s.egg(p+Y*(k*134),{32,27,32},silver,STEEL,22,14);
  }
 }
 for(int j:{-1,1}){
  V p(j*192.f,14,side*445);
  s.cylinder(p-Y*111,p+Y*111,17,17,client?silver:bone,BULB,18);
 }
}
void plate(Studio&s,Frame glass){
 Local root(s,glass);
 // Ogee profile and bead-set brass rolled over a thin oval blank.
 for(int j=0;j<5;j++){
  float r=78+j*2.87f;
  s.tube(137,10,j%2?LACQUER:GOLD,j%2?tarnish:brass,[&](float u){return V(r*cs(tau*u),r*1.26f*sn(tau*u),j%2?0.f:2.f);},j%2?2.53f:2.17f);
 }
 for(int i=0;i<105;i++){
  float a=tau*i/105;
  V p(84*cs(a),105.8f*sn(a),4.5f);
  s.egg(p,{1.92f,2.08f,1.74f},i%7?brass:chalk,i%7?GOLD:GEM,9,5);
 }
 for(int k:{-1,1}){
  s.sweep({k*45.f,-87,2},{k*26.f,-108,1},{k*16.f,-94,1},{k*4.f,-127,0},4.f,brass,GOLD);
 }
 s.cylinder({0,-123,0},{0,-291,0},14,9,brass,GOLD,17);
}
V grade(Studio&s,Surface q,int x,int y,V lamp,bool reflected){
 float vis=s.visibility(q.p,1.14f);
 V n=q.n,v=q.view;
 if(q.mat==EYE){
  float radius=sqrt(sq(q.u)+sq(q.v)),a=atan2f(q.v,q.u);
  if(radius<1.14f){
   V iris=reflected?rgb(0x2ceac3):rgb(0xaf6025);
   V textile=iris*(.93f-.38f*q.v+.17f*sn(46*a+.16f*sn(17*a))+.087f*sn(93*a+1.7f*radius));
   V band=mix(textile,V(21,11,27),max(S(.84f,1,radius),S(.57f,.47f,radius)));
   q.c=mix(band,cream*.87f,S(1,1.046f,radius));
  }
 }
 V c=lensFinish(q,unit(lamp-q.p),vis,1-.48f*s.ao(x,y,7));
 if(q.mat==FACE){
  float freckles=value(q.u*.27f,q.v*.35f);
  c*=1+.042f*freckles+.022f*value(q.u*1.81f,q.v*1.81f);
 }
 if(!reflected)return c*V(1.13f,.92f,.79f)+V(23,5,14);
 float sat=sqrt(pos(dot(c,c)))/414.f;
 V tone=mix(V(9,19,48),V(168,224,248),sat);
 if(q.mat==EYE||q.mat==GLINT)return c*V(.81f,1.17f,1.32f);
 return mix(c*V(.74f,.84f,1.12f),tone,.73f)+V(3,17,28)*pow4(1-dot(n,v));
}
void shoot(Studio&s){
 Act A(s.frame);
 float lens=1.85f+.39f*S(4,95,A.t)-.09f*A.exit;
 V eye={0,0,365};
 Frame g=A.glass;
 s.eye(eye,{0,0,0},lens);
 Studio reflected(s.w,s.h,2,s.frame,'b');
 auto mirror=[&](V q){return g.p+refl(q-g.p,g.z);};
 reflected.cam=s.cam;
 reflected.cam.f={mirror(eye),refl(s.cam.f.x,g.z),refl(s.cam.f.y,g.z),refl(s.cam.f.z,g.z)};
 V cool(-211,162,47),warm(-218,167,115);
 reflected.shadows(1090,cool,{75,6,189},.87f);
 sitter(reflected,A,true);
 reflected.develop([&](Surface q,int x,int y){return grade(reflected,q,x,y,cool,true);});
 auto& plateImage=reflected.color;
 sitter(s,A,false);plate(s,g);
 s.shadows(1110,warm,{-47,4,-193},1.04f);
 s.develop([&](Surface q,int x,int y){return grade(s,q,x,y,warm,false);});
 for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
  int ix=i+s.w*j;
  V ray=s.cam.f.x*((i+.5f-s.w*.5f)*s.ss/s.cam.lens)+s.cam.f.y*((s.h*.5f-j-.5f)*s.ss/s.cam.lens)-s.cam.f.z;
  float d=dot(g.p-eye,g.z)/dot(ray,g.z);
  V q=g.inverse(eye+ray*d);float u=q.x,v=q.y;
  float radius=len(V(u,v*.79365f));
  if(radius>77||s.z[ix]*(d-.02f)>1.f)continue;
  float cloud=wave(u*.086f,v*.093f);
  float powder=value(u*.78f,v*.73f);
  float scratch=value(u*3.13f,v*2.6f);
  float a=len(V((u-18)*.92f,v*.79f))-24;
  float b=len(V((u+59)*.67f,(v+53)*1.11f))-21;
  float c=len(V(u-46,(v-56)*1.27f))-32;
  float coast=min({a,b,c,79-radius})+9.7f*cloud+4.13f*powder+1.69f*scratch;
  float island=wave(u*.043f,v*.048f)+.32f*powder+.17f*scratch;
  coast=min(coast,17.4f*(.68f-island));
  float silver=s.control?1:S(.51f,-.37f,coast);
  float rust=s.control?0:S(4.66f,.83f,abs(coast))*(.81f+.18f*powder);
  V c0=s.color[ix],c1=plateImage[ix];
  float scuff=sat(::g(v*.72f+u,54,9)+::g(v*.43f+u,-67,19));
  V color=mix(c0,c1,silver);
  V film=mix(V(41,29,35),V(93,59,27),sat(.38f+island));
  film+=V(129,140,78)*S(.42f,.69f,cloud+.38f*scratch)+V(40,98,87)*S(.31f,.79f,-island);
  color=mix(color,film,rust);
  color+=V(19,44,47)*(scuff+.25f*powder)*(.33f+.66f*silver);
  s.color[ix]=color+V(12,12,17)*(.21f+.68f*abs(u)*.013f);
 }
 s.finish(.18f,.31f,2.13f);
}
}
