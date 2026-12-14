#pragma once
#include "player.hpp"
namespace actors{
constexpr V pale=rgb(0xffede0),ridge=rgb(0xbb8871),bone=rgb(0xfffbeb),ebony=rgb(0x12131b),cherry=rgb(0xf40725);
// Fold frequency modulated by distance from the elbow. One continuous sleeve around the joint.
inline void sleeve(Stage&s,V a,V elbow,V wrist,float r,V c,Material m=CLOTH,V view=Z){
    auto path=[&](float u){if(u<.36f) return mix(a,elbow,u*2);if(u>.64f)return mix(elbow,wrist,u*2-1);
        return cubic(mix(a,elbow,.72f),mix(a,elbow,.91f),mix(elbow,wrist,.09f),mix(elbow,wrist,.28f),(u-.36f)/.28f);};
    int n=46;
    vector<Frame> f(n+1);
    for(int i=0;i<=n;i++){float t=float(i)/n;f[i]=along(deriv(path,t),view);view=f[i].z;}
    s.grid(24,n,m,c,tau*r,len(elbow-a)+len(wrist-elbow),[&](float u,float t){
        auto ax=f[int(t*n+.5f)];float a=tau*u;
        float h=cue(t,{{0,.76f},{.14f,1.04f},{.43f,.91f},{.52f,.88f},{.65f,.93f},{.97f,.71f},{1,.73f}});
        float f=sn(77*t+3*cs(a))*g(t,.53f,.16f)+.66f*sn(123*t-4*sn(a))*g(t,.9f,.1f);
        h+=f*.067f+sn(5*a+6*t)*.026f;
        return path(t)+(ax.x*sn(a)+ax.z*cs(a))*(h*r);
    },true);
    s.egg(a,{r*.9f,r*.84f,r*.9f},c,m,20,10);
    disk(s,wrist,f.back().x*(r*.73f),f.back().z*(r*.73f),c*.77f,m,22);
    band(s,path(.94f),f.back().x*(r*.77f),f.back().z*(r*.77f),r*.059f,c*.74f,m,22);
}
inline void digit(Stage&s,vector<V> p,float w,V c=pale){
    sweep(s,18,9,FACE,c,[&](float u){return cat(p,u);},[&](float u){
        float b=w*(1-.26f*u+.071f*sq(sn(3*pi*u)))*sqrt(sat(min(6*u,11*(1-u))));
        return V(b,b*.95f);});
}
inline void head(Stage&s,Frame f,float k,V target,float frame,int kind,float smile,float laugh,float arch,float blink,float sway){
    Local tr(s,scaled(f,k));Player p{s,{},(V){}};
    p.gaze=f.inverse(target)/k;p.smile=smile;p.laugh=laugh;p.arch=arch;p.blink=blink;
    p.skin=pale;p.flush=rgb(0xf6c2ae);p.iris=gray(45);p.rouge=rgb(0x753637);p.brow=ebony;
    p.leanness=kind?.04f:.69f;p.age=kind?0:1;p.wide=kind?1.26f:.15f;
    p.bridge=kind?.59f:1.15f;p.makeup=kind?.72f:.03f;
    p.open=kind?1.02f:.85f;p.aside=arch*.5f;
    p.head();
    if(!kind){
        // Spectacle bridge sits on the nasal ridge and temples turn over the ear.
        for(float d:{-1.f,1.f}){
            V eye(d*31,5,75);
            V rx=unit(V(1,0,-.31f*d));
            band(s,eye,rx*26,Y*24,2.55f,ebony,MATTE,40);
            stroke(s,{eye+rx*(25*d)+Y*9,V(68*d,14,46),V(75*d,12,0),V(72*d,-7,-22)},2.72f,ebony);
            s.egg(eye+rx*(d*25)+Y*9,V(3,3,3),bone,MATTE,10,6);
            // Swept moustache.
            for(int n=0;n<8;n++)s.tube(20,5,HAIR,n==6?gray(69):ebony,[&](float u){
                float x=(1+33*u),y=-36-n*1.17f-3*u+5*sq(u)+smile*5*sq(u);
                return p.front(d*x,y,3.3f+3*sn(pi*u))+Z*(3*u);
            },[&](float u){return 2.6f*sqrt(pos(sn(pi*u)));});
            s.egg({d*68,38,-9},{10,35,36},ebony,HAIR);
        }
        stroke(s,{{-8,9,83},{0,12,85},{8,9,83}},2.4f,ebony);
        s.egg({0,67,-15},{78,50,77},ebony,HAIR);
        for(int j=0;j<8;j++){
            float b=j*3;
            s.tube(27,10,HAIR,j==4?gray(62):ebony,[&](float u){
                return cubic(V(-62,48,22+b),V(-72,139-b,30+b),V(49,134-b,74),V(68,47,12+b),u);
            },[&](float u){return 11.f*sqrt(pos(sn(pi*u)));});
        }
        return;
    }
    for(float d:{-1.f,1.f}){
        V root(d*72,25,-24),tie(d*102,24+4*d,-35);
        s.egg(root,{14,35,30},ebony,HAIR);
        s.egg((root+tie)*.5f,{22,12,13},cherry,CLOTH);
        for(int j=-2;j<=2;j++){
            float q=j*5;
            V end(d*(119+q+8*cs(.08f*frame))+sway*40,-71+q+9*sn(.08f*frame+q*.12f),-35+q);
            s.tube(21,8,HAIR,j==2?gray(55):ebony,[&](float u){
                return cubic(tie,V(d*(149+q),38,-28+q),end+V(10*d,9,0),end+V(18*d,12,4),u);
            },[&](float u){return (15.8f+2*sn(7*u))*sqrt(pos(sn(pi*powf(u,.63f))));});
        }
        for(int j=0;j<4;j++)s.egg(p.front(d*(31+6*j),-12-3*(j%2),.6f),{1.6f,1.6f,1.6f},gray(94),FACE,8,5);
    }
    s.egg({0,64,-20},{81,48,80},ebony,HAIR);
    for(int i=-4;i<=4;i++){
        float q=i*14,y=39+7*cs(i*.74f);
        s.tube(20,10,HAIR,ebony,[&](float u){
            return cubic(V(q*.64f,85,23),V(q-10,67,87),p.front(q,y,6)+Y*9,p.front(q+3,y,-1),u);
        },[&](float u){return 12.6f*sqrt(sat(6*(1-u)));});
    }
    Local hat(s,pose({0,70,-4},0,.13f,.12f));
    s.grid(64,25,CLOTH,cherry,540,76,[&](float u,float v){
        float angle=tau*u,r=cue(v,{{0,76},{.2f,85},{.42f,105},{.64f,94},{.87f,60},{1,0}});
        r*=1+.023f*sn(angle*9+.7f*v);
        return V(r*sn(angle)-16*sn(v*pi),-16+v*75+4*cs(angle*3)*sn(pi*v),r*cs(angle));
    },true);
    band(s,{0,-13,0},X*78,Z*78,5,cherry*.67f,CLOTH);
    s.egg({-7,58,0},{10,9,10},cherry,CLOTH);
}
inline void coat(Stage&s,V p,float w,float h,V c,bool child){
    Local fit(s,pose(p));
    s.grid(54,23,CLOTH,c,5*w,h,[&](float u,float v){
        float a=tau*u,q=cue(v,{{0,.93f},{.5f,.92f},{.73f,1},{.88f,.87f},{1,.28f}});
        q+=.023f*sn(9*a+4*v)+.015f*sn(13*a-7*v);
        return V(w*q*sn(a),h*(v-1)-w*.093f*sq(sn(a)),w*(.53f+.19f*child)*q*cs(a));
    },true);
    for(int i=0;i<3;i++)s.egg({0,-h*(.36f+.23f*i),w*(.516f+.171f*child)},{w*.056f,w*.056f,w*.032f},child?ebony:bone,METAL,16,10);
    for(float d:{-1.f,1.f}) {
        vector<V> q={{28*d,5,6},{w*.49f,-h*.16f,w*.46f},{w*.29f,-h*.21f,w*.51f},{w*.47f,-h*.23f,w*.51f},{0,-h*.68f,w*.56f}};
        if(!child)s.grid(16,4,CLOTH,c*1.46f,w*.6f,h*.7f,[&](float u,float v){
            return mix(cat(q,u),mix(V(22*d,-17,56),q.back(),u),v)+Z*(5*sn(pi*v));
        });
    }
}
}
