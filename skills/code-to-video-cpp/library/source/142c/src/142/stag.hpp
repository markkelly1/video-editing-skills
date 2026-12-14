#pragma once
#include "lens.hpp"
enum Material { HIDE=1,HORN,VELVET,EYE,NOSE,FIR,ROCK,LAMP,FEATHER,WALL };
V black=col(0x050917),horn=col(0x111c30),mist=col(0x6795b8),rime=col(0xb9eeff);
float peak(float t,float c,float r){return gauss((t-c)/r);}
float pulse(float t,float a,float b,float c,float d){return ss(a,b,t)-ss(c,d,t);}
template<class F>void branch(Stage& S,F center,float ra,float rb,int count=19,int sides=9){
 S.pipe(count,sides,[&](float u){
  float w=mix(ra,rb,u);
  if(rb==0)w*=1-.971f*ss(.74f,1,u);
  return Point{center(u),horn,w,HORN};
 });
}
struct Stag {
 float t,raise,prick,exhale,rumble,pitch,yaw,nod;
 V poll,root,upper,lower;
 Axes A;
 Stag(float time):t(time){
  auto h=[&](float a,float b){return ss(a,b,t);};
  auto g=[&](float a,float b){return peak(t,a,b);};
  raise=h(.56,3.41);
  prick=pulse(t,.27,.61,1.11,1.89);
  exhale=pulse(t,3.09,3.64,4.24,5.18);
  rumble=exhale*(.013f*sin(22*t)+.009f*sin(9*t));
  nod=.122f*g(.65,.23)+.11f*g(4.97,.36);
  pitch=-.49f+.634f*raise+.317f*exhale-.076f*prick-.168f*h(4.47,5.69)-nod+rumble;
  yaw=-.49f+.223f*h(.73,2.86)-.239f*h(3.55,5.88)+.02f*sin(3*t);
  poll=V(.47f-.61f*raise-.26f*exhale+.127f*h(4.53,5.61),
         -2.09f+2.26f*raise+.24f*exhale-.094f*prick-.24f*h(4.55,5.72)+.021f*sin(3*t),
         .093f+.316f*h(1.47,4.13));
  A=Axes{}.turn(X,.07f*sin(2.36f*t)*raise).turn(Z,pitch).turn(Y,yaw);
  root=V(-2.65f,-3.389f,-.27f);
  lower=V(-1.84f+.313f*(1-raise),-2.59f,-.21f);
  upper=poll+V(-.866f+.145f*raise,-.39f-.481f*raise,-.28f);
 }
 V head(V p)const{return poll+A(p);}
 V spine(float u)const{return bez(root,lower,upper,head(V(-.213f,-.043f,0)),u);}
 V neck(float u,float a)const{
  V v=unit(spine(u+.001f)-spine(u-.001f));
  V n=unit(cross(v,Z)),b=cross(n,v);
  float radius=.381f+.662f*pow(sat(1-u),.637f)+.036f*sin(PI*u)+.057f*exhale*sin(PI*u);
  float chest=1+.28f*ss(.16f,.91f,cos(a))*ss(.96f,.61f,u);
  return spine(u)+n*(cos(a)*chest*radius)+b*(sin(a)*radius*.71f);
 }
 V skull(float a,float u)const{
  float x=-.548f+1.913f*u;
  float h=-.037f-.419f*x-.14f*ss(.13f,.9f,u)-.018f*ss(.76f,.94f,u);
  float crown=.168f*gauss((u-.325f)/.154f);
  float bridge=.09f*gauss((u-.688f)/.19f);
  float cap=sqrt(ss(.0f,.16f,u)*ss(1,.944f,u));
  float y=.164f+.341f*gauss((u-.262f)/.291f)-.029f*gauss((u-.73f)/.16f)+.028f*ss(.814f,.94f,u);
  float z=.179f+.219f*gauss((u-.225f)/.283f)-.05f*gauss((u-.667f)/.117f)+.019f*ss(.736f,.94f,u);
  float f=cos(a);
  float eye=.052f*gauss((u-.411f)/.079f)*gauss((f-.237f)/.36f);
  return head(V(x,h+f*(y+crown*.36f+bridge*ss(-.11f,.59f,f))*cap,
                (z+eye)*sin(a)*cap));
 }
 V nose()const{return head(V(1.345f,-.711f,.139f));}
 void antler(Stage&S,float d)const{
  auto P=[&](float x,float y,float z){return head(V(x-.057f*d-.096f*d*sq(y*.43f),y*(1+.049f*d)-.074f*sq(x),z*d));};
  V start=P(.028f,.293f,.21f),p=P(-.38f,.86f,.627f),b=P(-1.337f,1.253f,1.082f),q=P(-1.962f,2.23f,1.188f);
  auto section=[&](V a,V b,V c,V e,float r,float tip=0.f){
   branch(S,[&](float u){return bez(a,b,c,e,u);},r,tip,24,11);
  };
  section(start,P(.017f,.676f,.359f),P(-.23f,.831f,.561f),p,.119f,.088f);
  V c=P(-.76f,.927f,.777f),e=P(-1.08f,1.027f,.968f);
  section(p,c,e,b,.089f,.063f);
  V m=P(-1.821f,1.6f,1.141f),n=P(-2.04f,1.82f,1.216f);
  section(b,m,n,q,.068f);
  section(bez(start,P(.017f,.676f,.359f),P(-.23f,.831f,.561f),p,.47f),
      P(.224f,.769f,.576f),P(.584f,.80f,.65f),P(.738f,1.145f+.137f*d,.687f),.072f);
  section(bez(start,P(.017f,.676f,.359f),P(-.23f,.831f,.561f),p,.79f),
      P(.043f,1.06f,.674f),P(.123f,1.28f,.814f),P(.12f+.15f*d,1.542f,.747f),.071f);
  if(d>0)section(bez(p,c,e,b,.31f),P(-.435f,1.106f,.963f),P(-.282f,1.422f,.894f),P(-.36f+.073f*d,1.813f+.131f*d,1.02f),.079f);
  section(bez(p,c,e,b,.79f),P(-1.05f,1.443f,.884f),P(-.731f,1.693f,.996f),P(-.78f-.061f*d,2.09f+.14f*d,1.079f),.075f);
  if(d>0)section(bez(b,m,n,q,.17f),P(-1.495f,1.65f,1.142f),P(-1.394f,1.941f,1.207f),P(-1.514f+.141f*d,2.368f+.087f*d,1.25f),.061f);
  section(bez(b,m,n,q,.47f),P(-2.03f,1.638f,1.129f),P(-2.20f,1.683f,1.20f),P(-2.448f,1.961f-.092f*d,1.28f),.047f);
  if(d>0)section(bez(p,c,e,b,.59f),P(-.83f,1.081f,1.23f),P(-.773f,1.284f,1.31f),P(-.804f,1.408f,1.49f),.038f);
  S.oval(start,V(.162f,.129f,.132f),horn,HORN,A,21);
 }
 void model(Stage& S)const{
  S.oval(root-X*.496f,V(1.964f,1.48f,.918f),black,HIDE,Axes{}.turn(Z,-.178f),58);
  S.mesh(78,71,[&](float a,float u){V p=neck(u,a*TAU);return Point{p,black,V(a,u,0),HIDE};});
  S.mesh(82,88,[&](float v,float u){V p=skull(v*TAU,u);return Point{p,black,V(u,v,0),HIDE};});
  S.oval(head(V(1.279f,-.723f,0)),V(.159f,.154f,.191f),black,NOSE,A.turn(A.z,-.31f),39);
  S.mesh(47,39,[&](float a,float u){
   float r=sin(PI*pow(u,.761f));
   V p=bez(V(-.146f,-.281f,0),V(.361f,-.629f,0),V(.851f,-.833f-.226f*exhale,0),V(1.237f-.083f*exhale,-.895f-.255f*exhale,0),u);
   float w=.144f+.107f*gauss((u-.217f)/.195f);
   p+=V(0,1.05f*cos(TAU*a),sin(TAU*a))*(w*sqrt(sat(r))+.016f);
   return Point{head(p),black,p,HIDE};
  });
  for(float d:{-1.f,1.f}){
   S.oval(head(V(.251f,.029f,d*.376f)),V(.112f,.084f,.061f),black,EYE,A.turn(A.z,-.246f),22);
   S.oval(head(V(.177f,.127f,d*.33f)),V(.171f,.056f,.037f),black,HIDE,A.turn(A.z,-.041f),21);
   S.oval(head(V(1.28f,-.689f,.17f*d)),V(.066f,.041f,.041f),black,NOSE,A,17);
   float a=-.172f+.751f*prick+.407f*raise-.337f*exhale+.13f*d*sin(3*t+d);
   V ear=V(-.239f,.179f,.258f*d),end=ear+V(-.768f*cos(a),.328f+.599f*sin(a)+.147f*d,.36f*d);
   V y=unit(cross(end-ear,Z)),z=unit(cross(y,end-ear));
   S.mesh(24,27,[&](float v,float u){
    float r=powf(sat(sin(PI*u)),.651f)*(1-.47f*u);
    V p=mix(ear,end,u)+Y*.083f*sin(PI*u)+r*(y*.209f*cos(TAU*v)+z*.112f*sin(TAU*v));
    return Point{head(p),black,p,HIDE};
   });
   antler(S,d);
  }
 }
 void fur(Stage& S)const{
  RNG R{92651};
  for(int i=0;i<43307;i++){
   float a=TAU*R.r(),u=R.r();
   bool face=i>=27234;
   V p=face?skull(a,u):neck(u,a);
   V v=face?unit(skull(a,u+.002f)-skull(a,u-.002f)):unit(spine(u+.002f)-spine(u-.002f));
   V n=face?unit(cross(skull(a+.004f,u)-skull(a-.004f,u),v)):unit(p-spine(u));
   if(face&&dot(n,p-poll)<-.1f)n=-n;
   float h=face?.062f*ss(.89f,.42f,u):.126f+.161f*ss(.47f,.92f,cos(a));
   V g=unit(-v*.71f-Y*.81f+n*.53f+R.v()*.31f);
   V e=p+g*h*R.span(.56f,1.46f);
   V c=mix(black,col(0x80a6c5),.19f*sat(dot(n,unit(V(.3f,.74f,-.69f))))*R.r());
   S.hair(p-n*.015f,e,.0046f,c,.76f,true);
  }
 }
};
