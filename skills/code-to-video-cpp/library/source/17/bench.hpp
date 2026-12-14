#pragma once
#include "lens.hpp"
struct Vertex{V p,n;};
struct Face{int a,b,c,mat;};
struct Shop{
 vector<Vertex> v;
 vector<Face> faces;
 void tri(V a,V b,V c,V n,int m){
  int i=v.size();v.insert(v.end(),{{a,n},{b,n},{c,n}});faces.push_back({i,i+1,i+2,m});
 }
 void quad(V a,V b,V c,V d,int m){V n=unit(cross(b-a,d-a));tri(a,b,c,n,m);tri(a,c,d,n,m);}
 template<class Fn> void grid(int m,int nx,int ny,Fn fv){
  int base=v.size();
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   v.push_back(fv(float(i)/nx,float(j)/ny));
   if(i>0&&j>0){int a=base+(j-1)*(nx+1)+i-1,b=a+nx+1; faces.insert(faces.end(),{{a,a+1,b,m},{a+1,b+1,b,m}});}
  }
 }
 void ball(int m,V p,V r,Basis b={},int nx=12,int ny=8){
  grid(m,nx,ny,[&](float i,float j){float a=(j-.5f)*pi;V d=dir(tau*i)*cosf(a)+Z*sinf(a);
   return Vertex{p+b.to(d*r),b.to(unit(d/r))};});
 }
 void ring(int m,V p,float R,float r,Basis b={},int nx=56,int ny=10,float start=0,float angle=tau){
  grid(m,nx,ny,[&](float i,float j){V e=b.to(dir(start+angle*i)),n=e*cosf(tau*j)+b.z*sinf(tau*j);
   return Vertex{p+e*R+n*r,n};});
 }
 template<class Fn>void wire(int m,float radius,int along,int around,Fn path,V up=Z){
  vector<V> pts(along+1);for(int i=0;i<=along;i++)pts[i]=path(float(i)/along);
  vector<Basis> bs(along+1);for(int i=0;i<=along;i++){
   V t=unit(pts[min(i+1,along)]-pts[max(i-1,0)]),q=cross(t,up);
   if(len2(q)<1.e-7f)q=perp(t);
   q=unit(q);V n=cross(q,t);up=n;bs[i]={q,n,t};
  }
  grid(m,around,along,[&](float i,float j){int k=int(j*along+.5f);V n=bs[k].to(dir(tau*i));return Vertex{pts[k]+n*radius,n};});
 }
 void spindle(int m,V o,Basis b,initializer_list<pair<float,float>> profile,int nx=60){
  auto a=profile.begin();for(unsigned j=1;j<profile.size();j++){
   auto [r0,z0]=a[j-1];auto [r1,z1]=a[j];
   grid(m,nx,1,[&](float i,float k){V d=b.to(dir(i*tau));return Vertex{o+d*mix(r0,r1,k)+b.z*mix(z0,z1,k),unit(d*(z1-z0)-b.z*(r1-r0))};});
  }
 }
};
struct Raster{
 Cam cam;
 int w,h;
 vector<float> z;
 vector<V> n;
 vector<int> mat;
 Raster(Cam cam):cam(cam),w(cam.w),h(cam.h),z(w*h,1e3f){}
 template<bool full=true>void draw(Shop const& model){
  vector<V> q(model.v.size());
  if constexpr(full){n.resize(w*h);mat.resize(w*h);}
  for(unsigned i=0;i<q.size();i++){q[i]=cam.project(model.v[i].p)-V(.5f,.5f,0);if(!cam.flat)q[i].z=1/q[i].z;}
  for(Face t:model.faces){
   V a=q[t.a],b=q[t.b],c=q[t.c];
   int x0=max(0,int(ceilf(min(a.x,min(b.x,c.x))))),x1=min(w-1,int(floorf(max(a.x,max(b.x,c.x)))));
   int y0=max(0,int(ceilf(min(a.y,min(b.y,c.y))))),y1=min(h-1,int(floorf(max(a.y,max(b.y,c.y)))));
   if(x0>x1||y0>y1)continue;
   V dx=b-a,dy=c-a;
   float det=dx.x*dy.y-dx.y*dy.x;if(abs(det)<1e-7f)continue;
   float ux=dy.y/det,uy=-dy.x/det,vx=-dx.y/det,vy=dx.x/det;
   for(int y=y0;y<=y1;y++){
    float u=(x0-a.x)*ux+(y-a.y)*uy,v=(x0-a.x)*vx+(y-a.y)*vy;
    int idx=y*w+x0;
    for(int x=x0;x<=x1;x++,u+=ux,v+=vx,idx++){
     if(u<-.00001f||v<-.00001f||u+v>1.00001f)continue;
     float depth=a.z+dx.z*u+dy.z*v;if(!cam.flat)depth=1/depth;if(depth>=z[idx]||depth<0)continue;
     z[idx]=depth;
     if constexpr(full){
      float bu=cam.flat?u:u*b.z*depth,bv=cam.flat?v:v*c.z*depth;
      n[idx]=unit(model.v[t.a].n*(1-bu-bv)+model.v[t.b].n*bu+model.v[t.c].n*bv);
      mat[idx]=t.mat;
     }
    }
   }
  }
 }
 float light(V p,float bias=.012f,float size=2.5f)const{
  V a=cam.project(p);float t=0;
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   int x=clamp(int(a.x+i*size),0,w-1),y=clamp(int(a.y+j*size),0,h-1);
   t+=step(-2*bias,0,z[y*w+x]-a.z);
  }
  return t/9;
 }
 float occlusion(int x,int y,V N,float extent=.25f)const{
  float d=z[x+y*w],size=extent/(cam.meters),o=0;
  const static array<V,14> arms=[](){array<V,14> a;for(int j=0;j<14;j++)a[j]=dir(j*2.4f)*(.06f+.92f*sq((j+1)/14.f));return a;}();
  V n={dot(N,cam.r),-dot(N,cam.u),dot(N,cam.d)};
  for(auto v:arms){
   int i=int(x+v.x*size+.5f),j=int(y+v.y*size+.5f);if(unsigned(i)>=unsigned(w)||unsigned(j)>=unsigned(h))continue;
   V dp={(i-x)*cam.meters,(j-y)*cam.meters,z[j*w+i]-d};float s=len2(dp);
   if(s>sq(extent*1.42f))continue;
   o+=max(0.f,dot(n,dp)*invs(s)-.08f)*sat(1-s/sq(extent*1.42f));
  }
  return max(.15f,1-o*.145f);
 }
};
