#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyB {
struct Supper:Film{
 V wine=rgb(0x970e26),ink=rgb(0x18132c),jade=rgb(0x018279),gold=rgb(0xf8b749),porcelain=rgb(0xffefc8),pasta=rgb(0xffd45d);
 Supper(Stage&s):Film(s){}
 float advance(float f)const{
   return cue(f,{{0,0},{14,.12f},{26,.08f},{45,.29f},{56,.26f},{71,.53f},{77,.48f},{95,1},{113,1},{127,.59f},{134,.64f},{143,.68f}});
 }
 Frame orient(int d)const{return d?Frame{O,-X,-Y,Z}:Frame{};}
 float kiss(float f)const{return window(77,94,113,123,f);}
 Frame face(int d,float f)const{
    float u=advance(f),k=kiss(f);
    float yaw=.92f+.39f*u+.032f*d-.24f*S(118,141,f);
    float pitch=.16f-.45f*k+.056f*sn(f*.22f)*(1-k);
    float side=-.107f+.095f*k-.17f*window(116,123,129,141,f);
    Frame F=pose({},yaw,pitch,side);
    V mouth=F.dir({0,-48,76});
    V aim(-175*(1-u)+1,6*sn(.24f*f+1.22f*d)*(1-k),12*d-6);
    F.p=aim-mouth;
    return F;
 }
 V lips(int d,float f)const{return orient(d)(face(d,f)(0,-48.5f,76));}
 void room(){
   box({0,0,-685},{2200,1350,85},rgb(0x401a36),WALL);
   for(int j=0;j<20;j++){
     float x=(j-9.5f)*72;
     box({x,0,-602},{56,1170,76},wine*.61f,ARCH);
     for(int i=-5;i<6;i++){
       V p(x,i*112,-548);
       block(p,V(29,43),V(-29,43),Z*7,ink,ARCH);
       bead(p,10,gold,METAL,7);
     }
   }
   for(float r:{269.f,286.f,341.f,362.f,541.f})ring({0,0,-412},X,Y,r,7,gold,METAL,99,8);
   band({0,0,-461},X,Y,318,88,61,0,tau,jade*.52f,ARCH,138);
   for(int i=0;i<72;i++){
     V v=xy(i*tau/72);
     beam(v*292-Z*411,v*335-Z*411,4,8,gold,METAL);
     bead(v*318-Z*399,6,i%2?V(269,126,44):gold,i%2?WINDOW:METAL,8);
   }
   for(int d:{0,1}){
     Local l(s,orient(d));
     for(int j=0;j<3;j++){
        float x=148+j*167,z=-283-79*j;
        float phase=t*.039f+j;
        // The upper and lower chandeliers move towards the centre from their own ceiling.
        for(int i=-2;i<3;i++){
          V anchor(x+i*21,345,z);
          V p=anchor+V(19*sn(phase+i*.14f),-156+34*abs(i)+20*sn(j*3),0);
          rod(anchor,p,2,gold,METAL,6);
          egg(p,{17,31,16},V(319,114,31),WINDOW,14,10);
          ring(p-Y*18,X,Z,15,2,gold,METAL,15,5);
          rod(p,p-Y*64,1,gold,METAL,5);
          pole(p-Y*44,p-Y*81,3,8,wine,CLOTH,9);
        }
     }
   }
 }
 void bowl(int d){
   V p(-116,-194,28);
   box({-118,-223,12},{220,53,236},wine*.72f,CLOTH);
   for(float y:{-196.f,-209.f})box({-118,y,12},{223,4,242},gold,METAL);
   {Local l(s,pose(p));
     auto shape=[](float u){
       float w=cue(u,{{0,31},{.14f,32},{.27f,51},{.64f,68},{1,76}});
       return V(w,w);
     };
     profile(O,Y*61,shape,porcelain,TILE,58,24);
     for(float q:{.13f,.32f,.81f,.91f,1.f})ring(Y*q*61,X,Z,shape(q).x,q>.95f?3.1f:2.f,q>.95f?gold:jade,q>.95f?METAL:CLOTH,55,8);
     for(int j=0;j<28;j++){
       float a=j*tau/28;
       V w=xz(a),v=cross(w,Y);
       block(w*shape(.61f).x+Y*37,Y*8+v*6,Y*8-v*6,w*2,j%2?jade:wine,CLOTH);
     }
     pole(Y*57,Y*59,73,73,rgb(0x9c4325),CREAM,38);
     for(int j=0;j<13;j++){
       V a=xz(j*tau/13);
       s.tube(28,6,CREAM,pasta,[&](float u){return a*(24*sn(2*tau*u+j))+xz(u*tau)*32+Y*(56+14*sn(u*15+j));},2.f);
     }
   }
   // Uneaten ends droop into each diner's local gravity. In the bypass both obey the lower dining room.
   for(int i=0;i<5;i++){
      V a=p+V((i-2)*12,63,74);
      float down=d&&plain?1.f:-1.f;
      V b=a+V(17*sn(.102f*t+i),down*(66+31*noise(i)),19);
      cord(a,a+V(-6,17,21),b-Y*27*down,b,2.7f,1.8f,pasta,CREAM);
   }
   // Cut-glass water goblet and lemon.
   V stem(-37,-217,-54);
   rod(stem,stem+Y*96,2.3f,porcelain,GEM);
   pole(stem,stem+Y*3,18,18,porcelain,STEEL);
   pole(stem+Y*63,stem+Y*109,14,23,rgb(0xf76925),GEM,18);
   ring(stem+Y*109,X,Z,23,1.3f,gold,METAL);
   egg(stem+Y*112+X*17,{14,14,3},gold,GEM);
 }
 void locks(Frame head,int d,V hair){
    Local h(s,head);
    egg({0,54,-20},{83,69,83},hair,HAIR,36,22);
    for(int i=0;i<19;i++){
      float a=i*tau/19;
      V p(63*cs(a),42+19*sn(a),53*sn(a)-11);
      V q(73*cs(a-.34f),52+5*sn(a),76*sn(a-.34f)-15);
      cord(p,q+Y*56,q+Y*24,q,15,8,hair*(.83f+.26f*noise(i)),HAIR,12,8);
    }
    for(int side:{1,-1}){
      for(int i=0;i<20;i++){
        float v=i/19.f;
        V p(side*(56+v*17),74,-36+67*v);
        V end(side*(62+v*12),-34+59*v,-37+54*v);
        cord(p,p+V(side*18,36,0),end+V(side*17,19,-14),end,7.8f,3.f,hair*(.82f+.28f*noise(i)),HAIR,15,7);
      }
    }
    if(d){
      egg({0,68,-97},{68,66,50},hair,HAIR,28,18);
      for(int j=0;j<7;j++){
         V p(47*sn(j*.51f),104+7*cs(j*.33f),-93+52*cs(j*.76f));
         bead(p,10,gold,METAL,13);rod(p,p+V(6,47,-37),3,gold,METAL);
         bead(p+V(6,47,-37),9,wine,GEM);
      }
      for(int i=0;i<4;i++){
         V p(-66+i*14,63,33+i*10);
         cord(p,p+V(-8,48,8),p+V(21,29,29),p+V(33,4,21),11,3,hair,HAIR);
      }
    }else{
      for(int i=0;i<8;i++){
         V p(-71+3*i,75,26+i*4);
         cord(p,p+V(8,36,24),{33,91-i*6.f,82},{55,67-i*3.f,49},12,4,hair*(1+.096f*i),HAIR,22,12);
      }
      for(int side:{-1,1}){
         ring({side*30.f,6,75},X,Y,22,2.1f,gold,METAL,36,7);
         cord({side*52.f,9,75},{side*62.f,9,55},{side*71.f,8,30},{side*78.f,11,1},1.9f,1.8f,gold,METAL);
      }
      cord({-8,7,76},{-4,16,83},{4,16,83},{8,7,76},2,2,gold,METAL);
    }
 }
 void diner(int d){
   float e=advance(t),surprise=window(84,91,105,117,t)+window(117,123,128,139,t);
   Frame body=orient(d);
   Local b(s,body);
   Frame h=face(d,t);
   V skin=d?rgb(0xffb774):rgb(0xca764e),hair=d?rgb(0x26162c):rgb(0x281625),jacket=d?jade:rgb(0x253957);
   V base(-362,-288,-22),collar=h(0,-96,-18)-X*(14+25*e);

   V shoulder=collar-Y*45-X*41*e+Z*72;
   auto build=[](float u){return basis(u,{{88,88},{82,77},{79,85},{84,94},{89,99},{72,88},{41,50}});};
   profile(base,collar,build,jacket,CLOTH,48,36);
   Frame cut=alignY(base,collar-base);
   for(int j=0;j<15;j++){
     float v=j*pi/15;
     auto seam=[&](float u){V a=build(u);return mix(base,collar,u)+cut.x*(a.x*cs(v))+cut.z*(a.y*sn(v));};
     s.tube(26,6,d?METAL:CLOTH,d?gold:V(63,79,102),seam,d?1.2f:1.f);
   }
   V axis=unit(collar-base);
   for(int j=0;j<2;j++){
     V p=collar-axis*(9*j);
     Frame fr=alignY(p,axis);
     ring(p,fr.x,fr.z*1.23f,43+6*j,7,d?gold:porcelain,d?METAL:CREAM,38,8);
   }
   if(!d){
      V p=collar+V(43,-26,58);
      for(int j:{-1,1})egg(p+V(j*16,-1,3*j),{18,14,8},wine,SILK,20,12,pose({},.6f,.15f,.26f*j));
      bead(p+Z*4,9,wine,SILK);
      for(int i=0;i<4;i++)bead(p+V(-7-i*16,-31-i*22,5),4,gold,METAL);
   }else{
      for(int i=0;i<26;i++){
        float a=i*tau/26;V c=collar-axis*(22+24*pos(cs(a)));bead(c+cut.x*(cs(a)*(64+12*pos(cs(a))))+cut.z*sn(a)*80,6,porcelain,GEM);
      }
   }
   profile(collar-axis*14,h(0,-32,-14),[&](float u){return basis(u,{{38,44},{32,33},{34,35},{37,35}});},skin,FACE,28,15);
   for(int j=0;j<3;j++){
      V a=collar-axis*(9+j*3);
      Frame r=alignY(a,axis);
      ring(a,r.x,r.z*1.04f,39+j,5,d?jade:porcelain,d?CLOTH:CREAM,42,8);
   }
   {
     Local l(s,h);
     Player pl{s,{}, {},h.inverse(V(278,28,4))};
     pl.skin=skin;pl.age=d?.18f:.63f;pl.wide=d?-.18f:.39f;pl.bridge=d?.8f:.92f;
     pl.iris=d?rgb(0x355945):rgb(0x4e6985);pl.rouge=d?rgb(0xcc1831):rgb(0x863226);pl.brow=hair;pl.makeup=d?1:.14f;
     pl.open=1+.42f*surprise;
     pl.arch=.86f*surprise+.31f*e;
     pl.aside=.24f*sn(t*.12f+d);
     pl.pout=1-S(116,125,t);
     pl.breath=.55f*g(t,37,6)+.86f*g(t,70,5);
     pl.blink=max(g(t,23+7*d,2),window(95+d*4,101+d*3,107+d*3,115+d*2,t));
     pl.smile=.95f*S(123,141,t);
     pl.laugh=.46f*window(115,120,127,134,t);
     pl.head();
   }
   locks(h,d,hair);
   if(d){
      for(int side:{-1,1}){
        V p=h(side*78,-27,1),q=p+V(17*sn(.145f*t),plain?59:-59,8);
        rod(p,q,2,gold,METAL,7);bead(p,7,gold,METAL);
        egg(q,{9,13,9},porcelain,GEM);
      }
   }
   // Hand holding both lacquered sticks shares the motion of the wrist.
   float retract=.72f*S(18,57,t)+.28f*S(78,101,t);
   V hand=mix(V(-187,-102,156),V(-258,-119,137),retract)+X*14*sn(.13f*t);
   V elbow=ik(shoulder,hand,V(-1,-1,.1f),109,108);
   limb(shoulder,elbow,38,27,jacket,CLOTH,.13f,22);
   bead(elbow,28,jacket,CLOTH);
   limb(elbow,hand,28,15,jacket,CLOTH,.16f,22);
   V w=unit(elbow-hand);
   rod(hand+13*w,hand+31*w,22,porcelain,CREAM);
   ring(hand+w*32,unit(cross(w,Z)),unit(cross(w,cross(w,Z))),23,3,gold,METAL);
   egg(hand+X*9,{21,23,15},skin,FACE,22,14,pose({},.17f,.15f,.49f));
   for(int j:{-1,1}){
     V dir=xy(-.3f+.048f*j+.51f*(1-retract));
     V p=hand+V(11,7*j,9);
     pole(p-dir*61,p+dir*108,4.8f,1.5f,wine,STEEL,11);
     rod(p-dir*58,p-dir*48,5,gold,METAL,10);
   }
   for(int i=0;i<4;i++){
     V a=hand+V(8+i*4,13-i*8,9);
     cord(a,a+V(9,4,12),a+V(16,6,15),a+V(18,3,9),4.9f,3.4f,skin,FACE,9,7);
   }
   cord(hand+Y*8,hand+V(16,28,13),hand+V(33,19,17),hand+V(31,10,14),8,5,skin,FACE);
   bowl(d);
 }
 // Signed acceleration tilts smoothly through the centre of the restaurant.
 void thread(){
   if(t>94)return;
   const int N=44;
   V p[N+1],old[N+1];
   auto target=[&](float f){return len(lips(1,f)-lips(0,f))+151*(1-S(0,84,f))+43*window(14,24,35,62,f);};
   for(int i=0;i<=N;i++){
      float u=i/float(N);
      p[i]=old[i]=mix(lips(0,0),lips(1,0),u)-Y*(plain?112*sn(pi*u):72*sn(tau*u));
   }
   for(int step=-108;step<=2*t;step++){
     float f=max(0.f,.5f*step);
     V a=lips(0,f),b=lips(1,f);
     float segment=target(f)/N;
     for(int i=1;i<N;i++){
       V v=(p[i]-old[i])*.96f;old[i]=p[i];
       float force=plain?-1.f:2*S(-38,38,p[i].x)-1;
       p[i]+=v+Y*(.52f*force)+Z*(.021f*sn(.18f*f+i*.34f));
     }
     for(int iteration=0;iteration<29;iteration++){
       p[0]=a;p[N]=b;
       for(int j=0;j<N;j++){
         int i=(iteration&1)?N-1-j:j;
         V d=p[i+1]-p[i];
         V correction=unit(d)*((len(d)-segment)*(i==0||i==N-1?1:.5f));
         if(i)p[i]+=correction;
         if(i<N-1)p[i+1]-=correction;
       }
     }
   }
   auto point=[&](float u){
      float a=u*N;int k=min(N-1,int(a));return spline(p[max(0,k-1)],p[k],p[k+1],p[min(k+2,N)],a-k);
   };
   s.tube(N*3,14,THREAD,pasta,point,4.21f*S(96,87,t));
   for(int i=0;i<6;i++){
     float u=(i+.5f)/6;
     if(u<.24f*advance(t)||u>1-.24f*advance(t))continue;
     V q=point(u);float d=(u<.5f||plain)?-1:1;
     egg(q+Y*4*d,V(3.3f,6.2f,4)*S(87,74,t),V(251,129,42),GEM,12,8);
   }
 }
 V shade(Surface a,int x,int y){
   if(a.mat==GLINT||a.mat==WINDOW)return a.c;
   V n=a.n,p=a.p;
   if(a.mat==CLOTH){
     a.c*=.94f+.064f*fb(a.u*.78f,a.v*.42f)+.043f*sn((a.u+a.v)*1.94f);
   }
   V c=light(a,V(.5f,.29f,.39f),V(.93f,.63f,.38f),V(.38f,.39f,.49f),V(1.36f,.84f,.36f),2.1f);
   if(p.z<-205)return c*.47f+V(9,3,13);
   c+=a.c*V(.44f,.25f,.19f)*pos(-n.x+.17f);
   if(a.mat==FACE)c+=V(26,17,6)*pos(n.y*.4f+.5f);
   if(a.mat==EYE)c=c*.69f+a.c*.33f;
   if(a.mat==METAL&&abs(a.p.y)>184)c*=.8f;
   if(a.mat==FACE&&a.p.x>0)c=c*V(.82f,.76f,.79f)+V(8,3,5);
   if(a.mat==THREAD)c=a.c*(.74f+.36f*pos(n.z))+V(97,77,27)*pos(n.y);
   return c*contact(x,y,11);
 }
 void print(){
   float u=advance(t);
   s.cam=View(s.W,s.H,{44-62*S(0,143,t),-13+23*t/143,1000-165*u},{0,0,0},1.207f);
   s.shadows(1210,{-580,545,741},{0,0,30},1.13f);
   room();diner(0);diner(1);thread();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V){return V(39,21,42);});
   soft(1080-211*u,1350-214*u,.0042f,.93f);
   finish(.22f,.017f,.32f,2.3f);
 }
};
inline void run(Stage&s){Supper(s).print();}
}
