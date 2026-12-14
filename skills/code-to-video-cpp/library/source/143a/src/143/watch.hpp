#pragma once
#include "lens.hpp"
enum Type{WATER=1,ROCK,PAINT,FERROUS,RED,BEACON,LANTERN,SAIL,CABIN,BRASS,FOAM,FEATHER};
V ivory=col(0xf1e8d7),ocean=col(0x0e2d42),iron=col(0x1f2330),copper=col(0xa35536),red=col(0xb93429),charcoal=col(0x353544),slate=col(0x353943),wood=col(0xb66031),tar=col(0x1d3233),gilt=col(0xd59a47);
V lamp(-5.73f,5.35f,-1.19f);
const V beacon(1,.708f,.343f),amber(1,.381f,.08f);
struct Form{
 Stage&S;
 V o;
 Axes R;
 V world(V x)const{return o+R(x);}
 void spar(V a,V b,float r,V c=iron,int type=FERROUS){
  S.pipe(2,8,[&](float u){return Point{world(mix(a,b,u)),c,r,type};});
 }
 void block(V p,V w,V c,int type=PAINT){
  for(int i=0;i<3;++i){
   V n=i==0?X:(i==1?Y:Z),a=swizzle(n),b=swizzle(a);
   for(float s:{-1.f,1.f}){
    auto corner=[&](float x,float y){
     V q=p+(n*s+a*x+b*y)*w;
     return Point{world(q),c,q,type};
    };
    S.face(corner(-1,-1),corner(-1,1),corner(1,1),corner(1,-1));
   }
  }
 }
 void rib(V p, V x, V y,float r,V c,int type=FERROUS){
  S.pipe(47,6,[&](float u){return Point{world(p+x*cos(u*TAU)+y*sin(u*TAU)),c,r,type};});
 }
 void lathe(float a,float b,float r1,float r2,V c,int type){
  S.mesh(46,2,[&](float u,float v){
   float r=mix(r1,r2,v);V p=V(r*cos(TAU*u),mix(a,b,v),r*sin(TAU*u));
   return Point{world(p),c,p,type};
  });
 }
};
struct Coast:Form{
 void draw(float t){
  // Rock shelf under the lighthouse. Repeated split vertical facets.
  S.cast=false;
  RNG seed{16543};
  for(int i=0;i<65;++i){
   float x=seed.span(-4.6f,2.4f),z=seed.span(-1.2f,1.04f);
   float y=.98f-.226f*max(0.f,x)-.23f*abs(z)+seed.span(-.21f,.21f);
   V p=V(x,y,z),r=V(seed.span(.34f,.79f),y+1.58f,seed.span(.43f,1.2f));
   V c=slate*seed.span(.48f,1.2f);
   S.mesh(13,6,[&](float u,float v){
    V q(cos(TAU*u),0,sin(TAU*u));
    V pos=p+V(0,-sq(v)*r.y,0)+q*r*ss(-.05f,.29f,v)+X*(.32f*v);
    V rough=pos+V(.121f,.229f,.175f)*fbm3(pos*4.11f,2);
    return Point{world(rough),c,rough,ROCK};
   },true);
  }
  lathe(.608,1.049,.92,.91,slate,ROCK);
  lathe(1.049,1.11,.91,.728,tar,FERROUS);
  for(int i=0;i<5;i++){
   float a=i*.697f+1.11f,b=a+.697f;
   lathe(a,b,.711f-i*.049f,.711f-(i+1)*.049f,(i&1)?red:ivory,PAINT);
  }
  lathe(4.594,4.731,.48,.707,iron,FERROUS);
  lathe(4.73,4.82,.707,.701,iron,FERROUS);
  lathe(4.816,4.837,.701,.0,iron,FERROUS);
  lathe(4.83,5.04,.439,.426,red,PAINT);
  lathe(5.039,5.615,.393,.387,beacon,BEACON);
  lathe(5.61,5.667,.511,.513,iron,FERROUS);
  lathe(5.667,5.962,.516,.071,copper,FERROUS);
  spar(Y*5.96f,Y*6.379f,.023f);
  S.oval(world(Y*5.962f),V(.082f),gilt,BRASS);
  for(float h:{4.91f,5.119f})rib(Y*h,X*.669f,Z*.669f,.016f,iron);
  for(int i=0;i<14;i++){
   V q(cos(TAU*i/14),0,sin(TAU*i/14));
   spar(q*.666f+Y*4.79f,q*.666f+Y*5.117f,.012f);
   spar(q*.399f+Y*4.971f,q*.399f+Y*5.613f,.011f);
  }
  for(int i=0;i<3;++i){
   float h=1.534f+i*1.192f,z=.69f-.087f*i;
   block(V(.163f,h,z-.03f),V(.111f,.217f,.039f),iron,FERROUS);
   block(V(.163f,h,z+.01f),V(.07f,.171f,.011f),amber,LANTERN);
   spar(V(.063f,h,z+.026f),V(.263f,h,z+.026f),.016f);
  }
 }
};
// The boat samples the same swell as the water under its bow and stern.
float swell(float x,float z,float t){
 return .174f*sin(1.242f*x+.793f*z+2.92f*t)
       +.109f*sin(.287f*x-2.094f*z+3.427f*t)
       +.064f*sin(2.917f*x-1.784f*z+4.738f*t);
}
struct Cutter:Form{
 float t;
 Cutter(Stage&S,float time):Form{S},t(time){
  float x=4.81f-.671f*t,z=2.017f+.172f*t;
  float y=swell(x,z,t),bow=swell(x-1.53f,z,t),stern=swell(x+1.52f,z,t);
  float bank=.091f*sin(3.24f*t)+.037f*sin(5.6f*t);
  o=V(x,(bow+stern)*.271f+y*.36f-.015f,z);
  R=Axes{}.turn(Y,.248f+.069f*sin(2*t)).turn(Z,(stern-bow)*.381f).turn(X,bank);
 }
 V hull(float u,float v,float s)const{
  float flare=.76f+.24f*v;
  float breadth=.683f*powf(max(0.f,sin(u*PI*.918f)),.772f)*(.51f+.49f*ss(0,1,v));
  return V(mix(-2.354f,2.27f,u)*flare,mix(-.669f,.633f,v)+.251f*sq(u*2-1),breadth*s);
 }
 void rig(){
  for(float d:{-1.f,1.f}){
   for(int i=0;i<4;i++){
    float a[]={0,.734f,.858f,.916f,1.f};
    S.mesh(71,5,[&](float u,float v){
     V q=hull(u,mix(a[i],a[i+1],v),d);
     V c=i==0?red:i==1?tar:i==2?ivory:wood;
     return Point{world(q),c,q,PAINT};
    });
   }
   S.pipe(49,7,[&](float u){
    V p=hull(u,1,d);
    return Point{world(p),wood,.039f,PAINT};
   });
   for(int i=0;i<9;++i){
    V p=hull(i/8.f,1,d);
    spar(p,p+Y*.212f,.011f);
   }
   S.pipe(32,6,[&](float u){return Point{world(hull(u,1,d)+Y*.203f),tar,.011f,FERROUS};});
   for(int i=0;i<3;++i){
    V p=hull(.272f+.129f*i,.794f,d);
    rib(p+Z*(.021f*d),X*.051f,Y*.051f,.013f,gilt,BRASS);
    S.oval(world(p+Z*(.021f*d)),V(.048f,.048f,.023f),amber,CABIN,R,18);
   }
  }
  S.mesh(39,4,[&](float u,float v){V p=hull(u,1,v*2-1);return Point{world(p),wood,p,PAINT};});
  S.mesh(2,6,[&](float u,float v){V p=hull(1,v,2*u-1);return Point{world(p),wood,p,PAINT};});
  block(V(.681f,.842f,0),V(.613f,.248f,.411f),ivory);
  block(V(.681f,1.087f,0),V(.676f,.054f,.472f),wood);
  for(int i=0;i<4;++i){
   float x=.252f+.28f*i;
   block(V(x,.904f,.413f),V(.117f,.114f,.016f),iron,FERROUS);
   block(V(x,.904f,.431f),V(.094f,.086f,.009f),amber,CABIN);
  }
  rib(V(1.69f,.822f,.51f),X*.134f,Y*.134f,.041f,red,PAINT);
  V top(-.283f,5.147f,0),bottom(-.283f,.53f,0);
  spar(bottom,top,.045f,wood,PAINT);
  spar(top,top+Y*.27f,.015f);
  S.oval(world(top+Y*.231f),V(.046f),amber,CABIN);
  V bow(-2.589f,1.032f,0),aft(2.112f,1.359f,-.39f);
  spar(V(-1.967f,.778f,0),bow,.029f,wood,PAINT);
  spar(V(-.281f,1.371f,0),aft,.033f,wood,PAINT);
  spar(bow,top,.015f);
  spar(top,V(2.229f,.882f,0),.012f);
  spar(top,hull(.318f,1,1),.012f);
  spar(top,hull(.649f,1,1),.012f);
  // Curved canvas and sewn panels, with restrained lift at the leech.
  for(int side=0;side<2;++side){
   V foot(-.282f+(side?.052f:-.077f),side?1.411f:1.096f,0);
   V head=top-V(side?-.038f:.044f,side?.112f:.287f,0);
   V end=side?aft+Y*.051f:bow+X*.202f+Y*.102f;
   S.mesh(45,63,[&](float u,float v){
    float r=1-v;
    V q=mix(mix(foot,end,u),head,v);
    float panel=sin(PI*7*v);
    q.z+=.062f*sin(4.f*v+4.31f*t)*u*r+.82f*sin(PI*u)*r*(.613f+.43f*sin(PI*v))+
         .009f*panel*panel+.018f*sin(31.f*v-6.772f*t)*u*u*r;
    q.x+=.121f*side*sin(PI*v)*u;
    q.y-=.094f*r*sin(u*PI);
    return Point{world(q),side?ivory:col(0xe3d3bc),V(u,v,side),SAIL};
   });
  }
  S.mesh(19,7,[&](float u,float v){
   V q=top+V(.823f*u,.072f-.124f*u+.221f*(1-u)*(v-.5f)+.054f*sin(11*u-8*t)*u,.116f*sin(8*u-12*t)*u);
   return Point{world(q),red,q,RED};
  });
 }
};
// A kittiwake leaves the breakwater. Shoulder and wrist are driven at different phases.
void gull(Stage&S,float t){
 float u=t-3.26f,phase=13.97f*u+1.257f;
 float glide=ss(3.42f,3.97f,t);
 V origin(-1.19f+u*3.f,3.93f+1.173f*u+.189f*sin(3*t)+.526f*glide+.454f*ss(2.57f,1.24f,t)-.033f*sin(phase),.43f+1.987f*u+.59f*glide);
 float angle=atan2f(1.98f,3.01f);
 Axes R=Axes{}.turn(X,-.13f+.34f*glide).turn(Z,.317f+.106f*cos(3*t)).turn(Y,-angle);
 V white=col(0xe9eff5);
 S.oval(origin,V(.262f,.078f,.076f),white,FEATHER,R,23);
 S.oval(origin+R(V(.211f,.061f,0)),V(.086f,.079f,.074f),white,FEATHER,R,16);
 S.pipe(7,7,[&](float u){return Point{origin+R(V(.274f+.107f*u,.065f-.036f*u*u,0)),gilt,.024f*(1-.93f*u),BRASS};});
 S.oval(origin+R(V(-.217f,.014f,0)),V(.164f,.018f,.112f),white,FEATHER,R,13);
 float a=.163f+sin(phase)*(.83f-.76f*glide),b=-.262f+sin(phase-1.12f)*(1.03f-.93f*glide);
 for(float s:{-1.f,1.f}){
  V mid=V(.083f,.451f*sin(a),s*.453f*cos(a));
  V end=mid+V(-.281f,.47f*sin(b),s*.47f*cos(b));
  S.mesh(21,38,[&](float u,float v){
   V p=v<.5f?mix(V(0),mid,2*v):mix(mid,end,2*v-1);
   float chord=.263f*sqrt(1-v*v);
   V offset=V((u-.5f)*chord,.027f*sin(PI*u),0);
   V c=mix(white,iron,ss(.79f,.898f,v));
   return Point{origin+R(p+offset),c,V(u,v,0),FEATHER};
  });
 }
}
