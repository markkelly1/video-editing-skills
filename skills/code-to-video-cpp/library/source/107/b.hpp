#include "photometry.hpp"
namespace b{
enum{flooring=1,steel,brass,copper,bearing,rail,shadow,beltR,beltY,beltT,dark,cream,box,red,yellow,teal,hero,glow,cage,bridge};
constexpr float forkX=-1.85f,speed=.111f,span=4.34f,base=.531f;
constexpr int stray=16;
constexpr float pickFrame=99.f,craneX=forkX+speed*(pickFrame-stray*4);
struct Sorter{
 float f,hoist,truck;
 bool fixed;
 Sorter(float frame,bool plain):f(frame),fixed(plain){
  hoist=1.387f*(1-sm(88,99,f)+sm(99,114,f));
  truck=craneX+3.4f*(1-sm(72,90,f))-4.853f*sm(112,145,f);
 }
 int lane(int i)const{
  if(i==stray)return 1;
  static const int dispatch[]={0,0,0,1,0,0,0,1,0,2,2,2,2,1,2,2,1,2,1,1,1,1,0,1,1,0,0,2,0,0,0,0,2,2,2,1,2,2,2,1,1,0,1,1,1,1};
  return dispatch[(i%46+46)%46];
 }
 int count(int laneID,int frame)const{
  int n=0;
  for(int i=-30;i<50;i++)if(lane(i)==laneID&&i*4<=frame&&i*4>frame-32)n++;
  return n;
 }
 float breadth(int laneId,float x=forkX)const{
  if(fixed)return .323f;
  float instant=f-.93f*(x-forkX)/speed;
  int tick=4*int(floorf(instant/4.f));
  float n=mix(float(count(laneId,tick-4)),float(count(laneId,tick)),sm(tick,tick+3.45f,instant));
  return .222f+.091f*n;
 }
 V route(int lane,float x)const{
  float s=sat((x-forkX)/span);
  float y=(1-lane)*(1.104f*sm(0,.328f,s)-2.208f*sm(.323f,.816f,s));
  float z=base;
  if(lane==0)z+=1.025f*(sm(.177f,.467f,s)-sm(.665f,.926f,s));
  if(lane==1)z+=.308f*(sm(.19f,.37f,s)-sm(.69f,.802f,s));
  if(lane==2)z-=.329f*(sm(.17f,.362f,s)-sm(.704f,.852f,s));
  return V(x,y,z);
 }
 Axis frame(int lane,float x)const{
  V d=norm(route(lane,x+.003f)-route(lane,x-.003f));
  V across=norm(cross(Z,d));
  return {d,across,cross(d,across)};
 }
};
void drum(Pass&g,V o,V ax,float diameter,float width,float phase){
 V n=norm(ax),t=norm(cross(n,Z));float r=diameter*.5f;
 V centre=o-Z*r;
 g.cylinder(bearing,centre-n*(width*.5f),centre+n*(width*.5f),r,32,.013f);
 for(int j:{-1,1}){
  V c=centre+n*(width*.5f*j);
  g.cylinder(steel,c,c+n*(j*.035f),r*.887f,24,.013f);
  g.cylinder(brass,c+n*(j*.034f),c+n*(j*.063f),r*.398f,20,.009f);
  for(int k=0;k<4;k++){
   float a=tau*k/4+phase;
   V b=c+n*(j*.035f)+r*.64f*(cosf(a)*t+sinf(a)*Z);
   g.cylinder(shadow,b,b+n*(j*.011f),.014f,7);
  }
  if(o.z>.075f){
   g.box(rail,{c.x,c.y,(centre.z-.21f)*.5f},{.096f,.091f,centre.z+.22f},.021f);
   g.box(steel,{c.x,c.y,-.138f},{.172f,.165f,.138f},.018f);
  }
 }
}
void parcel(Pass&g,V o,Axis a,int lane,int seq,bool miss=false){
 V sz=miss?V(.384f,.389f,.336f):V(.286f,.246f,.231f);
 int tag=miss?hero:lane==0?red:lane==1?yellow:teal;
 if(!miss){
  g.box(shadow,o-a.z*.007f,{sz.x+.043f,sz.y+.009f,.024f},.008f,a);
  g.box(tag,o-a.x*(sz.x*.5f+.014f)+a.z*.018f,{.019f,sz.y+.008f,.062f},.006f,a);
 }
 g.box(miss?hero:box,o+a.z*(sz.z*.5f),sz,.021f,a);
 for(int k:{-1,1}){
  float u=.247f*sz.x*k;
  g.box(miss?cream:tag,o+a*V(u,0,sz.z*.5f),{sz.x*.137f,sz.y+.012f,sz.z+.009f},.009f,a);
 }
 g.box(miss?shadow:cream,o+a*V(0,0,sz.z*.5f),{sz.x+.009f,sz.y*.211f,sz.z+.019f},.006f,a);
 if(miss){
  g.box(steel,o+a.z*(sz.z+.017f),{.213f,.22f,.024f},.011f,a);
  g.box(hero,o+a.z*(sz.z+.03f),{.141f,.144f,.006f},.002f,a);
 }else{
  g.box(cream,o+a*V(0,.077f,sz.z+.004f),{.074f,.054f,.009f},.002f,a);
 }
}
void scene(Pass& g){
 Sorter b(g.F,g.control);float first=sm(0,72,g.F),last=sm(76,113,g.F),pan=sm(102,143,g.F);
 V aim={-.218f+.33f*first+.817f*last-1.767f*pan,0,.563f+.497f*sm(92,116,g.F)};
 g.lens({1.74f-2.36f*first,-6.81f+.482f*first,6.31f+.91f*first-1.81f*last},aim,7.79f-.62f*first-.94f*last+.51f*pan,8,-.053f+.106f*first);
 g.sun({-.578f,.682f,1.415f},{0,0,.319f},9.47f,1576,1.7f);g.bloom=.127f;g.aoGain=.676f;g.vig=.237f;
 g.box(flooring,{0,0,-.349f},{17,13,.369f});
 for(int j=-8;j<=8;j++){
  g.box(rail,{j*.611f,2.435f,.236f},{.294f,.632f,.876f},.053f);
  g.box(cage,{j*.611f,-2.22f,-.071f},{.457f,.094f,.074f},.017f);
 }
 for(int k=0;k<3;k++){
  float width=b.breadth(k);
  auto point=[&](float u,float v,float bottom){
   float x=mix(forkX,5.62f,u);V o=b.route(k,x);Axis a=b.frame(k,x);
   float w=mix(.27f,b.breadth(k,x),sm(forkX,forkX+.936f,x));
   return o+a.y*((v-.5f)*w)-a.z*(bottom*.077f+.0013f*(k+1));
  };
  for(int face:{0,1})g.patch(beltR+k,144,3,[&](float u,float v){return point(u,v,face);});
  for(int side:{0,1})g.patch(shadow,144,2,[&](float u,float v){return point(u,side,v);});
  for(float s:{.275f,.562f,.877f}){
   float x=forkX+span*s;
   if(s==.562f)continue;
   V o=b.route(k,x);
   drum(g,o-Z*.074f,b.frame(k,x).y,.263f,b.breadth(k,x)+.032f,-b.f*.89f);
  }
  for(int j=0;j<6;j++){
   float x=2.591f+j*.321f;
   drum(g,b.route(k,x)-Z*.079f,Y,.248f,b.breadth(k,x)+.018f,-b.f*.79f);
  }
 }
 g.box(dark,{-3.947f,0,base-.096f},{4.265f,.508f,.192f},.049f);
 for(int j=0;j<11;j++){
  float x=forkX-.176f-.299f*j;
  drum(g,{x,0,base-.082f},Y,.241f,.509f,-b.f*.92f);
 }
 for(int j:{-1,1})g.box(steel,{-3.844f,j*.272f,base-.056f},{3.499f,.042f,.242f},.021f);
 g.cylinder(bearing,{forkX,0,-.186f},{forkX,0,base+.009f},.465f,54,.035f);
 g.ring(brass,{forkX,0,base},Z,.45f,.023f,54);
 for(int i=-20;i<=52;i++){
  int lane=b.lane(i);float x=forkX+speed*(b.f-4*i);
  if(x< -5.24f||x>5.29f)continue;
  bool miss=i==stray;
  if(miss&&g.F>=pickFrame)continue;
  V p=b.route(lane,x);
  Axis a=b.frame(lane,x);
  parcel(g,p+a.z*.01f,a,lane,i,miss);
 }
 // Sorting bridge grabs just the striped exception and returns it over
 // the crossing. The base of the pickup follows the parcel roof.
 V car={b.truck,0,2.712f};
 g.box(bridge,{0,2.116f,2.453f},{13,.159f,.147f},.031f);
 for(int j:{-1,1})g.box(rail,{j*3.75f,2.116f,1.13f},{.139f,.201f,2.612f},.041f);
 g.box(yellow,car+V(0,1.008f,-.117f),{.248f,2.396f,.167f},.039f);
 g.box(shadow,car+V(0,1.072f,-.016f),{.093f,2.162f,.061f},.015f);
 V claw={b.truck,0,base+.379f+b.hoist};
 for(float sign:{-1.f,1.f})g.cylinder(steel,claw+sign*.136f*Y,car+sign*.136f*Y,.021f,13);
 g.box(yellow,claw+Z*.093f,{.455f,.392f,.148f},.047f);
 g.box(shadow,claw+Z*.013f,{.391f,.361f,.051f},.015f);
 g.ell(glow,claw+Z*.166f,{.078f,.078f,.061f},18,9);
 for(int i=0;i<5;i++)g.box(shadow,claw+V(-.155f+.077f*i,-.192f,.084f),{.037f,.018f,.095f},.005f,along(Z));
 if(g.F>=pickFrame)parcel(g,claw-Z*.369f,{},1,stray,true);
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==flooring){
   float a=sm(.018f,.002f,min(abs(saw(p.x/.621f)),abs(saw(p.y/.621f))));
   return rgb(0x18344a)*((1-.53f*a)*(.48f+.52f*h.sh)+.073f*noise(58*p.x,63*p.y))*h.ao;
  }
  if(h.m==steel||h.m==brass)return brightMetal(h,g.L,h.m==brass?V(.99f,.52f,.153f):V(.607f,.817f,.986f),.659f);
  if(h.m==glow)return g.F>=99?V(2.813f,.034f,.297f):V(1.89f,.813f,.02f);
  if(h.m>=beltR&&h.m<=beltT){
   int lane=h.m-beltR;
   V c=rgb(lane==0?0xe34828:lane==1?0xf8ad2c:0x10c2b1);
   float slat=sm(.059f,.02f,abs(saw((p.x-b.f*speed)/.16f)));
   c*=.955f-.211f*slat+.033f*noise(54*(p.x-b.f*speed),73*p.y);
   c=mix(c,rgb(0xffe8b1),sm(.021f,.01f,abs(abs(h.v-.5f)-.406f))*.695f);
   return finish(h,g.L,c,.034f,.386f);
  }
  int paint=h.m==red?0xea4321:h.m==teal?0x00ac9d:h.m==yellow?0xfab617:h.m==hero?0xe21c91:h.m==cream?0xffefd3:h.m==box?0xc18a51:h.m==rail?0x235170:h.m==cage?0x417c8d:h.m==bearing?0x252e3b:h.m==bridge?0x34616b:0x121c2b;
  return finish(h,g.L,rgb(paint),h.m==box?.015f:.061f,.36f);
 },[](V){return rgb(0x0c2132);});
}
}
