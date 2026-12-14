#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyD {
struct Harvest: Film {
 V gold=rgb(0xd89542),coal=rgb(0x241936),jade=rgb(0x07505d),coat=rgb(0x148f99),boot=rgb(0x772b29);
 V drain={258,0,42};
 float sweep,pour,blade,flow,ember;
 vector<V> mirror;
 Harvest(Stage&s):Film(s){
   sweep=S(5,97,t);pour=S(72,127,t);flow=plain?0:pour;
   blade=-379+525*sweep-61*S(113,143,t);
   ember=plain?0:S(79,106,t);
 }
 // Render the entire skyline in reflected space once, then pull this optical image with material coordinates.
 void city(){
    Frame reverse={O,X,-Y,Z};
    {Local l(s,reverse);
     for(int j=0;j<2;j++)for(int i=-9;i<=9;i++){
       V p(i*158+61*j,0,-486-j*361);
       float r=41+36*noise(i,j),h=128+187*noise(i,j,1)+j*161;
       V c=j?V(127,46,85):V(47,27,66);
       box(p,{161,h*1.42f,110},c,WALL);
       pole(p,p+Y*h,r*.96f,r*.91f,c,WALL,18);
       for(int k=0;k<4;k++){
         rod(p+Y*(h-42+12*k),p+Y*(h-37+12*k),r*(1+k*.027f),k%2?c:V(201,83,39),WALL);
       }
       for(int k=0;k<7;k++){
         V v=xz(k*pi/7+.23f),a=p+v*r*.96f+Y*(h-46);
         float length=h*.24f;
         rod(a-Y*length,a,6,noise(i,j,k)>.38f?V(327,149,64):V(32,19,53),WINDOW,6);
       }
       profile(p+Y*h,p+Y*(h+r*1.77f),[&](float u){
         float w=r*(.83f*sqrt(pos(1-sq(u)))+.22f*sn(u*tau)-.23f*u);
         return V(pos(w),pos(w));
       },c,WALL,28,19);
       rod(p+Y*(h+r*1.21f),p+Y*(h+r*1.88f),2.8f,c,WALL,6);
       bead(p+Y*(h+r*1.62f),7,c,WALL,8);
     }
     for(int i=-8;i<=8;i++){
       V p(i*147,0,-390);
       box(p+Y*118,{148,24,42},coal,WALL);
       rod(p,p+Y*113,21,coal,WALL,12);
       arc(p+V(74,49),X,Y,66,11,0,pi,coal,WALL,22,7);
       for(int k=0;k<7;k++)bead(p+V(k*21,116,24),2.2f,V(301,138,36),WINDOW,6);
     }
    }
    auto backlight=[&](V r){
       V p=s.cam.f.p+r*((-986-s.cam.f.p.z)/r.z);
       float h=-p.y;
       V c=palette(h/1540.f,{V(255,84,54),V(328,131,56),V(254,67,60),V(154,26,76),V(57,20,74),V(21,14,53)});
       float d=len(V(p.x+9,p.y+709));
       return c+V(26,33,32)*fbm(.002f*p.x+.002f*t,.036f*h)+V(233,161,58)*bell(d*.0036f)+V(291,287,198)*S(174,169,d);
    };
    expose([&](Surface a,int,int){
       if(a.mat==WINDOW)return a.c;
       float rim=pos(dot(a.n,V(.48f,-.72f,-.55f)));
       return a.c*(.76f+.22f*pos(a.n.x))+V(98,44,13)*rim+V(47,8,13)*bell((a.p.x-29)*.004f);
    },backlight);
    mirror=std::move(s.color);s.tri.clear();s.verts.clear();
 }
 V reflection(V p){
    V v=s.cam.screen(p)*.5f;
    float u=clamp(v.x-.5f,0.f,s.w-1.001f),w=clamp(v.y-.5f,0.f,s.h-1.001f);
    int i=int(u)+int(w)*s.w;u=frac(u);w=frac(w);
    return mix(mix(mirror[i],mirror[i+1],u),mix(mirror[i+s.w],mirror[i+s.w+1],u),w);
 }
 void pool(){
   // Use a material mesh. The gathered width becomes a train of pleats whose height grows with the swept length.
   s.grid(316,143,WATER,[&](float u,float v){
      float x=-1010+2040*u,z=-265+530*v;
      float span=1.f;
      float slip=plain?0:S(-426,-285,blade)*span;
      float edge=blade+121;
      float amount=lin(-1010,edge,x);
      float b=x<edge?mix(x,blade+7+114*amount,slip):x;
      float q=window(-663,-552,edge-13,edge,x)*slip;
      float a=.072f*x+.031f*z+1.29f*sn(.032f*z+t*.12f)-t*.127f;
      float fold=q*(24+54*sweep)*(.7f+.3f*cs(.026f*z+t*.15f))*(.61f+.39f*cs(a));
      V p(b+q*8*sn(a),1.6f+fold,z+11*q*sn(a+t*.12f));
      float drainTime=S(0,1,sat((flow-.13f*sat(len(p-drain)/525)) * 1.17f));
      V delta=p-drain;
      p=drain+yaw(delta,drainTime*drainTime*(4.32f+.003f*delta.z))*(1-drainTime);
      p.y-=59*p4(drainTime);
      p.y+=q*68*sn(drainTime*pi)+.64f*sn(z*.17f+x*.011f-t*.14f);
      return Point(p,V(q,drainTime,cosf(a)),x,z);
   });
   if(plain)return;
   // Flung crests detach at the moving edge, then break into shorter arcs over the drain.
   for(int j=0;j<408;j++){
      float birth=21+noise(j)*91;
      float age=t-birth;
      if(age<0||age>15)continue;
      float w=S(0,2,age)*S(15,8,age);
      float a=(birth-73)/38;
      V p;
      if(a<=0){
        p=V(-366+525*S(5,97,birth)+111*noise(17,j),31,randpm(j,3)*241);
        p+=V(8+5*randpm(j),9+4*noise(j,54),randpm(j,7)*6)*age-Y*.88f*age*age;
      }else{
        float angle=randpm(j,8)*pi;
        p=drain+xz(angle+age*.106f)*(19+92*noise(j,39)-age*4)+Y*(13+age*(7+5*noise(j,31))-.69f*age*age);
      }
      V c=mix(V(381,114,21),V(418,296,83),noise(j,63));
      float size=w*(1.3f+3*noise(j,8));
      if(size>.15f&&p.y>1)egg(p,{size,size*(1+.95f*noise(j,11)),size},c,WINDOW,9,6,pose({},0,0,.57f*randpm(j)));
   }
 }
 void sewer(V p,float r,float burn){
   Local l(s,pose(p));
   V hot=mix(V(14,9,22),V(408,169,32),burn);
   pole(O,Y*4,r,r,hot,WINDOW,56);
   for(float k:{.88f,1.f,1.16f})ring(Y*6,X,Z,r*k,r*.047f,gold,METAL,56,7);
   for(int i=0;i<28;i++){
     float a=i*tau/28;
     V n=xz(a),v=cross(Y,n);
     V b=n*r*(i%2?.47f:.29f);
     beam(b+Y*9,n*r*.88f+Y*9,r*.053f,7,coal,STEEL,Y);
     beam(n*r*1.01f+Y*5,n*r*1.15f+Y*5,r*.079f,7,gold,METAL,Y);
     if(i%2)bead(n*r*1.075f+Y*9,r*.043f,gold,METAL,8);
     if(burn>.003f){
       V c=hot*(burn*(.72f+.28f*sn(3*a+t*.2f)));
       rod(b+v*r*.028f+Y*9,n*r*.88f+v*r*.028f+Y*9,1.3f,c,WINDOW,5);
     }
   }
   for(float k:{.21f,.34f,.54f,.72f})ring(Y*9,X,Z,r*k,r*.026f,coal,STEEL,44,6);
   bead(Y*6,r*.141f,hot,WINDOW);
 }
 void stones(){
   s.grid(26,18,FLOOR,rgb(0x223748),4000,2600,[&](float u,float v){return V(-2000+u*4000,0,-1300+2600*v);});
   for(int i=-10;i<=9;i++){
      V p(i*148,0,-589);
      box(p+Y*54,{144,108,82},jade,ARCH);
      box(p+Y*111,{149,15,86},coal,ARCH);
      for(float h:{13.f,88.f,119.f})box(p+Y*h,{150,6,93},gold,METAL);
      for(int k=0;k<3;k++){
        V a=p+V(k*47-47,49,45);
        block(a,V(19,19,0),V(-19,19,0),Z*7,gold*.61f,METAL);
        block(a+Z*8,V(15,15,0),V(-15,15,0),Z*4,jade,ARCH);
        bead(a+Z*13,7,gold,METAL);
      }
      if(i%2)continue;
      for(int k=0;k<4;k++){
        V a=p+V(k*73-112,121,0);
        pole(a,a+Y*113,16,11,jade,ARCH,10);
        rod(a+Y*7,a+Y*17,19,gold,METAL,10);
      }
      box(p+Y*242,{297,23,56},gold,METAL);
   }
   sewer(drain,79,ember);
   for(int j:{-1,1}){
     for(int i=-3;i<4;i++){
       V p(i*193,0,j*322);
       sewer(p,39,plain?0:S(94+abs(i-1)*5,114+abs(i-1)*5,t));
     }
     for(float a:{263.f,271.f,374.f,393.f}){
        box({0,3,j*a},{2460,4,5},gold,METAL);
     }
     for(int i=-17;i<=17;i++){
       V p(48*i,2,j*385);
       block(p,V(12,0,6),Y*2,V(12,0,-6),gold,METAL);
     }
   }
 }
 void cleaner(){
   float ease=S(109,132,t),step=4*sweep;
   V p(blade,10,0);
   V f=V(-.51f,.85f,-.23f)+V(.34f,.05f,.08f)*ease;
   V end=p+f*419;
   box(p,{13,19,514},coal,STEEL);
   box(p+Y*9,{21,8,508},gold,METAL);
   for(int i=-5;i<=5;i++)bead(p+V(0,16,i*47),3.8f,gold,METAL);
   rod(p,end,7,boot,CLOTH,18);
   rod(p,p+f*48,12,gold,METAL);
   rod(p+f*332,end,9,jade,CLOTH);
   for(int d:{-1,1})rod(p+Z*d*119+Y*10,p+f*97,4,gold,METAL);
   float lean=.35f+.27f*sweep-.57f*ease;
   V waist(-582+491*sweep,157+9*abs(sn(step*pi)),-87);
   Frame spine=pose(waist,1.09f,lean);
   for(int d:{-1,1}){
      V hip=waist+Z*d*21;
      float move=d==1?S(0,1,step)+S(2,3,step):S(1,2,step)+S(3,4,step);
      float lift=pos(sn(step*pi)*d);
      V heel(-583+(d==1?-57:57)+246*move,19+40*lift,-87+d*33);
      V knee=ik(hip,heel,X,91,96);
      limb(hip,knee,31,23,jade,CLOTH,.2f);
      limb(knee,heel,22,13,coat,CLOTH,.33f);
      bead(knee,23,jade,CLOTH);
      {Local l(s,pose(heel,0,0,-.43f*lift));
        egg({14,-7,0},{38,12,18},boot,STEEL,22,14);
        egg({0,7,0},{17,23,17},boot,STEEL);
        ring(Y*22,X,Z,16,4,gold,METAL);
        cord({30,-9,0},{56,-10,0},{58,6,0},{48,6,0},9,1,boot,STEEL);
      }
   }
   {Local l(s,spine);
     profile(-Y*38,Y*126,[&](float u){
       return basis(u,{{62,54},{53,43},{42,41},{41,46},{51,45},{53,35},{18,17}});
     },coat,CLOTH,42,29);
     for(int i=0;i<7;i++){
       float y=i*4;ring(Y*y,X,Z,47-i*.42f,3.4f,i==0||i==6?gold:boot,i==0||i==6?METAL:CLOTH);
     }
     rod(Y*114,Y*143,22,boot,FACE);
     ring(Y*112,X,Z,31,9,boot,CLOTH);
     for(int i=0;i<10;i++)bead({0,101-i*7.f,43},4.8f,gold,METAL);
   }
   for(int d:{-1,1}){
      V a=spine(-45*d,98,5),hand=mix(p,end,d>0?.52f:.78f);
      V elbow=ik(a,hand,V(-1,-.71f,d*.39f),87,86);
      limb(a,elbow,25,18,jade,CLOTH,.14f);
      limb(elbow,hand,21,11,coat,CLOTH);
      bead(elbow,20,coat,CLOTH);
      V dir=unit(elbow-hand);
      rod(hand+dir*17,hand+dir*36,18,boot,CLOTH);
      for(float u:{17.f,30.f,36.f})rod(hand+dir*u,hand+dir*(u+3),19,gold,METAL);
      egg(hand,{15,18,13},rgb(0xbc6338),FACE);
      for(int i=0;i<4;i++)egg(hand+V(9,9-i*6,4),{8,4.6f,10},rgb(0xe48f53),FACE,10,7);
   }
   Frame skull=pose(spine(0,157,13),.72f,.43f-.39f*ease,-.11f);
   {Local l(s,scaled(skull,.43f));
     Player a{s,{}, {},{133,-142,261}};
     a.skin=rgb(0xc56942);a.makeup=0;a.age=.87f;a.light=true;a.wide=.84f;a.smile=ease;a.blink=g(t,69,2)+g(t,113,2);a.arch=ease;a.head();
     for(int d:{-1,1}){
       cord({0,-36,81},{d*41.f,-24,85},{d*53.f,-69,72},{d*73.f,-31,44},11,1,coal,HAIR);
     }
     egg({-8,59,-24},{97,84,101},rgb(0xdd3f21),CLOTH,36,22);
     for(int i=0;i<9;i++){
       Local turban(s,pose({-4,27+i*9.f,-13},0,-.12f+.17f*sn(i*.69f),i%2?.18f:-.27f));
       ring({},X,Z,83+16*sn(i*.38f),14,i%2?rgb(0xf65c22):rgb(0xca2922),CLOTH,44,13);
       if(i%2)ring(Y*7,X,Z,93+16*sn(i*.38f),2.7f,gold,METAL);
     }
     egg({0,63,109},{19,25,11},gold,METAL);bead({0,63,119},12,coat,GEM);
   }
 }
 V surface(Surface a,int x,int y){
    V p=a.p,n=a.n;
    float d=len(p-drain);
    if(a.mat==WINDOW)return a.c;
    if(a.mat==WATER){
       float q=a.c.x,r=a.c.y;
       float w=fb(a.u*.024f,a.v*.32f+t*.068f)+.38f*fb(a.u*.06f,a.v*.67f);
       V origin(a.u+w*(5.f+21*q),0,a.v+w*(11.f+14*q)+q*a.c.z*22);
       V color=reflection(origin);
       float brightness=.84f+.12f*w+.13f*q;
       float shadow=s.visibility(p,4.1f);
       V c=color*((.46f+.54f*shadow)*brightness);
       c+=V(103,54,7)*q*(.6f+.39f*sn(a.u*.18f+t*.26f));
       c+=V(305,139,42)*p4(1-pos(dot(a.view,n)))*q+V(247,118,17)*r+V(143,81,13)*p4(a.c.z)*q;
       c+=V(34,11,29)*bell(d*.004f);
       return c;
    }
    if(a.mat==FLOOR){
       float u=(p.x+p.z)/147,v=(p.x-p.z)/147;
       float k=max(tile(u),tile(v));
       float wave=fb(u*14,v*9)+.46f*fb(u*7,v*131);
       V c=mix(V(22,34,51),V(56,89,109),noise(int(floorf(u)),int(floorf(v))))*(1+.12f*wave);
       c+=V(76,47,19)*S(.459f,.487f,k);
       c*=1-.56f*S(.484f,.497f,k);
       c+=V(81,29,15)*S(154,-30,abs(p.x-blade))*S(310,0,abs(p.z));
       c+=V(232,85,7)*ember*bell(d/184);
       c+=V(184,65,12)*bell((abs(p.z)-322)/70)*(plain?0:S(100,133,t));
       return c*(.4f+.6f*s.visibility(p,3.f))*contact(x,y,12);
    }
    V value=light(a,V(.37f,.28f,.39f),V(1.06f,.75f,.51f),V(.26f,.45f,.53f),V(1.51f,.64f,.19f),2.2f);
    value+=a.c*V(.41f,.17f,.088f)*pos(-n.y);
    value+=V(149,83,27)*ember*bell(d/90);
    value+=V(119,43,11)*S(95,131,t)*(plain?0:1)*bell((abs(p.z)-322)/34);
    if(a.mat==METAL)value*=.65f;
    return value*contact(x,y,12);
 }
 void print(){
   float cam=S(0,143,t);
   s.cam=View(s.W,s.H,{118+162*cam,711+127*cam,1095-172*cam},{-69+146*cam,114,0},.986f);
   city();
   s.shadows(1190,{-659,863,-377},{-116,37,0},.87f);
   pool();stones();cleaner();
   expose([&](Surface a,int x,int y){return surface(a,x,y);},[](V){return V(48,37,62);});
   finish(.197f,.019f,.28f,2.7f);
 }
};
inline void run(Stage&s){Harvest(s).print();}
}
