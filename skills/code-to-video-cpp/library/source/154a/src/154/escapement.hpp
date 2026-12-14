#pragma once
#include "case.hpp"
V iris(0,-.388f,0);
const float opening=.237f;
struct Movement:Bench{
 void wheel(V p,float r,int teeth,float angle,V c,int spokes){
  // Cut brass wheels with a true void between each pair of spokes.
  auto tooth=[&](float u){
   float a=TAU*u+angle;
   float l=ss(.362f,.111f,abs(frac(teeth*u)-.5f));
   return radial(a)*(r*(.913f+.091f*l));
  };
  S.mesh(teeth*9,2,[&](float u,float v){
   V q=p+tooth(u)-Z*(v*.025f);
   return Point{world(q),c,q,BRUSH};
  });
  S.mesh(teeth*9,3,[&](float u,float v){
   V q=p+mix(tooth(u),radial(TAU*u+angle)*r*.763f,v);
   return Point{world(q),c,q,GOLD};
  });
  bore(p,r*.753f,0,.005f,c,ROSE,57);
  for(int i=0;i<spokes;++i){
   V dir=radial(angle+i*TAU/spokes);
   tablet(p,p+dir*(r*.851f),r*.072f,.0026f,c,GOLD);
  }
  disk(p,r*.21f,0,.001f,.007f,nickel,STEEL,24);
  screw(p+Z*.008f,.0132f,angle);
 }
 void dial(){
  S.mesh(372,17,[&](float u,float v){
   V n=radial(TAU*u);
   float d=dot(n,iris),h=sqrt(d*d+sq(.875f)-norm2(iris))-d;
   V q=iris+n*mix(opening,h,v);
   return Point{world(q),blue,q,DIAL};
  });
  disk(iris,opening,opening,-.113f,0,rose,ROSE,147);
  bore(iris,opening+.012f,.006f,.009f,gold,GOLD,137);
  bore(iris,opening+.027f,.004f,.0031f,rose,ROSE,137);
  bore(V(0),.804f,.0031f,.003f,rose,ROSE,239);
  bore(V(0),.682f,.0031f,.003f,rose,ROSE,239);
  for(int i=0;i<60;i++){
   float a=i*TAU/60.f;
   V dir=radial(a);
   float w=i%5?.0041f:.009f;
   tablet(dir*(i%5?.81f:.802f)+Z*.003f,dir*.845f+Z*.003f,w,.0021f,rose,GOLD);
   if(i%5!=0)continue;
   float end=i==30?.681f:.636f;
   for(int j=0;j<(i==0?2:1);j++){
    V side=tangent(a)*(i==0?(j==0?-.034f:.034f):0.f);
    V p=dir*end+side+Z*.009f,q=dir*.794f+side+Z*.009f;
    tablet(p,q,.026f,.012f,gold,GOLD);
    tablet(p+dir*.024f+Z*.012f,q-dir*.024f+Z*.012f,.008f,.002f,bone,LUME);
   }
  }
 }
 void regulator(float t,float step){
  V p=iris+V(-.034f,-.029f,-.056f);
  wheel(iris+V(-.134f,.142f,-.137f),.093f,23,step/23*TAU,brass,6);
  wheel(iris+V(.063f,.151f,-.137f),.121f,31,-step/31*TAU,rose,7);
  wheel(iris+V(.174f,-.014f,-.137f),.092f,23,step/23*TAU,gold,5);
  wheel(iris+V(.078f,-.157f,-.119f),.087f,22,-step/22*TAU,nickel,5);
  // A five-beat lever releases the tooth train on each half swing.
  float beat=TAU*2.5f*t,angle=2.478f*sin(beat);
  V pivot=iris+V(.081f,.079f,-.086f);
  V pallet=pivot+radial(PI+.721f+.302f*sin(beat))*.098f;
  blade(pivot,pallet,.017f,.011f,.0027f,nickel,STEEL);
  gem(pivot+Z*.003f,.012f);
  float r=.146f;
  disk(p,r,r,-.019f,-.002f,rose,ROSE,112);
  disk(p,r,r-.013f,-.002f,.003f,gold,GOLD,112);
  for(int i=0;i<3;++i){
   V n=radial(angle+TAU*i/3);
   tablet(p,p+n*r,.0094f,.0036f,gold,ROSE);
   for(float s:{-1.f,1.f}){
    V u=radial(angle+TAU*i/3+s*.26f);
    screw(p+u*(r-.009f)+Z*.004f,.009f,angle);
   }
  }
  S.pipe(311,5,[&](float u){
   float a=23.71f*u+angle*(1-u);
   V q=p+Z*.014f+radial(a)*(.018f+.083f*u);
   return Point{world(q),nickel,.00198f,STEEL};
  });
  V axle=p+Z*.022f;
  bore(axle,.031f,0,.009f,nickel,STEEL,39);
  V left=iris+V(-.209f,.109f,-.019f),right=iris+V(.197f,.133f,-.019f);
  for(V edge:{left,right}){
   tablet(axle,edge,.019f,.006f,nickel,STEEL);
   V c=mix(edge,axle,.091f)+Z*.003f;
   dome(c,V(.031f,.031f,.008f),nickel,STEEL);
   screw(c+Z*.009f,.018f,.71f);
  }
  gem(axle+Z*.013f,.024f);
 }
 void hands(float t){
  float tick=5.f*t+.11f;
  float step=floorf(tick)+ss(.039f,.361f,frac(tick));
  float second=15.6f+step/5;
  float minute=8.f+second/60.f;
  float hour=10.f+minute/60;
  dial();regulator(t,step);
  for(int i=0;i<2;++i){
   float a=TAU*(i?minute/60:hour/12);
   V e=radial(a),z=Z*(i?.067f:.042f);
   float len=i?.751f:.519f;
   float w=i?.032f:.048f;
   blade(z-.097f*e,z+.124f*e,.008f,w,.014f,gold,GOLD);
   blade(z+.124f*e,z+len*e,w,.0013f,.014f,gold,GOLD);
   tablet(z+.141f*e+Z*.014f,z+e*(len-.137f)+Z*.014f,.0061f,.002f,bone,LUME);
  }
  V e=radial(TAU*second/60.f),pivot=Z*.097f;
  V pointer=col(0xe58927);
  blade(pivot-e*.213f,pivot+e*.813f,.0086f,.0041f,.0031f,pointer,SECOND);
  bore(pivot-e*.213f,.043f,.002f,.006f,pointer,SECOND,29);
  disk(V(0),.049f,.053f,.011f,.102f,rose,ROSE,53);
  dome(Z*.103f,V(.057f,.057f,.015f),gold,GOLD,37);
  dome(Z*.116f,V(.029f,.029f,.007f),blued,BLUED,27);
 }
};
