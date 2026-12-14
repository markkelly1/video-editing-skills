#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <utility>
#include <vector>
using std::array;
using std::vector;
using std::min;
using std::max;
using std::abs;
using std::clamp;
constexpr float pi=3.14159265359f, tau=pi*2.f;
inline float sat(float f){return clamp(f,0.f,1.f);}
template<class T> inline T mix(T a,T b,float f){return a+(b-a)*f;}
inline float s(float a,float b,float f){f=sat((f-a)/(b-a));return f*f*(3.f-f*2.f);}
inline float fract(float f){return f-floorf(f);}
inline float sq(float a){return a*a;}
inline float quart(float a){return sq(sq(a));}
inline float bell(float a){return expf(-a*a);}
inline float wave(float a){return 0.5f+0.5f*sinf(a);}
inline float rnd(uint32_t i){i^=i>>16;i*=0x7feb352dU;i^=i>>15;i*=0x846ca68bU;i^=i>>16;return (i&0xffffff)*(1.f/16777216.f);}
inline float n2(float x,float y){
    int ix=int(floorf(x)),iy=int(floorf(y));float fx=x-ix,fy=y-iy;fx*=fx*(3-2*fx);fy*=fy*(3-2*fy);
    uint32_t h=ix*12345u+iy*7919u;
    return mix(mix(rnd(h),rnd(h+12345u),fx),mix(rnd(h+7919u),rnd(h+20264u),fx),fy);
}
inline float fbm(float x,float y){return .57f*n2(x,y)+.27f*n2(x*2.12f+y,y*2.12f-x)+.115f*n2(x*4.57f,y*4.57f)+.045f*n2(x*11.f+y*3.f,y*11.f-x*3.f);}
struct V{
    float x=0,y=0,z=0;
    constexpr V()=default;
    constexpr V(float a,float b,float c):x(a),y(b),z(c){}
    V operator-()const{return {-x,-y,-z};}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float b)const{return {x*b,y*b,z*b};}
    V operator/(float b)const{return *this*(1.f/b);}
    void operator+=(V b){*this=*this+b;}
    void operator-=(V b){*this=*this-b;}
    void operator*=(float b){*this=*this*b;}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1},white{1,1,1};
