#pragma once
#include "atelier.hpp"
namespace weight{
const V paper=rgb(0xf1eedf),red=rgb(0xd93221),black=rgb(0x151619),blue=rgb(0x114278),saffron=rgb(0xe1a228),brick=rgb(0xa53c2f);
void prism(Stage&s,V a,V b,V c,float thick,V colour,Material mat){
 V p=Z*thick;
 plane(s,a,b,c,c,colour,mat);
 plane(s,a-p,b-p,c-p,c-p,colour,mat);
 plane(s,a,b,b-p,a-p,colour,EDGE);
 plane(s,b,c,c-p,b-p,colour,EDGE);
 plane(s,c,a,a-p,c-p,colour,EDGE);
}
void wall(Stage&s,float t){
 // The bottom left corner crosses this sill on frame 59, thirty thousandths behind the lip.
 V impact={-2.52f,-.783f,.357f};
 vector<V> edge={{-.83f,.116f},{.11f,.116f},{1.11f,.116f},{1.10f,-.399f},{1.117f,-1.046f},{1.11f,-1.535f},{.377f,-1.54f},{-.286f,-1.56f},{-.822f,-1.545f},{-.833f,-.924f},{-.83f,-.381f}};
 for(int i=0;i<edge.size();i++){
   V a=edge[i],b=edge[(i+1)%edge.size()],o=(a+b)/3;
   float q=pos(t-(59.f+noise(i,93)*1.8f)/143)*2.49f;
   float thrust=1.7f+1.14f*noise(i,55);
   V v=unit(o)*V(thrust,.877f,0)+V(-.067f,-.28f,.57f*noise(i,108));
   V center=impact+o+v*q-Y*(1.84f*sq(q));
   float sign=i%2==0?-1.f:1.f;
   Local shard(s,pose(center,sign*(.957f+.563f*noise(i,15))*q,-(.72f+randpm(i,46))*q,q*1.44f*randpm(i,7)));
   prism(s,-o,a-o,b-o,.595f,rgb(0xfdfdf5),PAINT);
 }
}
void run(Stage&s){
 float t=s.t,glide=S(-.17f,1.2f,t),jump=S(.50f,.821f,t);
 float angle=-.191f-.099f*sn(pi*S(0,.29f,t))-.11f*S(.14f,.291f,t);
 float spin=S(.283f,.524f,t);
 angle+=.778f*spin+.011f*g(t,.531f,.028f)-.062f*g(t,.651f,.048f)+.018f*sn(43*t)*S(.6f,.7f,t);
 V pivot={-.66f,-.284f,0};
 s.cam=View(s.W,s.H,{-1.96f+3.48f*glide,1.12f+.64f*jump,14.6f-1.21f*jump},{.15f+.147f*jump,.026f+.929f*jump,0},1.66f-.144f*jump);
 s.shadows(1472,s.control?V(-8.6f,16.2f,22.3f):V(-3.4f,4.2f,26.03f),{0,0,-.17f},2.85f);
 s.def=paper;
 block(s,{0,1.5f,-.941f},{23,17,.25f},paper,FIELD);
 // A narrow passing moment of perspective is enough to identify each solid.
 {
   Local beam(s,pose(pivot,0,0,angle));
   block(s,{.872f,0,.091f},{4.802f,.273f,.448f},black);
   block(s,{-1.512f,.296f,.03f},{.77f,.843f,.59f},black);
   block(s,{-.92f,.213f,-.08f},{.61f,.061f,.16f},saffron);
 }
 {
  Local fulcrum(s,pose(pivot,0,0,-.52f));
  block(s,{0,-.093f,-.354f},{.363f,3.24f,.408f},blue);
  block(s,{.41f,.341f,-.416f},{.054f,2.66f,.243f},black);
  block(s,{.589f,.328f,-.353f},{.101f,.61f,.16f},brick);
  spindle(s,{0,0,-.7f},{0,0,.369f},.104f,.104f,black,MATTE,35);
 }
 {
  Local note(s,pose({-2.619f,-1.187f,-.61f},0,0,.325f));
  block(s,{},V(2.244f,.432f,.226f),saffron);
  block(s,{.37f,.459f,0},{1.34f,.065f,.102f},black);
 }
 wall(s,t);
 {
  Local cadence(s,pose({-2.68f,.879f,-.571f},0,0,-.402f));
  block(s,{},V(1.376f,.144f,.135f),saffron);
  block(s,{.32f,.189f,0},V(.82f,.041f,.145f),brick);
  block(s,{.63f,.283f,0},V(.21f,.04f,.18f),black);
 }
 // Retain the launch tangent and the footprint's lowest corner as it teeters.
 float rock=(.088f*sn(25*t)-.096f*S(.111f,.296f,t))*(1-S(.29f,.459f,t));
 float launch=pos((t-.504f)/.496f);
 float half=.416f;
 float offset=half*(abs(sn(rock))+abs(cs(rock)));
 V seat=pivot+roll({2.694f+.06f*sn(13*t),.136f+offset,.136f},angle);
 float theta=-.301f+.778f*S(.283f,.524f,.504f)+.011f*g(.504f,.531f,.028f)-.062f*g(.504f,.651f,.048f);
 V liftoff=pivot+roll({2.694f+.06f*sn(13*.504f),.136f+half,.136f},theta);
 V center=launch<=0?seat:liftoff+V(-.57f*launch,1.64f*launch-.65f*sq(launch),.166f*launch);
 {
   Local traveller(s,pose(center,launch*.122f,-.086f*launch,launch<=0?angle+rock:theta-.864f*launch));
   block(s,{},V(2*half,2*half,.654f),red,GEM);
 }
 s.develop([&](Surface a,int x,int y){
   V n=a.n,p=a.p,c=a.c;
   float lighting=dot(n,unit(s.light.f.p-p)),occlusion=1-s.visibility(p,.014f);
   if(s.control){
     float rim=pos(dot(n,unit(V(.61f,.27f,-.26f))));
     return c*(.48f+.55f*pos(lighting)*(1-occlusion)+.173f*rim)+V(11,14,24)*(.32f*(1-lighting));
   }
   if(a.mat==FIELD)c=mix(c,rgb(0x939495),.56f*occlusion);
   if(a.mat==EDGE){
     c=mix(rgb(0x69717e),rgb(0xbfc2c0),S(-.32f,.34f,lighting));
     c*=1-.21f*occlusion;
   }
   if(a.mat==PAINT){
     float border=rim(s,x,y,3,.0035f);
     c=mix(c,rgb(0x83858c),.64f*occlusion+.32f*border);
   }
   float fib=n2(a.u*32,a.v*193)+.34f*n2(a.u*128,a.v*6);
   if(a.mat!=FIELD&&a.mat!=WALL)c*=.986f+.018f*fib;
   return c;
 });
 tooth(s,3.6f,1.41f,.023f);
}
}
