#pragma once
#include "stag.hpp"
float ridge(float x,float z){
 float a=z>5.5f?1:.0f;
 return -2.08f-.23f*a+.181f*fbm(x*.77f,z*2,3)+.419f*gauss((x-2.631f)/1.028f)+.179f*gauss((x+3.12f)/1.71f);
}
void pine(Stage &S,RNG &R,V foot,float h,V c){
 float wind=R.s()*.041f;
 V top=foot+V(wind*h,h,0);
 S.pipe(4,5,[&](float u){return Point{mix(foot,top,u),c,.029f*h*(1-u),FIR};});
 float phase=R.r()*TAU;
 for(int k=0;k<16;k++){
  float u=.091f+.056f*k;
  V p=mix(foot,top,u);
  float w=h*(.197f-.176f*u)*R.span(.84f,1.37f);
  for(int j=0;j<5;j++){
   float a=(j+k*.56f)*TAU/5+phase;
   V q=p+V(cos(a)*w,-R.span(.017f,.139f)*h,sin(a)*w);
   V b=V(-sin(a),0,cos(a))*(w*.34f);
   Point A{p+Y*.102f*h,c,0,FIR},B{q,c,0,FIR},C{p+b,c,0,FIR},D{p-b,c,0,FIR};
   S.triangle(A,B,C);S.triangle(A,B,D);
  }
 }
}
void ridgeLine(Stage& S){
 RNG R{36821};
 for(float z:{3.34f,4.63f,5.33f,6.78f}){
  S.mesh(294,3,[&](float u,float v){
   float x=13*(u-.5f);
   return Point{V(x,ridge(x,z)-1.8f*v,z+v),black,0,ROCK};
  });
  for(int i=0;i<176;i++){
   float x=R.span(-5.87f,5.97f),y=ridge(x,z);
   float size=.26f+(.34f+.311f*ss(1,4,abs(x)))*R.r();
   size*=.81f+.29f*R.s();
   if(z>4&&abs(x-2.384f)<.58f)size*=.19f;
   pine(S,R,V(x,y-.053f,z),size,black);
  }
 }
 // A single fire behind two front windows puts a human unit under the crown.
 float x=2.412f,z=5.41f,y=ridge(x,z)-.086f;
 auto plane=[&](V a,V b,V c,V d,V base,int tag){
  S.face({a,base,0,tag},{b,base,0,tag},{c,base,0,tag},{d,base,0,tag});
 };
 auto P=[&](float i,float j,float k){return V(x+i,y+j,z+k);};
 for(float d:{-1.f,1.f}){
  plane(P(-.21f,0,.134f*d),P(.21f,0,.134f*d),P(.21f,.255f,.134f*d),P(-.21f,.255f,.134f*d),black,WALL);
  plane(P(-.222f,.235f,.156f*d),P(.222f,.235f,.156f*d),P(.222f,.371f,0),P(-.222f,.371f,0),horn,WALL);
  plane(P(.211f*d,0,.134f),P(.211f*d,.25f,.134f),P(.211f*d,.25f,-.134f),P(.211f*d,0,-.134f),black,WALL);
  float m=.101f*d;
  for(float s:{-1.f,1.f})plane(P(m+.004f*s,.128f,.14f),P(m+.045f*s,.128f,.14f),P(m+.045f*s,.193f,.14f),P(m+.004f*s,.193f,.14f),V(2.38f,.788f,.193f),LAMP);
 }
 S.pipe(3,4,[&](float u){return Point{P(-.136f,.277f+u*.167f,.012f),black,.037f,WALL};});
}
void flock(Stage& S,float t){
 RNG R{29133};
 for(int i=0;i<28;i++){
  float age=t-R.span(1.09f,2.66f);
  float x=R.span(.64f,2.67f),y=R.span(-2.56f,-1.84f),z=R.span(-2.53f,-.64f);
  float v=R.span(.47f,1.219f),d=R.span(.81f,1.33f),s=R.span(.076f,.167f);
  float h=R.span(1.19f,2.786f);
  float w=R.span(19.7f,27.11f),a=R.r()*TAU;
  if(age<0)continue;
  V p=V(x+age*v-.47f*sin(age*1.77f),y+h*(1-expf(-d*age))+.247f*age+.127f*sin(3*age+a),z+.42f*sin(age));
  float flap=sin(w*age+a)*.84f+.221f;
  Axes A=Axes{}.turn(Y,-.479f+.49f*cos(age*1.79f+a)).turn(Z,.47f*expf(-age)+.21f*sin(age*4+a));
  S.oval(p,V(.33f,.083f,.156f)*s,black,FEATHER,A,9);
  for(float d:{-1.f,1.f}){
   S.mesh(5,1,[&](float u,float v){
    float angle=flap+.41f*sin(4*u-.2f);
    V q=V(-.238f*sq(u)+(.159f-.151f*sq(u))*(2*v-1),.61f*sin(angle)*u+.104f*sin(u*PI),d*(.096f+.701f*u*cos(angle)));
    return Point{p+A(q*s),black,0,FEATHER};
   });
  }
 }
}
