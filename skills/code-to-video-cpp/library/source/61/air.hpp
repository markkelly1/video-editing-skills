#pragma once
#include "cast.hpp"
// Analytic media at world-space points, integrated into a camera frustum.
// Radiance and transmittance are retained at each depth. The final surface
// reads a trilinear value at its actual intersection, including thin occluders.
namespace air{
struct Noise{
 static constexpr int n=64;
 float d[n*n*n];
 Noise(){for(int i=0;i<n*n*n;i++)d[i]=randpm(i,17);}
 float operator()(float x,float y,float z)const{
  int i=floorf(x),j=floorf(y),k=floorf(z);
  float a=smooth(x-i),b=smooth(y-j),c=smooth(z-k);
  auto l=[&](int j,int k){auto p=d+((k&63)*64+(j&63))*64;return mix(p[i&63],p[(i+1)&63],a);};
  return mix(mix(l(j,k),l(j+1,k),b),mix(l(j,k+1),l(j+1,k+1),b),c);
 }
 float operator()(V v)const{return (*this)(v.x,v.y,v.z);}
 float billow(V p)const{
   float a=(*this)(p);
   p=p*2.09f+V(a*.66f,.4f,3.81f);
   float b=(*this)(p.z,p.x,p.y);
   p=p*2.13f+V(-.57f*b,.67f,1.5f);
   float c=(*this)(p.y,p.z,p.x);
   return (.61f*a+.31f*b+.19f*c+.08f*(*this)(p*2.28f));
 }
};
inline Noise noise3;
struct Haze{
 V c;
 float T=1;
 friend Haze mix(Haze a,Haze b,float t){return {::mix(a.c,b.c,t),::mix(a.T,b.T,t)};}
};
struct Mist{
 Film&s;
 int nx,ny,nz;
 float near,far,step;
 vector<Haze> grid;
 Mist(Film&s,float start,float finish,int depth=72,float pitch=3.5f):s(s),nx(int(s.w/pitch)+2),ny(int(s.h/pitch)+2),nz(depth),near(start),far(finish),step((far-near)/(nz-1)),grid(nx*ny*nz){}
 V ray(float x,float y){return s.ray(x*s.W/(nx-1),y*s.H/(ny-1));}
 template<class Density> void transport(Density field){
  V eye=s.cam.f.p;
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   Haze *path=grid.data()+(j*nx+i)*nz;Haze sum{};
   V d=ray(i,j),p=eye+d*(near+.5f*step),q=d*step;
   float thickness=len(q);
   for(int k=1;k<nz;k++){
    if(sum.T>.003f){
     Haze sample=field(p,d,near+(k-.5f)*step);
     if(sample.T>0){
      float opacity=sum.T*(1-expf(-sample.T*thickness));
      sum.c+=sample.c*opacity;sum.T-=opacity;
     }
    }
    path[k]=sum;p+=q;
   }
  }
 }
 Haze at(float x,float y,float depth)const{
  x=x*(nx-1)/s.w;y=y*(ny-1)/s.h;
  float a=clamp((depth-near)/step,0.f,nz-1.0001f);
  int i=int(x),j=int(y),k=int(a);x-=i;y-=j;a-=k;
  auto val=[&](int i,int j){auto p=grid.data()+(j*nx+i)*nz+k;return mix(p[0],p[1],a);};
  return mix(mix(val(i,j),val(i+1,j),x),mix(val(i,j+1),val(i+1,j+1),x),y);
 }
 void print(){
  for(int j=0,l=0;j<s.h;j++)for(int i=0;i<s.w;i++,l++){
   auto a=at(i+.5f,j+.5f,1/max(.0000001f,s.z[l]));
   s.color[l]=s.color[l]*a.T+a.c;
  }
 }
};
inline void grade(Film&s,V tint,float vignette=.56f,float grain=2.4f,float toe=6){
 for(int y=0,l=0;y<s.h;y++)for(int x=0;x<s.w;x++,l++){
  float f=1-vignette*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
  V p=s.color[l]*tint*f;
  auto curve=[&](float x){float k=pos(x-toe-206);return min(206.f,x-toe)+50*k/(45+k);};
  s.color[l]=V(curve(p.x),curve(p.y),curve(p.z))+grey(randpm(l,int(s.t*143))*grain);
 }
}
}
