#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <array>
#include <vector>
#include <algorithm>
#include <utility>
#include <cstring>
#include <cassert>
using namespace std;
constexpr float pi=3.14159265358979323846f,tau=pi*2;
float clampf(float x,float a=0,float b=1){return max(a,min(b,x));}
float sq(float x){return x*x;}
float ease(float a){a=clampf(a);return a*a*(3-2*a);}
float s(float a,float b,float x){return ease((x-a)/(b-a));}
float gauss(float x){return expf(-x*x);}
float pulse(float x,float m,float r){return gauss((x-m)/r);}
float fract(float x){return x-floorf(x);}
float fracdist(float x){return fabsf(fract(x+.5f)-.5f);}
float rad(float x){return x*(pi/180);}
struct V{
    float x,y,z;
    V()=default;
    constexpr V(float k):x(k),y(k),z(k){}
    constexpr V(float a,float b,float c):x(a),y(b),z(c){}
    V operator-()const{return {-x,-y,-z};}
    V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
    V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
    V operator*(V a)const{return{x*a.x,y*a.y,z*a.z};}
    V operator*(float a)const{return{x*a,y*a,z*a};}
    V operator/(float a)const{return *this*(1/a);}
    V operator/(V a)const{return {x/a.x,y/a.y,z/a.z};}
    V&operator+=(V a){return *this=*this+a;}
    V&operator-=(V a){return *this=*this-a;}
    V&operator*=(float a){return *this=*this*a;}
    float& operator[](int i){return (&x)[i];}
};
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),zero(0);
V operator*(float a,V b){return b*a;}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len2(V v){return dot(v,v);}
float len(V v){return sqrtf(len2(v));}
V unit(V v){return v*(1/sqrtf(len2(v)+1e-22f));}
V refl(V I,V N){return I-N*(dot(I,N)*2);}
V minv(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
V maxv(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
V absv(V a){return {fabsf(a.x),fabsf(a.y),fabsf(a.z)};}
V sat(V a){return minv(1,maxv(0,a));}
V sqrtv(V a){return {sqrtf(a.x),sqrtf(a.y),sqrtf(a.z)};}
float lum(V a){return dot(a,V(.255,.654,.091));}
template<class T> T mix(T a,T b,float t){return a+(b-a)*t;}
V perp(V n){return unit(cross(n,fabsf(n.y)>.85f?Z:Y));}
V rot(V a,V u,float t){return a*cosf(t)+cross(u,a)*sinf(t)+u*(dot(u,a)*(1-cosf(t)));}
unsigned hash32(unsigned a){a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;return a^(a>>16);}
float rn(unsigned a){return float(hash32(a)>>8)*(1.f/16777216.f);}
float rr(unsigned a){return rn(a)*2-1;}
struct Random {
    uint32_t k;
    float f(){return rn(k++);}
    float u(){return rr(k++);}
    float range(float a,float b){return a+(b-a)*f();}
    int side(){return f()<.5?-1:1;}
};
struct Noise{
    static constexpr int n=64;
    float m[n*n*n];
    Noise(){for(int i=0;i<n*n*n;i++)m[i]=rr(i+123781);}
    inline float operator()(V p)const{
        int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);
        float a=ease(p.x-x),b=ease(p.y-y),c=ease(p.z-z);
        int i=x&63,j=(x+1)&63;int y0=(y&63)<<6,y1=((y+1)&63)<<6,z0=(z&63)<<12,z1=((z+1)&63)<<12;
        auto row=[&](int q){return mix(m[q+i],m[q+j],a);};
        return mix(mix(row(y0+z0),row(y1+z0),b),mix(row(y0+z1),row(y1+z1),b),c);
    }
    float fb(V p)const{return (*this)(p)*.58f+(*this)(p*2.1f)*.27f+(*this)(p*4.78f)*.15f;}
} noise;
const bool control=getenv("STUDY_CONTROL")&&strcmp(getenv("STUDY_CONTROL"),"1")==0;
struct Camera{
    V eye,f,r,u;
    float cx,cy,lens;
    bool ortho;
    Camera()=default;
    Camera(int w,int h,V origin,V focus,float vfov,float roll=0,bool linear=false):eye(origin),cx(w*.5),cy(h*.5),ortho(linear){
        f=unit(focus-origin);r=rot(unit(cross(f,Y)),f,roll);u=cross(r,f);
        lens=linear?h/vfov:cy/tanf(rad(vfov)*.5);
    }
    V view(V p)const{auto d=p-eye;return {dot(d,r),dot(d,u),dot(d,f)};}
    V proj(V a)const{float iz=ortho?1:1.f/a.z;return {cx+a.x*iz*lens,cy-a.y*iz*lens,ortho?-a.z:iz};}
    V screen(V p)const{return proj(view(p));}
    V ray(float x,float y)const{return f+r*((x-cx)/lens)+u*((cy-y)/lens);}
    V pos(float x,float y,float z)const{return ortho?eye+(ray(x,y)-f)-f*z:eye+ray(x,y)/z;}
};
struct Point{V p,n;};
struct Tri{Point a,b,c;int m;};
struct Scene{
    vector<Tri> list;
    Scene(){list.reserve(60000);}
    void tri(Point a,Point b,Point c,int m){list.push_back({a,b,c,m});}
    void tri(V a,V b,V c,int m){V n=unit(cross(b-a,c-a));tri({a,n},{b,n},{c,n},m);}
    void quad(Point a,Point b,Point c,Point d,int m){tri(a,b,c,m);tri(a,c,d,m);}
    void quad(V a,V b,V c,V d,int m){tri(a,b,c,m);tri(c,d,a,m);}
    void block(V c,V x,V y,V z,int m){
        x*=.5;y*=.5;z*=.5;
        auto face=[&](V u,V v,V w){for(float i:{-1.f,1.f})quad(c+w*i-u-v,c+w*i+u-v,c+w*i+u+v,c+w*i-u+v,m);};
        face(x,y,z);face(y,z,x);face(z,x,y);
    }
    void box(V c,V d,int m){block(c,X*d.x,Y*d.y,Z*d.z,m);}
    void beam(V a,V b,float w,float d,int m,V ref=Z){
        auto n=unit(b-a),u=cross(n,ref);u=len2(u)<1e-5f?perp(n):unit(u);
        block((a+b)*.5,b-a,u*w,cross(n,u)*d,m);
    }
    void tube(V a,V b,float ra,float rb,int m,int k=16,bool flat=false,bool ends=true){
        auto n=unit(b-a),u=perp(n),v=cross(n,u);
        if(len2(n)<.9f)return;
        V lo=a+u*ra,hi=b+u*rb,slope=n*((ra-rb)/len(b-a)),normal=unit(u+slope);
        for(int i=1;i<=k;i++){
            float t=tau*i/k;
            V q=u*cosf(t)+v*sinf(t),w=unit(q+slope),lo1=a+q*ra,hi1=b+q*rb;
            if(flat) quad(lo,lo1,hi1,hi,m);
            else quad({lo,normal},{lo1,w},{hi1,w},{hi,normal},m);
            if(ends){tri(a,lo1,lo,m);tri(b,hi,hi1,m);}
            lo=lo1;hi=hi1;normal=w;
        }
    }
    void cyl(V a,V b,float r,int m,int k=16,bool flat=false,bool ends=true){tube(a,b,r,r,m,k,flat,ends);}
    void hoop(V c,V n,float R,float b,int m,int k=36,int l=8,float oval=1){
        n=unit(n);V u=perp(n),v=cross(n,u);
        auto pt=[&](int i,int j){
            float a=tau*i/k,t=tau*j/l;
            V d=u*cosf(a)+v*sinf(a)*oval;
            V outward=u*cosf(a)+v*(sinf(a)/oval);
            V nn=unit(outward)*cosf(t)+n*sinf(t);
            return Point{c+d*R+nn*b,nn};
        };
        for(int i=0;i<k;++i)for(int j=0;j<l;++j)quad(pt(i,j),pt(i+1,j),pt(i+1,j+1),pt(i,j+1),m);
    }
    void stone(V c,V d,float b,int m){
        // Octagonal sections with a mitred lip.
        float w=d.x*.5f,h=d.y*.5f,l=d.z*.5f;
        b=min(min(w,min(h,l))*.85f,b);
        auto ring=[&](int i,int j){
            float cut=(j==0||j==3)?b:0,ext=b+cut*.41f;
            V p(i==0||i==1||i==4||i==5?w-ext:w-cut,j==0||j==3?h:h-b,i==0||i==1||i==4||i==5?l-cut:l-ext);
            return c+p*V(i==0||i>4?-1:1,j<=1?-1:1,i<=2||i==7?-1:1);
        };
        for(int i=0;i<8;i++){
            for(int j=0;j<3;j++)quad(ring(i,j),ring((i+1)%8,j),ring((i+1)%8,j+1),ring(i,j+1),m);
            for(int j:{0,3})tri(c+Y*(j==0?-h:h),ring(i,j),ring((i+1)%8,j),m);
        }
    }
};
struct Pixel {float z;V n;int mat;};
struct Screen{
    int w,h;Camera cam;
    vector<Pixel> px;
    vector<V> col;
    vector<float> density;
    const Screen* stopping=nullptr;
    Screen(int W,int H,Camera c,bool depth=false):w(W),h(H),cam(c),px(W*H,Pixel{-1e10f,V(0),0}),col(depth?0:W*H){}
    V at(int x,int y)const{return cam.pos(x+.5f,y+.5f,px[y*w+x].z);}
    template<bool SHADOW,bool VOLUME> void draw(Point A,Point B,Point C,int m){
        V a=cam.proj(A.p), b=cam.proj(B.p), c=cam.proj(C.p);
        float l=min(a.x,min(b.x,c.x)),t=min(a.y,min(b.y,c.y)),r=max(a.x,max(b.x,c.x)),bt=max(a.y,max(b.y,c.y));
        int x0=max(0,int(ceilf(l-.5f))),y0=max(0,int(ceilf(t-.5f))),x1=min(w-1,int(floorf(r-.5f))),y1=min(h-1,int(floorf(bt-.5f)));
        if(x1<x0||y1<y0)return;
        V d=b-a,e=c-a;
        float det=d.x*e.y-e.x*d.y;if(fabsf(det)<1e-7f)return;
        float ux=e.y/det,uy=-e.x/det,vx=-d.y/det,vy=d.x/det;
        V an=A.n,bn=B.n,cn=C.n;
        if(!cam.ortho){an*=a.z;bn*=b.z;cn*=c.z;}
        bn-=an;cn-=an;
        for(int y=y0;y<=y1;y++){
            Pixel *p=&px[y*w];
            float u0=(y+.5f-a.y)*uy,v0=(y+.5f-a.y)*vy;
            for(int x=x0;x<=x1;x++){
                float u=u0+(x+.5f-a.x)*ux,v=v0+(x+.5f-a.x)*vx;
                if(u<-.000004f||v<-.000004f||u+v>1.000004f)continue;
                float z=a.z+d.z*u+e.z*v;
                if constexpr(VOLUME){
                    // The signed path to each oriented crossing telescopes
                    // to the amount of solid between eye and opaque stop.
                    int idx=y*w+x;
                    float limit=max(0.f,stopping->px[idx].z);
                    density[idx]+=(det<0?-1.f:1.f)/max(limit,z);
                }
                if(z<=p[x].z)continue;
                p[x].z=z;p[x].mat=m;
                if(!SHADOW)p[x].n=an+bn*u+cn*v;
            }
        }
    }
    template<bool SHADOW=false,bool VOLUME=false>void raster(const Scene& sc){
        if constexpr(VOLUME){assert(stopping&&stopping->w==w&&stopping->h==h);density.assign(w*h,0.f);}
        for(auto T:sc.list){
            Point A{cam.view(T.a.p),T.a.n},B{cam.view(T.b.p),T.b.n},C{cam.view(T.c.p),T.c.n};
            constexpr float near=.085f;
            if(A.p.z>near&&B.p.z>near&&C.p.z>near){draw<SHADOW,VOLUME>(A,B,C,T.m);continue;}
            if(max(A.p.z,max(B.p.z,C.p.z))<=near)continue;
            Point p[3]={A,B,C},q[5];int k=0;
            for(int i=0;i<3;i++){
                auto a=p[i],b=p[(i+1)%3];
                if(a.p.z>near)q[k++]=a;
                if((a.p.z>near)!=(b.p.z>near)){
                    float t=(near-a.p.z)/(b.p.z-a.p.z);
                    q[k++]={mix(a.p,b.p,t),mix(a.n,b.n,t)};
                }
            }
            for(int i=2;i<k;i++)draw<SHADOW,VOLUME>(q[0],q[i-1],q[i],T.m);
        }
    }
    float occ(int x,int y,float range,float z)const{
        float wScale=range*cam.lens*z;
        float score=0;
        constexpr int dx[]={-4,4,-2,2,1,-1,-3,3},dy[]={-1,1,4,-4,3,-3,2,-2};
        for(int i=0;i<8;i++){
            int X=x+int(dx[i]*wScale*.13f),Y=y+int(dy[i]*wScale*.13f);
            if(X<0||Y<0||X>=w||Y>=h)continue;
            float delta=(px[Y*w+X].z-z)/(range*z*z);
            score+=s(.04f,.42f,delta)*s(2.4,.5,delta);
        }
        return score*.125f;
    }
    float shade(V p,float bias=.01f)const{
        V a=cam.screen(p);int x=int(a.x),y=int(a.y);if(x<1||x>=w-1||y<1||y>=h-1)return 1;
        float q=0;
        for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)q+=(px[(y+j)*w+x+i].z<=a.z+bias);
        return q/9;
    }
};
struct Image{
    int w,h;vector<V> c;
    Image(int W,int H):w(W),h(H),c(w*h){}
    V&operator()(int x,int y){return c[y*w+x];}
    V get(float x,float y)const{
        x=clampf(x,0,w-1.001f);y=clampf(y,0,h-1.001f);
        int i=int(x),j=int(y);float a=x-i,b=y-j;
        auto p=&c[j*w+i];
        return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);
    }
    void down(const vector<V>& big,int k){
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V a(0);
            for(int j=0;j<k;j++)for(int i=0;i<k;i++)a+=big[(y*k+j)*w*k+x*k+i];
            (*this)(x,y)=a/(k*k);
        }
    }
    void blur(int r,int steps=1){
        vector<V> spare(w*h);
        for(int k=0;k<steps;k++){
            for(int f=0;f<2;f++){
                int n=f?h:w,m=f?w:h,u=f?w:1,v=f?1:w;
                for(int j=0;j<m;j++){
                    auto q=&c[j*v],p=&spare[j*v];
                    V sum=q[0]*(r+1);
                    for(int i=1;i<=r;i++)sum+=q[min(n-1,i)*u];
                    for(int i=0;i<n;i++){
                        p[i*u]=sum*(1.f/(r*2+1));
                        sum+=q[min(n-1,i+r+1)*u]-q[max(0,i-r)*u];
                    }
                }c.swap(spare);
            }
        }
    }
    void print(){
        vector<uint8_t> rgb(w*h*3);
        for(int i=0;i<w*h;i++){
            V v=sat(c[i])*255.f+.5f;
            rgb[3*i]=v.x;rgb[3*i+1]=v.y;rgb[3*i+2]=v.z;
        }
        fwrite(rgb.data(),1,rgb.size(),stdout);
    }
};
