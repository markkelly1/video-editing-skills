#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <array>
#include <utility>
#include <string>
using namespace std;
constexpr float PI=3.14159265359f,TAU=2*PI;
inline float sq(float x){return x*x;}
inline float sat(float x){return max(0.f,min(1.f,x));}
inline float fr(float x){return x-floorf(x);}
inline float s(float x){return x*x*(3-2*x);}
inline float ramp(float a,float b,float x){return sat((x-a)/(b-a));}
inline float S(float a,float b,float x){return s(ramp(a,b,x));}
inline float bump(float x){return expf(-x*x);}
inline float f5(float x){return sq(sq(x))*x;}
inline float sign(float x){return x>0?1:-1;}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
struct V {
 float x=0,y=0,z=0;
 V()=default;
 constexpr V(float f):x(f),y(f),z(f){}
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 V operator-() const {return {-x,-y,-z};}
 V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
 V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
 V operator*(V v)const{return {x*v.x,y*v.y,z*v.z};}
 V operator*(float f)const{return {x*f,y*f,z*f};}
 V operator/(float f)const{return *this*(1/f);}
 V& operator+=(V v){return *this=*this+v;}
 V& operator-=(V v){return *this=*this-v;}
 V& operator*=(float f){return *this=*this*f;}
 V& operator*=(V v){return *this=*this*v;}
 float& operator[](int i){return (&x)[i];}
 float operator[](int i) const{return (&x)[i];}
 V rx(float a)const {float c=cosf(a),q=sinf(a);return {x,y*c-z*q,y*q+z*c};}
 V ry(float a)const {float c=cosf(a),q=sinf(a);return {x*c+z*q,y,z*c-x*q};}
 V rz(float a)const {float c=cosf(a),q=sinf(a);return {x*c-y*q,y*c+x*q,z};}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
inline V operator*(float f,V v){return v*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1/sqrtf(max(1e-14f,dot(a,a))));}
inline V refl(V i,V n){return i-n*(2*dot(n,i));}
inline V lo(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V hi(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline float lum(V c){return dot(c,{.23,.69,.08});}
inline V rgb(int x){V c=V((x>>16)&255,(x>>8)&255,x&255)/255;return c*c;}
inline uint32_t hash32(uint32_t x){
 x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;return x^(x>>16);
}
inline float hash1(uint32_t i){return (hash32(i)>>8)*(1.f/16777216.f);}
inline float h2(int i,int j){return hash1(i*557771u+j*797177u);}
struct RNG{uint32_t i;float operator()(){return hash1(i++);}float operator()(float a,float b){return mix(a,b,(*this)());}};
inline float n2(float x,float y){
 int a=floorf(x),b=floorf(y);float u=s(x-a),v=s(y-b);
 return mix(mix(h2(a,b),h2(a+1,b),u),mix(h2(a,b+1),h2(a+1,b+1),u),v);
}
inline float fb(float x,float y,int n=5){
 float t=0,a=.5f;for(int i=0;i<n;++i){t+=a*n2(x,y);float j=1.741f*x-1.07f*y;y=1.07f*x+1.741f*y;x=j;a*=.5f;}return t;
}
struct Noise {
 static constexpr int D=64,M=D-1;
 float v[D*D*D];
 Noise(){for(int i=0;i<D*D*D;i++)v[i]=hash1(i);}
 inline float at(int i,int j,int k)const{return v[(i&M)+((j&M)<<6)+((k&M)<<12)];}
 inline float operator()(float x,float y,float z)const{
 int i=floorf(x),j=floorf(y),k=floorf(z);float u=s(x-i),w=s(y-j),t=s(z-k);
 return mix(mix(mix(at(i,j,k),at(i+1,j,k),u),mix(at(i,j+1,k),at(i+1,j+1,k),u),w),
            mix(mix(at(i,j,k+1),at(i+1,j,k+1),u),mix(at(i,j+1,k+1),at(i+1,j+1,k+1),u),w),t);
 }
 inline float operator()(V p)const{return (*this)(p.x,p.y,p.z);}
} noise3;
struct Buffer{
 int w,h;vector<V> c;
 Buffer(int w=0,int h=0):w(w),h(h),c(w*h){}
 inline V& operator()(int x,int y){return c[y*w+x];}
 inline V get(int x,int y)const{return c[clamp(y,0,h-1)*w+clamp(x,0,w-1)];}
 inline V sample(float x,float y) const{
 x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
 int i=int(x)+int(y)*w;
 return mix(mix(c[i],c[i+1],fr(x)),mix(c[i+w],c[i+w+1],fr(x)),fr(y));
 }
 Buffer half()const{
 Buffer b(w/2,h/2);
 for(int j=0;j<b.h;++j)for(int i=0;i<b.w;i++){int k=2*(i+j*w);b(i,j)=(c[k]+c[k+1]+c[k+w]+c[k+w+1])*.25f;}
 return b;
 }
 void blur(int radius,int ry=-1){
 if(ry<0)ry=radius;
 if(radius>0){
 vector<V> row(w);float weight=1.f/(radius*2+1);
 for(int j=0;j<h;++j){V a=get(0,j)*radius;
 for(int i=0;i<=radius;++i)a+=get(i,j);
 for(int i=0;i<w;i++){row[i]=a*weight;a+=get(i+radius+1,j)-get(i-radius,j);}
 copy(row.begin(),row.end(),c.begin()+j*w);}
 }
 if(ry>0){
 vector<V> col(h);float weight=1.f/(ry*2+1);
 for(int i=0;i<w;++i){V a=get(i,0)*ry;for(int j=0;j<=ry;++j)a+=get(i,j);
 for(int j=0;j<h;j++){col[j]=a*weight;a+=get(i,j+ry+1)-get(i,j-ry);}
 for(int j=0;j<h;j++)(*this)(i,j)=col[j];}
 }
 }
 void glow(float energy,int rad,float threshold=0,V tint=1){
 Buffer b=half();
 for(V &v:b.c){float l=lum(v);v*=sat((l-threshold)/(l+.01f));}
 b.blur(max(1,rad/4));b.blur(max(1,rad/4));
 for(int y=0;y<h;y++)for(int x=0;x<w;x++)(*this)(x,y)+=b.sample(x*.5f-.25f,y*.5f-.25f)*energy*tint;
 }
};
struct Frame:Buffer{
 vector<float> depth;
 V eye,dir,rt,up;float focal,cx,cy,near=.1f;
 Frame(int w,int h):Buffer(w,h),depth(w*h,1e9f){}
 void aim(V from,V to,float f,V sky=Y,float roll=0){
  eye=from;dir=norm(to-from);V r=norm(cross(dir,sky));rt=r*cosf(roll)+cross(r,dir)*sinf(roll);
  up=cross(rt,dir);focal=f*w;cx=.5f*w;cy=.5f*h;
 }
 inline V ray(float x,float y)const{return dir+rt*((x-cx)/focal)+up*((cy-y)/focal);}
 inline V view(V p)const{p-=eye;return {dot(p,rt)*focal,-dot(p,up)*focal,dot(p,dir)};}
 inline V project(V p)const{V a=view(p);return {cx+a.x/a.z,cy+a.y/a.z,a.z};}
 struct P{V p,c;};
 inline void flat(P a,P b,P d){
  V u=a.p,v=b.p,m=d.p;
  float ia=1/u.z,ib=1/v.z,id=1/m.z;
  float ax=u.x*ia+cx-.5f,ay=u.y*ia+cy-.5f,bx=v.x*ib+cx-.5f,by=v.y*ib+cy-.5f,dx=m.x*id+cx-.5f,dy=m.y*id+cy-.5f;
  int x0=max(0,int(ceilf(min({ax,bx,dx})))),x1=min(w-1,int(floorf(max({ax,bx,dx}))));
  int y0=max(0,int(ceilf(min({ay,by,dy})))),y1=min(h-1,int(floorf(max({ay,by,dy}))));
  if(x0>x1||y0>y1)return;
  float e1=bx-ax,e2=by-ay,e3=dx-ax,e4=dy-ay,det=e1*e4-e2*e3;if(fabsf(det)<.000001f)return;
  float dbx=e4/det,dby=-e3/det,ddx=-e2/det,ddy=e1/det;
  V ci=a.c*ia,cj=b.c*ib,ck=d.c*id;
  for(int y=y0;y<=y1;++y){
    float vy=y-ay;
    int k=y*w+x0;
    for(int x=x0;x<=x1;++x,++k){
     float vx=x-ax,B=vx*dbx+vy*dby,D=vx*ddx+vy*ddy,A=1-B-D;
     if(min(A,min(B,D))<-.000015f)continue;
     float z=1/(A*ia+B*ib+D*id);
     if(z<depth[k]){depth[k]=z;c[k]=(ci*A+cj*B+ck*D)*z;}
    }
  }
 }
 void tri(P a,P b,P d){
  if(min({a.p.z,b.p.z,d.p.z})>=near){flat(a,b,d);return;}
  if(max({a.p.z,b.p.z,d.p.z})<near)return;
  P v[]={a,b,d,a},p[5];int n=0;
  for(int k=0;k<3;k++){
   P &u=v[k],&w=v[k+1];if(u.p.z>=near)p[n++]=u;
   if((u.p.z<near)!=(w.p.z<near)){float f=(near-u.p.z)/(w.p.z-u.p.z);p[n++]={mix(u.p,w.p,f),mix(u.c,w.c,f)};}
  }
  for(int k=2;k<n;k++)flat(p[0],p[k-1],p[k]);
 }
 bool immersed=false;
 inline P pt(V a,V c){
  if(immersed&&a.y<0){
   float d=sqrtf(sq(a.x-eye.x)+sq(a.z-eye.z));
   float t=d/(eye.y-a.y*.56f);
   for(int i=0;i<3;i++){
    float ratio=1/sqrtf(1.777f+.777f*t*t);
    t=d/(eye.y-a.y*ratio);
   }
   a.y*=1/sqrtf(1.777f+.777f*t*t);
  }
  return {view(a),c};
 }
 inline void tri(V a,V b,V d,V col){tri(pt(a,col),pt(b,col),pt(d,col));}
 inline void quad(P a,P b,P c,P d){tri(a,b,c);tri(a,c,d);}
 inline void quad(V a,V b,V c,V d,V col){quad(pt(a,col),pt(b,col),pt(c,col),pt(d,col));}
 inline void face(V p,V a,V b,V color){quad(p-a-b,p+a-b,p+a+b,p-a+b,color);}
 template<class F>void mesh(int n,int m,F fn){
 vector<P> line(n+1);
 for(int j=0;j<=m;j++){P prev{},last{};for(int i=0;i<=n;i++){
 P q=fn(float(i)/n,float(j)/m);
 if(i&&j)quad(prev,line[i],q,last);prev=line[i];line[i]=last=q;
 }}
 }
 void cube(V o,V a,V b,V d,V col,V sky=1.25f,V side=.76f,V back=.5f){
 face(o+a,b,d,col*side);face(o-a,b,d,col*back);
 face(o+b,d,a,col*sky);face(o-b,d,a,col*back);
 face(o+d,a,b,col);face(o-d,a,b,col*back);
 }
 void box(V o,V e,V col){cube(o,X*e.x,Y*e.y,Z*e.z,col);}
 void line(V a,V b,float radius,V col){
 V side=norm(cross(b-a,(a+b)*.5f-eye))*radius;
 quad(a-side,a+side,b+side,b-side,col);
 }
 template<class F>void tube(V a,V b,float r,float t,F fn,int n=12){
 V w=norm(b-a),u=norm(cross(fabsf(w.y)<.9?Y:X,w)),v=cross(w,u);
 mesh(n,1,[&](float x,float y){
 V n=u*cosf(x*TAU)+v*sinf(x*TAU),p=mix(a,b,y)+n*mix(r,t,y);return pt(p,fn(p,n,y));
 });
 }
 template<class F>void ball(V o,V a,V b,V d,F fn,int n=16,int m=10){
  mesh(n,m,[&](float u,float v){
   float y=-cosf(PI*v),r=sinf(PI*v),x=r*cosf(TAU*u),z=r*sinf(TAU*u);
   V p=o+a*x+b*y+d*z,n=norm(a*(x/dot(a,a))+b*(y/dot(b,b))+d*(z/dot(d,d)));
   return pt(p,fn(p,n));
  });
 }
};

inline void camera(Frame& b,V eye,V target,float lens,float roll=0){
 b.eye=eye;b.dir=norm(target-eye);
 V rt=norm(cross(Y,b.dir)),up=cross(b.dir,rt);
 b.rt=rt*cosf(roll)+up*sinf(roll);b.up=up*cosf(roll)-rt*sinf(roll);
 b.cx=b.w*.5f;b.cy=b.h*.5f;b.focal=b.w*lens;
 fill(b.c.begin(),b.c.end(),V(0));fill(b.depth.begin(),b.depth.end(),1e6f);
}
inline V mirrorY(V p){return {p.x,-p.y,p.z};}
inline void mirror(Frame &b,const Frame& eye){
 b.eye=mirrorY(eye.eye);b.dir=mirrorY(eye.dir);b.rt=mirrorY(eye.rt);b.up=mirrorY(eye.up);
 b.cx=eye.cx;b.cy=eye.cy;b.focal=eye.focal;
 fill(b.c.begin(),b.c.end(),V(0));fill(b.depth.begin(),b.depth.end(),1e6f);
}
inline V bez(V p,V q,V r,float t){return mix(mix(p,q,t),mix(q,r,t),t);}
inline void print(Buffer &b,int frame,float gain=1,float vignette=.55f,float grain=.01f){
 int w=b.w,h=b.h;vector<uint8_t> out(w*h*3);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int k=y*w+x;
  float vig=1-vignette*(sq(float(x)/w-.5f)+.7f*sq(float(y)/h-.5f));
  V c=b.c[k]*(gain*vig);
  float g=(hash1(k+472309u*frame)+hash1(k*913u+frame*6131u)-1)*grain;
  for(int i=0;i<3;i++){
   float q=max(0.f,c[i]-.0014f);
   float s=sqrtf(sat(q*(2.37f*q+.121f)/(q*(2.26f*q+.813f)+.185f)));
   out[k*3+i]=roundf(255*sat(s+.009f+g));
  }
 }
 fwrite(out.data(),1,out.size(),stdout);
}
