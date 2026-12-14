#pragma once
#include "portrait.hpp"
namespace checkpoint{
struct Zero{
 Lens&s;Actor a;float f,t,drive,burst,eye,read,grant,melt,sweep,scan,slot,wet,exit;
 Frame block;
 V magenta={3.7f,.021f,.46f},blue={.019f,1.93f,2.9f},amber={3.9f,.79f,.16f},steel=rgb(0x566477);
 Zero(Lens&s):s(s),a{s},f(s.f),t(s.t){
   drive=.35f*S(0,62,f)+.65f*S(49,92,f);burst=S(22,64,f);read=window(51,76,104,114,f);grant=S(106,120,f);
   scan=mix(147.f,8.f,S(44,82,f))-188*S(103,125,f);exit=S(111,143,f);
   eye=window(81,88,96,104,f);
   a.skull=pose({24+3.4f*sn(.134f*f)-5*exit,10-9*drive+4.6f*sn(.114f*f)+6*exit,-412+679*drive+118*exit},-.14f+.189f*drive+.14f*exit,.121f-.156f*drive,-.054f+.062f*sn(.076f*f));
   a.gaze={0,scan*.31f,598};a.skin=rgb(0xe79266);a.flush=rgb(0xbc5448);a.iris=rgb(0x98cdc2);a.female=.86f;
   a.hair=rgb(0x1c1021);a.lips=rgb(0x8c374e);a.blink=window(21,25,26,33,f);a.wink=-eye;
   a.squint=.12f-.22f*read-.19f*grant;a.alarm=.32f+.84f*read;a.brow=-1.4f+2*grant;a.smile=.47f*grant;
   block=pose(a.skull.p+V(-33,7+5*sn(.083f*f),157-12*sn(pi*burst)),-.13f+.13f*burst,.016f,-.026f+.035f*sn(.091f*f));
   if(s.control){magenta=V(.44f,.43f,.4f);blue=V(.52f,.51f,.49f);amber=blue;}
 }
 void room(){
   s.block(block(0,-148,0),{142,12,43},rgb(0x253041),STEEL,block);
   s.block(block(0,-144,44),{136,2,3},amber,LAMP,block);
   for(int j=0;j<18;j++){
     V p=block(randpm(j,49)*117,-123,23);
     s.tube(5,7,TEAR,steel,[&](float u){return p-Y*(u*(13+18*noise(j,141)));},[&](float u){return (.24f+3*noise(j,248))*(1-u);});
   }
   s.block({0,-294,-779},{796,26,1990},steel,WOOD);
   s.block({0,362,-813},{798,19,1960},steel,WOOD);
   for(float d:{-1.f,1.f}){
    s.block({d*501,22,-756},{54,414,1910},rgb(0x253043),WALL);
    for(int i=0;i<12;i++){
     float z=559-i*238;
     V p(d*393,161+randpm(i,d)*39,z);
     s.block(p,{67,139,89},rgb(0x384054),STEEL);
     s.block(p+V(-69*d,38,0),{4,72,82},rgb(0x101d24),STEEL);
     for(int j=0;j<9;j++){
      s.block(p+V(-76*d,4+14.f*j,0),{7,3,79},steel,METAL);
     }
     for(int k=0;k<4;k++){
      V a=p+V(-74*d,-22-19.f*k,0);
      s.stick(a-Z*61,a+Z*61,3.1f,(k+i)%3?magenta:blue,LAMP,7);
     }
     s.stick({308*d,287,z},{308*d,-237,z},7.7f,steel,METAL,9);
     V tube=d>0?magenta:blue;
     s.stick({252*d,224,z},{252*d,-181,z},6.4f,tube,LAMP,9);
     s.stick({296*d,298,z},{78*d,298,z},4.8f,tube,LAMP,8);
     s.stick({417*d,-171,z},{417*d,-171,z-230},7,tube,LAMP);
     s.stick({210*d,-199,z},{210*d,-199,z-232},15,steel,METAL);
     s.block({377*d,-68,z},{40,54,44},rgb(0x27253c),STEEL);
     if(i>1){
      for(int j=0;j<6;j++){
       V p0={-344,318,z},q={334,334,z-105};
       float h=264*noise(j,i);
       s.arc(p0,{-198,173-h,z-68},{135,185-h,z+51},q,2.7f+j*.61f,rgb(0x181625),METAL,23,6);
      }
     }
    }
   }
   for(int j=0;j<350;j++){
     float d=j%2?-1.f:1.f,t=frac(f*.016f+noise(j,24)),r=.34f+1.19f*noise(j,42);
     V p={d*(148+189*noise(j,4)),321-591*t*t,425-1480*noise(j,28)};
     s.egg(p,{r,r*(1+11*t*t),r},steel,TEAR,5,4);
   }
 }
 void implants(){
  Local skull(s,a.skull);
  // Hinged cheek plates, engraved grooves, exposed rivets and a sensor row.
  for(float d:{-1.f,1.f}){
    for(int k=0;k<2;k++){
     s.grid(39,9,STEEL,[&](float u,float v){
      float x=d*(9+52*u);
      float y=28+7.5f*sn(pi*u)-8*u+v*(7+4*sn(pi*u))+k*11;
      return Point(a.front(x,y,1.4f+sin(pi*v)*1.5f),k?rgb(0x5e5361):rgb(0x8494a1),u*57,v*11);
     });
    }
    for(int k=0;k<5;k++){
     float x=d*(17+9*k),y=38+4*sn(pi*k/5);
     V p=a.front(x,y,3.9f);
     s.egg(p,{2.8f,2.8f,1.6f},steel,METAL,12,7);
     s.egg(p+Z*1.61f,{1.27f,1.23f,.4f},k==1?amber:blue,LAMP,9,6);
    }
    for(int k=0;k<3;k++)s.tube(26,7,STEEL,k==1?rgb(0xdab572):steel,[&](float u){
      float x=d*(15+36*u);
      return a.front(x,-14-4*k-4*sn(pi*u),2);
    },1.17f);
    V phone={74*d,-6,0};
    s.egg(phone,{24,46,39},steel,STEEL,31,16);
    for(int k=0;k<7;k++)s.egg(phone+V(4*d,25-7.f*k,37),{7,1.2f,1.8f},magenta,LAMP,11,6);
    s.tube(22,8,METAL,steel,[&](float u){return cubic(phone,phone+V(14*d,-58,-11),{63*d,-111,37},{25*d,-95,48},u);},3.f);
  }
  // A shock of hair sweeps clear of the lens.
  s.egg({0,58,-8},{80,65,82},a.hair,HAIR,49,26);
  for(int i=0;i<166;i++){
   float q=noise(i,38),r=noise(i,41);V p={-55+40*q,66+12*r,42};
   V c=mix(a.hair,rgb(0x9999b4),sq(r));
   V t={62+33*q,25+54*r,54+3*sn(f*.05f+i)};
   s.arc(p,p+V(12,54,27),t+V(-47,57,30),t,[&](float u){return (1-u*u)*(1.35f+3.91f*noise(i,55));},c,HAIR,13,5);
  }
  s.grid(54,16,TIN,[&](float u,float v){
    float x=114*(u-.5f),y=-83+56*v-18*sq(x/58);
    return Point(a.front(x,y,6+23*g(x,0,27)),steel,x,y);
  });
  for(int j=0;j<6;j++)s.tube(25,8,STEEL,rgb(0x232732),[&](float u){
    float x=(u-.5f)*68,y=-75+7*j-12*sq(x/35);
    return a.front(x,y,9+24*g(x,0,27));
  },2.1f);
 }
 void courier(){
   V p=a.skull.p;
   a.head();a.neck(p+V(0,-164,-12));implants();
   s.egg(p+V(0,-267,-33),{199,184,127},rgb(0x451a39),CLOTH,37,19);
   for(float d:{-1.f,1.f}){
    V start=p+V(153*d,-173,6);
    s.egg(start,{73,71,81},rgb(0x621344),CLOTH,22,13);
    s.arc(start,start+V(44*d,-47,34),block(190*d,-155,-72),block(141*d,-83,-18),[&](float u){return 52-16*u+3*sn(77*u);},rgb(0x231835),CLOTH,26,22);
    V palm=block(142*d,-49,5);
    s.egg(palm,{30,52,31},rgb(0x3c2948),CLOTH,31,18);
    s.tube(19,17,TIN,steel,[&](float q){return mix(block(157*d,-114,-31),block(143*d,-69,1),q);},[](float q){return 32+2.4f*sn(31*q);});
    for(int j=0;j<4;j++){
      float squeeze=window(11,27,53,70,f);
      float h=-7-j*24+4*sn(j*.94f+f*.061f)-5.5f*S(8+j*2,24+j*2,f);
      V root=block(146*d,h-11,4),joint=block(121*d,h-4,34),end=block((93-10*squeeze+3*j+3*abs(j-1))*d,h,39);
      ringFinger(s,end,mix(end,joint,.71f),joint+V(11*d,-2,-3),root,Z,11.71f,rgb(0x281f31),.36f,GRIP);
      s.egg(joint+Z*11,{9,5,3},rgb(0xb8864b),GRIP,10,6);
      s.stick(joint+V(-6*d,0,14),joint+V(4*d,0,14),.93f,amber*.64f,LAMP,6);
    }
   }
 }
 void jaws(){
   for(float d:{-1.f,1.f}){
    for(int j=-5;j<=5;j++){
     float c=j*39+3;
     float h=63+74*grant+35*S(102+abs(j),125,f)-31*read+5.1f*sn(1.77f*j);
     V p={c,(h+38)*d,501};
     s.block(p,{18,37,24},steel,TIN);
     s.block(p+Z*25,{15,32,4},rgb(0x151322),STEEL);
     for(int k=0;k<3;k++)s.block(p+V(0,(-21+7*k)*d,30),{13,1.7f,1.4f},rgb(0x586574),METAL);
     s.block(p+V(0,-33*d,31),{12,2.1f,1.4f},grant>.5f?blue:magenta,LAMP);
     s.egg(p+V(0,-36*d,0),{18,12,22},rgb(0x606a70),METAL,12,7);
    }
   }
 }
 V shade(Surface b,int x,int y){
  V p=b.p,v=b.view,n=b.n,r=reflect(v,n);
  if(b.mat==LAMP)return b.c*(s.control?.44f:mix(.24f,1.14f,S(71,92,f)));
  if(b.mat==GRIP||b.mat==NAIL){
    V band=b.mat==GRIP?albedo(b.c):V(.084f,.072f,.067f);
    float rim=sq(1-sat(dot(v,n)));
    return band*(.17f+.49f*sat(n.y+.25f)) + (p.x>0?magenta:blue)*(.016f+.22f*rim)*sat(n.y+.81f);
  }
  float ds=dot(n,unit(s.light.f.p-p));
  float occ=s.obscurance(p,n,x,y),shadow=s.visible(p,n,ds);
  if(b.mat==NAIL)b.c=rgb(0x8a6392);
  if(b.mat==FACE){
    float sep=abs(b.u);
    float mark=S(.9f,.11f,abs(frac((b.u-.22f*b.v)*.18f)-.5f))*S(48,39,sep)*S(29,36,sep)*window(-13,-9,-2,0,b.v);
    b.c=mix(b.c,rgb(0x190f23),mark*.63f);
    b.c*=1+.079f*fnoise(1.41f*b.u,1.39f*b.v);
  }
  if(b.mat==EYE){
   V ret=eyeLight(b,a.iris,s.key,unit(s.light.f.p-p),s.sky,.64f+.36f*shadow,1.37f);
   if(!s.control)ret+=blue*((.53f+1.32f*g(b.v,.12f,.107f))*g(p.y,scan,8)*S(0,1,b.u+1))+.27f*magenta*g(b.u,-.55f,.084f)*g(b.v,.16f,.65f);
   return ret;
  }
  float metal=(b.mat==STEEL||b.mat==METAL||b.mat==TIN||b.mat==TEAR);
  if(metal){
    float scratch=fnoise(b.u*2,b.v*.16f);
    n=unit(n+V(scratch,fnoise(b.u*.4f,b.v),.01f)*.084f);
    b.c*=.81f+.23f*scratch;
    r=reflect(v,n);
  }
  if(b.mat==HAIR)b.c*=.8f+.26f*fnoise(b.u*.8f,b.v*.12f);
  V c=s.shade(b,x,y,.85f,.13f,metal?.27f:.056f);
  if(!s.control){
    V a=unit(V(1,.12f,.16f)),d=unit(V(-1,.31f,.34f));
    float ml=sat(dot(n,a)),bl=sat(dot(n,d));
    float spec=(metal?1.14f:.29f)+.39f*high(1-sat(dot(n,v)));
    float a1=pos(r.x),a2=pos(-r.x);
    V lights=(magenta*(.052f+.48f*ml)+blue*(.02f+.38f*bl))*albedo(b.c)*occ;
    lights+=(magenta*(sq(a1)*g(r.y,.27f,.19f)+p16(a1)) + blue*(a2*g(r.y,.32f,.11f)+p16(a2)))*spec;
    float intensity=g(p.y,scan,.91f)+.076f*g(p.y,scan,7.1f);
    lights+=blue*(read*intensity*(.51f+.79f*sat(n.z))*S(-134,-16,p.z));
    if(b.mat==TIN){
      float m=sn(b.u*.66f+.21f*sn(b.v*1.6f))*sn(b.v*1.25f);
      c*=.72f+.21f*m;
      lights*=.34f+.52f*S(-1,.84f,m);
    }
    if(b.mat==CLOTH||metal)lights+=magenta*(.095f*sq(sn(p.z*.026f+r.x*11))*sq(sat(n.y)));
    c+=lights*((b.mat==METAL||b.mat==STEEL)&&abs(p.x)>155?.41f:1.f);
  }
  return mix(c,s.control?K*.37f:V(.026f,.047f,.116f),.48f*S(161,-1460,p.z));
 }
 // A rectangular ice slab with a through-bore. Mesh rings run from bore to
 // bevel, around the outer hull, across the back and back through the tunnel.
 V radial(float a,float f,float z){
   float x=cs(a),y=sn(a),R=41+1.4f*sn(a*8)+.81f*sn(31*a);
   float h=y>0?75:130;
   float edge=min(124/max(abs(x),.0001f),h/max(abs(y),.0001f));
   return block(x*mix(R,edge,f),y*mix(R,edge,f),z);
 }
 void slab(){
   s.grid(164,15,GLASS,[&](float u,float v){
    float a=u*tau;
    V p=radial(a,v,26-5*S(.97f,1,v)-4*S(.082f,0,v));
    V q=block.inverse(p);
    return Point(p,{},q.x,q.y);
   },true);
   for(int j=0;j<2;j++)s.grid(164,8,MIRROR,[&](float u,float v){
    V p=radial(u*tau,j,v*53-31);V q=block.inverse(p);
    return Point(p,V(j,0,0),u*261,q.z);
   },true);
 }
 void strips(){
   float push=S(6,54,f);
   for(int j=-7;j<8;j++){
    float origin=62*j+18,d=origin<0?-1:1;
    s.grid(15,39,SHIELD,[&](float u,float v){
      float y=378-724*v,dx=(u-.5f)*68;
      float k=push*S(259,38,y)*S(221,47,abs(origin));
      float sway=7*sn(.064f*f+8*v+1.86f*j)+4*sn(.051f*f+j);
      float x=origin+dx+sway+189*d*k+sn(pi*k)*14*sn(5*v);
      float z=194+16*sn(j*1.6f+v*9+.07f*f)+9*sn(tau*u+.49f*j+v*7)+push*(153-92*abs(origin)/272)*S(301,58,y);
      z+=sn(pi*k)*(47+21*sn(22*v+f*.115f+4*j))+dx*sn(v*15+j+f*.053f)*.47f;
      return Point({x,y,z},V(j,0,0),u,v);
    });
   }
 }
 template<class Build>void layer(Build build){
   auto base=std::move(s.color);auto depths=std::move(s.z);
   s.verts.clear();s.tri.clear();s.LS=0;build();
   s.shoot([&](Surface a,int x,int y){
     int i=y/s.ss*s.w+x/s.ss;
     if(-s.cam.f.inverse(a.p).z*depths[i]>1)return base[i];
     V n=a.n,v=a.view,p=a.p;
     bool vinyl=a.mat==SHIELD;
     float u=vinyl?a.u*61:a.u,h=vinyl?a.v*723:a.v;
     float grain=fnoise(u*1.7f,h*1.4f),scratch=fbm(u*.61f,h*.026f);
     float edge=vinyl?S(.43f,.498f,abs(a.u-.5f)):S(61,41,sqrt(sq(u)+sq(h)))+.8f*S(115,124,abs(u))+.8f*S(68,78,h);
     float frost=vinyl?.15f*sat(.33f*scratch+.51f*grain):sat(.41f+.24f*fbm(u*.051f,h*.051f)+.13f*grain+.11f*scratch);
     float seed=fnoise(.272f*u+1.8f,.26f*h+.36f);
     float bubble=S(.71f,.92f,seed)*(.39f+.61f*S(0,1,sn(.26f*u+.47f*h)));
     float crack=vinyl?.34f*S(.84f,1.2f,scratch):g(sn(.061f*u+.041f*h+.46f*fnoise(.09f*u,.08f*h)),0,.027f);
     n=unit(n+V(.026f*scratch,.013f*grain,.014f*seed));
     float d=vinyl?16:31;
     V refr=sample(base,s.w,s.h,x/float(s.ss)+d*n.x*s.w/1024,y/float(s.ss)-d*n.y*s.w/1024);
     V r=reflect(v,n);
     float pink=g(r.x,.46f,.117f)+.49f*g(r.y,.41f,.064f)+.44f*g(r.x,-.68f,.051f);
     float cyan=g(r.x,-.41f,.121f)+.44f*g(r.y,-.18f,.047f);
     float scale=(vinyl?.073f:.255f)+.49f*edge+.55f*bubble+.31f*crack;
     V reflected=(magenta*pink+blue*cyan)*scale;
     reflected+=V(.21f,.51f,.91f)*(bubble+crack+.12f*frost+.061f*edge);
     if(a.mat==MIRROR){
       reflected+=(s.control?K*.1f:blue*.18f)*(.36f+.6f*sq(cs(h*.42f+u*.041f)));
       frost=.78f;
     }
     if(!vinyl&&a.mat==GLASS){
       float border=min(124-abs(u),min(75-h,130+h));
       float facets=.56f+.26f*sn(u*.71f+h*.036f)+.12f*scratch;
       reflected*=.45f+.55f*S(54,87,f);
       reflected+=V(.126f,.339f,.414f)*(.43f+frost)*(.77f+.41f*S(63,28,border));
       reflected+=V(.49f,1.15f,1.44f)*(S(8,0,border)*(.82f+.21f*scratch)+S(19,0,border)*facets);
       reflected+=V(.154f,.31f,.45f)*g(h+7*sn(.069f*u),-101,9)*sat(.71f+grain);
       reflected+=V(.19f,.35f,.42f)*g(u,-104,6.6f)*sat(.52f+scratch*.39f);
     }
     if(!s.control)reflected+=blue*(read*(.43f*g(p.y,scan,1.12f)+.088f*g(p.y,scan,9))*sat(.66f+scratch*.26f));
     float tr=vinyl?.89f-.21f*edge-.39f*frost:.23f-.19f*frost;
     return refr*V(.89f,.94f,.99f)*tr+reflected+V(.029f,.066f,.14f)*frost;
   },[&](int x,int y){return base[y*s.w+x];});
   for(int i=0;i<s.w*s.h;i++)s.z[i]=max(s.z[i],depths[i]);
 }
 void run(){
   V camera={-71+70*drive+11*sn(.058f*f),-28+41*drive,556+173*drive+43*exit};
   s.camera(camera,a.skull.p+V(-24,-13+21*drive,112),34+14*S(46,82,f));
   s.focus=len(camera-a.skull(-31,6,65));s.aperture=2.1f+8.2f*drive;s.keep=49;s.maxdisc=3.1f+6*drive;
   s.shadows(1060,{48,717,606},{0,0,-46},1.1f);
   s.key={.38f,.21f,.42f};s.sky={.063f,.074f,.131f};s.bounce={.047f,.021f,.057f};s.rim={.11f,.13f,.38f};
   s.bias=1.7f;s.falloff=.96f;s.ao=.63f;s.contrast=1.141f;s.bloom=.125f;s.grain=1.15f;s.exposure=.77f;
   if(s.control){s.key=K*1.11f;s.sky=K*.44f;s.bounce=K*.29f;s.rim=K*.17f;s.bloom=.018f;}
   room();courier();jaws();
   s.shoot([&](Surface a,int x,int y){return shade(a,x,y);},[&](int,int){return V(.021f,.039f,.091f);});
   layer([&]{slab();});layer([&]{strips();});
   s.focusPull();s.print();
 }
};
}
inline void checkpointShot(Lens&s){checkpoint::Zero(s).run();}
