#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <vector>
using std::vector;using std::min;using std::max;
constexpr float pi=3.14159265359f;
float sq(float a){return a*a;}
float sat(float a){return std::clamp(a,0.f,1.f);}
float smooth(float a,float b,float x){float t=sat((x-a)/(b-a));return t*t*(3-2*t);}
float gauss(float x,float c,float w){return expf(-sq((x-c)/w));}
float mix(float a,float b,float t){return a+(b-a)*t;}
float hash(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x/4294967296.f;}
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);float a=smooth(0,1,x-i),b=smooth(0,1,y-j);
 uint32_t h=uint32_t(i)*1331u+uint32_t(j)*3191u;
 return mix(mix(hash(h),hash(h+1331),a),mix(hash(h+3191),hash(h+4522),a),b);
}
struct V{
 float x,y,z;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(float s)const{return{x*s,y*s,z*s};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 V operator/(float s)const{return *this*(1.f/s);}
};
V cross(V a,V b){return{a.y*b.z-b.y*a.z,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){return a/max(len(a),1e-8f);}
V mix(V a,V b,float t){return a+(b-a)*t;}
V bez(V a,V b,V c,V d,float t){
 float s=1-t;
 return a*(s*s*s)+b*(3.f*t*s*s)+c*(3.f*t*t*s)+d*(t*t*t);
}
struct Plate{
 int w,h;
 vector<V> p;
 Plate(int w,int h):w(w),h(h),p(w*h){}
 V& at(int x,int y){return p[x+y*w];}
 V tap(float x,float y)const{
  x=std::clamp(x,0.f,w-1.001f);y=std::clamp(y,0.f,h-1.001f);
  int i=x,j=y;float a=x-i,b=y-j;
  const V* q=&p[i+j*w];
  return mix(mix(q[0],q[1],a),mix(q[w],q[w+1],a),b);
 }
 void blur(float radius){
  int r=std::max(1,int(radius*.72f+.5f));
  vector<V> temp(w*h);
  float inv=1.f/(2*r+1);
  for(int pass=0;pass<3;pass++){
   for(int j=0;j<h;j++){
    V v{};
    for(int x=-r;x<=r;x++)v=v+at(std::clamp(x,0,w-1),j);
    for(int i=0;i<w;i++){
     temp[i+j*w]=v*inv;
     v=v+at(min(i+r+1,w-1),j)-at(max(i-r,0),j);
    }
   }
   for(int i=0;i<w;i++){
    V v{};
    for(int y=-r;y<=r;y++)v=v+temp[i+std::clamp(y,0,h-1)*w];
    for(int j=0;j<h;j++){
     at(i,j)=v*inv;
     v=v+temp[i+min(j+r+1,h-1)*w]-temp[i+max(j-r,0)*w];
    }
   }
  }
 }
};
enum Kind{discharge,blackout,nickel,porcelain,cable,brass};
struct Glass{
 V a,d,tint;
 float l2,r,r2,fire;
 Kind kind;
 Glass(V A,V B,float R,Kind k,V col,float power):a(A),d(B-A),tint(col),l2(max(1e-10f,dot(d,d))),r(R),r2(R*R),fire(power),kind(k){}
 // Ray against the cylindrical envelope and the two spherical ends.
 float cut(V eye,V ray)const {
  V q=a-eye;
  float e=dot(q,ray),k=dot(d,ray);
  V b=q-ray*e,v=d-ray*k;
  float m=max(1.e-11f,dot(v,v));
  float u=-dot(b,v)/m;
  V near=b+v*sat(u);
  if(dot(near,near)>=r2)return 1000;
  V w=b+v*u;
  float delta=sqrtf(max(0.f,(r2-dot(w,w))/(m*l2)));
  u=sat(u-delta*k);
  w=b+v*u;
  return e+k*u-sqrtf(max(0.f,r2-dot(w,w)));
 }
 V normal(V p)const{
  V a1=p-a;
  return unit(a1-d*sat(dot(a1,d)/l2));
 }
};
struct Camera{
 int w,h;
 V eye,x,y,z;
 float lens;
 Camera(int w,int h,V pos,V at,float span):w(w),h(h),eye(pos){
  z=unit(at-eye);x=unit(cross(z,{0,1,0}));y=cross(x,z);
  lens=w*len(at-eye)/span;
 }
 V project(V p)const{
  V v=p-eye;
  float m=lens/dot(v,z);
  return {w*.5f+m*dot(v,x),h*.5f-m*dot(v,y),m};
 }
 V ray(float a,float b)const{return unit(z*lens+x*(a-.5f*w)+y*(.5f*h-b));}
};
struct Grid{
 static constexpr int pitch=12;
 int nx,ny;
 vector<vector<int>> cells;
 vector<Glass> stems;
 Camera camera;
 Grid(Camera cam):nx((cam.w+pitch-1)/pitch),ny((cam.h+pitch-1)/pitch),cells(nx*ny),camera(cam){}
 void insert(Glass stem){
  V a=camera.project(stem.a),b=camera.project(stem.a+stem.d);
  float r=stem.r*max(a.z,b.z)*1.15f+1.f;
  int x0=max(0,int((min(a.x,b.x)-r)/pitch)),x1=min(nx-1,int((max(a.x,b.x)+r)/pitch));
  int y0=max(0,int((min(a.y,b.y)-r)/pitch)),y1=min(ny-1,int((max(a.y,b.y)+r)/pitch));
  int id=stems.size();stems.push_back(stem);
  for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++)cells[i+j*nx].push_back(id);
 }
 const Glass* hit(int i,int j,V r,float& t)const{
  const Glass* best=nullptr;
  for(int id:cells[i/pitch+(j/pitch)*nx]){
   const auto& g=stems[id];
   float d=g.cut(camera.eye,r);
   if(d<t){best=&g;t=d;}
  }
  return best;
 }
};
