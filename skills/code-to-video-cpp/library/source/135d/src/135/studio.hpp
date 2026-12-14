#pragma once
// Orthographic product studio. Distances are in nominal 1024 x 576 film units.
// The camera points down -Z. Colours are floating display values in the range 0..255.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
using std::vector;
using std::min;
using std::max;
constexpr float PI=3.14159265358979f, TAU=2*PI;
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float sq(float a){return a*a;}
inline float cub(float a){return a*a*a;}
inline float bell(float x){return expf(-x*x);}
inline float smooth(float x){x=sat(x);return x*x*(3.f-2.f*x);}
inline float ease(float a,float b,float t){return smooth((t-a)/(b-a));}
inline float quint(float a,float b,float t){float x=sat((t-a)/(b-a));return x*x*x*(x*(x*6-15)+10);}
inline float hash(int x,int y){uint32_t k=uint32_t(x)*0x85157af5u+uint32_t(y)*0xa503d719u;k^=k>>16;k*=0x7feb352du;k^=k>>15;k*=0x846ca68bu;k^=k>>16;return k*(1.f/4294967296.f);}
struct V{
    float x,y,z;
    constexpr V(float a=0):x(a),y(a),z(a){}
    constexpr V(float x,float y,float z=0):x(x),y(y),z(z){}
    V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
    V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
    V operator*(float a)const{return {x*a,y*a,z*a};}
    V operator/(float a)const{return *this*(1.f/a);}
    V& operator+=(V a){return *this=*this+a;}
};
inline V operator*(float a,V v){return v*a;}
inline V rgb(int c){return V((c>>16)&255,(c>>8)&255,c&255);}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1.f/sqrtf(max(1e-16f,dot(a,a))));}
template<class T> T mix(T a,T b,float x){return a+(b-a)*x;}
const V X(1,0,0),Y(0,1,0),Z(0,0,1);
struct M{
    V x=X,y=Y,z=Z;
    V operator*(V p)const{return x*p.x+y*p.y+z*p.z;}
    M operator*(M p)const{return {*this*p.x,*this*p.y,*this*p.z};}
    V inv(V p)const{return {dot(x,p),dot(y,p),dot(z,p)};}
};
inline M rx(float a){float c=cosf(a),s=sinf(a);return {X,{0,c,s},{0,-s,c}};}
inline M ry(float a){float c=cosf(a),s=sinf(a);return {{c,0,-s},Y,{s,0,c}};}
inline M rz(float a){float c=cosf(a),s=sinf(a);return {{c,s,0},{-s,c,0},Z};}
inline V bez(V a,V b,V c,V d,float x){return a*cub(1-x)+b*(3*x*sq(1-x))+c*(3*x*x*(1-x))+d*cub(x);}
struct Placement {
    M r;V p;
    V operator()(V v)const{return p+r*v;}
    Placement at(V v,M m={})const{return {r*m,p+r*v};}
};
struct Vertex{V p,n,c;};
struct Hit{float z=-1e5f;int id=0;V n,c;};
struct Studio{
    int w,h,sw,sh;
    float scale;
    float dx=-.46f,dy=.79f;
    vector<Hit> hit;
    vector<float> shadow;
    vector<V> img;
    bool casts=true;
    // A physical tray lip limits the line of sight through each recess.
    float clipx=0,clipy=0,clipw=0,cliph=0,clipr=0;
    void mask(float cx,float cy,float w0,float h0,float r=22){
        clipx=cx*scale+(w-1)*.5f;clipy=-cy*scale+(h-1)*.5f;
        clipw=w0*scale;cliph=h0*scale;clipr=r*scale;
    }
    Studio(int w,int h):w(w),h(h),sw(w+256),sh(h+320),scale(w/1024.f),
       hit(w*h),shadow(sw*sh,-1e5f),img(w*h){}
    V pixel(int x,int y,float z=0)const{return {(x+.5f-w*.5f)/scale,(h*.5f-y-.5f)/scale,z};}
    template<bool depth>
    void tri(Vertex a,Vertex b,Vertex c,int id){
        auto project=[&](V p){if constexpr(depth){p.x-=p.z*dx;p.y-=p.z*dy;}
            return V(p.x*scale+((depth?sw:w)-1)*.5f,-p.y*scale+((depth?sh:h)-1)*.5f,p.z);};
        V A=project(a.p),B=project(b.p),C=project(c.p);
        int W=depth?sw:w,H=depth?sh:h;
        int x0=max(0,int(ceilf(min({A.x,B.x,C.x})))), x1=min(W-1,int(floorf(max({A.x,B.x,C.x}))));
        int y0=max(0,int(ceilf(min({A.y,B.y,C.y})))), y1=min(H-1,int(floorf(max({A.y,B.y,C.y}))));
        if(x0>x1||y0>y1)return;
        V d=B-A,e=C-A; float D=d.x*e.y-e.x*d.y;
        if(fabsf(D)<1.e-7f)return;
        float ux=e.y/D,uy=-e.x/D,vx=-d.y/D,vy=d.x/D;
        for(int y=y0;y<=y1;y++){
            float ub=(y-A.y)*uy,vb=(y-A.y)*vy;
            int l=x0,r=x1;
            if(clipw>0){
                float m=fabsf(y-clipy-(depth?160.f:0.f))-cliph+clipr;
                if(m>=clipr)continue;
                float width=clipw-(m>0?clipr-sqrtf(clipr*clipr-m*m):0);
                l=max(l,int(ceilf(clipx+(depth?128.f:0.f)-width)));
                r=min(r,int(floorf(clipx+(depth?128.f:0.f)+width)));
            }
            for(int x=l;x<=r;x++){
                float u=(x-A.x)*ux+ub,v=(x-A.x)*vx+vb;
                if(u<-.000008f||v<-.000008f||u+v>1.000008f)continue;
                float z=A.z+u*d.z+v*e.z;int i=y*W+x;
                if constexpr(depth)shadow[i]=max(z,shadow[i]);
                else if(z>hit[i].z){hit[i]={z,id,a.n+(b.n-a.n)*u+(c.n-a.n)*v,a.c+(b.c-a.c)*u+(c.c-a.c)*v};}
            }
        }
    }
    void triangle(Vertex a,Vertex b,Vertex c,int id){
        if(casts)tri<true>(a,b,c,id);
        tri<false>(a,b,c,id);
    }
    template<class F>
    void grid(int m,int n,int id,F fn){
        vector<Vertex> a(m+1),b(m+1);
        for(int j=0;j<=n;j++){
            for(int i=0;i<=m;i++){
                b[i]=fn(float(i)/m,float(j)/n);
                if(i&&j){triangle(a[i-1],a[i],b[i],id);triangle(a[i-1],b[i],b[i-1],id);}
            }
            a.swap(b);
        }
    }
    template<class F,class C>
    void skin(int m,int n,int id,F point,C paint){
        grid(m,n,id,[&](float u,float v){
            constexpr float d=.0008f;
            V p=point(u,v),du=point(sat(u+d),v)-point(sat(u-d),v),dv=point(u,sat(v+d))-point(u,sat(v-d));
            return Vertex{p,norm(cross(du,dv)),paint(u,v,p)};
        });
    }
    void oval(Placement t,V r,V color,int id=1,int m=56,int n=32){
        grid(m,n,id,[&](float u,float v){
            float a=u*TAU,b=(v-.5f)*PI;V p(cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b));
            return Vertex{t(p*r),norm(t.r*V(p.x/r.x,p.y/r.y,p.z/r.z)),color};
        });
    }
    template<class F,class R>
    void pipe(int m,int n,int id,F path,R radius,V col,V guide=Z){
        grid(n,m,id,[&](float u,float v){
            V p=path(v),T=norm(path(sat(v+.001f))-path(sat(v-.001f))),U=norm(cross(guide,T)),B=cross(T,U);
            float a=TAU*u; V N=U*cosf(a)+B*sinf(a);
            return Vertex{p+N*radius(v),N,col};
        });
    }
    void line(V a,V b,float r,V col,int id=1){
        pipe(1,20,id,[&](float t){return mix(a,b,t);},[&](float){return r;},col,fabsf(norm(b-a).z)>.97f?X:Z);
        oval({{},a},V(r),col,id,20,12);oval({{},b},V(r),col,id,20,12);
    }
    // Round the silhouette and the top edge independently. Flat face fan between the arcs.
    void slab(Placement t,V r,float corner,float bevel,V color,int id=1,int res=16){
        float k=min({corner,r.x,r.y});bevel=min({k,r.z,bevel});
        vector<Vertex> prev,reserve;
        int ring=4*(res+1);
        for(int j=0;j<=18;j++){
            float u=j<=9?float(j)/9:float(j-10)/8, a=j<=9?(u-1)*PI/2:u*PI/2;
            float z=(j<=9?-1:1)*(r.z-bevel)+bevel*sinf(a),rad=k-bevel+bevel*cosf(a);
            vector<Vertex> row;row.reserve(ring);
            for(int f=0;f<4;f++)for(int i=0;i<=res;i++){
                float phi=(f+float(i)/res)*PI/2;
                V dir(cosf(phi),sinf(phi),0);
                V p((f==0||f==3?1:-1)*(r.x-k),(f<2?1:-1)*(r.y-k),z);
                row.push_back({t(p+dir*rad),t.r*(dir*cosf(a)+Z*sinf(a)),color});
            }
            for(int i=0;i<ring;i++){
                int l=(i+1)%ring;
                if(j){triangle(prev[i],prev[l],row[l],id);triangle(prev[i],row[l],row[i],id);}
                if(j==0||j==18)triangle({t({0,0,z}),t.r.z*(j?1.f:-1.f),color},row[i],row[l],id);
            }
            prev.swap(row);
        }
    }
    // Shadow samples on a sunflower disc. Penumbrae grow with blocker distance.
    struct SampleSet{std::array<V,64> off;
        SampleSet(){for(int i=0;i<64;i++){float a=i*2.39996323f,d=sqrtf((i+.5f)/64);off[i]={cosf(a)*d,sinf(a)*d};}}
    };
    inline static const SampleSet disk{};
    float shadowAt(V p,float softness=.25f,float bias=2.f)const{
        float X=(p.x-dx*p.z)*scale+.5f*sw,Y=(-p.y+dy*p.z)*scale+.5f*sh;
        auto dep=[&](float x,float y){
            return (x>=0&&y>=0&&x<sw&&y<sh)?shadow[int(y)*sw+int(x)]-p.z-bias:-1e4f;};
        float sum=0,weight=0;
        for(int i=0;i<64;i+=11){
            V v=disk.off[i]*(scale*6); float h=dep(X+v.x,Y+v.y);
            if(h>0){sum+=h;weight+=1;}
        }
        if(weight==0)return 0;
        float radius=min(45.f,softness*sum/weight+1.6f)*scale, s=0;
        for(int i=0;i<64;i+=3){
            V v=disk.off[i]*radius;
            s+=ease(0,8,dep(X+v.x,Y+v.y));
        }
        return s/22;
    }
    float ambient(int x,int y,V n,float z,float radius=28)const{
        float total=0;int taps=0;
        for(int i=0;i<64;i+=5){
            V v=disk.off[i]*(radius*scale*sqrtf((i+.5f)/64));int ix=roundf(v.x),iy=roundf(v.y);
            int xx=x+ix,yy=y+iy;if(xx<0||xx>=w||yy<0||yy>=h)continue;
            V d(ix/scale,-iy/scale,hit[yy*w+xx].z-z);
            float l2=dot(d,d);if(l2<.1f)continue;
            float s=max(0.f,(dot(d,n)-.12f)/sqrtf(l2)-.035f);
            total+=s/(1+.9f*l2/(radius*radius));taps++;
        }
        return total/max(1,taps);
    }
    V fetch(const vector<V>& b,float x,float y)const{
        x=std::clamp(x,0.f,w-1.001f);y=std::clamp(y,0.f,h-1.001f);
        int i=int(y)*w+int(x);return mix(mix(b[i],b[i+1],x-int(x)),mix(b[i+w],b[i+w+1],x-int(x)),y-int(y));
    }
    vector<V> blur(const vector<V>& src,float radius,int passes=3)const{
        vector<V> im=src,tmp(w*h);
        int r=max(1,int(radius*scale+.5f)); float k=1.f/(2*r+1);
        for(int n=0;n<passes;n++){
            for(int y=0;y<h;y++){
                V sum=im[y*w]*(r+1);
                for(int x=1;x<=r;x++)sum+=im[y*w+x];
                for(int x=0;x<w;x++){
                    tmp[y*w+x]=sum*k;
                    sum+=im[y*w+min(w-1,x+r+1)]-im[y*w+max(0,x-r)];
                }
            }
            vector<V> row(w);
            for(int y=0;y<=r;y++)for(int x=0;x<w;x++)row[x]+=tmp[y*w+x]*(y==0?r+1:1);
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                im[y*w+x]=row[x]*k;
                row[x]+=tmp[min(h-1,y+r+1)*w+x]-tmp[max(0,y-r)*w+x];
            }
        }
        return im;
    }
    void write(int factor,float dither=.85f){
        vector<unsigned char> buf;
        buf.reserve(w*h*3/(factor*factor));
        for(int y=0;y<h;y+=factor)for(int x=0;x<w;x+=factor){
            V c;
            for(int j=0;j<factor;j++)for(int i=0;i<factor;i++)c+=img[(y+j)*w+x+i];
            c=c/float(factor*factor)+V(.5f+dither*(hash(x,y)-.5f));
            for(float a:{c.x,c.y,c.z})buf.push_back(std::clamp(a,0.f,255.f));
        }
        if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())exit(1);
    }
};
