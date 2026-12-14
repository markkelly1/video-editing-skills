// Night Shift, Unit 08.  Soft rasteriser for surface-bound marks.
// +Y up, +Z towards the audience.  Colours are display-referred artist's pigments.
#pragma once
#include <array>
#include <bit>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <functional>
#include <utility>
using namespace std;
constexpr float pi=3.141592653589793f, tau=pi*2;
const bool control = getenv("STUDY_CONTROL") && atoi(getenv("STUDY_CONTROL"))==1;
inline float sq(float x){return x*x;}
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float smooth(float lo,float hi,float x){x=sat((x-lo)/(hi-lo));return x*x*(3-2*x);}
inline float hump(float x){x=sat(x);return 4*x*(1-x);}
inline float fract(float x){return x-floor(x);}
inline float bump(float x){return exp(-x*x);}
inline float bell(float a,float b,float x){return bump((x-a)/b);}
inline float s(float x){return sinf(x);}
inline float c(float x){return cosf(x);}
inline float sqr(float x){return sqrtf(max(x,0.f));}
inline float pow4(float x){return sq(sq(x));}
inline uint32_t scramble(uint32_t x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;}
inline float hsh(uint32_t x){return float(scramble(x)>>8)*(1.f/16777216.f);}
inline float hsh(int i,int j){return hsh(uint32_t(i)*277327u+uint32_t(j)*18779u);}
inline float rnd(int i,int j=123){return 2*hsh(i,j)-1;}
struct Rng {
 uint32_t n;
 float operator()(){return hsh(n++);}
 float operator()(float a,float b){return a+(b-a)*(*this)();}
};
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 explicit constexpr V(float g):x(g),y(g),z(g){}
 V operator-()const{return {-x,-y,-z};}
 V operator+(const V&b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(const V&b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(float f)const{return {x*f,y*f,z*f};}
 V operator/(float f)const{return *this*(1/f);}
 V operator*(const V&b)const{return {x*b.x,y*b.y,z*b.z};}
 V& operator+=(const V&b){return *this=*this+b;}
 V& operator-=(const V&b){return *this=*this-b;}
 V& operator*=(float f){return *this=*this*f;}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1},white{255},black{0};
inline V operator*(float f,const V&v){return v*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqr(dot(a,a));}
inline V unit(V a){return a*(1.f/sqrtf(max(1e-25f,dot(a,a))));}
inline V perp(V a){return unit(cross(a,abs(a.x)<.8f?X:Y));}
inline V rot(V v,V ax,float a){return v*c(a)+cross(ax,v)*s(a)+ax*(dot(ax,v)*(1-c(a)));}
inline V col(uint32_t v){return V((v>>16)&255,(v>>8)&255,v&255);}
template<typename T> inline T mix(T a,T b,float f){return a+(b-a)*f;}
template<typename T> inline T bez(T a,T b,T c,float f){return mix(mix(a,b,f),mix(b,c,f),f);}
template<typename T> inline T bez(T a,T b,T c,T d,float f){return mix(bez(a,b,c,f),bez(b,c,d,f),f);}
inline float noise(float x,float y){
 int i=floor(x),j=floor(y);x-=i;y-=j;
 x=x*x*(3-2*x);y=y*y*(3-2*y);
 return mix(mix(rnd(i,j),rnd(i+1,j),x),mix(rnd(i,j+1),rnd(i+1,j+1),x),y);
}
inline float fbm(float x,float y){return .61f*noise(x,y)+.29f*noise(2*y,2*x)+.17f*noise(5*x,5*y)+.10f*noise(11*y,11*x);}
struct Basis{
 V x=X,y=Y,z=Z;
 V operator()(V a)const{return x*a.x+y*a.y+z*a.z;}
 V local(V a)const{return {dot(x,a),dot(y,a),dot(z,a)};}
 Basis turn(V axis,float a)const{return {rot(x,axis,a),rot(y,axis,a),rot(z,axis,a)};}
};
struct Sample {
 V p,a;
 float u=0,v=0;
};
struct Vertex{
 V q,w,n;
 Sample o;
};
struct Hit{
 float z=1e5f;
 V n,a;
 float u=0,v=0;
 int id=0;
};
struct Screen {
 int w,h,ss,W,H,M;
 float t,F,S;
 V eye,target,light;
 Basis view,sun;
 vector<float> depth;
 vector<Hit> hit;
 vector<Vertex> verts;
 vector<unsigned char> out;
 bool casts=true;
 bool facets=false;
 function<void(int,const Hit&)> expose;
 function<V(int,V)> develop;
 Screen(int w,int h,float t,int ss=2):w(w),h(h),ss(ss),W(w*ss),H(h*ss),M(clamp(w*3/2,832,1568)),t(t),depth(M*M,1e5f),hit(W*H),out(w*h*3){}
 void lens(V pos,V aim,float height,V lightDir,float shadowWidth,V up=Y){
  eye=pos;target=aim;light=unit(lightDir);
  view.z=unit(pos-aim);view.x=unit(cross(up,view.z));view.y=cross(view.z,view.x);
  F=H*len(pos-aim)/height;
  sun.z=light;sun.x=unit(cross(Y,sun.z));sun.y=cross(sun.z,sun.x);S=M/shadowWidth;
 }
 V project(V p)const{
  V q=view.local(p-eye);float k=F/-q.z;
  return {.5f*W+q.x*k,.5f*H-q.y*k,-q.z};
 }
 V lamp(V p)const{
  V q=sun.local(p-target);
  return {.5f*M+q.x*S,.5f*M+q.y*S,-q.z};
 }
 V ray(int x,int y)const{
  return view({(x+.5f-.5f*W)/F,(.5f*H-y-.5f)/F,-1});
 }
 float shadow(V p,float bias)const{
  V a=lamp(p);int x=int(a.x),y=int(a.y);
  if(x<1||x>=M-1||y<1||y>=M-1)return 1;
  const float* d=&depth[x+y*M];
  float b=a.z-bias,dx=a.x-x,dy=a.y-y;
  float x1=.5f*(1-dx),x2=.5f*dx;
  auto line=[&](int i){return x1*(d[i-1]>b)+.5f*(d[i]>b)+x2*(d[i+1]>b);};
  return .5f*(line(-M)*(1-dy)+line(0)+line(M)*dy);
 }
 float cavity(int i,float dz)const{
  if(i<W*8+9||i>=W*(H-8)-9)return 0;
  const Hit *p=&hit[i];
  auto query=[&](int j){
   float diff=(p->z-p[j].z)*dz;
   return sat(diff-.2f)*sat(1.25f-.1f*diff);
  };
  return .125f*(query(3*W)+query(-3*W)+query(3)+query(-3)+query(-6*W-4)+query(4*W-6)+query(6*W+4)+query(-4*W+6));
 }
 template<bool sh> inline void tri(Vertex& a,Vertex& b,Vertex& d,int id){
  const V p=sh?a.w:a.q,q=sh?b.w:b.q,r=sh?d.w:d.q;
  if(!sh && min({p.z,q.z,r.z})<.03f)return;
  int width=sh?M:W,height=sh?M:H;
  int x0=max(0,(int)ceilf(min({p.x,q.x,r.x})-.5f)),x1=min(width-1,(int)floorf(max({p.x,q.x,r.x})-.5f));
  int y0=max(0,(int)ceilf(min({p.y,q.y,r.y})-.5f)),y1=min(height-1,(int)floorf(max({p.y,q.y,r.y})-.5f));
  if(x1<x0||y1<y0)return;
  V u=q-p,v=r-p;
  V face;if(!sh&&facets)face=unit(cross(b.o.p-a.o.p,d.o.p-a.o.p));
  float det=u.x*v.y-u.y*v.x;if(abs(det)<1e-7f)return;
  float inv=1/det, ux=v.y*inv,uy=-v.x*inv,vx=-u.y*inv,vy=u.x*inv;
  for(int y=y0;y<=y1;y++){
   float f=(x0+.5f-p.x)*ux+(y+.5f-p.y)*uy;
   float g=(x0+.5f-p.x)*vx+(y+.5f-p.y)*vy;
   for(int x=x0;x<=x1;x++,f+=ux,g+=vx){
    if(f<-.00002f||g<-.00002f||f+g>1.00002f)continue;
    int i=x+y*width;float z=p.z+u.z*f+v.z*g;
    if constexpr(sh){if(z<depth[i])depth[i]=z;}
    else if(z<hit[i].z){
     Hit ext;Hit &o=expose?ext:hit[i];float k=1-f-g;
     o.z=z;o.id=id;
     o.n=facets?face:a.n*k+b.n*f+d.n*g;
     o.a=a.o.a*k+b.o.a*f+d.o.a*g;
     o.u=a.o.u*k+b.o.u*f+d.o.u*g;
     o.v=a.o.v*k+b.o.v*f+d.o.v*g;
     if(expose)expose(i,o);
    }
   }
  }
 }
 // Parametric patches. Differencing along the deformed mesh carries normals through every pose.
 template<typename Eval> void patch(int id,int U,int T,Eval eval,bool loopU=false,bool loopV=false){
  int l=U+1;
  verts.resize(l*(T+1));
  for(int j=0;j<=T;j++)for(int i=0;i<=U;i++){
   Vertex& a=verts[i+j*l];
   a.o=eval(float(i)/U,float(j)/T);a.q=project(a.o.p);a.w=lamp(a.o.p);
  }
  for(int j=0;j<=T;j++)for(int i=0;i<=U;i++){
   Vertex& a=verts[i+j*l];
   V du=(&a)[i<U?1:loopU?1-U:0].o.p-(&a)[i>0?-1:loopU?U-1:0].o.p;
   V dv=(&a)[j<T?l:loopV?(1-T)*l:0].o.p-(&a)[j>0?-l:loopV?(T-1)*l:0].o.p;
   a.n=unit(cross(du,dv));
  }
  for(int j=0;j<T;j++)for(int i=0;i<U;i++){
   Vertex *p=&verts[i+j*l];
   tri<false>(p[0],p[1],p[l],id);tri<false>(p[l],p[l+1],p[1],id);
   if(casts){tri<true>(p[0],p[1],p[l],id);tri<true>(p[l],p[l+1],p[1],id);}
  }
 }
 void ball(int id,V center,V r,V color,Basis b={},int N=18,float tex=1){
  patch(id,N,N/2,[&](float u,float v){
   float a=tau*u,f=pi*(v-.5f)*.99998f;
   V d={c(a)*c(f),s(f),s(a)*c(f)};
   return Sample{center+b(r*d),color,tex*u,tex*v};
  },true);
 }
 template<typename Curve,typename Size> void pipe(int id,Curve curve,Size rad,V color,int N=12,int K=8,float tex=1){
  vector<V> pos(N+1),a(N+1),b(N+1);
  for(int i=0;i<=N;i++)pos[i]=curve((float)i/N);
  for(int i=0;i<=N;i++){
   V axis=unit(pos[min(i+1,N)]-pos[max(i-1,0)]);
   b[i]=i?unit(cross(axis,a[i-1])):perp(axis);a[i]=cross(b[i],axis);
  }
  patch(id,N,K,[&](float u,float v){
   int i=int(u*N+.5f);
   return Sample{pos[i]+(a[i]*c(tau*v)+b[i]*s(tau*v))*rad(u),color,u*tex,v*tex};
  },false,true);
 }
 void link(int id,V a,V b,float r,V color,int N=6,int K=8){
  pipe(id,[&](float u){return mix(a,b,u);},[&](float u){return r*(1-.03f*u);},color,N,K,len(b-a));
 }
 template<class Shade> void print(Shade fn,float grain=1.2f){
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V col;
   for(int dy=0;dy<ss;dy++)for(int dx=0;dx<ss;dx++){
    int X=x*ss+dx,Y=y*ss+dy,i=X+Y*W;
    auto& f=hit[i];V dir=ray(X,Y);
    V n=unit(f.n);if(dot(n,dir)>0)n=-n;
    V a=fn(f,n,eye+dir*f.z,dir,i,X,Y);col+=develop?develop(i,a):a;
   }
   col=col*(1.f/(ss*ss))+V(grain*rnd(x,y)+.5f);
   int i=3*(x+y*w);
   out[i]=clamp(col.x,0.f,255.f);out[i+1]=clamp(col.y,0.f,255.f);out[i+2]=clamp(col.z,0.f,255.f);
  }
  fwrite(out.data(),1,out.size(),stdout);
 }
};
