// Unit 14. Triangle camera and shaders, single-worker, display-referred colours.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <vector>
using std::array;
using std::vector;
using std::max;
using std::min;
constexpr float pi = 3.14159265358979323846f, tau=2*pi;
inline float sq(float a){return a*a;}
inline float sat(float a){return std::clamp(a,0.f,1.f);}
inline float ramp(float a,float b,float t){return sat((t-a)/(b-a));}
inline float smooth(float t){t=sat(t); return t*t*(3-2*t);}
inline float ease(float a,float b,float t){return smooth(ramp(a,b,t));}
inline float pulse(float t,float mu,float w){return expf(-sq((t-mu)/w));}
inline float frac(float a){return a-floorf(a);}
inline float sign(float a){return a<0?-1:1;}
struct V {
 float x=0,y=0,z=0;
 V()=default;
 constexpr V(float a,float b,float c):x(a),y(b),z(c){}
 constexpr V(float a):x(a),y(a),z(a){}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
 V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator*(V v)const{return {x*v.x,y*v.y,z*v.z};}
 V operator/(float a)const{return (*this)*(1/a);}
 V& operator+=(V v){return *this=*this+v;}
 V& operator-=(V v){return *this=*this-v;}
 V& operator*=(V v){return *this=*this*v;}
 V& operator*=(float v){return *this=*this*v;}
};
inline V operator*(float a,V v){return v*a;}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1);
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1/sqrtf(dot(a,a)+1e-20f));}
inline V mirror(V a,V n){return a-n*(2*dot(a,n));}
inline V rx(V v,float a){float c=cosf(a),s=sinf(a);return {v.x,c*v.y-s*v.z,s*v.y+c*v.z};}
inline V ry(V v,float a){float c=cosf(a),s=sinf(a);return {v.x*c+s*v.z,v.y,-s*v.x+v.z*c};}
inline V rz(V v,float a){float c=cosf(a),s=sinf(a);return {v.x*c-v.y*s,s*v.x+c*v.y,v.z};}
template<class T> inline T mix(T a,T b,float w){return a+(b-a)*w;}
inline uint32_t hash32(uint32_t a){a^=a>>16; a*=0x7feb352du; a^=a>>15; a*=0x846ca68bu; return a^(a>>16);}
inline float random01(uint32_t n){return (hash32(n)>>8)*(1.f/16777216.f);}
struct Random {
 uint32_t seed;
 float operator()(){return random01(++seed);}
 float range(float a,float b){return mix(a,b,(*this)());}
 float uni(){return (*this)()*2-1;}
 V box(){return V{uni(),uni(),uni()};}
};
inline float noise(float x,float y){
 int a=floorf(x),b=floorf(y);float u=smooth(x-a),v=smooth(y-b);
 uint32_t i=unsigned(a)+unsigned(b)*7919u;
 return mix(mix(random01(i),random01(i+1),u),mix(random01(i+7919),random01(i+7920),u),v);
}
inline float fbm(float x,float y,int n=5){
 float a=.55f,r=0;
 for(int i=0;i<n;i++){r+=a*noise(x,y);float p=x*1.82f+y*.96f;y=y*1.82f-x*.96f;x=p;a*=.5f;}return r;
}
struct P{float x,y,z;V c;};
struct Camera{
 V eye,F,R,U;float ox,oy,f;
 void aim(V e,V at,float width,float height,float vfov,float roll=0){
  eye=e;F=norm(at-e);V r=norm(cross(F,Y)),u=cross(r,F);
  R=r*cosf(roll)+u*sinf(roll); U=cross(R,F);ox=width*.5f;oy=height*.5f;
  f=oy/tanf(.5f*vfov*pi/180);
 }
 P proj(V p,V c)const{
  V a=p-eye; float z=dot(a,F),d=1.f/z;
  return {ox+dot(a,R)*(f*d),oy-dot(a,U)*(f*d),d,c};
 }
 V ray(float x,float y)const{return F+R*((x-ox)/f)+U*((oy-y)/f);}
};
struct Canvas : Camera {
 int w,h,ss,W,H;
 vector<V> c;
 vector<float> d;
 int frame;
 bool control;
 Canvas(int a,int b,int scale):w(a),h(b),ss(scale),W(w*ss),H(h*ss),c(W*H),d(c.size()),control(getenv("STUDY_CONTROL")!=nullptr){}
 void start(int index){frame=index;std::fill(c.begin(),c.end(),V(0));std::fill(d.begin(),d.end(),0.f);}
 void look(V e,V at,float vfov,float roll=0){aim(e,at,W,H,vfov,roll);}
 void tri(P a,P b,P j){
  if(a.z<=0||b.z<=0||j.z<=0) return;
  float xmin=min({a.x,b.x,j.x}),xmax=max({a.x,b.x,j.x});
  float ymin=min({a.y,b.y,j.y}),ymax=max({a.y,b.y,j.y});
  if(xmax<.5f||xmin>=W-.5f||ymax<.5f||ymin>=H-.5f)return;
  int l=int(max(0.f,xmin+.49998f)),r=int(min(float(W-1),xmax-.49998f));
  int t=int(max(0.f,ymin+.49998f)),bott=int(min(float(H-1),ymax-.49998f));
  if(r<l||bott<t)return;
  float bx=b.x-a.x,by=b.y-a.y,cx=j.x-a.x,cy=j.y-a.y;
  float det=bx*cy-by*cx;
  if(fabsf(det)<1e-6f)return;
  float iu=cy/det,iv=-by/det,ju=-cx/det,jv=bx/det;
  V cu=b.c-a.c,cv=j.c-a.c;
  float zu=b.z-a.z,zv=j.z-a.z;
  for(int y=t;y<=bott;y++){
   float u0=iu*(l+.5f-a.x)+ju*(y+.5f-a.y),v0=iv*(l+.5f-a.x)+jv*(y+.5f-a.y);
   int off=y*W+l;for(int x=0;x<=r-l;x++,off++){
    float u=u0+iu*x,v=v0+iv*x;
    if(u<-.00004f||v<-.00004f||u+v>1.00004f)continue;
    float z=a.z+zu*u+zv*v;
    if(z>d[off]){d[off]=z;c[off]=a.c+cu*u+cv*v;}
   }
  }
 }
 void quad(P a,P b,P h,P j){tri(a,b,h);tri(h,j,a);}
 void flat(V a,V b,V j,V col){tri(proj(a,col),proj(b,col),proj(j,col));}
 void flat(V a,V b,V j,V k,V col){quad(proj(a,col),proj(b,col),proj(j,col),proj(k,col));}
 template<typename F> void grid(int m,int n,F fill){
  vector<P> row(m+1);
  for(int j=0;j<=n;j++){
   P a{},b{};
   for(int i=0;i<=m;i++){
    P p=fill(float(i)/m,float(j)/n);
    if(i&&j)quad(a,row[i],p,b);
    a=row[i];b=p;row[i]=p;
   }
  }
 }
 template<typename F> void background(F shade){
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V col=shade((x+.5f)/w,(y+.5f)/h);
   for(int i=0;i<ss;i++) for(int j=0;j<ss;j++) c[(y*ss+i)*W+x*ss+j]=col;
  }
 }
 vector<V> reduce()const{
  vector<V> out(w*h);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V col(0);
   for(int i=0;i<ss;i++)for(int j=0;j<ss;j++) col+=c[(y*ss+i)*W+x*ss+j];
   out[y*w+x]=col*(1.f/(ss*ss));
  }
  return out;
 }
 void write(const vector<V>& pixels,float grain=1.65f,float vignette=.105f)const{
  vector<uint8_t> raw(w*h*3);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float v=sq((x+.5f)*2/w-1)+sq((y+.5f)*2/h-1);
   V a=pixels[i]*(1.f-vignette*v*.65f)+V((random01(frame*713117+i)-.5f)*grain*2+.5f);
   raw[3*i+0]=std::clamp(a.x,0.f,255.f);
   raw[3*i+1]=std::clamp(a.y,0.f,255.f);
   raw[3*i+2]=std::clamp(a.z,0.f,255.f);
  }
  std::fwrite(raw.data(),1,raw.size(),stdout);
 }
};
inline vector<V> boxBlur(vector<V> in,int w,int h,int r,int passes=1){
 if(r<=0)return in;vector<V> tmp(in.size());
 for(int k=0;k<passes;k++){
  for(int y=0;y<h;y++){
   V sum(0);auto get=[&](int x){return in[y*w+std::clamp(x,0,w-1)];};
   for(int i=-r;i<=r;i++)sum+=get(i);
   for(int x=0;x<w;x++){tmp[y*w+x]=sum/(2*r+1);sum+=get(x+r+1)-get(x-r);}
  }
  for(int x=0;x<w;x++){
   V sum(0);auto get=[&](int y){return tmp[std::clamp(y,0,h-1)*w+x];};
   for(int i=-r;i<=r;i++)sum+=get(i);
   for(int y=0;y<h;y++){in[y*w+x]=sum/(2*r+1);sum+=get(y+r+1)-get(y-r);}
  }
 }return in;
}
