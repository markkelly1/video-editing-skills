// All geometry in metres unless a scene explicitly selects another unit.
// Camera faces local +z. Triangles are clipped before perspective division.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <utility>
using std::vector;
using std::min;
using std::max;
constexpr float pi=3.14159265f,tau=6.28318531f;
inline float sat(float x) { return std::clamp(x,0.f,1.f); }
inline float sq(float x){return x*x;}
inline float frac(float x){return x-floorf(x);}
inline float smooth(float t){t=sat(t);return t*t*(3-2*t);}
inline float ease(float a,float b,float x){return smooth((x-a)/(b-a));}
inline float rise(float x,float a,float b,float c,float d){return ease(a,b,x)*ease(d,c,x);}
template<class V> inline V mix(V a,V b,float t){return a+(b-a)*t;}
struct V{
  float x,y,z;
  constexpr V(float a=0):x(a),y(a),z(a){}
  constexpr V(float a,float b,float c):x(a),y(b),z(c){}
  V operator-()const{return {-x,-y,-z};}
  V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
  V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
  V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
  V operator*(float a)const{return {x*a,y*a,z*a};}
  V operator/(float a)const{return *this*(1.f/a);}
  V& operator+=(V a){return *this=*this+a;}
  V& operator-=(V a){return *this=*this-a;}
  V& operator*=(float a){return *this=*this*a;}
};
inline V operator*(float s,V v){return v*s;}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),W(1);
inline V col(unsigned x){return V(x>>16,(x>>8)&255,x&255)*(1.f/255);}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-b.x*a.y};}
inline float len2(V x){return dot(x,x);}
inline float len(V x){return sqrtf(dot(x,x));}
inline V unit(V x){return x*(1.f/sqrtf(1.e-18f+dot(x,x)));}
inline V ortho(V x){return unit(cross(x,fabsf(x.y)<.9f?Y:X));}
inline V bounce(V incident,V n){return incident-2*dot(incident,n)*n;}
inline V saturate(V c){return {sat(c.x),sat(c.y),sat(c.z)};}
inline V rotate(V a,V axis,float angle){float c=cosf(angle);return a*c+cross(axis,a)*sinf(angle)+axis*(dot(axis,a)*(1-c));}
struct Axis{
 V x=X,y=Y,z=Z;
 V operator()(V local)const{return x*local.x+y*local.y+z*local.z;}
 V local(V p)const{return {dot(x,p),dot(y,p),dot(z,p)};}
 static Axis look(V aim,float roll=0,V up=Y){
  V z=unit(aim),a=unit(cross(up,z)),b=cross(z,a),x=a*cosf(roll)+b*sinf(roll);return {x,cross(z,x),z};
 }
};
inline uint32_t hash32(uint32_t x){x ^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline float rand01(uint32_t x){return float(hash32(x)>>8)*(1.f/16777216);}
struct Rng{
 uint32_t j;
 float operator()(){return rand01(j+=0x9e3779b9u);}
 float operator()(float a,float b){return a+(b-a)*(*this)();}
 V random(){return {(*this)(),(*this)(),(*this)()};}
 V srandom(){return random()*2-W;}
};
inline float noise(float x,float y){
 float a=floorf(x),b=floorf(y),u=smooth(x-a),v=smooth(y-b);
 uint32_t i=uint32_t(int(a))*0x175b0abu+uint32_t(int(b))*0xacd671u;
 return mix(mix(rand01(i),rand01(i+0x175b0abu),u),mix(rand01(i+0xacd671u),rand01(i+0xacd671u+0x175b0abu),u),v);
}
inline float fbm(float x,float y){
 return .54f*noise(x,y)+.27f*noise(1.97f*x+.72f*y,1.97f*y-.72f*x)+.13f*noise(4.4f*x-1.76f*y,4.4f*y+1.76f*x)+.06f*noise(9.5f*x,9.5f*y);
}
inline float ring(float x){return fabsf(frac(x+.5f)-.5f);}
inline float rough(float x){return 2*noise(x,.7f)-1;}
const bool control=std::getenv("STUDY_CONTROL") && std::getenv("STUDY_CONTROL")[0]=='1';
constexpr float INF=1.e7f;
struct Pixel {V c;float z;int mat;};
struct Point {V p,c;};
struct Camera{
 V eye;
 Axis R;
 float f=0,w=0,h=0;
 Camera(){}
 Camera(int width,int height,V e,V target,float fov,float tilt=0,V up=Y):eye(e),R(Axis::look(target-e,tilt,up)),w(width*.5f),h(height*.5f){f=w/tanf(fov*pi/360);}
 V project(V local)const{float k=1.f/local.z;return {w+f*local.x*k,h-f*local.y*k,k};}
 V ray(float x,float y)const{return R.z+R.x*((x-w)/f)+R.y*((h-y)/f);}
 V world(float x,float y,float z)const{return eye+ray(x,y)*z;}
 V toscreen(V p)const{return project(R.local(p-eye));}
};
struct Lens{
 int w,h,tag=0;
 float near=.012f;
 Camera cam;
 vector<Pixel> P;
 Lens(int w,int h):w(w),h(h),P(w*h,Pixel{V(),INF,-1}){}
 Pixel& operator()(int x,int y){return P[y*w+x];}
 const Pixel& operator()(int x,int y)const{return P[y*w+x];}
 bool visible(V center,float radius)const{
  V p=cam.R.local(center-cam.eye);
  return p.z+radius>near&&fabsf(p.x)*cam.f<cam.w*p.z+radius*(cam.f+cam.w)&&fabsf(p.y)*cam.f<cam.h*p.z+radius*(cam.f+cam.h);
 }
 Point point(V p,V c)const{return {cam.R.local(p-cam.eye),c};}
 void raster(Point A, Point B, Point C){
   V a=cam.project(A.p),b=cam.project(B.p),c=cam.project(C.p);
   int x0=max(0,int(ceilf(min({a.x,b.x,c.x})-.5f))),x1=min(w-1,int(floorf(max({a.x,b.x,c.x})-.5f)));
   int y0=max(0,int(ceilf(min({a.y,b.y,c.y})-.5f))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y})-.5f)));
   if(x0>x1||y0>y1)return;
   V d=b-a,e=c-a;
   float det=d.x*e.y-d.y*e.x;
   if(fabsf(det)<1.e-8f)return;
   float k=1.f/det,bx=e.y*k,by=-e.x*k,cx=-d.y*k,cy=d.x*k;
   V C0=A.c*a.z,C1=B.c*b.z-C0,C2=C.c*c.z-C0;
   for(int y=y0;y<=y1;++y){
    float dy=y+.5f-a.y,dx=x0+.5f-a.x;
    float u=bx*dx+by*dy,v=cx*dx+cy*dy;
    // Row clipping avoids traversing empty pixels beside steep edges.
    int l=x0,r=x1;
    if(r-l>12) {
      auto cut=[&](float p,float slope){
       if(fabsf(slope)<1.e-9f){if(p<-.00002f)l=r+1;return;}
       float d=std::clamp((-p-.00002f)/slope,-1.e6f,1.e6f);
       if(slope>0)l=max(l,x0+int(ceilf(d)));else r=min(r,x0+int(floorf(d)));
      };
      cut(u,bx);cut(v,cx);cut(1-u-v,-bx-cx);
    }
    Pixel* row=P.data()+w*y;
    for(int x=l;x<=r;++x){
     float i=u+(x-x0)*bx,j=v+(x-x0)*cx;
     if(i<-.00002f||j<-.00002f||i+j>1.00002f) continue;
     float iz=a.z+d.z*i+e.z*j;
     if(iz*row[x].z<=1)continue;
     float z=1/iz; row[x]={(C0+C1*i+C2*j)*z,z,tag};
    }
   }
 }
 void tri(Point a,Point b,Point c){
   if(min({a.p.z,b.p.z,c.p.z})>=near){raster(a,b,c);return;}
   if(max({a.p.z,b.p.z,c.p.z})<=near)return;
   Point v[4];int n=0;
   auto edge=[&](Point p,Point q){
    bool left=p.p.z>=near,right=q.p.z>=near;
    if(left)v[n++]=p;
    if(left!=right){
     float t=(near-p.p.z)/(q.p.z-p.p.z);
     v[n++]={mix(p.p,q.p,t),mix(p.c,q.c,t)};
    }
   };edge(a,b);edge(b,c);edge(c,a);
   if(n>=3)raster(v[0],v[1],v[2]);
   if(n==4)raster(v[0],v[2],v[3]);
 }
 void quad(Point a,Point b,Point c,Point d){tri(a,b,c);tri(a,c,d);}
 void flat(V a,V b,V c,V color){tri(point(a,color),point(b,color),point(c,color));}
 void face(V a,V b,V c,V d,V color){quad(point(a,color),point(b,color),point(c,color),point(d,color));}
 template<class F> void patch(int nx,int ny,F fun){
  struct Row{vector<Point> v;};Row r{vector<Point>(nx+1)},l{vector<Point>(nx+1)};
  for(int j=0;j<=ny;++j){
   for(int i=0;i<=nx;++i)r.v[i]=fun(i*1.f/nx,j*1.f/ny);
   if(j)for(int i=1;i<=nx;++i)quad(l.v[i-1],l.v[i],r.v[i],r.v[i-1]);
   r.v.swap(l.v);
  }
 }
 template<class F> void oval(V o,V size,Axis R,F shade,int a=22,int b=14){
  if(!visible(o,max({size.x,size.y,size.z})))return;
  patch(a,b,[&](float u,float v){
   float e=(v-.5f)*pi,f=tau*u;
   V m=V(cosf(f)*cosf(e),sinf(e),sinf(f)*cosf(e));
   V n=unit(R(V(m.x/size.x,m.y/size.y,m.z/size.z))),p=o+R(size*m);
   return point(p,shade(p,n,m));
  });
 }
 template<class F> void tube(V a,V b,float r0,float r1,F shade,int n=12,int m=1,bool caps=false){
  V z=unit(b-a),x=ortho(z),y=cross(z,x);
  patch(n,m,[&](float u,float v){
    V normal=x*cosf(u*tau)+y*sinf(u*tau);
    V p=mix(a,b,v)+normal*mix(r0,r1,v);
    return point(p,shade(p,normal,u,v));
  });
  if(caps)for(int i=0;i<n;++i){
    V k=x*cosf(i*tau/n)+y*sinf(i*tau/n),l=x*cosf((i+1)*tau/n)+y*sinf((i+1)*tau/n);
    flat(a,a+k*r0,a+l*r0,shade(a,-z,0.f,0.f));flat(b,b+k*r1,b+l*r1,shade(b,z,0.f,1.f));
  }
 }
 void cord(V a,V b,float r,float r1,V color,int n=7){
  tube(a,b,r,r1,[&](V,V,float,float){return color;},n);
 }
 V sample(float u,float v)const{
  int ix=std::clamp(int(u),0,w-1),iy=std::clamp(int(v),0,h-1);
  return P[iy*w+ix].c;
 }
};
// Soft light scintillation and emulsion halation. Box passes use a running sum.
inline void blur(vector<V>& a,int w,int h,int r,int passes=1){
 if(r<1)return;vector<V> b(w*h);
 for(int p=0;p<passes;++p){
  for(int y=0;y<h;++y){
   int j=y*w;V v=a[j]*r;
   for(int x=0;x<=r;++x)v+=a[j+x];
   for(int x=0;x<w;++x){
    b[j+x]=v*(1.f/(2*r+1));
    v+=a[j+min(w-1,x+r+1)]-a[j+max(0,x-r)];
   }
  }
  for(int x=0;x<w;++x){
   V v=b[x]*r;
   for(int y=0;y<=r;++y)v+=b[x+y*w];
   for(int y=0;y<h;++y){
    a[x+y*w]=v*(1.f/(2*r+1));
    v+=b[x+min(h-1,y+r+1)*w]-b[x+max(0,y-r)*w];
   }
  }
 }
}
struct Film{
 int w,h,ss;
 vector<V> im;
 Film(int w,int h,int ss=2):w(w),h(h),ss(ss),im(w*h){}
 void add(const Lens& L,float wt=1){
  wt/=sq(float(ss));
  for(int y=0;y<h;++y)for(int x=0;x<w;++x){
   V c=0;
   for(int j=0;j<ss;++j)for(int i=0;i<ss;++i)c+=L.P[(y*ss+j)*L.w+x*ss+i].c;
   im[y*w+x]+=c*wt;
  }
 }
 template<class F> void process(F post){
  for(int y=0,k=0;y<h;++y)for(int x=0;x<w;++x,++k)im[k]=post(im[k],x,y,k);
 }
 vector<V> glow(float threshold,float range,int amount){
  vector<V> a(w*h);
  for(int k=0;k<w*h;++k)a[k]=im[k]*sat((dot(im[k],V(.26,.64,.10))-threshold)/range);
  blur(a,w,h,min({amount,h-1,w-1}),2);
  return a;
 }
 void print(){
  vector<unsigned char> bytes(w*h*3);
  for(int n=0;n<w*h;++n){V q=saturate(im[n])*255.f+.5f;bytes[3*n]=q.x;bytes[3*n+1]=q.y;bytes[3*n+2]=q.z;}
  fwrite(bytes.data(),1,bytes.size(),stdout);
 }
};
