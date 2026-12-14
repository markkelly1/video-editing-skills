// 01b. Weight on the hinges. Porous plaster, blue shadow and a wake of broken colour.
#pragma once
#include "studio.h"
namespace Harbour {
enum {chalk,plank,leaf,cloth,bottom,wave,foam,petal,brass};
const Ink milk(0xfff5db),ochre(0xe3a55d),pink(0xf4aa82),wax(0xffeacb),rose(0xb64238,plank),cerulean(0x2179c3,plank),
 indigo(0x143671,plank),slate(0x1c2749,plank),navy(0x111b39,plank),sienna(0xc67448,plank),pine(0x236059,leaf),
 lime(0x9aab36,leaf),ivy(0x51844d,leaf),berry(0xdd2561,petal),shell(0xfda584),sun(0xeac257,brass);
struct Harbour:Scene {
 float t,sec,lift,sailz;
 Basis boat,gates[2];
 Frame reflected{1,1};
 int imageWidth=1;
 float rough(float x,float z)const{
   return .076f*sinf(1.77f*x-.931f*z-2.7f*sec)+.058f*sinf(1.42f*z-2.24f*sec+.36f*x)+.018f*cosf(4.42f*x+3.65f*z+3.25f*sec);
 }
 float wake(float x,float z)const{
   float d=sailz+2.51f-z;if(d<0)return 0;
   float l=fabsf(x)-.22f*d-.81f*ease(0,2.4f,d);
   return sat(1-fabsf(l)*.91f)*ease(0,1,d)*ease(14,2,d)*cosf(l*4.8f);
 }
 float surfaceHeight(float x,float z)const{return rough(x,z)+.179f*wake(x,z);}
 void plaster(Basis b,V p,V size,Ink c,int seed){
   // Irregular chamfered plan, softer at the cornice.
   float x=size.x*.5f,y=size.y*.5f,z=size.z*.5f,u=min({.145f,x*.16f,y*.19f,z*.17f});
   V last[8];
   for(int j=0;j<3;j++){
     float dy=j==0?-y:j==1?y-u*.68f:y;
     float a=x-(j==2?u:0),d=z-(j==2?u:0);
     V row[]={{-a+u,0,-d},{a-u,0,-d},{a,0,-d+u},{a,0,d-u},{a-u,0,d},{-a+u,0,d},{-a,0,d-u},{-a,0,-d+u}};
     for(int k=0;k<8;k++)
       row[k]=b.at(p+row[k]+Y*(dy+u*.25f*signedf(seed+k*13)));
     for(int k=0;k<8;k++){
       int n=(k+1)%8;
       if(j>0)quad(last[k],last[n],row[n],row[k],c);
       if(j!=1)tri(b.at(p+Y*dy),row[k],row[n],c);
     }
     std::copy_n(row,8,last);
   }
 }
 void dome(Basis b,V p,float r,Ink c,bool ribs){
   rod(b.at(p-Y*.02f),b.at(p+Y*.21f),r*1.045f,milk,24);
   oval(b.at(p+Y*.19f),b.x*r,b.y*(r*.86f),b.z*r,c,24,9);
   if(!ribs)return;
   for(int k=0;k<12;k++){
     V u=b.x*cosf(k*tau/12)+b.z*sinf(k*tau/12),prev;
     for(int n=0;n<=7;n++){
       float a=n/7.f*pi*.5f;V q=b.at(p+Y*.19f)+(u*cosf(a)+b.y*(.86f*sinf(a)))*r;
       if(n)beam(prev,q,.033f,.032f,cerulean);
       prev=q;
     }
   }
   rod(b.at(p+Y*(r*.86f+.17f)),b.at(p+Y*(r*.86f+.51f)),.046f,sun,8);
   ball(b.at(p+Y*(r*.86f+.52f)),V(.107f),sun,8,5);
 }
 void flowers(Basis b,V root,float span,int seed){
   for(int j=0;j<8;j++){
     V start=root+X*(span*signedf(seed,j)*.44f)+Y*(.04f*j);
     V old=b.at(start);int count=1+int(5*randf(seed+12,j*9));
     for(int k=0;k<count;k++){
       int s=seed+32*k+219*j;
       V v=start+V(.223f*sinf(j+k),-.155f*k,.056f*k+.057f*signedf(s));V q=b.at(v);
       if(k)beam(old,q,.03f,.03f,pine);
       old=q;
       oval(q,b.x*(.22f+.084f*randf(s)),b.y*.199f,b.z*.17f,k%2?ivy:pine,5,4,false);
       for(int n=0;n<3;n++)if(randf(s,n+1)>.15f){
         float r=.052f+.083f*randf(s,n+2);
         V f=q+b.dir(V(signedf(s,n+8)*.139f,.116f+.15f*signedf(s,n+17),.142f+.038f*n));
         oval(f,b.x*r,b.y*(r*1.04f),b.z*(r*1.13f),(n+j+k)%3?berry:Ink(0xff607f,petal),5,3,false);
       }
     }
   }
 }
 void tree(V p,float h,int seed){
   tube(p,p+Y*h*.42f,h*.037f,h*.012f,sienna,6);
   V q=p+Y*(h*.36f);
   for(int j=0;j<7;j++){
     float v=j/6.f;float r=(.134f-v*.076f)*h;
     V c=q+Y*(h*.099f*j)+V(signedf(seed,j),0,signedf(seed+1,j))*h*.027f;
     ball(c,{r,r*1.47f,r},(j%3?pine:ivy)*(.76f+.25f*v),6,5,false);
     for(int k=0;k<5;k++){
       V f=c+xz(k*1.2566f+j*2.56f)*(.78f*r);
       float h=r*(.61f+.71f*randf(j,k));
       ball(f,{r*.32f,h,r*.31f},mix(ivy.color,pine.color,randf(k+seed,j)*.84f),5,4,false);
     }
   }
 }
 void shutters(Basis b,V p,bool door,float scale,int id,bool rich){
   float h=(door?2.17f:1.09f)*scale,w=(door?.94f:.73f)*scale;
   Ink ink=randf(id)>.5f?indigo:cerulean;
   auto slab=[&](V q,V d,Ink c){box(b,p+q,d,c);};
   slab({0,h*.5f,.019f},{w+.16f,h+.071f,.142f},milk);
   slab({0,h*.5f,.089f},{w,h,.082f},slate);
   if(door){
     slab({0,h*.44f,.164f},{w*.84f,h*.88f,.081f},ink);
     slab({0,h*.45f,.208f},{.036f,h*.86f,.021f},indigo);
     slab({0,h+.18f,.291f},{w+1.f,.148f,.895f},milk);
     if(rich){
       rod(b.at(p+V(.17f,.89f,.19f)),b.at(p+V(.17f,.89f,.245f)),.055f,sun,8);
       for(float x:{-.5f,.5f})beam(b.at(p+V(x,h-.172f,.143f)),b.at(p+V(x,h+.14f,.74f)),.077f,.076f,sienna);
     }
   }else{
     slab({0,h*.49f,.159f},{.052f,h,.031f},milk);
     slab({0,h*.66f,.159f},{w,.046f,.031f},milk);
     slab({0,-.046f,.153f},{w+.39f,.141f,.36f},milk);
     for(int k:{-1,1}){
       float x=k*(w*.5f+.049f);
       Basis s=b.shift(p+V(x,h*.5f,.131f)).yaw(-k*(.14f+.6f*randf(id,k)));
       box(s,{k*w*.235f,0,0},{w*.47f,h,.058f},ink);
       if(rich)for(int j=0;j<5;j++)
         box(s,{k*w*.24f,h*(j-2)*.179f,.034f},{w*.41f,.064f,.035f},(j%2?indigo:ink)*.86f);
     }
   }
 }
 void tiled(Basis b,float w,float d,float y,int id,bool rich){
   const float e=w*.55f,z=d*.54f,h=.22f*w;
   V a=b.at(0,y+h,-z),c=b.at(0,y+h,z);
   for(int s:{-1,1}){
     V p=b.at(e*s,y,-z),q=b.at(e*s,y,z);
     tri(p,a,b.at(0,y,-z),wax);tri(q,c,b.at(0,y,z),wax);
     quad(p,q,c,a,rose);
     beam(q,c,.134f,.139f,sienna);
     if(rich){
       int n=int(d/.23f);
       for(int j=0;j<=n;j++){
         V r=b.z*(j*2*z/n);
         rod(a+r,p+r,.088f,(j%2?sienna:rose)*(.9f+.23f*randf(id,j)),6);
       }
     }
   }
   rod(a,c,.128f,sienna,8);
 }
 void home(Basis b,float w,float d,float h,int seed,int type,bool rich){
   Ink body=randf(seed)<.21f?pink:randf(seed+1)<.17f?ochre:randf(seed+2)<.2f?wax:milk;
   plaster(b,{0,h*.5f,0},{w,h,d},body,seed);
   Basis f=b.shift({0,0,d*.5f});
   if(rich){
     shutters(f,{-w*.207f,.015f,0},true,1,seed,true);
     shutters(f,{w*.225f,.97f,0},false,1,seed+1,true);
     shutters(b.shift({w*.5f,0,0}).yaw(pi*.5f),{0,1.09f,0},false,.87f,seed+4,false);
     shutters(b.shift({-w*.5f,0,0}).yaw(-pi*.5f),{0,1.09f,0},false,.87f,seed+5,false);
     if(h>5.f){
       for(int k:{-1,1})shutters(f,{k*w*.237f,h-2.12f,0},false,1,seed+3+k,true);
       box(f,{0,h-2.41f,.391f},{w*.88f,.21f,1.06f},milk);
       box(f,{0,h-1.67f,.88f},{w*.87f,.081f,.081f},indigo);
       for(int j=-4;j<=4;j++)box(f,{j*w*.103f,h-2.04f,.88f},{.051f,.771f,.051f},cerulean);
     }
     if(randf(seed+7)>.26f)flowers(f,{w*.253f,.87f,.264f},.85f*w*.49f,seed+8);
   }else{
     for(int j=-1;j<=1;j+=2){
       box(f,{j*w*.219f,1.49f,.015f},{.71f,1.23f,.16f},j>0?indigo:cerulean);
       box(f,{j*w*.219f,.88f,.072f},{.89f,.141f,.251f},milk);
       if(h>4.85f)box(f,{j*w*.219f,h-1.54f,.04f},{.81f,1.07f,.17f},indigo);
     }
   }
   if(type==1)tiled(b,w,d,h,seed,rich);
   else{
     plaster(b,{0,h+.04f,0},{w+.21f,.29f,d+.18f},milk,seed+4);
     if(type==2)dome(b,{0,h+.17f,0},min(w,d)*.425f,cerulean,rich);
     else{
       float x=w*.291f;
       box(b,{x,h+.46f,0},{.38f,.96f,.47f},wax);
       box(b,{x,h+.98f,0},{.53f,.17f,.59f},rose);
       if(rich){
         box(b,{0,h+.28f,d*.502f},{w,.361f,.176f},milk);
         flowers(b,{-w*.309f,h+.52f,d*.524f},1.04f,seed);
       }
     }
   }
 }
 void road(){
   for(int side : {-1,1}){
     float x=side*8.46f;
     float angle=(lift*1.239f+.018f*sinf(43*t)*ease(.39f,.56f,t)*lift)*-side;
     Basis hinge=Basis{{x,1.41f,0}}.roll(angle);
     int tag=side<0?1:2;
     gates[tag-1]=hinge;
     size_t first=tris.size();
     box(hinge,{-side*4.202f,0,0},{8.39f,1.077f,4.37f},ochre);
     box(hinge,{-side*4.21f,.49f,0},{8.426f,.257f,4.64f},milk);
     for(int j=0;j<7;j++){
       float u=-side*(1.038f+1.055f*j);
       box(hinge,{u,-.22f,2.16f},{.94f,.57f,.14f},wax*(.86f+.08f*randf(j)));
       box(hinge,{u,.04f,-2.24f},{.98f,.94f,.165f},wax);
       box(hinge,{u,-.55f,0},{.217f,.26f,4.522f},indigo);
       box(hinge,{u,.13f,2.275f},{.521f,.14f,.092f},rose);
     }
     for(float z:{-2.08f,2.08f}){
       box(hinge,{-side*4.24f,-.54f,z},{8.3f,.27f,.213f},indigo);
       V c=hinge.at(0,0,z+.27f);
       rod(c-Z*.91f,c+Z*.38f,1.138f,indigo,28);
       ring(c+Z*.391f,X,Y,.622f,.931f,0,tau,.14f,sun,32);
       rod(c,c+Z*.57f,.39f,rose,20);
       for(int j=0;j<14;j++){
         V u=hinge.dir(xy(j*tau/14));
         block(c+1.114f*u,u*.23f,cross(Z,u)*.153f,Z*.191f,cerulean);
         rod(c+u*.826f+Z*.426f,c+u*.826f+Z*.521f,.065f,slate,7);
       }
     }
     home(hinge.shift({-side*2.62f,.615f,0}),3.35f,3.27f,3.08f,side*41+15,side<0?1:2,true);
     home(hinge.shift({-side*6.28f,.615f,-.107f}),3.59f,3.42f,side>0?3.01f:3.46f,side*61+25,side>0?1:0,true);
     for(size_t i=first;i<tris.size();i++)tris[i].ink.mat+=tag*100;
     // Reef walls stop behind the swept volume of the tilting houses.
     plaster(Basis{},V(x+side*5.72f,.05f,0),{11.49f,2.31f,5.14f},wax,67+side);
     for(int k=0;k<5;k++){
       float x0=x+side*(1.12f+k*.86f);
       plaster(Basis{},V(x0,1.28f+.11f*k,0),{.89f,.24f+.22f*k,4.87f},milk,42+k);
     }
   }
 }
 void town(){
   for(int s:{-1,1}){
     for(int j=0;j<11;j++){
       float z=12.6f-j*4.9f;
       float coast=(j<3?10.34f:8.2f)+1.56f*sinf(j*2.6f+s)+max(0.f,-z*.143f);
       if(fabsf(z)<3.f)coast=14.f;
       for(int l=0;l<4;l++){
         int k=1196+s*271+j*61+l*45;
         float x=(coast+l*4.94f+2.52f)*s,y=1.27f+3.55f*l+.64f*randf(k);
         if(fabsf(z)<3.f&&l==0)y=2.05f;
         Basis b{{x,y,z}};
         plaster(Basis{},V(x,(y-2.06f)*.5f,z),{5.16f,y+2.22f,5.07f},l==0?wax:pink,k);
         float h=3.05f+randf(k+2)*2.91f;
         float a=-s*(pi*.5f*(j<6&&l==0?1.f:.32f))+.11f*signedf(k+2);
         home(b.yaw(a),3.74f,3.5f,h,k,hashInt(k)%3,l==0&&j<8);
         if((j%2==0||l==2)&&!(s<0&&j==0&&l==0))tree({x-s*1.9f,y,z+1.91f},h*1.32f,k+81);
       }
     }
   }
   // Steep capes behind the strait.
   for(int j=-11;j<=11;j++){
     float x=j*4.67f+signedf(j)*.75f;
     float h=2.06f+6.2f*sq(cosf(.288f*j+1.22f))+2.52f*randf(j*17);
     float z=-33.f-4.32f*cosf(j*.35f);
     plaster(Basis{},V(x,h*.5f-2.f,z),{5.52f,h+4.07f,9.32f},ochre,j);
     if(h>3.54f){
       V c={x,1.84f,z+4.87f};
       box(c-Y*.97f,{3.37f,2.21f,.42f},indigo);
       arc(c+Z*.22f,X,Y,0,1.74f,0,pi,indigo,16);
       ring(c+Z*.26f,X,Y,1.61f,1.83f,0,pi,.236f,milk,16);
       for(float u:{-1.72f,1.72f})box(c+X*u-Y*.97f,{.25f,2.16f,.54f},wax);
       box({x,3.93f,z+4.72f},{5.34f,.29f,1.64f},wax);
       if(h>6.41f){
         shutters(Basis{{x,4.41f,z+4.71f}},{.9f,.11f,.004f},false,1.05f,j,false);
         shutters(Basis{{x,4.41f,z+4.71f}},{-1.1f,.11f,.004f},false,1.05f,j+2,false);
       }
       if(j%3==0)flowers(Basis{{x,4.16f,z+5.43f}},V(.84f,0,0),1.71f,j+531);
     }
     home(Basis{{x,h,z+1.87f}},4.19f,3.62f,3.6f+randf(49,j)*2.18f,j*31+16,j%3==0?2:1,false);
     if(j%2)tree({x+2,h,z+2.24f},5.7f,j*111);
     home(Basis{{x,h+3.16f,z-2.41f}},4.14f,3.87f,4.25f,j*173+33,j%4==0?2:0,false);
   }
   V bell={6.24f,2.f,-27.f};
   plaster(Basis{},bell+Y*5.25f,{3.76f,13.5f,3.76f},milk,777);
   for(float y:{4.f,9.f,12.f,16.21f})box(bell+Y*y,{4.07f,.35f,4.07f},wax);
   for(float u:{-1.43f,1.43f})for(float v:{-1.43f,1.43f})box(bell+V(u,14.1f,v),{.655f,4.4f,.655f},milk);
   dome(Basis{bell},{0,16.32f,0},1.79f,cerulean,true);
   Basis chime=Basis{bell+Y*15.81f}.roll(.44f*lift*sinf(sec*3.927f));
   tube(chime.p,chime.at(0,-1.14f),.47f,.67f,sun,18);
   tube(chime.at(0,-1.11f),chime.at(0,-2.08f),.67f,1.07f,sun,18);
   rod(chime.at(0,-2.06f),chime.at(0,-2.19f),1.13f,sienna,20);
   ball(chime.at(0,-2.34f),V(.325f),sienna);
   for(float y:{1.06f,5.05f,9.41f}){
     for(int k:{-1,1}){
       V a=bell+Y*y+X*(.53f*k)+Z*1.92f;
       box(a+Y*.69f,{.57f,1.39f,.16f},indigo);
       arc(a+Y*1.38f+Z*.089f,X,Y,0,.285f,0,pi,slate,9);
     }
     box(bell+Y*(y-.23f)+Z*1.97f,{2.14f,.17f,.36f},pink);
   }
   for(int k=-2;k<=2;k++){
     V p={8.1f*k+.41f,0,-20.9f+1.63f*cosf(k*5.7f)};
     Basis dinghy=Basis{p+Y*rough(p.x,p.z)}.yaw(.42f*k+.27f).roll(.11f*sinf(sec*2.9f+k*4));
     oval(dinghy.p,dinghy.x*1.55f,dinghy.y*.44f,dinghy.z*.691f,k%2?rose:cerulean);
     oval(dinghy.at(0,.37f,0),dinghy.x*1.23f,dinghy.y*.159f,dinghy.z*.44f,milk);
     rod(dinghy.at(-.11f,.26f,0),dinghy.at(-.11f,2.32f,0),.041f,sienna,5);
     tri(dinghy.at(-.11f,1.88f,0),dinghy.at(-.11f,2.32f,0),dinghy.at(-.96f,2.16f,.19f),k%2?ochre:rose);
   }
 }
 void ship(){
   float pitch=(rough(0,sailz-1.95f)-rough(0,sailz+1.95f))/3.9f;
   float sway=.079f*sinf(sec*2.9f)+.032f*sinf(sec*4.01f);
   boat=Basis{{0,rough(0,sailz)*.61f,sailz}}.roll(sway).pitch(pitch);
   Basis& b=boat;
   size_t first=tris.size();
   auto hull=[&](float u,float v,int s){
      float x=1.36f*std::pow(max(.00001f,1-u*u),.74f)*(.98f-.15f*u)*sqrtf(v);
      float y=-.68f+1.686f*v+(.44f*sq(u)+.25f*cube(u))*v;
      return b.at(x*s,y,3.34f*u);
   };
   for(int j=0;j<36;j++){
     float a=2.f*j/36-1,b1=2.f*(j+1)/36-1;
     float v[]={0,.45f,.62f,.77f,.822f,.937f,.973f,1};
     Ink stripe[]={navy,indigo,cerulean,milk,indigo,sun,rose};
     for(int s:{-1,1}){
       for(int k=0;k<7;k++)
         quad(hull(a,v[k],s),hull(a,v[k+1],s),hull(b1,v[k+1],s),hull(b1,v[k],s),stripe[k]);
       rod(hull(a,1,s),hull(b1,1,s),.058f,milk,6,false);
     }
     quad(hull(a,.94f,-1),hull(b1,.94f,-1),hull(b1,.94f,1),hull(a,.94f,1),sienna);
   }
   for(int j=0;j<6;j++){
     float u=-.73f+j*.289f;
     beam(hull(u,1,-1),hull(u,1,1),.114f,.074f,wax);
   }
   rod(b.at(0,.91f,2.21f),b.at(0,1.99f,4.15f),.069f,sienna,10);
   tube(b.at(0,.53f,-.22f),b.at(0,7.49f,-.22f),.104f,.047f,ochre,10);
   ball(b.at(0,7.49f,-.22f),V(.116f),sun,8,5);
   for(int k:{-1,1}){
     rod(b.at(0,7.41f,-.22f),b.at(.051f*k,1.21f,k*2.9f),.018f,navy,5,false);
     for(int j=0;j<3;j++){
       V c=hull(.1f-j*.296f,.83f,k)+b.x*(k*.056f);
       ring(c,b.y,b.z,.108f,.189f,0,tau,.093f,j==1?rose:milk,12);
     }
   }
   // Air fills the surface from the luff. Wind reaches the leech a fraction later.
   auto sail=[&](float u,float v){
     V left={-2.43f,1.87f,-1.77f},right={2.29f,1.62f,1.35f},peak={-.54f,7.32f,-.67f};
     V p=mix(mix(left,right,u),peak,v);
     p.y-=.184f*sinf(pi*u)*(1-v);
     float puff=.74f+.109f*sinf(sec*3.13f-2.93f*u-2*v);
     p+=V(-.49f,0,.85f)*(puff*sinf(pi*u)*(1-v*v)+.083f*sinf(7*pi*u+v*2+sec)*(1-v));
     p+=V(-.26f,0,.72f)*(.057f*sinf(6.3f*sec-9*u-5*v)*(1-v));
     return b.at(p);
   };
   const Ink lac(0xf1441a,cloth),light(0xffbc39,cloth),dark(0xdd2719,cloth),cream(0xffe7b2,cloth);
   for(int i=0;i<30;i++){
     float u=i/30.f,h=(i+1)/30.f;
     for(int j=0;j<34;j++){
        float v=j/34.f,g=(j+1)/34.f;
        Ink c=j==0||i==0||i==29?dark:j==3||j==5?cream:(i<6||i>24)?light:lac;
        quad(sail(u,v),sail(h,v),sail(h,g),sail(u,g),c*(.96f+.039f*(i%4!=0)));
        if(i%6==0&&i>0&&j<33)rod(sail(u,v),sail(u,g),.012f,cream*.78f,4,false);
     }
     rod(sail(u,0),sail(h,0),.045f,ochre,6,false);
   }
   rod(sail(0,1),sail(1,0),.051f,sienna,7);
   rod(sail(0,1),b.at(0,7.43f,-.22f),.049f,navy,6);
   for(int j=0;j<16;j++){
     auto ribbon=[&](float v,int k){
       float d=.17f*sinf(sec*9-7*v)*v;
       return b.at(-1.59f*v,7.42f+d-k*.49f*(1-v),-.216f-.43f*v+.137f*sinf(7.4f*sec-4.31f*v)*v);
     };
     float a=j/16.f,h=(j+1)/16.f;
     quad(ribbon(a,0),ribbon(h,0),ribbon(h,1),ribbon(a,1),rose);
   }
   for(size_t i=first;i<tris.size();i++)tris[i].ink.mat+=300;
 }
 void sea(){
   int nx=180,nz=232;
   struct Point{V p,n;};
   vector<Point> last(nx+1),row(nx+1);
   for(int j=0;j<=nz;j++){
     float v=(float(j)/nz),z=21.f-42.f*v-14.f*cube(v);
     for(int i=0;i<=nx;i++){
       float u=(2.f*i/nx-1),x=13.f*u+15.f*cube(u);
       float h=surfaceHeight(x,z);
       row[i]={{x,h,z},unit(V(h-surfaceHeight(x+.036f,z),.036f,h-surfaceHeight(x,z+.036f)))};
     }
     if(j)for(int i=1;i<=nx;i++){
       auto a=last[i-1],b=last[i],c=row[i],d=row[i-1];
       squad(a.p,b.p,c.p,d.p,a.n,b.n,c.n,d.n,Ink(0x148eaa,wave));
     }
     last.swap(row);
   }
   for(int s:{-1,1})for(int j=0;j<116;j++){
     float age=fract(randf(813,j)+sec*(.34f+.085f*randf(j,s)));
     float z=sailz+2.93f-10.f*age;
     float x=s*(age*2.25f+.81f*ease(0,.24f,age)+.327f*signedf(18,j));
     float y=surfaceHeight(x,z)+.029f,len=.23f*randf(j,7)+.08f;
     if(age<.087f)y+=.29f*sinf(age/.087f*pi)*randf(j,38);
     V a={x,y,z},u=unit(V(s*.36f,0,-1)),v=cross(Y,u);
     float k=1.34f-age;
     oval(a,u*(len*k),Y*(.036f*k),v*(.076f*k),Ink(0xdfefc9,foam),4,3,false);
   }
 }
 void gulls(){
   for(int j=0;j<8;j++){
     float phase=randf(82,j),f=7.76f*sec+phase*tau;
     V p={-13.f+5.11f*sec+signedf(j,7)*5.3f,7.31f+randf(j,78)*3.f+.37f*cosf(f*.33f)+3.41f*t,-9.41f+signedf(j,38)*3.18f+.41f*sec};
     Basis b=Basis{p}.yaw(pi*.5f+.13f*sinf(f*.21f)).roll(.18f*sinf(f*.29f));
     oval(p,b.x*.07f,b.y*.096f,b.z*.35f,milk,7,5);
     tube(b.at(0,.02f,.26f),b.at(0,.021f,.49f),.047f,.01f,ochre,5);
     for(int s:{-1,1}){
       auto wing=[&](float u,int k){
         float a=.43f*sinf(f),y=.63f*sinf(u*pi)*.22f+u*a-.09f*sinf(f-2.7f*u)*u;
         return b.at(s*u*.817f,y+k*(.152f*(1-u)*.21f),.079f-.172f*sq(u)-k*.294f*(1-u));
       };
       for(int h=0;h<9;h++){
         float u=h/9.f,v=(h+1)/9.f;
         quad(wing(u,0),wing(u,1),wing(v,1),wing(v,0),h>=7?slate:milk);
       }
     }
   }
 }
 Camera build(float time){
   t=time;sec=t*6.f;lift=ease(.084f,.473f,t)-ease(.713f,.968f,t);
   sailz=-13.2f+24.4f*t;
   road();town();ship();gulls();
   Camera cam;
   float u=ease(-.16f,1.14f,t),v=ease(.49f,1.07f,t);
   // Cross the centre while the leaves are raised. The bell tower
   // slips clear of the mast before the hinged rooftops return.
   float sweep=ease(.443f,.843f,t);
   V eye={8.31f-14.9f*u-2.91f*sweep,6.97f-5.29f*ease(.01f,.8f,t),20.7f-4.73f*u+6.08f*v};
   V aim={0,3.18f+1.22f*sinf(pi*t)+.17f*v,max(0.f,sailz)*.95f};
   cam.look(eye,aim,65.8f+6.7f*sinf(pi*t)+5.4f*v,-.042f+.081f*u);return cam;
 }
 V sky(V ray)const{
   float m=ease(-.085f,.42f,ray.y);
   V c=mix(rgb(0xffeac6),rgb(0x3bacd5),m);
   if(ray.y>.07f){
     float x=ray.x*6.51f,y=ray.y*31.4f;
     float k=noise(x,y)+.37f*noise(x*3,y*4);
     c=mix(c,V(1,.976f,.86f),.64f*ease(.51f,1.21f,k));
   }
   return c;
 }
 void reflection(Camera cam,int w,int h){
    cam.b.p.y*=-1;cam.b.x.y*=-1;cam.b.y.y*=-1;cam.b.z.y*=-1;
    Raster r(w/2,h/2);
    imageWidth=w;
    Sun s;s.resolution=0;r.draw(*this,cam,s);
    reflected=Frame(r.w,r.h);
    for(int i=0;i<r.w*r.h;i++){
       if(r.ids[i]<0)reflected.pix[i]=rgb(0x91d6dc);
       else{
         auto &ink=tris[r.ids[i]].ink;
         reflected.pix[i]=ink.color*(.86f-.28f*float(ink.mat%100==plank));
       }
    }
 }
 V water(const Pixel &a,const Raster&r)const{
   V p=a.p,n=a.n;
   float u=p.x+.073f*sec,v=p.z-.52f*sec;
   float wavelet=noise(2.59f*u,11.8f*v);
   float crest=noise(1.37f*u,5.21f*v)+.42f*wavelet;
   float shade=sat(a.l-.74f*a.ao);
   V c=mix(rgb(0x0a497e),rgb(0x21b7b4),shade);
   float w=step(-.35f,.62f,n.z-.4f*n.x);
   c*=.68f+.48f*w+.13f*crest;
   if(!control){
     float x=(float(a.x)/r.w+.021f*n.x+.015f*crest)*reflected.w;
     float y=(float(a.y)/r.h-.125f*n.z+.019f*wavelet)*reflected.h;
     V ref=reflected.bilerp(x,y);
     c=mix(c,ref*V(.82f,1.f,1.07f),.27f+.47f*sq(1-a.nv));
     float glint=ease(.73f,.98f,crest+.21f*n.z)*a.l;
     c+=V(.61f,.48f,.31f)*glint;
     if(fabsf(p.x)<5.f&&p.z<sailz+3.4f){
        float froth=ease(.1f,.72f,wake(p.x,p.z)+crest*.41f);
        c=mix(c,V(.79f,.959f,.91f),froth*.86f);
     }
   }
   return c;
 }
 V surface(const Pixel&a,const Raster&r)const{
   int m=a.ink.mat%100,group=a.ink.mat/100;
   if(m==wave)return water(a,r);
   V n=a.n,p=a.p,c=a.ink.color;
   if(group==3)p=boat.inv(p);else if(group)p=gates[group-1].inv(p);
   float d=a.d,light=a.l*sat(a.nd*1.38f),up=.5f+.5f*n.y;
   V shade=V(.43f,.59f,.855f)*(.74f+.28f*up);
   V sunshine=V(1.08f,1.026f,.95f)*(.88f+.12f*up);
   float hard=control?light:ease(.03f,.68f,light)*.77f+light*.23f;
   if(m==cloth){
     hard=.51f+.49f*(sat(fabsf(a.nd))*a.l);
     shade=V(.93f,.69f,.46f);
   }
   if(m==petal||m==foam)shade+=V(.31f,.21f,.13f);
   if(m==leaf)shade*=.79f;
   c*=mix(shade,sunshine,hard);
   c*=1-.61f*a.ao;
   if(!control){
     float s=p.x+.44f*p.z,v=p.y-.29f*p.z;
     float coarse=noise(2.69f*s,2.69f*v);
     float mid=noise(13.7f*s+coarse*.37f,16.61f*v);
     float fine=noise(72.31f*s,73.78f*v)*ease(34.f,7.f,d);
     float pores=ease(.48f,.93f,.71f*fine+.61f*mid);
     c*=1+.034f*coarse+.043f*mid+.067f*fine-.21f*pores;
     if(m==chalk||m==plank)c+=V(.081f,.058f,.026f)*ease(.38f,.94f,coarse+.29f*mid)*light;
     if(m==cloth)c*=.948f+.052f*cosf(s*23.61f+v*4.53f);
   }
   if(a.p.y<2.1f)c+=V(.016f,.106f,.114f)*(ease(2.1f,.16f,a.p.y)*sat(-a.nd+.39f));
   float mist=ease(13,81,d)*.56f;
   return mix(c,V(1.f,.88f,.69f),mist);
 }
};
inline Frame render(int w,int h,float t,int frame){
 Harbour s;Camera c=s.build(t);
 if(!control)s.reflection(c,w,h);
 s.sea();
 Sun sun{unit(V(-.81f,1.19f,.66f)),{0,3,-1},46,1536,.008f};
 Frame f=develop(s,c,sun,w,h,2,s);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    V& q=f.at(i,j);
    float grain=signedf(i,j)*.023f+.006f*signedf(frame*311+i,j);
    q=(q-.44f)*1.044f+.44f+grain;
 }
 return f;
}
}
