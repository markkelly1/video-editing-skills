#pragma once
#include "lens.hpp"
enum Material{ROSE=1,GOLD,BRUSH,MIRROR,BLUED,DIAL,INDEX,RUBY,ONYX,SECOND,LEATHER,THREAD,LUME,JOINT,BASE,STEEL,RIM,BACK};
V rose=col(0xe7ad81),gold=col(0xf1c387),brass=col(0xe6a346),nickel=col(0xe8e9f2),blued=col(0x162333),blue=col(0x063458),black=col(0x161319),ruby=col(0xef1646),bone=col(0xf8f2d9),cognac=col(0x672811);
float peak(float x,float a,float r){return gauss((x-a)/r);}
inline V radial(float a){return V(sin(a),cos(a),0);}
inline V tangent(float a){return V(cos(a),-sin(a),0);}
struct Bench{
 Stage&S;
 Axes R;
 V world(V p)const{return R(p);}
 void shaft(V a,V b,float r,V c,int m,int n=8){
  S.pipe(1,n,[&](float u){return Point{world(mix(a,b,u)),c,r,m};});
 }
 void disk(V p,float r0,float r1,float z0,float z1,V c,int m,int n=64){
  S.mesh(n,2,[&](float u,float v){
   V q=p+radial(u*TAU)*mix(r0,r1,v)+Z*mix(z0,z1,v);
   return Point{world(q),c,q,m};
  });
 }
 void bore(V p,float r,float z,float tube,V c,int m,int n=64){
  S.pipe(n,10,[&](float u){return Point{world(p+radial(TAU*u)*r+Z*z),c,tube,m};});
 }
 void dome(V p,V r,V c,int m,int n=24){S.oval(world(p),r,c,m,R,n,p);}
 void gem(V p,float r){
  disk(p,r*1.24f,r*1.21f,0,r*.31f,gold,ROSE,29);
  disk(p,r*1.21f,0,r*.31f,r*.43f,gold,GOLD,28);
  dome(p+Z*(r*.436f),V(r,r,.557f*r),ruby,RUBY,22);
 }
 void screw(V p,float r,float a){
  disk(p,r,r*.88f,0,.004f,nickel,STEEL,19);
  disk(p,r*.88f,0,.004f,.005f,nickel,STEEL,19);
  shaft(p+Z*.005f-radial(a)*r*.7f,p+Z*.005f+radial(a)*r*.7f,.0024f,blued,ONYX,5);
 }
 void facet(V a,V b,V c,V d,V color,int m){
  auto v=[&](V p){return Point{world(p),color,p,m};};
  S.face(v(a),v(b),v(c),v(d));
 }
 void blade(V a,V b,float start,float end,float h,V c,int m){
  V e=unit(cross(b-a,Z)),f=unit(b-a),n=Z*h;
  V a1=a-e*start,a2=a+e*start,b1=b-e*end,b2=b+e*end;
  facet(a1,b1,b+n,a+n,c,m);
  facet(a+n,b+n,b2,a2,c,m);
  facet(a1,a1-n*.37f,b1-n*.37f,b1,c,m);
  facet(a2,b2,b2-n*.37f,a2-n*.37f,c,m);
  facet(a1,a2,a+n,a+n,c,m);
  facet(b2,b1,b+n,b+n,c,m);
 }
 void tablet(V a,V b,float width,float h,V c,int m){
  V e=unit(cross(b-a,Z))*width,f=unit(b-a)*h;
  V k=e*(1-h/width);
  V a1=a-e,a2=a+e,b1=b-e,b2=b+e;
  V n=a+f+Z*h,r=b-f+Z*h;
  facet(a1,b1,r-k,n-k,c,m);
  facet(a2,b2,r+k,n+k,c,m);
  facet(a1,a2,n+k,n-k,c,m);
  facet(b2,b1,r-k,r+k,c,m);
  facet(n-k,n+k,r+k,r-k,c,m);
 }
};
struct Housing:Bench{
 void casework(){
  // Machined crown on a recessed stem with sixty knurled flutes.
  auto knob=[&](float x0,float x1,float r0,float r1,int m,V c,float striae=0.f){
   S.mesh(360,5,[&](float u,float v){
    float a=u*TAU;
    V q=V(mix(x0,x1,v),0,-.072f)+V(0,cos(a),sin(a))*(mix(r0,r1,v)+striae*cos(60.f*a));
    return Point{world(q),c,q,m};
   });
  };
  knob(.979f,1.064f,.096f,.079f,GOLD,gold);
  knob(1.046f,1.066f,.108f,.139f,ROSE,rose,.0041f);
  knob(1.066f,1.142f,.139f,.134f,BRUSH,rose,.0058f);
  knob(1.142f,1.161f,.134f,.108f,ROSE,rose,.0041f);
  knob(1.161f,1.176f,.108f,0.f,GOLD,gold);
  dome(V(1.176f,0,-.072f),V(.022f,.071f,.071f),blue,MIRROR);
  struct Step{float r,h;int m;};
  Step edge[]={
   {.874f,-.305f,ROSE},{.95f,-.292f,ROSE},{.988f,-.266f,ROSE},
   {.991f,-.224f,BRUSH},{.972f,-.209f,BLUED},{.974f,-.201f,ROSE},
   {1.002f,-.194f,BRUSH},{1.006f,.016f,ROSE},{.999f,.037f,ROSE},
   {.989f,.044f,BLUED},{.988f,.055f,ROSE},{.999f,.063f,ROSE},
   {.997f,.093f,ROSE},{.989f,.113f,GOLD},{.963f,.141f,ROSE},
   {.949f,.149f,BRUSH},{.921f,.148f,ROSE},{.903f,.141f,ROSE},
   {.892f,.122f,BLUED},{.888f,.112f,GOLD},{.879f,.028f,ROSE},
   {.87f,.012f,ROSE},{.859f,.003f,GOLD}};
  for(int i=1;i<int(sizeof(edge)/sizeof(Step));++i){
   Step a=edge[i-1],b=edge[i];
   disk(V(0),a.r,b.r,a.h,b.h,a.m==BLUED?blued:a.m==GOLD?gold:rose,a.m,241);
  }
  bore(V(0),.955f,.143f,.0041f,gold,ROSE,194);
  bore(V(0),.867f,.015f,.0061f,gold,ROSE,194);
  disk(V(0),.884f,0,-.171f,-.171f,blued,BASE,123);
 }
 void lug(float s,float d){
  auto path=[&](float u){
   return V(s*(.551f+.038f*sq(1-u)),d*(.747f+.453f*u),-.047f-.107f*sq(u));
  };
  S.mesh(58,43,[&](float v,float u){
   float a=TAU*v;
   V p=path(u)+V((.076f+.041f*sq(1-u))*spow(sin(a),.233f),0,(.121f-.041f*u)*spow(cos(a),.314f));
   return Point{world(p),rose,p,ROSE};
  });
  dome(path(1.f),V(.072f,.041f,.08f),rose,ROSE,29);
  V p=path(.828f)+X*(.074f*s);
  dome(p,V(.013f,.033f,.033f),gold,GOLD,22);
 }
 void strap(float d){
  auto point=[&](float u,float v){
   float h=-.061f-.397f*v-.073f*ss(.012f,.047f,v);
   float z=h+.117f*powf(sat(1-u*u),.739f)-.088f*ss(.021f,.161f,v);
   return V((.477f-.031f*v)*u,d*(.931f+3.266f*v),z);
  };
  S.mesh(76,78,[&](float u,float v){
   V p=point(2*u-1,v);
   return Point{world(p),cognac,p,LEATHER};
  });
  for(float s:{-1.f,1.f}){
   S.mesh(4,44,[&](float u,float v){
    V p=point(s,v)-Z*(u*.118f);
    return Point{world(p),cognac*.56f,p,LEATHER};
   });
   S.pipe(46,8,[&](float v){return Point{world(point(.964f*s,v)),cognac*.56f,.015f,LEATHER};});
   for(int i=0;i<36;++i){
    float a=.038f+i/38.f;
    S.pipe(5,7,[&](float u){
     V p=point(s*(.862f+.013f*u),a+.018f*u)+Z*(.002f+.004f*sin(u*PI));
     return Point{world(p),rose,.0053f,THREAD};
    });
   }
  }
 }
 void make(){
  casework();
  for(float d:{-1.f,1.f}){
   shaft(V(-.534f,1.063f*d,-.166f),V(.534f,1.063f*d,-.166f),.041f,rose,ROSE);
   lug(1,d);lug(-1,d);strap(d);
  }
 }
};
