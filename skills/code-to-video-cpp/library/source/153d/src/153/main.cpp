#include "traffic.hpp"
struct TimeLapse{
 Stage&S;
 float t,tramX,boatX,follow;
 TimeLapse(Stage&S,float t):S(S),t(t){
  tramX=(t-3.f)*4.77f;
  boatX=13.f-4.66f*t;
  follow=(t-3.f)*1.54f;
 }
 void harbor(){
  Quay town{S,V(0)};
  town.street();
  RNG R{34902};
  for(int i=-6;i<=6;++i){
   town.center=V(i*5.49f,.001f,-13.031f);
   town.facade(i,8.796f+(i%3==0?0.f:2.96f),2.732f);
   town.center=V(i*5.49f-.87f,.071f,-8.156f);
   town.parasol(1.023f,i%2?red:azure);
   town.center=V(i*5.49f+1.514f,.002f,-7.411f);
   town.tree(i);
  }
  for(int i=-18;i<=18;++i){
   float sign=i%2?-1.f:1.f;
   float z=(sign<0?2.612f:3.429f)+R.s()*.127f;
   float speed=R.span(1.14f,1.744f);
   float x=i*1.71f+R.s()*.482f+sign*speed*(t-3.f);
   float wave=i%7==0?ss(5.f,1.f,abs(x-tramX)):0.f;
   Kit person{S,V(x,.012f,z),Axes{}.turn(Y,sign<0?PI:.0f)};
   person.figure(t*speed*.83f,50+i,.941f,wave);
  }
  Traffic bike{S,V((t-3.f)*6.643f,.016f,4.173f)};
  bike.bicycle(t);
  for(int i=-5;i<=5;++i){
   float sign=i%2?1.f:-1.f;
   Traffic car{S,V(6.67f*i+sign*(t-3.f)*6.01f,.0f,-4.268f+1.154f*sign),Axes{}.turn(Y,sign<0?PI:.0f)};
   car.saloon(i+10);
  }
  Traffic tram{S,V(tramX,.038f+.017f*sin(13.1f*t),0),Axes{}.turn(X,.007f*sin(7.7f*t))};
  tram.tram();
  Traffic launch{S,V(boatX,-1.074f+.047f*sin(t*5.2f),7.758f),Axes{}.turn(Z,.049f*sin(4.14f*t))};
  launch.launch();
  S.cast=false;
  S.mesh(172,71,[&](float u,float v){
   V p=V(58*u-29,-1.101f,4.819f+21.f*v);
   p.y+=.079f*fbm(.94f*p.x+.62f*t,1.87f*p.z+t,3);
   return Point{p,lake,p,SEA};
  });
 }
 V paint(int k,V p,V N,V E,Film a){
  V c=a.c;
  float shade=S.shade(p,.058f,1.718f);
  V R=reflect(-E,N);
  if(a.tag==SEA){
   float m=fbm(3.64f*p.x+.927f*t,8.6f*p.z+t,3);
   float r=noise(p.x*7.8f+t,p.z*22.7f+3*t);
   N=unit(N+V(.148f*m,0,.196f*r));R=reflect(-E,N);
   float dist=p.x-boatX;
   float line=abs(p.z-7.758f)-.32f*(dist+2.06f);
   float wake=peak(line,.016f,.43f+.27f*m)*ss(-2.36f,-1.36f,dist)*ss(11.f,2.41f,dist);
   wake+=peak(p.z,7.758f,.476f+.14f*m)*ss(1.41f,3.04f,dist)*ss(9,2.89f,dist);
   c=mix(col(0x075e76),col(0x36bec0),sat(.541f+.442f*m+.136f*r+.127f*noise(p.x,p.z)));
   c=mix(c,white,sat(wake*(.763f+.271f*r)));
   float edge=ss(5.09f,6.86f,p.z);
   return c*(.53f+.47f*edge)*(.49f+.581f*shade)+V(1.f,.941f,.801f)*(4*shade*pow(sat(dot(R,S.sun)),188.f));
  }
  if(a.tag==PAVE||a.tag==STONE){
   float u=p.x*.923f,v=p.z*1.493f;
   float e=min(frac(u+.5f*floorf(v)),frac(v));
   c*=.922f-.208f*ss(.051f,.014f,e)+.052f*noise3(p*11);
  }
  if(a.tag==ASPHALT)c*=.937f+.144f*noise3(p*29);
  if(a.tag==PINE)c*=.91f+.199f*fbm3(p*4,3);
  float ao=1-.811f*S.occlusion(k,N,1.31f);
  float n=sat(dot(N,S.sun));
  V key=V(1,.882f,.636f)*(n*shade*1.121f);
  V fill=V(.288f,.323f,.374f)*(.719f+.281f*sat(N.y));
  V out=c*(key+fill);
  if(a.tag==GLASS)out+=V(.046f,.09f,.136f)*ss(-.011f,.341f,R.y);
  float shiny=a.tag==GLASS?.929f:a.tag==ENAMEL||a.tag==RED?.53f:a.tag==CHROME||a.tag==RAIL?.943f:.011f;
  out+=V(1.f,.863f,.718f)*(shiny*shade*pow(sat(dot(R,S.sun)),72.f));
  if(a.tag==BULB)out+=V(1.9f,1.54f,.74f);
  return out*ao;
 }
};
void draw(int w,int h,int f){
 Stage S(w,h,2);
 float t=f/24.f;
 TimeLapse film(S,t);
 S.aim(V(7.71f+film.follow,29.23f,28.89f),V(film.follow,1.019f,.13f),34.81f);
 S.light(V(.652f,1.14f,-.448f),V(film.follow,1,0),48.f,1656);
 film.harbor();
 S.resolve([&](int k,V p,V N,V E,Film a){return film.paint(k,p,N,E,a);},[&](V d){return V(.38f,.68f,.92f);});
 S.print(40.f,control?0.f:39.f,12.42f,.083f,.008f,.549f,1.069f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)draw(w,h,f+i);
}
