#pragma once
#include "stage.hpp"
#include <string>
using std::array;
constexpr V black={0,0,0};
float grain(float x,float y,int z=0) {
    int i=floorf(x),j=floorf(y);
    float u=smooth(x-i),v=smooth(y-j);
    return mix(mix(randpm(i,j,z),randpm(i+1,j,z),u),mix(randpm(i,j+1,z),randpm(i+1,j+1,z),u),v);
}
float tor(float a){return abs(frac(a+.5f)-.5f);}
float sp(float a,float p){return copysignf(powf(abs(a),p),a);}
V shrunk(V p,float r){return p*min(1.f,r/max(.000001f,len(p)));}
float satdot(V a,V b){return pos(dot(a,b));}
float pow2(float x){return x*x;}
float pow4(float x){return sq(sq(x));}
float pow8(float x){return sq(pow4(x));}
float pow16(float x){return sq(pow8(x));}
V normal(V a){return unit(cross(a,abs(a.y)<.94f?Y:Z));}
V grey(float t){return white*t;}
V rotate(V v,V axis,float a){float s=sn(a),c=cs(a);return v*c+cross(axis,v)*s+axis*(dot(axis,v)*(1-c));}
Frame alignY(V p,V axis,V front=Z){
    V y=unit(axis);if(abs(dot(y,front))>.999f)front=X;V x=unit(cross(y,front));return {p,x,y,cross(x,y)};
}
Frame scale(Frame t,float x,float y,float z){return {t.p,t.x*x,t.y*y,t.z*z};}
Frame scale(Frame t,float x){return scale(t,x,x,x);}
V sample(const vector<V>& a,int w,int h,float x,float y){
    x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
    int i=int(y)*w+int(x);x=frac(x);y=frac(y);
    return mix(mix(a[i],a[i+1],x),mix(a[i+w],a[i+w+1],x),y);
}
V sample(const Stage& s,const vector<V>& a,float x,float y){return sample(a,s.w,s.h,x,y);}
V sample(const Stage& s,float x,float y){return sample(s,s.color,x,y);}
template<class T> T knots(float h,std::initializer_list<T> p){
    if(p.size()==1)return *p.begin();
    float f=clamp(h,0.f,1.f)*(p.size()-1);int i=min(int(f),int(p.size())-2);
    auto k=[&](int j){return p.begin()[clamp(j,0,int(p.size()-1))];};
    return spline(k(i-1),k(i),k(i+1),k(i+2),f-i);
}
V hinge(V a,V b,V outward,float r,float l){
    float d=max(.00001f,len(b-a)),t=(d*d+r*r-l*l)/(2*d);V v=(b-a)/d;
    return a+v*t+unit(outward-v*dot(v,outward))*sqrt(pos(r*r-t*t));
}
void quad(Stage&s,V o,V a,V b,V c,Material m=MATTE,int n=1,int k=1){
    s.grid(n,k,m,c,2*len(a),2*len(b),[&](float u,float v){return o+a*(2*u-1)+b*(2*v-1);});
}
void block(Stage&s,V p,V a,V b,V d,V c,Material m=MATTE){
    for(float q:{-1.f,1.f}){quad(s,p+q*a,b,d,c,m);quad(s,p+q*b,a,d,c,m);quad(s,p+q*d,b,a,c,m);}
}
void box(Stage&s,V p,V r,V c,Material m=MATTE){block(s,p,X*r.x,Y*r.y,Z*r.z,c,m);}
void rounded(Stage&s,V p,V r,V c,Material m=MATTE,float e=.35f,int n=28,int k=16){
    s.grid(n,k,m,c,pi*(r.x+r.z),pi*r.y,[&](float u,float v){
        float a=u*tau,b=(v-.5f)*3.1415925f;
        return p+r*V(sp(sn(a)*cs(b),e),sp(sn(b),e),sp(cs(a)*cs(b),e));
    },true);
}
template<class R>void wire(Stage&s,V a,V b,V c,V d,R r,V col,Material m=MATTE,int n=14,int k=6){
    s.tube(n,k,m,col,[&](float u){return cubic(a,b,c,d,u);},r);
}
void hoop(Stage&s,V o,V a,V b,float r,V c,Material m=MATTE,int n=32,int k=6,float start=0,float end=tau){
    s.tube(n,k,m,c,[&](float u){float t=mix(start,end,u);return o+a*sn(t)+b*cs(t);},r,unit(cross(a,b)));
}
template<class Profile>void lathe(Stage&s,V origin,V axis,V across,V front,Profile fn,V c,Material m,int n=36,int k=20){
    float circ=pi*(len(across)+len(front)),h=len(axis);
    s.grid(n,k,m,c,circ,h,[&](float u,float v){
        float a=tau*u+pi;V p=fn(v);
        return origin+axis*v+across*(sn(a)*p.x)+front*(cs(a)*p.y+p.z);
    },true);
}
void spool(Stage&s,V a,V b,float ra,float rb,V c,Material m=MATTE,int n=24){
    V x=normal(b-a),y=unit(cross(b-a,x));float r=max(ra,rb);
    lathe(s,a,b-a,x*r,y*r,[&](float v){float t=mix(ra,rb,v)/r;return V(t,t);},c,m,n,1);
    for(int j:{0,1})s.grid(n,1,m,c,tau*r,r,[&](float u,float v){return (j?b:a)+(x*sn(u*tau)+y*cs(u*tau))*(v*(j?rb:ra));},true);
}
void limb(Stage&s,V a,V b,float r,V c,Material m,std::initializer_list<V> section,V front=Z){
    Frame axis=alignY(a,b-a,front);
    lathe(s,a,b-a,axis.x*r,axis.z*r,[&](float v){return knots(v,section);},c,m,24,17);
}
float contact(const Stage&s,int x,int y,int r=3) {
    if(x<r||x>=s.W-r||y<r||y>=s.H-r)return 0;
    int i=y*s.W+x;float z=s.hits[i].depth;
    auto gap=[&](int d){
        float j=s.hits[i+d].depth;
        float a=(j-z)*(s.cam.lens/r)/max(.0000001f,j);
        return S(.6f,2.1f,a)*S(13,2,a);
    };
    return .25f*(gap(-r)+gap(r)+gap(s.W*r)+gap(-s.W*r));
}
