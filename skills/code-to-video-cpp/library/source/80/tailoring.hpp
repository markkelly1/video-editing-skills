#pragma once
#include "venue.hpp"
#include "costumes.hpp"
namespace clothes{
using namespace actors;
constexpr V midnight=rgb(0x13203d),blue=rgb(0x183c79),signalRed=rgb(0xe92923),amber=rgb(0xffaa06),ivory=rgb(0xfbf5df),brass=rgb(0xe2a446),leather=rgb(0x42201c);
inline void jacket(Stage&s,Frame body,V main,V trim,float size=1,bool feminine=false){
    Local fit(s,scaled(body,size));
    s.grid(43,38,CLOTH,main,930,537,[&](float u,float v){
        float a=tau*u;
        float w=cue(v,{{0,163},{.18f,156},{.33f,feminine?108.f:139.f},{.62f,152},{.81f,187},{.91f,169},{1,48}});
        w*=1+.031f*sn(7*a+v*9)+.042f*sn(71*v+sn(a*4)*4)*g(v,.29f,.23f);
        float z=.69f*w*cs(a)+8*sn(v*pi);
        return V(w*sn(a),v*539-44-23*sq(sn(a))*v,z);},true);
    band(s,Y*21,X*163,Z*112,17,trim,CLOTH);
    band(s,Y*458,X*99,Z*92,24,trim,CLOTH);
}
inline void boot(Stage&s,Frame f,V c,float k=1){
    Local shoe(s,scaled(f,k));
    rounded(s,{0,65,54},{60,62,131},.68f,c,MATTE,22,14);
    rounded(s,{0,13,54},{63,15,134},.48f,c*.48f,MATTE,24,10);
    s.egg({0,100,5},{63,64,62},c,MATTE,18,10);
    for(int i=0;i<3;i++)rod(s,{-36,120-i*5.f,53+26.f*i},{36,120-i*5.f,53+26.f*i},4.1f,ivory,CLOTH,6);
}
inline void clasp(Stage&s,Frame f,V c,float scale=1){
    Local glove(s,scaled(f,scale));
    s.egg({0,16,-28},{48,41,33},c,FACE,18,9);
    for(int i=0;i<4;i++){
        float x=i*19-28;
        digit(s,{{x,36,-33},{x,36,13},{x,12,34},{x,-18,27},{x,-27,2}},10.9f,c);
    }
    digit(s,{{-21,26,-31},{-37,4,-34},{-24,-22,-28},{-6,-23,-11}},13,c);
}
inline void person(Stage&s,Frame f,V aim,float k,V skin,V hair,float laugh=0,float smile=.4f,float blink=0,bool femme=false,float wind=0){
    Local skull(s,scaled(f,k));
    Player p{s,{},(V){}};p.gaze=f.inverse(aim)/k;
    p.age=femme?.04f:.61f;p.skin=skin;p.flush=skin*V(.95f,.68f,.61f);p.iris=midnight;
    p.brow=hair;p.makeup=femme?.97f:.06f;p.rouge=femme?rgb(0xad1b2f):skin*V(.72f,.32f,.37f);
    p.laugh=laugh;p.smile=smile;p.blink=blink;p.arch=.41f*laugh;p.leanness=.41f;p.light=true;
    p.head();
    s.egg({0,57,-21},{79,62,79},hair,HAIR,23,14);
    s.egg({0,12,-57},{76,84,46},hair,HAIR,23,14);
    for(int d:{-1,1}){
        s.egg({68.f*d,38,-17},{14,35,46},hair,HAIR,13,7);
        if(femme)s.egg({d*79.f,-25,2},{7,8,7},brass,METAL,9,5);
    }
    if(femme){
        s.egg({0,87,-73},{54,54,49},hair,HAIR,23,16);
        for(int j=-4;j<=4;j++){
            V root={j*7.f,58,-68};
            s.tube(19,8,HAIR,hair,[&](float u){
                return cubic(root,V(j*17,63,-112),V(j*7,-56+48*wind,-136),V(j*9+38*wind,-111+43*wind,-144),u);
            },[&](float u){return (14-8*u)*sqrt(sat(10*(1-u)));});
        }
    }else{
        for(int j=-3;j<=3;j++)s.egg({j*17.f,73+4*cs(j),41},{24,25,31},hair,HAIR,11,6);
    }
}
inline V facePoint(Frame f){return f({0,611,37});}
}
