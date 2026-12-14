#pragma once
#include "lens.hpp"
enum Material{CLOTH=1,NET,CANE,BURNER,LINING,PASSENGER,RIDGE,FIR,GEESE};
V ochre=col(0xf4b943),pearl=col(0xffebbc),crimson=col(0xbf2126),saffron=col(0xf46719),blue=col(0x137484),plum=col(0x441d38),navy=col(0x153054),cypress=col(0x0c3633),twine=col(0x4e3523),braid=col(0xbc7939);
V sun=unit(V(1,.48f,-.789f)),gold(1,.598f,.247f);
float peak(float x,float m,float w){return gauss((x-m)/w);}
struct Balloon{
 Stage&S;
 float t,scale,flame;
 bool close;
 V center;
 Axes R;
 int panels;
 V world(V p)const{return center+R(p*scale);}
 Balloon(Stage&S,float t,bool close):S(S),t(t),close(close){
  scale=close?1.f:1.631f;
  panels=close?24:21;
  float k=t-3.04f;
  float lift=ss(3.066f,5.497f,t);
  center=close?V(-1.312f*k,.437f+.214f*lift+.041f*sin(2.033f*t),.53f*k)
              :V(2.11f*k,2.136f-.295f*k+.176f*sin(1.358f*t),-130.f-2.07f*k);
  float sway=close?.045f*sin(1.69f*t):.036f*sin(1.37f*t+.87f);
  R=Axes{}.turn(Y,(close?.33f:1.8f)+(close?.174f:-.129f)*t).turn(Z,sway).turn(X,.021f*cos(t*1.65f));
  flame=(close?ss(2.14f,2.46f,t)-ss(3.39f,3.791f,t):ss(.26f,.49f,t)-ss(1.05f,1.33f,t))*(.89f+.064f*sin(27*t)+.046f*sin(51*t));
 }
 void rope(V a,V b,float r,V c=twine,int mat=NET){
  S.pipe(2,7,[&](float u){return Point{world(mix(a,b,u)),c,scale*r,mat};});
 }
 void ring(V center,V x,V y,float r,V c=twine){
  S.pipe(38,8,[&](float u){return Point{world(center+x*cos(TAU*u)+y*sin(TAU*u)),c,r*scale,NET};});
 }
 V radial(float u,float v)const{
  float a=TAU*u;
  V q=v<.38f?bez(V(.324f,-2.415f,0),V(.565f,-1.83f,0),V(2.231f,-.865f,0),V(2.231f,.557f,0),v/.38f):
    bez(V(2.231f,.557f,0),V(2.231f,1.841f,0),V(1.296f,2.648f,0),V(0,2.648f,0),(v-.38f)/.62f);
  float seam=abs(sin(PI*u*panels));
  float b=1-.025f*pow(1-seam,1.23f);
  q.x*=b;
  q.y+=.046f*(seam-.5f)*ss(.7f,.91f,v)*ss(1,.91f,v);
  return V(q.x*cos(a),q.y,q.x*sin(a));
 }
 void basket(){
  // The wickerwork is bound to a light trestle. The passengers sit below the flame.
  for(int side=0;side<4;side++){
   V n=rot(Z,Y,side*PI*.5f),e=cross(Y,n);
   S.mesh(21,16,[&](float u,float v){
    V p=(n+e*(2*u-1))*(.229f+.034f*v)+Y*(-3.595f+.428f*v);
    return Point{world(p),braid,V(u,v,0),CANE};
   });
   V a=(n+e)*.261f;
   rope(a-Y*3.171f,a-Y*2.782f,.022f);
   rope((n-e)*.261f-Y*3.171f,a-Y*3.171f,.034f);
   rope((n-e)*.226f-Y*3.561f,(n+e)*.226f-Y*3.561f,.029f);
   rope(a-Y*2.782f,(n-e)*.261f-Y*2.782f,.016f);
   for(int i=0;i<4;i++){
    V q=radial((side*4+i)/16.f,.014f);
    rope(a-Y*2.783f,q,.006f);
   }
  }
  S.oval(world(-Y*3.579f),V(.313f,.048f,.313f)*scale,twine,NET,R,16);
  S.oval(world(-Y*2.742f),V(.136f,.092f,.136f)*scale,navy,NET,R,21);
  for(float i:{-1.f,1.f}){
   V p=V(.105f*i,-3.101f,.058f*i);
   S.oval(world(p),V(.084f,.143f,.09f)*scale,close?navy:plum,PASSENGER,R,18);
   S.oval(world(p+Y*.159f),V(.058f,.072f,.056f)*scale,twine,PASSENGER,R,17);
  }
  if(flame>.01f){
   S.mesh(22,17,[&](float u,float v){
    float r=.101f*(1-v)*(.54f+1.11f*sin(PI*v))*(.97f+.21f*sin(37*v+11*t));
    V p=V(cos(TAU*u)*r+.04f*sin(17*v-23*t)*v,-2.69f+(.771f*flame)*v,sin(TAU*u)*r);
    return Point{world(p),V(1.f),V(v,flame,0),BURNER};
   });
  }
 }
 void raise(){
  S.mesh(panels*16,104,[&](float u,float v){
   V p=radial(u,v);
   return Point{world(p),V(close?1.f:0.f,flame,0),V(u*panels,v,p.y),CLOTH};
  });
  ring(-Y*2.395f,X*.325f,Z*.325f,.034f,plum);
  basket();
 }
};
V fabric(V st,V N,V E,bool near,float flame){
 float u=st.x,v=st.y;
 int gores=near?24:21,index=int(u)%gores;
 float f=frac(u);
 float edge=1-ss(.013f,.044f,min(f,1.f-f));
 float band=ss(.018f,.007f,abs(frac(16*v+.5f)-.5f));
 // Double rows of cut diamonds cross alternate gores around the belly.
 V c=near?((index/2)%2?saffron:crimson):(index%3?blue:pearl);
 if(near && (index%4==1||index%4==2))c=pearl;
 c*=1.007f+.108f*(randf(index+784)-.57f);
 float x=abs(f-.5f)*2;
 if(v<.126f||v>.911f)c=near?plum:navy;
 if(v<.06f || (v>.116f&&v<.132f)||(v>.895f&&v<=.913f))c=ochre;
 if(near){
  float d=x+abs(v-.326f)/.054f;
  c=mix(c,plum,ss(1.031f,.967f,d));
  c=mix(c,ochre,ss(.741f,.672f,d));
  float a=.514f+.026f*abs(frac(u*.5f)-.5f)*2;
  if(v>a&&v<a+.029f)c=plum;
  if(v>a+.011f&&v<a+.017f)c=ochre;
 }else{
  if((v>.291f&&v<.321f)||(v>.487f&&v<.531f))c=navy;
  if(abs(v-.297f)<.006f||abs(v-.51f)<.007f)c=ochre;
 }
 float s=sin(PI*f);
 float wrinkle=noise(103*u,47*v)*.026f+noise(17*u,39*v)*.035f;
 c*=.936f+.072f*s-.29f*edge-.068f*band+wrinkle;
 float l=dot(N,sun);
 V ambient=V(.163f,.189f,.224f)*(.63f+.38f*sat(N.y));
 float transmit=ss(-.12f,.71f,l+.528f);
 V lit=c*(ambient+gold*(.83f*transmit+.831f*sat(l)));
 lit+=gold*(.53f*pow(1-sat(dot(E,N)),5.f)*sat(.14f+l));
 lit+=V(2.11f,.58f,.097f)*c*flame*expf(-.739f*(st.z+2.42f))*(.57f+.43f*s);
 return lit;
}
