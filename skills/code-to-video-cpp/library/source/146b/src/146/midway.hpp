#pragma once
#include "film.hpp"
struct Pier{
 Frame &b; float t;
 V origin=V(5.05f,.13f,32.86f),u=X.ry(-.381f),d=Z.ry(-.381f),glint;
 V cream=V(.257,.134,.059),red=V(.232,.007,.005);
 V radial(float a){return u*cosf(a)+Y*sinf(a);}
 V rim(float a,float radius,float z=0){return origin+radial(a)*radius+d*z;}
 void lamp(V p,V q,float r){
  b.face(p,b.rt*r,b.up*r,q);
 }
 void town(){
  for(int j=0;j<b.h;j++){
   float h=float(j)/b.h;
   V sky=mix(V(.0016,.006f,.029f),V(.016f,.092f,.231f),s(h));
   sky+=V(.319f,.053f,.043f)*(S(.41f,.826f,h)*S(.931f,.719f,h));
   for(int i=0;i<b.w;i++){
    float x=float(i)/b.w;
    float cloud=n2(x*8+.07f*t,43*h+2*n2(h*6,x*2));
    b(i,j)=sky*(.61f+.49f*cloud+.51f*bump((x-.44f)*3));
   }
  }
  RNG g{923};
  for(int i=0;i<157;i++){
   V p={g(-71,69),g(-8,-2),g(57,151)};
   float width=g(1,4),top=g(-15,-2)+sin(p.x*.14f)*5;
   V wall=mix(V(.0013,.004,.013),V(.021,.034,.061),g());
   b.box({p.x,top-11,p.z},{width,11,1.6},wall);
   RNG fixture{unsigned(i)*3147};
   float mast=fixture(0,5);
   for(int k=0;k<5;k++){
    float x=p.x+width*fixture(-.74f,.74f);
    b.box({x,top,p.z},{fixture(.21f,.66f),fixture(.23f,1.49f),1.133f},wall*.79f);
   }
   if(mast>3.17f){
    V a={p.x,top,p.z};
    for(int k:{-1,1})b.line(a+X*(k*.323f),a+Y*mast,.031f,wall*.42f);
    b.line(a,a+Y*(mast+.736f),.041f,wall*.54f);
    for(int j=0;j<2;j++)lamp(a+Y*(mast-.481f*j),V(3.46f,.043f,.001f),.082f);
   }
   for(int y=0;y<19;y++)for(int j=0;j<int(width*2);j++){
    if(g()<.5f)continue;
    lamp({p.x+j-width+.32f,top-.93f-y*1.41f,p.z-1.63f},mix(V(1,.29,.068),V(.089,.325,1.75),g())*g(.07f,2.24f),.169f);
   }
  }
  for(int i=0;i<72;i++){
   float x=g(-25,25);
   V p={x,-10.f,g(24,48)};
   float top=g(-2.89f,1.f);
   b.box(p,{1.3f,4.36f+top,1.f},V(.004,.012,.026));
   for(int j=0;j<5;j++){
    lamp(p+V(.39f*j-.8f,4.36f+top,-1.1f),V(6.33f,1.82f,.306f),.062f);
   }
  }
  b.face({0,-9.72f,27},X*37,Y*3,V(.005,.019,.046));
 }
 void pod(V p,int i){
  V beam=V(.036,.043,.081);
  V c=p-Y*.744f;
  for(int j:{-1,1}){
   V q=c+d*(j*.38f);
   b.line(q+u*.277f,p+d*(j*.31f),.016f,beam);
   b.line(q-u*.277f,p+d*(j*.31f),.016f,beam);
  }
  b.cube(c,u*.354f,Y*.134f,d*.356f,i%3?red:V(.016,.191,.21));
  b.cube(c+Y*.239f,u*.327f,Y*.11f,d*.341f,V(.097,.241,.241));
  b.cube(c+Y*.363f,u*.392f,Y*.022f,d*.39f,red);
  b.cube(c+Y*.141f,u*.382f,Y*.019f,d*.39f,cream);
  for(int h:{-1,1})for(int j:{-1,1}){
   V a=c+u*(j*.312f)+d*(h*.34f);
   b.line(a,a+Y*.372f,.016f,V(.59,.32,.15));
   lamp(a+Y*.348f,V(9.f,3.3f,.7f),.034f);
   lamp(a-Y*.096f,V(8.7f,.23f,.04f),.031f);
  }
 }
 void ride(){
  town();
  constexpr int N=24;
  float phase=.212f+.243f*t;
  float R=5.48f;
  for(int k:{-1,1}){
   float z=k*.56f;
   for(int i=0;i<N;i++){
    float a=phase+i*TAU/N,l=phase+(i+1)*TAU/N;
    V p=rim(a,R,z),q=rim(l,R,z);
    for(int j=0;j<4;j++){
     float r=R-.109f*j;
     b.line(rim(a,r,z),rim(l,r,z),j==0?.092f:.049f,j%2?red:cream);
    }
    b.line(p,origin+d*z,.045f,red);
    b.line(p,rim(a+.5f,1.17f,z),.011f,V(.479,.294,.143));
    b.line(p,rim(a-.5f,1.17f,z),.011f,V(.479,.294,.143));
    b.line(rim(a,.97f,z),rim(l,.97f,z),.04f,cream);
    b.line(rim(a,3.85f,z),rim(l,3.85f,z),.031f,cream);
    b.line(p,rim(l,R-.35f,z),.036f,cream);
    if(k==1)continue;
    pod(rim(a,R,-1.077f),i);
    b.line(rim(a,R,-1.077f),rim(a,R,.56f),.031f,red);
    for(int j=0;j<7;j++){
     V q=mix(rim(a,R,-.662f),rim(l,R,-.662f),j/7.f);
     V lampColor=V(11.f,2.3f,.243f);
     lamp(q,lampColor*(j==0?12.f:.44f),j==0?.062f:.025f);
     lamp(mix(rim(a,R-.297f,-.649f),rim(l,R-.297f,-.649f),j/7.f),V(11.3f,.36f,.039f),.027f);
    }
    for(int j=1;j<17;j++){
     V r=rim(a,j*.28f+.43f,-.614f);
     float on=.096f+.791f*bump((fr(.49f*t-j*.043f+i*.084f)-.5f)*5.06f);
     lamp(r,(i%3?V(6.03f,1.72f,.22f):V(.051f,2.73f,8.712f))*on,.036f);
    }
   }
   for(int j:{-1,1}){
    V a=origin+d*(k*1.14f),p=a+u*(j*3.61f)-Y*9.f;
    b.line(a,p,.144f,red);
    b.line(a-d*.21f,p-d*.21f,.043f,cream);
    b.line(a+Y*(-2.62f)+u*(j*1.136f),a+Y*(-2.62f),.068f,red);
    for(int i=1;i<=30;i++)lamp(mix(a,p,i/31.f)-d*.167f,V(7.2f,1.87f,.21f),.037f);
   }
  }
  b.tube(origin+d*1.45f,origin-d*1.45f,.52f,.52f,[&](V,V n,float){return red*(1+n.y);},45);
  b.ball(origin-d*1.449f,u*.63f,Y*.63f,d*.12f,[&](V,V n){return V(.7f,.177f,.023f)*(.86f+n.y*.71f);},33,22);
  for(int i=0;i<26;i++){
   lamp(rim(i*TAU/26,.48f,-1.594f),V(11.f,4.f,.49f),.037f);
   if(i%2==0)b.line(rim(i*TAU/26+phase,.37f,-1.59f),origin-d*1.59f,.017f,V(8.f,1.77f,.082f));
  }
  for(int i=0;i<18;i++){
   V a={-17.f+i*2.1f,-4.12f+1.48f*sinf(i*.372f),23.27f};
   V p={-17.f+(i+1)*2.1f,-4.12f+1.48f*sinf((i+1)*.372f),23.27f};
   b.line(a,p,.025f,V(.014,.016,.028));
   lamp(a-Y*.121f,i%4==1?V(.72f,18.71f,52.6f):V(69.f,19.7f,.86f),.082f);
  }
  V post={-9.26f,2.237f,23.61f};
  b.line(post-Y*12,post,.092f,V(.001,.006,.021));
  b.line(post,post+X*.96f,.069f,V(.001,.006,.021));
  glint=post+X*.911f-Y*.21f;
  b.box(glint+Y*.14f,{.41,.11,.33},V(.008,.027,.067));
  lamp(glint,V(24.1f,111.f,234.f),.141f);
 }
};
