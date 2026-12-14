#pragma once
#include "tailoring.hpp"
namespace c{
using namespace venue;
using namespace clothes;
constexpr V cream=rgb(0xffefcf),black=rgb(0x0f1827),coal=rgb(0x16101b),indigo=rgb(0x102638),gilt=rgb(0xfeae37),blaze=rgb(0xde201a),crimson=rgb(0x861526),sienna=rgb(0x954128),marbleWhite=rgb(0xffefd6);
constexpr float riser=748,depth=1530,first=-1650,pitchX=1170;
inline float lift(float t,int j){return S(27+j*14,76+j*12,t);}
inline float opening(float t,int j){return S(13+13*j,55+16*j,t);}
inline float timeStep(float t){return (t-31)*pi/11.5f;}
inline float rankDepth(int j){return first-depth*j;}
void rostrum(Stage&s,float t){
    for(int j=0;j<4;j++){
        float y=(j+1)*riser,z=rankDepth(j);
        V c=j%2?rgb(0x553225):rgb(0x493137);
        box(s,{0,y-riser*.501f,z},{11310,riser*.5f,depth*.501f},c,ARCH);
        for(float edge:{-23.f,-83.f,-628.f})box(s,{0,y+edge,z+depth*.5f+13},{11310,7,9},edge==-83?gilt:sienna,LAMP);
        for(int h=-20;h<=20;h++){
            float x=h*534.f;
            plane(s,{x,y-370,z+depth*.5f+23},X*212,Y*201,coal,ARCH);
            for(float d:{-1.f,1.f})box(s,{x+d*247,y-358,z+depth*.5f+31},{7,282,11},gilt,METAL);
        }
    }
    s.grid(34,39,WALL,indigo,18000,18000,[&](float u,float v){return V(u*22000-11000,-1,v*18000-8400);});
    // Fluted rear pipes and the lip of the stage.
    for(int i=-29;i<=29;i++){
        float z=-8134+1.33f*i*i;
        float x=i*399;
        float y=7100+1501*cs(i*.25f)+614*cs(i*1.01f);
        rod(s,{x,2790,z},{x,y,z},171,i%2?gilt:sienna,METAL,13);
        for(float a:{.46f,.84f})rod(s,{x,2790+(y-2790)*a,z},{x,2820+(y-2790)*a,z},187,coal,METAL,14);
        rod(s,{x,6600,z-304},{x,10763,z-304},281,coal,ARCH,8);
        float dx=i*324;
        for(float d:{-1.f,1.f}){
            V p={dx,42,1942+d*108};
            box(s,p,{141,48,39},coal,MATTE);
            s.egg(p+Y*49,{59,24,41},d>0?gilt:cream,LAMP,15,7);
        }
    }
    for(float d:{-1.f,1.f}){
        s.grid(146,27,CLOTH,crimson,6000,10044,[&](float u,float v){
            return V((6901+3148*u+574*sn(pi*v))*d,10046*v,615+191*sn(u*61+.7f*sn(v*9))+.5f*u*401);});
    }
}
void stickLimb(Stage&s,V a,V b,V end,float width,V c){
    auto path=[&](float u){
        if(u<.35f)return mix(a,b,u*2);if(u>.65f)return mix(b,end,u*2-1);
        return cubic(mix(a,b,.7f),mix(a,b,.92f),mix(b,end,.08f),mix(b,end,.3f),(u-.35f)/.3f);};
    s.tube(11,9,CLOTH,c,path,[&](float u){return width*(.93f-.27f*u+.11f*sn(u*pi*3.7f)+.06f*g(u,.54f,.1f));},X);
    s.egg(a,{width*.92f,width*.8f,width*.88f},c,CLOTH,9,6);
}
void drum(Stage&s){
    constexpr float r=232;
    V at={0,-44,347};
    rod(s,at-Y*188,at+Y*185,r,crimson,SILK,26);
    for(float d:{-1.f,1.f}){
        rod(s,at+Y*(d*184-25),at+Y*(d*184+25),r+9,gilt,METAL,28);
        rod(s,at+Y*(d*153-6),at+Y*(d*153+6),r+3,cream,CLOTH,28);
    }
    disk(s,at+Y*210,X*219,Z*219,cream,CREAM,27);
    for(int j=-5;j<=5;j++){
        float a=j*pi/9;
        V p=at+V(238*sn(a),(-1+2*abs(j%2))*143,238*cs(a));
        V q=at+V(238*sn(a+pi/9),(1-2*abs(j%2))*143,238*cs(a+pi/9));
        s.stick(p,q,6,cream,CLOTH,5);
        s.egg(p,{11,16,11},gilt,METAL,7,4);
    }
}
void shako(Stage&s,V centre,V plume,float t,float w,int sign){
    Local cap(s,pose(centre,0,.04f+.075f*sn(t*.11f+sign),.074f*w));
    s.grid(23,12,HAIR,black,560,336,[&](float u,float v){
        float a=tau*u,r=(114+22*sn(pi*v)+13*v)*(1+.029f*sn(9*a-7*v));
        return V(r*sn(a),v*302,1.06f*r*cs(a));},true);
    disk(s,{0,302,0},X*127,Z*133,black,HAIR,23);
    s.egg({0,0,86},{113,16,119},coal,MATTE,20,6);
    for(float height:{24.f,58.f,278.f}){
        s.grid(24,2,METAL,gilt,840,17,[&](float u,float v){
            float a=tau*u,y=height+17*(v-.5f),h=y/302;
            float r=123+22*sn(pi*h)+13*h;
            return V(r*sn(a),y,1.06f*r*cs(a));
        },true);
    }
    s.egg({0,146,147},{38,63,13},gilt,METAL,10,6);
    s.egg({0,142,161},{18,32,8},plume,CLOTH,10,6);
    for(int d=-1;d<=1;d++){
        float drift=39*sn(2.3f*w+.13f*t)+sign*44;
        s.tube(9,7,HAIR,plume,[&](float u){
            return cubic(V(0,194,128),V(d*52,321,146),V(d*37+drift,444,63),V(d*39+drift*1.3f,426,-41),u);},
            [](float u){return 32*sqrt(pos(sn(pi*u)));});
    }
}
void drummer(Stage&s,int row,int number,float t){
    float x=(number+(row%2?.02f:.5f))*pitchX;
    float ph=timeStep(t)-row*1.2f+.067f*randpm(number,row);
    float ready=S(47+row*8,92+row*5,t);
    float march=window(19+row*6,37+row*6,90+row*4,109+row*3,t);
    float recoil=g(t,127+row,4.2f);
    float beat=sn(ph)*march;
    float lean=(1-2*(number%2==0));
    float h=842+17*randpm(row,number)+41*abs(beat)+38*recoil;
    float size=1+.046f*randpm(number,row,2);
    float z=rankDepth(row)+101*S(33,111,t);
    Frame step=scaled(pose({x,(row+1)*riser,z},-.014f*number,-.002f),size);
    Local rank(s,step);
    Frame body=pose({21*beat,h,0},.088f*beat,-.12f*recoil,.039f*beat);
    V jacket=(row%2)?rgb(0xbe1f2a):blaze;
    for(int i:{-1,1}){
        float d=pos(beat*i);
        Frame shoe=pose({113.f*i,213*d,125*d},.17f*i,.28f*d);
        V foot=shoe({0,83,0}),hip=body({i*89.f,0,0}),knee=hinge(hip,foot,{.29f*i,.21f,1},412,391);
        stickLimb(s,hip,knee,foot,88,indigo);
        V edge=V(i*64.f,0,12);
        s.tube(9,5,CLOTH,gilt,[&](float v){return mix(mix(hip,knee,v),mix(knee,foot,v),v)+edge*(1-.24f*v);},10,X);
        Local l(s,shoe);
        s.egg({0,56,54},{68,54,155},coal,SILK,12,8);
        rod(s,{0,53,0},{0,237,0},66,coal,SILK,10,78);
        rod(s,{0,218,0},{0,233,0},80,gilt,METAL,10);
    }
    Local tunic(s,body);
    s.grid(16,10,CLOTH,jacket,907,636,[&](float u,float v){
        float a=tau*u,r=cue(v,{{0,197},{.3f,146},{.76f,199},{.91f,199},{1,76}});
        return V(r*sn(a),v*644-162, .71f*r*cs(a));},true);
    rod(s,Y*432,Y*513,104,black,CLOTH,14);
    rod(s,Y*478,Y*504,111,gilt,METAL,15);
    for(int i:{-1,1}){
        s.grid(8,1,CLOTH,cream,416,49,[&](float u,float v){return V(i*(126-213*u)+(v-.5f)*53,456-432*u,95+46*sn(pi*u)+73*u);});
        V epaulet=V(i*183,412,0);
        s.egg(epaulet,{96,39,111},gilt,METAL,13,6);
        for(int j=0;j<4;j++)s.egg(epaulet+V(i*62,-35,j*38-55),{16,43,17},gilt,METAL,6,4);
        V shoulder={169.f*i,374,15};
        float wind=sn(.163f*t+row*.8f+i)*.41f*(1-ready);
        float raise=ready+recoil*.16f;
        V hand={i*(234+49*raise+32*wind),243+154*raise+37*wind,324+42*raise};
        V elbow=hinge(shoulder,hand,{i*.89f,-1,.02f},311,287);
        stickLimb(s,shoulder,elbow,hand,75,jacket);
        s.egg(hand,{47,43,48},cream,CLOTH,12,7);
        V dv=unit(V(-i*(147+37*wind-256*raise),13+298*raise+97*wind,131-65*raise));
        s.egg(hand+V(-31*i,-13,21),{25,18,34},cream*.86f,CLOTH,7,5);
        s.stick(mix(elbow,hand,.73f),mix(elbow,hand,.91f),51,gilt,METAL,9);
        s.stick(hand-dv*76,hand+dv*312,11,cream,MATTE,7);
        s.egg(hand+dv*312,{23,26,23},gilt,METAL,9,5);
    }
    V skin=mix(rgb(0x934630),rgb(0xf4b17c),noise(number,row,2));
    V chin(0,590,7);
    s.egg(chin,{101,124,112},skin,FACE,14,9);
    for(int i:{-1,1}){
        s.egg(chin+V(i*103,0,3),{14,25,21},skin,FACE,8,6);
        s.egg(chin+V(i*38,-18,105),{36,13,18},coal,HAIR,8,5,pose({},0,0,-.14f*i));
        s.egg(chin+V(i*36,21,104),{18,10,9},cream,EYE,8,5);
        s.egg(chin+V(i*36,19,113),{8,9,5},coal,EYE,8,5);
        s.egg(chin+V(i*36,39,104),{25,7,8},coal,HAIR,8,5,pose({},0,0,.17f*i));
    }
    s.egg(chin+V(0,-4,119),{23,28,27},skin*1.09f,FACE,10,6);
    shako(s,{0,658,0},row%2?gilt:cream,t,beat,lean);
    drum(s);
}
void conductor(Stage&s,float t){
    V p={-672,308,4658};
    float raise=S(0,30,t)-.41f*g(t,43,7)+.12f*g(t,55,12);
    float pitch=.17f-.28f*raise+.23f*g(t,44,9);
    box(s,p-Y*148,{733,156,568},black,MATTE);
    box(s,p-Y*26,{744,23,577},gilt,METAL);
    Frame trunk=pose(p+V(0,821+45*raise,13),pi+.058f*sn(.11f*t),pitch,.089f*sn(.16f*t));
    jacket(s,trunk,black,black,1.22f);
    for(int i:{-1,1}){
        V foot=p+V(171.f*i,0,59.f*i);
        boot(s,pose(foot,pi+.22f*i),coal);
        V hip=trunk({-i*124.f,0,0}),ankle=foot+Y*91;
        sleeve(s,hip,hinge(hip,ankle,V(i*.23f,0,-1),409,401),ankle,108,black,CLOTH);
        V shoulder=trunk({-i*181.f,501,0});
        float wind=sn(.15f*t)*.62f*i;
        V free=unit(V(i*(.79f-.26f*raise),-.68f+1.55f*raise+.29f*wind,-.37f-.22f*wind));
        V fist=shoulder+free*(595-49*wind);
        V elbow=hinge(shoulder,fist,V(i*.84f,-1,.22f),354,319);
        V wrist=fist-unit(fist-elbow)*53;
        sleeve(s,shoulder,elbow,wrist,88,black,CLOTH);
        rod(s,wrist,fist,49,cream,CLOTH);
        if(i>0){
            Frame hand=pose(fist,.47f*wind,.46f*wind,.46f*raise);
            clasp(s,hand,cream,1.12f);
            V end=fist+unit(V(-.97f+.46f*raise+.22f*wind,.25f+1.36f*raise,-.41f))*681;
            rod(s,fist,end,13,cream,CREAM,11,5);
        }else{
            Frame hand=along(unit(fist-elbow+X*36),Z);hand.p=fist;
            Local l(s,hand);
            s.egg({0,33,0},{47,65,32},cream,CLOTH,14,7);
            for(int j=0;j<4;j++)digit(s,{{j*19.f-30,59,1},{j*26.f-40,108,4},{j*31.f-45,149.f-13*abs(1-j),-13}},11,cream);
            digit(s,{{-36,22,0},{-71,47,0},{-73,66,0},{-79,88,-3}},13,cream);
        }
    }
    Local f(s,trunk);
    for(int i:{-1,1})s.grid(10,15,CLOTH,black,225,500,[&](float u,float v){
        return V(i*((23+159*u)*(1-.61f*v)+64*v),52-516*v,-111-91*v+42*sn(u*pi)+42*v*sn(.14f*t));});
    rod(s,Y*542,Y*677,84,cream,CLOTH,20);
    s.egg({0,742,22},{103,131,117},rgb(0xd49f75),FACE,23,14);
    s.grid(92,46,HAIR,[&](float u,float v){
        float a=tau*u,l=(v-.5f)*pi;
        float w=1+.086f*sn(17*a+4*sn(4*l))+.039f*sn(23*l+sn(11*a)+4*a)+.016f*sn(11*a+30*l);
        float r=136*cs(l)*w;
        V p={r*sn(a),770+149*sn(l)*w-19*cs(a),r*cs(a)-18};
        float light=.57f+.26f*sn(a*11+7*l)+.16f*sn(37*a+16*l);
        return Point(p,mix(rgb(0x625247),rgb(0xbca58b),light),u,v);
    },true);
    for(int j=0;j<11;j++){
        float a=pi*.5f+j*pi*.1f;
        s.tube(13,7,HAIR,rgb(0x96795f),[&](float u){
            float r=118+8*sn(9*u);
            return V(r*sn(a+.14f*sn(6*u)),786-127*u,r*cs(a)-21+27*u);
        },[](float u){return 19*sqrt(pos(sn(pi*u)));});
    }
}
void solo(Stage&s,float t){
    float strike=g(t,121,2.9f),ready=S(87,112,t),ring=S(120,123,t)*expf(-pos(t-122)*.079f);
    float hit=g(t,125,3.9f),release=S(120,131,t);
    V p={0,0,-74};
    Frame trunk=pose(p+V(41*hit,636+31*ready+35*hit,0),-.18f+.26f*ready,.13f-.15f*ready-.12f*hit,.054f-.065f*ready-.083f*hit);
    jacket(s,trunk,rgb(0x136571),gilt,.88f);
    for(int i:{-1,1}){
        V foot=p+V(114.f*i,0,-39.f*i);
        boot(s,pose(foot,i*.29f),coal,.894f);
        V hip=trunk({i*88.f,0,0}),ankle=foot+Y*83;
        sleeve(s,hip,hinge(hip,ankle,V(i*.61f,0,1),323,303),ankle,85,indigo,CLOTH);
        s.egg(trunk({i*131.f,353,4}),{84,24,91},gilt,METAL,20,8);
        s.egg(trunk({i*147.f,330,6}),{73,21,83},gilt*.73f,METAL,19,8);
    }
    {
        Local trim(s,trunk);
        for(int i:{-1,1})for(int j=0;j<7;j++){
            float z=-48+j*16;
            V a(i*(185-.0067f*z*z),348,z);
            rod(s,a,a-Y*(57+8*sn(j)),8,gilt,METAL,7,6);
        }
        s.egg({0,17,0},{151,23,113},gilt,METAL,24,7);
        box(s,{0,18,114},{35,25,7},gilt,METAL);
        box(s,{0,18,122},{26,17,2},indigo,CLOTH);
        for(int j=0;j<4;j++){
            float height=111.f+61*j;
            float w=63+8*j;
            s.tube(11,5,CLOTH,gilt,[&](float u){
                float x=w*(2*u-1);return V(x,height-9*sn(pi*u),87+j*9-.0037f*x*x);},4,Y);
            for(float d:{-1.f,1.f})s.egg({d*w,height,89+j*9-.0037f*w*w},{10,10,10},gilt,METAL,12,7);
        }
    }
    V neck=trunk({0,529,31});
    rod(s,trunk({0,389,0}),neck,52,cream,FACE);
    Frame head=pose(neck,.51f*g(t,87,13)-.33f*g(t,104,9)+.52f*release,.12f+.11f*g(t,112,7)-.15f*hit-.19f*release,-.04f+.09f*hit);
    actors::head(s,head,1.23f,p+V(-46+790*release,670+749*release,442+1272*release),t,0,.26f*release,.16f+.5f*hit,.63f*hit,g(t,121,1.89f),0);
    {
        Local helmet(s,head);
        shako(s,{0,97,0},rgb(0xff4116),t,.31f*sn(t*.16f)+.69f*ring*sn((t-121)*.65f),1);
    }
    V grip=trunk({-118+28*ready,209+103*ready,333});
    Frame triangle=pose(grip-Y*98,-.14f+.072f*sn(t*.11f)+.31f*ring*sn((t-121)*1.18f),.042f+.08f*hit,.02f+.171f*ring*sn((t-121)*.685f));
    V A=triangle({0,0,0}),B=triangle({-171,-281,0}),C=triangle({171,-281,0});
    V gap=mix(A,C,.132f);
    rod(s,grip,A,3,cream,CLOTH,8);
    rod(s,grip+X*13,A-X*6,3,cream,CLOTH,8);
    for(auto q:{A,B,C,gap})s.egg(q,{13,13,13},gilt,GEM,15,7);
    for(auto edge:{std::pair(A,B),std::pair(B,C),std::pair(C,gap)})rod(s,edge.first,edge.second,13,gilt,GEM,18);
    V contact=mix(C,gap,.41f);
    V stick=trunk({364-43*ready+72*release,45+97*ready+91*release,282});
    V direction=unit(V(-.62f-.4f*ready,.98f-.43f*ready+.61f*release,.22f));
    V tip=mix(stick+direction*307,contact+X*13,strike);
    if(strike>.001f)stick=tip+unit(stick-tip)*307;
    rod(s,stick+(stick-tip)*.16f,tip,7,cream,GEM,13,6);
    s.egg(tip,{10,10,10},gilt,GEM,13,7);
    for(int i:{-1,1}){
        V hand=i<0?grip:stick;
        V shoulder=trunk({136.f*i,341,0});
        V wrist=hand+V(53*i,-41,-44);
        V elbow=hinge(shoulder,wrist,V(.91f*i,-1,0),267,244);
        sleeve(s,shoulder,elbow,wrist,62,rgb(0x136571),CLOTH);
        rod(s,wrist,hand,31,cream,CLOTH,11);
        V x=i<0?Y:unit(stick-tip);
        V y=unit(cross(Z,x));
        clasp(s,Frame{hand,x,y,cross(x,y)},cream,.97f);
    }
}
void scrim(Stage&s,int rank,float t){
    float rise=lift(t,rank);
    if(rise>=.99999f)return;
    float z=rank?rankDepth(rank)+661:1010;
    float base=rank*riser+31;
    float pitch=1117+rank*158;
    float u0=(rank%2?.5f:0);
    float lit=opening(t,rank);
    float drape=(.34f+1.3f*rise);
    auto hem=[&](float x){
        float u=x*.000125f;
        float flying=lift(t-6*sn(u*4.3f+rank)-2*sn(u*7+3*rank),rank);
        return 21+base+flying*(6941-663*cs(2.97f*u))+102*flying*sn(.047f*t+.012f*x)+21*cs(.0023f*x+rank);
    };
    Stage veil(s.w,s.h,1,t,'c');
    auto cam=s.cam;cam.lens*=.5f;cam.w2*=.5f;cam.h2*=.5f;veil.cam=cam;
    veil.grid(292,19,DUST,[&](float u,float v){
        float x=(u-.5f)*20500;
        float lower=hem(x);
        float height=8580*v;
        float roll=sn(.0051f*x-1.4f*v+.059f*t+rank);
        float wave=117*roll+71*sn(.0117f*x+.81f*v-.052f*t+rank);
        return Point(V(x+wave*(.33f+.59f*rise),lower+height,z+wave*drape+144*rise*sn(v*7+t*.21f)),cream,x/pitch+u0,height);
    });
    veil.raster<false>();
    for(int p=0;p<s.w*s.h;p++){
        auto h=veil.hits[p];
        if(h.t<0||h.depth<s.z[p])continue;
        auto q=veil.surface(h);
        float v=q.v,u=q.u+.048f*sn(t*.041f+rank);
        float aa=clamp(1.f/(h.depth*cam.lens*pitch),.001f,.05f);
        float bar=abs(frac(u)-.5f)*2;
        float wide=S(.54f+aa,.54f-aa,bar);
        float edge=S(aa*2+.044f,.024f,abs(bar-.63f));
        float stitched=S(.016f+aa,.007f,abs(bar-.81f));
        float border=S(98,85,v)+window(145,159,171,191,v);
        float thread=(.78f*ns(u*157,v*.023f)+.22f*ns(u*201,v*.14f));
        float folds=sat(.67f+.33f*dot(q.n,unit(V(-1,.44f,.92f)))+.108f*thread);
        float light=S(5600,1240,v)*.39f+.58f;
        V cloth=mix(rgb(0x250e1f),mix(rgb(0xd13920),rgb(0xf65e2f),rank*.18f),wide);
        cloth=mix(cloth,rgb(0xffd174),sat(edge+stitched+border));
        cloth*=folds*light*(1.33f-.57f*lit);
        float coverage=(.983f-.69f*lit)*(1-.18f*lit*wide)+.082f*thread;
        coverage+=.13f*edge+.33f*border+.088f*(1-pos(dot(q.n,q.view)));
        if(s.control){coverage=.31f;cloth=rgb(0x7f614b)*(.84f-.53f*lit);}
        s.color[p]=mix(s.color[p],cloth,sat(coverage));
        s.z[p]=mix(s.z[p],h.depth,sat(coverage*1.67f));
    }
}
void run(Stage&s){
    float t=s.t,openingShot=S(0,65,t),crossing=S(55,119,t),zoom=S(87,128,t);
    V eye={-1410+3490*openingShot-1790*crossing,1720+1336*openingShot-1876*crossing,8740-1270*openingShot-4470*crossing};
    V focus={-89+381*openingShot-202*crossing,1960+176*openingShot-1161*crossing,-2500+2480*crossing};
    float lens=.86f+.138f*crossing+.025f*zoom;
    s.cam=View(s.W,s.H,eye,focus,lens,{.046f*sn(.037f*t),1,0});
    Set k{s};
    k.lamp(9200,V(-4800,8800,4380),{0,1090,-970},.84f,1450);
    k.hot={1.31f,.96f,.68f};k.sky={.57f,.48f,.42f};k.kicker={1.7f,.91f,.31f};k.bounce={.47f,.18f,.12f};k.power=.84f;k.bias=.001f;
    s.def={24,10,18};
    rostrum(s,t);
    for(int j=0;j<4;j++)for(int n=-8;n<=8;n++){
        V screen=s.cam.screen({pitchX*(n+(j%2?.02f:.5f)),riser*(j+1)+1074,rankDepth(j)});
        float size=s.cam.lens*screen.z*1670;
        if(screen.x< -size*.71f||screen.x>s.W+size*.71f||screen.y< -size*.81f)continue;
        drummer(s,j,n,t);
    }
    if(t<87)conductor(s,t);
    solo(s,t);
    float strike=g(t,122,2.6f);
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        V p=q.p;
        bool foreground=p.z>2720,soloist=p.z<1160&&p.z>-746;
        float light=S(38,92,t),spot=S(91,111,t);
        float rim=pos(dot(q.n,unit(V(-.47f,.81f,-.66f))));
        float pool=S(1580,570,rad(p.x,p.z));
        if(q.mat==WALL){
            float timber=ns(.00061f*p.x,.037f*p.z);
            float plank=abs(frac(p.z/218)-.5f);
            V c=V(52,24,26)+V(76,37,14)*(1+.19f*timber-.14f*S(.43f,.5f,plank));
            c*=.68f+.32f*cs(p.x*pi/548);
            c*=.41f+.42f*light;
            c+=V(118,83,46)*(pool*(.62f+.68f*spot+.27f*strike));
            c+=V(109,61,17)*(g(p.z,1990,377)*(.23f+.21f*sn(p.x*.018f)));
            return c*((.45f+.55f*vis)*ao);
        }
        if(q.mat==LAMP)return q.c*(p.z>1400?1.79f:(.31f+.73f*light-.43f*spot));
        if(q.mat==GEM){
            V n=q.n;
            float shine=abs(dot(n,unit(V(-.51f,1,.48f))));
            return mix(rgb(0x7a390d),V(299,227,88),S(.25f,.84f,shine))+cream*(.16f+strike*.66f+p8(pos(dot(n,unit(q.view+V(-.9f,.6f,.5f)))))*.7f);
        }
        float spec=q.mat==METAL?.55f:q.mat==FACE?.14f:.084f;
        V c=k.shade(q,q.c,vis,ao,spec,q.mat==METAL?.25f:.02f,.22f);
        if(foreground){
            float bright=q.c.x>191?.79f:.46f;
            return c*bright+V(99,59,23)*(rim*rim+.15f*p4(1-dot(q.n,q.view)));
        }
        if(soloist){
            c*=.47f+.36f*light+.33f*spot;
            return c+V(63,37,8)*(rim*.47f+strike*.31f+.09f);
        }
        int row=clamp(int((p.z-first)/-depth+.5f),0,3);
        float raise=opening(t,row);
        float backlight=window(8+row*11,39+row*12,77+row*9,117+row*7,t);
        float key=(.21f+.75f*raise-.48f*spot);
        c=c*key+V(136,71,22)*(rim*(.24f+1.07f*backlight));
        c+=V(58,29,6)*(.34f*backlight+p4(1-dot(q.n,q.view))*.09f);
        return c;
    });
    for(int i=3;i>=0;i--)scrim(s,i,t);
    k.lens(6540+1273*openingShot-5156*crossing,2265+1252*openingShot-2649*crossing,6+5*zoom,.037f,.135f);
    auto bloom=s.color;
    for(auto& p:bloom)p*=S(153,259,luma(p));
    auto light=s.blur(bloom,s.w/94,2);
    for(int i=0;i<s.w*s.h;i++)s.color[i]+=light[i]*.21f;
}
}
