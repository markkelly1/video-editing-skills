#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyC {
struct Cove:Film{
 V bronze=rgb(0xc9863e),gold=rgb(0xf2be65),blackwood=rgb(0x271924),velvet=rgb(0x6e1225),enamel=rgb(0x221e25),cream=rgb(0xffedbf),mint=rgb(0x356064),red=rgb(0xc22f24);
 float A=-.309f,R=276.f,arcLen=R*(pi*.5f-A);
 float q,crash,slack;
 Frame vehicle;
 Cove(Stage&s):Film(s){
   q=distance(t);
   crash=g(t,116,4)+.28f*g(t,126,4);
   slack=S(18,28,t);
   vehicle=frame(q);
 }
 float distance(float f)const{
    // Constant acceleration after the break, free coasting on the cove, then brake.
    float d=pos(f-18);
    if(d<50)return -428+.175f*d*d+3*sn(f*.36f)*S(15,0,f);
    float v=min(30.f,d-50);
    float p=9.5f+17.5f*v;
    float stop=clamp(d-80,0.f,21.f);
    return p+17.5f*(stop-.5f*sq(stop)/21)-12*window(118,126,134,144,f);
 }
 V road(float u)const{
   if(u<0)return xy(A)*u;
   float a=A+min(u,arcLen)/R;
   return V(R*(sn(a)-sn(A)),R*(cs(A)-cs(a))+pos(u-arcLen));
 }
 Frame course(float u)const{
   float a=A+clamp(u,0.f,arcLen)/R;
   return pose(road(u),0,0,a);
 }
 Frame frame(float u)const{
   
   float lo=101,hi=116;
   for(int i=0;i<11;i++){
      float w=(lo+hi)*.5f;
      if(len(road(u+w)-road(u-w))>208)hi=w;else lo=w;
   }
   V a=road(u-lo),b=road(u+lo);
   V axis=unit(b-a);
   Frame f={(a+b)*.5f,axis,cross(Z,axis),Z};
   if(plain){
      float w=S(-120,151,u);
      f.p+=f.y*180*w-Y*180*w;
      f.x=unit(mix(f.x,X,w));f.y=cross(Z,f.x);
   }
   return f;
 }
 void street(){
   // The stone courses are cut normal to the track so the paving turns with the field.
   for(int i=-21;i<23;i++){
     float u=i*89,v=u+88.1f;
     Frame a=course(u),b=course(v);
     for(int k=0;k<8;k++){
       Frame l=course(u+k*89/8.f),r=course(u+(k+1)*89/8.f);
       quad(l(0,-3,-433),r(0,-3,-433),r(0,-3,427),l(0,-3,427),V(79,43,34),ARCH);
       for(int j=0;j<3;j++){
          float y=j==0?0:j==1?-18:-88;
          float h=j==0?18:j==1?70:110;
          quad(l(0,y,437),r(0,y,437),r(0,y-h,437),l(0,y-h,437),j==0?cream:j==1?mint:V(84,42,33),ARCH);
       }
     }
     for(int j=-4;j<4;j++){
       float z=j*108,zi=z+106;
       V tile=mix(rgb(0xa2745a),rgb(0xd8ac76),noise(i,j));
       for(int k=0;k<8;k++){
         Frame l=course(mix(u,v,k/8.f)),r=course(mix(u,v,(k+1)/8.f));
         quad(l(0,0,z),r(0,0,z),r(0,0,zi),l(0,0,zi),tile,FLOOR);
       }
       if(i%3==0)beam(a(0,2,z),a(0,2,zi),4,4,bronze,METAL);
     }
     for(float z:{-429.f,424.f}){
       beam(a(0,-12,z),b(0,-12,z),22,30,z>400?cream:mint,ARCH);
       beam(a(0,-57,z),b(0,-57,z),59,28,mint*.77f,ARCH);
       beam(a(0,-91,z),b(0,-91,z),9,33,gold,METAL);
     }
     beam(a(0,-111,401),b(0,-111,401),116,30,rgb(0x633533),ARCH);
   }
   for(int i=-3;i<=3;i++){
      float x=-508+i*398;
      V c=i%2?rgb(0xebc681):rgb(0x6e9598);
      if(i==1)c=rgb(0xc86241);
      Local l(s,pose({x,0,-679+45*randpm(i)}));
      box({0,104,0},{388,1460,280},c,WALL);
      for(int k=0;k<5;k++){
        float h=211*k-143;
        box({0,h,149},{411,16,77},cream,ARCH);
        for(int j=-1;j<=1;j++){
          V p(117*j,h+24,145);
          box(p+Y*79,{84,140,17},mint*.38f,ARCH);
          for(int d:{-1,1}){
            box(p+Y*81+X*43*d,{8,145,33},cream,ARCH);
            box(p+Y*81+X*15*d+Z*13,{3,137,9},gold,METAL);
          }
          for(float r:{25.f,70.f,118.f})box(p+Y*r+Z*13,{84,6,12},c,ARCH);
          for(float r:{4.f,155.f})box(p+Y*r+Z*9,{100,10,46},cream,ARCH);
          if((i+k+j)%2==0){
             box(p+V(0,6,49),{106,12,68},bronze,ARCH);
             for(int w=-4;w<=4;w++)rod(p+V(12*w,11,77),p+V(12*w,54,77),2.2f,mint,ARCH,6);
             rod(p+V(-52,54,77),p+V(52,54,77),3,mint,ARCH,6);
          }
          if((k==1&&i<1)||(k==2&&i==1))for(int l=-3;l<=3;l++){
            V a=p+V(l*14,158,24),b=p+V(l*14,107,103);
            beam(a,b,14,6,l%2?red:cream,CLOTH,X);
            egg(b,{7.1f,13,4},l%2?red:cream,CLOTH,8,5);
          }
        }
      }
    }
    for(int i=-4;i<=3;i++){
       if(i==1||i==2)continue;
       float u=-118+i*348;
       Frame f=course(u);Local l(s,f);
       V p={0,0,-327};
       pole(p,p+Y*255,10,5,mint,ARCH,11);
       for(float k:{34.f,218.f,242.f})rod(p+Y*k,p+Y*(k+8),11,gold,METAL);
       pole(p+Y*244,p+Y*309,15,28,V(265,176,67),WINDOW,9);
       pole(p+Y*302,p+Y*332,34,5,mint,ARCH,9);
       bead(p+Y*336,7,gold,METAL,9);
       for(int d:{-1,1})rod(p+V(14*d,246),p+V(26*d,309),3,mint,ARCH,6);
    }
    // Fluted organ-like portal on the wall, with an arresting stop at the balcony.
    {Local l(s,course(arcLen+191));
      for(int i:{-1,1}){
         V p(i*182,0,-166);
         pole(p,p+Y*315,29,24,cream,ARCH,17);
         for(int n=0;n<11;n++)rod(p+xz(n*tau/11)*27,p+xz(n*tau/11)*23+Y*300,4,bronze,METAL,6);
         for(float y:{0.f,18.f,291.f,315.f})box(p+Y*y,{72,14,73},cream,ARCH);
      }
      arc({0,319,-166},X,Y,182,30,0,pi,cream,ARCH,48,12);
      arc({0,319,-139},X,Y,184,5,0,pi,bronze,METAL,40,8);
      box({126,12,0},{17,24,303},mint,ARCH);
      box({126,24,0},{24,8,311},bronze,METAL);
    }
 }
 // A concert grand in local coordinates. The treble cheek curves back well before the bass.
 V outline(float u){
    return basis(u,{{-173,124,132},{-178,124,32},{-166,124,-92},{-117,124,-135},{-43,124,-131},{2,124,-79},{34,124,-23},{155,124,32},{171,124,69},{170,124,132}});
 }
 void piano(){
   Local travel(s,vehicle);
   for(int i:{-1,1})for(int j:{-1,1}){
     V p(i*104,11,j*80);
     rod(p-Z*8,p+Z*8,11,blackwood,STEEL,16);
     for(int k=0;k<4;k++){
        V d=xy(k*pi/4-q/11);
        rod(p-d*9+Z*9,p+d*9+Z*9,1.2f,gold,METAL,5);
     }
     bead(p+Z*10,3,gold,METAL);
     profile(p+Y*6,p+Y*102,[&](float u){
        float r=cue(u,{{0,10},{.11f,8},{.21f,12},{.52f,7},{.87f,14},{1,14}});return V(r,r);
     },blackwood,STEEL,16,14);
     for(int k:{12,24,88})rod(p+Y*k,p+Y*(k+5),13,gold,METAL);
   }
   box({0,92,0},{267,14,202},blackwood,STEEL);
   auto edge=[&](float u){return outline(u);};
   for(int i=0;i<90;i++){
      float u=i/90.f,v=(i+1)/90.f;
      V a=edge(u),b=edge(v),c(0,117,81);
      quad(a+Y*11,a-Y*29,b-Y*29,b+Y*11,blackwood,STEEL);
      quad(a+Y*11,b+Y*11,c+Y*15,c+Y*15,velvet,CLOTH);
   }
   for(float h:{-26.f,8.f,13.f})s.tube(90,7,METAL,gold,[&](float u){return edge(u)+Y*h;},2.f);
   for(int i=0;i<41;i++){
     V a(-154+i*7.4f,141,94);
     float length=clamp(177-a.x*.76f,52.f,205.f);
     rod(a,a-Z*length,.87f,bronze,METAL,5);
   }
   // Pivot the lid about the straight bass edge and retain the support at every angle.
   float open=.53f+.08f*sn(t*.19f)*window(18,30,111,130,t)-crash*.071f;
   V hinge(-173,136,0);
   auto lid=[&](V p){return hinge+roll(p+Y*15-hinge,open);};
   V pivot=lid({-31,125,48});
   rod({-52,133,55},pivot,4,gold,METAL);
   for(int i=0;i<90;i++){
     V a=lid(outline(i/90.f)),b=lid(outline((i+1)/90.f)),c=lid({-97,124,36});
     V d=roll(Y,open)*8;
     quad(c,a,b,(b+c)*.5f,blackwood,STEEL);
     quad(c+d,a+d,b+d,(b+c)*.5f+d,enamel,STEEL);
     quad(a,b,b+d,a+d,bronze,METAL);
   }
   V a=lid(outline(0)),b=lid(outline(1));
   beam(a,b,11,14,blackwood,STEEL);rod(a+Y*6,b+Y*6,2,gold,METAL);
   s.tube(74,8,METAL,gold,[&](float u){return lid(outline(u));},2.3f);
   // Keyboard seen from and above the player's side.
   box({0,98,139},{356,20,54},blackwood,STEEL);
   box({0,137,103},{347,61,27},blackwood,STEEL);
   box({0,169,103},{352,4,31},gold,METAL);
   box({0,91,163},{356,5,6},gold,METAL);
   for(int i=0;i<42;i++){
     float x=(i-20.5f)*7.63f;
     float h=112-5*window(27,66,119,131,t)*p4(pos(sn(t*.28f-.22f*i)));
     box({x,h,145},{7.17f,13,61},cream,CREAM);
     if(i%7!=2&&i%7!=6)box({x+3.7f,h+9,130},{5,9,32},ink(),STEEL);
   }
   for(int d:{-1,1}){
     box({d*168.f,116,141},{16,34,67},blackwood,STEEL);
     rod({d*168.f,130,111},{d*168.f,130,171},3,gold,METAL);
   }
   for(int k=0;k<3;k++){
      V p(-15+k*15,36,149);
      rod(p,p+Y*56,3,gold,METAL);
      egg(p,{6,4,17},gold,METAL);
   }
   arc({0,145,119},X,Y,12,2,0,tau,gold,METAL,20,6);
   for(int k=-2;k<=2;k++)beam({k*4.f,139,119},{k*4.f,151,119},1.4f,1.4f,gold,METAL);
   for(int d:{-1,1}){
      V p(d*152,94,158);
      float a=(plain?0:.24f*window(32,72,103,121,t))+.23f*sn(.32f*t+d)*window(18,52,112,143,t)-.82f*crash;
      V v=roll(-Y,a);
      rod(p,p+v*28,2,gold,METAL);
      bead(p+v*33,6,gold,METAL);
      for(int i=0;i<14;i++)pole(p+v*34,p+v*63+xz(i*tau/14)*8,1,2,red,CLOTH,6);
   }
 }
 V ink()const{return V(12,10,23);}
 void porters(){
   V last;
   V hook=vehicle(-164,122,31);
   for(int k=0;k<2;k++){
      Frame body=course(-790-155*k);
      V h0;
      {
        Local l(s,body);
        float fall=S(18+k*2,34+k*2,t),recoil=window(16,26,31,42,t);
        V hip(-13-44*fall,91-48*fall,9+35*k);
        Frame back=pose(hip,1.11f,-.21f-.59f*recoil-.24f*fall);
        V coat=k?mint:red,skin=rgb(0xd7865a);
        for(int d:{-1,1}){
           V foot(d*54+21,15,hip.z+21*d);
           V knee=ik(hip,foot,X,63,63);
           limb(hip,knee,19,15,ink(),CLOTH);limb(knee,foot,16,9,ink(),CLOTH);
           egg(foot+X*10-Y*5,{26,10,12},blackwood,STEEL);
        }
        profile(hip-Y*12,back(0,91),[](float u){return basis(u,{{36,34},{32,31},{44,42},{43,38},{21,17}});},coat,CLOTH,21,16);
        for(float u:{.18f,.64f}){
           V p=mix(hip-Y*12,back(0,91),u);
           Frame f=alignY(p,back(0,91)-hip+Y*12);
           ring(p,f.x,f.z,u<.33f?32.5f:43,3.5f,u<.33f?ink():cream,CLOTH,26,6);
        }
        V a=back(0,112,15);
        for(int side:{-1,1}){
          V a=back(20*side,72,37),b=back(17*side,7,31);
          rod(a,b,4,bronze,CLOTH);
          bead(b,5,gold,METAL);
        }
        V w=hip+V(73-44*fall,26+27*recoil,22);
        h0=body(w);
        for(int d:{-1,1}){
          V b=back(-d*31,62,2),p=w+X*(d*16);
          V elbow=ik(b,p,-Y+Z*d*.36f,68,59);
          limb(b,elbow,16,12,coat,CLOTH);
          bead(elbow,11,coat,CLOTH);
          limb(elbow,p,11,7,skin,FACE);
          egg(p,{10,13,10},skin,FACE);
          for(int j=-1;j<=1;j++)egg(p+V(5,j*6,6),{9,3,4},skin*1.22f,FACE,8,6);
        }
        Local h(s,scaled(pose(a,1.17f,.16f-.31f*fall),.31f));
        Player pl{s,{}, {},{142,11,345}};pl.skin=skin;pl.makeup=0;pl.wide=.81f;pl.light=true;pl.laugh=fall;pl.frown=1-fall;pl.arch=fall;pl.head();
        for(int d:{-1,1})cord({0,-38,81},{22.f*d,-33,82},{47.f*d,-57,62},{56.f*d,-38,50},11,1,ink(),HAIR,12,7);
        egg({0,69,-11},{101,49,95},coat,CLOTH);egg({0,44,66},{73,7,69},ink(),STEEL);
      }
      V rope=V(86,36,26);
      if(k==0){
         last=h0;
         V mid=mix(h0,hook,.56f)-Y*5;
         V left=mix(mid,h0+V(24,-91,13),slack),right=mix(mid,hook+vehicle.dir(V(-83,-107,2)),slack);
         cord(h0,h0+X*23,left+Y*(22*slack),left,6,5,rope,CLOTH);
         cord(hook,hook-vehicle.x*18,right+vehicle.y*(23*slack),right,6,5,rope,CLOTH);
         for(int i=0;i<8;i++){
            V v=V(14,5*randpm(i),5*randpm(i,1))*slack;
            rod(left,left+v,1.55f,rope,CLOTH,5);
            rod(right,right-v,1.55f,rope,CLOTH,5);
         }
      }else{
         cord(h0,h0+X*50-Y*(52*slack),last-X*51-Y*(56*slack),last,5,5,rope,CLOTH);
      }
   }
 }
 V shade(Surface a,int x,int y){
   if(a.mat==WINDOW)return a.c;
   V p=a.p,n=a.n;
   V c=light(a,V(.38f,.36f,.43f),V(.94f,.81f,.63f),V(.37f,.45f,.51f),V(1.01f,.63f,.32f),3.1f);
   if(a.mat==STEEL){
      V q=n*(2*dot(n,a.view))-a.view;
      float stripe=S(.925f,.975f,cs(q.x*18+q.z*9))*.6f;
      c=a.c*(.72f+.45f*pos(n.y))+V(73,92,117)*(S(-.16f,.54f,q.y)*.81f+stripe*.51f)+V(195,131,69)*bell((q.y-.2f)*14);
      c+=V(91,75,55)*p4(1-dot(n,a.view));
   }
   if(a.mat==FLOOR)c*=.68f+.067f*fb(p.z*.21f,(p.x+p.y)*.37f);
   if(a.mat==ARCH||a.mat==WALL)c*=1+.05f*fb(p.x*.42f,p.y*.48f);
   c*=contact(x,y,21);
   if(p.z<-289)c=mix(c*.81f,V(198,162,122),.28f*S(-273,-611,p.z));
   return c;
 }
 void print(){
   V focus=road(q)+Y*143;
   float lift=S(10,arcLen+20,q);
   focus+=V(-172+61*S(9,66,t)-45*lift,-142*lift,0);
   float d=1254+133*sn(lift*pi)+31*lift;
   s.cam=View(s.W,s.H,focus+V(209-551*lift,321-232*lift,d),focus,1.255f);
   s.shadows(1280,focus+V(-710,1333,593),focus,1.31f);
   street();piano();porters();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V r){return mix(V(252,205,133),V(101,167,193),S(0,.57f,r.y));});
   soft(1490,1810,.0024f,.74f);
   finish(.187f,.016f,.26f,2.3f);
 }
};
inline void run(Stage&s){Cove(s).print();}
}
