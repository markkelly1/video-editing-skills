#pragma once
#include "theatre.hpp"
// A wardrobe, solved arm and hand, and two original coiffures for the close-ups.
namespace cast{
inline void curl(Film&s,V a,V b,V c,V e,float r,V shade,float length=1,int n=16){
 auto h=[&](float u){return cubic(a,b,c,e,u);};
 s.tube(n,12,HAIR,shade,h,[&](float u){return r*(.24f+.76f*sqrt(pos(sn(pi*u))))*mix(1.f,length,u);});
}
inline void coiffure(Film&s,bool lady,V dye,float move=0,int kind=0){
 auto base=[&](float u,float v){
  float a=tau*u,g=sn(a),f=cs(a);
  float q=2.68f-1.72f*S(-.026f,.76f,f)+.079f*sn(4*a+.22f);
  if(!lady)q=2.238f-1.337f*S(-.63f,.689f,f)+.047f*sn(6*a+.22f);
  float b=v*q;
  float r=sn(b)*(1+.018f*cs(35*a+v*6));
  return V((lady?90:86)*g*r,5+118*cs(b),-7+95*f*r);
 };
 s.grid(80,30,HAIR,dye,500,220,base,true);
 for(int i=0;i<32;i++){
  float u=i/32.f;s.thread([&](float a){return base(u+.08f*a,a*.97f);},[&](float a){return 1.1f*sn(pi*a);},dye*(1.25f+randpm(i)*.2f),HAIR,20,4);
 }
 if(lady){
  for(float d:{-1.f,1.f}){
   float amp=(d==1?1.f:1.16f);
   for(int i=0;i<5;i++){
    float t=i/4.f;
    curl(s,V(-20*d-23,65+37*t,52-51*t),V(47*d,85*amp+48*t,114-100*t),V(111*d,64+22*t,64-73*t),V(76*d,19+10*t,10-54*t),26-5*t,dye*(.81f+.06f*i));
   }
   for(int i=0;i<6;i++){
    float a=i*.27f+.2f;
    V off=V(cs(a)*d*67,-6,-14-55*sn(a));
    curl(s,off+V(0,89,8),off+V(37*d,8,0),off+V(-4*d,-61,0),off+V(16*d+move,-72-8*sn(i),20),24-4*noise(i),dye*(.85f+.21f*noise(i)));
    if(kind==0)curl(s,off+V(4*d,-18,1),off+V(30*d+move,-92,2),off+V(-18*d+move,-115,25),off+V(-6*d+move,-64,41),23,dye*.94f);
   }
   V e(80*d,-28,5);s.egg(e,{7,8,7},rgb(0xffe7ad),GEM,16,10);
   if(kind==1){s.stick(e,e-Y*18,1.1,rgb(0xffce84),METAL);s.egg(e-Y*20,{5,9,5},rgb(0xfff8f0),GEM,12,10);}
  }
 }else{
  for(int i=0;i<14;i++){
   float t=i/13.f;
   curl(s,{-54+78*t,47+20*t,57-24*t},{-60+110*t,133+11*sn(t*3),83-7*t},{48+50*t,130-10*t,-8-36*t},{55+10*t,34,-65+18*t},16,dye*(.7f+.45f*noise(i)));
  }
  for(float d:{-1.f,1.f})curl(s,V(60*d,76,28),V(87*d,49,40),V(78*d,16,23),V(71*d,-7,16),10,dye,.38f);
 }
}
inline void cap(Film&s,V col,V band){
 s.lathe({0,44,0},{{0,-2},{87,1,90},{89,22,92},{122,56,115},{115,72,109},{0,78}},col,CLOTH,48);
 s.lathe({0,44,0},{{88,2,92},{90,20,94}},band,METAL,36);
 s.grid(30,6,STEEL,col*.32f,250,64,[&](float u,float v){float a=(u-.5f)*2.28f;return V((81+14*v)*sn(a),50-24*v+9*cs(2*a),(89+61*v)*cs(a));});
 s.egg({0,78,111},{14,22,4},rgb(0xf5d99c),METAL);
}
inline void simpleHead(Film&s,V skin,V hair,bool lady,int detail=0){
 s.lathe({},{{0,-87,0},{37,-75,58},{60,-37,70},{74,0,69},{73,45,69},{54,78,50},{0,98}},skin,FACE,detail?16:10);
 s.lathe({0,0,-18},{{63,-12,55},{78,12,61},{82,52,86},{65,95,65},{29,106,28},{0,107}},hair,HAIR,detail?18:10);
 s.egg({0,0,65},{11,23,15},skin*.95f,FACE,8,5);
 for(float d:{-1.f,1.f}){
   s.egg({30*d,4,64},{13,5,4},hair*.45f,LASH,7,4);
   if(lady)s.egg({65*d,-7,-25},{33,71,60},hair,HAIR,8,5);
   if(detail){s.pipe({18*d,18,68},{43*d,22,53},4,2,hair,HAIR,5);s.egg({74*d,-11,-2},{11,21,8},skin,FACE,6,5);}
 }
 s.egg({0,-42,67},{18,4,4},lady?rgb(0x9d1c21):skin*.39f,LIPS,8,4);
}
inline void hand(Film&s,V p,V up,V ahead,float side,V skin,float curlAmt=.55f,int detail=1){
 // up goes from wrist to knuckles. ahead is the grip side of the palm.
 Frame pose=axis(p,up,cross(up,ahead));Local hand(s,pose);
 s.lathe({},{{21,-8,19},{32,16,18},{39,53,16},{37,77,12},{14,84,8}},skin,FACE,detail?20:9,0,12,.78f);
 if(!detail){s.egg({0,85,20},{38,25,31},skin,FACE,8,5);return;}
 for(int i=0;i<4;i++){
   float x=(i-1.5f)*18*side,scale=1-.23f*(i==3)-.08f*(i==0)-.055f*(i==2);
   float a0=curlAmt*(.82f+.07f*i),a1=a0+curlAmt*1.47f,a2=a1+curlAmt*.86f;
   auto along=[&](float a){return V(.04f*side*(i-1.5f)*(1-curlAmt),cs(a),sn(a));};
   V a={x,71-5.f*abs(i-1.25f),4},b=a+along(a0)*36*scale,c=b+along(a1)*23*scale,d=c+along(a2)*21*scale;
   s.thread([&](float t){return t<.43f?mix(a,b,t/.43f):t<.74f?mix(b,c,(t-.43f)/.31f):mix(c,d,(t-.74f)/.26f);},[&](float t){return (10.9f-3.4f*t-4*S(.91,1,t)+.72f*g(t,.45f,.07f))*sqrt(scale);},skin,FACE,14,8);
   s.egg(d,{6.2,6,6},skin,FACE,8,5);
 }
 V b(-49*side,50,28),c(-38*side,69,48),d(-16*side,78,53);
 s.thread([&](float u){return cubic(V(-18*side,12,5),b,c,d,u);},[&](float u){return 16-8*u;},skin,FACE,14,8);
 s.egg(d,{8,7,7},skin,FACE,8,6);
}
inline V sleeve(Film&s,V shoulder,V wrist,V pole,V colour,float width,Material mat=CLOTH,bool detail=true,float len1=293,float len2=254){
 V elbow=bone(shoulder,wrist,pole,len1,len2);
 V a=unit(elbow-shoulder),b=unit(wrist-elbow);V e=unit(cross(a,b)); if(len(e)<.1)e=unit(cross(a,X));
 auto path=[&](float t){return t<.42f?mix(shoulder,elbow,t/.54f):t>.66f?mix(elbow,wrist,(t-.54f)/.46f):bez(mix(shoulder,elbow,.42f/.54f),elbow,mix(elbow,wrist,.12f/.46f),(t-.42f)/.24f);};
 if(detail)s.egg(shoulder,{width*.965f,width*.94f,width*.965f},colour,mat,detail?18:7,detail?11:5);
 s.grid(detail?20:9,detail?25:7,mat,[&](float u,float v){
   float t=v*1.1f-.1f; V p=path(t);V f=unit(path(t+.01f)-path(t-.01f)),q=unit(cross(e,f));float a=tau*u;
   float r=width*(.96f-.36f*v+.17f*g(t,.66f,.12f)+.08f*g(t,.12f,.07f)-.35f*S(.036f,-.1f,t));
   r*=1+.03f*cs(7*a+v*4)+.07f*cs(63*t+sn(a)*2)*g(t,.52f,.14f)+.06f*g(t,.97f,.014f);
   return Point(p+(e*sn(a)+q*cs(a))*r,colour*(1-.18f*g(t,.53f,.06f)),u*350,t*540);
 },true);
 return elbow;
}
inline void legs(Film&s,V hip,V knee,V ankle,V colour,float width,Material m=CLOTH,int n=12,float taper=0.f){
 V d=unit(knee-hip),b=unit(ankle-knee);V e=unit(cross(d,b));if(len(e)<.1f)e=unit(cross(d,Z));
 auto pos=[&](float t){return t<.47f?mix(hip,knee,t*2.f):t>.53f?mix(knee,ankle,(t-.5f)*2):bez(mix(hip,knee,.94f),knee,mix(knee,ankle,.06f),(t-.47f)/.06f);};
 s.grid(n,n+3,m,[&](float u,float v){
   float a=u*tau;V q=unit(cross(e,pos(v+.01f)-pos(v-.01f)));
   float r=width*(1-.4f*v+.16f*g(v,.65f,.12f)+.11f*g(v,.08f,.17f)+.08f*g(v,.96f,.05f));
   r*=1-taper*S(.82f,1,v);
   r*=1+.025f*sn(a*9+v)+.07f*cs(v*63+sn(a*2))*g(v,.52f,.08f);
   return Point(pos(v)+(e*.93f*sn(a)+q*cs(a))*r,colour,400*u,800*v);
 },true);
}
inline void overcoat(Film&s,bool lady,V colour,float waist=1,bool detail=true){
 float w=lady?.88f:1;
 s.lathe({},{{10*w,302,4},{127*w,296,69},{192*w,275,108},{214*w,220,119},{185*w,137,129},{166*w,-54,116},{149*w*waist,-135,107},{179*w,-236,123},{229*w,-480,190},{273*w,-635,249}},colour,CLOTH,detail?48:14,detail?3:0,11,.72f);
 s.lathe({0,282,0},{{81,-78,77},{76,-22,72},{76,22,69},{60,28,57}},rgb(0xf8ecd9),CLOTH,detail?24:10);
 if(!detail)return;
 for(float d:{-1.f,1.f}){
  auto edge=[&](float u,float v){float y=311-435*u;float edge=59*(1-u)-9*u,w=111*S(1,.37f,u)*(1-.37f*S(0,.27f,u))*(1-.43f*g(u,.228f,.026f));return V(d*(edge+w*v),y-22*v,(87+56*S(0,.22f,u)-24*v*v-21*S(.6f,.98f,u)+15*sn(pi*v)));};
  s.grid(24,37,CLOTH,colour*1.24f,422,132,edge);
  s.thread([&](float u){return edge(u,1);},2.f,colour*.71f,CLOTH,38,5);
  for(int i=0;i<3;i++)s.egg({d*68,-198+i*95.f,123},{11,11,5},colour*.48f,METAL,10,6);
 }
 s.lathe({0,-120,0},{{162*w,-24,117},{165*w,24,117}},colour*.6f,CLOTH,40,0,12,.7f);
 s.box({0,-120,120},{64,41,7},rgb(0xa49166),METAL);
}
}
