#pragma once
#include "stage.hpp"
using std::array;
struct Dice{
    int seed;float operator()(){return noise(++seed,145);}
    float operator()(float a,float b){return mix(a,b,(*this)());}
};
inline float n2(float x,float y){
 int i=floorf(x),j=floorf(y); x=smooth(x-i);y=smooth(y-j);
 return mix(mix(randpm(i,j),randpm(i+1,j),x),mix(randpm(i,j+1),randpm(i+1,j+1),x),y);
}
inline float fb(float x,float y){return n2(x,y)*.61f+n2(x*2.3f,y*2.3f)*.32f+n2(x*5.2f,y*5.2f)*.16f;}
inline float pd(float x){return abs(frac(x+.5f)-.5f);}
inline float sp(float x,float e){return copysignf(powf(abs(x),e),x);}
inline Frame scale(V p,float a){return {p,X*a,Y*a,Z*a};}
inline Frame axis(V p,V y,V z=Z){y=unit(y);if(abs(dot(y,z))>.997f)z=X;V x=unit(cross(y,z));return {p,x,y,cross(x,y)};}
inline void plane(Stage&s,V a,V b,V c,V d,V col,Material m,int N=1,int K=1){
 s.grid(N,K,m,col,len(b-a),len(d-a),[&](float u,float v){return mix(mix(a,b,u),mix(d,c,u),v);});
}
inline void block(Stage&s,V p,V size,V col,Material m=MATTE,int n=1){
 V a=X*(size.x*.5f),b=Y*(size.y*.5f),c=Z*(size.z*.5f);
 for(float d:{1.f,-1.f}){
  V o=p+c*d;plane(s,o-a-b,o+a-b,o+a+b,o-a+b,col,m,n,n);
  o=p+b*d;plane(s,o-a-c,o+a-c,o+a+c,o-a+c,col,m,n,n);
  o=p+a*d;plane(s,o-c-b,o+c-b,o+c+b,o-c+b,col,m,n,n);
 }
}
inline void plank(Stage&s,V a,V b,float w,float h,V c,Material m=MATTE,V z=Z,int n=1){
 Local l(s,axis((a+b)*.5f,b-a,z));block(s,{},V(w,len(b-a),h),c,m,n);
}
inline void spindle(Stage&s,V a,V b,float r0,float r1,V col,Material m=MATTE,int N=16,float belly=0,float anisotropy=1,V ref=Z){
 Local l(s,axis(a,b-a,ref));float H=len(b-a);
 int K=belly?9:3;
 s.grid(N,K,m,col,tau*r0,H,[&](float u,float v){
   float j=v*K,h=sat((j-1)/(K-2));float a=u*tau,r=(j<.45f||j>K-.45f)?.00001f:mix(r0,r1,h)+belly*sn(pi*h);
   return V(r*sn(a),H*h,r*cs(a)*anisotropy);
 },true);
}
struct Band{float y,w,d,x=0,z=0;};
inline void loft(Stage&s,std::initializer_list<Band> rings,V col,Material m=MATTE,int N=28,float e=1,float flutes=0,int ridges=10){
 auto a=rings.begin();int K=rings.size()-1;
 s.grid(N,K,m,col,tau*a[K/2].w,abs(a[0].y-a[K].y),[&](float u,float v){
  auto [y,w,d,x,z]=a[(int)(v*K+.5f)];float angle=tau*u,r=1+flutes*sn(angle*ridges+.6f*sn(pi*v));
  return V(x+w*r*sp(sn(angle),e),y,z+d*r*sp(cs(angle),e));
 },true);
}
inline void trace(Stage&s,V a,V b,V c,V d,float r0,float r1,V col,Material m=LINE,int n=18,float sw=0,int sides=7){
 s.tube(n,sides,m,col,[&](float u){return cubic(a,b,c,d,u);},[&](float u){return max(.00001f,mix(r0,r1,u)+sw*sn(u*pi));});
}
inline void torus(Stage&s,V p,float rx,float rz,float w,V col,Material m=MATTE,int n=30){
 s.tube(n,7,m,col,[&](float v){return p+V(rx*sn(tau*v),0,rz*cs(tau*v));},w,Y);
}
inline V hinge(V a,V b,float upper,float lower,V pole){
 V d=b-a;float l=len(d);d=unit(d);
 float t=(sq(upper)-sq(lower)+sq(l))/(2*max(.0001f,l));
 return a+d*t+unit(pole-d*dot(d,pole))*sqrt(pos(sq(upper)-sq(t)));
}
inline float rim(Stage&s,int x,int y,int r,float ratio=.012f){
 int i=y*s.W+x;Hit h=s.hits[i];float dep=h.depth;
 float range=dep*ratio;
 auto test=[&](int j){return S(range,range*2,dep-s.hits[j].depth);};
 float v=0;
 if(x>=r)v=max(v,test(i-r));
 if(x+r<s.W)v=max(v,test(i+r));
 if(y>=r)v=max(v,test(i-r*s.W));
 if(y+r<s.H)v=max(v,test(i+r*s.W));
 return v;
}
inline void tooth(Stage&s,float amp=2,float wash=1,float edge=.1f){
 for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
   float a=x*1024.f/s.w,b=y*1024.f/s.w;
   float u=x*2.f/s.w-1,v=y*2.f/s.h-1;
   V &c=s.color[x+y*s.w];
   c=c*(1-edge*(u*u+v*v)*.5f)+white*(randpm(x,y)*amp+wash*(n2(.16f*a,.4f*b)+.6f*n2(.47f*a,.18f*b)+n2(.031f*a,.038f*b)));
 }
}
