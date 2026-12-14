#pragma once
// Cast, material and lens tools brought forward from our Unit 63.
// The curved, hand-held plates and all changes in exposure are modelled here.
#include "cast.hpp"
namespace studio {
using namespace cast;
constexpr V ash=rgb(0x28232c),brass=rgb(0xd59e49),cream=rgb(0xffedd2),wine=rgb(0x60252e),jade=rgb(0x23505a),skin=rgb(0xd68b62),ink=rgb(0x150e1c),silver=rgb(0xbebfc4);
inline void grip(Stage& s,Frame plane,V edge,float d,float size=1,V complexion=skin){
    // The rim sits between thumb and index. Thumb and nail follow the held
    // edge, other fingers press behind and the wrist exits below the image.
    Local l(s,plane.child(Frame{edge,X*(d*size),Y*size,Z*size}));
    s.egg({33,-43,-13},{35,56,26},complexion,FACE,23,17,pose({},0,-.1f,.38f));
    limb(s,{68,-195,-72},{50,-139,-48},{47,-65,-21},48,42,31,complexion,FACE,false,13);
    for(int i=0;i<4;i++){
        V a(21,9-i*15,-18),b(-1,20-i*14,-19),c(-28+2*i,23-i*14,-13);
        limb(s,a,b,c,10,9,7,complexion,FACE,false,10);
        s.egg(c,{8,7,7},complexion,FACE,12,9);
    }
    Frame f=pose({},-.06f,.11f,.81f);
    V base(25,-38,7),joint(7,-10,16),tip(-9,5,12.8f);
    limb(s,base,joint,tip,17,14,12.7f,complexion,FACE,false,18);
    s.egg(tip,{12,14,11.5f},complexion,FACE,22,15,f);
    s.egg(tip+V(2,-3,10),{8.9f,11.3f,3.2f},mix(complexion,cream,.39f),FACE,26,13,f);
    s.egg(tip+V(-4,4,9),{7.4f,4,2.6f},mix(complexion,cream,.64f),FACE,15,8,f);
    for(int i=0;i<3;i++)s.tube(12,5,FACE,complexion*.84f,[&](float v){return V(3+v*14+i*1.7f,-21+12*v-2.2f*i,27+sn(pi*v));},.35f);
}
inline void littlePearls(Stage& s,Frame skull){
    for(float d:{-1.f,1.f}){
        V p=skull(80*d,-28,6);
        s.egg(p,{5.7f,5.7f,5.7f},brass,METAL,10,7);
        ring(s,p-Y*12,X*7,Y*12,1.2f,brass,METAL,19,5);
        s.egg(p-Y*23,{6,7,6},cream,GEM,11,8);
    }
}
inline void lapels(Stage& s,Frame top,V cloth,V shirt=cream){
    Local l(s,top);
    s.grid(22,14,LINEN,shirt,145,239,[&](float u,float v){return V((u-.5f)*(164-153*v),-18-217*v,74+42*sn(v*1.7f));});
    for(float d:{-1.f,1.f}){
        s.grid(17,16,CLOTH,cloth,81,289,[&](float u,float v){
            return V(d*(137-126*v-u*63*(1-v)),7-262*v-23*u,57+71*sn(v*1.6f)+14*u);
        });
        s.egg({26*d,-45,98},{32,19,11},ink,SILK,15,9,pose({},-.1f*d,0,-.15f*d));
    }
    s.egg({0,-45,106},{13,13,9},wine,SILK,13,8);
    for(int i=0;i<3;i++)s.egg({0,-87-i*42.f,103.f+i*8},{4,4,4},ash,GEM,9,6);
}
}
