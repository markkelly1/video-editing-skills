#pragma once
#include "studio.hpp"
// Local joinery basis. X follows the length of a beam.
struct Basis{
    V x={1,0,0},y={0,1,0},z={0,0,1};
    V operator()(V p)const{return p.x*x+p.y*y+p.z*z;}
    V inverse(V p)const{return {dot(x,p),dot(y,p),dot(z,p)};}
    static Basis rotated(float yaw=0,float roll=0,float pitch=0){
        auto rot=[&](V p){return ry(rz(rx(p,pitch),roll),yaw);};return {rot({1,0,0}),rot({0,1,0}),rot({0,0,1})};
    }
    static Basis along(V p,V up={0,1,0}){
        V x=unit(p);
        if(fabsf(dot(x,up))>.993f)up=V(0,0,1);
        V z=unit(cross(x,up));return {x,cross(z,x),z};
    }
};
inline float hash2(int a,int b){
    unsigned t=unsigned(a)*2732053u^unsigned(b)*1181789u^2832818339u;
    t^=t>>15;t*=81351647u;t^=t>>13;
    return float(t&65535u)/65535.f-.5f;
}
inline float noise(float x,float y){
    int a=int(floorf(x)),b=int(floorf(y));
    float u=smooth(x-a),v=smooth(y-b);
    return ((1-u)*hash2(a,b)+u*hash2(a+1,b))*(1-v)+((1-u)*hash2(a,b+1)+u*hash2(a+1,b+1))*v;
}
inline V maxv(V a,float b){return {max(a.x,b),max(a.y,b),max(a.z,b)};}
inline float luma(V a){return .27f*a.x+.64f*a.y+.09f*a.z;}
struct Mesh{
    Stage& s;
    void face(V a,V b,V c,V d,int m){
        V normal=unit(cross(b-a,d-a));
        Vertex p=s.project(a,normal),q=s.project(b,normal),r=s.project(c,normal),t=s.project(d,normal);
        q.u=q.inv;r.u=r.v=r.inv;t.v=t.inv;
        s.tri(p,q,t,m);s.tri(t,q,r,m);
    }
    void box(V c,V size,int m,Basis b={}){
        V u=b.x*size.x*.5f,v=b.y*size.y*.5f,w=b.z*size.z*.5f;
        auto panel=[&](V p,V a,V d){face(p-a-d,p+a-d,p+a+d,p-a+d,m);};
        for(float side:{1.f,-1.f}){
            panel(c+u*side,v,w);panel(c+v*side,u,w);panel(c+w*side,u,v);
        }
    }
    void rounded(V c,V size,float rad,int m,Basis b={}){
        V h=size*.5f;
        rad=min({.99f*min({h.x,h.y,h.z}),rad});
        V core=h-V(rad);
        auto edge=[&](float k,float r){
            return (k<.5f?-1:1)*(r-rad*min((.5f-fabsf(.5f-k))*(7.f/3),1.f));
        };
        auto clamp=[](float a,float b){return min(max(-b,a),b);};
        auto at=[&](V p){
            V d={clamp(p.x,core.x),clamp(p.y,core.y),clamp(p.z,core.z)};
            return c+b(d+rad*unit(p-d));
        };
        for(float side:{1.f,-1.f}){
            s.patch(7,7,m,[&](float u,float v){return at(V(side*h.x,edge(u,h.y),edge(v,h.z)));},false);
            s.patch(7,7,m,[&](float u,float v){return at(V(edge(u,h.x),side*h.y,edge(v,h.z)));},false);
            s.patch(7,7,m,[&](float u,float v){return at(V(edge(u,h.x),edge(v,h.y),side*h.z));},false);
        }
    }
    void beam(V a,V b,float h,float d,int m,V up={0,1,0}){
        box((a+b)*.5f,V(len(b-a),h,d),m,Basis::along(b-a,up));
    }
    void rod(V a,V b,float r,float d,int m,int steps=18){
        Basis basis=Basis::along(b-a);
        s.patch(steps,5,m,[&](float u,float v){
            float t=ramp(.221f,.779f,v);
            float scale=v<.01f||v>.99f?.001f:1;
            return mix(a,b,t)+scale*(r+(d-r)*t)*(basis.y*cosf(u*turn)+basis.z*sinf(u*turn));
        });
    }
    void lathe(V c,Profile path,int m,Basis b={},int steps=64){
        s.patch(steps,int(path.x.size())*4,m,[&](float u,float v){
            V p=path(v);return c+b(ring(turn*u)*p.x+V(0,p.y));
        });
    }
    template<class Path>void tube(Path f,float r,int m,int n=56,int a=14,V ref={0,0,1}){
        s.patch(a,n,m,[&](float u,float v){
            V dir=unit(f(min(v+.0004f,1.f))-f(max(v-.0004f,0.f)));
            V p=unit(cross(dir,ref)),q=cross(dir,p);
            return f(v)+r*(p*cosf(turn*u)+q*sinf(turn*u));
        });
    }
    void cable(Profile path,float r,int m,V ref={0,0,1}){
        tube(path,r,m,path.x.size()*6,16,ref);
    }
};
inline void blur(vector<V>& b,int w,int h,int radius){
    vector<V> tmp(w*h);
    float n=1.f/(2*radius+1);
    for(int j=0;j<h;j++){
        V sum;
        for(int i=-radius;i<w;i++){
            if(i+radius<w)sum+=b[j*w+i+radius];
            if(i-radius>0)sum+=-b[j*w+i-radius-1];
            if(i>=0)tmp[j*w+i]=sum*n;
        }
    }
    for(int i=0;i<w;i++){
        V sum;
        for(int j=-radius;j<h;j++){
            if(j+radius<h)sum+=tmp[(j+radius)*w+i];
            if(j-radius>0)sum+=-tmp[(j-radius-1)*w+i];
            if(j>=0)b[j*w+i]=sum*n;
        }
    }
}
inline void deliver(const vector<V>& img){
    vector<unsigned char> rgb(img.size()*3);
    auto byte=[](float v){return (unsigned char)(.5f+255*clamp1(v));};
    for(size_t i=0;i<img.size();i++){
        rgb[3*i]=byte(img[i].x);rgb[3*i+1]=byte(img[i].y);rgb[3*i+2]=byte(img[i].z);
    }
    fwrite(rgb.data(),1,rgb.size(),stdout);
}
