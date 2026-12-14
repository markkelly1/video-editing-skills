#pragma once
#include "trainer.hpp"
namespace clay {
using namespace footwear;
constexpr float turn=.236f;
inline float slide(float t){
 float f=pos(.577f-t);
 return 102-1930*f*f;
}
inline Frame step(float t){
 float x=slide(t);float plant=S(0,.173f,t),lift=S(.659f,.831f,t),takeoff=S(.762f,.992f,t);
 float angle=(1-plant)*.28f-.51f*lift-.26f*takeoff;
 Frame shoeAxis=pose({x,0,0},turn,0,angle);
 float tip=angle<0?119:-117;
 shoeAxis.p+=V(-391*takeoff,89*sq(1-plant)+287*takeoff-3.7f*plant,39*takeoff)+yaw(X*tip,turn)-shoeAxis.x*tip;
 return shoeAxis;
}
struct Bed{
 float time,front,press;bool control;
 Bed(Film&s):time(s.t),front(slide(time)),press(S(.4f,.573f,time)),control(s.control){}
 static V local(float x,float z,float front){return yaw(V(x-front,0,z),-turn);}
 // The swept contact patch thins a loose layer. Two ridges catch escaped grains.
 V deformation(float x,float z)const{
  if(control||time<.079f)return {};
  V shoe=local(x,z,front);
  float delta;V section=sample(clamp(shoe.x,-150.f,152.f),delta);
  float lateral=shoe.z-delta;
  float hull=max(abs(lateral)-section.x,max(-137.f-shoe.x,shoe.x-142.f));
  float weight=S(.079,.176,time);
  float sweep=S(-343,-248,x)*S(front+155,front+112,x)*S(71,55,abs(z+3));
  float contact=max(sweep,S(5,-5,hull));
  float shear=contact*(-2.3f+.33f*sn(z*1.76f)+.38f*sn(z*.72f));
  float roll=g(abs(z+3),68,10)*S(-383,-219,x)*S(front+154,front+83,x);
  float nose=g(shoe.x,150,18)*g(shoe.z,2,39);
  float ridges=roll*4.6f+nose*8.7f;
  float overlap=press*S(4,-4,hull);
  float teeth=rubber(shoe.x,lateral)*overlap;
  float h=shear+ridges+overlap*.29f-teeth*3.02f;
  return V(h,teeth,ridges+overlap*.73f)*weight;
 }
 void bed(Film&s){
  auto surface=[&](float x,float z){
   V delta=deformation(x,z);
   float base=.53f*fBm2(x*.134f,z*.142f)+.23f*fBm2(x*.49f,z*.35f);
   float grit=(1-.87f*delta.y);
   return Point(V(x,base*grit+delta.x,z),V(delta.y,delta.z,delta.x),x,z);
  };
  s.grid(417,139,WALL,[&](float u,float v){return surface(-358+705*u,-122+242*v);});
  for(int i=0;i<4;i++){
   s.grid(29,18,WALL,[&](float u,float v){
    float x=i<2?mix(-1710.f,1640.f,u):i==2?mix(-1710.f,-357.f,u):mix(346.f,1640.f,u);
    float z=i<2?(i?mix(119.f,1377.f,v):mix(-2427.f,-121.f,v)):mix(-122.f,120.f,v);
    return surface(x,z);
   });
  }
 }
 void grit(Film&s){
  for(int i=0;i<13248;i++){
   float clock=.096f+.446f*noise(i,1);
   if(time<clock)continue;
   float k=time-clock,r=.31f+1.91f*powf(noise(i,2),4.f),a=randpm(i,4);
   float origins=slide(clock);
   float velocity=(1.23f-clock)*(.33f+noise(i,3));
   float vx=(261+864*noise(i,8))*velocity,vz=a*594*velocity;
   float vy=(217+823*noise(i,15))*velocity;
   float flight=2*vy/3620;
   float dt=min(flight,k);
   float x=origins+132+vx*dt;
   float z=-25+53*a+vz*dt;
   float y=vy*dt-1810*dt*dt;
   if(k>flight){
    float bounce=min(k-flight,flight*.31f);
    y=.31f*vy*bounce-1810*bounce*bounce;
    x+=.37f*vx*bounce;z+=.32f*vz*bounce;
   }
   if(k>flight&&x<front+131&&x>front-173&&abs(z)<61){
    float blade=S(.96f,1.24f,k/flight)*S(front+138,front+77,x);
    z=mix(z,copysignf(61+16*noise(i,13),a),blade);
   }
   float ground=deformation(x,z).x;
   y=max(y,ground)+r*.47f;
   V p(x,y,z);
   V view=s.cam.screen(p);if(view.x< -15||view.x>s.W+15||view.y< -15||view.y>s.H+15)continue;
   V colour=mix(rgb(0x963112),rgb(0xffbc66),noise(i,31));
   float phase=min(k,flight*1.31f);Frame grain=pose({},i*.135f+phase*17,i*1.83f-phase*24.f);
   s.egg(p,{r*1.37f,r*.86f,r*.78f},colour,DUST,4,3,grain);
  }
 }
};
inline void court(Film&s,float t){
 V green=rgb(0x205344);
 s.def=green;
 s.box({0,626,-2127},{6190,1515,100},green,ARCH);
 for(int i=-26;i<27;i++){
  V p(i*32,0,-1217);s.pipe(p,p+Y*816,1.2,1.2,rear,MATTE,4);
 }
 for(int i=0;i<17;i++)s.pipe({-1607,32.f*i,-1217},{1823,32.f*i,-1217},1.15,1.15,rear,MATTE,4);
 s.box({0,327,-1217},{3630,54,12},shell,CREAM);
 for(int k=0;k<9;k++)s.egg({k*240.f-1412,442.f+88*randpm(k),-1984},{26,26,26},rgb(0xffdfa5)*1.65f,LAMP,10,7);
 // The ball and contact share the fall clock.
 if(t>.11f&&t<.854f){
  float r=34.1f;
  float d=t-.483f;
  V p(277+d*1980,34.1f+3164*sq(d)+446*abs(d),-205+56*d);
  Local ball(s,pose(p,d*21,d*18));
  s.egg({},V(r,r,r),rgb(0xdeec37),GEM,36,21);
  s.thread([&](float u){float a=tau*u,b=.84f*cs(2*a);return V(r*cs(a)*cs(b),r*sn(b),r*sn(a)*cs(b));},1.9f,shell,CLOTH,82,6);
 }
}
inline V grade(Film&s,Surface a,float t){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP)return c;
 float speckle=0;
 if(m==WALL){
  float x=p.x,z=p.z;
  float q=fBm2(x*.84f,z*.96f),f=fBm2(x*.21f,z*.32f),b=fBm2(x*1.47f,z*1.68f);
  float clay=.27f*q+.19f*f+.13f*b+.12f*fBm2(.018f*x,.031f*z);
  float edge=abs(x+.31f*z-255.f);
  float white=S(34,32,edge+q*1.7f)*S(1.42f,.2f,c.y+q*.57f);
  float stamp=c.x;
  V earth=mix(rgb(0xd5632c),rgb(0x772408),stamp*.91f)*(1+clay*(1-.48f*stamp));
  float rim=1+.19f*S(0,3,c.y)-.09f*S(-1,-3,c.z);
  c=mix(earth,shell*(.91f+.166f*clay),white)*rim;
  n=unit(n+V(b,0,q)*(.23f-.115f*white));
  speckle=.26f;
 }else if(m==CLOTH){
  float mesh=sn(u*3.77f)*sn(w*3.63f),detail=fBm2(u*2.17f,w*2.23f);
  c*=.96f+.11f*mesh+.067f*detail;
 }else if(m==WAX||m==STEEL||m==FACE){
  float grain=fBm2(u*.52f,w*14.6f);
  c*=.978f+.067f*grain;
  if(m==WAX||m==STEEL)c=mix(c,rgb(0xb24b27),.42f*S(36.f,6.f,p.y)*S(0,.387f,t)*S(-.67f,.19f,grain));
 }
 V key=unit(s.light.f.p-p),sky=unit(V(.15f,.67f,.64f));
 float nd=pos(dot(key,n)),fill=pos(dot(n,sky)),spec=shiny(dot(n,unit(key+v))),edge=1-dot(v,n);
 float k=s.pcf(p,.89f,1.45f);
 V col=c*(V(.372f,.347f,.389f)+V(.21f,.24f,.282f)*fill+V(1.01f,.84f,.592f)*nd*k);
 col+=V(57,46,34)*(spec*(m==STEEL?1.14f:.27f+speckle)*k+sq(edge)*.51f);
 if(m==DUST)col+=V(62,36,18)*(1-dot(v,key))*.61f;
 return col;
}
inline void act(Film&s){
 float t=s.t,lift=S(.57,.974,t),slideX=slide(t);
 V target(slideX+78-57*S(.096f,.531f,t)-14*lift,83-81*lift,6),eye=target+V(217-139*lift,86+463*lift,582-243*lift);
 s.cam=View(s.W,s.H,eye,target,1.04f+.31f*lift,V(-.063f,1,0));
 s.shadows(1504,target+V(769,616,-382),target,1.24f);
 Bed bed(s);bed.bed(s);bed.grit(s);
 court(s,t);
 {
  Frame foot=step(t);Local local(s,foot);
  shoe(s,6*sn(t*31),S(.103,.511,t));
  sock(s,{-86,84,0},foot.inverse(foot({-86,84,0})+V(-111+85*lift,419,-61)),rgb(0xca7b51));
 }
 s.expose([&](Surface a,int x,int y){return grade(s,a,t);});
 s.contact(12.4f,.91f);
 s.lens([&](int x,int y,float q){return (1-q*(len(eye-target)-29+33*lift))*(27-11*lift);},21,20);
 s.flare(.09f,7,217);
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
   float d=1-.546f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
   s.color[i]=s.color[i]*V(1.116f,1.076f,1.051f)*d+grey(randpm(i,int(t*143))*2.8f-6);
 }
}
}
