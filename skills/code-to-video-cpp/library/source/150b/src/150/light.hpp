#pragma once
#include "space.hpp"
// Use two depths from a broad source. The centre depth controls how far
// to widen the penumbra, so contacts remain sharp while tall objects soften.
inline float shadeDepth(const Stage& lamp,V p,V n,float width,float limit=30){
    V v=p+n*.0054f;
    Vertex q=lamp.project(v,{});
    int x=int(q.x+.5f),y=int(q.y+.5f);
    if(x<0||y<0||x>=lamp.w||y>=lamp.h)return 0;
    float z=1/q.inv;
    auto delta=[&](int a,int b){
        a=clamp(a,0,lamp.w-1); b=clamp(b,0,lamp.h-1);
        return z-1.f/max(1e-8f,lamp.buf[b*lamp.w+a].inv);
    };
    float span=width*lamp.w*lamp.cam.focal/z;
    float k=span*.64f;
    float gap=max({0.f,delta(x,y),delta(x+k,y),delta(x-k,y),delta(x,y+k),delta(x,y-k)});
    if(gap<.004f)return 0;
    float rad=span*(.14f+.86f*ramp(0,.43f,gap));
    float sum=0;
    static constexpr float taps[][2]={{.151f,-.08f},{.11f,.34f},{-.272f,-.264f},{-.474f,.16f},
        {.438f,-.324f},{-.066f,-.536f},{.478f,.47f},{-.399f,.539f},{.694f,-.06f},{-.669f,-.4f},
        {.398f,-.734f},{.091f,.829f},{-.883f,.151f},{.771f,.471f},{-.461f,-.762f},{-.543f,.805f}};
    for(auto& d:taps){
        float t=delta(int(q.x+rad*d[0]+.5f),int(q.y+rad*d[1]+.5f));
        sum+=ramp(.004f,.012f+width*.21f,t)*ramp(limit*1.297f,limit,t);
    }
    return sum*.0625f;
}
