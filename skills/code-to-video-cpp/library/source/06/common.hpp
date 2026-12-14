#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <utility>
using namespace std;
using u32=uint32_t;
constexpr float pi=3.14159265358979f,tau=2*pi;
inline float sq(float x){return x*x;}
inline float cub(float x){return x*x*x;}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float lin(float a,float b,float x){return sat((x-a)/(b-a));}
inline float smooth(float s){return s*s*(3-2*s);}
inline float step(float a,float b,float x){return smooth(lin(a,b,x));}
inline float bell(float t){return expf(-t*t);}
inline float fract(float x){return x-floorf(x);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
struct V {
    float x,y,z;
    constexpr V(float x=0,float y=0,float z=0):x(x),y(y),z(z){}
    V operator-()const{return {-x,-y,-z};}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float b)const{return {x*b,y*b,z*b};}
    V operator/(float b)const{return *this*(1/b);}
    V& operator+=(V b){return *this=*this+b;}
    V& operator-=(V b){return *this=*this-b;}
    V& operator*=(float b){return *this=*this*b;}
};
inline V operator*(float b,V a){return a*b;}
inline V xyz(float a){return {a,a,a};}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float len2(V a){return dot(a,a);}
inline float len(V a){return sqrtf(len2(a));}
inline V unit(V a){return a/sqrtf(1.e-22f+dot(a,a));}
inline V vmin(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V vmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline float luma(V a){return dot(a,V(.22,.68,.1));}
inline void rotate(float& x,float& y,float a){float c=cosf(a),s=sinf(a),q=x*c-y*s;y=x*s+y*c;x=q;}
inline V rx(V v,float a){rotate(v.y,v.z,a);return v;}
inline V ry(V v,float a){rotate(v.z,v.x,a);return v;}
inline V rz(V v,float a){rotate(v.x,v.y,a);return v;}
inline u32 hash32(u32 h){h=(h^(h>>16))*0x7feb352du;h=(h^(h>>15))*0x846ca68bu;return h^(h>>16);}
inline float rand01(u32 h){return float(hash32(h)>>8)*5.960464477539063e-8f;}
struct Rand {
    u32 seed=13;
    float f(){return rand01(seed++);}
    float range(float a,float b){return mix(a,b,f());}
    V dir(){float a=f()*tau,b=f()*2-1,c=sqrtf(1-b*b);return {cosf(a)*c,b,sinf(a)*c};}
};
inline float n2(float x,float y){
    int i=floorf(x),j=floorf(y);float a=smooth(x-i),b=smooth(y-j);
    u32 k=u32(i)+u32(j)*7793u;
    return mix(mix(rand01(k),rand01(k+1),a),mix(rand01(k+7793),rand01(k+7794),a),b);
}
inline float n3(V p){
    int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);
    float a=smooth(p.x-i),b=smooth(p.y-j),c=smooth(p.z-k);
    u32 s=u32(i)+u32(j)*7793u+u32(k)*19383291u;
    auto plane=[&](u32 e){return mix(mix(rand01(e),rand01(e+1),a),mix(rand01(e+7793),rand01(e+7794),a),b);};
    return mix(plane(s),plane(s+19383291u),c);
}
inline float fBm(V p,int n=5){
    float w=.5f,s=0;
    for(int i=0;i<n;i++){s+=w*(n3(p)-.5f);p=V(p.z,p.x,p.y)*2.07f+V(13,5,8);w*=.52f;}
    return s;
}
inline float fBm(float x,float y,int n=5){
    float w=.5f,s=0;
    for(int i=0;i<n;i++){s+=w*(n2(x,y)-.5f);x=x*2.05f+9;y=y*2.03f-6;w*=.53f;}
    return s;
}
struct Camera {
    V eye,forward,right,up;
    float focal,cx,cy;
    Camera(int w,int h,V eye,V aim,float fovy,float roll=0):eye(eye),cx(w*.5f),cy(h*.5f){
        forward=unit(aim-eye);V a=unit(cross(V(0,1,0),forward)),b=cross(forward,a);
        right=a*cosf(roll)+b*sinf(roll);up=cross(forward,right);
        focal=cy/tanf(fovy*pi/360);
    }
    V ray(float x,float y)const{return unit(forward*focal+right*(x-cx)+up*(cy-y));}
    V project(V p)const{
        V a=p-eye;float z=dot(a,forward),s=focal/z;
        return {cx+dot(a,right)*s,cy-dot(a,up)*s,z};
    }
};
struct Image {
    int w,h;
    vector<V> c;
    vector<float> z;
    Image(int w,int h):w(w),h(h),c(w*h),z(w*h,1.e18f){}
    V& at(int x,int y){return c[y*w+x];}
    V sample(float x,float y)const{
        x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
        int i=int(x),j=int(y),k=j*w+i;
        return mix(mix(c[k],c[k+1],x-i),mix(c[k+w],c[k+w+1],x-i),y-j);
    }
    // Screen-space integral of a projected luminous particle. The origin is 3D.
    void flare(V p,float r,V col,float opacity=0,float sign=2.45f){
        if(p.z<=.01f)return;
        int x0=max(0,int(p.x-sign*r)),y0=max(0,int(p.y-sign*r));
        int x1=min(w-1,int(p.x+sign*r)),y1=min(h-1,int(p.y+sign*r));
        float s=1/(r*r);
        for(int y=y0;y<=y1;++y){
            float dy2=sq(y+.5f-p.y)*s;
            for(int x=x0;x<=x1;++x){
                int i=y*w+x;
                if(p.z>z[i])continue;
                float d=sq(x+.5f-p.x)*s+dy2;
                if(d>6)continue;
                float f=expf(-d);
                c[i]+=(col-c[i]*opacity)*f;
            }
        }
    }
    // Perspective-correct barycentrics and common depth for opaque geometry.
    template<class Shader> inline void tri(V a,V b,V d,Shader shader){
        if(min(a.z,min(b.z,d.z))<=.015f)return;
        int x0=max(0,int(min(a.x,min(b.x,d.x)))),x1=min(w-1,int(max(a.x,max(b.x,d.x))));
        int y0=max(0,int(min(a.y,min(b.y,d.y)))),y1=min(h-1,int(max(a.y,max(b.y,d.y))));
        if(x1<x0||y1<y0)return;
        float A=b.x-a.x,B=d.x-a.x,C=b.y-a.y,D=d.y-a.y,det=A*D-B*C;
        if(fabsf(det)<1.e-7f)return;
        float da=1/a.z,db=1/b.z,dd=1/d.z;A/=det;B/=det;C/=det;D/=det;
        for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
            float X=x+.5f-a.x,Y=y+.5f-a.y,v=D*X-B*Y,t=A*Y-C*X,u=1-v-t;
            if(min(u,min(v,t))<-.00001f)continue;
            float depth=1/(u*da+v*db+t*dd);int i=y*w+x;
            if(depth>z[i])continue;
            z[i]=depth;
            c[i]=shader(u*da*depth,v*db*depth,t*dd*depth);
        }
    }
    void flat(V a,V b,V d,V col){tri(a,b,d,[=](float,float,float){return col;});}
    void blur(int r){
        if(!r)return;
        auto temp=c;
        for(int y=0;y<h;y++){
            V s;
            for(int x=-r;x<=r;x++)s+=c[y*w+max(0,x)];
            for(int x=0;x<w;x++){
                temp[y*w+x]=s*(1.f/(2*r+1));
                s+=c[y*w+min(w-1,x+r+1)]-c[y*w+max(0,x-r)];
            }
        }
        for(int x=0;x<w;x++){
            V s;
            for(int y=-r;y<=r;y++)s+=temp[max(0,y)*w+x];
            for(int y=0;y<h;y++){
                c[y*w+x]=s*(1.f/(2*r+1));
                s+=temp[min(h-1,y+r+1)*w+x]-temp[max(0,y-r)*w+x];
            }
        }
    }
    void bloom(float cap,float gain,float radius,V tint=xyz(1)){
        Image q(max(4,w/4),max(4,h/4));
        for(int y=0;y<q.h;++y)for(int x=0;x<q.w;++x){
            V p;
            for(int j=0;j<4;j++)for(int i=0;i<4;i++){
                V v=c[min(h-1,4*y+j)*w+min(w-1,4*x+i)];
                p+=v*sat(1-cap/max(.0001f,luma(v)));
            }
            q.at(x,y)=p*gain*(1.f/16)*tint;
        }
        int r=clamp(int(.5f+radius*h/4),1,min(q.w,q.h)-1);q.blur(r);q.blur(r);q.blur(r);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)c[y*w+x]+=q.sample(.25f*x-.375f,.25f*y-.375f);
    }
};
inline float film(float a){a=max(0.f,a);return sqrtf(sat((a*(2.51f*a+.03f))/(a*(2.43f*a+.59f)+.14f)));}
inline V film(V c){return {film(c.x),film(c.y),film(c.z)};}
inline bool control=false;
template<class Shader> void print(Image& im,int w,int h,Shader shader){
    vector<unsigned char> out(w*h*3);
    int k=im.w/w;
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        V v;
        for(int a=0;a<k;++a)for(int b=0;b<k;++b)v+=im.at(x*k+a,y*k+b);
        V c=shader(v/(k*k),x,y);
        int i=(y*w+x)*3;
        out[i]=uint8_t(.5f+255*sat(c.x));out[i+1]=uint8_t(.5f+255*sat(c.y));out[i+2]=uint8_t(.5f+255*sat(c.z));
    }
    fwrite(out.data(),1,out.size(),stdout);
}
