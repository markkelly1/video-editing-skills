#pragma once
#include <cmath>
#include <algorithm>
#include <array>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;
using U=uint32_t;
constexpr float pi=3.141592654f,tau=pi*2;
bool control=false;
float sq(float x){return x*x;}
float sat(float x){return clamp(x,0.f,1.f);}
float sm(float t){t=sat(t);return t*t*(3-2*t);}
float step(float a,float b,float x){return sm((x-a)/(b-a));}
float fract(float x){return x-floorf(x);}
float fifth(float t){return sq(sq(t))*t;}
float invs(float x){return 1/sqrtf(x+1e-27f);}
U hash32(U x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;}
float rn(U x){return float(hash32(x)>>8)*(1.f/16777216);}
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);float a=sm(x-i),b=sm(y-j);U h=U(i)*7907u+U(j)*196613u;
 return (rn(h)*(1-a)+rn(h+7907u)*a)*(1-b)+(rn(h+196613u)*(1-a)+rn(h+204520u)*a)*b;
}
float noise(float x,float y,float z){
 int i=floorf(x),j=floorf(y),k=floorf(z);float a=sm(x-i),b=sm(y-j),c=sm(z-k);U h=U(i)*7907u+U(j)*196613u+U(k)*31337u;
 auto layer=[&](U n){return (rn(n)*(1-a)+rn(n+7907u)*a)*(1-b)+(rn(n+196613u)*(1-a)+rn(n+204520u)*a)*b;};
 return layer(h)*(1-c)+layer(h+31337u)*c;
}
struct V{
 float x,y,z;
 V(float f=0):x(f),y(f),z(f){}
 V(float x,float y,float z):x(x),y(y),z(z){}
 float &operator[](int i){return (&x)[i];}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator/(V b)const{return {x/b.x,y/b.y,z/b.z};}
 V operator/(float b)const{return (*this)*(1/b);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator-=(V b){return *this=*this-b;}
 V& operator*=(V b){return *this=*this*b;}
 V& operator*=(float b){return *this=*this*b;}
};
V operator*(float t,V b){return b*t;}
V X(1,0,0),Y(0,1,0),Z(0,0,1);
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-b.x*a.y};}
float len2(V a){return dot(a,a);}
float len(V a){return sqrtf(dot(a,a));}
V unit(V p){return p*invs(dot(p,p));}
float n3(V p){return noise(p.x,p.y,p.z);}
V reflect(V v,V n){return v-n*(2*dot(v,n));}
V refract(V v,V n,float ior){float a=-dot(v,n),k=1-ior*ior*(1-a*a);return k>0?v*ior+n*(ior*a-sqrtf(k)):V();}
V hi(V a,float x){return {max(a.x,x),max(a.y,x),max(a.z,x)};}
V lo(V a,float x){return {min(a.x,x),min(a.y,x),min(a.z,x)};}
float peak(V c){return max(c.x,max(c.y,c.z));}
V expv(V c){return {expf(c.x),expf(c.y),expf(c.z)};}
V dir(float a){return {cosf(a),sinf(a),0};}
V perp(V d){return unit(cross(abs(d.z)<.9f?Z:Y,d));}
template<class T> T mix(T a,T b,float t){return a+(b-a)*t;}
struct Basis{
 V x=X,y=Y,z=Z;
 V to(V p)const{return x*p.x+y*p.y+z*p.z;}
 V from(V p)const{return {dot(p,x),dot(p,y),dot(p,z)};}
 Basis spin(float t)const{return {x*cosf(t)+y*sinf(t),y*cosf(t)-x*sinf(t),z};}
 Basis ry(float t)const{return {x*cosf(t)+z*sinf(t),y,z*cosf(t)-x*sinf(t)};}
 Basis rx(float t)const{return {x,y*cosf(t)+z*sinf(t),z*cosf(t)-y*sinf(t)};}
};
Basis axis(V v){V z=unit(v),x=perp(z);return {x,cross(z,x),z};}
struct Cam{
 V eye,target,r,u,d;
 float f,meters; int w,h; bool flat=false;
 Cam(int w,int h,V o,V look,float width,float roll=0,bool ortho=false):eye(o),target(look),w(w),h(h),flat(ortho){
  d=unit(target-eye);r=unit(cross(d,Z));u=cross(r,d);r=r*cosf(roll)+u*sinf(roll);u=cross(r,d);meters=width/w;f=(flat?1:len(target-eye))/meters;
 }
 V project(V p)const{p-=eye;float z=dot(p,d),k=flat?f:f/z;return {w*.5f+dot(p,r)*k,h*.5f-dot(p,u)*k,z};}
 V image(float x,float y)const{return (r*(x-w*.5f)+u*(h*.5f-y))/f;}
 V ray(float x,float y)const{return d+image(x,y);}
 V world(float x,float y,float z)const{return flat?eye+image(x,y)+d*z:eye+ray(x,y)*z;}
};
struct Img {
 int w=0,h=0;vector<V> c;
 Img()=default;
 Img(int w,int h):w(w),h(h),c(w*h){}
 V& operator()(int x,int y){return c[y*w+x];}
 V pix(int x,int y)const{return c[clamp(y,0,h-1)*w+clamp(x,0,w-1)];}
 V get(float x,float y)const{
  x=clamp(x,0.f,float(w-1)-.001f);y=clamp(y,0.f,float(h-1)-.001f);int i=int(x),j=int(y);x-=i;y-=j;
  auto p=&c[i+j*w];return mix(mix(p[0],p[1],x),mix(p[w],p[w+1],x),y);
 }
 Img half()const{
  Img out(w/2,h/2);for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){auto p=&c[y*2*w+2*x];out(x,y)=(p[0]+p[1]+p[w]+p[w+1])*.25f;}return out;
 }
 void blur(int n,int passes=2){
  if(n<1)return;
  vector<V> t(w*h);float fac=1.f/(1+n*2);
  for(int k=0;k<passes;k++){
   for(int y=0;y<h;y++){V a=pix(0,y)*float(n);for(int x=0;x<=n;x++)a+=pix(x,y);
    for(int x=0;x<w;x++){t[x+y*w]=a*fac;a+=pix(x+n+1,y)-pix(x-n,y);}}
   for(int x=0;x<w;x++){V a=t[x]*float(n);for(int y=0;y<=n;y++)a+=t[x+w*min(y,h-1)];
    for(int y=0;y<h;y++){c[x+y*w]=a*fac;a+=t[x+w*min(y+n+1,h-1)]-t[x+w*max(0,y-n)];}}
  }
 }
 // Accumulate each circle of confusion over a disk. Coverage is normalised
 // per pixel to avoid the hard silhouettes of a gathered depth buffer.
 void iris(const vector<float>& radius){
  vector<V> sum(w*h);vector<float> weight(w*h);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int j=y*w+x;float r=min(9.f,radius[j]*1.37f);
   V p=c[j];
   if(r<.42f){sum[j]+=p;weight[j]+=1;continue;}
   float f=1.f/(.88f+pi*r*r),k=.7f/(r+.1f);
   int z=int(r+1);int x0=max(x-z,0),x1=min(w-1,x+z);
   for(int b=max(y-z,0);b<=min(y+z,h-1);b++){
    float T=.5f+(r*r-(y-b)*(y-b))*k;
    for(int a=x0;a<=x1;a++){
     float s=sat(T-(a-x)*(a-x)*k)*f;
     sum[a+b*w]+=p*s;weight[a+b*w]+=s;
    }
   }
  }
  for(int j=0;j<w*h;j++)c[j]=sum[j]/max(.001f,weight[j]);
 }
 void lens(const vector<float>& rad){
  Img a=half(),b=a.half(),d=b.half(),e=d.half();a.blur(1);b.blur(1);d.blur(1);e.blur(1);
  for(int y=0;y<h;++y)for(int x=0;x<w;++x){
   float r=rad[x+y*w];if(r<.04f)continue;
   V &p=(*this)(x,y);float i=x+.5f,j=y+.5f;
   auto g=[&](Img& im,float k){return im.get(i*k-.5f,j*k-.5f);};
   if(r<2.2f)p=mix(p,g(a,.5f),satur(r/2.2f));
   else if(r<4.4f)p=mix(g(a,.5f),g(b,.25f),r/2.2f-1);
   else if(r<8.8f)p=mix(g(b,.25f),g(d,.125f),r/4.4f-1);
   else p=mix(g(d,.125f),g(e,.0625f),sat(r/8.8f-1));
  }
 }
 static float satur(float x){return sq(sat(x));}
 void bloom(float intensity,float threshold=.8f,V hue=1){
  Img a=half();for(V& p:a.c)p*=sat(1-threshold/(peak(p)+.0001f));
  Img b=a.half(),d=b.half(),e=d.half();a.blur(max(w/720,1));b.blur(max(w/500,1));d.blur(max(w/300,1));e.blur(max(w/200,1));
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   float i=x+.5f,j=y+.5f;auto g=[&](Img& im,float k){return im.get(i*k-.5f,j*k-.5f);};
   (*this)(x,y)+=(g(a,.5f)*.32f+g(b,.25f)*.30f+g(d,.125f)*.23f+g(e,.0625f)*.15f)*intensity*hue;
  }
 }
 void print(int frame,float exposure=1,float grain=.75f,float vignette=.17f,V floor=0){
  vector<unsigned char> rgb(c.size()*3);int k=0;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   float q=sq(2.f*x/w-1)+sq(2.f*y/h-1);
   V p=hi((*this)(x,y)*(exposure*max(.1f,1-vignette*q)),0);
   auto aces=[](float x){return sqrtf(sat(x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f)));};
   float g=(rn(k+frame*489361u)+rn(k+8279307u+frame*2873u)-1)*grain;
   V col=V(aces(p.x),aces(p.y),aces(p.z))*255.f+floor+V(.5f+g);
   for(int j=0;j<3;j++)rgb[k++]=static_cast<unsigned char>(clamp(col[j],0.f,255.f));
  }
  fwrite(rgb.data(),1,rgb.size(),stdout);
 }
};
