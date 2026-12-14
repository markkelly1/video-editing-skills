#pragma once
#include "lens.hpp"
enum Material{BRICK=1,STONE,IRON,RED,TRIM,GILT,LABEL,CAT,PAWS,EAR,EYE,GLASS,EMIT,ROAD,WOOD,SLATE};
V amber=V(1,.314f,.021f),iron=col(0x302d30),nickel=col(0xd3b883),scarlet=col(0xcd1715),shadow=col(0x130e11),slate=col(0x282f42),letter=col(0xf9e5c7);
float peak(float x,float m,float w){return gauss((x-m)/w);}
float pulse(float t,float a,float b,float c,float d){return ss(a,b,t)-ss(c,d,t);}
V lamp(-1.709f,2.956f,-.721f);
V post(.494f,.124f,0);
void box(Stage&S,V p,V w,V c,int m,Axes A={}){
 for(int j=0;j<3;j++){
  V X0=A.x*w.x,Y0=A.y*w.y,Z0=A.z*w.z;
  for(float d:{-1.f,1.f}){
   auto pt=[&](float a,float b){V q=p+X0*a+Y0*b+Z0*d;return Point{q,c,q,m};};
   S.face(pt(-1,-1),pt(-1,1),pt(1,1),pt(1,-1));
  }
  A={A.y,A.z,A.x};w=swizzle(w);
 }
}
void rod(Stage&S,V a,V b,float r,V c,int m=IRON,int n=14){
 S.pipe(2,n,[&](float u){return Point{mix(a,b,u),c,r,m};});
}
void curb(Stage&S){
 box(S,V(0,-.067f,.28f),V(7,.067f,4.29f),col(0x534e49),ROAD);
 for(int i=-9;i<=9;i++){
  box(S,V(.805f*i,.06f,-.234f),V(.398f,.061f,.951f),col(0x7e7161),STONE);
  box(S,V(.805f*i,.07f,.812f),V(.40f,.069f,.104f),col(0xa39a91),STONE);
 }
}
void wall(Stage&S){
 box(S,V(0,2.388f,-1.861f),V(8,2.44f,.1f),col(0x684f41),STONE);
 RNG R{19324};
 for(int j=0;j<34;j++)for(int i=-19;i<=19;i++){
  float x=.389f*i+.194f*(j%2),y=.069f+.157f*j,z=-1.742f+.004f*R.s();
  V c=mix(col(0x65332b),col(0x934b35),R.r());
  box(S,V(x,y,z),V(.189f,.072f,.019f),c,BRICK);
 }
 box(S,V(0,.313f,-1.583f),V(7.41f,.24f,.098f),col(0x635552),STONE);
 box(S,V(0,.574f,-1.58f),V(7.41f,.046f,.128f),col(0x7b6b5c),STONE);
 for(float x:{-3.68f,2.96f}){
  box(S,V(x,1.596f,-1.371f),V(.64f,1.492f,.205f),iron,IRON);
  box(S,V(x,1.491f,-1.14f),V(.567f,1.341f,.045f),col(0x194249),WOOD);
  for(int i=0;i<3;i++)for(int j=0;j<2;j++){
   box(S,V(x+.251f*(j-.5f)*2,.649f+.78f*i,-1.091f),V(.216f,.33f,.034f),col(0x132e2e),WOOD);
  }
  box(S,V(x+.396f,1.35f,-1.029f),V(.039f,.148f,.016f),nickel,GILT);
  S.oval(V(x+.396f,1.36f,-.979f),V(.051f),nickel,GILT,{},17);
  box(S,V(x,3.112f,-1.246f),V(.787f,.076f,.24f),iron,IRON);
  for(float sign:{-1.f,1.f})box(S,V(x+.655f*sign,1.572f,-1.214f),V(.064f,1.45f,.16f),col(0x8f755d),STONE);
 }
 for(float x:{-2.61f,1.91f}){
  rod(S,V(x,.13f,-1.316f),V(x,5,-1.316f),.062f,iron);
  for(int i=0;i<5;++i)rod(S,V(x,.34f+.96f*i,-1.316f),V(x,.39f+.96f*i,-1.316f),.081f,iron);
 }
 if(S.ls==1536)S.cast=false;
 // Suspended enamel reflector, lamp and a protective wire cage.
 box(S,V(lamp.x,3.437f,-1.621f),V(.161f,.269f,.061f),iron,IRON);
 S.pipe(17,12,[&](float u){
  V p=bez(V(lamp.x,3.26f,-1.604f),V(lamp.x,3.61f,-1.16f),V(lamp.x,3.406f,-.795f),lamp+Y*.129f,u);
  return Point{p,iron,.035f,IRON};
 });
 S.mesh(37,8,[&](float u,float v){
  float r=.067f+.319f*v;
  V p=lamp+V(r*cos(u*TAU),.199f-.092f*v-.036f*sq(v),r*sin(u*TAU));
  return Point{p,iron,p,IRON};
 });
 S.oval(lamp,V(.268f,.079f,.154f),V(1),EMIT,{},31);
 for(int i=0;i<4;++i)rod(S,lamp+V(.149f*cos(i*PI*.5f),.118f,.149f*sin(i*PI*.5f)),lamp+V(.149f*cos(i*PI*.5f),-.119f,.149f*sin(i*PI*.5f)),.006f,iron);
 S.cast=true;
}
void postbox(Stage&S){
 auto lathe=[&](float h0,float h1,float r0,float r1,V c,int tag){
  S.mesh(86,3,[&](float u,float v){
   float r=mix(r0,r1,v);
   V p(r*sin(u*TAU),mix(h0,h1,v),r*cos(u*TAU));
   return Point{post+p,c,p,tag};
  });
 };
 auto band=[&](float y,float r,float w,V c,int m){
  S.pipe(75,9,[&](float u){return Point{post+V(r*sin(u*TAU),y,r*cos(u*TAU)),c,w,m};});
 };
 lathe(0,.41f,.483f,.462f,iron,IRON);lathe(.409f,1.679f,.454f,.456f,scarlet,RED);
 band(.063f,.484f,.036f,iron,IRON);band(.371f,.46f,.023f,iron,IRON);
 band(.409f,.455f,.017f,scarlet,TRIM);
 for(int i=0;i<7;i++)band(1.59f+.027f*i,.451f+.009f*i,.021f+.002f*i,scarlet,TRIM);
 lathe(1.724f,1.765f,.568f,.56f,scarlet,RED);
 lathe(1.765f,1.859f,.562f,.437f,scarlet,RED);
 band(1.753f,.565f,.024f,scarlet,TRIM);
 lathe(1.857f,1.905f,.44f,.303f,scarlet,RED);
 lathe(1.905f,1.926f,.303f,.0f,scarlet,RED);
 Axes A=Axes{}.turn(Y,-.368f);
 auto panel=[&](float x,float y,float z,V w,V c,int tag){box(S,post+A(V(x,y,z)),w,c,tag,A);};
 panel(0,1.405f,.446f,V(.311f,.079f,.052f),shadow,IRON);
 panel(0,1.487f,.451f,V(.346f,.026f,.084f),scarlet,TRIM);
 panel(0,1.323f,.449f,V(.325f,.019f,.068f),scarlet,TRIM);
 panel(0,1.025f,.45f,V(.177f,.196f,.021f),iron,IRON);
 panel(0,1.025f,.477f,V(.155f,.174f,.011f),letter,LABEL);
 for(float d:{-1.f,1.f}){
  V p=post+A(V(.253f*d,.871f,.391f));
  rod(S,p-Y*.179f,p+Y*.366f,.012f,scarlet,TRIM);
  if(d>0)for(int i=0;i<3;i++)rod(S,p+Y*(.175f*i-.134f),p+Y*(.175f*i-.046f),.029f,scarlet,TRIM);
  else S.oval(p+Z*.019f,V(.037f),nickel,GILT,A,16);
 }
 for(int i=0;i<6;++i)panel(0,1.149f-.034f*i,.491f,V(i==0?.077f:.122f,i==0?.009f:.0038f,.002f),iron,LABEL);
}
