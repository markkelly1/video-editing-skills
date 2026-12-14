#pragma once
#include "clown.hpp"
namespace peel {
struct Negative {
    Stage& s;float t,peel,shift,q,r,drop,snap,lag;
    Negative(Stage& s):s(s),t(s.t){
        peel=S(-8,113,t);shift=S(91,126,t);
        r=21;drop=S(86,122,t);
        q=115-256*peel;
        snap=window(96,121,121,139,t);
        lag=sn(.4f*pos(t-119))*S(118,123,t)*S(143,122,t);
    }
    static constexpr float edge=111,bottom=-108;
    float width(float y){
        return 89-17*S(53,111,y)-25*S(-52,-108,y);
    }
    struct Skin {V p;float darken,x,h,flip;};
    Skin membrane(float u,float y,float outside){
        float x=width(y)*u,side=std::abs(u),stretch=S(.49f,.97f,side);
        float crease=q+7*stretch*sn(t*.24f+u)*window(7,29,82,109,t);
        float free=y-crease,k=sat(free/(pi*r));
        float theta=k*pi;
        float curl=sn(theta),back=cs(theta),flip=S(.24f,.92f,k);
        float released=S(0,34,free);
        float height=y,depth=0;
        if(free>0){
            height=crease+r*curl-pos(free-pi*r);
            depth=r*(1-back);
        }
        V f=Comic::model(x,y);
        float shell=Comic::z(x,y);
        float edge=1-S(.938f,1,side);
        float fit=shell+f.x+1.2f;
        float reverse=s.control?0:f.x;
        float inner=148-.70f*reverse-19*sq(u)+8*sn(.037f*y+.09f*t)*stretch;
        float contact=fit+outside*(7.1f+.55f*tex(x*.06f,y*.08f));
        float start=mix(contact,84-19*sq(u)+depth+outside*7*back,S(.0f,.42f,k));
        float z=mix(start,inner-outside*7,flip);
        height-=outside*7*curl;
        z+=shift*(18+15*sq(u))+lag*10;
        height+=shift*(104+19*u+6*sn(3*u-.17f*t))+.85f*lag*9;
        float widening=1+.19f*flip*stretch+.037f*sn(4*u+y*.03f)*flip;
        float drift=214*S(92,124,t)+9*lag;
        float X=x*widening+drift+flip*12*sn(.016f*y+.081f*t);
        if(free>0&&height>-106&&height<112&&abs(X)<Comic::radius(height)){
            float low=Comic::point(X,height).z+1.24f+outside*7*pos(back);
            float distance=z-low;
            z=low+.5f*(distance+sqrtf(distance*distance+1));
        }
        float dim=.91f+.09f*edge;
        if(!s.control)dim-=flip*(1-outside)*(.61f*f.z+.0018f*f.x);
        return {{X,height,z},dim,x,y,flip};
    }
    void shell(){
        for(int side=0;side<2;side++)s.grid(151,218,side?CLAY:PAPER,[&](float u,float v){
            Skin f=membrane(2*u-1,mix(bottom,edge,v),side);
            return Point(f.p,rubber*f.darken,f.x,f.h);
        });
        for(int j=0;j<4;j++){
            s.grid(169,3,CLAY,[&](float u,float v){
                float x=j<2?2*j-1:2*u-1,h=j<2?mix(bottom,edge,u):j==2?bottom:edge;
                return Point(membrane(x,h,v).p,tangerine,u*198,v*7);
            });
            s.tube(189,7,CLAY,tangerine,[&](float u){
                return membrane(j<2?2*j-1:2*u-1,j<2?mix(bottom,edge,u):j==2?bottom:edge,.5f).p;
            },3.83f);
        }
    }
    void hand(float d){
        V grip=membrane(.887f*d,edge,.5f).p;
        float curl=window(8,31,87,125,t),bend=sn(t*.133f+d);
        Local o(s,Frame{grip,X*d,Y,Z});
        V wrist(90,-19+7*bend,25),palm(52,-2+3*bend,11);
        s.tube(24,24,CLOTH,blue,[&](float v){
            float a=v*441-39;return wrist+V(a,-.137f*a,.131f*a);
        },[&](float v){return 16+13*v+1.46f*sn(v*49)*S(.37f,.0f,v);});
        s.tube(25,28,CLOTH,jade,[&](float u){
            return wrist+V(18+65*u,-10*u,9*u);
        },[](float u){return 27+8*u+5*g(u,.78f,.068f)+2*g(u,.31f,.046f);});
        s.tube(37,10,CLOTH,blue,[&](float u){
            return wrist+V(82-6*cs(tau*u),-10+35*sn(tau*u),9+35*cs(tau*u));
        },4.8f);
        s.egg(palm,{45,31,25},blue,CLOTH,31,19,pose({},.12f,.1f,-.34f));
        for(int j=0;j<3;j++){
            s.tube(17,7,CLOTH,blue,[&](float u){
                return wrist+V(j*5+sin(pi*u)*2,18*cs(pi*u),18*sn(pi*u));
            },1.9f);
        }
        for(int i=0;i<4;i++){
            float y=17-13*i;
            V a=palm+V(-5+3*i,y,-9);
            V b(21+7*i,y+25-8*i,5-2*i);
            V c(3+8*i,y+26-9*i,-13-4*i);
            V tip(0+7.4f*i,i==0?0.f:y-3*i,-12+6*curl+.9f*i);
            float r=8.7f-i*.38f;
            s.tube(24,13,CLOTH,blue,[&](float v){return cubic(a,b,c,tip,v);},
                [&](float v){return r*(.99f-.09f*v+.081f*sn(v*12));});
            s.egg(tip,{r,r*.91f,r*.88f},blue,CLOTH,14,9);
        }
        V tip(-1,-3,11);
        s.tube(29,15,CLOTH,blue,[&](float u){
            return cubic(palm+V(18,-8,11),{31,-24,59},{10,1,23},tip,u);
        },[&](float u){return 15.2f-6.7f*u+1.3f*sn(13*u);});
        s.egg(tip,{9,10,8.7f},blue,CLOTH,16,10,pose({},0,0,-.3f));
        for(int j=0;j<3;j++)s.tube(13,6,CLOTH,blue*.69f,[&](float u){
            return cubic(V(10+j*3.f,-7,21+3.f*j),{18,-5,30},{24,-8,34},{30,-12,35},u);
        },.63f);
    }
    void studio(){
        s.grid(5,4,WALL,berry,2200,1700,[](float u,float v){return V(2200*u-1034,1700*v-844,-292);});
        for(int j=-4;j<=4;j++){
            float x=j*270;
            s.grid(24,20,ARCH,[&](float u,float v){
                V p=V(x+(u-.5f)*270,1740*v-847,-249+31*sn(u*tau*2+v*3)+12*sn(u*27+3*v));
                return Point(p,mix(berry,ink,.35f-.25f*cs(u*tau)),u,v);
            });
        }
        for(int j=-2;j<=2;j++){
            if(j==0)continue;
            float x=j*405-12;
            s.box({x,-226,-149},{21,522,24},ink,METAL);
            for(float d:{-1.f,1.f})s.stick({x+d*16,-695,-124},{x+d*16,301,-124},4,tangerine,METAL);
            for(int i=-5;i<4;i++){
                float y=92*i-1;
                s.egg({x,y,-108},{22,22,12},tangerine,METAL,14,9);
                s.egg({x,y,-95},{14,15,14},V(376,263,169),LAMP,15,11);
            }
        }
        for(int i=0;i<2;i++){
            float y=-303-i*98;
            s.box({0,y,-174},{779,12,100},berry,WOOD);
            s.box({0,y+10,-74},{779,4,4},tangerine,METAL);
            for(int j=-7;j<=7;j++){
                float x=93*j+22*randpm(i,j),R=18+17*noise(i,j),H=29+35*noise(i+26,j);
                V p(x,y+18,-102);
                V c=j%2==0?jade:rouge;
                s.stick(p,p+Y*H,R,c,WOOD,19);
                s.tube(20,7,METAL,c*.86f,[&](float u){return p+Y*(H*.72f)+course(tau*u)*R;},2.8f);
                s.tube(20,7,METAL,c*.90f,[&](float u){return p+Y*5+course(tau*u)*R;},2.8f);
                s.egg(p+Y*(H+2),{R+3,8,R+3},biscuit,WOOD,14,8);
                s.egg(p+Y*(H+8),{7,9,7},tangerine,METAL,9,6);
            }
        }
    }
    void take(){
        s.cam=View(s.W,s.H,{-52+177*peel,35-81*peel,713+179*peel},{104*shift,-1-124*peel+44*shift,59+17*shift},1.263f-.392f*peel);
        s.shadows(1336,{-366,369,458},{22,-78,88},.66f);
        studio();Comic::sculpt(s);shell();hand(-1);hand(1);
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,c=d.c,n=d.n,L=unit(s.light.f.p-p),r=refl(n,d.view);
            if(d.mat==GLINT)return {327,325,294};
            if(d.mat==LAMP)return c*(.83f+.21f*n.z);
            if(d.mat==ARCH||d.mat==WALL){
                float x0=abs(frac((p.x+12)/405+.5f)-.5f)*405+231*S(215,175,abs(p.x));
                float y0=abs(frac((p.y+1)/92+.5f)-.5f)*92;
                return c*(.47f+.31f*pos(n.y+n.x)) +V(104,42,15)*bell(x0/77)*bell(y0/59)+V(44,18,54)*g(p.y,-8,200);
            }
            if(d.mat==WOOD)return c*(.25f+.38f*pos(dot(n,L)))+V(13,18,26);
            float sh=soft(s,p+n*1.25f,1.55f,1.3f),oc=1-contact(s,x,y,15)*.56f;
            float key=pos(dot(n,L)),rim=1-dot(n,d.view),bounce=pos(dot(n,unit(V(.64f,.22f,.57f))));
            float gloss=p32(pos(dot(r,L)))*sh+.48f*p16(pos(dot(r,unit(V(.67f,.47f,.33f)))));
            float grain=tex(d.u*.91f,d.v*.81f);
            V light=V(.49f,.41f,.41f)+V(.61f,.59f,.52f)*(key*sh)+V(.15f,.23f,.29f)*bounce;
            if(d.mat==CLOTH)return (c*light*(1+.043f*grain)+V(119,191,241)*(gloss*.89f+sq(rim)*.66f))*oc;
            if(d.mat==CLAY||d.mat==PAPER){
                c*=1+.036f*grain+.064f*grit(d.u*.061f,d.v*.072f);
                return (c*light+V(255,154,67)*(gloss*.42f+.45f*sq(rim)))*oc;
            }
            return (c*light*(1+.051f*grain)+V(134,97,95)*(.22f*gloss+.32f*sq(rim)))*oc;
        });
        finish(s,.172f,158,.32f,1.34f,len(s.cam.f.p-V(0,-24,98)),21);
    }
};
void take(Stage& s){Negative(s).take();}
}
