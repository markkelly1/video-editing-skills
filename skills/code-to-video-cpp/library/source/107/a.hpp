#include "photometry.hpp"
namespace a{
enum{marble=1,tar,trim,rail,arch,ceramic,foil,punch,scarlet,go,glass,lamp,redlight,back,high,low,stopline,mark};
constexpr float pitch=.395f,upper=.119f,lower=-.94f,gate=1.689f,branch=.489f,turnX=-1.862f,r=.612f;
struct Spot{V o;Axis a;float curve=0;};
Spot route(float s,bool divert){
 if(s<0){
  if(!divert)return {{branch-s,upper,0},{},0};
  float u=-s/1.635f;
  if(u>1)return {{branch+.912f+(u-1)*1.635f,lower,0},{},0};
  V a={branch,upper},b={branch+.61f,upper},c={branch+.302f,lower},d={branch+.912f,lower};
  V v=norm(bez(a,b,c,d,min(1.f,u+.001f))-bez(a,b,c,d,max(0.f,u-.001f)));
  return {bez(a,b,c,d,u),{v,cross(Z,v),Z},.61f*sm(0,.24f,u)*sm(1,.76f,u)};
 }
 s-=branch-turnX;
 if(s<=0)return {{turnX-s,upper,0},{},sm(-.252f,0,s)};
 if(s>pi*r)return {{turnX+s-pi*r,upper+2*r,0},{-X,-Y,Z},sm(.252f,0,s-pi*r)};
 float a=s/r;V v=circle(-a);
 return {{turnX-r*sinf(a),upper+r-r*cosf(a),0},{v,cross(Z,v),Z},1};
}
struct Dispatch{
 float f;int total=23;
 float call(int i)const{return i<5?i*4.2f:76.f+(i-5)*3.2f;}
 float arrival(int i)const{return i*4.07f-63.f;}
 // Position in service slots including fractional travel between calls.
 float served()const{
  float sum=0;
  for(int i=0;i<total;i++)sum+=sm(call(i),call(i)+3.13f,f);
  return sum;
 }
};
void ticket(Pass& g,Spot s,float height,int seq,bool express){
 Axis a=s.a;
 V o=s.o+Z*height;
 float l=.311f-.084f*s.curve;
 auto item=[&](int m,float u,float v,float z,float du,float dv,float dz){
  g.box(m,o+a*V(u*l,v,z),{du*l,dv,dz},.0018f,a);
 };
 g.box(express?foil:ceramic,o+Z*.019f,{l,.436f,.038f},.014f,a);
 item(express?ceramic:foil,0,.163f,.039f,.92f,.069f,.004f);
 item(foil,0,-.19f,.039f,.88f,.016f,.006f);
 for(int i=0;i<8;i++){
  float x=(i-3.5f)*.088f;
  item(tar,x,-.122f,.039f,.034f+.017f*random1(seq*11+i),.052f+.019f*rng(seq*3+i),.005f);
 }
 for(int i=-2;i<=2;i++)item(punch,i*.148f,.102f,.04f,.04f,.013f,.006f);
 g.cylinder(punch,o+a*V(0,.012f,.038f),o+a*V(0,.012f,.043f),.047f,14);
 g.cylinder(foil,o+a*V(0,.012f,.043f),o+a*V(0,.012f,.045f),.031f,12);
}
void gatePost(Pass& g,V o,int which){
 g.box(tar,o+Z*.31f,{.413f,.162f,.671f},.054f);
 g.box(arch,o+Z*.423f,{.43f,.175f,.423f},.053f);
 g.box(trim,o+Z*.661f,{.419f,.172f,.077f},.028f);
 for(int k=0;k<3;k++)g.box(trim,o+Z*(.096f+.079f*k)-X*.21f,{.023f,.119f,.024f},.005f);
 if(which){
  V p=o+Z*.786f;
  g.cylinder(tar,p-.124f*Z,p,.105f,24,.017f);
  g.ring(trim,p,Z,.098f,.014f,32);
  g.ell(which==1?go:redlight,p,{.095f,.095f,.091f},32,15);
 }
}
void scene(Pass& g){
 Dispatch state{float(g.F)};
 float f=g.F,arc=sm(2,135,f),jam=sm(22.5f,26.5f,f),divert=sm(64,76,f);
 g.lens({-1.621f+3.66f*arc,-5.73f,4.93f+.97f*sm(30,83,f)},{-.098f+.31f*arc+.76f*sm(88,144,f),.109f-.435f*sm(89,137,f),.356f},6.08f+.638f*sm(10,54,f)-1.615f*sm(82,139,f),10,.032f-.091f*arc);
 g.sun({-.52f,.819f,1.39f},{0,0,.2f},8.86f,1338,2.21f);
 g.bloom=.154f;g.vig=.169f;g.aoGain=.82f;
 g.box(marble,{0,0,-.256f},{12,9,.447f});
 // Tiled station concourse, overhead clerestory and twin lanes.
 for(int i=-9;i<=9;i++){
  g.box(back,{i*.709f,2.481f,.248f},{.675f,.111f,.526f},.023f);
  for(int j=0;j<3;j++)g.box(rail,{i*.709f+(j-1)*.12f,2.417f,.27f},{.027f,.031f,.36f},.009f);
  g.box(trim,{i*.709f,2.428f,.561f},{.71f,.14f,.048f},.009f);
 }
 for(int j:{-1,1}){
  for(float dy:{.306f,.329f}){
   g.tube(dy<.31f?rail:trim,[&](float t){
    auto s=route(-4+15*t,false);return s.o+s.a.y*(dy*j)-.015f*Z;
   },dy<.31f?.018f:.008f,244,7);
   g.cylinder(dy<.31f?rail:trim,{-5,lower+dy*j,-.012f},{5,lower+dy*j,-.012f},dy<.31f?.018f:.008f,8);
  }
 }
 g.tube(rail,[&](float t){return route(-1.635f*t,true).o-Z*.023f;},.024f,64,9);
 for(int i=-11;i<=11;i++){
  float x=i*.41f;
  g.box(mark,{x,lower,-.018f},{.264f,.298f,.01f},.004f);
 }
 for(int i=0;i<22;i++){
  auto s=route((i+.5f)*pitch,false);
  g.box(mark,s.o-Z*.012f,{.121f,.273f,.014f},.005f,s.a);
 }
 for(float y:{upper,lower}){
  gatePost(g,{gate,y+.343f},y==lower||jam<.5f?1:2);
  gatePost(g,{gate,y-.343f},0);
  g.box(trim,{gate,y,.612f},{.216f,.726f,.112f},.04f);
  g.box(tar,{gate,y,.632f},{.246f,.482f,.133f},.026f);
  for(int j=0;j<3;j++){
   V p={gate-.124f,y+(j-1)*.101f,.635f};
   g.cylinder(y==lower||jam<.5f?go:redlight,p,p-.02f*X,.033f,18);
  }
 }
 // Drop a striped stop arm into the stalled gate, then lift the side arm.
 auto barrier=[&](V pivot,V reach,float open){
  float w=len(reach);V dir=norm(reach),z=Z;
  g.cylinder(tar,pivot-Z*.219f,pivot+Z*.081f,.067f,18,.01f);
  g.ring(trim,pivot+Z*.044f,Z,.064f,.013f);
  float a=open*1.47f;
  Axis b={dir*cosf(a)+Z*sinf(a),cross(Z,dir),Z*cosf(a)-dir*sinf(a)};
  for(int i=0;i<9;i++)g.box(i%2?ceramic:scarlet,pivot+b.x*(w*(i+.5f)/9),{w/9,.069f,.083f},.008f,b);
 };
 barrier({1.452f,upper+.309f,.167f},-Y*.589f,1-jam);
 barrier({.491f,-.413f,.116f},X*.951f,divert);
 // A chase of inset chevrons lights only on the live diversion.
 for(int i=0;i<5;i++){
  auto p=route(-.185f-i*.307f,true);
  for(int s:{-1,1}){
   V tip=p.o+p.a.x*.049f;
   V d=-.092f*p.a.x+.089f*s*p.a.y;
   bool lit=(f>65+i*1.72f&&f<140.f);
   g.cylinder(lit?go:tar,tip-Z*.003f,tip+d-Z*.003f,.019f,8);
  }
 }
 // Save the floor for the tinted transmission through each slat.
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==marble){
   float x=p.x,y=p.y;
   float grout=sm(.017f,.004f,min(abs(saw(x/.493f)),abs(saw(y/.493f))));
   int v=int(floorf(x/.493f+.5f))+int(floorf(y/.493f+.5f));
   V c=rgb(v%2?0xc2b2a3:0xe1d2b7);
   float mott=.026f*noise(17*x,17*y)+.04f*noise(122*x,83*y);
   return c*((.754f+mott-.35f*grout)*(.39f+.61f*h.sh))*h.ao;
  }
  if(h.m==go||h.m==redlight)return h.m==go?V(.048f,2.39f,.57f):V(3.7f,.022f,.004f);
  if(h.m==trim)return brightMetal(h,g.L,{1.179f,.656f,.21f});
  int code=h.m==arch?0x23625c:h.m==ceramic?0xffedbd:h.m==scarlet?0x962320:h.m==rail?0x314a4b:h.m==mark?0x868b83:h.m==back?0x2a5555:0x13292d;
  return finish(h,g.L,rgb(code),.047f);
 },[](V){return rgb(0x304b52);});
 vector<V> deck=g.im;
 float served=state.served();
 for(int i=0;i<state.total;i++){
  float elapsed=f-state.arrival(i);
  if(elapsed<0)continue;
  float rank=max(0.f,i-served),call=state.call(i),waiting=rank*pitch;
  float travel=max(waiting,9.116f-.155f*elapsed);
  float ready=sm(1.01f,0,travel-waiting);
  if(f>call)travel=-(f-call)*.154f;
  if(travel< -5)continue;
  Spot s=route(travel,i>=5);
  float count=rank*ready;
  if(g.control)count=0;
  int layers=int(ceilf(count));
  float z=-.002f,sz=.084f;
  for(int j=0;j<layers;j++){
   float h=sz*sat(count-j);
   if(h<.004f)continue;
   g.box(j%2?high:glass,s.o+Z*(z+h*.5f),{.368f-.13f*s.curve,.45f,h*.959f},min(.015f,h*.38f),s.a);
   z+=h;
  }
  ticket(g,{s.o+Z*.008f,s.a,s.curve},z,i,false);
 }
 for(float start:{-4.f,23.f,41.f}){
  float x=-4.2f+(f-start)*.162f;
  if(x>4.24f||x<-4.2f)continue;
  
  ticket(g,{{x,lower,.006f},{},0},0,int(start)+4,true);
 }
 // Shade the moving elements over the same station, retaining its
 // direct and transmitted shadows at full resolution.
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==glass||h.m==high){
   V cp=g.project(p);float t=fabsf(dot(h.n,h.e));
   V through=g.at(deck,g.W,g.H,cp.x+h.n.x*8.f+2,cp.y+5*h.n.y-2);
   float up=sat(h.n.z);
   V tint=h.m==glass?V(.064f,.663f,.752f):V(.105f,.862f,.842f);
   float lip=sm(.303f,.461f,abs(saw(p.z/.084f)));
   V c=through*tint*.386f+tint*(.103f+.09f*h.sh+.14f*up)+windows(h.r,h.p)*(.153f+.53f*q4(h.fres));
   return (c+V(.14f,.34f,.34f)*lip)*(.68f+.32f*h.ao);
  }
  if(h.m==foil||h.m==punch||h.m==ceramic||h.m==tar){
   return finish(h,g.L,rgb(h.m==foil?0xe35826:h.m==punch?0x193333:h.m==ceramic?0xffefba:0x172729),.041f,.393f);
  }
  V cp=g.project(p);int x=clamp(int(cp.x),0,g.W-1),y=clamp(int(cp.y),0,g.H-1);
  return deck[y*g.W+x]*(.59f+.41f*h.sh)*(.86f+.14f*h.ao);
 },[](V){return rgb(0x304b52);});
}
}
