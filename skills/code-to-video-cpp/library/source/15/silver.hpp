#pragma once
#include "player.hpp"
namespace silver{
inline V grey(float v){return white*v;}
const V hide=grey(36),suit=grey(63),rim=grey(186),boot=grey(24),ivory=grey(231),coal=grey(10),basket=grey(122);
struct Scene{
    Stage& s;float t,pull,scream,reveal;V other;
    Scene(Stage& st):s(st),t(s.t){
        pull=S(18,99,t);scream=window(20,41,89,119,t);reveal=S(86,135,t);
        other={-1930+29.7f*t,0,920};
    }
    void rimline(V p,float r,float w,V c,Material m,int count=51,float tilt=0){
        s.tube(count,7,m,c,[&](float u){return p+V(cs(tau*u)*r,sn(tau*u)*r,tilt*cs(tau*u));},w);
    }
    void wheel(V p,bool racer,float speed){
        float tire=racer?51:17,r=p.y-tire;
        rimline(p,r,tire,boot,MATTE,67);
        for(float d:{-1.f,1.f}){
            rimline(p+Z*(tire*.83f*d),r*.974f,3,grey(141),MATTE);
            rimline(p+Z*(tire*.55f*d),r-tire*.84f,9,rim,STEEL);
            s.stick(p,p+Z*(81*d),racer?64:21,rim,STEEL,17);
            s.egg(p+Z*(81*d),{22,22,12},ivory,STEEL,10,7);
        }
        // Thin spokes only cover a fraction of a shutter interval on the turn.
        for(int k=0;k<27;k++){
            float a=tau*k/27-speed/p.y,d=(k%2)?-1:1;
            s.stick(p+Z*(d*33),p+V(cs(a)*(r-tire*.73f),sn(a)*(r-tire*.73f)),2.5f,grey(98+24*cs(a*5)),MATTE,4);
        }
        if(racer){
            for(float d:{-1.f,1.f})rimline(p+Z*(d*70),89,12,ivory,STEEL,33);
        }
        float f=p.x>0?.27f:-.22f;
        s.grid(43,12,METAL,ivory,930,110,[&](float u,float v){
            float a=f+pi*(.16f+u*.68f),b=(v-.5f)*2.58f;
            return p+V(cs(a),sn(a))*(r+tire+18+19*(cs(b)-1))+Z*(sn(b)*(tire+18));
        });
    }
    void cylinder(V p,float r,float length,V c){
        s.stick(p,p+Z*length,r,c,STEEL,27);
        s.egg(p+Z*length,{r,r,16},c,STEEL,22,13);
        rimline(p+Z*length,r,6,ivory,STEEL,36);
        for(int i=0;i<9;i++){
            float a=tau*i/9;
            s.egg(p+Z*(length+12)+V(cs(a),sn(a))*(r*.81f),{7,7,7},ivory,STEEL,7,5);
        }
    }
    void motor(){
        V rear(-661,316),front(722,316),seat(-275,725),bar(423,912);
        wheel(rear,true,488*t);wheel(front,true,488*t);
        for(float d:{-1.f,1.f}){
            V o=Z*(77*d);
            for(auto p:{seat,V(-3,285),V(-230,421)})s.stick(rear+o,p+o,17,suit,STEEL);
            s.stick(seat+o,bar+o,21,hide,STEEL);s.stick({-3,285,77*d},bar+o,20,hide,STEEL);
            s.stick(front+o,bar+o,34,rim,STEEL);
            s.stick(mix(front,bar,.34f)+o,mix(front,bar,.73f)+o,38,hide,STEEL);
            for(int i=0;i<8;i++){
                V p=mix(front,bar,.34f+.05f*i)+o;
                s.egg(p,{46,18,43},rim,STEEL,13,7);
            }
            s.stick(bar+o,V(358,1048,236*d),16,rim,STEEL);
            s.stick({358,1048,236*d},{358,1048,405*d},18,boot,MATTE);
            s.egg({358,1048,407*d},{21,21,9},rim,STEEL,11,8);
            s.stick({-100,311,88*d},{-100,311,275*d},24,boot,STEEL);
            s.tube(36,12,STEEL,rim,[&](float u){return cubic(V(193,604,96*d),V(628,258,116*d),V(43,189,170*d),V(-730,233,187*d),u);},25);
            s.stick({-316,222,182*d},{-820,235,193*d},44,rim,STEEL);
            s.stick({-786,235,193*d},{-843,236,194*d},31,coal,MATTE);
        }
        for(float a:{-.46f,.32f}){
            for(int j=0;j<10;j++){
                V p=V(38,374)+roll(Y*(j*21.f+52),a);
                s.egg(p,{126,16,114},j%2?rim:grey(83),STEEL,19,8,pose({},0,0,a));
            }
        }
        cylinder({75,381,-112},129,224,rim);cylinder({-110,405,67},93,73,rim);
        s.egg({114,746,0},{328,141,160},ivory,METAL,36,21,pose({},0,0,.19f));
        s.egg({-290,726},{207,55,150},boot,CLOTH,24,12);
        for(float d:{-1.f,1.f}){
            s.egg({127,750,138*d},{177,65,23},hide,METAL,22,12,pose({},0,0,.22f));
            s.egg({127,750,156*d},{92,43,13},ivory,STEEL,20,12,pose({},0,0,.22f));
        }
        s.egg({557,923},{118,105,104},boot,METAL,24,14);
        s.egg({635,929},{50,90,91},ivory,LAMP,22,14);
        s.tube(50,8,STEEL,rim,[&](float u){return V(626,929+94*cs(tau*u),94*sn(tau*u));},8);
    }
    // Fitted limbs. Radius and the seam have independent profiles over a solved joint.
    V elbow(V from,V to,V pole,float a,float b){
        V dir=unit(to-from);float d=len(to-from);
        V n=unit(pole-dir*dot(dir,pole));
        float j=(a*a+d*d-b*b)/(2*d);return from+dir*j+n*sqrt(pos(a*a-j*j));
    }
    void limb(V a,V b,V c,float upper,float lower,V cloth,V cuff,bool isArm){
        s.grid(21,37,CLOTH,[&](float u,float v){
            float q=v*2;V from=mix(a,b,min(1.f,q)),to=mix(b,c,max(0.f,q-1));
            float k=S(.86f,1.14f,q);V dir=unit(mix(unit(b-a),unit(c-b),k));
            V side=unit(cross(dir,Z)),out=cross(side,dir);
            float swell=(isArm?.085f:.04f)*sn(43*q+u*tau*2)*g(q,1,.33f);
            float r=mix(upper,lower,S(0,2,q))* (1+swell+.1f*g(q,1.39f,.33f));
            bool bloomer=!isArm&&lower<41;
            if(bloomer){
                r=(104+14*sn(9*u*tau+2*v)*g(q,.84f,.27f)+16*g(q,.68f,.26f))*(1-S(.76f,1.02f,q))
                +(44+6*g(q,1.41f,.24f)-11*S(1.47f,1.89f,q))*S(.76f,1.02f,q);
            }
            float a1=tau*u;V d=side*cs(a1)+out*sn(a1);
            V p=mix(from,to,k)+d*r;
            V col=mix(cloth,cuff,S(1.57f,1.62f,q));
            if((q>1.44f&&q<1.5f)||(u>.716f&&u<.774f))col=mix(col,ivory,.54f);
            if(bloomer)col=q<.95f?(int(u*21)%4?grey(80):grey(115)):q<1.07f?boot:grey(187);
            return Point(p,col,q*301,u*389);
        },true);
        float rad=isArm?.87f:lower<41?.55f:.85f;
        s.egg(b,{upper*rad,upper*rad,upper*rad},cloth,CLOTH,13,9);
        s.egg(a,{upper*1.08f,upper*1.04f,upper},cloth,CLOTH,15,10);
    }
    void grip(V handle,float d,V leather){
        s.egg(handle+V(-16,16),{43,27,51},leather,CLOTH,15,10);
        s.egg(handle+V(-36,13),{24,29,44},leather,CLOTH,15,10);
        for(int i=0;i<4;i++){
            V base=handle+Z*(d*(i-1.5f)*24);
            s.tube(13,7,CLOTH,leather,[&](float u){
                float a=(.64f-u*(1.15f-.035f*i))*pi;
                return base+V(28*cs(a),28*sn(a));
            },[&](float u){return 11.2f-3*u;});
        }
        s.tube(12,7,CLOTH,leather,[&](float u){
            float a=pi*(.9f+.62f*u);return handle-Z*(d*(37+9*sn(pi*u)))+V(26*cs(a),26*sn(a));
        },13);
    }
    void torso(V pelvis,V shoulder,float size,V coat,bool race){
        V up=unit(shoulder-pelvis),side=unit(cross(up,Z));
        s.grid(46,29,CLOTH,[&](float u,float v){
            float a=u*tau;
            float w=size*(149+41*S(.3f,.84f,v)-37*S(.87f,1,v)+11*sn(v*25)*g(v,.21f,.14f));
            float b=size*(103+31*g(v,.72f,.27f)-21*v*v);
            float rib=1+.035f*sn(v*47+3*cs(a))*g(v,.36f,.25f);
            V p=mix(pelvis,shoulder,v)+(side*(b*cs(a))+Z*(w*sn(a)))*rib;
            V c=coat*(.9f+.15f*cs(19*a+3*v));
            if(race&&(v>.80f&&v<.86f))c=ivory;
            if(v<.16f)c=boot;
            return Point(p,c,764*u,v*460);
        },true);
        s.egg(pelvis,{size*135,size*126,size*161},race?hide:grey(168),CLOTH,19,12);
        s.egg(shoulder,{size*91,size*73,size*154},coat,CLOTH,22,13);
    }
    void scarf(V origin,float size,V c,bool racer){
        s.grid(63,32,CLOTH,[&](float u,float v){
            float a=tau*u,b=tau*v;
            float ripple=sn(3*b-1.1f*sn(2*a))*.63f+.37f*cs(b*6+sn(3*a));
            float r=92+19*cs(b)+ripple*5;
            V p(r*sn(a),34*sn(b)+6*cs(a-.45f)+4*sn(2*a+b),r*cs(a));
            return Point(origin+p*size,c*(.89f+.13f*ripple),u*657,v*147);
        },true,true);
        s.egg(origin,{91*size,31*size,94*size},c*.78f,CLOTH,23,13);
        s.egg(origin+V(-83,0,29)*size,V(36,40,47)*size,c,CLOTH,18,12);
        for(int j=0;j<2;j++){
            s.grid(52,9,CLOTH,[&](float u,float v){
                float a=u*9.4f-t*.37f+1.8f*j;
                V p(-(65+u*(j?656:507)),u*(14-72*j)+sn(a)*(14+u*37),(j?43:-12)+sn(a*.74f)*42);
                float phase=.96f*sn(a*.48f);
                p+=V(v*.19f,cs(phase),sn(phase))*(v-.5f)*(j?56:79);
                V ribbon=((u>.81f&&u<.85f)||(u>.89f&&u<.96f))?(racer?boot:ivory):c;
                if(v<.05f||v>.95f)ribbon=mix(ribbon,racer?grey(123):grey(202),.78f);
                return Point(origin+p*size,ribbon,u*650,v*70);
            });
        }
    }
    void racer(){
        float lower=S(103,138,t),rear=S(12,33,t)-S(63,93,t),lift=window(17,45,86,122,t);
        float bounce=4*sn(.75f*t)+2*cs(1.23f*t);
        V pelvis(-274,820+bounce*.5f),shoulder(65-69*lift+43*lower,1126+71*lift-73*lower+bounce);
        // He straightens as the flowers pass. Keep his palms anchored on the bars.
        float doubleTake=window(63,78,90,111,t);
        shoulder+=V(-39,31,0)*doubleTake;
        V head=shoulder+V(125-42*rear-11*doubleTake,138+12*rear-38*lower+8*doubleTake,52*rear);
        Player man{s};man.skull=pose(head,1.24f-1.46f*rear+.14f*lower-.13f*doubleTake,.21f-.28f*lift+.23f*lower-.105f*doubleTake,-.10f*rear);
        man.root=shoulder+V(-19,-25,0);
        man.wide=1.04f;man.leanness=.15f;man.bridge=1.16f;man.makeup=0;man.age=.63f;
        man.iris=grey(77);man.skin=grey(189);man.flush=grey(118);man.rouge=grey(97);
        man.gaze=mix(V(3100,1190,-170),other+V(-100,1490,0),window(8,12,115,121,t));
        man.frown=.58f-.66f*lift+.27f*lower;man.blink=max(window(22,24,25,28,t),window(94,96,97,100,t));
        man.open=.83f+.45f*lift-.32f*lower;man.arch=-.32f+.99f*scream;man.aside=-.38f*lift;
        man.laugh=.07f+.93f*window(41,61,88,113,t);man.pout=.28f*lift;man.smile=-.12f*lower;
        man.neck(1.14f);
        torso(pelvis,shoulder,1,hide,true);
        for(float d:{-1.f,1.f}){
            V hip=pelvis+Z*(d*111),ankle(-139,366,d*201),knee=elbow(hip,ankle,V(1,.2f,d*.28f),416,407);
            limb(hip,knee,ankle,86,58,suit,boot,false);
            s.egg(ankle+V(39,-24),{124,39,54},boot,CLOTH,18,11,pose({},0,0,-.07f));
            V arm=shoulder+V(-24,-20,d*158),bar(358,1048,d*324),wrist=bar+V(-35,12);
            V joint=elbow(arm,wrist,V(-.57f,-1,.31f*d),293,243);
            limb(arm,joint,wrist,71,43,hide,grey(72),true);
            grip(bar,d,grey(83));
        }
        scarf(shoulder+V(59,31,3),1,ivory,true);
        Local h(s,man.skull);man.head();
        // Fitted leather cowl with raised wind goggles and an ear cup.
        s.grid(56,27,METAL,[&](float u,float v){
            float a=tau*u,b=mix(-.94f+.16f*cs(a)+1.19f*S(.29f,.79f,cs(a)),1.568f,v);
            V p(94*sn(a)*cs(b),1+121*sn(b),100*cs(a)*cs(b)-8);
            float stripe=abs(sn(a));V c=stripe<.15f?ivory:stripe<.26f?grey(129):suit;
            return Point(p,c,u*622,v*238);
        },true);
        s.stick({-28,62,85},{28,62,85},6,grey(114),STEEL);
        for(float d:{-1.f,1.f}){
            V p(88*d,0,-16);
            s.egg(p,{19,52,51},hide,METAL,21,13);
            s.egg(p+X*(d*13),{9,41,41},rim,STEEL,18,13);
            s.egg(p+X*(d*18),{10,34,34},grey(63),CLOTH,19,11);
            s.tube(19,7,CLOTH,boot,[&](float u){return cubic(V(84*d,-32,9),V(71*d,-58,24),V(56*d,-84,33),V(0,-95,36),u);},6);
            V g(d*40,64,69);Frame mt=pose({},.43f*d,-.47f,0);
            s.egg(g,{41,29,15},rim,STEEL,23,14,mt);
            s.egg(g+mt.z*9,{36,24,12},grey(36),GLASS,23,14,mt);
            s.tube(35,7,STEEL,ivory,[&](float u){return g+mt(37*sn(tau*u),25*cs(tau*u),12);},2.7f);
            s.tube(12,8,CLOTH,hide,[&](float u){return cubic(g+V(29*d,0,-13),V(92*d,44,35),V(102*d,33,-26),V(85*d,34,-61),u);},10);
            for(int k=0;k<3;k++){
                s.tube(15,7,HAIR,grey(29),[&](float u){
                    float x=d*(.3f+30*u);return man.front(x,-38-k*1.8f-8*u+2*sn(u*pi),3+u*1.2f)+V(d*4*sq(u),3*u*u,0);
                },[&](float u){return 3.47f*(1-u*u);});
            }
        }
    }
    void flowers(){
        for(float d:{-1.f,1.f}){
            s.stick({287,956,45*d},{578,957,87*d},13,hide,STEEL);
            s.stick({499,338,72*d},{531,881,89*d},9,hide,STEEL);
            s.stick({417,853,72*d},{693,853,72*d},13,rim,STEEL);
        }
        s.grid(44,21,CLOTH,[&](float u,float v){
            float a=tau*u,r=110+43*v;
            return Point({577+r*sn(a),858+v*235,cs(a)*r*1.15f},((int(v*21)%2)?basket:grey(174)),u*833,v*235);
        },true);
        s.tube(41,7,STEEL,rim,[&](float u){return V(577+155*sn(tau*u),1091,172*cs(tau*u));},9);
        for(int i=0;i<18;i++){
            float a=tau*i/18;
            V p(575+131*sn(a),1080+148*noise(i,4),141*cs(a));
            p+=V(9*sn(t*.39f+i),7*sn(t*.58f),6*cs(t*.44f+i));
            s.stick({575,940,0},p,4,hide,CLOTH,5);
            s.grid(34,5,CLOTH,ivory,182,33,[&](float u,float v){
                float a=tau*u,r=(.82f+.28f*sn(6*a))*v*36;
                return p+V(sn(a)*r,cs(a)*r,6*sn(a*3)*v);
            },true);
            s.egg(p+Z*7,{12,12,8},coal,CLOTH,8,6);
        }
    }
    void bicycle(){
        Local frame(s,pose(other));
        V rear(-673,337),front(503,337),saddle(-285,914),crank(-133,303),mast(289,1011),pole(251,676);
        for(V p:{rear,front})wheel(p,false,519*t);
        s.stick(saddle,crank,17,hide,STEEL);s.stick(pole,mast,17,hide,STEEL);
        for(float d:{-1.f,1.f}){
            s.stick(rear+Z*(72*d),saddle,9,hide,STEEL);
            s.stick(rear+Z*(72*d),crank,9,hide,STEEL);
            s.stick(front+Z*(72*d),mast,14,hide,STEEL);
            s.tube(13,7,STEEL,rim,[&](float u){return cubic(mast,V(298,1180),V(222,1170,159*d),V(208,1145,256*d),u);},12);
            s.stick({204,1145,155*d},{204,1145,285*d},16,boot,MATTE,7);
        }
        s.egg(saddle,{118,39,129},hide,MATTE,15,10);
        s.tube(22,9,STEEL,hide,[&](float u){return cubic(crank,V(246,242),V(249,641),mast,u);},22);
        rimline(crank+Z*86,103,9,hide,STEEL);
        for(float d:{-1.f,1.f})s.stick(crank+Z*88+Y*(102*d),rear+Z*88+Y*(41*d),4,hide,STEEL);
        flowers();
        float a=t*.379f;float rise=10*cs(a*2);
        V pelvis(-264,976+rise),shoulder(-158,1406+rise),head=shoulder+V(47,146,0);
        torso(pelvis,shoulder,.86f,ivory,false);
        for(float d:{-1.f,1.f}){
            V hip=pelvis+Z*(92*d),pedal=crank+(V(cs(a),-sn(a))*160+Z*154)*d,ankle=pedal+V(-58,50);
            V knee=elbow(hip,ankle,V(1,.1f,.17f*d),423,401);
            s.stick(crank+Z*(95*d),pedal,12,hide,STEEL);s.egg(pedal,{53,15,58},boot,MATTE,10,8);
            limb(hip,knee,ankle,84,38,grey(119),grey(178),false);
            s.egg(ankle+V(43,-19),{112,37,44},boot,STEEL,16,10);
            V arm=shoulder+V(0,-30,128*d),bar(204,1145,213*d),wrist=bar+V(-24,11);
            s.egg(arm+V(10,-11,0),{81,89,74},ivory,CLOTH,13,10);
            limb(arm,elbow(arm,wrist,V(-.62f,-1,d*.13f),272,224),wrist,60,34,ivory,grey(119),true);
            grip(bar,d,grey(136));
        }
        s.grid(43,15,CLOTH,[&](float u,float v){
            float b=u*tau,w=123+v*44,sway=13*sn(8*b)*v*v;
            V p=pelvis+V((w+sway)*cs(b),176-186*v+v*17*cs(b),sn(b)*(w+14+sway));
            return Point(p,v<.31f?hide:v>.9f?grey(112):ivory,u*810,v*187);
        },true);
        Player a1{s};a1.skull=pose(head,1.49f+.36f*window(61,79,83,94,t),-.02f+.04f*sn(a),-.06f);a1.root=shoulder+V(0,-26,0);a1.skin=grey(182);a1.iris=grey(69);
        a1.gaze=other+head+V(1511,113,0);a1.smile=.91f;a1.open=.82f;a1.age=.65f;
        a1.neck();scarf(shoulder+V(4,30,0),.86f,grey(64),false);
        Local bonnet(s,a1.skull);a1.head();
        s.egg({0,49,-31},{87,81,74},grey(72),HAIR,21,14);
        for(int i=0;i<17;i++){
            float z=tau*i/17;
            s.egg({75*sn(z),45*cs(z),55*cs(z)-17},{20,29,30},grey(81),HAIR,13,9);
        }
        s.egg({0,87,-10},{156,18,145},ivory,CLOTH,32,13);
        s.egg({0,108,-8},{93,63,88},ivory,CLOTH,26,14);
        s.egg({0,111,-4},{95,23,91},hide,CLOTH,25,10);
        s.egg({-81,-18,-4},{9,13,9},ivory,STEEL,10,7);
        s.tube(20,6,MATTE,hide,[&](float u){return V(-64+61*u,5-12*sn(pi*u),59+22*u);},2);
        for(int i=0;i<3;i++)s.egg({-95.f,123.f+21*i,-23.f+29*i},{26,23,25},grey(i==1?231:83),CLOTH,11,9);
    }
    void speedway(){
        float d=t*488.f;
        s.grid(60,21,WALL,grey(75),36000,12500,[&](float u,float v){return V((u-.5f)*36000,0,-7100+12500*v);});
        s.grid(60,1,WALL,grey(67),36000,8500,[&](float u,float v){return V((u-.5f)*36000,v*8500,-5880);});
        for(int i=0;i<13;i++){
            float h=390*i+581;
            s.grid(60,1,ARCH,grey(i%3?76:31),36000,261,[&](float u,float v){return V((u-.5f)*36000,h+261*v,-3200-133*i);});
            if(i%2==0)s.grid(51,1,LAMP,ivory,36000,30,[&](float u,float v){return V((u-.5f)*36000,h+v*30,-3050.f-133*i);});
        }
        float period=2760;
        for(int i=-6;i<=5;i++){
            float x=i*period-fmodf(d,period);
            s.stick({x,0,-2770},{x,4700,-3590},87,grey(43),ARCH,6);
            s.stick({x,0,-2770},{x+period,4980,-3590},52,grey(21),ARCH,6);
            s.stick({x,3100,-3070},{x+1240,3100,-3070},43,ivory,LAMP,7);
            s.stick({x,2210,-3050},{x+1790,2210,-3050},34,ivory,LAMP,7);
            s.stick({x,50,-1760},{x,1110,-1760},35,grey(91),ARCH,6);
            for(float k:{-1832.f,488.f,1722.f}){
                s.grid(1,1,LINE,grey(170),1590,68,[&](float u,float v){return V(x+u*1590,3,k+68*v);});
            }
        }
        for(float y:{281.f,689.f,967.f}){
            s.grid(60,1,ARCH,grey(147),36000,53,[&](float u,float v){return V((u-.5f)*36000,y+v*53,-1742);});
        }
    }
    V expose(const Surface& p,int x,int y){
        float c=luma(p.c);V n=p.n,v=p.view,r=n*(2*dot(n,v))-v;
        float edge=1-sat(dot(n,v)),stripe=S(.048f,.007f,abs(abs(r.y-.07f)-.31f));
        Material m=p.mat;
        if(m==WALL){
            if(p.p.y>1)return grey(35);
            float d=sq(p.p.z*.0013f)+sq(p.p.x*.00057f);
            float e=sq((p.p.z-other.z)*.0021f)+sq((p.p.x-other.x)*.00066f);
            float tires=g(abs(p.p.x+7)-672,0,164)*g(p.p.z,0,77)+g(abs(p.p.x-other.x+85)-588,0,162)*g(p.p.z,other.z,54);
            return grey((82+14*sn(p.p.z*.012f)+21*noise(int(p.p.z*.19f),36))*(.36f+.64f*S(0,1,min(d,e)))*(1-.91f*tires));
        }
        if(m==LAMP)return grey(p.p.z<0?184:371);
        if(m==GLINT)return grey(305);
        if(m==ARCH||m==LINE)return grey(c);
        if(m==EYE)return grey(c*.97f);
        float sun=pos(dot(n,unit(V(.67f,.95f,.43f))))*.86f;
        float back=pos(dot(n,unit(V(-.5f,.71f,-.25f))));
        float energy=c*(.22f+sun+.29f*back)+sq(edge)*(m==FACE?43:113);
        float gloss=sq(sq(sq(sq(pos(dot(r,unit(V(.4f,.93f,.32f))))))));
        if(m==STEEL||m==GLASS||m==METAL||m==GEM){
            float spec=.12f+.38f*S(0,.28f,r.y)+.21f*S(-.19f,-.61f,r.y);
            float wet=m==GLASS?.54f:m==METAL?.36f:.79f;
            float plate=spec*215+stripe*260+315*gloss+87*sq(edge);
            energy=mix(energy,plate*(m==GLASS?.53f:1.f),wet);
        }
        else if(m==CLOTH){
            energy+=6*sn(p.u*.13f+2*sn(.02f*p.v))*sn(p.v*.19f)+back*44+33*gloss;
        }
        if(m==FACE)energy+=11+26*gloss;
        return grey(energy);
    }
    void develop(){
        // A Sabattier curve exchanges the brightest and darkest silver.
        // Two developer diffusion lengths produce bright and black edge lines.
        auto local=s.blur(s.color,int(s.w*.0017f),1);
        auto broad=s.blur(s.color,int(s.w*.0063f),2);
        vector<V> image(s.color.size());
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=y*s.w+x;float d=1/max(1.e-9f,s.z[k]);
            float distance=d-len(s.cam.f.p-V(0,1096,0));
            float amount=S(370,1200,distance);
            float a=s.color[k].x,b=local[k].x,c=broad[k].x;
            float silver=a;
            if(!s.control){
                auto invert=[](float a){return 13+224*S(19,179,a)-121*S(179,313,a)+96*S(298,404,a)+31*S(26,0,a);};
                silver=invert(a)+(a-b)*1.43f+(b-c)*.56f;
                if(amount>.002f){
                    float r=s.w*(.023f+.082f*(1-pull));
                    float sum=0;
                    for(int j=-9;j<=9;j++){
                        int q=clamp(x+int(j*r/9),0,s.w-1)+y*s.w;sum+=invert(broad[q].x);
                    }
                    silver=mix(silver,sum/19.f,amount*.96f);
                }
            }
            float q=(silver+randpm(x,y,int(t))*5.7f)*.003921569f;
            q*=1-.16f*(sq((x-.5f*s.w)/(.69f*s.w))+sq((y-.5f*s.h)/(.72f*s.h)));
            V c1=mix(rgb(0x060711),rgb(0x61787a),S(-.11f,.47f,q));
            V c2=mix(c1,rgb(0xd9e4ce),S(.36f,.85f,q));
            image[k]=mix(c2,rgb(0xfffdec),S(.80f,1.01f,q));
        }
        s.color.swap(image);
    }
    void print(){
        V target=mix(V(148,1252,0),V(549,826,225),pull)+V(371*reveal,72*g(t,35,10)+242*g(t,65,16),0);
        V camera=mix(V(947,1244,840),V(1616,1100,4404),pull)+V(1103*reveal,-108*reveal,359*reveal);
        // Climb with the pass to separate the two head silhouettes by parallax.
        // The basket still arrives first. Let the camera fall once she is ahead.
        float crane=window(55,79,94,131,t);
        camera+=V(0,2630,-302)*crane;
        target-=Y*(163*crane+103*window(62,75,79,95,t));
        s.cam=View(s.W,s.H,camera,target,mix(1.87f,.899f,pull)+.085f*crane,V(.041f+.07f*sn(.025f*t),1,0));
        speedway();motor();racer();
        if(t>=25)bicycle();
        s.develop([&](const Surface& q,int x,int y){return expose(q,x,y);});
        develop();
    }
};
inline void run(Stage& s){Scene(s).print();}
}
