#pragma once
#include "player.hpp"
namespace breath{
const V velvet=rgb(0x791937),gold=rgb(0xe0ae4a),wood=rgb(0x482322),dark=rgb(0x1e1724),cyan=rgb(0x4ac8bb),wine=rgb(0xab1c31);
struct Cue{
 float t,in,blow,see,reach,wipe,lift,blink,smile;
 V finger;
 Cue(float f):t(f){
  in=S(2,34,f)-.25f*S(119,143,f);
  blow=window(16,33,47,57,f);
  see=S(45,62,f);
  reach=S(67,89,f);
  wipe=S(89,115,f);
  lift=S(115,136,f);
  blink=g(f,12,1.69f)+g(f,48,1.72f)+g(f,122,2.41f);
  smile=S(57,77,f)-.68f*S(116,130,f);
  float a=-pi*.84f+wipe*pi*1.78f;
  finger=V(49,-19,0)+xy(a)*(17.6f-8.3f*wipe);
  finger+=V(53,-83,29)*(1-reach)+V(45,-91,17)*lift+Z*6.7f;
 }
};
void cap(Studio&s,Player&p,Cue A){
 for(float k:{-1.f,1.f}){
   for(int j=0;j<10;j++){
    V c(k*(70-4*sn(j*1.47f)),j*5.f+5,8+19*sn(.21f*j));
    s.egg(c,{8,15,12},p.brow*(.84f+.22f*sn(j)),HAIR,14,9,pose({},0,.39f,.12f*k));
    s.tube(20,6,HAIR,p.brow*1.6f,[&](float u){return c+V(k*7*sn(5*u),9*cs(5*u),9+u*2);},.7f);
   }
 }
 Local tilted(s,pose({0,53,-3},0,.09f,-.067f));
 s.profile({},-10,63,{{0,74,73},{.1f,78,77},{.26f,79,78},{.67f,82,81},{.92f,82,83},{1,79,81}},velvet,VELVET,60,31);
 for(float y:{-7.f,-1.f,9.f,53.f,57.f}){
  s.ring({0,y,0},Y,y<0?77.5f:y<11?79:82.3f,1.96f,gold,GOLD,58,8);
 }
 s.cylinder({0,62,0},{0,64,0},79,76,wine,VELVET,56);
 for(int j=0;j<12;j++){
  float a=(j-6)*.26f;
  Local seam(s,pose({79*sn(a),0,79*cs(a)},a));
  s.tube(14,6,GOLD,gold,[&](float u){return V(0,u*43+10,3*u);},.84f);
  s.egg({0,5,.8f},{2.65f,2.45f,2.1f},gold,GOLD,10,6);
 }
 {
  Local crest(s,pose({0,28,81}));
  s.cylinder({0,0,0},{0,0,5},18,18,dark,MATTE,40);
  s.ring({0,0,5},Z,17,1.34f,gold,GOLD,40);
  s.ring({0,0,6},Z,14,1.02f,gold,GOLD,40);
  for(float k:{-1.f,1.f}){
   s.sweep({0,-9,7},{6*k,-4,7},{15*k,6,7},{5*k,4,7},1.81f,gold,GOLD);
   s.sweep({0,-6,7},{-1*k,3,7},{5*k,4,7},{0,10,7},1.88f,gold,GOLD);
  }
 }
}
void porter(Studio&s,Cue A){
 float t=A.t;
 Player p{s};
 p.skin=rgb(0xd98150);p.flush=rgb(0xc23b29);p.rouge=rgb(0x9c3731);p.brow=rgb(0x29192c);p.iris=rgb(0x28908d);
 p.wide=.74f;p.age=.62f;p.makeup=0;p.bridge=1.16f;
 p.skull=pose({-18+18*A.in+2*A.smile,-8+7*A.in+4*sn(t*.13f)*(1-A.in)+5*A.lift,-331+102*A.in},.24f*(1-A.in)+.051f*A.reach,.068f*(1-A.in)-.077f*A.lift,.058f*sn(t*.082f)-.087f*A.smile);
 p.gaze=mix(V(-12,18,94),V(-1,-43,-55),S(20,48,t));
 p.gaze=mix(p.gaze,A.finger+V(63,0,0),S(60,74,t));
 p.gaze=mix(p.gaze,V(-3,-4,190),S(112,122,t));
 p.root={0,-152,-310};
 p.open=.83f+.54f*A.see-.39f*A.reach-.17f*A.blow;
 p.aside=.12f+.58f*A.reach;
 p.arch=-.27f+.98f*A.see-.49f*A.wipe;
 p.frown=.7f*(1-A.see)+.56f*A.lift;p.blink=A.blink;
 p.breath=A.blow;p.pout=.98f*A.blow;p.smile=A.smile;p.laugh=A.blow*.24f;
 p.neck(1.22f);
 {
  Local pose(s,p.skull);p.head();cap(s,p,A);
 }
 s.egg({0,-202,-309},{197,99,107},velvet,VELVET,58,26);
 s.profile(pose({0,-145,-287}),-24,47,{{0,79,73},{.37f,70,61},{.86f,67,61},{1,69,62}},velvet,VELVET,56,16);
 for(float y:{-148.f,-107.f,-101.f})s.ring({0,y,-287},Y,y<-107?69:65,2.43f,gold,GOLD,49);
 for(float k:{-1.f,1.f}){
  Frame ep=pose({k*110,-122,-305},0,0,-k*.27f);
  s.egg(ep.p,{49,10,48},gold,BRAID,26,10,ep);
  for(int j=0;j<11;j++)s.sweep(ep(-39+8*j,0,12),ep(-40+8*j,0,40),ep(-40+8*j,-14,44),ep(-40+8*j,-31,44),2.87f,gold,GOLD,9,6);
  s.sweep({k*76,-108,-252},{k*100,-131,-201},{k*65,-146,-199},{k*30,-178,-191},4.1f,gold,GOLD);
 }
}
void finger(Studio&s,Cue A,float side){
 // Thumb and three folded fingers turn under the index. Its pad shares the mirror contact with its own reflection.
 V p=A.finger;
 p.z*=side;
 Local L(s,Frame{p,X,Y,Z*side}.child(pose({},.13f+.25f*A.wipe,-.41f,.74f+.25f*sn(A.wipe*tau))));
 V glove=rgb(side>0?0x67162d:0x38182b),shadow=rgb(0xf3a94d);
 V palm(7,-66,23),w(13,-96,25);
 s.egg(palm-Y*5,{27,32,16},glove,CLOTH,24,17);
 s.sweep({-8,-34,16},{-15,-54,30},{-11,-61,39},{-8,-83,36},1.01f,shadow,LINE,13,7);
 s.sweep({2,-35,19},{-4,-49,36},{-1,-60,40},{3,-86,38},.87f,shadow,LINE,12,6);
 s.sweep({0,0,.1f},{-4,-12,1},{-7,-28,18},{-8,-55,20},[](float u){return 6.7f+1.92f*u+.87f*sn(pi*3*u);},glove,CLOTH,24,14);
 s.egg({0,-.1f,.36f},{7.21f,8.9f,6.97f},glove,CLOTH,20,12);
 s.sweep({-4,2,5.3f},{-11,-10,2},{-12,-27,19},{-14,-48,22},.45f,shadow,LINE);
 s.sweep({-6,-16,11},{-4,-15,14},{-2,-15,14},{1,-16,11},.61f,shadow,LINE);
 s.egg({-5,-25,14},{7.8f,9.04f,7.78f},glove,CLOTH,15,10);
 s.sweep({-10,-32,21},{-6,-30,25},{-2,-31,26},{0,-32,21},.71f,shadow,BRAID);
 for(int k=0;k<3;k++){
  V a(7+12.f*k,-42-5.f*k,17),b=a+V(4,-8,-8),d=a+V(0,-26,-7);
  s.egg(a,{8,11,10},glove,CLOTH,14,10);
  s.sweep(a,a+V(4,23-3.f*k,-12),b,d,7.23f,glove,CLOTH,15,12);
  s.sweep(a+Z*10,a+Y*12+Z*8,a+X*8+Y*14,b+X*6,.52f,shadow,LINE);
 }
 s.sweep({-9,-76,23},{-39,-61,15},{-29,-50,6},{-22,-34,5},9.52f,glove,CLOTH);
 s.egg({-22,-34,5},{9,11,9},glove,CLOTH,16,8);
 s.cylinder(w,w-Y*28,29,31,cream,SATIN);
 s.cylinder(w-Y*16,w-Y*179+X*18,35,49,velvet,VELVET);
 s.ring(w-Y*19,Y,35,2,brass,GOLD);
}
void polishing(Studio&s,float t,float side){
 float u=S(-9,22,t);
 V base(-9-139*u,-11+54*u,side*7);
 Frame mirror={base,X,Y,Z*side};
 Local a(s,mirror.child(pose({},-.12f,.31f,-.53f)));
 s.egg({-9,-31,16},{23,27,14},velvet,CLOTH,20,16);
 s.sweep({-25,-38,25},{-17,-28,30},{-12,-24,31},{-7,-17,27},.62f,gold,LINE);
 s.sweep({-20,-43,25},{-12,-34,30},{-9,-29,31},{-3,-19,27},.61f,gold,LINE);
 s.cylinder({-11,-49,17},{-56,-137,51},20,34,velvet,VELVET,24);
 s.grid(40,31,WEAVE,cream,60,56,[&](float u,float v){
  float x=(u-.5f)*(61+6*sn(v*8)),y=(v-.5f)*53+4*sn(u*11);
  return V(x,y,1.87f*cs(18*u+v)+.76f*sn(12*v)+2.2f*sn(u*11));
 });
 for(int i=0;i<4;i++){
  float x=i*9-16,tip=13-1.7f*sq(i-1);
  s.sweep({x,-34,17},{x,-19,18},{x,-5,11},{x+4,tip,8},[](float v){return 6.14f-1.58f*v+.38f*sn(3*pi*v);},velvet,CLOTH,16,10);
  s.sweep({x-2.5f,-14,20},{x-1.5f,-7,18},{x-1,1,15},{x+1,tip,11},.34f,brass,BRAID,13,6);
  s.egg({x+4,tip,8},{4.62f,6.11f,4.62f},velvet,CLOTH,13,8);
 }
 s.sweep({-4,-31,14},{9,-19,25},{16,-13,18},{19,-6,11},6.64f,velvet,CLOTH,14,10);
 s.egg({19,-6,11},{6.61f,7.41f,6.62f},velvet,CLOTH,12,8);
}
void room(Studio&s){
 s.box({0,0,-730},{1600,1020,16},rgb(0x12303d),WALL);
 for(float side:{-1.f,1.f}){
  for(int i=0;i<7;i++){
   float a=side*(112+47*i);
   s.box({a,0,-712},{6,600,6},brass,GOLD);
   s.sweep({a,65,-708},{a,108,-686},{a+side*39,117,-686},{a+side*47,196,-708},2.1f,brass,GOLD);
  }
  V lamp(side*216,-12,-584);
  s.cylinder(lamp+Y*(-105),lamp+Y*51,19,18,cream*1.23f,BULB,26);
  for(float d:{-111.f,-102.f,45.f,54.f})s.ring(lamp+Y*d,Y,20,4,brass,GOLD);
  s.egg(lamp+Y*59,{16,19,17},brass,GOLD);
  float x=side*104;
  s.box({x+side*26,0,0},{57,320,9},wood,WOOD);
  for(int j=0;j<3;j++){
   float xx=x+side*6*j;
   s.cylinder({xx,-121,6},{xx,114,6},2,2,brass,GOLD,16);
  }
  for(int i=-4;i<=4;i++)s.egg({x+side*3,i*24.f,8},{1.74f,1.9f,1.1f},gold,GEM,12,6);
 }
}
struct Soap{
 static constexpr int W=600,H=352;
 float d[H*W];
 Soap(){
  std::fill_n(d,W*H,-24.f);
  for(int k=0;k<155;k++){
   float u=k/154.f;
   V p;float r;
   if(u<.49f){
    float v=u/.49f;
    p=cubic(V(7,-28),V(24,-24),V(30,-40),V(52,-38),v);r=7+6*sn(pi*v)-.83f*v;
   }else{
    float v=(u-.49f)/.51f;
    float a=-pi*.52f+5.41f*v;
    p=V(51,-19)+xy(a)*(19-11*v*v);
    r=mix(6.2f,1.18f,v);
   }
   float x=7*p.x,y=7*(p.y+51);
   for(int j=max(0,int(y-7*r-30));j<min(H,int(y+7*r+31));j++)
   for(int i=max(0,int(x-7*r-30));i<min(W,int(x+7*r+31));i++){
    float q=r-sqrt(sq(i-x)+sq(j-y))/7;
    d[j*W+i]=max(d[j*W+i],q);
   }
  }
 }
 float sample(float u,float v){
  float x=abs(u)*7,y=(v+51)*7;
  if(x>=W-1||y<0||y>=H-1)return -12;
  int i=int(y)*W+int(x);
  return mix(mix(d[i],d[i+1],frac(x)),mix(d[i+W],d[i+W+1],frac(x)),frac(y));
 }
};
V light(Studio&s,Surface q,int x,int y){
 V p=q.p,n=q.n,v=q.view,r=refl(-v,n),l=unit(V(-166,87,48)-p);
 float key=pos(dot(n,l)*.86f+.18f)*s.visibility(p,1.47f);
 float fill=pos(dot(n,unit(V(146,27,-121)-p)));
 float edge=pow4(1-dot(n,v));
 float specular=dot(n,unit(l+v));
 V c=q.c*(V(.48f,.36f,.42f)+V(.92f,.84f,.76f)*key+V(.08f,.23f,.26f)*fill);
 if(q.mat==FACE){
  c+=V(79,42,24)*spec(specular,21)+V(50,57,70)*edge;
  c*=1+.016f*value(q.u*2.11f,q.v*2.11f);
 }else if(q.mat==GOLD||q.mat==BRAID||q.mat==GEM){
  c+=q.c*(.71f*g(r.x,-.36f,.13f)+.43f*g(r.y,.67f,.094f))+cream*(spec(specular,99)*1.41f+edge*.44f);
 }else if(q.mat==BULB||q.mat==GLINT)c=q.c*1.27f;
 else if(q.mat==EYE)c=q.c*(.75f+.36f*key)+V(19,26,29)*fill;
 else if(q.mat==WEAVE)c*=.84f+.086f*sn(4.7f*q.u)*sn(3.8f*q.v)+.14f*value(q.u*2,q.v*2);
 else if(q.mat==VELVET||q.mat==CLOTH)c=c*(.98f+.035f*sn(q.u*3.6f)*sn(q.v*3.1f))+cream*(.19f*edge+.12f*spec(specular,14));
 else if(q.mat==WOOD)c*=1+.23f*value(p.x*1.93f,p.y*.46f);
 else if(q.mat==HAIR)c+=V(48,23,31)*spec(specular,21);
 if(p.z<0)c+=V(12,38,52)*edge*pos(n.x);
 return c*(1-.38f*s.ao(x,y,4.3f));
}
void shoot(Studio&s){
 Cue A(s.frame);float t=A.t;
 V eye(-33*(1-S(0,32,t))+29*S(110,143,t),0,372);
 s.eye(eye,{0,-7,-148},1.576f);
 s.shadows(1220,{-166,87,48},{0,0,-212},.64f);
 room(s);porter(s,A);
 if(t<23)for(int k:{-1,1})polishing(s,t,k);
 if(t>59){finger(s,A,-1);finger(s,A,1);}
 s.develop([&](Surface q,int x,int y){return light(s,q,x,y);});
 auto blur=s.blur(s.color,max(1,s.w/192),2);
 static Soap soap;
 for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
  int index=i+j*s.w;
  V dir=s.cam.f.x*((i+.5f-s.w*.5f)*s.ss/s.cam.lens)+s.cam.f.y*((s.h*.5f-j-.5f)*s.ss/s.cam.lens)-s.cam.f.z;
  V glass=eye+dir*(-eye.z/dir.z);
  float x=glass.x,y=glass.y;
  if(eye.z+dir.z/max(.00001f,s.z[index])>-.18f)continue;
  float valley=wave(x*.081f+.32f*sn(y*.52f),y*.11f);
  float spread=(t-23)*3.3f;
  float dist=len(V(x*.82f,(y+32)*1.29f));
  float breath=S(dist-14,dist+9,spread+7*valley);
  float fog=breath*bell(dist/66)*(.42f+.28f*valley)*(1-.88f*S(64,142,t));
  float water=soap.sample(x,y);
  float grain=value(x*1.13f,y*1.18f)+value(x*2.31f,y*2.15f)*.68f;
  float patina=S(-1.72f,1.56f,water+1.18f*grain+.96f*valley)*breath;
  if(s.control)patina=0;
  float wipe=0,drag=0;
  if(x>19&&x<79&&y>-48&&y<12&&t>=85){
   float h=atan2f(y+19,x-49)+pi*.84f;
   if(h<0)h+=tau;
   float r=len(V(x-49,y+19)),u=h/(pi*1.78f);
   float dist=r-(17.6f-8.3f*u);
   float passage=S(A.wipe+.039f,A.wipe-.047f,u);
   wipe=passage*S(6.3f,4.94f,abs(dist)+.33f*grain);
   drag=passage*(.83f*g(dist,-5.91f,1.52f)+.44f*g(dist,6.24f,1.36f))*(.78f+.22f*grain);
   drag+=.38f*g(r,9.2f,2)*g(u,A.wipe,.068f);
  }
  patina=max(patina*(1-wipe),s.control?0:drag);
  fog*=1-.97f*wipe;
  float dew=patina+.58f*fog;
  float salt=value(x*.3f,y*.32f);
  float marks=.11f*sn(len(V(x+62,y+80))*.74f+salt)*S(10,72,abs(x));
  float film=.14f*S(55,103,abs(x))+.052f*g(x+.48f*y,-42,11);
  float clear=S(-127,-76,x+145*S(-9,22,t))*S(35,15,abs(y+x*.4f-5));
  float nascent=(1-S(5,24,t))*(1-clear)*(.21f+.12f*valley);
  V c=s.color[index]*V(.96f,.98f,.99f)+V(8,15,15)*(1+marks);
  c=mix(c,blur[index],sat(fog+.41f*patina+.73f*S(408,740,1/max(.0001f,s.z[index]))));
  c=mix(c,V(192,224,221),sat(fog*.48f+nascent+film));
  c=mix(c,V(221,243,241)+V(14,12,18)*(valley+grain+salt),sat(.66f*patina+.23f*drag));
  if(dew>.02f){
   float a=x*.63f+.49f*value(x*.34f,y*.21f),b=y*.63f+.48f*value(y*.36f,x*.21f);
   int u=floorf(a),v=floorf(b);
   float radius=.043f+.28f*noise(u,v,117);
   float rx=frac(a)-.5f+.24f*randpm(u,v),ry=frac(b)-.5f+.24f*randpm(u,v,9);
   float bead=feather(sqrt(sq(rx)+sq(ry))-radius,.12f);
   c+=V(68,72,79)*dew*bead*(ry/radius-.17f);
  }
  c+=V(12,33,42)*(S(33,105,abs(x))+.9f*marks);
  c+=V(27,38,41)*(g(x+.44f*y+eye.x*.65f,-49,9)+.59f*g(x+.44f*y+eye.x*.65f,-61,1.7f));
  c*=1-.26f*wipe;
  c+=V(4,18,24)*drag;
  s.color[index]=c;
 }
 s.finish(.21f,.31f,1.78f);
}
}
