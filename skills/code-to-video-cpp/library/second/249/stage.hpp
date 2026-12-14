#pragma once
// Derived from Unit 15 stage.hpp, adapted for the atelier. Coordinates in metres, camera on +Z, +Y up.
// All geometry, shadow projection, texture systems, lens and resolves are local C++.
#include <algorithm>
#include <array>
#include <vector>
#include <cstdint>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>
#include <initializer_list>
#include <utility>
using std::min, std::max, std::clamp, std::vector, std::abs, std::sqrt;
constexpr float pi=3.14159265359f, tau=2*pi;
inline float sn(float t){return sinf(t);}
inline float cs(float t){return cosf(t);}
inline float sq(float x){return x*x;}
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float lin(float a,float b,float x){return sat((x-a)/(b-a));}
inline float smooth(float x){return x*x*(3-2*x);}
inline float S(float a,float b,float x){return smooth(lin(a,b,x));}
inline float bell(float x){return expf(-x*x);}
inline float g(float x,float a,float w){return bell((x-a)/w);}
inline float window(float a,float b,float c,float d,float t){return S(a,b,t)*S(d,c,t);}
inline float frac(float t){return t-floorf(t);}
inline float pos(float a){return max(0.f,a);}
inline uint32_t mix32(uint32_t v){v^=v>>16; v*=0x7feb352d; v^=v>>15; v*=0x846ca68b; v^=v>>16;return v;}
inline float noise(int x,int y=0,int z=0){return (mix32(x*23771863u+y*32734619u+z*96241717u)>>8)*0x1p-24f;}
inline float randpm(int x,int y=0,int z=0){return noise(x,y,z)*2-1;}
struct V{
    float x,y,z;
    constexpr V():x(0),y(0),z(0){}
    constexpr V(float x,float y,float z=0):x(x),y(y),z(z){}
    constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    constexpr V operator*(float b)const{return {x*b,y*b,z*b};}
    constexpr V operator/(float b)const{return *this*(1/b);}
    constexpr V operator-()const{return {-x,-y,-z};}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float b){return *this=*this*b;}
};
constexpr V operator*(float a,V b){return b*a;}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),white(1,1,1);
constexpr V rgb(unsigned v){return V((v>>16)&255,(v>>8)&255,v&255);}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrt(dot(a,a));}
inline V unit(V a){return a/sqrt(max(1e-18f,dot(a,a)));}
inline float luma(V a){return dot(a,V(.245f,.67f,.085f));}
template<typename T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
template<typename T> inline T cubic(T a,T b,T c,T d,float t){return mix(mix(mix(a,b,t),mix(b,c,t),t),mix(mix(b,c,t),mix(c,d,t),t),t);}
template<typename T> inline T spline(T a,T b,T c,T d,float t){
    return b+((c-a)+((a*2-b*5+c*4-d)+((b-c)*3+d-a)*t)*t)*(.5f*t);
}
inline float cue(float t,std::initializer_list<std::pair<float,float>> p){
    auto last=*p.begin();for(auto v:p){if(v.first>t)return v.first==last.first?last.second:mix(last.second,v.second,S(last.first,v.first,t));last=v;}return last.second;
}
inline V yaw(V p,float a){return {p.x*cs(a)+p.z*sn(a),p.y,p.z*cs(a)-p.x*sn(a)};}
inline V pitch(V p,float a){return {p.x,p.y*cs(a)-p.z*sn(a),p.z*cs(a)+p.y*sn(a)};}
inline V roll(V p,float a){return {p.x*cs(a)-p.y*sn(a),p.y*cs(a)+p.x*sn(a),p.z};}
struct Frame{
    V p={},x=X,y=Y,z=Z;
    V dir(V a) const{return x*a.x+y*a.y+z*a.z;}
    V operator()(V a)const{return p+dir(a);}
    V operator()(float a,float b,float c=0)const{return (*this)(V(a,b,c));}
    V inverse(V a) const{V b=a-p;return {dot(x,b),dot(y,b),dot(z,b)};}
    Frame child(Frame f) const{return {(*this)(f.p),dir(f.x),dir(f.y),dir(f.z)};}
};
inline Frame pose(V p,float a=0,float b=0,float c=0){
    auto turn=[&](V v){return yaw(pitch(roll(v,c),b),a);};
    return {p,turn(X),turn(Y),turn(Z)};
}
struct View {
    Frame f;
    float lens,w2,h2;
    View()=default;
    View(int w,int h,V eye,V focus,float wScale,V up=Y){
        V z=unit(eye-focus),x=unit(cross(up,z));f={eye,x,cross(z,x),z};
        lens=w*wScale;w2=w*.5f;h2=h*.5f;
    }
    V screen(V a) const{
        V v=f.inverse(a);
        float q=1/max(.01f,-v.z);
        return {w2+v.x*q*lens,h2-v.y*q*lens,q};
    }
};
using Material=int;
struct Point{
    V p,c;float u,v;
    Point(V p,V c,float u=0,float v=0):p(p),c(c),u(u),v(v){}
};
struct Vertex {V p,n,c;float u,v;};
struct Tri {int a,b,c;Material mat;};
struct Hit{float depth=0,u=0,v=0;int t=-1;};
struct Surface {V p,n,c,view;float u,v;Material mat;};
struct Stage{
    int w,h,ss,W,H;float t; char look;
    bool control=getenv("STUDY_CONTROL") && atoi(getenv("STUDY_CONTROL"));
    Frame F;
    View cam,light;
    int LS=0;V def={14,10,26};
    vector<Vertex> verts;
    vector<Tri> tri;
    vector<V> pro,shpro;
    vector<Hit> hits;
    vector<float> shadow,z;
    vector<V> color;
    Stage(int w,int h,int ss,float t,char l):w(w),h(h),ss(ss),W(w*ss),H(h*ss),t(t),look(l){
        verts.reserve(260000);tri.reserve(450000);
    }
    template<class Func> void grid(int a,int b,Material mat,Func fn,bool wrapU=false,bool wrapV=false){
        int start=verts.size(),step=a+1;
        for(int j=0;j<=b;j++)for(int i=0;i<=a;i++){
            float u=float(i)/a,v=float(j)/b;
            Point q=fn(u,v);verts.push_back({F(q.p),{},q.c,q.u,q.v});
        }
        Vertex *p=verts.data()+start;
        if(look=='b'){
            // Lay down a metric chart on each parametric patch before projection.
            vector<float> uu(a+1),vv(b+1);
            for(int i=1;i<=a;i++)for(int j=0;j<=b;j++)
                uu[i]=max(uu[i],len(p[j*step+i].p-p[j*step+i-1].p));
            for(int j=1;j<=b;j++)for(int i=0;i<=a;i++)
                vv[j]=max(vv[j],len(p[j*step+i].p-p[(j-1)*step+i].p));
            for(int i=1;i<=a;i++)uu[i]+=uu[i-1];
            for(int j=1;j<=b;j++)vv[j]+=vv[j-1];
            for(int j=0;j<=b;j++)for(int i=0;i<=a;i++){
                p[j*step+i].u=uu[i]+noise(start,34)*.153f;p[j*step+i].v=vv[j]+noise(start,97)*.187f;
            }
        }
        for(int j=0;j<=b;j++)for(int i=0;i<=a;i++){
            int k=j*step+i;
            int prev=i?i-1:(wrapU?a-1:0),next=i<a?i+1:(wrapU?1:a);
            int low=j?j-1:(wrapV?b-1:0),high=j<b?j+1:(wrapV?1:b);
            p[k].n=unit(cross(p[j*step+next].p-p[j*step+prev].p,p[high*step+i].p-p[low*step+i].p));
            if(i<a&&j<b){
                int l=k+start;tri.push_back({l,l+1,l+step,mat});tri.push_back({l+1,l+step+1,l+step,mat});
            }
        }
    }
    template<class Func> void grid(int a,int b,Material m,V c,float su,float sv,Func fn,bool loop=false){
        grid(a,b,m,[&](float u,float v){return Point(fn(u,v),c,su*u,sv*v);},loop);
    }
    void egg(V p,V r,V c,Material m,int a=24,int b=14,Frame ax={}){
        grid(a,b,m,c,tau*max(r.x,r.z),r.y*pi,[&](float u,float v){
            float l=(v-.5f)*3.1414f;return p+ax.dir(r*V(sn(tau*u)*cs(l),sn(l),cs(tau*u)*cs(l)));
        },true);
    }
    template<class Func,class Rad> void tube(int a,int b,Material mat,V c,Func fn,Rad rad,V normal=Z){
        vector<V> line(a+1),ex(a+1),ey(a+1);
        vector<float> radii(a+1),l(a+1);
        for(int i=0;i<=a;i++){
            float u=float(i)/a;
            line[i]=fn(u);
            if constexpr(std::is_arithmetic_v<Rad>)radii[i]=rad;else radii[i]=rad(u);
            if(i)l[i]=l[i-1]+len(line[i]-line[i-1]);
        }
        for(int i=0;i<=a;i++){
            V dir=unit(line[min(i+1,a)]-line[max(i-1,0)]);
            if(abs(dot(dir,normal))>.995f)normal=abs(dir.y)>.9f?X:Y;
            ex[i]=unit(cross(normal,dir));ey[i]=cross(dir,ex[i]);normal=ey[i];
        }
        grid(b,a,mat,[&](float v,float u){
            int i=int(u*a+.5f);
            return Point(line[i]+(ex[i]*sn(v*tau)+ey[i]*cs(v*tau))*radii[i],c,l[i],v*tau*radii[a/2]);
        },true);
    }
    void stick(V a,V b,float r,V c,Material mat,int sides=10){
        tube(1,sides,mat,c,[&](float u){return mix(a,b,u);},r);
    }
    void shadows(int n, V source,V target,float angle){
        LS=n;light=View(n,n,source,target,angle);
    }
    template<bool depth> void raster(){
        int a=depth?LS:W,b=depth?LS:H;
        auto& pts=depth?shpro:pro;pts.resize(verts.size());View frame=depth?light:cam;
        for(int i=0;i<int(verts.size());i++)pts[i]=frame.screen(verts[i].p);
        if(depth)shadow.assign(a*b,0);else hits.assign(a*b,{});
        for(int n=0;n<int(tri.size());n++){
            auto [i,j,k,m]=tri[n];
            if constexpr(depth) if(m>=100)continue;
            V p=pts[i],q=pts[j],r=pts[k];
            if(max(max(p.z,q.z),r.z)>=18.f)continue;
            float xmin=min(min(p.x,q.x),r.x),ymin=min(min(p.y,q.y),r.y);
            float xmax=max(max(p.x,q.x),r.x),ymax=max(max(p.y,q.y),r.y);
            if(xmax<0||ymax<0||xmin>=a||ymin>=b)continue;
            int x0=max(0,int(xmin+.5f)),x1=min(a,int(xmax+.5f)),y0=max(0,int(ymin+.5f)),y1=min(b,int(ymax+.5f));
            V e=q-p,f=r-p;
            float det=e.x*f.y-e.y*f.x;
            if(abs(det)<1e-7f)continue;
            float du=f.y/det,dv=-e.y/det;
            for(int y=y0;y<y1;y++){
                float u=(x0+.5f-p.x)*du-(y+.5f-p.y)*f.x/det,v=(x0+.5f-p.x)*dv+(y+.5f-p.y)*e.x/det;
                int l=y*a+x0;
                for(int x=x0;x<x1;x++,l++,u+=du,v+=dv){
                    if(u<-.000002f||v<-.000002f||u+v>1.000002f)continue;
                    float z=p.z+e.z*u+f.z*v;
                    if constexpr(depth){shadow[l]=max(shadow[l],z);}
                    else if(z>hits[l].depth){
                        // In the virtual camera an immersed stripe of blade must not
                        // reflect from the air side of the meniscus.
                        if(cam.f.p.y<0 && (verts[i].p.y*p.z*(1-u-v)+verts[j].p.y*q.z*u+verts[k].p.y*r.z*v)<0)continue;
                        hits[l]={z,u,v,n};
                    }
                }
            }
        }
    }
    float visibility(V p,float bias=.014f)const{
        V a=light.screen(p);float x=a.x-.5f,y=a.y-.5f;
        if(x<0||y<0||x>=LS-1||y>=LS-1)return 1;
        int i=int(x)+int(y)*LS;x=frac(x);y=frac(y);
        auto read=[&](int i){return sat((a.z-shadow[i])/(sq(a.z)*bias)+1.5f);};
        return mix(mix(read(i),read(i+1),x),mix(read(i+LS),read(i+LS+1),x),y);
    }
    Surface surface(Hit h)const{
        Tri tr=tri[h.t];
        auto& a=verts[tr.a];auto& b=verts[tr.b];auto& c=verts[tr.c];
        float j=h.u*pro[tr.b].z/h.depth,k=h.v*pro[tr.c].z/h.depth,i=1-j-k;
        V p=a.p*i+b.p*j+c.p*k,v=unit(cam.f.p-p);
        V n=unit(a.n*i+b.n*j+c.n*k);if(dot(v,n)<0)n=-n;
        return {p,n,a.c*i+b.c*j+c.c*k,v,a.u*i+b.u*j+c.u*k,a.v*i+b.v*j+c.v*k,tr.mat};
    }
    template<class Shader> void develop(Shader fn){
        if(LS)raster<true>();
        raster<false>();
        color.assign(w*h,{});z.assign(w*h,0.f);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            auto& d=hits[y*W+x];int l=(y/ss)*w+x/ss;
            V c=def;
            if(d.t>=0)c=fn(surface(d),x,y);
            color[l]+=c*(1.f/(ss*ss));z[l]=max(z[l],d.depth);
        }
    }
    vector<V> blur(const vector<V>& orig,int r,int count=2) const{
        r=max(1,r);vector<V> a(orig),b(a.size());float scale=1.f/(r*2+1);
        for(int k=0;k<count;k++){
            for(int y=0;y<h;y++){
                int l=y*w;V avg;
                for(int i=-r;i<=r;i++)avg+=a[l+clamp(i,0,w-1)];
                for(int x=0;x<w;x++){
                    b[l+x]=avg*scale;avg+=a[l+min(x+r+1,w-1)]-a[l+max(0,x-r)];
                }
            }
            for(int x=0;x<w;x++){
                V avg;
                for(int i=-r;i<=r;i++)avg+=b[x+clamp(i,0,h-1)*w];
                for(int y=0;y<h;y++){
                    a[y*w+x]=avg*scale;avg+=b[x+min(y+r+1,h-1)*w]-b[x+max(0,y-r)*w];
                }
            }
        }
        return a;
    }
    void emit(){
        vector<uint8_t> out(w*h*3);
        auto clip=[](float f){return int(clamp(f+.5f,0.f,255.f));};
        for(int l=0;l<w*h;l++){
            V c=color[l];
            out[l*3]=clip(c.x);out[l*3+1]=clip(c.y);out[l*3+2]=clip(c.z);
        }
        if(fwrite(out.data(),1,out.size(),stdout)!=out.size())std::exit(74);
    }
};
struct Local{
    Stage& s;Frame old;
    Local(Stage& s,Frame f):s(s),old(s.F){s.F=s.F.child(f);}
    ~Local(){s.F=old;}
};
namespace art {
using namespace std;
inline float lum(V a){return .24f*a.x+.64f*a.y+.12f*a.z;}
inline V gray(float y){return V(y,y,y);}
inline V chroma(V a,float f){return mix(gray(lum(a)),a,f);}
inline float n2(float x,float y){
    int i=floorf(x),j=floorf(y); x=smooth(x-i);y=smooth(y-j);
    return mix(mix(randpm(i,j),randpm(i+1,j),x),mix(randpm(i,j+1),randpm(i+1,j+1),x),y);
}
inline float fb(float x,float y){return .62f*n2(x,y)+.32f*n2(2.22f*y,-2.22f*x)+.18f*n2(5.13f*x,5.13f*y)+.11f*n2(11.1f*y,11.1f*x);}
struct R{
    int i;
    float operator()(float lo=0,float hi=1){return mix(lo,hi,noise(i++));}
    V v(float a,float b){return V((*this)(a,b),(*this)(a,b),(*this)(a,b));}
};
inline V orient(float a,float y,float d=1){return V(d*sn(a),y,d*cs(a));}
inline V dir(float a){return {cs(a),sn(a),0};}
inline V offset(V a,V b,V up,float t,float arc){return mix(a,b,t)+up*(arc*4*t*(1-t));}
inline Frame axes(V o,V x,V y){V z=unit(cross(x,y));y=unit(y);return {o,cross(y,z),y,z};}
inline V ik(V a,V b,V pole,float l1,float l2){
    V d=b-a; float q=max(1e-5f,len(d));d=d/q;
    float x=(sq(q)+sq(l1)-sq(l2))/(2*q);
    return a+d*x+unit(pole-d*dot(d,pole))*sqrt(pos(sq(l1)-sq(x)));
}
inline void orb(Stage&s,V p,V r,V c,int m,int n=14,Frame ax={}){s.egg(p,r,c,m,n,max(4,n/2),ax);}
inline void box(Stage&s,V p,V r,V c,int m,Frame ax={}){
    V d[3]={ax.x*r.x,ax.y*r.y,ax.z*r.z};
    for(int a=0;a<3;a++)for(int k:{-1,1})s.grid(1,1,m,[&](float x,float y){
        V u=d[(a+1)%3],v=d[(a+2)%3];
        return Point(p+d[a]*k+u*(x*2-1)+v*(y*2-1),c,x*2*len(u),y*2*len(v));
    });
}
inline void cylinder(Stage&s,V a,V b,float ra,float rb,V c,int m,int n=16){
    V d=unit(b-a),x=unit(cross(abs(d.x)>.6f?Z:X,d)),y=cross(x,d);
    s.grid(n,5,m,[&](float u,float v){
        float r=v<.05f||v>.95f?.00001f:mix(ra,rb,sat(v*5-2));
        return Point(mix(a,b,sat((v-.399f)*4.95f))+r*(x*sn(tau*u)+y*cs(tau*u)),c,u,v);
    },true);
}
template<class Fn>void loft(Stage&s,V a,V b,V side,V c,int m,Fn fn,int n=18,int k=18){
    Frame f=axes(a,side,b-a);
    float l=len(b-a);
    s.grid(n,k,m,[&](float u,float v){V d=fn(v,tau*u);return Point(f(d.x,v*l+d.y,d.z),c,v*l,u*tau*l*.2f);},true);
}
template<typename F>inline void lathe(Stage&s,V p,float h,F radius,V col,int m,int n=20,int k=16){
 s.grid(n,k,m,[&](float u,float v){float r=radius(v);return Point(p+orient(tau*u,h*v,r),col,v*h,tau*r*u);},true);
}
template<typename F>inline void cord(Stage&s,F path,float a,float b,V col,int m,int n=12,int k=7){
    s.tube(n,k,m,col,path,[&](float u){return mix(a,b,u);});
}
inline void arc(Stage&s,V a,V b,V c,float r,V col,int m,int n=12){
    cord(s,[&](float u){return mix(mix(a,b,u),mix(b,c,u),u);},r,r,col,m,n);
}
inline V sample(const vector<V>& v,int w,int h,float x,float y){
 x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
 int i=int(x)+int(y)*w;return mix(mix(v[i],v[i+1],frac(x)),mix(v[i+w],v[i+w+1],frac(x)),frac(y));
}
inline void bloom(Stage&s,float amount,float threshold,float rad){
 vector<V> b=s.color;
 for(auto& c:b)c*=S(threshold,threshold+35,lum(c));
 b=s.blur(b,max(1,int(rad*s.w/1024)));
 for(int i=0;i<int(b.size());i++)s.color[i]+=b[i]*amount;
}
}
