#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
#include <string>
#include <numbers>
using namespace std;
using F=float;
constexpr F pi=numbers::pi_v<F>,twopi=2*pi, inf=1e10f;
bool control=[](){auto s=getenv("STUDY_CONTROL");return s&&s[0]=='1';}();
inline F sq(F a){return a*a;}
inline F cub(F a){return a*a*a;}
inline F pow4(F a){return sq(sq(a));}
inline F pow8(F a){return sq(pow4(a));}
inline F sat(F a){return clamp(a,0.f,1.f);}
inline F smooth(F t){return t*t*(3-2*t);}
inline F S(F a,F b,F x){return smooth(sat((x-a)/(b-a)));}
inline F fract(F x){return x-floorf(x);}
inline F pulse(F t,F p,F w){return expf(-sq((t-p)/w));}
inline F release(F t,F a,F b,F k=0.13f){
 F u=(t-a)/(b-a);return S(0,1,u)+k*S(.55f,1.08f,u)*sinf((u-.76f)*8)*expf(-4*max(0.f,u-1.03f));
}
template<class T>inline T mix(T a,T b,F t){return a+(b-a)*t;}
struct V {
 F x,y,z;
 V():x(0),y(0),z(0){}
 V(F a,F b,F c):x(a),y(b),z(c){}
 V operator*(F k)const{return V(x*k,y*k,z*k);}
 V operator/(F k)const{return (*this)*(1/k);}
 V operator*(V b)const{return V(x*b.x,y*b.y,z*b.z);}
 V operator+(V b)const{return V(x+b.x,y+b.y,z+b.z);}
 V operator-(V b)const{return V(x-b.x,y-b.y,z-b.z);}
 V operator-()const{return V(-x,-y,-z);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator-=(V b){return *this=*this-b;}
 V& operator*=(F k){return *this=*this*k;}
};
inline V operator*(F k,V v){return v*k;}
inline F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-b.x*a.y};}
inline F len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1/sqrtf(dot(a,a)+1e-22f));}
inline V xy(F a){return {cosf(a),sinf(a),0};}
inline V xz(F a){return {cosf(a),0,sinf(a)};}
constexpr F epsilon=1e-4f;
const V X(1,0,0),Y(0,1,0),Z(0,0,1),W(1,1,1);
inline V other(V a){return unit(cross(a,fabsf(a.y)<.94?Y:X));}
inline V turn(V a,V n,F r){F c=cosf(r);return a*c+cross(n,a)*sinf(r)+n*(dot(n,a)*(1-c));}
inline V pos(V a){return {max(0.f,a.x),max(0.f,a.y),max(0.f,a.z)};}
inline F lum(V c){return dot(c,V(.23,.68,.09));}
inline uint32_t hash32(uint32_t h){h ^= h>>16;h *=0x7feb352du;h ^=h>>15;h*=0x846ca68bu;h ^=h>>16;return h;}
inline F U(int i){return (hash32(i)>>8)*(1.f/16777216);}
inline F rnd(int i){return 2*U(i)-1;}
struct RNG{
 uint32_t seed;
 F operator()(){return U(seed++);}
 F b(){return rnd(seed++);}
 F span(F a,F b){return mix(a,b,(*this)());}
 V dir(){F z=b();return xy(twopi*(*this)())*sqrtf(1-z*z)+Z*z;}
};
inline F nois(F x,F y){
 const F i=floorf(x),j=floorf(y);
 uint32_t a=uint32_t(int(i))+uint32_t(int(j))*758869;
 F tx=smooth(x-i),ty=smooth(y-j);
 return mix(mix(rnd(a),rnd(a+1),tx),mix(rnd(a+758869),rnd(a+758870),tx),ty);
}
inline F nois(V p){
 const F i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);
 uint32_t a=uint32_t(int(i))+uint32_t(int(j))*758869+uint32_t(int(k))*7919;
 F tx=smooth(p.x-i),ty=smooth(p.y-j);
 auto row=[&](uint32_t a){return mix(mix(rnd(a),rnd(a+1),tx),mix(rnd(a+758869),rnd(a+758870),tx),ty);};
 return mix(row(a),row(a+7919),smooth(p.z-k));
}
struct Image{
 int w,h;
 vector<V> rgb;
 Image(int w=1,int h=1):w(w),h(h),rgb(w*h){}
 V& at(int x,int y){return rgb[y*w+x];}
 V& edge(int x,int y){return at(clamp(x,0,w-1),clamp(y,0,h-1));}
 V sample(F x,F y){
  int i=int(floorf(x)),j=int(floorf(y));
  return mix(mix(edge(i,j),edge(i+1,j),x-i),mix(edge(i,j+1),edge(i+1,j+1),x-i),y-j);
 }
 void blur(int r,int passes=1){
  if(r<1)return;
  vector<V> tmp(w*h);F k=1.f/(2*r+1);
  while(passes--){
   for(int y=0;y<h;y++){
    V s={};for(int x=-r;x<=r;x++)s+=edge(x,y);
    for(int x=0;x<w;x++){tmp[x+y*w]=s*k;s+=edge(x+r+1,y)-edge(x-r,y);}
   }
   for(int x=0;x<w;x++){
    V s={};for(int y=-r;y<=r;y++)s+=tmp[x+clamp(y,0,h-1)*w];
    for(int y=0;y<h;y++){rgb[x+y*w]=s*k;s+=tmp[x+min(h-1,y+r+1)*w]-tmp[x+max(y-r,0)*w];}
   }
  }
 }
 Image down(int n)const{
  if(n==1)return *this;
  Image b(w/n,h/n);F k=1.f/(n*n);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++)b.rgb[x/n+(y/n)*b.w]+=rgb[x+y*w]*k;
  return b;
 }
 void write()const{
  vector<unsigned char> data(w*h*3);int i=0;
  for(auto c:rgb)for(F x:{c.x,c.y,c.z})data[i++]=(unsigned char)clamp(x+.5f,0.f,255.f);
  if(fwrite(data.data(),1,data.size(),stdout)!=data.size())exit(2);
 }
};
struct Camera{
 V c,right,up,v;
 int w,h;
 F pp,dist;
 Camera(int w,int h,V c,V eye,F height,F dist=0):c(c),w(w),h(h),pp(h/height),dist(dist){
  v=unit(eye);right=other(v)*-1;up=cross(v,right);
 }
 V project(V p)const{
  V d=p-c;F z=dot(v,d);
  F k=dist<=0?pp:pp*dist/max(.05f,dist-z);
  return {w*.5f-.5f+dot(right,d)*k,h*.5f-.5f-dot(up,d)*k,z};
 }
};
struct Pt{V p,c; F s=0,r=0;};
struct Vertex{V p,c,n; F u,v;};
struct Tri{int a,b,c,mat;};
struct Mesh{
 vector<Vertex> verts;vector<Tri> tris;
 Mesh(int k=65536){verts.reserve(k);tris.reserve(2*k);}
 template<class Func>void surface(int m,int n,int mat,Func f,bool closed=false){
  int o=verts.size();
  for(int i=0;i<=m;i++)for(int j=0;j<=n;j++){
   Pt a=f(F(i)/m,F(j)/n);
   verts.push_back({a.p,a.c,V(),a.s,a.r});
  }
  for(int i=0;i<=m;i++)for(int j=0;j<=n;j++){
   int k=o+i*(n+1)+j,l=k,r=k+n+1;
   V a=verts[k+(i<m?n+1:0)].p-verts[k-(i>0?n+1:0)].p;
   V b=verts[k+(j<n?1:(closed?1-n:0))].p-verts[k-(j>0?1:(closed?1-n:0))].p;
   verts[k].n=unit(cross(a,b));
   if(i<m&&j<n){tris.push_back({l,r,l+1,mat});tris.push_back({r,r+1,l+1,mat});}
  }
 }
 template<class Func>void pipe(int m,int n,int mat,Func f){
  vector<Pt> line(m+1);for(int i=0;i<=m;i++)line[i]=f(F(i)/m);
  V b=other(unit(line[1].p-line[0].p)),a;
  int it=-1;
  surface(m,n,mat,[&](F u,F v){
   int i=int(m*u+.5f);
   if(it!=i){it=i;V k=unit(line[min(i+1,m)].p-line[max(i-1,0)].p);a=unit(cross(b,k));b=cross(k,a);}
   Pt p=line[i];F t=v*twopi;
   return Pt{p.p+(a*cosf(t)+b*sinf(t))*p.s,p.c,u,v};
  },true);
 }
 void egg(V c,V a,V b,V d,V col,int mat,int m=10,int n=16){
  surface(m,n,mat,[&](F u,F v){
   F t=(u-.5f)*(pi-.001f),s=v*twopi;
   return Pt{c+d*sinf(t)+(a*cosf(s)+b*sinf(s))*cosf(t),col,u,v};
  },true);
 }
 void egg(V p,V axis,F r,V color,int mat,int m=10,int n=16){
  V a=other(unit(axis));egg(p,a*r,cross(unit(axis),a)*r,axis,color,mat,m,n);
 }
};
struct Film{
 Camera cam;int w,h;
 vector<F> z;vector<int> idx;
 vector<V> proj;
 Film(Camera c):cam(c),w(c.w),h(c.h),z(w*h,-inf),idx(w*h,-1){}
 static V bary(V a,V b,V c,F x,F y){
  V r=b-a,s=c-a;F d=1.f/(r.x*s.y-r.y*s.x);
  F u=((x-a.x)*s.y-(y-a.y)*s.x)*d,v=((y-a.y)*r.x-(x-a.x)*r.y)*d;
  return {1-u-v,u,v};
 }
 void draw(const Mesh &M){
  proj.clear();proj.reserve(M.verts.size());for(auto &q:M.verts)proj.push_back(cam.project(q.p));
  int id=-1;
  for(auto &t:M.tris){
   id++;
   V a=proj[t.a],b=proj[t.b],c=proj[t.c];
   int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
   if(y1<y0)continue;
   int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(w-1,int(floorf(max({a.x,b.x,c.x}))));
   if(x1<x0)continue;
   V u=b-a,v=c-a;
   F det=u.x*v.y-u.y*v.x;
   if(fabsf(det)<1e-7)continue;
   F k=1/det,hx=v.y*k,hy=-v.x*k,gx=-u.y*k,gy=u.x*k;
   for(int y=y0;y<=y1;y++){
    F l=(x0-a.x)*hx+(y-a.y)*hy,m=(x0-a.x)*gx+(y-a.y)*gy;
    int p=y*w+x0;
    for(int x=x0;x<=x1;x++,p++,l+=hx,m+=gx){
     if(l<-.000025f||m<-.000025f||l+m>1.000025f)continue;
     F dep=a.z+u.z*l+v.z*m;
     if(dep<=z[p])continue;
     z[p]=dep;idx[p]=id;
    }
   }
  }
 }
 Vertex frag(const Mesh &M,const Tri& t,F x,F y)const{
  V l=bary(proj[t.a],proj[t.b],proj[t.c],x,y);
  auto &a=M.verts[t.a],&b=M.verts[t.b],&c=M.verts[t.c];
  V n=unit(a.n*l.x+b.n*l.y+c.n*l.z);
  return {a.p*l.x+b.p*l.y+c.p*l.z,a.c*l.x+b.c*l.y+c.c*l.z,n,a.u*l.x+b.u*l.y+c.u*l.z,a.v*l.x+b.v*l.y+c.v*l.z};
 }
 F shadow(V p,F spread,F bias)const{
  V q=cam.project(p);int x=int(q.x+.5f),y=int(q.y+.5f);
  if(x<2||x>=w-2||y<2||y>=h-2)return 1;
  F sum=0;
  for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
   int k=(y+j)*w+x+i;
   sum+=sat((q.z-z[k]+bias)/spread+.5f);
  }
  return sum/9;
 }
 F ao(int x,int y,F maxD,int count=8)const{
  F o=0,d=z[y*w+x];
  for(int i=0;i<count;i++){
   F r=(i+1.f)/count,rr=r*r*maxD*cam.pp*.75f;
   V q=xy(i*2.4f)*rr;
   int sx=clamp(int(x+q.x+.5f),0,w-1),sy=clamp(int(y+q.y+.5f),0,h-1);
   F dif=(z[sy*w+sx]-d)/maxD;
   o+=sat((dif-.12f*r*r)/(r*r+.005f))*sat(1-dif);
  }
  return o/count;
 }
};
inline F filmic(F x,F soft=205.f,F cap=255.f){
 return x<soft?x:cap-(cap-soft)*expf((soft-x)/(cap-soft));
}
inline V filmic(V c,F soft=205.f,F cap=255.f){return {filmic(c.x,soft,cap),filmic(c.y,soft,cap),filmic(c.z,soft,cap)};}
inline void finish(Image &a,F flare,F vignette,F grain,int frame){
 int w=a.w,h=a.h;
 Image b(w/2,h/2);
 if(flare>0){
  for(int y=0;y<b.h;y++)for(int x=0;x<b.w;x++){
   V c=(a.at(x*2,y*2)+a.at(x*2+1,y*2)+a.at(x*2,y*2+1)+a.at(x*2+1,y*2+1))*.25f;
   b.at(x,y)=pos(c-W*115)*flare;
  }
  b.blur(max(1,int(h*.011f)),3);
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  V &c=a.at(x,y);
  if(flare>0)c+=b.sample(x*.5f,y*.5f);
  F u=(x+.5f)/w-.5f,v=(y+.5f)/h-.5f;
  c=filmic(c*(1-vignette*(2.4f*u*u+1.6f*v*v)))+W*(grain*rnd(y*w+x+frame*615247));
 }
}