inline V operator*(float b,V v){return v*b;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-a.y*b.x};}
inline float len2(V v){return dot(v,v);}
inline float len(V v){return sqrtf(len2(v));}
inline V norm(V v){return v*(1.f/sqrtf(max(1e-17f,len2(v))));}
inline V rot(V p,V axis,float a){float c=cosf(a);return p*c+axis*(dot(p,axis)*(1-c))+cross(axis,p)*sinf(a);}
inline V rgb(int c){return V((c>>16)&255,(c>>8)&255,c&255)*(1.f/255);}
inline float luma(V c){return dot(c,{.23f,.68f,.09f});}
inline V cubic(V a,V b,V c,V d,float t){return mix(mix(mix(a,b,t),mix(b,c,t),t),mix(mix(b,c,t),mix(c,d,t),t),t);}
inline V hermite(V a,V b,V va,V vb,float t){return cubic(a,a+va/3,b-vb/3,b,t);}
struct RayVertex { V pos,c; };
struct Screen {float x=0,y=0,q=0;V c;};
struct Lens{
    V eye,rt=X,up=Y,fw=Z;
    float fx=0,cx=0,cy=0;
    void aim(V e,V target,float lens,int W,int H,float roll=0){
        eye=e;fw=norm(target-e);rt=rot(norm(cross(Y,fw)),fw,roll);up=cross(fw,rt);
        fx=H*lens;cx=W*.5f;cy=H*.5f;
    }
    Screen project(V p,V col={})const{
        p-=eye;float z=dot(p,fw),q=1/max(.01f,z);
        return {cx+fx*q*dot(p,rt),cy-fx*q*dot(p,up),z<.025f?-1:q,col};
    }
    V ray(float x,float y)const{return fw+rt*((x-cx)/fx)+up*((cy-y)/fx);}
};
struct Pixel{V c;float q=0;};
struct Film{
    const int w,h,k,W,H;bool control;
    vector<Pixel> pix;
    vector<V> img;
    Lens cam;
    float jitterX=0,jitterY=0;
    Film(int width,int height,int aa):w(width),h(height),k(aa),W(w*k),H(h*k),control(std::getenv("STUDY_CONTROL")),pix(W*H),img(w*h){cam.aim({},Z,1,W,H);}
    void aim(V e,V t,float lens,float roll=0){cam.aim(e,t,lens,W,H,roll);cam.cx+=k*jitterX;cam.cy+=k*jitterY;}
    Screen project(V p,V c={})const{return cam.project(p,c);}
    Screen project(RayVertex p)const{return cam.project(p.pos,p.c);}
    void clear(){std::fill(pix.begin(),pix.end(),Pixel{});}
    template<class F>void sky(F shade){
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V ray=cam.ray((x+.5f)*k,(y+.5f)*k),v=shade(ray,x,y);
            for(int j=0;j<k;j++)for(int i=0;i<k;i++)pix[(k*y+j)*W+k*x+i]={v,0};
        }
    }
    template<class F> void fill(Screen a,Screen b,Screen c,F shade){
        if(min({a.q,b.q,c.q})<=0)return;
        int x0=max(0,int(ceilf(min({a.x,b.x,c.x})-.5f))),x1=min(W-1,int(floorf(max({a.x,b.x,c.x})-.5f)));
        int y0=max(0,int(ceilf(min({a.y,b.y,c.y})-.5f))),y1=min(H-1,int(floorf(max({a.y,b.y,c.y})-.5f)));
        if(x1<x0||y1<y0)return;
        float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y,den=bx*cy-by*cx;
        if(abs(den)<1e-7f)return;
        float r=1.f/den,ux=cy*r,uy=-cx*r,vx=-by*r,vy=bx*r;
        float dx=x0+.5f-a.x,dy=y0+.5f-a.y,us=dx*ux+dy*uy,vs=dx*vx+dy*vy;
        float qb=b.q-a.q,qc=c.q-a.q;V cb=b.c-a.c,cc=c.c-a.c;
        for(int y=y0;y<=y1;y++,us+=uy,vs+=vy){
            float u=us,v=vs;Pixel* p=&pix[y*W+x0];
            for(int x=x0;x<=x1;x++,p++,u+=ux,v+=vx){
                if(u<-.00002f||v<-.00002f||u+v>1.00002f)continue;
                float q=a.q+u*qb+v*qc;
                if(q>p->q)*p={shade(a.c+cb*u+cc*v),q};
            }
        }
    }
    void tri(Screen a,Screen b,Screen c){fill(a,b,c,[](V v){return v;});}
    void face(RayVertex a,RayVertex b,RayVertex c){tri(project(a),project(b),project(c));}
    void quad(Screen a,Screen b,Screen c,Screen d){tri(a,b,c);tri(c,d,a);}
    void quad(RayVertex a,RayVertex b,RayVertex c,RayVertex d){quad(project(a),project(b),project(c),project(d));}
    template<class F>void mesh(int nu,int nv,F fun){
        vector<Screen> edge(nv+1);
        for(int i=0;i<=nu;i++){
            Screen left{},corner{};
            for(int j=0;j<=nv;j++){
                auto p=project(fun((float)i/nu,(float)j/nv));
                if(i&&j)quad(corner,left,p,edge[j]);
                corner=edge[j];edge[j]=p;left=p;
            }
        }
    }
    template<class F>void ellipsoid(V p,V a,V b,V c,int n,F shade){
        mesh(n,2*n,[&](float u,float v){
            float r=sinf(pi*u),x=cosf(tau*v)*r,y=cosf(pi*u),z=sinf(tau*v)*r;
            V pt=p+a*x+b*y+c*z;
            V normal=norm(a*(x/len2(a))+b*(y/len2(b))+c*(z/len2(c)));
            return RayVertex{pt,shade(pt,normal)};
        });
    }
    template<class F,class G>void tube(int n,int m,F path,G shade,V ref=Z){
        V U,VV,p;float rad;
        mesh(n,m,[&](float u,float v){
            if(v==0){
                auto [q,r]=path(u);rad=r;p=q;
                V t=norm(path(min(u+.0005f,1.f)).first-path(max(u-.0005f,0.f)).first);
                if(u==0&&abs(dot(t,ref))>.99f)ref=X;
                U=norm(cross(t,ref));ref=VV=cross(U,t);
            }
            V N=U*cosf(tau*v)+VV*sinf(tau*v),pt=p+N*rad;
            return RayVertex{pt,shade(pt,N,u,v)};
        });
    }
    void mote(V p,float rad,V c,float alpha,bool add=true){
        Screen a=project(p);if(a.q<=0)return;
        float r=cam.fx*a.q*rad;
        if(r<.9f){alpha*=sq(r/.9f);r=.9f;}
        int x0=max(0,(int)floorf(a.x-r)),x1=min(W-1,(int)floorf(a.x+r)),y0=max(0,(int)floorf(a.y-r)),y1=min(H-1,(int)floorf(a.y+r));
        float inv=1/sq(r);
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            Pixel &b=pix[y*W+x];if(a.q<=b.q)continue;
            float d=(sq(x+.5f-a.x)+sq(y+.5f-a.y))*inv;
            float al=alpha*sq(max(1-d,0.f));
            b.c=add?b.c+c*al:mix(b.c,c,al);
        }
    }
    void read(float weight=1){
        weight/=k*k;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V c;for(int j=0;j<k;j++)for(int i=0;i<k;i++)c+=pix[(k*y+j)*W+k*x+i].c;
            img[y*w+x]+=c*weight;
        }
    }
    void glow(float threshold,float strength,int scale=5){
        int nw=(w+scale-1)/scale,nh=(h+scale-1)/scale;
        vector<V> hi(nw*nh),buf(nw*nh);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V c=img[y*w+x];float l=luma(c);
            hi[(y/scale)*nw+x/scale]+=c*(sat((l-threshold)/max(l,.00001f))/(scale*scale));
        }
        for(int it=0;it<2;it++)for(int d=0;d<2;d++){
            for(int y=0;y<nh;y++)for(int x=0;x<nw;x++){
                auto v=[&](int j){return hi[clamp(y+(d?j:0),0,nh-1)*nw+clamp(x+(d?0:j),0,nw-1)];};
                buf[y*nw+x]=(v(-2)+v(2)+(v(-1)+v(1))*4+v(0)*6)*(1/16.f);
            }
            hi.swap(buf);
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float u=clamp((x+.5f)/scale-.5f,0.f,nw-1.f),v=clamp((y+.5f)/scale-.5f,0.f,nh-1.f);
            int i=u,j=v,l=min(i+1,nw-1),m=min(j+1,nh-1);
            img[y*w+x]+=mix(mix(hi[j*nw+i],hi[j*nw+l],u-i),mix(hi[m*nw+i],hi[m*nw+l],u-i),v-j)*strength;
        }
    }
    void print(int frame,float grain,float vignette){
        vector<uint8_t> out(w*h*3);
        auto byte=[](float x){
            if(x>.84f)x=.84f+.16f*(1-expf(-6.25f*(x-.84f)));
            return (uint8_t)(sat(x)*255+.5f);
        };
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;float a=sq((x+.5f)/w-.5f)+sq((y+.5f)/h-.5f);
            V c=img[i]*(1-vignette*a)+white*((rnd(i+frame*21445687u)+rnd(i+frame*14735u+99231u)-1)*grain);
            out[3*i]=byte(c.x);out[3*i+1]=byte(c.y);out[3*i+2]=byte(c.z);
        }
        if(fwrite(out.data(),1,out.size(),stdout)!=out.size())std::exit(2);
    }
};
