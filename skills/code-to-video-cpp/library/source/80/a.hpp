#pragma once
#include "tailoring.hpp"
namespace a{
using namespace venue;
using namespace clothes;
constexpr V red=rgb(0xf22127),enamel=rgb(0xfff9e8),iron=rgb(0x234564),concrete=rgb(0x63778b),gold=rgb(0xffb511);
constexpr float radius=54100,runZ=776,step=341,spacing=535;
Frame bank(float j,float i){
    float r=radius+runZ*i;
    float a=j*spacing/r;
    return pose({r*sn(a),step*i,radius-r*cs(a)},-a);
}
float fold(float x,float y,float t){
    if(x==0&&y==0)return .154f*g(t,107,5)+.13f*g(t,117,4)+S(118,129,t)-.031f*g(t,132,2.7f);
    if(x==-1&&y==0)return 1;
    V projected=bank(x,y)({0,538,0})-V(0,538,0);
    V camZ=unit(V(.056f,.362f,.931f)),camX=unit(cross(Y,camZ)),camY=cross(camZ,camX);
    float k=29220.f/(29220.f-dot(projected,camZ))/spacing;
    float px=dot(projected,camX)*k,py=dot(projected,camY)*k;
    float r=rad(px,py),a=atan2f(py,px);
    float spiral=r/5.73f-a/tau;
    bool stay=(abs(frac(spiral)-.48f)<.248f+.059f*S(-2,-9,py)&&r<15.3f&&(spiral<2.13f||a<.079f))||r<1.8f;
    float arrive=-1+1.14f*(y+14)+.23f*(x+12)+1.46f*sn(x*.39f)+.91f*cs(y*.27f);
    float drop=max(arrive+10,51+.51f*(13-r)+a*1.45f);
    float f=S(arrive,arrive+8,t)*(stay?1:S(drop+7,drop,t));
    if(!stay&&r>15.3f)f*=S(arrive+19,arrive+11,t);
    return f;
}
Frame panAt(float d){return pose({0,337,-156},0,-1.414f*d);}
void chair(Stage&s,float x,float y,float scale){
    Frame frame=bank(x,y);Local seat(s,frame);
    float d=fold(x,y,s.t);
    bool finish=scale>48;
    int nx=finish?14:6,ny=finish?10:3;
    V back=s.control?mix(enamel,red,d):enamel;
    auto shell=[&](float u,float v){
        float a=2*u-1,b=2*v-1;
        return V((224-19*p4(b))*a,548+(249-31*p8(a))*b,-204+51*a*a+21*p4(b)-83*v);
    };
    s.grid(nx,ny,CLOTH,back,430,490,shell);
    if(scale>24){
        for(float a:{0.f,1.f})s.grid(1,ny,MATTE,back*.74f,32,490,[&](float u,float v){return shell(a,v)-Z*(32*u);});
        s.grid(nx,1,MATTE,back,432,34,[&](float u,float v){return shell(u,1)-Z*(32*v);});
        box(s,{0,316,-208},{219,34,34},iron,MATTE);
        box(s,{0,139,-202},{46,139,38},iron,MATTE);
    }else{
        plane(s,{0,157,-195},X*45,Y*157,iron,MATTE);
    }
    if(finish){
        for(int j=-2;j<=2;j++)s.tube(10,5,CLOTH,back*.82f,[&](float v){
            return shell(.5f+.14f*j,.26f+.58f*v)+Z*2;
        },4,Z);
        for(int j:{-1,1}){
            rod(s,{j*221.f,338,-156},{j*247.f,338,-156},38,iron,MATTE,12);
            rod(s,{j*222.f,310,-171},{j*222.f,133,-199},22,iron,MATTE,8,16);
        }
        disk(s,{0,747,-232},X*31,Y*31,iron,MATTE,19);
        disk(s,{0,747,-231},X*17,Y*17,brass,METAL,17);
    }
    Local pan(s,panAt(s.control?0:d));
    V underside=s.control?enamel:red;
    auto shape=[&](float u,float v,float side){
        float a=2*u-1,b=2*v-1;
        float w=225-25*p8(b);
        return V(w*a,31*a*a+11*sq(b)-4*p4(b)+side*(24-8*p4(a)),v*464-24*p8(a)*b);
    };
    s.grid(nx,ny,SILK,underside,450,458,[&](float u,float v){return shape(u,v,-1);});
    s.grid(nx,ny,CLOTH,enamel,450,458,[&](float u,float v){return shape(u,v,1);});
    s.grid(nx,1,MATTE,mix(enamel*.91f,underside*.78f,S(.21f,.86f,d)),429,40,[&](float u,float v){return shape(u,1,v*2-1);});
    if(scale>17)for(float side:{0.f,1.f})s.grid(1,ny,MATTE,enamel*.67f,40,451,[&](float u,float v){return shape(side,v,2*u-1);});
    if(finish){
        for(int j=-2;j<=2;j++)s.tube(13,7,SILK,underside*.91f,[&](float u){return shape(.5f+j*.162f,.096f+.75f*u,-1)-Y*2;},[&](float u){return 7*sqrt(sat(min(u,1-u)*9));},X);
        for(float u:{.18f,.82f})s.egg(shape(u,.087f,-1),{13,5,13},iron,MATTE,9,5);
        s.tube(19,7,CLOTH,enamel,[&](float u){return shape(u,1,.72f);},6,Y);
    }
}
void spectator(Stage&s,float t){
    float d=s.control?0:fold(0,0,t);
    float reach=window(80,100,121,136,t);
    float heave=g(t,107,5.2f)+.76f*g(t,119,5);
    float recoil=S(120,133,t),rest=g(t,131,4.2f);
    float yawA=1.93f+.19f*reach-.63f*recoil;
    V hips={-514-83*reach-56*rest,761-129*reach+64*heave,192+17*reach};
    Frame body=pose(hips,yawA,.19f+.74f*reach-.19f*heave-.25f*rest,-.063f);
    for(int i:{-1,1}){
        V heel={-494+64.f*i,0,201+117.f*i};
        Frame shoe=pose(heel,1.46f+.23f*i);
        boot(s,shoe,midnight,.91f);
        V hip=body({i*106.f,11,0}),ankle=shoe({0,82,0});
        V knee=hinge(hip,ankle,unit(X*.72f+Z*(i*.67f)),418,397);
        sleeve(s,hip,knee,ankle,96,blue,CLOTH);
    }
    jacket(s,body,gold,midnight,1);
    V skull=facePoint(body);
    rod(s,body({0,413,0}),skull,49,rgb(0xc77d59),FACE);
    Frame head=pose(skull,1.62f+.38f*reach-.69f*recoil,.38f+.36f*reach-.42f*recoil,.11f*heave);
    person(s,head,{410+974*recoil,470+683*recoil,672},1.19f,rgb(0xc8895d),midnight,.15f+.51f*recoil,.77f*recoil,g(t,129,2.6f));
    {
        Local cap(s,head);
        s.egg({0,91,-6},{104,65,114},midnight,CLOTH,24,15);
        s.egg({0,64,86},{105,10,88},gold,CLOTH,25,10);
        band(s,{0,73,-6},X*101,Z*109,8,gold,CLOTH);
        s.egg({0,152,-4},{11,9,11},gold,CLOTH,10,6);
    }
    // His left hand catches the nose while his right braces the fixed back.
    for(int i:{-1,1}){
        V shoulder=body({i*142.f,407,0});
        Frame contact=panAt(d);
        V grip=contact({-129,17,468});
        if(i==1)grip={-18,804,-209};
        V idle=body({i*232.f,-108,132});
        V hand=mix(idle,grip,window(79+(i>0?1:4),99,i>0?127:124,137,t));
        if(i<0)hand+=V(-37,154,111)*rest;
        V axis=unit(mix(-Y,contact.z,reach));
        Frame glove=pose(hand,i<0?.39f:0,i<0?.27f-d*.69f:0,.13f*i);
        V wrist=hand+mix(V(0,92,-18),i<0?V(-86,48,11):V(51,64,-24),reach);
        V elbow=hinge(shoulder,wrist,i>0?V(-.58f,-1,-.84f):V(-.82f,-.66f,.71f),334,303);
        sleeve(s,shoulder,elbow,wrist,78,gold,CLOTH);
        clasp(s,glove,midnight,.97f);
        rod(s,wrist,hand,38,midnight,CLOTH,11);
        s.egg((wrist+hand)*.5f,{41,40,38},midnight,CLOTH,12,7);
    }
    // A scarf tail follows the momentum of the last pull.
    s.grid(44,4,HAIR,signalRed,367,61,[&](float u,float v){
        V a=body({0,461,-71}),b=body({62,431,-242});
        return cubic(a,b,b+V(-81,58*sn(t*.24f)+108*rest,33),b+V(-165,-31+84*sn(.23f*t)+172*rest,77),u)+V(0,64*cs(6*u),62*sn(6*u))*(v-.5f);});
    band(s,body({0,470,0}),body.x*104,body.z*97,21,signalRed,HAIR);
}
void terraces(Stage&s){
    for(int i=-18;i<=19;i++){
        s.grid(81,1,WALL,concrete,39000,776,[&](float u,float v){
            return bank((u-.5f)*81,i)(0,0,-352+776*v);});
        s.grid(81,1,WALL,iron,39000,341,[&](float u,float v){
            return bank((u-.5f)*81,i)(0,-step*v,424);});
        // Radial gap to allow a sight line through the centre. Cull seats outside the current fan.
        for(int j=-39;j<=39;j++){
            auto f=bank(j,i); V screen=s.cam.screen(f({0,430,0}));
            float size=screen.z*s.cam.lens*480/s.ss;
            if(screen.z>1.f/93||screen.x< -size*3||screen.x>s.W+size*3||screen.y< -size*3||screen.y>s.H+size*3)continue;
            if(abs(j)==19||abs(j)==20||abs(j)==32)continue;
            chair(s,j,i,size);
        }
    }
    for(int j=-40;j<=40;j++){
        Local back(s,bank(j,19));
        box(s,{0,3170,-316},{274,3130,118},iron,WALL);
        for(int k=0;k<4;k++)box(s,{0,1210+168.f*k,-171},{280,58,41},k==1?red:enamel,WALL);
        box(s,{0,3711,-151},{14,2107,51},concrete,WALL);
    }
}
void run(Stage&s){
    float t=s.t,widen=S(0,54,t),dart=S(71,115,t);
    float distance=(15710+13510*widen)*expf(-2.21f*dart);
    V aim={-2790+2790*widen-216*dart,-1010+1740*widen+104*dart,1751*(1-widen)};
    float pan=-.51f+.57f*widen+.34f*dart,tilt=.24f+.13f*widen+.09f*dart;
    V eye=aim+V(sn(pan)*cs(tilt),sn(tilt),cs(pan)*cs(tilt))*distance;
    s.cam=View(s.W,s.H,eye,aim,.96f+.071f*dart,{-.061f*(1-widen),1,0});
    Set k{s};k.lamp(distance*1.13f,aim+unit(V(-.62f,1,.46f))*distance*1.4f,aim,1.12f,1270);
    k.sky={.65f,.71f,.86f};k.bounce={.28f,.34f,.43f};k.power=.81f;k.ambient=.78f;k.bias=.001f;
    s.def=rgb(0x1d314b);
    terraces(s);spectator(s,t);
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        V base=q.c;
        if(q.mat==WALL)return k.shade(q,base*(.91f+.09f*ns(q.p.x*.016f,q.p.z*.02f)),vis,ao,.016f,0);
        if(q.mat==SILK||q.mat==CLOTH){
            float a=q.mat==SILK?.22f:.121f;
            V c=k.shade(q,base,vis,ao,a,.06f,.21f);
            if(q.mat==SILK&&base.x>180)c+=V(16,2,1);
            if(s.control&&base.x>187&&base.y<160)c=mix(c,red,.7f);
            return c;
        }
        return k.shade(q,base,vis,ao,.18f,.06f,.13f);
    });
    k.lens(distance,distance*(.52f-.28f*dart),12+9*dart,.032f,.049f);
}
}
