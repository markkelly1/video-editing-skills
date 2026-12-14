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
struct Point{V p,c;};
struct Studio{
 int w,h,sw,sh;
 V X,Y,Z;
 float magnification,smag;
 vector<float> depth,map;
 vector<V> ink;
 vector<V> dither;
 V key{-.18f,.22f,1.f};
 static constexpr float ground=-.53f;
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
 void tri(Point a,Point b,Point c){fill<false>(a,b,c);fill<true>(a,b,c);}
 void quad(Point a,Point b,Point c,Point d){tri(a,b,c);tri(a,c,d);}
 void quad(V a,V b,V c,V d,V colour){quad({a,colour},{b,colour},{c,colour},{d,colour});}
 float visibility(V p,int k)const{
  V s=light(p);int x=int(s.x),y=int(s.y);
  if(x<1||y<1||x>=sw-1||y>=sh-1)return 1;
  V r=dither[(k*313u+(k>>3)*113u)&1023];
  // Contact-hardening penumbrae from an area source.
  float radius=(p.z<ground+.01f?.091f:.034f)*smag,blocked=0;
  int count=p.z<ground+.01f?36:18;
  for(int k=0;k<count;k++){
   float d=radius*sqrtf((k+.33f)/count);
   int x1=int(s.x+r.x*d),y1=int(s.y+r.y*d);
   if(unsigned(x1)<unsigned(sw)&&unsigned(y1)<unsigned(sh))blocked+=map[x1+y1*sw]>p.z+.017f;
   float a=r.x*(-.737369f)-r.y*.67549f;r.y=r.y*(-.737369f)+r.x*.67549f;r.x=a;
  }
  return 1-blocked/count;
 }
 V sample(int x,int y)const{
  int k=y*w+x;
  V q=X*((x+.5f-w*.5f)/magnification)+Y*((h*.5f-y-.5f)/magnification);
  float t=depth[k];bool paper=t<-10.f;
  V p=q+Z*(paper?(ground-q.z)/Z.z:t);
  float vis=visibility(p,k);
  if(paper){
   float light=1.f+.019f*p.y-.008f*p.x-.0055f*sq(p.x+.43f);
   V c=V{250,246,237}*light;
   return c-V{46.f,49.f,51.f}*(1-vis);
  }
  return ink[k]*(.74f+.26f*vis);
 }
 void expose(int aa){
  vector<unsigned char> sum((w/aa)*(h/aa)*3);
  for(int y=0;y<h;y+=aa)for(int x=0;x<w;x+=aa){
   V c{};
   for(int j=0;j<aa;j++)for(int i=0;i<aa;i++)c=c+sample(x+i,y+j);
   int k=(y/aa)*(w/aa)+x/aa;
   float dither=(hash(k)-.5f)*1.2f;
   c=c/float(aa*aa);
   auto clip=[&](float v){return (unsigned char)std::clamp(v+.5f+dither,0.f,255.f);};
   sum[3*k+0]=clip(c.x);sum[3*k+1]=clip(c.y);sum[3*k+2]=clip(c.z);
  }
  fwrite(sum.data(),1,sum.size(),stdout);
 }
};
