// Running gear for a tank engine. Distances in metres. The lens travels with
// the frame. Every driver, rod, piston and sleeper shares one distance clock.
#pragma once
#include "stage.hpp"
constexpr V steel{.422f,.436f,.446f},dull{.174f,.19f,.196f},iron{.035f,.039f,.043f},
 crimson{.38f,.039f,.007f},rust{.37f,.076f,.019f},ink{.008f,.009f,.01f},gold{.56f,.31f,.086f};
constexpr float axle=1.031f,crank=.447f,leftWheel=-1.238f,rightWheel=1.177f;
float distanceTravelled(float t){
 float u=sat((t-.808f)/2.94f);
 return 3.36f*(2.94f*(u*u*u-.5f*pow4(u))+max(0.f,t-.808f-2.94f));
}
float theta(float t){return 2.194f-distanceTravelled(t)/axle;}
void bolt(Stage& S,V p,float r,V c){
 S.solid(METAL,p,p+Z*r*.54f,r,c,-1,6);
 S.solid(METAL,p+Z*r*.51f,p+Z*r*.72f,r*.54f,c*.78f,-1,14);
}
void pipe(Stage& S,V a,V b,float r,V c){
 S.bar(METAL,a,b,r,c,22);
 S.ring(METAL,a,orient(b-a),r*1.067f,.011f,c,28);
 S.ring(METAL,b,orient(b-a),r*1.067f,.011f,c,28);
}
void annulus(Stage& S,V p,float in,float out,float thick,V c,int mat=METAL){
 S.grid(mat,160,12,[&](float u,float v){
  float ang=tau*u;
  float a=(.5f+spow(cosf(tau*v),.29f)*.5f);
  float r=in+(out-in)*a;
  V q={r*cosf(ang),r*sinf(ang),thick*spow(sinf(tau*v),.29f)};
  return Vertex{p+q,c,q};
 },true,true);
}
void wheel(Stage& S,V hub,float a){
 M spin=rz(a);
 annulus(S,hub-Z*.053f,.946f,axle,.088f,steel);
 annulus(S,hub-Z*.13f,.969f,1.059f,.024f,iron);
 annulus(S,hub,.878f,.961f,.059f,crimson,PAINT);
 S.ring(METAL,hub+Z*.032f,{},.979f,.013f,steel*1.25f,156,8);
 S.ring(PAINT,hub+Z*.066f,{},.898f,.011f,crimson*1.27f,156,8);
 // Tapered cast spokes and the balancing crescent opposite the crank pin.
 for(int i=0;i<16;i++){
  M r=spin*rz(tau*i/16);
  S.grid(PAINT,14,12,[&](float u,float v){
   float w=.045f+.065f*pow4(2*v-1);
   V local={.12f+.8f*v,w*spow(cosf(tau*u),.63f),.051f*spow(sinf(tau*u),.48f)};
   return Vertex{hub+r*local,crimson,local};
  },true);
 }
 S.grid(PAINT,76,14,[&](float u,float v){
  float a=pi+(u-.5f)*1.771f,r0=.629f+.26f*sq(2*u-1);
  float r=mix(r0,.92f,.5f+.5f*spow(cosf(tau*v),.32f));
  V q={r*cosf(a),r*sinf(a),.057f*spow(sinf(tau*v),.28f)};
  return Vertex{hub+spin*q,crimson*.882f,q};
 },false,true);
 S.solid(PAINT,hub-Z*.062f,hub+Z*.091f,.216f,crimson,-1,72);
 S.box(PAINT,hub+spin*X*.261f,{.217f,.132f,.079f},crimson,spin);
 S.solid(PAINT,hub+spin*X*crank,hub+spin*X*crank+Z*.087f,.171f,crimson,-1,44);
 S.solid(METAL,hub+Z*.082f,hub+Z*.112f,.146f,dull,-1,48);
 S.ring(METAL,hub+Z*.117f,{},.119f,.017f,steel,48);
 S.solid(METAL,hub+Z*.118f,hub+Z*.139f,.087f,iron,-1,32);
 for(int j=0;j<5;j++){
  V p=hub+spin*rz(pi+(j-2)*.29f)*X*.842f+Z*.058f;
  bolt(S,p,.023f,rust);
 }
}
void rod(Stage& S,V a,V b,float h,V c,float rad){
 float l=len(b-a);
 M R=rz(atan2f(b.y-a.y,b.x-a.x));
 V mid=(a+b)*.5f;
 S.box(METAL,mid,{l*.5f,h,.036f},c,R);
 S.box(METAL,mid+Z*.036f,{l*.5f-rad,h*.54f,.005f},c*.21f,R);
 for(int k:{-1,1})S.bar(METAL,a+R*Y*(k*h)+Z*.028f,b+R*Y*(k*h)+Z*.028f,.012f,c,8);
 for(V p:{a,b}){
  S.solid(METAL,p-Z*.047f,p+Z*.054f,rad,c,-1,44);
  S.ring(METAL,p+Z*.063f,{},rad*.804f,.014f,iron,48);
  S.ring(METAL,p+Z*.054f,{},rad,.0115f,c*1.47f,48);
  bolt(S,p+Z*.065f,rad*.56f,dull);
  S.solid(METAL,p+Y*rad,p+Y*(rad+.048f),.02f,gold,-1,8);
 }
}
void drive(Stage& S,float t){
 float a=theta(t);
 V d=rz(a)*X*crank;
 V A={leftWheel,axle,0},B={rightWheel,axle,0};
 wheel(S,A,a);wheel(S,B,a);
 for(V q:{A,B}){
  V p=q-Z*1.416f;
  annulus(S,p,.872f,axle,.083f,dull);
  S.solid(METAL,p,q-Z*.055f,.142f,iron,-1,40);
  for(int j=0;j<16;j++){
   M r=rz(a+tau*j/16);
   S.box(PAINT,p+r*X*.54f,{.39f,.046f,.037f},crimson*.51f,r);
  }
 }
 for(V q:{A,B})S.bar(METAL,q+d,q+d+Z*.23f,.122f,dull,24);
 rod(S,A+d+Z*.206f,B+d+Z*.206f,.079f,steel*.92f,.151f);
 V crankpin=A+d;
 // Slider constrained to the guide at axle height. Pythagoras closes the
 // linkage for every frame rather than stretching a rod at the dead centres.
 V crosshead={crankpin.x+sqrtf(sq(3.238f)-sq(d.y)),axle,.504f};
 S.bar(METAL,crankpin+Z*.171f,crankpin+Z*.51f,.092f,dull,24);
 rod(S,crankpin+Z*.504f,crosshead,.095f,steel,.16f);
 S.box(METAL,crosshead-Z*.124f,{.196f,.215f,.056f},dull);
 for(int k:{-1,1}){
  V p={2.27f,axle+k*.208f,.386f};
  S.box(METAL,p,{.956f,.035f,.027f},steel);
  for(int j=0;j<4;j++)bolt(S,p+X*(j*.559f-.796f)+Z*.027f,.024f,dull);
 }
 pipe(S,crosshead-Z*.111f,{3.18f,axle,.393f},.073f,steel*1.25f);
 V cyl={3.18f,axle,.393f};
 S.solid(PAINT,cyl-X*.24f,cyl+X*.65f,.41f,iron,-1,64);
 for(float x:{-.249f,-.19f,.554f,.611f})S.ring(METAL,cyl+X*x,ry(pi*.5f),.414f,.026f,dull,48);
 S.solid(METAL,cyl-X*.324f,cyl-X*.246f,.278f,dull,-1,48);
 pipe(S,{2.959f,.752f,.576f},{2.959f,.483f,.576f},.052f,iron);
}
void chassis(Stage& S,float t){
 // Behind the wheels, daylight catches between axleboxes and frame.
 S.box(PAINT,{0,1.489f,-.486f},{7,.612f,.151f},iron*.766f);
 S.box(PAINT,{0,2.146f,-.221f},{7,.107f,.386f},iron);
 S.box(PAINT,{0,2.254f,.158f},{7,.054f,.276f},rust*.72f);
 S.box(METAL,{0,2.313f,.206f},{7,.017f,.257f},steel*.668f);
 S.solid(PAINT,{-6,3.089f,-.63f},{7,3.089f,-.63f},.802f,iron*.44f,-1,72);
 for(int i=0;i<23;i++){
  bolt(S,{-4.21f+.407f*i,2.14f,.174f},.035f,dull);
  bolt(S,{-4.21f+.407f*i,2.502f,-.043f},.024f,iron);
 }
 for(float x:{-2.742f,-.781f,1.447f,3.56f}){
  S.ring(METAL,{x,3.089f,-.63f},ry(pi*.5f),.826f,.035f,dull,96);
 }
 for(float y:{2.427f,2.527f,2.592f})pipe(S,{-4,y,.126f},{3.293f,y,.126f},.023f,gold*.62f);
 for(int i=0;i<6;i++){
  float x=-3.744f+i*1.4f;
  S.box(PAINT,{x,2.469f,.155f},{.043f,.156f,.049f},iron);
  bolt(S,{x,2.444f,.202f},.028f,dull);
 }
 for(float h:{.542f,.516f,.498f,.45f})pipe(S,{-4,h,-.914f},{4,h,-.914f},.018f,dull);
 for(int i=0;i<6;i++){
  float x=-3.373f+1.297f*i;
  S.box(METAL,{x,.961f,-.373f},{.084f,.691f,.071f},iron);
  S.box(METAL,{x,.493f,-.422f},{.225f,.185f,.071f},rust*.34f);
 }
 for(float z:{-.024f,-1.416f}){
  S.box(METAL,{0,-.032f,z},{8,.032f,.082f},steel);
  S.box(METAL,{0,-.105f,z},{8,.046f,.031f},iron);
  S.box(METAL,{0,-.168f,z},{8,.024f,.107f},rust*.612f);
 }
 float distance=distanceTravelled(t);
 for(int j=-9;j<=9;j++){
  int i=j+int(floorf(distance/.697f));
  float x=.697f*i-distance;
  S.box(WOOD,{x,-.245f,-.71f},{.139f,.063f,1.26f},V{.101f,.074f,.051f}*(.7f+.4f*rnd(i+893)));
  for(float z:{-.142f,.113f})bolt(S,{x,-.175f,z},.04f,iron);
 }
 S.box(SET,{0,-.413f,-1.01f},{7,.11f,3.4f},iron,M{},18,5);
 for(int j=-36;j<36;j++){
  float x=.38f*j-fmodf(distance,.38f);
  S.box(MATTE,{x,.311f,-5.73f},{.159f,.894f,.035f},steel*(.29f+.37f*rnd(j+537+int(distance/.38f))));
 }
 S.box(PAINT,{0,.209f,-5.51f},{10,.083f,.109f},iron);
 S.box(PAINT,{0,1.151f,-5.51f},{10,.072f,.109f},iron);
}
