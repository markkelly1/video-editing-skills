#pragma once
// Clothbound and cut stock. All dimensions are in leaf units.
namespace night {
const V ivory=rgb(0xffedd0),snow=rgb(0xfff8ed),ink=rgb(0x16243e),deep=rgb(0x152942),noir=rgb(0x141b2b),copper=rgb(0xbd612e),brass=rgb(0xffbd4d),shine=rgb(0xffdc83),velvet=rgb(0xc52536),brick=rgb(0x91253f),marine=rgb(0x158489),spruce=rgb(0x186372),skyink=rgb(0x132e5d),wheat=rgb(0xffc487),cedar=rgb(0x673643),burg=rgb(0x75263b),aqua=rgb(0x83c1b3);
const V filament={385,233,101},amber={326,146,44},frost={288,281,234},fire={451,301,138};
const float W=8.8f,rail=.115f,hinge=-5.94f;
struct F{
 V p;M r{};
 V at(float x,float y,float z=0)const{return p+r*V{x,y,z};}
 F shift(float x,float y,float z=0)const{return {at(x,y,z),r};}
 F turn(M a)const{return {p,r*a};}
};
void tri(Stage& d,int mat,V a,V b,V c,V col){
 V n=norm(cross(b-a,c-a));
 int i=d.verts.size();
 V axis=norm(b-a),up=cross(n,axis);
 d.verts.push_back({a,col,{},n});d.verts.push_back({b,col,{len(b-a),0,0},n});d.verts.push_back({c,col,{dot(c-a,axis),dot(c-a,up),0},n});
 d.faces.push_back({i,i+1,i+2,mat});
}
void quad(Stage& d,int mat,V a,V b,V c,V e,V col){
 int i=d.verts.size();
 V n=norm(cross(b-a,e-a));float w=len(b-a),h=len(e-a);
 d.verts.push_back({a,col,{},n});d.verts.push_back({b,col,{w,0,0},n});
 d.verts.push_back({c,col,{w,h,0},n});d.verts.push_back({e,col,{0,h,0},n});
 d.faces.push_back({i,i+1,i+2,mat});d.faces.push_back({i,i+2,i+3,mat});
}
void patch(Stage& d,F B,float w,float h,V c,int m=PAPER){
 quad(d,m,B.at(-w*.5f,-h*.5f),B.at(w*.5f,-h*.5f),B.at(w*.5f,h*.5f),B.at(-w*.5f,h*.5f),c);
}
void box(Stage& d,F B,float w,float h,float z,V c,int m=PAPER){d.box(m,B.p,{w*.5f,h*.5f,z*.5f},c,B.r);}
void top(Stage& d,F B,float w,float h,float z,V c,float lip=.011f,V liner=ivory){
 box(d,B,w,h,z,c);
 if(!control&&lip>0)box(d,B.shift(0,h*.5f-lip*.5f+.0017f,0),w+.004f,lip,z+.004f,liner,EDGE);
}
void line(Stage& d,F F,float x,float y,float u,float v,float width,V c,int m=PAPER){
 float a=atan2f(v-y,u-x);
 patch(d,F.shift(.5f*(x+u),.5f*(y+v)).turn(rz(a)),sqrtf(sq(x-u)+sq(y-v)),width,c,m);
}
void disk(Stage& d,F B,float r,V c,int n=24,int m=PAPER,float squash=1){
 for(int i=0;i<n;i++){
   float a=tau*i/n,b=tau*(i+1)/n;
   tri(d,m,B.p,B.at(r*cosf(a),squash*r*sinf(a)),B.at(r*cosf(b),squash*r*sinf(b)),c);
 }
}
void disc(Stage& d,F B,float r,float th,V c,int n=24,int m=PAPER,V rim=ivory){
 d.solid(m,B.at(0,0,-th*.5f),B.at(0,0,th*.5f),r,c,r,n);
 if(!control)disk(d,B.shift(0,0,th*.5f+.001f),r*.976f,rim,n,m);
}
void star(Stage& d,F B,float r,int n=5,V c=shine,float ratio=.4f,float z=.23f,int mat=FOIL){
 auto pt=[&](int k){float a=pi*k/n,l=(k%2?ratio:1)*r;return B.at(l*sinf(a),l*cosf(a));};
 for(int i=0;i<2*n;i++)tri(d,mat,B.at(0,0,z*r),pt(i),pt(i+1),c*(1-.07f*(i%2)));
}
void blade(Stage& d,V a,V b,V h,float width,V c,int m=PAPER){
 V off=norm(h)*width*.5f;
 quad(d,m,a-off,b-off,b+off,a+off,c);
}
void trim(Stage& d,V a,V b,float width=.006f,V c=ivory){
 if(!control)d.bar(EDGE,a,b,width,c,5);
}
// A rigid hinge with a small overshoot and damped spring-back.
float pop(float x){
 if(x<0)return 0;
 float q=max(0.f,x-.8f);
 return s(0,.91f,x)+.044f*expf(-3.4f*q)*sinf(11.4f*q);
}
float rise(float f,float begin,float duration){return pop((f-begin)/duration);}
float stamped(float f){return floorf(f*.5f)*2.f;}
float phys(float a,float b){return sqrtf(max(0.f,a*a-b*b));}
}
