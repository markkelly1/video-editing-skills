// Orthographic triangle studio. All coordinates are in model units, with +Y up.
#pragma once
#include <algorithm>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <array>
using std::min;
using std::max;
using std::vector;
using std::array;
using std::clamp;
constexpr float PI=3.14159265359f;
inline float sq(float a){return a*a;}
inline float sat(float a){return clamp(a,0.f,1.f);}
inline float rise(float t,float a,float b){return sat((t-a)/(b-a));}
inline float ease(float t,float a,float b){float s=rise(t,a,b);return s*s*s*(10+s*(6*s-15));}
inline float smooth(float t,float a,float b){float s=rise(t,a,b);return s*s*(3-2*s);}
struct V {
 float x=0,y=0,z=0;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator/(float b)const{return *this*(1/b);}
 float& operator[](int i){return i==0?x:i==1?y:z;}
};
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1},ONE={1,1,1};
inline V mix(V a,V b,float s){return a+(b-a)*s;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V p){return sqrtf(dot(p,p));}
inline V unit(V a){return a*(1/sqrtf(max(1.e-24f,dot(a,a))));}
inline V rgb(int h){return {float((h>>16)&255),float((h>>8)&255),float(h&255)};}
inline V arbitrary(V p){return unit(cross(fabsf(p.y)>.93f?X:Y,p));}
struct Frame {
 V p={},x=X,y=Y,z=Z;
 V v(V d)const{return x*d.x+y*d.y+z*d.z;}
 V operator()(V d)const{return p+v(d);}
 Frame operator*(Frame b)const{return {(*this)(b.p),v(b.x),v(b.y),v(b.z)};}
};
inline Frame yaw(V p,float a){float c=cosf(a),s=sinf(a);return {p,{c,0,-s},Y,{s,0,c}};}
inline Frame roll(V p,float a){float c=cosf(a),s=sinf(a);return {p,{c,s,0},{-s,c,0},Z};}
inline Frame tilt(V p,float a){float c=cosf(a),s=sinf(a);return {p,X,{0,c,s},{0,-s,c}};}
struct Ink {
 int c;float gloss;
 Ink(int col=0xffffff,float shine=.12f):c(col),gloss(shine){}
};
struct Vertex {V p,n;};
struct Face {Vertex a,b,c;Ink ink;};
struct Model {
 Frame f={}; vector<Face> triangles;
 Vertex vertex(V p,V n){return {f(p),f.v(n)};}
 void quad(Vertex a,Vertex b,Vertex c,Vertex d,Ink ink){
   triangles.push_back({a,b,c,ink});triangles.push_back({a,c,d,ink});
 }
 void plane(V p,V dx,V dy,Ink ink){
    V n=unit(cross(dx,dy));
    quad(vertex(p,n),vertex(p+dx,n),vertex(p+dx+dy,n),vertex(p+dy,n),ink);
 }
 template<class Fn> void surface(int nu,int nv,Ink ink,Fn fn){
    vector<Vertex> row(nu+1);
    for(int j=0;j<=nv;j++){Vertex left={},prev={};
       for(int i=0;i<=nu;i++){
          Vertex pt=fn(i,j),up=row[i];
          if(i&&j)quad(left,pt,up,prev,ink);
          prev=up;left=row[i]=pt;
       }
    }
 }
 void box(V p,V size,Ink ink,float r=0,int k=2){
    V h=size*.5f; r=min(r,min({h.x,h.y,h.z}));V inner=h-ONE*r;
    int N=r>0?2*k+1:1;
    for(int axis=0;axis<3;axis++)for(int sign:{-1,1}){
       int b=(axis+1)%3,c=(axis+2)%3;
       surface(N,N,ink,[&](int i,int j){
          V n={},q={};n[axis]=sign;q[axis]=inner[axis]*sign;
          q[b]=inner[b]*(i*2<N?-1:1);q[c]=inner[c]*(j*2<N?-1:1);
          if(r>0){
             n[b]=tanf((i<=k?i-k:i-k-1)*PI/(4*k));
             n[c]=tanf((j<=k?j-k:j-k-1)*PI/(4*k));
             n=unit(n);
          }
          return vertex(p+q+n*r,n);
       });
    }
 }
 void beam(V a,V b,float width,float depth,Ink ink,V side=Z,float r=0){
    V x=unit(b-a),y=unit(cross(side,x)),z=cross(x,y);
    Frame old=f;f=old*Frame{(a+b)*.5f,x,y,z}; box({}, {len(b-a),width,depth},ink,r); f=old;
 }
 void orb(V p,V r,Ink ink,int n=24){
    int k=n/2;
    surface(n,k,ink,[&](int i,int j){
       float a=2*PI*i/n,h=PI*(j/float(k)-.5f);
       V d={cosf(a)*cosf(h),sinf(h),sinf(a)*cosf(h)};
       return vertex(p+d*r,unit({d.x/r.x,d.y/r.y,d.z/r.z}));
    });
 }
 // Piecewise lathe profile. Annular steps and shoulders keep distinct normals.
 struct Profile {float y,r;};
 void turn(V a,V axis,Ink ink,const vector<Profile>& pts,int n=32){
    V x=arbitrary(axis),z=cross(x,axis); vector<V> ring(n+1);
    for(int i=0;i<=n;i++){float u=i*2*PI/n;ring[i]=x*cosf(u)+z*sinf(u);}
    for(int j=1;j<int(pts.size());j++){
       auto l=pts[j-1],h=pts[j];float dy=h.y-l.y,dr=h.r-l.r,scale=1/sqrtf(max(1e-14f,dy*dy+dr*dr));
       auto sample=[&](Profile k,V d){return vertex(a+axis*k.y+d*k.r,(d*dy-axis*dr)*scale);};
       Vertex va=sample(l,ring[0]),vb=sample(h,ring[0]);
       for(int i=1;i<=n;i++){Vertex vc=sample(h,ring[i]),vd=sample(l,ring[i]);quad(va,vb,vc,vd,ink);va=vd;vb=vc;}
    }
 }
 void cyl(V a,V b,float r,Ink ink,int n=24,float top=-1){
    float h=len(b-a); if(h<.00001f)return;
    turn(a,(b-a)/h,ink,{{0,0},{0,r},{h,top<0?r:top},{h,0}},n);
 }
 void torus(V p,V a,float R,float r,Ink ink,int n=40,int m=10){
    V x=arbitrary(a),z=cross(x,a);
    surface(n,m,ink,[&](int i,int j){float u=i*2*PI/n,t=j*2*PI/m;V v=x*cosf(u)+z*sinf(u),w=v*cosf(t)+a*sinf(t);return vertex(p+v*R+w*r,w);});
 }
};
struct Lens {
 V center,dir,right,down;
 int w,h;
 float scale;
 Lens(V c,V d,int W,int H,float span):center(c),dir(unit(d)),w(W),h(H),scale(W/span){right=unit(cross(Y,dir));down=cross(right,dir);}
 V project(V p)const{V q=p-center;return {w*.5f+dot(q,right)*scale,h*.5f+dot(q,down)*scale,dot(q,dir)};}
 V at(float x,float y,float z)const{return center+right*((x-w*.5f)/scale)+down*((y-h*.5f)/scale)+dir*z;}
};
constexpr float emptyZ=-1e6f;
struct Target {
 Lens lens;
 int w,h;
 vector<float> d;
 vector<V> norm;
 vector<Ink> col;
 Target(Lens l,bool shadow=false):lens(l),w(l.w),h(l.h),d(w*h,emptyZ),norm(shadow?0:w*h),col(shadow?0:w*h){}
 template<bool depthOnly=false> void draw(const Model& scene){
    for(auto &t:scene.triangles){
       V a=lens.project(t.a.p),b=lens.project(t.b.p),c=lens.project(t.c.p);
       int x0=max(0,int(ceilf(min({a.x,b.x,c.x})-.5f))),x1=min(w-1,int(floorf(max({a.x,b.x,c.x})-.5f)));
       int y0=max(0,int(ceilf(min({a.y,b.y,c.y})-.5f))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y})-.5f)));
       if(x0>x1||y0>y1)continue;
       V e=b-a,g=c-a;float det=e.x*g.y-e.y*g.x;
       if(fabsf(det)<1e-7f)continue;
       float gu=g.y/det,gv=-g.x/det,hu=-e.y/det,hv=e.x/det;
       V dn=t.b.n-t.a.n,dm=t.c.n-t.a.n;
       for(int y=y0;y<=y1;y++){
          float dv=(y+.5f-a.y);
          for(int x=x0,idx=y*w+x0;x<=x1;x++,idx++){
             float du=x+.5f-a.x,u=du*gu+dv*gv,v=du*hu+dv*hv;
             if(min(u,v)<-1.e-5f||u+v>1.00001f)continue;
             float z=a.z+u*e.z+v*g.z; if(z<=d[idx])continue;
             d[idx]=z;
             if constexpr (!depthOnly){norm[idx]=unit(t.a.n+dn*u+dm*v); col[idx]=t.ink;}
          }
       }
    }
 }
};
struct Contact {
 struct Tap{int u,v;V p;float radius;};
 static constexpr int rays=8,steps=5;
 Tap raysamp[rays][steps];int border=0;
 Contact(const Lens &l,float size){
    for(int k=0;k<rays;k++)for(int i=0;i<steps;i++){
       float a=2*PI*k/rays+.27f*i;
       float radius=max(1.6f,size*l.scale*.03f)*powf(2.25f,i);
       int u=roundf(cosf(a)*radius),v=roundf(sinf(a)*radius);
       V q=(l.right*float(u)+l.down*float(v))/l.scale;
       raysamp[k][i]={u,v,q,len(q)};border=max({border,abs(u),abs(v)});
    }
 }
 float amount(const Target& img,int x,int y,float z,V n,float scale)const{
    float result=0,dotN=dot(n,img.lens.dir);
    for(auto &ray:raysamp){float hi=0;
      for(auto &t:ray){
        int u=x+t.u,v=y+t.v;if(unsigned(u)>=img.w||unsigned(v)>=img.h)continue;
        float h=img.d[v*img.w+u]-z;
        float a=dot(n,t.p)+h*dotN;
        if(a<=0)continue;
        float r=sqrtf(t.radius*t.radius+h*h);
        hi=max(hi,(a/r-.035f)/(1+2.6f*r/scale));
      }result+=hi;
    }
    return result/rays;
 }
};
struct Bank {
 const Target &shadow;
 static constexpr int K=24;
 array<V,K> taps;
 Bank(const Target& sun):shadow(sun){
   for(int i=0;i<K;i++){
      float a=i*2.399963f,r=sqrtf((i+.5f)/K);
      taps[i]={cosf(a)*r,sinf(a)*r,0};
   }
 }
 float occluded(V pos,V normal,float radius,float spread)const{
    V s=shadow.lens.project(pos);
    int w=shadow.w,h=shadow.h;
    float sc=shadow.lens.scale;
    float bias=1.05f/sc;
    if(s.x<1||s.y<1||s.x>w-1||s.y>h-1)return 0;
    float nx=-dot(normal,shadow.lens.right),ny=-dot(normal,shadow.lens.down);
    float inv=1/max(.15f,dot(normal,shadow.lens.dir));
    nx*=inv;ny*=inv;bias*=inv;
    float r=radius*sc,z=s.z+bias,t=0;
    if(spread>0){
       float dz=shadow.d[int(s.y)*w+int(s.x)]-z;
       r+=clamp(dz,0.f,1.4f)*spread*sc;
    }
    if(s.x<r+1||s.y<r+1||s.x>w-r-1||s.y>h-r-1)return 0;
    for(V a:taps){
       float u=s.x+a.x*r,v=s.y+a.y*r;
       float zz=z+((int(u)+.5f-s.x)*nx+(int(v)+.5f-s.y)*ny)/sc;
       t+=shadow.d[int(v)*w+int(u)]>zz;
    }
    return t/K;
 }
};
template<class Draw> int movie(int argc,char**argv,Draw frame){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    vector<unsigned char> out(size_t(w)*h*3);
    for(int i=0;i<count;i++){frame(w,h,float(first+i),out.data());
      if(fwrite(out.data(),1,out.size(),stdout)!=out.size())return 1;}
    return fflush(stdout)!=0;
}
inline void writePixel(unsigned char* px,V c){px[0]=clamp(c.x+.5f,0.f,255.f);px[1]=clamp(c.y+.5f,0.f,255.f);px[2]=clamp(c.z+.5f,0.f,255.f);}
