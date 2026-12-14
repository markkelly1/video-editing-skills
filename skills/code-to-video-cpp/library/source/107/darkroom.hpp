// Small single-worker perspective rasterizer with multisample visibility,
// directional relief map, gather aperture and two radii of halation.
// Original code for the three science units, 103 / 105 / 107.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <array>
#include <string>
#include <utility>
using namespace std;
constexpr float pi=3.14159265358979f,tau=2*pi;
float sat(float f){return min(1.f,max(0.f,f));}
float sq(float f){return f*f;}
float q4(float f){return sq(sq(f));}
float q8(float f){return sq(q4(f));}
float q16(float f){return sq(q8(f));}
float q32(float f){return sq(q16(f));}
float q64(float f){return sq(q32(f));}
float q128(float f){return sq(q64(f));}
float ramp(float a,float b,float x){return sat((x-a)/(b-a));}
float sm(float a,float b,float x){float v=ramp(a,b,x);return v*v*(3-2*v);}
float frac(float f){return f-floorf(f);}
float saw(float f){return frac(f+.5f)-.5f;}
float rad(float x,float y){return sqrtf(x*x+y*y);}
float bell(float x){return expf(-x*x);}
template<class T>T mix(T a,T b,float k){return a+(b-a)*k;}
uint32_t perm(uint32_t h){h=(h^(h>>16))*0x7feb352dU;h=(h^(h>>15))*0x846ca68bU;return h^(h>>16);}
float random1(uint32_t x){return (perm(x)>>8)*0x1p-24f;}
float rng(uint32_t x){return 2*random1(x)-1;}
float noise(float x,float y){
 int ix=floorf(x),iy=floorf(y);
 float a=sm(0,1,x-ix),b=sm(0,1,y-iy);uint32_t k=ix+34471u*iy;
 return mix(mix(rng(k),rng(k+1),a),mix(rng(k+34471),rng(k+34472),a),b);
}
struct V{
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr explicit V(float a):x(a),y(a),z(a){}
 constexpr V(float x,float y,float z=0):x(x),y(y),z(z){}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float s)const{return {x*s,y*s,z*s};}
 V operator/(float s)const{return *this*(1.f/s);}
 V &operator+=(V b){return *this=*this+b;}
 V &operator-=(V b){return *this=*this-b;}
 V &operator*=(float s){return *this=*this*s;}
 V &operator*=(V s){return *this=*this*s;}
};
V operator*(float s,V v){return v*s;}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),WHT(1),ZERO{};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len2(V a){return dot(a,a);}
float len(V a){return sqrtf(len2(a));}
V norm(V a){return a*(1.f/sqrtf(1e-20f+len2(a)));}
V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V orth(V z){return norm(cross(fabsf(z.y)>.94f?Z:Y,z));}
V rz(V v,float a){float c=cosf(a),s=sinf(a);return {c*v.x-s*v.y,s*v.x+c*v.y,v.z};}
V ry(V v,float a){float c=cosf(a),s=sinf(a);return {c*v.x+s*v.z,v.y,c*v.z-s*v.x};}
V rx(V v,float a){float c=cosf(a),s=sinf(a);return {v.x,c*v.y-s*v.z,c*v.z+s*v.y};}
V circle(float angle){return {cosf(angle),sinf(angle),0};}
V reflect(V incoming,V n){return incoming-n*(2*dot(incoming,n));}
V bez(V a,V b,V c,V d,float t){float s=1-t;return (s*s*s)*a+(3*s*s*t)*b+(3*s*t*t)*c+(t*t*t)*d;}
V rgb(int n){V v=V((n>>16)&255,(n>>8)&255,n&255)*(1.f/255);return v*v;}
float luma(V c){return .22f*c.x+.69f*c.y+.09f*c.z;}
struct Axis{
 V x=X,y=Y,z=Z;
 V operator*(V v)const{return x*v.x+y*v.y+z*v.z;}
 V inv(V v)const{return {dot(x,v),dot(y,v),dot(z,v)};}
};
Axis along(V axis){V z=norm(axis),x=orth(z);return {x,cross(z,x),z};}
struct Pt{
 V p,n;float u=0,v=0;
};
struct Frag{
 float d=0;V n;float u=0,v=0;int m=0;
};
struct Hit{
 V p,n,e,r; // position, normal, direction to eye, reflected direction
 float u,v,d,fres,sh,ao;
 int m;
};
struct Pass{
 int W,H,F;
 bool control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"));
 float t;
 V eye,R,U,D,L,S,T,focusPoint;
 float fl=1,focus=0,aperture=0,aoGain=.72f,bloom=.1f,grain=.003f,vig=.15f,exposure=1;
 bool cast=true,full=false; int onlyFull=-1,seamID=-2;
 int N=0;float scale=0,pen=1;
 vector<Frag> hits;vector<float> shade,depth;
 vector<V> im;
 Pass(int w,int h,int f):W(w),H(h),F(f),t(f/143.f),hits(4*w*h),depth(w*h),im(w*h){}
 void lens(V cam,V aim,float span,float defocus=0,float roll=0){
  eye=cam;D=norm(aim-cam);R=norm(cross(D,Y));U=cross(R,D);
  R=R*cosf(roll)+U*sinf(roll);U=cross(R,D);
  focus=len(aim-cam);fl=W*focus/span;aperture=defocus*W/1024;
 }
 void sun(V dir,V centre,float span,int n=1280,float softness=1.45f){
  L=norm(dir);S=orth(L);T=cross(L,S);N=n;scale=n/span;focusPoint=centre;pen=softness;
  shade.assign(N*N,-1e6f);
 }
 V project(V p)const{
  p-=eye;float z=dot(p,D),k=fl/z;return {.5f*W+dot(p,R)*k,.5f*H-dot(p,U)*k,z};
 }
 V lamp(V p)const{p-=focusPoint;return {N*.5f+dot(p,S)*scale,N*.5f+dot(p,T)*scale,dot(p,L)*scale};}
 float shadow(V p,V n)const{
  if(!N)return 1;
  float co=sat(fabsf(dot(n,L)));V a=lamp(p+n*((dot(n,L)>0?1:-1)*(1+pen*.66f)*(1-co)/scale));
  if(a.x<pen+2||a.y<pen+2||a.x>=N-pen-2||a.y>=N-pen-2)return 1;
  float z=a.z+.75f+(1-co)*.55f;
  auto cmp=[&](float x,float y){
   int i=int(x-.5f),j=int(y-.5f);float u=x-.5f-i,v=y-.5f-j;
   auto f=&shade[j*N+i];
   float a=f[0]<z,b=f[1]<z,c=f[N]<z,d=f[N+1]<z;
   return mix(mix(a,b,u),mix(c,d,u),v);
  };
  float k=pen*.7f,h=pen*.35f;
  return .25f*(cmp(a.x-k,a.y+h)+cmp(a.x+k,a.y-h)+cmp(a.x-h,a.y-k)+cmp(a.x+h,a.y+k));
 }
 template<bool light>
 void fill(Pt A,Pt B,Pt C,V a,V b,V c,int mat){
  if constexpr(!light){if(min(a.z,min(b.z,c.z))<.015f)return;}
  int w=light?N:2*W,h=light?N:2*H;
  if constexpr(!light){a.x*=2;a.y*=2;b.x*=2;b.y*=2;c.x*=2;c.y*=2;}
  int xl=max(0,int(floorf(min({a.x,b.x,c.x})))),xh=min(w-1,int(max({a.x,b.x,c.x})));
  int yl=max(0,int(floorf(min({a.y,b.y,c.y})))),yh=min(h-1,int(max({a.y,b.y,c.y})));
  if(xl>xh||yl>yh)return;
  float X1=b.x-a.x,Y1=b.y-a.y,X2=c.x-a.x,Y2=c.y-a.y;
  float det=X1*Y2-X2*Y1;
  if(fabsf(det)<1e-7f)return;
  float g=1/det;
  float da=light?a.z:1/a.z,db=light?b.z:1/b.z,dc=light?c.z:1/c.z;
  for(int y=yl;y<=yh;y++){
   float y0=y+.5f-a.y;
   int lo=xl,hi=xh;
   // Limit broad triangles to their covered interval, conservatively.
   if(xh-xl>40){
    float ySample=y+.5f;
    float left=1e8f,right=-1e8f;
    auto intersect=[&](V p,V q){
     if(ySample<min(p.y,q.y)-.25f||ySample>max(p.y,q.y)+.25f)return;
     if(fabsf(q.y-p.y)<.001f){left=min(left,min(p.x,q.x));right=max(right,max(p.x,q.x));return;}
     float j=mix(p.x,q.x,(ySample-p.y)/(q.y-p.y));
     left=min(left,j);right=max(right,j);
    };
    intersect(a,b);intersect(b,c);intersect(c,a);
    lo=max(lo,int(left)-2);hi=min(hi,int(right)+2);
   }
   for(int x=lo;x<=hi;x++){
    float x0=x+.5f-a.x;
    float u=(x0*Y2-y0*X2)*g,v=(y0*X1-x0*Y1)*g,t=1-u-v;
    if(min({t,u,v})<-.000012f)continue;
    t*=da;u*=db;v*=dc;
    float z=t+u+v;
    if constexpr(light){
     float &k=shade[y*w+x];k=max(k,z);
    }else{
     Frag &s=hits[((y>>1)*W+(x>>1))*4+((y&1)<<1)+(x&1)];
     if(z<=s.d)continue;
     float k=1/z;t*=k;u*=k;v*=k;
     s={z,A.n*t+B.n*u+C.n*v,t*A.u+u*B.u+v*C.u,t*A.v+u*B.v+v*C.v,mat};
    }
   }
  }
 }
 void tri(int m,Pt a,Pt b,Pt c){
  if(cast&&N)fill<true>(a,b,c,lamp(a.p),lamp(b.p),lamp(c.p),m);
  fill<false>(a,b,c,project(a.p),project(b.p),project(c.p),m);
 }
 void quad(int m,Pt a,Pt b,Pt c,Pt d){
  tri(m,a,b,c);tri(m,a,c,d);
 }
 template<class FN>void grid(int m,int nu,int nv,FN sample){
  vector<Pt> row(nu+1);
  for(int j=0;j<=nv;j++){
   Pt a,b;
   for(int i=0;i<=nu;i++){
    Pt c=row[i],d=sample(i/float(nu),j/float(nv));row[i]=d;
    if(i&&j)quad(m,a,c,d,b);
    a=c;b=d;
   }
  }
 }
 template<class FN>void patch(int m,int nu,int nv,FN sample,bool wrap=false){
  int stride=nu+1;
  vector<Pt> vv(stride*(nv+1));
  for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
   float u=i/float(nu),v=j/float(nv);vv[j*stride+i]={sample(u,v),{},u,v};
  }
  for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
   int k=j*stride+i;
   auto d=vv.data()+k;
   V du=d[i==nu?(wrap?1-nu:0):1].p-d[i?-1:wrap?nu-1:0].p,dv=d[j==nv?0:stride].p-d[j?-stride:0].p;
   d->n=norm(cross(du,dv));
   if(i&&j)quad(m,d[-1-stride],d[-stride],*d,d[-1]);
  }
 }
 // piecewise turned stock; radius and station are profile x and y.
 void lathe(int m,V o,V axis,initializer_list<V> profile,int sides=64){
  Axis a=along(axis);V last;bool exists=false;
  vector<V> ring(sides+1);for(int i=0;i<=sides;i++)ring[i]=a*circle(tau*i/sides);
  for(V k:profile){
   if(exists&&len2(k-last)>1e-14f){
    V q=norm(k-last);
    auto vertex=[&](V prof,int i){return Pt{o+ring[i]*prof.x+a.z*prof.y,ring[i]*q.y-a.z*q.x,i/float(sides),prof.y};};
    Pt x=vertex(last,0),y=vertex(k,0);
    for(int i=1;i<=sides;i++){Pt u=vertex(last,i),v=vertex(k,i);quad(m,x,u,v,y);x=u;y=v;}
   }
   exists=true;last=k;
  }
 }
 void cylinder(int m,V a,V b,float r,int sides=32,float bevel=0){
  float h=len(b-a);if(h<1e-7f)return;
  if(bevel>0)lathe(m,a,b-a,{{0,0},{r-bevel,0},{r,bevel},{r,h-bevel},{r-bevel,h},{0,h}},sides);
  else lathe(m,a,b-a,{{0,0},{r,0},{r,h},{0,h}},sides);
 }
 void ring(int m,V o,V normal,float r,float thick,int sides=64,int crossN=10){
  Axis a=along(normal);
  grid(m,sides,crossN,[&](float u,float v){
   V d=a*circle(tau*u),n=d*cosf(tau*v)+a.z*sinf(tau*v);
   return Pt{o+d*r+n*thick,n,u,v};
  });
 }
 void ell(int m,V o,V r,int sides=40,int rows=20,Axis a={}){
  grid(m,sides,rows,[&](float u,float v){
   float phi=(v-.5f)*pi;V p=circle(tau*u)*cosf(phi)+Z*sinf(phi);
   return Pt{o+a*(r*p),norm(a*V(p.x/r.x,p.y/r.y,p.z/r.z)),u,v};
  });
 }
 template<class FN>void tube(int m,FN path,float r,int steps=32,int sides=12){
  V b=orth(path(.001f)-path(0));
  for(int i=0;i<=steps;i++){
   float t=i/float(steps);V o=path(t),d=norm(path(min(t+.0005f,1.f))-path(max(t-.0005f,0.f)));
   V a=norm(cross(b,d));b=cross(d,a);
   for(int j=0;j<=sides;j++){
    float v=j/float(sides);V n=cosf(tau*v)*a+sinf(tau*v)*b;
    Pt now{o+n*r,n,t,v};
    if(i&&j)quad(m,prev,tmp[j],now,cur);
    if(j)tmp[j-1]=cur;
    cur=now;prev=tmp[j];
   }
   tmp[sides]=cur;
  }
 }
 array<Pt,257> tmp{}; Pt prev,cur;
 void box(int m,V centre,V size,float bevel=0,Axis b={}){
  V s=.5f*size;
  bevel=min(bevel,.98f*min({s.x,s.y,s.z}));V inner=s-V(bevel);
  for(int j=0;j<3;j++){
   auto shift=[&](V p){return j==0?p:(j==1?V(p.z,p.x,p.y):V(p.y,p.z,p.x));};
   V r=j==0?s:(j==1?V(s.y,s.z,s.x):V(s.z,s.x,s.y));
   for(int sign:{-1,1}){
    int k=bevel>0?3:1;
    grid(m,k,k,[&](float u,float v){
     auto coord=[&](float u,float r){return u<.1f?-r:u<.5f?bevel-r:u<.9f?r-bevel:r;};
     V p=shift({coord(u,r.x),coord(v,r.y),r.z*sign});
     V q=V(clamp(p.x,-inner.x,inner.x),clamp(p.y,-inner.y,inner.y),clamp(p.z,-inner.z,inner.z));
     V n=bevel>0?norm(p-q):shift({0,0,float(sign)});
     return Pt{centre+b*(q+n*bevel),b*n,p.x+p.z,p.y+p.z};
    });
   }
  }
 }
 float ao(int x,int y,V n,float z,V d)const{
  if(aoGain<=0)return 1;
  float sum=0,span=W/1024.f;
  static const int deltas[][2]={{2,0},{-2,0},{0,2},{0,-2},{4,4},{-4,-4},{4,-4},{-4,4},{13,1},{-13,-1},{-1,13},{1,-13},{23,21},{-23,-21},{21,-23},{-21,23}};
  float nx=dot(n,R),ny=-dot(n,U),nd=dot(n,d);
  for(auto &delta:deltas){
   int dx=int(delta[0]*span),dy=int(delta[1]*span),u=x+dx,v=y+dy;
   if(unsigned(u)>=W||unsigned(v)>=H)continue;
   float zn=depth[v*W+u];if(zn<=0)continue;
   float dz=(zn-z)*fl/zn;
   float s=(nx*dx+ny*dy+nd*dz)/sqrtf(1+dx*dx+dy*dy+dz*dz);
   sum+=max(s-.08f,0.f)*sat(1-fabsf(dz)*.009f/span);
  }
  return max(.25f,1-sum*(aoGain*.17f));
 }
 template<class FN,class BG>void develop(FN material,BG background){
  for(int k=0;k<W*H;k++)depth[k]=hits[k*4].d>0?1/hits[k*4].d:0;
  V dr=R/fl,du=U/fl;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int k=y*W+x;auto f=&hits[k*4];V dc=D+dr*(x+.5f-.5f*W)-du*(y+.5f-.5f*H);
   auto shadeOne=[&](Frag a,V d){
    if(!a.m)return background(d);
    float z=1/a.d;V p=eye+d*z,n=norm(a.n),e=-norm(d);
    if(dot(n,e)<0)n=-n;
    V r=reflect(-e,n);
    Hit h={p,n,e,r,a.u,a.v,z,1-sat(dot(n,e)),shadow(p,n),ao(x,y,n,z,d),a.m};
    return material(h);
   };
   bool multi=full||onlyFull==f->m;
   for(int j=1;j<4&&!multi;j++)multi=f[j].m!=f->m||(seamID==f->m&&fabsf(f->u-f[j].u)>.44f)||fabsf(f[j].d-f->d)>.006f*f->d||len2(f[j].n-f->n)>.017f;
   if(!multi){
    Frag a=f[0];for(int j=1;j<4;j++){a.d+=f[j].d;a.u+=f[j].u;a.v+=f[j].v;a.n+=f[j].n;}
    a.d*=.25f;a.u*=.25f;a.v*=.25f;
    im[k]=shadeOne(a,dc);
   }else{
    V c;for(int j=0;j<4;j++)c+=shadeOne(f[j],dc+dr*((j&1)?.25f:-.25f)+du*((j&2)?-.25f:.25f));
    im[k]=c*.25f;
   }
  }
 }
 V at(const vector<V>& img,int w,int h,float x,float y)const{
  x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
  int i=int(x),j=int(y);auto a=&img[j*w+i];x-=i;y-=j;
  return mix(mix(a[0],a[1],x),mix(a[w],a[w+1],x),y);
 }
 void optics(){
  if(aperture>0){
   static const V pts[]={{0,0},{.5f,0},{-.5f,0},{0,.5f},{0,-.5f},{.38f,.36f},{-.38f,.36f},{.38f,-.36f},{-.38f,-.36f},{.95f,.2f},{-.95f,-.2f},{.2f,-.95f},{-.2f,.95f},{.76f,-.56f},{-.76f,.56f},{.57f,.74f},{-.57f,-.74f}};
   vector<V> input=im;
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
    int k=y*W+x;float z=depth[k];float coc=min(7.f,(z>0?fabsf(1-focus/z):1.f)*aperture);
    if(coc<.2f)continue;
    V c;for(auto p:pts)c+=at(input,W,H,x+p.x*coc,y+p.y*coc);
    im[k]=c*(1.f/17);
   }
  }
  if(bloom>0){
   int w=W/4,h=H/4;vector<V> a(w*h),b(w*h);
   for(int y=0;y<h*4;y++)for(int x=0;x<w*4;x++){
    V c=im[y*W+x];float k=max(c.x,max(c.y,c.z));a[y/4*w+x/4]+=c*(sat((k-.32f)*2)/16);
   }
   for(int i:{1,2,4,8}){
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int k=y*w+x;b[k]=.5f*a[k]+.25f*(a[y*w+max(0,x-i)]+a[y*w+min(w-1,x+i)]);
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int k=y*w+x;a[k]=.5f*b[k]+.25f*(b[max(0,y-i)*w+x]+b[min(h-1,y+i)*w+x]);
    }
    if(i==1||i==8)for(int y=0;y<H;y++)for(int x=0;x<W;x++)im[y*W+x]+=at(a,w,h,(x-1.5f)*.25f,(y-1.5f)*.25f)*(bloom*(i==1?.52f:.48f));
   }
  }
 }
 void print(){
  optics();vector<unsigned char> bytes(3*W*H);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int k=y*W+x;float g=grain*rng(k+F*3748771u);
   float gain=exposure*(1-vig*(sq((x-.5f*W)*2/W)+sq((y-.5f*H)*2/W)));
   V c=im[k]*gain;
   auto code=[&](float c){if(c>.72f)c=1-.0784f/(c-.44f);return (unsigned char)(255*sat(sqrtf(max(c,0.f))+g)+.5f);};
   bytes[k*3]=code(c.x);bytes[k*3+1]=code(c.y);bytes[k*3+2]=code(c.z);
  }
  if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())exit(2);
 }
};
