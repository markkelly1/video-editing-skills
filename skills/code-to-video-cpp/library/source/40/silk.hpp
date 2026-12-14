#pragma once
#include "bamboo.hpp"
namespace culm {
struct Dancer {
    Stage& s; Reed& stage; Reed& from;
    float t,k,jump,fall,spread,wobble,lean,drop,turn,hope,flight,reach,side,shock;
    bool hero;
    V red,folds,sash,pants,trim;
    Frame feet[2],body;
    Dancer(Stage& s,Reed& stage,Reed& from,bool main):s(s),stage(stage),from(from),t(s.t),hero(main){
        red=hero?poppy:stage.j%2?gold:sea;
        folds=hero?ruby:stage.j%2?rgb(0xca501f):teal;
        sash=hero?sea:stage.j%2?teal:ruby;
        pants=hero?rgb(0x861630):indigo;
        trim=hero?gold:pale;
        side=stage.j%2?-1.f:1.f;
        k=hero?t:t+stage.j*32;
        jump=hero?lin(20,53,t):1;
        flight=sn(pi*jump);
        reach=hero?window(3,14,16,23,t):0;
        fall=hero?g(t,58,5.5f):0;
        spread=stage.open;
        float a=pos(t-72);
        wobble=hero?spread*sn(.235f*a-.43f)*expf(-.035f*a):0;
        shock=hero?g(t,85,10):0;
        hope=hero?S(105,132,t):0;
        if(hero){
            lean=.06f*sn(.133f*t)-.34f*reach-.19f*flight-.24f*fall+.57f*wobble-.075f*hope;
            drop=44*reach+16*flight+42*fall+11*shock+5*cs(.19f*t);
            turn=.48f+.48f*flight-.4f*S(53,78,t)+.39f*wobble-.24f*hope;
        }else{
            lean=.32f*sn(k*.092f)+side*.22f;
            drop=12+10*sn(k*.111f);
            turn=.33f*side;
        }
    }
    void plant(){
        for(int i=0;i<2;i++){
            float d=i?1.f:-1.f;
            Frame f=stage.shoe(d);
            if(hero){
                if(t<20)f=from.shoe(d);
                else if(t<53){
                    Frame a=from.shoe(d);
                    float arc=4*jump*(1-jump);
                    V p=mix(a.p,f.p,jump)+V(d*52*flight,112*arc+18*flight*sn(3*jump+d),d*9*flight);
                    f=pose(p,0,.3f*flight,-.33f*d*flight);
                }
            }else if(d==side){
                float wave=.5f+.5f*sn(.074f*k);
                f=pose(f.p+V(d*(67+28*wave),52+73*wave,-27),0,.27f,d*.51f);
            }
            feet[i]=f.child(pose({},.38f*d+.16f*flight));
        }
        V center=(feet[0].p+feet[1].p)*.5f;
        if(!hero)center=feet[side<0?1:0].p;
        V root=center+V(hero?13*reach+12*flight+19*wobble+6*sn(.10f*k):5*side,-drop,-6-11*reach);
        float height=999;
        for(int i=0;i<2;i++){
            float d=i?1.f:-1.f;
            V a=feet[i](0,11,-4);
            V b=root+yaw(X*13*d,turn);
            float delta=sq(b.x-a.x)+sq(b.z-a.z);
            height=min(height,a.y+sqrtf(max(36.f,sq(111.f)-delta)));
        }
        root.y=height-max(1.f,drop);
        body=pose(root,turn,.067f+.18f*reach+.20f*fall+.15f*flight,lean);
    }
    // Gathered brocade follows a bone, with shaping and gathers along its length.
    template<class Radius>
    void sleeve(V a,V b,V color,Radius shape,float flutes,float wave,float sag=0,Material mat=CLOTH){
        V z=unit(b-a),x=unit(cross(z,abs(z.z)>.975f?Y:Z)),y=cross(x,z);
        float L=len(b-a);
        s.grid(hero?31:15,hero?25:12,mat,[&](float u,float v){
            float p=tau*u+hump(v)*.29f;
            float f=flutes?sn(flutes*p+wave*v+.4f*cs(13*v+2*p)):0;
            float r=shape(v)*(1+.072f*f);
            V q=mix(a,b,v)+(x*cs(p)+y*sn(p)*.89f)*r-Y*(sag*sq(sn(pi*v)));
            return Point(q,color*(1+.076f*f),u*48,v*L);
        },true);
    }
    static float hump(float v){return sn(v*pi);}
    void band(V a,V b,float r,V c,Material m=METAL){
        sleeve(a,b,c,[&](float v){return r+.67f*sn(pi*v);},0,0,0,m);
    }
    void legs(){
        for(int i=0;i<2;i++){
            float d=i?1.f:-1.f;
            Frame f=feet[i];
            V ankle=f(0,11,-4),hip=body.p+yaw(X*13*d,turn),line=ankle-hip;
            float r=len(line);
            V along=unit(line),ahead=unit(yaw(V(.67f*d,0,1),turn*.44f));
            V flex=unit(ahead-along*dot(ahead,along));
            float a=(sq(57.f)-sq(56.f)+sq(r))/max(1.f,2*r);
            V knee=hip+along*a+flex*sqrtf(max(1.f,sq(57.f)-a*a));
            V thigh=unit(knee-hip),shin=unit(ankle-knee);
            sleeve(hip-thigh*6,knee+thigh*5,pants,[](float v){
                return 10.47f+4.7f*sn(pi*v)+2.8f*g(v,.71f,.16f)-3.5f*v;
            },8,1.11f,2.1f);
            s.egg(knee,{10,10,10},pants,CLOTH,17,11);
            sleeve(knee-shin*3,ankle,pants,[](float v){
                return 9+3*sn(pi*v)+1.09f*sn(4*v*pi)-2*v;
            },7,1.51f);
            band(ankle-shin*24,ankle+shin*5,7.7f,folds,CLOTH);
            for(int j=0;j<3;j++)band(ankle-shin*(20-6*j),ankle-shin*(18-6*j),8.3f,j?trim:sash);
            band(knee-shin*4,knee+shin*2,10.31f,red,CLOTH);
            Local boot(s,f);
            // Curled shoes sit on opposite thicknesses of the split rim.
            auto last=[](float a,float u){
                float r=spow(sn(pi*u),.47f);
                return V(8.7f*r*cs(a),5.1f+4.6f*r*sn(a)+9*p8(u)+4*g(u,.24f,.13f),-14+37*u);
            };
            s.grid(19,19,SILK,red,42,37,[&](float a,float u){return last(tau*a,u);},true);
            s.egg({0,2,3},{8,2,15},coal,CLOTH,19,9);
            for(float e:{-1.f,1.f})s.tube(14,6,METAL,trim,[&](float u){return last(e>0?-.37f:pi+.37f,u);},.95f);
            s.egg({0,13,22},{3,3,3},trim,METAL,11,7);
        }
    }
    void jacket(){
        auto cloth=[](float p,float v){
            float r=17+8.7f*g(v,.81f,.23f)+3.41f*g(v,.18f,.17f)-6*S(.87f,1,v);
            float f=sin(7*p+4*v)+.46f*sn(5*p-21*v);
            return V((r+f)*sn(p),-8+74*v,(r*.72f+.43f*f)*cs(p));
        };
        s.grid(47,39,CLOTH,[&](float u,float v){
            return Point(cloth(u*tau,v),mix(folds,red,S(.02f,.71f,v)),u*147,v*74);
        },true);
        // Silk crossing bands and raised knot buttons over the chest.
        auto clasp=[&](float u){return cloth(-.54f+1.48f*u,.999f-.57f*u)+Z*1.16f;};
        s.tube(28,8,SILK,folds,clasp,4);
        s.tube(28,6,METAL,trim,[&](float u){return clasp(u)+Z*3.7f;},1.18f);
        for(int i=0;i<4;i++)s.egg(clasp(.21f+.196f*i)+V(-5,-2,3),{2.74f,2,2.4f},trim,METAL,9,6);
        s.egg({0,62,0},{21,7,14},red,CLOTH,27,11);
        band({0,57},{0,76},10,skin,FACE);
        band({0,63},{0,69},13,folds,SILK);
        band({0,68},{0,70},13.1f,trim);
        auto sashbody=[](float u,float v){
            return V((20+v)*sn(u*tau),7+17*v+3*sn(u*tau+.27f),(15+v)*cs(u*tau));
        };
        s.grid(43,11,SILK,sash,121,17,sashbody,true);
        for(float d:{0.f,1.f})s.tube(45,6,METAL,trim,[&](float u){return sashbody(u,d);},1.7f,Y);
        s.egg({0,16,17},{11,9,3},trim,METAL,21,11);
        s.egg({0,16,20},{5,6,2},teal,GEM,14,9);
        for(float d:{-1.f,1.f}){
            auto pleat=[&](float u,float v){
                float a=(.04f+2.93f*u)*d;
                float h=53+19*sn(pi*u)+7*sn(5*u);
                float r=19+v*(18+15*spread+6*sn(t*.167f+u*8))+3*sn(24*u+v*1.9f);
                return V(r*sn(a)-v*flight*23,9-h*v+6*v*sn(7*u),r*.68f*cs(a)-21*v);
            };
            s.grid(36,13,CLOTH,[&](float u,float v){
                return Point(pleat(u,v),mix(red,folds,.5f+.38f*sn(u*27)),u*76,v*62);
            });
            s.tube(31,6,SILK,trim,[&](float u){return pleat(u,1);},1.26f);
            s.tube(20,6,METAL,trim,[&](float u){return pleat(0,u);},1.31f);
        }
    }
    void hand(V p,V f,float d,float lift){
        V dir=unit(f),n=unit(cross(dir,Z)),front=unit(cross(n,dir));
        V q=p+dir*8;
        s.egg(q,{9,5,3.6f},skin,FACE,14,9,Frame{{},dir,n,front});
        for(int i=-2;i<2;i++){
            float a=(i+.5f)*1.93f,h=8.6f-abs(a)+1.7f;
            V start=q+dir*6+n*a,end=start+dir*h+n*(a*.89f+lift*d*2.1f)+front*1.38f;
            s.tube(8,6,FACE,skin,[&](float u){return cubic(start,start+dir*4,end-front*2-dir*2,end,u);},[](float u){return 1.38f-u*.61f;});
            s.egg(end,{.88f,.94f,.84f},skin,FACE,7,5);
        }
        s.tube(9,6,FACE,skin,[&](float u){return q+dir*6*u+front*5*sn(u*pi*.53f)+n*d*(3+3*u);},
        [](float u){return 2.13f-u*.79f;});
    }
    void arms(){
        for(float d:{-1.f,1.f}){
            V sh(22*d,54);
            float angle,elbow,wind;
            if(hero){
                angle=.016f+d*.22f*sn(t*.091f)-.92f*reach+d*.73f*flight-.37f*fall+.77f*shock+d*wobble*1.28f+.73f*hope;
                elbow=.26f+reach*.64f+flight*.27f+.51f*shock-.11f*hope;
                wind=.13f+.45f*flight-.69f*d*reach+.22f*d*shock;
            }else{
                angle=d*side*.83f+.43f*sn(k*.077f);elbow=.17f+.4f*sn(k*.081f);wind=.13f;
            }
            auto ray=[&](float a,float w){return unit(V(d*cs(a),sn(a),w));};
            V side=ray(angle-elbow*.5f,wind-.31f),e=sh+side*42;
            V fore=ray(angle+elbow*.68f,wind+.23f),p=e+fore*39;
            s.egg(sh,{12,13,13},red,CLOTH,21,11);
            s.egg(sh+V(0,6,1),{13,8,13},folds,SILK,19,10);
            for(int i=0;i<7;i++){
                float angle=-1.41f+i*.52f;
                V bead=sh+V(d*11*sn(angle),8,12*cs(angle));
                s.egg(bead,{1.27f,1.28f,1.27f},trim,METAL,8,6);
            }
            sleeve(sh-side*5,e+side*5,red,[](float u){return 11+3.4f*sn(pi*u)+3.25f*sq(u);},7,1.14f,2.27f);
            s.egg(e,{11,11,11},folds,CLOTH,14,8);
            sleeve(e-fore*7,p-fore*2,red,[](float u){return 11+6*sn(u*pi)+4*g(u,.28f,.18f)-4*u;},9,2.3f,4);
            band(e-fore*2,e+fore*3,13.3f,sash,SILK);
            band(p-fore*13,p,8.7f,folds,SILK);
            for(float a:{1.f,12.f})band(p-fore*(a+1.23f),p-fore*a,8.98f,trim);
            hand(p,ray(angle+elbow*.79f-.34f+.31f*hope,wind+.26f),d,hope);
        }
    }
    void streamer(){
        for(float d:{-1.f,1.f}){
            V p=body({d*17,17,-11});
            float l=(hero?148:88)*(1+.22f*d)+46*flight;
            auto fly=[&](float u,float v){
                float h=14*sn(k*.21f-8.36f*u+d*1.77f)+12*sn(13*u-.14f*k+d);
                float a=1.52f*sn(7*u-k*.139f+d*2);
                V q=p+V(-l*u,(-56+31*d+32*flight)*u+sn(u*pi)*(37+26*d)+h*u,-15-u*(35+19*cs(9*u)));
                return q+V(1.8f*sn(a),cs(a),sn(a))*((v-.5f)*(15+5*d));
            };
            s.grid(57,5,SILK,d>0?sash:pale,l,22,fly);
            if(hero)for(float a:{0.f,1.f})s.tube(48,5,METAL,trim,[&](float u){return fly(u,a);},.84f);
        }
    }
    void portrait(){
        float tilt=.036f+.37f*shock+.28f*flight+.16f*reach-.23f*hope;
        float glance=hero?.43f*window(0,13,43,63,t)-.32f*hope:.26f*sn(.054f*k);
        Local f(s,pose({0,87,1},glance,tilt,-.51f*lean+.12f*sn(k*.126f)));
        auto head=[](float a,float b){
            float h=cosf(b),y=21*sn(b),q=1-.21f*S(-2,-21,y);
            return V(17*sn(a)*h*q,y,17*cs(a)*h+2*S(8,-18,y));
        };
        s.grid(38,27,FACE,[&](float u,float v){
            V p=head(tau*u,(v-.5f)*pi);
            float c=cs(tau*u);
            return Point(p,mix(skin,blush,.7f*g(abs(p.x),11,4.1f)*g(p.y,-6,3.1f)*pos(c)),u*108,v*66);
        },true);
        float blink=1-.93f*(g(k,16,1.9f)+g(k,59,1.51f)+g(k,100,1.73f));
        for(float d:{-1.f,1.f}){
            V a(16*d,-2,0);
            s.egg(a,{3.11f,5,3.5f},blush,FACE,11,9);
            s.egg(a-Y*4+Z*2,{2.3f,2.4f,2.1f},trim,METAL,11,7);
            V b=a+V(d*2.29f+2*sn(.28f*k),-14,3);
            s.stick(a-Y*4+Z*2,b,.75f,trim,METAL,6);
            s.egg(b,{1.96f,4,1.97f},sash,GEM,10,7);

            auto eye=[&](float q,float h){
                float x=7.1f+4.9f*q;
                float y=.57f*q-1.17f+(h+.09f)*3.17f*blink*sqrtf(pos(1-q*q));
                float z=sqrtf(pos(289-x*x-sq(y*.77f)))+2.27f;
                return V(x*d,y,z);
            };
            s.grid(17,8,EYE,pale,9,7,[&](float u,float v){return eye(u*2-1,v*2-1);});
            V dot=eye((.24f*flight-.13f*hope)*d,-.14f)+Z*.21f;
            s.egg(dot,{2.57f,3.13f*blink,1.17f},coal,IRIS,19,12);
            s.egg(dot+V(.74f,blink,1.1f),{.81f,.87f*blink,.87f},pale,GLINT,8,6);
            s.tube(19,7,LASH,coal,[&](float u){return eye(u*2-1,1)+V(d*p8(u)*1.87f,p8(u)*1.57f,.14f);},
                [](float u){return .36f+.82f*sn(pi*u);});
            s.tube(19,7,LASH,coal,[&](float u){
                float a=d*(.19f+.57f*u);
                float v=.223f+.093f*sn(pi*u)+.133f*shock-.047f*u;
                return head(a,v)+Z*1.2f;
            },[](float u){return .5f+.72f*sn(pi*u);});
        }
        {
            s.egg({0,-4,18.4f},{1.52f,2.32f,1.66f},skin,FACE,13,9);
            s.tube(17,7,LIPS,ruby,[&](float u){
                float h=-10+1.61f*sq(u*2-1)*(.37f+hope);
                return V(8*u-4,h,16.61f-.64f*sq(2*u-1));
            },[&](float u){return (.78f+1.31f*shock)*sn(pi*u)+.27f;});
            s.egg({0,7,16.7f},{1.24f,2.31f,1.3f},ruby,GEM,11,7);
        }
        s.grid(37,22,HAIR,coal,106,67,[&](float u,float v){
            float a=tau*u,h=.74f*cs(a)-.19f-.27f*sn(3*a)*g(cs(a),1,.42f);
            V p=head(a,mix(1.57f,h,v));
            return p*1.18f+V(0,1.13f,-1.62f);
        },true);
        s.egg({0,12,-11},{18,14,14},coal,HAIR,29,15);
        s.egg({2,24,-9},{13.57f,12,11.5f},coal,HAIR,27,18);
        s.tube(41,8,SILK,red,[&](float u){return V(2,23,-9)+course(tau*u)*13;},2.72f,Y);
        for(float d:{-1.f,1.f}){
            V end(23*d,33,1);
            s.stick({-8*d,18,-8},end,1.32f,trim,METAL,9);
            for(int k=0;k<5;k++)s.egg(end+polar(k*tau*.2f)*3.2f,{2.75f,2.51f,2.78f},red,SILK,9,6);
            s.egg(end+Z*2,{2.23f,2.16f,2.23f},trim,METAL,9,6);
            s.tube(23,8,HAIR,coal,[&](float u){
                return cubic(V(14*d,14,5),{24*d,5,7},{10*d,-9,13},{d*(18+3*cs(t*.24f)),-13,9},u);
            },[](float u){return 3.86f-3.67f*u;});
        }
    }
    void poseDancer(){
        plant();legs();
        {
            Local torso(s,body);
            jacket();arms();portrait();
        }
        streamer();
    }
};
}
