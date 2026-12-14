#pragma once
#include "atelier.hpp"
#include "player.hpp"
namespace arrival {
V ink=rgb(0x120e2e),violet=rgb(0x3a2d71),heather=rgb(0x8674ad),peri=rgb(0x483786),blue=rgb(0x25285a),warm=rgb(0xffdea8),pink=rgb(0xea709e),brass=rgb(0xe6944f),red=rgb(0xf01d32),ruby=rgb(0xa51032);
void headdress(Stage&s,int id,float cue){
 if(id%2){
   bool tall=id==1;
   V hue=id==5?heather:ink;
   for(float d:{-1.f,1.f}){
    s.egg({d*64,23,-12},{16,46,33},hue,HAIR,14,10);
    if(id==1)trace(s,{0,-40,70},{d*19,-41,77},{d*43,-60,70},{d*54,-37,62},4,.4f,hue,HAIR,20,4);
   }
   if(id==5){
      Local lens(s,pose({36,7,68},-.34f,-.095f,0));
      s.tube(34,7,GOLD,brass,[&](float u){return V(22*cs(tau*u),22*sn(tau*u),0);},1.65f);
      trace(s,{22,0,0},{39,-7,2},{29,-78,4},{42,-114,-41},1.1f,.6f,brass,GOLD,23);
      return;
   }
   Local cap(s,pose({0,55,0},0,.09f,.089f));
   loft(s,{{0,2,3},{2,109,123},{6,105,126},{9,72,77},{tall?89.f:62.f,86,96},{tall?98.f:67.f,74,83},{tall?100.f:69.f,1,3}},ink,LEATHER,32,.85f);
   loft(s,{{12,82,91},{33,84,93}},id==3?heather:peri,SILK);
   torus(s,{0,9,0},104,124,1.7f,brass,GOLD);
   return;
 }
 bool light=id==2;
 V hair=light?heather:id==6?rgb(0x681b45):ink;
 s.egg({0,17,-50},{92,99,76},hair,HAIR,24,15);
 if(id==6){
   for(float d:{-1.f,1.f}){
      for(int j=0;j<6;j++){
        trace(s,{d*23,71,44},{d*71,63-7.f*j,47},{d*87,-23,13},{d*(83.f+j),-54.f-j*2,-16},15,3,hair*(1+.096f*j),HAIR,21,6);
      }
   }
   for(int j=0;j<6;j++)trace(s,{-53,64+j*3.f,26},{-17,13+j*4.f,80},{52,55+j*4.f,68},{63,43,14},9,7,hair*(1+.12f*j),HAIR,25,4);
 }else for(int i=0;i<12;i++){
  float a=(i-5.5f)*.44f;
  s.egg({65*sn(a),46+21*cs(a)+7*sn(a*4),55*cs(a)-8},{24,36,28},hair*(1+.09f*sn(a*6)),HAIR,14,8,pose({},0,0,.4f*sn(a)));
 }
 for(float d:{-1.f,1.f}){
  if(id!=6)for(int j=0;j<3;j++)s.egg({d*(67+j*5),20.f-j*29,-18},{22,29,48},hair*(1-.05f*j),HAIR,14,9);
  trace(s,{d*83,-33,1},{d*87,-46,4},{d*86,-55,22},{d*(88+4*sn(cue*9)),-66,21},1.5f,1,brass,GOLD,11);
  s.egg({d*(88+4*sn(cue*9)),-67,21},{7,13,7},pink,GEM,10,6);
 }
 Local hat(s,pose({-4,67,-5},.1f,-.086f,id==2?-.24f:.166f));
 if(id==4||id==0){
   s.egg({0,15,8},{84,34,90},peri,CLOTH,28,12);
   torus(s,{0,10,9},87,91,4,brass,GOLD);
   s.egg({51,8,81},{12,13,8},pink,GEM,12,9);
   for(int j=0;j<4;j++){
    float len=134-j*18,offset=.24f*j;
    auto feather=[&](float v){return V(50+v*(33+19*j)-v*v*39+8*sn(cue*6)*v*v,10+len*v,80-v*72);};
    s.tube(28,6,GOLD,brass,feather,1.2f);
    s.grid(38,8,PETAL,[&](float u,float v){float w=(2*v-1)*17*sn(pi*u);return Point(feather(u)+V(w,abs(w)*1.48f,2*sn(pi*v)),j%2?pink:heather,u,v);});
   }
 }else{
   loft(s,{{0,5,5},{4,134,142},{9,137,142},{15,83,94},{33,84,91},{51,53,62},{54,1,2}},violet,LEATHER,46);
   torus(s,{0,10,0},137,142,2.7f,brass,GOLD,47);
   for(int j=0;j<7;j++){float a=tau*j/7;s.egg({61+14*sn(a),34+10*cs(a),82},{11,13,6},pink,PETAL,12,7);}
 }
}
void gloved(Stage&s,V wrist,V delta,float d,float spread,float bend,V col,float wave,float tim){
 float sw=sin(tim*30.5f);
 Local hand(s,axis(wrist,delta));
 Local pronation(s,pose({},wave*(.37f*cs(tim*30.5f)-.12f),wave*.21f*sn(tim*23)));
 Local scaleHand(s,scale({},1.f+.21f*wave));
 s.egg({0,0,0},{29,26,22},col,FACE,15,9);
 loft(s,{{-8,25,18},{11,28,19},{27,35,20},{53,39,21},{73,39,18},{80,36,15},{85,26,9},{86,4,3}},col,FACE,24,.81f);
 for(int j=0;j<4;j++){
    float k=j-1.5f,x=k*18.7f;
    float h=(j==0?59:j==1?76:j==2?84:77);
    float catching=.5f+.5f*sn(tim*31-1.06f*j);
    float f=.08f+bend*.95f+wave*(.66f*catching+.108f*(3-j)+.084f*sw);
    float splay=k*(.04f+.28f*spread)+wave*.17f*sn(30.5f*tim-.52f*j);
    float r=j==0?8.65f:9.88f;
    V q={x,69-(j==0?5:0),2};
    array<V,4> digit{q};
    for(int m=0;m<3;m++){
      float a=f*(m==0?.49f:m==1?.96f:1.27f);
      float length=h*(m==0?.46f:m==1?.31f:.24f);
      V next=q+unit(V(splay,cs(a),sn(a)))*length;
      digit[m+1]=next;
      if(m==0&&j==2&&wave>.1f)spindle(s,mix(q,next,.29f),mix(q,next,.45f),r*1.08f,r*1.08f,brass,GOLD,16);
      q=next;
    }
    s.tube(18,10,FACE,col,[&](float u){
      int n=min(2,int(u*3));
      return spline(digit[max(0,n-1)],digit[n],digit[n+1],digit[min(n+2,3)],u*3-n);
    },[&](float u){return r*(1-.25f*u+.032f*cs(6*pi*u));});
    r*=.76f;
    s.egg(q,{r,r,r},col,FACE,12,7);
 }
 V a={-21*d,24,0},b={-d*(42+spread*11),42,7},c={-d*(50+23*spread),69+wave*9*sw,13+6*wave*sw};
 trace(s,a,mix(a,b,.79f),mix(b,c,.22f),c,17,9,col,FACE,15,.71f);
 s.egg(c,{9,9,9},col,FACE,11,6);
}
void gesture(Stage&s,int id,float d,float look,float bow,V coat,float w,float tim){
 V shoulder={d*185*w,-36,-4};
 float flour=S(.09f,.88f,look),pause=S(.53f,.95f,look);
 V wrist={d*100,-397,199+12*d},dir={-d*.94f,-.39f,.21f};
 float curl=.62f,spread=.06f,wave=0;
 V glove=id%2?heather:rgb(0xa79dc5);
 if(id==0||id==4){
   float lift=.38f+.58f*flour;
   if(id==4)lift-=.49f*S(.826f,.976f,tim)*(d<0?1:.21f);
   wrist=mix(wrist,V(d*(53+14*sn(21*tim)),67,179+14*d),lift);
   dir=mix(dir,V(-d*.24f,.98f,.02f),lift);
   curl=.20f;
 }
 if(id==3){
   wrist=V(d*84,-124+45*bow,208+16*d);
   dir=V(-d*.84f,.87f,0);
   curl=.48f;
 }
 if(id==2){
   wrist=V(d*(d>0?198:48),-324+52*d,202);
   dir=V(-d*.68f,d>0?.96f:-.39f,.02f);
   curl=.22f;
 }
 if(d>0&&(id==1||id==5)){
   float raise=.37f+.60f*flour-(id==5?.47f*S(.73f,.888f,tim):0);
   wrist=mix(wrist,V(116,id==1?50:54,163),raise);
   dir=mix(dir,V(-.45f,.92f,.16f),raise);
   curl=.39f;
 }
 if(id==6&&d<0){
   wave=S(.60f,.791f,tim);
   float sweep=30.5f*tim;
   wrist=mix(V(-138,-212,247),V(-218+19*sn(sweep-.48f),139+24*sn(19*tim),221+34*cs(sweep)),wave);
   dir=mix(V(.56f,.92f,0),V(.39f*sn(sweep+.59f),1,.18f*sn(sweep)),wave);
   curl=.28f*(1-wave);spread=wave*(.34f+.11f*cs(sweep));
 }
 if(id==6&&d>0){wrist={202,-349,159};dir={-.79f,-.44f,.18f};}
 V elbow=hinge(shoulder,wrist,246,231,V(d*.38f,-1,.18f));
 V dir1=unit(elbow-shoulder),dir2=unit(wrist-elbow);
 s.egg(shoulder,{74,69,85},coat,CLOTH,16,9);
 spindle(s,shoulder,elbow,66,45,coat,CLOTH,18,11);
 if(!(id%2)){
   spindle(s,shoulder,shoulder+dir1*123,73,63,coat,CLOTH,21,19);
   for(int j=0;j<2;j++)spindle(s,shoulder+dir1*(113+j*9),shoulder+dir1*(116+j*9),69,67,heather,SILK,21);
 }
 spindle(s,elbow,wrist,49,30,id%2?coat:glove,CLOTH,16,6);
 s.egg(elbow,{48,48,48},coat,CLOTH,13,8);
 V cuff=id%2?wrist-dir2*29:elbow+dir2*32;
 spindle(s,cuff,cuff+dir2*23,id%2?36:54,id%2?39:51,id%2?heather:peri,SHIRT,17);
 spindle(s,cuff+dir2*19,cuff+dir2*24,id%2?40:54,id%2?40:54,brass,GOLD,17);
 s.egg(cuff+dir2*14+Z*(id%2?36:49),{7,7,6},warm,GEM,9,7);
 gloved(s,wrist,dir,d,spread,curl,glove,wave,tim);
}
void guest(Stage&s,int id,float front){
 float baseX=-2110+id*637,baseZ=-288-42*sn(id*7),height=1450+59*sn(id*11)+49*(id%2),tim=s.t;
 float look=S(baseX-720,baseX+670,front),bow=g(front,baseX-90,530);
 if(id==4){look=S(.513f,.75f,tim);bow=g(tim,.641f,.084f);}
 if(id==5){look=S(.558f,.827f,tim);bow=g(tim,.699f,.085f);}
 bool man=id%2;
 float tilt=(look-.51f)*1.04f+.109f*sn(26*id);
 if(id==4)tilt+=.31f*S(.733f,.92f,tim);
 if(id==5)tilt-=.48f*window(.678f,.802f,.854f,.988f,tim);
 if(id==6)tilt-=.355f*window(.753f,.855f,.927f,1,tim);
 Local actor(s,pose({baseX,0,baseZ},tilt*.3f));
 float w=man?1.12f:1;
 V coat=id==4?rgb(0x554580):id==2?rgb(0x302b63):id==6?rgb(0x29476d):id==1?blue:rgb(0x242142);
 {
 Local body(s,pose({0,height-245,-34},0,.022f*bow,0));
 loft(s,{{-684,208*w,166},{-430,176*w,136},{-243,145*w,126},{-158,173*w,135},{-70,201*w,142},{-10,211*w,125},{16,184*w,112},{57,88*w,83},{62,62,69}},coat,CLOTH,28,.87f);
 if(!man){
   loft(s,{{-478,181,141},{-454,184,142},{-442,181,142}},peri,SILK,34);
   s.egg({0,-451,146},{32,23,7},brass,GOLD,13,7);
 }
 for(int j=0;j<6;j++)s.egg({0,-136.f-j*66,131},{7,7,5},brass,GOLD,9,6);
 if(man){
  plane(s,{-87,39,104},{87,39,104},{0,-193,154},{0,-201,156},heather,SHIRT,6,4);
  for(float d:{-1.f,1.f}){
   plane(s,{d*150,24,76},{d*84,50,90},{0,-211,158},{d*119,-73,145},peri,SILK,5,3);
   s.egg({d*24,3,141},{32,22,16},id==3?pink:ink,SILK,14,7,pose({},0,0,d*.21f));
  }
  s.egg({0,3,152},{14,15,9},id==3?pink:ink,SILK,12,6);
 }else{
  loft(s,{{-61,140,148},{-20,173,143},{25,111,113},{77,82,83}},heather,FACE,31);
  for(int j=0;j<22;j++){
   float a=(j-10.5f)*.118f; s.egg({119*sn(a),39-114*sq(cs(a)),147*cs(a)+16},{6,7,6},warm,GEM,9,6);
  }
  s.egg({0,-97,171},{13,22,12},pink,GEM,13,7);
 }
 for(float d:{-1.f,1.f})gesture(s,id,d,look,bow,coat,w,tim);
 if(man){
   for(float d:{-1.f,1.f}){
    trace(s,{d*77,42,102},{d*73,-39,153},{d*22,-165,161},{d*5,-226,154},4,2,brass,GOLD,18);
    s.egg({d*141,-43,118},{14,14,9},brass,GOLD,13,8);
   }
 }else{
   for(float d:{-1.f,1.f}){
     trace(s,{d*219,-64,49},{d*185,63,86},{d*68,56,61},{0,-94,162},17,11,id==6?pink:peri,SILK,16,12);
     trace(s,{d*216,-63,69},{d*174,66,103},{d*68,57,88},{0,-94,174},2,2,brass,GOLD);
   }
 }
 }
 if(man) for(float d:{-1.f,1.f}){
   spindle(s,{d*118,36,-38},{d*88,690,-51},75,86,ink,CLOTH,14,6);
   s.egg({d*118,40,26},{86,48,139},ink,LEATHER,14,9);
 }else loft(s,{{5,244,218},{504,207,157},{809,169,132}},coat,CLOTH,48,.91f,.043f,8);
 float nod=id==6?-.11f*sn(tim*21)*look:id==5?.16f*g(tim,.846f,.051f):id==4?.11f*look:0;
 Local skull(s,pose({0,height+9*sn(17*tim+id),86*bow+33},tilt,.167f+.257f*bow-.145f*look+nod,.09f*sn(id*17)*look+nod*.64f));
 Frame scaleFace=scale({},1.49f);
 scaleFace.x*=id==5?1.147f:id==4?.889f:id==6?1.04f:1;
 scaleFace.y*=id==5?.95f:id==4?1.083f:id==6?.916f:1;
 Local enlarged(s,scaleFace);
 Player p{s};
 p.light=true;p.wide=man?.6f*sn(id*13)+.44f:-.24f;p.age=man?1.27f:.41f;p.makeup=man?0:1;
 p.smile=.21f+.59f*look;p.pout=.31f*bow;p.blink=.99f*g(front,baseX+322,76);p.arch=.175f+.36f*look;p.aside=.21f*bow;
 p.gaze={260*(look-.35f),-245*bow-130,620};
 p.skin=mix(heather,rgb(0x5d4779),noise(id,26));p.flush=rgb(0x8e4a88);p.iris=ink;p.rouge=rgb(0x982757);p.sclera=warm;
 if(id==4){
    p.age=.74f;p.bridge=1.29f;p.leanness=1.24f;p.wide=-.49f;p.open=.84f+.21f*look;
    p.smile=.07f+.51f*S(.82f,.948f,tim);p.pout=.64f*look-.54f*S(.858f,.96f,tim);
    p.aside=.37f*look;p.arch=.57f*look;p.skin=rgb(0x9578a0);p.iris=rgb(0x1f5947);
    p.blink=.98f*g(tim,.852f,.019f);
 }
 if(id==5){
    p.brow=heather;p.age=2.27f;p.bridge=1.43f;p.wide=1.29f;p.open=.72f+.21f*bow;
    p.frown=.65f-.55f*look;p.smile=.79f*S(.75f,.964f,tim);p.aside=.49f*bow;
    p.skin=rgb(0x816080);p.gaze={223*look-120,-174*bow,608};
    p.blink=.968f*g(tim,.806f,.018f);
 }
 if(id==6){
    p.age=.12f;p.bridge=.69f;p.wide=.6f;p.open=1.43f-.21f*look;p.arch=.12f;
    p.smile=.23f+.81f*look;p.laugh=.52f*look*(.71f+.61f*sn(tim*31));
    p.skin=rgb(0x7567a5);p.iris=rgb(0x18375c);p.rouge=ruby;
    p.gaze={102+134*sn(tim*12),-28-154*bow,601};
 }
 p.head();
 if(id==4){
   s.egg(p.front(39,-24,1),{2.1f,2.1f,1.6f},ink,HAIR,11,7);
 }
 if(id==5)for(float d:{-1.f,1.f}){
   trace(s,{d*14,21,69},{d*29,41,68},{d*58,16,57},{d*60,8,41},5.4f,1,warm,HAIR,18,2.9f);
   trace(s,{0,-38,74},{d*34,-30,76},{d*64,-69,79},{d*74,-27,57},6.4f,.7f,warm,HAIR,19,6.3f);
 }
 if(id==6)for(float d:{-1.f,1.f})for(int j=0;j<9;j++){
   float x=d*(23+noise(j,32)*27),y=-13-noise(j,13)*13;
   s.egg(p.front(x,y,.81f),{1.31f,1.29f,1.3f},ink,HAIR,8,5);
 }
 headdress(s,id,look);
 loft(s,{{-178,61,55,0,-31},{-135,47,41,0,-22},{-102,34,31,0,-18},{-75,39,35,0,-12},{-36,42,39,0,-11}},p.skin,FACE,27);
}
void palace(Stage&s){
 block(s,{0,-26,0},{14400,52,10030},ink,GROUND,12);
 block(s,{0,1303,-1194},{13800,3000,50},ink,WALL);
 for(int i=-7;i<8;i++){
  int x=i*694;
  block(s,{float(x),1200,-1000},{91,2400,230},violet,ARCH);
  block(s,{float(x),1200,-880},{19,2400,12},brass,GOLD);
  for(float d:{-1.f,1.f}){
    spindle(s,{x+d*35,250,-879},{x+d*35,2140,-879},13,13,heather,ARCH,9);
    plank(s,{float(x),1960,-994},{x+d*345,1526,-994},16,15,brass,GOLD);
    plank(s,{float(x),1790,-994},{x+d*345,1356,-994},7,15,brass,GOLD);
    plank(s,{float(x),730,-994},{x+d*345,1164,-994},9,15,brass,GOLD);
   }
   s.egg({x+347,1438,-989},{31,49,28},warm,LAMP,12,8);
   for(int k=0;k<5;k++){
    float x0=x+347,theta=.21f*(k-2);
    plank(s,{x0,1429,-1018},{x0+722*sn(theta),1438+722*cs(theta),-1018},11,12,heather,ARCH);
   }
   for(int k=0;k<3;k++)s.tube(27,6,ARCH,heather,[&](float u){return V(x+347+312*cs(pi*u),522+301*sn(pi*u)+401*k,-988);},6);
 }
 block(s,{0,2120,-900},{11000,120,310},blue,WALL);
 block(s,{0,2260,0},{11000,111,3100},violet,WALL);
 for(int j=0;j<4;j++){
  float z=-640+j*619;
  block(s,{0,2161,z},{12000,75,186},ink,ARCH);
  block(s,{0,2125,z+92},{12000,21,19},brass,GOLD);
  for(int i=-27;i<=27;i++)s.egg({i*179.f,2110,z},{36,39,36},warm,LAMP,10,6);
 }
 for(int j=-5;j<=5;j++){
  float x=1268*j+268;
  spindle(s,{x,0,-11},{x,770,-11},19,11,brass,GOLD,12);
  spindle(s,{x,0,-11},{x,50,-11},143,34,brass,GOLD,17);
  s.egg({x,807,-11},{41,43,41},brass,GOLD,13,9);
  trace(s,{x,779,-11},{x+313,516,50},{x+955,516,50},{x+1268,779,-11},27,27,peri,SILK);
 }
}
void carpet(Stage&s,float f,float r){
 float c=(f+3220)/2;
 block(s,{c-3220,6,1025},{2*c,12,1900},red,PAINT);
 for(float d:{-1.f,1.f}){
   block(s,{c-3220,13,1025+d*879},{2*c,3,19},brass,GOLD);
   block(s,{c-3220,13,1025+d*909},{2*c,3,8},brass,GOLD);
 }
 float rot=-2*(237-r)/7.1f;
 V origin={f,r+11,1025};
 Local cylinder(s,pose(origin,0,0,rot));
 spindle(s,{0,0,-950},{0,0,950},r,r,red,PAINT,80);
 for(float d:{-1.f,1.f}){
   for(float u:{879.f,909.f})spindle(s,{0,0,u*d-8},{0,0,u*d+8},r+2,r+2,brass,GOLD,76);
   spindle(s,{0,0,949*d},{0,0,d*963},r,r,ruby,LEATHER,70);
   spindle(s,{0,0,962*d},{0,0,d*970},r*.28f,r*.28f,brass,GOLD,40);
   spindle(s,{0,0,968*d},{0,0,d*972},r*.21f,r*.21f,ink,LEATHER,40);
   s.tube(180,6,SILK,red,[&](float u){float a=6.3f*tau*u;return V(cs(a),sn(a))*r*(.98f-.69f*u)+Z*964*d;},3.f);
 }
}
float reflected(V p,V n,float edge){
 // Projected area quadrature with two depth samples across the width.
 float result=0;
 float dx=(edge+3220)/8;
 for(int i=0;i<8;i++){
   V d={-3220+(i+.5f)*dx-p.x,12-p.y,550-p.z};
   for(int k=0;k<2;k++){
    float q=dot(d,d)+42000;
    result+=pos(dot(n,d))*pos(-d.y)/(q*q);
    d.z+=950;
   }
 }
 return result*dx*950;
}
void run(Stage&s){
 float t=s.t,q=S(0,1,t),f=-2350+5350*(.13f*t+.87f*S(-.116f,.987f,t));
 float r=sqrtf(237*237-(f+2350)*7.1f);
 float push=S(.366f,1,t);
 V eye={-510+2390*q,1290+198*q,4410-2600*push};
 V aim={-1050+2420*q,835+578*push,0};
 s.cam=View(s.W,s.H,eye,aim,.99f+.23f*push);
 palace(s);
 for(int i=0;i<7;i++)if(abs(-2110+i*637-aim.x)<3110)guest(s,i,f);
 carpet(s,f,r);
 s.develop([&](Surface a,int x,int y){
  V n=a.n,p=a.p,c=a.c;
  float l=dot(unit(V(-.4f,.87f,.24f)),n),h=dot(unit(V(.33f,.75f,-.52f)),n);
  float rimLight=S(.09f,.019f,dot(a.view,n)),grazing=S(.46f,.67f,h);
  if(a.mat==LAMP)return warm*1.4f;
  if(a.mat==GROUND){
    float stripe=min(pd(p.x/502),pd(p.z/593));
    V c=mix(ink,peri,.29f+.27f*S(.008f,.004f,stripe));
    float gx=pd((p.x+2110)/637)*637;
    c*=1-.74f*g(gx,0,220)*g(p.z,-254,212)-.48f*g(pd((p.x-268)/1268)*1268,0,153)*g(p.z,-11,154);
    c+=red*.29f*g(p.x,f,2.9f*r)*S(0,557,p.x-f);
    return c;
  }
  if(a.mat==WALL||a.mat==ARCH)return c*(.53f+.34f*S(-.3f,.49f,l));
  if(a.mat==GOLD){
    float spec=pd(1.8f*(n.x+.53f*n.z-.22f*n.y));
    return mix(rgb(0x8f484d),warm,.49f*S(-.68f,.48f,l)+.52f*S(.19f,.037f,spec));
  }
  if(a.mat==PAINT||p.z>66&&p.y<512){
    V v=c*(.68f+.36f*S(-.29f,.83f,l)) + V(36,16,4)*S(.73f,.93f,l);
    if(p.y<16&&(p.z>168&&p.z<310||p.z>1740&&p.z<1882)){
     float u=pd(p.x/168),m=abs(abs(p.z-1025)-787)/157;
     v=mix(v,brass,.68f*S(.042f,.011f,abs(u+m-.39f)));
    }
    return v*(1+.049f*sn(.39f*(p.x+p.z))+.084f*n2(.018f*p.x,.092f*p.z));
  }
  if(a.mat==GLINT||a.mat==GEM)return a.c*(.84f+.51f*S(-.12f,.39f,l));
  if(a.mat==EYE)return a.c;
  float amount=a.mat==FACE?1.f:a.mat==CLOTH?.33f:a.mat==LASH?.13f:a.mat==HAIR?.33f:a.mat==LEATHER?.32f:.82f;
  float bounce=s.control?0:reflected(p,n,f)*(.096f+1.18f*S(.32f,-.49f,n.y));
  float intensity=.52f*S(.105f,.161f,bounce)+.31f*S(.28f,.32f,bounce)+.17f*S(.473f,.49f,bounce);
  V key=c*(.66f+.33f*S(-.26f,.16f,l)+.25f*S(.5f,.61f,l));
  key+=V(29,17,31)*grazing;
  V hot=mix(rgb(0xcd073d),rgb(0xff6233),S(.14f,.57f,bounce));
  V end=mix(key,hot,amount*intensity)+red*(.27f*amount*intensity);
  if(a.mat==LIPS)end=mix(end,ruby,.7f);
  if(a.mat==CLOTH||a.mat==SILK){
   float rake=n2(a.u*.099f+1.7f*sn(.044f*a.v),a.v*.021f);
   end*=1+.062f*rake+.033f*sn(a.u*2.05f);
  }
  if(a.mat==PETAL)end*=.89f+.18f*sn((a.u-.39f*abs(a.v-.5f))*243);
  return mix(end,ink,rim(s,x,y,2,.015f)*.37f)+warm*(rimLight*.18f);
 });
 auto blur=s.blur(s.color,max(2,s.w/150),2);
 for(int i=0;i<int(s.color.size());i++)s.color[i]+=blur[i]*.066f+warm*.16f*S(87,194,luma(blur[i]));
 tooth(s,4,1.72f,.147f);
}
}
