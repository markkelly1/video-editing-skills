#pragma once
#include "cast.hpp"
namespace chorus{
using namespace cast;
constexpr V gold=rgb(0xeaa657),brass=rgb(0xb86529),black=rgb(0x151526),ivory=rgb(0xffead1),red=rgb(0xdf1935),lit(416,300,168);
inline void ring(Film&s,float r,float y,float width,V col,Material m,int n=180){
 s.grid(n,1,m,col,tau*r,width,[&](float u,float v){
   return V(sn(tau*u)*(r+(v-.5f)*width),y,cs(tau*u)*(r+(v-.5f)*width));
 },true);
}
inline void score(Film&s,Frame q,float open,float turn,V cloth,V skin,bool main=false){
 // +Z on the near edge of the score, +X across the spread.
 float spread=main?235:354,depth=main?327:440;
 auto leaf=[&](float d,float u,float v,float angle){
   float a=(1-angle)*1.422f+.075f;
   return V(d*u*spread*cs(a),u*spread*sn(a)+sn(pi*u)*(main?15:30),depth*(v-.5f));
 };
 {
  Local book(s,q);
  for(float d:{-1.f,1.f}){
   s.grid(main?19:4,3,CLOTH,black,spread,depth,[&](float u,float v){return leaf(d,u,v,open);});
   s.grid(main?23:5,3,CREAM,[&](float u,float v){
    V b=leaf(d,.018f+.95f*u,.029f+.942f*v,open);
    V c=ivory*(.78f+.22f*S(.01f,.19f,u));
    return Point(b+V(-d*4*(1-open),6,0),c,u,v);
   });
   if(main)for(int h=0;h<3;h++){
    s.thread([&](float f){return leaf(d,1.f-.012f*h,f,open)+Y*h;},h?1.1f:3.4f,h?gold:brass,METAL,18,5);
   }
   V b=leaf(d,1,.57f,open);
   float a=(1-open)*1.422f+.075f;
   V out(d*cs(a),sn(a),0),normal(-d*sn(a),cs(a),0);
   if(main){
    s.egg(b+out*13-normal*35,{35,29,44},skin,CLOTH,16,9);
    for(int k=0;k<4;k++){
     V centre=b+Z*(k*17-27);
     s.thread([&](float u){return centre+out*(29-63*u)-normal*(32-18*sn(pi*u));},[&](float u){return 9-3*u;},skin,CLOTH,11,7);
    }
    s.thread([&](float u){return cubic(b+out*18-normal*31+Z*25,b+out*51+normal*13+Z*21,b-out*9+normal*21+Z*10,b-out*34+normal*13-Z*3,u);},[&](float u){return 14-5*u;},skin,CLOTH,16,8);
    s.egg(b-out*34+normal*13-Z*3,{9,9,9},skin,CLOTH,8,5);
   }else s.egg(b+out*10-normal*16,{28,24,33},skin,FACE,7,4);
  }
  if(turn>.001f&&turn<.999f){
   s.grid(main?33:8,main?17:4,CREAM,[&](float u,float v){
     float a=.136f+turn*2.82f+sn(pi*turn)*(.5f*u-.26f*v);
     V p(cs(a)*u*spread*.94f,15+sn(a)*u*spread*.94f+21*sn(pi*u),depth*(v-.5f)*.91f+22*sn(pi*turn)*u);
     return Point(p,ivory,u,v);
   });
  }
  s.pipe(V(0,3,-depth*.5f),V(0,3,depth*.5f),main?6:8,main?6:8,gold,METAL,7);
 }
 for(float d:{-1.f,1.f}){
  float a=(1-open)*1.422f+.075f;
  V wrist=q(leaf(d,1,.57f,open)+V(d*cs(a),sn(a),0)*14-V(-d*sn(a),cs(a),0)*51);
  V shoulder={d*(main?156:177),main?1391.f:1275.f,0};
  V elbow=sleeve(s,shoulder,wrist,V(d*.51f,-1,-.31f),cloth,main?46:61,CLOTH,main,main?275:295,main?242:268);
  if(main){
   s.lathe(shoulder,{{44,-77},{65,-51},{71,-5},{62,23},{43,41},{5,52}},red,SILK,48,5,12);
   s.lathe(shoulder,{{56,-66},{58,-55}},gold,METAL,24);
   s.pipe(elbow,wrist,42,30,cloth,CLOTH,16);
  }
 }
}
inline void prima(Film&s,float t,float turn){
 float surprise=window(.09,.152,.292,.465,t),bow=window(.824,.929,.942,1.042,t);
 float snap=window(.003,.081,.822,.903,t);
 float flap=S(.047,.137,t);
 float body=-.166f+.43f*surprise+turn-.19f*bow;
 Local diva(s,pose({},body));
 V skin=rgb(0xffbf8d),glove=rgb(0xffe5bd);
 // Polonaise hem, 17 alternating box pleats, three parallel piping lines.
 auto dress=[&](float u,float v){
  float a=tau*u-.68f*sq(1-v)+.22f*sn(t*tau*1.71f+3*v)*(1-v);
  float phase=a*17-4*v+sn(5*a+t*9)*.85f;
  float fold=sn(phase)+.21f*sn(phase*2+1);
  float r=142+856*powf(1-v,2.53f)+(.1f+.9f*sq(1-v))*122*fold+45*sn(5*a)*sq(1-v);
  return V(sn(a)*r,16+1012*v+23*(1+cs(phase))*sq(1-v),cs(a)*r*.952f);
 };
 s.grid(196,23,SILK,[&](float u,float v){return Point(dress(u,v),red*(.76f+.35f*cs(17*u*tau-4*v)),u,v);},true);
 for(int j=0;j<3;j++)s.thread([&](float u){return dress(u,.017f+j*.028f)+Y*4;},j?6:12,j?gold:ivory,SILK,197,6);
 s.lathe({},{{140,948,101},{130,1018,102},{113,1080,89},{126,1142,119},{155,1210,135},{176,1297,160},{162,1346,142},{128,1377,96},{69,1407,59}},red,SILK,58,3,14);
 s.lathe({},{{134,1012,108},{126,1065,106}},gold,METAL,38);
 s.lathe({},{{163,1303,125},{154,1368,122},{168,1402,90},{123,1423,81},{46,1439,51},{34,1442,37}},skin,FACE,68);
 for(float d:{-1.f,1.f})s.thread([&](float u){return bez(V(0,1291,163),V(d*119,1377,164),V(d*155,1411,45),u);},14.f,red,SILK,27,10);
 s.thread([&](float u){float a=pi*(u-.5f);return V(119*sn(a),1414-41*cs(a),127*cs(a));},2.f,gold,METAL,32,5);
 for(int i=0;i<27;i++){
  float a=pi*(i/26.f-.5f);s.egg({119*sn(a),1414-41*cs(a),127*cs(a)},{7,8,7},ivory,GEM,8,5);
 }
 {
  float rise=1560+18*surprise-96*bow;
  Frame head=pose({11*sn(t*11),rise,36+111*bow},-.13f+.31f*surprise,.21f-.56f*surprise-.67f*S(.17,.56,t)+.94f*bow,-.092f-.16f*surprise);
  Player p{s,head,{0,1372,6},{-44+232*surprise,1236+1278*surprise,415}};
  p.open=1+.34f*surprise;p.age=.074f;p.arch=surprise*.93f;p.makeup=1.03f;p.rouge=rgb(0xc11825);p.pout=.58f*surprise;p.iris=rgb(0x307974);p.smile=.51f+.22f*bow-.49f*surprise;p.laugh=.21f+.76f*surprise;
  p.blink=window(.092,.116,.127,.155,t)+bow;p.aside=.42f*surprise;p.wide=-.14f;p.skin=skin;p.neck();
  Local localHead(s,head);p.head();coiffure(s,true,rgb(0x64331d),3*sn(t*20),1);
  for(int i=-6;i<=6;i++){
   V p(76*sn(i*.148f),91+38*cs(i*.28f),61*cs(i*.188f));
   s.egg(p,{6,8,6},ivory,GEM,9,6);s.pipe({p.x,66,p.z},p,1.7,2.8,gold,METAL,6);
  }
 }
 Frame q=pose({0,1232+45*surprise-104*bow,348-51*bow},.15f*surprise,.43f-.29f*surprise+.22f*bow,-.17f*surprise);
 score(s,q,snap,flap,glove,glove,true);
}
inline void singer(Film&s,Frame place,bool lady,int id,float pulse,float delay){
 Local actor(s,place);float shift=S(delay,delay+.114f,s.t);
 float turn=S(delay+.085f,delay+.199f,s.t);
 float tilt=window(.752f+.144f*(delay-.316f),.859f+.144f*(delay-.316f),.897f+.144f*(delay-.316f),.981f+.144f*(delay-.316f),s.t);
 float lift=S(delay+.03f,delay+.139f,s.t)-.324f*tilt;
 float respond=shift+.19f*sn(14*s.t+id*.61f)*S(.76,1,s.t);
 V clothes=lady?rgb(0xffd2a1):rgb(0x20213c),skin=mix(rgb(0x975431),rgb(0xf5b784),noise(id,11)),hair=mix(rgb(0x271628),rgb(0xa05331),noise(id,6));
 if(lady)s.lathe({},{{264,60,231},{201,471,211},{121,873,132},{174,1163,137},{203,1264,102},{146,1312,94},{49,1334,41}},clothes,CLOTH,14,16,7);
 else{
  s.lathe({},{{187,691,161},{167,951,135},{209,1250,121},{168,1301,88},{23,1330,15}},clothes,CLOTH,9);
  for(float d:{-1.f,1.f}){
   s.pipe({81*d,75,14},{86*d,821,75},57,98,black,CLOTH,6);
   s.egg({81*d,66,68},{65,55,144},black,CLOTH,7,4);
  }
 }
 if(!lady)s.lathe({0,1284,0},{{123,-26,113},{87,31,93}},ivory,CLOTH,9);
 s.pipe({0,1281,0},{0,1420,0},52,49,skin,FACE,8);
 {
  Local face(s,pose({0,1433+pulse*12,5},.43f*(1-respond),-.31f-.74f*respond,.121f*sn(id)));
  simpleHead(s,skin,hair,lady);
  if(lady)s.egg({0,91,-48},{64,57,68},gold,SILK,8,5);
 }
 Frame q=pose({0,1251+274*lift+21*pulse,355},(.186f*sn(place.p.x*.00021f)+.51f*tilt)*shift,.45f-.29f*shift-.32f*tilt,.14f*sn(s.t*12+place.p.z*.00071f)*shift);
 score(s,q,shift,turn,lady?ivory:clothes,skin);
}
inline void house(Film&s,float t){
 s.def=rgb(0x120b23);
 for(int i=0;i<4;i++)ring(s,2750+5500*i,-10-i*2,5501,black,WALL,120);
 for(int i=0;i<30;i++){
  float a=tau*i/30;Local bank(s,pose({},a));
  s.quad({0,5,1098},{1462,50,7290},{0,51,8320},{-1462,50,7290},rgb(0x692844),ARCH);
  for(float d:{-1.f,1.f})s.pipe({0,55,8320},{d*1407,51,7307},34,27,gold,METAL,6);
  for(int k=0;k<3;k++){
   s.egg({0,75,8170-184.f*k},{77,75,77},lit,LAMP,7,5);
  }
 }
 for(int j=0;j<7;j++){
  float r=7400+411*j;
  ring(s,r,90+115*j,421,j%2?rgb(0x403260):rgb(0x2d2135),ARCH);
  ring(s,r-180,93+115*j,42,gold,METAL);
  s.lathe({},{{r-206.f,10},{r-206.f,90.f+115*j}},brass,METAL,144);
 }
 for(int i=0;i<48;i++){
  Local fan(s,pose({},i*tau/48));
  // Serrated proscenium and downstage bulbs continue into the corners.
  for(int j=-3;j<=3;j++){
   V a(j*167,934,10300),b(j*255,2250+713*cs(j*.63f),13200);
   s.pipe(a,b,44,92,gold,METAL,5);
   s.egg(b,{93,88,88},lit,LAMP,7,4);
  }
 }
 s.lathe({},{{12600,0},{12600,5120},{14650,8800}},rgb(0x511632),CLOTH,384,382,96);
 for(int j=0;j<3;j++)ring(s,1140+50*j,67,27,j==1?lit:gold,j==1?LAMP:METAL);
 for(int i=0;i<18;i++){
  Local ray(s,pose({},tau*i/18));s.quad({0,83,953},{89,83,1187},{0,86,1412},{-89,83,1187},gold,METAL);
 }
 float r0=1610,step=342.f,span=tau*2;
 auto path=[&](int arm,float a,float width=0.f){
  float u=arm*pi+a,r=r0+a*step;
  if(s.control)return V((a-.5f*span)*974,64+arm*410,arm?2590:-2590)+Z*width;
  return V(sn(u)*(r+width),93+.197f*(r-r0),cs(u)*(r+width));
 };
 for(int arm=0;arm<2;arm++){
  int rows=s.control?3:1;
  for(int h=0;h<rows;h++){
   int n=206;
   float off=(h-1)*980.f*s.control;
   auto riser=[&](float a,float z){return path(arm,a,z+off);};
   s.grid(n,1,ARCH,rgb(0x361d3b),56000,976,[&](float u,float v){return riser(span*u,v*976-488);});
   for(float d:{-1.f,1.f}){
    s.grid(n,1,ARCH,rgb(0x491f32),56000,856,[&](float u,float v){return riser(span*u,d*486)-Y*1280*v;});
    s.thread([&](float u){return riser(span*u,d*486)+Y*36;},28.f,gold,METAL,n,7);
    s.thread([&](float u){return riser(span*u,d*480)-Y*135;},13.f,lit,LAMP,n,5);
   }
   int count=s.control?18:54;
   for(int i=0;i<count;i++){
    float f=(i+.5f)/count;
    float a=s.control?f*span:(sqrt(mix(sq(r0),sq(r0+step*span),f))-r0)/step;
    float delay=.316f+.392f*f;
    V p=riser(a,115); if(s.control)delay+=.052f*h;
    V q=s.cam.f.inverse(p+Y*1090); if(q.z>790||abs(q.x)>-q.z*.84f+1160||abs(q.y)>-q.z*.51f+1240)continue;
    V bulb=riser(a,-480)+Y*33;
    s.egg(bulb,{49,47,49},lit,LAMP,8,5);
    Frame seat=pose(p,s.control?arm*pi:a+arm*pi+pi+.21f*sn(a*2));
    singer(s,seat,(i+arm)%2,i+73*arm,sn(t*23+a),delay);
   }
  }
 }
}
inline V grade(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP||m==GLINT)return c*1.3f;
 V dir=unit(s.light.f.p-p),hv=unit(v+dir);
 float nd=pos(dot(n,dir)),f=1-dot(n,v);
 float rad=sqrt(sq(p.x)+sq(p.z));
 float tap=m==WALL||m==ARCH?1.f:s.pcf(p,s.t<.23f?5.f:17.f,1.62f);
 float sheen=shiny(dot(hv,n)),spec=gleam(dot(hv,n));
 V colour=c*(V(.36f,.31f,.4f)+V(.81f,.72f,.56f)*(.31f+.69f*tap)*nd);
 colour+=c*(.32f*pos(dot(n,unit(V(-.62f,-.35f,.67f))))+sq(f)*.38f);
 float halo=shiny(dot(n,unit(v+unit(V(-.69f,.4f,-.61f)))));
 colour+=V(66,57,41)*(sheen*.36f+halo*.64f);
 if(m==METAL||m==SILK||m==GEM){
  float band=hill(.53f+.47f*cs(dot(n,v)*23));
  colour+=V(212,145,76)*(spec+halo+sq(f)*.48f+.43f*band);
 }
 if(m==CREAM){
  float staff=0;
  if(rad<1280&&w>.12f&&w<.91f&&u>.08f&&u<.94f){
   float y=w*5.84f,x=u*8;
   staff=.64f*S(.22f,.071f,abs(frac(y*7)-.5f))*S(.73f,.64f,frac(y));
   staff+=.93f*g(frac(y),.28f+.16f*sn(floorf(x)*11+floorf(y)),.088f)*g(frac(x),.43f,.19f); staff*=S(.365f,.248f,s.t);
  }
  colour=(colour+ivory*.142f)*(1-sat(staff));
 }
 if(m==ARCH)colour*=.91f+.14f*sn(rad*.011f);
 if(m==WALL)colour+=V(64,33,28)*g(rad,7063,1008);
 return colour;
}
inline void act(Film&s){
 float t=s.t,up=S(.161f,.555f,t),boom=S(.201f,.702f,t),out=window(.022,.60,.781,1.56,t);
 float a=.41f*up+.61f*boom+.48f*t;
 // The crane rises inside the rostrum before crossing the rail height.
 V eye=yaw(V(66,1870+2131*up+16900*boom,1101+1220*up-2208*boom),a);
 V target(0,1447-559*boom,87-87*up);
 s.cam=View(s.W,s.H,eye,target,1.014f-.135f*boom+.121f*S(.772f,1,t),yaw(V(0,1,-up),a));
 s.shadows(1296,{-4421,10251,3931},{0,1172,0},mix(3.89f,.62f,S(.173f,.567f,t)));
 house(s,t);
 prima(s,t,.34f*S(.19f,.41f,t)+1.54f*S(.49f,.93f,t));
 s.expose([&](Surface a,int x,int y){return grade(s,a);});
 s.contact(155,.67f);
 if(boom<.591f)s.lens([&](int x,int y,float q){return (1-S(0,.591f,boom))*4.6f*(1-q*len(eye-target));},13);
 s.flare(.113f,8);
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
  float v=1-.74f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
  s.color[i]=s.color[i]*V(1.077f,1.084f,1.14f)*v+grey(randpm(i,int(t*143))*2.24f);
 }
}
}
