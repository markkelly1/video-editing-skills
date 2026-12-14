// Common pinhole camera, mesh construction and two-view CPU rasterizer for unit 10.
// Units in the rest of the sources are scene units, time in [0,1].
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstdint>
#include <cstring>
using std::min; using std::max; using std::vector; using std::array;
constexpr float PI = 3.14159265359f, TAU = 2*PI;
constexpr float sat(float t) {return t<0?0:t>1?1:t;}
constexpr float sq(float x){return x*x;}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
constexpr float ease(float t){return t*t*(3-2*t);}
constexpr float smooth(float a,float b,float t){return ease(sat((t-a)/(b-a)));}
inline float fract(float t){return t-floorf(t);}
inline float sn(float x){return sinf(x);}
inline float cs(float x){return cosf(x);}
inline float bell(float x){return 1/(1+x*x);}
inline float expbell(float x){return expf(-x*x);}
inline float power4(float x){return sq(sq(x));}
inline unsigned hash(unsigned x){
  x^=x>>16; x*=0x7feb352du; x^=x>>15; x*=0x846ca68bu; x^=x>>16; return x;
}
inline float rnd(unsigned i) {return (hash(i)>>8)*(1.f/16777216);}
inline float rand2(int i,int j){return rnd((unsigned)i+((unsigned)j)*0x87ab125fu);}
float noise(float x,float y){
  int i=(int)floorf(x),j=(int)floorf(y);
  float u=ease(x-i),v=ease(y-j);
  return mix(mix(rand2(i,j),rand2(i+1,j),u),mix(rand2(i,j+1),rand2(i+1,j+1),u),v);
}
float fb(float x,float y){
  return noise(x,y)*.52f+noise(y*1.58f+x*1.2f,x*1.58f-y*1.2f)*.27f+noise(3.93f*x,-3.93f*y)*.14f+noise(x*7.87f,y*7.87f)*.07f;
}
struct V{
  float x{},y{},z{};
  constexpr V()=default;
  constexpr V(float x,float y,float z):x(x),y(y),z(z){}
  constexpr explicit V(float a):x(a),y(a),z(a){}
  constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
  constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
  constexpr V operator-()const{return {-x,-y,-z};}
  constexpr V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
  constexpr V operator*(float t)const{return {x*t,y*t,z*t};}
  constexpr V operator/(float t)const{return *this*(1/t);}
  V &operator+=(V a){return *this=*this+a;}
  V &operator-=(V a){return *this=*this-a;}
  V &operator*=(float t){return *this=*this*t;}
};
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),W(1);
constexpr V operator*(float t,V a){return a*t;}
constexpr float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
constexpr V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a/sqrtf(dot(a,a)+1e-24f);}
inline V reflect(V a,V n){return a-n*(2*dot(a,n));}
inline V rot(V p,V axis,float t){float f=cs(t);return p*f+cross(axis,p)*sn(t)+axis*(dot(axis,p)*(1-f));}
inline V spin(V p,float t){return V(p.x*cs(t)-p.y*sn(t),p.y*cs(t)+p.x*sn(t),p.z);}
inline V cubic(V a,V b,V c,V d,float t){
  return (a*sq(1-t)+b*(3*t*(1-t)))*(1-t)+(c*(3*t*(1-t))+d*sq(t))*t;
}
constexpr V rgb(unsigned n){return {((n>>16)&255)/255.f,((n>>8)&255)/255.f,(n&255)/255.f};}
inline float lum(V c){return dot(c,{.24f,.64f,.12f});}
struct Frame{
  V o,x=X,y=Y,z=Z;
  V dir(V p)const{return x*p.x+y*p.y+z*p.z;}
  V operator()(V p)const{return o+dir(p);}
};
struct Camera{
  V eye,ax,ay,az; float focal,cx,cy,near=.08f;
  void look(V p,V q,V top,float f,float sx,float sy){
    eye=p;az=unit(q-p);ax=unit(cross(top,az));ay=cross(ax,az);focal=f;cx=sx;cy=sy;
  }
  V ray(float x,float y)const{return az+ax*((x-cx)/focal)+ay*((y-cy)/focal);}
  V local(V p)const{p-=eye;return {dot(ax,p),dot(ay,p),dot(az,p)};}
  V project(V p)const{V q=local(p); return {cx+focal*q.x/q.z,cy+focal*q.y/q.z,q.z};}
  V shadow(V p)const{V q=local(p); return {cx+q.x*focal,cy+q.y*focal,q.z};}
};
struct Point{
  V p,n={},c=W,u={};
  Point operator+(const Point& b)const{return {p+b.p,n+b.n,c+b.c,u+b.u};}
  Point operator-(const Point& b)const{return {p-b.p,n-b.n,c-b.c,u-b.u};}
  Point operator*(float f)const{return {p*f,n*f,c*f,u*f};}
};
struct Proj{V screen,sun;};
struct Pixel{V n,c,u; int mat;};
struct Hit{
  V p,n,c,u,view; float depth,shadow,ao; int mat;
};
struct Studio{
  const int w,h,s,Wd,Hd,m;
  Camera cam,map;
  V sun;
  float t,grain=.009f,focus=0,defocus=0;
  bool control,noShadow=false;
  vector<Pixel> buf;
  vector<float> depth,sd;
  vector<V> frame;
  vector<unsigned char> out;
  vector<Point> mesh;
  vector<Proj> screen;
  Studio(int w,int h,int scale=2,int shadow=1536):w(w),h(h),s(scale),Wd(w*s),Hd(h*s),m(shadow){
    control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"))!=0;
    buf.resize(Wd*Hd);depth.resize(Wd*Hd);sd.resize(m*m);frame.resize(w*h);out.resize(w*h*3);
  }
  void setup(float time,V eye,V target,float focal,V light,V anchor,float width,V up=Y){
    t=time;
    cam.look(eye,target,up,Hd*focal,Wd*.5f,Hd*.5f);
    sun=unit(light);
    map.look(anchor+sun*70,anchor,fabsf(sun.y)>.97f?Z:Y,m/width,m*.5f,m*.5f);
    std::fill(depth.begin(),depth.end(),1e6f);std::fill(sd.begin(),sd.end(),1e6f);
  }
  // z for the view pass is reciprocal distance. Light depth is affine.
  template<bool shade> void tri(V a,V b,V c,const Point& pa,const Point& pb,const Point& pc,int mat){
    int cols=shade?m:Wd,rows=shade?m:Hd;
    float x0=min(a.x,min(b.x,c.x)),x1=max(a.x,max(b.x,c.x));
    float y0=min(a.y,min(b.y,c.y)),y1=max(a.y,max(b.y,c.y));
    if(x0>=cols-.5f||y0>=rows-.5f||x1<.5f||y1<.5f)return;
    int left=max(0,(int)(x0+.5f)),right=min(cols-1,(int)(x1-.5f));
    int top=max(0,(int)(y0+.5f)),bot=min(rows-1,(int)(y1-.5f));
    if(right<left||bot<top)return;
    float ax=a.x-c.x,ay=a.y-c.y,bx=b.x-c.x,by=b.y-c.y,d=ax*by-ay*bx;
    if(fabsf(d)<.00001f)return;
    d=1/d;
    float q=by*d,r=-bx*d,l=-ay*d,k=ax*d;
    float* zd=shade?sd.data():depth.data();
    for(int y=top;y<=bot;++y){
      float A=(left+.5f-c.x)*q+(y+.5f-c.y)*r,B=(left+.5f-c.x)*l+(y+.5f-c.y)*k;
      int j=y*cols+left;
      for(int x=left;x<=right;++x,++j,A+=q,B+=l){
        float C=1-A-B;
        if(min(C,min(A,B))<-.000012f)continue;
        if constexpr(shade){
          float z=a.z*A+b.z*B+c.z*C;
          if(z<zd[j])zd[j]=z;
        }else{
          float U=A*a.z,L=B*b.z,G=C*c.z,z=1/(U+L+G);
          if(z>=zd[j])continue;
          zd[j]=z;
          U*=z;L*=z;G*=z;
          buf[j]={pa.n*U+pb.n*L+pc.n*G,pa.c*U+pb.c*L+pc.c*G,pa.u*U+pb.u*L+pc.u*G,mat};
        }
      }
    }
  }
  V project(V p)const{
    V q=cam.local(p); if(q.z<cam.near)return {0,0,-1};
    float f=1/q.z;return {cam.cx+cam.focal*q.x*f,cam.cy+cam.focal*q.y*f,f};
  }
  void facet(int i,int j,int k,int mat){
    const Point& a=mesh[i]; const Point& b=mesh[j]; const Point& c=mesh[k];
    const Proj &x=screen[i],&y=screen[j],&z=screen[k];
    if(!noShadow)tri<true>(x.sun,y.sun,z.sun,a,b,c,mat);
    if(min(x.screen.z,min(y.screen.z,z.screen.z))>0){
      tri<false>(x.screen,y.screen,z.screen,a,b,c,mat);return;
    }
    if(max(x.screen.z,max(y.screen.z,z.screen.z))<0)return;
    Point v[3]={a,b,c},p[5]; int n=0; const float clip=cam.near+.0001f;
    for(int e=0;e<3;e++){
      auto& p0=v[e]; auto& p1=v[(e+1)%3];
      float h0=dot(p0.p-cam.eye,cam.az)-clip,h1=dot(p1.p-cam.eye,cam.az)-clip;
      if(h0>=0)p[n++]=p0;
      if((h0<0)!=(h1<0))p[n++]=mix(p0,p1,h0/(h0-h1));
    }
    for(int e=2;e<n;e++)tri<false>(project(p[0].p),project(p[e-1].p),project(p[e].p),p[0],p[e-1],p[e],mat);
  }
  template<class F> void grid(int U,int D,int mat,F f,bool normals=true,bool wrapU=false,bool wrapD=false){
    int st=U+1,num=st*(D+1);
    mesh.resize(num);screen.resize(num);
    for(int j=0,r=0;j<=D;j++)for(int i=0;i<=U;i++,r++){
      auto& p=mesh[r];p=f(i/(float)U,j/(float)D,i,j);
      screen[r]={project(p.p),map.shadow(p.p)};
    }
    if(normals)for(int j=0,r=0;j<=D;j++)for(int i=0;i<=U;i++,r++){
      V a=mesh[r+(i<U?1:wrapU?1-U:0)].p-mesh[r-(i?1:wrapU?1-U:0)].p;
      V b=mesh[r+st*(j<D?1:wrapD?1-D:0)].p-mesh[r-st*(j?1:wrapD?1-D:0)].p;
      mesh[r].n=unit(cross(a,b));
    }
    for(int j=0;j<D;j++)for(int i=0,r=j*st;i<U;i++,r++){facet(r,r+1,r+st,mat);facet(r+st,r+1,r+st+1,mat);}
  }
  vector<V> line,norm,bin;
  template<class F,class R> void cable(int count,int sides,F path,R radius,V color,int mat,V hint=Y,float twist=0){
    line.resize(count+1);norm.resize(count+1);bin.resize(count+1);
    for(int j=0;j<=count;j++)line[j]=path(j/(float)count);
    for(int j=0;j<=count;j++){
      V axis=unit(line[min(j+1,count)]-line[max(j-1,0)]);
      if(fabsf(dot(hint,axis))>.9999f)hint=fabsf(axis.x)<.9f?X:Z;
      bin[j]=unit(cross(axis,hint));
      norm[j]=hint=cross(bin[j],axis);
    }
    grid(sides,count,mat,[&](float a,float v,int,int j){
      float an=a*TAU+twist*v;
      V n=norm[j]*cs(an)+bin[j]*sn(an);
      return Point{line[j]+n*radius(v),n,color,{a,v,0}};
    },false);
  }
  template<class F> void cord(int count,int sides,F path,float r,V color,int mat,V hint=Y,float twist=0){
    cable(count,sides,path,[&](float){return r;},color,mat,hint,twist);
  }
  void stick(V a,V b,float r,V color,int mat,int sides=8){
    cord(1,sides,[&](float t){return mix(a,b,t);},r,color,mat);
  }
  void oval(Frame ref,V r,V color,int mat,int U=16,int D=10){
    grid(U,D,mat,[&](float a,float b,int,int){
      float v=PI*(b-.5f);V p={cs(a*TAU)*cs(v),sn(v),sn(a*TAU)*cs(v)};
      return Point{ref(r*p),unit(ref.dir({p.x/r.x,p.y/r.y,p.z/r.z})),color,{a,b,0}};
    },false);
  }
  // Bevelled block as six rounded charts. The corner normals follow the fillet.
  void block(Frame f,V r,float b,V c,int mat,int cuts=2){
    V ax[3]={X,Y,Z}; float rr[3]={r.x,r.y,r.z};
    b=min(b,min(r.x,min(r.y,r.z))*.999f);
    int m=2*cuts+1;
    for(int n=0;n<3;n++)for(int side:{-1,1}){
      int s=(n+1)%3,t=(n+2)%3;
      auto t1=[&](int i){return i<=cuts?-1+i/(float)cuts:(i-cuts-1)/(float)cuts;};
      grid(m,m,mat,[&](float u,float v,int i,int j){
        V no=unit(ax[n]*side+ax[s]*t1(i)+ax[t]*t1(j));
        V p=ax[n]*((rr[n]-b)*side)+ax[s]*((i<=cuts?-1:1)*(rr[s]-b))+ax[t]*((j<=cuts?-1:1)*(rr[t]-b))+no*b;
        return Point{f(p),f.dir(no),c,p};
      },false);
    }
  }
  float vis(V p,float d) const{
    V q=map.shadow(p);
    if(q.x<2||q.y<2||q.x>m-2||q.y>m-2)return 1;
    int i=(int)(q.x-.5f),j=(int)(q.y-.5f);
    float x=q.x-i-.5f,y=q.y-j-.5f;
    float b=1/map.focal,z=q.z-b*(.42f+min(4.f,.67f/(.05f+fabsf(d))));
    const float* a=&sd[i+j*m];
    auto get=[&](int r){return sat(.5f+(a[r]-z)*map.focal*1.5f);};
    return mix(mix(get(0),get(1),x),mix(get(m),get(m+1),x),y);
  }
  float occlusion(int i,int x,int y,float z,V ray,V n) const{
    float ao=0;
    static constexpr int P[12][2]={{2,2},{-2,-2},{2,-2},{-2,2},{7,0},{-7,0},{0,7},{0,-7},{17,9},{-17,-9},{-9,17},{9,-17}};
    float scale=Wd/1700.f;
    if(x<18*scale+1||y<18*scale+1||x>=Wd-18*scale-1||y>=Hd-18*scale-1)return 1;
    for(auto& ofs:P){
      int dx=(int)roundf(ofs[0]*scale),dy=(int)roundf(ofs[1]*scale);
      float h=depth[i+dx+dy*Wd];
      if(fabsf(h-z)>z*.08f)continue;
      V a=ray*(h-z)+(cam.ax*dx+cam.ay*dy)*(h/cam.focal);
      float r=dot(a,a);
      ao+=max(0.f,dot(a,n)/sqrtf(r+1e-14f)-.085f)/(1+r*440/(z*z));
    }
    return max(.28f,1-ao*.112f);
  }
  template<class Shader,class Env> void shade(Shader shader,Env bg,bool ambient=true){
    std::fill(frame.begin(),frame.end(),V());
    for(int y=0,i=0;y<Hd;y++)for(int x=0;x<Wd;x++,i++){
      float z=depth[i];V ray=cam.ray(x+.5f,y+.5f);V &col=frame[(y/s)*w+x/s];
      if(z>1e5f){col+=bg(unit(ray)); continue;}
      const Pixel& f=buf[i];V p=cam.eye+ray*z,n=unit(f.n);
      if(dot(n,ray)>0)n=-n;
      float v=vis(p,dot(n,sun));
      float ao=ambient?occlusion(i,x,y,z,ray,n):1;
      col+=shader(Hit{p,n,f.c,f.u,-unit(ray),z,v,ao,f.mat});
    }
    for(auto& c:frame)c*=1.f/(s*s);
  }
  // Low resolution separable diffusion, in sensor space before the print curve.
  void bloom(int step,float threshold,float gain){
    int u=(w+step-1)/step,d=(h+step-1)/step;
    vector<V>a(u*d),b(u*d);
    for(int i=0;i<w*h;i++){
      V c=frame[i];float l=lum(c);
      if(l>threshold)a[i%w/step+(i/w/step)*u]+=c*((l-threshold)/l/(step*step));
    }
    for(int k=0;k<3;k++){
      for(int i=0;i<u*d;i++)b[i]=a[i]*.4f+(a[max(i-i%u,i-1)]+a[min(i-i%u+u-1,i+1)])*.3f;
      for(int i=0;i<u*d;i++)a[i]=b[i]*.4f+(b[max(i%u,i-u)]+b[min(i%u+(d-1)*u,i+u)])*.3f;
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      float tx=(x+.5f)/step-.5f,ty=(y+.5f)/step-.5f;
      int i=max(0,int(tx)),j=max(0,int(ty)),r=min(i+1,u-1),n=min(j+1,d-1);
      frame[x+y*w]+=mix(mix(a[i+u*j],a[r+u*j],tx-i),mix(a[i+u*n],a[r+u*n],tx-i),ty-j)*gain;
    }
  }
  void lens(float plane,float amount,float maxblur=6){
    vector<V> tmp=frame;
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
      float z=depth[(y*s)*Wd+x*s];
      float radius=min(maxblur,fabsf(1-plane/z)*amount)*(w/1024.f);
      if(radius<.55f)continue;
      V sum=tmp[i];float total=1;
      int n=radius<1.6f?8:radius<3?16:32;
      for(int j=1;j<=n;j++){
        float a=j*2.39996323f,r=radius*sqrtf(j/(float)n);
        int u=std::clamp(int(x+r*cs(a)+.5f),0,w-1),v=std::clamp(int(y+r*sn(a)+.5f),0,h-1);
        float zz=depth[(v*s)*Wd+u*s];
        float wt=sat(1+(zz-z)*40/z);
        sum+=tmp[v*w+u]*wt;total+=wt;
      }
      frame[i]=sum/total;
    }
  }
  template<class F> void print(F grade){
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
      V c=grade(frame[i],(x+.5f)/w,(y+.5f)/h);
      float g=grain*(rand2(x,y)+rnd(i+(int)(t*143)*9377311u)-1);
      out[3*i]=int(255*sat(c.x+g)+.5f);out[3*i+1]=int(255*sat(c.y+g)+.5f);out[3*i+2]=int(255*sat(c.z+g)+.5f);
    }
    if(fwrite(out.data(),1,out.size(),stdout)!=out.size())std::exit(1);
  }
};
