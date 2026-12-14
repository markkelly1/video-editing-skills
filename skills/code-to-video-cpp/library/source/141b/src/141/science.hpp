// Orthographic imaging bench. Model and plate coordinates are in millimetres.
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
struct Lens {
 V center,dir,right,down;
 int w,h;
 float scale;
 Lens(V c,V d,int W,int H,float span):center(c),dir(unit(d)),w(W),h(H),scale(W/span){right=unit(cross(Y,dir));down=cross(right,dir);}
 V project(V p)const{V q=p-center;return {w*.5f+dot(q,right)*scale,h*.5f+dot(q,down)*scale,dot(q,dir)};}
 V at(float x,float y,float z)const{return center+right*((x-w*.5f)/scale)+down*((y-h*.5f)/scale)+dir*z;}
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

inline unsigned hash(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline float random01(unsigned i){return (hash(i)&0xffffff)*(1.f/16777216.f);}
inline float frac(float x){return x-floorf(x);}
inline float lerp1(float a,float b,float x){return a+x*(b-a);}
struct Film {
    int w,h,s;
    vector<V> p;
    Film(int W,int H,int aa):w(W*aa),h(H*aa),s(aa),p(size_t(w)*h){}
    V& at(int x,int y){return p[y*w+x];}
    // Radiant light spread at three physical scales. Symmetric recursive
    // diffusion on a small irradiance map avoids large moving blur kernels.
    void diffuse(float strength,V threshold,float span=1){
        int step=4*s,nw=(w+step-1)/step,nh=(h+step-1)/step;
        vector<V> a(nw*nh),b(nw*nh);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V v=at(x,y)-threshold;
            V &t=a[(y/step)*nw+x/step];t=t+V{max(0.f,v.x),max(0.f,v.y),max(0.f,v.z)}/float(step*step);
        }
        for(float r:{.34f,.627f,.807f}){
            float q=powf(r,1024.f*s/(w*span));
            auto sweep=[&](int i,int j,int d){
                V avg=a[i];
                for(int k=i;k!=j;k+=d){avg=mix(a[k],avg,q);a[k]=avg;}
            };
            for(int y=0;y<nh;y++){sweep(y*nw,y*nw+nw,1);sweep(y*nw+nw-1,y*nw-1,-1);}
            for(int x=0;x<nw;x++){sweep(x,x+nw*nh,nw);sweep(x+nw*(nh-1),x-nw,-nw);}
            for(int i=0;i<nw*nh;i++)b[i]=b[i]+a[i]*(strength/3.f);
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float u=clamp((x+.5f)/step-.5f,0.f,nw-1.001f),v=clamp((y+.5f)/step-.5f,0.f,nh-1.001f);
            int i=int(v)*nw+int(u);
            at(x,y)=at(x,y)+mix(mix(b[i],b[i+1],frac(u)),mix(b[i+nw],b[i+nw+1],frac(u)),frac(v));
        }
    }
    void finish(unsigned char* dst){
        for(int y=0;y<h;y+=s)for(int x=0;x<w;x+=s){
            V value={};
            for(int j=0;j<s;j++)for(int i=0;i<s;i++)value=value+at(x+i,y+j);
            writePixel(dst+3*((y/s)*(w/s)+x/s),value/float(s*s));
        }
    }
};
