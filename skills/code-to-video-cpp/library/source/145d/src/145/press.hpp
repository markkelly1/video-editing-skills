#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using std::min;using std::max;using std::vector;
constexpr float pi=3.1415926535898f;
float sq(float a){return a*a;}
float clamp(float a){return std::clamp(a,0.f,1.f);}
float ease(float a,float b,float v){float u=clamp((v-a)/(b-a));return u*u*(3-2*u);}
float bell(float a,float b,float w){return expf(-sq((a-b)/w));}
float lerp1(float a,float b,float t){return a+(b-a)*t;}
float hash(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x/4294967296.f;}
struct V{
 float x,y,z;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 V operator*(float a)const{return{x*a,y*a,z*a};}
 V operator/(float a)const{return *this*(1/a);}
};
V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-a.y*b.x};}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){return a*(1/max(1e-8f,len(a)));}
V lerp3(V a,V b,float t){return a+(b-a)*t;}
V bez(V a,V b,V c,V d,float t){
 float s=1-t;
 return a*(s*s*s)+b*(3.f*t*s*s)+c*(3.f*t*t*s)+d*(t*t*t);
}
V zrot(V p,float a){return {p.x*cosf(a)-p.y*sinf(a),p.x*sinf(a)+p.y*cosf(a),p.z};}
V yrot(V p,float a){return {p.x*cosf(a)+p.z*sinf(a),p.y,p.z*cosf(a)-p.x*sinf(a)};}
V xrot(V p,float a){return {p.x,p.y*cosf(a)-p.z*sinf(a),p.y*sinf(a)+p.z*cosf(a)};}
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);float a=ease(0,1,x-i),b=ease(0,1,y-j);
 uint32_t h=uint32_t(i)*1331u+uint32_t(j)*3191u;
 return lerp1(lerp1(hash(h),hash(h+1331),a),lerp1(hash(h+3191),hash(h+4522),a),b);
}
struct Point{V p,c;};
struct Studio{
 int w,h,sw,sh;
 V X,Y,Z;
 float magnification,smag;
 vector<float> depth,map;
 vector<V> ink;
 vector<V> dither;
 V key{-.163f,.235f,1.f};
 float time=0;
 static constexpr float ground=-.046f;
 Studio(int w,int h,float yaw,float tilt,float gate):
 w(w),h(h),sw(int(w*.72f)),sh(int(h*.8f)),depth(w*h,-999.f),map(sw*sh,-6.f),ink(w*h){
  X={cosf(yaw),0,sinf(yaw)};
  Y={-sinf(yaw)*sinf(tilt),cosf(tilt),cosf(yaw)*sinf(tilt)};
  Z=cross(X,Y);
  magnification=w/gate;smag=sw/(gate*1.13f);
  // Many rotations of one finite aperture. The pattern stays fixed on the film.
  for(int i=0;i<1024;i++){
   float a=hash(i)*2*pi;
   dither.push_back({cosf(a),sinf(a),0});
  }
 }
 V camera(V p)const{return {w*.5f+dot(p,X)*magnification,h*.5f-dot(p,Y)*magnification,dot(p,Z)};}
 V light(V p)const{return {sw*.5f+(p.x-key.x*p.z)*smag,sh*.5f-(p.y-key.y*p.z)*smag,p.z};}
 template<bool L> void fill(Point a,Point b,Point c){
  V A=L?light(a.p):camera(a.p),B=L?light(b.p):camera(b.p),C=L?light(c.p):camera(c.p);
  V u=B-A,v=C-A;float det=u.x*v.y-v.x*u.y;
  if(fabsf(det)<1.e-6f)return;
  float id=1.f/det;
  int W=L?sw:w,H=L?sh:h;
  int y0=max(0,int(ceilf(min(A.y,min(B.y,C.y))-.5f))),y1=min(H-1,int(floorf(max(A.y,max(B.y,C.y))-.5f)));
  int x0=max(0,int(ceilf(min(A.x,min(B.x,C.x))-.5f))),x1=min(W-1,int(floorf(max(A.x,max(B.x,C.x))-.5f)));
  for(int y=y0;y<=y1;y++){
   float dy=y+.5f-A.y;
   for(int x=x0;x<=x1;x++){
    float dx=x+.5f-A.x;
    float e=(dx*v.y-dy*v.x)*id,f=(dy*u.x-dx*u.y)*id;
    if(e<-.000012f||f<-.000012f||e+f>1.000012f)continue;
    float z=A.z+e*u.z+f*v.z;int n=x+W*y;
    if constexpr(L)map[n]=max(map[n],z);
    else if(z>depth[n]){
     depth[n]=z;ink[n]=a.c+(b.c-a.c)*e+(c.c-a.c)*f;
    }
   }
  }
 }
 void tri(Point a,Point b,Point c){fill<false>(a,b,c);}
 void quad(Point a,Point b,Point c,Point d){tri(a,b,c);tri(a,c,d);}
 void quad(V a,V b,V c,V d,V colour){quad({a,colour},{b,colour},{c,colour},{d,colour});}
 V sample(int x,int y)const{
  V q=X*((x+.5f-w*.5f)/magnification)+Y*((h*.5f-y-.5f)/magnification);
  float dry=noise(q.x*106.f,q.y*97.f);
  float longgrain=noise(q.x*39.f,q.y*23.f);
  float splash=noise(q.x*194.f,q.y*211.f);
  float bleed=(dry-.5f)*.011f+(longgrain-.5f)*.009f;
  int ax=std::clamp(int(x+.5f+bleed*magnification),0,w-1);
  int ay=std::clamp(int(y+.5f+(noise(q.y*76,q.x*66 )-.5f)*.016f*magnification),0,h-1);
  int k=ay*w+ax;
  float grain=.171f*(splash-.5f)+.072f*(longgrain-.5f)+.075f*(noise(q.x*8,q.y*11)-.5f);
  V paper=V{242,223,178}+V{108,129,162}*grain;
  V black={27,21,21};
  float z=depth[k];
  if(z< -100)return paper;
  V attr=ink[k];int medium=int(attr.x+.5f);float value=attr.y,stroke=attr.z;
  float white=std::max(0.f,grain-.054f)*3.9f;
  if(medium==0)return lerp3(black,paper,white);
  if(medium==1){
   // The streak coordinate turns over the lip with the vermilion.
   float bristle=noise(17*q.x,stroke*581.f+1.43f*longgrain);
   float chalk=noise(5*q.x,stroke*64.f+dry*.19f);
   float t=value+.35f*(bristle-.5f)+.29f*(chalk-.5f)+grain;
   V colour=lerp3({125,17,20},{224,41,26},ease(.19f,.48f,t));
   colour=lerp3(black,colour,.18f+.82f*ease(.07f,.26f,t));
   colour=lerp3(colour,{252,101,45},ease(.93f,1.04f,t));
   colour=lerp3(colour,paper,ease(1.166f,1.36f,t)*.78f);
   return lerp3(colour,paper,white*.79f);
  }
  if(medium==2)return lerp3(black,paper,white*.6f+.76f*ease(.77f,.95f,value+grain));
  if(medium==3)return lerp3(black,paper,clamp(value+grain));
  if(medium==4)return lerp3({54,30,21},{171,128,66},value);
  return V{205,34,20};
 }
 void expose(int aa){
  vector<unsigned char> sum((w/aa)*(h/aa)*3);
  for(int y=0;y<h;y+=aa)for(int x=0;x<w;x+=aa){
   V c{};
   for(int j=0;j<aa;j++)for(int i=0;i<aa;i++)c=c+sample(x+i,y+j);
   int k=(y/aa)*(w/aa)+x/aa;
   float dither=(hash(k)-.5f)*14.f;
   c=c/float(aa*aa);
   auto clip=[&](float v){return (unsigned char)std::clamp(v+.5f+dither,0.f,255.f);};
   sum[3*k+0]=clip(c.x);sum[3*k+1]=clip(c.y);sum[3*k+2]=clip(c.z);
  }
  fwrite(sum.data(),1,sum.size(),stdout);
 }
};
struct Printer{
 Studio& s;
 float f;
 V paint(V p,V n,V c)const{
  return {c.x,c.y+max(0.f,dot(n,unit({-.49f,.64f,.622f})))*c.z,0};
 }
 template<class T> void grid(int m,int n,T point){
  vector<Point> row[2];
  row[0].resize(m+1);row[1].resize(m+1);
  for(int j=0;j<=n;j++){
   auto& a=row[j&1];auto& b=row[1-(j&1)];
   for(int i=0;i<=m;i++){
    a[i]=point(i/float(m),j/float(n));
    if(j&&i)s.quad(b[i-1],b[i],a[i],a[i-1]);
   }
  }
 }
 void ellipse(V p,V X,V Y,V Z,V tint,int n=16){
  float a=1/max(.0000001f,dot(X,X)),b=1/max(.0000001f,dot(Y,Y)),c=1/max(.0000001f,dot(Z,Z));
  grid(n,max(6,n/2),[&](float u,float v){
   float x=cosf(2*pi*u)*sinf(pi*v),y=sinf(2*pi*u)*sinf(pi*v),z=cosf(pi*v);
   V q=p+X*x+Y*y+Z*z;
   V n=unit(X*(x*a)+Y*(y*b)+Z*(z*c));
   return Point{q,paint(q,n,tint)};
  });
 }
 void oval(V p,V r,V colour,float twist=0,int count=16){
  ellipse(p,zrot({r.x,0,0},twist),zrot({0,r.y,0},twist),{0,0,r.z},colour,count);
 }
 void gem(V p,float rad,V tint,int n=12){oval(p,{rad,rad,rad*.74f},tint,0,n);}
 void block(V a,V b,V c,V d,V tint,float depth=.014f){
  V e{0,0,depth};
  auto face=[&](V a,V b,V c,V d,V n){
   grid(12,6,[&](float u,float v){
    V p=lerp3(lerp3(a,b,u),lerp3(d,c,u),v);
    return Point{p,paint(p,n,tint)};
   });
  };
  face(a,b,c,d,{0,0,1});s.quad(a-e,b-e,c-e,d-e,tint*.45f);
  for(auto pair:{std::pair(a,b),std::pair(b,c),std::pair(c,d),std::pair(d,a)}){
   auto [l,r]=pair;s.quad(l,r,r-e,l-e,tint*.51f);
  }
 }
 void rect(float l,float b,float r,float t,float z,V tint){block({l,b,z},{r,b,z},{r,t,z},{l,t,z},tint);}
 template<class C,class R,class F>
 void sweep(C centre,R profile,F colour,int steps=18,int around=10){
  V last{};
  vector<Point> row[2];
  row[0].resize(around+1);row[1].resize(around+1);
  for(int k=0;k<=steps;k++){
   float t=k/(float)steps;
   V p=centre(t),v=unit(centre(min(1.f,t+.001f))-centre(max(0.f,t-.001f)));
   V w=unit(cross({0,0,1},v));
   if(len(w)<.01f)w=len(last)>.1f?last:V{1,0,0};
   if(dot(w,last)<0)w=w*(-1);
   last=w;
   V z=cross(v,w);
   V r=profile(t);
   auto& a=row[k&1];auto& b=row[1-(k&1)];
   for(int i=0;i<=around;i++){
    float u=i/(float)around;
    float X=cosf(2*pi*u),Y=sinf(2*pi*u);
    V q=p+w*(r.x*X)+z*(r.y*Y);
    V norm=unit(w*(X*r.y)+z*(Y*r.x));
    a[i]={q,paint(q,norm,colour(t,u))};
    if(i&&k)s.quad(b[i-1],b[i],a[i],a[i-1]);
   }
   if(k==0||k==steps)for(int i=1;i<=around;i++)s.tri(a[i-1],a[i],Point{p,colour(t,.25f)*.71f});
  }
 }
 void curve(V a,V b,V c,V d,float r,float R,V col,int count=14,float depth=.83f,int around=8){
  sweep([&](float u){return bez(a,b,c,d,u);},[&](float u){float x=max(.00003f,lerp1(r,R,u));return V{x,x*depth,0};},[&](float u,float v){return col;},count,around);
 }
 void rod(V a,V b,float r,V col,int count=3){curve(a,lerp3(a,b,.334f),lerp3(a,b,.666f),b,r,r,col,count);}
 void lance(V a,V b,V c,V d,float width,V col,int steps=22,float thick=.31f){
  sweep([&](float t){return bez(a,b,c,d,t);},[&](float t){float r=width*sqrtf(max(.0001f,sinf(pi*t)));return V{r,r*thick};},[&](float,float u){return col;},steps,12);
 }
};
