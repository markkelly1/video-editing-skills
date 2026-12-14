#pragma once
#include "atelier.hpp"
#include <numeric>
namespace ray {
struct Bounds{
 V lo{1e10f,1e10f,1e10f},hi{-1e10f,-1e10f,-1e10f};
 void add(V p){
  lo.x=min(lo.x,p.x);lo.y=min(lo.y,p.y);lo.z=min(lo.z,p.z);
  hi.x=max(hi.x,p.x);hi.y=max(hi.y,p.y);hi.z=max(hi.z,p.z);
 }
 bool intersects(V origin,V inv,float distance)const{
  V a=(lo-origin)*inv,b=(hi-origin)*inv;
  float near=max(max(min(a.x,b.x),min(a.y,b.y)),min(a.z,b.z));
  float far=min(min(max(a.x,b.x),max(a.y,b.y)),max(a.z,b.z));
  return max(0.f,near)<=min(distance,far);
 }
};
struct Prim{V a,u,v,centre;int index;};
struct Node{Bounds b;int first=0,count=0,child=0,axis=0;};
struct Hit{float t=1e7f,u=0,v=0;int index=-1;};
struct World{
 const Studio&s;vector<Node> nodes;vector<Prim> polys;
 World(const Studio& studio,int n=-1):s(studio){
  n=n<0?int(s.tri.size()):n;
  polys.reserve(n);
  for(int i=0;i<n;i++){
   auto [a,b,c,m]=s.tri[i];
   V p=s.verts[a].p,q=s.verts[b].p,r=s.verts[c].p;
   if(dot2(cross(q-p,r-p))<1e-11f)continue;
   polys.push_back({p,q-p,r-p,(p+q+r)/3,i});
  }
  nodes.reserve(polys.size());nodes.resize(1);build(0,0,polys.size(),0);
 }
 void build(int me,int start,int end,int depth){
  Bounds b,c;
  for(int i=start;i<end;i++){
   const Prim&p=polys[i];
   b.add(p.a);b.add(p.a+p.u);b.add(p.a+p.v);c.add(p.centre);
  }
  nodes[me].b=b;
  if(end-start<8||depth>35){
   nodes[me].first=start;nodes[me].count=end-start;return;
  }
  V d=c.hi-c.lo;int axis=d.x>d.y?0:1;if(d.z>max(d.x,d.y))axis=2;
  auto coordinate=[&](V a){return axis==0?a.x:axis==1?a.y:a.z;};
  float mid=(coordinate(c.hi)+coordinate(c.lo))*.5f;
  int q=std::partition(polys.begin()+start,polys.begin()+end,[&](const Prim&p){return coordinate(p.centre)<mid;})-polys.begin();
  if(q<=start||q>=end)q=(start+end)/2;
  int k=nodes.size();nodes[me].child=k;nodes[me].axis=axis;nodes.resize(k+2);
  build(k,start,q,depth+1);build(k+1,q,end,depth+1);
 }
 Hit hit(V o,V d)const{
  Hit result;
  int stack[64];stack[0]=0;int n=1;
  auto inv=[](float x){return 1/(abs(x)<1e-9f?1e-9f:x);};
  V id(inv(d.x),inv(d.y),inv(d.z));
  while(n){
   const Node& node=nodes[stack[--n]];
   if(!node.b.intersects(o,id,result.t))continue;
   if(node.child){
    bool reverse=(node.axis==0?d.x:node.axis==1?d.y:d.z)<0;
    stack[n++]=node.child+!reverse;stack[n++]=node.child+reverse;continue;
   }
   for(int j=0;j<node.count;j++){
    const Prim&p=polys[node.first+j];
    V v=cross(d,p.v);
    float det=dot(p.u,v);if(abs(det)<1e-10f)continue;
    V h=o-p.a;float u=dot(h,v)/det;if(u<0||u>1)continue;
    V a=cross(h,p.u);
    float w=dot(d,a)/det;if(w<0||u+w>1)continue;
    float t=dot(p.v,a)/det;
    if(t>.021f&&t<result.t)result={t,u,w,p.index};
   }
  }
  return result;
 }
 Surface surface(V o,V d,Hit h)const{
  Tri tr=s.tri[h.index];auto&a=s.verts[tr.a];auto&b=s.verts[tr.b];auto&c=s.verts[tr.c];
  float i=1-h.u-h.v,j=h.u,k=h.v;
  V n=unit(a.n*i+b.n*j+c.n*k);if(dot(n,d)>0)n=-n;
  return {o+d*h.t,n,a.c*i+b.c*j+c.c*k,-d,a.u*i+b.u*j+c.u*k,a.v*i+b.v*j+c.v*k,tr.mat};
 }
};
}
