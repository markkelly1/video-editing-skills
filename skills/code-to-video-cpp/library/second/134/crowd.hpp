#pragma once
#include "airport.hpp"
#include "footfall.hpp"
namespace Terminal {
inline Basis actorFrame(V p,V forward){return {p,unit(cross(Y,forward)),Y,unit(forward)};}
inline V limitLength(V p,float maximum){return p*min(1.f,maximum/max(len(p),.00001f));}
struct Crowd:Architecture{
 Crowd(float frame):Architecture(frame){}
 // Grip and load share one point. After braking the shell rocks over its wheels.
 void suitcase(const Route&r,float sec,float run,float n,V grip,V direction,int side,Ink shell){
  float lag=r.hero?mix(.156f,.064f,ease(4.62f,5.29f,sec)):.105f;
  V along=unit(direction*.321f+r.forward(sec-lag)*.679f);
  float brake=r.hero?(.089f*gauss((sec-2.536f)*12.f)-.059f*sn(pos(sec-2.545f)*31.f)*expf(-pos(sec-2.545f)*8.f)):0;
  float roll=.21f+run*.272f+.089f*sat(len(r.pos(sec).v)*.45f)+brake+sn(n*pi+.175f)*.029f;
  if(r.hero)roll-=pulse(sec,2.316f,2.666f,2.875f,3.241f)*.17f;
  Basis b=actorFrame(grip,along).pitch(roll);
  float h=(grip.y-.059f)/cs(roll);
  b.p=grip-b.y*h;
  float width=r.hero?.389f:.349f,apex=r.hero?.678f:.581f;
  Ink trim(0x171c20,matt);
  for(int k:{-1,1}){
   disc(b.at(k*width*.407f,0,0),b.x,.059f,.072f,ink,11);
   disc(b.at(k*width*.509f,0,0),b.x,.031f,.008f,alu,9);
   rod(b.at(k*.074f,apex-.04f,.0f),b.at(k*.074f,h,.0f),.013f,brushed,7);
  }
  rod(grip-b.x*.104f,grip+b.x*.104f,.024f,trim,7);
  rounded(b.shift({0,(apex+.051f)*.5f,.025f}),{width,apex-.046f,.251f},.044f,shell,2);
  for(int k:{-1,1}){
   box(b,{width*.499f*k,apex*.54f,.022f},{.015f,apex-.122f,.021f},trim);
   box(b,{width*.347f*k,apex+.005f,.02f},{.039f,.012f,.156f},brushed);
  }
  for(int k=-2;k<=2;k++)
   box(b,{k*.055f,apex*.532f,-.106f},{.014f,apex-.136f,.018f},shell*.76f);
  if(r.hero){
   rounded(b.shift({0,apex*.666f,.025f}),{width+.023f,.069f,.272f},.015f,snow,1);
   box(b,{.127f,apex*.692f,-.119f},{.054f,.076f,.015f},ruby);
   box(b,{-.066f,apex+.011f,.049f},{.116f,.02f,.063f},snow);
  }else{
   box(b,{0,apex+.014f,.079f},{.103f,.026f,.067f},trim);
  }
 }
 struct Step{
  V ankle,sole,forward;
  float pitch,grounded;
 };
 Step place(const Route &r,float n,int side,float run,float sec) const{
  float u=(n-(side>0?1.f:0.f))*.5f;
  float beat=floorf(u)*2+(side>0?1.f:0.f);
  float near=2*fract(u);
  float a=mix(.507f,.281f,run),b=mix(.46f,.271f,run);
  float left=r.planted(beat),right=r.planted(beat+2);
  auto support=[&](float t){
    V f=r.forward(t);
    return r.pos(t).p+cross(Y,f)*(side*.095f*r.size);
  };
  float s=step(a,2-b,near),swing=curve(s);
  V p=mix(support(left),support(right),swing);
  V fd=unit(mix(r.forward(left),r.forward(right),swing));
  float pitch=mix(.38f,1.049f,run)*pulse(near,.288f*a,a+.23f,a+.361f,1.691f-b*.56f)
       -.18f*pulse(near,1.434f,1.84f-b*.611f,1.95f-b*.42f,2.f);
  float clear=pos(sn(s*pi))*(.105f+run*.268f)*(1.12f-.48f*s);
  p+=Y*r.size*(.052f+clear+pos(sn(pitch))*.154f+pos(-sn(pitch))*.059f);
  V ankle=p+Y*.039f*r.size;
  return {ankle,p,fd,pitch,1-saturate(V(clear*13)).x};
 }
 void leg(const Route&r,Step step,V hip,V f,Ink pants,Ink shoe,float run){
  float q=r.size;
  V bend=unit(f+step.forward);
  V knee=hinge(hip,step.ankle,.458f*q,.451f*q,bend);
  auto calf=[&](V a,V b,float ra,float rb){
   Basis k=along(a,b,bend);
   float h=len(b-a);
   loft(k,{{-.028f*q,ra*.71f*q,ra*.757f*q},{.03f*q,ra*q,ra*q},
    {h*.337f,ra*.986f*q,ra*1.009f*q},{h*.801f,rb*1.057f*q,rb*1.033f*q},{h+.005f*q,rb*q,rb*q}},pants,8);
  };
  calf(hip,knee,.104f,.077f);calf(knee,step.ankle,.081f,.053f);
  ball(knee,{.077f*q,.078f*q,.078f*q},pants,7,4);
  Basis foot=actorFrame(step.sole,step.forward).pitch(step.pitch);
  globe(foot,{0,0,.052f*q},{.058f*q,.052f*q,.139f*q},shoe,9,5);
  globe(foot,{0,-.024f*q,.048f*q},{.060f*q,.022f*q,.136f*q},ink,8,4);
 }
 void passenger(const Route&r){
  float sec=t/24.f;
  Curve c=r.pos(sec);
  if(c.p.z < -8.54f||c.p.z > 12)return;
  float speed=len(c.v),run=ease(1.97f,3.967f,speed),n=r.walk(sec),q=r.size;
  int id=r.id;
  bool lead=r.hero;
  unsigned coats[]={0x22303a,0x485665,0x0f171f,0x999992,0x61707c,0x313438,0x26282e,0x434d56,0x87949c,0x34383b,0x12191d};
  unsigned heads[]={0x251e19,0x332618,0xa87b48,0x514239,0x14171c,0x292524,0xd0c6b4};
  unsigned skins[]={0xba8263,0xe1ab8d,0xab704e,0xdfab84,0x8a563c,0xe6b798};
  Ink jacket=lead?Ink(0xff1c18,cloth):Ink(coats[(id*5+2)%11],cloth);
  Ink trousers(lead?0x151b20:(id%4==0?0x42454c:0x232933),cloth);
  Ink scalp(lead?0x211b1b:heads[(id+4)%7],hair);
  Ink skin(lead?0xe6a784:skins[(id*5+3)%6],bronze);
  Ink collar=(lead||id%3==2)?snow:Ink(0x202327,cloth);
  Ink shoe(id%5==0&&!lead?0xced1ca:0x161a20,matt);
  bool longcoat=lead||id%3==0;
  int rollbag=(lead||id==1||id==8||id==5||id==19||id==20)?1:(id==16||id==10?-1:0);
  bool pack=!lead&&rollbag==0&&(id%5<3);
  float stride=sn(pi*n),contact=cs(tau*n);
  float stop=lead?gauss((sec-2.565f)*9.56f):0;
  float tuck=lead?gauss((sec-2.916f)*7.94f):0;
  float drive=lead?pulse(sec,3.014f,3.279f,3.602f,4.688f):0;
  float lift=lead?pulse(sec,4.095f,4.345f,4.799f,5.009f):0;
  V forward=r.forward(sec);
  Basis body=actorFrame(c.p,forward);
  Step a=place(r,n,-1,run,sec),b=place(r,n,1,run,sec);
  float sway=-.037f*cs(pi*n)*(1-.68f*run);
  float height=.894f+(.019f-.073f*run)*contact-.052f*stop-.071f*tuck;
  float width=.099f;
  // Keep the shanks in reach through the sharpest bank.
  for(int s:{-1,1}){
    V ankle=s<0?a.ankle:b.ankle;
    V d=body.at(q*(sway+s*width),0,0)-ankle;
    height=min(height,(ankle.y+sqrtf(pos(sq(.905f*q)-sq(d.x)-sq(d.z))))/q);
  }
  for(int s:{-1,1})leg(r,s<0?a:b,body.at(q*(sway+width*s),height*q,0),forward,trousers,shoe,run);
  float lean=.084f+.27f*run+.134f*drive+.132f*stop+.194f*tuck;
  float turn=dot(r.forward(sec+.124f),body.x);
  Basis trunk=body.shift({q*sway,q*height,0}).yaw(-.132f*stride+.193f*turn).roll(.063f*cs(n*pi)-.156f*turn).pitch(lean);
  float hem=longcoat?-.053f:-.048f;
  auto tailored=[&](Basis b,vector<Row> rows,Ink fabric,int sides=12){
   for(auto &u:rows){u.h*=q;u.x*=q;u.z*=q;u.d*=q;u.l*=q;}
   loft(b,rows,fabric,sides,.841f);
  };
  tailored(trunk,{{hem,.202f,.166f,-.057f*run},{-.024f,.191f,.147f},{.131f,.171f,.131f},
                 {.362f,.204f,.147f,.014f},{.469f,.223f,.122f},{.509f,.171f,.093f},{.551f,.079f,.079f}},jacket,14);
  if(longcoat){
    // The front opens for the running knee. Two back panels split at a vent
    // and swing independently, with the belt attached to the waist.
    for(int s:{-1,1}){
      mesh(10,5,[&](float u,float v){
       float a=u*(2.283f-run*.227f)+v*.052f;
       float flare=v*(.025f+run*.072f+stride*s*.021f);
       float x=s*sn(a)*(.201f+flare*.29f);
       float z=-cs(a)*(.160f+flare*.43f)-flare*.57f;
       return trunk.at(x*q,(.027f-v*(.253f-.153f*ease(.41f,1.f,u)))*q,z*q);
      },jacket,true);
    }
    tailored(trunk,{{.117f,.182f,.143f},{.165f,.183f,.143f}},jacket*.79f,12);
    for(int s:{-1,1})rod(trunk.at(s*.134f*q,.369f*q,.132f*q),trunk.at(s*.037f*q,.201f*q,.132f*q),.017f,jacket*.742f,6);
  }
  if(pack){
    rounded(trunk.shift({0,.262f*q,-.168f*q}),{.335f*q,.434f*q,.218f*q},.079f,dark,2);
    rounded(trunk.shift({0,.238f*q,-.256f*q}),{.244f*q,.205f*q,.088f*q},.037f,steel,1);
    for(int s:{-1,1})wire({trunk.at(s*.114f*q,.189f*q,-.201f*q),trunk.at(s*.136f*q,.512f*q,-.082f*q),trunk.at(s*.174f*q,.389f*q,.109f*q)},.029f,ink,6,5);
  }
  V neck=trunk.at(0,.541f*q,.023f*q);
  V look=r.forward(sec+.102f);
  float glance=0;
  if(lead){
   float notice=pulse(sec,2.166f,2.467f,2.62f,2.915f);
   look=unit(mix(look,unit(at(.03f,-3.41f)-c.p),notice));
   glance=.419f*notice;
  }else if(r.group==1){
    float when=r.points[1].t;
    float notice=pulse(sec,when-.805f,when-.482f,when-.377f,when+.058f);
    look=unit(mix(look,unit(at(0,-3.41f)-c.p),notice*.72f));
    glance=notice*.279f;
  }
  Basis head=actorFrame(neck,look).pitch(.111f+.194f*run-glance-.064f*contact);
  globe(head,{0,.046f*q,0},{.087f*q,.113f*q,.076f*q},skin,9,5);
  tailored(head,{{-.042f,.118f,.109f},{-.017f,.139f,.133f},{.02f,.129f,.114f}},collar,12);
  globe(head,{0,.155f*q,.037f*q},{.108f*q,.139f*q,.126f*q},skin,12,8);
  globe(head,{0,.141f*q,.153f*q},{.025f*q,.028f*q,.027f*q},skin,7,5);
  // A lowered brow and a real jaw turn into the changing direction.
  if(lead){
    globe(head,{0,.094f*q,.077f*q},{.088f,.068f,.069f},skin,11,7);
    for(int k:{-1,1}){
      globe(head,{k*.047f,.17f,.152f},{.0105f,.013f,.008f},ink,8,5);
      rod(head.at(k*.031f,.192f,.156f),head.at(k*.073f,.193f,.127f),.005f,scalp,6);
    }
    rod(head.at(-.021f,.101f,.145f),head.at(.021f,.101f,.145f),.004f,redEdge,7);
  }
  for(int s:{-1,1})globe(head,{s*.103f*q,.147f*q,.04f*q},{.019f*q,.033f*q,.024f*q},skin,7,4);
  tailored(head,{{id%4==1?.054f:.083f,.081f,.081f,-.018f},{.147f,.111f,.097f,-.004f},
       {.203f,.119f,.145f,.023f},{.273f,.096f,.114f,.023f},{.303f,.044f,.061f,.016f}},scalp,12);
  if(lead||id%4==1){
   globe(head,{0,.154f*q,-.102f*q},{.083f*q,.081f*q,.071f*q},scalp,10,7);
   if(lead){
    V p=trunk.at(-.043f,.553f,-.090f),d=unit(mix(-forward,-r.forward(sec-.196f),.5f));
    V e=p+d*(.138f+.326f*run)-Y*(.138f+.071f*sn(n*pi)+.187f*(1-run))+body.x*.064f*cs(n*pi);
    V p1=p+d*.107f+Y*.031f;
    V p2=e-d*.123f+Y*.059f;
    for(int i=0;i<10;i++){
     float u=i*.10f,v=u+.10f;
     V a=bez(p,p1,p2,e,u),b=bez(p,p1,p2,e,v);
     beam(a,b,.104f-.022f*u,.028f,snow,cross(body.x,b-a));
    }
   }
  }else if(id%6==3){
   disc(head.at(0,.233f*q,.02f),head.y,.175f,.034f,jacket,22);
   disc(head.at(0,.282f*q,.02f),head.y,.117f,.085f,jacket,16);
  }
  for(int s:{-1,1}){
   V shoulder=trunk.at(s*.197f*q,.435f*q,0);
   float arm=-.36f-s*stride*(.456f+.432f*run);
   float elbowAngle=.556f+.752f*run+.093f*sn(n*pi-.11f);
   V elbow=shoulder+(forward*sn(arm)-Y*cs(arm)+body.x*(s*.18f))*(.306f*q);
   V wrist=elbow+(forward*sn(arm+elbowAngle)-Y*cs(arm+elbowAngle)-body.x*(s*.086f))*(.281f*q);
   if(lead&&s!=rollbag){
     // The pumping hand clears the flared coat on the backswing.
     V out=body.x*(s*.136f*ease(-.03f,-.296f,dot(wrist-shoulder,forward)));
     wrist=shoulder+limitLength(wrist+out-shoulder,.601f*q);
     elbow=hinge(shoulder,wrist,.312f*q,.298f*q,body.x*(.316f*s)-forward);
   }
   if(s==rollbag){
    float low=lead?pulse(sec,2.335f,2.571f,2.921f,3.168f):0;
    V goal=body.at(s*(.33f+(lead?.112f*pulse(sec,2.411f,2.900f,4.567f,5.078f)-.038f*ease(4.68f,5.22f,sec):0.f))*q,(.866f+.059f*run-.063f*low)*q,(-.165f-.109f*run+.047f*stride)*q);
    wrist=shoulder+limitLength(goal-shoulder,.607f*q);
    elbow=hinge(shoulder,wrist,.319f*q,.297f*q,body.x*(s*.462f)-forward);
    Ink shell(lead?0x1b2027:id%3==1?0x717e85:0x42474e,graphite);
    suitcase(r,sec,run,n,wrist,forward,s,shell);
   }else if(lead&&s<0&&lift>0){
     V ahead=unit(at(5.35f,-4.427f)-c.p);
     V wave=shoulder+ahead*.376f+Y*(.411f+.055f*sn(t*.889f))+body.x*(s*.168f);
     wrist=mix(wrist,wave,lift);
     elbow=hinge(shoulder,wrist,.314f*q,.292f*q,body.x*s-Y*.474f);
   }
   ball(shoulder,V(.086f*q),jacket,8,5);
   tube(shoulder,elbow,.088f*q,.067f*q,jacket,9);
   ball(elbow,V(.068f*q),jacket,8,5);
   tube(elbow,wrist,.074f*q,.048f*q,jacket,9);
   V h=unit(wrist-elbow);
   disc(wrist-h*.028f,h,.054f*q,.034f*q,jacket*.78f,8);
   if(s==rollbag){
    float lag=lead?mix(.156f,.064f,ease(4.62f,5.29f,sec)):.105f;
    V back=unit(forward*.321f+r.forward(sec-lag)*.679f),width=unit(cross(Y,back));
    oval(wrist+Y*.032f,width*.054f,Y*.027f,back*.049f,skin,9,5);
    for(int i=0;i<4;i++){
      V p=wrist+width*(.022f*(i-1.5f));
      rod(p+Y*.028f+back*.033f,p-Y*.022f+back*.028f,.0106f,skin,6);
      rod(p-Y*.022f+back*.028f,p-Y*.032f-back*.006f,.0104f,skin,6);
    }
    rod(wrist+width*s*.039f+Y*.032f,wrist-back*.032f-Y*.009f,.015f,skin,7);
   }else{
    V row=unit(cross(h,body.z));
    if(len2(row)<.89f)row=unit(cross(h,body.y));
    V basis=unit(cross(h,row));
    oval(wrist+h*.043f,row*.044f,h*.056f,basis*.037f,skin,8,5);
    if(lead){
     for(int i=0;i<4;i++){
       V p=wrist+h*.071f+row*((i-1.5f)*.017f);
       V q=p+(h+row*((i-1.5f)*lift*.129f))*(.024f+lift*(i==0?.025f:.042f))-basis*(1-lift)*.028f;
       rod(p,q,.009f,skin,6);
     }
     rod(wrist+row*.026f+h*.018f,wrist+row*.049f+h*.069f-basis*.012f,.015f,skin,7);
    }
   }
  }
 }
 void people(){static const auto traffic=routes();for(auto &r:traffic)passenger(r);}
};
}
