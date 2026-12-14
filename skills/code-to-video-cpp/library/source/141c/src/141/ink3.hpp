#pragma once
#include "science.hpp"

// Ortho sphere and round rod rasteriser. The backing depth can also be
// initialised by a curved receiving surface, for routes over a globe.
struct Studio {
    Film image;Lens eye;
    vector<float> depth;
    Studio(int w,int h,int s,V c,V dir,float span):
      image(w,h,s),eye(c,dir,w*s,h*s,span),depth(size_t(w)*h*s*s,-1.e6f){}
    void sphere(V p,float radius,V pigment,float gloss=.29f,float ambient=.74f){
        V c=eye.project(p);float r=radius*eye.scale;
        int W=eye.w,H=eye.h;
        for(int y=max(0,int(c.y-r));y<min(H,int(c.y+r+1));y++)
            for(int x=max(0,int(c.x-r));x<min(W,int(c.x+r+1));x++){
                int i=y*W+x;
                float u=(x+.5f-c.x)/r,v=(y+.5f-c.y)/r,k=1-u*u-v*v;
                if(k<=0)continue;float w=sqrtf(k),d=c.z+radius*w;
                if(d<depth[i])continue;
                depth[i]=d;
                float rim=powf(1-w,3.f),key=sat(.79f*w-.471f*v-.357f*u);
                float shine=powf(sat(.91f*w-.315f*v-.268f*u),38);
                V rgb=pigment*(ambient+(1.172f-ambient)*key)+ONE*((.14f*rim+.589f*shine)*gloss*255.f);
                image.p[i]=rgb;
            }
    }
    void stroke(V a,V b,float radius,V color,float gain=.2f){
        V p=eye.project(a),q=eye.project(b);
        float r=radius*eye.scale,dx=q.x-p.x,dy=q.y-p.y,den=1/max(1.e-10f,dx*dx+dy*dy);
        int W=eye.w,H=eye.h,lo=max(0,int(min(p.x,q.x)-r)),hi=min(W,int(max(p.x,q.x)+r+1));
        for(int y=max(0,int(min(p.y,q.y)-r));y<min(H,int(max(p.y,q.y)+r+1));y++){
            int xl=lo,xr=hi;
            if(fabsf(dy)>1.e-4f){
                float cx=p.x+(y+.5f-p.y)*dx/dy,reach=r*(fabsf(dx/dy)+1);
                xl=max(xl,int(cx-reach));xr=min(xr,int(cx+reach+1));
            }
            for(int x=xl;x<xr;x++){
                int i=y*W+x;
                float u=x+.5f-p.x,v=y+.5f-p.y,t=sat((u*dx+v*dy)*den);
                float zz=1-(sq(u-dx*t)+sq(v-dy*t))/sq(r);if(zz<0)continue;
                float n=sqrtf(zz),z=lerp1(p.z,q.z,t)+n*radius;
                if(z<depth[i])continue;
                depth[i]=z;image.p[i]=color*(1+(n-.67f)*gain);
            }
        }
    }
};
