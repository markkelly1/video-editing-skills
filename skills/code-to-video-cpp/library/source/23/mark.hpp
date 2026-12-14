#pragma once
#include "atelier.hpp"
#include <string>
#include <array>
#include <initializer_list>
using std::string;
inline float wave(float t){return .5f+.5f*cosf(t);}
inline float gauss(float t){return expf(-t*t);}
inline float pulse(float a,float b,float t){return gauss((t-a)/b);}
inline float bell(float t){return 4*t*(1-t);}
inline float cspace(float t){return .5f-.5f*cosf(PI*t);}
inline V around(V n,V axis,float t){return n*cosf(t)+cross(axis,n)*sinf(t)+axis*(dot(n,axis)*(1-cosf(t)));}
inline V solve(V a,V b,float l,float r,V towards){
 V d=b-a;float k=max(.0001f,len(d));V u=d/k;
 float along=.5f*(k+(l*l-r*r)/k);
 return a+along*u+unit(towards-u*dot(towards,u))*sqrtf(max(0.f,l*l-along*along));
}
inline V spherical(float phi,float theta){return {sinf(phi)*cosf(theta),sinf(theta),cosf(phi)*cosf(theta)};}
struct Pose{
 V o,x=X,y=Y,z=Z;
 V vec(V p)const{return p.x*x+p.y*y+p.z*z;}
 V operator()(V p)const{return o+vec(p);}
 V operator()(float a,float b,float c)const{return o+x*a+y*b+z*c;}
 Pose translate(V v)const{return {(*this)(v),x,y,z};}
 Pose turn(V axis,float t)const{
  V n=vec(axis);return {o,around(x,n,t),around(y,n,t),around(z,n,t)};
 }
 Pose scale(float s)const{return {o,x*s,y*s,z*s};}
};
struct Canvas:Pic{
 using Pic::Pic;
 void disk(V o,V a,V b,V col,int m=32){
   SVert c={project(o),col},p={project(o+a),col};
   for(int i=1;i<=m;i++){float t=i*TAU/m;SVert q={project(o+a*cosf(t)+b*sinf(t)),col};draw(c,p,q);p=q;}
 }
 void egg(V o,V a,V b,V c,V col,int n=22){oval(o,a,b,c,n,[&](V,V,float,float){return col;});}
 void polygon(initializer_list<V> pts,V c){V a=*pts.begin(),b=*(pts.begin()+1);for(auto it=pts.begin()+2;it!=pts.end();it++){tri({a,c},{b,c},{*it,c});b=*it;}}
 void segment(V a,V b,float ra,float rb,V ca,V cb,float alpha=1.f,float bias=0){
  if(a.z<=0||b.z<=0)return;
  float mx=max(ra,rb)+.56f;
  int x0=max(0,(int)floorf(min(a.x,b.x)-mx)),x1=min(w-1,(int)ceilf(max(a.x,b.x)+mx));
  int y0=max(0,(int)floorf(min(a.y,b.y)-mx)),y1=min(h-1,(int)ceilf(max(a.y,b.y)+mx));
  if(x0>x1||y0>y1)return;
  V d=b-a;float inv=1.f/(d.x*d.x+d.y*d.y+1e-8f);
  for(int y=y0;y<=y1;y++){
   float dy=y-a.y,uy=d.y*dy;int k=y*w+x0;
   for(int x=x0;x<=x1;x++,k++){
    float dx=x-a.x,u=sat((d.x*dx+uy)*inv);
    float dd=sq(dx-u*d.x)+sq(dy-u*d.y),r=mix(ra,rb,u);
    if(dd>=sq(r+.52f))continue;
    float z=(a.z+u*d.z)*(1+bias);Pixel &P=buf[k];
    if(z<P.d)continue;
    float cov=min(sat(r+.52f-sqrtf(dd)),2*r)*alpha;
    P.c=mix(P.c,mix(ca,cb,u),cov);if(cov>.29f)P.d=z;
   }
  }
 }
 void line(V a,V b,float r,V col,float alpha=1,float bias=0){
  V p=project(a),q=project(b);segment(p,q,r*focal*p.z,r*focal*q.z,col,col,alpha,bias);
 }
 template<class Fn,class Rad,class Col>void trace(int steps,Fn path,Rad radius,Col color,float alpha=1,float bias=0){
  V last,lc;float lr=0;for(int j=0;j<=steps;j++){float u=(float)j/steps;V p=project(path(u)),c=color(u);float r=radius(u)*focal*p.z;
  if(j)segment(last,p,lr,r,lc,c,alpha,bias);last=p;lc=c;lr=r;}
 }
 template<class Fn>void stroke(int steps,Fn path,float radius,V col,float alpha=1,float bias=0){
  trace(steps,path,[&](float){return radius;},[&](float){return col;},alpha,bias);
 }
 void arc(V a,V b,V c,V d,float r,V col,float shape=.5f,float alpha=1,float bias=0,int n=15){
  trace(n,[&](float t){return bez(a,b,c,d,t);},[&](float t){return r*mix(1.f,.06f+bell(t),shape);},[&](float){return col;},alpha,bias);
 }
 void paper(float grain,float tooth,float fleck=0.f){
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
    int i=x+W*y;float g=grain*(sn(i*941)+.39f*sn((x/2)*815447+8761*(y/2)))+tooth*(noise(x*.29f,y*.19f)+.55f*noise(x*.062f,y*.17f));
    g+=fleck*max(0.f,noise(x*.73f,y*.51f)-.47f);
    for(int j=0;j<SS;j++)for(int k=0;k<SS;k++)buf[(SS*y+j)*w+SS*x+k].c+=V(g);
   }
 }
};
