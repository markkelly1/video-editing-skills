#pragma once
#include "optics.hpp"
#include "trace.hpp"
namespace band{
const V coat=rgb(0xcb1922),navy=rgb(0x131936),gold=rgb(0xe7a935),teal=rgb(0x107879),storm=rgb(0x32354c),flesh=rgb(0xcf7243);
const float bellRadius=47;
void street(Studio&s,float t){
 s.grid(12,16,FLOOR,rgb(0x756057),1020,1510,[&](float u,float v){return V(1020*u-510,-85,1510*v-647);});
 for(int row=0;row<3;row++){
  Frame place=pose(row==0?V(0,0,349):row==1?V(0,0,-224):V(306,0,0),row==0?pi:row==1?0:-pi*.5f);
  Local rowspace(s,place);
  for(int i=-3;i<=3;i++){
   V paints[]={rgb(0xd29c58),rgb(0x7a453e),rgb(0x3f8081),rgb(0xddd297),rgb(0xc57445)};
   V color=paints[(i+row*2+9)%5];
   float x=i*114.f,roof=210+135*noise(i,row);
   s.box({x,roof*.5f-81,-41},{113,roof,66},color,WALL);
   s.box({x,roof-81,-8},{118,10,16},pith,MATTE);
   for(int j=0;j<4;j++){
    float y=j*58.f+41;
    if(y>roof-98)break;
    s.box({x,y-26,-6},{114,3.8f,10},pith,MATTE);
    for(int k=-1;k<=1;k++){
     V c(x+35.f*k,y,-4);
     s.box(c,{25,41,6},cream,MATTE);
     s.box(c+Z*4,{20,36,5},rgb(0x193347),LACQUER);
     s.box(c+Z*7,{1.6f,34,2},pith,MATTE);
     s.box(c+Z*7+Y*5,{20,1.7f,2},pith,MATTE);
     s.box(c-Y*20+Z*6,{29,4.3f,12},cream,MATTE);
    }
   }
   s.box({x,-33,0},{112,94,16},i%2?teal:navy,WOOD);
   for(int j=-1;j<=1;j++)s.box({x+j*34.f,-42,10},{29,68,4},rgb(0x304956),LACQUER);
   for(int j=0;j<10;j++){
    V cloth=j%2?rgb(0x4c797d):rgb(0x31535f);
    s.plank({x-51+j*11.f,17,9},{x-51+j*11.f,-4,44},11.1f,2.3f,cloth,CLOTH,Y);
    s.box({x-51+j*11.f,-8,44},{11.1f,10,1.8f},cloth,CLOTH);
    s.egg({x-51+j*11.f,-12,44},{5.58f,3.6f,1.04f},cloth,CLOTH,8,4);
   }
   for(int j=-3;j<=3;j++)s.box({x+j*15.f,-41,14},{1.3f,58,1.3f},gold,BRAID);
   s.box({x,-58,18},{103,2,8},brass,GOLD);
   for(int k=-2;k<=2;k++){
    s.cylinder({x+k*18.f,-58,21},{x+k*18.f,-38+4*noise(k,i),21},3.3f,3.5f,k%2?coat:teal,LACQUER,8);
   }
   s.box({x,-82,18},{114,7,78},pith,MATTE);
  }
 }
 for(int k=-1;k<=2;k++){
  float z=-102+k*146.f;V prev;
  for(int j=0;j<=35;j++){
   V a((j-17.5f)*17.f,116+.00137f*sq((j-17.5f)*17),z);
   if(j>0){
    s.stick(a,prev,.47f,navy,LINE,5);
    s.grid(1,1,CLOTH,j%2?scarlet:cream,16,24,[&](float u,float v){
     return mix(mix(prev,a,u),(prev+a)*.5f+V(0,-24,6*sn(.23f*t+j)),v);
    });
   }
   prev=a;
  }
 }
}
void outfit(Studio&s,bool hero,float t,V face){
 V red=hero?scarlet:coat;
 s.profile({},-36,11,{{0,15,11},{.19f,16,11},{.41f,14,11},{.87f,20,12.5f},{1,10,8}},red,CLOTH,hero?24:13,13);
 s.cylinder({0,8,0},{0,16,0},7,6,navy,CLOTH,16);
 s.ring({0,13,0},Y,6.4f,.82f,gold,GOLD,16,5);
 for(int j=0;j<5;j++){
  float h=3-j*4.3f;
  s.sweep({-10,h,10},{-5,h-3,15},{7,h-3,15},{10,h,10},.82f,gold,GOLD,14,5);
  for(int k:{-1,1})s.egg({10.f*k,h,10.6f},{1.2f,1.2f,1},gold,GOLD,8,5);
 }
 for(int k:{-1,1}){
  s.egg({k*17.f,8,0},{8,3,8},gold,GOLD,12,7);
  s.egg({k*17.f,5,0},{8.44f,4,7.63f},red,CLOTH,11,6);
 }
 s.plank({-13,8,10},{12,-13,13},4.83f,1.12f,cream,BRAID);
 V n(0,22,2);
 Frame head=pose(n,.31f*sn(.079f*t),.12f+.11f*sn(.22f*t),.09f*sn(.15f*t));
 if(hero){
  Frame h=head;h.x*=.129f;h.y*=.129f;h.z*=.129f;
  Player p{s};p.light=true;p.age=.1f;p.makeup=.02f;p.skin=face;p.rouge=rgb(0x9c3022);p.iris=teal;p.brow=navy;
  p.skull=head;p.gaze=V(-25,31,121);p.open=1.23f;p.blink=g(t,124,1.42f);p.arch=.32f;p.smile=.48f+.37f*S(118,142,t);p.laugh=.43f*sn(t*.32f)*sn(t*.32f);
  Local local(s,h);p.head();
 }else{
  Local h(s,head);
  s.egg({0,1,0},{8.34f,10,8.3f},face,FACE,14,10);
  s.egg({0,0,8.1f},{2.1f,2.4f,2.33f},face,FACE,8,6);
  for(int k:{-1,1}){
   s.egg({k*3.55f,2.3f,7},{2,2.3f,1.11f},cream,EYE,8,5);
   s.egg({k*3.55f,2.3f,7.8f},{1,1.48f,.69f},navy,EYE,8,5);
  }
 }
 {
  Local hat(s,head);
  s.egg({0,6,7},{12,1.5f,7.2f},navy,LACQUER,16,9);
  s.cylinder({0,6,0},{0,23,0},10.8f,12.1f,navy,CLOTH,22);
  for(float h:{7.f,20.f,22.f})s.ring({0,h,0},Y,h<10?11:12,.69f,gold,GOLD,22,5);
  s.egg({0,14,11.34f},{3.35f,4.3f,1.4f},gold,GOLD,12,7);
  s.sweep({0,19,8},{1,28,12},{4,39,1},{1,31,-9+4*sn(.26f*t)},[](float u){return .64f+4.62f*sn(pi*u);},hero?chalk:scarlet,hero?SATIN:CLOTH,18,9);
 }
}
Frame drumPose(float t){
 float stop=S(82,126,t);
 float x=51+10*sn(.081f*t)*S(63,40,t)+50*S(45,89,t)-18*stop;
 float z=284-1.44f*(t-.05f*sq(pos(t-52))+.05f*sq(pos(t-62)))-237*S(55,121,t);
 float heading=2.93f-.25f*sn(.076f*t)+3.06f*S(79,120,t);
 return pose({x,1.24f*cs(.76f*t)-1.87f,z},heading,.051f*sn(.38f*t),.047f*sn(.38f*t));
}
V planted(Frame body,float f,int side){
 // Freeze the supporting shoe in street coordinates. Swing the opposite foot between alternate landings.
 constexpr float period=tau/.38f;
 float phase=f/period+(side<0?.5f:0),u=frac(phase);
 float start=f+( .25f-u)*period;
 auto mark=[&](float t){
  Frame pose=drumPose(t);
  V q=pose.p+pose.x*(8.7f*side)+pose.z*3.42f;
  q.y=-81.08f;
  return q;
 };
 float swing=lin(.5f,1,u);
 V point=mix(mark(start),mark(start+period),smooth(swing))+Y*(8.23f*sq(sn(pi*swing)));
 return body.inverse(point);
}
void marcher(Studio&s,Frame body,float t,bool hero){
 Local pose(s,body);float step=.38f*t;
 V skin=hero?rgb(0x9e4627):flesh;
 outfit(s,hero,t,skin);
 for(int k:{-1,1}){
  V hip(k*7.f,-32,0),knee(k*8.3f,-55+4*k*sn(step),8+11*k*cs(step)),shoe(k*8.f,-80+5*pos(k*sn(step)),16*k*cs(step));
  Frame shoeAxis;
  if(hero){
   V floor=planted(body,t,k);
   V horizontal=unit(body.z-Y*body.z.y);
   auto local=[&](V a){return body.inverse(body.p+a);};
   shoeAxis={V(),local(cross(Y,horizontal)),local(Y),local(horizontal)};
   shoe=floor-shoeAxis.z*3.42f;
   knee=bend(hip,shoe,25.1f,25.94f,V(k*.09f,-.2f,1));
  }
  s.limb(hip,knee,7.4f,navy,CLOTH);
  s.egg(knee,{5.4f,5.4f,5.4f},navy,CLOTH,9,5);
  s.limb(knee,shoe,5.2f,navy,CLOTH,true);
  s.egg(shoe+shoeAxis.z*3.42f,{5.2f,4,9.1f},navy,LACQUER,16,8,shoeAxis);
 }
 if(hero){
  V c(0,-23,23);
  s.cylinder(c-Y*11,c+Y*11,16,16,teal,LACQUER,36);
  s.cylinder(c+Y*11,c+Y*11.4f,15.6f,15.6f,cream,WEAVE,33);
  for(float h:{-10.f,-8.f,10.5f,12.f})s.ring(c+Y*h,Y,16.2f,.85f,gold,GOLD,32);
  for(int j=0;j<16;j++)s.stick(c+xz(tau*j/16)*16.5f-Y*9,c+xz(tau*(j+1)/16)*16.5f+Y*10,.71f,chalk,BRAID,6);
 }else{
  s.cylinder({0,17,10},{0,17,36},1.52f,2.4f,gold,GOLD,12);
  s.cylinder({0,17,33},{0,17,46},2.4f,10.6f,gold,GOLD,17);
  s.cylinder({0,17,46},{0,17,46.2f},9.7f,9.8f,rgb(0x74411d),GOLD,19);
  s.ring({0,17,46.2f},Z,10,.87f,gold,GOLD,23,6);
 }
 for(int k:{-1,1}){
  float beat=powf(pos(.5f+.5f*k*sn(.61f*t)),.66f);
  V sh(k*16.f,5,0);
  V wr=hero?V(k*18.f,1+3*beat,19):V(k*5.f,14,19+k*6.f);
  V el=bend(sh,wr,18.3f,18,V(k*.96f,-1,.2f));
  s.limb(sh,el,6.44f,coat,CLOTH);
  s.egg(el,{4.8f,4.7f,4.9f},coat,CLOTH,9,5);
  s.limb(el,wr,5.62f,coat,CLOTH,true);
  s.cylinder(mix(el,wr,.71f),wr,4.7f,4.2f,navy,WEAVE,12);
  s.ring(mix(el,wr,.74f),unit(wr-el),4.83f,.66f,gold,GOLD,13,5);
  V stickTip(4.8f*k,-10.2f+19*beat,25);
  V dir=hero?unit(stickTip-wr):Y;
  if(hero){
   s.stick(wr-dir*6,wr+dir*18.3f,.73f,brass,WOOD,8);
   s.egg(wr+dir*18.3f,{1.44f,1.44f,1.44f},cream,WEAVE,9,6);
  }
  s.egg(wr,{4.69f,4.55f,4.33f},cream,CLOTH,12,7);
  for(int i=0;i<4;i++)s.egg(wr+V(-2.56f*k,(i-1.5f)*1.74f,2.87f),{2.06f,.89f,1.6f},cream,CLOTH,8,5);
  s.egg(wr+V(-2.1f*k,3.3f,.3f),{2.8f,1.6f,2.63f},cream,CLOTH,9,5);
 }
}
void parade(Studio&s,float t){
 // The lead file turns left. The drummer catches up along the far side of the flare.
 for(int i=0;i<4;i++){
  float x=-42-1.95f*t-66*i;
  if(x<-302)continue;
  float f=t+i*1.6f;
  marcher(s,pose({x,1.52f*sn(.76f*f),231+12*sn(.02f*x)},-2.19f,0,-.04f*sn(.38f*f)),f,false);
 }
 marcher(s,drumPose(t),t,true);
}
void bell(Studio&s,float t){
 Frame f=pose({0,-6.2f+1.08f*sn(.21f*t)+6.3f*S(55,98,t),1.37f*sn(.18f*t)},.014f*sn(.101f*t),.013f*sn(.17f*t),0);
 Local instrument(s,f);
 s.grid(124,55,GLASS,brass,47,1,[&](float u,float v){
  float r=8+39*v;
  float b=47-r;float z=s.control?-.76f*b:-.009f*b-.00049f*b*b-27.3f*expf((b-39)/1.67f);
  return xy(u*tau)*r+Z*z;
 },true);
 s.ring({},Z,47.15f,1.44f,brass,CHROME,135,16);
 s.ring({0,0,-1.9f},Z,46.41f,1.32f,gold,CHROME,133,12);
 s.cylinder({0,0,-76},{0,0,-29.42f},6.8f,8.1f,rgb(0x281318),IRON,52);
 s.ring({0,0,-29.64f},Z,7.87f,.53f,brass,GOLD,49,6);
 s.sweep({0,0,-54},{0,-146,-63},{65,-113,-61},{63,-12,-62},6.23f,gold,GOLD,31,15);
 for(int j=0;j<3;j++){
  V p(43+j*7.f,-23,-54);
  s.cylinder(p,p-Y*51,3.14f,3.11f,gold,GOLD,18);
  s.cylinder(p,p+Y*5,1.1f,1.1f,silver,STEEL,12);
  s.cylinder(p+Y*5,p+Y*7,2.93f,2.93f,cream,GEM,16);
 }
}
V sky(V d){
 float t=S(-.14f,.67f,d.y);
 V c=mix(V(255,221,163),V(45,144,187),t);
 c+=V(244,198,132)*spec(dot(d,unit(V(-.44f,.47f,-.82f))),42);
 return c;
}
V shade(Studio&s,Surface q,V l,float ao){
 if(q.mat==FLOOR){
  float edge=min(teeth(q.p.x/31),teeth(q.p.z/43));
  q.c*=.89f+.39f*S(.014f,.036f,edge)+.11f*value(q.p.x*.19f,q.p.z*.13f);
 }
 if(q.mat==WALL)q.c*=1+.053f*value(q.p.x*.31f+q.p.z*.27f,q.p.y*.16f);
 V c=lensFinish(q,l,s.visibility(q.p,1.49f),ao);
 if(q.mat==FACE)c+=V(50,33,23);
 if(q.mat==CLOTH)c+=q.c*.17f;
 return mix(c,V(225,196,141),.16f*S(222,470,len(q.p)));
}
void shoot(Studio&s){
 float t=s.frame;
 street(s,t);parade(s,t);
 int group=s.tri.size();bell(s,t);
 float eyeY=-6.2f+8.6f*S(55,101,t);
 s.eye({0,eyeY,142},{0,eyeY,0},.74f+.194f*(1-S(54,104,t)));s.cam.w2=(.368f+.122f*(1-S(54,104,t)))*s.W;
 V lamp(-250,366,141);
 s.shadows(1130,lamp,{25,-8,74},.71f);
 ray::World mesh(s,group);
 s.def=rgb(0x84bfcb);
 vector<V>coating(s.w*s.h);vector<bool>valid(s.w*s.h);vector<float>power(s.w*s.h);
 s.develop([&](Surface q,int x,int y){
  if(q.mat!=GLASS&&q.mat!=CHROME)return shade(s,q,unit(lamp-q.p),1-.45f*s.ao(x,y,4.7f));
  int i=x/2+y/2*s.w;
  if(valid[i])return coating[i];
  valid[i]=true;
  V ray=refl(-q.view,q.n),origin=q.p+q.n*.051f;
  V image(35,16,5);
  float v=q.v;
  power[i]=q.mat==CHROME?.77f:S(.35f,.18f,v);
  if(q.mat==GLASS&&q.v<.129f)return coating[i]=V(43,18,7)+V(144,63,21)*(.44f+.42f*sn(q.u*.26f))*g(q.v,.096f,.034f);
  float atten=1;
  for(int b=0;b<2;b++){
   auto h=mesh.hit(origin,ray);
   if(h.index<0){image=sky(ray);break;}
   auto r=mesh.surface(origin,ray,h);
   if(r.mat!=GLASS&&r.mat!=CHROME){
    image=shade(s,r,unit(lamp-r.p),1);
    break;
   }
   origin=r.p+r.n*.061f;ray=refl(-r.view,r.n);atten*=.63f;
  }
  float radius=q.v;
  float spin=sn(radius*546+.76f*sn(q.u*14));
  V c=image*V(1.11f,.87f,.51f)*atten+V(22,11,4);
  float glint=g(ray.z,.61f,.061f)+g(ray.x,.5f,.072f);
  c+=V(66,39,13)*glint;
  if(q.mat==CHROME)c=mix(c,V(244,158,34),.54f)+V(78,72,41)*(.5f+glint);
  else c=mix(V(54,23,9),c,S(.02f,.19f,q.v))* (1+.018f*spin);
  return coating[i]=c;
 });
 auto soft=s.blur(s.color,max(1,s.w/740),2);
 for(int i=0;i<s.w*s.h;i++){
  if(valid[i]&&i>s.w&&i<(s.h-1)*s.w){
   V vertical=coating[i-s.w]+coating[i+s.w];
   V horizontal=coating[i-1]+coating[i+1];
   float diff=abs(luma(horizontal-vertical));
   V aa=(horizontal+vertical)*.25f;
   s.color[i]=mix(s.color[i],aa,.24f*S(10,136,diff));
  }
  s.color[i]=mix(s.color[i],soft[i],.94f*power[i]);
 }
 s.finish(.23f,.26f,1.83f,151,6);
}
}
