#pragma once
#include "summer.hpp"
// Each drop sweeps a tapered volume during the shutter interval, then tests
// against the painted opaque plate at the same camera and exposure.
void shower(Stage&d){
 float f=d.frame,t=f/24.f;
 float wet=1-s(21,86,f);
 if(wet<=0)return;
 d.faces.clear();d.verts.clear();
 float wind=opening(f);
 for(int i=0;i<2190;i++){
    int seed=i*391;
    float vel=6.7f+4.6f*rnd(seed+1);
    float depth=-10.7f+15.51f*rnd(seed+6);
    float phase=frac(rnd(seed+19)-vel*t*.095f);
    float y=-1.811f+10.5263f*phase;
    float x=bipolar(seed+87)*11.61f;
    float gust=1.839f+3.589f*wind;
    x+=1.831f*t+.613f*sq(t)+.184f*wind*sinf(2*t+seed);
    if(x>11.6f)x-=23.2f;
    float alpha=(.137f+.467f*rnd(seed+3))*s(.001f,.294f,wet-.694f*rnd(seed+47));
    if(alpha<.003f)continue;
    V p={x,y,depth};
    V motion=V{gust+.33f*bipolar(seed+9),-vel,-.576f}*(.0171f+.0137f*rnd(seed+2));
    M b=orient(motion,Z);
    float r=.0029f+.0058f*rnd(seed+53);
    V level=mix(V{154,194,238},V{328,346,351},.271f+.681f*wind+.121f*bipolar(seed+69));
    d.grid(SPECK,5,4,[&](float u,float v){
       V q=b*wheel(u*tau);
       float thickness=(.12f+.84f*s(.0f,.71f,v))*s(1.06f,.764f,v);
       return Vertex{p+motion*v+q*(r*thickness),level,{alpha*thickness,0,0},q};
    },true);
 }
 d.raster<false>();
 for(int y=0;y<d.rh;y++)for(int x=0;x<d.rw;x++){
    auto a=d.samples[y*d.rw+x];
    if(a.i<0)continue;
    int j=y/2*d.w+x/2;
    if(a.w*d.depths[j].z<1)continue;
    const auto &face=d.faces[a.i];
    auto &b=d.verts[face.a],&c=d.verts[face.b],&e=d.verts[face.c];
    float weight=b.uv.x*(1-a.u-a.v)+c.uv.x*a.u+e.uv.x*a.v;
    d.image[j]=mix(d.image[j],b.col,weight*.312f);
 }
}
void wetLeaves(Stage&d){
 float t=d.frame/24;
 float front=opening(d.frame);
 for(int i=0;i<24;i++){
   float phase=(t-.371f-rnd(312*i+5)*1.63f)/mix(2.133f,3.88f,rnd(i*61));
   if(phase<0||phase>1.4f)continue;
   float z=-2.22f+3.86f*rnd(i*1721+5);
   float x=-4.97f+phase*10.69f;
   float u=t*(2.139f+1.341f*rnd(i+14))+i;
   float y=1.16f+1.269f*rnd(i*733)+sinf(phase*pi)*(.536f+.796f*rnd(i*272+3))+.211f*sinf(u*1.19f);
   float scale=.496f+.547f*rnd(i*32);
   V p={x,y,z+.371f*sinf(u)};
   M b=rz(u*.86f)*ry(u)*rx(.418f);
   d.ell(LEAF,p,V{.067f,.017f,.034f}*scale,i%3?lime:cedar,b,9);
 }
}
