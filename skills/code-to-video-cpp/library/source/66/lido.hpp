#pragma once
#include "anatomy.hpp"
namespace Lido {
enum {WAVE=201,SPRAY,BOARD,DECK,HALO};
const V red=rgb(0xf12c17),amber=rgb(0xffba22),silk=rgb(0xfff6d4),shadowBlue=rgb(0x032633),indigo=rgb(0x143360),sea=rgb(0x23adb9),skin=rgb(0xcf5836),chrome=rgb(0xe7ece5);
float terminal(float f){
 float load=s(0,23,f)*(1-s(22,32,f)),release=pos(f-32);
 return 1.21f-.267f*load+.198f*sinf(release*.539f)*expf(-.106f*release);
}
// Two slotted banks cut in the coordinates of a canopy 6.4 m above the pool.
// Intersect the solar ray to find a slat, then test the actual cut inside that slat.
float occlusion(V p,V light,float frame){
 V centre=light*(6.4f/light.y);
 V hit=p+light*((6.4f-p.y)/light.y)-centre;
 float u=hit.x,v=hit.z+.203f;
 float close=s(77,95,frame)*(1-.93f*s(108,136,frame));
 float open=1-close;
 float blade=.169f;
 int j=int(floorf((u+blade*.5f)/blade));float a=j*blade;
 float dx=u-a,t=abs(dx)/blade;
 float h=1.86f*pos(1-sq(u/3.79f));
 float limit=3.84f-.126f*close;
 float rise=close*.46f*(1-sq(u/3.65f));
 float F=v-rise;
 float top=F+(h-.036f)*open;
 float lower=F-h*open;
 float extent=min(1.f,h*1.27f);
 float upper=abs(top)-(.106f+.134f*extent);
 float bottom=abs(lower)-(.075f+.115f*extent+.056f*close);
 float edge=max(abs(u)-limit,min(upper,bottom)+.094f*s(3.56f,3.85f,abs(u)));
 float cut=ink(edge,.021f);
 if(control){
  return ink(max(abs(u)-3.89f,abs(F)-(.271f+1.76f*open)),.025f)*s(.497f,.423f,t);
 }
 float lashes=0;
 int k=clamp(int(roundf(u/.812f)),-4,4);{
  float root=.762f*k;
  float target=-1.86f*open*pos(1-sq(root/3.79f))+.46f*close*(1-sq(root/3.65f));
  float d=seg(u,v,root,target,root+root*.129f,target-.403f-.157f*open);
  lashes=max(lashes,ink(d-.088f,.018f));
 }
 float slit=ink(abs(F)-h*open,.021f)*ink(abs(u)-3.82f,.016f);
 float shift=-.68f*(1-s(7,68,frame))+.38f*s(112,143,frame);
 float r=hypot2((u-shift),F);
 float pupil=ink(r-.919f,.013f);
 float iris=ink(r-1.48f,.016f);
 float thin=ink(abs(r-1.46f)-.086f,.015f);
 float glint=ink(disk(u-shift+.289f,F+.399f,.214f),0.019f)+ink(disk(u-shift+.567f,F+.125f,.067f),.011f);
 float striae=(r>.89f&&r<1.51f)?.887f+.086f*cosf(32*atan2f(F,u-shift)+r*3):.88f;
 float disk=max(thin,max(pupil,iris*striae))*(1-sat(glint));
 float dark=max(cut,max(lashes,slit*disk));
 return dark*(1-.075f*s(.421f,.5f,t));
}
float poolheight(float x,float z,float f){
 float r=hypot2(x+.16f,z);
 float dt=f-76;
 float a=s(0,6,dt)*(1-.93f*s(18,74,dt));
 float ripple=.095f*a*sinf(13*r-dt*.961f)*gauss((r-.071f*dt)/(.421f+pos(dt)*.009f));
 return ripple+.009f*sinf(x*3+z*5+f*.089f)+.007f*sinf(x*6.04f-z*7.7f+f*.121f)+.004f*sinf(x*11.6f+z*4-f*.093f);
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==WAVE){
   float line=abs(p.z+.13f)+.026f*p.x;
   float step=s(1.626f,1.655f,line)+s(2.025f,2.066f,line)+s(2.41f,2.471f,line);
   V q=p+(O-n+Y)*.253f-e*.017f;
   float shade=occlusion(q,d.lamp,d.frame);
   float other=d.shade(p,n);
   V base=mix(rgb(0x21bebb),rgb(0x91eace),s(-2.98f,1.619f,p.z));
   base=mix(base,rgb(0xfffae2),.1f+.27f*step);
   float tile=min(abs(frac(q.x*2.84f)-.5f),abs(frac(q.z*2.84f)-.5f));
   float lip=abs(frac((line-1.649f)/.404f)-.095f);
   float slats=1-.121f*ink(tile-.011f,.012f);
   slats*=1-.39f*s(1.588f,1.62f,line)*ink(lip-.055f,.035f);
   float t=d.frame*.052f;
   float a=q.x*3.78f+2*n.x,b=q.z*4.018f+n.z;
   float cr=sinf(a+b+cosf(1.75f*b+t))+.68f*sinf(a*1.23f-b*1.25f-t*.64f)+.53f*cosf(1.86f*a+t);
   float caustic=s(.112f,.011f,abs(cr))*s(1.12f,.19f,abs(p.z)-1.87f);
   base=base*(slats*(.942f+.071f*cr+.04f*n.x)) + V{64,47,32}*caustic;
   base=base*(.43f+.57f*other);
   V umbra=mix(rgb(0x08132f),rgb(0x161528),s(-2,2,p.z))*(slats*(.96f+.16f*cr))+gray(caustic*3);
   float glint=pow16(sat(dot(reflect(-e,n),norm(V{-.24f,.83f,-.45f}))));
   float sparkle=pow16(pow8(sat(dot(reflect(-e,n),d.lamp))));
   V water=mix(base,umbra,shade)+gray(6*glint+(1-shade)*sparkle*195);
   float r=hypot2(p.x+.11f,p.z);
   float dt=d.frame-77;
   float ring=gauss((r-.057f*dt)/(.115f+pos(dt)*.003f));
   float churn=.43f*noise2(p.x*19,p.z*19)+.64f*noise2(p.x*73,p.z*73)+.49f*noise2(p.x*136,p.z*136);
   float froth=s(0,9,dt)*s(59,20,dt)*sat(ring*(.84f+.68f*churn)+gauss(r/.59f)*(.78f+.5f*churn));
   return mix(water,silk,froth);
 }
 if(m==SPRAY){
  float a=dot(n,e),rim=pow4(1-a),k=sat(dot(n,d.lamp));
  float gl=pow16(sat(dot(n,norm(d.lamp+e))));
  return mix(rgb(0x4bbfcc),rgb(0xfffcee),sat(.39f+.58f*k+.64f*rim+.79f*gl+.17f*noise(uv*9)))+gray(gl*95.f);
 }
 if(m==BOARD){
  float trim=abs(abs(p.z)-.412f);
  c=mix(c,silk,ink(trim-.025f));
  if(p.x<-3.535f&&abs(p.z)<.397f)c=mix(c,rgb(0xf09a0b),.82f*ink(abs(frac((p.x+3.6f)*6)-.5f)-.191f,.058f));
  c=c*(1+.057f*noise(uv*137));
 }
 if(m==DECK){
   float j=min(abs(frac(p.x*2.1f)-.5f),abs(frac(p.z*2.1f)-.5f));
   c=c*(1-.17f*ink(j-.008f,.008f)+.024f*noise(p*66));
 }
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void swimmer(Stage&d){
 float frame=d.frame;
 if(frame>108)return;
 float u=pos(frame-32)/69.f;
 float h=terminal(min(frame,32.f));
 float load=s(1,23,frame)*(1-s(22,32,frame)),launch=s(19,32,frame);
 V hip={-3.388f+.093f*launch-.287f*load+3.44f*u,h+1.071f-.465f*load+4.32f*u-8.18f*sq(u),0};
 float angle=.089f+.34f*launch+.87f*load+2.72f*s(-.051f,1.079f,u);
 M R=rz(-angle);Local body{d,hip,R};
 V skinTone=skin;
 // Continuous torso. A white hip slash rises into a vermilion racing suit.
 d.grid(HIDE,36,42,[&](float h,float v){
  static const vector<V> profile={{-.129f,.024f,.021f},{-.069f,.141f,.164f},{.002f,.15f,.197f},{.131f,.118f,.153f},{.263f,.104f,.142f},{.391f,.153f,.186f},{.475f,.158f,.206f},{.57f,.109f,.218f},{.623f,.081f,.145f},{.648f,.073f,.078f}};
  V st=through(profile,v);float a=tau*h;
  V pt={st.y*cosf(a)-.017f*cosf(st.x*9.f),st.x,st.z*sinf(a)};
  float trim=st.x-.28f-.14f*sinf(a);
  V col=mix(red,rgb(0xff6321),s(.14f,.43f,st.x));
  col=mix(col,silk,ink(abs(trim)-.038f,.009f));
  return Vertex{body.at(pt),col,pt};
 },true);
 body.rod(Y*.583f,Y*.732f,.081f,skinTone,HIDE,14);
 Local head=body.child({.027f,.805f,0},rz(-.097f-.146f*load));
 head.ell({.028f,0,0},{.139f,.17f,.127f},skinTone,HIDE);
 head.ell({-.023f,.057f,0},{.144f,.163f,.146f},red,GLAZE);
 head.ring({-.002f,.031f,0},.135f,.013f,silk,MATTE,rx(pi*.5f)*ry(-.17f));
 head.ell({.163f,-.018f,0},{.045f,.025f,.03f},skinTone,HIDE);
 for(float side:{-1.f,1.f}){
  head.ell({.146f,.018f,.057f*side},{.039f,.038f,.055f},indigo,GLAZE,ry(-.21f*side));
  head.bar({.12f,.015f,.086f*side},{-.06f,.049f,.12f*side},.016f,indigo);
  V a=body.at({0,0,.098f*side});
  V heel={-3.388f,h+.092f,.112f*side};
  V trail=rz(-(.031f+2.997f*s(-.047f,1.089f,u)))*Y;
  heel=mix(heel,a-trail*.979f+Z*(side*.012f),s(0,.082f,u));
  V knee=elbow(a,heel,norm(cross(a-heel,Z)),.503f,.487f);
  leg(d,a,knee,heel,Z,skinTone,HIDE,.984f);
  V fp=rz(-(.049f+1.43f*s(0,.12f,u)+3.025f*s(-.047f,1.089f,u)))*X;
  V toe=heel+fp*.194f-Y*.027f*(1-s(.0f,.05f,u));
  tendon(d,heel,toe,Z,{{-.243f,.027f,.024f},{-.067f,.076f,.051f},{.28f,.065f,.046f},{.781f,.047f,.061f},{1.09f,.025f,.051f},{1.174f,.013f,.031f}},skinTone);
  float swing=.03f+2.26f*s(-4,20,frame)-2.22f*s(18,37,frame);
  V sh=body.at({0,.547f,.191f*side});
  V dir=norm(R*(rz(swing)*Y)+Z*side*(.19f*s(0,18,frame)-.19f*s(23,43,frame)-.16f));
  V joint=sh+dir*.347f+R*X*(.022f-.043f*load);
  V wrist=joint+dir*.309f+R*X*.024f;
  arm(d,sh,joint,wrist,Z,skinTone);
  palm(d,wrist,wrist+dir*.186f,Z*side,skinTone,side);
 }
}
void splash(Stage&d){
 float dt=d.frame-77;
 if(dt<0||dt>65)return;
 // Crown expands, crests rupture into ballistic jets and fall back through the surface.
 d.grid(SPRAY,134,18,[&](float u,float v){
  float a=tau*u;
  float spur=pow4(.5f+.5f*sinf(11*a+2*sinf(3*a)))+.42f*sq(sinf(7*a));
  float reach=s(0,11,dt)*(1-s(11,35,dt));
  float r=.194f+dt*.037f+v*(.156f+.251f*spur)*reach;
  float h=reach*(.336f+.959f*spur)*v-.047f-.384f*s(16,32,dt)*v;
  V q=xz(a)*(r+.068f*sinf(a*6+v))+Y*h;
  return Vertex{q-X*.156f,silk,q};
 },true);
 for(int i=0;i<175;i++){
   float a=tau*rnd(791*i+11),v=dt-rnd(i*29)*14;
   if(v<0)continue;
   float r=.159f+(.022f+.057f*rnd(i+911))*v;
   float rate=.047f+.129f*rnd(i+135);
   float h=rate*v-.0043f*sq(v);
   if(h<-.06f)continue;
   V pos=xz(a)*r+Y*h-X*.156f;
   float rad=.013f+.032f*rnd(i+354);
   V t=xz(a)*.062f+Y*(rate-.0086f*v);
   d.ell(SPRAY,pos,{rad,rad,rad*(1+len(t)*5)},silk,orient(t),9);
 }
}
void set(Stage&d){
 float t=smooth5(7,101,d.frame);
 V interest=mix(V{-1.31f,1.303f,0},V{-.04f,.025f,0},t);
 d.view(mix(V{1.88f,9.39f,6.45f},V{-.03f,12.74f,2.946f},t),interest,9.89f+.84f*t,interest,8.2f,-.185f*(1-t)+.054f*s(94,143,d.frame));
 d.sun({-.441f,1,-.338f},O,15.4f);
 d.softness=.028f;d.keep=1.42f;d.bloom=.058f;d.ambient=.44f;d.key={1.05f,.92f,.78f};d.sky=rgb(0xc9f3fa);d.ground=rgb(0x7ec7c5);
 d.fogAmount=.086f;d.vignette=.26f;d.grain=1.64f;
 Local site{d};
 site.box({0,-.122f,0},{37,.096f,36},silk,0,DECK);
 d.grid(WAVE,234,164,[&](float u,float v){
  float x=u*15-8,z=v*11-6;
  return Vertex{{x,poolheight(x,z,d.frame),z},sea,O};
 });
 for(float j:{-1.f,1.f}){
   site.box({6.8f*j,.041f,0},{2.76f,.26f,15.f},silk,.03f,DECK);
   site.box({0,.031f,4.46f*j},{10.82f,.28f,2.32f},silk,.043f,DECK);
   for(int i=0;i<3;i++)site.box({.0f,-.032f,(3.18f-.179f*i)*j},{10.93f,.146f-.028f*i,.183f},silk,.029f,DECK);
   site.box({.0f,.166f,j*3.472f},{10.82f,.042f,.097f},sea,.011f);
   site.box({5.561f*j,.172f,0},{.152f,.036f,13.6f},sea,.004f);
   for(int i=0;i<57;i++){
    float f=.187f*i-5.22f;
    site.rod({f,.079f,j*3.306f},{f+.084f,.079f,j*3.306f},.089f,(i/5)%2?red:silk,GLAZE,12);
   }
   for(float side:{-1.f,1.f}){
    Local ladder=site.child({(j>0?2.78f:-1.73f)+side*.466f,0,j*3.29f});
    ladder.path({{0,-.143f,-.427f*j},{0,.451f,-.427f*j},{0,.799f,-.38f*j},{0,.866f,-.071f*j},{0,.78f,.282f*j},{0,.206f,.391f*j}},.043f,chrome,STEEL);
   }
 }
 for(int j=0;j<2;j++){
  float k=4.638f+.451f*j;
  for(int i=0;i<35;i++){
   float z=-3.19f+i*.182f,y=.025f+poolheight(k,z,d.frame);
   site.rod({k,y,z},{k,y,z+.161f},.091f,(i/3)%2?red:silk,GLAZE,12);
  }
 }
 Local spring{d};
 float ht=terminal(d.frame);
 d.grid(BOARD,43,28,[&](float u,float v){
   float a=tau*v;float z=.474f*signpow(cosf(a),.234f),y=.061f*signpow(sinf(a),.335f);
   V p={-6.21f+3.095f*u,1.155f+(ht-1.21f)*sq(u)+y,z};
   return Vertex{p,amber,p};
 },false,true);
 site.box({-3.116f,ht-.052f,0},{.036f,.119f,.932f},silk,.014f);
 for(float k:{-1.f,1.f}){
  site.bar({-5.85f,.221f,.38f*k},{-5.85f,1.104f,.38f*k},.116f,indigo);
  site.path({{-6.06f,1.163f,.434f*k},{-5.99f,1.551f,.457f*k},{-5.52f,1.634f,.461f*k},{-4.989f,1.616f,.461f*k},{-4.94f,1.138f,.428f*k}},.039f,chrome,STEEL);
 }
 swimmer(d);splash(d);
}
}
