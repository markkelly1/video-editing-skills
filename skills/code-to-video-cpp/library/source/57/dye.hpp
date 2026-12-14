#pragma once
#include "cast.hpp"
namespace dye{
using namespace cast;
constexpr V teal=rgb(0x008c89),night=rgb(0x133259),blue=rgb(0x154b9f),gold=rgb(0xeaaa48),cream=rgb(0xffebb3),scarlet=rgb(0xf11c24),shadow=rgb(0x4b1326),skin=rgb(0xf3ad76);
inline void foyer(Film&s){
 // Ticket counter, lacquer top with brass rails.
 s.box({0,676,516},{5420,573,264},teal,ARCH);
 s.box({0,969,443},{5420,52,496},teal,GLASS);
 s.box({0,942,694},{5420,18,13},gold,METAL);
 for(int j=0;j<36;j++){
  float x=(j-18)*162;
  s.box({x,712,652},{4,386,12},gold,METAL);
  s.quad({x+81,893,651},{x+142,795,651},{x+81,697,651},{x+20,795,651},night,MATTE);
 }
 for(float d:{-1.f,1.f}){
  Local prop(s,pose(V(d*551,994,471),.16f*d));
  if(d>0){
   s.lathe({},{{121,0},{124,12},{109,29},{72,34},{72,45}},night,STEEL,48);
   s.lathe({},{{0,44},{99,39},{100,52},{86,57},{83,86},{72,109},{47,126},{23,136},{0,138}},gold,METAL,48);
   s.lathe(-Y*17*window(.858f,.913f,.927f,.987f,s.t),{{11,127},{8,144},{29,154},{29,161},{20,165},{0,166}},gold,METAL);
   s.lathe({},{{95,47},{96,51}},cream,METAL,44);
  }else{
   for(int k=0;k<3;k++){
    Local packet(s,pose({0,9+k*17.f,0},-.3f+k*.17f));
    s.box({0,0,0},{231,14,81},cream,CREAM);
    for(int i=0;i<11;i++)s.box({-99+19.f*i,8,0},{9,3,62},i%2?teal:gold,MATTE);
    s.box({0,9,0},{20,4,87},scarlet,SILK);
   }
  }
 }
 s.box({0,2140,-4571},{15000,8150,440},teal,WALL);
 for(int i=-4;i<=4;i++){
  Local booth(s,pose({1820.f*i,0,-3132}));
  s.box({0,2010,-820},{1430,4501,183},night,WALL);
  for(int j=-4;j<=4;j++)s.pipe({j*121.f,671,-780},{j*121.f,3554,-780},13,13,gold,METAL,6);
  for(int j=0;j<4;j++){
   s.grid(60,1,ARCH,j%2?gold:cream,3037,151,[&](float u,float v){
     float a=pi*u;float r=665+j*80+v*80;
     return V(r*cs(a),r*sn(a)+1820,j*16);
   });
  }
  V p(910,0,0);
  s.lathe(p,{{149,0},{188,85},{134,120},{118,289},{112,1510},{128,1641},{201,1720},{201,1811}},cream,ARCH,48,10,12);
  for(int j=0;j<3;j++)s.lathe(p,{{131,1598.f+j*27},{145,1606.f+j*27}},gold,METAL,24);
  s.box(p+V(0,2201,-196),{360,982,350},cream,ARCH);
  s.egg({0,1830,-178},{122,212,122},cream*1.64f,LAMP,18,14);
  s.pipe({0,2022,-178},{0,3220,-178},9,9,gold,METAL,8);
  for(int j=0;j<14;j++)s.egg({650*cs(j*pi/13),1817+650*sn(j*pi/13),10},{23,23,23},cream*1.56f,LAMP,7,4);
 }
}
inline V rail(float a){return V(sn(a)*1830,1990+371*cs(a),785-2145*cs(a));}
inline float advance(float t){return t<.349f?2.61f*(t-.425f):t<.501f?-2.61f*sq(.501f-t)/.304f:0.f;}
inline float brake(float t,float a){return S(.306f+.069f*abs(a),.656f+.119f*abs(a),t);}
inline void wardrobe(Film&s,float t){
 s.thread([&](float u){return rail((u-.5f)*4.07f);},17.f,gold,METAL,111,14);
 for(int k=-5;k<=5;k++){
  V p=rail(k*.36f);s.pipe(p,p+Y*1462,9,9,gold,METAL);
  s.egg(p,{23,33,23},gold,METAL);
 }
 for(int i=-8;i<=12;i++){
  float off=i*.264f,a=off+advance(t);if(a< -2.18f||a>2.18f)continue;
  float f=brake(t,off);
  float response=t-.446f-.068f*abs(off),fling=sn(pos(response)*34)*expf(-pos(response)*6.9f);
  float breeze=sn(i*2+t*10)*.064f;
  float swing=.077f*(1-f)+.44f*fling+breeze;
  V hook=rail(a);
  Frame coat=pose(hook,-.36f*a+2.65f*(1-f)+.16f*fling,.02f+.116f*fling,-.333f*sn(a)*f+swing*.35f);
  Local hanger(s,coat);
  V wool=mix(night,blue,noise(i)*.66f+.27f);
  s.thread([&](float u){float angle=-.69f+3.96f*u;return V(39*cs(angle),39*sn(angle),0);},6.f,gold,METAL,22,7);
  s.pipe({-38,6,0},{0,-108,0},6,8,gold,METAL);
  for(float d:{-1.f,1.f})s.thread([&](float u){return V(d*(15+211*u),-102-91*u*u,0);},16.f,rgb(0xbb6220),CLOTH,16,8);
  // Offset the lower stations by a damped pendulum. The front seam opens around the hook.
  auto section=[&](float u,float v,float shell){
   float theta=(2*u-1)*(pi-.071f-f*(.68f+.417f*sn(pi*v)));
   float fold=sn(7*theta+2*sn(3*v+i)+v*swing*4)+.42f*sn(13*theta-3*v);
   float r=111+115*S(0,.163,v)-47*g(v,.45f,.22f)+72*v*v+19*fold*sqrt(v)+shell;
   float z=66+54*S(0,.211,v)+89*v*v+19*fold*sqrt(v)+shell;
   float x=sn(theta)*r+193*swing*v+113*sn(a)*v*v*f;
   float y=-89-1316*v-82*abs(sn(theta))*S(.32f,0,v)+v*(18*fold+29*sn(a));
   float bend=48*sn(pi*v)*sn(theta*2)+.5f*abs(2*u-1)*v*fling*130;
   return V(x,y,-cs(theta)*z+bend);
  };
  // Inner and outer cloth are separately cut. Folded facings and piping bind the gap.
  for(int h=0;h<2;h++){
   bool satin=h&&!s.control;
   s.grid(56,21,satin?SILK:CLOTH,[&](float u,float v){
    V c=satin?scarlet:wool;
    return Point(section(u,v,h?-2.1f:2.1f),c*(.74f+.26f*S(0,.15f,v)),u,v);
   });
  }
  for(float d:{-1.f,1.f}){
   float e=d<0?0:1;
   s.thread([&](float u){return section(e,u,0);},5.f,gold,METAL,29,6);
   s.grid(5,16,CLOTH,wool*1.27f,76,464,[&](float u,float v){
    return section(e-d*u*.045f*(1-v),v*.42f,7)+V(d*u*36*(1-v),0,22+36*u*sn(pi*v));
   });
   V start=section(.5f+d*.25f,.078f,0); if(i==-2&&d<0)continue;
   V cuff=V(d*(204+100*f)+swing*188,-914+46*sn(5*t+i),54-97*f);
   V elbow=V(start.x+57*d+93*swing,-489,96*(1-f));
   s.grid(13,15,CLOTH,wool,320,700,[&](float u,float v){
    float radius=77-25*v+4*cs(v*35+sn(u*tau));
    return bez(start,elbow,cuff,v)+V(radius*sn(tau*u),0,radius*cs(tau*u));
   },true);
   s.lathe(cuff,{{53,-26},{57,19},{53,37}},!s.control?scarlet:wool,!s.control?SILK:CLOTH,15);
   for(int k=0;k<2;k++)s.egg(cuff+V(26*d,57+k*29.f,48),{8,9,5},gold,METAL,6,4);
  }
  s.thread([&](float u){return section(u,1,0);},5.f,wool*1.3f,CLOTH,58,5);
 }
}
inline void attendant(Film&s,float t){
 float reach=window(.024f,.33f,.49f,.738f,t),surprise=window(.379,.571,.664,.817,t),smile=S(.621,.927,t);
 float breath=sn(t*11);
 V p(60-155*reach,1180+13*breath-18*reach,35);
 Frame poseBody=pose(p,-.23f-.59f*reach+.297f*smile,.022f+.044f*reach,.05f*reach);
 V mustard=rgb(0xffa91f),glove=cream;
 {
  Local uniform(s,poseBody);
  s.lathe({},{{184,-362,141},{131,-202,89},{127,-79,97},{164,112,127},{188,178,108},{176,203,97},{54,231,47}},mustard,CLOTH,60,1.6f,16,.83f);
  s.lathe({},{{68,211,68},{65,252,66},{54,255,54}},teal,SILK,44);
  s.lathe({},{{71,242,73},{68,251,70}},gold,METAL,48);
  for(float d:{-1.f,1.f})for(int k=0;k<4;k++){
    float y=134-k*77;
    s.egg({d*56,y,123-33*g(y,-74,84)},{13,13,7},teal,METAL,14,8);
  }
  for(float d:{-1.f,1.f})s.thread([&](float t){
    return bez(V(d*66,246,29),V(d*110,185,105),V(d*30,-105,99),t);
  },5.5f,teal,SILK,29,6);
  s.egg({0,190,112},{19,25,9},gold,METAL,16,8);
 }
 // The loose sleeve carried by the rail comes to rest in the gloved hand.
 float catchX= -475+advance(t)*351;
 float c=window(.101f,.306f,.532f,.864f,t);
 V cuff(catchX,1380+92*reach+52*surprise,196);
 V handP=mix(p+V(-365,-123,286),cuff+V(31,-63,86),c);
 V q=handP;
 V tangent=-X;
 V target=V(-1190-160*sn(t*6),1850,10);
 V shoulder=poseBody(-163,155,5);
 V elbow=sleeve(s,shoulder,q,-Y-X*.54f,mustard,63,CLOTH,true,305,259);
 V dir=unit(q-elbow);
 s.pipe(q-dir*73,q-dir*12,46,42,teal,CLOTH,20);
 hand(s,q,unit(mix(V(.53f,-.32f,.9f),V(-.39f,.94f,0),c)),-Z,-1,glove,.261f+.49f*c);
 {
  V hook=rail(-.528f+advance(t));
  float handoff=window(.066f,.306f,.532f,.783f,t);
  float f=brake(t,-.528f);
  V end=mix(hook+mix(V(128,-821,212),V(-59,-803,251),f)+X*82*sn(18*t)*S(.51f,.781f,t),cuff,handoff);
  V a=hook+mix(V(94,-172,31),V(-124,-149,51),f),b=mix(a,end,.54f)+Y*148-X*42+Z*62;
  auto tube=[&](float u,float v){
   float r=84-28*v+4*sn(24*v+sn(u*tau));
   V up=unit(mix(unit(b-a),unit(end-b),v));V w=unit(cross(up,X));
   return bez(a,b,end,v)+(cross(w,up)*sn(tau*u)+w*cs(tau*u))*r;
  };
  s.grid(20,26,CLOTH,blue,366,807,tube,true);s.egg(a,{74,61,66},blue,CLOTH,18,11);
  s.lathe(end,{{51,-52},{59,-45},{56,-31},{66,-18},{62,51},{53,55}},s.control?blue:scarlet,s.control?CLOTH:SILK,32,4.6f,8);
  for(int h=0;h<3;h++)s.egg(end+V(-35,-31+h*28.f,50),{7,7,4},gold,METAL,8,5);
  s.lathe(end,{{61,41},{61,51}},gold,METAL,20);
 }
 float ring=S(.731f,.889f,t);float tap=window(.824f,.914f,.925f,1.f,t);
 V out=mix(mix(p+V(261,-75,316),p+V(127,202,215),surprise),V(440,1262-58*tap,390),ring);
 V sh=poseBody(159,158,0);V elbow2=sleeve(s,sh,out,-Y+X*.52f,mustard,63,CLOTH);
 V line=unit(out-elbow2);s.pipe(out-line*74,out-line*13,46,42,teal,CLOTH,20);
 hand(s,out,unit(mix(mix(V(-.5f,-.4f,.5f),V(-.83f,.64f,-.39f),surprise),V(.89f,-.24f,.56f),ring)),unit(mix(-Z,-Y,ring)),1,glove,.13f);
 Frame skull=pose(p+V(-23-41*reach,341+7*breath,8),-.56f-.41f*reach+1.128f*surprise+.627f*smile+.471f*window(.81f,.89f,.929f,.983f,t),.045f+.26f*reach-.225f*surprise-.141f*smile+.337f*window(.81f,.89f,.915f,.984f,t),-.119f*reach-.154f*smile);
 Player woman{s,skull,poseBody(0,205,0),mix(mix(cuff,V(820,1921,-390),surprise),mix(V(100,1710,2061),V(551,1160,471),window(.78f,.866f,.922f,.983f,t)),smile)};
 woman.age=.06f;woman.wide=.48f;woman.bridge=.87f;woman.makeup=.91f;woman.skin=skin;woman.iris=rgb(0x177165);
 woman.rouge=rgb(0xce151f);woman.arch=.88f*surprise+.24f*smile-.23f*reach;
 woman.smile=.12f+.84f*smile;woman.pout=.73f*surprise;woman.laugh=.29f*smile+.21f*surprise;
 woman.blink=window(.334f,.374f,.389f,.42f,t)+window(.702,.733,.744,.779,t);woman.aside=.43f*smile;
 woman.neck();
 {
  Local portrait(s,skull);
  woman.head();
  for(float d:{-1.f,1.f})for(int i=0;i<14;i++){
    V p=woman.front(d*(24+28*noise(i,d)),-7-12*noise(i,d+4),.63f);
    s.egg(p,{1.03,.92,.83},rgb(0xbb572d),FACE,6,5);
  }
  V brown=rgb(0x3e1e18);
  s.egg({0,19,-29},{87,109,82},brown,HAIR,30,20);
  for(int i=0;i<29;i++){
   float a=tau*i/29;V p(69*sn(a),-37+112*S(-.13,.72,cs(a)),-16+74*cs(a));
   float r=23+7*noise(i);
   s.egg(p+Y*(7*sn(a*5)+2*breath),{r,r*1.3f,r},brown*(.76f+.47f*noise(i)),HAIR,15,10);
   curl(s,p+Y*38+X*13,p-X*24+Y*18,p+X*26-Y*31,p-X*9-Y*11,10,brown*1.33f);
  }
  for(float d:{-1.f,1.f})s.egg({83*d,-29,18},{9,11,9},cream,GEM,12,8);
  Local hat(s,pose({21,88,-15},.15f,.033f,-.197f));
  s.lathe({},{{0,0},{89,0,83},{88,43,76},{85,52,76},{58,55,56},{0,56}},teal,CLOTH,46);
  for(int k=0;k<2;k++)s.lathe({},{{89,8+24.f*k,82},{90,13+23.f*k,81}},gold,METAL,44);
  s.egg({0,24,82},{11,17,3},gold,METAL,12,7);
 }
}
inline V light(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP||m==GLINT)return c*1.23f;
 V key=unit(s.light.f.p-p),rim=unit(V(-.67f,.57f,-1)),soft=unit(V(.6f,.61f,.41f));
 float side=pos(dot(n,soft)),nd=pos(.2f+.8f*dot(n,key)),edge=1-dot(v,n);
 float ro=s.pcf(p,6.3f,1.52f),front=pos(dot(n,v));
 float hi=gleam(dot(n,unit(v+key))),fill=shiny(dot(n,unit(v+soft)));
 float kicker=shiny(dot(n,unit(v+rim)));
 V warm=V(1.05f,.95f,.81f),cold=V(.81f,.92f,1.05f);
 V col=c*(cold*(.4f+.31f*side)+warm*((.36f+.64f*ro)*nd*.7f+.19f*pos(-n.y)));
 col+=V(49,34,20)*(hi*ro+fill*.3f+kicker*1.5f+sq(edge)*.48f);
 if(m==SILK||m==METAL||m==GLASS||m==GEM){
  float stripe=shiny(dot(n,unit(v+V(-.84f,.34f,.81f))));
  float roll=hill(pos(dot(n,unit(v+V(.62f,.19f,.48f)))));
  if(m==SILK){
   float trough=hill(pos(dot(n,unit(V(-.76f,.33f,.41f)))));
   col=col*(.73f+.34f*roll+.15f*trough)+V(140,89,56)*(stripe*.87f+hi+.68f*fill+.31f*sq(edge));
  }else col+=V(153,121,67)*(hi+stripe+fill*.62f+sq(edge)*.27f+.32f*shiny(.5f+.5f*sn(dot(n,v)*23)));
 }
 if(m==GLASS){
   col+=V(51,45,20)*g(p.z,387,40)+V(64,34,11)*g(p.x,546,69)*g(p.z,662,124);
   col+=V(35,38,24)*hill(sn(.025f*p.x))*S(418,671,p.z);
 }
 if(m==CLOTH)col*=.983f+.052f*fBm2(u*101,w*172);
 if(m==WALL||m==ARCH)col*=.86f+.13f*side;
 if(m==CLOTH&&p.z< -61)col*=.71f+.29f*pos(dot(n,key));
 return col;
}
inline void act(Film&s){
 float t=s.t,m=S(.033,.639,t),beat=S(.531,.992,t);
 V focus(-169+194*m+111*beat,1487-116*beat,0),eye(-1421+1661*m+121*beat,1418+118*m,2951-594*m-341*beat);
 s.cam=View(s.W,s.H,eye,focus,.933f-.093f*beat);
 s.shadows(1420,{-1533,3014,2433},{0,1418,-461},.93f);
 foyer(s);wardrobe(s,t);attendant(s,t);
 s.expose([&](Surface a,int x,int y){return light(s,a);});
 s.contact(94,.55f);
 s.lens([&](int x,int y,float q){return (3.44f+1.74f*beat)*(1-q*(len(eye-focus)-52));},13,16);
 s.flare(.069f,7,210);
 // Dense primaries are organised by object, with a low toe in the print.
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
  float v=1-.441f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));V p=s.color[i]*v;
  V dye=mix(grey(luma(p)),p,1.129f)*1.07f-grey(7);
  s.color[i]=dye+grey(randpm(i,int(t*143))*2.59f);
 }
}
}
