#pragma once
#include "studio.h"
#include <array>
#include <initializer_list>
#include <string>
using std::sqrt;
inline float sn(float a){return sinf(a);}
inline float cs(float a){return cosf(a);}
inline float gauss(float a){return expf(-a*a);}
inline float radius(float x,float y){return sqrtf(x*x+y*y);}
inline float pow4(float a){return sq(sq(a));}
inline float pow8(float a){return sq(pow4(a));}
inline float pow16(float a){return sq(pow8(a));}
inline float pow32(float a){return sq(pow16(a));}
inline float pow64(float a){return sq(pow32(a));}
inline float pos(float a){return max(a,0.f);}
inline float pulse(float t,float a,float b,float c,float d){return ease(a,b,t)*ease(d,c,t);}
using Pts=std::initializer_list<std::pair<float,float>>;
inline float cue(float t,Pts p){
  auto prev=*p.begin();
  for(auto d:p){if(d.first>t)return d.first==prev.first?prev.second:mix(prev.second,d.second,ease(prev.first,d.first,t));prev=d;}
  return prev.second;
}
template<class T> inline T bez(T a,T b,T c,T d,float t){
 float s=1-t;return a*(s*s*s)+b*(3*s*s*t)+c*(3*s*t*t)+d*(t*t*t);
}
template<class T> inline T cat(T a,T b,T c,T d,float t){
 return b+((c-a)+((a*2-b*5+c*4-d)+((b-c)*3+d-a)*t)*t)*(.5f*t);
}
template<class T> inline T spine(const vector<T>&list,float t){
 int n=(int)list.size();t=sat(t)*(n-1);int j=min(n-2,int(t));
 return cat(list[max(0,j-1)],list[j],list[j+1],list[min(n-1,j+2)],t-j);
}
inline V hinge(V a,V b,float u,float v,V bend){
  V d=b-a;float h=max(1.e-6f,len(d));d=d/h;
  float w=(h*h+u*u-v*v)/(.2e1f*h);return a+d*w+unit(bend-d*dot(bend,d))*sqrtf(pos(u*u-w*w));
}
inline Basis along(V p,V q,V guide=Z){
 V y=unit(q-p);V x=unit(cross(y,guide));if(len2(x)<.5f)x=orthogonal(y);
 return {p,x,y,cross(x,y)};
}
inline V point(V d,float a,float b){return unit(rotate(rotate(d,Z,a),Y,b));}
struct Atelier:Scene{
  Camera cam;Sun sun;
  float aoSize=.055f;
  V sky(V)const{return rgb(0x151825);}
  static Basis base(V p){return {p};}
  void globe(Basis b,V p,V rad,Ink ink,int seg=22,int lat=14){oval(b.at(p),b.x*rad.x,b.y*rad.y,b.z*rad.z,ink,seg,lat);}
  void disc(V p,V n,float r,float h,Ink ink,int seg=36){rod(p-n*h*.5f,p+n*h*.5f,r,ink,seg);}
  template<class F> void mesh(int m,int n,F fn,Ink ink,bool smooth=true,bool wrapU=false,bool wrapV=false){
   const int w=m+1;
   vector<V> v(w*(n+1)),normal;
   for(int j=0;j<=n;j++)for(int i=0;i<=m;i++)v[i+w*j]=fn(i/float(m),j/float(n));
   if(smooth){
    normal.resize(v.size());
    for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){
     int k=i+j*w;
     int l=i==0?(wrapU?m-1:0):i-1,r=i==m?(wrapU?1:m):i+1;
     int a=j==0?(wrapV?n-1:0):j-1,b=j==n?(wrapV?1:n):j+1;
     normal[k]=unit(cross(v[r+j*w]-v[l+j*w],v[i+b*w]-v[i+a*w]));
    }
   }
   for(int j=0;j<n;j++)for(int i=0;i<m;i++){
    int a=i+j*w,b=a+1,c=b+w,d=a+w;
    if(smooth)squad(v[a],v[b],v[c],v[d],normal[a],normal[b],normal[c],normal[d],ink);else quad(v[a],v[b],v[c],v[d],ink);
   }
  }
  void torus(V p,V x,V y,float R,float r,Ink ink,int n=48,int m=10,float a=0,float b=tau){
    V nrm=unit(cross(x,y));
    for(int i=0;i<n;i++){
      float u=mix(a,b,float(i)/n),v=mix(a,b,float(i+1)/n);
      V A=x*cs(u)+y*sn(u),B=x*cs(v)+y*sn(v),e=p+A*R,f=p+B*R;
      V h=A,k=B;
      for(int j=1;j<=m;j++){
       float q=tau*j/m;V l=A*cs(q)+nrm*sn(q),t=B*cs(q)+nrm*sn(q);
       squad(e+h*r,f+k*r,f+t*r,e+l*r,h,k,t,l,ink);h=l;k=t;
      }
    }
  }
  template<class F,class G> void trail(F fn,G rad,Ink ink,int n=18,int m=8,V guide=Y){
    V a=fn(0.f),d=unit(fn(.001f)-a),x=unit(cross(d,guide));if(len2(x)<.7f)x=orthogonal(d);
    V y=cross(d,x);float r=rad(0.f);
    for(int j=1;j<=n;j++){
      float t=float(j)/n;V b=fn(t),e=unit(b-a),tan=j<n?unit(fn(t+.25f/n)-fn(t-.25f/n)):unit(b-fn(.999f));
      V X1=unit(cross(y,tan)),Y1=cross(tan,X1);float s=rad(t);V q=e*((r-s)/max(1.e-6f,len(b-a)));
      V l=x,k=X1;
      for(int i=1;i<=m;i++){float u=i*tau/m;V h=x*cs(u)+y*sn(u),g=X1*cs(u)+Y1*sn(u);
       squad(a+l*r,a+h*r,b+g*s,b+k*s,l+q,h+q,g+q,k+q,ink);
       if(j==1)tri(a,a+l*r,a+h*r,ink);if(j==n)tri(b,b+k*s,b+g*s,ink);
       l=h;k=g;
      }
      a=b;x=X1;y=Y1;r=s;
    }
  }
  void wire(const vector<V>&path,float r,Ink ink,int n=18,int m=8){trail([&](float t){return spine(path,t);},[&](float){return r;},ink,n,m);}
  void bow(V a,V b,V c,V d,float r,float s,Ink ink,int n=18,int m=8){trail([&](float t){return bez(a,b,c,d,t);},[&](float t){return mix(r,s,t);},ink,n,m);}
  // Profiles are consecutive height, half-width, half-depth, sagittal displacement and lateral displacement.
  struct Row{float h,x,z,d=0,l=0;};
  void loft(Basis b,const vector<Row>&p,Ink ink,int m=24,float exponent=1.f){
    const int n=(int)p.size()-1;
    auto elliptic=[&](float v){return exponent==1?v:copysignf(powf(fabsf(v),exponent),v);};
    mesh(m,n,[&](float u,float v){Row r=p[int(v*n+.5f)];return b.at(r.l+elliptic(cs(u*tau))*r.x,r.h,r.d+elliptic(sn(u*tau))*r.z);},ink,true,true);
    for(int j : {0,n}){
      auto r=p[j];V l=b.at(r.l+r.x,r.h,r.d);
      for(int i=1;i<=m;i++){float a=tau*i/m;V h=b.at(r.l+elliptic(cs(a))*r.x,r.h,r.d+elliptic(sn(a))*r.z);tri(l,h,b.at(r.l,r.h,r.d),ink);l=h;}
    }
  }
  void rounded(Basis b,V size,float bevel,Ink ink,int steps=3){
    V half=size*.5f;bevel=min({bevel,half.x,half.y,half.z});V core=half-V(bevel);
    for(int axis=0;axis<3;axis++)for(int sign:{-1,1}){
      float u=axis==0?half.x:axis==1?half.y:half.z;
      float v=axis==0?half.y:axis==1?half.z:half.x;
      float w=axis==0?half.z:axis==1?half.x:half.y;
      V U=axis==0?X:axis==1?Y:Z,Vv=axis==0?Y:axis==1?Z:X,W=axis==0?Z:axis==1?X:Y;
      auto remap=[&](int k,float t){return k<=steps?-t+float(k)*bevel/steps:t-(2*steps+1-k)*bevel/steps;};
      auto attr=[&](int i,int j){
        V p=U*(sign*u)+Vv*remap(i,v)+W*remap(j,w);V q={std::clamp(p.x,-core.x,core.x),std::clamp(p.y,-core.y,core.y),std::clamp(p.z,-core.z,core.z)};
        V n=unit(p-q);return std::pair<V,V>(b.at(q+n*bevel),b.dir(n));
      };
      for(int i=0;i<=steps*2;i++)for(int j=0;j<=steps*2;j++){
        auto [a,na]=attr(i,j);auto [c,nc]=attr(i+1,j+1);auto [d,nd]=attr(i,j+1);auto [e,ne]=attr(i+1,j);
        squad(a,e,c,d,na,ne,nc,nd,ink);
      }
    }
  }
  void grain(Frame&f,float strength=.009f,float falloff=.11f,float warmth=0.f)const{
    for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
      V& c=f.at(x,y);float v=sq((x+.5f)/f.w-.5f)+sq((y+.5f)/f.h-.5f);
      c=c*V(1.f+warmth,1.f,1.f-warmth)*(1.f-v*falloff)+signedf(x,y)*strength;
    }
  }
};
