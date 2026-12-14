#pragma once
#include "cast.hpp"
namespace footwear{
constexpr V shell=rgb(0xfff9e6),chart=rgb(0xe4f526),blue=rgb(0x154596),rear=rgb(0x151e43),gum=rgb(0xa74227),orange=rgb(0xd64c19);
struct Section{float x,w,y,h,z;};
inline V sample(float x,float &lateral){
 // Width, rocker height, instep height, and asymmetry at each longitudinal station.
 static constexpr Section stations[]={
 {-150,1,9,43,0},{-147,16,7,58,-1},{-140,26,4,81,-2},{-128,35,2,98,-2},{-110,42,1,114,-3},
 {-86,43,1,105,-2},{-58,42,2,91,0},{-28,41,4,95,2},{3,45,2,92,4},{21,49,1,83,5},
 {52,53,1,66,6},{84,54,1,57,6},{111,49,4,54,4},{136,35,11,53,1},{146,23,17,49,0},
 {151,7,23,44,0},{152,.1f,27,39,0}};
 int i=0;while(i<15&&x>stations[i+1].x)i++;
 auto a=stations[i],b=stations[i+1];float t=lin(a.x,b.x,x);
 lateral=mix(a.z,b.z,t);
 return mix(V(a.w,a.y,a.h),V(b.w,b.y,b.h),t);
}
inline float rubber(float x,float z){
 float wave=frac((x+abs(z)*.902f-29*S(22,26,abs(z)))/13.5f);
 return S(.045f,.141f,wave)*S(.882f,.79f,wave)*S(1,3,abs(z))*S(.7,2.3,abs(abs(z)-24));
}
inline V instep(float x,float theta,float add=0){
 float delta;V r=sample(x,delta);
 float a=theta*pi*.54f;
 float y=cs(a),z=sn(a);
 return V(x,mix(r.y+18,r.z,spow(y,.73f))+add*cs(a),delta+(.91f*r.x+add)*spow(z,.83f));
}
inline void shoe(Film&s,float laces=0,float scuff=0){
 // The lugs share their generating function with the mould in the ground.
 s.grid(263,37,STEEL,[&](float u,float v){
  float x=mix(-149.f,151.f,u),delta;V r=sample(x,delta);
  float z=delta+(2*v-1)*r.x;
  return Point({x,r.y+2.29f*(1-rubber(x,z-delta)),z},mix(rear,gum,.34f+scuff*.33f),x,z);
 });
 for(float d:{-1.f,1.f}){
  auto side=[&](float x,float h,float bulge){
   float delta;V r=sample(x,delta);
   return V(x,r.y+h,delta+d*(r.x+bulge));
  };
  s.grid(127,6,STEEL,[&](float u,float v){
    float x=mix(-150.f,152.f,u),high=6+9*S(83,150,x)+4*S(-92,-150,x);
    return Point(side(x,high*v,1.6f*sn(pi*v)),mix(rear,gum,.153f+.43f*scuff),x,v);
  });
  s.grid(127,18,WAX,[&](float u,float v){
    float x=mix(-150.f,152.f,u);float low=6+9*S(83,150,x)+4*S(-92,-150,x);
    float high=27-9*S(-50,116,x)+8*S(104,154,x);
    return Point(side(x,mix(low,high,v),sn(pi*v)*1.6f-.55f*sq(v)),mix(shell,orange,.22f*scuff*(1-v)),x,v);
  });
  s.thread([&](float t){float x=-147+296*t;return side(x,9+5*S(86,150,x)+6*S(-93,-143,x),1.58f);},1.03f,chart,CLOTH,72,5);
  for(int i=0;i<12;i++){
   float x= -135+11*i;
   s.thread([&](float u){return side(x-8*u,9+11*u,1.6f);},.52f,shell*.79f,WAX,5,4);
  }
 }
 s.grid(111,64,CLOTH,[&](float u,float v){
  float x=mix(-149.4f,151.5f,u),a=v*2-1;
  V p=instep(x,a);
  float t=S(-25,91,x),f=sq(a);
  return Point(p,shell*(.78f+.17f*t+.05f*f),x,a*61);
 });
 for(float d:{-1.f,1.f}){
  // Quarter panels, toe guard and heel sling.
  auto panel=[&](float left,float right,float start,float end,float amount,V colour,Material m){
   s.grid(55,13,m,[&](float u,float v){
    float a=mix(start,end,v);float x=mix(left,right,u)+amount*sn(pi*v*.55f);
    x=clamp(x,-149.f,151.5f);
    return Point(instep(x,d*a,1.4f),colour,x,a*58);
   });
  };
  panel(-149,-109,.068f,1.f,42,blue,WAX);
  panel(-149,-122,0,1,16,rear,STEEL);
  panel(111,151.5f,0,1,-9,shell,WAX);
  for(int i=0;i<2;i++)s.thread([&](float u){return instep(108+i*4-13*sn(u*2.4f),d*u*.97f,2.2f);},.57f,shell*.68f,CLOTH,32,5);
  // A curved cobalt fillet rises into the lace stay.
  s.grid(66,13,STEEL,[&](float u,float v){
   float x=-126+212*u+v*(7-12*u);
   float a=.52f+.181f*sn(2*pi*u-.57f)+.198f*u+v*(.25f*(1-u)+.08f);
   return Point(instep(x,d*a,2.81f),u>.91f?chart:blue,x,a*55);
  });
  for(int j=0;j<2;j++)s.thread([&](float u){
    float x=-126+212*u+j*(7-12*u);
    float a=.52f+.181f*sn(2*pi*u-.57f)+.198f*u+j*(.25f*(1-u)+.08f);
    return instep(x,d*a,3.14f);
  },.84f,j?rear:chart,CLOTH,63,5);
  for(int i=0;i<7;i++){
   float x=-35+16*i;float a=.22f+.022f*sn(i*.87f);
   s.thread([&](float u){return instep(x+15*u,d*(a+.28f*u),1.39f);},2.f,shell,WAX,7,7);
   V hole=instep(x,a*d,2.3f);
   s.egg(hole,{4.54f,2.8f,3.4f},rear,METAL,12,6);
   s.egg(hole+Y*1.7f,{2.8f,2,2.43f},shell,CLOTH,8,5);
   if(i<6)s.thread([&](float u){return instep(x+16*u,d*a*(1-u*2),4.f+2.f*sn(pi*u)+d*.95f);},2.28f,shell,CLOTH,16,8);
  }
  s.thread([&](float u){
    return cubic(V(-42,104,0),V(-81,151+laces,d*62),V(-2,127-laces,d*51),V(-42,104,0),u);
  },2.31f,shell,CLOTH,22,8);
  s.thread([&](float u){
   return cubic(V(-42,104,0),V(-15,118,28*d),V(-52-laces,97+laces,54*d),V(-68+laces,53+laces,46*d),u);
  },2.4f,shell,CLOTH,18,8);
 }
 s.egg({146,34,0},{6,9,19},shell,WAX,21,11);
 s.egg({-45,104,0},{9,8,9},shell,CLOTH,12,8);
 // Ankle collar with a padded welt around the sock.
 s.thread([&](float u){return V(-83+48*sn(tau*u),98+9*sn(tau*u)*sn(tau*u),35*cs(tau*u));},8.5f,rear,CLOTH,48,8);
 s.egg({-109,72,-1},{19,22,36},blue,CLOTH,12,9);
 s.egg({-136,46,1},{14,36,23},rear,STEEL,15,11);
}
inline void sock(Film&s,V ankle,V shin,V tone,bool close=true){
 Local leg(s,axis(ankle,shin-ankle));
 float h=len(shin-ankle);
 s.lathe({},{{27,0,27},{32,32,29},{38,106,32},{56,202,47},{59,282,54},{48,h,47}},tone,FACE,32);
 s.grid(96,22,CLOTH,[&](float u,float v){
  float a=tau*u;float r=32+12*v+1.23f*sn(a*35)+1.71f*sn(34*v+a)*S(.57,0,v);
  return Point({(r+2)*sn(a),185*v,r*cs(a)},shell,a*30,v*185);
 },true);
 for(int j=0;j<2;j++){
  s.lathe({},{{45,139.f+19*j,44},{47,151.f+19*j,46}},j?blue:chart,CLOTH,67,.83f,31);
 }
 s.lathe({},{{48,178,47},{49,185,48},{42,188,42}},shell,CLOTH,64,1,28);
}
}
