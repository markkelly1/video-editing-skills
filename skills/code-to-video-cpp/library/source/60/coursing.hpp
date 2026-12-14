#pragma once
#include "musicHall.hpp"
namespace coursing{
// World millimetres. Braking is an integrated smoothstep; the same distance
// drives stride phase, fence parallax, drag of the pan and the catch.
float distance(float f){
 float t=lin(83,121,f);return 231.f*(min(f,83.f)+38*(t-cube(t)+.5f*high(t)));
}
struct Run{
 float f,x,p,run,gather,stride,brace,hold,nuzzle;
 V back,chest,skull,aim,cam;float tilt,mm;
 Run(float f):f(f){
  x=distance(f);p=x/2920+.69f;
  run=1-S(94,120,f);brace=S(103,121,f);hold=S(115,131,f);nuzzle=S(127,142,f);
  gather=cs(tau*(p-.33f));stride=.5f-.5f*gather;
  float y=36*cs(tau*(2*p+.425f))*run;
  back=V(-236+43*gather*run,518+y+47*run*cs(tau*(p+.93f))-61*brace+46*hold,-21);
  chest=V(235-38*gather*run,514+y-51*run*cs(tau*(p+.93f))-46*brace+73*hold,1);
  skull=V(465+42*stride*run-32*hold,655+27*run*sn(tau*p)+.29f*y-39*brace+92*hold,0);
  tilt=-.137f+.081f*sn(tau*p)*run+.33f*hold+.11f*nuzzle;
  float follow=S(86,124,f);
  aim=V(42+27*stride*run+317*follow,439+(skull.y-643)*.8f+24*follow,0);
  cam=aim+V(-289+f*4.42f,-222-36*run,2600-222*follow);
  mm=53.3f-9.1f*follow;
 }
 void camera(Lens& s,float jitter=0)const{
  s.camera(cam,aim,mm);
  s.cam.w2+=jitter;s.cam.h2+=sn(9*jitter)*.33f;
 }
};
// Each trouser leg lofts a continuous family of cross sections from waist
// to cuff. The two loaded paw pads sample the raised knee in this chart.
struct Breeches{
 Run t;
 float dip() const{return 9*S(123,127,t.f)-3*S(128,134,t.f);}
 V cloth(bool low,float station,float angle)const{
  struct Cut{V a,b;};
  static constexpr Cut kneel[]={
   {{754,360,-11},{957,360,108}},{{737,310,-2},{988,286,109}},
   {{699,241,19},{960,220,103}},{{653,178,38},{910,178,99}},
   {{628,111,54},{865,151,92}},{{637,51,64},{843,138,88}},
   {{671,15,68},{843,137,85}},{{728,5,70},{874,142,83}},
   {{818,7,71},{924,145,79}},{{906,12,72},{974,139,72}},
   {{986,17,72},{1021,131,67}},{{1056,21,72},{1058,129,66}}
  };
  static constexpr Cut high[]={
   {{895,372,-99},{885,171,99}},{{752,365,-95},{754,179,94}},
   {{612,372,-91},{607,196,91}},{{510,371,-89},{570,202,89}},
   {{439,364,-89},{545,203,86}},{{393,338,-91},{530,193,81}},
   {{371,294,-93},{519,170,78}},{{365,244,-95},{512,146,72}},
   {{373,196,-97},{508,122,68}},{{382,147,-99},{504,103,67}},
   {{384,113,-100},{501,84,62}},{{383,85,-101},{500,68,61}}
  };
  int j=int(station);
  auto at=[&](int n,bool b){
    Cut q=(low?kneel:high)[clamp(n,0,11)];
    return b?q.b:q.a;
  };
  auto sample=[&](bool b){return spline(at(j-1,b),at(j,b),at(j+1,b),at(j+2,b),station-j);};
  V a=sample(false),b=sample(true);
  V p=mix(a,b,.5f+.5f*sn(angle));
  p.z=a.z+b.z*cs(angle);
  p.x+=distance(126)-t.x;
  if(!low)p.y-=dip()*g(station,3.12f,2.42f);
  return p;
 }
 V seat(float d)const{return cloth(false,d>0?3.64f:2.23f,-1.571f+d*.39f);}
 float press(float d)const{return S(d>0?125:122,d>0?127:124,t.f);}
 void weave(Lens&s,bool low,V c){
   s.grid(38,81,FIBRE,[&](float u,float v){
    float a=(u-.5f)*tau;
    V p=cloth(low,11*v,a);
    float dye=.95f+.045f*sn(2.1f*a+8*v)+.13f*g(v,.79f,.21f);
    return Point(p,c*dye,a*87,v*786);
   },true);
   for(float d:{-.047f,.047f}){
     s.tube(52,5,THREAD,low?rgb(0x394458):rgb(0x262e39),[&](float u){return cloth(low,11*u,d)+Z*1.2f;},1.24f);
   }
   s.tube(37,7,FIBRE,c*.81f,[&](float u){return cloth(low,10.86f,u*tau);},3.16f);
   float dir=low?1:-1;
   V foot=V(low?1100:389,47,low?72:-101)+X*(distance(126)-t.x);
   auto upper=[&](float u,float v){
      float a=u*tau;
      float w=sqrt(S(0,.19f,v)*S(1,.77f,v));
      float heel=34+46*S(.74f,.26f,v);
      V p=foot+V(dir*(252*v-128),-23+heel*sn(a)*w,cs(a)*(64+9*sn(v*pi))*w);
      p.y=max(17.f,p.y);return p;
   };
   s.grid(27,26,CLOTH,[&](float u,float v){return Point(upper(u,v),rgb(0xf4e6cd),v*254,u*323);},true);
   s.egg(foot-Y*31,{129,17,69},rgb(0x937255),CLOTH,36,14);
   s.egg(foot+V(-44*dir,26,0),{69,32,58},rgb(0xede0ca),CLOTH,26,14);
   for(int j=0;j<4;j++){
     float x=.37f+j*.092f;
     s.tube(10,6,THREAD,rgb(0x205161),[&](float u){return upper(.061f+u*.331f,x+.021f*u)+Y*2;},3.1f);
   }
 }
};
struct Hound{
 Lens&s;Run t;
 V coat=rgb(0xb16430),patch=rgb(0xf8e1b7),nose=rgb(0x29191a),eye=rgb(0x754321);
 V vest=rgb(0x047a80),trim=rgb(0xf5d46a);
 Hound(Lens&s,float f):s(s),t(f){}
 V axis(float u){
   return mix(t.back,t.chest,u)+Y*((24+42*t.gather*t.run)*sn(pi*u));
 }
 void torso(){
  // Deep sternum and the pronounced tucked flank of a sighthound.
  auto rib=[&](float u,float a,float offset){
    float x=u*1.47f-.24f;V p=axis(x);
    float hip=g(x,.02f,.234f),lung=g(x,.8f,.31f);
    float w=(57+45*hip+48*lung)*sqrt(S(0,.144f,u)*S(1,.85f,u));
    float upper=102+27*hip+38*lung;
    float lower=85+39*hip+95*lung;
    float h=(sn(a)>0?upper:lower)*sqrt(S(0,.144f,u)*S(1,.85f,u));
    return p+V(0,(h+offset)*sn(a),(w+offset)*cs(a));
  };
  s.grid(35,61,DOG,[&](float u,float v){
    float a=tau*u;V p=rib(v,a,0);
    V c=mix(coat,patch,S(-.48f,-.94f,sn(a)));
    return Point(p,c,v*620,a*100);
  },true);
  s.grid(46,24,TEXTILE,[&](float u,float v){
   float a=tau*u;
   V p=rib(.385f+.41f*v+.019f*sn(a*2),a,5.5f+1.38f*sn(24*v+2*sn(a)));
   float stripe=S(.037f,.016f,abs(v-.08f))+.87f*S(.032f,.011f,abs(v-.91f));

   V c=mix(vest,trim,sat(stripe));
   return Point(p,c,a*90,v*258);
  },true);
  // Scapula visible outside the cut of the vest.
  for(float d:{-1.f,1.f}){
   V p=t.chest+V(-19,-2,d*66);
   s.egg(p,{66,115,48},coat,DOG,19,13,pose({},0,0,.28f));
  }
  V a=t.back-X*29+Y*14,b=a+V(-196,-36+61*sn(t.p*tau+.85f)*t.run,0);
  V c=b+V(-142,-117+71*sn(t.p*tau+.14f)*t.run,22);
  V end=c+V(-114,-86+132*sn(t.p*tau-.65f)*t.run,41+121*t.hold*sn(.52f*t.f));
  s.arc(a,b,c,end,[](float u){return 5.7f+21*sq(1-u);},coat,DOG,28,9);
  // Collar with piping. Neck profile is integrated into the lower jaw.
  V from=t.chest+V(-27,17,0),to=t.skull+V(-18,-22,0);
  auto neck=[&](float u){return cubic(from,from+V(89,107,0),to+V(-82,-54,0),to,u);};
  s.tube(27,23,DOG,patch,neck,[](float u){return 106-49*u+6*sn(u*6);});
  for(int j=0;j<3;j++)s.tube(7,21,j==0?CLOTH:METAL,j==0?vest:trim,[&](float u){return neck(j==0?.617f+u*.137f:.621f+.12f*(j-1)+u*.011f);},[&](float u){return 83-9*u+3*(j!=0);});
 }
 void face(){
  Local local(s,pose(t.skull,-.09f-.16f*t.hold,.014f,t.tilt));
  s.grid(36,43,DOG,[&](float u,float v){
   float a=tau*u,x=-104+326*v;
   float k=sqrt(S(0,.23f,v)*S(1,.92f,v));
   float h=(36+66*g(x,1,96))*k;
   float w=(35+48*g(x,4,81))*k;
   float y=-8+7*sn(pi*v)+h*sn(a)-19*S(.45f,.78f,v);
   V p={x,y,w*cs(a)};
   V c=mix(coat,patch,max(S(109,167,x),S(-.24f,-.81f,sn(a))));
   if(cs(a)>.25f)c=mix(c,rgb(0x754023),.66f*g(y,18,43)*g(x,42,48));
   return Point(p,c,x,a*71);
  },true);
  for(float d:{-1.f,1.f}){
   V g={47,17,d*69};
   s.egg(g,{24,18,8},nose,LASH,19,11,pose({},d*.36f,0,.09f));
   s.egg(g+V(4,1,4*d),{17,14,9},eye,IRIS,17,11,pose({},d*.36f));
   s.egg(g+V(7,.2f,d*11),{10,11,4},rgb(0x100e11),IRIS,13,8);
   s.egg(g+V(11,6,15*d),V(4.1f,3.8f,2.9f)*(1-S(131,134.6f,t.f)),K,GLINT,8,5);
   s.arc(g+V(-26,7,d*2),g+V(-12,26,d*7),g+V(8,23,d*6),g+V(27,7,d*2),[](float t){return 6*sn(pi*t);},coat,DOG,11,6);
   // Relaxed lids sweep over the cornea in response to the nuzzle.
   float settle=S(129,139,t.f);
   if(settle>.001f)for(int side:{1,-1}){
      auto lid=[&](float u,float k){
        float x=u*2-1,h=sqrt(pos(1-x*x));
        float y=side>0?mix(20.f,-4.f,settle):mix(-20.f,-4.f,settle);
        y=mix(y,side*25.f,k);
        float z=21.16f*sqrt(pos(1-sq(.92f*x)-sq(y*h/27)))+1.1f-13*k*k;
        return g+V(x*26,1.8f*x+y*h,d*(z-2*x));
      };
      s.grid(36,12,DOG,[&](float u,float v){
       return Point(lid(u,v),mix(rgb(0x77402b),coat,v),u*51,v*21);
      });
      s.tube(24,8,LASH,nose,[&](float u){return lid(u,0)+Z*d*.38f;},[&](float u){return 2.31f*S(129,133,t.f)*sqrt(pos(sn(pi*u)));});
   }
   // Folded rose ears flutter about their cartilaginous roots.
   s.grid(13,19,DOG,[&](float u,float v){
     float z=(2*u-1),flap=t.run*sn(tau*t.p*2.2f+1.71f*d)+.74f*t.hold;
     V p={-28-134*v,44+51*sn(pi*v)-31*v+v*v*33*flap,d*(46+34*sn(2.2f*v)+16*v*flap)};
     p.y+=z*(31+8*v)*sqrt(S(1,.4f,v));p.z+=16*sq(z)*d-8*d*sn(v*pi);
     return Point(p,mix(rgb(0x6b342a),coat,S(.61f,.91f,abs(z))),v*132,u*52);
   });
   for(int j=0;j<6;j++){
    float x=126+9*j,y=-23+7*sn(4*j);
    V p={x,y,d*(35+8*::g(x,114,38))};
    s.egg(p,{2.4f,2.4f,2},nose,HAIR,6,4);
    s.arc(p,p+V(9,0,6*d),p+V(21,-9,26*d),p+V(35,-16,39*d),.54f,patch,HAIR,6,3);
   }
  }
  s.egg({197,-8,0},{34,34,42},nose,LASH,24,12,pose({},0,0,-.41f));
  s.egg({211,-9,28},{12,9,7},rgb(0x100b0b),LASH,10,8);
  s.egg({198,14,30},{8,3,4},rgb(0xa48269),IRIS,10,5);
  float yawn=1-.49f*t.hold+.2f*sn(tau*t.p);
  s.grid(20,6,LASH,[&](float u,float v){
    float x=41+149*u;
    return Point({x,-31-v*(21+29*yawn)*sn(pi*u),47-9*u},rgb(0x331113),u,v);
  });
  s.arc({43,-45,4},{84,-56-45*yawn,11},{166,-72-24*yawn,9},{192,-48-15*yawn,5},[](float u){return 12+15*sn(pi*u);},patch,DOG,18,9);
  float pant=.58f+.42f*sn(tau*t.p);
  V tongue={72+21*sn(tau*t.p)+41*t.hold,-112-8*pant+78*t.hold,53};
  s.arc({92,-43,39},{115,-62,61},{97,-95+43*t.hold,58},tongue,[&](float u){return (11+5*sn(pi*u))*(1-.97f*S(.04f,.79f,t.hold));},rgb(0xd2595b),LIPS,17,8);
  s.egg(tongue,V(11,11,11)*(1-.97f*S(.04f,.79f,t.hold)),rgb(0xd2595b),LIPS,10,7);
 }
 V joint(V p,V q,float a,float b,float side){
  V d=unit(q-p);float L=clamp(len(q-p),1.f,a+b-.01f);
  float x=(a*a+L*L-b*b)/(2*L);
  return p+d*x+unit(V(-d.y,d.x,0))*side*sqrt(pos(a*a-x*x));
 }
 V pawPath(bool fore,float phase){
   // Stance subtracts the actual root travel. The planted toe has zero
   // world velocity until it leaves the track.
   float h=phase;
   V a=fore?V(465,24):V(2,24);
   V b=a-X*451;
   V toe;
   if(h<.15445f)toe=a-X*(2920*h);
   else if(fore){
    if(h<.48f)toe=cubic(b,b+V(-190,46),V(-212,218),V(58,256),lin(.15445f,.48f,h));
    else if(h<.8f)toe=cubic(V(58,256),V(339,267),V(687,339),V(753,314),lin(.48f,.8f,h));
    else toe=cubic(V(753,314),V(723,178),a+V(135,0),a,lin(.8f,1,h));
   }else{
    if(h<.33f)toe=cubic(b,b+V(-164,42),V(-748,184),V(-749,347),lin(.15445f,.33f,h));
    else if(h<.72f)toe=cubic(V(-749,347),V(-681,257),V(24,126),V(129,182),lin(.33f,.72f,h));
    else toe=cubic(V(129,182),V(244,159),a+V(231,0),a,lin(.72f,1,h));
   }
   return toe;
 }
 V foot(bool fore,float d){
  float phase=frac(t.p+(fore?0:.5f)+(d<0?.098f:0));
  V root=fore?t.chest:t.back;root.z+=d*(fore?66:52);
  V toe=pawPath(fore,phase);toe.z=root.z+7*d;
  V stand={(fore?283.f:-268.f)+d*61,24,root.z+d*19};
  toe=mix(toe,stand,1-t.run);
  if(fore){
     Breeches cloth{t};
     float flight=d>0?S(114.5f,126,t.f):S(112,123,t.f);
     V target=cloth.seat(d)+V(-22,20-3*cloth.press(d),0);
     // A steep lift clears the shin before the lower arc drops onto cloth.
     V apex=target+V(-97,128,19*d);
     toe=cubic(toe,toe+V(-66,288,0),apex,target,flight);
     if(getenv("PAW_TRACE"))fprintf(stderr,"f %.2f side %.0f seat %.1f %.1f toe %.1f %.1f pad separation %.2f\n",t.f,d,target.x,target.y,toe.x,toe.y,toe.y-target.y);
   }
   return toe;
 }
 void leg(bool fore,float d){
   V root=fore?t.chest:t.back;root.z+=d*(fore?66:52);
   V toe=foot(fore,d);
  float turn=fore?-1:1;
  V lift=fore?V(-.26f,1):V(-.61f,1);
  V ankle=toe+unit(mix(lift,unit(root-toe),t.run*.73f))*(fore?114:154);
  if(fore)ankle+=V(-8,-26,27*d)*t.hold;
  V knee=joint(root,ankle,fore?228:231,fore?213:225,turn);
  if(fore){
   float fold=d>0?S(114,120,t.f):S(112,117,t.f);
   float spring=d>0?window(114,119,122,129,t.f):.16f*window(113,116,118,121,t.f);
   V tuck=t.chest+V(12-8*d-33*spring,-96-25*d-41*spring,d*75);
   knee=mix(knee,tuck,fold);
   ankle=mix(ankle,toe+V(-64+21*spring,39+13*d-72*spring,d*15+31*spring),fold);
  }
  if(!fore)knee.y=min(knee.y,root.y-89);
  knee.x=mix(knee.x,root.x+(fore?-41:51),.26f*t.run);
  // Radius varies continuously through the hock, carpus and pastern.
  auto path=[&](float u){
   if(u<.38f)return spline(2*root-knee,root,knee,ankle,u/.38f);
   if(u<.75f)return spline(root,knee,ankle,toe,(u-.38f)/.37f);
   return spline(knee,ankle,toe,2*toe-ankle,(u-.75f)/.25f);
  };
  s.grid(17,32,DOG,[&](float u,float v){
    V p=path(v),d=unit(path(v+.01f)-path(v-.01f)),axis=unit(cross(Z,d));
    float r=16+(fore?38:65)*g(v,.071f,.273f)+11*g(v,.38f,.091f)+6*g(v,.747f,.052f);
    float a=tau*u;
    return Point(p+(axis*sn(a)+Z*.83f*cs(a))*r,mix(coat,patch,S(.648f,.76f,v)),v*540,a*32);
  },true);
  if(!fore)s.egg(root+V(-12,-41,d*4),{75,101,52},coat,DOG,20,14,pose({},0,0,.23f));
  float pressure=fore?Breeches{t}.press(d):0;
  s.egg(toe+X*10+Y*3,{38+3*pressure,24-3*pressure,24+3*pressure},patch,DOG,15,10);
  for(int k=-1;k<=1;k++){
    V tip=toe+V(35-5.f*abs(k),-6,13.f*k);
    s.egg(tip,{24+3*pressure,16-3*pressure,10+pressure},patch,DOG,11,7);
    s.egg(tip+V(20,-6,1),{6,5,4},nose,NAIL,8,5);
  }
 }
 void body(){torso();face();for(float d:{-1.f,1.f}){leg(true,d);leg(false,d);}}
};
struct CameraCar{
 Lens&s;Run mid;
 CameraCar(Lens&s):s(s),mid(s.f){}
 V timber=rgb(0x64442b),metal=rgb(0xabab95),red=rgb(0xde4129),wall=rgb(0x163f49);
 // Tailored track jacket. Round the olecranon on a short quadratic,
 // then stretch the wool over the outside while the inner folds compress.
 void sleeve(Lens& g,V shoulder,V elbow,V wrist,V cloth,float d,float load){
   V u=unit(elbow-shoulder),v=unit(wrist-elbow),bin=unit(cross(u,v));
   float bend=sat((1-dot(u,v))*.83f);
   V a=elbow-u*59,b=elbow+v*55;
   auto path=[&](float t){
     if(t<.385f)return cubic(shoulder,shoulder+u*43+Z*(d*12),a-u*64,a,t/.385f);
     if(t>.604f)return cubic(b,b+v*62,wrist-v*57+Y*6,wrist,(t-.604f)/.396f);
     float x=lin(.385f,.604f,t);
     return mix(mix(a,elbow,x),mix(elbow,b,x),x);
   };
   auto fabric=[&](float q,float t,float extra=0){
     V p=path(t),k=unit(path(t+.002f)-path(t-.002f));
     V inner=unit(cross(bin,k)),axis=cross(k,inner);
     float co=cs(q),si=sn(q);
     float cap=66*sqrt(S(-.111f,.076f,t)),upper=61-11*S(.21f,.47f,t);
     float fore=44+11*::g(t,.645f,.168f)-13*S(.758f,.94f,t);
     float r=mix(mix(cap,upper,S(.1f,.22f,t)),fore,S(.412f,.63f,t));
     float point=::g(t,.495f,.093f)*sat(-co);
     float inside=S(-.8f,.65f,co);
     float a1=t+.024f*sn(2*q)+.019f*cs(q+.5f)+.019f*load;
     float crease=(6*::g(a1,.404f,.022f)-8*::g(a1,.455f,.016f)+4*::g(a1,.491f,.017f)-7*::g(a1,.545f,.018f)+5*::g(a1,.575f,.016f));
     float forefold=sn(t*99+2.4f*cs(2*q+load))*(.77f+3.4f*::g(t,.826f,.077f));
     float rib=(1.75f*sn(4*q+t*7)+.73f*cs(q*6-t*4))*(.7f+::g(t,.648f,.211f));
     r+=point*11+crease*(.19f+.91f*inside)*bend+forefold+rib;
     return p+(inner*co+axis*(si*.933f))*(r+extra);
   };
   g.grid(45,83,CURTAIN,[&](float h,float t){
     float q=h*tau;
     float shadow=1-.21f*::g(t,.48f,.072f)*sat(cs(q)+.33f);
     V dye=cloth*(shadow*(1-.16f*::g(t,.094f,.014f)));
     return Point(fabric(q,t),dye,q*48,t*511);
   },true);
   // Cream braid turns with the sleeve. Pair the trim with an inset knit cuff.
   for(int j=0;j<2;j++){
     float q=pi*.63f*(bin.z>0?1.f:-1.f);
     g.grid(4,84,THREAD,[&](float u,float v){
       float a=q+.168f*j+(u-.5f)*(j?.073f:.129f);
       return Point(fabric(a,.032f+.873f*v,1.72f),rgb(0xecd7b1),u,v*548);
     });
   }
   g.tube(23,28,TAPE,rgb(0x7e241f),[&](float u){return wrist+v*(5-(1-u)*48);},[](float u){return 36+2.2f*sn(pi*u)+1.43f*sn(9*tau*u);});
   for(int j=0;j<2;j++){
      V c=wrist-v*(8+9*j);
      g.tube(3,31,THREAD,rgb(0xe8d2aa),[&](float u){return c+v*(4*u);},39.8f);
   }
 }
 void catcher(Lens&g,Run&t){
  float dx=distance(126)-t.x;if(dx>2110)return;
  V coat=rgb(0xa52b20),jean=rgb(0x2d3b4b);
  V root={dx+857+6*t.hold-8*t.nuzzle,286,-52};
  float catchDog=S(109,121,t.f),relief=S(117,132,t.f),dip=window(111,118,120,129,t.f);
  V shoulder=root+V(-98+8*t.hold-15*dip,401+20*t.hold-19*dip,0);
  V skull=shoulder+V(-71-29*relief+13*t.nuzzle,165-8*t.nuzzle-5*relief,31+41*t.hold);
  Actor a{g};a.fast=true;a.female=.62f;a.skin=rgb(0xe6a477);a.iris=rgb(0x54736a);
  a.skull=pose(skull,-.917f-.21f*relief,.52f+.12f*relief+.068f*t.nuzzle,.014f-.14f*catchDog);
  a.gaze=a.skull(-36+26*catchDog,-62-19*catchDog,391);
  a.cheeks=.34f;a.sad=.39f-.12f*relief;a.lips=rgb(0xbe6450);a.wide=.057f;
  a.smile=.41f+.49f*relief+.12f*dip;
  a.open=.18f+.13f*dip-.13f*relief;
  a.blink=.081f+.191f*catchDog+.728f*S(119,128,t.f);
  a.head();a.neck(shoulder);
  {
   Local local(g,a.skull);
   g.egg({0,36,-32},{81,81,78},a.hair,HAIR,21,11);
   g.egg({0,63,0},{81,56,86},wall,CLOTH,22,13);
   g.egg({0,44,64},{71,7,72},wall,CLOTH,27,10,pose({},0,-.067f));
   for(float side:{-1.f,1.f})g.arc({57*side,40,100},{59*side,46,47},{41*side,99,8},{0,116,2},1.34f,wall*1.56f,THREAD,15,5);
   g.egg({0,60,81},{15,14,5},rgb(0xefe2c9),TAPE,11,8);
   g.egg({0,-3,-114},{45,64,42},a.hair,HAIR,22,15);
   for(int j=0;j<41;j++){
     float q=j*2.39996f;
     V p={cs(q)*35,35+11*sn(q),-78+13*sn(q)};
     V end={cs(q)*29,-51+13*sn(q),-119+19*sn(q)};
     g.arc(p,p+V(cs(q)*23,31,-47),end+V(25*cs(q),21,-39),end,[&](float u){return 3.6f*sn(pi*u);},a.hair*(.61f+.76f*noise(j)),HAIR,11,5);
   }
  }
  Tailor w{g,a,shoulder};
  g.grid(51,46,CLOTH,[&](float u,float v){
    float a=tau*u;
    V q=cubic(root+Y*17,root+Y*169,shoulder+V(39,-129,0),shoulder,v);
    float tail=1-S(.025f,.43f,v),r=126+28*v+18*tail+8*::g(v,.026f,.021f)+3*sn(3*a+v*19)*sn(pi*v);
    return Point(q+V(r*cs(a),4*sn(3*a)*tail,(r+21*tail)*sn(a)),coat*(.76f+.24f*S(.024f,.07f,v)),u*964,v*421);
  },true);
  g.egg(shoulder,{159,102,128},coat,CLOTH,23,16);
  for(int j=0;j<3;j++){
    g.tube(41,11,CLOTH,coat*(.63f+.1f*j),[&](float u){
     float q=tau*u;
     return shoulder+V(6+(95-11*j)*cs(q),66+14.f*j+14*cs(q),(85-11*j)*sn(q));
    },12.f);
  }
  Breeches cloth{t};
  for(float d:{-1.f,1.f}){
    cloth.weave(g,d>0,jean);
    V start=shoulder+V(23,12,104*d);
    float take=S(109,120,t.f),rest=S(118,128,t.f);
    V elbow=start+V(-135-16*t.hold+33*dip,-188-59*take+34*rest-18*dip,d*(104+47*rest));
    V open=V(dx+332,423+32*d,206*d);
    V touch=t.chest+V(48-12*rest,5+34*d+11*rest,d*137);
    if(d<0){touch+=V(-16,48,-46);elbow.y+=61*take;}
    V hand=mix(open,touch,take);
    V cuff=hand+V(57,-12,3*d);
    sleeve(g,start,elbow,cuff,coat,d,rest);
    g.grid(32,31,HAND,[&](float u,float v){
      float a1=tau*u;
      float broad=::g(v,.71f,.32f),radius=sqrt(S(1,.82f,v));
      float w=radius*(26+16*broad),z=radius*(21+3*sq(cs(a1))+4*sn(v*pi));
      V p=mix(cuff+X*22,hand-X*48,v)+Y*(7*broad);
      p+=V(0,w*sn(a1),z*cs(a1)+d*(1+sn(v*3)));
      return Point(p,a.skin*(.93f+.07f*sn(pi*v)),u*162,v*126);
    },true);
    // Pads arrive from little finger to index. Each PIP joint leads its
    // distal joint into the changing curvature behind the shoulder blade.
    for(int j=0;j<4;j++){
      float u=(j-1.5f),h=u*18.3f;
      float grip=S(112+j*1.4f,121+1.48f*j,t.f);
      V root=hand+V(-24,h,3*d);
      V pip=root+V(-32+3*u*u,8+u*(4-3*grip),d*(4-5*grip));
      V dip=pip+V(-26+4*grip,-2+5*u*(1-grip),d*(-4-14*grip));
      V tip=dip+V(-24+16*grip,-2-7*grip,d*(-3-21*grip));
      ringFinger(g,tip,dip,pip,root,unit(V(-.19f,.19f,d)),9.8f-.51f*abs(u),a.skin,grip);
    }
    float grip=S(118,129,t.f);
    V base=hand+Y*17;
    V pip=base+V(-5,33,-5*d),dip=pip+V(-22,12,-14*grip*d);
    V tip=dip+V(-25+8*grip,1-14*grip,-22*grip*d);
    ringFinger(g,tip,dip,pip,base,unit(V(0,.71f,d)),12.1f,a.skin,grip);
  }
 }
 void stands(Lens& g){
  mid.camera(g);
  float offset=mid.x;
  for(int j=-3;j<=19;j++){
   float x=1800*j-offset;
   if(abs(x)>10200)continue;
   V c=j%3?wall:red;
   g.grid(29,10,LOGE,[&](float u,float v){
    V p={x+u*1801,136+694*v+23*sn(pi*u),-2280+71*sn(4*u*pi+3*v+1.6f*j)};
    return Point(p,c,u,v);
   });
   g.block({x+897,1456,-4360},{909,1010,112},rgb(0x123442),WALL);
   for(int j2=0;j2<16;j2++){
    float x2=x+j2*113.f;
    V p={x2,958+348*noise(j,j2,4),-3730-360*noise(j2,j)};
    V c=mix(rgb(0x102720),rgb(0x679346),noise(j,61,j2));
    g.egg(p,{203,453+211*noise(j,j2),274},c,WALL,12,10);
   }
   g.stick({x,26,-3051},{x,2130,-3051},14,metal,METAL,7);
   g.grid(16,5,CLOTH,[&](float u,float v){
    return Point({x+700*u,1930+(1-u)*246*(v-.5f)+62*sn(4*u+.41f*j),-3050+40*sn(7*u+.091f*mid.f)},j%2?red:rgb(0xf5b94b),u,v);
   });
   g.stick({x,0,-2150},{x,971,-2150},22,metal,METAL);
  }
  for(int k=-4;k<=3;k++)for(int j=0;j<3;j++)g.stick({1900.f*k,124.f+379*j,-2054},{1900.f*(k+1),124.f+379*j,-2054},23,metal,METAL);
  g.grid(34,29,WOOD,[&](float u,float v){return Point({(u-.5f)*13900,0,-4520+6250*v},rgb(0xd6aa68),0,0);});
  Hound h(g,mid.f);
  V feet[4]={h.foot(true,1),h.foot(false,1),h.foot(true,-1),h.foot(false,-1)};
  g.shoot([&](Surface a,int x,int y){
   if(a.mat==WOOD){
    float u=a.p.x+offset,v=a.p.z;
    float fine=fbm(u*.13f,v*.098f);
    float grain=.86f+.26f*fbm(u*.019f,v*.031f)+.081f*fnoise(.006f*u,.007f*v)+.121f*fine;
    float line=max(::g(v+.97f*fine,821,19),::g(v+1.31f*fine,-661,21));
    a.c=mix(a.c,rgb(0xfaf2e8),line)*grain;
    return albedo(a.c);
   }
   if(a.mat==LOGE){
     float d=abs(a.u-.41f*a.v-.13f);
     float stripe=window(.175f,.183f,.257f,.264f,d);
     a.c=mix(a.c,rgb(0xf8ecd5),max(stripe,S(.911f,.92f,a.v)));
   }
   if(a.mat==WALL)a.c*=.76f+.32f*fbm((a.p.x+offset)*.022f,a.p.y*.016f);
   V c=albedo(a.c)*(.42f+.91f*sat(dot(a.n,unit(V(.35f,.83f,1.1f)))));
   return c+V(.035f,.038f,.045f);
  },[&](int x,int y){return V(.56f,.69f,.82f);});
  g.focus=2610;g.keep=41;g.aperture=11;g.maxdisc=9;
  g.focusPull();
  // Integrate background radiance using the measured travel across one
  // exposure. Inverse depth gives distinct displacement on track and stands.
  vector<V> row(g.w+1);vector<float>w(g.w+1);
  float speed=distance(mid.f+.35f)-distance(mid.f-.35f);
  for(int y=0;y<g.h;y++){
    std::fill(row.begin(),row.end(),V());std::fill(w.begin(),w.end(),0.f);
    for(int x=0;x<g.w;x++){
      int i=y*g.w+x;
      float z=g.z[i];
      int radius=int(.62f*speed*g.cam.lens/g.ss*max(z,.000167f)*(g.control?0:1)+.7f);
      int a=max(0,x-radius),b=min(g.w,x+radius+1);
      float weight=1.f/(radius*2+1);
      V c=g.color[i]*weight;
      row[a]+=c;row[b]-=c;w[a]+=weight;w[b]-=weight;
    }
    V sum;float total=0;
    for(int x=0;x<g.w;x++){
      int i=y*g.w+x;
      float z=g.z[i];sum+=row[x];total+=w[x];
      g.color[i]=sum/max(.0001f,total);
      // Shadows move with the runner, not with distant rails.
      if(z>0&&y>g.h*.61f){
        V p=g.cam.f(V((x+.5f-g.cam.w2)/g.cam.lens,(g.cam.h2-y-.5f)/g.cam.lens,-1)/z);
        if(abs(p.y)<3){
         float dx=distance(126)-mid.x;
         float shade=(1-.68f*::g(p.x,59,587)*::g(p.z,-101,217))*(1-.81f*::g(p.x,dx+762,432)*::g(p.z,-47,243));
         for(auto f:feet){
           float r=38+.32f*f.y;
           shade*=1-.94f*::g(f.y,17,125)*::g(p.x,f.x+24,r*1.69f)*::g(p.z,f.z,r);
         }
         shade*=1-.75f*::g(p.x,dx+735,131)*::g(p.z,62,91);
         g.color[i]*=shade;
        }
      }
    }
  }
 }
 V render(Surface a,Run&t){
   if(a.mat==GLINT)return V(2.3f,2.1f,1.72f);
   V n=a.n,v=a.view,p=a.p;
   float shadow=.81f+.19f*sat((p.y-75)/470);
   if(p.z<0&&a.mat==DOG)shadow*=.67f;
   if(a.mat==CLOTH&&p.y<315)shadow*=.71f+.29f*sat((355-p.z)/365);
   if(a.mat==DOG||a.mat==TEXTILE)shadow*=1-.57f*S(112,121,t.f)*g(p.x,224,123)*g(p.y,t.chest.y+38,59)*g(p.z,89,55);
   if(a.mat==FIBRE){
      a.c*=1+.057f*fnoise(a.u*.76f,a.v*.89f);
      shadow*=.84f+.16f*sat(p.y/350);
      if(p.y>265&&p.z<0){
        Breeches cloth{t};
        for(float d:{-1.f,1.f}){
          V q=cloth.seat(d);
          shadow*=1-.89f*cloth.press(d)*g(p.x,q.x,62)*g(p.z,q.z,57)*g(p.y,q.y,49);
        }
      }
   }
   if(a.mat==DOG){
    float down=fnoise(a.u*.41f,a.v*.76f);
    float broad=fbm(a.u*.027f,a.v*.043f);
    a.c*=1+.062f*down+.065f*broad;
    if(a.c.y<174)a.c*=1-.24f*S(.41f,.82f,broad);
    n=unit(n+V(down,-down,broad)*.036f);
   }
   if(a.mat==CLOTH||a.mat==CURTAIN||a.mat==TEXTILE||a.mat==TAPE){
    if(a.mat==TEXTILE){
     float x=a.v/258-.49f,y=sn(a.u/90-.16f);
     float disk=S(.268f,.242f,sqrt(sq(x)+sq(y*.67f)));
     a.c=mix(a.c,rgb(0xffdf84),disk);
    }
    a.c*=1+.083f*fnoise(.72f*a.u,.73f*a.v);
    if(a.mat==CURTAIN)a.c*=1+.053f*sn(1.13f*a.u-.66f*a.v);
   }
   if(a.mat==EYE){a.c*=.86f;a.u*=.81f;a.v*=.83f;return eyeLight(a,rgb(0x214542),V(1.18f,.92f,.81f),unit(V(-1,1,1)),K*.22f,1,.23f);}
   V sun=unit(V(-.54f,.84f,-.36f)),dir=unit(V(.76f,.47f,.67f));
   float fres=high(1-sat(dot(n,v))),key=sat(dot(n,sun));
   float spec=p32(sat(dot(n,unit(v+dir))));
   V light=V(.27f,.23f,.21f)+V(.17f,.22f,.33f)*sat(.4f+n.y*.6f)+V(1.18f,.83f,.56f)*sat(dot(n,dir))*.71f+V(1.47f,1.05f,.68f)*key;
   bool fabric=a.mat==CLOTH||a.mat==CURTAIN||a.mat==FIBRE||a.mat==TAPE;
   if(fabric)light=light*(.71f+.088f*key)+V(.24f,.19f,.16f);
   return albedo(a.c)*light*shadow+V(1,.81f,.56f)*((fabric?.24f:.46f)*key*fres+spec*(a.mat==IRIS?.41f:(fabric?.017f:.054f)));
 }
 void gate(){
  // Near wire is the union of two crossing families of round, woven rods.
  // Integrate each moving cylinder's chord over the same shutter interval.
  float edge=distance(81)-mid.x+67*S(64,81,mid.f),speed=distance(mid.f+.35f)-distance(mid.f-.35f);
  if(edge< -1100)return;
  float z=1370;
  float span=s.control?0.f:speed*.231f;
  float dx=mid.cam.z-z;
  V origin=s.cam.f.p;
  auto covered=[](float s,float radius,float period){
    float t=s/period;float p=frac(t)*period;
    return floorf(t)*2*radius+min(p,2*radius);
  };
  for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
   V ray=s.cam.f.dir(V((x+.5f-s.w*.5f)*s.ss/s.cam.lens,-(y+.5f-s.h*.5f)*s.ss/s.cam.lens,-1));
   V p=origin-ray*(dx/ray.z);
   if(p.x>edge+span+19)continue;
   float mask=1;
   for(int sign:{-1,1}){
     float q=p.x+mid.x+sign*p.y*.91f,h=max(.76f,span),r=9.31f;
     float fraction=(covered(q+r+h,r,189)-covered(q+r-h,r,189))/(2*h);
     mask*=1-sat(fraction);
   }
   float frame=1-S(11,13+span,abs(p.x-edge));
   float alpha=(1-mask)*S(edge+span+1,edge-span-1,p.x)+frame*min(1.f,28/(span+1));
   int i=y*s.w+x;
   s.color[i]=mix(s.color[i],V(.009f,.012f,.016f),sat(alpha*1.62f)*.96f);
  }
 }
 void run(){
  mid.camera(s);Lens background(s.w,s.h,1,s.f,'c');
  stands(background);
  int count=s.control?1:(mid.f<111?13:3);
  s.color.assign(s.w*s.h,{});
  for(int j=0;j<count;j++){
   float u=(j+.5f)/count-.5f;
   Run t(mid.f+(s.control?0:.398f*u));
   Lens g(s.w,s.h,(s.control||mid.f>=111)?2:1,s.f,'c');t.camera(g,u*1.21f);
   Hound h(g,t.f);h.body();catcher(g,t);
   g.shoot([&](Surface a,int x,int y){
     V c=render(a,t);
     if(t.f>104)c*=mix(1.f,g.obscurance(a.p,a.n,x,y),S(104,112,t.f));
     return c;},[&](int x,int y){return background.color[y*s.w+x];});
   for(int i=0;i<s.w*s.h;i++)s.color[i]+=g.color[i]/float(count);
  }
  gate();s.grain=1.16f;s.exposure=.97f;s.contrast=1.088f;s.bloom=.07f;s.falloff=.73f;s.print();
 }
};
}
inline void coursingShot(Lens&s){coursing::CameraCar(s).run();}
