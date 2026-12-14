#pragma once
#include "optics.hpp"
namespace market{
constexpr float R=106,D=162,rx=36,ry=21.14f;
const V claret=rgb(0x78222e),malachite=rgb(0x136558),yellow=rgb(0xf5bb3b),tangerine=rgb(0xf73e1d),dark=rgb(0x1c2027);
struct Cap{
 float focal,w,h;bool plane;
 V operator()(V p)const{
  V eye=Z*D;
  if(plane){
   float d=p.z-2*R+D;
   return {.5f*w+focal*p.x/d,.5f*h-focal*p.y/d,1/d};
  }
  // The bisector is the normal of the actual reflection point on the sphere.
  V n=unit(unit(p)+Z);
  for(int i=0;i<6;i++){
   V q=R*n;
   V normal=unit(unit(eye-q)+unit(p-q));
   n=unit(n*.62f+normal*.38f);
  }
  V q=n*R;
  float ratio=focal/(D-q.z);
  return {.5f*w+q.x*ratio,.5f*h-q.y*ratio,1/(len(eye-q)+len(p-q))};
 }
};
void can(Studio&s,V p,float r,float h,int n,bool full=false){
 V colors[]={scarlet,malachite,yellow,claret,tangerine};
 V c=colors[n%5];
 s.cylinder(p-Y*(h*.5f),p+Y*(h*.5f),r,r,c,INLAY,full?18:10);
 if(full){
  for(float k:{-1.f,1.f}){
   s.ring(p+Y*(k*(h*.5f-.32f)),Y,r,.38f,silver,STEEL,22,6);
   s.cylinder(p+Y*(k*(h*.5f-.42f)),p+Y*(k*h*.5f),r*.95f,r*.94f,silver,STEEL,21);
  }
  s.egg(p-V(0,0,r),{r*.53f,h*.27f,.21f},yellow,SATIN,12,8);
  s.egg(p-V(0,.16f,r+.2f),{r*.31f,h*.17f,.23f},scarlet,SATIN,10,7);
  s.egg(p+V(.5f,h*.17f,-r-.44f),{1.22f,.59f,.23f},malachite,CLOTH,9,5);
 }
}
void rollPack(Studio&s,V p){
 s.cylinder(p+Z*8,p-Z*8,9.6f,9.6f,chalk,WEAVE,31);
 for(int k=0;k<4;k++)s.ring(p-Z*8.01f,Z,4.6f+k*1.15f,.083f,cream*.82f,WEAVE,26,4);

 s.ring(p-Z*8.02f,Z,9.17f,.55f,chalk,WEAVE,29,5);
 s.cylinder(p-Z*8.1f,p-Z*8.17f,2.7f,2.7f,rgb(0x975224),WOOD,18);
 s.ring(p-Z*8.18f,Z,2.76f,.36f,brass,BRAID,20,5);
 s.cylinder(p-Z*8.19f,p-Z*8.24f,2.15f,2.15f,dark,MATTE,16);
 s.grid(33,4,SATIN,rgb(0x319997),60,4,[&](float u,float v){return p+xy(tau*u)*9.69f+Z*(v*4-2);},true);
}
struct Beat{
 float t,catcher,yield,press,slip;
 V centre[2][3];
 float spin[2][3];
 V freeHand,held,lift;
 Beat(float f):t(f){
  catcher=S(42,60,t);
  yield=S(59,70,t)-S(71,89,t);
  press=S(75,94,t)-S(95,108,t);
  slip=S(55,68,t)-S(81,101,t);
  const float angles[]={
   .265f*saillag(20,61)*(1-S(64,92,t)),
   .56f*saillag(28,64)*(1-S(72,101,t))+.043f*g(t,68,4),
   .73f*saillag(33,61)*(1-S(77,109,t))+.52f*slip-.088f*g(t,104,5)+.064f*g(t,111,4)
  };
  V below(64.6f,-15.92f,186);
  for(int i=0;i<3;i++){
   V r=below+roll(Y*19.5f,angles[i]);
   centre[0][i]=r;
   float tilt=angles[i];
   if(i==2)tilt=.41f*saillag(39,67)*(1-S(76,116,t));
   centre[1][i]=r+roll(X*19.5f,tilt);
   if(i==2){
    V follow=centre[1][1]+roll(Y*19.5f,.50f*saillag(38,70)*(1-S(84,120,t)));
    V delta=follow-r;
    centre[1][i]=r+unit(delta)*max(len(delta),19.5f);
   }
   spin[0][i]=angles[i]*(i==2?2.16f:1.13f);
   spin[1][i]=tilt*(i==2?2.8f:1.28f);
   below=r;
  }
  float cup=.51f+.27f*yield-.11f*press;
  lift=roll(Y,cup);
  held=centre[0][2]-roll(X,cup)*11.53f-lift*3.3f-Z*3.15f;
  freeHand=mix(V(39,-19,150),held,catcher)+V(-3,7,-13)*sn(pi*catcher);
  freeHand+=V(-16,-41,-11)*S(109,143,t);
 }
 float saillag(float a,float b)const{return sq(lin(a,b,t));}
};
void stampedRoll(Studio&s,const Beat&A,int i,int j){
 V centre=A.centre[i][j];
 float spin=A.spin[i][j];
 Local l(s,pose(centre,0,0,spin));
 rollPack(s,{});
 if(j==2){
  // The paper moves round the core. A loose end continues to swing after the fingers have closed.
  s.grid(27,1,INSET,i?rgb(0x227987):malachite,1,1,[&](float u,float v){
   return xy((i?.72f:-.36f)+1.31f*u)*(4+v*4)-Z*8.34f;
  });
  for(int k=0;k<3;k++){
   V p=xy((i?.87f:-.21f)+.43f*k)*6-Z*8.48f;
   s.egg(p,{.71f,1.05f,.23f},cream,MATTE,8,6);
  }
  if(!i){
   float amount=1.8f+11.5f*A.slip;
   V gravity=roll(-Y,-spin);
   s.grid(5,10,WEAVE,chalk,5,amount,[&](float u,float v){
    V attach=xy(-.87f)*9.33f;
    return attach+gravity*(amount*v)+X*(.98f*sn(5*v-A.t*.39f)*v)-Z*(5+v+u*3.68f);
   });
  }
 }
}
// Approach each tin from the side. A radial palm and five travelling pads stay clear of the rolled lips.
struct Carry{
 V tin,wrist,centre;
 float open,angle;
 Carry(float f){
  float lift=S(0,49,f),release=S(51,62,f),withdraw=S(55,83,f),rest=S(77,103,f);
  tin=mix(V(-34,3,155),V(-52,7.5f,145),lift)+Y*(12*sn(pi*lift));
  centre=tin+V(1.62f,.4f,0)*release+V(8.1f,-1,10.93f)*withdraw+
          V(5.2f,-14,.38f)*rest+V(2.3f,1.4f,2.23f)*sn(pi*withdraw);
  open=release-.38f*rest;
  angle=-.8f*(1-S(0,34,f));
  wrist=centre+yaw(V(10.49f,.12f,5.48f),angle);
 }
 void grip(Studio&s,V skin){
  Local m(s,pose(centre,angle));
  s.egg({9.04f,.25f,2.43f},{2.43f,4.88f,4.92f},skin,FACE,18,12,pose({},-.23f));
  s.egg({10.42f,.12f,5.35f},{2.88f,3.28f,3.12f},skin,FACE,13,10);
  for(int i=0;i<5;i++){
   float y=3.18f-2.14f*i;
   bool thumb=i==4;
   auto path=[&](float u){
    float a=thumb?mix(.47f,1.45f,u):mix(-.04f,-.926f+.059f*sq(i-1.21f),u);
    float r=(thumb?7.72f:7.29f)+1.84f*pow4(1-u);
    float stretch=1.68f*open*sq(u);
    V p=V(r*cs(a),thumb?1.3f+.61f*u:y+.32f*sn(pi*u),r*sn(a));
    return p+V(1.67f,(thumb?.83f:.092f*y),thumb?1.22f:-.86f)*stretch;
   };
   float r=thumb?1.35f:.99f;
   s.tube(16,8,FACE,skin,path,[&](float u){return r*(1.12f-.21f*u+.057f*sn(pi*4*u));},Y);
   V tip=path(1);
   s.egg(tip,{.91f*r,r,.91f*r},skin,FACE,10,7);
   if(!thumb)s.egg(tip+unit(V(tip.x,0,tip.z))*.78f,{.69f,.64f,.19f},mix(skin,chalk,.46f),LIPS,9,5,pose({},-.38f));
  }
 }
};
void grocer(Studio&s,Beat A){
 float f=A.t,look=S(37,53,f)-S(86,112,f),bonus=S(113,140,f);
 V tee=pith,apron=malachite,skin=rgb(0xde905a);
 V base(-6+4*look-8*A.yield+5*A.press,-22+2*sn(f*.13f)-7*A.yield+4*A.press,181-5*A.yield);
 Frame body=pose(base,pi+.37f-.54f*look,.17f,-.14f+.21f*look-.17f*A.yield+.114f*A.press);
 {
  Local local(s,body);
  s.profile({},-59,26,{{0,24,15},{.35f,27,19},{.65f,28,18},{.89f,26,14},{1,12,9}},tee,CLOTH,24,23);
  s.grid(32,20,WEAVE,apron,44,56,[&](float u,float v){
   float a=(u-.5f)*(2.54f-1.22f*v);
   return V(29*sn(a),-57+62*v,(20-v)*cs(a)+.6f);
  });
  for(float k:{-1.f,1.f}){
   s.sweep({k*14,1,16},{k*16,17,16},{k*8,28,8},{k*8,26,-7},1.68f,apron,WEAVE);
   s.egg({k*15,1,17},{2.02f,2.03f,1.3f},brass,GOLD,9,6);
   s.egg({k*6,19,13},{6.7f,4.4f,3.1f},claret,SATIN,11,7);
  }
  s.egg({0,19,15},{4,4,4},scarlet,SATIN,9,7);
  s.cylinder({0,18,0},{0,34,0},8,6,skin,FACE);
 }
 V crown=body(0,36,2)+V(0,2,0);
 Frame head=pose(crown,pi+.57f-1.12f*look,.22f-.28f*look,.13f-.19f*look+.24f*A.yield-.09f*A.press);
 Player p{s};
 p.light=true;p.age=.76f;p.makeup=0;p.wide=.89f;p.skin=skin;p.iris=rgb(0x437651);p.brow=rgb(0x532826);p.smile=.23f-.35f*look+.47f*bonus;
 p.open=1.13f+.35f*look;p.arch=.61f*look;p.aside=.27f*look;p.blink=g(f,19,2.2f)+g(f,66,1.9f)+g(f,101,2.4f);p.pout=.24f*look;
 p.skull=head;p.gaze=crown+7*mix(V(-48,-21,-35),V(64,23,-29),look);
 {
  float scale=.146f;
  Frame h=head;h.x*=scale;h.y*=scale;h.z*=scale;
  Local a(s,h);p.head();
  for(float k:{-1.f,1.f}){
   s.egg({74*k,23,1},{10,32,26},p.brow,HAIR,11,8);
   s.egg({k*20,-41,68},{24,8,9},p.brow,HAIR,15,8,pose({},.4f*k,0,-.18f*k));
   s.ring({k*31,6,74},Z,23,2.68f,dark,MATTE,23,6);
  }
  s.stick({-9,8,75},{9,8,75},2.73f,dark,MATTE,7);
  s.profile(pose({0,45,0},0,.13f,.13f),0,68,{{0,83,78},{.29f,91,86},{.59f,92,85},{1,23,23}},scarlet,CLOTH,28,13);
  s.egg({0,42,67},{88,7,49},claret,SATIN,21,8);
  s.ring({0,62,0},Y,87,4,cream,BRAID,28,6);
 }
 Carry hold(f);
 can(s,hold.tin,6.2f,13,0,true);
 for(int k:{-1,1}){
  V sh=body(-k*21,14,0),wrist=k<0?hold.wrist:A.freeHand;
  V elbow=k<0?bend(sh,wrist,32,30,V(-1,-.28f,0)):
    bend(sh,wrist,33,32,V(.59f-.31f*A.yield,-1,-1.13f-.35f*A.yield));
  s.egg(sh,{9.38f,10,9},tee,CLOTH,13,10);
  s.limb(sh,elbow,8.44f,tee,CLOTH);
  s.egg(elbow,{6.62f,6.62f,6.62f},skin,FACE,12,8);
  s.cylinder(mix(sh,elbow,.72f),elbow,8.12f,8.39f,malachite,CLOTH,15);
  s.limb(elbow,wrist,k<0?6.68f:5.38f,skin,FACE,true);
  if(k<0){hold.grip(s,skin);continue;}
  V up=unit(A.lift+.13f*Z);
  Frame hand=lookY(wrist,wrist+up,unit(cross(A.lift,Z)+.42f*Z));
  mitten(s,hand,skin,.19f+.67f*A.slip,1.19f);
 }
}
void store(Studio&s,Beat A){
 for(int k:{-1,1}){
  // Splayed shelves and cast-iron brackets. Every line bows through the reflector.
  s.grid(37,17,WALL,rgb(0x19585b),280,194,[&](float u,float v){return V(k*126.f,-108+194*v,135+u*280);});
  for(int j=0;j<5;j++){
   float y=-64+j*31;
   s.grid(20,4,WOOD,rgb(0x824826),265,35,[&](float u,float v){return V(k*(98+29*v),y,141+u*265);});
   s.grid(21,1,BRAID,brass,265,4,[&](float u,float v){return V(k*98.f,y-v*4,141+u*265);});
   for(int i=0;i<16;i++)can(s,{k*109.f,y+11,148+i*16.f},6.87f,22,(j+2*i+k+4)%5);
  }
 }
 s.grid(32,32,FLOOR,cream,310,380,[&](float u,float v){return V(310*u-155,-83,128+380*v);});
 s.grid(32,25,WALL,jade,320,216,[&](float u,float v){return V(320*u-160,216*v-108,406);});
 s.grid(23,26,MATTE,pith,320,268,[&](float u,float v){return V(u*320-160,88,v*268+138);});
 for(int j=-3;j<=3;j++){
  s.plank({j*35.f,83,152},{j*35.f,83,403},5,6,j%2?cream*1.19f:claret,j%2?BULB:WOOD,Y);
  for(int i=0;i<5;i++){
   V p(j*38.f,i*33.f-69,391);
   s.box(p,{36,29,11},mix(scarlet,jade,.41f),WALL);
   s.box(p-Z*6,{32,24,3},i%2?cream:silver,INLAY);
  }
 }
 s.grid(30,11,WOOD,rgb(0xd58c53),186,78,[&](float u,float v){float x=u*186-93;return V(x,-38-7*S(32,52,x),127+v*78);});
 s.grid(30,7,WOOD,claret,187,52,[&](float u,float v){return V(u*187-93,-38-v*52,127);});
 for(float h:{-39.f,-42.f})s.tube(35,6,GOLD,brass,[&](float u){return V(u*187-93,h,126.7f);},.64f);
 for(int i=-4;i<=0;i++)
  for(int j=0;j<(i==-2?3:i==-3||i==-1?2:1);j++)can(s,{-25+i*13.5f,-31.5f+13*j,145},6.2f,13,abs(i+j),true);
 V base(55,-6,186);
 for(int i=0;i<2;i++)for(int j=-2;j<=-1;j++)rollPack(s,base+V(9.6f+19.5f*i,9.58f+19.5f*j,0));
 {
  for(int i=0;i<2;i++)for(int j=0;j<3;j++)stampedRoll(s,A,i,j);
 }
 grocer(s,A);
}
V rim(float a,float r){
 float x=cs(a)*rx*r,y=sn(a)*ry*r;return {x,y,sqrt(R*R-x*x-y*y)};
}
void mount(Studio&s){
 s.box({0,0,81},{138,91,5},jade,WOOD);
 for(int i=-8;i<=8;i++)s.box({i*7.5f,0,85},{1.03f,91,2.4f},brass,GOLD);
 for(int k:{-1,1}){
  s.cylinder({k*47.f,-44,97},{k*47.f,44,97},2.36f,2.36f,cream,BULB,18);
  for(int i=0;i<11;i++){
   V p(k*(25.f+i*.87f),15+1.46f*i,100);
   s.ring(p,i%2?Z:X,1.11f,.28f,brass,GOLD,13,5);
  }
 }
 for(int k=0;k<3;k++){
  s.tube(137,12,k==1?GOLD:LACQUER,k==1?brass:scarlet,[&](float u){return rim(u*tau,1.02f+.043f*k);},k==1?1.46f:.83f);
 }
 s.grid(144,29,GLASS,cream,1,1,[&](float u,float v){return rim(tau*u,v);},true);
 for(int i=0;i<48;i++){
  V a=rim(tau*i/48,1.066f);
  s.egg(a+Z*1.31f,{.51f,.51f,.49f},dark,IRON,9,5);
 }
}
void shoot(Studio&s){
 Beat A(s.frame);
 float lens=.736f+.036f*sn(pi*s.t);
 Studio reflected(s.w,s.h,2,s.frame,'a');
 reflected.eye({0,0,108},{0,0,187},lens);
 reflected.imagePoint=Cap{lens*reflected.W,float(reflected.W),float(reflected.H),s.control};
 V lamp(-68,78,143);
 reflected.shadows(1030,lamp,{0,-8,179},.55f);
 store(reflected,A);
 reflected.develop([&](Surface q,int x,int y){
  float vis=reflected.visibility(q.p,.49f);
  if(q.mat==FLOOR)q.c*=.56f+.44f*((int(floorf(q.p.x/27))+int(floorf(q.p.z/27)))&1);
  if(q.mat==INLAY){
   float edge=teeth(q.v/21);
   q.c=mix(q.c,pith,.72f*g(q.v,2,1.12f)+.63f*g(q.v,10.8f,.82f));
  }
  if(q.mat==CLOTH)q.c*=1-.32f*S(.21f,.33f,teeth(q.u/5.76f));
  if(q.mat==WEAVE&&q.c.x<100)q.c*=1+.062f*sn(q.u*4)+.031f*sn(q.v*4);
  if(q.mat==WOOD)q.c*=1+.072f*value(q.p.x*.38f+q.p.z*.27f,q.p.y*2+q.p.z*1.81f);
  if(q.mat==INLAY&&abs(q.p.x)>82){
   float edge=teeth(q.u/19.f);
   q.c=mix(q.c,cream,.82f*S(.16f,.13f,edge)*g(q.v,11,4));
   q.c*=.86f+.12f*sn(q.v*1.11f)+.14f*S(0,2,q.v);
  }
  V c=lensFinish(q,unit(lamp-q.p),vis,1-.47f*reflected.ao(x,y,3));
  if(q.mat==WEAVE&&q.c.x>180)c+=V(34,39,31)*(.7f+.3f*q.n.z);
  if(q.mat==INLAY&&abs(q.p.x)>82)c*=.71f;
  c*=.86f+.22f*bell(q.p.x/85);
  return mix(c,V(34,43,55),.46f*S(211,405,q.p.z));
 });
 s.eye({0,0,D},{0,0,0},lens);
 mount(s);
 s.develop([&](Surface q,int x,int y){
  if(q.mat!=GLASS)return lensFinish(q,unit(V(-60,33,143)-q.p),1,1);
  V c=reflected.color[x/2+y/2*s.w];
  float r=len(V(q.p.x/rx,q.p.y/ry));
  float chips=value(q.p.x*2.8f,q.p.y*2.7f);
  float scuff=S(.86f,.99f,r)*S(.27f,.68f,chips+.42f*value(q.p.x*.68f,q.p.y*.53f));
  float glow=g(q.p.x+.37f*q.p.y,-23+2*s.t,7.f);
  float rolloff=S(.51f,.99f,r);
  float scratch=g(q.p.y+18+.028f*q.p.x*q.p.x,0,.044f)*S(8,29,abs(q.p.x));
  return mix(c*V(.99f,1.03f,1.02f)*(1-.19f*rolloff)+V(6,9,13)+V(23,30,32)*(glow+scratch),brass*.69f,scuff);
 });
 s.finish(.18f,.32f,1.83f,58,7);
}
}
