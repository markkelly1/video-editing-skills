// Small deterministic CPU rasteriser and common field tools. All distances in scene units.
#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <initializer_list>
#include <utility>
using std::min; using std::max; using std::vector; using std::array;
constexpr float pi=3.14159265359f, tau=2*pi;
float sq(float f){return f*f;}
float cube(float f){return f*f*f;}
float sat(float f){return std::clamp(f,0.f,1.f);}
float smooth(float x){x=sat(x); return x*x*(3.f-2.f*x);}
float s(float lo,float hi,float x){return smooth((x-lo)/(hi-lo));}
float bell(float d){return expf(-d*d);}
float bell(float d,float m,float r){return bell((d-m)/r);}
template<class T> T mix(T a,T b,float x){return a+(b-a)*x;}
struct V{
 float x=0,y=0,z=0;
 constexpr V()=default; constexpr V(float x_,float y_,float z_): x(x_),y(y_),z(z_){}
 explicit constexpr V(float f): x(f),y(f),z(f){}
 V operator+(V b)const{return V(x+b.x,y+b.y,z+b.z);}
 V operator-(V b)const{return V(x-b.x,y-b.y,z-b.z);}
 V operator-()const{return V(-x,-y,-z);}
 V operator*(float f)const{return V(x*f,y*f,z*f);}
 V operator*(V b)const{return V(x*b.x,y*b.y,z*b.z);}
 V operator/(float f)const{return *this*(1/f);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator-=(V b){return *this=*this-b;}
 V& operator*=(float f){return *this=*this*f;}
};
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1};
V operator*(float f,V p){return p*f;}
float dot(V p,V q){return p.x*q.x+p.y*q.y+p.z*q.z;}
float len2(V a){return dot(a,a);}
float len(V a){return sqrtf(len2(a));}
V norm(V a){return a*(1.f/sqrtf(max(1.e-18f,len2(a))));}
V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
V rotate(V v,V axis,float ang){return v*cosf(ang)+cross(axis,v)*sinf(ang)+axis*(dot(axis,v)*(1-cosf(ang)));}
float lum(V rgb){return dot(rgb,{.27,.64,.09});}
V grey(float v){return V(v,v,v);}
V clamp(V f){return V(sat(f.x/255)*255,sat(f.y/255)*255,sat(f.z/255)*255);}
unsigned hash1(unsigned i){
 i^=i>>16; i*=0x7feb352d; i^=i>>15; i*=0x846ca68b; return i^(i>>16);
}
float ur(unsigned i){return (hash1(i)>>8)*(1.f/16777216.f);}
float sr(unsigned i){return ur(i)*2-1;}
struct Dice {
 unsigned key;
 Dice(int k):key((unsigned)k){}
 float u(){return ur(++key);}
 float b(){return u()*2-1;}
 float g(){return (b()+b()+b()+b())*.85f;}
};
float frac(float x){return x-floorf(x);}
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);
 unsigned h=(unsigned)i+(unsigned)j*104395301u;
 float u=smooth(x-i),v=smooth(y-j);
 return mix(mix(sr(h),sr(h+1),u),mix(sr(h+104395301u),sr(h+104395302u),u),v);
}
float fbm(float x,float y,int n=5){
 float a=.54f,r=0;
 for(int i=0;i<n;i++){r+=a*noise(x,y); float p=x*1.89f+y*.825f+370; y=y*1.89f-x*.825f+300; x=p; a*=.53f;} return r;
}
template<class T> T cr(T a,T b,T c,T d,float u){
 return b+(c-a)*(.5f*u)+(a*2-b*5+c*4-d)*(.5f*u*u)+(b*3-a-c*3+d)*(.5f*u*u*u);
}
template<class T> T knots(float t,std::initializer_list<T> pts){
 const T* p=pts.begin();int n=(int)pts.size()-1;
 float v=sat(t)*n; int i=std::min((int)v,n-1); return cr(p[max(i-1,0)],p[i],p[i+1],p[min(i+2,n)],v-i);
}
template<class T> T keys(float t,std::initializer_list<std::pair<float,T>> pts){
 auto a=pts.begin(),b=a;
 for(auto c=a+1;c<pts.end();++c){
  if(t<=c->first){auto d=c+1==pts.end()?c:c+1;float h=c->first-b->first,u=sat((t-b->first)/h);
    auto m1=(c->second-a->second)*(h/(c->first-a->first)),m2=(d->second-b->second)*(h/(d->first-b->first));
    return mix(b->second,c->second,smooth(u))+(m1*(1-u)-m2*u)*(u*(1-u));}
  a=b;b=c;
 }
 return b->second;
}
struct Frame {
 int w,h;
 vector<V> p;
 Frame(int W=0,int H=0):w(W),h(H),p(w*h){}
 V& at(int x,int y){return p[x+y*w];}
 V sample(float x,float y)const{
  x=std::clamp(x,0.f,w-1.001f); y=std::clamp(y,0.f,h-1.001f);
  int i=int(x),j=int(y); const V* q=&p[i+j*w];
  return mix(mix(q[0],q[1],x-i),mix(q[w],q[w+1],x-i),y-j);
 }
};
struct Cam{
 V eye={},f=-Z,right=X,up=Y;
 float focal=1;
 Cam(V e={}, V look=-Z,float k=1,V guide=Y):eye(e),f(norm(look-e)),right(norm(cross(f,guide))),up(cross(right,f)),focal(k){}
 V project(V p)const{
  p-=eye;float z=dot(f,p),k=focal/max(z,.001f);return V(.5f+k*dot(right,p),.28125f-k*dot(up,p),z);
 }
 V ray(float u,float v)const{return f+(right*(u-.5f)+up*(.28125f-v))/focal;}
};
struct P{V q,c;};
struct Raster:Frame{
 Cam cam; vector<float> z;
 Raster(int W,int H,Cam lens):Frame(W,H),cam(lens),z(W*H,1.e9f){}
 V screen(V p)const{V q=cam.project(p); q.x=q.x*w-.5f;q.y=q.y*w-.5f;return q;}
 P put(V p,V c)const{return {screen(p),c};}
 // Gouraud shading. Tessellate to the physical scale of detail.
 void tri(P a,P b,P c){
  if(min({a.q.z,b.q.z,c.q.z})<.015f) return;
  int x0=max(0,(int)ceilf(min({a.q.x,b.q.x,c.q.x}))),x1=min(w-1,(int)floorf(max({a.q.x,b.q.x,c.q.x})));
  int y0=max(0,(int)ceilf(min({a.q.y,b.q.y,c.q.y}))),y1=min(h-1,(int)floorf(max({a.q.y,b.q.y,c.q.y})));
  if(x1<x0||y1<y0)return;
  V r=b.q-a.q,t=c.q-a.q;
  float det=r.x*t.y-r.y*t.x;
  if(fabsf(det)<1.e-8f)return;
  float k=1.f/det,ux=t.y*k,uy=-t.x*k,vx=-r.y*k,vy=r.x*k;
  float ua=(x0-a.q.x)*ux+(y0-a.q.y)*uy,va=(x0-a.q.x)*vx+(y0-a.q.y)*vy;
  V dc=b.c-a.c,ec=c.c-a.c;
  for(int y=y0;y<=y1;y++,ua+=uy,va+=vy){
   float u=ua,v=va; int i=y*w+x0;
   for(int x=x0;x<=x1;x++,i++,u+=ux,v+=vx){
    if(u>=-1.e-6f&&v>=-1.e-6f&&u+v<=1.000001f){
     float zz=a.q.z+u*r.z+v*t.z;
     if(zz<z[i]){z[i]=zz; p[i]=a.c+dc*u+ec*v;}
    }
   }
  }
 }
 void tri(V a,V b,V c,V col){tri(put(a,col),put(b,col),put(c,col));}
 void quad(P a,P b,P c,P d){tri(a,b,c);tri(a,c,d);}
 void quad(V a,V b,V c,V d,V col){quad(put(a,col),put(b,col),put(c,col),put(d,col));}
 template<class F> void net(int n,int m,F func){
  vector<P> row(m+1);
  for(int i=0;i<=n;i++){
    P left={},diag={};
    for(int j=0;j<=m;j++){
     P k=func(float(i)/n,float(j)/m);
     P old=row[j]; if(j&&i)quad(diag,old,k,left);
     row[j]=k; left=k;diag=old;
    }
  }
 }
 template<class F> void pod(V center,V a,V b,V c,int n,int m,F shader){
  V an=a/max(len2(a),1.e-9f),bn=b/max(len2(b),1.e-9f),cn=c/max(len2(c),1.e-9f);
  net(n,m,[&](float u,float v){
   float t=(u-.5f)*pi,l=tau*v;
   V d={sinf(t),cosf(t)*cosf(l),cosf(t)*sinf(l)};
   V point=center+a*d.x+b*d.y+c*d.z;
   V normal=norm(an*d.x+bn*d.y+cn*d.z);
   return put(point,shader(point,normal,d));
  });
 }
 void oval(V center,V a,V b,V c,V col,int n=12,int m=16){
  pod(center,a,b,c,n,m,[=](V,V,V){return col;});
 }
 template<class Curve,class Shader>void sweep(int n,int m,Curve curve,V guide,Shader shader){
  V T,R,U,center;
  float ry=0,rz=0;
  net(n,m,[&](float u,float v){
   if(v==0){
    auto b=curve(u); center=b.first; ry=b.second.x; rz=b.second.y;
    V back=curve(sat(u-.0008f)).first,front=curve(sat(u+.0008f)).first;
    T=norm(front-back);
    R=norm(cross(T,guide)); U=cross(R,T);
   }
   V N=norm(U*(cosf(tau*v)*rz)+R*(sinf(tau*v)*ry));
   V p=center+U*(cosf(tau*v)*ry)+R*(sinf(tau*v)*rz);
   return put(p,shader(p,N,u,v));
  });
 }
 void reed(V a,V b,float r1,float r2,V col,int n=6){
  V f=norm(b-a),g=fabsf(f.y)>.93?X:Y;
  V u=norm(cross(f,g)),v=cross(f,u);
  P p={},q={};
  for(int i=0;i<=n;i++){float t=tau*i/n;V off=u*cosf(t)+v*sinf(t);
   P m=put(a+off*r1,col),l=put(b+off*r2,col);
   if(i)quad(p,q,l,m); p=m;q=l;
  }
 }
 Frame down2()const{
  Frame out(w/2,h/2);
  for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){
   int i=(y*w+x)*2;out.at(x,y)=(p[i]+p[i+1]+p[i+w]+p[i+w+1])*.25f;}
  return out;
 }
};
std::pair<V,V> ring(V p,float ry,float rz){return {p,V(ry,rz,0)};}
std::pair<V,V> ring(V p,float r){return ring(p,r,r);}
bool diagnostic(){
 static bool active=std::getenv("STUDY_CONTROL")&&std::strcmp(std::getenv("STUDY_CONTROL"),"1")==0;
 return active;
}
void grain(Frame& out,int f,float amount,float vignette=0){
 for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){
  int i=y*out.w+x;
  float d=sq((x+.5f)/out.w-.5f)+sq((y+.5f)/out.w-.28125f);
  out.p[i]=out.p[i]*(1-vignette*d)+grey(amount*(sr(i+f*48211)+sr(i*731u)));
 }
}
