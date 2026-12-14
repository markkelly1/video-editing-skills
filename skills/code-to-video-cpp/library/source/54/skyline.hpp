#pragma once
#include "optics.hpp"
#include "trace.hpp"
namespace skyline{
const V blue=rgb(0x152934),paint=rgb(0xffa610),harness=rgb(0xd7360e),steel=rgb(0x405562),black=rgb(0x181925),gold=rgb(0xd57624);
constexpr float panelW=436,panelH=311;
struct Wind{
 float t,drop,swing,set,bow,tug,stop;
 V corner[2][2];
 Wind(float f):t(f){
  drop=S(-28,76,t);swing=S(10,81,t);set=S(70,119,t);
  bow=7.75f*(1-set)*sn(.176f*t-.93f);
  tug=S(69,85,t)-S(89,109,t);
  stop=S(116,137,t);
  float yaw=cue(t,{{0,-.36f},{32,.092f},{69,-.224f},{92,-.091f},{119,0}});
  float pitch=cue(t,{{0,.23f},{26,-.14f},{48,.105f},{67,-.082f},{96,.014f},{118,0}});
  Frame g=pose({14*sn(.079f*t)*(1-set),65*(1-drop)+6*sn(.097f*t)*(1-set),166-77*drop},yaw,pitch,.16f*sn(.061f*t)*(1-set));
  for(int i=0;i<2;i++)for(int j=0;j<2;j++){
   float when=76+28*i+13*j;
   V end((i-.5f)*panelW,(j-.5f)*panelH,1.38f);
   corner[i][j]=mix(g(end),end,S(when-31,when,t));
   corner[i][j].z+=4.1f*gPulse(t,when);
  }
 }
 float gPulse(float t,float when)const{return sn(.67f*pos(t-when))*expf(-.3f*pos(t-when));}
 V pane(float x,float y)const{
  float u=x/panelW+.5f,v=y/panelH+.5f;
  return mix(mix(corner[0][0],corner[1][0],u),mix(corner[0][1],corner[1][1],u),v)+Z*(bow*16*u*(1-u)*v*(1-v));
 }
};
void city(Studio&s){
 // The direct rig uses centimetres. Build the distant city in the same coordinate system.
 auto highrise=[&](float x,float z,float top,float width,float depth,int i,bool hero=false){
  x*=100;z*=100;top*=100;width*=100;depth*=100;
  V colours[]={rgb(0x365166),rgb(0x455667),rgb(0x62505a),rgb(0x23394d),rgb(0x5d6973)};
  V c=colours[(i+10)%5];
  float base=-15000;
  s.box({x,(top+base)*.5f,z},{width,top-base,depth},c,WALL);
  s.box({x,top+38,z},{width+56,76,depth+51},steel,MATTE);
  s.box({x-width*.13f,top+141,z},{width*.41f,193,depth*.55f},blue,WOOD);
  if(i%3==1||hero){
   s.box({x,top+315,z},{width*.37f,223,depth*.38f},c,WALL);
   s.cylinder({x,top+396,z},{x,top+1783,z},28,7,steel,STEEL,8);
   s.egg({x,top+1798,z},{23,28,23},rgb(0xff4a27),BULB,8,4);
  }
  if(hero){
   for(int j=-3;j<=3;j++){
    V a(x+j*width*.132f,0,z-depth*.5f);
    s.box(a+Y*((top+base)*.5f),{77,top-base,119},brass,GOLD);
   }
   for(int k=0;k<5;k++){
    float w=width*(.89f-.136f*k);
    s.box({x,top+164+249.f*k,z},{w,265,w*.88f},c,WALL);
    s.box({x,top+272+249.f*k,z},{w+72,37,w*.91f},brass,GOLD);
   }
  }
 };
 highrise(44,132,17,21,28,4,true);
 highrise(-33,174,42,26,24,1);
 highrise(91,169,35,33,34,1);
 for(int i=-10;i<=10;i++)for(int j=0;j<6;j++){
  float x=i*38.f+7*randpm(i,j),z=106+50*j+12*randpm(i,j+34);
  float height=-107+noise(i,j)*(119+12*j);
  if(j<=2&&(abs(x-44)<26||abs(x+33)<25||abs(x-91)<23))continue;
  highrise(x,z,height,16+16*noise(i,j+100),23+13*noise(i,j+53),j+11);
 }
 for(int i=0;i<7;i++)for(int k:{-1,1})for(int j=0;j<4;j++){
  highrise(k*(114.f+34*j),i*32.f-99,-118+138*noise(i,j+24*k),20,23,i);
 }
 for(int i=-4;i<=4;i++){
  highrise(i*29.f,68+9*randpm(i),-95+42*noise(i),20,24,i+6);
 }
 s.box({0,-15081,0},{154000,81,154000},blue,FLOOR);
}
void crew(Studio&s,Wind A,int k){
 float f=A.t;
 V unitPoint=A.pane(k*(panelW*.5f-2),k*7);
 V across=unit(A.pane(k*panelW*.5f,k*7)-A.pane(k*(panelW*.5f-35),k*7));
 V up=unit(A.pane(k*panelW*.5f,k*7+13)-unitPoint);
 V n=unit(cross(across,up))*k;
 Frame cup{unitPoint,across,up,n};
 float reach=window(k<0?22:51,k<0?39:74,115,139,f),brake=g(f,k<0?85:109,8);
 V harnessPos=unitPoint+V(k*(52+7*sn(.08f*f+k)-10*reach), -42+8*sn(.1f*f+k)-10*brake+5*reach,44+15*brake-6*reach);
 V neck=harnessPos+V(-k*17.f,50,-7);
 Frame body=lookY(harnessPos,neck,unit(V(-k*.97f,0,-.41f)));
 V jacket=k<0?paint:harness;
 s.profile(body,-16,51,{{0,14,11},{.2f,19,14},{.47f,17,15},{.75f,22,14},{.89f,21,12},{1,10,8}},jacket,CLOTH,20,15);
 for(float h:{4.f,13.f,26.f}){
  s.tube(29,7,h==13?SATIN:WEAVE,h==13?silver:black,[&](float u){return body((h<12?19.f:21.f)*cs(u*tau),h,15*sn(u*tau));},h==13?2.46f:1.67f);
 }
 for(int j:{-1,1}){
  s.sweep(body(11*j,-4,11),body(14*j,13,15),body(14*j,57,17),body(13*j,42,-11),2.6f,blue,BRAID);
  s.box(body(j*13.f,21,14),{7,6,3},silver,STEEL,body);
 }
 s.cylinder(body(0,42),body(0,55),7.7f,6.04f,blue,CLOTH,13);
 Frame head=body.child(pose({0,61,2},-.29f*k,-.069f+.22f*sn(.105f*f+k)-.38f*A.stop,.06f*k));
 {
  Local L(s,head);
  s.egg({0,0,0},{10.7f,12.2f,10.94f},rgb(0xcc7949),FACE,17,11);
  s.egg({0,-1,10},{2.7f,2.41f,3.1f},rgb(0xbd6641),FACE,11,7);
  s.egg({0,1.3f,2.1f},{11.2f,4.7f,10.62f},blue,CHROME,21,8);
  s.egg({0,8,-1},{12.93f,9.71f,13.82f},k<0?chalk:paint,SATIN,25,12);
  s.egg({0,5,4},{13.81f,1.62f,16},k<0?chalk:paint,SATIN,21,8);
  s.sweep({0,13,-12},{0,19,-5},{0,18,11},{0,6,13},1.17f,steel,STEEL,12,6);
  for(int j:{-1,1}){
   s.egg({j*10.4f,-1,0},{3.4f,5.3f,4},gold,IRON,10,7);
   s.stick({j*8.7f,2,0},{j*6.f,-11,6},.94f,black,LINE,6);
  }
 }
 for(int j:{-1,1}){
  V hip=body(j*10,0);
  V foot=harnessPos+V(-k*(13+23.f*j+8*brake),-69+6*sn(.121f*f+j+k),-9-16.f*j);
  foot.z=max(10.f,foot.z);
  foot+=V(k*(12*brake+7*sn(.11f*f+j)),3+4*sn(.143f*f+k),5*sn(.071f*f+j));
  V knee=bend(hip,foot,43,42,V(-k*.85f,0,-.61f*j));
  s.limb(hip,knee,10.1f,blue,CLOTH);
  s.egg(knee,{7.84f,8.23f,8.44f},black,CLOTH,11,7);
  s.limb(knee,foot,8.46f,blue,CLOTH,true);
  s.cylinder(mix(knee,foot,.56f),mix(knee,foot,.68f),7.73f,7.26f,paint,BRAID,11);
  s.egg(foot+V(-k*6.f,-3,-2),{12,6.81f,7},black,RUBBER,13,9,pose({},.13f*k,.18f,-k*.27f));
  V a=cup(-26.f,j*21.f,0),b=cup(-26.f,j*21.f,5);
  s.cylinder(a,b,11.51f,9.5f,black,RUBBER,17);
  s.cylinder(b,b+n*2,8.7f,8.7f,harness,LACQUER,17);
  s.cylinder(b,b+n*11,2.23f,2.23f,silver,STEEL,12);
  V grip=b+n*11+across*13;
  s.plank(b+n*11,grip+across*8,3.5f,3.5f,gold,GOLD,n);
  V sh=body(j*18,39),wrist=grip+across*4+n*2;
  if(j==1){
   float release=k<0?S(109,128,f):S(125,143,f);
   wrist+=V(19*k,30+8*sn(.28f*f),19)*release;
  }
  V elbow=bend(sh,wrist,36,35,V(k*.57f,-.92f,.71f*j));
  s.limb(sh,elbow,8.29f,jacket,WEAVE);
  s.egg(elbow,{6.84f,7.51f,7.63f},jacket,WEAVE,12,7);
  s.limb(elbow,wrist,7.33f,jacket,WEAVE,true);
  s.cylinder(mix(elbow,wrist,.48f),mix(elbow,wrist,.64f),6.6f,6.2f,silver,BRAID,11);
  Frame h=lookY(wrist,wrist+unit(-across-.34f*n+.48f*Y),n);
  mitten(s,h,rgb(0x322532),.92f);
 }
 for(float j:{-1.f,1.f}){
  V waist=body(18*j,0,2);
  s.box(waist,{9,15,11},black,RUBBER,body);
  s.box(waist+body.z*5,{8,7,2},steel,STEEL,body);
  s.stick(waist+Y*8,waist+Y*15,.9f,steel,STEEL,7);
  s.egg(waist+Y*15,{1.6f,3.2f,1.6f},paint,LACQUER,8,5);
 }
 V eye=harnessPos+V(k*13.f,12,0);
 s.ring(eye,Z,6,1.24f,silver,STEEL,16);
 for(int j:{-1,1}){
  V peg=eye+V(9.f*j,0,3.f*j);
  s.stick(peg,peg+V(6*k,720,-26),.84f,j==1?paint:black,LINE,7);
  s.cylinder(peg-Y*12,peg+Y*13,2.4f,2.38f,steel,STEEL,11);
 }
 s.sweep(eye,eye-Y*96,body(-k*16,-65,7),body(-k*17,1,8),.91f,paint,BRAID,14,6);
}
void frontage(Studio&s,Wind A){
 for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++){
  float x=i*(panelW+9),y=j*(panelH+9);
  if(i||j){
   s.box({x,y,-4},{panelW,panelH,7},silver,GLASS);
   s.box({x,y+panelH*.5f+4,-2},{panelW+9,8,15},steel,STEEL);
   s.box({x+panelW*.5f+4,y,-2},{8,panelH+9,15},blue,STEEL);
  }
 }
 s.box({0,0,-36},{panelW+12,panelH+15,8},black,MATTE);
 s.grid(53,33,FILM,silver,panelW,panelH,[&](float u,float v){return A.pane((u-.5f)*panelW,(v-.5f)*panelH);});
 for(int k:{-1,1}){
  for(int j:{0,1}){
   auto edge=[&](float t){return j?A.pane(k*panelW*.5f,(t-.5f)*panelH):A.pane((t-.5f)*panelW,k*panelH*.5f);};
   s.tube(38,7,STEEL,blue,edge,2.74f);
   s.tube(38,6,STEEL,silver,[&](float t){return edge(t)+Z*2.21f;},.96f);
  }
  V q=A.pane(k*116,155);
  s.box(q+Y*4,{37,13,15},harness,SATIN);
  s.ring(q+Y*19,Z,9,2.7f,steel,STEEL,17);
  V u=q+Y*26;
  s.stick(u,{0,685,29},2.04f,black,BRAID,8);
  for(float v:{.06f,.09f,.12f}){
   V a=mix(u,V(0,685,29),v);
   s.cylinder(a,a+Y*8,2.71f,2.51f,paint,CLOTH,7);
  }
 }
}
V dusk(V d){
 V sky=mix(V(253,156,104),V(61,92,137),S(-.08f,.36f,d.y));
 V horizon=unit(V(.09f,.129f,1));
 float sun=pos(dot(horizon,d));
 float cloud=wave(d.x*4+d.z*3,d.y*34);
 sky+=V(59,29,38)*cloud+V(264,198,121)*spec(sun,144)+V(272,239,116)*spec(sun,2801);
 return sky;
}
V tower(Surface q){
 V p=q.p*.01f,n=q.n;
 float x=p.x+p.z,y=p.y;
 if(q.mat==FLOOR){
  float lane=min(teeth(p.x/32),teeth(p.z/32));
  return mix(V(18,23,42),V(222,123,57),.71f*g(lane,.023f,.009f));
 }
 float side=sat(dot(n,unit(V(-.92f,.23f,.28f))));
 V c=q.c*(.45f+.53f*pos(n.y))+V(128,75,41)*side;
 if(q.mat==WALL&&abs(n.y)<.51f){
  float u=x/1.94f,v=y/3.89f;
  float window=S(.044f,.13f,teeth(u))*S(.102f,.19f,teeth(v));
  float yellow=noise(floorf(u),floorf(v));
  V glass=mix(V(31,53,75),V(246,157,89),side*(.47f+.34f*yellow));
  if(yellow>.85f)glass=V(251,182,104)*(.8f+yellow*.3f);
  c=mix(c,glass,.91f*window);
  c+=V(42,51,66)*g(teeth(v),0,.046f);
 }
 if(q.mat==GOLD)c+=V(93,78,28)*sat(-n.z);
 return mix(c,V(250,158,117),.7f*S(81,459,len(p)));
}
void shoot(Studio&s){
 Wind A(s.frame);
 V eye(-193+111*s.t,106-112*s.t,859-139*s.t);
 V aim(4,33*(1-A.drop),54*(1-A.set));
 s.eye(eye,aim,.935f-.071f*sn(pi*s.t),unit(Y+X*(.077f-.12f*s.t)));
 for(int k:{-1,1})crew(s,A,k);
 int nCrew=s.tri.size();
 Studio distant(24,16,1,s.frame,s.look);
 distant.verts=s.verts;distant.tri=s.tri;
 city(distant);
 ray::World reflector(distant);
 frontage(s,A);
 V key(-449,648,322);
 s.shadows(1270,key,{0,0,56},.85f);
 vector<bool> ready(s.w*s.h);vector<V>film(s.w*s.h);
 auto trace=[&](V p,V d){
  auto h=reflector.hit(p,d);
  if(h.index<0)return dusk(d);
  auto part=reflector.surface(p,d,h);
  if(h.index<nCrew)return lensFinish(part,unit(key-part.p),.73f,1)*.72f;
  return tower(part);
 };
 s.develop([&](Surface q,int x,int y){
  if(q.mat==GLASS||q.mat==FILM){
   int i=x/2+y/2*s.w;
   if(ready[i])return film[i];
   ready[i]=true;
   V n=q.n,p=q.p;
   bool moving=q.mat==FILM;
   if(moving&&s.control)n=Z;
   float wav=sin(.038f*p.y+.51f*sn(p.x*.018f))*.00053f;
   n=unit(n+X*wav+Y*(.00033f*sn(.03f*p.x)));
   V ray=refl(-q.view,n);
   V c=trace(p+n,ray);
   if(moving)c=mix(c,trace(p+4*n,unit(ray+X*.006f-Y*.003f)),.17f);
   float seam=min(teeth((p.x+222.5f)/445)*445,teeth((p.y+160)/320)*320);
   V glaze=moving?V(1.16f,1,.93f):V(.72f,.91f,1.08f);
   c=c*mix(glaze,V(.82f,.96f,1.04f),moving?A.set:0)+V(11,20,28);
   if(!moving)c*=.76f+.24f*S(1,13,seam);
   return film[i]=c;
  }
  V c=lensFinish(q,unit(key-q.p),s.visibility(q.p,1.78f),1-.39f*s.ao(x,y,9));
  if(q.mat==CLOTH||q.mat==WEAVE)c+=q.c*.27f;
  return c+V(72,48,18)*pow4(1-dot(q.view,q.n));
 });
 s.finish(.22f,.29f,1.75f);
}
}
