#pragma once
#include "stage.hpp"
#include <utility>
#include <initializer_list>
#include <tuple>
inline V tint(int c,float f=1){return rgb(c)*f;}
inline float sqr(float a){return a*a;}
inline float inc(float a,float b,float x){return sat((x-a)/(b-a));}
inline V v(float a,float b,float c=0){return {a,b,c};}
inline V xz(float a){return {cosf(a),0,sinf(a)};}
inline V xy(float a){return {cosf(a),sinf(a),0};}
inline float mag(V p){return sqrtf(max(0.f,len2(p)));}
constexpr V O{};
inline float turn(float u){return (.5f-.5f*cosf(pi*sat(u)));}
inline float spring(float t,float rate,float hz){return expf(-rate*max(0.f,t))*sinf(max(t,0.f)*hz);}
inline V one(V d){return {1.f/d.x,1.f/d.y,1.f/d.z};}
inline V mix3(V a,V b,V c,float t){return mix(mix(a,b,2*t),mix(b,c,2*t-1),float(t>=.5f));}
inline V max3(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline V min3(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V saturate(V p){return {sat(p.x),sat(p.y),sat(p.z)};}
inline V sign3(V p){return {copysignf(1,p.x),copysignf(1,p.y),copysignf(1,p.z)};}
struct Rig{
 Stage& d;
 V p{};
 M r{};
 V operator()(V x=O) const{return p+r*x;}
 Rig at(V q,M t={})const{return {d,(*this)(q),r*t};}
 void tri(int m,V a,V b,V c,V color,V n={}){
   int i=d.verts.size();if(len2(n)<1e-9f)n=norm(cross(b-a,c-a));
   for(V x:{a,b,c})d.verts.push_back({(*this)(x),color,x,r*n});
   d.faces.push_back({i,i+1,i+2,m});
 }
 void quad(int m,V a,V b,V c,V e,V color,V n={}){
   int i=d.verts.size();if(len2(n)<1e-9f)n=norm(cross(b-a,c-a));
   for(V x:{a,b,c,e})d.verts.push_back({(*this)(x),color,x,r*n});
   d.faces.push_back({i,i+1,i+2,m});d.faces.push_back({i,i+2,i+3,m});
 }
 // Six charts with a common fillet, shared radius at corner intersections.
 void box(int m,V p,V dim,V col,float fil=0,M rot={}) const{
    Rig g=at(p,rot);V rad=dim*.5f;
    float radMin=min({rad.x,rad.y,rad.z});fil=min(fil,.999f*radMin);
    for(M B : {M{},M{Y,Z,X},M{Z,X,Y}})for(float sign:{-1.f,1.f}){
      V a=B.x,b=B.y,c=B.z*sign;
      V ext=rad-gray(fil);
      if(fil<1e-6f){V x=a*rad,y=b*rad,z=c*rad;g.quad(m,z-x-y,z+x-y,z+x+y,z-x+y,col,c);continue;}
      d.grid(m,3,3,[&](float u,float w){
         float x=2*u-1,y=2*w-1;
         V q=(a*copysignf(1,x)+b*copysignf(1,y)+c)*ext;
         V n=norm(c+a*(abs(x)>.9f?x:0)+b*(abs(y)>.9f?y:0));
         q+=n*fil;
         return Vertex{g(q),col,q,g.r*n};
      });
    }
 }
 void orb(int m,V c,V rad,V col,int seg=18,float rough=0,M rot={})const{d.ell(m,(*this)(c),rad,col,r*rot,seg,rough);}
 void sweep(int m,V c,V u,V w,float rad,float thick,V col,int res=48,int side=8) const{
   d.ring(m,(*this)(c),r*M{u,w,cross(u,w)},rad,thick,col,res,side);
 }
 void cyl(int m,V a,V b,float rad,V col,int seg=24,float end=-1,bool cap=true,float bevel=0) const{
   if(end<0)end=rad;
   V D=b-a;float L=len(D);
   if(L<1e-6f)return;
   M R=orient(D);Rig g=at(a,R);
   float s=min({bevel,L*.45f,rad*.75f,end*.75f});
   d.grid(m,seg,s>0?3:1,[&](float u,float w){
     float l=w<.15f?0:w<.5f?s:w<.85f?L-s:L;
     float h=w<.15f?rad-s:w<.5f?rad:w<.85f?end:end-s;
     V q=xy(tau*u),pt=q*h+Z*l;
     V n=norm(q+Z*((rad-end)/L+(s==0?0:w<.15f?-1:w>.85f?1:0)));
     return Vertex{g(pt),col,pt,g.r*n};
   },true);
   if(cap)for(int i=0;i<seg;i++){
     V q=xy(tau*i/seg),t=xy(tau*(i+1)/seg);
     g.tri(m,O,q*(rad-s),t*(rad-s),col,-Z);
     g.tri(m,Z*L,q*(end-s)+Z*L,t*(end-s)+Z*L,col,Z);
   }
 }
 void rod(int m,V a,V b,float rad,V c,int n=12) const{cyl(m,a,b,rad,c,n,-1,true);}
 void beam(int m,V a,V b,float width,float deep,V col,V normal=Z,float bevel=0) const{
   V A=norm(b-a),B=norm(cross(normal,A));if(len2(B)<.5f)B=orient(A).y;
   box(m,(a+b)*.5f,{len(b-a),width,deep},col,bevel,M{A,B,cross(A,B)});
 }
 void bolt(V pos,float radius,V shade=rgb(0xd8dbd3),V axis=Z)const{
    Rig g=at(pos,orient(axis));
    g.cyl(GRAPHITE,O,Z*(radius*.23f),radius*1.26f,rgb(0x242838),12);
    g.cyl(STEEL,Z*(radius*.21f),Z*(radius*.85f),radius,shade,6,-1,true,radius*.14f);
    g.cyl(GRAPHITE,Z*(radius*.89f),Z*(radius*.86f),radius*.44f,rgb(0x242535),6);
 }
 void lathe(int m,V c,vector<pair<float,float>> shape,V color,int N=60)const{
   int k=shape.size()-1;
   d.grid(m,N,k,[&](float u,float w){
     int j=int(k*w+.5f);
     V q=xz(tau*u)*max(.00001f,shape[j].first)+Y*shape[j].second;
     return Vertex{(*this)(c+q),color,q};
   },true,false);
 }
 template<class F>void hose(int m,int n,int side,F path,float t,V col,V up=Z,float end=-1)const{
   d.tube(m,n,side,[&](float u){return (*this)(path(u));},col,t,end,r*up);
 }
 template<class F>void ribbon(int m,int n,int side,F path,V col,V up=Z)const{
   d.loft(m,n,side,[&](float u){auto [pt,diam]=path(u);return Vertex{(*this)(pt),col,diam};},r*up);
 }
};
inline void pane(Stage& d){
 d.raster<true>();d.raster<false>();d.resolve(false);d.later=d.faces.size();
}
