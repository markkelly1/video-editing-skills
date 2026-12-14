// CISZA. A theatre poster printed from a moving jaw and five typewriter keys.
#include "press.hpp"
constexpr V up{0,0,1},black{0,0,0},rim{2,.18f,.87f};
struct Mouth:Printer{
 float close,shock,slack,twist;
 Mouth(Studio& studio,float frame):Printer{studio,frame}{
  close=ease(96,107,f)-.105f*bell(f,111,4);
  shock=0;
  for(int i=0;i<5;i++)shock+=bell(f,19+17*i,3);
  slack=.023f*sinf(f*.083f)+.048f*bell(f,94,7);
  twist=-.051f+.088f*ease(0,124,f);
 }
 float baseline(float u)const{return -.026f+.281f*u*u+.108f*u;}
 V lip(float u,float angle,int side)const{
  float a=powf(max(.00001f,1-u*u),.663f);
  float lobes=bell(fabsf(u),.245f,.147f);
  float tension=side>0?.639f-.175f*close:.72f-.257f*close;
  float bulge=side>0?.24f+.076f*lobes:.286f+.041f*bell(u,-.18f,.263f);
  float x=1.862f*u+.032f*sinf(8.12f*u)*a;
  float flex=.022f*sinf(16.6f*u+side*.6f)+.019f*sinf(21.9f*u-side*2.01f);
  float y=baseline(u)+side*a*(tension+.065f*lobes*(side>0)+slack+.043f*shock+.57f*flex);
  float d=cosf(angle),n=sinf(angle);
  float r=a*(bulge+.015f*sinf(14*u+angle));
  x+=.029f*r*sinf(29*u)*cosf(angle);
  float z=.044f+.045f*sq(u)+r*(n+.034f*sinf(46*u));
  return {x,y+side*r*d,z};
 }
 void mouth(){
  grid(142,16,[&](float t,float v){
   float u=2*t-1;
   V p=lerp3(lip(u,pi*.5f,-1),lip(u,pi*.5f,1),v);
   p.z=-.044f-.24f*sinf(pi*t)*sinf(pi*v);
   return Point{p,black};
  });
  for(int side:{-1,1}){
   grid(248,40,[&](float t,float v){
    float u=2*t-1,a=2*pi*v;
    V p=lip(u,a,side);
    V tangent=unit(lip(u+.0001f,a,side)-lip(u-.0001f,a,side));
    V across=unit(lip(u,a+.001f,side)-lip(u,a-.001f,side));
    V n=unit(cross(across,tangent))*side;
    float dd=dot(n,unit({-.37f,.77f,.63f}));
    float brush=.336f+.713f*dd+.092f*sinf(12.f*u+8*a)+.055f*sinf(76*u+.6f*sinf(83*u));
    if(side<0)brush=.573f+.39f*dd+.19f*cosf(15*u+6*a)+.088f*sinf(82*u+2*a);
    return Point{p,{1,brush,v+.013f*sinf(u*23+side)+.0034f*cosf(86*u)}};
   });
   // A dry flat brush leaves a few separated bristles beyond the contour.
   for(int j=0;j<31;j++){
    float begin=-1+1.73f*hash(19+j*367+side*911),span=.042f+.214f*hash(j*3189+side);
    float size=.006f+.012f*hash(811*j+17);
    V a=lip(begin,0,side),d=lip(begin+span,0,side);
    V b=lip(begin+span*.3f,0,side)+V{.009f,side*(.017f+size),.018f};
    V c=lip(begin+span*.73f,0,side)+V{-.012f,side*.031f,.036f};
    curve(a,b,c,d,size*.51f,.0008f,j%5?V{5,0,0}:black,8);
   }
  }
 }
 void key(int i){
  float beat=f-(19+17*i);
  float strike=ease(-11,0,beat)+.127f*bell(beat,.5f,2.4f)-.065f*bell(beat,4.9f,2.96f);
  float angle=(-1.136f+.192f*cosf(2.7f*i))*(1-strike);
  float x=(i-2)*.559f;
  float side=x/1.862f;
  float y=baseline(side)-.183f+.288f*strike-.099f*close-.014f*cosf(i*2.1f);
  V centre{x,y,.036f+.205f*strike-.068f*close};
  float cant=.117f*sinf(i*4.03f+1.f)+side*.085f+.071f*shock*(1-strike);
  V X=zrot(yrot({1,0,0},-.245f*side),cant);
  V Y=zrot(yrot(xrot({0,1,0},angle),-.245f*side),cant);
  V Z=cross(X,Y);
  auto local=[&](float a,float b,float z){return centre+X*a+Y*b+Z*z;};
  V pivot={x*.78f,baseline(side)-.578f+.19f*close,-.021f};
  V socket=local(0,0,-.09f);
  V tangent=unit(socket-pivot),top=lerp3(pivot,socket,.578f);
  rod(pivot,socket,.043f,{3,.108f,.213f},6);
  rod(pivot,top,.072f,{4,.36f,.61f},7);
  rod(pivot+up*.061f,top+up*.061f,.042f,{3,.06f,.109f},6);
  rod(top+up*.051f,socket+up*.037f,.013f,{3,.69f,.289f},6);
  rod(top-tangent*.033f,top,.082f,{3,.226f,.294f},7);
  rod(top-tangent*.033f+up*.068f,top+up*.066f,.03f,{3,.71f,.189f},6);
  auto shell=[&](float r,float depth,float over,V colour){
   grid(47,4,[&](float u,float v){
    float a=2*pi*u;
    V p=local(r*cosf(a),r*sinf(a),depth+(over-depth)*v);
    V n=X*cosf(a)+Y*sinf(a);
    return Point{p,paint(p,n,colour)};
   });
  };
  auto face=[&](float r,float z,V c){
   grid(54,9,[&](float u,float v){
    float a=2*pi*u;
    V p=local(r*v*cosf(a),r*v*sinf(a),z+.011f*(1-v*v));
    return Point{p,paint(p,Z,c)};
   });
  };
  shell(.269f,-.106f,.042f,rim);
  face(.269f,.042f,black);face(.243f,.047f,{4,.26f,.65f});face(.233f,.054f,black);
  face(.218f,.063f,{3,.714f,.438f});
  for(float z:{-.068f,.03f}){
   sweep([&](float u){return local(.269f*cosf(2*pi*u),.269f*sinf(2*pi*u),z);},[](float){return V{.012f,.012f};},[](float,float){return rim;},42,9);
  }
  auto letter=[&](float x,float y){return local(x*.01f,y*.01f,.077f);};
  auto blockInk=[&](float x1,float y1,float x2,float y2,float w1,float w2){
   float dx=x2-x1,dy=y2-y1,il=.5f/sqrtf(dx*dx+dy*dy);
   V a=letter(x1,y1),b=letter(x2,y2),r=(X*dy-Y*dx)*(.01f*il);
   s.quad(a-r*w1,a+r*w1,b+r*w2,b-r*w2,black);
  };
  auto curveInk=[&](V a,V b,V c,V d,float w,float v){
   grid(22,2,[&](float u,float t){
    V q=bez(a,b,c,d,u),dir=unit(bez(a,b,c,d,u+.001f)-bez(a,b,c,d,u-.001f));
    V p=q+V{dir.y,-dir.x,0}*((t-.5f)*lerp1(w,v,u));
    return Point{letter(p.x,p.y),black};
   });
  };
  if(i==0){
   curveInk({9,9},{3,19},{-10,14},{-10,0},5.7f,6.4f);
   curveInk({-10,0},{-10,-14},{2,-18},{10,-8},6.4f,5.7f);
   blockInk(8,5,8,13,4,5);
  }else if(i==1){
   blockInk(0,-13,1,13,6.3f,7.6f);blockInk(-8,12,9,13,4,4.5f);blockInk(-8,-13,9,-12,4.5f,4.7f);
  }else if(i==2){
   curveInk({8.6f,9.3f},{3.3f,17},{-9.6f,14},{-8.6f,6},5.1f,5.7f);
   curveInk({-8.6f,6},{-7.7f,-1},{8,2},{8.6f,-6},5.7f,6.1f);
   curveInk({8.6f,-6},{9.6f,-14},{-4,-17},{-10,-8},6.1f,5.3f);
  }else if(i==3){
   blockInk(-9,12,11,13,5.5f,5.4f);blockInk(8,13,-9,-13,6.4f,6.7f);blockInk(-11,-13,10,-12,5.3f,5.7f);
  }else{
   blockInk(-10.5f,-14,-1,14,5.4f,5.3f);blockInk(-1,14,10.5f,-14,6.9f,7.1f);blockInk(-6,-6,7,-4.8f,4.1f,3.9f);
  }
 }
 void print(){mouth();for(int i=0;i<5;i++)key(i);}
};
void render(int w,int h,int f){
 float u=ease(-16,148,f);
 Studio paper(w*2,h*2,.172f-.263f*u,.11f-.176f*u,4.891f-.282f*u);
 Mouth stage(paper,float(f));stage.print();paper.expose(2);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)render(w,h,f);
 return fflush(stdout)!=0;
}
