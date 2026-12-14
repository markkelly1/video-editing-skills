#pragma once
namespace spring {
constexpr int count=7;
float level(int j){return .70f-.50f*j+.095f*sin(j*2.3f);}
float start(int j){return -2.4f+1.84f*j+.19f*sin(2.81f*j);}
float notch(int j){return .63f*sin(2.25f*j+.61f)+.06f;}
float wall(int j,float x){
 return start(j)+.36f*sin(x*1.28f+j*1.72f)+.18f*fbm(x*1.7f+15,j*3.75f,5)+.23f*noise(x*.5f,2.4f*j);
}
float path(float z){return .24f*sin(z*1.37f)+.21f*fbm(z*.61f,2.1f,3);}
struct Run {
 float wet[count]={},h[count]={},flow[count]={},rim[count]={},spill[count]={};
 float t;
 Run(float t):t(t){
  for(int i=0;i<count;++i)h[i]=i?-.29f:-.106f;
  constexpr float dt=1.f/640;
  for(int k=0;k<t*640;k++){
   float in=1.79f;
   for(int i=0;i<count;++i){
    float gate=i==0?-.159f+rim[i]:-.048f+rim[i]*.22f;
    float old=max(0.f,(h[i]-gate)*44);
    float main=max(0.f,(h[i]-.005f)*55);
    if(i){main+=old;old=0;}
    flow[i]=main;spill[i]=old;
    if(!control)rim[i]=min(i?.245f:.267f,rim[i]+dt*(i?main*.45f:old*.64f));
    h[i]+=dt*(in-main-old)*1.26f;
    wet[i]+=in*dt;
    in=main;
   }
  }
 }
 float crest(int j,float x){
  if(j<0||j>=count)return level(j)+.133f;
  float normal=.139f+.048f*fbm(x*3.2f,j*3.75f,4);
  if(j==0)normal=mix(normal,-.159f+rim[j],ss(.88f,.43f,abs(x+1.04f)));
  float notchH=j?-.048f+rim[j]*.22f:.005f;
  return level(j)+mix(normal,notchH,ss(.59f,.205f,abs(x-notch(j))));
 }
};
struct Ridge {
 int j;
 float x,a,b,c,r;
};
void terrace(Stage &S,Run &r,int j){
 int I=394,J=66;
 vector<Ridge> row(I+1);
 for(int i=0;i<=I;++i){
  float x=(float(i)/I-.5f)*13;
  row[i]={j,x,wall(j-1,x),wall(j,x),r.crest(j-1,x),r.crest(j,x)};
 }
 S.mesh(I,J,[&](float u,float v){
  Ridge d=row[int(I*u+.5f)];
  float x=d.x,z=mix(d.a,d.b,v);
  float shift=x-path(z);
  float rough=fbm(x*6.2f,z*6.2f,4);
  float dist=abs(shift)-1.77f-.28f*noise(z,shift*.72f)-.19f*sin(2.6f*z);
  float side=ss(.03f,.25f,dist);
  float base=level(j)+side*.087f*sin(shift*2.4f+j*7.11f);
  float hm=(j<0||j>=count)?0:r.h[j];
  float water=base+mix(hm,-.033f+.08f*noise(j*2,shift*.77f),side);
  float depth=.19f+.056f*fbm(x*.88f,z*1.03f,4)-.021f*rough;
  float floor=base-depth;
  float top=d.c,bottom=d.r;
  float A=gauss(v/.111f),B=gauss((1-v)/.107f);
  float y=mix(floor,top,A);y=mix(y,bottom,B);
  float border=gauss(dist/.155f)+.68f*gauss((dist-.215f)/.094f);
  float out=abs(noise(shift*.85f,z*.99f));
  y=mix(y,max(y,base+.11f),sat(border+ss(.169f,.012f,out)*side*.97f));
  float ridges=ss(-.13f,.126f,y-base);
  y+=(.024f*rough+.009f*noise(x*33,z*21))*(.14f+.86f*ridges)*ss(.0f,.064f,v)*ss(.0f,.044f,1-v);
  y=mix(y,top,ss(.105f,0,v));y=mix(y,bottom,ss(.924f,1,v));
  float lip=(z-d.a);
  if(j==1){
   float hollow=sq((x+1.04f)/.81f)+sq((lip-.68f)/.69f);
   float dish=expf(-hollow*1.4f);
   y-=dish*.152f;
   water=max(water,base-.176f-hollow*.035f);
  }
  float plume=(j<=0||j>count)?0:sat(r.flow[j-1])*(1-side)*gauss((x-notch(j-1))/.53f)*gauss((lip-.59f)/.42f)*1.2f;
  if(j==1)plume+=sat(r.spill[0])*gauss((x+1.04f)/.83f)*gauss((lip-.3f)/.31f);
  float wave=.004f*noise(x*3,z*6-r.t*4)+.018f*plume*sin(lip*27-r.t*51);
  water+=wave;
  // Keep water local to this basin at both rims, especially where an old flood route has run dry.
  water=mix(water,min(water,bottom),ss(.91f,1,v));
  float dep=water-y;
  return Point{V(x,max(y,water),z),V(rough,ridges,plume),V(dep,y,base),1};
 });
}
void curtain(Stage &S,Run &r,int j,bool old=false){
 float rate=old?r.spill[j]:r.flow[j];
 if(rate<.006f)return;
 float mid=old?-1.04f:notch(j);
 float span=(old?.58f:.36f)*ss(0,.98f,rate);
 float floor=level(j+1)+max(old?-.183f:-.228f,r.h[j+1]);
 float depth=ss(.014f,.31f,rate);
 S.mesh(60,27,[&](float u,float v){
  float x=mid+(2*u-1)*span*(.92f+.31f*sq(v)+.032f*sin(31*v-42*r.t+u*4));
  float z=wall(j,x)-.162f;
  float wave=noise(x*34,17*v-r.t*35);
  float top=level(j)+r.h[j]+.008f;
  float y=mix(top+.032f,floor-.106f,v*v)+.012f*wave;
  y+=.048f*gauss((v-.22f)/.24f);
  float width=(.47f+.32f*depth+.11f*noise(x*16,j))*v;
  return Point{V(x,y,z+width+.027f*wave),V(wave,noise(x*43,2*v),sat((v-.55f)*3)),V(u,v,depth),2};
 });
 // Lift spray at the foot of the overfall. Its angular speed follows the incoming flux.
 RNG G{42111u+unsigned(j)};
 S.cast=false;
 for(int n=0;n<185;++n){
  float x=mid+span*G.s();
  float length=.47f+.32f*depth+.11f*noise(x*16,j);
  float life=frac(G.r()+r.t*G.span(6,10));
  V foot(x,floor,wall(j,x)-.162f+length);
  V launch=V(G.s()*.223f,G.span(.082f,.214f)*(1-life),G.span(.02f,.32f))*life;
  float radius=G.span(.003f,.024f)*sin(PI*life)*depth;
  S.oval(foot+launch,V(radius),V(1,.7f,1),2,{},5);
 }
 S.cast=true;
}
void take(int w,int h,int frame){
 float t=frame/143.f,f=ss(.00f,1.2f,t);
 float travel=-2.48f+8.19f*f;
 Stage S(w,h);
 S.aim(V(1.71f-3.61f*f,5.3f+1.22f*f,travel+5.75f),V(.09f,.67f-1.99f*f,travel),6.12f+3.64f*f,V(-.095f+.23f*f,1,0));
 S.light(V(-1,.66f,-.61f),V(0,0,travel),13,1330);
 Run r(t);
 for(int j=-4;j<count;++j){
  if(start(j)<travel-6.63f||start(j)>travel+6.2f)continue;
  terrace(S,r,j);
 }
 for(int j=0;j<count-1;++j)curtain(S,r,j);
 curtain(S,r,0,true);
 S.resolve([&](int k,V p,V N,V E,Film a){
  float vis=S.shade(p,.026f,1.52f);
  float direct=sat(dot(N,S.sun));
  float ao=1-.48f*S.occlusion(k,N,.38f);
  V key(1.82f,1.28f,.84f),amb(.235f,.373f,.565f);
  if(a.tag==2){
   float foam=sat(.28f+.22f*a.c.x+.31f*a.c.y+.48f*a.c.z+.18f*abs(2*a.s.x-1));
   float edge=abs(2*a.s.x-1);
   return mix(col(0x037492),col(0xfffedd),foam)*(amb+key*(direct*vis+.08f))+V(.34f)*foam;
  }
  V H=unit(S.sun+E);
  float d=a.s.x;
  float etch=fbm(p.x*22,p.z*19+p.y*32,3);
  V salt=mix(col(0xc68749),col(0xfff4de),sat(.67f+.35f*a.c.y+.13f*etch+.18f*a.c.x));
  float bands=noise(p.x*32,p.y*117+p.z*11);
  float tooth=noise(p.x*37+p.z*21,p.y*5)+.6f*noise(p.x*65,p.z*48+p.y*2);
  salt*=1.f+(1-abs(N.y))*.29f*tooth;
  V limestone=salt*(amb*(.64f+.36f*sat(N.y))+key*(.04f+direct*vis))*(1+.12f*bands+.054f*etch)*ao;
  if(d<-.003f)return limestone;
  float ripple=fbm(p.x*5+p.z*2,p.z*9-6*t,3);
  float glint=ss(.79f,1.16f,ripple+.3f*etch)*ss(.06f,.74f,-p.x*.26f);
  float bed=ss(.0f,.253f,d+.016f*etch+.021f*a.c.x);
  V pool=mix(col(0x69eacd),col(0x00578b),bed);
  float caustic=gauss((noise(p.x*8+ripple*.26f,p.z*7-1.84f*t)+.3f*noise(p.x*17,p.z*13))/.123f);
  pool*=.67f+vis*.57f+.29f*caustic+.09f*ripple;
  pool+=V(.03f,.064f,.089f)*sat(1-dot(N,E))+.61f*glint*V(1,.9f,.6f);
  float froth=ss(.24f,1.19f,a.c.z+.15f*ripple+.13f*etch);
  pool=mix(pool,col(0xe8fff9),froth);
  V line=col(0xfffffa)*gauss(d/.012f)*.35f;
  return mix(limestone,pool,ss(-.003f,.064f,d))+line;
 },[](V d){return V(.74f,.91f,1);});
 S.print(8.1f+1.46f*f,5,4,.054f,.014f,.7f,.98f).write();
}
}
