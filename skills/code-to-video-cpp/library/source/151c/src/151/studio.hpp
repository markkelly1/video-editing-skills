#pragma once
#include "film.hpp"

struct Studio{
    Film &f, &light;
    V key,back;
    static constexpr int count=32;
    array<V,count> disk;
    Studio(Film& frame,Film& map):f(frame),light(map){
        for(int i=0;i<count;i++){
            float r=sqrtf((i+.5f)/count),angle=i*2.399963f;
            disk[i]=V(r*cosf(angle),r*sinf(angle),0);
        }
        key=norm(V(-.35f,.856f,-.497f));back=norm(V(.774f,.552f,.783f));
        V focus={-.31f,.577f,0};
        light.aim(focus+key*13.f,focus,2.124f);
    }
    // Locate the first blocker, then allow the penumbra to widen with distance.
    float visibility(V p,V N)const{
        Screen a=light.project(p+N*.0047f);
        float focal=light.cam.fx*a.q;
        V ray=light.cam.ray(a.x,a.y);
        float slope=min(-.231f,dot(ray,N));
        float distance=1.f/a.q;
        float dx=dot(N,light.cam.rt)/(slope*focal),dy=-dot(N,light.cam.up)/(slope*focal);
        auto read=[&](float u,float v){
            int x=int(a.x+u),y=int(a.y+v);
            if(x<0||x>=light.W||y<0||y>=light.H)return 0.f;
            float b=light.pix[y*light.W+x].q;
            return b>0?distance-1.f/b:0.f;
        };
        float total=0,weight=0;
        for(int i=0;i<8;i++){
            float u=disk[i].x*focal*.235f,v=disk[i].y*focal*.235f;
            float d=read(u,v);
            if(d+u*dx+v*dy>.022f){total+=d;weight++;}
        }
        float r=clamp(total/max(1.f,weight)*.306f,.012f,.283f);
        float sum=0;
        for(int i=0;i<count;i++){
            float u=disk[i].x*focal*r,v=disk[i].y*focal*r;
            float d=read(u,v);
            sum+=s(.005f,.033f+.21f*r,d+u*dx+v*dy);
        }
        return 1.f-sum/count;
    }
    float crevices(int x,int y,V N,V p,float q)const{
        float extent=f.cam.fx*q*.432f,amount=0;
        for(int i=0;i<24;i++){
            float r=extent*((i%3==0)?.23f:1.f);
            int a=int(x+.5f+disk[i].x*r),b=int(y+.5f+disk[i].y*r);
            if(a<0||a>=f.W||b<0||b>=f.H)continue;
            float depth=f.pix[b*f.W+a].q;
            if(depth<=0)continue;
            V diff=f.cam.eye+f.cam.ray(a+.5f,b+.5f)/depth-p;
            float d=len2(diff);
            float k=sat(dot(diff,N)/sqrtf(d+.000016f)-.062f);
            amount+=k*sat(1.f-d*2.42f);
        }
        return sat(1.f-amount*.069f);
    }
    void develop(){
        for(int y=0;y<f.H;y++)for(int x=0;x<f.W;x++){
            auto& pix=f.pix[y*f.W+x];
            if(pix.q<=0){
                float a=float(x)/f.W-.5f,b=float(y)/f.H-.46f;
                float halo=expf(-sq(a*1.743f)-sq((b+.151f)*1.774f));
                pix.c=V(.087f,.099f,.123f)+V(.156f,.166f,.17f)*halo;
                continue;
            }
            V ray=f.cam.ray(x+.5f,y+.5f),Vw=-norm(ray),N=norm(pix.c);
            if(dot(N,Vw)<0)N=-N;
            V p=f.cam.eye+ray/pix.q;
            float ao=crevices(x,y,N,p,pix.q);
            float k=max(0.f,dot(N,key)*.838f+.162f);
            float shadow=k>.01f?visibility(p,N):1.f;
            float rim=powf(sat(dot(N,back)),2.23f);
            float ambient=.188f+.068f*s(-.9f,.84f,N.y)+.053f*sat(dot(N,norm(V(.637f,.144f,-.87f))));
            float matte=powf(sat(dot(N,norm(key+Vw))),16.f);
            float edge=quart(1-dot(Vw,N));
            V c=V(.907f,.936f,.963f)*(ambient*ao);
            c+=V(1.f,.98f,.936f)*((k*.588f+.075f*matte)*(.16f+.84f*shadow)*(.58f+.42f*ao));
            c+=V(.868f,.922f,1.f)*((.415f*rim+.139f*edge)*ao);
            c*=.801f+.199f*ao;
            pix.c=c;
        }
        f.read();
    }
};
