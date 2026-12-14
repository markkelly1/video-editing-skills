#pragma once
#include "cast.hpp"
namespace rib {
using namespace cast;
const V coal=gray(18),chalk=gray(232),silver=gray(157),ink=gray(7);
struct Alley{
    Stage& s;
    float t,jump,settle,puff,crouch,step,reach,catTurn,travel;
    V lantern,grip;Frame hip,neck,skull,lamps;
    Alley(Stage& s):s(s),t(s.t){
        jump=window(23,36,44,72,t);
        settle=S(70,111,t);puff=window(11,36,51,81,t);
        crouch=window(64,88,107,131,t);catTurn=S(99,138,t);
        step=S(32,66,t);reach=window(36,57,71,88,t);travel=S(72,140,t);
        V waist(-661-167*step+223*settle,816+16*sn(t*.08f)-74*jump-54*settle,1263+126*settle);
        hip=pose(waist,1.16f,.09f,jump*.21f);
        neck=pose(waist+V(42-161*jump+126*settle,541-43*jump-107*settle,7),.8f,.061f,.03f+.35f*jump-.32f*settle);
        skull=pose(neck(0,143,14)+V(46-23*jump+61*settle,13+28*jump-19*settle,0),1.21f-.34f*jump+.11f*settle,-.32f-.41f*jump+.83f*settle,.23f*jump-.25f*settle);
        grip=neck(0,-329,0)+V(357+65*jump-183*settle,111+125*jump+22*sn(t*.1f)+34*settle,144+135*jump+238*settle);
        float arc=.23f*sn(t*.084f)-.16f*jump+.053f*settle;
        lamps=pose(grip,.13f,-.04f-.108f*sn(t*.098f)-.17f*settle,arc);
        lantern=lamps(0,-256,0);
    }
    void warehouse(){
        // The scene flats are thick frames and deep slots. In the print, each
        // wall has its own vanishing point and the door lintels fall inwards.
        auto lean=[&](float x,float y,int bay){
            if(s.control)return V(x,y,0);
            float q=x-bay*1560;
            float a=(bay%2==0?-1:1);
            return V(x+a*y*.23f-y*q*.000076f,y+q*.288f*a+109*sn(bay*2.3f),a*q*.128f);
        };
        for(int j=-4;j<=4;j++){
            float x=1560*j;
            auto post=[&](V a,V b,float w,float d,V c,Material m=STONE){
                rail(s,lean(x+a.x,a.y,j)+Z*a.z,lean(x+b.x,b.y,j)+Z*b.z,w,d,c,m);
            };
            auto hatch=[&](float x0,float y0,float x1,float y1,float z,V c,Material m=PLASTER){
                s.grid(16,23,m,c,x1-x0,y1-y0,[&](float u,float v){return lean(x+mix(x0,x1,u),mix(y0,y1,v),j)+Z*z;});
            };
            hatch(-945,-250,945,4710,-314,gray(162));
            hatch(-661,-126,661,3193,-208,chalk);
            for(float d:{-1.f,1.f}){
                post({756*d,-447,-96},{756*d,4692,-96},94,161,gray(52));
                post({628*d,-421,-79},{628*d,3451,-79},27,101,silver);
                post({666*d,203,-25},{666*d,3319,-25},14,83,coal);
                post({618*d,2698,-141},{341*d,3181,-141},43,45,gray(127));
            }
            for(int i=-4;i<=4;i++){
                float q=i*145;
                post({q,-354,-181},{q,3187,-181},8,39,gray(175));
                post({q+17,-355,-167},{q+17,3187,-167},3,41,gray(103));
            }
            for(int i=0;i<2;i++){
                float y=457+2571*i;
                post({-660,y,-93},{660,y,-93},35,64,gray(80));
                for(int k=-5;k<=5;k++){
                    V p=lean(x+118*k,y,j)-Z*17;
                    s.egg(p,{15,16,13},gray(183),IRON,8,5);
                }
            }
            hatch(-582,3315,580,4258,-215,gray(j%2?50:216),LAMP);
            for(int k=-3;k<=3;k++)post({154.f*k,3268,-100},{154.f*k,4258,-100},24,97,ink);
            post({-629,3357,-38},{723,3357,-38},45,128,ink);
            post({-745,3871,-59},{711,3871,-59},41,121,ink);
            for(int i=0;i<23;i++){
                float u=randpm(j,i)*586,v=163+noise(i,j,4)*2920;
                post({u,v,-197},{u-35-81*noise(i,j),v-105,-197},2+4*noise(i,j),7,gray(122));
            }
        }
        panel(s,{0,1811,-687},X*9380,Y*3460,gray(213),STONE,21,14);
        panel(s,{0,0,813},X*7901,Z*2898,gray(93),FLOOR,23,13);
        for(int i=0;i<13;i++){
            float f=s.control?0.f:i*21.f;
            V p(-2080-91*i+f,163.f*i,296+.94f*f);
            box(s,p,{340,41,333},gray(73),STONE);
            s.stick(p+X*283,p+V(434-f,871,80),26,coal,IRON);
            box(s,p+Y*38,{351,5,344},silver,STONE);
        }
        for(float d:{-1.f,1.f}){
            for(int i=0;i<3;i++){
                float y=719+330*i;
                rail(s,{d*(2531+102*i),-123,1379},{d*(s.control?2531+102*i:1897-74*i),3888,1213},41,66,coal,IRON);
                rail(s,{d*1833,y+1100,780},{d*3844,y+510,983},28,76,ink,IRON);
            }
        }
        // Splintered packing case.
        Local crate(s,pose({74,493,1037},-.16f));
        box(s,{},{390,480,231},gray(62),WOOD);
        for(int j=0;j<7;j++){
            float y=-420+j*132;
            box(s,{0,y,236},{383,62,15},gray(56+8*randpm(j)),WOOD);
            for(int d:{-1,1})box(s,{388.f*d,y,0},{12,62,228},gray(51),WOOD);
        }
        for(float d:{-1.f,1.f}){
            box(s,{d*353,0,256},{35,482,25},gray(44),WOOD);
            box(s,{0,d*441,263},{387,34,31},gray(92),WOOD);
            for(int j=0;j<10;j++)s.egg({d*349,-410+j*91.f,286},{9,9,6},gray(184),IRON,8,5);
        }
        rail(s,{-329,-445,267},{329,441,267},34,17,gray(107),WOOD);
        box(s,{0,481,0},{402,14,267},gray(127),WOOD);
    }
    void watchman(){
        V skin=gray(196);
        for(float d:{-1.f,1.f}){
            float back=S(d<0?32:46,d<0?48:62,t),advance=S(d>0?68:81,d>0?86:100,t);
            V foot(-632+d*136-173*back+217*advance,63+92*sn(pi*back)+59*sn(pi*advance),1228-94*d);
            V a=hip(97*d,-20,0),knee=hinge(a,foot,unit(X+Z*(-d*.51f)),418,391);
            limb(s,a,knee,foot,95,62,53,gray(39),CLOTH,true,14);
            s.egg(foot+V(65,-8,0),{123,51,48},ink,LEATHER,18,9,pose({},.23f*d));
        }
        jacket(s,neck,hip,199,134,gray(32),CLOTH,.83f,jump);
        // Heavy flaring coat, a chain, two rows of buttons and a blade of shirt.
        {
            Local l(s,hip);
            s.grid(49,22,CLOTH,gray(27),1240,416,[&](float u,float v){
                float a=tau*u,r=178+94*v+15*sn(5*a+4*v+jump);
                return V(r*sn(a)-v*35*jump,84-475*v+27*cs(6*a)*v,r*.73f*cs(a)-v*71*jump);
            },true);
            cylinder(s,Y*5,Y*74,174,coal,LEATHER,27);
        }
        s.grid(12,13,CLOTH,chalk,127,214,[&](float u,float v){
            return neck((u-.5f)*(1-v)*148,-27-191*v,89+53*sn(v*1.5f));
        });
        for(float d:{-1.f,1.f}){
            s.grid(11,16,CLOTH,gray(61),80,316,[&](float u,float v){
                return neck(d*(142-106*v-u*79*(1-v)),12-302*v+29*u,63+78*sn(v*1.7f)+14*u);
            });
            for(int k=0;k<4;k++){
                V q=mix(neck(63*d,-176,132),hip(51*d,93,123),k/3.f);
                s.egg(q,{16,16,16},gray(218),METAL,10,6);
            }
        }
        Player a{s};a.skull=skull;a.root=neck.p;a.skin=skin;a.rouge=gray(67);a.brow=ink;a.flush=gray(124);a.iris=gray(64);a.sclera=chalk;
        a.gaze=mix(V(905,2511,-31),V(-167,1217,973),S(76,83,t));
        a.open=1.15f+.34f*jump-.18f*settle;a.wide=-.32f;a.bridge=1.29f;a.wrinkle=.84f;a.age=1;a.makeup=.04f;a.leanness=1;
        a.arch=.76f+.48f*jump-.98f*settle;a.aside=.41f*settle;a.frown=.31f*settle;
        a.laugh=.1f+.89f*jump+.14f*sn(t*.12f);a.pout=.36f*jump;a.smile=.34f*catTurn;
        a.blink=window(23,25,26,29,t)+window(91,94,95,101,t);
        a.neck(1.3f);dress(a,CROPPED,gray(55),8,0);moustache(a,gray(35),.89f);
        collar(s,neck,58,coal,gray(136));
        {
            Local h(s,skull);
            s.egg({2,51,39},{106,9,108},ink,LEATHER,23,8,pose({},0,-.05f,.14f));
            cylinder(s,Y*44,Y*81,88,gray(48),CLOTH);
            s.egg({-13,91,-8},{109,37,115},gray(22),CLOTH,22,12);
            ring(s,Y*67,X*91,Z*91,5.2f,gray(161),METAL,39);
            s.egg({0,80,94},{21,24,7},silver,METAL,13,9);
        }
        for(float d:{-1.f,1.f}){
            V root=neck(171*d,-54,4),wrist=d<0?grip+V(-58,16,9):neck(233,-117-317*settle,287-293*settle);
            V elbow=hinge(root,wrist,V(-.4f,-1,-d*.75f),311,263);
            limb(s,root,elbow,wrist,76,67,57,gray(39),CLOTH,false,16);
            V cuff=mix(wrist,elbow,.2f);
            cylinder(s,mix(wrist,cuff,.11f),cuff,61,coal,CLOTH,17);
            s.egg(wrist,{31,32,32},skin,FACE,13,9);
            cylinder(s,wrist,mix(wrist,cuff,.105f),59,gray(123),CLOTH,17);
            if(d<0)hand(s,pose(wrist,.43f,.07f,-1.31f),skin,1.04f,.53f,.77f,.85f);
            else {
                Frame palm=vertical(wrist,unit(wrist-elbow)+Y*.86f+X*.12f);
                hand(s,palm,skin,.42f,.65f,.74f,.87f);
            }
        }
    }
    void lightbox(){
        Local l(s,lamps);
        s.tube(37,7,IRON,ink,[&](float u){float a=(u-.5f)*pi;return V(99*sn(a),-173+194*cs(a),0);},7.1f);
        s.egg({0,-261,0},{73,91,73},gray(448),LAMP,23,19);
        for(int i:{-1,1}){
            float y=-261+i*87;
            cylinder(s,Y*y,Y*(y+21*i),86,coal,IRON,23);
            ring(s,Y*y,X*87,Z*87,5,gray(174),IRON);
        }
        for(int i=0;i<5;i++)s.stick({84*sn(i*tau/5),-161,84*cs(i*tau/5)},{84*sn(i*tau/5),-352,84*cs(i*tau/5)},6,coal,IRON);
        s.egg({0,-142,0},{58,32,58},gray(46),IRON,15,9);
    }
    void cat(){
        Local crate(s,pose({47,988,1052},-.085f));
        float h=puff;
        V haunch(104+31*h,174+36*h,0),chest(-85-37*reach,177+36*h-83*crouch+27*catTurn,0);
        V head=chest+V(-74-19*reach,48+11*sn(t*.1f)+16*catTurn,5);
        float tuck=catTurn*.52f;
        Frame f=scale(pose(head,-1.13f+.75f*catTurn,.07f-.31f*settle,.14f*sn(.081f*t)),1.14f);
        // Spine bends up from a planted front paw. Flatten the rib cage on the
        // way down and articulate the two rear hocks with separate offsets.
        s.grid(26,37,HAIR,[&](float u,float v){
            float a=tau*u,r=(49+18*sq(cs(pi*v)))*sqrt(pos(1-pow8(2*v-1)));
            V q=mix(chest-X*38,haunch+X*36,v)+Y*((16+76*h)*sn(v*pi));
            q+=V(0,1.13f*cs(a),sn(a))*r;
            return Point(q,gray(27+9*cs(3*a+v*8)),v*361,u*341);
        },true);
        limb(s,chest,mix(chest,head,.54f)+Y*11,head,47,42,36,gray(21),HAIR,false,12);
        for(float d:{-1.f,1.f}){
            float q=window(d>0?39:12,d>0?53:22,d>0?56:25,d>0?67:39,t);
            V paw(-114-86*reach-39*crouch+21*d,12+42*q,42*d);
            V a=chest+Z*(d*31),elbow=hinge(a,paw,V(.83f,-.34f,d*.4f),103,93);
            limb(s,a,elbow,paw,28,18,12,gray(21),HAIR,false,11);
            s.egg(paw-X*9,{24,13,16},silver,HAIR,13,7);
            V back(139+25*d,12,39*d);
            V b=haunch+V(0,0,32*d),knee=b+V(-37,-74,d*12),hock=back+V(11,54,0);
            s.egg(mix(b,knee,.51f),{41,64,31},gray(27),HAIR,18,11,pose({},0,.06f,-.29f));
            limb(s,knee,hock,back,24,15,11,gray(27),HAIR,false,17);
            s.egg(back-X*9,{22,12,15},silver,HAIR,13,7);
        }
        s.tube(43,11,HAIR,gray(24),[&](float u){
            return cubic(haunch+X*17,haunch+V(114,-13,14),haunch+V(261+55*sn(t*.069f),285-112*h,73),haunch+V(135+52*sn(.093f*t),222-104*h,71),u);
        },[&](float u){return (15-6*u+8*h)*sqrt(pos(1-pow16(u)));});
        Local headSpace(s,f);
        s.egg({},{61,53,51},gray(29),HAIR,36,21);
        for(float d:{-1.f,1.f}){
            s.grid(15,14,HAIR,[&](float u,float v){
                float a=tau*u,r=(1-v)*21;
                return Point(V(d*(32+v*21)+r*sn(a),28+v*63+6*sn(a),r*cs(a)-9+v*5),cs(a)>.72f?gray(118):gray(23),u*81,v*72);
            },true);
            float blink=1-.97f*window(89,96,103,122,t);
            s.egg({d*24,6,43},{13.6f,13*blink,7},gray(221),LAMP,17,9);
            s.egg({d*24-1,6,50},{4.24f,12*blink,2.5f},ink,LASH,11,9);
            s.egg({d*14,-15,47},{18,14,13},silver,HAIR,15,9);
            for(int j=0;j<5;j++)s.tube(9,4,IRON,chalk,[&](float u){
                return V(d*(20+67*u),-17+j*2+u*(8*j-17),55+7*sn(pi*u)-u*9);},.67f);
        }
        s.egg({0,-8,61},{8,6,5},ink,LASH,13,7);
        s.egg({0,-31-11*crouch,41},{21,12,14},gray(119),HAIR,16,8);
        s.egg({0,-28-4*crouch,47},{17,2+9*crouch,8},ink,LASH,12,7);
    }
    void expose(int catStart,int catEnd){
        float slide=S(-16,102,t);
        V eye(-996+1280*slide-359*travel,646+411*travel,4351-1577*travel);
        V at(351+138*slide-667*travel,1560+51*jump-336*travel,261+939*travel);
        float tilt=.122f-.196f*slide+.1f*travel;
        V weave(1.4f*randpm(t,4),1.1f*randpm(t,8),0);
        s.cam=View(s.W,s.H,eye,at+weave,.985f+.18f*travel,Y+X*tilt);
        s.shadows(1536,lantern,V(45,1226,1037),.49f);
        auto scene=s.tri;
        s.tri=vector<Tri>(scene.begin()+catStart,scene.begin()+catEnd);
        s.raster<true>();s.LS=0;s.tri.swap(scene);
        lightbox();
        s.develop([&](Surface a,int x,int y){
            auto[p,n,c,view,u,v,m]=a;
            if(m==LAMP||m==GLINT)return c;
            float sh=pcf(s.light,s.shadow,p,2.4f,.84f);
            V l=lantern-p;float r=len(l);l=unit(l);
            float fres=pow4(1-sat(dot(n,view)));
            float nd=dot(l,n);
            float occ=occlusion(s,x,y,p,n);
            float raw=luma(c);
            bool wall=m==STONE||m==PLASTER;
            float gash=wall?S(-.31f,-.12f,sn(p.x*.0021f-p.y*.0031f)):.55f;
            float spot=1/(1+sq(r/2270));
            float inkLight=(.38f+.63f*sat(nd))*(1.12f+.25f*gash)*spot*sh;
            float rim=pos(dot(n,unit(V(-.75f,.42f,-.32f))));
            float grain=field(u*.03f,v*.03f)+.42f*field(u*.12f,v*.12f);
            if(m==WOOD)grain+=.41f*sn(v*.29f+1.5f*grain);
            float inkBase=wall?.059f:.21f;
            float result=raw*(inkBase+inkLight*(wall?1.32f:.94f)+sq(rim)*(wall?.07f:.34f))*(.87f+.092f*grain)*occ;
            if(!wall)result+=fres*45+sq(rim)*35+sat(1-r/631)*58*pos(nd);
            if(m==FACE||m==EYE||m==LIPS)result=result*.56f+raw*(.19f+.16f*pos(nd))*occ;
            if(m==HAIR&&p.x>-278)result+=sq(sat(dot(n,unit(V(.49f,.88f,.27f)))))*51+fres*33;
            if(m==METAL||m==IRON)result+=pow16(sat(dot(n,unit(l+view))))*217;
            if(m==FLOOR)result*=.71f+.23f*sn(p.z*.037f);
            return gray(result);
        });
        auto glow=s.blur(s.color,max(1,s.w/50),2);
        V light=s.cam.screen(lantern)/s.ss;
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;float h=s.color[i].x;
            float r=len(V(x-light.x,y-light.y))/s.w;
            h+=86*bell(r/.067f)+21*bell(r/.146f)+pos(glow[i].x-84)*.12f;
            float q=S(28,168,h);
            s.color[i]=gray(.61f*h+q*94+6);
        }
        printFilm(s,5.3f,.073f,.89f,1.022f,1,V(1.016f,1.006f,.94f));
    }
};
void run(Stage& s){Alley a(s);a.warehouse();int i=s.tri.size();a.cat();int j=s.tri.size();a.watchman();a.expose(i,j);}
}
