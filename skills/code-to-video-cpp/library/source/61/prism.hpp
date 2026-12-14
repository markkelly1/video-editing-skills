#pragma once
#include "air.hpp"
namespace turbo {
using namespace air;
using namespace cast;
constexpr V cyan=rgb(0x0c8e99),marine=rgb(0x112c44),black=rgb(0x121827),whitecoat=rgb(0xe5e4d5),ash=rgb(0x798999),nickel=rgb(0xb6b3a8),brass=rgb(0xbe812e),grape=rgb(0x672a3b),heat=rgb(0xfd5724),sunny=rgb(0xffbe35),leather=rgb(0x96401c);
inline float advance(float t){return 1203*t+6631*t*t*t;}
inline Frame nozzle(float t){
 float aim=.829f;
 return pose(V(-1157,1331,526)-yaw(Z,aim)*advance(t),aim,.027f);
}
inline V sky(V ray){
 float y=ray.y;
 float x=ray.x;
 V plane=mix(V(255,198,144),V(83,129,178),S(-.032,.233,y));
 float veil=(fBm2(x*19,y*93,14)+.42f*fBm2(41*x,y*183,8))*.25f;
 plane+=V(52,36,25)*veil;
 float dist=sq(x-.208f)+sq(y-.062f);
 return plane+V(263,127,45)*expf(-dist*126)+V(327,305,239)*S(.00023f,.00018f,dist);
}
struct Image {
 struct Cell {
  V c;float a=0,z=0;
  friend Cell mix(Cell n,Cell m,float k){return {::mix(n.c,m.c,k),::mix(n.a,m.a,k),::mix(n.z,m.z,k)};}
 };
 Film&s;vector<Cell> layer;
 Image(Film&s):s(s),layer(s.w*s.h){}
 template<typename Shade>void shoot(bool apron,Shade shade){
  s.raster<false>();
  auto sample=[&](Hit h){return h.t<0?Cell{}:Cell{shade(s.surface(h)),1,h.depth};};
  for(int y=0,l=0;y<s.h;y++)for(int x=0;x<s.w;x++,l++){
   int i=(y*s.W+x)*s.ss;Hit a=s.hits[i],b=s.hits[i+1],c=s.hits[i+s.W],d=s.hits[i+s.W+1];
   Cell v;
   if(a.t==b.t&&a.t==c.t&&a.t==d.t){
    v=sample({(a.depth+d.depth)*.5f,(a.u+d.u)*.5f,(a.v+d.v)*.5f,a.t});
   }else{
    v=mix(mix(sample(a),sample(b),.5f),mix(sample(c),sample(d),.5f),.5f);
    v.z=max(max(a.depth,b.depth),max(c.depth,d.depth));
   }
   if(apron&&v.a<1){
     V r=s.ray((x+.5f)*s.ss,(y+.5f)*s.ss);
     v.c+=sky(r)*(1-v.a);v.a=1;
   }
   layer[l]=v;
  }
 }
 Cell at(float x,float y)const{
   x=clamp(x,0.f,s.w-1.01f);y=clamp(y,0.f,s.h-1.01f);int l=int(x)+s.w*int(y);
   x=frac(x);y=frac(y);
   return mix(mix(layer[l],layer[l+1],x),mix(layer[l+s.w],layer[l+s.w+1],x),y);
 }
};
// First-order ray bending. Differentiate the weighted integral of the index
// perturbation with respect to image angle. A sample at distance z affects a
// receiver at D in proportion to (D-z)/D, and occupies angle dx/z.
struct Exhaust{
 static constexpr float d1=6880,d2=14500,d3=35300;
 Film&s;int nx,ny;Frame exit;
 vector<V> phase,dx,dy;
 float amount,convection;
 Exhaust(Film&s):s(s),nx(s.w/3+4),ny(s.h/2+4),exit(nozzle(s.t)),phase(nx*ny),dx(nx*ny),dy(nx*ny){
   amount=(.017f+1.286f*window(.073f,.492f,.649f,.937f,s.t));
   convection=9865*s.t+advance(s.t)*.16f;
   integrate();
 }
 float index(V p)const{
   float downstream=p.z;
   if(downstream<0||downstream>8441)return 0;
   float r=463+.146f*downstream;
   float h=p.y+downstream*.061f+266.f;
   float radial2=(sq(p.x)+sq(h))/sq(r);
   if(radial2>1.82f)return 0;
   float q=(downstream-convection)*.00221f;
   float rolling=noise3(q*.77f,p.x*.002f,p.y*.0031f+s.t*3);
   float turb=noise3(p.x*.0037f,h*.0173f+rolling*.81f,q);
   float fine=noise3(h*.0393f+.49f*turb,downstream*.0041f-.0034f*convection,p.x*.005f);
   float core=expf(-radial2*1.22f);
   float gate=S(281,12,h)*S(0,365,downstream)*S(8400,3849,downstream)*S(1.82,.75,radial2);
   float fold=g(h,-132+38*rolling+26*sn(q),83.f);
   float density=core*(.579f+.177f*rolling+.292f*turb+.19f*fine+.92f*fold);
   return -amount*.00499f*gate*density;
 }
 void integrate(){
   V origin=exit.inverse(s.cam.f.p);
   float ds=79.f,start=2620;
   float sx=s.W/float(nx-3),sy=s.H/float(ny-3);
   for(int j=0,l=0;j<ny;j++)for(int i=0;i<nx;i++,l++){
    V dir=s.ray(sx*(i-1),sy*(j-1));
    V local(dot(dir,exit.x),dot(dir,exit.y),dot(dir,exit.z));
    V p=origin+local*(start+.5f*ds),sum;
    float step=ds*len(dir);
    for(int k=0;k<119;k++){
      float z=start+ds*(.5f+k);
      float n=index(p);p+=local*ds;
      if(n){
       float w=1/z;
       sum+=V(pos(w-1/d1),pos(w-1/d2),pos(w-1/d3))*(step*n);
      }
    }
    phase[l]=sum;
   }
   float f=s.cam.lens/s.ss;
   for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){
    int l=j*nx+i;
    dx[l]=(phase[l+1]-phase[l-1])*(.5f*sq(f)*s.ss/sx);
    dy[l]=(phase[l+nx]-phase[l-nx])*(.5f*sq(f)*s.ss/sy);
   }
 }
 void develop(const Image& apron,const Image& carts,const Image& plane){
  s.color.resize(s.w*s.h);s.z.resize(s.w*s.h);
  for(int y=0,l=0;y<s.h;y++)for(int x=0;x<s.w;x++,l++){
    float a=(x+.5f)*(nx-3)/s.w+1,b=(y+.5f)*(ny-3)/s.h+1;
    int i=int(a)+nx*int(b);a=frac(a);b=frac(b);
    auto bend=[&](const vector<V>&m){return mix(mix(m[i],m[i+1],a),mix(m[i+nx],m[i+nx+1],a),b);};
    auto sample=[&](V deflection,float q){
     if(q>1/d1)return deflection.x*S(1/3158.f,1/d1,q);
     if(q>1/d2)return mix(deflection.y,deflection.x,lin(1/d2,1/d1,q));
     return mix(deflection.z,deflection.y,lin(1/d3,1/d2,q));
    };
    V h=bend(dx),v=bend(dy);
    V dh=mix(dx[i+nx]-dx[i],dx[i+nx+1]-dx[i+1],a)*.193f;
    V dv=mix(dy[i+nx]-dy[i],dy[i+nx+1]-dy[i+1],a)*.193f;
    float bound=s.control?0.f:S(0,.041f,min(x,s.w-1-x)/float(s.w))*S(0,.042f,min(y,s.h-1-y)/float(s.h));
    auto pixel=[&](const Image& im,float q){
     float u=sample(h,q)*bound,w=sample(v,q)*bound;
     float lim=s.w*.122f;
     float xx=x+u/sqrt(1+sq(u/lim)),yy=y+w/sqrt(1+sq(w/lim));
     auto current=im.at(xx,yy);
     float du=sample(dh,q)*bound,dv2=sample(dv,q)*bound;
     if(abs(du)+abs(dv2)<.46f)return current;
     // A vertical three-point quadrature suppresses aliasing where the
     // image folds several distant strips into the same pixel.
     return mix(current,mix(im.at(xx-du,yy-dv2),im.at(xx+du,yy+dv2),.5f),.583f);
    };
    auto far=pixel(apron,apron.layer[l].z),mid=pixel(carts,1/d2),front=plane.layer[l];
    s.color[l]=front.c+(mid.c+far.c*(1-mid.a))*(1-front.a);
    s.z[l]=front.a>.38f?front.z:mid.a>.38f?mid.z:far.z;
  }
 }
};
}
