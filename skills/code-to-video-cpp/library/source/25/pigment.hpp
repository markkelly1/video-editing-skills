#pragma once
#include "mark.hpp"
// Project the 3D brush support before shading it in local coordinates.
// Occlusion always follows reciprocal camera depth.
struct Paint:Canvas{
 using Canvas::Canvas;
 V key=unit(V(-.44f,.79f,.69f));
 V bounce=rgb(0x54477e);
 float direct=.36f,grain=.104f;
 void reset(){alternate={};}
 V light(V c,V n,float strength=1){
  float k=dot(key,n);float r=direct*strength;
  return c*(1-r*(.36f-.55f*k)) + (bounce*c)*(.12f*r*sq(1-k));
 }
 void plane(V o,V u,V v,V col,U id=0,float power=1,float sheen=0,int slices=1){
  V n=unit(cross(u,v));if(dot(n,eye-o)<0)n=-n;
  V c=light(col,n,power);float a=len(u)*2,b=len(v)*2;
  float s=sn(id+52)*.107f,phase=rnd(id+968)*74;
  grid(slices,slices,[&](float x,float y)->Vert{
   return {o+(2*x-1)*u+(2*y-1)*v,{x*a,y*b,0}};
  },[&](int,V uv,Pixel,float){
   float x=uv.x,y=uv.y+s*x;
   float t=.54f*noise(x*3+phase,y*19)+.37f*noise(x*7,y*79+phase)+.29f*noise(x*22+phase,y*213);
   return c*(1+grain*t)+V(sheen*max(0.f,t));
  });
 }
 void panel(V o,V x,V y,V z,V color,U id=0,int slices=1){
  for(auto e:{array<V,3>{x,y,z},array<V,3>{y,z,x},array<V,3>{z,x,y}}){
   V u=e[0],v=e[1],w=e[2];
   for(float s:{-1.f,1.f})plane(o+w*s,u,v,color,id+=31,1,0,slices);
  }
 }
 void facet(V a,V b,V c,V dye,U id=0,float strength=1){
  V n=unit(cross(b-a,c-a));if(dot(n,eye-a)<0)n=-n;
  V tint=light(dye,n,strength);
  float f=sn(id+32)*.074f;
  tri({a,tint*(1+f)},{b,tint*(1-f)},{c,tint});
 }
 void lump(V o,V a,V b,V c,V dye,U id=0,int slices=25,float strength=1,float shine=0){
  oval(o,a,b,c,slices,[&](V x,V n,float u,float v){
   return light(dye,n,strength)*(1+grain*.68f*(noise(u*8+id,v*39)+.66f*noise(u*33,v*71+id)))+V(shine*q16(sat(dot(n,unit(key+unit(eye-x))))));
  });
 }
 template<class Fn>void stem(Fn path,float r0,float r1,float belly,V dye,int detail=14,int steps=10,float shine=0){
  wire(steps,detail,path,[&](float u){return mix(r0,r1,u)+belly*bell(u);},[&](V x,V n,float u,float v){
   return light(dye,n)*(1+grain*.57f*noise(v*8,u*6))+V(shine*q16(sat(dot(n,unit(key+unit(eye-x))))));
  });
 }
 void link(V a,V b,float r0,float r1,float belly,V dye,int sides=14,int steps=7){
  stem([&](float u){return mix(a,b,u);},r0,r1,belly,dye,sides,steps);
 }
 void rim(V o,V a,V b,float r,V c,float alpha=1,int steps=42,float bias=.00031f){
  stroke(steps,[&](float t){return o+a*cosf(t*TAU)+b*sinf(t*TAU);},r,c,alpha,bias);
 }
 void varnish(float g=.023f){
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int i=x+W*y;float u=float(x)*1024/W,v=float(y)*1024/W;
   float value=g*(sn(i*131)+.28f*sn(31*x)+.34f*sn(871*y)+.58f*noise(u*.162f,v*.317f)+.49f*noise(u*.066f,v*.061f));
   for(int j=0;j<SS;j++)for(int k=0;k<SS;k++)buf[(SS*y+j)*w+SS*x+k].c+=V(value);
  }
 }
};
