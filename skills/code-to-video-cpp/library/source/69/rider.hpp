#pragma once
#include "forms.hpp"
struct Actress{
 Atelier& s;
 Ink skin,rouge,hair,pupil,pearl,brow;
 void face(Basis b,float blink,float look,float rise,float smile){
  // Skull planes, tapering chin and a bridge turned in the same frame as both eyes.
  s.loft(b,{{-.149f,.024f,.039f,.054f},{-.134f,.051f,.059f,.041f},{-.098f,.081f,.079f,.027f},{-.069f,.098f,.091f,.023f},{-.036f,.112f,.102f,.017f},{-.003f,.109f,.107f,.014f},{.048f,.109f,.111f,.011f},{.097f,.101f,.108f},{.137f,.062f,.079f},{.151f,.028f,.034f}},skin,35,.941f);
  s.globe(b,{0,.044f,-.046f},{.124f,.132f,.132f},hair,26,18);
  for(int k:{-1,1}){
   s.globe(b,{k*.109f,-.037f,-.004f},{.019f,.034f,.021f},skin,15,9);
   s.ball(b.at(k*.122f,-.068f,.003f),.011f,pearl,12,8);
   Basis e=b.shift({k*.047f,-.011f,.108f}).yaw(k*.316f).roll(k*.082f);
   float h=.0157f*(1-blink)+.001f;
   s.globe(e,{0,0,-.003f},{.028f,h,.012f},pearl,18,10);
   s.globe(e,{look*.011f,rise*h*.404f,.006f},{.0127f,h*.919f,.006f},pupil,14,10);
   if(blink<.6f)s.ball(e.at(look*.011f-.004f,h*.248f,.012f),.0036f,pearl,8,6);
   s.bow(e.at(-k*.027f,0,.003f),e.at(-k*.005f,h*1.424f,.014f),e.at(k*.017f,h*1.276f,.013f),e.at(k*.035f,.002f,.001f),.0016f,.0041f,hair,11,6);
   float v=.028f+.011f*rise;
   s.bow(e.at(-k*.022f,v,.002f),e.at(k*.003f,v+.013f,.003f),e.at(k*.026f,v+.006f,0),e.at(k*.037f,v-.003f,-.009f),.004f,.0018f,brow,9,6);
   s.bow(b.at(0,-.093f,.107f),b.at(k*.013f,-.087f,.111f),b.at(k*.022f,-.096f,.108f),b.at(k*.034f,-.092f+.008f*smile,.102f),.006f,.002f,rouge,8,6);
   for(int j=0;j<3;j++){
    V p=b.at(k*(.106f+.006f*j),-.018f+j*.037f,-.023f-.028f*j);s.globe({p},O,{.027f,.074f,.038f},hair,15,9);
   }
  }
  s.globe(b,{0,-.102f,.106f},{.019f,.005f,.004f},rouge,14,7);
  s.loft(b.shift({0,-.036f,.115f}),{{-.031f,.012f,.008f,.005f},{-.022f,.018f,.016f,.012f},{-.013f,.013f,.015f,.011f},{.054f,.012f,.007f,-.002f}},skin,12);
 }
 void hand(V p,V direction,V normal,Ink ink,float curl,float size=1){
  Basis b=along(p,p+direction,normal);
  s.globe(b,{0,.031f*size,0},V(.036f,.055f,.021f)*size,ink,16,11);
  for(int j=0;j<4;j++){
   float k=(j-1.5f)/1.5f;V q=b.at(k*.026f*size,.068f*size,0);
   float length=(.077f-.014f*abs(k))*size;
   s.bow(q,q+b.y*length*.476f,q+b.y*length*(.87f-.214f*curl)+b.z*(length*.419f*curl),q+b.y*length*(1.f-.866f*curl)+b.z*(length*.665f*curl)+b.x*.009f*k*(1-curl),.0093f*size,.006f*size,ink,8,6);
  }
  s.bow(b.at(-.026f*size,.008f*size),b.at(-.048f*size,.021f*size),b.at(-.047f*size,.049f*size,.027f*size),b.at(-.021f*size,.061f*size,.047f*size),.014f*size,.009f*size,ink,8,6);
 }
};
