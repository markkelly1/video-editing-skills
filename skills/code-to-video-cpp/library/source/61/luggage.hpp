#pragma once
#include "prism.hpp"
namespace turbo {
inline void wheel(Film&s,V p,float r,float w,float spin,bool near=false){
 Local tyre(s,pose(p,0,pi*.5f)); // tread in -Y,X, axle on Z
 s.lathe({},{{r*.57f,-w*.5f},{r*.87f,-w*.51f},{r*.97f,-w*.41f},{r,-w*.31f},{r,w*.31f},{r*.97f,w*.41f},{r*.87f,w*.51f},{r*.57f,w*.5f}},black,CLOTH,near?60:27);
 s.lathe({},{{r*.55f,-w*.48f},{r*.55f,w*.48f},{r*.627f,w*.56f},{r*.65f,w*.53f}},ash,METAL,near?40:23);
 s.lathe({},{{.01f,w*.48f},{r*.53f,w*.47f},{r*.55f,w*.43f}},marine,MATTE,23);
 s.lathe({},{{r*.33f,w*.43f},{r*.31f,w*.528f},{r*.27f,w*.57f},{0,w*.57f}},nickel,METAL,near?32:14);
 int n=near?12:6;
 for(int k=0;k<n;k++){
   float q=tau*k/n-spin;V d(sn(q),0,cs(q));
   s.pipe(d*(r*.25f)+Y*w*.47f,d*(r*.56f)+Y*w*.49f,r*.059f,r*.091f,ash,METAL,6);
   s.egg(d*r*.201f+Y*w*.574f,{11,7,11},black,MATTE,6,4);
 }
}
inline void casework(Film&s,V p,V size,float tilt,V colour,int key,bool flat=false){
 Local block(s,pose(p,.031f*randpm(key),0,tilt));
 float x=size.x*.5f,y=size.y*.5f,z=size.z*.5f;
 // Rolled corners, four bump stops and an inset zip with two buckled straps.
 s.lathe({},{{x-32,-y,z-37},{x-9,-y+6,z-9},{x,-y+34,z},{x,y-26,z},{x-8,y-7,z-9},{x-30,y,z-36},{0,y+.1f,0}},colour,CLOTH,26,0,8,.226f);
 for(float d:{-1.f,1.f}){
  V trim=key%3?leather:black;
  s.box({x*.61f*d,0,z+1},{32,2*y-13,6},trim,CLOTH);
  s.box({x*.61f*d,y,0},{32,4,size.z-33},trim,CLOTH);
  s.box({x*.61f*d,.52f*y,z+7},{45,43,8},brass,METAL);
  s.box({x*.61f*d,.52f*y,z+13},{26,22,6},trim,CLOTH);
  for(float e:{-1.f,1.f}){
   s.egg({d*(x-31),e*(y-27),z-14},{34,29,18},key%2?marine:brass,key%2?CLOTH:METAL,9,5);
  }
 }
 s.thread([&](float t){return V((2*t-1)*78,y+(flat?-7:49)*spow(sn(pi*t),.38f),38);},13.f,black,CLOTH,15,7);
 s.box({0,0,z+2},{size.x-31,6,6},colour*.57f,CLOTH);
 s.box({0,y*.56f,z+6},{110,47,6},nickel,METAL);
 s.box({0,y*.56f,z+10},{93,31,6},whitecoat,CREAM);
 if(key%2==0){
  s.thread([&](float u){return V(-74+104*u,y+11-112*u,z+29-42*sq(u));},3.f,whitecoat,CLOTH,12,6);
  Local tag(s,pose({62,2,z+15},.12f,0,.516f*sn(s.t*44+key)));
  s.box({},{48,106,7},sunny,CREAM);
  s.box({0,-24,4},{39,15,5},marine,CLOTH);
 }
}
inline void trolley(Film&s,int k,float spin){
 for(float x:{-719.f,716.f}){
   s.pipe({x,226,-532},{x,226,532},56,56,black,STEEL);
   for(float z:{-505.f,505.f})wheel(s,{x,226,z},226,156,spin/226);
 }
 s.box({0,431,0},{2032,157,1109},marine,STEEL);
 s.box({0,518,0},{2045,61,1129},nickel,METAL);
 for(float d:{-1.f,1.f}){
   for(int i=0;i<6;i++)s.box({d*(146+142*i),419,557},{93,46,11},i%2?heat:whitecoat,CREAM);
   for(float e:{-1.f,1.f})s.pipe({992*d,493,e*526},{992*d,1160,e*526},23,23,ash,STEEL);
   for(int i=0;i<3;i++)s.pipe({992*d,638+i*256.f,-526},{992*d,638+i*256.f,526},16,16,ash,STEEL);
   s.pipe({-990,618,549*d},{990,618,549*d},21,21,nickel,METAL);

 }
 constexpr V dye[]={rgb(0xd9382f),rgb(0x178387),rgb(0xf9b528),rgb(0x6d496b),rgb(0x2770b1),rgb(0xeddecb),rgb(0x76301e),rgb(0x438a63)};
 for(int a=0;a<2;a++){
  for(int row=0;row<3;row++){
    int n=(a?2:3),key=10*k+row*6+a*3;
    if(row==2&&a&&k==2)continue;
    float w=1911.f/n;
    for(int j=0;j<n;j++){
      if(row==2&&j==(k%2?0:n-1))continue;
      float fall=row==2?.051f*randpm(key,j):.006f*randpm(key,j);
      float x=(j+.5f-.5f*n)*w;
      casework(s,{x,716+338.f*row+(row==2?.467f*w*abs(sn(fall)):0),a?264.f:-224.f},{w-11,337,445},fall,dye[(key+3*j)%8],key+j,row<2);
    }
  }
 }
}
inline void driver(Film&s){
 float t=s.t,thump=window(.39f,.52f,.61f,.782f,t);
 float lift=5*sn(t*31)+4*sn(59*t)+12*thump*sn(49*t);
 V complexion=rgb(0xb46944);
 Frame body=pose({56,1042+lift,31},-1.49f+.14f*thump,.047f+.051f*sn(t*13),.052f);
 {
  Local person(s,body);
  s.lathe({},{{115,-183,93},{172,-113,127},{183,81,136},{211,192,139},{183,260,111},{61,313,64}},heat,CLOTH,35,4,9);
  for(int i=0;i<2;i++){
    float y=-76+i*92;
    s.lathe({},{{181,y,136},{188,y+49,141}},whitecoat,CREAM,32);
  }
  for(float d:{-1.f,1.f}){
    s.grid(12,16,CREAM,whitecoat,58,348,[&](float u,float v){
      return V(d*(81+46*u),14+249*v,112+20*sn(pi*v)-34*sq(u));
    });
  }
  s.lathe({0,285,0},{{85,-36},{99,21},{71,59}},marine,CLOTH,24);
 }
 // Lean into the wheel and glance through the heat as the engine spools up.
 Frame skull=body.child(pose({0,408,49},.11f+.61f*thump,.096f*sn(16*t),.13f*thump));
 Player p{s,skull,body(0,279,0),{-1500,1250,1065}};
 p.skin=complexion;p.age=.52f;p.wide=.67f;p.frown=.52f*thump;p.smile=.28f;
 p.blink=window(.398f,.415f,.436f,.461f,t);p.neck();
 {
  Local head(s,skull);p.head();
  s.egg({0,31,-36},{85,93,69},black,HAIR,21,13);
  s.lathe({},{{96,47,104},{101,79,104},{91,115,92},{54,142,61},{8,151,12}},marine,CLOTH,34,2.5f,8);
  s.grid(22,5,CLOTH,marine,115,69,[&](float u,float v){return V((u-.5f)*185,56-13*v-13*sq(2*u-1),53+121*v-46*sq(2*u-1));});
  s.thread([&](float u){return V(103*cs(pi*u),22+154*sn(pi*u),-5);},11.f,black,CLOTH,26,9);
  for(float d:{-1.f,1.f}){
   s.egg({85*d,2,-4},{31,64,51},black,CLOTH,14,9);
   s.egg({107*d,2,-4},{21,54,39},sunny,WAX,14,9);
   s.egg({122*d,2,-4},{8,31,21},marine,STEEL,12,7);
  }
 }
 V steer(-365,1178,27),up=unit(V(-.55f,.86f,0));
 auto wheelAt=[&](float a){return steer+(Z*cs(a)+up*sn(a))*169;};
 s.thread([&](float u){return wheelAt(tau*u);},15.f,black,CLOTH,33,9);
 s.pipe({-521,694,26},steer,41,31,marine,STEEL);
 for(int j=0;j<3;j++)s.pipe(steer,wheelAt(tau*j/3+.12f*sn(16*t)),19,11,ash,STEEL);
 for(float side:{-1.f,1.f}){
  float a=(side==1?.389f:2.96f)+.12f*sn(t*16);
  V grip=wheelAt(a),wrist=grip+V(49,-19,10*side);
  V elbow=sleeve(s,body(side*174,195,1),wrist,{.16f,-1,side*.9f},heat,64,CLOTH,true,296,251);
  V ahead=unit(wrist-elbow);
  s.pipe(wrist-ahead*108,wrist-ahead*54,47,46,whitecoat,CREAM,11);
  hand(s,wrist,unit(V(-1,.29f,0)),Y*-1,side,marine,.78f);
  V hip=body(side*97,-123,-14),knee(-322,882+lift,side*133),ankle(-368,568,side*145);
  legs(s,hip,knee,ankle,marine,86,CLOTH,12);
  s.egg(ankle-X*70,{142,61,64},black,CLOTH,15,9);
 }
}
inline void tow(Film&s,float spin){
 for(float x:{-754.f,571.f}){
  for(float z:{-493.f,493.f})wheel(s,{x,257,z},257,176,spin/257);
 }
 s.box({-72,377,0},{1978,177,975},marine,STEEL);
 s.box({-84,467,0},{2060,87,1011},sunny,STEEL);
 s.box({-853,689,0},{619,417,1018},cyan,WAX);
 s.box({-867,895,0},{631,61,1026},whitecoat,WAX);
 s.box({-1117,321,0},{177,211,1133},marine,STEEL);
 s.box({513,638,0},{671,348,1029},cyan,WAX);
 s.box({522,813,0},{712,66,1034},whitecoat,STEEL);
 s.box({78,661,0},{309,312,305},marine,STEEL);
 s.box({106,839,0},{411,87,496},black,CLOTH);
 s.box({284,1026,0},{97,407,480},black,CLOTH);
 s.box({-693,1057,0},{192,312,773},marine,STEEL);
 for(int i=0;i<6;i++)s.box({-909+49.f*i,679,515},{22,189,14},marine,STEEL);
 for(int i=0;i<5;i++)s.box({314+100.f*i,666,517},{53,77,19},whitecoat,CREAM);
 for(float d:{-1.f,1.f}){
  s.egg({-1134,752,d*465},{42,71,51},V(416,289,172),LAMP,14,9);
  s.egg({866,716,436*d},{52,44,42},heat*1.68f,LAMP,11,8);
  for(float x:{-754.f,571.f}){
   s.grid(24,2,STEEL,ash,411,288,[&](float u,float v){return V(x+306*cs(pi*u),265+305*sn(pi*u),d*(339+268*v));});
  }
 }
 s.pipe({603,833,-362},{603,1581,-362},22,22,black,STEEL);
 s.lathe({603,1579,-362},{{75,-17},{77,8},{69,14},{63,109},{32,124},{0,131}},sunny*(1.3f+1.14f*hill(cs(s.t*35))),LAMP,18);
 s.box({964,337,0},{388,138,224},marine,STEEL);
 s.box({962,391,0},{383,38,235},sunny,STEEL);
 // Loose cabin bags have been belted to the flanks of the tow. They enter
 // the same distortion as the convoy while the driver's head stays above it.
 casework(s,{45,661,357},{416,283,257},0,rgb(0x924357),19);
 casework(s,{584,1006,252},{504,307,408},0,rgb(0xe2a421),12,true);
 casework(s,{612,1273,183},{451,199,339},.04f,rgb(0x205583),14);
 s.box({541,837,481},{601,32,40},ash,STEEL);
 for(float x:{329.f,798.f})s.pipe({x,830,456},{x,1147,456},16,16,marine,STEEL);
 s.pipe({329,1147,456},{798,1147,456},17,17,ash,STEEL);
 driver(s);
}
inline void procession(Film&s){
 float t=s.t;
 float x=3430-7157*t;
 Frame lead=pose({x,0,-4574+241*cs(t*3.16f)},-.059f-.048f*sn(t*4));
 {Local tractor(s,lead);tow(s,7157*t);}
 V towPin=lead(1059,340,0);
 for(int k=1;k<=3;k++){
  float dx=k*2479.f;
  Frame f=lead.child(pose({dx,0,-111.f*k*sn(k*.72f+t*5)},.06f*sn(7*t-k)));
  if(s.cam.screen(f.p).x>s.W+569)continue;
  for(float side:{-1.f,1.f}){
   s.pipe(towPin,f(-889,416,385*side),45,39,ash,STEEL);
   s.pipe(towPin+Y*19,f(-907,434,385*side),12,9,nickel,METAL);
  }
  s.egg(towPin,{78,82,77},marine,STEEL,10,7);
  s.pipe(towPin-Y*91,towPin+Y*106,38,39,sunny,METAL,8);
  towPin=f(1016,348,0);
  Local cars(s,f);trolley(s,k,7157*t);
 }
}
}
