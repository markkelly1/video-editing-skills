#pragma once
// Raster core and geometry from Night Shift Style Auditions / 15 / stage.hpp, adapted locally. Coordinates in millimetres, camera on +Z, +Y up.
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
enum Material {MATTE,FACE,LIPS,LASH,EYE,IRIS,GLINT,HAIR,METAL,GEM,CLOTH,CREAM,WAX,FLAME,EMBER,WALL,GLASS,ARCH,DUST,LINE,STEEL,LAMP,SILK,SCRAP,BRICK,FUR,WOOD,RIM,CLAY,STONE,SAND,TILE,PAPER,FIRE,GOLD,BRASS,ICE,SHADE,SHADOW,LEAF};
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
    bool control=getenv("STUDY_CONTROL")!=nullptr;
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
    void box(V p,V r,V c, Material mat,int n=1){
        for(int k=0;k<3;k++) for(float sign:{-1.f,1.f}){
            V x=k==0?X:k==1?Y:Z,y=k==0?Y:k==1?Z:X,z=cross(x,y);
            grid(n,n,mat,c,2*dot(x,r),2*dot(y,r),[&](float u,float v){
                return p+r*(x*(2*u-1)+y*(2*v-1)+sign*z);
            });
        }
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
            if constexpr(!depth) if(m==SHADOW)continue;
            if constexpr(depth) if((m==SCRAP&&control&&look=='a')||m==FLAME||m==EMBER||m==DUST||m==GLINT||m==WALL||m==GLASS)continue;
            V p=pts[i],q=pts[j],r=pts[k];
            if(max(max(p.z,q.z),r.z)>=1.f)continue;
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
                    else if(z>hits[l].depth)hits[l]={z,u,v,n};
                }
            }
        }
    }
    float visibility(V p,float bias=1.35f)const{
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
        if(ss==2&&look!='a'){
            for(int j=0;j<h;j++)for(int i=0;i<w;i++){
                int x=i*2,y=2*j,l=j*w+i;
                const Hit *e=&hits[y*W+x];
                float close=max(max(e[0].depth,e[1].depth),max(e[W].depth,e[W+1].depth));
                z[l]=close;
                if(e[0].t==e[1].t&&e[0].t==e[W].t&&e[0].t==e[W+1].t){
                    Hit d{(e[0].depth+e[W+1].depth)*.5f,(e[0].u+e[W+1].u)*.5f,(e[0].v+e[W+1].v)*.5f,e[0].t};
                    color[l]=d.t>=0?fn(surface(d),x,y):def;
                }else{
                    for(int v=0;v<2;v++)for(int u=0;u<2;u++){
                        Hit d=e[v*W+u];color[l]+=(d.t>=0?fn(surface(d),x+u,y+v):def)*.25f;
                    }
                }
            }
            return;
        }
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

inline float tex(float u,float v){
    int i=(int)floorf(u),j=(int)floorf(v);
    float a=smooth(u-i),b=smooth(v-j);
    return mix(mix(randpm(i,j),randpm(i+1,j),a),mix(randpm(i,j+1),randpm(i+1,j+1),a),b);
}
inline float grit(float x,float y){return tex(x,y)+.47f*tex(2.63f*x,2.71f*y)+.25f*tex(5.33f*x,5.61f*y);}
inline float p4(float x){return sq(sq(x));}
inline float p8(float x){return sq(p4(x));}
inline float p16(float x){return sq(p8(x));}
inline float p32(float x){return sq(p16(x));}
inline float p64(float x){return sq(p32(x));}
inline V refl(V n,V eye){return 2*n*dot(n,eye)-eye;}
inline V polar(float t){return {cs(t),sn(t),0};}
inline V course(float t){return {sn(t),0,cs(t)};}
inline V rot(V p,V axis,float a){return p*cs(a)+cross(axis,p)*sn(a)+axis*dot(axis,p)*(1-cs(a));}
inline float spow(float x,float n){return copysignf(powf(abs(x),n),x);}
inline float soft(const Stage& s,V p,float bias,float size){
    V q=s.light.screen(p);float x=q.x-.5f,y=q.y-.5f;
    if(x<size+1||y<size+1||x>=s.LS-size-2||y>=s.LS-size-2)return s.visibility(p,bias);
    float sc=1/(sq(q.z)*bias);
    auto read=[&](int i){return sat((q.z-s.shadow[i])*sc+1.5f);};
    auto sample=[&](float dx,float dy){
        float a=x+dx*size,b=y+dy*size;int i=int(a)+int(b)*s.LS;a=frac(a);b=frac(b);
        return mix(mix(read(i),read(i+1),a),mix(read(i+s.LS),read(i+s.LS+1),a),b);
    };
    return .2f*(sample(.0f,.0f)+sample(.86f,-.37f)+sample(-.86f,.37f)+sample(.37f,.86f)+sample(-.37f,-.86f));
}
inline float contact(const Stage& s,int x,int y,float extent){
    int i=x+y*s.W; float q=s.hits[i].depth;if(q<=0)return 0;
    float sc=1/(q*q*extent);
    auto test=[&](int of){float d=(s.hits[i+of].depth-q)*sc;return sat(d*5-.2f)*sat(1.5f-d*.6f);};
    int a=clamp(int(s.cam.lens*extent*q*.43f),3,32),b=a/2;
    if(min({x,y,s.W-1-x,s.H-1-y})<a)return 0;
    return (test(b)+test(-b)+test(b*s.W)+test(-b*s.W)+test(a*s.W+b)+test(-a*s.W-b)+test(a-s.W*b)+test(-a+s.W*b))*.125f;
}
inline V sampleAt(const vector<V>& arr,int w,int h,float x,float y){
    x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
    int i=int(x)+w*int(y); x=frac(x);y=frac(y);
    return mix(mix(arr[i],arr[i+1],x),mix(arr[i+w],arr[i+w+1],x),y);
}
// Gather glow in a quarter resolution light buffer. Keep the bright core compact.
inline void finish(Stage& s,float glow=.22f,float threshold=150.f,float vign=.25f,float grain=1.4f,float focus=0,float defocus=0){
    int w=s.w,h=s.h;
    if(focus>0&&defocus>0){
        vector<V> orig=s.color;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=x+w*y;float z=s.z[i];float r=clamp(abs(1-z*focus)*defocus*w/1024.f,0.f,7.f);
            if(r<.3f)continue;
            V avg=orig[i];float wt=1;
            for(int j=1;j<=16;j++){
                float a=2.3999632f*j,R=r*sqrtf(j/16.f);
                float u=x+R*cs(a),v=y+R*sn(a);int k=clamp(int(u+.5f),0,w-1)+w*clamp(int(v+.5f),0,h-1);
                float f=sat(2-20*(s.z[k]-z)*focus);
                avg+=sampleAt(orig,w,h,u,v)*f;wt+=f;
            }
            s.color[i]=avg/wt;
        }
    }
    int u=w/4,v=h/4;Stage small(u,v,1,0,'-');vector<V> buf(u*v),broad,narrow;
    if(glow>0&&v>1){
        for(int j=0;j<4*v;j++)for(int i=0;i<4*u;i++){
            V c=s.color[j*w+i];float b=luma(c);
            buf[(j/4)*u+i/4]+=c*(sat((b-threshold)/70.f)/16.f);
        }
        narrow=small.blur(buf,max(1,u/85));broad=small.blur(buf,max(2,u/21));
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V c=s.color[y*w+x];
        if(!narrow.empty()){
            float a=x*.25f-.375f,b=y*.25f-.375f;
            c+=(sampleAt(narrow,u,v,a,b)*.56f+sampleAt(broad,u,v,a,b)*.44f)*glow;
        }
        c*=1-vign*(sq((x+.5f)/w-.5f)*2.4f+sq((y+.5f)/h-.5f)*1.75f);
        auto shoulder=[](float x){return x<214?x:214+41*(x-214)/(25+x-214);};
        s.color[y*w+x]=V(shoulder(c.x),shoulder(c.y),shoulder(c.z))+white*(grain*randpm(x,y,325));
    }
}
