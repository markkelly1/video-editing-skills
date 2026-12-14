#pragma once
#include "tailor.hpp"
namespace paw{
using namespace tailor;
constexpr V cotton=rgb(0xfdfaf3),cream=rgb(0xfffefc),fog=rgb(0xdbdfe3),cool=rgb(0xbbc2c9),
           pewter=rgb(0x6f777d),slate=rgb(0x33424d),coal=rgb(0x1d303d);
struct Paw{
    float side,frame,press,impulse;
    Frame hand,mark;
    Paw(float d,float t,V centre,float spring,float leap):side(d){
        frame=d<0?73:77;
        press=S(frame-4,frame+1,t);
        impulse=g(t,frame+2,5);
        mark=pose({d*105, d<0?-57.f:-68.f,110},0,0,-d*.246f);
        float arrive=S(frame-18,frame,t);
        V p=centre+V(d*(63+21*spring),-154+leap*(62+9*d),51+67*spring);
        p=mix(p,mark.p-Z*2,arrive)-Y*29*g(t,frame-4,3)*(1-arrive);
        float retreat=S(frame+5,frame+26,t);
        p+=V(-d*29,-101,-153)*retreat;
        // Keep the advancing pads on the back of the sheet as they clear
        // the lip. At full pressure, the soft digits travel with the paper.
        p.z=min(p.z,94+10*press+6*impulse);
        hand=pose(p,-d*.24f*(1-arrive),.31f*(1-arrive)+.26f*retreat,-d*(.23f+.34f*leap*(1-arrive)));
    }
    struct Pad{V p;float angle;V size;};
    Pad pad(int j)const{
        if(!j)return {{0,-14,0},0,{29,20,11}};
        float h=(j-2.5f)/1.5f;
        return {{h*37,29-18*h*h,0},-.36f*h,{10.31f,15.8f,9.7f}};
    }
    float radius(float x,float y,int j)const{
        Pad a=pad(j);
        V p=roll(V(x,y)-a.p,-a.angle);
        float u=p.x/a.size.x,v=p.y/a.size.y;
        if(!j){
            u*=1.f+.24f*v;
            v+=.17f*cs(7*u)*S(-.11f,-.87f,v);
        }
        return sqrt(sq(u)+sq(v));
    }
    void draw(Stage&s){
        Local l(s,hand);
        s.egg({0,-6,-27},{43,41,18},cotton,FUR,24,16);
        for(int j=0;j<5;j++){
            auto [p,a,r]=pad(j);
            Frame f=pose({},0,0,a);
            if(j){
                s.egg(p-Z*21,{13,19,13},cotton,FUR,19,10,f);
                V q=p+f.y*15-Z*19;
                lace(s,12,CREAM,cream,[&](float u){return q+f.y*(9*u)+Z*(8*u*u);},2.71f);
            }
            s.egg(p-Z*3,r,fog,SKIN,24,11,f);
        }
    }
};
struct Chase{
    Stage&s;
    float t,launch,leap,spring,snap,land,search,perch;
    Frame skull;
    V head,bug,body;
    Chase(Stage&s):s(s),t(s.t),launch(S(39,57,t)),leap(window(38,58,61,80,t)),spring(window(33,57,74,94,t)),snap(g(t,66,5)),land(S(59,78,t)),search(S(89,137,t)),perch(S(105,118,t)){
        bug=fly(t);
        head={-87+127*S(3,37,t)-48*launch+19*search,92-49*g(t,37,6)+101*leap-25*g(t,80,6)+8*search,-165+160*spring+89*S(75,104,t)};
        head.y+=4*sn(.19f*t);
        float yaw=clamp(.0041f*(bug.x-head.x),-.61f,.61f);
        float tilt=clamp(.0028f*(head.y-bug.y),-.39f,.54f)+.131f*land;
        skull=pose(head,yaw*(1-.74f*search),mix(tilt,-.13f+.17f*g(t,129,4.3f),perch),.21f*sn(.092f*t)-.19f*search);
        bug=mix(bug,skull(-3,16+3*sn(t*.31f),117),perch);
        body=head+V(-20,-128,-127);
    }
    V fly(float q){
        V a=cubic(V(360,105,94),V(107,163,77),V(161,19,127),V(-118,142,96),S(0,34,q));
        a=mix(a,cubic(V(-118,142,96),V(-203,267,131),V(2,264,91),V(89,169,182),S(34,63,q)),S(33,38,q));
        a=mix(a,cubic(V(89,169,182),V(192,113,172),V(240,22,165),V(121,37,156),S(62,89,q)),S(61,65,q));
        a=mix(a,cubic(V(121,37,156),V(71,10,171),V(-122,62,148),V(55,110,139),S(88,119,q)),S(87,91,q));
        a=mix(a,V(192,109,158),S(120,143,q));
        return a+V(6*sn(q*.57f),9*sn(.49f*q),6*cs(.42f*q));
    }
    void insect(){
        V travel=unit(fly(t+2.3f)-fly(t-2.3f));
        travel=unit(mix(travel,V(.9f,.01f,.43f),perch));
        Frame f=lateral(bug,travel,unit(V(.072f,1,.38f)));
        Local l(s,f);
        s.egg({-6,-1,0},{8,6,5.4f},slate,MATTE,18,12);
        s.egg({2,0,0},{5.9f,6.4f,6.2f},pewter,MATTE,15,10);
        for(float d:{-1.f,1.f}){
            s.egg({6,2,d*3.5f},{4.4f,5.1f,3.9f},coal,EYE,14,9);
            s.egg({8,4,d*6.6f},{1.3f,1.3f,1.3f},cream,GLINT,7,4);
            float angle=.96f+.41f*sn(t*2.51f)*(1-perch)-.45f*perch;
            auto wing=[&](float u,float v){
                float w=pos(sn(pi*u)),a=angle+.52f*(v-.5f)*sqrt(w);
                return V(-17*u+6*(v-.5f)*w,3+14*sn(a)*u+3*w,d*(4+18*cs(a)*u));
            };
            s.grid(25,10,FEATHER,fog,24,9,wing);
            for(float h:{0.f,1.f,.4f})s.tube(15,5,MATTE,pewter,[&](float u){return wing(u,h);},.49f);
            for(int i=0;i<3;i++){
                V q(-3+4.f*i,-4,3*d);
                s.tube(10,5,MATTE,coal,[&](float u){return cubic(q,q+V(-3,-4,4*d),q+V(-7,-3,5*d),q+V(-6+3*i,-8,8*d),u);},.69f);
            }
        }
    }
    void ear(float d){
        float springBack=g(t,47,7)-.6f*g(t,70,6)+.71f*g(t,80,5)-.45f*g(t,89,4);
        float bend=.36f+.46f*(d<0)+.37f*springBack+.11f*sn(t*.17f+d);
        auto form=[&](float u,float v){
            float x=2*u-1,flare=1-v*v;
            float roll=bend*S(.26f,.97f,v);
            V p=V(d*(51+37*v+x*36*flare),32+88*v,14-27*v);
            p.y-=49*roll*v;p.z+=76*roll*v;
            p.z+=18*sq(x)*flare+9*sn(pi*v);
            return p;
        };
        s.grid(31,31,SKIN,[&](float u,float v){
            float k=sat(5*min(u,1-u)*sn(pi*v));
            return Point(form(u,v),mix(cotton,fog,k),u*72,v*92);
        });
        for(float e:{0.f,1.f}){
            s.tube(21,8,FUR,cream,[&](float u){return form(e,u);},[&](float u){return 8-6*u;});
            for(int i=0;i<8;i++){
                float a=(i+.3f)/9;
                V p=form(e,a);
                lace(s,8,FUR,cotton,[&](float u){return p+V(d*(5+(e-.5f)*5*sn(i*7))*u,(8+5*sn(i*3.7f))*u,4*u*u);},2.77f,5);
            }
        }
        lace(s,17,SKIN,cream,[&](float u){return form(.72f+.06f*sn(pi*u),.1f+.63f*u)+Z*2;},2.f);
    }
    void eye(float d){
        float blink=sat(g(t,39,2.6f)+g(t,75,3.4f)+g(t,104,2.04f)+g(t,128,2.36f));
        V centre(32*d,12,64);
        V q=unit(skull.inverse(bug)-centre);
        V pupil=V(16.8f*q.x,14.3f*q.y,0);
        auto rim=[&](float u,float v){
            float x=(2*u-1)*18,h=powf(pos(sn(pi*u)),.59f);
            float y=3*(u-.5f)+(v*28-12)*h*(1-blink)-4*blink*h;
            float z=6+9*h-.019f*sq(y)-6*u;
            return centre+V(d*x,y,z);
        };
        s.grid(44,21,EYE,[&](float u,float v){
            V p=rim(u,v)-centre;
            float dist=len(V(p.x,p.y)-pupil);
            V c=mix(coal,pewter,S(6,12,dist));c=mix(c,cream,S(11,12.1f,dist));
            return Point(centre+p,c,p.x,p.y);
        });
        if(blink<.47f){
            V gl=pupil+V(-3,3,0);float u=sat(.5f+d*gl.x/36.f);
            V p=rim(u,sat((gl.y+12)/28));
            s.egg(p+Z*1.1f,{2.73f,2.73f,1.4f},cream,GLINT,10,6);
        }
        for(float e:{0.f,1.f}){
            s.tube(25,6,SKIN,pewter,[&](float u){return rim(u,e)+Z;},1.33f);
            s.tube(26,8,FUR,cotton,[&](float u){return rim(u,e)+Y*(e?6:-6);},[&](float u){return 1+5*sn(pi*u);});
        }
        for(int i=0;i<7;i++){
            V p=centre+V(d*(-18+i*4),19+4*sn(pi*i/7)+4*launch,8-2*i);
            lace(s,13,FUR,cream,[&](float u){return p+V(d*(24+7*sn(i))*u,10*sn(pi*u)-8*sq(u)+5*sn(i*4),4*sn(3*u));},5.71f);
        }
    }
    void animal(){
        Local l(s,skull);
        s.grid(86,51,FUR,cotton,482,238,[&](float u,float v){
            float a=u*tau,b=(v-.5f)*pi,w=cs(b);
            return V(81*w*sn(a)*(1+.077f*sn(a*6)),74*sn(b),74*w*cs(a)-9);
        },true);
        s.egg({0,-19,21},{78,55,45},cotton,FUR,35,23);
        for(float d:{1.f,-1.f}){
            ear(d);eye(d);
            // Chisel-shaped locks meet at the near cheek, the fringe and the beard.
            for(int j=0;j<4;j++)for(int i=0;i<12;i++){
                float a=i/12.f,dir=d*(1+.14f*sn(i+j));
                V p=d*X*(43+17*j*.42f)+V(0,44-88*a,51-11*j);
                V q=p+V((27+14*noise(i,j))*dir,10-43*a-6*j+9*sn(i*2),13-20*a);
                strip(s,9,5,cotton,FUR,Z,.59f,[&](float u){
                    return Strip{mix(p,q,u)+V(2*d,7,8)*sn(pi*u),(10-1.1f*j)*powf(pos(1-u),.66f)};
                });
            }
        }
        for(int i=0;i<27;i++){
            float h=2*i/26.f-1;
            V p(53*h,47-11*h*h,39-19*h*h);
            V q(66*h+7,82-31*sq(h)+13*noise(i),35+12*sn(7*h));
            lace(s,14,FUR,cotton,[&](float u){return mix(p,q,u)+V(6,2,12)*sn(pi*u);},7.f,7);
        }
        float jaw=window(41,57,62,69,t)+.51f*window(81,88,99,117,t);
        V hinge(0,-42,26),lower(0,-53-26*jaw,67-7*jaw);
        s.egg(lower,{39,17,42},cotton,FUR,29,17);
        s.egg(lower+V(0,12+11*jaw,7),{36,8+15*jaw,31},pewter,MATTE,29,17);
        s.egg(lower+V(0,8,20),{20,9,24+12*jaw},fog,SKIN,23,15);
        for(float d:{1.f,-1.f}){
            s.egg({d*20,-24,69},{31,27,41},cream,FUR,31,19);
            for(int i=0;i<16;i++){
                float v=i/15.f;
                V p(d*(18+22*sn(i*3.31f)),-27-10*v,91-8*cs(i*2.1f));
                V q(d*(48+9*sn(3.17f*i+1)),-45-11*noise(i),86+11*sn(8*v));
                lace(s,11,FUR,cotton,[&](float u){return mix(p,q,u)+V(12*d,5,12)*sn(pi*u);},4.81f,6);
            }
            for(int j=0;j<5;j++)lace(s,13,FUR,fog,[&](float u){
                return V(d*(26+53*u),-27-j*4+9*sn(pi*u)-7*sq(u),101-8*u);
            },.91f,5);
        }
        s.grid(45,28,IRIS,[&](float u,float v){
            float a=tau*u,q=(v-.5f)*pi;
            float y=sn(q),x=cs(q)*sn(a),z=cs(q)*cs(a);
            return Point({x*23*(1+.21f*y),-8+16*y,108+z*14},mix(pewter,slate,.49f-.34f*y),67*u,45*v);
        },true);
        for(float d:{1.f,-1.f})s.egg({d*12,-8,119},{5,3.72f,2.3f},coal,MATTE,14,7,pose({},0,0,-.37f*d));
    }
    void vault(){
        s.grid(118,29,WALL,cream,1290,810,[&](float u,float v){
            float x=1530*u-765;
            return V(x,668*v-166,-437+.00045f*x*x+5*sn(x*.057f));
        });
        for(int i=0;i<3;i++)s.tube(119,9,FUR,cotton,[&](float u){
            float a=pi*(u*1.42f-.21f),r=436+23*i;
            return V(r*cs(a),r*sn(a)-49,-296);
        },i==1?6:11);
        s.egg(body,{96,143,131},cotton,FUR,33,19);
        for(int j=0;j<4;j++)for(int i=-10;i<=10;i++){
            float h=i/10.f+.041f*randpm(j,i);
            V p=body+V(76*h,67-26*j+12*randpm(i,j),118*sqrt(pos(1-.64f*sq(h)))-11);
            V q=p+V(29*h+11*sn(4*h+j),-42+16*sn(i*1.71f+j),14*cs(h*2)+6*sn(i*17+j));
            strip(s,8,5,cotton,FUR,Z,.62f,[&](float u){
                return Strip{mix(p,q,u)+V(8*sn(i),4,15)*sn(pi*u),13*powf(pos(1-u),.73f)};
            });
        }
        s.tube(54,9,CREAM,fog,[&](float u){
            return head+V(69*sn(u*tau),-76,57*cs(u*tau)-38);
        },9);
    }
    void screen(){
        Paw feet[2]={{-1,t,head,spring,leap},{1,t,head,spring,leap}};
        for(auto&p:feet){
            p.draw(s);
            float d=p.side;
            V a=body+V(56*d,25,36),tip=p.hand(0,-21,-32);
            V elbow=mix(a,tip,.39f)+V(18*d,-51,-27);
            strip(s,38,18,cotton,FUR,Y,.9f,[&](float u){
                V q=cubic(a,elbow,elbow+Z*43,tip,u);
                return Strip{q,37-7*sn(pi*u)};
            });
            for(int j=0;j<9;j++){
                V b=mix(elbow,a,.23f)+V(7*sn(j),-2*j,21*cs(j));
                lace(s,12,FUR,cream,[&](float u){return b+V(d*31*u,-17*u+7*sn(pi*u),11*sn(3*u));},7.3f);
            }
        }
        auto sheet=[&](float x,float y,bool detail){
            float z=110+1.13f*sn(x*.022f)*cs(y*.037f);
            for(auto& p:feet){
                V q=p.mark.inverse(V(x,y,110));
                float r=sqrt(sq(q.x)+sq(q.y));
                float age=t-p.frame;
                float pulse=age<0?0:sn(age*.61f)*expf(-.101f*age);
                float sag=3*p.press+10*p.impulse+5*pulse;
                z+=sag*bell(r/84);
                y-=p.impulse*7*g(q.x,0,101);
                z+=2.6f*sn(.14f*r-.51f*age)*S(-1,3,age)*S(26,8,age)*g(r,7*age,51);
                if(detail&&p.press>0&&!s.control&&r<80){
                    float pad=0,rim=0,compression=0;
                    for(int i=0;i<5;i++){
                        float rho=p.radius(q.x,q.y,i);
                        float h=max(0.f,1-rho*rho);
                        float stretch= i?1:1.17f;
                        pad=max(pad,(5.26f*sqrt(h)+3.52f*S(1,.32f,rho))*stretch);
                        rim=max(rim,2.54f*g(rho,1.19f,i?.207f:.14f));
                        compression=max(compression,2.87f*g(rho,.95f,i?.17f:.13f));
                    }
                    z+=(pad+rim-compression)*p.press*(1+.32f*p.impulse);
                }
            }
            return V(x,y,z);
        };
        s.grid(461,127,SCREEN,[&](float u,float v){
            float x=703*(u-.5f),y=-226*v;
            return Point(sheet(x,y,true),cream,x,y);
        });
        for(float y:{0.f,-7.f})s.tube(121,6,CREAM,cotton,[&](float u){return sheet(703*(u-.5f),y,false);},y?1.12f:2.78f);
    }
    V light(Surface a){
        auto [p,n,c,v,u,w,m]=a;
        V L=unit(s.light.f.p-p);
        float bright=dot(n,L),f=pos(bright),vis=s.pcf(p,n,.84f,2.71f);
        V uv=s.light.screen(p);
        float near=min(min(uv.x,s.LS-uv.x),min(uv.y,s.LS-uv.y));
        vis=mix(1.f,vis,S(8,62,near));
        float edge=1-pos(dot(n,v));
        if(m==GLINT)return white*280;
        if(m==IRIS||m==MATTE||m==EYE){
            float spec=powf(pos(dot(n,unit(v+L))),11.f);
            return c*(.62f+.48f*f)+V(53,52,52)*spec;
        }
        if(m==WALL)return V(245,244,240)+white*(11*bright);
        // Both strokes of a blind die. Face planes stay near white. A cool
        // compression trough and a warm burnished lip describe the outline.
        float cast=(1-vis)*S(.27f,.51f,f);
        V shadow=V(54,49,42)*(S(.33f,-.66f,bright)+.85f*cast);
        float ridge=dot(unit(V(-.76f,.47f,.18f)),n);
        V out=mix(c,cream,.17f)*.92f+V(29,26,23)*f-shadow;
        out+=white*(17*sq(edge)*ridge-5*edge);
        if(m==SCREEN){
            out=V(225,223,217)+V(46,43,41)*bright-V(56,51,45)*(cast+S(-.23f,-.89f,bright));
        }
        if(m==FEATHER)out*=.83f;
        return out+white*2.3f*wash(u*.6f,w*.87f);
    }
    void expose(){
        float read=S(54,79,t);
        s.cam=View(s.W,s.H,{-164+213*read,92+69*leap-43*read,807-53*read},{-22+32*read,76+91*leap-52*read,17},1.194f-.116f*read);
        s.shadows(1376,{-644,436,287},{-8,26,82},.97f);
        s.def=cream;
        vault();animal();screen();insect();
        s.proof([&](Surface a,int,int){return light(a);});
        vector<V> shortPass=s.blur(s.color,1,1),longPass=s.blur(s.color,max(2,s.w/137),2);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;
            float ridge=luma(s.color[i]-longPass[i]);
            float clampTone=clamp(ridge,-26.f,16.f);
            float tooth=randpm(x,y)+.81f*wash(.44f*x,.74f*y);
            s.color[i]=mix(s.color[i],shortPass[i],.29f)+white*(tooth*2.31f+.56f*clampTone)-V(122,111,97)*s.contact(x,y,.77f)*S(0,.046f,min(min(x,s.w-x),min(y,s.h-y))/float(s.w));
        }
    }
};
void run(Stage&s){Chase c(s);c.expose();}
}
