#pragma once
#include "tools.hpp"
namespace studyA {
// A shadow becomes a train of jointed basalt prisms, then drops back through the lock.
struct Gate:Film{
 V brass=rgb(0xefab51),gold=rgb(0xffd06d),dark=rgb(0x22212d),copper=rgb(0x934632),jade=rgb(0x235763);
 V C={182,177,0},K={-86,56,1250},axis,small;
 float mag=4.3f,theta,part,raise,open;
 Gate(Stage& s):Film(s){
   raise=S(0,36,t);
   theta=cue(t,{{0,-.31},{23,-.06},{36,0},{48,-.086},{58,.03},{82,1.46},{89,1.34},{95,1.37},{110,1.37},{143,.39}});
   V lamp=mix(C,K,mag/(mag-1));
   small=K+V(-34,-64,0)*(1-raise)+V(-82,-116,0)*S(100,137,t);
   axis=lamp+(small-lamp)*mag;
   axis.z=0;
   open=S(94,143,t);part=415*open+6*S(89,93,t);
 }
 float cut(V q){
   float x=q.x,y=q.y;
   float r=len(V(x+212,y));
   float d=abs(r-98)-24;
   if(x<-121){
     float a=atan2f(y,x+212);
     d=min(d,abs(r-70-16*cs(a*6))-12);
   }
   auto slab=[&](float a,float b,float w,float h){d=min(d,max(abs(x-a)-w,abs(y-b)-h));};
   slab(107,0,211,29);
   for(float a:{-99.f,-49.f,168.f,299.f})slab(a,0,14,43);
   slab(242,-43,72,38);slab(189,-92,21,40);slab(246,-76,16,36);slab(298,-93,20,42);
   return d;
 }
 void insignia(){
   V bow(-212,0);
   ring(bow,X,Y,98,22,brass,METAL,64,16);
   for(float r:{81.f,114.f})ring(bow+Z*13,X,Y,r,4,gold,METAL,60);
   s.tube(96,9,METAL,gold,[&](float u){return bow+xy(u*tau)*(70+17*cs(6*tau*u))+Z*5;},9.f);
   for(int i=0;i<18;i++){
     V p=bow+xy(i*tau/18)*98+Z*21;
     bead(p,8,copper,METAL);bead(p+Z*4,6,i%3==0?rgb(0xff292c):gold,i%3?METAL:GEM);
   }
   rod(X*-114,X*320,26,brass,METAL,28);
   for(float a:{-106.f,-86.f,-54.f,155.f,174.f,304.f,319.f}){
     rod(X*(a-6),X*(a+6),35,brass,METAL,24);ring(X*a,Y,Z,37,5,gold,METAL);
   }
   for(int i=0;i<4;i++){
    s.tube(48,8,METAL,i%2?gold:copper,[&](float u){float a=u*12+i*pi/2;return V(-45+195*u,26*cs(a),26*sn(a));},4.f);
   }
   box({243,-43,0},{149,53,41},brass,METAL);
   for(int i=0;i<3;i++){
     float x=190+i*54,h=i==1?52:78;
     box({x,-56-h*.5f,0},{39,h,39},brass,METAL);
     box({x,-51-h*.5f,20},{25,h,5},copper,METAL);
     box({x,-51-h*.5f,23},{18,h-8,4},gold,METAL);
     bead({x,-40,23},8,gold,METAL);
   }
   // Sculpt the kid glove around the left rim. The lining and knuckles follow the wrist.
   V velvet=rgb(0xaf1434),scarlet=rgb(0xea3844),shade=rgb(0x65182f);
   Frame wrist=pose(bow+V(-85,-30,-10),0,.04f,-theta*.54f-.23f);
   Local tip(s,wrist);
   V palm(-109,-99,-28);
   egg(palm,{94,100,44},velvet,VELVET,36,20,pose({},-.17f,.17f,-.43f));
   V lower(-757,-1080,4),w(-156,-171,-30);
   profile(lower,w,[&](float u){return V(198-u*134,184-131*u);},jade,CLOTH,40);
   Frame cuff=alignY(w,w-lower);
   for(int i=0;i<30;i++){
     auto curve=[&](float u){float r=66+134*u,a=i*tau/30+.36f*sn(u*4);return cuff(r*cs(a),-1038*u,(r-8)*sn(a));};
     s.tube(19,6,i%4?CLOTH:METAL,i%4?jade*1.5f:brass,curve,i%4?3.f:2.f);
   }
   {Local l(s,cuff);
     pole(-Y*123,Y*-5,102,82,shade,VELVET,36);
     for(int i=0;i<20;i++){
       V v=xz(i*tau/20);rod(v*102-Y*124,v*84-Y*3,3,i%2?brass:scarlet,i%2?METAL:VELVET);
     }
     for(float d:{-115.f,-106.f,-34.f,-8.f,1.f})ring(Y*d,X,Z,82-d*.16f,6,brass,METAL);
   }
   for(int i=0;i<4;i++){
     float u=i/3.f;
     V a(-144+u*98,-65-u*55,-29-27*u);
     V b(-56+u*92,51-u*107,-58-31*u);
     V d(-3+u*36,14-u*107,-31-u*40);
     cord(a,a+Y*46,b-X*43,b,21,16,velvet,VELVET,14,13);
     cord(b,b+X*19,d+Y*29,d,16,15,scarlet,VELVET,12,13);
     bead(d,15,scarlet,VELVET,16);
   }
   // Thumb in front with an embossed seam and articulated base.
   V a(-107,-114,5),d(0,-11,38);
   cord(a,{-86,-72,51},{-30,-54,44},d,39,22,velvet,VELVET,22,22);
   egg(d,{23,30,21},scarlet,VELVET,24,16,pose({},0,.06f,-.55f));
   cord(a+Z*34,{-86,-72,87},{-25,-48,70},d+V(6,9,18),2,1.4f,copper,METAL,24);
   ring({-39,-54,41},V(.72f,-.69f,0),Z,30,4,brass,METAL,24);
   egg({-49,-45,71},{15,13,9},brass,METAL);bead({-49,-45,78},9,rgb(0x28cabc),GEM);
 }
 void relief(){
    if(plain||t<15||t>106)return;
    Local anchor(s,pose(axis,0,0,theta));
    float side=11,dx=side*1.7320508f;
    for(int j=-10;j<=9;j++)for(int i=-18;i<=18;i++){
       V p((i+(j&1)*.5f)*dx,j*1.5f*side);
       float dist=cut(p);
       if(dist>1)continue;
       float r=noise(i,j),q=noise(i,j,63),root=p.x*.027f;
       float wake=S(24+root+r*7,51+root,t)*S(102+root*.3f,86+root*.4f+r*3,t);
       if(wake<.006f)continue;
       float h=wake*(127+76*r+36*cs(p.x*.035f+t*.052f))-4;
       if(h<1)continue;
       V col=mix(V(18,20,34),V(38,51,61),q);
       float radius=side*.973f;V top=p+Z*h+V(-h*.145f,h*.025f);
       for(int k=0;k<6;k++){
          V a=xy(k*tau/6+pi/6)*radius,b=xy((k+1)*tau/6+pi/6)*radius;
          V u=top+a,v=top+b;
          quad(p+a,p+b,v,u,col*(.81f+1.56f*noise(i,j,k)),ROCK);
          quad(u,v,top+b*.76f+Z*3,top+a*.76f+Z*3,(k==2||k==1)?V(165,107,61):col*1.2f,ROCK);
          quad(top+Z*3,top+a*.76f+Z*3,top+b*.76f+Z*3,top+b*.4f+Z*3,col,ROCK);
       }
       if(r>.86f&&wake>.52f){
         float dt=pos(t-42-root-r*11);V chip=top+V(q-.4f,.78f,1)*dt*3-Y*(.09f*dt*dt);
         float w=S(.52f,1,wake)*S(48,26,dt)*5;
         if(w>0){Local l(s,pose(chip,dt*.13f,dt*.17f,q*6));box({},V(1.2f,1.8f,.9f)*w,col,ROCK);}
       }
    }
 }
 void tower(V p,float r,float h,V c,bool far=false){
   Local l(s,pose(p));
   int n=far?10:16;
   pole(-Y*850,Y*h,r*1.26f,r*.89f,c,ARCH,n);
   for(int i=0;i<n/2;i++){
     V d=xz(pi*(i+.5f)/(n/2));
     if(!far){
       beam(d*r*1.18f-Y*480,d*r+Y*h,9,13,c*1.25f,ARCH,d);
       for(int k=0;k<4;k++){
          V a=d*(r*(1.01f+.02f*k))+Y*(h-75-81*k);
          beam(a,a+Y*42,11,12,dark,ARCH,d);
          if(noise(i,k)>.5f)beam(a+3*Y+d*7,a+32*Y+d*7,4,2,V(299,174,55),WINDOW,d);
       }
     }
     block(d*r*1.01f+Y*(h+16),d*.21f*r,Y*(r*.28f),cross(d,Y)*r*.12f,c*1.12f,ARCH);
   }
   for(int i=0;i<3;i++)pole(Y*(h-19*i),Y*(h-19*i+10),r*(1.16f-.07f*i),r*(1.16f-.07f*i),i==1?brass:c*1.1f,i==1?METAL:ARCH,n);
   pole(Y*h,Y*(h+r*2.4f),r*.84f,r*.037f,c*1.16f,ARCH,n);
   for(int i=0;i<4;i++)ring(Y*(h+(.1f+.43f*i)*r),X,Z,r*(.87f-.15f*i),r*.047f,brass,METAL,n,5);
   float top=h+2.4f*r;
   rod(Y*top,Y*(top+80),2.2f,brass,METAL,6);
   bead(Y*(top+8),8,brass,METAL);
   s.grid(18,4,CLOTH,rgb(0xc92828),54,24,[&](float u,float v){
     return V(-u*r*1.52f,top+76-r*.48f*v*(1-u*.93f)-15*u+sn(9*u+t*.15f)*9*u,u*28*cs(t*.176f+u*6+v));});
 }
 void portal(){
   for(int side:{-1,1}){
     Local half(s,pose(C+X*part*side));
     V stone=rgb(0x725a50);
     box({side*770.f,-199,-152},{1538,1128,98},dark,ARCH);
     for(int k=0;k<5;k++){
        box({side*444.f,-430.f-21*k,91.f+k*29},{888,20,65},stone*(.67f+.05f*k),ARCH);
        box({side*444.f,-423.f-21*k,124.f+k*29},{888,3,5},copper,METAL);
     }
     for(int j=-6;j<6;j++)for(int i=0;i<9;i++){
        V p(side*(i*109+54.5f),j*74,-87+7*randpm(i,j));
        if(len(p)<272)continue;
        box(p,{106,71,56},stone*(.74f+.4f*noise(i,j)),ARCH);
        box(p+Z*28,{94,59,6},stone*(.74f+.5f*noise(i,j)),ARCH);
     }
     for(int i=0;i<11;i++){
        V p((46+94*i)*side,410,-93);
        box(p,{64,95,138},stone,ARCH);box(p+Y*48,{75,9,148},brass,METAL);
     }
     tower({side*576.f,-150,-90},108,411,rgb(0x454450));
     tower({side*860.f,-170,36},155,337,jade*.68f);
     float a=side==1?-pi*.5f:pi*.5f,b=a+pi;
     band(-Z*36,X,Y,212,423,71,a,b,rgb(0xe3ae69),TILE,96);
     band(-Z*6,X,Y,398,120,78,a,b,rgb(0x3a252a),ARCH,80);
     for(int i=0;i<40;i++){
       float j=a+i*pi/40,k=j+pi/40;V u=xy((j+k)*.5f),v=cross(Z,u);
       band(Z*32,X,Y,403,104,34,j+.0015f,k-.0015f,(i&1?jade:jade*.76f),ARCH,4);
       beam(u*375+Z*52,u*431+Z*52,i%5?5:13,9,brass,METAL);
       bead(u*434+Z*55,i%5?6:11,i%5?copper:gold,METAL);
       if(i%5==2){
         block(u*403+Z*61,(u+v)*12,(u-v)*12,Z*7,gold,METAL);
         bead(u*403+Z*72,10,dark,GEM);
       }
       V k0=xy(j+.003f);
       beam(k0*318+Z*5,k0*353+Z*5,5,8,copper,METAL);
     }
     for(float r:{329.f,337.f,353.f,361.f,446.f,458.f})arc(Z*(r<340?8:r==361?59:41),X,Y,r,r==353?18:6,a,b,brass,METAL,96,10);
     for(float r:{286.f,294.f,313.f})arc(Z*1,X,Y,r,2.1f,a,b,copper,METAL,96,6);
     for(int j=0;j<=1;j++)for(int k=0;k<9;k++){
        float y=(j?1.f:-1.f)*(273+35*k);
        V q=V(side*(24.f+k*5),y,0);
        if(abs(y)>350)continue;
        box(q,{12,12,8},copper,METAL);
     }
     for(int i:{-1,1}){
       float pull=S(81,98,t);V p={side*(582.f+214*pull),i*216.f,105};
       box(p,{382,31,39},dark,ARCH);
       for(int l=0;l<20;l++)box(p+X*(l*18-170),{11,51,43},brass*(.28f+.72f*pull),ARCH);
       for(int k=0;k<3;k++)box({side*(501.f+k*85),i*216.f,137},{35,82,30},copper,METAL);
     }
   }
 }
 void vista(){
    // Swifts returning through the gap, staggered in depth and flap phase.
    for(int i=0;i<18;i++){
      float age=t-97-noise(i,57)*22;
      float flap=sn(age*.52f+i*5);
      V p(200+randpm(i,66)*142+age*(i%3?-4:4),91+noise(i,3)*179+age*4,-1340+age*35+noise(i,5)*200);
      Local f(s,scaled(pose(p,i%3?-.34f:.41f,-.14f,randpm(i,61)*.28f),.65f+noise(i)*.51f));
      V bird=rgb(0x1b2130);
      egg({},{4,4,15},bird,INK,9,5);
      pole({0,0,16},{0,0,24},2.2f,.25f,brass,INK,6);
      for(int d:{-1,1}){
        s.grid(12,4,INK,bird,21,12,[&](float u,float v){
          return V(d*u*34,28*(u*flap+.17f*sn(pi*u))+3*sn(pi*v)*(1-u),7*sn(pi*u)-16*u*u+(v-.5f)*(14*(1-u*u)));
        });
        beam({0,0,-8},{d*6.f,2,-25},3,1,bird,INK,Y);
      }
    }
    for(int i=-10;i<=10;i++)for(int j=0;j<2;j++){
       V p(194+i*157.f+41*j,-456,-1176-1161.f*j);
       float h=535+noise(i,j)*307+103*j-abs(i)*24;
       tower(p,36+64*noise(i,j,1),h,j?rgb(0xae7474):rgb(0x334963),true);
    }
    for(int side:{-1,1}){
       tower({side*326.f+158,-397,-771},119,603,rgb(0x795054),true);
    }
    for(int i=0;i<3;i++){
       V p={100,-146-i*66.f,-795.f+211*i};
       box(p,{1970,28,45},dark,ARCH);
       for(int j=-9;j<10;j++)arc(p+V(j*205.f,-112,0),X,Y,104,13,0,pi,dark,ARCH,18,5);
    }
 }
 V shade(Surface a,int x,int y){
    V p=a.p,n=a.n;
    if(a.mat==INK)return a.c+V(80,32,21)*S(0,-1150,p.z);
    if(a.mat==WINDOW)return a.c;
    V q=roll(p-axis,-theta);q.z=0;
    float d=abs(p.z)<120&&t<106?cut(q):9999;
    float shadow=S(7,-3,d)*S(105,93,t);
    float st=.08f*fb(a.u*.31f,a.v*.31f)+.053f*fb((p.x+p.z)*.062f,p.y*.062f);
    bool hero=p.z>530,rock=a.mat==ROCK;
    if(rock||a.mat==ARCH||a.mat==TILE){
       st+=.09f*fb(p.x*.012f,p.y*.03f)+.075f*fb(p.x*.13f+p.z,p.y*.6f);
       a.c*=1+st;
    }
    if(a.mat==TILE){
       float r=len(V(p.x-C.x-copysignf(part,p.x-C.x),p.y-C.y));
       float phi=atan2f(p.y-C.y,p.x-C.x-copysignf(part,p.x-C.x));
       a.c*=1-.28f*S(.42f,.5f,tile(r*.045f))-.26f*S(.472f,.499f,tile(phi*11.459155f))*S(55,242,r);
       a.c+=V(27,22,8)*bell((r-178)*.009f)+V(23,11,5)*fb(p.x*.017f,p.y*.019f);
    }
    if(a.mat==VELVET)a.c*=1+.045f*sn(a.u*1.6f)+.038f*sn(a.v*2);
    V l=light(a,V(.24f,.23f,.36f),V(1.02f,.73f,.44f),V(.23f,.36f,.45f),V(1.6f,.87f,.36f),3.1f);
    if(a.mat==GEM)l+=V(14,29,16);
    if(hero)l+=a.c*V(.37f,.18f,.09f)+V(31,8,4)*p4(1-dot(n,a.view));
    if(!rock&&!hero&&p.z>-300){
       float hot=bell(len(p-C)*.00224f);
       l+=a.c*V(.35f,.24f,.03f)*hot;
       l=mix(l,l*.11f+V(19,11,19),shadow*.94f);
       l+=V(70,38,13)*open*S(370,0,abs(p.x-C.x)-part)*(.5f+.5f*abs(n.x));
    }
    if(rock)l=l*V(.49f,.59f,.73f)+V(22,26,41)*p4(1-dot(n,a.view));
    l*=contact(x,y,18);
    if(p.z<-351){
      float haze=S(-420,-2620,p.z);
      l=mix(l*V(.72f,.68f,.84f),V(255,145,115),.23f+.64f*haze);
      l+=V(83,53,22)*bell((p.y+112)*.0045f);
    }
    return l;
 }
 void print(){
    s.cam=View(s.W,s.H,{282-178*t/143,91+75*open,2165-225*open},{-7+135*open,146+38*raise,0},1.156f);
    s.shadows(1320,{-1103,1140,1680},{65,112,40},1.21f);
    portal();relief();
    vista();
    {Local hand(s,scaled(pose(small,0,0,theta),1/mag));insignia();}
    auto sky=[&](V r){
       V p=s.cam.f.p+r*((-2130-s.cam.f.p.z)/r.z);
       float h=p.y;
       V c=palette((h+326)/1510,{V(255,164,82),V(255,211,126),V(255,133,91),V(142,80,115),V(57,70,120)});
       float d=len(V(p.x-270,p.y-517));
       return c+V(37,42,32)*fbm(p.x*.0024f+t*.002f,p.y*.019f)+V(115,93,53)*bell(d*.0025f)+V(430,394,255)*S(168,165,d);
    };
    expose([&](Surface a,int x,int y){return shade(a,x,y);},sky);
    soft(2420,4120,.0021f,.52f);
    finish(.224f,.021f,.31f,2.6f);
 }
};
inline void run(Stage&s){Gate(s).print();}
}
