// Bentwood recliner and a little dog under a counterweighted mobile.
#pragma once
#include "forms.hpp"
namespace Lounge{
enum {lac,wool,walnut,ply,brass,wiremat,fur,soft,leather,glassy,glint,rug,flooring,stucco,window,record};
const Ink teak(0x9a552c,walnut),dark(0x62351e,walnut),oak(0xf3bb7b,ply),gold(0xc89547,brass),ink(0x201e21,wiremat),
    tiffany(0x168d89,wool),sea(0x37b1a6,wool),melon(0xe5562b,lac),jade(0x227479,lac),amber(0xe8a940,lac),cream(0xf4deb6,lac),
    ruby(0xae4521,fur),flame(0xd57c39,fur),toffee(0x762f1a,fur),ear(0x5b2419,leather),nose(0x26161a,glassy),pupil(0x110f14,glassy),highlight(0xfff9ef,glint);
struct Room:Atelier{
 float t,rock,nudge,excite;
 struct Pose{Basis seat,head;V hip,shoulder,snout;float angle;};
 Pose dog;
 V pivot;
 static constexpr float radius=1.039f;
 Pose acting(float f)const{
   auto q=[&](Pts v){return cue(f,v);};
   float r=pos(f-52);
   float load=q({{0,-.104f},{15,-.182f},{47,.057f},{52,.078f}});
   float angle=load+(-.191f+.191f*cs(.094f*r))*expf(-r*.019f)-.075f*ease(74,134,f);
   Basis seat=base({-radius*angle,radius+.014f,0}).roll(angle).shift({0,-radius,0});
   float perk=q({{0,.51f},{16,.06f},{52,1.f},{67,.183f},{84,.391f},{104,.723f},{126,.301f},{143,.472f}});
   V hip=seat.at(-.201f-.031f*(1-perk),.823f+.056f*perk,.024f);
   V shoulder=seat.at(.404f+.056f*perk,.991f+.097f*perk,.012f);
   float yaw=q({{0,.96f},{15,1.025f},{44,1.273f},{52,1.373f},{85,1.664f},{109,.956f},{124,.473f},{143,.641f}});
   float pitch=q({{0,-.242f},{16,-.233f},{49,-.508f},{52,-.538f},{61,-.372f},{79,-.683f},{97,-.589f},{118,-.179f},{134,-.396f},{143,-.289f}});
   Basis head=seat.shift({.51f+perk*.087f,1.178f+perk*.104f,.049f}).yaw(yaw).pitch(pitch).roll(.103f*sn(f*.111f)-.128f*ease(102,130,f));
   V snout=head.at(0,-.014f,.291f);
   return {seat,head,hip,shoulder,snout,angle};
 }
 V contour(float f,float v,float offset){
   // Width-dependent cambers run through the cushion, edge welt and every layer of plywood.
   vector<V> profile={{-.773f,1.294f,0},{-.761f,1.13f,0},{-.634f,.81f,0},{-.533f,.567f,0},{-.326f,.497f,0},{-.137f,.486f,0},{.106f,.485f,0},{.322f,.503f,0},{.459f,.592f,0},{.553f,.646f,0},{.677f,.624f,0}};
   V p=spine(profile,f);
   V d=unit(spine(profile,f+.001f)-spine(profile,f-.001f));
   V n={-d.y,d.x,0};
   float u=v*2-1;
   float extent=.396f+.067f*sn(pi*f)-.041f*pow4(2*f-1);
   p.z=u*extent;
   p+=n*(offset+.068f*sq(u));
   return dog.seat.at(p);
 }
 void chair(){
   Basis b=dog.seat;
   if(!control){
     mesh(71,18,[&](float u,float v){return contour(u,v,0);},teak);
     mesh(71,18,[&](float u,float v){return contour(u,v,.054f);},dark);
     for(int i=0;i<6;i++)for(int s:{0,1}){
       auto layer=[&](float,float v){return .009f*(i+v);};
       mesh(72,1,[&](float u,float v){return contour(u,s,layer(u,v));},i%2?oak:teak);
       mesh(18,1,[&](float u,float v){return contour(s,u,layer(u,v));},i%2?oak:teak);
     }
     auto pad=[&](float u,float v,float z){
       return contour(.025f+.939f*u,.048f+.904f*v,.056f+z*(.031f+.024f*sn(u*pi)+.021f*sn(v*pi)));
     };
     mesh(69,21,[&](float u,float v){return pad(u,v,1);},tiffany);
     for(int i=0;i<2;i++){
       mesh(69,4,[&](float u,float v){return pad(u,i,v);},tiffany);
       mesh(23,4,[&](float u,float v){return pad(i,u,v);},tiffany);
       trail([&](float u){return pad(u,i,1.f);},[](float){return .009f;},sea,62,7);
       trail([&](float u){return pad(i,u,1.f);},[](float){return .008f;},sea,24,7);
     }
   }else{
     box(b,{.014f,.501f,0},{1.238f,.081f,.846f},teak);
     box(b,{0,.575f,0},{1.201f,.081f,.806f},tiffany);
     box(b,{-.616f,.91f,0},{.094f,.836f,.834f},teak);
     box(b,{-.557f,.904f,0},{.077f,.727f,.806f},tiffany);
     box(b,{.51f,.647f,0},{.281f,.196f,.807f},tiffany);
   }
   for(int s:{-1,1}){
    float z=.382f*s;
    if(!control){
     for(int i=0;i<4;i++){
       float r=radius-.011f*i;
       ring(b.at(0,radius, z),b.x,b.y,r-.011f,r,-pi*.5f-.691f,-pi*.5f+.691f,.076f,i==1?oak:teak,43);
     }
    }else{
      box(b,{0,.067f,z},{1.333f,.048f,.079f},dark);
      ring(b.at(0,radius,z),b.x,b.y,radius-.027f,radius,-pi*.5f-.481f,-pi*.5f+.481f,.031f,ink,32);
    }
    for(int j:{-1,1}){
     V pad=b.at(.472f*j,.157f,z),top=b.at(.343f*j,.519f,z*.684f),crossing=b.at(-.211f*j,.507f,-z*.487f);
     rod(pad,top,.021f,ink,11);
     rod(pad,crossing,.012f,ink,9);
     rod(pad,mix(pad,top,.224f),.026f,gold,11);
     rod(top,mix(pad,top,.867f),.026f,gold,10);
     ball(pad,.033f,ink,10,7);
    }
   }
 }
 void hound(){
   Basis b=dog.seat;
   V hip=dog.hip,shoulder=dog.shoulder;
   float h=len(shoulder-hip);
   Basis spine=along(hip,shoulder,b.z);
   loft(spine,{{-.165f,.019f,.032f},{-.139f,.098f,.094f},{-.096f,.131f,.123f},{0,.148f,.136f},{.099f,.146f,.131f},{.189f,.129f,.11f},{h*.467f,.13f,.115f},{h*.561f,.147f,.126f},{h*.743f,.157f,.133f},{h-.054f,.179f,.137f},{h+.032f,.161f,.136f},{h+.106f,.102f,.096f},{h+.129f,.052f,.063f}},ruby,26);
   V root=hip-b.x*.111f+b.y*.047f;
   auto tail=[&](float u){
    float wave=.147f*sn(t*.333f+u*1.526f);
    return bez(root,root-b.x*.112f+b.y*.136f,root-b.x*.117f+b.y*.337f+b.z*.094f,root-b.x*.171f+b.y*(.346f+.079f*sn(t*.266f))+b.z*wave,u);
   };
   trail(tail,[](float u){return .034f-.029f*u;},toffee,18,10);
   for(int s:{-1,1})for(bool front:{false,true}){
    float x=front?.527f+s*.016f:-.212f+.042f*s;
    float y=front?.753f:.613f;
    V paw=b.at(x,y,s*.103f+.023f);
    if(!control)paw=contour(front?.875f-s*.024f:.465f-s*.026f,.493f+.132f*s,front?.111f:.124f);
    V ankle=paw+b.dir({-.019f,.058f,0});
    globe({paw,b.x,b.y,b.z},{.009f,.027f,0},{.062f,.034f,.042f},flame,17,9);
    for(int k=-1;k<=1;k++)globe({paw,b.x,b.y,b.z},{.049f,.021f,k*.026f},{.031f,.024f,.019f},flame,10,7);
    V a=(front?shoulder:hip)+b.z*.089f*s;
    if(front){
      V elbow=hinge(a,ankle,.179f,.171f,-b.x+b.z*.244f*s);
      vector<V> path={a+Y*.032f,a,mix(a,elbow,.652f),elbow,mix(elbow,ankle,.43f),ankle};
      vector<float> r={.059f,.069f,.062f,.047f,.042f,.035f};
      trail([&](float u){return ::spine(path,u);},[&](float u){return ::spine(r,u);},ruby,19,14,b.z);
    }else{
      V knee=mix(a,ankle,.46f)+b.x*.073f;
      V heel=mix(knee,ankle,.62f)-b.x*.059f+b.y*.018f;
      V high=mix(a,knee,.29f);
      Basis leg=along(high,knee,b.z);
      globe(leg,O,{.101f,.137f,.073f},ruby,22,16);
      V start=mix(high,knee,.717f);
      Basis shin=along(start,heel,b.z);
      float l=len(start-heel);
      loft(shin,{{-.046f,.028f,.031f},{-.022f,.069f,.063f},{l*.223f,.062f,.057f},{l*.73f,.044f,.041f},{l,.039f,.034f},{l+.022f,.024f,.026f}},ruby,16);
      tube(heel,ankle,.037f,.031f,flame,14);
      ball(heel,.038f,ruby,16,10);
    }
   }
   V throat=dog.head.at(0,-.054f,-.021f);
   tube(shoulder,throat,.142f,.109f,ruby,21);
   V neck=unit(throat-shoulder);
   disc(mix(shoulder,throat,.63f),neck,.136f,.052f,jade,27);
   V buckle=mix(shoulder,throat,.606f)+b.z*.135f;
   disc(buckle,b.z,.031f,.019f,gold,18);
   Basis d=dog.head;
   loft(d,{{-.118f,.049f,.065f,.029f},{-.093f,.092f,.109f,.037f},{-.045f,.137f,.128f,.021f},{0,.141f,.147f,.012f},{.057f,.133f,.139f},{.116f,.103f,.097f,-.008f},{.141f,.039f,.051f,-.013f},{.146f,.013f,.022f}},ruby,28);
   globe(d,{0,-.061f,.166f},{.083f,.041f,.128f},toffee);
   Basis muzzle=d.pitch(.075f).shift({0,-.028f,.156f});
   globe(muzzle,{0,0,.044f},{.083f,.057f,.124f},flame,22,15);
   globe(d,{0,-.014f,.292f},{.061f,.043f,.048f},nose,26,14);
   for(int s:{-1,1}){
    globe(d,{.028f*s,-.011f,.336f},{.011f,.007f,.005f},pupil,11,7);
    Basis a=d.shift({.087f*s,.038f,.109f}).yaw(s*.441f);
    float h=.035f*(1-.878f*(gauss((t-19)/1.49f)+gauss((t-54)/1.77f)+gauss((t-116)/1.39f)));
    globe(a,O,{.042f,h+.006f,.023f},toffee,18,12);
    globe(a,{0,.002f,.008f},{.033f,h,.029f},pupil,18,12);
    if(h>.016f)globe(a,{-.011f,.014f,.036f},{.0081f,.0081f,.0061f},highlight,12,8);
    globe(a,{0,.057f,.001f},{.033f,.016f,.019f},flame,14,10);
    Basis f=d.shift({.123f*s,.053f,-.023f}).pitch(.263f+.319f*sn(.14f*t+s*.16f)).roll(s*.161f);
    loft(f,{{-.281f,.011f,.028f,-.051f,.039f*s},{-.262f,.021f,.057f,-.051f,.046f*s},{-.231f,.027f,.073f,-.043f,.056f*s},{-.162f,.031f,.086f,-.047f,.061f*s},{-.061f,.039f,.073f,-.014f,.043f*s},{.011f,.033f,.071f,0,.018f*s},{.04f,.024f,.034f,0,0}},ear,21);
    bow(d.at(s*.077f,-.062f,.174f),d.at(.048f*s,-.092f,.211f),d.at(.026f*s,-.086f,.252f),d.at(0,-.076f,.282f),.003f,.004f,pupil,12,5);
   }
 }
 void fish(Basis b,float size,Ink c,int pattern){
  auto p=[&](V a){return b.at(a*size);};
  if(control){
    box(b,O,V(.302f,.104f,.039f)*size,c);
    box(b,V(.19f,0,0)*size,V(.071f,.132f,.032f)*size,teak);
  } else{
    // Teardrop plan and crescent tails are solid wood, with the same grain through both cheeks.
    auto shape=[&](float u,float v){
      float a=v*tau;
      float y=.074f*powf(pos(sn(u*pi)),.651f)*(1.154f-.548f*u)+.003f;
      float x=-.186f+.326f*u;
      float z=.027f*sqrtf(pos(sn(u*pi)));
      return p({x,cs(a)*y-.016f*sn(2*pi*u),sn(a)*z});
    };
    mesh(24,17,shape,c,true,false,true);
    mesh(13,12,[&](float u,float v){
      float a=v*tau;return p({.091f+.111f*u+.032f*sq(cs(a))*u,.083f*cs(a)*(.127f+.873f*u),.015f*sn(a)});
    },pattern==0?teak:amber,true,false,true);
    mesh(11,11,[&](float u,float v){float a=v*tau;return p({.201f+.032f*sq(cs(a)),.083f*cs(a),.015f*sn(a)*(1-u)});},pattern==0?teak:amber);
    for(int j=1;j<=3;j++){
     float u=.286f+.128f*j;
     trail([&](float v){return shape(u+.052f*sn(v*tau),v);},[&](float){return size*.0042f;},j%2?gold:cream,22,6);
    }
    for(int s:{-1,1}){
     V q=p({-.117f,.004f,.021f*s});
     disc(q,b.z,.017f*size,.012f*size,cream,15);
     disc(q+b.z*.007f*size*s,b.z,.009f*size,.008f*size,ink,13);
    }
  }
 }
 void mobile(){
  float r=pos(t-51.f);
  float turn=6.245f*(1-expf(-.029f*r))-.259f*sn(.092f*r)*expf(-.023f*r);
  float kick=sn(.184f*r)*expf(-.038f*r);
  float a=turn+.052f*sn(.063f*t)*ease(48,30,t);
  V centre=pivot+V(.379f,.457f,-.029f);
  rod({centre.x,3.8f,centre.z},centre,.0054f,ink,7);
  // Each arm hangs from the moving end of the previous arm.
  auto balance=[&](V p,float a,float pitch,float lo,float hi){
   V d=xz(a)*cs(pitch)+Y*sn(pitch);
   V u=p-d*lo,v=p+d*hi;
   bow(u,u+Y*.061f+d*.129f,v+Y*.056f-d*.183f,v,.008f,.0063f,ink,19,7);
   rod(p,p+Y*.049f,.014f,gold,9);
   for(auto q:{u,v})ball(q,.012f,gold,9,6);
   return std::pair<V,V>(u,v);
  };
  auto hang=[&](V a,float d,float angle){
    V q=a+V(sn(angle)*.063f,-d*cs(angle),d*sn(angle));
    rod(a,q,.0037f,ink,6);ball(q,.009f,gold,8,5);
    return q;
  };
  auto [u,v]=balance(centre,a,-.204f*kick,.379f,.473f);
  V fishCentre=hang(u,.457f,.672f*kick)+V(0,0,.029f);
  fish(base(fishCentre).yaw(-a+.423f*kick).roll(-.132f*kick),1.042f,teak,0);
  V b=hang(v,.081f,-.269f*kick);
  auto [j,k]=balance(b,-a*1.413f-.477f,-.148f*sn(.093f*t),.238f,.318f);
  fish(base(hang(j,.177f-.021f*sn(.113f*t),.283f*kick)).yaw(a+.146f).roll(.136f),.823f,melon,1);
  V q=hang(k,.139f,.142f*kick);
  auto [g,h]=balance(q,.791f+.821f*a,.187f*sn(.142f*t),.211f,.181f);
  fish(base(hang(g,.122f,.228f*kick)).yaw(-a*.92f-.86f).roll(.137f),.537f,jade,2);
  fish(base(hang(h,.189f,-.321f*kick)).yaw(-a*.731f+.116f).roll(-.128f),.662f,amber,2);
 }
 void house(){
  box({0,-.079f,0},{11,.134f,10},Ink(0xc58752,flooring));
  disc({.059f,-.002f,.089f},Y,1.374f,.029f,Ink(0xe3ac74,rug),112);
  box({0,1.632f,-2.849f},{10,4.331f,.136f},Ink(0xf5e0b6,stucco));
  box({0,.077f,-2.734f},{10,.149f,.109f},teak);
  box({-2.491f,1.931f,-.783f},{.082f,4.024f,4.871f},Ink(0xffedbf,window));
  for(int j=0;j<4;j++)box({-2.381f,1.841f,-2.321f+j*1.113f},{.098f,3.862f,.089f},cream);
  box({-2.399f,1.571f,-.563f},{.088f,.079f,4.292f},dark);
  for(int i:{-1,1}){
    for(int j:{-1,1}){
       V p={.133f+1.827f*i,.279f,-2.149f+j*.198f};
       tube(p+V(.097f*i,-.285f,.062f*j),p,.029f,.054f,dark,12);
    }
  }
  box({.132f,.491f,-2.143f},{3.978f,.511f,.54f},dark);
  box({.132f,.768f,-2.143f},{4.041f,.059f,.592f},teak);
  for(int i=0;i<4;i++){
    float x=-1.337f+i*.981f;
    box({x,.493f,-1.857f},{.944f,.454f,.051f},i%2?teak:oak);
    rod({x-.112f,.531f,-1.816f},{x+.112f,.531f,-1.816f},.019f,gold,11);
  }
  V centre={-1.388f,1.727f,-2.662f};
  for(int i=0;i<12;i++){
   V d=xy(i*pi/6);
   rod(centre,centre+d*.418f,.007f,ink,7);
   if(i%3==0)ball(centre+d*.438f,.039f,amber,10,7);
   else oval(centre+d*.357f,d*.139f,cross(d,Z)*.042f,Z*.019f,i%2?teak:dark,13,9);
  }
  disc(centre,Z,.129f,.053f,gold,29);
  for(float a:{.419f,2.236f})rod(centre+Z*.034f,centre+Z*.04f+xy(a)*.247f,.018f,ink,7);
  for(int i=0;i<3;i++){
    Basis v=base({1.673f+.256f*i,.802f,-2.103f});
    float y=.492f-.12f*i;
    loft(v,{{0,.091f,.091f},{.057f,.123f,.113f},{y*.47f,.093f,.098f},{y*.699f,.036f,.036f},{y,.036f,.036f}},i==0?melon:i==1?jade:cream,17);
  }
  Basis lamp=base({-1.823f,.803f,-1.992f});
  loft(lamp,{{0,.117f,.117f},{.097f,.146f,.146f},{.211f,.127f,.127f},{.293f,.059f,.059f},{.396f,.039f,.039f}},jade,21);
  rod(lamp.at(0,.361f),lamp.at(0,.622f),.021f,gold,12);
  tube(lamp.at(0,.483f),lamp.at(0,.841f),.32f,.212f,cream,32);
 }
 Room(float frame):t(frame){
   dog=acting(t);pivot=acting(51.f).snout+V(.052f,.119f,.021f);
   float travel=ease(0,140,t),wide=ease(43,97,t);
   V aim={.246f+.078f*travel,.998f+.136f*wide,.02f};
   float d=3.887f+.732f*wide,theta=.429f-.329f*travel;
   cam.look(aim+V(sn(theta)*d,.018f+.427f*travel,cs(theta)*d),aim,51.58f+2.41f*wide);
   sun={unit(V(-.8f,.84f,.728f)),aim,6.812f,1556,.007f};aoSize=.065f;
   house();chair();hound();mobile();
 }
 V sky(V)const{return rgb(0xfff5df);}
 V surface(const Pixel&a,const Raster&r)const{
   V c=a.ink.color,p=a.p,n=a.n,v=-a.ray;
   int m=a.ink.mat;float nd=pos(a.nd),l=a.l*nd,spec=pos(dot(n,unit(v+sun.dir))),edge=pow4(1-a.nv);
   if(m==window)return mix(V(.831f,.89f,.913f),V(1.256f,1.174f,.926f),ease(.123f,1.91f,p.y));
   if(m==glint)return c*1.392f;
   float stripe=1.f-.237f*ease(.069f,.016f,fabsf(fract((p.z+.891f*p.x)*.597f)-.5f));
   if(m==stucco||m==flooring||m==rug){
     l=nd*r.shadow(p+n*.027f,.012f)*stripe;
     if(m==stucco)c*=.889f+.016f*noise(57*p.x,56*p.y)+.022f*noise(2*p.x,2*p.y);
     if(m==rug){
       float h=sqrtf(sq(p.x-.059f)+sq(p.z-.089f));
       float band=fract(h*16.74f);
       c=mix(c,rgb(0xb25a35),ease(1.051f,1.099f,h)*ease(1.339f,1.264f,h));
       c*=.977f+.062f*noise(106*p.x,111*p.z)-.106f*ease(.16f,.012f,band);
       c*=1-.181f*gauss(p.x*1.401f)*gauss(p.z*2.117f);
     }
   }
   if(m==walnut||m==ply||m==flooring){
     V q=dog.seat.inv(p);
     if(m==flooring||p.z< -1.2f)q=p;
     float u=q.x+.118f*q.z,w=q.y+.337f*q.z;
     float knot=noise(u*4.3f,w*11.66f);
     float fib=noise(u*3.73f,67*w+knot*2.16f+u*3.047f);
     c*=1.016f+.093f*knot+.138f*fib;
   }
   if(m==wool){
      V q=dog.seat.inv(p);
      float thread=noise(q.x*128+q.y*105,134*q.z);c*=1.f+.116f*thread;
   }
   V lit=c*(V(.571f,.512f,.487f)+V(.672f,.563f,.421f)*l+V(.137f,.143f,.161f)*n.y);
   float rim=pos(dot(n,unit(V(.451f,.471f,-.728f))));
   if(m==fur||m==leather||m==glassy){
     if(m==fur){lit*=.969f+.036f*noise((p.x+p.y)*141.f,p.z*86.f);}
     lit+=c*V(.29f,.138f,.058f)*pos(-n.y);
     lit+=V(.638f,.437f,.282f)*(.396f*edge+.389f*pow4(rim)+.247f*pow16(spec));
     lit+=V(.126f,.081f,.067f)*pow8(pos(dot(n,unit(V(.029f,.517f,.827f)))));
     if(m==glassy)lit+=V(.714f,.689f,.577f)*pow64(spec);
   }
   if(m==wool)lit+=V(.049f,.107f,.093f)+V(.287f,.503f,.432f)*(.374f*edge+.267f*pow4(rim));
   if(m==brass||m==wiremat||m==lac)lit+=V(1,.801f,.621f)*(.411f*pow32(spec)+.193f*edge+.217f*gauss((reflect(a.ray,n).x+.41f)*17));
   return lit*(1.f-(m==flooring||m==rug||m==stucco?0.f:.319f)*a.ao);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);f.halo(.229f,.787f,.012f);grain(f,.011f,.147f,.023f);return f;
 }
};
}
