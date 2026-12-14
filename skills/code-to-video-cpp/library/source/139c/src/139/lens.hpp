#pragma once
#include "film.hpp"

// Scatter each pixel through a circular aperture. A row of the disk is a
// constant interval with fractional edges, so two differences suffice.
// Keep the near image separate until its coverage is known.
struct Coverage{
    V c;float w=0;
    void add(V value,float fraction){c+=value*fraction;w+=fraction;}
    void sum(Coverage other){c+=other.c;w+=other.w;}
};
struct Kernel{
    static constexpr int maxR=22;
    struct Span{int x=0;float alpha=0;};
    Span spans[maxR+1];
    int count=0;
    float norm=1;
    void init(float r){
        r=sqrtf(r*r+.25f);
        float area=0;
        count=min(maxR,int(r));
        for(int j=0;j<=count;j++){
            float dx=sqrtf(max(0.f,r*r-j*j));
            float end=dx+.5f;
            int width=int(end);
            spans[j]={width,end-width};
            area+=(j==0?1.f:2.f)*2.f*dx;
        }
        norm=1.f/area;
    }
};
inline void defocus(Film& f,float focus,float aperture){
    int w=f.w,h=f.h,stride=w+1;
    vector<Coverage> front(stride*h),rear(stride*h);
    constexpr int resolution=16,n=Kernel::maxR*resolution;
    array<Kernel,n+1> table{};
    for(int i=0;i<=n;i++)table[i].init(i/float(resolution));
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        V color;
        float q=0.f;
        for(int y=0;y<f.k;y++)for(int x=0;x<f.k;x++){
            auto p=f.pix[(j*f.k+y)*f.W+i*f.k+x];
            color+=p.c;q+=p.q;
        }
        color*=1.f/(f.k*f.k);q/=f.k*f.k;
        auto& layer=q>1.f/focus?front:rear;
        float radius=f.cam.fx/f.k*aperture*abs(q-1.f/focus);
        auto& disk=table[min(n,int(radius*resolution+.5f))];
        int lo=max(0,j-disk.count),hi=min(h-1,j+disk.count);
        for(int y=lo;y<=hi;y++){
            auto span=disk.spans[abs(j-y)];
            auto* line=&layer[y*stride];
            int l=i-span.x,r=i+span.x;
            float a=disk.norm*span.alpha,b=disk.norm-a;
            auto edge=[&](int pos,float weight){line[clamp(pos,0,w)].add(color,weight);};
            edge(l,a);edge(l+1,b);edge(r,-b);edge(r+1,-a);
        }
    }
    for(int y=0;y<h;y++){
        Coverage a,b;
        for(int x=0;x<w;x++){
            a.sum(front[y*stride+x]);b.sum(rear[y*stride+x]);
            V near=a.c/max(.0001f,a.w),far=b.c/max(.0001f,b.w);
            float alpha=b.w<.0001f?1.f:sat(a.w);
            f.img[y*w+x]=mix(far,near,alpha);
        }
    }
}
