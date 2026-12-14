#pragma once
#include "studio.hpp"
// A pair of branches between the sun and the set. Coordinates are initially
// specified in the plane perpendicular to the optical axis of the shadow camera.
struct Canopy:Studio{
    float time,wind;
    vector<V> soft,broad;
    Canopy(float f):Studio(1280,1152),time(f){
        casts=false;scale=.90f;
        wind=.52f*sinf(.050f*f+.34f)+.58f*bell((f-78)/13)-.76f*bell((f-42)/18);
    }
    void leaf(V start,float angle,float L,float width,float b,int seed){
        V D(cosf(angle),sinf(angle)),S=cross(Z,D);
        float twist=1.26f*sinf(.027f*time+seed*11)+.3f*wind;
        grid(16,4,1,[&](float u,float v){
            float k=2*v-1,l=sinf(PI*u);
            float r=l*(1+.31f*(.5f-u))*width*k;
            V p=start+D*(u*L)+S*(r*cosf(twist*.7f)+b*l);
            p.z+=.12f*L*u+r*sinf(twist)+l*11;
            return Vertex{p,Z,V(1)};
        });
    }
    void branch(int seed,V a,V b,V c,V d,float density){
        auto path=[&](float t){
            float swing=wind+.45f*sinf(.048f*time+seed*2.3f);
            V bend(104*swing+17*sinf(time*.051f+seed),29*cosf(.041f*time+seed),0);
            return bez(a,b,c,d,t)+bend*sq(t);
        };
        pipe(44,8,1,path,[](float u){return 8.4f-6*u;},V(1));
        for(int j=0;j<14;j++){
            float t=.027f+.070f*j;
            V p=path(t),dir=norm(path(t+.005f)-p);
            float angle=atan2f(dir.y,dir.x)+(j%2==0?1:-1)*(.86f+.84f*hash(seed,j));
            float shake=sinf(.061f*time+2.2f*seed+j*.85f)+.35f*sinf(.138f*time+seed*2+j);
            angle+=.17f*shake+.33f*wind;
            float length=(109+72*hash(j+20,seed))*(1-.22f*t)*density;
            float radius=length*(.094f+.104f*hash(j,seed+41));
            leaf(p,angle,length,radius,(hash(j,seed+78)-.5f)*41,seed*53+j);
        }
    }
    void develop(){
        branch(0,{-720,342},{-431,288},{-171,180},{-95,-248},1.25f);
        branch(1,{-510,582},{-293,427},{-74,461},{151,66},1.15f);
        branch(2,{681,444},{333,308},{357,27},{103,-113},1.31f);
        branch(3,{677,-38},{411,-121},{299,-284},{-85,-349},1.19f);
        branch(4,{-590,-442},{-347,-380},{-265,-180},{-45,-127},1.06f);
        branch(5,{130,622},{102,378},{253,425},{511,247},1.15f);
        for(int i=0;i<w*h;i++)img[i]=V(hit[i].id?0:1);
        soft=blur(img,4.25f);broad=blur(img,8.8f);
    }
    float light(float u,float v,float depth)const{
        float x=.5f*w+u*scale,y=.5f*h-v*scale;
        float a=fetch(soft,x,y).x,b=fetch(broad,x,y).x;
        return mix(a,b,ease(131,-176,depth));
    }
};
