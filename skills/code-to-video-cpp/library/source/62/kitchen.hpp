#pragma once
#include "optics.hpp"
// Four sets on the restaurant pass. Light banks, silverware and spun forms
// share a common scale in millimetres. No environmental image maps.
namespace kitchen{
struct Counter{
 Lens& s;
 float f;
 V brass=rgb(0xe6ac51),steel=rgb(0xacbabe),soot=rgb(0x242029),ivory=rgb(0xfff8e4),tea=rgb(0x219287);
 V cool={.47f,.68f,1},warm={1,.64f,.31f};
 Counter(Lens&s):s(s),f(s.f){}
 void hoop(V p,float r,float h,V col,Material m,int n=84,int l=8){
   s.tube(n,l,m,col,[&](float u){return p+V(r*cs(u*tau),0,r*sn(u*tau));},h,Y);
 }
 void drum(V p,float rad,float h,V col,Material m,int n=91){
   s.tube(3,n,m,col,[&](float u){return p-Y*(u*h);},rad,X);
   for(float v:{0.f,1.f})s.grid(n,2,m,[&](float a,float t){
     V q=p+V(cs(a*tau)*t*rad,-h*v,sn(a*tau)*t*rad);return Point(q,col,q.x,q.z);
   },true);
 }
 template<class Fn>void lathe(V p,int n,int h,V c,Material m,Fn fn){
   s.grid(n,h,m,[&](float u,float v){
    V r=fn(v);return Point(p+V(r.x*cs(tau*u),r.y,r.x*sn(tau*u)),c,u*tau*r.x,v*100);
   },true);
 }
 V softbox(V n,V v,V c,float rough=.03f,float brushed=0)const{
   V r=reflect(v,n);
   float a=atan2f(r.x,r.z),fres=high(1-sat(dot(v,n)));
   float rail=g(r.y,-.29f,.064f+rough)*(.64f+.36f*cs(3*a));
   float wall=S(.23f+rough,.053f,abs(sin(a-.68f)))*g(r.y,.27f,.56f);
   float bank=window(.48f-rough,.59f,.81f,.92f+rough,r.y)*(.94f+.07f*cs(4*a));
   float strip=g(r.x,-.72f,.064f+rough)*g(r.y,.14f,.39f);
   float spot=p32(sat(dot(r,unit(V(-.52f,.39f,-.54f)))));
   V env=cool*(.053f+.14f*r.y+.42f*rail+.77f*strip)+warm*(.023f+wall*2.7f+spot*3.4f)+K*(bank*1.7f);
   return (env+K*.037f)*(albedo(c)*(.89f-.42f*fres)+.61f*K*fres+K*.081f)*(1+.132f*brushed);
 }
 void plate(V p,float radius,V c,bool gilt=true){
   lathe(p,128,37,c,BOWL,[&](float v){
    float u=v*1.19f;
    return V(radius*(u-.24f*S(.97f,1.19f,u)),radius*(.104f*S(.62f,.98f,u)-.032f*S(.99f,1.1f,u)));
   });
   if(gilt){
    hoop(p+Y*(.103f*radius),radius*.984f,radius*.0061f,brass,METAL);
    hoop(p+Y*(.091f*radius),radius*.907f,radius*.0027f,brass,METAL);
   }
 }
};
}
