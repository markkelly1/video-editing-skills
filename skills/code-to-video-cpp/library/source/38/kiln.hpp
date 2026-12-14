#pragma once
#include "stag.hpp"
namespace casting{
struct Unmould {
    Stage& s;float t,p;
    Unmould(Stage& s):s(s),t(s.t),p(t/143){}
    void mantle(){
        Frame h=Stag{s}.head(t);
        s.grid(86,30,METAL,[&](float u,float v){
            float a=tau*u;
            V r=cubic(V(-21,-215,-64),{0,-139,-48},h({0,-83,-30}),h({0,-4,-11}),v);
            float rad=46+41*sq(1-v)+2*sn(18*a+v*3)+11*S(.74f,.0f,v);
            V pos=r+V(rad*sn(a),0,rad*cs(a)*1.11f);
            return Point(pos,mix(bronze,patina,.32f+.22f*sn(21*a+v*2)),a*58,v*189);
        },true);
        for(int i=0;i<41;i++){
            float a=tau*i/41;
            V root=h(V(44*sn(a),8,47*cs(a)-15)),tip=V(-28+118*sn(a),-177+31*sn(i*71),-73+138*cs(a));
            s.tube(26,9,METAL,i%3?bronze:patina,[&](float u){
                return cubic(root,h(V(49*sn(a),-62,63*cs(a))),tip+V(21,17,13),tip,u);
            },[](float u){return .16f+8.7f*sn(pi*u);});
        }
        for(int j=0;j<4;j++)s.tube(74,10,METAL,gold,[&](float u){
            return V(-19,-139+j*9,-41)+course(tau*u)*(93-6*j);
        },3.24f);
    }
    void furnace(){
        s.grid(3,3,WALL,bronze,1770,1200,[](float u,float v){return V(1770*u-885,1240*v-640,-368);});
        s.grid(2,2,STONE,soot,1690,1100,[](float u,float v){return V(1690*u-800,-189,1100*v-445);});
        for(int j=0;j<3;j++){
            float R=308+j*55;
            for(int i=0;i<31;i++){
                float a=(i+.5f*(j%2))*tau/31;
                s.grid(12,4,ARCH,[&](float u,float v){
                    float angle=a+u*tau/31;
                    float intensity=1-.44f*sq(2*v-1)-.21f*p4(2*u-1);
                    float d=62*sn(v*pi)*(.31f+.14f*sn(pi*u));
                    V p=V(-17,-39,-277+14*j+d)+polar(angle)*(R+55*v);
                    return Point(p,V(96,55,44)*(intensity*(.89f+.21f*noise(i,j))),u*51,v*54);
                });
            }
            s.tube(153,10,METAL,j==0?bronze:dark,[&](float u){return V(-17,-39,-242+14*j)+polar(u*tau)*R;},j==0?8.2f:5.1f);
        }
        for(int d:{-1,1}){
            for(int j=0;j<3;j++){
                float x=d*(384+42*j);
                s.box({x,0,-189},{23,500,57},dark,ARCH);
                for(int i=-7;i<=8;i++)s.egg({x,i*54.f,-131},{10,11,6},bronze,METAL,8,7);
            }
        }
    }
    void chips(){
        for(int j=0;j<233;j++){
            float u=noise(j,41),delay=51+24*u,age=pos(t-delay);
            if(age<=0||age>79)continue;
            V p0(randpm(j,5)*129,25+165*noise(j,3),noise(j,108)*166);
            V p=p0+V((p0.x*.03f+randpm(j,71)*5)*age,age*(8*randpm(j,67)+4)-.19f*age*age,age*(2.3f+3.1f*randpm(j,51)));
            float r=1+4.2f*noise(j,21);
            if(p.y<-189)continue;
            Local q(s,pose(p,.27f*age,j*.24f,.17f*age));
            s.egg({},{r,.61f*r,r*.81f},chalk,CLAY,6,4);
        }
    }
    V forge(float x,float y){
        float r=sqrtf(sq(x+17)+sq(y+39));
        float column=.014f*x+.84f*sn(y*.024f-t*.077f)+.71f*tex(.033f*x,.014f*y);
        float flame=grit(column,.009f*y-.082f*t);
        float heat=S(325,246,r)*S(245,24,y+96*flame);
        float core=heat*(.67f+.39f*flame);
        return V(30,11,22)+V(249,56,7)*S(361,233,r)*(.63f+.25f*flame)+V(287,201,42)*core;
    }
    void fog(){
        // Hot rolling air blooms only against the back wall. The white dust
        // front travels from under the broken jacket and settles after the toss.
        float amp=window(47,74,84,143,t);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;
            float X=(x-s.w*.5f)*848/s.w,Y=(s.h*.5f-y)*848/s.w;
            float d=abs(X);
            if(d>426||Y>226)continue;
            float h=Y+145-(t-56)*1.77f;
            float q=.021f*X+.76f*sn(h*.032f+.81f*tex(.023f*X,.011f*h));
            float steam=tex(q,.031f*h)+.31f*tex(2.31f*q,.046f*h);
            float density=(.5f+.29f*steam)*g(h,13,88)*g(d,127,123);
            density*=.12f+.44f*amp;
            s.color[i]=mix(s.color[i],V(209,170,139),density);
        }
    }
    void take(){
        s.cam=View(s.W,s.H,{-185+269*p,-36+64*p,1091+42*sn(p*pi)},{-14,51-24*window(13,49,53,71,t)+6*S(75,123,t),13},1.286f-.019f*sn(p*pi));
        s.shadows(1380,{-410,524,474},{0,24,27},.91f);
        Stag animal{s};mantle();animal.headCast();animal.crown();furnace();chips();
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,c=d.c,r=refl(n,d.view);
            if(d.mat==WALL)return forge(p.x,p.y);
            if(d.mat==GLINT)return {391,370,263};
            float oc=1-.72f*contact(s,x,y,24),sh=soft(s,p+n*1.41f,2,1.91f);
            float vign=1-dot(n,d.view);
            float warm=pos(dot(n,unit(V(.68f,-.54f,-.35f))));
            V L=unit(s.light.f.p-p);
            float cool=pos(dot(n,L));
            float oxide=grit(.094f*d.u,.073f*d.v),fleck=tex(.71f*d.u,.74f*d.v);
            if(d.mat==STONE){
                return V(37,19,27)*(1+.19f*oxide)+V(182,59,8)*g(abs(p.x),189,73)*S(55,-172,p.z);
            }
            if(d.mat==ARCH){
                float r=std::hypot(p.x+17,p.y+39);
                return (c*(.36f+.15f*oxide+.18f*fleck+.49f*cool)+V(223,51,13)*g(r,295,51))*oc;
            }
            if(d.mat==CLAY||d.mat==PAPER){
                float grain=1+.054f*oxide+.095f*fleck+.059f*tex(d.u*1.4f,d.v*1.41f);
                V wash=V(.46f,.43f,.48f)+V(.53f,.64f,.69f)*(cool*sh)+V(.49f,.22f,.07f)*warm;
                if(d.mat==PAPER)wash+=V(.099f,.083f,.061f);
                return (c*wash*grain+V(244,87,38)*sq(vign)*.69f)*oc;
            }
            float sky=p8(pos(dot(r,unit(V(-.7f,.63f,.31f)))))+.62f*p16(pos(r.y));
            float spark=p8(pos(dot(r,unit(V(.79f,.52f,.33f)))))+.74f*p8(pos(-r.y));
            if(d.mat==EYE)return (c+V(161,174,177)*p16(pos(r.y)))*oc;
            if(d.mat==GEM)return c*.79f;
            V pat=mix(c,patina,S(.24f,1.05f,oxide)*.88f);
            V shade=pat*(.31f+.12f*oxide+.076f*fleck+.64f*sh*cool+.21f*pos(-n.y));
            float strip=g(r.x,-.48f,.059f)*g(r.y,.5f,.47f);
            V env=V(78,184,214)*(sky+.58f*strip+sq(vign)*.44f)*(.45f+.54f*sh);
            env+=V(255,133,32)*(1.21f*spark+1.7f*p4(vign)+.38f*warm);
            return (shade+env*(1+.14f*oxide+.09f*fleck))*oc;
        });
        fog();finish(s,.31f,156,.38f,1.98f,1041,4.25f);
    }
};
void take(Stage& s){Unmould(s).take();}
}
