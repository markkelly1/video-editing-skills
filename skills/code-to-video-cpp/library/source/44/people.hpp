#pragma once
#include "craft.hpp"
namespace players {
const V ivory=rgb(0xf7e5c9),jet=rgb(0x11121f),ebony=rgb(0x241b27),wine=rgb(0x971f3a),rose=rgb(0xc24042),blush=rgb(0xf5b281),copper=rgb(0xb97652),gold=rgb(0xebae55),plum=rgb(0x432030),auburn=rgb(0x973426);
void finger(Stage&d,int m,V center,M B,float handed,V c,float scale=1,float close=.22f){
 auto palm=[&](V q,V r,M T={}){d.ell(m,center+B*(q*scale),r*scale,c,B*T,12);};
 palm({0,0,0},{.089f,.047f,.136f});
 for(int i=0;i<4;i++){
   float l=(i==3?.122f:i==1?.178f:.159f)*scale;
   V a=center+B*V{(i-1.5f)*.043f,.004f,.074f}*scale;
   M H=B*ry((i-1.5f)*.091f)*rx(close);
   V b=a+H.z*(l*.549f),e=b+(H*rx(close*.96f)).z*(l*.44f);
   d.bar(m,a,b,.024f*scale,c,7,.021f*scale);d.ell(m,b,gray(.022f*scale),c,{},8);
   d.bar(m,b,e,.022f*scale,c,7,.017f*scale);d.ell(m,e,gray(.016f*scale),c,{},7);
 }
 palm({handed*.089f,.004f,.067f},{.036f,.039f,.079f},ry(.453f*handed));
}
void anatom(Stage&d,int m,V start,V end,V cloth,float a,float b,V bulge={},float wr=.04f){
 d.loft(m,22,15,[&](float u){
   V q=mix(start,end,u)+bulge*sin(pi*u);
   float r=mix(a,b,u)*(1+.193f*bell((u-.36f)/.26f)+wr*sin(11*pi*u)*bell((u-.8f)/.139f));
   return Vertex{q,cloth,{r,.92f*r,0}};});
 d.ell(m,start,{a,a*.94f,a},cloth,{},14);
 d.ell(m,end,{b,b*.94f,b},cloth,{},14);
}
void visage(Stage&d,V c,M R,V skin,V hair,float scale,bool lady,float look=0,float lid=1,float lips=.11f){
 auto world=[&](V v){return c+R*v*scale;};
 auto piece=[&](int m,V p,V r,V hue,M B={},int n=19){d.ell(m,world(p),r*scale,hue,R*B,n);};
 // Front plane varies with the eye sockets, malar bone, jaw and chin.
 d.globe(FLESH,49,32,[&](V q,float u,float v){
    float y=q.y,cheek=bell((y+.18f)/.26f),jaw=s(-.04f,-.81f,y);
    V p{.242f*q.x*(1+.051f*cheek-(lady?.246f:.092f)*jaw),y*.345f,.226f*q.z+.098f*jaw};
    p.z+=.044f*cheek*sq(q.x)+.042f*jaw+.029f*bell((y-.19f)/.14f);
    float cheekSpot=bell((abs(q.x)-.56f)/.239f)*cheek;
    V col=mix(skin,rose,cheekSpot*(lady?.36f:.18f));
    return Vertex{world(p),col,p};},.13f);
 for(float h:{-1.f,1.f}){
   piece(FLESH,{h*.232f,-.021f,.013f},{.044f,.083f,.041f},skin,rz(-.26f*h));
   if(lady){
     piece(GOLD,{h*.236f,-.087f,.045f},gray(.037f),gold);
     piece(GLAZE,{h*.24f,-.155f,.042f},{.027f,.067f,.023f},ivory);
   }
   V eye{.098f*h,.009f,.21f};M B=ry(.297f*h);
   piece(FLESH,eye,{.084f,.043f,.018f},mix(copper,plum,.33f),B,18);
   piece(FLESH,eye+Z*.009f,{.067f,.028f*lid,.011f},ivory,B,18);
   piece(EYE,eye+B*V{.027f*look,0,.021f},{.027f,.029f*lid,.012f},ebony,B,16);
   d.tube(WOOD,12,5,[&](float u){return world(eye+B*V{h*(.156f*u-.073f),.038f*lid*sin(pi*u)+.018f*u-.009f,.022f});},jet,.011f*scale,.005f*scale);
   d.tube(WOOD,12,7,[&](float u){return world(eye+B*V{h*(.147f*u-.072f),.096f+.011f*sin(1.25f*pi*u),.026f});},hair,.016f*scale,.005f*scale);
 }
 piece(FLESH,{0,-.006f,.239f},{.038f,.098f,.049f},skin,rx(-.23f));
 piece(FLESH,{0,-.082f,.281f},{.047f,.041f,.038f},skin);
 for(float h:{-1.f,1.f}){
   piece(FLESH,{.034f*h,-.108f,.278f},{.018f,.01f,.016f},copper);
   piece(FLESH,{.043f*h,-.167f,.289f},{.055f,.022f,.021f},lady?wine:rgb(0x743132),rz(.11f*h));
 }
 piece(FLESH,{0,-.19f-lips*.022f,.291f},{.08f,.018f,.026f},lady?rose:copper);
 piece(WOOD,{0,-.179f,.302f},{.078f,.007f+.024f*lips,.017f},plum);
 // Hair parts over the temple and pulls back across the crown.
 d.grid(HAIR,46,22,[&](float u,float v){
   float a=tau*u;
   float b=mix(-1.278f+1.861f*s(-.74f,.794f,cosf(a))+.099f*sinf(3*a),1.57f,v);
   V q{cosf(b)*sinf(a),sinf(b),cosf(b)*cosf(a)};
   V p=q*V{.266f,.378f,.286f};p.z-=.045f;
   p=p*(1+.017f*cosf(22*a+v*3));
   return Vertex{world(p),hair*(1+.083f*sin(22*a+v*3)),p};},true);
 if(lady){
   piece(HAIR,{0,.016f,-.312f},{.179f,.175f,.182f},hair);
   for(int i=0;i<12;i++)piece(GLAZE,{.178f*sinf(i*tau/12),.178f*cosf(i*tau/12),-.314f},gray(.023f),ivory);
 }
}
}
