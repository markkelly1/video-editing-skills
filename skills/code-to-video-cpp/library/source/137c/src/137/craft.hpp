#pragma once
#include "studio.hpp"
#include "lens.hpp"
// Everything emitted by a Rig lives in its own moving coordinate frame.
struct Rig{
 Stage& d; V centre;M axes;
 V P(V p)const{return centre+axes*p;}
 V local(V p)const{return axes.inv(p-centre);}
 Rig frame(V p,M b={})const{return {d,P(p),axes*b};}
 void egg(int m,V p,V rad,V c,M rot={},int n=32){
   d.ell(m,P(p),rad,c,axes*rot,n);
 }
 template<class F>void stroke(int m,int seg,F path,V colour,float width,float end=-1,int sides=8){
   d.tube(m,seg,sides,[&](float u){return P(path(u));},colour,width,end,axes.z);
 }
 template<class F,class G>void sculpt(int m,int seg,F path,G thick,V colour,int sides=12){
   d.loft(m,seg,sides,[&](float u){return Vertex{P(path(u)),colour,thick(u)};},axes.z);
 }
 template<class F>void patch(int m,int nu,int nv,F fn,bool wrap=false){
   d.grid(m,nu,nv,[&](float u,float v){
     Vertex a=fn(u,v);
     return Vertex{P(a.p),a.col,a.uv,axes*a.n};
   },wrap);
 }
 void ballEye(V c,float width,float height,float depth,V target,float close,float slant,V skin,V ink,float dilation=.577f,float squeeze=0){
   V radii={width,height,depth};
   Rig eye=frame(c,rz(slant));
   M sight=orient(eye.local(target));
   auto y=[&](float x,float v){
     float h=sqrtf(max(0.f,1-x*x));
     float top=mix(.919f-.16f*squeeze,.094f,close);
     float bottom=mix(-.865f+.35f*squeeze,.099f,close);
     return h*mix(bottom,top,v);
   };
   auto globe=[&](float x,float b){return V{x,b,sqrtf(max(.00001f,1-x*x-b*b))};};
   if(close<.989f)eye.patch(EYE,56,34,[&](float u,float v){
      float x=2*u-1;
      V n=globe(x,y(x,v));
      V g=sight.inv(n);
      g.x/=dilation;g.y/=dilation;
      V N=norm(V{n.x/width,n.y/height,n.z/depth});
      return Vertex{radii*n,{u,v,0},g,N};
   });
   for(int k:{0,1}){
     eye.patch(SKIN,56,19,[&](float u,float v){
       float x=2*u-1;
       float b=mix(y(x,k),(k?1:-1)*sqrtf(max(0.f,1-x*x)),v);
       V n=globe(x,b),p=n*radii*(1.018f+.076f*sinf(pi*v));
       return Vertex{p,skin*(.94f+.06f*v),p};
     });
     eye.sculpt(k?INK:SKIN,48,[&](float u){
       float x=sinf((u-.5f)*pi);
       return globe(x,y(x,k))*radii*1.018f;
     },[&](float u){return gray(width*(.011f+.041f*sinf(pi*u)));},k?ink:skin);
   }
 }
};
V irisPaint(V n,V eye,V coverage,V uv,V edge,V mid,V iris,float exposure=1){
 V R=reflect(-eye,n);
 float r=sqrtf(uv.x*uv.x+uv.y*uv.y);
 float mask=s(1.f,.949f,r)*s(-.05f,.4f,uv.z);
 float light=s(.51f,-.74f,uv.y);
 float fibers=noise2(uv.x*37,uv.y*37);
 V ring=mix(mid,iris,light+.13f*fibers);
 ring=mix(ring,edge,s(.84f,.995f,r));
 ring=mix(ring,edge*.69f,s(.665f,.611f,r));
 V sclera=mix(rgb(0xfffae6),rgb(0xe69274),.51f*pow4(abs(coverage.x-.5f)*2));
 V c=mix(sclera,ring,mask);
 float shadow=1-.36f*s(.55f,.98f,coverage.y)-.12f*s(.26f,0,coverage.y);
 float glint=s(.053f,.029f,len2(R-norm(V{-.362f,.495f,1})));
 float pin=s(.012f,.005f,len2(R-norm(V{.028f,.609f,1})));
 return c*shadow*exposure+V{238,251,255}*(glint+.687f*pin+.148f*s(.37f,.77f,R.y));
}
float arch(float f,float a,float b){float u=sat((f-a)/(b-a));return 4*u*(1-u);}
float wind(float f,float a,float duration,float freq){
 float u=max(0.f,f-a);return sinf(freq*u)*expf(-u/duration);
}
