#pragma once
#include "trainer.hpp"
namespace rink{
using namespace cast;
constexpr V red=rgb(0xe3212d),whiteKit=rgb(0xe6f6ff),blue=rgb(0x12408b),navy=rgb(0x091c3f),leather=rgb(0x121b2c),lamp(293,361,438),steel=rgb(0x94b4c4),yellow=rgb(0xffaf17);
struct Trajectory{
 float t;
 static float z(float t){
  float f=pos(.733f-t);return -474+6704*sq(f);
 }
 static float x(float t){return -398+570*S(.02f,.742f,t);}
 static V skate(float t,float side){
  float wide=S(.15,.517,t);return {x(t)+side*(129+93*wide),0,z(t)+side*(51+98*wide)};
 }
 static float yawAngle(float t,float side){return 1.396f-.281f*side-(1.293f-.303f*side)*S(.129f+.029f*side,.44f+.037f*side,t);}
 static Frame frame(float t,float side){return pose(skate(t,side),yawAngle(t,side),-.39f*window(.207f,.439f,.731f,.964f,t));}
 // Invert the linear slide coordinate. Each track has a centre and a worn lip.
 static float at(float z,float side){
  float t=.733f-sqrt(pos(z+474-side*149)/6704);
  for(int i=0;i<2;i++)t=.733f-sqrt(pos(z+474-side*(51+98*S(.15,.517,t)))/6704);
  return t;
 }
 V cut(float px,float pz,float side)const{
  float time=at(pz,side);V p=skate(time,side),tip=skate(t,side);
  float w=S(.151f,.487f,time);
  float dx=px-p.x;
  float depth=pz-tip.z+dx*sn(yawAngle(t,side));
  float ready=S(-5,8,depth)*S(3174,2200,pz);
  float width=4+w*77;
  float narrow=abs(dx+1.2f*sn(pz*.034f));
  float x=narrow/width+fBm2(px*.026f,pz*.049f)*.054f+fBm2(px*.154f,pz*.16f)*.027f;
  float nick=S(1,.79f,x)*ready;
  float lip=g(x,.991f,.083f)*ready,furrow=g(x,.2f,.53f);
  float chatter=.47f+.29f*sn(.47f*dx+.48f*sn(.36f*pz))+.139f*sn(pz*.11f);
  return V(nick*chatter,lip,(chatter*.42f+furrow)*nick);
 }
};
inline void boot(Film&s,float side,float t){
 Frame f=Trajectory::frame(t,side);Local foot(s,f);
 // A hollow holder and a polished, rockered runner.
 for(float d:{-1.f,1.f}){
  s.grid(40,3,STEEL,steel,317,21,[&](float u,float v){
   float x=2*u-1;return V(x*151,29*v+23*hill(abs(x)),2.7f*d);
  });
  s.pipe({-129,21,7*d},{119,21,7*d},5,5,whiteKit,WAX,7);
  for(float sign:{-1.f,1.f}){
   s.grid(15,6,WAX,whiteKit,96,72,[&](float u,float v){
    float x=sign*(81+(u-.5f)*(58+89*v));
    return V(x,22+52*v+12*sn(pi*u)*(1-v),d*(6+24*v));
   });
  }
  s.thread([&](float u){return bez(V(-96,38,12*d),V(0,94,43*d),V(97,38,12*d),u);},6.f,whiteKit,WAX,12,6);
 }
 s.lathe({0,72,0},{{147,-5,50},{156,4,61},{149,22,59}},navy,STEEL,44,0,8,.67f);
 s.lathe({0,74,0},{{143,13,54},{148,31,57},{136,54,49},{91,72,47},{35,83,34}},leather,CLOTH,48,0,8,.73f);
 s.lathe({-77,97,0},{{57,0,49},{61,53,56},{59,98,51},{61,145,54},{64,153,57},{44,159,42}},leather,CLOTH,36,0,8,.72f);
 for(float d:{-1.f,1.f}){
  s.thread([&](float u){return bez(V(-126,221,d*42),V(-141,103,d*56),V(98,105,51*d),u);},5.f,blue,WAX,21,6);
  s.thread([&](float u){return bez(V(-67,184,d*56),V(-83,132,d*62),V(33,121,54*d),u);},4.f,whiteKit,STEEL,16,5);
  for(int i=0;i<9;i++){
   auto lace=[&](float a){return V(90-137*sn(i*.188f)+5*sn(a*pi),145+84*sq(i/8.f)+6*sn(a*pi),d*(1-2*a)*34);};
   s.thread(lace,3.5f,whiteKit,CLOTH,10,5);
   s.egg(lace(0),{6,6,6},steel,STEEL,7,5);
  }
  for(int i=-4;i<=4;i++)s.egg({i*26.f,82,d*54},{3,3,3},steel,METAL,6,4);
 }
}
inline void striker(Film&s,float t){
 float lean=window(.133,.47,.722,.971,t);
 V base(Trajectory::x(t),0,Trajectory::z(t));
 V hip=base+V(-21-124*lean,881-234*lean,78+97*lean);
 float yawAngle=pi-.34f-1.16f*lean;
 for(float side:{-1.f,1.f}){
  boot(s,side,t);
  V ankle=Trajectory::frame(t,side)({-69,151,0});
  V root=hip+X*side*107;
  V knee=bone(root,ankle,V(.36f+lean,0,-1),412,428);
  s.pipe(root,knee,122,91,blue,CLOTH,20);
  {
   Local shin(s,axis(ankle,knee-ankle));
   s.lathe({},{{53,1,49},{62,57,58},{68,104,69},{83,195,80},{84,311,82},{91,373,83}},whiteKit,CLOTH,29,1,7);
   for(int i=0;i<4;i++)s.lathe({},{{86+i*1.f,182+i*37.f,85},{87+i*1.f,204+i*37.f,86}},i%2?blue:red,CLOTH,29);
  }
  s.egg(knee,{106,111,114},navy,WAX,18,11);
 }
 Frame torso=pose(hip,yawAngle,.42f+.31f*lean,.16f*lean);
 {
  Local shirt(s,torso);
  s.lathe({},{{224,-124,179},{239,-81,157},{224,122,145},{222,301,158},{269,416,151},{211,495,136},{75,523,88}},red,CLOTH,42,8,11,.72f);
  for(int i=0;i<3;i++)s.lathe({},{{249-i*4.f,-88+i*33.f,184},{247-i*4.f,-61+i*33.f,181}},i==1?blue:whiteKit,CLOTH,41,4,9,.68f);
  s.lathe({},{{262,428,157},{233,486,143},{95,530,91}},whiteKit,CLOTH,44,4,12,.76f);
  s.lathe({},{{104,495,103},{81,557,87}},navy,WAX,24);
  V sk=V(0,622,47);Local head(s,pose(sk,.31f+.45f*lean,-.24f));
  simpleHead(s,rgb(0xd59670),leather,false,true);
  s.lathe({0,3,-12},{{96,-38,126},{112,22,129},{97,89,99},{69,116,76},{0,123}},navy,STEEL,41);
  for(int i=-2;i<=2;i++)s.egg({i*33.f,98-6.f*abs(i),11},{11,13,68},blue,STEEL,10,5);
  for(int i=0;i<5;i++)s.thread([&](float u){return V(sn((u-.5f)*pi)*91,-i*17.f,127*cs((u-.5f)*pi));},3.f,steel,METAL,20,5);
 }
 V blade=base+V(486-241*lean,48,-487),shaft=blade+V(-417,1361,312);
 s.pipe(blade,shaft,17,15,leather,WAX,9);
 s.thread([&](float u){return blade+V(282*u,-17*sn(u*pi),42*u*u);},29.f,leather,WAX,21,9);
 for(int i=0;i<6;i++)s.pipe(blade+V(141+i*19.f,-28,i*4.f),blade+V(151+i*19.f,8,i*4.f),4,5,whiteKit,CLOTH,5);
 for(float d:{-1.f,1.f}){
  V shoulder=torso(d*219,415,31),hand=mix(blade,shaft,d>0?.49f:.826f);
  V elbow=sleeve(s,shoulder,hand,torso.x*d-Y*.4f,red,94,CLOTH,true,346,309);
  s.pipe(mix(elbow,hand,.38f),mix(elbow,hand,.52f),85,81,whiteKit,CLOTH,18);
  s.egg(hand,{73,76,64},navy,CLOTH,16,8);
 }
}
inline void arena(Film&s){
 for(int j=-4;j<=4;j++){
  float x=j*1730;
  s.box({x,477,-1331},{1727,998,88},whiteKit,ARCH);
  s.box({x,76,-1271},{1733,151,69},j==1?red:yellow,ARCH);
  s.box({x,926,-1276},{1733,83,81},red,STEEL);
  s.box({x,451,-1276},{1728,375,59},blue,ARCH);
  for(int k=-3;k<=3;k++){
   V p(x+k*238,448,-1242);
   s.quad(p+V(-114,-153),p+V(-53,-153),p+V(154,153),p+V(93,153),j%2?navy:rgb(0x4f97bf),WALL);
  }
  s.pipe({x+859,914,-1308},{x+859,2880,-1308},18,18,steel,STEEL,7);
 }
 for(int i=0;i<8;i++){
  s.box({0,1280+i*419.f,-2689-467.f*i},{24111,429,743},navy,WALL);
  for(int j=-22;j<=22;j++){
   float x=j*433.f;
   V p(x,1531+i*419.f,-2664-467.f*i);
   V c=(noise(i,j)<.64f?navy:(noise(j,i)>.5f?red:steel))*.54f;
   p+=V(57*randpm(j,i),83*randpm(i,j)+27*sn(tau*s.t+float(j)),0);
   s.egg(p,{174,211,127},c,CLOTH,7,4);s.egg(p+Y*201,{86,105,81},mix(c,steel,.36f),CLOTH,6,4);
  }
 }
 for(int j=-7;j<=7;j++){
  float x=j*926;
  s.box({x,2774,-1624},{849,98,144},lamp,LAMP);
  for(int k=-2;k<=2;k++)s.egg({x+156*k,3898,-2666},{44,56,46},lamp,LAMP,8,4);
 }
}
inline void flakes(Film&s,float t){
 for(int i=0;i<12600;i++){
  float born=.192f+.501f*noise(i,19);
  if(t<born)continue;
  float side=i%2?-1:1,energy=.49f+.51f*sn(pi*(born-.192f)/.501f);
  float age=t-born;
  V root=Trajectory::frame(born,side)({randpm(i,31)*138,5,0});
  V velocity((randpm(i)*1830+617)*energy,(111+3097*sq(noise(i,3)))*energy,(randpm(i,12)*1207+1729)*energy);
  float flight=velocity.y/5620;
  float q=min(age,flight);
  V p=root+velocity*q-Y*(5620*q*q);
  if(age>q){
   float dt=min(flight*.23f,age-q);
   p+=velocity*V(.35f,.23f,.35f)*dt-Y*(5620*dt*dt);
  }
  float settle=S(flight*.9f,flight*1.14f,age);
  float lane=Trajectory::skate(born,side).x;
  p.x+=copysignf(settle*93*g(p.x,lane,104),p.x-lane);
  V v=s.cam.screen(p);
  if(v.x< -40||v.y< -40||v.x>s.W+40||v.y>s.H+40)continue;
  float r=(.59f+sq(noise(i,33))*3.84f)*S(.02f,.0017f,v.z);
  Frame c=pose(p,q*24+noise(i)*tau,17*q+i*2.4f,24*q+.3f*i);
  V light=whiteKit*(.75f+.44f*noise(i,51)-.13f*settle);
  s.grid(1,4,DUST,light,r,5*r,[&](float u,float f){return c((u-.5f)*r*(.18f+1.52f*sn(pi*f))+.28f*r*sn(4*f),(f-.5f)*r*4.08f,sn(pi*f)*r);});
 }
}
inline V shade(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP)return c;
 V light=unit(s.light.f.p-p),key=unit(V(-.4f,.43f,.7f));
 float vis=s.visibility(p,6),nd=pos(dot(n,light)),fill=pos(dot(n,key)),rim=1-dot(n,v);
 V col=c*(V(.28f,.34f,.43f)+V(.89f,.95f,1.09f)*(vis*nd)+white*.39f*fill);
 float hi=shiny(dot(n,unit(v+light)));
 col+=V(56,74,114)*(sq(rim)*.94f+hi*.62f);
 if(m==STEEL||m==METAL||m==WAX)col+=V(131,166,208)*(hi+shiny(dot(n,unit(v+key)))*.7f);
 if(m==DUST)return c*(.687f+.27f*fill)+grey(58*hi);
 return col;
}
inline void act(Film&s){
 float t=s.t,m=S(.012,.621,t),tilt=S(.464,.982,t);
 V base(Trajectory::x(t),0,Trajectory::z(t));
 V target=base+V(38,775-639*m+37*tilt,29+490*tilt);
 V eye=base+V(1432-1982*m+513*tilt,357-214*m+617*tilt,3684-2351*m+135*tilt);
 s.def=navy;
 s.shadows(1472,base+V(1532,3861,-3231),base,1.17f);
 striker(s,t);arena(s);
 // Bounce-view pass before the ice and suspended crystals are laid down.
 V reflect(1,-1,1);
 s.ss=1;s.W=s.w;s.H=s.h;
 s.cam=View(s.W,s.H,eye*reflect,target*reflect,1.13f-.041f*tilt);
 s.expose([&](Surface a,int,int){return shade(s,a);});
 vector<V> reflection=s.blur(s.color,1,1);
 s.ss=2;s.W=s.w*2;s.H=s.h*2;
 s.cam=View(s.W,s.H,eye,target,1.13f-.041f*tilt);
 flakes(s,t);
 Trajectory track{t};
 s.grid(66,43,GLASS,[&](float u,float v){
   float x=(u-.5f)*8176,z=mix(-1296.f,eye.z-7,v);
   return Point({x,0,z},whiteKit,x,z);
 });
 Frame left=Trajectory::frame(t,-1),right=Trajectory::frame(t,1);
 s.expose([&](Surface a,int x,int y){
  if(a.mat!=GLASS)return shade(s,a);
  V p=a.p,v=a.view;float x0=p.x,z0=p.z;
  V cut=s.control?V{}:track.cut(x0,z0,-1)+track.cut(x0,z0,1);
  float rough=fBm2(x0*.09f,z0*.018f);
  float scratch=g(frac(x0*.0103f+z0*.0091f+.0000021f*sq(z0)),.5f,.013f)*fBm2(x0*.0013f,z0*.004f);
  float shift=2.f*rough+6*scratch;
  float u=x/s.ss+(.97f*shift+32*cut.x*rough)*s.w/1024.f;
  float w=s.h-y/s.ss-1+(shift+58*cut.z*fBm2(x0*.042f,z0*.15f))*s.w/1024.f;
  V bounce=reflection[clamp(int(w),0,s.h-1)*s.w+clamp(int(u),0,s.w-1)];
  float vis=s.pcf(p,6,1.65f);
  float old=.05f*fBm2(x0*.015f,z0*.021f)+.08f*scratch+.029f*rough;
  V blueIce=V(119,162,191)*(.61f+.39f*vis+old);
  if(abs(z0-2266)<61)blueIce=mix(blueIce,red*.59f,.81f);
  float fresnel=.17f+.62f*sq(1-v.y);
  V c=mix(blueIce,bounce,fresnel);
  c=mix(c,V(14,40,75)*(.57f+.67f*vis),sat(cut.z*.636f));
  c+=V(88,126,163)*(cut.y*(.82f+.55f*rough)+.32f*cut.x+.12f*pos(scratch));
  c+=V(68,87,113)*shiny(dot(v,unit(V(-.7f,.2f,1.2f))))*vis;
  for(auto foot:{left,right}){
   V b=foot.inverse(p);c*=1-.69f*g(b.z,0,8)*S(143,77,abs(b.x));
  }
  return c;
 });
 s.contact(29,.41f);
 s.lens([&](int x,int y,float q){return 4.13f*(1-q*len(eye-target));},12,14);
 s.flare(.081f,8,213);
 for(int y=0,l=0;y<s.h;y++)for(int x=0;x<s.w;x++,l++){
  float d=1-.68f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
  s.color[l]=s.color[l]*V(1.12f,1.106f,1.083f)*d-grey(8-2.3f*randpm(l,int(t*143)));
 }
}
}
