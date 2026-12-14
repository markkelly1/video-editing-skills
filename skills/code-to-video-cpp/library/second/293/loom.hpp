#pragma once
// Adapted V, Frame, Stage mesh and projection routines from Unit 15 stage.hpp.
// New clipping, alpha test, silk layers, depth optics and fold construction.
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
inline float saw(float x){return frac(x+.5f)-.5f;}
inline float rad(float u,float v){return sqrt(u*u+v*v);}
inline V refl(V v,V n){return v-2*dot(n,v)*n;}
inline float power4(float x){return sq(sq(x));}
inline float power8(float x){return sq(power4(x));}
inline float power16(float x){return sq(power8(x));}
inline float tex(float u,float v,int z=0){
    int i=int(floorf(u)),j=int(floorf(v));u=smooth(u-i);v=smooth(v-j);
    return mix(mix(randpm(i,j,z),randpm(i+1,j,z),u),mix(randpm(i,j+1,z),randpm(i+1,j+1,z),u),v);
}
inline float band(float x,float a,float b){return S(b,a,abs(x));}
inline V quadbez(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline Frame along(V p,V end,V up=Z){V x=unit(end-p);if(abs(dot(up,x))>.995)up=Y;V y=unit(cross(up,x));return {p,x,y,cross(x,y)};}
enum Material {MATTE,FACE,EYE,GLINT,HAIR,METAL,CLOTH,FLAME,EMBER,WALL,GLASS,ARCH,DUST,LINE,STEEL,LAMP,SILK,
    FOLD,ROOF,SEAM,WOOD,PAPER,LINEN,FRUIT,HOLE,GAUZE,RIB,SHADE};
struct Point{
    V p,c;float u,v;
    Point(V p,V c,float u=0,float v=0):p(p),c(c),u(u),v(v){}
};
struct Vertex {V p,n,c;float u,v;V sunlight=white;};
struct Tri {int a,b,c;Material mat;};
struct Hit{float depth=0,u=0,v=0;int t=-1;};
struct Surface {V p,n,c,view;float u,v;Material mat;V sunlight=white;};
struct Stage{
    int w,h,ss,W,H;float t; char look;
    bool control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"));
    bool(*cutout)(float,float)=nullptr; vector<int> silk;
    Frame F;
    View cam,light;
    int LS=0;V def={14,10,26};
    vector<Vertex> verts;
    vector<Tri> tri;
    vector<V> pro,shpro;
    vector<Hit> hits;
    vector<float> shadow,z;
    vector<V> color,sampleColor;
    Stage(int w,int h,int ss,float t,char l):w(w),h(h),ss(ss),W(w*ss),H(h*ss),t(t),look(l){
        verts.reserve(125000);tri.reserve(232000);
    }
    template<class Func> void grid(int a,int b,Material mat,Func fn,bool wrapU=false,bool wrapV=false){
        int start=verts.size(),step=a+1;
        for(int j=0;j<=b;j++)for(int i=0;i<=a;i++){
            float u=float(i)/a,v=float(j)/b;
            Point q=fn(u,v);verts.push_back({F(q.p),{},q.c,q.u,q.v});
        }
        Vertex *p=verts.data()+start;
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
    void face(V a,V b,V c,V col,Material mat=MATTE){
        a=F(a);b=F(b);c=F(c);
        V n=unit(cross(b-a,c-a));int start=verts.size();
        verts.push_back({a,n,col,0,0});verts.push_back({b,n,col,1,0});verts.push_back({c,n,col,0,1});
        tri.push_back({start,start+1,start+2,mat});
    }
    void quad(V a,V b,V c,V d,V col,Material mat=MATTE){face(a,b,c,col,mat);face(a,c,d,col,mat);}
    void box(V p,V r,V c,Material m=MATTE){
        for(int k:{-1,1}){
            V i=X*r.x,j=Y*r.y,l=Z*r.z;
            auto side=[&](V x,V y,V z){V q=p+z*k;quad(q-x-y,q+x-y,q+x+y,q-x+y,c,m);};
            side(i,j,l);side(l,i,j);side(j,l,i);
        }
    }
    void beam(V a,V b,float y,float z,V col,Material m=MATTE,V up=Z){
        auto prior=F;F=F.child(along(a,b,up));float x=.5f*len(b-a);box({x,0,0},{x,y,z},col,m); F=prior;
    }
    void shadows(int n, V source,V target,float angle){
        LS=n;light=View(n,n,source,target,angle);
    }
    // Clip triangles crossing the eye plane. Retain original hidden faces for the light map.
    vector<unsigned char> hide;
    int oldSize=0;
    void clipNear(float znear=.09f){
        int N=tri.size();oldSize=N;hide.resize(N);
        vector<float> dep(verts.size());
        for(int i=0;i<int(verts.size());i++)dep[i]=dot(cam.f.p-verts[i].p,cam.f.z)-znear;
        for(int i=0;i<N;i++){
            auto [a,b,c,m]=tri[i];
            if(min({dep[a],dep[b],dep[c]})>=0)continue;
            hide[i]=1;if(max({dep[a],dep[b],dep[c]})<0)continue;
            int q[4]={0},j=0,last=c;
            for(int k:{a,b,c}){
                if((dep[k]>=0)!=(dep[last]>=0)){
                    float f=dep[last]/(dep[last]-dep[k]);Vertex x=verts[last],y=verts[k];q[j++]=verts.size();
                    verts.push_back({mix(x.p,y.p,f),mix(x.n,y.n,f),mix(x.c,y.c,f),mix(x.u,y.u,f),mix(x.v,y.v,f)});
                }
                if(dep[k]>=0)q[j++]=k;last=k;
            }
            tri.push_back({q[0],q[1],q[2],m});if(j==4)tri.push_back({q[0],q[2],q[3],m});
        }
    }
    template<bool depth> void raster(){
        int a=depth?LS:W,b=depth?LS:H;
        auto& pts=depth?shpro:pro;pts.resize(verts.size());View frame=depth?light:cam;
        for(int i=0;i<int(verts.size());i++)pts[i]=frame.screen(verts[i].p);
        if(depth)shadow.assign(a*b,0);else hits.assign(a*b,{});
        for(int n=0;n<int(tri.size());n++){
            auto [i,j,k,m]=tri[n];
            if constexpr(depth){if(m==FLAME||m==EMBER||m==DUST||m==GLINT||m==WALL||m==GLASS||m==GAUZE)continue;}
            else {if(n<oldSize&&hide[n])continue;if(m==GAUZE){silk.push_back(n);continue;}}
            V p=pts[i],q=pts[j],r=pts[k];
            if(max(max(p.z,q.z),r.z)>=45.f)continue;
            float xmin=min(min(p.x,q.x),r.x),ymin=min(min(p.y,q.y),r.y);
            float xmax=max(max(p.x,q.x),r.x),ymax=max(max(p.y,q.y),r.y);
            if(xmax<0||ymax<0||xmin>=a||ymin>=b)continue;
            int x0=max(0,int(xmin+.5f)),x1=min(a,int(xmax+.5f)),y0=max(0,int(ymin+.5f)),y1=min(b,int(ymax+.5f));
            V e=q-p,f=r-p;
            float det=e.x*f.y-e.y*f.x;
            if(abs(det)<1e-7f)continue;
            float du=f.y/det,dv=-e.y/det;
            for(int y=y0;y<y1;y++){
                float u0=-(y+.5f-p.y)*f.x/det,v0=(y+.5f-p.y)*e.x/det;
                int l=y*a+x0;
                for(int x=x0;x<x1;x++,l++){
                    float u=(x+.5f-p.x)*du+u0,v=(x+.5f-p.x)*dv+v0;
                    if(u<-.000002f||v<-.000002f||u+v>1.000002f)continue;
                    float z=p.z+e.z*u+f.z*v;
                    if(m==HOLE&&cutout){
                        float q1=u*q.z/z,q2=v*r.z/z,q0=1-q1-q2;
                        if(cutout(verts[i].u*q0+verts[j].u*q1+verts[k].u*q2,verts[i].v*q0+verts[j].v*q1+verts[k].v*q2))continue;
                    }
                    if constexpr(depth){shadow[l]=max(shadow[l],z);}
                    else if(z>hits[l].depth)hits[l]={z,u,v,n};
                }
            }
        }
    }
    float visibility(V p,float bias=.006f)const{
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
        return {p,n,a.c*i+b.c*j+c.c*k,v,a.u*i+b.u*j+c.u*k,a.v*i+b.v*j+c.v*k,tr.mat,a.sunlight*i+b.sunlight*j+c.sunlight*k};
    }
    template<class Shader> void develop(Shader fn){
        if(LS)raster<true>();
        clipNear();raster<false>();
        color.assign(w*h,{});z.assign(w*h,0.f);sampleColor.resize(W*H);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            auto& d=hits[y*W+x];int l=(y/ss)*w+x/ss;
            V c=def;
            if(d.t>=0)c=fn(surface(d),x,y); else c=fn({{}, {},def,unit(cam.f.z-cam.f.x*((x+.5f-cam.w2)/cam.lens)+cam.f.y*((y+.5f-cam.h2)/cam.lens)),0,0,DUST},x,y);
            sampleColor[y*W+x]=c;color[l]+=c*(1.f/(ss*ss));z[l]=max(z[l],d.depth);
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
    float soft(V p,float b=.006f,float radius=1.f)const{
        V i=light.f.x*(radius/(light.lens*light.screen(p).z)),j=light.f.y*len(i);
        return .25f*(visibility(p+i,b)+visibility(p-i,b)+visibility(p+j,b)+visibility(p-j,b));
    }
    // Composite real transmitted layers behind opaque seams. Depth-sort subdivided panels
    // in camera space, then retain the depth of the outer veil for the lens.
    template<class Filter> void layers(Filter fn){
        vector<V> buffer=std::move(sampleColor);
        vector<std::pair<float,int>> sorted;sorted.reserve(silk.size());
        for(int n:silk){
            auto [i,j,k,m]=tri[n];
            sorted.emplace_back(pro[i].z+pro[j].z+pro[k].z,n);
        }
        std::sort(sorted.begin(),sorted.end());
        for(auto [mean,n]:sorted){
            auto [i,j,k,m]=tri[n];
            V p=pro[i],q=pro[j],r=pro[k];
            float xmin=min(min(p.x,q.x),r.x),ymin=min(min(p.y,q.y),r.y);
            float xmax=max(max(p.x,q.x),r.x),ymax=max(max(p.y,q.y),r.y);
            if(xmax<0||ymax<0||xmin>=W||ymin>=H)continue;
            int x0=max(0,int(xmin+.5f)),x1=min(W,int(xmax+.5f)),y0=max(0,int(ymin+.5f)),y1=min(H,int(ymax+.5f));
            V e=q-p,f=r-p;
            float det=e.x*f.y-e.y*f.x;
            if(abs(det)<1e-7f)continue;
            float du=f.y/det,dv=-e.y/det;
            for(int y=y0;y<y1;y++){
                float u0=-(y+.5f-p.y)*f.x/det,v0=(y+.5f-p.y)*e.x/det;
                for(int x=x0,l=y*W+x0;x<x1;x++,l++){
                    float u=(x+.5f-p.x)*du+u0,v=(x+.5f-p.x)*dv+v0;
                    if(u<0||v<0||u+v>1)continue;
                    float d=p.z+e.z*u+f.z*v;
                    if(d<=hits[l].depth)continue;
                    int q=(y/ss)*w+x/ss;
                    z[q]=max(z[q],d);
                    buffer[l]=fn(surface({d,u,v,n}),buffer[l]);
                }
            }
        }
        color.assign(w*h,{});float a=1.f/(ss*ss);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++)color[(y/ss)*w+x/ss]+=buffer[y*W+x]*a;
    }
    void finish(float focus,float blurFactor,float glow=.06f,float vignette=.09f,float film=2.f,float occ=.16f){
        // Depth-dependent circle of confusion. Accumulate only neighbours that can cover this sample.
        float k=w/1024.f;
        if(occ>0){
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                int i=y*w+x;float p=z[i];
                if(p==0)continue;
                float a=0;
                for(int r:{1,4,10,21}){
                    int rr=max(1,int(r*k)),cx=max(0,x-rr)-x,dx=min(w-1,x+rr)-x;
                    int cy=(max(0,y-rr)-y)*w,dy=(min(h-1,y+rr)-y)*w;
                    float s=cam.lens/(p*ss*rr);
                    auto oc=[&](float d){float l=(d-p)*s;return sat(l-.18f)*sat(1.4f-.15f*l);};
                    a+=oc(z[i+cx])+oc(z[i+dx])+oc(z[i+cy])+oc(z[i+dy]);
                }
                color[i]*=1-occ*min(a/5.5f,1.3f);
            }
        }
        if(blurFactor>0){
            vector<V> raw=color;
            V samples[28];for(int t=0;t<28;t++)samples[t]=V(sn(2.4f*t),cs(2.4f*t))*sqrt((t+.5f)/28.f);
            float scale=blurFactor*k;
            for(int i=0;i<w*h;i++){
                float r=min(11.f,scale*abs(focus*z[i]-1));if(r<.48f)continue;
                int x=i%w,y=i/w;V c=raw[i];float weight=1;
                int n=r<3?12:28; r*=sqrt(28.f/n);
                for(int t=0;t<n;t++){
                    V off=samples[t]*r;
                    int j=clamp(int(x+off.x+.5f),0,w-1)+w*clamp(int(y+off.y+.5f),0,h-1);
                    float a=z[j]<=z[i]?1.f:sat((abs(focus*z[j]-1)*scale+.17f)/r);
                    c+=raw[j]*a;weight+=a;
                }
                color[i]=mix(raw[i],c/weight,S(.48f,1.1f,r));
            }
        }
        vector<V> haze;
        if(glow>0){haze=color;for(V& c:haze)c*=sat((luma(c)-150)/95);haze=blur(haze,max(1,int(9*k)));}
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=x+w*y;
            float v=sq((x+.5f)*2/w-1)+.73f*sq((y+.5f)*2/h-1);
            V c=color[i];
            if(glow>0)c+=haze[i]*glow;
            auto shoulder=[](float k){return k<224?k:224+36*(k-224)/(36+k-224);};
            color[i]=V(shoulder(c.x),shoulder(c.y),shoulder(c.z))*(1-vignette*v*.75f)+white*(film*randpm(x,y,419));
        }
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
