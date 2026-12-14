#pragma once
// Based on the local unit 117 loom and the camera, vector and raster in unit 01.
#include "loom.h"
struct Knot{ V p; float w,h; };
struct Shape:Loom{
 // A C1 centreline with orthogonal cross sections and independently animated radii.
 template<class T>void loft(std::initializer_list<Knot> knots,V hint,T mat,int perimeter=28,int subdiv=4,float power=1){
  int pieces=knots.size()-1;
  auto pt=[&](int i){return knots.begin()[clamp(i,0,pieces)];};
  auto sample=[&](float v){
    float a=v*pieces;int j=clamp(int(floorf(a)),0,pieces-1);
    float t=a-j;
    auto c=[&](auto field){
      auto p=field(pt(j-1)),q=field(pt(j)),r=field(pt(j+1)),s=field(pt(j+2));
      return q+(r-p+(p*2-q*5+r*4-s+(q*3-p-r*3+s)*t)*t)*(.5f*t);
    };
    return Knot{c([](Knot n){return n.p;}),max(.0001f,c([](Knot n){return n.w;})),max(.0001f,c([](Knot n){return n.h;}))};
  };
  vector<Basis> frame;
  int n=pieces*subdiv;
  for(int j=0;j<=n;j++){
    float v=float(j)/n;
    auto p=sample(v);
    V tangent=unit(sample(min(1.f,v+.002f)).p-sample(max(0.f,v-.002f)).p);
    V u=unit(cross(hint,tangent));if(len2(u)<.01f)u=orthogonal(tangent);
    frame.push_back({p.p,u*p.h,tangent,cross(tangent,u)*p.w});
  }
  mesh(perimeter,n,[&](float u,float v){
   auto b=frame[int(v*n+.5f)];return b.at(super(cosf(tau*u),power),0,super(sinf(tau*u),power));
  },mat,true);
 }
 void leaf(V a,V b,V c,float width,float fold,Ink ink,int steps=7){
   V axis=unit(c-a),dir=unit(cross(axis,abs(axis.z)>.8f?Y:Z)),up=cross(axis,dir);
   mesh(4,steps,[&](float v,float u){
    float r=width*sinf(u*pi);
    return bz(a,b,c,u)+dir*(r*(2*v-1))+up*(r*fold*(1-abs(2*v-1)));
   },ink);
 }
};
// An improper transform is deliberate. A virtual camera keeps its horizontal axis
// and looks through the back of a surface without re-orthogonalising its view.
template<class F> Camera warp(Camera c,F transform){
 V p=c.b.p,t=transform(p);
 c.b={t,transform(p+c.b.x)-t,transform(p+c.b.y)-t,transform(p+c.b.z)-t};
 return c;
}
V mirror(V p,V point,V n){return p-n*(2*dot(p-point,n));}
