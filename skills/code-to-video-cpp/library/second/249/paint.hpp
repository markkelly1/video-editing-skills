#pragma once
#include "stage.hpp"
namespace art {
// Project a stable set of samples carried by each triangle. As foreshortening
// changes, crossfade the final samples instead of exchanging a random cloud.
struct Mark {
    V p,color;
    float angle,length,radius,alpha,bend,grain;
    int seed,mat;
};
template<class Fn>void scatter(Stage&s,Fn sample){
    float unitPx=s.W/1024.f;
    for(int i=0;i<int(s.tri.size());i++){
        auto [a,b,c,m]=s.tri[i];V A=s.pro[a],B=s.pro[b],C=s.pro[c];
        if(min({A.x,B.x,C.x})>s.W+30||max({A.x,B.x,C.x})< -30||min({A.y,B.y,C.y})>s.H+30||max({A.y,B.y,C.y})< -30||max({A.z,B.z,C.z})>=18)continue;
        V e=B-A,f=C-A;
        float area=abs(e.x*f.y-e.y*f.x)*(.5f/sq(unitPx));
        if(area<.00001f)continue;
        sample(i,m,A,e,f,area,unitPx);
    }
}
template<class Fn> void seeds(Stage&s,int index,V A,V e,V f,float count,Fn callback){
    int limit=min(40000,int(count*1.2f+1.5f));
    float ramp=min(.16f*count+.21f,.73f*count);
    for(int j=0;j<limit;j++){
        int id=mix32(92387u*index+3159761u*j+17221u)&0x3fffffff;
        float k=S(-ramp,ramp,count-j-noise(id,2));
        if(k<.023f)continue;
        float u=noise(id),v=noise(id,1);if(u+v>1){u=1-u;v=1-v;}
        V p=A+e*u+f*v;
        if(p.x<0||p.x>=s.W||p.y<0||p.y>=s.H)continue;
        auto& a=s.hits[int(p.x)+int(p.y)*s.W];
        float sep=(a.depth-p.z)/sq(p.z);
        if(sep>max(.018f,.007f/p.z))continue;
        if(a.t>=0&&s.tri[a.t].mat!=s.tri[index].mat&&sep>.002f)continue;
        callback(id,k,p,Hit{p.z,u,v,index});
    }
}
inline void filbert(Stage&s,const Mark&b){
    float c=cs(b.angle),d=sn(b.angle);
    float l=b.length,w=b.radius;
    if(l<=0||w<=0)return;
    float dx=abs(c*l)+abs(d*w)*1.7f+1,dy=abs(d*l)+abs(c*w)*1.7f+1;
    int x0=max(0,int(b.p.x-dx)),x1=min(s.W-1,int(b.p.x+dx)),y0=max(0,int(b.p.y-dy)),y1=min(s.H-1,int(b.p.y+dy));
    float q=noise(b.seed,11)*tau,h=sq(b.p.z)*.012f+.003f*b.p.z,cut=noise(b.seed,32)*.22f+.73f;
    float du=c/l,dv=-d/w;
    for(int y=y0;y<=y1;y++){
        float u=((x0+.5f-b.p.x)*c+(y+.5f-b.p.y)*d)/l;
        float v=((y+.5f-b.p.y)*c-(x0+.5f-b.p.x)*d)/w;
        for(int x=x0;x<=x1;x++,u+=du,v+=dv){
            if(abs(u)>1.16f)continue;
            int j=x+y*s.W;
            if(s.hits[j].depth>b.p.z+h&&s.hits[j].t>=0&&s.tri[s.hits[j].t].mat!=b.mat)continue;
            float yv=v-b.bend*(u*u-.24f)+.044f*sn(q+u*5);
            if(abs(yv)>1.37f)continue;
            float r=sn(yv*16+q+.51f*u);
            float br=.63f*r+.37f*sn(yv*33-q*2.3f+u);
            float edge=1.03f-sq(yv)*(1+.33f*u)-u*u*(cut+.19f*br);
            float a=sat(.42f+edge*w*1.36f);
            if(a<=0)continue;
            float ridge=(.75f*br+.32f*yv+.22f*u+.5f*pos(1-abs(yv+.68f)*6))*b.grain;
            s.color[j]=mix(s.color[j],b.color+V(1,.93f,.78f)*ridge,a*b.alpha*(.96f+.04f*r));
        }
    }
}
}
