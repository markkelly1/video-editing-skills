#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <functional>
#include <utility>
using namespace std;
using U=uint32_t;
constexpr float PI=3.141592653589793f,TAU=2*PI;
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float sq(float x){return x*x;}
inline float cube(float x){return x*x*x;}
inline float q4(float x){return sq(x*x);}
inline float q8(float x){return sq(q4(x));}
inline float q16(float x){return sq(q8(x));}
inline float smooth(float x){return x*x*(3-2*x);}
inline float ease(float a,float b,float t){return smooth(sat((t-a)/(b-a)));}
inline float fpart(float x){return x-floorf(x);}
inline float saw(float x){return fpart(x+.5f)-.5f;}
inline float mix(float a,float b,float u){return a+u*(b-a);}
inline U hash32(U x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;}
inline float rnd(U x){return (hash32(x)>>8)*0x1p-24f;}
inline float sn(U x){return 2*rnd(x)-1;}
inline float noise(float x,float y){
    int ix=int(floorf(x)),iy=int(floorf(y));x=smooth(x-ix);y=smooth(y-iy);
    U k=ix+17781U*iy;
    return mix(mix(sn(k),sn(k+1),x),mix(sn(k+17781),sn(k+17782),x),y);
}
struct V{
    float x,y,z;
    constexpr V():x(0),y(0),z(0){}
    explicit constexpr V(float g):x(g),y(g),z(g){}
    constexpr V(float a,float b,float c=0):x(a),y(b),z(c){}
    constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr V operator-()const{return {-x,-y,-z};}
    constexpr V operator*(float k)const{return {x*k,y*k,z*k};}
    constexpr V operator*(V k)const{return {x*k.x,y*k.y,z*k.z};}
    constexpr V operator/(float k)const{return (*this)*(1/k);}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float k){return *this=*this*k;}
};
constexpr V operator*(float k,V p){return p*k;}
constexpr V operator+(float k,V p){return V(k)+p;}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),white(1);
constexpr V rgb(U c){return V((c>>16)&255,(c>>8)&255,c&255)*(1.f/255.f);}
constexpr V mix(V a,V b,float f){return a+(b-a)*f;}
constexpr float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
constexpr V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-b.x*a.y};}
inline float len(V a){return sqrtf(dot(a,a));}
inline float rad(float x,float y){return sqrtf(x*x+y*y);}
inline V unit(V a){return a*(1.f/sqrtf(dot(a,a)+1.e-18f));}
inline V rotX(V a,float t){float c=cosf(t),s=sinf(t);return {a.x,a.y*c-a.z*s,a.y*s+a.z*c};}
inline V rotY(V a,float t){float c=cosf(t),s=sinf(t);return {a.x*c+a.z*s,a.y,a.z*c-a.x*s};}
inline V rotZ(V a,float t){float c=cosf(t),s=sinf(t);return {a.x*c-a.y*s,a.y*c+a.x*s,a.z};}
inline V reflect(V v,V n){return v-n*(2*dot(v,n));}
inline V normal(V n){return unit(fabsf(n.y)>.897f?cross(n,X):cross(n,Y));}
inline V bez(V a,V b,V c,V d,float u){float r=1-u;return (r*r*r)*a+(3*r*r*u)*b+(3*r*u*u)*c+(u*u*u)*d;}
inline V tubeArc(V a,V b,V c,float u){return mix(mix(a,b,u),mix(b,c,u),u);}
template<size_t N> V spline(const array<V,N>& pts,float f){
    f=sat(f)*(N-1);int i=clamp(int(f),0,int(N)-2);float u=f-i;
    V a=pts[max(i-1,0)],b=pts[i],c=pts[i+1],d=pts[min(i+2,int(N)-1)];
    return b+u*.5f*((c-a)+u*((2*a-5*b+4*c-d)+u*(3*b-a-3*c+d)));
}
struct Basis {
    V x=X,y=Y,z=Z;
    V operator*(V v)const{return x*v.x+y*v.y+z*v.z;}
    V inv(V v)const{return {dot(v,x),dot(v,y),dot(v,z)};}
};
inline Basis basis(V axis,V up=Y){axis=unit(axis); V a=unit(cross(up,axis));return {a,cross(axis,a),axis};}
struct Vert{V p,c;};
struct SVert{V s,c,p;};
struct Pixel{V c;float d;};
struct Pic{
    int W,H,SS,w,h;
    float focal=1,hoff=0,voff=0;
    V eye,forward,rt,up;
    vector<Pixel> buf;
    bool control;
    Pic(int width,int height,int ss=2):W(width),H(height),SS(ss),w(W*ss),h(H*ss),buf(w*h),control(getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"))){}
    void camera(V pos,V aim,float verticalFovDeg,float roll=0){
        eye=pos;forward=unit(aim-pos);rt=unit(cross(forward,Y));up=cross(rt,forward);
        rt=cosf(roll)*rt+sinf(roll)*up;up=cross(rt,forward);
        hoff=(w-1)*.5f;voff=(h-1)*.5f;focal=.5f*h/tanf(verticalFovDeg*PI/360);
    }
    V ray(float x,float y)const{return forward+rt*((x-hoff)/focal)+up*((voff-y)/focal);}
    V project(V p)const{
        V a=p-eye;float k=1.f/dot(forward,a);
        return {hoff+dot(rt,a)*(k*focal),voff-dot(up,a)*(k*focal),k};
    }
    SVert proj(Vert v)const{return {project(v.p),v.c,v.p};}
    void clear(V c={}){fill(buf.begin(),buf.end(),Pixel{c,0});}
    // Secondary image cast from the inner surface of the clock crystal.
    // This skew projection lets the same triangles shade each other in the moving pool of colour.
    int M=0;
    V bend;
    vector<float> shadows;
    bool casting=false;
    V pane(V p)const{return p-bend*(5.2f-p.z);}
    inline V screen(V p)const{
        V q=pane(p);
        return {(q.x/4.6f+.5f)*M,(q.y/4.6f+.5f)*M,p.z};
    }
    inline void projectCaster(V a,V b,V c){
        V p=screen(a),q=screen(b),r=screen(c),e=q-p,f=r-p;
        int lo=max(0,int(ceilf(min({p.x,q.x,r.x})))),hi=min(M-1,int(floorf(max({p.x,q.x,r.x}))));
        int ba=max(0,int(ceilf(min({p.y,q.y,r.y})))),to=min(M-1,int(floorf(max({p.y,q.y,r.y}))));
        if(lo>hi||ba>to)return;
        float det=e.x*f.y-e.y*f.x;if(fabsf(det)<1.e-9f)return;
        float s=1.f/det,ux=f.y*s,uy=-f.x*s,vx=-e.y*s,vy=e.x*s;
        for(int y=ba;y<=to;y++){
            float u0=(y-p.y)*uy,v0=(y-p.y)*vy;
            for(int x=lo,k=y*M+lo;x<=hi;x++,k++){
                float u=u0+(x-p.x)*ux,v=v0+(x-p.x)*vx;
                if(u<-.0001f||v<-.0001f||u+v>1.0001f)continue;
                shadows[k]=max(shadows[k],p.z+e.z*u+f.z*v);
            }
        }
    }
    float shadow(V p){
        V a=screen(p);int i=int(a.x),j=int(a.y);
        if(i<1||j<1||i>=M-1||j>=M-1)return 1;
        float acc=0;
        for(int y=j-1;y<=j+1;y++)for(int x=i-1;x<=i+1;x++)
            acc+=ease(-.032f,-.010f,p.z-shadows[y*M+x]);
        return acc/9;
    }
    struct Plain{inline V operator()(int index,V colour,Pixel before,float depth)const{return colour;}};
    template<class Shade=Plain>
    inline void draw(SVert a,SVert b,SVert c,Shade shade=Shade()){
        if(casting)projectCaster(a.p,b.p,c.p);
        V p=a.s,e=b.s-p,f=c.s-p;
        if(p.z<=0||b.s.z<=0||c.s.z<=0)return;
        int x0=max(0,int(ceilf(min({p.x,b.s.x,c.s.x})))),x1=min(w-1,int(floorf(max({p.x,b.s.x,c.s.x}))));
        int y0=max(0,int(ceilf(min({p.y,b.s.y,c.s.y})))),y1=min(h-1,int(floorf(max({p.y,b.s.y,c.s.y}))));
        if(x0>x1||y0>y1)return;
        float det=e.x*f.y-e.y*f.x;if(fabsf(det)<1.e-7f)return;
        float s=1.f/det,ux=f.y*s,uy=-f.x*s,vx=-e.y*s,vy=e.x*s;
        V ec=b.c-a.c,fc=c.c-a.c;
        for(int y=y0;y<=y1;y++){
            float u0=(y-p.y)*uy,v0=(y-p.y)*vy;
            int k=y*w+x0;
            for(int x=x0;x<=x1;x++,k++){
                float u=u0+(x-p.x)*ux,v=v0+(x-p.x)*vx;
                if(u<-.00004f||v<-.00004f||u+v>1.00004f)continue;
                float d=p.z+e.z*u+f.z*v;
                if(d<=buf[k].d)continue;
                V col=shade(k,a.c+ec*u+fc*v,buf[k],d);buf[k]={col,d};
            }
        }
    }
    template<class Shade=Plain>
    inline void tri(Vert a,Vert b,Vert c,Shade s=Shade()){draw(proj(a),proj(b),proj(c),s);}
    inline void quad(Vert a,Vert b,Vert c,Vert d){auto i=proj(a),j=proj(b),k=proj(c),l=proj(d);draw(i,j,k);draw(i,k,l);}
    template<class Surface,class Shade=Plain>
    void grid(int nu,int nv,Surface fn,Shade shader=Shade()){
        vector<SVert> row(nu+1);SVert lft{},topl{};
        for(int j=0;j<=nv;j++){
            for(int i=0;i<=nu;i++){
                SVert curr=proj(fn(float(i)/nu,float(j)/nv));
                if(i&&j){draw(topl,row[i],curr,shader);draw(topl,curr,lft,shader);}
                topl=row[i];row[i]=lft=curr;
            }
        }
    }
    template<class Path,class Width,class Shade>
    void wire(int segments,int sides,Path path,Width width,Shade shader){
        V axis,aux;
        vector<SVert> row(sides+1);SVert lft{},topl{};
        for(int j=0;j<=segments;j++){
            float u=float(j)/segments,r=width(u);
            V center=path(u);
            V tangent=unit(path(min(1.f,u+.3f/segments))-path(max(0.f,u-.3f/segments)));
            if(j==0)axis=normal(tangent);
            aux=unit(cross(tangent,axis));axis=cross(aux,tangent);
            for(int i=0;i<=sides;i++){
                float t=TAU*i/sides;
                V n=axis*cosf(t)+aux*sinf(t),p=center+r*n;
                SVert curr={project(p),shader(p,n,u,t),p};
                if(i&&j){draw(topl,row[i],curr);draw(topl,curr,lft);}
                topl=row[i];row[i]=lft=curr;
            }
        }
    }
    template<class Path,class Shade>void wire(int segments,int sides,Path path,float radius,Shade shader){wire(segments,sides,path,[&](float){return radius;},shader);}
    template<class Shade>void oval(V ctr,V a,V b,V c,int sides,Shade shade){
        V aa=a/(dot(a,a)+1e-12f),bb=b/(dot(b,b)+1e-12f),cc=c/(dot(c,c)+1e-12f);
        grid(sides,sides/2,[&](float u,float v)->Vert{
            float s=TAU*u,t=PI*(v-.5f);
            V n={cosf(s)*cosf(t),sinf(s)*cosf(t),sinf(t)};
            V p=ctr+a*n.x+b*n.y+c*n.z;
            return {p,shade(p,unit(aa*n.x+bb*n.y+cc*n.z),u,v)};
        });
    }
    // Multi-scale optical diffusion at the print stage.
    void print(float glare=.1f,float vign=.13f,float grain=.009f,float threshold=.80f){
        vector<V> film(W*H);float id=1.f/(SS*SS);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            V acc;
            for(int j=0;j<SS;j++)for(int i=0;i<SS;i++)acc+=buf[(y*SS+j)*w+x*SS+i].c;
            film[y*W+x]=acc*id;
        }
        if(glare>0){
            int sw=(W+3)/4,sh=(H+3)/4;vector<V> gl(sw*sh),tmp(sw*sh);
            for(int y=0;y<H;y++)for(int x=0;x<W;x++){
                V a=film[y*W+x];float l=dot(a,V(.32,.55,.13));
                if(l>threshold)gl[y/4*sw+x/4]+=a*(min(l-threshold,2.f)/16.f);
            }
            for(int pass=0;pass<4;pass++){
                int r=max(1,int((.0018f+.00055f*pass*pass)*W));float d=1.f/(r+r+1);
                for(int j=0;j<sh;j++){V acc;for(int i=-r;i<=r;i++)acc+=gl[j*sw+max(i,0)];
                    for(int i=0;i<sw;i++){tmp[j*sw+i]=acc*d; acc+=gl[j*sw+min(sw-1,i+r+1)]-gl[j*sw+max(0,i-r)];}}
                for(int i=0;i<sw;i++){V acc;for(int j=-r;j<=r;j++)acc+=tmp[max(j,0)*sw+i];
                    for(int j=0;j<sh;j++){gl[j*sw+i]=acc*d; acc+=tmp[min(sh-1,j+r+1)*sw+i]-tmp[max(0,j-r)*sw+i];}}
                if(pass==1||pass==3)for(int y=0;y<H;y++)for(int x=0;x<W;x++){
                    float u=max(0.f,(x-1.5f)*.25f),v=max(0.f,(y-1.5f)*.25f);
                    int i=int(u),j=int(v),k=min(i+1,sw-1),m=min(j+1,sh-1);
                    film[y*W+x]+=mix(mix(gl[j*sw+i],gl[j*sw+k],u-i),mix(gl[m*sw+i],gl[m*sw+k],u-i),v-j)*(glare*(pass==1?.7f:1.15f));
                }
            }
        }
        vector<uint8_t> rgb8(W*H*3);
        auto byte=[](float a)->uint8_t{return uint8_t(sat(a)*255+.5f);};
        for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
            V a=film[i]*(1-vign*(sq(2.f*x/W-1)+sq(2.f*y/H-1)))+V(grain*sn(i+123));
            rgb8[i*3]=byte(a.x);rgb8[i*3+1]=byte(a.y);rgb8[i*3+2]=byte(a.z);
        }
        fwrite(rgb8.data(),1,rgb8.size(),stdout);
    }
};
// Two separable box passes. Fractional radii keep pull-focus movement continuous.
inline void soften(vector<V>& src,int w,int h,float radius,int passes=2){
    if(radius<.002f)return;
    int r=min(min(w-1,h-1),int(radius));float edge=radius-r,inv=1/(2*radius+1);
    vector<V> tmp(src.size());
    for(int pass=0;pass<passes;pass++){
        for(int y=0;y<h;y++){
            int k=y*w;V acc=src[k]*(r+1);for(int i=1;i<=r;i++)acc+=src[k+i];
            for(int i=0;i<w;i++){
                V lo=src[k+max(i-r-1,0)],hi=src[k+min(i+r+1,w-1)];
                tmp[k+i]=(acc+(lo+hi)*edge)*inv;
                acc+=hi-src[k+max(i-r,0)];
            }
        }
        for(int i=0;i<w;i++){
            V acc=tmp[i]*(r+1);for(int j=1;j<=r;j++)acc+=tmp[j*w+i];
            for(int j=0;j<h;j++){
                V lo=tmp[max(j-r-1,0)*w+i],hi=tmp[min(j+r+1,h-1)*w+i];
                src[j*w+i]=(acc+(lo+hi)*edge)*inv;
                acc+=hi-tmp[max(j-r,0)*w+i];
            }
        }
    }
}
