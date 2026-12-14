#pragma once
#include "sausage.hpp"
namespace dachshund {
struct Larder{
    Stage& s;float t;
    Larder(Stage& s):s(s),t(s.t){}
    void pad(){
        Local a(s,pose({-312,11,-3},-.12f));
        s.grid(61,31,CLOTH,[&](float u,float v){
            float a=tau*u,h=pi*(v-.5f);
            V p(111*spow(sn(a)*cs(h),.54f),17*spow(sn(h),.82f),86*spow(cs(a)*cs(h),.54f));
            return Point(p,mix(wine,cherry,.5f+.48f*sn(h)),p.x,p.z+.3f*p.y);
        },true);
        s.tube(80,7,CLOTH,butter,[](float u){float a=u*tau;return V(111*spow(sn(a),.54f),1,86*spow(cs(a),.54f));},2.6f,Y);
        // A ball of wool and the trailing end that unspooled in the night.
        V ball(24,15,142);
        s.egg(ball,{26,26,26},pink,CLOTH,26,17);
        for(int i=0;i<13;i++){
            Frame m=pose(ball,i*.421f,i*.18f,i);
            s.tube(28,6,FUR,i%2==1?wine:pink,[&](float u){return m(polar(u*tau)*26);},2);
        }
        s.tube(54,7,FUR,pink,[&](float u){return cubic(ball-Y*24,V(67,-9,100),V(159,-9,234),V(191,-9,113),u);},2.4f);
    }
    void door(){
        Local f(s,pose({-192,0,0}));
        // Near the cutaway wall a small transom pivots about a brass lintel.
        for(float d:{-1.f,1.f}){
            V p(0,98,70*d);
            s.box(p,{18,98,8},navy,ARCH);s.box(p+X*16,{4,98,10},butter,ARCH);
            s.box(p-X*18,{5,98,8},jade,ARCH);
            s.egg({0,181,70*d},{23,13,13},cherry,METAL,17,9);
        }
        s.box({0,424,0},{13,245,75},mint,ARCH);
        s.box({0,349,-347},{13,349,278},mint,ARCH);
        s.box({0,343,77},{14,343,8},jade,ARCH);
        for(float d:{-1.f,1.f}){
            s.box({14*d,98,-147},{7,98,64},jade,ARCH);
            s.box({15*d,181,-34},{8,8,119},navy,ARCH);
            s.box({16*d,196,-34},{7,6,120},butter,ARCH);
            s.box({16*d,237,-29},{7,33,90},jade,ARCH);
            for(int i=0;i<5;i++)s.egg({25*d,236,45.f-36*i},{4,7,7},butter,METAL,13,8);
            for(int i=0;i<9;i++)s.box({14*d,409,59.f-48*i},{7,136,4},jade,ARCH);
        }
        s.stick({16,175,-58},{16,175,58},7,butter,METAL,20);
        {
            float a=.19f-.41f*window(3,19,39,52,t)+.09f*sn(.28f*t)-.27f*S(72,137,t);
            Local flap(s,pose({16,175,0},0,0,-a));
            s.box({40,0,0},{40,3,57},butter,ARCH);
            s.box({40,0,0},{35,5,51},pink,ARCH);
            for(float j:{-1.f,1.f})s.box({40,0,j*51},{40,6,5},wine,ARCH);
            s.stick({76,1,0},{76,-13,0},2,cola,METAL);
            s.egg({76,-17,0},{9,9,9},butter,METAL,19,12);
            s.egg({76,-21,6},{2,2,4},dark,METAL,10,6);
        }
    }
    void cabinet(int j){
        Local f(s,pose({318.f*j,0,-360}));
        s.box({0,230,0},{161,230,88},navy,ARCH);
        s.box({0,230,81},{154,187,9},jade,ARCH);
        s.box({0,230,89},{142,173,8},mint,ARCH);
        s.box({0,463,0},{165,22,118},butter,ARCH);
        for(float d:{-1.f,1.f}){
            s.box({d*126,213,98},{5,143,4},whitewash,ARCH);
            s.box({0,213+143*d,98},{128,5,4},whitewash,ARCH);
            s.stick({d*94,292,95},{d*94,292,125},6,navy,METAL,11);
            s.egg({d*94,292,125},{18,18,12},j%2?cherry:butter,METAL,17,10);
        }
        s.box({0,23,101},{162,15,9},jade,ARCH);
        for(int i=0;i<6;i++){
            V a(55*sn(i*1.047f),210+55*cs(i*1.047f),93);
            s.egg(a,{16,37,9},j%2?jade:whitewash,ARCH,14,9,pose({},0,0,-i*1.047f));
        }
        s.egg({0,210,98},{29,29,14},j%2?whitewash:butter,ARCH,20,13);
    }
    void bowl(){
        Local f(s,pose({449,0,-155},-.34f));
        s.tube(27,41,CREAM,cherry,[](float u){return Y*(u*49);},[](float u){return 74-18*u+3*sn(u*pi);});
        s.tube(62,9,CREAM,whitewash,[](float u){return course(u*tau)*56+Y*47;},4.9f,Y);
        s.egg({0,43,0},{54,2,54},wine,MATTE,34,11);
        for(int j=0;j<11;j++)s.egg(course(j*tau/11)*66+Y*23,{6,6,6},whitewash,CREAM,10,7);
        for(int j=0;j<9;j++){
            V p=course(j*2.4f)*(j*4.f)+Y*(65-j*2.f);
            s.egg(p,{15,11,14},j%2?toast:ear,WOOD,12,9);
        }
    }
    V enamel(V p){
        int a=int(floorf(p.x/99)),b=int(floorf(p.z/99));
        float u=frac(p.x/99)-.5f,v=frac(p.z/99)-.5f;
        float edge=max(abs(u),abs(v));
        V c=(a+b)%2?rgb(0xf8deb4):rgb(0xfdf3d8);
        c=mix(c,rgb(0xc0a480),S(.482f,.504f,edge));
        c=mix(c,toast,S(.912f,.944f,abs(u)+abs(v)));
        return c*(.96f+.04f*tex(.0111f*p.x,.012f*p.z));
    }
    void take(){
        Fritz pup(s);
        float a=S(11,103,t),b=S(103,141,t);
        V target(-52+84*a-76*b,102+16*a+9*b,0);
        float dist=911+214*a-174*b;
        V eye=target+V(351-204*a+182*b,174+26*a,dist);
        s.cam=View(s.W,s.H,eye,target,1.194f+.064f*sn(t*pi/143));
        s.shadows(1330,{449,702,201},{0,63,0},.66f);
        s.grid(20,16,TILE,white,1,1,[](float u,float v){return V(2500*u-1250,-.25f,1109*v-473);});
        s.box({0,412,-432},{1210,413,42},jade,WALL);
        for(int j=-3;j<=3;j++)cabinet(j);
        bowl();pad();door();pup.make();
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,c=d.c,n=d.n,l=unit(s.light.f.p-p),r=refl(n,d.view);
            float sh=soft(s,p+n*1.21f,1.67f,1.58f),ao=1-.68f*contact(s,x,y,19);
            float front=pos(dot(n,l)),back=pos(dot(n,unit({-.24f,.51f,-.73f})));
            float fres=1-dot(n,d.view),gloss=.41f*p16(pos(dot(r,l)))*sh+.36f*p16(pos(r.y))+.23f*p8(pos(-r.z));
            if(d.mat==GLINT)return V(295,271,238);
            if(d.mat==TILE){
                float k=tex(p.x*.17f,p.z*.19f);
                float black=1-.34f*g(p.z,14,76)*g(p.x,pup.chest.x,91)-.21f*g(p.z,25,101)*g(p.x,-307,127);
                return enamel(p)*(V(.52f,.62f,.68f)+V(.51f,.43f,.34f)*sh)*(ao*black)+V(27,34,39)*(fres+.12f*k);
            }
            if(d.mat==WOOD){
                float stripe=d.v+.84f*tex(.038f*d.u,.053f*d.v);
                float join=S(.64f,.91f,sn(stripe*1.16f));
                float pore=grit(.061f*d.u,.68f*d.v);
                c*=.973f-.24f*join+.076f*pore;
            }
            if(d.mat==CLOTH){
                float a=cs(d.u*.21f),b=cs(d.v*.21f);
                if(p.x<-213&&p.y<44)c=mix(c,butter,.21f*(S(.1f,.25f,a)+S(.1f,.25f,b)));
                c*=1+.093f*tex(d.u*.57f,d.v*.68f);
            }
            if(d.mat==ARCH)c*=.92f+.12f*tex(.04f*p.x+.02f*p.z,.042f*p.y);
            if(d.mat==WAX)c*=1.02f+.19f*tex(d.u*.36f,d.v*.24f);
            V reflected=V(241,235,184)*sq(fres)*(.19f+.34f*back);
            float spec=d.mat==IRIS?.48f:d.mat==METAL?1.8f:d.mat==CREAM?1.3f:d.mat==WAX?1.3f:d.mat==WOOD?.32f:.17f;
            V out=c*(V(.47f,.46f,.53f)+V(.74f,.59f,.37f)*front*sh+V(.34f,.35f,.31f)*pos(n.y)+V(.35f,.31f,.27f)*back);
            out+=reflected+V(255,235,191)*gloss*spec;
            return mix(out*ao,V(168,221,210),S(-144,-362,p.z)*.39f);
        });
        finish(s,.15f,191,.25f,1.1f,dist-12,13.9f);
    }
};
void take(Stage& s){Larder(s).take();}
}
