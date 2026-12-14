#pragma once
#include "city.hpp"
struct Car: Set {
 float t,s; V nose,tail,head,forward;
 Car(Frame& r,float t):Set(r),t(t),s(17.f-8.f*t){
  configure();
  V front=track(s-3.05f).o,rear=track(s+3.05f).o;
  V z=norm(rear-front),x=cross(Y,z);
  a={(rear+front)*.5f,x,Y,z};
  nose=a.p(0,0,-4.98f);tail=a.p(0,0,4.98f);
  head=a.p(0,1.151f,-5.145f); forward=-z;
 }
 V glint(V p,V n)const{
  V m=refl(norm(p-r.eye),n);
  float side=m.x>0?1:-1,d=(side*7.88f-p.x)/(m.x+.00001f);
  V q=p+m*min(d,75.f);
  float u=q.z/6.8f,v=q.y;
  V c=mix(V(.06,.21,.239),V(.34,.137,.044),.5f+.48f*cosf(3.2f*u));
  float a=bump((v-2.66f)*1.9f)+.49f*bump((v-3.66f)*4.8f);
  float strip=bump((fr(u+.31f)-.52f)*22);
  V stripe=(side>0?aqua:cherry)*strip*S(8,5,v);
  return c*(.036f+a*.74f)+stripe*.61f+blue*S(.03f,.65f,m.y)*.13f;
 }
 // Rolled corner sections, tapered fenders and a narrow polished brass moulding.
 void band(float y,float Y1,float w,float W,float l,float L,V paint,float gloss){
  r.mesh(100,2,[&](float u,float v){
   float theta=u*TAU,cs=cosf(theta),sn=sinf(theta),rx=mix(w,W,v),rz=mix(l,L,v);
   float A=cs*rx,B=sn*rz,tt=min((rx-.28f)/(fabsf(A)+1e-6f),(rz-.28f)/(fabsf(B)+1e-6f));
   V offset={A*tt,0,B*tt};
   V n=norm(V(copysignf(S(rx-.51f,rx-.282f,fabsf(offset.x)),A),0,copysignf(S(rz-.59f,rz-.282f,fabsf(offset.z)),B)));
   V q=offset+n*.28f+Y*mix(y,Y1,v);q.z+=copysignf(.093f*n.z*n.z*(1-sq(q.x/rx)),B);
   n.y=-((W-w)*fabsf(n.x)+(L-l)*fabsf(n.z))/(Y1-y);
   n.x+=fabsf(n.z)*q.x*.164f;
   n=norm(a.d(n));V p=a.p(q);
   return r.pt(p,light(p,n,paint,gloss)+glint(p,n)*(.09f*gloss));
  });
 }
 void ring(V o,float radius,float thick,V col){
  V b;
  for(int k=0;k<=40;k++){
   V p=o+V(cosf(TAU*k/40),sinf(TAU*k/40),0)*radius;
   if(k)rod(b,p,thick,col,6);
   b=p;
  }
 }
 void render(){
  constexpr V lacquer{.691,.016,.0065},cream{.89,.691,.407},metal{.125,.13,.123},brass{.73,.39,.09};
  for(int j:{-1,1}){
   Axis prev=a;
   float k=s+j*3.05f;
   a=track(k);block({0,.38f,0},{1.86f,.32f,1.79f},metal*.45f);
   for(int side:{-1,1})for(int x:{-1,1}){
    float u=gauge*.5f*x;
    V p={u,.337f,.577f*side};
    r.tube(a.p(p-X*.093f),a.p(p+X*.093f),.336f,.336f,[&](V p,V n,float v){return light(p,n,metal,.61f);},20);
    orb(p,{.119f,.314f,.314f},ink*3);
    orb(p+X*(x*.113f),{.069f,.122f,.122f},V(.053,.052,.048));
    for(int h=0;h<6;h++){
     float ang=h*TAU/6+k/.335f;
     orb(p+V(x*.116f,.194f*cosf(ang),.194f*sinf(ang)),V(.022f),metal*.46f,6);
    }
   }
   a=prev;
  }
  block({0,.493f,0},{1.94f,.263f,9.77f},metal*.4f);
  block({0,.70f,0},{2.24f,.13f,9.59f},metal);
  for(int side:{-1,1}){
   for(int i=0;i<24;i++){
    float z=-4.64f+i*.396f;
    block({side*1.021f,.479f,z},{.103f,.178f,.318f},metal*.51f);
   }
  }
  band(.52f,.68f,1.065f,1.135f,4.8f,4.89f,metal*.3f,.84f);
  band(.68f,.742f,1.154f,1.156f,4.919f,4.92f,brass,.82f);
  band(.74f,1.551f,1.136f,1.158f,4.9f,4.92f,lacquer,1.14f);
  band(.861f,.882f,1.146f,1.148f,4.925f,4.925f,cream,.64f);
  band(1.486f,1.51f,1.168f,1.17f,4.938f,4.938f,brass,.56f);
  band(1.54f,1.632f,1.176f,1.161f,4.94f,4.925f,cream,.34f);
  band(2.81f,3.114f,1.156f,1.15f,4.914f,4.908f,cream,.42f);
  band(3.087f,3.152f,1.202f,1.215f,4.988f,4.986f,metal,.87f);
  band(3.148f,3.244f,1.217f,1.16f,4.983f,4.91f,metal*.55f,.8f);
  band(3.23f,3.427f,1.161f,.904f,4.912f,4.629f,metal*.61f,.94f);
  block({0,3.427f,0},{1.82f,.072f,9.29f},metal*.41f);
  // Passenger compartment is lit independently of the outer ironwork.
  box({0,2.9f,0},{2.21f,.145f,9.71f},amber*.72f);
  for(int side:{-1,1}){
   box({side*.72f,2.799f,0},{.1f,.031f,9.52f},amber*2.91f);
   box({side*.865f,1.66f,0},{.139f,.45f,6.34f},V(.163,.068,.02));
   rod({side*.73f,2.684f,-4.76f},{side*.73f,2.684f,4.76f},.022f,amber*.31f);
   for(int i=-5;i<=5;i++){
    float z=.84f*i;
    block({side*1.107f,2.22f,z},{.103f,1.27f,.084f},cream);
    box({side*1.068f,2.22f,z},{.041f,1.28f,.127f},amber*.126f);
    rod({side*1.164f,1.649f,z},{side*1.164f,2.795f,z},.012f,snow*.43f);
    rod({side*.733f,2.686f,z},{side*.733f,2.41f,z},.013f,ink*2);
    ring({side*.733f,2.375f,z},.054f,.011f,amber*.71f);
    if(i%4==0)rod({side*.73f,1.095f,z},{side*.73f,2.74f,z},.021f,brass*.64f);
   }
   block({side*1.128f,2.523f,0},{.062f,.038f,9.49f},brass);
   for(int j:{-1,1}){
    block({side*1.059f,2.24f,j*4.747f},{.161f,1.3f,.263f},cream);
    block({side*.919f,2.24f,j*4.868f},{.218f,1.3f,.096f},cream);
    block({side*.371f,2.24f,j*4.897f},{.075f,1.32f,.101f},cream);
    block({0,2.562f,j*4.89f},{1.841f,.057f,.091f},brass);
   }
   for(int j:{-1,1}){ // Sliding doors
    for(float v:{3.36f,3.844f,4.23f}){
     block({side*1.18f,1.722f,j*v},{.053f,2.231f,.067f},metal,.8f);
    }
    block({side*1.18f,.604f,j*3.821f},{.178f,.084f,1.06f},metal,.92f);
   }
   for(int k=0;k<43;k++){
    orb({side*1.169f,1.402f,k*.214f-4.51f},{.013f,.014f,.014f},brass*.38f,5);
   }
  }
  RNG rng{21061};
  for(int k=0;k<12;k++){
   V p={rng(-.78,.76),rng(1.82,2.14),-3.4f+k*.63f};
   if(!k)p={-.18f,2.206f,-4.328f}; // Motorman against the saloon lights
   V hair=ink*rng(.49,4.16),coat=mix(V(.008,.013,.019),V(.091,.048,.032),rng());
   orb(p-Y*.454f,{.275f,.341f,.164f},coat,13);
   orb(p-Y*.27f,{.209f,.136f,.177f},coat,12);
   orb(p-Y*.152f,{.069f,.141f,.081f},coat,11);
   orb(p,{.118f,.166f,.138f},amber*rng(.076f,.185f),13);
   orb(p+V(0,.05,.022),{.128f,.131f,.144f},hair,14);
   if(!k){
    orb(p+V(0,.136,-.048),{.149f,.057f,.166f},ink,14);
    orb(p+V(0,.101,-.132),{.143f,.021f,.16f},ink,14);
    orb(p+V(.026,-.005,-.142),{.023f,.03f,.036f},amber*.24f,9);
   }
  }
  box({0,2.99f,-5.021f},{1.526f,.405f,.143f},ink);
  box({0,2.99f,-5.105f},{1.457f,.32f,.05f},amber*.061f);
  word("7  CENTRAL",{0,2.99f,-5.144f},.156f,amber*2.56f);
  for(int j:{-1,1}){
   for(int side:{-1,1}){
    V b={side*.788f,1.176f,j*4.996f};
    orb(b,{.081f,.081f,.073f},j<0?fire*3.41f:cherry*8,16);
    ring(b,.088f,.016f,brass*.53f);
    rod({side*.954f,2.568f,j*4.922f},{side*1.361f,2.536f,j*5.026f},.018f,ink*3);
    block({side*1.354f,2.429f,j*5.048f},{.133f,.232f,.068f},metal,.8f);
   }
   block({0,.566f,j*5.03f},{2.013f,.165f,.25f},metal,.98f);
   block({0,.444f,j*5.105f},{.507f,.209f,.25f},metal*.23f);
  }
  // Recessed dash, bumper grilles and a coachbuilder's pinstripe.
  box({0,1.735f,-4.743f},{1.745f,.225f,.226f},V(.027,.012,.009));
  for(int side:{-1,1}){
   for(int i=0;i<4;i++){
    block({side*.633f,.937f+.046f*i,-4.982f},{.26f,.02f,.046f},metal*.81f);
   }
   for(int i=0;i<4;i++){
    V p={side*1.166f,1.234f,-2.61f+i*1.746f};
    rod(p-Y*.239f,p+Y*.197f,.005f,metal*.12f);
   }
   for(int i=0;i<3;i++){
    box({side*1.165f,1.23f-.055f*i,.4f},{.022f,.02f,1.04f-.18f*i},amber*.297f);
   }
   orb({side*1.168f,1.185f,.4f},{.037f,.166f,.166f},V(.687f,.332f,.042f),24);
   orb({side*1.192f,1.185f,.4f},{.022f,.129f,.129f},V(.181f,.016f,.011f),20);
   orb({side*1.215f,1.185f,.4f},{.014f,.061f,.061f},amber*.728f,17);
  }
  V b={0,1.146f,-5.104f};
  orb(b,{.221f,.221f,.124f},ink,24);
  ring(b-Z*.091f,.198f,.032f,amber*.39f);
  orb(b-Z*.119f,{.166f,.166f,.046f},amber*40,20);
  word("82",{.402f,1.094f,-5.035f},.132f,amber*.54f);
  for(int side:{-1,1}){
   float alpha=.18f*sinf(t*4.8f);
   rod({side*.44f,1.636f,-4.989f},{side*.43f+alpha,2.206f,-4.984f},.012f,ink);
   rod({side*.424f+alpha,1.81f,-4.988f},{side*.436f+alpha,2.431f,-4.989f},.016f,ink);
   for(int j=0;j<3;j++)block({0,3.5f,j*2.17f-2.14f},{1.286f,.187f,1.105f},metal*.63f);
   for(int j:{-1,1}){
    float x=.416f*j;
    rod({x,3.571f,.104f},{x,4.379f,1.539f},.031f,ink*2);
    rod({x,4.379f,1.539f},{x,5.348f,.054f},.026f,ink*3);
   }
  }
  rod({-.94f,5.342f,.054f},{.94f,5.342f,.054f},.043f,ink*2);
  // Finish with a transparent layer above the existing interior depth.
  auto pane=[&](V o,V u,V v,V n,int N){
   if(dot(a.d(n),r.eye-a.p(o))<=0)return;
   r.mesh(N,13,[&](float x,float y){
    V p=a.p(o+u*(2*x-1)+v*(2*y-1));
    V nn=norm(a.d(n+norm(u)*(.024f*sinf(37*x))));
    return r.pt(p,glint(p,nn)*1.42f+V(.006,.033,.04));
   });
  };
  r.opacity=.546f;
  for(int sign:{-1,1}){
   pane({sign*1.128f,2.22f,0},Z*4.768f,Y*.62f,X*sign,132);
   pane({0,2.22f,sign*4.873f},X*.998f,Y*.62f,Z*sign,37);
  }
  r.opacity=1;
 }
};
