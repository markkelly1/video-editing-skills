// Core camera, geometry, shadow map and film code adapted from Style Auditions 01, studio.h. 
// Architectural camera and triangle press. All geometry and materials are built locally.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <vector>
#include <utility>
using std::vector;
using std::min;
using std::max;
constexpr float pi=3.14159265359f, tau=2*pi;
const bool control=std::getenv("STUDY_CONTROL") && std::atoi(std::getenv("STUDY_CONTROL"))!=0;
inline float sq(float t){return t*t;}
inline float cube(float t){return t*t*t;}
inline float sat(float t){return min(1.f,max(0.f,t));}
inline float fract(float t){return t-floorf(t);}
inline float curve(float t){t=sat(t);return t*t*(3-2*t);}
inline float ease(float a,float b,float t){return curve((t-a)/(b-a));}
inline float step(float a,float b,float t){return sat((t-a)/(b-a));}
inline uint32_t hashInt(uint32_t x){x ^= x >> 16; x *= 0x7feb352d; x ^= x >> 15; x *= 0x846ca68b; return x ^ (x >> 16);}
inline float randf(int n){return (hashInt(n)>>8)*(1.f/16777216.f);}
inline float randf(int x,int y){return randf((uint32_t)x + 0x1894bfdu*(uint32_t)y);}
inline float signedf(int n){return randf(n)*2-1;}
inline float signedf(int x,int y){return randf(x,y)*2-1;}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float noise(float x,float y){
 int ix=floorf(x),iy=floorf(y);float u=curve(x-ix),v=curve(y-iy);
 return mix(mix(signedf(ix,iy),signedf(ix+1,iy),u),mix(signedf(ix,iy+1),signedf(ix+1,iy+1),u),v);
}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr V(float n):x(n),y(n),z(n){}
 constexpr V(float X,float Y,float Z):x(X),y(Y),z(Z){}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
 V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator*(V v)const{return {x*v.x,y*v.y,z*v.z};}
 V operator/(float a)const{return (*this)*(1.f/a);}
 V &operator+=(V v){return *this=*this+v;}
 V &operator-=(V v){return *this=*this-v;}
 V &operator*=(float a){return *this=*this*a;}
 V &operator*=(V v){return *this=*this*v;}
};
inline V operator*(float a,V v){return v*a;}
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1},O={0,0,0};
inline V rgb(unsigned x){return V((x>>16)&255,(x>>8)&255,x&255)/255.f;}
inline V pos(V c){return {max(c.x,0.f),max(c.y,0.f),max(c.z,0.f)};}
inline V saturate(V c){return {sat(c.x),sat(c.y),sat(c.z)};}
inline float lum(V c){return .252f*c.x+.64f*c.y+.108f*c.z;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len2(V v){return dot(v,v);}
inline float len(V v){return sqrtf(len2(v));}
inline V unit(V v){return v*(1.f/sqrtf(max(1e-20f,len2(v))));}
inline V orthogonal(V v){return unit(cross(v, fabsf(v.y)>.91f?X:Y));}
inline V rotate(V v,V axis,float a){float s=sinf(a),c=cosf(a);return v*c+cross(axis,v)*s+axis*(dot(v,axis)*(1-c));}
inline V reflect(V v,V n){return v-2*dot(v,n)*n;}
inline V xy(float a){return {cosf(a),sinf(a),0};}
inline V xz(float a){return {cosf(a),0,sinf(a)};}
struct Basis {
 V p,x=X,y=Y,z=Z;
 V dir(V v) const {return x*v.x+y*v.y+z*v.z;}
 V at(V v) const {return p+dir(v);}
 V at(float a=0,float b=0,float c=0)const{return p+x*a+y*b+z*c;}
 Basis shift(V v) const {return {at(v),x,y,z};}
 Basis turn(V axis,float a) const{return {p,rotate(x,axis,a),rotate(y,axis,a),rotate(z,axis,a)};}
 Basis yaw(float a)const{return turn(y,a);}
 Basis roll(float a)const{return turn(z,a);}
 Basis pitch(float a)const{return turn(x,a);}
 Basis local(Basis b)const{return {at(b.p),dir(b.x),dir(b.y),dir(b.z)};}
 V inv(V v)const{v-=p;return {dot(x,v),dot(y,v),dot(z,v)};}
};
struct Ink {
 V color;
 int mat;
 Ink():color(.5f),mat(0){}
 Ink(V c,int m=0):color(c),mat(m){}
 Ink(unsigned hex,int m=0):color(rgb(hex)),mat(m){}
 Ink operator*(float t)const{return {color*t,mat};}
};
struct Face {
 V p,q,r;
 V n,l,k;
 Ink ink;
 bool smooth;
};
struct Scene {
 vector<Face> tris;
 Scene(){tris.reserve(60000);}
 void tri(V a,V b,V c,Ink ink){
   V n=unit(cross(b-a,c-a));
   tris.push_back({a,b,c,n,O,O,ink,false});
 }
 void quad(V a,V b,V c,V d,Ink ink){tri(a,b,c,ink);tri(c,d,a,ink);}
 void stri(V a,V b,V c,V n,V l,V k,Ink ink){tris.push_back({a,b,c,n,l,k,ink,true});}
 void squad(V a,V b,V c,V d,V n,V l,V k,V m,Ink ink){stri(a,b,c,n,l,k,ink);stri(c,d,a,k,m,n,ink);}
 void block(V p,V u,V v,V w,Ink ink){
  V a=p-u-v,b=p+u-v,c=p+u+v,d=p-u+v;
  quad(a+w,b+w,c+w,d+w,ink);
  quad(a-w,d-w,c-w,b-w,ink);
  quad(a-w,b-w,b+w,a+w,ink);
  quad(b-w,c-w,c+w,b+w,ink);
  quad(c-w,d-w,d+w,c+w,ink);
  quad(d-w,a-w,a+w,d+w,ink);
 }
 void box(V p,V dim,Ink ink){block(p,X*(dim.x*.5f),Y*(dim.y*.5f),Z*(dim.z*.5f),ink);}
 void box(const Basis& b,V p,V dim,Ink ink){block(b.at(p),b.x*(dim.x*.5f),b.y*(dim.y*.5f),b.z*(dim.z*.5f),ink);}
 void beam(V a,V b,float w,float h,Ink ink,V guide=Y){
  V axis=unit(b-a),u=cross(axis,guide);if(len2(u)<.001f)u=orthogonal(axis);else u=unit(u);
  block((a+b)*.5f,u*(w*.5f),cross(axis,u)*(h*.5f),(b-a)*.5f,ink);
 }
 void tube(V a,V b,float r,float s,Ink ink,int sides=12,bool end=true,bool smooth=true){
    V z=unit(b-a),u=orthogonal(z),v=cross(z,u),norm=z*((r-s)/max(.001f,len(b-a)));
    V m=u;for(int i=1;i<=sides;i++){
       float t=i*tau/sides;V n=i==sides?u:u*cosf(t)+v*sinf(t);
       V p=a+m*r,q=a+n*r,h=b+n*s,k=b+m*s;
       if(smooth)squad(p,q,h,k,m+norm,n+norm,n+norm,m+norm,ink);else quad(p,q,h,k,ink);
       if(end){tri(a,q,p,ink);tri(b,k,h,ink);}
       m=n;
    }
 }
 void rod(V a,V b,float r,Ink ink,int sides=8,bool end=true){tube(a,b,r,r,ink,sides,end);}
 void arc(V p,V u,V v,float r,float s,float a,float b,Ink ink,int n=24){
   V l=(u*cosf(a)+v*sinf(a));
   for(int i=1;i<=n;i++){
    float t=mix(a,b,float(i)/n);V k=(u*cosf(t)+v*sinf(t));
    quad(p+l*r,p+l*s,p+k*s,p+k*r,ink);l=k;
   }
 }
 void ring(V p,V u,V v,float r,float s,float a,float b,float depth,Ink ink,int n=24){
   V w=unit(cross(u,v))*depth*.5f;
   V l=(u*cosf(a)+v*sinf(a));
   for(int i=1;i<=n;i++){
    float t=mix(a,b,float(i)/n);V k=(u*cosf(t)+v*sinf(t));
    quad(p+w+l*r,p+w+l*s,p+w+k*s,p+w+k*r,ink);
    quad(p-w+l*r,p-w+l*s,p-w+k*s,p-w+k*r,ink);
    squad(p-w+l*r,p+w+l*r,p+w+k*r,p-w+k*r,l,l,k,k,ink);
    squad(p-w+l*s,p+w+l*s,p+w+k*s,p-w+k*s,l,l,k,k,ink);
    if(i==1)quad(p+w+l*r,p-w+l*r,p-w+l*s,p+w+l*s,ink);
    if(i==n)quad(p+w+k*r,p-w+k*r,p-w+k*s,p+w+k*s,ink);
    l=k;
   }
 }
 void oval(V p,V a,V b,V c,Ink ink,int m=12,int n=8,bool smooth=true){
    V ua=unit(a)/max(.001f,len(a)),ub=unit(b)/max(.001f,len(b)),uc=unit(c)/max(.001f,len(c));
    for(int i=0;i<m;i++){
      float f=i*tau/m,g=(i+1)*tau/m;
      V x=a*cosf(f)+c*sinf(f),z=a*cosf(g)+c*sinf(g);
      V u=ua*cosf(f)+uc*sinf(f),v=ua*cosf(g)+uc*sinf(g);
      V l=p-b,k=l,nl=-ub,nk=nl;
      for(int j=1;j<=n;j++){
        float t=(float(j)/n-.5f)*pi,h=cosf(t),w=sinf(t);
        V q=p+x*h+b*w,r=p+z*h+b*w,nq=u*h+ub*w,nr=v*h+ub*w;
        if(smooth)squad(l,k,r,q,nl,nk,nr,nq,ink);else quad(l,k,r,q,ink);
        l=q;k=r;nl=nq;nk=nr;
      }
    }
 }
 void ball(V p,V dim,Ink ink,int m=10,int n=6,bool smooth=true){oval(p,X*dim.x,Y*dim.y,Z*dim.z,ink,m,n,smooth);}
};
struct Camera {
 Basis b;
 float fov=60, focus=10;
 void look(V p,V aim,float horizontal=60,float roll=0){
   V z=unit(aim-p),x=rotate(unit(cross(z,Y)),z,roll);
   b={p,x,cross(x,z),z};fov=horizontal;focus=len(aim-p);
 }
 float focal(int w)const{return (.5f*w)/tanf(fov*pi/360);}
 V screen(V p,int w,int h)const{V d=b.inv(p);float s=focal(w)/d.z;return V(.5f*w+s*d.x,.5f*h-s*d.y,d.z);}
};
struct Sun {
 V dir=unit(V(1,1,1)),target;
 float extent=60;
 int resolution=1500;
 float bias=.018f;
};
struct Raster {
 int w,h;
 vector<float> z;
 vector<int> ids;
 vector<V> normal;
 Basis light;
 float smul=1,sbias=0;
 int sw=0;
 vector<float> shade;
 Camera cam;
 float focal,ox=0,oy=0;
 Raster(int width,int height):w(width),h(height),z(w*h),ids(w*h,-1),normal(w*h){}
 template<bool shadow> void raster(V a,V b,V c,int index,V na,V nb,V nc,bool smooth){
    const int width=shadow?sw:w,height=shadow?sw:h;
    float lx=min({a.x,b.x,c.x}),ly=min({a.y,b.y,c.y}),rx=max({a.x,b.x,c.x}),ry=max({a.y,b.y,c.y});
    if(lx>=width||ly>=height||rx<0||ry<0)return;
    int x1=max(0,(int)ceilf(lx)), x2=min(width-1,(int)floorf(rx)),y1=max(0,(int)ceilf(ly)),y2=min(height-1,(int)floorf(ry));
    if(x2<x1||y2<y1)return;
    float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
    float det=ax*by-ay*bx;
    if(fabsf(det)<1e-9f)return;
    float inv=1.f/det;
    float ux=by*inv,uy=-bx*inv,vx=-ay*inv,vy=ax*inv;
    float u0=(x1-a.x)*ux,v0=(x1-a.x)*vx;
    float dz1=b.z-a.z,dz2=c.z-a.z;
    float *depth=shadow?shade.data():z.data();
    V nn=na*a.z,dn=nb*b.z-nn,en=nc*c.z-nn;
    for(int y=y1;y<=y2;y++){
      int i=y*width+x1;
      float u=u0+(y-a.y)*uy,v=v0+(y-a.y)*vy;
      for(int x=x1;x<=x2;x++,i++,u+=ux,v+=vx){
        if(min(min(v,u),1.f-v-u)<-1e-5f)continue;
        float d=a.z+u*dz1+v*dz2;
        if(depth[i]<d){
           depth[i]=d;
           if constexpr(!shadow){ids[i]=index;normal[i]=smooth?(nn+dn*u+en*v):na;}
        }
      }
    }
 }
 void draw(const Scene &s,Camera camera,Sun sun){
    cam=camera;focal=cam.focal(w);
    light={sun.target,orthogonal(sun.dir),O,sun.dir};light.y=cross(light.z,light.x);
    sw=sun.resolution;smul=sw/sun.extent;sbias=sun.bias;
    if(sw>0){
      shade.assign(sw*sw,-1e6f);
      auto transform=[&](V p){V l=light.inv(p);return V(l.x*smul+.5f*sw,l.y*smul+.5f*sw,l.z);};
      for(auto &f:s.tris){
        raster<true>(transform(f.p),transform(f.q),transform(f.r),0,O,O,O,false);
      }
    }
    auto transform=[&](V p){float z=1.f/p.z;return V(.5f*(w-1)+ox+focal*p.x*z,.5f*(h-1)+oy-focal*p.y*z,z);};
    constexpr float cut=.15f;
    for(int i=0;i<int(s.tris.size());i++){
      const Face &f=s.tris[i];
      V a=cam.b.inv(f.p),b=cam.b.inv(f.q),c=cam.b.inv(f.r);
      if(max({a.z,b.z,c.z})<cut)continue;
      if(min({a.z,b.z,c.z})>=cut)raster<false>(transform(a),transform(b),transform(c),i,f.n,f.l,f.k,f.smooth);
      else {
        V out[6],ns[6],pts[]={a,b,c},n[]={f.n,f.l,f.k};
        int k=0;
        for(int j=0;j<3;j++){
          int h=(j+1)%3;
          if(pts[j].z>=cut){out[k]=transform(pts[j]);ns[k++]=n[j];}
          if((pts[j].z>=cut)!=(pts[h].z>=cut)){
            float u=(cut-pts[j].z)/(pts[h].z-pts[j].z);
            out[k]=transform(mix(pts[j],pts[h],u));ns[k++]=mix(n[j],n[h],u);
          }
        }
        for(int j=2;j<k;j++)raster<false>(out[0],out[j-1],out[j],i,ns[0],ns[j-1],ns[j],f.smooth);
      }
    }
 }
 float shadow(V p,float extra=0)const{
   if(sw<2)return 1;
   V l=light.inv(p);
   float x=l.x*smul+sw*.5f,y=l.y*smul+sw*.5f;
   if(x<0 || x>=sw-1 || y<0 || y>=sw-1)return 1;
   int i=int(x)+sw*int(y);
   const float *a=shade.data()+i;
   float s=l.z+sbias+extra;
   float value=mix(mix(float(a[0]<s),float(a[1]<s),x-int(x)),mix(float(a[sw]<s),float(a[sw+1]<s),x-int(x)),y-int(y));
   return mix(1.f,value,sat(min({x,y,sw-x-1,sw-y-1})*.025f));
 }
 float contact(int i,float d,float extent=.45f)const {
   float radius=std::clamp(extent*focal/d,3.f,28.f);
   int x=i%w,y=i/w;
   if(min({x,y,w-1-x,h-1-y})<int(radius))return 0.f;
   int a=int(radius*.82f),b=int(radius*.36f);
   float l=d/focal;
   auto test=[&](int off,float t){
     float n=z[i+off];
     float s=(d*n-1.f)/(max(1e-7f,n)*l*t);
     return sat((s-.35f)*.66f)*sat(1.1f-s*.12f);
   };
   float v=test(b,b)+test(-b,b)+test(b*w,b)+test(-b*w,b);
   v+=test(a*w+b,a)+test(-a*w-b,a)+test(a-b*w,a)+test(b*w-a,a);
   return .125f*v;
 }
};
struct Pixel {
 V p,n,ray;
 Ink ink;
 float d,nv,nd,l,ao;
 int i,x,y;
};
struct Frame {
 int w,h;
 vector<V> pix;
 Frame(int width,int height):w(width),h(height),pix(w*h){}
 V &at(int x,int y){return pix[y*w+x];}
 V sample(int x,int y)const{return pix[std::clamp(x,0,w-1)+std::clamp(y,0,h-1)*w];}
 V bilerp(float x,float y)const{
   int i=floorf(x),j=floorf(y);return mix(mix(sample(i,j),sample(i+1,j),x-i),mix(sample(i,j+1),sample(i+1,j+1),x-i),y-j);
 }
 void blur(int radius){
   vector<V> tmp(w*h);
   float inv=1.f/(2*radius+1);
   for(int y=0;y<h;y++){
     V s=O;for(int i=-radius;i<=radius;i++)s+=sample(i,y);
     for(int x=0;x<w;x++){tmp[y*w+x]=s*inv;s+=sample(x+radius+1,y)-sample(x-radius,y);}
   }
   pix.swap(tmp);
   for(int x=0;x<w;x++){
     V s=O;for(int i=-radius;i<=radius;i++)s+=sample(x,i);
     for(int y=0;y<h;y++){tmp[y*w+x]=s*inv;s+=sample(x,y+radius+1)-sample(x,y-radius);}
   }
   pix.swap(tmp);
 }
 Frame down(int factor)const{
   Frame result(w/factor,h/factor);float inv=1.f/(factor*factor);
   for(int y=0;y<result.h;y++)for(int x=0;x<result.w;x++){
     V c=O;
     for(int j=0;j<factor;j++)for(int i=0;i<factor;i++)c+=pix[(y*factor+j)*w+x*factor+i];
     result.at(x,y)=c*inv;
   }
   return result;
 }
 void halo(float strength,float threshold=.8f,float width=.012f){
   const int R=4;Frame buf=down(R);int rad=max(1,int(width*buf.w));
   for(auto& p:buf.pix)p*=max(0.f,lum(p)-threshold);
   buf.blur(rad);buf.blur(rad);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++)at(x,y)+=buf.bilerp((x+.5f)/R-.5f,(y+.5f)/R-.5f)*strength;
 }
 void output() const{
   vector<unsigned char> line(w*3);
   for(int y=0;y<h;y++){
     for(int x=0;x<w;x++){
       V c=saturate(pix[y*w+x])*255.f+.5f;
       line[3*x]=c.x;line[3*x+1]=c.y;line[3*x+2]=c.z;
     }
     std::fwrite(line.data(),1,line.size(),stdout);
   }
 }
};
#include <cmath>
#include <functional>
#include <initializer_list>
using std::abs;
using std::clamp;
inline float rad(float a,float b){return sqrtf(a*a+b*b);}
inline float gauss(float a){return expf(-a*a);}
inline float fourth(float a){return sq(sq(a));}
inline float eighth(float a){return sq(fourth(a));}
inline float shine(float a){return eighth(sq(max(0.f,a)));}
inline float powSign(float a,float b){return copysignf(powf(abs(a),b),a);}
inline float fractal(float x,float z,int N=4,float g=.52f){
 float r=0,a=1;
 for(int i=0;i<N;i++){r+=a*noise(x,z);float u=x*1.9f-z*.89f;z=x*.89f+1.9f*z+9.4f;x=u+5.12f;a*=g;}
 return r;
}
inline float n3(V p){int j=floorf(p.y);return mix(noise(p.x+j*7,p.z+j*17),noise(p.x+j*7+7,p.z+j*17+17),curve(p.y-j));}
inline float f3(V p,int n=4,float g=.52f){float s=0,a=1;for(int i=0;i<n;i++){s+=a*n3(p);p=V(p.z,p.x,p.y)*2.068f+V(3.12,57.258,2.84);a*=g;}return s;}
inline V spline(const std::initializer_list<V>& p,float t){
 int n=int(p.size())-1;float s=sat(t)*n;int i=min(n-1,int(s));float u=s-i;
 auto at=[&](int j){return p.begin()[clamp(j,0,n)];};V a=at(i-1),b=at(i),c=at(i+1),d=at(i+2);
 return b+(c-a+(2*a-5*b+4*c-d+(3*b-a-3*c+d)*u)*u)*(.5f*u);
}
inline V arc(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline V bez(V a,V b,V c,V d,float t){return mix(arc(a,b,c,t),arc(b,c,d,t),t);}
inline V proj(V p,V a,V b){V v=b-a;return a+v*sat(dot(p-a,v)/max(1e-10f,len2(v)));}
inline V elbow(V a,V b,float l,float r,V bend){
 V v=b-a,d=unit(v);float h=min(l,(l*l-r*r+len2(v))/(2*max(1e-8f,len(v))));
 return a+d*h+unit(bend-d*dot(bend,d))*sqrtf(max(0.f,l*l-h*h));
}
inline Basis frame(V p,V x,V top=Y){x=unit(x);V z=unit(cross(x,top));return {p,x,cross(z,x),z};}
void ell(Scene &s,Basis b,V c,V r,Ink ink,int m=18){s.oval(b.at(c),b.x*r.x,b.y*r.y,b.z*r.z,ink,m,m/2);}
template<class F,class G>void mesh(Scene& s,int m,int n,F fn,G col,bool wrap=true){
 int w=m+1;
 vector<V> p(w*(n+1)),v(p.size());
 for(int j=0;j<=n;j++)for(int i=0;i<=m;i++) p[i+w*j]=fn(float(i)/m,float(j)/n);
 for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){
 int k=i+w*j;
 V a=p[w*j+(i<m?i+1:wrap?1:i)]-p[w*j+(i>0?i-1:wrap?m-1:i)], b=p[k+(j==n?0:w)]-p[k-(j? w:0)];
 v[k]=unit(cross(a,b));
 }
 for(int j=0;j<n;j++)for(int i=0;i<m;i++){
 int k=i+w*j,l=k+w;
 s.squad(p[k],p[k+1],p[l+1],p[l],v[k],v[k+1],v[l+1],v[l],col((i+.5f)/m,(j+.5f)/n));
 }
}
template<class F,class G>void sweep(Scene&s,int n,int m,F path,G colour,V guide=Y){
 vector<Basis> b(n+1);
 for(int j=0;j<=n;j++){
 float t=float(j)/n;
 V d=unit(path(t+.001f)-path(t-.001f));
 if(len2(d)<.01f)d=unit(path(sat(t+.001f))-path(sat(t-.001f)));
 if(abs(dot(d,guide))>.995f)guide=orthogonal(d);
 b[j]=frame(path(t),d,guide);guide=b[j].y;
 }
 mesh(s,m,n,[&](float u,float v){float a=tau*u;Basis g=b[int(v*n+.5f)];V r=colour(v);return g.at(0,r.y*cosf(a),r.z*sinf(a));},[&](float,float){return Ink(0x777777);});
}
template<class F,class G>void tube(Scene&s,int n,int m,F path,G radius,Ink ink,V guide=Y){
 auto i=s.tris.size();sweep(s,n,m,path,radius,guide);while(i<s.tris.size())s.tris[i++].ink=ink;
}
void twig(Scene&s,V a,V b,V c,float r,float q,Ink col,int n=8,int m=7){
 tube(s,n,m,[&](float t){return arc(a,b,c,t);},[&](float t){return V(mix(r,q,t));},col);
}
inline V raydir(const Raster&r,int x,int y){
 return r.cam.b.z+(r.cam.b.x*(x-.5f*(r.w-1))+r.cam.b.y*(.5f*(r.h-1)-y))*(1.f/r.focal);
}
struct Negative{
 int w,h,ss;
 Frame f;
 vector<float> depth;
 Negative(int W,int H,int samples):w(W),h(H),ss(samples),f(W,H),depth(W*H,1e6f){}
 // Blend between depth-dependent lens levels in a reduced film pyramid.
 void focus(float distance,float aperture,float zone=.03f,float maxBlur=15){
  if(aperture<=0)return;
  Frame a=f.down(2),b=a.down(2),c=b.down(2);a.blur(1);b.blur(1);c.blur(1);c.blur(2);
  for(int i=0;i<w*h;i++){
   float blur=min(maxBlur,aperture*max(0.f,abs(1-distance/depth[i])-zone))*w/1024.f;
   if(blur<.06f)continue;
   float x=i%w+.5f,y=i/w+.5f;
   V r=a.bilerp(x*.5f-.5f,y*.5f-.5f);
   if(blur<2)f.pix[i]=mix(f.pix[i],r,.5f*blur);
   else{V s=b.bilerp(x*.25f-.5f,y*.25f-.5f);
     if(blur<5)f.pix[i]=mix(r,s,(blur-2)/3);
     else f.pix[i]=mix(s,c.bilerp(x*.125f-.5f,y*.125f-.5f),sat((blur-5)/11));}
  }
 }
 Frame print(float glow=.1f,float vign=.075f,float grain=.007f,float threshold=.77f,float radius=.011f){
  if(glow>0)f.halo(glow,threshold,radius);
  for(int i=0;i<w*h;i++){
    float x=(i%w+.5f)/w*2-1,y=(i/w+.5f)/h*2-1;
    V& c=f.pix[i];c=c*(1-vign*(x*x+.74f*y*y))+V(grain*signedf(i*13+11));
  }
  return std::move(f);
 }
 template<class Shader>void expose(const Scene&s,Camera cam,Sun sun,Shader&shader,float extent=.17f){
   Raster r(w*ss,h*ss);r.draw(s,cam,sun);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     V sum=O;float nearest=1e6f;
     for(int j=0;j<ss;j++)for(int k=0;k<ss;k++){
       int tx=x*ss+k,ty=y*ss+j,i=ty*r.w+tx;V v=raydir(r,tx,ty),ray=unit(v);
       if(r.ids[i]<0){sum+=shader.sky(ray);continue;}
       const Face& face=s.tris[r.ids[i]];
       float d=1.f/r.z[i];V p=cam.b.p+v*d;
       V n=face.smooth?unit(r.normal[i]):r.normal[i];
       if(dot(n,ray)>0)n=-n;
       float nd=dot(n,sun.dir),l=nd>-.22f?r.shadow(p+n*(.96f/max(.001f,r.smul)),.43f/max(.001f,r.smul)):0;
       Pixel a={p,n,ray,face.ink,d,-dot(ray,n),nd,l,extent>0?r.contact(i,d,extent):0,i,tx,ty};
       sum+=shader.surface(a,r);nearest=min(nearest,d);
     }
     f.at(x,y)=sum*(1.f/(ss*ss));depth[x+y*w]=nearest;
   }
 }
};
