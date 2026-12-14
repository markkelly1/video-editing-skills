#pragma once
#include "catch.hpp"
namespace A {
using namespace Anatomy;
enum {PLASTIC=1,MOTOR,COPPER,PAPER,DESK,TAPE,CHIP,LED=200,ACRYLIC,CRYSTAL};
const Ink indigo(0x352273,PLASTIC),purple(0x8746ef,PLASTIC),aqua(0x13b6b4,PLASTIC),paper(0xfff7d5,PAPER),ink(0x241a39,CHIP),red(0xff3322,PLASTIC),
 blue(0x2779dc,PLASTIC),silver(0xcbd4da,MOTOR),copper(0xff9746,COPPER),sun(0xffc217,PLASTIC),cyan(0x7effdf,LED),label(0xffefca,PAPER),
 shell(0x43deda,ACRYLIC),poly(0xab69f0,ACRYLIC),window(0x60eee6,CRYSTAL);
constexpr V pin={-.094f,.35f,-.061f},offset={.517f,.132f,0};
constexpr float angle=.923f,release=68.f,flight=31.f;
inline V hinge(){return rotate(offset,Z,angle);}
inline V landing(){return pin+hinge()-X*(hinge().y*(tau-angle));}
struct Toy:Actor{
 Cup receiver;
 void table(){
   box({0,-.064f,0},{34,.13f,36},{0xffb952,DESK});
   for(int j:{-1,1}){
     V p={1.016f*j-.291f,.094f,-1.734f};
     rod(p-.42f*X,p+.42f*X,.092f,j>0?indigo:blue,18);
     rod(p-.448f*X,p-.31f*X,.094f,silver,18);
     rod(p-.457f*X,p-.435f*X,.049f,copper,16);
     rod(p+.373f*X,p+.425f*X,.098f,red,16);
     for(int i=0;i<7;i++)rod(p+X*(.024f*i-.23f),p+X*(.024f*i-.219f),.094f,i%2?paper:purple,16);
   }
   wire(76,10,[](float u){return bez({-.38,.24,.51},{-1.749,.074,.931},{.47,.067,1.292},{-1.54,.073,1.687},u);},.038f,indigo);
   rod({-.483,.24,.505},{-.234,.24,.505},.066f,ink,18);
   wire(108,9,[](float u){return bez({-1.54,.073,1.687},{-3.2,.069,2.18},{2.45,.081,3.4},{3.08,.061,.84},u);},.038f,indigo);
 }
 void cassette(Basis b){
   rounded(b,O,{1.219f,.149f,.773f},.041f,indigo,3);
   rounded(b,O,{1.226f,.04f,.786f},.017f,red,2);
   for(int j:{-1,1}){
    Basis q=j==1?b:b.pitch(pi);
    rounded(q,{0,.077f,-.027f},{1.101f,.016f,.585f},.007f,paper,2);
    for(int i=0;i<5;i++){
      float z=-.276f+i*.047f;
      box(q,{0,.089f,z},{1.094f,.008f,.047f},(Ink[]){red,sun,aqua,blue,purple}[i]);
    }
    rounded(q,{0,.096f,.017f},{.853f,.018f,.219f},.008f,ink,2);
    box(q,{0,.107f,.018f},{.242f,.005f,.129f},aqua);
    for(int k:{-1,1}){
      V p=q.at(.264f*k,.102f,.007f);
      rod(p,p+q.y*.007f,.154f,ink,32);
      hoop(p+q.y*.006f,q.x,q.z,.141f,.012f,sun,28,6);
      rod(p+q.y*.009f,p+q.y*.014f,.099f,paper,32);
      rod(p+q.y*.017f,p+q.y*.023f,.066f,ink,24);
      for(int h=0;h<6;h++){
        Basis g=q.shift({k*.264f,.129f,.007f}).yaw(h*pi/3+.16f);
        box(g,{.062f,0,0},{.038f,.012f,.028f},paper);
      }
      for(int l:{-1,1}){
        V m=q.at(.559f*k,.076f,.334f*l);
        rod(m,m+q.y*.008f,.023f,silver,10);
        box(q,{k*.559f,.086f,l*.334f},{.031f,.004f,.008f},ink);
      }
    }
    for(int k=-5;k<=5;k++)box(q,{.018f*k,.111f,.012f},{.005f,.003f,k%5?.052f:.083f},ink);
    for(int k=0;k<8;k++)box(q,{-.407f+k*.109f,.093f,.213f},{.084f,.003f,.014f},purple);
    rounded(q,{0,.084f,.331f},{.781f,.032f,.092f},.015f,indigo,2);
    for(int k=-3;k<=3;k++)box(q,{.087f*k,.104f,.331f},{.024f,.009f,.062f},ink);
   }
 }
 void mechanism(float depression,float latch,float arm,float f){
   Basis body={{.716f,0,0}};
   rounded(body,{0,.145f,0},{2.16f,.289f,1.623f},.118f,indigo,5);
   rounded(body,{0,.219f,0},{2.176f,.081f,1.642f},.039f,purple,3);
   rounded(body,{0,.21f,0},{2.182f,.029f,1.643f},.014f,aqua,2);
   rounded({},V(.388,.287,-.061),{1.329f,.053f,.949f},.022f,ink,2);
   for(int j:{-1,1}){
     rod(pin+Z*j*.373f,pin+Z*j*.503f,.084f,copper,15);
     Basis reel={pin+Z*j*.304f};
     wire(72,6,[&](float u){return reel.at(.067f*cosf(u*tau*8),.067f*sinf(u*tau*8),u*.118f);},.0068f,silver);
     Basis armature=Basis{pin}.roll(arm);
     box(armature,{.411f,.019f,.241f*j},{.895f,.074f,.069f},coral());
     rod(armature.at(.816f,.019f,-.332f),armature.at(.816f,.019f,.332f),.038f,aqua,12);
     rod({.416f+.263f*j,.29f,-.066f},{.416f+.263f*j,.399f,-.066f},.091f,silver,18);
   }
   rod({-.204f,.308f,-.54f},{-.204f,.36f,-.54f},.051f,copper,12);
   for(int k=0;k<4;k++){
     rounded({},V(.118f+.215f*k,.373f,.657f),{.17f,.191f,.181f},.036f,k==2?red:k==3?sun:aqua,3);
     for(int i=0;i<3;i++)box({.079f+.215f*k+.032f*i,.47f,.657f},{.013f,.014f,.114f},paper);
   }
   // Recessed circuit, drive train and two separate stops on the red lever.
   rounded({},V(1.422f,.293f,0),{.641f,.045f,1.371f},.019f,Ink(0x216475,CHIP),2);
   for(int j=-4;j<=4;j++){
    box({1.439f,.318f,.129f*j},{.528f,.009f,.009f},copper);
    for(int s:{-1,1})rod({1.419f+.236f*s,.32f,.129f*j},{1.419f+.236f*s,.369f,.129f*j},.026f,silver,8);
   }
   for(int k=0;k<2;k++){
     Basis gear=Basis{{1.289f+.219f*k,.353f,-.515f}}.yaw((1-2*k)*(2.5f*latch+.015f*f));
     rod(gear.at(0,-.032f,0),gear.at(0,.099f,0),.106f,k?blue:sun,24);
     for(int i=0;i<12;i++)box(gear.yaw(i*pi/6),{.104f,.071f,0},{.035f,.06f,.029f},k?blue:sun);
     rod(gear.at(0,.106f,0),gear.at(0,.128f,0),.036f,goldPin(),8);
   }
   Basis rocker=Basis{{1.393f,.432f,-.027f}}.pitch(.241f*depression);
   rounded(rocker,O,{.188f,.072f,.829f},.026f,red,3);
   rod(rocker.at(-.203f,0,0),rocker.at(.203f,0,0),.067f,goldPin(),24);
   for(int i:{-1,1})rod(rocker.at(.175f*i,-.084f,0),rocker.at(.175f*i,.102f,0),.064f,silver,17);
   V latchP={1.163f+.239f*latch,.568f,-.296f};
   rounded({latchP},O,{.394f,.061f,.17f},.024f,sun,2);
   box(latchP-X*.177f-Y*.014f,{.04f,.089f,.126f},red);
   for(int s:{-1,1}){
     V c={1.406f+.121f*s,.316f,.404f};
     wire(69,7,[&](float u){return c+xz(u*tau*6)*.051f+Y*u*(.314f-.107f*depression);},.009f,silver);
   }
   float y=.716f-.106f*depression;
   rod({1.397f,.452f-.096f*depression,.352f},{1.397f,y,.352f},.074f,copper,14);
   rounded({},V(1.397f,y,.411f),{.526f,.159f,.403f},.063f,purple,5);
   for(int j=0;j<5;j++)box({1.234f+j*.081f,y+.081f,.409f},{.019f,.012f,.298f},indigo);
   for(int j=0;j<6;j++)rod({-.261f,.298f,-.335f+.132f*j},{-.261f,.362f,-.335f+.132f*j},.038f,f>58&&j>=1?cyan:ink,12);
 }
 Ink coral(){return {0xfa472c,PLASTIC};}
 Ink goldPin(){return {0xffa32c,MOTOR};}
 void acrylic(){
   rounded({},{1.414f,.438f,-.223f},{.677f,.397f,1.026f},.097f,poly,5);
   rounded({},{.404f,.428f,-.62f},{1.388f,.339f,.261f},.079f,shell,4);
   rounded({},{.427f,.408f,.442f},{1.39f,.288f,.16f},.069f,shell,4);
   rounded({},V(-.242f,.406f,-.023f),{.222f,.288f,1.109f},.083f,shell,4);
   for(int i:{-1,1})rounded({},{1.418f+i*.307f,.413f,.478f},{.079f,.364f,.532f},.037f,shell,3);
   for(int j=-5;j<=5;j++){
    V p={.409f+j*.116f,.586f,-.624f};
    rod(p-.079f*Z,p+.079f*Z,.026f,poly,10);
   }
   for(int i:{-1,1}){
    V p={1.393f+.18f*i,.614f,-.029f};
    rod(p-Y*.088f,p+Y*.047f,.089f,window,22);
    hoop(p+.047f*Y,X,Z,.093f,.017f,poly,26,6);
   }
 }
 void pushKey(float down,float reach,float lift){
   skin={0xc57558,SKIN};crease={0x964129,JOINT};nail={0xdb303c,NAIL};
   V p={1.434f+.417f*(1-reach),.931f-.132f*down+.63f*(1-reach)+.57f*lift,.432f+.06f*(1-reach)};
   finger(p+V(1.06,.17,.172),p+V(.632,.209,.084),p+V(.259,.113,.032),p,Y,.155f,down,true);
   bulb({p},{1.236f,.071f,.217f},{.453f,.342f,.464f},skin,23,16);
   for(int i=0;i<4;i++){
     V h={2.271f+.109f*(1-reach),.528f+.019f*i+.296f*lift,-.234f+i*.217f};
     finger(h+V(.634,.21,.11),h+V(.121,.0,.036),h+V(-.081,-.149,.012),h+V(-.141,-.28,0),X,.111f);
   }
 }
 void catchPalm(float receive,float curl,float sag){
   V aim=landing();V base={aim.x-.531f-1.681f*(1-receive),.237f-.104f*sag,aim.z};
   Basis h=Basis{base}.roll(-.041f*sag);
   if(receive>.013f)receiver.sculpt(*this,h,curl);
   grid(44,17,[&](float u,float v){
     float a=tau*u;
     float under=1-.413f*ease(.875f,.98f,v);
     return h.at(-1.22f+1.261f*v,under*(.296f-.096f*v)*sinf(a),under*(.39f-.054f*v)*cosf(a));
   },skin,true);
   for(int j=0;j<11;j++){
     V p=base+h.x*(-.219f-.077f*j);
     hoop(p,h.z,h.y*.694f,.353f+.012f*j,.064f,j==0||j==3?sun:aqua,32,9);
   }
   hoop(base-.104f*h.x,h.z,h.y*.657f,.358f,.037f,red,32,8);


 }
};
struct Sunroom{
 Toy& toy;Frame* base=nullptr;
 V sky(V){return V(.99,.58,.31);}
 V surface(Pixel a,const Raster& z){
  V n=a.n,c=a.ink.color,p=a.p,r=reflect(a.ray,n);
  int m=a.ink.mat;
  float edge=1-a.nv,l=sat(a.nd)*a.l,occ=max(.16f,1-a.ao*1.41f);
  float hot=p16(sat(dot(r,z.light.z)));
  if(m==RECEIVE){a.ink=Ink(toy.receiver.colour(p,n),SKIN);m=SKIN;}
  if(m>=SKIN && m<=HEM)return toy.touch(a,z,V(.424,.392,.431),V(.851,.766,.638),V(.856,.653,.274));
  if(m==LED)return c*1.53f;
  V light=V(.542,.524,.639)+V(.751,.694,.531)*l+V(.089,.101,.102)*n.y;
  V env=gloss(r)+V(.714,.68,.523)*pulse(r.x-.51f,.051f,.029f)*ease(-.155f,.39f,r.y)+V(.427,.725,.88)*pulse(r.z+.71f,.114f,.047f);
  if(m==ACRYLIC||m==CRYSTAL){
   if(control)return c*light*occ+.131f*env;
   bool clear=m==CRYSTAL;
   float crease=clear?0:ease(.74f,.92f,p.x)*(.54f+.46f*sinf(p.z*95)*sinf(p.z*95));
   float bend=1.6f+4.21f*edge;
   V inner=fromMap(*base,z,a,bend*dot(n,z.cam.b.x)+crease*.631f,-bend*dot(n,z.cam.b.y));
   V pass=inner*(V(.797f)+c*.19f);
   c=mix(pass,c*light,clear?.061f:.119f+.24f*edge);
   c+=env*(.079f+.23f*p4(edge))+V(.076f,.22f,.26f)*p4(edge)+V(.096f,.09f,.144f)*hot+V(.032f)*crease;
   c+=V(.62,.92,.98)*pulse(r.y-.831f,.022f,.008f)*(.079f+.29f*edge);
   return c*occ;
  }
  if(m==DESK){
   float v=noise(p.x*4,p.z*6);
   c*=V(.901,.837,.803)*(.911f+.024f*v+.021f*nr(p*117))+V(.334,.286,.184)*l;
   c*=.723f+.277f*ease(.79f,1.26f,max(fabsf(p.x-.716f),fabsf(p.z)));
  }else{
   c*=light;
   if(m==PLASTIC||m==TAPE){
     c+=env*.137f+V(.516,.624,.754)*p4(edge)*.331f+V(.922,.755,.413)*hot;
   }
   if(m==MOTOR||m==COPPER)c=c*.624f+env*a.ink.color*.83f+V(.629,.68,.863)*p4(edge);
  }
  return c*occ;
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,reach=ease(-4.f,26.f,f),down=ease(30.f,53.f,f)*(1-ease(71.f,91.f,f));
 float latch=ease(49.f,57.f,f),s=sat((f-release)/flight),dt=max(0.f,f-release-flight);
 float arm=f<release?angle*sq(sat((f-57.f)/11.f)):angle+.066f*sinf((f-release)*.613f)*expf(-.098f*(f-release));
 float sag=expf(-.104f*dt)*sinf(.281f*dt),curl=ease(93.f,114.f,f);
 V p=pin+rotate(offset,Z,arm);
 float spin=arm;
 if(f>=release){
   float initial=pin.y+hinge().y,final=.565f,vy=hinge().x*(tau-angle)+1.76f; // vertical spring kick at the stop
   p=pin+hinge()-X*(hinge().y*(tau-angle)*s);
   p.y=initial+vy*s-(initial+vy-final)*s*s-.104f*sag+.047f*curl;
   spin=angle+(tau-angle)*s+.112f*expf(-.139f*dt)*sinf(.49f*dt);
 }
 Toy toy;toy.spans=true;
 toy.table();toy.mechanism(down,latch,arm,f);
 toy.cassette(Basis{p}.roll(spin).yaw(.081f*sinf(pi*s)));
 toy.pushKey(down,reach,ease(77.f,111.f,f));
 toy.catchPalm(ease(39.f,76.f,f),curl,sag);
 float pull=ease(42.f,75.f,f),drift=ease(57.f,111.f,f),last=ease(92.f,143.f,f);
 V target={1.061f-1.146f*pull-1.233f*drift-.79f*last,.453f+.354f*sinf(s*pi),-.041f};
 V eye=target+V(.723f-1.373f*drift,2.241f+1.541f*pull-.781f*last,1.53f+1.198f*pull-1.079f*last);
 Camera cam;cam.look(eye,target,54.7f+11.36f*pull-19.7f*last,.083f-.151f*drift);
 Sunroom shader{toy};
 Sun sun={unit({-.57f,1,.413f}),{-.321f,0,.06f},6.6f,1464,.0007f,200};
 Frame front;
 if(!control){front=expose(toy,cam,sun,w,h,shader,1);shader.base=&front;}
 toy.acrylic();
 return finish(expose(toy,cam,sun,w,h,shader,2,.0061f),.178f,.148f,.007f);
}
}
