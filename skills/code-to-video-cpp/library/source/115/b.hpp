#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyB {
struct Motley:Film{
 V blue=rgb(0x05689e),red=rgb(0xe31d38),ivory=rgb(0xffedc1),gold=rgb(0xffbf42),amethyst=rgb(0x381331),ink=rgb(0x161429),skin=rgb(0xf5caa3),green=rgb(0x009788);
 float bend(float f)const{return cue(f,{{0,.08f},{15,-.1f},{23,.011f},{58,1.36f},{69,1.31f},{92,1.39f},{117,.87f},{128,.77f},{143,.93f}});}
 float rise(float f)const{return S(77,101,f);}
 Frame spine(float f)const{
   float a=bend(f);return pose({-153-67*sn(a),205-19*sn(a),0},.15f,-.12f*sn(a),-a);
 }
 Frame judge(float f)const{
   float u=rise(f),w=window(106,113,120,142,f);
   return pose({217+7*sn(f*.167f),-243+274*u+8*sn(f*.21f)-19*g(f,114,4),226},-.57f+.54f*w,-.14f-.37f*w+.35f*g(f,115,4),.08f*sn(f*.245f));
 }
 Motley(Stage&s):Film(s){}
 void theatre(){
    box({0,-47,-366},{1780,94,932},rgb(0x904a39),FLOOR);
    box({0,-241,74},{1770,470,38},rgb(0x291324),ARCH);
    for(int i=0;i<3;i++)box({0,-11.f-13*i,99},{1786,6,13},bronze(),METAL);
    for(int i=-12;i<=12;i++){
       V p(i*54,0,83);
       if(abs(i)<8){
         egg(p,{21,9,16},bronze(),METAL);
         egg(p+Y*9,{8,10,8},V(338,181,46),WINDOW);
       }
       block(p-Y*101,V(25,39),V(-25,39),Z*8,amethyst,ARCH);
    }
    for(int i=-10;i<=10;i++){
       float x=i*87;
       for(int side:{-1,1}){
         s.grid(19,14,VELVET,[&](float u,float v){
            float a=(u*1.14f+i)*4.31f;
            V p(x+95*u,-37+817*v,-684+38*cs(a)+17*sn(a*2)+12*sn(v*3+i));
            return Point(p,(side>0?V(102,13,36):red)*(.41f+.21f*sn(a)),u*111,v*628);
         });
         break;
       }
    }
    for(int side:{-1,1}){
      Frame f=pose({side*681.f,0,-317},-.47f*side);
      Local l(s,f);
      for(int k=0;k<2;k++){
        V q={0,263.f*k+121};
        box(q,{412,79,98},amethyst,ARCH);
        for(float h:{-37.f,28.f,39.f})box(q+V(0,h,56),{412,9,28},gold,METAL);
        arc(q+Y*97,X,Y,169,23,0,pi,gold,METAL,37);
        for(int j=-4;j<=4;j++){
          V p=q+V(j*43,0,58);
          ring(p,X,Y,19,3,bronze(),METAL,19,6);
          bead(p,9,V(285,119,37),WINDOW);
          rod(p+Y*42,p+Y*72,4,gold,METAL,7);
        }
        box(q+V(0,72,58),{414,7,19},gold,METAL);
      }
    }
    for(int i=-2;i<=2;i++){
       V p(i*232,542,-492);
       for(int j=-3;j<=3;j++){
         V a=p+V(j*27,-71+abs(j)*16,31*sn(j));
         rod(p+V(0,178),a,2.2f,bronze(),METAL,6);
         bead(a,12,V(299,161,51),WINDOW);
         pole(a-Y*11,a-Y*48,7,1,gold,METAL,6);
       }
       arc(p,X,Y,123,5,pi,2*pi,gold,METAL,21,6);
    }
    // The pit and two dark varnished cello shoulders.
    for(int i:{-1,1}){
      Local l(s,pose({i*404.f,-171,238},-.11f,.15f,-.21f*i));
      V wood=rgb(0x92341f);
      egg({0,24},{78,91,31},wood,STEEL,34,18);
      egg({0,-59},{99,104,38},wood,STEEL,34,19);
      beam({0,0,11},{0,217,4},29,17,wood,STEEL);
      beam({0,0,25},{0,219,18},19,9,ink,STEEL);
      ring({0,225,5},X,Y,17,7,wood,STEEL,22);
      for(int j=0;j<4;j++){
        V p(5*j-7,172+13*j,16);
        rod(p-X*17,p+X*17,3,ink,STEEL);
        rod({6.f*j-9,-101,41},p,1,gold,METAL,5);
      }
      box({0,-74,36},{52,9,12},ivory,CREAM);
    }
 }
 V bronze(){return V(151,84,37);}
 V width(float u){
   return basis(u,{{23,22},{49,39},{54,43},{39,31},{42,35},{55,46},{69,41},{43,32},{19,19}});
 }
 V suit(float a,float v,float offset=0){
    V w=width(v);return V((w.x+offset)*sn(a),-21+v*192,(w.y+offset)*cs(a));
 }
 V colour(int k){
   switch(k%6){case 0:return blue;case 1:return red;case 2:return gold;case 3:return green;case 4:return amethyst;default:return ivory;}
 }
 // A plate has the curvature of its patch while sewn, then flattens over four frames.
 void plate(int i,int j){
    int id=i+13*j;
    float a=(i+.5f*(j&1))*tau/13,v=(j+.66f)/7;
    bool last=(j==5&&i==0);
    float thresh=.29f+.62f*(1-v)+.31f*noise(i,j);
    // A ripple down the shoulders before the collar reaches the face.
    float upper=S(.55f,1.f,v);
    float loose=last?81.f:24+26*thresh+8*noise(i,j,7)+14*S(-.23f,-.91f,cs(a))-upper*(2+6*noise(i,j,4));
    float age=plain?-1:t-loose;
    Frame fixed=spine(age>0?loose:t);
    V centre=fixed(suit(a,v,3)),out=fixed.dir({sn(a),0,cs(a)});
    V uaxis=fixed.dir({cs(a),0,-sn(a)}),vaxis=fixed.y;
    V col=last?red:colour((i*7+j*5+3)%6);
    float scale=last?1.17f:1.f;
    float f=0;
    if(age>0){
      if(last){
         float land=lin(81,113,t);
         Frame head=judge(t);
         V dest=head(0,72,64);
         V pinned=judge(113)(0,72,64);
         centre=cubic(centre,centre+V(54,66,65),pinned+V(-47,156,-35),pinned,land)+(dest-pinned)*S(105,113,t);
         float turn=S(81,107,t);
         uaxis=unit(mix(uaxis,head.x,turn));vaxis=unit(mix(vaxis,head.y,turn));
         out=unit(cross(uaxis,vaxis));
         float rock=.84f*sn(pi*land)*sn(land*9);
         vaxis=rot(vaxis,uaxis,rock);out=rot(out,uaxis,rock);
      }else{
         float speed=1.8f+5*noise(i,j,3)-upper*(1.6f+1.3f*cs(a));
         // Give the nearest row a clear lane past the downstage arm.
         speed-=S(.07f,.96f,cs(a))*(1.1f+2.1f*upper);
         V velocity=out*1.8f+V(speed,2+1.7f*noise(j,i),9+2*noise(j,i,2));
         centre+=velocity*age-Y*(.416f*age*age);
         V axis=unit(V(randpm(i,j),.71f,randpm(j,i)));
         float angle=age*(.09f+.23f*noise(i,j,1));
         out=rot(out,axis,angle);uaxis=rot(uaxis,axis,angle);vaxis=rot(vaxis,axis,angle);
      }
      f=S(0,4,age);
    }
    if(centre.y<-287)return;
    auto vertex=[&](float u,float h,float z){
       V q=fixed(suit(a+u*.268f*scale,v+h*.151f*scale,3+z));
       return mix(q,centre+uaxis*(u*13.3f*scale)+vaxis*(h*28.5f*scale)+out*z,f);
    };
    s.grid(6,12,TILE,[&](float u,float w){
      float y=w*2-1,x=(2*u-1)*(1-abs(y));
      V c=mix(col,gold,.86f*S(.81f,.99f,abs(y)+abs(x)));
      return Point(vertex(x,y,1.4f),c,x,y);
    });
    for(int k:{-1,1})for(int l:{-1,1}){
       V p=vertex(k,0,1.4f),q=vertex(0,l,1.4f);
       V r=vertex(k,0,-1),w=vertex(0,l,-1);
       quad(p,q,w,r,gold,METAL);
       quad(r,vertex(0,0,-1),w,(w+r)*.5f,mix(col,ivory,.27f),TILE);
    }
    if(last||id%4==1){
       V c=vertex(0,0,2.3f);
       bead(c,last?6:2.7f,gold,METAL,9);
       if(last)bead(c+out*4,4,blue,GEM,9);
    }
 }
 void player(){
   Frame back=spine(t);
   float angle=bend(t);
   V hip=back.p;
   for(int d:{-1,1}){
     V root=hip+X*d*19;
     V foot=V(-162+d*79,16,d*28);
     V knee=ik(root,foot,V(.25f,0,1),102,105);
     profile(root,knee,[&](float u){return basis(u,{{31,34},{39,37},{33,35},{21,24},{16,18}});},d>0?red:blue,SILK,24,17);
     bead(knee,17,ink,CLOTH);
     profile(knee,foot,[&](float u){return basis(u,{{16,16},{18,21},{17,17},{11,12},{10,11}});},ivory,CREAM,22,16);
     for(int j=0;j<6;j++){
        V v=mix(root,knee,.37f);
        V dir=unit(knee-root);
        Frame f=alignY(v,dir);
        ring(v+dir*(j*6),f.x,f.z,38-j*2.1f,1.4f,gold,METAL,19,5);
     }
     Local l(s,pose(foot,.35f-.45f*d));
     egg({8,-4,5},{27,12,27},ink,STEEL,21,11);
     cord({2,-5,7},{30.f*d,-1,34},{38.f*d,12,42},{30.f*d,23,37},11,2,ink,STEEL);
     bead({30.f*d,23,37},6,gold,METAL);
   }
   {Local l(s,back);
      s.grid(52,54,CLOTH,[&](float u,float v){return Point(suit(u*tau,v),ivory,u*349,v*198);},true);
      for(float y:{-8.f,2.f,10.f}){
        float v=(y+21)/192;
        V w=width(v);
        ring(Y*y,X,Z*(w.y/w.x),w.x+2,3.5f,gold,METAL);
      }
      rod(Y*154,Y*205,19,skin,FACE);
      // Ruffled collar is a pleated annulus with three distinct flounces.
      for(int j=0;j<3;j++){
         s.grid(127,5,CREAM,[&](float u,float v){
           float a=tau*u,r=19+(48-j*8)*v;
           return Point(xz(a)*r+Y*(170+j*6+10*v*sn(a*19+j*.5f)-7*v*v),j==1?V(255,195,95):ivory,a*r,v*35);
         },true);
      }
   }
   for(int d:{-1,1}){
     V a=back(d*51,121);
     float f=S(.02f,1.31f,angle),q=window(4,22,30,62,t);
     V dir=mix(V(d*.78f,-.46f+q,0),V(d>0?-1.2f:-.63f,.44f,d*.65f),f);
     V elbow=a+unit(dir)*86;
     V w=elbow+unit(mix(V(.88f*d,.8f*q-.23f,.12f),V(-.96f,.4f,.26f*d),f))*81;
     V c=d>0?blue:red;
     profile(a,elbow,[&](float u){return basis(u,{{23,25},{37,32},{32,29},{25,24},{13,15}});},c,SILK,22,16);
     bead(elbow,14,ink,STEEL);
     limb(elbow,w,15,9,d>0?red:blue,SILK,.22f,19);
     V v=unit(w-elbow);
     pole(w-v*19,w,19,24,ivory,CREAM);
     Frame hand=alignY(w,v);
     Local l(s,hand);
     egg({0,11,0},{12,18,8},ivory,CREAM);
     for(int i=0;i<4;i++){
       float k=i-1.5f;
       cord({k*5,15,0},{k*6,25,0},{k*7,31,0},{k*8,45-abs(k)*5,-5},3.1f,1.8f,ivory,CREAM,9,7);
     }
     cord({-7,10,0},{-16,14,0},{-19,18,3},{-18,25,6},4.5f,2,ivory,CREAM,9,7);
   }
   Frame h=pose(back(0,231,9),.62f+.25f*sn(t*.063f)+.26f*rise(t),.17f+.61f*sn(angle),-.64f*angle);
   {Local l(s,scaled(h,.576f));
     Player a{s,{}, {},h.inverse(V(262,54,66))};
     a.light=true;a.age=.14f;a.skin=ivory;a.brow=ink;a.rouge=red;a.iris=blue;
     a.laugh=.55f+.42f*S(87,117,t);a.smile=S(89,68,t);a.arch=S(74,103,t);a.blink=g(t,25,2)+g(t,63,2)+g(t,106,2);a.head();
     egg({0,56,-20},{85,71,82},ink,HAIR,30,18);
     for(int d:{-1,1}){
       V p(d*44,68,-1),q(d*99,79+24*sn(t*.11f+d),19+d*11);
       cord(p,p+V(56*d,139,0),q+V(39*d,97,31),q,48,6,d>0?red:blue,SILK,27,19);
       rod(q,q-Y*15,3,gold,METAL,7);bead(q-Y*23,15,gold,METAL);
       block({d*47.f,-19,60},V(8,14),V(-8,14),Z*4,red,CLOTH);
     }
     ring({0,47,0},X,Z,81,7,gold,METAL,41,8);
     bead({0,48,77},13,red,GEM);
   }
   for(int j=0;j<7;j++)for(int i=0;i<13;i++)plate(i,j);
 }
 void conductor(){
    Frame h=judge(t);
    V C=h.p;
    V p=C-Y*118;
    profile(p-Y*121,p+Y*71,[](float u){return basis(u,{{65,58},{73,59},{92,71},{97,62},{34,38}});},ink,CLOTH,29,24);
    rod(p+Y*31,C,25,skin,FACE);
    for(int d:{-1,1}){
      egg(p+V(22*d,42,57),{26,18,11},wine(),CLOTH,19,11);
      V a=p+V(d*79,18,3);
      V hand=C+V(d*118,19+41*sn(t*.22f+d),41);
      V elbow=ik(a,hand,V(d*.7f,-1,0),93,94);
      limb(a,elbow,24,19,ink,CLOTH);bead(elbow,19,ink,CLOTH);limb(elbow,hand,19,11,ink,CLOTH);
      V down=unit(elbow-hand);
      rod(hand+down*11,hand+down*21,15,ivory,CREAM);
      egg(hand,{16,21,12},ivory,CREAM);
      for(int i=-2;i<=1;i++)egg(hand+Y*(i*7)+X*8+Z*9,{11,4,7},ivory,CREAM);
      cord(hand-X*11,hand-X*13+Z*11,hand+Y*12+Z*17,hand+X*6+Y*13+Z*11,7,4,ivory,CREAM,9,6);
      if(d<0){
         V v=xy(1.19f+.57f*sn(t*.247f));
         pole(hand-14*v,hand+v*134,4,1,ivory,CREAM,8);
      }
    }
    Local l(s,scaled(h,.78f));
    Player pl{s,{}, {},h.inverse(V(166,321,302))};
    pl.light=true;pl.wide=1.13f;pl.rouge=red;pl.makeup=0;pl.brow=ink;pl.arch=S(110,121,t);pl.open=1.06f;pl.laugh=.79f*S(111,121,t);pl.blink=g(t,113,2);pl.head();
    for(int d:{-1,1}){
      for(int i=0;i<12;i++){
         float a=i*tau/12;
         egg({d*(73+11*cs(a)),27+33*sn(a),31*cs(a)-17},{20,20,23},ivory,HAIR);
      }
      cord({0,-39,78},{34.f*d,-28,86},{53.f*d,-57,73},{69.f*d,-31,52},11,2,ink,HAIR);
    }
 }
 V wine(){return V(171,17,37);}
 V shade(Surface a,int x,int y){
   if(a.mat==WINDOW||a.mat==GLINT)return a.c;
   V p=a.p,n=a.n;
   if(a.mat==SILK||a.mat==CLOTH)a.c*=1+.067f*fb(a.u*.35f,a.v*.47f)+.043f*sn(a.u*.35f);
   if(a.mat==TILE){
     float u=abs(a.u)+abs(a.v);
     if(u<.43f)a.c*=.79f;
     if(abs(u-.52f)<.06f)a.c=mix(a.c,gold,.51f);
   }
   V c=light(a,V(.32f,.23f,.33f),V(.98f,.79f,.57f),V(.27f,.4f,.63f),V(1.38f,.77f,.28f),2.33f);
   if(a.mat==FLOOR){
     float seam=tile((p.x+.21f*p.z)/52);
     c*=1-.41f*S(.449f,.489f,seam)+.14f*fb(p.x*.19f,p.z*.013f);
   }
   if(a.mat==EYE)c+=a.c*.18f;
   if(a.mat==FACE)c=c*.9f+a.c*.13f;
   if(a.mat==METAL||a.mat==CREAM)c*=.83f;
   if(a.mat==TILE)c=c*.78f+a.c*.23f;
   if(a.mat==VELVET)c+=V(43,9,12)*sq(1-dot(a.view,n));
   c*=contact(x,y,12);
   if(p.z<-271)c=c*.53f+V(15,5,17);
   if(p.z>108&&p.y<0)c*=.71f+.29f*S(-83,23,p.y);
   return c;
 }
 void print(){
   float r=rise(t);
   s.cam=View(s.W,s.H,{268-256*r,337-122*r,1430-87*r},{-37+58*r,228-48*r,22},1.162f);
   s.shadows(1250,{-257,871,810},{0,102,0},1.01f);
   theatre();player();conductor();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V){return V(28,8,27);});
   soft(1512-141*r,1844-141*r,.0032f,.94f);
   finish(.177f,.018f,.31f,2.45f);
 }
};
inline void run(Stage&s){Motley(s).print();}
}
