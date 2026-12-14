#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
#include <utility>
using namespace std;
constexpr float pi=3.14159265359f, turn=2*pi;
inline float sq(float x){return x*x;}
inline float clamp1(float x){return std::max(0.f,std::min(x,1.f));}
inline float smooth(float x){x=clamp1(x);return x*x*(3-2*x);}
inline float ramp(float a,float b,float x){return smooth((x-a)/(b-a));}
inline float gauss(float x){return expf(-x*x);}
inline float fres(float x){float q=1-x;return q*q*q*q*q;}
struct V {
    float x=0,y=0,z=0;
    V()=default;
    V(float x,float y,float z=0):x(x),y(y),z(z){}
    V(float s):x(s),y(s),z(s){}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float s)const{return {x*s,y*s,z*s};}
    V operator/(float s)const{return *this*(1/s);}
    V& operator+=(V b){return *this=*this+b;}
};
inline V operator*(float s,V a){return a*s;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a/std::max(len(a),1e-16f);}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline V rx(V a,float r){float c=cosf(r),s=sinf(r);return {a.x,a.y*c-a.z*s,a.y*s+a.z*c};}
inline V ry(V a,float r){float c=cosf(r),s=sinf(r);return {a.x*c+a.z*s,a.y,a.z*c-a.x*s};}
inline V rz(V a,float r){float c=cosf(r),s=sinf(r);return {a.x*c-a.y*s,a.y*c+a.x*s,a.z};}
inline V ring(float phi){return {cosf(phi),0,sinf(phi)};}
inline V bez(V p,V q,V r,V s,float t){
    float a=1-t;return p*(a*a*a)+q*(3*a*a*t)+r*(3*a*t*t)+s*(t*t*t);
}
// Chord-length Hermite interpolation. Keep small edge rounds next to long flanks.
struct Profile {
    vector<V> x;
    Profile(initializer_list<V> list):x(list){}
    V operator()(float v)const{
        int n=x.size()-1;
        float t=clamp1(v)*n;
        int i=min(int(t),n-1); t-=i;
        V a=x[max(0,i-1)], b=x[i], c=x[i+1], d=x[min(n,i+2)];
        float l=len(c-b);
        V m=(c-a)*(l/max(1.e-8f,l+len(b-a)));
        V f=(d-b)*(l/max(1.e-8f,l+len(c-d)));
        return mix(b,c,smooth(t))+m*(t*sq(1-t))-f*(t*t*(1-t));
    }
};
struct Camera {
    V eye,forward,right,up;
    float focal;
    Camera(V eye,V look,float frameWidth):eye(eye){
        forward=unit(look-eye);
        right=unit(cross(forward,{0,1,0}));
        up=cross(right,forward);focal=len(look-eye)/frameWidth;
    }
};
struct Vertex {float x,y,inv;V N;float u=0,v=0;};
struct Sample {float inv=0; int mat=0; V N;float u=0,v=0;};
struct Stage {
    Camera cam; int w,h;
    vector<Sample> buf;
    V span=V(1),origin;
    Stage(int w,int h,Camera cam):cam(cam),w(w),h(h),buf(size_t(w)*h){}
    Vertex project(V p,V n) const {
        V d=p-cam.eye; float inv=1.f/dot(cam.forward,d);
        return {(.5f+cam.focal*inv*dot(cam.right,d))*w-.5f,h*.5f-w*cam.focal*inv*dot(cam.up,d)-.5f,inv,n*inv};
    }
    void tri(Vertex a,Vertex b,Vertex c,int mat){
        int lo=max(0,int(ceilf(min({a.x,b.x,c.x})))),hi=min(w-1,int(floorf(max({a.x,b.x,c.x}))));
        int top=max(0,int(ceilf(min({a.y,b.y,c.y})))),bot=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
        if(lo>hi||top>bot)return;
        float x1=b.x-a.x,y1=b.y-a.y,x2=c.x-a.x,y2=c.y-a.y,D=x1*y2-x2*y1;
        if(fabsf(D)<1e-10f)return;
        x1/=D;x2/=D;y1/=D;y2/=D;
        for(int y=top;y<=bot;y++){
            for(int x=lo;x<=hi;x++){
                float f=(x-a.x)*y2-(y-a.y)*x2;
                float g=(y-a.y)*x1-(x-a.x)*y1;
                float e=1-f-g;
                if(e<-.00005f||f<-.00005f||g<-.00005f)continue;
                Sample& z=buf[y*w+x];
                float iw=a.inv*e+b.inv*f+c.inv*g;
                if(iw>z.inv)z={iw,mat,a.N*e+b.N*f+c.N*g,a.u*e+b.u*f+c.u*g,a.v*e+b.v*f+c.v*g};
            }
        }
    }
    template<class Func>void patch(int m,int n,int mat,Func f,bool loop=true){
        vector<V> p(size_t(m+1)*(n+1));
        vector<Vertex> q(p.size());
        int l=m+1;
        for(int j=0;j<=n;j++)for(int i=0;i<=m;i++)
            p[j*l+i]=origin+span*f(i==m&&loop?0.f:float(i)/m,float(j)/n);
        for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){
            int idx=j*l+i;
            int i0=i==0?(loop?m-1:0):i-1,i1=i==m?(loop?1:m):i+1;
            V u=p[j*l+i1]-p[j*l+i0],v=p[min(n,j+1)*l+i]-p[max(0,j-1)*l+i];
            V norm=unit(cross(u,v));
            q[idx]=project(p[idx],norm);q[idx].u=q[idx].inv*i/m;q[idx].v=q[idx].inv*j/n;
        }
        for(int j=0;j<n;j++)for(int i=0;i<m;i++){
            int k=j*l+i;
            tri(q[k],q[k+1],q[k+l],mat);
            tri(q[k+l],q[k+1],q[k+l+1],mat);
        }
    }
    void ball(V c,V size,int mat,int m=56,int n=32){
        patch(m,n,mat,[&](float u,float v){float a=(v-.5f)*(pi-.00002f);return c+size*(ring(turn*u)*cosf(a)+V(0,sinf(a),0));});
    }
    V ray(int x,int y) const {
        return cam.forward+(cam.right*((x+.5f)-.5f*w)+cam.up*(.5f*h-(y+.5f)))/(w*cam.focal);
    }
    template<class Light,class Back> V sample(int x,int y,Light& shade,Back& bg)const{
        V r=ray(x,y);
        const Sample& z=buf[y*w+x];
        if(z.mat==0)return bg(cam.eye,r);
        V p=cam.eye+r/z.inv,view=-unit(r),N=unit(z.N);
        if(dot(N,view)<0)N=-N;
        return shade(z.mat,p,N,view,V(z.u,z.v)/z.inv);
    }
    template<class Light,class Back> void develop(int ss,Light shade,Back bg){
        int W=w/ss,H=h/ss;
        vector<unsigned char> rgb(size_t(W)*H*3);
        auto code=[](float x){return (unsigned char)(.5f+255.f*clamp1(x));};
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            V c;
            if(buf[(j*ss)*w+i*ss].mat==0&&buf[(j*ss)*w+i*ss+ss-1].mat==0&&
               buf[(j*ss+ss-1)*w+i*ss].mat==0&&buf[(j*ss+ss-1)*w+i*ss+ss-1].mat==0&&ss<=2)
                c=bg(cam.eye,ray(i*ss,j*ss)+(cam.right-cam.up)*(.5f*(ss-1)/(w*cam.focal)));
            else {
                for(int a=0;a<ss;a++)for(int b=0;b<ss;b++)c+=sample(i*ss+a,j*ss+b,shade,bg);
                c=c/float(ss*ss);
            }
            auto p=rgb.data()+(j*W+i)*3;p[0]=code(c.x);p[1]=code(c.y);p[2]=code(c.z);
        }
        fwrite(rgb.data(),1,rgb.size(),stdout);
    }
};
