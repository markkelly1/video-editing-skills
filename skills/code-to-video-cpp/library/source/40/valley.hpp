#pragma once
#include "silk.hpp"
namespace culm {
struct Valley{
    Stage& s;float t;
    Valley(Stage& s):s(s),t(s.t){}
    float line(float x,int j){
        float r=86*tex(x*.00188f,42*j)-141+49*j;
        for(int n=-6;n<=6;n++){
            float k=449*n+145*randpm(n,j);
            float h=166+361*noise(n,j,7);
            float w=72+143*noise(n,j,4);
            r+=h*expf(-p4((x-k)/w));
        }
        return r+22*grit(x*.025f,j*9+7);
    }
    void peaks(){
        for(int j=0;j<4;j++){
            float f=-3291+641*j;
            s.grid(297,22,STONE,[&](float u,float v){
                float x=u*4900-2450;
                float h=line(x,j)-367;
                float w=123*tex(x*.0117f+v*.51f,20*j)+35*grit(x*.042f,v*7+j);
                return Point({x,mix(h,-1187.f,v),f+w+227*v},V(14,55,68),j,v);
            });
        }
    }
    void temple(V p){
        Local f(s,pose(p,.31f));
        for(int i=0;i<4;i++){
            float w=115-13*i;
            V q(0,87*i,0);
            s.box(q-Y*39,{w*.65f,56,w*.65f},teal,ARCH);
            for(int j=0;j<8;j++){
                V k=q+V((j-3.5f)*w*.15f,-32,w*.66f);
                s.box(k,{4,17,3},pale,LAMP);
            }
            s.grid(36,13,ARCH,coal,1,1,[&](float u,float v){
                float a=u*tau;
                return q+V(spow(sn(a),.39f)*w*(1-.54f*v),41*v+23*sq(sn(2*a))*sq(1-v)-76*sn(v*pi)*.25f,spow(cs(a),.39f)*w*(1-.54f*v));
            },true);
        }
        s.stick({0,304},{0,431},4,coal,ARCH);
        for(int i=0;i<4;i++)s.egg({0,332.f+i*19,0},{14.f-2*i,6,14.f-2*i},teal,ARCH,13,7);
        s.tube(22,14,ARCH,teal,[](float u){return V(0,-66-780*u,0);},[](float u){return 143+53*u+14*sn(21*u);});
    }
    void grove(){
        for(int j=0;j<15;j++){
            float side=j%2?1.f:-1.f;
            V p(side*(311+401*noise(j,11)),-82-241*noise(j,62),-476-626*noise(j,44));
            float radius=10+11*noise(j,2),sway=41*sn(.063f*t+j);
            auto stem=[&](float v){return p+V(v*v*sway,456*v-456,25*v);};
            s.tube(11,14,WOOD,teal,stem,[&](float v){return radius*(1+.092f*cs(tau*v*4));});
            for(int k=0;k<4;k++){
                V a=stem(1-k*.25f);
                s.tube(17,5,BRASS,jade,[&](float v){return a+course(v*tau)*(radius+1);},2.5f,Y);
                if(k<2){
                    V b=a+V(side*65,28+14*cs(.064f*t+j),-3);
                    s.stick(a,b,2,jade,LEAF,6);
                    for(int l=0;l<6;l++)s.tube(6,5,LEAF,teal,[&](float u){
                        return mix(a,b,l*.18f)+V(side*33*u,7*sn(pi*u)+u*37*sn(float(l*5+j)),0);
                    },[](float v){return 3.1f*sn(pi*v);});
                }
            }
        }
    }
    void flight(){
        for(int i=0;i<10;i++){
            V p(-1034.f+6.8f*t-122*i,194+76*sn(.022f*t+i*.38f)+68*randpm(i,88),-1284+99*randpm(i,2)+t*3.2f);
            float phase=t*(.36f+.044f*sn(i))+i*1.23f;
            Local f(s,pose(p,-.91f-.17f*sn(.06f*t+i),.25f+.21f*sn(phase),.11f*sn(phase-.54f)));
            s.egg({},{18,4.7f,5},teal,ARCH,14,9);
            s.egg({12,2,0},{8,5,5},teal,ARCH,9,6);
            s.tube(5,6,ARCH,teal,[&](float v){return X*(16+13*v)+Y;},[](float v){return 2.71f*(1-v);});
            for(float d:{-1.f,1.f}){
                s.grid(6,14,ARCH,teal,1,1,[&](float u,float v){
                    float a=.81f*sn(phase-.9f*v);
                    return V(-18*v+7*sn(v*pi)+29*(u-.5f)*(1-v),49*sn(a)*v+9*sn(v*pi)+2*u,d*58*cs(a)*v);
                });
                s.tube(8,6,ARCH,teal,[&](float v){return V(-14-24*v,6*v,d*7*v);},[](float v){return 4.56f*(1-v);});
            }
        }
    }
    V clouds(V p){
        V dir=unit(p-s.cam.f.p),sun=unit({-.186f,.019f,-1});
        float r=len(dir-sun),h=dir.y;
        float cirrus=grit(dir.x*7+t*.006f,dir.y*31);
        V sky=mix(V(311,206,109),V(77,139,159),S(-.088f,.219f,h+cirrus*.031f));
        float mist=S(.59f,.94f,cirrus);
        sky=mix(sky,V(247,170,96),mist*.56f);
        return sky+V(107,83,37)*bell(3.57f*r)+V(221,323,333)*S(.058f,.056f,r);
    }
    V atmospheric(V p,V c,float n){
        float z=-p.z;
        float h=p.y+104*tex(p.x*.0033f+t*.003f,p.y*.011f)-.099f*z;
        float f=min(.98f,.052f+z*.00021f+.39f*S(47,-411,h));
        V mist=mix(V(89,163,170),V(247,177,103),S(2100,3449,z));
        V sun=unit({-.186f,.019f,-1});
        mist=mix(mist,V(255,201,117),bell(len(unit(p-s.cam.f.p)-sun)*3.1f));
        return mix(c+n*V(48,35,21),mist,f);
    }
    void take(){
        Reed a(s,-1,{-226,6,22},151,27),b(s,0,{51,-2,0},172,37);
        Reed left(s,2,{-593,-93,-437},141,24),right(s,1,{436,-131,-337},147,23);
        Dancer hero(s,b,a,true),l(s,left,left,false),r(s,right,right,false);
        float pal=S(10,67,t),over=S(60,103,t),stand=S(101,141,t);
        V eye(94-225*pal+77*over,82+41*over,870-65*pal);
        V focus(-153+211*pal,68-64*over+21*stand-8*S(122,143,t)+81*g(t,36,15)+20*g(t,78,5),4);
        s.cam=View(s.W,s.H,focus+eye,focus,1.073f+.039f*pal-.036f*over);
        s.shadows(1472,{-261,553,-330},{-22,49,0},.63f);
        s.grid(14,17,WALL,white,1,1,[](float u,float v){return V(10231*u-5538,5711*v-3421,-4765);});
        peaks();temple({1310,-55,-1767});flight();
        for(auto q:{&a,&b,&left,&right})q->build();
        grove();hero.poseDancer();l.poseDancer();r.poseDancer();
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,c=d.c,r=refl(n,d.view),l=unit(s.light.f.p-p);
            auto m=d.mat;
            if(m==WALL)return clouds(p);
            if(m==GLINT)return pale*1.24f;
            if(m==LAMP)return V(182,151,83);
            float nd=pos(dot(n,l)),rim=1-dot(n,d.view);
            if(m==STONE||m==ARCH){
                float veins=grit(.021f*p.x+.013f*p.z,.0049f*p.y);
                return atmospheric(p,c*(.83f+.22f*veins),nd);
            }
            float high=pos(n.y),fill=pos(dot(n,unit({.49f,.45f,.67f})));
            float sh=soft(s,p+n*.81f,1.28f,1.35f),occ=1-.61f*contact(s,x,y,12);
            float gleam=p16(pos(dot(r,l)))*sh+.34f*p16(pos(r.y));
            float spec=.21f;
            if(m==WOOD){
                if(!s.control){
                    float q=tex(d.u*.281f,d.v*.008f)+.39f*tex(d.u*1.31f,d.v*.061f);
                    float stripe=S(.32f,.81f,q);
                    float pore=tex(d.u*.961f,d.v*.33f);
                    c=mix(c,leaf,stripe*.28f)*(.94f+.28f*q+.047f*pore);
                    c=mix(c,V(210,179,65),.48f*g(frac(d.v/172),.047f,.023f));
                    c*=1-.29f*sq(tex(d.u*.02f,d.v*.036f));
                    c=mix(c,V(161,170,60),.28f*sq(tex(d.u*.19f,d.v*.035f)));
                    c*=.93f+.31f*sn(.102f*d.u+.28f*tex(.06f*d.u,.012f*d.v));
                }
                spec=.56f;
            }
            if(m==PAPER&&!s.control)c*=.91f+.17f*grit(d.u*.56f,d.v*.028f);
            if(m==CLOTH||m==SILK){
                float u=d.u*.16f,v=d.v*.146f;
                float pattern=p8(cs(u+v)*sn(u-v));
                c=mix(c,trimColor(),pattern*.42f)*(.98f+.073f*tex(3*u,3*v));
                spec=m==CLOTH?.31f:.59f;
            }
            if(m==METAL||m==GEM)spec=1.08f;
            if(m==HAIR)c*=.84f+.24f*tex(d.u*.37f,d.v*.051f);
            V base=c*(V(.35f,.34f,.44f)+V(1.08f,.87f,.55f)*nd*sh+V(.57f,.53f,.48f)*fill+V(.25f,.23f,.17f)*high);
            base+=V(249,161,62)*sq(rim)*(.28f+.61f*sh*nd);
            base+=V(244,191,98)*spec*gleam;
            if(m==PAPER||m==FUR)base+=V(35,26,9);
            if(m==LEAF){
                base+=V(76,63,19)*pos(-dot(n,l));
                base+=V(45,46,13)*g(d.u,5.5f,.71f);
            }
            if(m==FACE)base+=c*.241f;
            if(m==BRASS)base+=V(22,8,0);
            return mix(base*occ,V(105,151,149),.61f*S(11,646,-p.z));
        });
        finish(s,.227f,179,.315f,1.24f,len(eye)-11,5.1f);
    }
    V trimColor(){return fibre;}
};
void take(Stage& s){Valley(s).take();}
}
