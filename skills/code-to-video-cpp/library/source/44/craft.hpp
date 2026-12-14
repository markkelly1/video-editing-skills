#pragma once
#include "camera.hpp"
// Elliptical sweep around a local axis. Profiles use height and the two radii.
template<class F>void lathe(Stage&d,int mat,V c,M R,int seg,int sides,V col,F gen,float facet=0.f){
 d.grid(mat,sides,seg,[&](float u,float v){V b=gen(v);V q{b.y*cosf(u*tau),b.x,b.z*sinf(u*tau)};
 return Vertex{c+R*q,col,q};},true,false,facet);
}
using Profile=initializer_list<pair<float,float>>;
void turn(Stage&d,int m,V c,M R,V col,Profile profile,int slices=36,float facet=0.f){
 int last=profile.size()-1;lathe(d,m,c,R,last,slices,col,[&](float t){
 auto [h,r]=profile.begin()[int(t*last+.5f)];return V{h,r,r};},facet);
}
void box(Stage&d,int m,V c,V r,V col,M R={}){
 for(M B:{M{},ry(pi/2),rx(pi/2)})for(float f:{-1.f,1.f})
 d.grid(m,1,1,[&](float u,float v){V q=(B*V{2*u-1,2*v-1,f})*r;return Vertex{c+R*q,col,q};});
}
V hom(float x,float y,float z){return{x,y,z};}
V knee(V a,V b,float r1,float r2,V hint){
 V axis=norm(b-a);float l=max(.001f,len(b-a)),run=.5f*(l+(r1*r1-r2*r2)/l);
 return a+axis*run+norm(hint-axis*dot(hint,axis))*sqrtf(max(0.f,r1*r1-run*run));
}
float ease(float a,float b,float t,float shoulder=.17f){
 float u=sat((t-a)/(b-a));
 return (u<shoulder?.5f*u*u/shoulder:u>1-shoulder?1-shoulder-.5f*sq(1-u)/shoulder:u-.5f*shoulder)/(1-shoulder);
}
