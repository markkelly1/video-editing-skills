#pragma once
#include "lens.hpp"
enum Material { OAK=1,HAY,BRASS,GRAPHITE,COIL,STEM,DOWN,SHELL,MEMBRANE,PUPIL,BILL,SLIT };
V tungsten=V(1,.407f,.112f),dark=col(0x1e1714),straw=col(0xe5a935),shell=col(0xffdeb4),
  chick=col(0xfcd55d),apricot=col(0xf58c28),brass=col(0xb2843a),clay=col(0x8f5230);
V lamp(1.165f,1.201f,.263f),egg(-.649f,.814f,0);
float peak(float t,float a,float w){return gauss((t-a)/w);}
float brace(float t,float a,float b,float c,float d){return ss(a,b,t)-ss(c,d,t);}
void tidelamp(Stage&S){
 S.cast=false;
 V foot(lamp.x,0,lamp.z);
 auto turn=[&](float from,float to,float low,float high,V c,int m){
  S.mesh(69,3,[&](float u,float v){
   float r=mix(low,high,v),a=u*TAU;
   V p=foot+V(sin(a)*r,mix(from,to,v),cos(a)*r);
   return Point{p,c,p,m};
  });
 };
 auto rib=[&](float y,float r,float w,V c,int m){
  S.pipe(49,8,[&](float u){
   return Point{foot+V(sin(u*TAU)*r,y,cos(u*TAU)*r),c,w,m};
  });
 };
 S.pipe(58,10,[&](float u){
  return Point{foot+V(2.67f*u,.053f,.21f*sin(6*u)-.54f*u),dark,.039f,GRAPHITE};
 });
 turn(.0f,.127f,.459f,.446f,clay,OAK);
 turn(.127f,.15f,.446f,.389f,clay,OAK);
 turn(.15f,.161f,.389f,0.f,clay,OAK);
 rib(.067f,.449f,.021f,brass,BRASS);
 turn(.161f,.218f,.29f,.271f,dark,GRAPHITE);
 turn(.218f,.273f,.271f,.191f,dark,GRAPHITE);
 turn(.27f,.431f,.187f,.161f,brass,BRASS);
 rib(.224f,.256f,.017f,brass,BRASS);
 rib(.414f,.176f,.019f,brass,BRASS);
 turn(.43f,.52f,.154f,.153f,dark,GRAPHITE);
 turn(.51f,.766f,.151f,.172f,brass,BRASS);
 for(int i=0;i<7;i++)rib(.52f+.033f*i,.168f+.002f*i,.014f,brass,BRASS);
 S.oval(foot+V(0,.657f,0),V(.192f,.087f,.192f),brass,BRASS,{},42);
 S.oval(foot+V(0,.761f,0),V(.164f,.044f,.164f),dark,GRAPHITE,{},28);
 // Support wires and the incandescent double V.
 for(float d:{-1.f,1.f}){
  S.pipe(13,6,[&](float u){
   V p=bez(foot+V(.074f*d,.76f,.01f),foot+V(.091f*d,.93f,.01f),
     lamp+V(d*.229f,-.15f,0),lamp+V(d*.221f,.066f,0),u);
   return Point{p,brass,.006f,STEM};
  });
 }
 S.pipe(7,7,[&](float u){return Point{foot+V(0,.735f+.539f*u,0),brass,.006f,STEM};});
 for(int i=0;i<4;i++){
  float a=-.221f+i*.1105f;
  S.pipe(55,6,[&](float v){
   float y=mix(i%2?-.114f:.066f,i%2?.066f:-.114f,v);
   V p=lamp+V(a+.1105f*v+.0051f*sin(27*PI*v),y,.0051f*cos(27*PI*v));
   return Point{p,V(1),.0071f,COIL};
  });
 }
}
void bench(Stage& S){
 for(int j=-8;j<9;j++){
  float z=j*.559f;
  auto p=[&](float x,float y,float z){return Point{V(x,y,z),clay,V(x,y,z),OAK};};
  S.face(p(-5,0,z),p(5,0,z),p(5,0,z+.553f),p(-5,0,z+.553f));
  S.face(p(-5,0,z),p(5,0,z),p(5,-.076f,z),p(-5,-.076f,z));
  float x=j*.716f;
  S.face(p(x,-.1f,-1.09f),p(x+.701f,-.1f,-1.09f),p(x+.701f,3.6f,-1.09f),p(x,3.6f,-1.09f));
 }
 RNG R{1735};
 for(int i=0;i<431;++i){
  float a=R.r()*TAU,r=R.span(.294f,.71f),h=R.span(.01f,.239f)*ss(.21f,.592f,r);
  V q=V(cos(a),0,sin(a)),d=cross(Y,q);
  V c=straw*R.span(.18f,.83f);
  V p=V(egg.x,h,0)+q*r;
  float len=R.span(.264f,.772f),rise=R.s()*.136f,width=R.span(.006f,.018f);
  S.pipe(7,5,[&](float u){
   V b=p+d*((u-.5f)*len)-q*sq(u-.5f)*.236f+Y*(rise*u-.047f*sin(PI*u));b.y=max(.015f,b.y);
   return Point{b,c,width*(1-.72f*u),HAY};
  });
 }
}
struct Hatch {
 float t,emerge,rock,roll,shift,lift,headAngle,jump,blink,peek,chirp,glance,nod;
 V tip,base,head,tail;
 Axes A,C,B;
 Hatch(float time):t(time){
  auto h=[&](float a,float b){return ss(a,b,t);};
  auto g=[&](float m,float r){return peak(t,m,r);};
  auto b=[&](float a,float b,float c,float d){return brace(t,a,b,c,d);};
  float crack=h(.71,1.29);
  float wind=sin(16*t)*g(.63,.34)+.64f*sin(21*t)*g(1.41,.25);
  lift=.071f*g(.53f,.128f)+.076f*g(1.06f,.16f)+.092f*g(1.59f,.23f)+.024f*crack;
  emerge=h(1.78,2.66);
  jump=.071f*g(2.72,.177f)+.096f*g(3.62,.128f);
  peek=h(2.41,3.27);
  glance=h(3.68,4.66);
  chirp=.62f*g(4.73,.088f)+g(4.98,.11f)+.37f*g(5.37,.1f);
  nod=.11f*g(3.31,.18f)+.063f*g(4.59,.21f)-.039f*chirp;
  blink=(1-b(2.82,2.937,3.0,3.163))*(1-b(3.43,3.56,3.69,3.83))*(1-b(5.16,5.25,5.34,5.54));
  rock=.117f*wind+.081f*emerge-.109f*h(3.42,3.89)+.026f*sin(5*t);
  B=Axes{}.turn(Z,rock);
  base=egg+V(-.029f*wind,.015f*abs(wind),0);
  headAngle=.126f*wind-.191f*peek+.49f*h(3.09,3.72)-.33f*h(3.71,4.19)+.217f*h(5.05,5.63);
  head=V(egg.x-.05f+.067f*emerge+.17f*glance+.031f*sin(4.7f*t),.653f+.722f*emerge+jump-nod,.027f+.029f*glance);
  A=Axes{}.turn(Z,headAngle).turn(X,.28f-.24f*peek-.163f*glance-.065f*chirp).turn(Y,.11f+.343f*peek+.531f*glance);
  float slide=h(3.236,3.993);
  float air=h(3.584,4.151);
  roll=rock+.122f*wind+.157f*peek+2.51f*slide+.414f*h(3.91,4.67)+.32f*peak(t,4.23f,.153f)-.186f*g(4.54f,.179f);
  V follow=V(-.032f*peek,.249f*emerge+jump+.049f*lift-.57f*nod,.0f);
  
  C=Axes{}.turn(Z,roll).turn(X,.06f*wind-.109f*slide-.069f*peek);
  V center=base+follow+Y*(.56f+lift)+V(-1.014f*slide,.247f*sin(PI*slide)-1.529f*air*air,-.041f*slide);
  tip=center-C(Y*.56f);
  if(air>.6f){
   float ground=-.031f;
   for(int i=0;i<=30;++i){
    float a=mix(.505f,1.571f,i/30.f);
    float r=.586f*cos(a)*(1-.149f*sin(a));
    ground=max(ground,r*sqrt(sq(C.x.y)+sq(C.z.y))-.766f*C.y.y*sin(a));
   }
   tip.y=max(tip.y,ground+.003f+.076f*g(4.239f,.082f));
  }
 }
 float rim(float a)const{
  float u=a*19/TAU;
  int k=int(floorf(u));
  auto tooth=[](int k){k=(k+19)%19;return (k%2?.056f:-.056f)+.049f*(randf(k+1041)-.5f);};
  return .581f+mix(tooth(k),tooth(k+1),frac(u));
 }
 V surface(float a,float v)const{
  float r=.586f*cos(v)*(1-.149f*sin(v));
  return V(r*cos(a),.766f*sin(v),r*sin(a));
 }
 V loc(V p)const{return head+A(p);}
 void halves(Stage&S)const{
  for(int sign:{-1,1}){
   V origin=sign<0?base:tip;
   Axes R=sign<0?B:C;
   S.mesh(114,49,[&](float u,float v){
    float a=u*TAU;
    V p=surface(a,mix(rim(a),sign*.5f*PI,v));
    return Point{origin+R(p),shell,p,SHELL};
   });
   S.mesh(114,2,[&](float u,float v){
    float a=u*TAU;
    V p=surface(a,rim(a));
    return Point{origin+R(p*(1-.026f*v)),salt(),p,MEMBRANE};
   });
  }
 }
 V salt()const{return col(0xfff2ca);}
 void bird(Stage&S)const;
 void fluff(Stage&S)const;
};
void Hatch::bird(Stage& S)const{
 V belly=mix(egg,head,.21f)+V(.037f,0,-.021f);
 S.oval(belly,V(.379f,.476f,.338f),chick,DOWN,B,44);
 S.oval(head,V(.402f,.379f,.387f),chick,DOWN,A,64);
 for(float d:{-1.f,1.f}){
  V center=loc(V(.191f*d,.027f,.311f));
  Axes W=A.turn(A.y,.47f*d);
  float R=.079f;
  S.oval(center,V(R),dark,PUPIL,W,34);
  for(float sign:{-1.f,1.f}){
   auto lid=[&](float u,float v){
    float h=(u-.5f)*PI;
    float a=mix(.068f*cos(h)+sign*blink*1.26f,sign*1.85f,v);
    return center+W(V(sin(h),sin(a)*cos(h),cos(a)*cos(h))*(R+.004f+.016f*sin(v*PI)));
   };
   S.mesh(25,11,[&](float u,float v){
    V p=lid(u,v);
    return Point{p,chick,p,DOWN};
   });
   S.pipe(24,6,[&](float u){return Point{lid(u,.004f),dark,.005f*sin(PI*u),SLIT};});
  }
  float flutter=peak(t,3.78f,.171f)+.71f*peak(t,2.9f,.217f);
  V shoulder=belly+V(.273f*d,.011f+.217f*emerge,.062f),end=shoulder+V(d*(.055f+.151f*emerge+.109f*flutter),-.187f-.011f*chirp+.101f*flutter,.215f);
  S.pipe(17,12,[&](float v){
   V p=mix(shoulder,end,v)+V(.123f*emerge*d,.041f+.135f*emerge,.101f)*sin(v*PI);
   return Point{p,chick,.133f*powf(sat(1-v),.51f),DOWN};
  });
 }
 for(float d:{-1.f,1.f}){
  auto beak=[&](float a,float u){
   V q(.106f*cos(a),.062f*d*sin(a),0);
   return V(0,-.065f-.014f*u+.021f*sin(u*PI)+d*(.055f*u*chirp+.003f),.341f+.164f*u)+q*powf(1-u,.68f);
  };
  S.mesh(21,23,[&](float u,float v){
   V p=beak(u*PI,v);
   return Point{loc(p),apricot,p,BILL};
  });
  S.mesh(3,18,[&](float u,float v){
   V p=mix(beak(0,v),beak(PI,v),u);
   return Point{loc(p),dark,p,SLIT};
  });
 }
}
void Hatch::fluff(Stage&S)const{
 RNG R{4098};
 for(int i=0;i<41719;i++){
  float y=(i+.5f)*2/41719-1,r=sqrt(sat(1-y*y)),a=TAU*(i*.61803398875-floor(i*.61803398875));
  V n(r*sin(a),y,r*cos(a)),q=V(.402f,.379f,.387f)*n;
  V root=loc(q),N=A(n);
  float eye=ss(.082f,.137f,sqrt(sq(abs(q.x)-.191f)+sq(q.y-.027f)));
  float bill=ss(.076f,.177f,sqrt(sq(q.x)+sq(q.y+.064f)));
  float length=(.043f+.015f*noise3(n*3.77f)+.022f*R.s())*mix(1.f,.149f+.88f*min(eye,bill),ss(.132f,.276f,q.z));
  V dir=A(unit(n+V(.081f,.626f,-.413f)+R.v()*.381f));
  V mid=root+dir*(.56f*length),end=root+dir*length+R.v()*(length*.19f);
  // Limit down where the shell still rests on the crown.
  if(t<3.58f){
   V l=C.local(end-tip);
   if(l.y>.357f && sq(l.x)+sq(l.z)>sq(.586f*(1-.149f*l.y/.766f))*(1-sq(l.y/.766f)) && l.y>.766f*sin(rim(atan2f(l.z,l.x)+TAU)))continue;
  }
  V sun=unit(lamp-root);
  float key=.31f+.71f*sat(dot(N,sun)+.16f);
  float v=S.shade(mid,.019f,1.64f);
  V c=V(1,.523f,.153f)*((.19f+v)*key*R.span(.65f,1.45f));
  S.hair(root-N*.004f,mid,.0024f,c,.88f,true);
  S.hair(mid,end,.00184f,c*1.19f,.86f,true);
 }
}
