// 01a. Chased brass on sapele, a radial geometry for arches, steamliner and dial.
#pragma once
#include "studio.h"
namespace Express {
enum {plain,brass,lamp,glass,verm,deep,carved,reflection};
const Ink gold(0xd7a34f,brass),pale(0xffdf98,brass),shade(0x8e5729,brass),jade(0x28605c,carved),coal(0x12202a,deep),blue(0x183842,deep),sea(0x408678,carved),sun(0xffdd8c,lamp),pearl(0xffefb0,lamp),red(0xca2924,verm),burgundy(0x771922,verm),port(0x214350,glass);
constexpr float R=39;
Basis track(float s){
 float a=max(0.f,s)/R;
 return {{R*(1-cosf(a)),0,R*sinf(a)+min(0.f,s)},{cosf(a),0,-sinf(a)},Y,{sinf(a),0,cosf(a)}};
}
struct Stage : Scene {
 float t,front;
 Basis loco,localCab;
 vector<V> bulbs;
 void wheel(Basis f,float r,float turn){
   V p=f.p,x=f.x,y=f.y,z=f.z;
   rod(p-x*.2f,p+x*.065f,r,coal,24);
   ring(p+x*.09f,y,z,r*.74f,r*.97f,0,tau,.05,gold,24);
   for(int i=0;i<8;i++){
     float a=i*tau/8+turn;V u=y*cosf(a)+z*sinf(a);
     beam(p+x*.096f,p+x*.096f+u*r*.83f,.05f,.065f,shade,x);
   }
   rod(p+x*.08f,p+x*.16f,r*.26f,gold,12);
 }
 void car(Basis b,bool first,int index,Ink paint,bool close){
   Ink low=paint.color.x>.55f?burgundy:blue;
   auto pt=[&](float x,float y,float z){return b.at(x,y,z);};
   auto line=[&](float x,float y,float z,float w,float h,float d,Ink ink){box(b,{x,y,z},{w,h,d},ink);};
   float length=first?7.07f:8.86f,cz=-4.48f+length*.5f;
   line(0,.48f,0,2.42f,.44f,8.78f,coal);
   line(0,1.44f,cz,3.06f,1.52f,length,paint);
   line(0,2.78f,cz,2.99f,1.23f,length,low);
   line(0,3.43f,cz,3.06f,.15f,length,paint);
   line(0,2.37f,-4.59f,2.5f,2.85f,.28f,coal);
   for(int j=0;j<16;j++){
     float a=pi*j/16,h=pi*(j+1)/16;
     V a0=pt(1.53f*cosf(a),3.5f+.45f*sinf(a),cz),b0=pt(1.53f*cosf(h),3.5f+.45f*sinf(h),cz);
     V d=b.z*(length*.5f);
     V n=unit(b.x*(.45f*cosf(a))+b.y*(1.53f*sinf(a))),m=unit(b.x*(.45f*cosf(h))+b.y*(1.53f*sinf(h)));
     squad(a0-d,b0-d,b0+d,a0+d,n,m,m,n,first?paint:low);
   }
   for(int h=0;h<4;h++)line(0,3.97f,-3.6f+1.63f*h,.83f,.14f,1.03f,h%2?shade:coal);
   int windows=first?5:8;
   for(int side : {-1,1}){
     float x=side*1.53f;
     line(x,.7f,cz,.1f,.18f,length,low);
     line(x,1.12f,cz,.075f,.076f,length,pale);
     line(x,1.31f,cz,.08f,.043f,length,gold);
     line(x,2.11f,cz,.09f,.079f,length,pale);
     line(x,3.43f,cz,.072f,.07f,length,gold);
     for(int k=0;k<windows;k++){
       float u=first?(-3.74f+1.24f*k):(-3.86f+1.08f*k);int seed=index*75+k*7+side;
       if(first&&k<3){
         for(int j=0;j<8;j++)line(x,2.4f+.113f*j,u,.062f,.049f,1.02f,j==0||j==7?gold:coal);
       }else{
         line(x,2.81f,u,.094f,1.08f,.91f,gold);
         line(x+side*.016f,2.81f,u,.088f,.96f,.79f,coal);
         line(x+side*.03f,2.83f,u,.081f,.83f,.7f,first?port:(randf(seed)>.27f?sun*(.59f+.32f*randf(seed+1)):port));
         if(close||first)line(x+side*.069f,3.f,u,.05f,.041f,.81f,shade);
       }
     }
     if(first)for(int n=0;n<3;n++){
       float s=-.15f-1.32f*n;
       line(x+side*.035f,1.74f,s,.045f,.072f,1.08f,gold);
     }
     for(float z:{-3.7f,-2.6f,2.31f,3.41f}){
       if(first&&z>2)z-=.8f;
       Basis f={pt(side*1.12f,.48f,z),b.x*side,Y,b.z};
       if(close) wheel(f,.45f,-(front-index*9.24f+z)/.45f);
       else rod(f.p-.16f*f.x,f.p+.17f*f.x,.46f,coal,10);
     }
   }
   if(!first)return;
   // The nose is lofted in horizontal sections. Each brass stripe follows the same outline.
   struct Row{float y,r,l;Ink ink;};
   Row rows[]={
    {.34f,1.18f,1.76f,coal},{.56f,1.49f,1.96f,low},{.7f,1.55f,2.12f,gold},
    {.78f,1.55f,2.12f,paint},{1.07f,1.55f,2.05f,pale},{1.15f,1.55f,2.07f,paint},
    {1.29f,1.55f,2.05f,gold},{1.34f,1.55f,2.05f,paint},
    {1.56f,1.55f,2.02f,paint},{2.06f,1.54f,1.78f,pale},{2.15f,1.55f,1.73f,paint},
    {2.29f,1.5f,1.56f,gold},{2.37f,1.46f,1.52f,port},{3.24f,1.43f,1.f,gold},
    {3.31f,1.45f,.97f,paint},{3.53f,1.53f,1.05f,paint},{3.7f,1.39f,.88f,paint},
    {3.87f,.93f,.72f,paint},{3.95f,.05f,.27f,paint}
   };
   float tip=cz+length*.5f-.003f;
   auto nose=[&](int j,float a,float d=0.f){const Row &r=rows[j];return pt((r.r+d)*sinf(a),r.y,tip+(r.l+d)*cosf(a));};
   for(int j=0;j+1<(int)std::size(rows);j++){
     float slope=-(rows[j+1].l-rows[j].l)/(rows[j+1].y-rows[j].y);
     auto norm=[&](float a){return unit(b.x*sinf(a)+b.z*cosf(a)+Y*(slope*cosf(a)));};
     for(int i=0;i<44;i++){
       float a=(i/44.f-.5f)*pi,h=((i+1)/44.f-.5f)*pi;
       squad(nose(j,a),nose(j,h),nose(j+1,h),nose(j+1,a),norm(a),norm(h),norm(h),norm(a),rows[j].ink);
     }
   }
   for(int i=-2;i<=2;i++)beam(nose(12,i*.64f,.019f),nose(13,i*.64f,.019f),.06f,.07f,gold,b.x);
   for(int j=0;j<12;j++)beam(nose(j,0,.028f),nose(j+1,0,.028f),.12f,.115f,gold);
   for(int side:{-1,1}){
     for(int j=0;j<4;j++){
       float z=1.835f-j*.124f;
       V l,r;for(int k=0;k<=20;k++){
          float a=side*(.152f+.061f*k);r=pt(sinf(a)*1.573f,z,tip+cosf(a)*(2.097f-.48f*(z-1.56f)));
          if(k)beam(l,r,.045f,.053f,j==0?pale:shade);
          l=r;
       }
     }
     V p=pt(side*.98f,1.04f,tip+1.586f);
     rod(p-b.z*.12f,p+b.z*.115f,.179f,gold,20);
     rod(p+b.z*.118f,p+b.z*.142f,.12f,pearl,18);
   }
   V p=pt(0,1.86f,tip+1.92f);
   rod(p-.42f*b.z,p+.186f*b.z,.397f,low,32);
   rod(p+.166f*b.z,p+.23f*b.z,.363f,gold,32);
   rod(p+.23f*b.z,p+.252f*b.z,.296f,coal,32);
   rod(p+.252f*b.z,p+.272f*b.z,.246f,pearl*1.6f,32);
   bulbs.push_back(p+.276f*b.z);
   rod(pt(0,3.77f,1.65f),pt(0,4.08f,1.65f),.31f,shade,16);
   rod(pt(0,4.08f,1.65f),pt(0,4.145f,1.65f),.38f,gold,16);
   for(int side:{-1,1}){
     V a=pt(side*.96f,.61f,4.02f);
     rod(a,a+b.z*.52f,.17f,coal,12);
     rod(a+b.z*.52f,a+b.z*.65f,.275f,gold,20);
     rod(a+b.z*.65f,a+b.z*.685f,.203f,coal,20);
   }
 }
 void viaduct(){
   // Longitudinal bent deck, ties, dancing line of gold across their heads.
   for(int i=-100;i<132;i++){
     float s=i*.65f;Basis a=track(s),b=track(s+.65f);
     for(float k:{-1.08f,1.08f}){
       beam(a.at(k,-.116f),b.at(k,-.116f),.158f,.208f,shade);
       beam(a.at(k,-.018f),b.at(k,-.018f),.166f,.055f,pale);
     }
     box(a,{0,-.313f,0},{3.62f,.165f,.296f},shade);
     quad(a.at(-2.15f,-.42f),a.at(2.15f,-.42f),b.at(2.15f,-.42f),b.at(-2.15f,-.42f),blue);
     if(i<0)continue;
     for(float k:{-2.16f,2.16f}){
       quad(a.at(k,-.42f),b.at(k,-.42f),b.at(k,-1.63f),a.at(k,-1.63f),jade);
       beam(a.at(k,-.42f),b.at(k,-.42f),.2f,.2f,gold);
       beam(a.at(k,-1.55f),b.at(k,-1.55f),.195f,.18f,shade);
       float x=k*1.045f;
       beam(a.at(x,i%2?-.52f:-1.45f),b.at(x,i%2?-1.45f:-.52f),.1f,.09f,sea);
     }
   }
   for(int i=0;i<8;i++){
     float s=i*10.4f;
     Basis a=track(s),b=track(s+10.4f);V delta=b.p-a.p;
     V u=unit(delta),crossing=unit(cross(Y,u));
     box(a,{0,-10,0},{3.84f,16.8f,1.54f},blue);
     for(int sign:{-1,1}){
       float x=2.1f*sign;
       box(a,{x,-10,0},{.36f,16.8f,1.23f},jade);
       for(float z:{-.43f,.43f})box(a,{x*1.087f,-9.4f,z},{.1f,15.84f,.105f},shade);
       box(a,{x,-2.15f,0},{.9f,1.15f,2.71f},blue);
       box(a,{x,-1.9f,0},{.98f,.18f,2.87f},gold);
       V p=(a.p+b.p)*.5f+crossing*(sign*1.96f)-Y*6.93f;
       ring(p,u,Y,4.25f,5.5f,0,pi,.51f,jade,24);
       ring(p+crossing*(sign*.23f),u,Y,4.31f,4.56f,0,pi,.24f,gold,24);
       for(int k=1;k<9;k++){
         float f=k*pi/9;V d=u*cosf(f)+Y*sinf(f);
         beam(p+d*4.77f,p+d*5.4f,.17f,.165f,sea,crossing);
       }
     }
   }
 }
 void portal(){
   // Inside the bore, alternating service lights and folded metal ribs.
   rod(V(0,1.95f,-72.01f),V(0,1.95f,-72),5.59f,coal,36);
   for(int j=0;j<15;j++){
     V p={0,1.95f,-float(j)*4.8f};
     for(int i=0;i<36;i++){
       float a=i*tau/36,h=(i+1)*tau/36;
       V l=xy(a)*5.37f,k=xy(h)*5.37f;
       quad(p+l,p+k,p+k-Z*4.85f,p+l-Z*4.85f,i%2?blue:coal);
       beam(p+l*.984f,p+l*.984f-Z*4.8f,.1f,.1f,(i%3==0)?shade:jade);
     }
     ring(p,X,Y,4.91f,5.48f,0,tau,.36f,jade,48);
     ring(p+Z*.2f,X,Y,4.91f,5.07f,0,tau,.08f,gold,48);
     for(int k:{-1,1}){
       box(p+X*(4.92f*k)+Y*.71f-Z*2.25f,{.24f,.19f,4.13f},sun);
       box(p+X*(3.28f*k)+Y*3.7f-Z*2.25f,{.24f,.105f,4.13f},pearl);
     }
   }
   V p={0,1.95f,0};
   for(int i=0;i<96;i++){
     V a=xy(i*tau/96),b=xy((i+1)*tau/96);
     auto rim=[](V v){return v*(8.8f/max(fabsf(v.x),fabsf(v.y)));};
     quad(p+a*5.02f,p+b*5.02f,p+rim(b),p+rim(a),jade);
   }
   box({0,-12,-2},{18,10.7f,4},blue);
   box({0,18.7f,-2},{18,16,4},jade);
   ring(p+Z*.21f,X,Y,5.2f,7.9f,0,tau,.4f,blue,80);
   ring(p+Z*.56f,X,Y,5.08f,5.48f,0,tau,.62f,gold,80);
   ring(p+Z*.51f,X,Y,6.2f,6.43f,0,tau,.52f,pale,80);
   ring(p+Z*.5f,X,Y,7.68f,7.92f,0,tau,.46f,shade,80);
   for(int i=0;i<60;i++){
     V v=xy(i*tau/60);
     beam(p+v*5.61f+Z*.55f,p+v*6.11f+Z*.55f,.13f,.13f,i%5?shade:sun,Z);
     V a=p+v*6.49f+Z*.52f;
     tri(a,p+xy((i-.44f)*tau/60)*7.54f+Z*.52f,p+xy((i+.44f)*tau/60)*7.54f+Z*.52f,i%5?sea:gold);
   }
   // Great dial.
   V c=p+Y*13.9f+Z*.56f;
   rod(c-Z*.65f,c,6.73f,coal,88);
   rod(c,c+Z*.17f,5.8f,blue,88);
   ring(c+Z*.26f,X,Y,5.81f,6.03f,0,tau,.17f,pale,96);
   ring(c+Z*.19f,X,Y,6.39f,6.84f,0,tau,.24f,gold,96);
   ring(c+Z*.24f,X,Y,4.79f,5.68f,0,tau,.06f,sun,88);
   ring(c+Z*.21f,X,Y,4.52f,4.7f,0,tau,.19f,gold,88);
   for(int i=0;i<60;i++){
     V d=xy(i*tau/60);
     beam(c+d*(i%5?5.29f:4.69f)+Z*.36f,c+d*5.71f+Z*.36f,.12f,i%5?.1f:.26f,coal,Z);
     tri(c+Z*.245f,c+xy((i+.05f)*tau/60)*4.43f+Z*.245f,c+xy((i+.49f)*tau/60)*4.43f+Z*.245f,jade);
     beam(c+d*6.06f+Z*.24f,c+d*6.33f+Z*.24f,.11f,.11f,gold,Z);
   }
   for(int i=0;i<3;i++){
     V d=xy(i==0?2.63f:i==1?.83f:1.3f-t*.64f);
     V a=c+Z*(.5f+.2f*i);float w=i==2?.05f:.19f;
     beam(a-d*1.14f,a+d*(i==0?3.33f:4.75f),w,w*1.5f,i==2?red:pale,Z);
   }
   rod(c+Z*.3f,c+Z*1.11f,.41f,gold,24);
   for(int sign:{-1,1}){
    float x=8.63f*sign;
    box({x,4,-1},{2.45f,43,4.76f},blue);
    box({x,4,1.58f},{1.87f,43,.56f},jade);
    for(int i=-2;i<=2;i++)box({x+i*.351f,4,1.87f},{.115f,42.55f,.17f},gold);
    box({x,21,0},{3.26f,1.46f,5.6f},shade);
    box({x,23,0},{3.77f,1.46f,5.95f},gold);
   }
 }
 void arcade(){
   for(int i=-9;i<=10;i++)if(i){
     float x=(i>0?1:-1)*(4.85f+9.87f*abs(i));
     box({x,3.5f,-4.58f},{10.04f,44.65f,6.8f},jade);
     for(int j=-1;j<=1;j++){
       float y=j*13.5f+.22f;
       V p={x,y+1.02f,-.6f};
       box(p-Y*3.66f,{8.44f,7.52f,.32f},blue);
       arc(p,X,Y,0,4.2f,0,pi,coal,20);
       ring(p,X,Y,3.71f,4.22f,0,pi,.73f,shade,24);
       ring(p+Z*.17f,X,Y,3.87f,4.02f,0,pi,.52f,gold,24);
       for(int k=-4;k<=4;k++){
         float u=k*.79f,h=1.9f+sqrtf(12.96f-u*u);
         box(p+V(u,(h*.5f-1.95f),.088f),{.63f,h,.32f},sun*(.69f+.3f*randf(i*300+j*23+k)));
         box(p+V(u,-4.54f,.088f),{.63f,4.89f,.32f},(k+j)%4?port:sun*.52f);
         box(p+V(u,-1.99f,.228f),{.65f,.167f,.23f},shade);
         box(p+V(u,-5.34f,.228f),{.65f,.106f,.23f},gold);
         if((i+j)%2==0){
           box(p+V(u,-6.43f,1.76f),{.062f,1.12f,.06f},gold);
           box(p+V(u,-5.86f,1.76f),{.84f,.088f,.061f},gold);
         }
       }
       for(int l=1;l<=7;l++){
        float a=pi*l/8;V u=xy(a);beam(p+Z*.412f,p+u*3.72f+Z*.412f,.082f,.082f,shade,Z);
       }
       for(int k:{-1,1}){
        box(p+V(k*4.34f,-1.51f,.63f),{1.16f,11.53f,2.66f},blue);
        for(int h=0;h<3;h++)box(p+V(k*(4.06f+h*.28f),-1.51f,2.01f),{.125f,11.44f,.24f},h==1?gold:sea);
        box(p+V(k*4.39f,.16f,.61f),{1.49f,1.06f,3},shade);
       }
       box(p-Y*7.42f,{10.01f,.71f,4.1f},blue);
       for(int l=-1;l<=1;l++){
         box(p+X*(2.15f*l)-Y*7.45f+Z*2.08f,{1.85f,.21f,.08f},shade);
       }
       box(p-Y*7.02f,{10.03f,.11f,4.39f},pale);
     }
   }
   // Tracery at the end of the barrel roof. Every blade meets the termination beam.
   box({0,24.61f,-2.5f},{136,1.16f,6.2f},blue);
   box({0,24.88f,.7f},{136,.19f,.25f},gold);
   for(int j=0;j<65;j++){
      float x=-53.12f+j*1.66f;
      float h=6.f+11.72f*sqrtf(max(.01f,1-sq((x-11.25f)/46.4f)));
      V p={x,25.f,-.74f};
      box(p+Y*(h*.5f),{1.68f,h,1.98f},jade);
      box(p+Y*(h*.5f)+Z*1.12f,{1.41f,h-.6f,.28f},j%4?sun*.73f:sun);
      box(p+Y*(h*.5f)+Z*1.26f,{.083f,h,.12f},shade);
      for(int i=0;i<4;i++){
        V u=p+Y*(h-(1.84f+3.35f*i))+Z*1.49f;
        if(u.y<25.f)continue;
        box(u,{1.69f,.086f,.125f},blue);
        beam(u-X*.78f,u+Y*1.56f,.125f,.12f,gold,Z);
        beam(u+X*.78f,u+Y*1.56f,.125f,.12f,gold,Z);
      }
   }
   for(int j=-10;j<=10;j++){
     float height=2.34f+7.65f*sq(1-std::abs(j)/10.f);
     V p={j*.81f,23.36f,2.17f};
     box(p+Y*(height*.5f),{.82f,height,1.16f},blue);
     box(p+Y*(height*.5f)+Z*.61f,{.18f,height,.16f},gold);
     box(p+Y*height,{.8f,.21f,1.23f},pale);
   }
   for(int i=-4;i<=9;i++){
     float z=i*8.56f;
     for(int k:{-1,1}){
       float x=k<0?-34.5f:57.f;
       box({x,0,z},{2.1f,39,3.61f},jade);
       box({x-k*.86f,1,z},{.71f,39.1f,2.36f},gold);
       for(int j=0;j<4;j++){
          box({x,17.6f+.68f*j,z},{3.6f+.76f*j,.49f,4.8f+.84f*j},j%2?blue:shade);
       }
       box({x,1,z},{2.56f,1.09f,9.25f},blue);
     }
     if(z<0)continue;
     V p={11.25f,18.9f,z};
     ring(p,X,Y*.48f,43.02f,45.7f,0,pi,1.21f,jade,48);
     ring(p,X,Y*.48f,42.8f,43.1f,0,pi,1.53f,gold,48);
     for(int j=1;j<32;j++){
        float a=j*pi/32;V v=X*cosf(a)+Y*(.48f*sinf(a));
        beam(p+v*45.9f,p+v*45.9f+Z*8.57f,.6f,.51f,blue);
     }
   }
   for(int i=0;i<62;i++){
     int k=i%2?1:-1;
     float h=15+randf(i*791)*39;
     V p={k>0?65+randf(i+2)*16:-44-randf(i+2)*17,-19,(i/2)*5.6f-80};
     box(p+Y*h*.5f,{7.6f,h,6.9f},blue);
     box(p+Y*h,{6.1f,1.5f,5.1f},shade);
     for(int j=0;j<10;j++){
        box(p+V(-k*3.81f,h-1.4f-j*2.6f,0),{.06f,1.4f,5.8f},j%3?sea:sun*.65f);
     }
   }
   box({0,-18.2f,28},{126,.35f,130},jade);
   for(int i=-6;i<=10;i++){
     box({10.f*i,-18,25},{.19f,.09f,111},gold);
     box({18,-18,float(i)*10},{112,.09f,.19f},shade);
   }
 }
 void crossline(){
    // Lower express on an independent diagonal chord.
    V u=unit(V(-.71f,0,.704f)),v=cross(Y,u);Basis b={track(36.4f).p-Y*8.4f,v,Y,u};
    // The chord used to run straight through a lit window. A short
    // masonry throat buries the crossing and picks up the main dial.
    Basis mouth=b.shift({0,2.08f,-36.23f});
    for(float side:{-1,1}){
      box(mouth,{side*3.82f,-4.92f,-3.54f},{1.48f,10.1f,7.43f},blue);
      box(mouth,{side*3.66f,-3.07f,.31f},{1.18f,6.16f,.45f},jade);
      box(mouth,{side*3.16f,-2.05f,.57f},{.18f,4.17f,.2f},gold);
      box(mouth,{side*3.66f,-.24f,.64f},{1.28f,.32f,.22f},shade);
    }
    auto corner=[&](float a,float r,float z=0.f){
      return mouth.at(cosf(a)*r,sinf(a)*r,z);
    };
    for(int j=0;j<32;j++){
      float a=j*pi/32,h=(j+1)*pi/32;
      V x=corner(a,3.04f),y=corner(h,3.04f);
      quad(x,y,y-u*6.69f,x-u*6.69f,coal);
      quad(x,y,corner(h,4.42f),corner(a,4.42f),blue);
      quad(corner(a,4.42f),corner(h,4.42f),corner(h,4.42f,-6.5f),corner(a,4.42f,-6.5f),jade);
      if(j%2==0)beam(corner(h,3.53f,.19f),corner(h,4.17f,.19f),.19f,.17f,j%4?sea:shade,u);
    }
    ring(mouth.p+u*.24f,v,Y,3.04f,3.26f,0,pi,.66f,gold,44);
    ring(mouth.p+u*.16f,v,Y,3.38f,3.48f,0,pi,.32f,pale,44);
    ring(mouth.p+u*.17f,v,Y,4.17f,4.38f,0,pi,.3f,shade,44);
    box(mouth,{0,.11f,-4.4f},{7.84f,7.62f,.29f},coal);
    box(b,{0,-1,0},{4.55f,1.04f,102},jade);
    for(float x:{-1.1f,1.1f})box(b,{x,-.28f,0},{.26f,.55f,102},gold);
    for(float x:{-2.24f,2.24f})box(b,{x,-.91f,0},{.23f,.23f,102},shade);
    for(int k=-4;k<=4;k++){
     box(b,{0,-5.5f,11.f*k},{3.21f,8.91f,1.71f},blue);
     for(float x:{-2.24f,2.24f}){
       box(b,{x,-.51f,11.f*k},{.19f,.17f,11.1f},pale);
       for(int j=-5;j<6;j++){
         box(b,{x,-.79f,11.f*k+j},{.18f,.72f,.08f},gold);
       }
     }
    }
    float s=-82+94*t;
    localCab=b.shift({0,0,s});
    for(int j=0;j<7;j++){
      if(s-j*9.24f<-49)break;
      car(b.shift({0,0,s-j*9.24f}),j==0,j,Ink(0x448b91,verm),false);
    }
 }
 Camera build(float phase){
    t=phase;front=-12+59*t;
    for(int j=0;j<8;j++){
      float s=front-4.72f-9.24f*j;if(s<-49)break;
      Basis b=track(s);
      if(!j)loco=b;
      car(b,j==0,j,red,j<3);
    }
    viaduct();portal();arcade();crossline();
    Camera c;
    float u=ease(.08f,.94f,t),v=ease(.32f,1.f,t);
    Basis f=track(front);
    float advance=7.6f+6.15f*u-2.13f*v;
    float side=1.8f+1.76f*ease(0,.28f,t)+30.7f*u;
    float h=1.4f+3.7f*ease(.02f,.56f,t)+1.7f*v+2.6f*sinf(v*pi);
    V eye=f.at(-side,h,advance);
    V look=f.at(.21f,2.12f+1.57f*ease(.09f,.34f,t)+.9f*v-3.25f*ease(.66f,.9f,t),-2.7f-2.45f*u);
    c.look(eye,look,60+14*u,-.068f+.143f*u);return c;
 }
 V sky(V ray)const{return mix(rgb(0xffe4a2),rgb(0xfff9e2),sat(ray.y));}
 V surface(const Pixel &a,const Raster&r)const{
    V p=a.p,n=a.n,dir=a.ray;
    float d=a.d,nd=a.nd,l=a.l;
    V c=a.ink.color;int m=a.ink.mat;
    float outside=ease(-3.f,2.f,p.z),near=ease(50.f,9.f,d);
    V glint=reflect(dir,n);
    float rim=sq(1-a.nv),top=n.y*.5f+.5f;
    float skyband=glint.y+.17f*sinf(7*glint.x-2*glint.z)+.16f*sinf(3*glint.y+1.34f);
    float gl=1-ease(.03f,.19f,fabsf(skyband-.39f));
    float sunlit=sat(nd*1.21f)*l*outside;
    float grain=0;
    if(near>0&&m!=lamp&&!control){
       V s=m==verm?(p.y<0?localCab:loco).inv(p):p;
       float u=(s.x*.237f+s.z*.182f);
       float v=s.y+.19f*s.x+.045f*s.z+.035f*sinf(u*3);
       grain=.069f*noise(u*1.3f,v*12)+.035f*noise(u*2.1f,v*64)+.022f*sinf(v*37+2*sinf(u*3));
       grain*=near*1.44f;
    }
    float room=.47f+.53f*outside;
    if(m==lamp)c=c*(1.35f-.32f*a.ao);
    else{
      V ambient=m==verm?V(.73f,.6f,.55f):V(.48f,.62f,.68f);
      ambient=ambient*(room*(.81f+.22f*top));
      V color=c*(ambient+V(.72f,.62f,.42f)*sunlit)*(1-.48f*a.ao);
      if(!control){
        if(m==brass){
          float rib=.5f+.5f*cosf(17*glint.y-3*glint.x+2*glint.z);
          float sheen=.31f+.49f*top+.25f*rim+.38f*gl+.36f*rib;
          c=c*(sheen*(.76f+.22f*outside))*(1-.5f*a.ao)+V(.38f,.24f,.075f)*(sunlit+gl*.32f);
        }else if(m==glass){
          float r=fract(3.23f*glint.x+2.49f*glint.z+1.86f*glint.y);
          float stripe=ease(.02f,.065f,r)*(1-ease(.12f,.165f,r));
          c=c*(.53f+.45f*top)+V(.84f,.73f,.49f)*(gl*.44f+rim*.21f+stripe*.184f)+V(.2f,.27f,.26f)*ease(-.1f,.7f,glint.y);
        }else if(m==verm)c=color+V(.41f,.24f,.14f)*(.33f*rim+.73f*gl*(.56f+.44f*top))+.13f*c;
        else c=color+V(.081f,.123f,.102f)*(rim+gl*.31f);
        // Warm skylight travels down the rounded blue roof. Sample the
        // reflected ceiling ribs in world space, leaving the grain attached.
        if(m==verm&&p.y<0){
          V roof=localCab.inv(p);
          float foil=ease(3.25f,3.78f,roof.y)*ease(-4.5f,-4.27f,roof.z);
          float pane=.72f+.28f*cosf(tau*(p.z+glint.z*4.66f)/8.56f);
          float band=ease(.47f,.073f,fabsf(glint.x+.52f));
          c+=V(.98f,.638f,.181f)*(foil*pane*(.18f+.95f*band)*ease(2.1f,7.f,p.z));
        }
        c*=1+grain;
      }else c=color;
      if(m==verm||m==brass||m==glass)c+=V(1,.78f,.45f)*(sq(sq(sq(sat(dot(glint,r.light.z)))))*.47f*l*outside);
      if(p.z<1.f){
        float lit=(1-outside)*(.59f+.41f*cosf(p.z*1.309f-.93f));
        c+=V(.22f,.112f,.048f)*(lit*sat(.61f+n.y*.58f));
      }
    }
    if(p.y< -1.64f&&(m==carved||m==deep)){
      float under=ease(-1.64f,-6.7f,p.y)*(1.f-.78f*sunlit);
      c*=1.f-.343f*under;
    }
    float fog=1-expf(-d*mix(.005f,.014f,outside));
    V mist=mix(rgb(0x2e4650),rgb(0xc2ba92),sat((p.y+15)*.044f));
    if (p.z<0){c*=mix(.23f,.92f,ease(-66.f,-12.f,p.z));mist=rgb(0x22383b);}
    return mix(c,mist,fog*.87f);
 }
};
inline Frame render(int w,int h,float t,int frame){
 Stage s;
 Camera c=s.build(t);
 Sun sun{unit(V(-.69f,1,.52f)),track(s.front).p,65,1600,.012f};
 Frame f=develop(s,c,sun,w,h,2,s);
 f.halo(.48f,.77f,.014f);
 V lamp=c.screen(s.bulbs[0],w,h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V& q=f.at(i,j);
   float x=(i-w*.5f)/w,y=(j-h*.5f)/h;
   float dx=(i-lamp.x)/w,dy=(j-lamp.y)/w;
   float z=(dx*dx+dy*dy)*sq(lamp.z*1.15f);
   q+=V(1,.62f,.27f)*(.39f/(1+z*3.9f)+.115f/(1+z*.82f));
   q=(q-.31f)*1.065f+.31f;
   q*=1-.54f*(x*x+1.13f*y*y);
   q+=.012f*signedf(i+frame*211,j);
 }
 return f;
}
}
