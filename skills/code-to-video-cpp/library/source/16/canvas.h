#pragma once
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <functional>
#include <iostream>
#include <vector>
#include <string>
#include <utility>
using std::vector;
using std::max;
using std::min;
using std::abs;
using std::sqrt;
using std::sin;
using std::cos;
using std::exp;
using std::floor;
using std::pow;
using std::atan2;
using std::hypot;
using std::tan;
using std::acos;
constexpr float PI=3.141592653589793f, TAU=2*PI;
inline float sq(float x){return x*x;}
inline float ss(float x){return x*x*(3-2*x);}
inline float sat(float x){return min(max(x,0.f),1.f);}
inline float smooth(float a,float b,float x){return ss(sat((x-a)/(b-a)));}
inline float frac(float x){return x-floor(x);}
inline float fractDist(float x){return abs(frac(x+.5f)-.5f);}
inline float fourth(float x){x*=x;return x*x;}
inline float eighth(float x){x*=x;return fourth(x);}
inline float gauss(float x){return exp(-x*x);}
inline uint32_t mixbits(uint32_t i) {i^=i>>16;i*=0x7feb352d;i^=i>>15;i*=0x846ca68b;i^=i>>16;return i;}
inline float hash(uint32_t i){return (mixbits(i)>>8)*(1.f/16777216.f);}
inline float rnd(int i,int j){return hash((uint32_t)i+(uint32_t)j*387115u);}
template<typename T> inline T mix(T a,T b,float x){return a+(b-a)*x;}
inline float noise(float x,float y){int a=floor(x),b=floor(y);x=ss(x-a);y=ss(y-b);return mix(mix(rnd(a,b),rnd(a+1,b),x),mix(rnd(a,b+1),rnd(a+1,b+1),x),y);}
inline float fb(float x,float y){float v=noise(x,y)*.54f+noise(y*2.11f-8,x*2.11f)*.28f+noise(x*4.15f+8,y*4.15f)*.13f+noise(y*8.44f,x*8.44f)*.05f;return v;}
struct V{
 float x,y,z;
 constexpr V(float a=0):x(a),y(a),z(a){}
 constexpr V(float a,float b,float c):x(a),y(b),z(c){}
 constexpr V operator + (V b)const{return{x+b.x,y+b.y,z+b.z};}
 constexpr V operator - (V b)const{return{x-b.x,y-b.y,z-b.z};}
 constexpr V operator * (V b)const{return{x*b.x,y*b.y,z*b.z};}
 constexpr V operator * (float b)const{return{x*b,y*b,z*b};}
 constexpr V operator / (float b)const{return *this*(1/b);}
 constexpr V operator - ()const{return{-x,-y,-z};}
 V& operator += (V b){return *this=*this+b;}
 V& operator -= (V b){return *this=*this-b;}
 V& operator *= (V b){return *this=*this*b;}
 V& operator *= (float b){return *this=*this*b;}
 float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 V cross(V b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 float len()const{return sqrt(dot(*this));}
 V unit()const{return *this*(1/sqrt(dot(*this)+1e-18f));}
 V norm()const{return unit();}
 V reflect(V n)const{return *this-n*(2*dot(n));}
 V satc() const{return V(sat(x),sat(y),sat(z));}
 V high(float a=0)const{return V(max(x,a),max(y,a),max(z,a));}
 V squareroot()const{return V(sqrt(max(x,0.f)),sqrt(max(y,0.f)),sqrt(max(z,0.f)));}
 float peak()const{return max(x,max(y,z));}
};
inline V operator*(float a,V b){return b*a;}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
inline V polar(float r,float a,float h=0){return V(r*cos(a),h,r*sin(a));}
inline V dir(float a){return polar(1,a);}
inline V col(unsigned i){return V((i>>16)&255,(i>>8)&255,i&255)/255.f;}
inline V lin(unsigned i){V a=col(i);return a*a;}
inline V perpendicular(V a){return a.cross(abs(a.z)>.9f?Y:Z).unit();}
inline V rotate(V a,V axis,float t){return a*cos(t)+axis.cross(a)*sin(t)+axis*axis.dot(a)*(1-cos(t));}
struct Camera{
 int w=0,h=0;float f=1;
 V eye,b,r,u,d0,dx,dy;
 void aim(int W,int H,V E,V F,float vertical=42,float shift=0,V up=Y){
  w=W;h=H;eye=E;b=(F-E).unit();r=b.cross(up).unit();u=r.cross(b);
  f=h*.5f/tan(vertical*PI/360);
  dx=r/f;dy=-u/f;d0=b+dx*(.5f-w*.5f)+dy*(.5f-h*(.5f+shift));
 }
 V ray(int x,int y)const{return d0+dx*x+dy*y;}
 V project(V p) const{V v=p-eye;float z=v.dot(b),a=f/z;return V(v.dot(r)*a+w*.5f-.5f,-v.dot(u)*a+h*.5f-.5f,z);}
 float depth(V p)const{return (p-eye).dot(b);}
};
struct Image{
 int w=0,h=0;
 vector<V> c;
 vector<float> d;
 Image(){}
 Image(int W,int H){clear(W,H);}
 void clear(int W,int H){w=W;h=H;c.assign(w*h,V(0));d.assign(w*h,1e8f);}
 V at(int x,int y) const{return c[min(h-1,max(0,y))*w+min(w-1,max(0,x))];}
 V sample(float x,float y)const{int i=floor(x),j=floor(y);return mix(mix(at(i,j),at(i+1,j),x-i),mix(at(i,j+1),at(i+1,j+1),x-i),y-j);}
 // Separable repeated box filter in radiance.
 void blur(int sx,int sy,int times=1){
  vector<V> tmp(w*h);
  for(int k=0;k<times;k++){
   for(int y=0;y<h;y++){int off=y*w;V sum=c[off]*sx;for(int j=0;j<=sx;j++)sum+=c[off+min(w-1,j)];
    for(int x=0;x<w;x++){tmp[off+x]=sum*(1.f/(2*sx+1));sum+=c[off+min(w-1,x+sx+1)]-c[off+max(0,x-sx)];}}
   for(int x=0;x<w;x++){V sum=tmp[x]*sy;for(int j=0;j<=sy;j++)sum+=tmp[x+min(h-1,j)*w];
    for(int y=0;y<h;y++){c[x+y*w]=sum*(1.f/(2*sy+1));sum+=tmp[x+min(h-1,y+sy+1)*w]-tmp[x+max(0,y-sy)*w];}}
  }
 }
 void bloom(float intensity,float threshold,float wide, float tall, V tint=V(1)){
  int m=max(1,w/440),bw=(w+m-1)/m,bh=(h+m-1)/m;
  Image buf(bw,bh);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V a=c[j*w+i];float l=a.peak();if(l>threshold)buf.c[(j/m)*bw+i/m]+=a*((l-threshold)/l);
  }
  buf.blur(max(1,(int)(bw*wide)),max(1,(int)(bh*tall)),3);
  float g=intensity/(m*m);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++)c[j*w+i]+=buf.sample((i+.5f)/m-.5f,(j+.5f)/m-.5f)*tint*g;
 }
 void rgb(int W,int H,float grain=0,float vignette=0,int frame=0,int curve=0){
  int n=w/W;
  vector<unsigned char> data(W*H*3);auto out=data.begin();
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   V v;for(int j=0;j<n;j++)for(int i=0;i<n;i++)v+=c[(y*n+j)*w+x*n+i];
   v=v*(1.f/(n*n));float l=(sq((x+.5f)/W-.5f)+sq((y+.5f)/H-.5f));
   v*=1-vignette*l;
   float g=grain*(rnd(x+y*W,frame)+rnd(x+y*W+89321,frame)-1);
   auto byte=[&](float a){a=max(0.f,a);
    if(curve==1) a=sqrt(a*(2.51f*a+.03f)/(a*(2.43f*a+.59f)+.14f));
    if(curve==2) a=sqrt(a*(1+.12f*a)/(1+a));
    if(curve==3) a=sqrt(a);
    return (unsigned char)(sat(a+g)*255+.5f);};
   *out++=byte(v.x);*out++=byte(v.y);*out++=byte(v.z);
  }
  fwrite(data.data(),1,data.size(),stdout);
 }
};
struct Vert{V p,n,a;};
inline Vert lerp(Vert a,Vert b,float t){return {mix(a.p,b.p,t),mix(a.n,b.n,t),mix(a.a,b.a,t)};}
struct Raster: Image{
 Camera cam;
 Raster(int W,int H):Image(W,H){}
 inline Vert project(V p,V n={},V a={})const{return {cam.project(p),n,a};}
 template<class F> inline void tri(Vert a,Vert b,Vert c,F &&pixel){
  if(min(a.p.z,min(b.p.z,c.p.z))<=.01f)return;
  int x0=max(0,(int)std::ceil(min(a.p.x,min(b.p.x,c.p.x)))),x1=min(w-1,(int)floor(max(a.p.x,max(b.p.x,c.p.x))));
  int y0=max(0,(int)std::ceil(min(a.p.y,min(b.p.y,c.p.y)))),y1=min(h-1,(int)floor(max(a.p.y,max(b.p.y,c.p.y))));
  if(x1<x0||y1<y0)return;
  V q=b.p-a.p,r=c.p-a.p;float det=q.x*r.y-q.y*r.x;
  if(abs(det)<1e-6f)return;
  float ia=1/a.p.z,ib=1/b.p.z,ic=1/c.p.z;
  float uq=r.y/det,ur=-r.x/det,vq=-q.y/det,vr=q.x/det;
  for(int j=y0;j<=y1;j++){
   float s=(x0-a.p.x)*uq+(j-a.p.y)*ur,t=(x0-a.p.x)*vq+(j-a.p.y)*vr;
   for(int i=x0;i<=x1;i++,s+=uq,t+=vq){
    float m=1-s-t;if(s<-.00002f||t<-.00002f||m<-.00002f)continue;
    float u=s*ib,v=t*ic,k=m*ia,z=1/(u+v+k);int ix=j*w+i;if(z>=d[ix])continue;
    V n=(a.n*k+b.n*u+c.n*v)*z,A=(a.a*k+b.a*u+c.a*v)*z;
    pixel(ix,z,n,A);
   }
  }
 }
 template<class F> inline void quad(Vert a,Vert b,Vert c,Vert e,F &&pixel){
  tri(a,b,c,pixel);tri(a,c,e,pixel);
 }
 template<class F> inline void mesh(int w,int h,F&&point){
  vector<Vert> l(w+1);
  for(int y=0;y<=h;y++){
   Vert a,b;
   for(int x=0;x<=w;x++){
    Vert q=point(float(x)/w,float(y)/h,x,y,l[x],a,b);
    a=l[x];b=q;l[x]=q;
   }
  }
 }
 void flat(Vert a,Vert b,Vert q){
  tri(a,b,q,[&](int i,float z,V n,V A){d[i]=z;c[i]=A;});
 }
 void flat(Vert a,Vert b,Vert q,Vert e){flat(a,b,q);flat(a,q,e);}
 template<class F> inline void bounds(V center,float rad,F &&f){
  V p=cam.project(center);if(p.z<=-rad)return;
  float sr=rad/max(p.z-rad,.01f);
  float rx=sr*(cam.f+abs(p.x-w*.5f)),ry=sr*(cam.f+abs(p.y-h*.5f));
  if(p.z<rad){p.x=p.y=0;rx=w;ry=h;}
  int x0=max(0,(int)(p.x-rx)),x1=min(w-1,(int)(p.x+rx)+1);
  int y0=max(0,(int)(p.y-ry)),y1=min(h-1,(int)(p.y+ry)+1);
  if(x0>x1||y0>y1)return;
  for(int y=y0;y<=y1;y++){
   V o=cam.ray(x0,y);
   for(int x=x0;x<=x1;x++){int j=x+y*w;
    if(d[j]>p.z-rad)f(j,o+cam.dx*float(x-x0));
   }
  }
 }
 template<class F> inline void ball(V center,float r,F &&f){
  V v=cam.eye-center;float c=v.dot(v)-r*r;
  bounds(center,r,[&](int j,V ray){
   float a=ray.dot(ray),b=v.dot(ray);float D=b*b-c*a;if(D<=0)return;
   float t=(-b-sqrt(D))/a;if(t<=.01f||t>=d[j])return;
   V n=(v+ray*t)/r;f(j,t,n,ray);
  });
 }
 template<class F> inline void ellip(V center,V a,V b,V e,F &&f){
  float rad=max(a.len(),max(b.len(),e.len()));
  a=a/a.dot(a);b=b/b.dot(b);e=e/e.dot(e);
  auto loc=[&](V p){return V(a.dot(p),b.dot(p),e.dot(p));};
  V v=loc(cam.eye-center);float C=v.dot(v)-1;
  bounds(center,rad,[&](int j,V ray){
   V R=loc(ray);float A=R.dot(R),B=v.dot(R);float D=B*B-C*A;if(D<=0)return;
   float t=(-B-sqrt(D))/A;if(t<=.01f||t>=d[j])return;
   V p=v+R*t; V n=(a*p.x+b*p.y+e*p.z).unit();f(j,t,n,p);
  });
 }
 void stroke(V a,V b,float r1,float r2,V ac,V bc){
  V m=cam.project(a),n=cam.project(b);
  if(m.z<.05f||n.z<.05f)return;
  V u=V(n.y-m.y,m.x-n.x,0).unit()*cam.f;
  flat({m-u*(r1/m.z),{},ac},{m+u*(r1/m.z),{},ac},{n+u*(r2/n.z),{},bc},{n-u*(r2/n.z),{},bc});
 }
 void stroke(V a,V b,float r,V rgb){stroke(a,b,r,r,rgb,rgb);}
 bool in(V p,float r)const{
  auto q=cam.project(p);if(q.z<=0)return false;
  return abs(q.x-w*.5f)<w*.5f+cam.f*r/float(q.z)&&abs(q.y-h*.5f)<h*.5f+cam.f*r/float(q.z);
 }
 V pos(int i,float t)const{return cam.eye+cam.ray(i%w,i/w)*t;}
};
inline bool control(){return getenv("STUDY_CONTROL")&&*getenv("STUDY_CONTROL")=='1';}
inline int ssq(){return getenv("AUDITION_SS")?std::clamp(atoi(getenv("AUDITION_SS")),1,4):2;}
