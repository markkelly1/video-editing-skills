#pragma once
#include "stage.hpp"
using std::array;
inline V gray(float k){return white*k;}
inline float spow(float a,float b){return copysignf(powf(abs(a),b),a);}
inline float rad(float x,float y){return sqrt(x*x+y*y);}
inline float ns(float x,float y,int seed=0){
    int i=floorf(x),j=floorf(y);float u=smooth(frac(x)),v=smooth(frac(y));
    return mix(mix(randpm(i,j,seed),randpm(i+1,j,seed),u),mix(randpm(i,j+1,seed),randpm(i+1,j+1,seed),u),v);
}
inline V reflect(V I,V N){return I-N*(2*dot(I,N));}
inline V clampc(V c){return {clamp(c.x,0.f,255.f),clamp(c.y,0.f,255.f),clamp(c.z,0.f,255.f)};}
inline Frame scaled(Frame f,float k){return {f.p,f.x*k,f.y*k,f.z*k};}
inline Frame along(V d,V facing=Z){
    d=unit(d);if(abs(dot(d,facing))>.994f)facing=X;
    V x=unit(cross(d,facing));return {{},x,d,cross(x,d)};
}
inline V hinge(V a,V b,V out,float L,float R){
    V n=unit(b-a),v=unit(out-n*dot(n,out));float d=max(.001f,len(a-b));
    float e=clamp((sq(L)-sq(R)+sq(d))/(2*d),0.f,d);
    return a+n*e+v*sqrt(pos(sq(L)-sq(e)));
}
template<class Fun>inline V deriv(Fun fn,float t){return unit(fn(min(1.f,t+.001f))-fn(max(0.f,t-.001f)));}
template<class T>inline T cat(const vector<T>& pts,float t){
    float f=sat(t)*(pts.size()-1);int n=pts.size()-1,i=min(n-1,int(f));
    return spline(pts[max(0,i-1)],pts[i],pts[i+1],pts[min(i+2,n)],f-i);
}
inline void band(Stage&s,V p,V x,V z,float r,V c,Material m=MATTE,int n=40,int sides=8){
    s.tube(n,sides,m,c,[&](float u){return p+x*sn(tau*u)+z*cs(tau*u);},r,unit(cross(x,z)));
}
inline void disk(Stage&s,V p,V x,V z,V c,Material m=MATTE,int n=40){
    s.grid(n,1,m,c,1,1,[&](float u,float v){return p+(x*sn(tau*u)+z*cs(tau*u))*v;},true);
}
inline void rod(Stage&s,V a,V b,float r,V c,Material m=MATTE,int n=16,float top=-1){
    if(top<0)top=r;
    Frame f=along(b-a);s.grid(n,1,m,c,tau*r,len(b-a),[&](float u,float v){return mix(a,b,v)+(f.x*sn(tau*u)+f.z*cs(tau*u))*mix(r,top,v);},true);
    for(int j=0;j<2;j++){float d=j?top:r;disk(s,j?b:a,f.x*d,f.z*d,c,m,n);}
}
inline void plane(Stage&s,V p,V dx,V dy,V c,Material m=MATTE,int nx=1,int ny=1){
    s.grid(nx,ny,m,c,2*len(dx),2*len(dy),[&](float u,float v){return p+dx*(2*u-1)+dy*(2*v-1);});
}
inline void box(Stage&s,V p,V r,V c,Material m=MATTE){
    for(float d:{-1.f,1.f}){
        plane(s,p+X*(d*r.x),Y*r.y,Z*r.z,c,m);
        plane(s,p+Y*(d*r.y),X*r.x,Z*r.z,c,m);
        plane(s,p+Z*(d*r.z),X*r.x,Y*r.y,c,m);
    }
}
inline void rounded(Stage&s,V p,V r,float e,V c,Material m=MATTE,int n=32,int b=18){
    s.grid(n,b,m,c,tau*max(r.x,r.z),pi*r.y,[&](float u,float v){
        float l=(v-.5f)*3.14145f,q=spow(cs(l),e);
        return p+r*V(spow(sn(tau*u),e)*q,spow(sn(l),e),spow(cs(tau*u),e)*q);
    },true);
}
// A sealed swept section with tapered elliptical ends, parallel-transport tangent frame.
template<class Path,class Radii>inline void sweep(Stage&s,int steps,int sides,Material m,V c,Path path,Radii radii,V face=Z){
    vector<V> centres,rx,rz;float length=0;
    for(int i=0;i<=steps;i++){
        float u=float(i)/steps;V p=path(u),r=radii(u);
        Frame basis=along(deriv(path,u),face);face=basis.z;
        if(i)length+=len(p-centres.back());
        centres.push_back(p);rx.push_back(basis.x*r.x);rz.push_back(basis.z*r.y);
    }
    s.grid(sides,steps,m,c,1,length,[&](float v,float u){
        int i=int(u*steps+.5f);return centres[i]+rx[i]*sn(tau*v)+rz[i]*cs(tau*v);
    },true);
}
inline void stroke(Stage&s,vector<V> p,float r,V c,Material m=MATTE,int sides=8){
    s.tube(5*p.size(),sides,m,c,[&](float u){return cat(p,u);},[&](float u){return r*sqrt(sat(min(u,1-u)*14));});
}
inline void grain(Stage&s,float amount,float vig=0,int seed=0){
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        float d=sq(2.f*x/s.w-1)+sq(2.f*y/s.h-1);
        s.color[x+y*s.w]=s.color[x+y*s.w]*(1-vig*d)+gray(amount*(randpm(x,y,seed)+.45f*randpm(x/2,y,seed)));
    }
}
inline void resetGeometry(Stage&s){s.tri.clear();s.verts.clear();s.F={};s.LS=0;}
inline float crease(const Stage&s,int x,int y,float threshold,int step=2){
    int i=x+y*s.W;
    if(x<step||y<step||x>=s.W-step||y>=s.H-step)return 0;
    float near=max({s.hits[i+step].depth,s.hits[i-step].depth,s.hits[i+step*s.W].depth,s.hits[i-step*s.W].depth});
    return S(1.f+threshold,1.f+threshold*2,near/max(1.e-8f,s.hits[i].depth));
}
inline float dots(float u,float v,float tone,float softness){
    // Positive and reverse dots meet in a diamond cell at midtone.
    float a=abs(frac(u)-.5f),b=abs(frac(v)-.5f),r=rad(a,b),q=rad(.5f-a,.5f-b);
    float darkness=sat(tone),low=min(darkness,1-darkness),radius=sqrt(low/pi);
    float d=darkness<.5f?r:q;
    d=mix(d,(darkness<.5f?a+b:1-a-b)*.79788456f,S(.25f,.5f,low));
    float k=S(radius+softness,radius-softness,d);
    k*=S(0.f,softness*softness*3.f,low);
    return mix(darkness<.5f?k:1.f-k,darkness,S(.24f,.56f,softness));
}
