#pragma once
#include "type.hpp"
namespace Terminal {
// Our own grotesque. Cap height 6, overshoot 0.04. Both bowls are open cuts.
vector<Loop> letterA(){
 return {
  {{-2.94f,0,0},{-.87f,6,0},{.87f,6,0},{2.94f,0,0},{1.48f,0,0},{1.10f,1.26f,0},{-1.10f,1.26f,0},{-1.48f,0,0}},
  {{-.793f,2.32f,0},{.793f,2.32f,0},{0,4.888f,0}}
 };
}
vector<Loop> letterB(){
 Contour o({-2.36f,0,0});o.corner({.54f,0,0});
 o.curveTo({1.83f,0,0},{2.48f,.67f,0},{2.48f,1.765f,0});
 o.curveTo({2.48f,2.52f,0},{2.06f,3.023f,0},{1.434f,3.195f,0});
 o.curveTo({2.01f,3.39f,0},{2.232f,3.826f,0},{2.232f,4.442f,0});
 o.curveTo({2.232f,5.346f,0},{1.63f,6,0},{.47f,6,0}); o.corner({-2.36f,6,0});
 Contour h({-1.003f,3.60f,0});h.corner({.139f,3.60f,0});
 h.curveTo({.62f,3.60f,0},{.912f,3.80f,0},{.912f,4.292f,0});
 h.curveTo({.912f,4.69f,0},{.64f,4.945f,0},{.158f,4.945f,0}); h.corner({-1.003f,4.945f,0});
 Contour k({-1.003f,1.083f,0});k.corner({.254f,1.083f,0});
 k.curveTo({.837f,1.083f,0},{1.101f,1.334f,0},{1.101f,1.856f,0});
 k.curveTo({1.101f,2.334f,0},{.795f,2.594f,0},{.191f,2.594f,0});k.corner({-1.003f,2.594f,0});
 return {o,h,k};
}
vector<Loop> letter2(){
 Contour n({-1.97f,0,0});n.corner({1.962f,0,0});n.corner({1.962f,1.02f,0});n.corner({-.461f,1.02f,0});
 n.curveTo({-.010f,1.867f,0},{1.922f,2.359f,0},{1.922f,4.229f,0});
 n.curveTo({1.922f,5.354f,0},{1.19f,6.042f,0},{.003f,6.042f,0});
 n.curveTo({-1.119f,6.042f,0},{-1.896f,5.314f,0},{-1.941f,4.02f,0});n.corner({-.773f,4.02f,0});
 n.curveTo({-.74f,4.686f,0},{-.497f,5.003f,0},{-.009f,5.003f,0});
 n.curveTo({.428f,5.003f,0},{.689f,4.698f,0},{.689f,4.236f,0});
 n.curveTo({.689f,2.847f,0},{-1.965f,2.463f,0},{-1.97f,0,0},24);n.pop_back();return{n};
}
vector<Loop> letter7(){
 return {{{-1.966f,4.94f,0},{-1.966f,6,0},{1.949f,6,0},{1.949f,5.104f,0},{-.132f,0,0},{-1.47f,0,0},{.676f,4.94f,0}}};
}
vector<Loop> letterX(){
 return {{{-2.413f,0,0},{-.756f,3.096f,0},{-2.339f,6,0},{-.894f,6,0},{0,4.217f,0},{.916f,6,0},{2.342f,6,0},{.748f,3.096f,0},{2.446f,0,0},{.967f,0,0},{0,1.962f,0},{-.974f,0,0}}};
}
vector<Loop> letterL(){
 return {{{-1.843f,0,0},{-1.843f,6,0},{-.592f,6,0},{-.592f,1.109f,0},{1.876f,1.109f,0},{1.876f,0,0}}};
}
vector<Loop> aircraft(){
 Contour w({0,3.00f,0});w.curveTo({.277f,2.99f,0},{.328f,2.543f,0},{.328f,2.013f,0},7);
 w.corner({.326f,.91f,0});w.corner({2.707f,-.429f,0});w.corner({2.707f,-.989f,0});w.corner({.299f,-.329f,0});
 w.corner({.222f,-1.951f,0});w.corner({1.054f,-2.557f,0});w.corner({1.054f,-2.919f,0});w.corner({.106f,-2.67f,0});
 for(int i=int(w.size())-1;i>0;i--)w.corner({-w[i].x,w[i].y,0});return {w};
}
vector<Loop> arrow(){
 return {{{-1.08f,0,0},{-.293f,.806f,0},{.006f,.510f,0},{-.323f,.196f,0},{1.067f,.196f,0},
 {1.067f,-.196f,0},{-.323f,-.196f,0},{.006f,-.510f,0},{-.293f,-.806f,0}}};
}
struct Architecture:SignWriter {
 float t;
 static constexpr float gate=5.35f,aperture=2.74f,front=-3.75f,back=-4.49f;
 void type(Basis b,vector<Loop> p,float scale,float distance,Ink c,Ink returnColor){
  for(auto &lp:p)for(auto &v:lp)v*=scale;printType(b,p,distance,c,returnColor);
 }
 void signage(){
  // A real beam with a deep pocket behind the vane. The gate card tumbles
  // around a horizontal spindle while the red casting turns about its upright.
  Basis b=base({0,3.03f,-3.19f}).pitch(-.63f);
  auto hull=[&](float x1,float x2,float y1,float y2){
   V half={(x1+x2)*.5f,(y1+y2)*.5f,-.49f};
   box(b,half,{x2-x1,y2-y1,1.104f},snow);
  };
  box(b,{0,0,-1.018f},{7.808f,2.072f,.086f},wall);
  for(int j:{-1,1}){
    box(b,{0,j*1.001f,-.454f},{7.798f,.08f,1.095f},ink);
    box(b,{j*3.856f,0,-.454f},{.077f,2.025f,1.095f},ink);
    box(b,{0,j*.898f,-.454f},{7.651f,.126f,1.034f},snow);
  }
  hull(-3.815f,.456f,-.836f,.836f);
  hull(1.737f,1.812f,-.836f,.836f);
  hull(.454f,1.741f,-.836f,-.691f);
  hull(.454f,1.741f,.691f,.836f);
  box(b,{1.095f,0,-.618f},{1.31f,1.435f,.135f},edge);
  box(b,{2.814f,0,-.917f},{2.041f,1.76f,.071f},snow);
  for(float x:{-3.577f,3.577f}){
   V u=b.at(x,.795f,-.642f);
   rod(u,V(u.x,9.6f,u.z),.028f,steel);
   rod(u,u+Y*.47f,.044f,alu);
   beam(b.at(x,-.659f,-.258f),{x,2.413f,back-.2f},.093f,.17f,alu);
  }
  // Negative-space reveal. The plane, flight number and tile share a cap line.
  type(b.shift({-3.174f,.112f,.132f}).roll(-.655f),aircraft(),.171f,.049f,ink,edge);
  box(b,{-3.163f,-.442f,.109f},{1.f,.067f,.048f},ink);
  type(b.shift({-2.190f,-.454f,.121f}),letterL(),.143f,.035f,ink,edge);
  type(b.shift({-1.504f,-.454f,.121f}),letterX(),.143f,.035f,ink,edge);
  type(b.shift({-.649f,-.454f,.121f}),letter2(),.143f,.035f,ink,edge);
  type(b.shift({-.021f,-.454f,.121f}),letter7(),.143f,.035f,ink,edge);
  float s=ease(20,33,t);float dt=pos(t-33);
  float tick=pi*s+.113f*sn(dt*.921f)*expf(-dt*.286f);
  float turn=pi*ease(19,36,t);
  dt=pos(t-36);turn+=.142f*sn(dt*.699f)*expf(-dt*.194f);
  Basis v=b.shift({1.095f,0,.045f});

  for(int j:{-1,1})disc(v.at(j*.606f,0,.102f),v.x,.067f,.111f,alu);
  Basis tile=v.shift({0,0,.111f}).pitch(tick);
  rounded(tile,{1.145f,1.313f,.108f},.024f,ink,2);
  type(tile.shift({0,-.459f,.066f}),letterA(),.153f,.012f,snow,wall);
  type(tile.pitch(pi).shift({0,-.459f,.066f}),letterB(),.153f,.012f,snow,wall);
  Basis pole=b.shift({2.815f,0,.217f});
  for(float j:{-1,1}){
   box(pole,{0,j*.909f,-.114f},{.23f,.117f,.338f},edge);
   disc(pole.at(0,.831f*j,0),pole.y,.073f,.08f,alu);
   disc(pole.at(0,.511f*j,0),pole.y,.029f,.619f,steel);
  }
  Basis vane=pole.yaw(turn);
  type(vane.shift({0,0,.094f}),arrow(),.832f,.188f,redEdge,redEdge);
  type(vane.shift({0,0,.101f}),arrow(),.832f,.019f,ember,ruby);
  type(vane.roll(pi).yaw(pi).shift({0,0,.101f}),arrow(),.832f,.019f,ember,ruby);
 }
 // Fluted aluminum gate lining, rollers in a steel lintel, closing signal bar.
 float openAmount(int side)const{
   if(side<0)return 1;
   return ease(31,51,t)*(1-.659f*ease(108,124,t)+.049f*ease(124,128,t)-.390f*ease(131.6f,136.45f,t));
 }
 void portal(int s){
  float x=s*gate,clear=openAmount(s),w=aperture*.5f,h=3.72f;
  bool warn=s==1&&(clear<.433f||(t>=95&&t<101)||t>=106);
  for(int j:{-1,1}){
   float l=x+j*(w+.094f), trim=back+.039f;
   // Keep the lighting strip flush with the wall below the overhanging lintel.
   box({l,h*.5f,trim-.43f},{.188f,h,.91f},edge);
   box({l,h*.5f,trim+.035f},{.135f,h,.044f},alu);
   box({x+j*(w+.018f),h*.5f,trim-.19f},{.035f,h,.476f},steel);
   box({x+j*(w+.009f),h*.5f,trim-.23f},{.027f,h,.067f},lamp);
   float tx=x+j*w*(.5f+clear);
   box({tx,h*.5f,back-.219f},{w,h,.17f},steel);
   box({tx,h*.5f,back-.120f},{w-.058f,h-.16f,.031f},window);
   box({tx,1.369f,back-.097f},{w,.156f,.023f},warn?ruby:brushed);
   box({tx- j*(w*.5f-.024f),1.87f,back-.095f},{.048f,3.74f,.037f},ink);
   box({x+j*(w+.097f),1.223f,trim+.071f},{.146f,.389f,.041f},dark);
   box({x+j*(w+.097f),1.314f,trim+.096f},{.056f,.034f,.018f},warn?ember:lamp);
  }
  box({x,h+.094f,front-.46f},{2*w+.376f,.188f,1.13f},edge);
  box({x,h+.126f,front+.115f},{2*w+.399f,.196f,.117f},alu);
  box({x,h+.309f,front-.01f},{2*w+.378f,.238f,.413f},ink);
  box({x,h+.307f,front+.20f},{2*w-.08f,.08f,.04f},warn?ember:lamp);
  box({x,.007f,front-.364f},{2*w,.015f,.797f},alu);
  box({x,.009f,front+.43f},{2*w+.35f,.021f,.075f},ruby);
  for(int j:{-1,1}){
   box({x+j*(w+.111f),2,back-5.04f},{.19f,4.04f,10},alu);
   for(int k=0;k<7;k++){
    box({x+j*w,1.176f,back-1.207f*k-.827f},{.052f,.15f,1.05f},dark);
    box({x+j*(w-.021f),2.707f,back-1.207f*k-.827f},{.06f,1.469f,1.15f},window);
   }
  }
  box({x,2.045f,front-10.13f},{2*w+.43f,4.09f,.211f},window);
  box({x,.006f,front-5.237f},{2*w+.06f,.01f,9.73f},Ink(0xb5bfc5,matt));
 }
 void hall(){
  box({0,-.227f,0},{72,.454f,70},Ink(0xf6f8f8,baseTile));
  float l=gate-aperture*.5f-.19f, r=gate+aperture*.5f+.19f;
  auto panel=[&](float x,float w){
   box({x,5,back-.419f},{w,10,.838f},wall);
   box({x,.12f,back+.075f},{w,.24f,.152f},alu);
   box({x,.272f,back+.013f},{w,.075f,.025f},steel);
  };
  panel(0,2*l);
  for(int s:{-1,1}){
   float x=s*gate;
   panel(s*(r+8),16);
   box({x,6.94f,back-.42f},{aperture+.38f,6.126f,.84f},wall);
   box({x,4.191f,front-.538f},{aperture+.38f,.471f,1},wall);
   portal(s);
   float factor=control?.245f:.867f;
   type(base({s*9.866f,control?3.379f:.238f,back+(control?.061f:.940f)}),s==-1?letterA():letterB(),factor,control?.066f:.976f,ink,edge);
  }
  box({0,6.155f,back+.02f},{57,.093f,.204f},brushed);
  box({0,6.271f,back+.14f},{57,.173f,.18f},steel);
  for(int k=-10;k<10;k++){
   box({k*2.558f,8.203f,back+.026f},{2.53f,3.704f,.039f},window);
   box({k*2.558f+1.279f,8.21f,back+.077f},{.043f,3.724f,.251f},alu);
  }
  signage();
 }
 Architecture(float time):t(time){}
};
}
