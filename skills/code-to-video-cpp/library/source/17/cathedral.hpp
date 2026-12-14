#pragma once
#include "bench.hpp"
namespace vespers {
// The exterior is built in metres on a miniature stage. It is photographed
 // over a larger field than the final lens to leave room for refraction.
enum {city=1,stone,slate,lime,brass,shadow,ember,candle,rose,slab,glow};
struct Source{V p,rgb;float r;};
struct Facade:Shop{
 vector<Source> bulbs;
 void box(int m,V o,V h){
  V a=X*h.x,b=Y*h.y,c=Z*h.z;
  for(int i:{-1,1}){
   V p=o+c*i;quad(p-a-b,p+a-b,p+a+b,p-a+b,m);
   p=o+a*i;quad(p-b-c,p+b-c,p+b+c,p-b+c,m);
   p=o+b*i;quad(p-a-c,p+a-c,p+a+c,p-a+c,m);
  }
 }
 void line(int m,V a,V b,float r){wire(m,r,1,5,[&](float t){return mix(a,b,t);});}
 void crossFinial(V tip,float h){
  line(brass,tip,tip+Y*h,h*.036f);line(brass,tip+Y*h*.61f-X*h*.245f,tip+Y*h*.61f+X*h*.245f,h*.035f);
  ball(brass,tip+Y*h*.43f,h*.067f,{},6,4);
 }
 void peak(V o,float r,float h,bool cross=true){
  V tip=o+Y*h;
  for(int j=0;j<8;j++){
   auto d=[&](int k){return V(cosf(tau*k/8),0,sinf(tau*k/8));};
   V a=o+d(j)*r,b=o+d(j+1)*r;
   tri(a,b,tip,unit(::cross(b-a,tip-a)),slate);
   line(lime,a,tip,r*.038f);
   if(r<.18f)continue;
   for(int i=1;i<6;i++){float f=i/6.f;line(roofTint(i),mix(a,tip,f),mix(b,tip,f),r*.024f);}
  }
  if(cross)crossFinial(tip,r*.57f);
 }
 static int roofTint(int k){return k%2?slate:brass;}
 void lancet(V p,float w,float H,int glass=ember,bool detailed=true){
  auto point=[&](float u){float k=abs(u*2-1);return p+V((u*2-1)*w,H+w*sqrtf(max(0.f,4-sq(1+k))),0);};
  grid(glass,14,1,[&](float u,float t){V a=point(u);a.y=mix(p.y,a.y,t);return Vertex{a,Z};});
  float r=w*(detailed?.073f:.152f);
  for(int s:{-1,1})line(stone,p+X*w*s,point(s>0?1:0)+Z*r,r);
  wire(lime,r,14,5,[&](float u){return point(u)+Z*r;});
  if(!detailed)return;
  for(int s=-2;s<=2;s++){float v=.5f+s*.145f;V top=point(v);line(s?shadow:stone,p+X*(top.x-p.x)+Z*r,top+Z*r,r*.35f);}
  for(int j=1;j<5;j++)line(shadow,p+V(-w,H*j*.21f,r),p+V(w,H*j*.21f,r),r*.22f);
  ring(stone,p+V(0,H+w*.74f,r),w*.293f,r*.59f,{},16,6);
 }
 void fin(V o,float w,float h){
  box(stone,o+Y*(h*.5f),V(w,h*.5f,w));
  for(int j=1;j<=3;j++)box(lime,o+Y*(h*.23f*j),V(w*1.32f,w*.30f,w*1.35f));
  peak(o+Y*h,w*1.46f,h*.33f,false);
 }
 void tower(float x,float h){
  V pos{x,-2.5f,-.44f};
  box(stone,pos+Y*(h*.5f),V(.508f,h*.5f,.66f));
  for(float y:{.41f,1.58f,1.65f,2.811f,2.94f,h-.33f,h-.044f,h+.03f})box(lime,pos+Y*y,V(.562f,.034f,.709f));
  for(float y:{.54f,1.79f,3.09f})for(int s:{-1,1})lancet(pos+V(s*.194f,y,.668f),.145f,y>3?h-y-.60f:.614f,y<1?shadow:ember);
  for(int s:{-1,1}){
   V p=pos+V(s*.465f,0,.628f);fin(p,.091f,h+.13f);
   fin(p+X*(s*.147f)+Z*.20f,.081f,h*.79f);
   for(int k=0;k<4;k++)fin(p+V(-s*.095f,1.77f+.58f*k,.15f),.026f,.47f);
   fin(p-Z*1.23f,.078f,h+.06f);
  }
  for(int k=-3;k<=3;k++)lancet(pos+V(k*.119f,h-.301f,.673f),.038f,.148f,shadow,false);
  V top=pos+Y*(h+.068f);
  box(stone,top+Y*.074f,V(.414f,.125f,.5f));
  peak(top+Y*.129f,.587f,1.54f);
  for(int i=0;i<8;i++){
   V d=V(cosf(i*tau/8),0,sinf(i*tau/8));
   peak(top+d*.469f+Y*.27f,.104f,.341f,false);
  }
 }
 void wheel(){
  V o=V(0,.015f,.118f);
  grid(rose,92,1,[&](float u,float r){return Vertex{o+dir(u*tau)*(.663f*r),Z};});
  for(float r:{.056f,.14f,.218f,.531f,.611f,.661f,.698f,.732f})ring(r>.63f?lime:shadow,o+Z*.018f,r,r>.63f?.022f:.01f,{},64,5);
  for(int i=0;i<16;i++){
   Basis b=Basis().spin(tau*i/16);
   line(shadow,o+Z*.028f+b.x*.145f,o+Z*.028f+b.x*.653f,.009f);
   ring(stone,o+b.x*.575f+Z*.026f,.041f,.012f,{},13,5);
   wire(shadow,.009f,27,5,[&](float u){return o+b.x*(.365f+.147f*cosf(u*tau))+b.y*(.057f*sinf(u*tau))+Z*.035f;});
  }
  for(int k=0;k<8;k++)ring(shadow,o+dir(k*tau/8)*.098f+Z*.026f,.035f,.008f,{},10,5);
 }
 void nave(){
  for(int i=0;i<9;i++){
   box(stone,V(0,-2.414f-i*.034f,i*.187f+.15f),V(3.31f+i*.038f,.031f,.28f));
   box(lime,V(0,-2.404f-i*.034f,i*.187f+.39f),V(3.31f+i*.038f,.009f,.055f));
  }
  for(int sg:{-1,1}){
   V p=V(2.45f*sg,-2.66f,1.39f);
   for(int i=0;i<8;i++)fin(p+X*(i*.12f*sg),.032f,.64f-.062f*i);
   line(lime,p+Y*.78f,p+X*(sg*1.f)+Y*.17f,.042f);
  }
  box(stone,V(0,-.828f,-1.45f),V(1.29f,1.716f,1.53f));
  box(slate,V(0,.74f,-1.77f),V(1.2f,.16f,1.71f));
  V a(-1.28f,.805f,.085f),b(1.28f,.805f,.085f),top(0,1.997f,.085f);
  tri(a,b,top,Z,stone);line(lime,a,top,.05f);line(lime,b,top,.05f);
  line(brass,a+Y*.068f,top+Y*.068f,.014f);line(brass,b+Y*.068f,top+Y*.068f,.014f);
  crossFinial(top,.313f);
  for(int i=-4;i<=4;i++)lancet(V(i*.198f,.945f,.09f),.061f,.62f-.129f*abs(i),ember,false);
  for(float y:{-.79f,-.864f,.805f,.87f})box(lime,V(0,y,.116f),V(1.292f,.032f,.059f));
  wheel();
  for(int i=-1;i<=1;i++){
   float x=.75f*i,r=i?.245f:.307f;
   V p=V(x,-2.415f,.139f);
   lancet(p,r,.784f,candle);
   for(int j=1;j<5;j++){
    float w=r+.024f*j;
    wire(j%2?lime:stone,.022f,18,5,[&](float u){float a=u*2-1;return p+V(w*a,.782f+w*sqrtf(4-sq(1+abs(a))),.021f*j);});
   }
   for(int s:{-1,1}){
    fin(p+V(s*(r+.091f),0,.18f),.045f,1.419f);
    line(lime,p+V(s*.366f,.913f,.16f),p+V(0,1.616f,.14f),.037f);
   }
  }
  for(int i:{-1,1}){
   for(int q=-1;q<=1;q++)lancet(V(i*.954f+q*.12f,-.551f,.104f),.041f,1.01f,candle,false);
   for(int j=0;j<2;j++)towerSide(i,j);
   tower(1.738f*i,i<0?4.289f:4.202f);
  }
 }
 void towerSide(int s,int j){
  V p(s*(2.576f+j*.526f),-2.48f,-.64f-j*.392f);
  float h=2.641f-j*.54f;
  box(stone,p+Y*h*.5f,V(.30f,h*.5f,.6f));
  lancet(p+V(0,.274f,.612f),.178f,.94f-j*.18f);
  peak(p+Y*h,.431f,.897f,false);
  fin(p+V(s*.234f,0,.542f),.086f,h-.09f);
  wire(lime,.081f,21,7,[&](float u){return p+V(-s*u*.74f,h-.263f+.78f*sqrtf(u),.738f);});
 }
 void street(float t){
  for(int i=0;i<22;i++){
   U n=i*1133+901;float h=1.2f+rn(n)*2.21f;
   V p=V((3.58f+rn(n+1)*9.f)*(i%2?1:-1),-3.1f,-rn(n+2)*7);
   box(city,p+Y*(h*.5f),V(.738f,h*.5f,.762f));
   float rise=.41f+.51f*rn(n+3);
   V cap=p+Y*h;
   V top=cap+Y*rise;
   for(int side:{-1,1}){
    V a=cap+X*.813f*side;
    quad(a+Z*.85f,a-Z*.85f,top-Z*.85f,top+Z*.85f,slate);
    line(slate,a+Z*.864f,top+Z*.864f,.048f);
   }
   tri(cap-X*.732f+Z*.761f,cap+X*.732f+Z*.761f,top+Z*.761f,Z,city);
   box(city,cap+V(.432f,rise*.5f,.238f),V(.076f,rise*.535f,.12f));
   box(slate,cap+V(.432f,rise*1.04f,.238f),V(.116f,.046f,.14f));
   box(ember,cap+V(.0f,rise*.354f,.788f),V(.058f,.099f,.015f));
   for(int k=0;k<3;k++)box(slate,p+V(0,h-.665f-k*.582f,.792f),V(.783f,.012f,.074f));
   
   for(int k=-2;k<=2;k++)for(int j=0;j<3;j++){
    if(rn(n+13+k+j*23)<.28f)continue;
    box(ember,p+V(k*.247f,h-.422f-j*.582f,.78f),V(.06f,.129f,.013f));
   }
  }
  for(int k:{-1,1}){
   for(int row=0;row<3;row++){
    float z=4.7f+2.11f*row;
    auto cord=[&](float u){return V(.159f*z+k*(.581f+u*5.47f),-1.85f-.05f*row+(.77f+row*.66f)*u+.922f*u*u+.11f*sinf(4*u+5*t+row+k),z+.425f*sinf(pi*u));};
    wire(shadow,.008f,32,5,cord);
    for(int j=0;j<17;j++){
     float a=j/16.f;V p=cord(a)-Y*(j%4?.043f:.107f);
     float intensity=(1.67f+2.61f*rn(j*8337+row*295+k+16))*.7f+1.54f*sq(sinf(j*5+row*11+t*1.8f));
     V rgb=(j%4==0?V(1,.286f,.061f):V(1,.623f,.192f))*intensity;
     bulbs.push_back({p,rgb,j%4==0?.038f:.0205f});
    }
   }
  }
  for(int i=0;i<166;i++){
   U k=67981u*i;V p=V((rn(k+1)-.5f)*26,-2.153f+rn(k+2)*.51f,rn(k+3)*8.2f);
   bulbs.push_back({p,(i%8?V(1,.33f,.044f):V(.06f,.38f,1))*(rn(k+5)*4+.82f),.018f+.02f*rn(k+9)});
  }
 }
};
} // namespace
