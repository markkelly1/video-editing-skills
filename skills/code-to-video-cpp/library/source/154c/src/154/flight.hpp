#pragma once
#include "lens.hpp"
enum Part{BODY=1,PLUME,BEAK,FACE,EYE,HOOK,QUILL,ROCK,WATER,CASCADE,TREE,BARK,SPRAY,FERN};
V scarlet=col(0xdc2111),blood=col(0xa81608),vermilion=col(0xff4413),gold=col(0xffbf0d),indigo=col(0x113579),
 cyan=col(0x047fc7),turquoise=col(0x009bac),green=col(0x86a517),white=col(0xfff0ce),onyx=col(0x171728),
 key=unit(V(-.51f,.716f,-.67f));
float bell(float x,float m,float r){return gauss((x-m)/r);}
float beat(float x,float a,float b,float c,float d){return ss(a,b,x)-ss(c,d,x);}
float arc(float x,float power=.56f){return powf(sat(sin(x*PI)),power);}
struct Feather{
 V root,bend,end,side,N,base,tip;
 float width;
 int id;
 void build(Stage&S)const{
  auto point=[&](float u,float v){
   float w=arc(v,.47f),s=v+.046f*w*abs(u);
   V stem=mix(mix(root,bend,s),mix(bend,end,s),s);
   float edge=1-.027f*sq(u)*(1+sin(s*106.3f+id)*(id%2?1:-1));
   return stem+side*(width*w*u*edge)+N*(width*w*(.329f-.438f*abs(u)-.06f*sq(u)));
  };
  bool flight=length(end-root)>.194f;
  S.mesh(flight?8:6,flight?26:11,[&](float u,float v){
   float x=2*u-1;
   V c=mix(base,tip,ss(.32f,.978f,v));
   return Point{point(x,v),c,V(x,v,float(id)),PLUME};
  });
  if(flight){
   S.pipe(13,5,[&](float u){
    return Point{point(0,u)+N*.00086f,mix(base,tip,u)*.572f,.0016f*(1-.81f*u),QUILL};
   });
  }
 }
};
struct Macaw{
 Stage&S;
 float t,phase,amp,bank,speed;
 V center;
 Axes R;
 RNG rng{134821};
 int seq=0;
 V route(float u)const{
  return V(-3.f+2.44f*sin(.681f*u-.714f)+9.13f*ss(2.36f,6.91f,u),
    30.1f-.353f*u-6.123f*ss(.929f,3.72f,u)+8.561f*ss(3.34f,6.172f,u),17.f-10.21f*u);
 }
 Macaw(Stage&S,float t):S(S),t(t){
  phase=TAU*(2.861f*t-.067f*t*t);
  amp=.946f-.838f*beat(t,1.132f,1.789f,2.797f,3.31f)-.846f*ss(4.285f,4.91f,t);
  bank=-.396f*beat(t,.06f,.861f,1.849f,2.572f)+.146f*bell(t,2.78f,.477f)-.514f*beat(t,3.466f,4.533f,5.193f,6.287f);
  V dir=unit(route(t+.01f)-route(t-.01f));
  center=route(t)+Y*(.028f*amp*sin(phase-1.571f));
  R=Axes{}.turn(Z,bank).turn(X,atan2f(dir.y,-dir.z)+.011f*sin(phase)).turn(Y,atan2f(-dir.x,-dir.z));
 }
 V world(V p)const{return center+R(p);}
 void plume(V a,V b,V c,V left,V up,float w,V color,V end){
  float k=rng.span(.789f,1.103f);
  Feather q{world(a),world(b),world(c),R(left),R(up),color*k,end*k,w,seq++};
  q.build(S);
 }
 void wing(float side){
  float a=.126f+.688f*amp*sin(phase+.111f*side);
  float b=-.057f+1.082f*amp*sin(phase-.864f+.081f*side);
  V root(.061f*side,.034f,-.133f);
  V upper=unit(V(side*cos(a),sin(a),-.041f));
  V outer=unit(V(side*cos(b),sin(b),.136f));
  V U=unit(cross(Z,upper))*side,W=unit(cross(Z,outer))*side;
  V wrist=root+upper*.324f;
  auto shoulder=[&](float f){return root+upper*(.324f*f)-Z*(.044f*arc(f)) + U*(.009f*arc(f));};
  S.mesh(31,24,[&](float u,float v){
   V n=shoulder(u)+Z*(v*.253f)+U*(.041f*arc(v,.832f))-.011f*U;
   V c=mix(scarlet,gold,ss(.226f,.649f,v));
   c=mix(c,indigo,ss(.729f,.918f,v));
   return Point{world(n),c,V(.0f),BODY};
  });
  S.mesh(26,19,[&](float u,float v){
   V p=wrist+outer*(.202f*u)+Z*(.251f*v*(1-.697f*u)-.014f*u);
   return Point{world(p),mix(gold,indigo,ss(.288f,.713f,v+.51f*u)),V(0),BODY};
  });
  // The primary fan flexes on the wrist, trailing the elbow through each stroke.
  for(int j=0;j<13;j++){
   float u=j/12.f;
   float chord=.411f*powf(sat(1-1.012f*u),.771f)+.038f;
   float reach=.051f+.325f*powf(sat(sin(u*PI*.592f)),1.269f);
   V p=wrist+Z*(.068f*(1-u));
   V tip=wrist+outer*reach+Z*chord-W*(.033f+.029f*u)+W*(.014f*sin(phase-j*.032f));
   V bow=mix(p,tip,.46f)+W*(.031f+.012f*arc(u))-Z*(.059f*u);
   V sideDir=unit(cross(W,tip-p))*side;
   plume(p,bow,tip,sideDir,W,.047f-.018f*u,cyan,indigo*.671f);
  }
  for(int i=0;i<15;i++){
   float u=i/14.f;
   V p=shoulder(u)+Z*.058f;
   V tip=p+Z*(.271f+.036f*arc(u)+.068f*u)+upper*(.023f+.034f*u)-U*.027f;
   plume(p,mix(p,tip,.452f)+U*.056f,tip,upper,U,.0351f,cyan,indigo);
  }
  for(int j=0;j<10;j++){
   float u=j/9.f;
   V p=wrist+W*.025f+Z*.013f;
   V end=wrist+outer*(.023f+.189f*u)+Z*(.239f-.192f*u)+W*.01f;
   plume(p,mix(p,end,.61f)+W*.031f,end,unit(cross(W,end-p)),W,.031f,u>.628f?vermilion:gold,u>.614f?scarlet:green);
  }
  for(int row=0;row<4;row++)for(int i=0;i<16;i++){
   float u=i/15.f;
   V p=shoulder(u)+U*(.012f+.0058f*row);
   V tip=p+Z*(.253f-row*.061f+.017f*u)+upper*(.033f+.027f*u)+U*(.018f+.009f*arc(u));
   V start=row==0?gold:row==1?vermilion:scarlet;
   V end=row==0?green:row==1?gold:(row==2?blood:vermilion);
   plume(p,mix(p,tip,.522f)+U*.038f,tip,upper,U,.029f,start,end);
  }
 }
 void back(){
  S.oval(world(V(.0f,0,-.014f)),V(.122f,.113f,.246f),scarlet,BODY,R,51);
  S.oval(world(V(0,.032f,-.137f)),V(.119f,.117f,.146f),scarlet,BODY,R,41);
  for(int i=0;i<9;++i){
   float u=(i-4)/4.f;
   float length=.739f-.252f*abs(u);
   V base=V(u*.049f,-.006f,.069f);
   V end=V(u*.133f,-.039f+.042f*sin(3.1f*t+.45f*u)+.027f*sin(phase-1.77f)*amp,length);
   V mid=mix(base,end,.66f)+Y*(.047f-.022f*abs(u));
   plume(base,mid,end,X,Y,.026f,i==4?scarlet:abs(u)<.611f?blood:cyan,abs(u)<.282f?scarlet:indigo);
  }
  auto back=[](float a,float v){
   return V(.121f*sin(a)*cos(v),.114f*cos(a)*cos(v),.239f*sin(v)-.018f);
  };
  for(int j=0;j<9;++j)for(int i=0;i<22;++i){
   float w=i/21.f,a=(w-.5f)*3.23f+.074f*(j%2),b=1.131f-.269f*j;
   V normal=V(sin(a),cos(a),0);
   V p=back(a,b-.27f);
   V mid=back(a,b+.071f)+normal*.026f;
   V end=back(a,b+.312f)+Z*.059f+normal*.011f;
   plume(p,mid,end,unit(cross(normal,Z)),normal,.018f,j<2?cyan:scarlet,j<2?turquoise:vermilion);
  }
 }
 void head(){
  V pos=world(V(0,.087f,-.224f));
  float glance=.427f*beat(t,.061f,.763f,1.184f,1.921f)+.223f*sin(t*2.041f);
  Axes A=Axes{}.turn(Y,glance).turn(X,-.119f+.072f*sin(t*2.93f)).turn(Z,-bank*.663f);
  Axes H{R(A.x),R(A.y),R(A.z)};
  auto point=[&](V v){return pos+H(v);};
  V size(.103f,.105f,.129f);
  S.mesh(71,41,[&](float u,float v){
   float a=TAU*u,b=PI*(v-.5f);
   V n(sin(a)*cos(b),sin(b),cos(a)*cos(b));
   V p=n*size;
   return Point{point(p),vermilion,p,FACE};
  });
  for(float side:{1.f,-1.f}){
   V eye(.087f*side,.022f,-.057f);
   S.oval(point(eye),V(.022f),onyx,HOOK,H,19);
   S.oval(point(eye+V(.006f*side,0,-.002f)),V(.018f),gold,BEAK,H,21);
   S.oval(point(eye+V(.015f*side,0,-.005f)),V(.011f),onyx,EYE,H,18);
  }
  S.oval(point(V(0,-.044f,-.111f)),V(.072f,.054f,.066f),onyx,HOOK,H,34);
  S.mesh(37,27,[&](float u,float v){
   float a=TAU*u;
   V center=bez(V(0,.011f,-.083f),V(0,.058f,-.168f),V(0,.035f,-.211f),V(0,-.086f,-.191f),v);
   V side=unit(V(0,1,-.054f)+V(0,-.921f,-1.533f)*sq(v));
   V p=center+(X*(.071f*cos(a))+side*(.046f*sin(a)))*powf(1-v,.572f);
   return Point{point(p),mix(white,onyx,ss(.713f,.948f,v)),p,BEAK};
  });
 }
 void model(){wing(-1.f);wing(1.f);back();head();}
};
