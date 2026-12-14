#pragma once
// The crossing. One set of centimetre coordinates works above and below the lens.
// The spring, airborne arc, entry and return to swimming all share this clock.
#include <initializer_list>
using Keys=std::initializer_list<std::pair<float,float>>;
float path(float t, Keys k){
 auto b=k.begin(),e=k.end(); if(t<=b->first)return b->second;
 auto v=[](auto i, auto j){return (j->second-i->second)/(j->first-i->first);};
 for(auto i=b+1;i!=e;i++)if(t<=i->first){
    auto p=i-1;float l=i->first-p->first,u=(t-p->first)/l;
    float d0=v(p,i),d1=d0;
    if(p>b)d0=v(p-1,p)*d0<=0?0:v(p-1,i);
    if(i+1<e)d1=v(i,i+1)*d1<=0?0:v(p,i+1);
    return mix(p->second,i->second,smooth(u))+l*u*(1-u)*mix(d0,-d1,u);
 }return (e-1)->second;
}
float ridges(float y,float period){return abs(frac(y/period+.5f)-.5f)*period;}
constexpr V umber=rgb(0x1a1115),cream=rgb(0xffedcc),gold=rgb(0xe36b1e),mango=rgb(0xff992e);
struct Crossing{
 Lens&s;float f,swim,air,lean,wet,cycle,duck,closed,horizon;
 V S0={-211,99,-531},shoulder,hip,head,heel[2],hands[2];
 Frame bank,axes,face;
 float heading=1.114f;
 Crossing(Lens&s):s(s),f(s.f){
  bank=pose({S0.x,26,S0.z},heading);
  swim=S(52,77,f);air=window(14,28,42,58,f);wet=S(47,58,f);
  cycle=(f-60)*tau/32;duck=g(f,59,6.85f);
  closed=window(8,10,11,15,f)+window(44,51,62,69,f);
  shoulder={
    path(f,{{0,-211},{9,-215},{14,-222},{18,-211},{23,-181},{32,-120},{44,-55},{52,-27},{61,-7},{75,-1},{144,0}})+4*sn(cycle)*swim,
    path(f,{{0,99},{6,98},{14,74},{19,96},{23,122},{30,143},{33,145},{40,121},{45,81},{51,17},{56,-22},{61,-36},{71,-9},{82,-12},{144,-10}})+2.8f*sn(cycle*2+.35f)*swim,
    path(f,{{0,-531},{14,-536},{19,-529},{24,-508},{33,-456},{46,-375},{53,-335},{62,-300},{84,-249},{111,-193},{143,-135}})+1.5f*swim*cs(2*cycle)
  };
  float a=path(f,{{0,heading},{14,heading},{27,.914f},{43,.674f},{56,.29f},{67,.057f},{98,0}})+.069f*swim*sn(cycle-.8f);
  axes=pose(shoulder,a,0,.115f*swim*cs(cycle));
  float hy=path(f,{{0,101},{7,101},{15,76},{19,80},{24,105},{31,139},{36,145},{42,131},{49,89},{55,46},{62,-9},{70,-24},{83,-16},{144,-14}})+swim*sn(cycle*2-1.5f)*2;
  hip=shoulder-axes.z*sqrt(pos(sq(101+16*air-8*g(f,15,5))-sq(hy-shoulder.y)))+axes.x*(swim*5*sn(cycle));hip.y=hy;
  float lift=path(f,{{0,14},{6,10},{14,5},{19,19},{24,12},{34,0},{46,-11},{49,-12},{53,0},{60,13},{69,23},{76,24},{95,23},{144,21}});
  head=shoulder+axes.z*path(f,{{0,45},{14,41},{29,51},{45,50},{59,47},{74,45},{144,44}})+Y*lift;
  head.y-=swim*1.57f*sn(2*cycle+.36f);head.x-=swim*5.3f*sn(cycle-.35f);
  float nod=path(f,{{0,.14f},{9,.19f},{16,-.02f},{24,-.04f},{38,.12f},{47,.22f},{54,.23f},{62,-.12f},{69,-.09f},{74,-.04f},{144,-.038f}})+.026f*swim*sn(2*cycle-.7f);
  float glance=path(f,{{0,.925f},{10,.70f},{18,.88f},{28,.787f},{44,.551f},{56,.285f},{71,-.043f},{85,-.069f},{106,.059f},{125,-.03f},{143,.016f}});
  face=pose(head,glance,nod,.059f*swim*sn(cycle+1)+.043f*sn(f*.104f));
 }
 #include "fur.hpp"
 #include "body.hpp"
 #include "jungle.hpp"
 #include "delta.hpp"
 #include "camera.hpp"
 void picture(){
   float track=S(11,57,f);
   s.camera({},V(-.241f*(1-track),.091f-.077f*S(35,76,f)+.024f*S(87,137,f),-1)*400,29.3f);
   horizon=s.cam.screen({0,0,-400}).y/s.H;
   s.focus=-s.cam.f.inverse(face(0,3,13)).z;
   s.keep=18;s.aperture=8;s.maxdisc=9;
   s.wetFocus=mix(305.f,s.focus,S(18,49,f));s.wetFstop=mix(.68f,1.f,S(17,49,f));s.wetStart=horizon-.031f;
   s.shadows(1584,shoulder+V(-480,675,361),shoulder+V(0,6,-31),1.51f+.67f*swim);
   s.key={2.29f,1.78f,1.03f};s.sky={.39f,.53f,.67f};s.bounce={.21f,.29f,.31f};
   s.rim={1.11f,.73f,.36f};s.rimDir=unit({.83f,.67f,-.86f});
   s.contrast=1.125f;s.penumbra=3.3f;s.ao=.76f;s.bias=.64f;s.falloff=.70f;s.grain=1.03f;s.bloom=.058f;
   jungle();torso();legs();portrait();water();
   s.shoot([&](Surface a,int x,int y){return light(a,x,y);},[&](int x,int y){return dawn(x,y);});
   atmosphere();s.focusPull();glass();meniscus();s.print();
 }
};
