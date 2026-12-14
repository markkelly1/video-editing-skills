// A seat beside the window. x follows the line, z points out of the train. Linear light in metres.
#pragma once
#include "film.hpp"

constexpr V cream{1,.673f,.367f}, sun{1.07f,.865f,.62f}, sky{.413f,.648f,.865f};
constexpr float speed=21.8f, pane=.004f,gap=.0095f,indexGlass=1.514f;
constexpr float lake=-21.9f, portal=46.f, endPortal=93.7f;
V reflectPoint(V p,float z){return {p.x,p.y,2*z-p.z};}
void aim(Frame &b,V origin,V target,float lens){
 b.eye=origin;b.dir=norm(target-origin);
 b.rt=norm(cross(Y,b.dir));b.up=cross(b.dir,b.rt);
 b.cx=.5f*b.w;b.cy=.5f*b.h;b.focal=b.w*lens;
}
void mirror(Frame &b,Frame &c,float z){
 b.eye=reflectPoint(c.eye,z);b.dir=reflectPoint(c.dir,0);
 b.rt=reflectPoint(c.rt,0);b.up=reflectPoint(c.up,0);
 b.cx=c.cx;b.cy=c.cy;b.focal=c.focal;
}
inline float max3(V r){return max(r.x,max(r.y,r.z));}
inline float red(float t){return (t-.5f)*2;}
struct Glass{
 V eye,d,h;
 float cosIn,cosGlass,tangent,F,ratio,transmit;
 Glass(V p,V r):eye(p),d(r){
  h=eye-d*(eye.z/d.z);
  cosIn=d.z/len(d);
  cosGlass=sqrtf(1-(1-cosIn*cosIn)/sq(indexGlass));
  ratio=cosIn/(indexGlass*cosGlass);
  float s=(cosIn-indexGlass*cosGlass)/(cosIn+indexGlass*cosGlass);
  float pPol=(indexGlass*cosIn-cosGlass)/(indexGlass*cosIn+cosGlass);
  F=.5f*(s*s+pPol*pPol);
  transmit=sq(sq(1-F));
  tangent=d.x/d.z;
 }
 // The air-equivalent distance along the normal through a pane is thickness times tan(r)/tan(i).
 // One reflected view supplies the adjacent back interface. The second pane gets its own camera.
 V reflected(const Frame &a,const Frame &b,float x,float y)const{
  int k=int(y)*a.w+int(x);
  auto offset=[&](const Frame &v,float dep){
   V w={d.x*dep/d.z,d.y*dep/d.z,0};
   float D=v.depth[k]+dot(w,v.dir);
   V d1={dot(v.rt,w)*v.focal,-dot(v.up,w)*v.focal,dot(w,v.dir)};
   float sx=x+(d1.x-(x-v.cx)*d1.z)/max(.002f,D);
   float sy=y+(d1.y-(y-v.cy)*d1.z)/max(.002f,D);
   return v.sample(sx,sy);
  };
  float s=sq(1-F);
  float plane=2*pane*ratio;
  float correction=2*pane*(ratio-1/indexGlass);
  V inner=a.c[k]+offset(a,plane)*s;
  V outer=offset(b,correction)+offset(b,plane+correction)*s;
  return F*(inner+outer*V(.871,.954,.934)*(s*s));
 }
};
