#pragma once
#include "dance.hpp"
namespace waltz {
void regatta(Stage&s,float x,float z,float height,int seed){
    Local l(s,pose({x+.61f*s.t,0,z},-.75f+.36f*sn(float(seed)),.023f*sn(9*s.t+seed),-.048f));
    float h=height;
    const V hull=rgb(0x374b68);
    s.grid(30,8,BOAT,[&](float u,float v){
        float f=2*u-1;
        return Point({.415f*f*h,h*(.037f+.023f*f*f-.079f*sn(pi*v)*(1-f*f)),h*(v-.5f)*.23f*(1-f*f)},hull,u,v);
    });
    s.stick({0,0,0},Y*h,.007f*h,hull,BOAT,5);
    for(int side:{-1,1}){
        float a=float(side);
        s.grid(10,14,SAIL,[&](float u,float v){
            float w=(side==1?.291f:.349f)*h*(1-v);
            return Point({a*(.014f*h+u*w),h*(.081f+v*(side>0?.702f:.869f)+.053f*u*(1-v)),sn(u*pi)*w*.26f},
                side>0&&seed==1?rgb(0xff8b62):side>0?rgb(0xffedc9):rgb(0xfffcdf),u,v);
        });
    }
    s.grid(8,2,ROSE,[&](float u,float v){return Point({-.148f*u*h,(1+.04f*(v-.5f)*(1-u)+.008f*sn(10*u-17*s.t))*h,0},pink);});
}
void distance(Stage&s){
    R r{217};
    s.grid(60,27,SKY,[&](float u,float v){return Point({110*(u-.5f),v*54-14,-66},ivory,u,v);});
    for(int i=0;i<59;i++){
        float x=-30+i*1.09f,y=r(.93f,2.67f),z=r(-46,-34);
        V hue=mix(rgb(0x96abac),rgb(0x92a8ce),r());
        orb(s,{x,.02f,z},{r(2,5),y,r(2,4)},hue,BANK,9);
        if(i%3==0){
            float height=r(1.12f,3.38f);
            box(s,{x,height*.5f,z+3},{1.12f,height*.5f,1.4f},mix(rgb(0xfde2a8),rgb(0xeeb6b3),r()),BANK);
            box(s,{x,height,z+3},{1.22f,.319f,1.6f},rgb(0xbe7f76),BANK,pose({},.03f,.21f));
        }
    }
    for(int i=0;i<112;i++){
        float x=r(-20,20),h=r(.33f,.98f)+.42f*sn(x*1.3f),z=r(-31,-25);
        if(i%11<3)h+=r(.6f,2.91f);
        orb(s,{x,h*.34f,z},{r(.28f,.95f),h,r(.76f,1.2f)},mix(rgb(0x52917d),rgb(0x94ae6a),r()),BANK,7);
    }
    for(int i=0;i<2;i++){
        float x=i==0?-11.5f:7.f,h=i==0?4.6f:3.15f;
        box(s,{x,h*.5f,-33},{.52f,h*.5f,1},rgb(0xffdc9e),BANK);
        cylinder(s,{x,h,-33},{x+.1f,h+2.2f,-33},.79f,.03f,rgb(0x68779b),BANK,7);
    }
    regatta(s,-3.07f,-8.25f,2.52f,2);
    regatta(s,-6.97f,-13.25f,2.06f,1);
    regatta(s,5.68f,-11.25f,2.3f,3);
    regatta(s,2.55f,-14.72f,1.261f,4);
}
void leaf(Stage&s,V p,V axis,float w,V hue,int m=LEAF){
    V side=unit(cross(axis,Z+.31f*Y))*w;
    s.grid(3,2,m,[&](float u,float v){
        float h=(1.03f-sq(2*u-1));
        return Point(p+axis*u+side*((2*v-1)*h)+Z*(w*h*sn(pi*v)),hue*(.87f+.22f*v),u,v);
    });
}
void branch(Stage&s,V p,V d,int depth,float radius,R&r){
    V bend=r.v(-1,1)*.126f;
    cord(s,[&](float v){return offset(p,p+d,bend,v,1);},radius,radius*(depth?.58f:.12f),mix(rgb(0x433142),rgb(0x76504a),r()),BARK,depth?6:3,depth?8:5);
    if(depth>0){
        for(int i=0;i<3;i++){
            float f=i==2?1:r(.52f,.89f);
            V dir=d*.51f+V(r(-1,1),r(-.59f,1),r(-1,1))*(depth==3?1.04f:.54f);
            branch(s,offset(p,p+d,bend,f,1),dir,depth-1,radius*.511f,r);
        }
    }else{
        V g=p+d;
        float wobble=.029f*sn(11*s.t+g.x*7);
        V b=mix(rgb(0x285d5a),rgb(0x91a949),r());
        if(g.y>2.55f)orb(s,g,{.44f,.29f,.46f},b,LEAF,9);
        for(int j=0;j<24;j++){
            V q=mix(p,g,r(.33f,1.17f))+r.v(-.28f,.28f);
            V hue=mix(b,r()>.5f?rgb(0xe2de65):rgb(0x489457),r());
            V a={r(-.24f,.24f),r(-.19f,.19f),r(-.26f,.26f)};
            leaf(s,q,a+X*wobble,r(.04f,.117f),hue);
        }
    }
}
void lindens(Stage&s){
    R rng{2550};
    for(int j:{-1,1}){
        int k=j<0?1:0;
        V p(j*(k?3.31f:3.89f),-.03f,k?-2.42f:-2.8f),joint=p+V(-j*.224f,1.984f,.44f);
        cord(s,[&](float u){return offset(p,joint,V(j*.195f,.03f,.13f),u,1);},.29f,.143f,rgb(0x5a4141),BARK,10,11);
        branch(s,joint,{-j*1.12f,.78f,.24f},3,.14f,rng);
        branch(s,joint,{j*.55f,1.073f,.48f},2,.125f,rng);
    }
    // A garland of paper lamps sweeps across the distant bank.
    auto chain=[&](float u){return V(-4+u*8,3.46f-.74f*sn(pi*u)+.128f*sn(8*u),-2.15f-1.65f*u);};
    cord(s,chain,.007f,.009f,navy,POLE,34,5);
    for(int i=0;i<16;i++){
        float f=i/16.f;
        V p=chain(f),a=p-Y*(.131f+.029f*sn(23*f))+X*.043f*sn(11*s.t+9*f);
        s.stick(p,a,.007f,navy,POLE,4);
        V c=i%3==2?rgb(0xff6e55):i%3==0?rgb(0xffecb2):rgb(0xfda8aa);
        orb(s,a,{.071f,.099f,.071f},c,LIGHT,12);
        cylinder(s,a-Y*.085f,a-Y*.11f,.028f,.03f,gold,POLE,6);
        cord(s,[&](float u){return a-Y*(.106f+.061f*u)+X*(u*.029f*sn(9*s.t+f));},.011f,.014f,pink,POLE,3,4);
    }
}
void chair(Stage&s,V p,float a){
    Local loc(s,pose(p,a));V c=rgb(0xa45d40);
    for(int j:{-1,1}){
        arc(s,{j*.157f,.438f,-.139f},{j*.184f,.28f,-.202f},{j*.217f,0,-.208f},.014f,c,CAFE);
        arc(s,{j*.151f,.429f,.157f},{j*.152f,.21f,.176f},{j*.183f,0,.203f},.015f,c,CAFE);
    }
    s.tube(22,6,CAFE,c,[&](float u){return V(.189f*cs(pi*u),.4f+.432f*sn(pi*u),-.171f-.13f*sn(pi*u));},.017f);
    s.tube(19,5,CAFE,c,[&](float u){return V(.117f*cs(pi*u),.402f+.364f*sn(pi*u),-.172f-.124f*sn(pi*u));},.011f);
    cylinder(s,{0,.408f,0},{0,.441f,0},.199f,.204f,rgb(0xf2c47c),CAFE);
}
void tables(Stage&s){
    for(int j:{-1,1}){
        V p=j>0?V(2.09f,0,-.624f):V(-2.64f,0,-.94f);
        V timber=rgb(0x73464b);
        for(int i=0;i<3;i++){
            float a=2*pi*i/3-.24f;
            arc(s,p+Y*.3f,p+orient(a,.298f,.27f),p+orient(a,0,.24f),.023f,timber,CAFE);
        }
        s.stick(p,p+Y*.75f,.029f,timber,CAFE);
        cylinder(s,p+Y*.732f,p+Y*.773f,.429f,.435f,ivory,CAFE,24);
        s.grid(58,8,CLOTH,[&](float u,float v){
            float f=u*tau;
            return Point(p+orient(f,.774f-v*(.128f+.155f*sq(cs(2*f+.4f))),.435f+(.019f*sn(19*f)+.02f)*v),gauze,u,v);
        });
        V vase=p+Y*.763f;
        lathe(s,vase,.18f,[](float t){return knots(t,{.053f,.07f,.063f,.033f,.039f});},rgb(0x398fa0),CAFE);
        for(int i=0;i<20;i++){
            float h=noise(i)*.145f;
            V q=vase+orient(i*2.4f,.255f+.08f*noise(i+29),h);
            s.stick(vase+Y*.127f,q,.005f,rgb(0x619348),CAFE,4);
            orb(s,q,gray(.028f+.032f*noise(i+8)),i%3?pink:ivory,FLOWER,8);
        }
        for(int i:{-1,1}){
            V q=vase+V(.208f*i,.015f,.094f);
            cylinder(s,q,q+Y*.11f,.026f,.049f,rgb(0xffd59c),CAFE,9);
        }
        chair(s,p+V(-j*.57f,0,-.157f),j*.99f);
        chair(s,p+V(j*.44f,0,.49f),-2.02f*j);
        if(j<0)continue;
        V post=p+V(.73f,0,-.906f);
        s.stick(post,post+Y*2.42f,.019f,timber,POLE);
        for(int i=0;i<16;i++){
            V c=i%2?rgb(0xf25350):ivory;
            s.grid(4,7,CLOTH,[&](float u,float v){
                float a=(i+u)*tau/16.f,d=sat(v*1.18f);
                return Point(post+orient(a,2.39f-.39f*d-.028f*sq(sn(pi*u))*d-max(0.f,v-.86f)*.71f,1.33f*d),c,u,v);
            });
        }
        orb(s,post+Y*2.39f,{.04f,.084f,.04f},gold,POLE);
    }
}
void rosebush(Stage&s,V p,int seed){
    R r{seed};
    for(int j=0;j<15;j++){
        V a=p+V(r(-.33f,.33f),r(.18f,.69f),r(-.27f,.27f));
        a.x+=.038f*sn(13*s.t+j);
        arc(s,p,mix(p,a,.54f)+X*.114f,a,.006f,rgb(0x43643e),STEM,5);
        for(int i=0;i<9;i++){
            V o=mix(p,a,r(.2f,.91f));
            leaf(s,o,r.v(-.162f,.162f),r(.042f,.072f),mix(rgb(0x144e48),rgb(0x8ba33e),r()));
        }
        for(int i=0;i<6;i++)orb(s,a+r.v(-.052f,.052f),gray(r(.025f,.051f)),mix(rgb(0xe22949),rgb(0xff7188),r()),FLOWER,7);
    }
}
void petals(Stage&s){
    R r{5871};
    for(int i=0;i<109;i++){
        float phase=r(0,2.1f),k=phase+s.t;
        V p={r(-3.2f,2.8f)+.74f*s.t+.28f*cs(15*k),r(.04f,3.92f)-s.t*1.74f+.064f*sn(24*k),r(-2.06f,1.8f)+.205f*sn(13*k)};
        float a=r(-pi,pi);
        if(p.y<.009f)p.y=.009f;
        float f=S(.009f,.13f,p.y);
        orb(s,p,{.012f,.003f,.023f},i%3==0?ivory:rgb(0xff8a88),FALLING,6,pose({},a+14*s.t,f*cs(19*k),f*sn(16*k)));
    }
}
void floor(Stage&s){
    s.grid(48,42,PAVING,[&](float u,float v){return Point({(u-.5f)*10,0,mix(-3.6f,5.64f,v)},ivory,u,v);});
    s.grid(56,20,RIVER,[&](float u,float v){return Point({(u-.5f)*46,0,mix(-59.f,-3.6f,v)},ivory,u,v);});
}
}
