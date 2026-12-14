#include "studio.hpp"
namespace feedback {
using namespace studio;
constexpr V rose=rgb(0xb42736),trim=rgb(0xffcb59),wood=rgb(0x92402b),cyan=rgb(0x92ffe9);
struct Lobby{
    Stage& s;float t;int level;
    float pan,look,wave,wag,reach,shake;
    Frame top,head;
    Lobby(Stage& s,int n):s(s),t(s.t),level(n),pan(S(2,31,t)),look(S(23,45,t)),wave(window(19,41,80,102,t)),wag(sn(t*.308f)*wave),reach(S(89,119,t)),shake(17*sn(t*.47f)*window(117,124,132,141,t)){}
    void bellhop(){
        V cloth=rgb(0x802136),skin=rgb(0xb97954);
        top=pose({-424+65*reach,-54+11*sn(t*.105f)+6*wag,191+26*look},.48f+.37f*reach,0,-.12f*reach);
        head=pose(top(16+17*reach,132+9*sn(t*.15f),6),-.07f+.53f*look+.86f*reach,.073f-.09f*look+.21f*reach,.1f*wag-.08f*reach);
        Frame waist=pose({-468,-588,126},.34f);
        jacket(s,top,waist,176,109,cloth,CLOTH,.85f,.29f*wag);
        Player a{s};a.skull=head;a.root=top.p;
        a.skin=skin;a.flush=rgb(0x963c2a);a.brow=ash;a.iris=rgb(0x633718);a.makeup=0;
        a.wrinkle=1;a.age=1;a.bridge=1.11f;a.wide=.81f;a.leanness=-.12f;
        a.gaze=mix(V(237,116,1930),V(124,34,27),S(76,105,t));
        a.smile=.38f+.4f*wave-.17f*reach;a.laugh=.04f+.23f*wave+.32f*reach;
        a.arch=.41f+.39f*wave+.56f*reach;a.aside=.4f*sn(t*.13f);
        a.open=.91f+.15f*reach;a.blink=window(28,32,33,36,t)+window(78,81,83,86,t)+window(127,130,131,134,t);
        a.light=level>0;
        V n=top(0,-12,0),h=head(0,-37,-6);
        Frame neck=vertical(n,h-n);
        s.grid(30,17,FACE,skin,253,113,[&](float u,float v){
            float r=39+7*sq(1-v)+2*sq(v);
            return neck(r*sn(u*tau),v*(len(h-n)+6),r*cs(u*tau));
        },true);
        collar(s,neck,64,ink,trim);
        dress(a,level>2?BARE:CROPPED,rgb(0x5b4344),7,level==0);
        if(level<3)moustache(a,rgb(0x533233),1.24f);
        {
            Local l(s,head);
            cylinder(s,Y*42,Y*133,92,cloth,CLOTH,32);
            for(int i=0;i<3;++i)ring(s,Y*(48+i*39),X*92,Z*92,i==1?2.f:6.f,trim,METAL,29,6);
            s.egg({0,84,94},{22,27,9},trim,METAL,12,7);
            s.egg({0,84,102},{9,13,5},jade,GEM,11,7);
            s.egg({0,41,65},{84,7,69},ash,LEATHER,27,7);
        }

        for(float d:{-1.f,1.f}){
            V root=top(154*d,-51,3);
            V rest=top(169*d,-327,289);
            V sign(-171+16*wag,37+19*wag,306);
            float touch=window(107,122,128,142,t);
            V meet(-39+173*touch,8+shake-69*touch,137-33*touch);
            V wrist=d>0?mix(mix(rest,sign,wave),meet,reach):mix(top(-202,-318,151),top(-167,-93,355),window(-12,0,9,27,t));
            V elbow=hinge(root,wrist,V(d*.35f,-1,.12f),244,241);
            limb(s,root,elbow,wrist,69,51,39,cloth,CLOTH,false,level?10:16);
            cylinder(s,mix(wrist,elbow,.038f),mix(wrist,elbow,.19f),45,ink,CLOTH,16);
            cylinder(s,mix(wrist,elbow,.18f),mix(wrist,elbow,.21f),49,trim,METAL,16);
            cylinder(s,wrist,mix(wrist,elbow,.061f),44,cream,LINEN,13);
            
            Frame palm=d>0?pose(wrist,.09f+.31f*wag-.23f*reach,-.08f+.19f*wag,-1.29f+.99f*wave+.5f*wag+.48f*reach):vertical(wrist,unit(wrist-elbow)+V(.1f,-.07f,.32f));
            if(d<0)palm.x=-palm.x;
            s.grid(19,9,LINEN,cream,147,41,[&](float u,float v){
                float a=u*tau,r=28-5*sn(pi*v);V p=mix(wrist,mix(wrist,elbow,.061f),v);
                return p+palm.x*(r*sn(a))+palm.z*((r-4)*cs(a));
            },true);
            hand(s,palm,cream,d>0?.07f+.23f*reach:.52f,d>0?.84f:.33f,.36f,.85f,level<2);
            s.tube(16,6,METAL,trim,[&](float u){return top(d*63,-36-406*u,85+28*sn(pi*u));},3.f);
            for(int i=0;i<5;++i){
                V p=top(51*d,-74-i*74,104+16*sn(i*.677f));
                s.egg(p,{15,15,10},trim,METAL,12,8);
            }
            s.egg(top(d*146,-43,3),{52,22,76},trim,SILK,13,8);
        }
    }
    void tube(V p,float f,bool main=false){
        Local l(s,scale(pose(p),f));
        box(s,{0,0,-221},{455,333,217},wood,WOOD);
        box(s,{0,0,-2},{439,316,14},brass,METAL);
        box(s,{0,0,10},{432,311,15},ash,MATTE);
        // Each square maps continuously to a bowed, rounded faceplate.
        auto glass=[&](float x,float y,float factor){
            float rr=1-.045f*sq(x*y);
            return V(factor*409*x*rr,factor*285*y*rr,32+42*(1-.53f*x*x-.47f*y*y));
        };
        s.grid(42,29,main?PHOTO:SPECIAL2,[&](float u,float v){
            return Point(glass(2*u-1,1-2*v,1),cyan,u,v);
        });
        for(float d:{-1.f,1.f}){
            s.grid(36,6,STEEL,gray(72),819,17,[&](float u,float v){
                return glass(2*u-1,d,1+.046f*v)+Z*(7*sn(v*pi));
            });
            s.grid(26,6,STEEL,gray(83),573,17,[&](float u,float v){
                return glass(d,2*u-1,1+.046f*v)+Z*(7*sn(v*pi));
            });
        }
        if(level<2)for(int i=0;i<3;i++){
            V q(299+i*46,-310,33);
            cylinder(s,q,q+Z*24,16,black(),STEEL,13);
            box(s,q+Z*26,{2,13,2},cream,CLOTH);
        }
        s.egg({-341,-309,34},{6,6,4},rose*2.4f,GLINT,10,6);
        for(int i=0;i<18;i++)box(s,{-188.f+13*i,-309,28},{2.7f,9,2},ink,MATTE);
    }
    V black(){return rgb(0x2b2520);}
    void set(bool monitor){
        s.def=rgb(0x1c1323);
        panel(s,{0,0,-933},X*3340,Y*1661,wine,WALL,11,7);
        for(int i=-6;i<=6;i++){
            float x=i*427;
            box(s,{x,0,-873},{33,1284,62},wood,WOOD);
            box(s,{x+21,0,-802},{7,1284,9},trim,METAL);
            box(s,{x+211,0,-814},{143,264,28},ink,WOOD);
            for(int j=0;j<3;j++){
                float y=j*156-108;
                box(s,{x+214,y,-772},{122,67,17},jade,STEEL);
                s.egg({x+214,y,-748},{15,10,9},brass,METAL,9,6);
            }
            V lamp(x+213,372,-729);
            s.egg(lamp,{69,81,65},rgb(0xffb24d)*1.96f,LAMP,14,9);
            ring(s,lamp,X*73,Z*75,8,trim,METAL,22,6);
        }
        if(monitor){
            tube({134,3,-8},1,true);
            tube({819,-163,-22},.48f);
            tube({819,169,-22},.48f);
            tube({-773,-136,-238},.6f);
            tube({-773,263,-238},.6f);
            tube({137,674,-17},.96f);
            box(s,{531,-363,-171},{854,26,208},wood,WOOD);
            box(s,{531,-388,43},{854,23,9},brass,METAL);
        }
        bellhop();
    }
    void capture(Stage* memory){
        bool echo=level>0;
        float framePan=echo?1-pan:0;
        float roll=echo?.118f+.031f*sn(t*.051f):-.036f+.057f*reach;
        V eye=echo?V(-34,62,1881):V(464-771*S(0,131,t),121-141*S(11,133,t),1893-331*reach);
        V at=echo?V(-1137*framePan,13,41):V(65-83*S(3,37,t),-9,63);
        float fov=echo?1.475f:1.193f+.11f*pan+.13f*reach;
        s.cam=View(s.W,s.H,eye,at,fov,Y+X*roll);
        s.shadows(echo?474:1072,{-1224,1817,827},{-104,1,53},1.14f);
        Lighting light{s};light.sky={.14f,.174f,.22f};light.bounce={.139f,.044f,.065f};
        light.key={1.17f,.68f,.43f};light.rim={.24f,.39f,.48f};light.edge=unit({.87f,.52f,-.4f});light.bias=2.3f;light.soft=echo?.23f:1.18f;light.ao=echo?0:.88f;
        s.develop([&](Surface a,int x,int y){
            if((a.mat==PHOTO||a.mat==SPECIAL2)&&memory){
                float u=a.u,v=a.v,xx=u*2-1,yy=v*2-1;
                float bar=frac(v+.011f*t);
                float fieldline=field(v*332,t*1.019f);
                float shift=.002f*fieldline+.008f*bell((bar-.49f)*62);
                float r=xx*xx+yy*yy;
                u+=xx*r*.017f+shift;v+=yy*r*.013f;
                if(a.mat==SPECIAL2)u=1-u;
                V c=read(*memory,u,v);
                float video=luma(c);
                V b=mix(c*V(.78f,1.24f,1.22f),V(.41f,1.11f,1.01f)*video,.41f)+V(5,16,19);
                b.x=mix(b.x,read(*memory,u+.0048f,v).x,.37f);
                float scan=1+.109f*cs(tau*v*193+level*.4f);
                float retrace=1-.38f*bell((bar-.51f)*38)+.17f*bell((bar-.467f)*72);
                V rfl=reflect(a.view,a.n);
                float pane=S(.19f,.13f,abs(rfl.x+.31f))*pos(rfl.y);
                V out=b*(scan*retrace*(1-.23f*r))+V(61,91,83)*pane+gray(5*fieldline);
                if(level==0)out+=cyan*(.064f*window(113,122,130,140,t)*bell((v-.48f)*13)*bell((u-.58f)*11));
                return out*(1+.069f*sn(57*v+level));
            }
            float spill=sat(1-len(a.p-V(-142,54,78))/653);
            V extra=V(.046f,.63f,.84f)*(spill*sat(dot(a.n,unit(V(185,38,42)-a.p))+.38f)*(.87f+.11f*sn(.31f*t)));
            if(a.mat==WOOD)a.c*=.73f;
            return light.shade(a,x,y,extra);
        });
        if(!echo){
            focus(s,len(eye-at),8,109);
            printFilm(s,2.4f,.217f,.54f,1.12f,1,V(.98f,1,1.041f));
        }else{
            auto b=s.blur(s.color,1,1);
            for(int i=0;i<int(s.color.size());i++)s.color[i]=mix(s.color[i],b[i],.28f);
        }
    }
};
void relay(Stage& s,int depth){
    Lobby room(s,depth);
    bool terminal=depth>=5||(s.control&&depth>=1);
    room.set(!terminal);
    if(terminal){room.capture(nullptr);return;}
    int w=max(131,int(s.w*.686f));
    Stage prev(w,int(w*.697f),1,max(0.f,s.t-9),s.look);
    relay(prev,depth+1);
    room.capture(&prev);
}
}
void lobby(Stage& s){feedback::relay(s,0);}
