#pragma once
#include "tools.hpp"
namespace studyA {
struct Tiger: Film {
 V ebony=rgb(0x291922),orange=rgb(0xf5831e),mango=rgb(0xffb52d),cream=rgb(0xffe6b6),snow=rgb(0xf8e4bf),teal=rgb(0x15594f),leaf=rgb(0x76a544),bark=rgb(0x9c6134);
 V root;float travel,phase,turn;
 Tiger(Stage&s):Film(s){
   travel=817*S(-5,124,t);
   phase=travel/161;
   turn=S(97,132,t);
   root={-499+travel,152+5*cs(phase*2*tau)-9*turn,5*sn(tau*phase)};
 }
 float bleach(float x)const{return plain?0:S(-27,47,x);}
 V tuft(float u){return V(cs(tau*u),sn(tau*u),0);}
 V shape(float x)const{
   float v=(x+175)/356.f;
   V q=basis(v,{{3,8,8},{54,66,9},{71,86,6},{76,82,0},{62,69,6},{63,68,5},{74,86,3},{82,94,8},{74,77,16},{46,56,17},{8,7,14}});
   q.x*=1-.17f*bell((root.x+x)/46);
   q.y*=1+.036f*sn(t*.15f+x*.024f);
   q.z+=5*sn(x*.021f+phase*tau);
   return q;
 }
 V coat(float x,float a,float gap=0){
   V q=shape(x);
   return root+V(x,(q.y+gap)*cs(a)+q.z,(q.x+gap)*sn(a));
 }
 V trunk(int d,float y,float a,float gap=0)const{
   float radius=(d>0?51:62)+9*sn(.011f*y+1)+8*bell(y/53)+3*sn(.014f*y+8*a)+2*sn(.02f*y+17*a);
   return V(d>0?-27+18*sn(y*.012f):24-18*cs(y*.009f),y,d>0?135:-134)+xz(a)*(radius+gap);
 }
 V migration(int id,int d,float u,float w,float time,V p){
    float crawl=S(-4,117,time-24*abs(u-.53f));
    float climb=S(17,320,time);
    float y=59+24*id+10*w+49*climb+(67+33*sn(id*1.96f))*(1-u)+11*sn(u*6+id*.61f);
    float a=(d>0?1.76f:1.47f)+(.93f+.28f*sn(id))*(u*2-1)+.29f*sn(u*5+id*.53f);
    return trunk(d,mix(p.y,y,crawl),mix(d>0?-1.37f:1.57f,a,crawl),3+9*sn(pi*crawl));
 }
 void stripe(int j,int d,bool branch){
   float x=-134+27*j+(d<0?4:0);
   float owner=d>0?-23.f:22.f;
   float time=plain?-1000:root.x+x-owner;
   float shift=.37f*sn(j*2.f);
   float end=2.11f+.48f*sn(j*5.f);
   auto mark=[&](float u,float v){
      float sgn=u*2-1;
      float phase=branch?.46f+.54f*v:v;
      float a=(-.03f+phase*end)*d;
      float w=(9+3*noise(j))*powf(pos(1-v),.45f)*(branch?.57f:1.f);
      float b=5*sn(8*phase+2*j)+10*sn(3*phase+3*j)+shift*phase;
      if(branch)b+=23*v;
      float local=x+sgn*w+b;
      V p=coat(local,a,1.8f);
      float pull=S(-26,72,time-32*abs(phase-.58f)-9*sgn);
      // The first contact stays snagged. Upper and lower edges follow later.
      V dest=migration(j,d,phase,sgn*w/10+(branch?v*1.17f:0),time,p);
      V r=mix(p,dest,pull)+Y*(19*sn(pi*pull))+Z*(d*13*sn(pi*pull));
      return Point(r,ebony*(.75f+.24f*noise(j,d)),u*16,v*218);
   };
   s.grid(6,31,STRIPE,mark);
 }
 void torso(){
   s.grid(76,113,SKIN,[&](float u,float v){
      float x=-175+v*356,a=u*tau;
      V p=coat(x,a);
      V base=mix(orange,mango,.28f+.21f*sn(.047f*x));
      base=mix(base,cream,S(-.39f,-.91f,cs(a)));
      return Point(p,mix(base,snow,bleach(p.x)),x,a*77);
   },true);
   for(int j=0;j<11;j++)for(int d:{-1,1}){
     stripe(j,d,false);if(j%3==1)stripe(j,d,true);
   }
   // Project the little guard hairs along the tangent of the flanks.
   for(int k=0;k<2400;k++){
     float x=-137+276*noise(k,33),a=tau*noise(k,36);
     V p=coat(x,a),q=coat(x-9,a,2.1f);
     V v(0,-sn(a),cs(a));
     V c=mix(cs(a)<-.4f?cream:orange,snow,bleach(p.x));
     quad(p-v,p+v,q+.02f*v,q-.02f*v,c,SKIN);
   }
 }
 void leg(int i,int d){
   float u=frac(phase+(d>0?.5f:0)+(i?.72f:0));
   float slide=u<.59f?.295f-u:-.295f-.41f*(u-.59f)/.41f+smooth((u-.59f)/.41f);
   float rise=pos(sn(pi*lin(.59f,1,u)))*S(128,116,t);
   float x=i?-111:109;
   V hip=root+V(x,1,d*41);
   V toe(x+root.x+slide*161,11+43*rise,d*46+7*rise);
   V knee=ik(hip,toe,i?X:-X,78,81);
   V heel=mix(knee,toe,.71f)+V(-8,0,0);
   float transfer=bleach(hip.x);
   V fur=mix(i?mango:orange,snow,transfer);
   profile(hip+Y*19,knee,[&](float u){
      return basis(u,{{34,36},{39,46},{33,39},{23,27},{19,20}});
   },fur,SKIN,27,21,Z);
   bead(knee,20,fur,SKIN,17);
   limb(knee,heel,20,14,fur,SKIN,.09f);
   bead(heel,14.7f,fur,SKIN,16);
   limb(heel,toe,14,18,cream,SKIN,.18f);
   for(int j=0;j<3;j++){
     V p=mix(knee,heel,.05f+j*.22f);
     Frame f=alignY(p,heel-knee);
     float r=19-1.7f*j;
     s.tube(27,7,STRIPE,mix(ebony,snow,transfer),[&](float u){
       return f(r*cs(tau*u),3*sn(tau*u),r*sn(tau*u));},(3.5f-j*.3f)*(1-.9f*transfer));
   }
   Local p(s,pose(toe,0,0,-.27f*rise));
   egg({8,2},{27,17,21},cream,SKIN,19,12);
   for(int j=-1;j<=1;j++)egg({24,-3,j*12.f},{14,12,9},snow,SKIN,13,8);
 }
 void tail(){
   float snag=plain?0:S(88,109,t);
   auto f=[&](float u){
      float v=t*.123f-u*3.3f;
      return cubic(root+V(-146,24,2),root+V(-289,71,9),root+V(-209,175+48*sn(v),81*cs(v)),root+V(-282,169+56*sn(v),77*sn(v+.91f)),u);
   };
   auto w=[](float u){return 13.7f-4*u+2*sn(7*u);};
   s.tube(47,14,SKIN,mix(orange,snow,snag),f,w);
   for(int i=0;i<9;i++){
      float a=.084f+i*.11f,b=a+.061f;
      s.tube(6,14,STRIPE,mix(ebony,snow,snag),[&](float u){return f(mix(a,b,u));},[&](float v){return w(mix(a,b,v))+.97f;});
   }
   bead(f(1),12.2f,mix(ebony,snow,snag),STRIPE);
 }
 void face(){
    float yaw=1.03f+.069f*cs(t*.106f)-1.74f*turn;
    float nod=.11f*sn(t*.157f)+.19f*turn;
    V C=root+V(194-62*turn,64+33*turn+4*sn(phase*tau),23+64*turn);
    float bare=bleach(C.x);
    Frame h=pose(C,yaw,nod,.072f*sn(t*.122f)-.16f*turn);
    V f=mix(orange,snow,bare),line=mix(ebony,rgb(0x9f7651),bare);
    limb(root+V(126,29,7),C,63,57,f,SKIN,.11f,29);
    Local skull(s,h);
    s.grid(53,33,SKIN,[&](float u,float v){
      float a=u*tau,b=(v-.5f)*3.14155f;
      V p((82+12*bell((v-.44f)/.148f))*cs(b)*sn(a),82*sn(b),76*cs(b)*cs(a));
      return Point(p,mix(f,cream,S(-16,-66,p.y)),a*81,b*83);
    },true);
    // Ruffs, complex ear pinnae and whisker pads with a turning, expressive glance.
    float blink=1-.955f*(g(t,24,2)+g(t,100,2)+g(t,127,1.6f));
    for(int d:{-1,1}){
       for(int k=0;k<7;k++){
          V p(62*d,9-k*8,11+k),q((95-2*k)*d,13-14*k,-18+5*k);
          cord(p,p+V(28*d,0,10),q+Y*10,q,17,1,k<2?f:cream,SKIN,12,10);
       }
       Frame ear=pose({d*54.f,58,-11},.28f*d,-.26f,-.38f*d);
       {Local l(s,ear);
         egg({0,9,0},{31,36,16},mix(ebony,cream,bare*.81f),SKIN,28,19);
         egg({0,8,8},{24,29,13},cream,SKIN,26,18);
         egg({0,7,13},{17,23,11},rgb(0xbd695b),SKIN,21,14);
         for(int j=-2;j<=2;j++)cord({j*5.f,-4,21},{j*5.f,2,22},{j*6.f,7,19},{j*6.f,16,18},3,.35f,ivory(),SKIN,6,5);
       }
       V e(35*d,11,62);
       egg(e,{25,22*blink,15},ebony,EYE,28,17);
       egg(e+V(0,.1f,3),{21,18*blink,14},cream,EYE,29,19);
       V glance=e+V(4-11*turn,-1-4*turn,8.3f);
       egg(glance,{13,15*blink,10},rgb(0x5e8b52),GEM,24,16);
       egg(glance+Z*4,{10,13*blink,8},ebony,EYE,20,12);
       bead(glance+V(-3,6,11),3.8f*blink,V(367,346,320),GLINT);
       bead(glance+V(4,-2,11),1.7f*blink,cream,GLINT);
       cord({d*11.f,23+7*turn,71},{d*21.f,43,66},{d*45.f,42+8*turn,60},{d*66.f,25,41},3.1f,6.2f,ivory(),SKIN);
       cord({d*10.f,20+7*turn,74},{d*19.f,37,73},{d*45.f,39+6*turn,69},{d*63.f,23,52},2.5f,4.8f,line,STRIPE);
       for(int j=0;j<3;j++){
         V p(d*54,-4-13*j,52);
         cord(p,p+V(13*d,3,3),p+V(25*d,14,-9),p+V(27*d,17,-29),4.9f,1.6f,line,STRIPE,12,7);
       }
    }
    for(int j=0;j<3;j++){
      s.tube(24,9,STRIPE,line,[&](float u){
         float v=2*u-1,x=(33-6*j)*v,y=42+10*j+6*sq(v);
         float z=76*sqrt(pos(1-sq(x/82)-sq(y/82)));
         return V(x,y,z+2);
      },[&](float u){return 4.9f*powf(pos(sn(pi*u)),.48f);});
    }
    egg({0,-45,60},{39,27,29},cream,SKIN,23,16);
    egg({0,-39,75},{27,10+9*turn,21},ebony,EYE,19,14);
    for(int d:{-1,1}){
       egg({23.f*d,-25,72},{31,24,27},ivory(),SKIN,29,18);
       for(int j=0;j<6;j++)bead({d*(18+7.f*(j%3)),-29+6.f*(j/3),96},1.3f,ebony,SKIN,7);
       for(int j=0;j<5;j++){
          V p(d*(28+4*j),-19-4*j,89);
          cord(p,p+V(19*d,11,21),p+V(47*d,14-2*j,22),p+V((68+j*2)*d,11-3*j,3),.69f,.16f,V(181,149,104),CREAM,17,5);
       }
    }
    egg({0,-10,94},{21,13,12},ebony,SKIN,24,14);
    egg({0,-8,99},{17,9,9},rgb(0x9e4e4a),SKIN);
    for(int d:{-1,1})egg({9.f*d,-12,106},{4,3,4},ebony,SKIN,12,8);
 }
 V ivory(){return V(255,242,212);}
 void frond(V p,V tip,float w,V col,int j){
    V v=tip-p,x=unit(cross(v,Z));
    auto mark=[&](float u,float t){
       float width=w*powf(pos(sn(pi*powf(u,.78f))),.69f)*(1+.06f*sn(27*u));
       float d=2*t-1;
       return p+v*u+x*width*d+Z*width*(.71f-.32f*abs(d))+Y*(13*sn(pi*u)-11*sq(u)+6*sn(.082f*this->t+j)*u);
    };
    s.grid(11,4,CLOTH,[&](float u,float v){return Point(mark(u,v),col,u*95,v*49);});
    if(w>11)s.tube(11,4,CLOTH,col*1.45f,[&](float u){return mark(u,.5f)+Z*2;},1.1f);
 }
 void forest(){
   s.grid(51,36,FLOOR,[&](float u,float v){
      float x=u*2610-1305,z=v*1520-843;
      return Point({x,3*fb(x*.02f,z*.04f)-4,z},V(173,127,57),x,z);
   });
   for(int j=-12;j<=12;j++){
     float x=j*137,y=850,z=-387-362*noise(j,2);
     V p(x,0,z),q=p+V(randpm(j)*134,y,72);
     pole(p,q,34+64*noise(j),31,mix(teal,bark,noise(j,5)),WALL,14);
     for(int i=0;i<5;i++){
       V a=p+Y*i*102;
       cord(a,a+V(66,14,-5),a+V(112,73,0),a+V(184,94,7),12,1,bark,WALL,12,5);
     }
   }
   for(int d:{-1,1}){
     s.grid(94,83,ARCH,[&](float u,float v){
       float y=v*578-14,a=u*tau;
       return Point(trunk(d,y,a),mix(bark,rgb(0xcb8747),.45f+.32f*sn(11*a+.016f*y)),a*59,y);
     },true);
     for(int k=0;k<17;k++){
       float a=k*tau/17+.12f*randpm(k);
       V p=trunk(d,43,a),q=p+xz(a+.35f*randpm(k,4))*(47+noise(k)*76)-Y*46;
       cord(p+Y*(43+35*noise(k,5))-xz(a)*32,p-Y*4,q+Y*8,q,12+9*noise(k,2),1,bark,ARCH,14,9);
     }
   }
   for(int j=0;j<55;j++){
      V p(randpm(j,13)*883,0,(j%3?-226.f:309.f)+randpm(j)*46);
      for(int k=0;k<10;k++){
        float q=(k-4.5f)*.24f;
        V tip=p+V(sn(q)*(62+51*noise(k,j)),cs(q)*(59+94*noise(k,j)),randpm(k,j)*36);
        if(p.z>201)tip.y*=.39f;
        frond(p,tip,12+10*noise(k),mix(leaf,teal,noise(k,j)),j+k);
      }
      if(j%2)for(int i=0;i<5;i++){
        V v=p+V(i*8-23,49+noise(j,i)*39,7);
        rod(p,v,1.29f,leaf,CLOTH,5);
        for(int k=0;k<6;k++)egg(v+xy(k*tau/6)*6,{5,7,3},i%2?mango:V(236,66,44),CLOTH,7,5);
        bead(v+Z*3,3,cream,GEM,7);
      }
   }
 }
 V shade(Surface a,int x,int y){
    V p=a.p;
    if(a.mat==GLINT)return a.c;
    if(a.mat==ARCH){
       float u=a.u+.11f*a.v+5*fb(a.u*.031f,a.v*.022f);
       a.c*=.9f+.22f*fb(u*.22f,a.v*.025f)+.17f*fb(u*.44f,a.v*.091f)+.08f*sn(u*1.73f);
    }
    if(a.mat==SKIN||a.mat==STRIPE){
       float k=fb(a.u*.18f,a.v*.91f)+.36f*fb(a.u*.31f,a.v*.21f);
       a.c*=1+.075f*k;
    }
    if(a.mat==FLOOR)a.c*=.82f+.19f*fb(p.x*.04f,p.z*.07f)+.17f*fb(p.x*.43f,p.z*.21f);
    V c=light(a,V(.47f,.36f,.32f),V(.97f,.86f,.61f),V(.33f,.41f,.43f),V(1.57f,.93f,.29f),2.2f);
    if(a.mat==STRIPE)c=c*.52f+a.c*.26f;
    if(a.mat==SKIN)c*=.84f;
    if(a.mat==FLOOR)c*=1-.64f*bell((p.x-root.x)*.0054f)*bell(p.z/89);
    if(a.mat==EYE)c=c*.48f+a.c*.62f;
    if(a.mat==CLOTH&&p.z>201)c*=.63f;
    if(p.z<-235)c=mix(c*.67f,V(86,161,122),.46f*S(-207,-749,p.z));
    return c*contact(x,y,12);
 }
 void print(){
   float x=root.x*.74f+57-51*turn;
   s.cam=View(s.W,s.H,{x+162+99*turn,223+56*turn,1212-146*turn},{x,193,0},1.228f);
   s.shadows(1190,{root.x+511,992,567},{root.x,106,0},1.14f);
   forest();torso();tail();for(int i=0;i<2;i++)for(int d:{-1,1})leg(i,d);face();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V r){return mix(V(151,186,116),V(54,149,117),S(.06f,.51f,r.y));});
   soft(1333-105*turn,1621-106*turn,.0043f,.89f);
   soft(895,686,.0039f,.83f);
   finish(.156f,.016f,.25f,2.6f);
 }
};
inline void run(Stage&s){Tiger(s).print();}
}
