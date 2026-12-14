#pragma once
#include "studio.hpp"
#include "nib.hpp"
#include "lens.hpp"
// Continuous lofts swept from measured cross sections. The local forward axis is Z.
struct Space {
 V p; M B{};
 V operator()(float x=0,float y=0,float z=0)const{return p+B*V{x,y,z};}
 V operator()(V q)const{return p+B*q;}
 Space child(V q,M r={})const{return {p+B*q,B*r};}
};
M up(V y,V front=Z){
 y=norm(y); V x=norm(cross(y,front)); if(len2(x)<1e-7f)x=norm(cross(y,X));
 return {x,y,cross(x,y)};
}
struct Sec{float y,w,d,z=0,x=0;};
template<class T>T spline(T b,T c,T d,T e,float t){
 return c+(d-b+(b*2.f-c*5.f+d*4.f-e+(c*3.f-b-d*3.f+e)*t)*t)*(.5f*t);
}
Sec section(const vector<Sec>& k,float v){
 int n=int(k.size())-1; float u=v*n;int i=min(n-1,int(u));float t=u-i;
 auto get=[&](float Sec::*p){return spline(k[max(i-1,0)].*p,k[i].*p,k[i+1].*p,k[min(n,i+2)].*p,t);};
 return {get(&Sec::y),max(.0001f,get(&Sec::w)),max(.0001f,get(&Sec::d)),get(&Sec::z),get(&Sec::x)};
}
V wheel(float a){return {cosf(a),sinf(a),0};}
V cycle(float a){return {sinf(a),0,cosf(a)};}
V profile(Sec s,float a,float sharp=1){
 return {s.x+spow(sinf(a),sharp)*s.w,s.y,s.z+spow(cosf(a),sharp)*s.d};
}
void turn(Stage& d,int m,Space a,V c,const vector<Sec>& k,int nx=32,int ny=18,float sharp=1){
 d.grid(m,nx,ny,[&](float u,float v){V q=profile(section(k,v),u*tau,sharp);return Vertex{a(q),c,q};},true);
}
void sphere(Stage& d,int m,Space a,V size,V c,int slices=24){d.ell(m,a.p,size,c,a.B,slices);}
void bead(Stage& d,int m,V a,float r,V c,int sl=12){d.ell(m,a,gray(r),c,{},sl);}
struct Key{float at,value;};
float key(float f,initializer_list<Key> k){
 auto a=k.begin();
 if(f<=a->at)return a->value;
 for(auto b=a+1;b!=k.end();a=b++)if(f<=b->at)return mix(a->value,b->value,s(a->at,b->at,f));
 return a->value;
}
float max3(V c){return max(c.x,max(c.y,c.z));}
void glow(Stage& d,float threshold,float strength,float radius,V tint={1,1,1}){
 int W=d.w,H=d.h;
 int sw=(W+3)/4,sh=(H+3)/4;
 vector<V> l(sw*sh),m(sw*sh);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   V c=d.image[y*W+x];float lum=.3f*c.x+.53f*c.y+.17f*c.z;
   l[(y/4)*sw+x/4]+=c*(s(threshold*.8f,threshold*1.24f,lum)/16);
 }
 int r=max(1,int(roundf(sw*radius)));
 auto blur=[&](int w,int h,int sx,int sy){
    for(int y=0;y<h;y++){
      auto at=[&](int x)->V&{return l[y*sy+sx*clamp(x,0,w-1)];};
      V total{};
      for(int j=-r;j<=r;j++)total+=at(j);
      for(int x=0;x<w;x++){
         m[y*sy+sx*x]=total/(2*r+1);
         total+=at(x+r+1)-at(x-r);
      }
    }
    swap(l,m);
 };
 for(int n=0;n<3;n++){blur(sw,sh,1,sw);blur(sh,sw,sw,1);}
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float u=(x-1.5f)/4,v=(y-1.5f)/4; int a=int(floorf(u)),b=int(floorf(v));
   auto at=[&](int i,int j){return l[clamp(j,0,sh-1)*sw+clamp(i,0,sw-1)];};
   d.image[y*W+x]+=mix(mix(at(a,b),at(a+1,b),frac(u)),mix(at(a,b+1),at(a+1,b+1),frac(u)),frac(v))*(tint*strength);
 }
}
