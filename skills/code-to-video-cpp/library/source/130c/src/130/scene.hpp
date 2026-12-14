// Vector, noise and frame utilities from Night Shift, Style Auditions unit 12.
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>
using std::min;
using std::max;
using std::abs;
using std::vector;
using std::sqrt;
using std::sin;
using std::cos;
constexpr float PI=3.141592653589793f, TAU=2*PI;
const bool control = std::getenv("STUDY_CONTROL") != nullptr;
inline float sq(float v) {return v*v;}
inline float cube(float v) {return v*v*v;}
inline float clip(float a,float lo=0,float hi=1) {return max(lo,min(a,hi));}
inline float sat(float a) {return clip(a);}
inline float soft(float t) { t=sat(t);return t*t*(3-2*t); }
inline float ss(float a,float b,float t) {return soft((t-a)/(b-a));}
inline float frac(float x) {return x-floorf(x);}
inline float gauss(float x) {return expf(-x*x);}
inline float smoother(float a,float b,float radius) {return max(a,b)+.25f*sq(max(0.f,radius-abs(a-b)))/radius;}
struct V {
    float x=0,y=0,z=0;
    constexpr V()=default;
    constexpr V(float f):x(f),y(f),z(f){}
    constexpr V(float a,float b,float c):x(a),y(b),z(c){}
    V operator+(V b)const{return V(x+b.x,y+b.y,z+b.z);}
    V operator-(V b)const{return V(x-b.x,y-b.y,z-b.z);}
    V operator-()const{return V(-x,-y,-z);}
    V operator*(float b)const{return V(x*b,y*b,z*b);}
    V operator*(V b)const{return V(x*b.x,y*b.y,z*b.z);}
    V operator/(float b)const{return *this*(1/b);}
    V operator/(V b)const{return V(x/b.x,y/b.y,z/b.z);}
    void operator+=(V b){*this=*this+b;}
    void operator-=(V b){*this=*this-b;}
    void operator*=(float b){*this=*this*b;}
    void operator*=(V b){*this=*this*b;}
};
inline float dot(V a,V b) {return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b) {return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float norm2(V a){return dot(a,a);}
inline float length(V a){return sqrt(norm2(a));}
inline V unit(V a){return a*(1.f/sqrt(max(1e-20f,norm2(a))));}
inline V operator*(float a,V b){return b*a;}
inline float lum(V a){return .24f*a.x+.66f*a.y+.10f*a.z;}
inline V vmax(V a,V b){return V(max(a.x,b.x),max(a.y,b.y),max(a.z,b.z));}
inline V vmin(V a,V b){return V(min(a.x,b.x),min(a.y,b.y),min(a.z,b.z));}
inline V root(V a){return V(sqrt(a.x),sqrt(a.y),sqrt(a.z));}
inline V swizzle(V a){return V(a.y,a.z,a.x);}
inline V vecexp(V a){return V(expf(a.x),expf(a.y),expf(a.z));}
template<typename T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline unsigned hash32(unsigned x) {
    x ^= x>>16; x *= 0x7feb352d; x ^= x>>15; x*=0x846ca68b; x^=x>>16;return x;
}
inline float randf(unsigned x){return float(hash32(x)>>8)*(1.f/16777216.f);}
struct RNG{
    uint32_t state;
    float r(){state+=0x9e3779b9; return randf(state);}
    float s(){return 2*r()-1;}
    float span(float a,float b){return mix(a,b,r());}
    V v(){return V(s(),s(),s());}
};
static float nt[512*512];
inline void initNoise(){for(int i=0;i<512*512;++i)nt[i]=2*randf(i+1918)-1;}
inline float ni(int ix,int iy){return nt[(ix&511)+(iy&511)*512];}
inline float noise(float x,float y){
    int ix=floorf(x),iy=floorf(y); x-=ix;y-=iy;
    x=x*x*(3.f-2.f*x); y=y*y*(3.f-2.f*y);
    return mix(mix(ni(ix,iy),ni(ix+1,iy),x),mix(ni(ix,iy+1),ni(ix+1,iy+1),x),y);
}
inline float noise3(float x,float y,float z){
    int iz=floorf(z);
    z-=iz;
    return mix(noise(x+iz*31,y+iz*23),noise(x+iz*31+31,y+iz*23+23),z*z*(3-2*z));
}
inline float noise3(V p){return noise3(p.x,p.y,p.z);}
inline float fbm(float x,float y,int octaves=5,float decay=.51f){
    float s=0,w=1;
    for(int i=0;i<octaves;++i){
        s+=w*noise(x,y);
        float u=x*1.62f-y*1.23f+15.24f;
        y=x*1.23f+y*1.62f+2.95f;x=u;w*=decay;
    }
    return s;
}
inline float fbm3(V p,int octaves=4,float decay=.51f){
    float s=0,w=1;
    for(int i=0;i<octaves;++i){
        s+=w*noise3(p);
        p=swizzle(p)*2.078f+V(22.58f,12.03f,6.58f);w*=decay;
    }
    return s;
}
inline V rgb(unsigned c){return V((c>>16)&255,(c>>8)&255,c&255)/255.f;}
struct Frame {
    int w,h;
    vector<V> px;
    Frame():w(0),h(0){}
    Frame(int w_, int h_,V base=0):w(w_),h(h_),px(w*h,base){}
    V& operator()(int x,int y){return px[x+y*w];}
    V at(int x,int y) const{return px[max(0,min(w-1,x))+w*max(0,min(h-1,y))];}
    V sample(float x,float y) const{
        x=clip(x,0,w-1.001f); y=clip(y,0,h-1.001f);
        int ix=x,iy=y;const V* p=&px[ix+iy*w];
        return mix(mix(p[0],p[1],x-ix),mix(p[w],p[w+1],x-ix),y-iy);
    }
    Frame half() const{
        Frame r(w/2,h/2);
        for(int y=0;y<r.h;++y)for(int x=0;x<r.w;++x){
            auto p=&px[2*x+2*y*w];r(x,y)=(p[0]+p[1]+p[w]+p[w+1])*.25f;
        }return r;
    }
    void blur(int radius, int repeats=1){
        Frame t(w,h);
        for(int k=0;k<repeats;++k){
            float gain=1.f/(radius*2+1);
            for(int y=0;y<h;++y){
                V s=0;
                for(int x=-radius;x<=radius;++x)s+=at(x,y);
                for(int x=0;x<w;++x){t(x,y)=s*gain;s+=at(x+radius+1,y)-at(x-radius,y);}
            }
            for(int x=0;x<w;++x){
                V s=0;
                for(int y=-radius;y<=radius;++y)s+=t.at(x,y);
                for(int y=0;y<h;++y){(*this)(x,y)=s*gain;s+=t.at(x,y+radius+1)-t.at(x,y-radius);}
            }
        }
    }
    void write(float dither=.0039f,int seed=0)const{
        vector<unsigned char> out(w*h*3);
        for(int i=0;i<w*h;++i){
            V c=px[i]+V((randf(unsigned(i)+unsigned(seed)*19432811u)-.5f)*dither+.5f/255);
            out[i*3]=sat(c.x)*255;out[i*3+1]=sat(c.y)*255;out[i*3+2]=sat(c.z)*255;
        }
        if(fwrite(out.data(),1,out.size(),stdout)!=out.size())std::exit(2);
    }
};
struct Study {
    int W,H;
    Study(int w,int h):W(w),H(h){}
    virtual ~Study()=default;
    virtual void draw(int i)=0;
};
