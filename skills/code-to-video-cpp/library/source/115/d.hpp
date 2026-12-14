#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyD {
struct Tailor:Film{
 V velvet=rgb(0x82132a),jade=rgb(0x225459),night=rgb(0x1d2135),gold=rgb(0xf6b64f),pale=rgb(0xffe0ad),rust=rgb(0xb8431d),umber=rgb(0x51262c),peach=rgb(0xee9260);
 float snore,reach,alarm,pride,stroke,pay,fill,lo,hi;
 Frame little,big;
 V grab,feed,source,sink;
 vector<V> fibre;
 vector<float> arcLength;
 static constexpr float stock=6624;
 Tailor(Stage&s):Film(s){
    snore=sn(.141f*t)+.18f*sn(.282f*t);
    alarm=g(t,69,6);
    pride=S(109,139,t);
    reach=window(0,10,95,123,t);
    // A stolen beat when the giant opens one eye.
    float flow=t-12.f*(S(63,76,t)-S(50,92,t));
    float lean=window(0,9,13,23,t);
    stroke=cs((flow-9)*.234f);
    little=pose({194-21*reach,0,67},-.26f+.21f*pride,.035f,.147f*reach+.054f*stroke-.12f*pride+.163f*lean);
    big=pose({-263,0,-61},.13f,.015f*snore,-.057f);
    float r=S(9,118,flow);
    pay=plain?0:sat(r+.024f*sn((flow-9)*.234f)*sn(pi*r));
    // Keep the hand endpoints in the same pose in both versions.
    V a=big(181,225-166*r,89);
    grab=mix(little(-108,172,42),a+V(36+39*(1-stroke),43+26*sn(flow*.234f),26),reach);
    feed=little(52-25*reach,123+47*r+17*stroke,101);
    V pinch=garment(true,.676f,.95f,0).p+V(6,3,7);
    if(t<11.f)grab=mix(V(29,186,65),pinch,reach);
    else grab=mix(pinch,grab,S(11,24,t));
    strand();
 }
 // Both jackets share this meridian parameter, with a different circumference and drop.
 Point garment(bool donor,float u,float v,float amount)const{
    float a=(u-.5f)*tau;
    float fluct=.132f*sn(5*a+v*5)+.046f*sn(v*11+a*6);
    float count=donor?24:36;
    float az=a+.11f*sn(v*pi)+.054f*sn(3*a+v*4);
    float weight=pile(donor,v,amount);
    float pulse=.5f+.5f*cs(a*count+fluct*6);
    float ridge=powf(pulse,.47f);
    V w;
    if(donor)w=basis(v,{{211,175},{225,179},{217,165},{216,168},{222,161},{209,144},{174,129},{109,88}});
    else w=basis(v,{{62,51},{57,47},{47,39},{47,34},{51,41},{61,44},{58,40},{32,23}});
    float inflation=donor?15.f:36.f;
    float raised=weight*(inflation+(donor?22.f:13.f)*ridge)*(.54f+.46f*sn(pi*v));
    float width=w.x+raised+(donor?4*snore:1.3f*sn(.23f*t));
    float depth=w.y+raised+(donor?5*snore:1.7f*sn(.23f*t));
    float y=donor?(-26+276*v):(81+184*v);
    float fold=(donor?9:4)*sn(8*a+6*v)*sn(v*pi);
    V p((width+fold)*sn(az),y,(depth+fold)*cs(az));
    V plainWeave=donor?jade:V(74,59,56);
    V warm=mix(V(120,40,13),V(232,116,37),.31f+.68f*ridge);
    V c=mix(plainWeave,warm,weight);
    c*=.87f+.13f*sn(pi*v)+.043f*sn(v*27+a*5);
    return Point((donor?big:little)(p),c,u*count,v*(donor?276:184));
 }
 static float pile(bool donor,float v,float amount){
    float support=donor?1-amount:amount;
    float radius=min(.054f,min(support,1-support));
    if(radius<.00001f)return support>.5f?1:0;
    return S(support+radius,support-radius,v);
 }
 void strand(){
    source=garment(true,.676f,clamp(1-pay,.164f,.95f),pay).p;
    fill=pay;
    for(int pass=0;pass<4;pass++){
    fibre.clear();arcLength.clear();
    sink=garment(false,.497f,clamp(fill,.055f,.948f),fill).p;
    V b=feed+V(-26,-61+16*stroke,24),c=grab+V(21,22,85);
    auto point=[&](float q){
      if(q<.29f){
        float k=S(12,64,len(grab-source));
        return cubic(source,source+V(26,-18,18)*k,grab+V(-37,-14,21)*k,grab,q/.29f);
      }
      if(q<.79f)return cubic(grab,c,feed+V(-129,-91-34*stroke,45),feed,(q-.29f)/.50f);
      return cubic(feed,b,sink+V(41,11,36),sink,(q-.79f)/.21f);
    };
    for(int i=0;i<=120;i++){
      V p=point(i/120.f);
      fibre.push_back(p);arcLength.push_back(i?arcLength.back()+len(p-fibre[i-1]):0);
    }
    float length=arcLength.back();
    hi=min(length,stock*pay);
    lo=min(hi,length*S(106,121,t));
    fill=plain?0:sat(pay-(hi-lo)/stock);
    }
 }
 void corduroy(){
   if(plain||hi-lo<1)return;
   auto sample=[&](float u){
      float d=mix(lo,hi,u);
      int j=std::clamp(int(std::lower_bound(arcLength.begin(),arcLength.end(),d)-arcLength.begin()),1,120);
      return mix(fibre[j-1],fibre[j],lin(arcLength[j-1],arcLength[j],d));
   };
   s.tube(150,18,THREAD,rust,sample,8.3f);
   for(int j=0;j<4;j++){
      s.tube(290,7,THREAD,j%2?gold:amber(),[&](float u){
        Frame f=alignY(sample(u),sample(min(1.f,u+.002f))-sample(max(0.f,u-.002f)),Z);
        float a=(u*(hi-lo)+lo-stock*pay)*.22f+j*pi*.5f;
        return f(7.8f*cs(a),0,7.8f*sn(a));
      },1.8f);
   }
 }
 V amber()const{return V(176,61,13);}
 void cloth(bool donor){
   float f=donor?pay:fill;
   int count=donor?24:36;
   s.grid(count*10,49,VELVET,[&](float u,float v){return garment(donor,u,v,f);},true);
   // Tufts follow their own rib. They stop at the moving bound edge of the pile.
   for(int i=0;i<(donor?3440:2390);i++){
     float u=noise(i,33),v=noise(i,11);
     float present=pile(donor,v,f);
     if(present<.1f)continue;
     Point q=garment(donor,u,v,f);
     V radial=(donor?big:little).dir(V(sn((u-.5f)*tau),0,cs((u-.5f)*tau)));
     V side=unit(cross(radial,Y));
     V a=q.p,b=a+(radial*1.9f-Y*2.9f+side*randpm(i)*1.6f)*present;
     quad(a-side*.8f,a+side*.8f,b+side*.09f,b-side*.09f,q.c*.96f,THREAD);
   }
   for(int i=0;i<5;i++){
     V p=garment(donor,.468f,.135f+.154f*i,f).p;
     V out=(donor?big:little).z;
     float r=donor?10.6f:5.6f;
     rod(p,p+out*5,r,umber,STEEL,18);
     bead(p+out*7,r*.72f,gold,METAL,12);
   }
   for(float v:{.04f,.942f}){
      s.tube(count*8,8,SILK,umber,[&](float u){return garment(donor,u,v,f).p;},donor?5.3f:3.f);
   }
 }
 void giant(){
   cloth(true);
   Frame h=big.child(pose(V(-19,355+6*snore+12*alarm,31),.64f-.09f*alarm,.31f+.056f*snore-.11f*alarm,-.24f+.051f*snore));
   {Local l(s,big);
      pole(Y*207,Y*315,81,69,peach,FACE,23);
      for(int i=0;i<4;i++){
        ring({0,232+i*9.f,0},X,Z*.77f,139-i*13+18*(1-pay),15,i%2?V(89,26,39):velvet,CLOTH,71,12);
      }
      // The supporting arm rests along the upholstery.
      V a(-171,169,-18),b(-221,-31,49);
      limb(a,b,76,69,jade,CLOTH,.17f,26);
   }
   Local l(s,scaled(h,1.41f));
   Player pl{s,{}, {},{124,-58,371}};
   pl.wide=.89f;pl.age=.94f;pl.makeup=0;pl.light=false;
   pl.skin=rgb(0xde8b57);pl.rouge=rgb(0x9b3234);pl.brow=umber;
   pl.blink=1-.38f*alarm;pl.arch=.23f*alarm;
   pl.laugh=.23f+.21f*snore;pl.pout=.32f+.21f*snore;pl.breath=.19f+.19f*snore;
   pl.head();
   for(int d:{-1,1}){
      for(int j=0;j<8;j++){
         V col=mix(umber,V(151,83,57),noise(j,d));
         float h=j*2.3f;
         cord({0,-35-h,72},{31.f*d,-28-h,89},{59.f*d,-71-h,65},{79.f*d,-25-h,46},8,2,col,HAIR,22,9);
      }
      for(int j=0;j<6;j++){
         V p(63*d,24+j*6,-19);
         cord(p,p+V(19*d,17,4),{84.f*d,-9.f+j*6,13},{69.f*d,-21.f+j*6,19},12,5,umber,HAIR);
      }
   }
   egg({0,67,-11},{95,62,90},velvet,CLOTH,42,19);
   for(int i=0;i<6;i++){
     V c=i==2?gold:mix(V(110,29,46),red(),noise(i));
     ring({0,42+i*6.f,-6},X,Z,86+4*sn(i*.7f),6,c,i==2?METAL:CLOTH,65,9);
   }
   cord({0,84,-21},{78,196,-63},{123,117,-95},{92,83,-83},58,4,velvet,CLOTH,31,19);
   bead({92,76,-83},17,gold,METAL);
 }
 V red(){return V(164,38,40);}
 void coatArm(V a,V b,V c,int side){
    V fabric=mix(V(74,59,56),rust,fill);
    float r=16+11*fill;
    bead(a,r,fabric,CLOTH,17);
    limb(a,b,r,r*.87f,fabric,CLOTH,.19f);
    bead(b,r*.88f,fabric,CLOTH);
    limb(b,c,r*.83f,10,fabric,CLOTH,.18f);
    V w=unit(c-b);
    for(int j=0;j<5;j++){
       Frame f=alignY(mix(a,b,.16f+.14f*j),b-a);
       ring(f.p,f.x,f.z,r*1.01f,1.4f+fill*2.7f,mix(fabric,amber(),fill),THREAD,22,7);
    }
    rod(c-w*13,c-w*24,15+6*fill,night,STEEL);
    rod(c-w*23,c-w*27,16+6*fill,gold,METAL);
    // The closing fingers cross the front of the braid, with the thumb behind it.
    egg(c-Z*8,{15,17,13},umber,STEEL,18,12);
    for(int j=-1;j<=2;j++){
       V p=c+Y*(j*7-3);
       cord(p+V(8*side,0,-7),p+V(17*side,0,21),p+V(-11*side,1,19),p+V(-9*side,1,4),4.9f,3.1f,umber,STEEL,9,7);
    }
    cord(c+V(-8*side,-8,-13),c+V(-21*side,0,-6),c+V(-17*side,7,4),c+V(-6*side,12,9),6,5,umber,STEEL,9,7);
 }
 void thief(){
    cloth(false);
    for(int d:{-1,1}){
      V hip=little(d*27,103,-3);
      V boot(176+58*d,20,65+d*11);
      V knee=ik(hip,boot,V(.13f*d,0,1),54,48);
      limb(hip,knee,20,17,night,CLOTH);limb(knee,boot,17,12,night,CLOTH);
      bead(knee,18,night,CLOTH);
      {Local l(s,pose(boot,-.55f+.65f*d));
        egg({0,-5,12},{21,16,36},umber,STEEL,25,15);
        egg({0,6,0},{16,18,18},umber,STEEL);
        rod(Y*11,Y*19,19,ink(),STEEL);
        box({0,11,19},{21,11,6},gold,METAL);
      }
      V a=little(d*(45+fill*32),227,5);
      V p=d<0?grab:feed;
      V b=ik(a,p,d<0?V(-.64f,-.52f,-1.52f):V(.81f,-.68f,.31f),82,88);
      coatArm(a,b,p,d);
    }
    {Local l(s,little);
      rod(Y*241,Y*304,27,peach,FACE);
      for(int i=0;i<4;i++)ring(Y*(254+i*5),X,Z*.87f,38-2*i+6*fill,6,i==2?gold:velvet,i==2?METAL:CLOTH);
    }
    V head=little(0,311+6*pride-7*alarm,4);
    Frame h=pose(head,-.83f+.76f*pride-.19f*alarm,.31f-.73f*alarm-.16f*pride,-.11f+.28f*pride);
    {Local l(s,scaled(h,.627f));
      Player pl{s,{}, {},h.inverse(mix(mix(grab,V(-286,379,0),alarm),V(413,329,466),pride))};
      pl.makeup=.06f;pl.age=.28f;pl.wide=-.13f;pl.light=true;pl.brow=night;
      pl.iris=rgb(0x178b6a);pl.rouge=V(151,36,42);
      pl.smile=.48f+.53f*pride-.91f*alarm;pl.arch=.79f*alarm+.43f*pride;pl.blink=g(t,17,2)+g(t,81,2)+.39f*pride;
      pl.pout=.76f*alarm;pl.aside=.38f*sn(t*.13f);
      pl.head();
      for(int d:{-1,1}){
        cord({0,-38,78},{21.f*d,-29,87},{44.f*d,-62,67},{54.f*d,-41,56},5,1,night,HAIR,21,7);
        egg({d*66.f,17,-7},{12,27,33},night,HAIR);
        cord({d*54.f,11,46},{d*69.f,12,28},{d*69.f,12,14},{d*80.f,13,-8},4,2,night,CLOTH);
      }
      egg({-4,57,-19},{96,62,99},night,CLOTH,33,17);
      pole({0,53,-8},{0,113,-9},84,78,night,CLOTH,37);
      pole({0,42,-4},{0,53,-4},117,107,night,CLOTH,51);
      rod({0,50,-8},{0,73,-8},87,velvet,CLOTH,41);
      rod({0,52,-8},{0,57,-8},88,gold,METAL,41);
      block({48,62,61},V(9,12),V(-10,9),Z*8,gold,METAL);
    }
 }
 V ink(){return V(16,12,33);}
 void sleeper(){
   box({0,-42,-152},{2010,83,1066},rgb(0x4a2730),FLOOR);
   box({0,286,-460},{2110,962,55},rgb(0x172c49),WALL);
   for(int i=-4;i<=4;i++){
     V p(i*214,130,-381);
     box(p,{215,248,74},V(74,31,39),ARCH);
     for(int j=-2;j<=2;j++){
       V q=p+X*(j*39)+Z*34;
       egg(q,{23,123,34},velvet,CLOTH,14,14);
       for(int i=0;i<4;i++)bead(q+V(0,-81+i*54,37),5,gold,METAL,8);
     }
     box(p+Y*127,{224,23,102},umber,ARCH);
   }
   for(int j=-2;j<=3;j++){
     V p(j*323,435,-411);
     box(p,{258,277,13},rgb(0x295078),WINDOW);
     for(int d:{-1,1}){
        box(p+X*138*d+Z*9,{17,303,21},bronze(),METAL);
        box(p+Y*146*d+Z*9,{288,14,21},gold,METAL);
     }
     for(int i=0;i<32;i++){
        V q=p+V(frac(noise(i,j)-t*.005f)*235-119,noise(j,i)*188-84,9);
        float r=2+4*noise(i,19);
        egg(q,{r*1.7f,r,r},mix(V(33,77,133),V(250,149,64),noise(i,j,4)),WINDOW,7,5);
     }
     box(p+Z*12,{7,279,9},bronze(),METAL);
   }
   for(float x:{-537.f,56.f,442.f}){
     V p(x,449,-268);
     rod(p,p+Y*161,2.8f,bronze(),METAL);
     pole(p-Y*24,p+Y*47,55,21,V(316,157,51),WINDOW,26);
     ring(p-Y*17,X,Z,53,5,gold,METAL);
     egg(p-Y*25,{20,23,21},V(397,249,117),WINDOW);
   }
 }
 V bronze(){return V(130,74,42);}
 V shade(Surface a,int x,int y){
   V p=a.p,n=a.n;
   if(a.mat==WINDOW||a.mat==GLINT)return a.c;
   if(a.mat==VELVET||a.mat==THREAD||a.mat==CLOTH){
      float u=a.mat==VELVET?a.u*17:a.u;
      float fil=fb(u*.49f,a.v*.18f)+.7f*fb(u*1.68f,a.v*.37f);
      a.c*=1+.123f*fil+.044f*sn(2.1f*a.v+fil);
   }
   V c=light(a,V(.36f,.28f,.38f),V(1.05f,.71f,.43f),V(.24f,.36f,.62f),V(1.25f,.72f,.31f),2.4f);
   if(a.mat==VELVET||a.mat==THREAD){
      float rim=sq(1-pos(dot(n,a.view)));
      c+=V(104,69,29)*rim*pos(n.y+.31f);
      c+=a.c*.16f*pos(n.z);
   }
   if(a.mat==FLOOR){
      c*=.7f+.29f*sn(p.z*.053f)+.12f*fb(p.x*.43f,p.z*.14f);
      c+=V(28,18,21)*S(.41f,.481f,tile(p.x/52));
   }
   if(a.mat==FACE)c+=a.c*.19f;
   if(a.mat==EYE)c=c*.68f+a.c*.36f;
   if(p.z<-234)c=c*.6f+V(1,2,11);
   return c*contact(x,y,11);
 }
 void print(){
   s.cam=View(s.W,s.H,{60+156*pride,262,1253-121*pride},{-51+102*pride,242-23*pride,0},1.281f);
   s.shadows(1118,{115,704,786},{-18,177,0},1.04f);
   sleeper();giant();thief();corduroy();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V){return V(23,12,38);});
   soft(1456-105*pride,1624-92*pride,.0047f,.95f);
   finish(.22f,.019f,.3f,2.9f);
 }
};
inline void run(Stage&s){Tailor(s).print();}
}
