#pragma once
#include "atelier.hpp"
namespace barber{
const V coal=rgb(0x100d1c),blood=rgb(0xe12c2c),rust=rgb(0xaf3421),vermilion=rgb(0xfe4721),maize=rgb(0xf5ba38),sick=rgb(0xbac535),lime=rgb(0xdedb52),peach=rgb(0xf19c50),bone=rgb(0xfae9ae),iris=rgb(0x206374),emerald=rgb(0x246858),blackberry=rgb(0x432557),gown=rgb(0x7361a3),ultra=rgb(0x283866);
void lash(Stage&s,V a,V b,V c,V d,float w,V colour=coal,Material m=LINE){
 trace(s,a,b,c,d,w*.29f,.033f,colour,m,9,w*.857f,6);
}
void pincers(Stage&s,float t,float shock){
 Frame mount=pose({97,-38,26},.43f,0,.186f*sn(14*t)+.27f*shock);
 V anchor=mount.inverse({81,-23,23});
 Local body(s,mount);
 V car=vermilion;
 s.egg({0,0,0},{24,14,14},car,PETAL,25,13);
 for(int i=-3;i<4;i++){
    float a=i/3.f;
    s.egg({a*19,7-7*a*a,4},{6,7,6},car,PETAL,9,6);
    s.egg({a*18,-6+3*a*a,11},{4,2,2},maize,GOLD,9,5);
 }
 for(float d:{1.f,-1.f}){
   for(int i=0;i<4;i++){
    float k=i/3.f,a=sn(t*31+i*3+d);
    V hip={d*(17-12*k),-5-3*k,0};
    V knee={d*(33-19*k+1.6f*a),-3-11*k+1.6f*a,1.f+3*k};
    V toe=knee+V(d*(5-3*k),-13-3*k+a*2,5);
    spindle(s,hip,knee,2.7f,2.2f,car,PETAL,8);
    spindle(s,knee,toe,2.8f,.13f,car,PETAL,8);
   }
   V stalk={d*8,15,7};
   spindle(s,{d*6,6,4},stalk,2.7f,2,coal,LINE,8);
   s.egg(stalk,{4.36f,5.24f,4},bone,EYE,12,8);
   s.egg(stalk+V(-1,0,3),{2.5f,3.2f,2.5f},coal,EYE,10,7);
   V wrist=d>0?V(32,9+3*sn(25*t),1):anchor-V(-5,9,0);
   spindle(s,{d*15,3,0},wrist,3,4,car,PETAL,11);
   Local claw(s,pose(wrist,0,0,d>0?-.43f:.47f));
   s.egg({0,6,0},{7,9,5},car,PETAL,14,8);
   float snap=d>0?window(.43f,.55f,.65f,.69f,t)+window(.735f,.76f,.88f,.916f,t):.21f;
   for(float k:{-1.f,1.f}){
     V tip={k*(1+8*snap),21,0};
     trace(s,{k*3,6,1},{k*(8+snap*4),11,1},{k*(6+snap*6),16,2},tip,3.8f,.44f,car,PETAL,9,.32f);
     s.egg({k*4,9,4},{1.6f,1.9f,1},maize,GOLD,8,5);
   }
 }
}
struct Client{
 Stage&s;float t,wake,fear,scream,distort,part;
 V front(float x,float y,float z=0)const{
   float a=abs(x),h=abs(y),d=x<0?-1:1;
   float width=cue(y,{{-115,9},{-86,31},{-64,49},{-25,67},{-4,75},{57,73},{96,58},{117,3}});
   float valley=pos(1-sq(x/width));
   float depth=-5+72*powf(valley,.41f)-h*.082f-7*S(-65,-100,y);
   depth-=15*g(a,31,20)*g(y,11,17);
   depth+=8*g(a,37,18)*g(y,31+wake*8,10);
   depth+=12*g(a,41,18)*g(y,-16,10);
   depth-=8*g(a,47,15)*g(y,-43,13);
   depth+=8*g(x,0,27)*g(y,-74,20);
   depth+=4*g(x,0,9)*g(y,5,27);
   depth+=2*sn(.12f*y+.045f*x);
   float strain=S(-41,-97,y)*scream;
   return {x+d*distort*(8*g(y,-17,14)-5*g(y,-58,18))+strain*d*4,y-23*strain,depth+z-strain*4};
 }
 void head(){
   s.grid(54,49,FACE,[&](float u,float v){
     float y=mix(-115.f,117.f,v),a=(u-.5f)*tau;
     float width=cue(y,{{-115,9},{-86,31},{-64,49},{-25,67},{-4,75},{57,73},{96,58},{117,3}});
     float x=width*sn(a);
     V p=front(x,y);
     if(cs(a)<0)p.z=-11+76*cs(a);
     float gash=abs(x)-.33f*y;
     V c=mix(peach,maize,.57f*S(61,11,abs(x)));
     c=mix(c,rust,.79f*S(27,64,gash)*S(-14,-29,y));
     c=mix(c,lime,.66f*S(-34,18,y)*S(27,-33,x));
     c=mix(c,vermilion,.74f*g(abs(x),46,18)*g(y,-23,10));
     return Point(p,c,100*a,y);
   },true);
   for(float d:{-1.f,1.f}){
     // The fractured brow, iris and both lids share a convex corneal section.
     float mid=31*d,yc=10+2.6f*d;
     float open=1-.93f*g(t,.153f,.019f);
     float W=22+1.5f*fear,H=(6+11*fear+4*wake)*open;
     auto eye=[&](float u,float v){
       float a=2*u-1,x=mid+W*a,y=yc-4*d*a+H*v*powf(pos(1-a*a),.68f);
       return V(x,y,77-11*d*a-7*sq(a)-4*sq(v));
     };
     s.grid(52,29,IRIS,[&](float u,float v){
       float a=2*u-1,b=2*v-1;
       V p=eye(u,b);
       float r=len(V(p.x-mid-11*wake+1*d,p.y-yc+3*wake));
       V c=mix(coal,bone,S(7-2*fear,8-2*fear,r));
       if(r>7&&r<9)c=iris;
       return Point(p,c,p.x-mid-11*wake+1*d,p.y-yc+3*wake);
     });
     
     for(float j:{-1.f,1.f}){
       s.grid(24,3,FACE,[&](float u,float v){
         V p=eye(u,j),q=front(p.x,p.y+j*(9+6*sn(pi*u)),-1);
         return Point(mix(p,q,v),j>0?blackberry:rust,u*44,v*16);
       });
       s.tube(32,7,LINE,coal,[&](float u){return eye(u,j)+Z;},[&](float u){return (.46f+(j>0?2.41f:1.47f)*sn(pi*sqrtf(u)));});
     }
     float lift=wake*8+fear*9;
     lash(s,{d*9,31+lift,76},{d*22,43+lift,76},{d*46,35+lift,65},{d*68,20+lift,42},5.8f);
     for(int i=0;i<3;i++)lash(s,{d*(9+i*2),28+lift+i*4,78},{d*24,45+lift+i*4,76},{d*52,29+lift+i*4,68},{d*(61+i*4),27+lift-i*4,51},.9f);
     for(int i=0;i<3;i++){
       float y=yc-H-2-i*3;
       lash(s,{d*19,y,79},{d*33,y-4,78},{d*49,y+1,65},{d*62,y+6,47},1.34f-i*.19f,i?rust:coal);
     }
     lash(s,{d*51,-18,60},{d*64,-23,49},{d*49,-46,54},{d*31,-68,64},3.46f,blackberry);
     for(int i=0;i<4;i++)lash(s,{d*(44+i*4),-22.f+i*2,67},{d*59,-16,54},{d*51,-38,59},{d*(32+i*4),-59.f+i*4,67},1.27f,i%2?rust:coal);
     V ear={d*72,-7,-1};
     s.egg(ear,{16,29,12},rust,FACE,14,11,pose({},.06f,0,-d*.33f));
     trace(s,{d*67,11,13},{d*99,40,9},{d*91,-25,12},{d*69,-34,18},5.3f,1.6f,peach,FACE,13,1);
     lash(s,{d*70,8,16},{d*83,34,24},{d*85,-22,17},{d*73,-14,19},2.6f);
   }
   // A chisel nose whose lower plane catches vermilion.
   loft(s,{{-39,3,2,-4,79},{-34,17,11,-4,82},{-28,13,22,-4,87},{-24,13,23,-4,88},{-11,9,16,-3,80},{22,6,11,-1,70},{33,3,5,0,65}},peach,FACE,9,.66f);
   lash(s,{6,27,85},{4,2,91},{7,-13,106},{7,-29,115},2.6f);
   lash(s,{-1,17,84},{-1,4,96},{-2,-13,110},{-5,-28,115},1.05f,bone);
   for(float d:{-1.f,1.f})lash(s,{d*16,-26,99},{d*21,-38,91},{d*8,-28,104},{0,-38,101},2.62f);
   mouth();
   for(int i=0;i<4;i++){
     lash(s,{-28,48.f+i*6,65},{-12,54.f+i*6+fear*4,73},{13,50.f+i*4,69},{38,55.f+i*7+fear*4,56},.71f+.89f*fear,i%2?rust:blackberry);
   }
 }
 void mouth(){
   float w=25-10*wake+8*scream,h=1.3f+3*wake+26*scream,y=-56-8*scream;
   auto lip=[&](float a,float r){
     float x=cs(a),v=sn(a);
     return V(w*r*sp(x,.81f),y+r*sp(v,.74f)*h+3*x*x-2*x,77-8*x*x+2*sn(a*3));
   };
   s.grid(51,9,LASH,[&](float u,float v){
     float a=u*tau;return Point(mix(V(0,y,79),lip(a,1),v),coal,u*114,v*31);
   },true);
   s.tube(52,7,LIPS,blood,[&](float u){return lip(tau*u,1)+Z;},[&](float u){return 2.14f+3*sq(sn(tau*u));});
   s.tube(52,6,LINE,coal,[&](float u){return lip(tau*u,1.18f)+Z*.56f;},[&](float u){return 1.68f+.95f*sn(pi*u);});
   if(scream>.08f){
    for(int i=-2;i<=2;i++){
      float a=pi*.5f+.244f*i;V p=lip(a,.824f)+Z*3;
      block(s,p,V(5.3f,scream*8,1.8f),bone,CREAM);
    }
    s.egg({0,y-h*.54f,82},{12,h*.27f,1.4f},rust,LIPS,17,10);
   }
 }
 void curls(){
   Dice r{93};
   s.egg({-5,65,-29},{92,82,81},coal,HAIR,24,16);
   for(int j=0;j<24;j++){
     float d=j%2?1:-1;
     float x=r(-78,73),y=92-.0031f*x*x+r(-12,31),z=r(21,67);
     V a={x,y,z},b={x-21,y+44,z+18},c={x+63*d,y+49,z+1},e={x+52*d,y-13,z+12};
     trace(s,a,b,c,e,20,2,coal,HAIR,13,7,9);
     lash(s,a+Z*16,b+Z*18,c+Z*19,e+Z*7,5,j%3?ultra:iris,HAIR);
   }
   for(float d:{-1.f,1.f}){
     for(int i=0;i<5;i++){
       V a={d*(63+5*i),83,12},b={d*(84+6*i),74,11},c={d*(57+7*i),26,22},e={d*(69+4*i),6+9*i,18};
       trace(s,a,b,c,e,18,1,coal,HAIR,11,6);
       lash(s,a+Z*15,b+Z*16,c+Z*9,e+Z*4,3,ultra,HAIR);
     }
   }
   V a={61,84,58},b={124,55+89*part,52},c={102+41*part,-75+167*part,78},d={82+51*part,-43+144*part,87};
   for(int j=0;j<7;j++){
     V off={9.f*(j-3),3.f*(j-3),float(j)};
     float ease=1-.94f*part;
     V A=a+off*.42f,B=b+off*.92f,C=c+off,D=d+off+V(3,-23*ease,9);
     trace(s,A,B,C,D,17,5,coal,HAIR,21,6,9);
     for(int k=0;k<3;k++)lash(s,A+Z*17+X*3*k,B+Z*25+X*4*k,C+Z*19+X*k,D+Z*6,1.48f+k*.35f,k==2?blackberry:iris,HAIR);
   }
 }
 void comb(){
   float late=S(.484f,.74f,t);
   V o={91+27*part+124*late,2+94*part+111*late,89};
   Local handle(s,pose(o,-.11f,.074f,.063f+.26f*part));
   block(s,{42,0,0},{165,14,5},coal,LEATHER,3);
   block(s,{42,1,3},{159,3,1},maize,GOLD,3);
   for(int i=0;i<22;i++){
     V p={-37+4.f*i,0,0};spindle(s,p,p+V(-2,-32,0),1.86f,.76f,bone,CREAM,6);
   }
   V wrist={167,-4,-15};
   spindle(s,wrist,{308,-50,-50},26,44,blackberry,CLOTH,12,9);
   s.egg({123,4,-4},{46,34,23},peach,FACE,13,9);
   for(int i=0;i<4;i++){
    float k=i*11;
    trace(s,{121+k,7,-14},{105+k,39,3},{70+k,22,26},{69+k,-4,15},8,6,peach,FACE,12,1);
    lash(s,{119+k,21,-2},{105+k,31,8},{72+k,21,29},{74+k,-6,21},1.37f);
   }
   trace(s,{145,-4,11},{109,-38,10},{98,-14,18},{83,1,17},12,8,peach,FACE,13);
 }
 void sitter(){
   float dip=sin(pi*part),kick=g(t,.703f,.058f);
   Frame headFrame=pose({-14-11*fear-11*kick,-5+7*dip+13*kick,-18*fear-22*kick},-.165f-.144f*wake-.085f*kick,.042f+.082f*dip-.116f*fear,.042f*sn(7*t)+.151f*fear+.113f*kick);
   spindle(s,{-14,-203,-31},headFrame(0,-54,-18),51,38,peach,FACE,16,2);
   Local skull(s,headFrame);
   head();pincers(s,t,fear);curls();comb();
 }
};
void shop(Stage&s){
 block(s,{0,0,-465},{1900,1340,40},sick,WALL,7);
 for(float d:{-1.f,1.f}){
   float x=310*d;
   block(s,{x,-40,-420},{231,566,38},coal,WALL,6);
   block(s,{x,-46,-395},{204,531,15},d>0?emerald:ultra,WALL,6);
   for(int i=0;i<4;i++){
     V p={x-91+i*61.f,42,-378};plank(s,p+Y*172,p-Y*272,i%2?12:21,12,i%2?lime:coal,ARCH,Z,6);
   }
   plank(s,{x-140,105,-367},{x+143,96,-366},22,23,coal,ARCH,Z,5);
   plank(s,{x-130,-66,-372},{x+130,-47,-372},12,13,coal,ARCH,Z,5);
   for(int j=0;j<6;j++){
    V p={x-108.f+42*j,-142,-318};
    Local bottle(s,pose(p,0,0,.07f*sn(j*19)));
    float h=49+27*noise(j,11);
    loft(s,{{0,16,16},{h*.62f,16,16},{h*.81f,7,7},{h,7,7}},j%2?lime:rust,GLASS,10);
    spindle(s,{0,h-5,0},{0,h+11,0},8,8,coal,LINE,9);
   }
   block(s,{x,-155,-312},{337,28,134},coal,WOOD,6);
   block(s,{x,-146,-239},{339,3,12},peach,WOOD,4);
 }
 spindle(s,{-186,-151,-202},{-186,130,-202},29,29,bone,WOOD,17);
 for(int j=0;j<2;j++)s.tube(160,8,SILK,j?ultra:blood,[&](float u){float a=tau*4*u+pi*j;return V(-186+29*sn(a),-143+260*u,-202+29*cs(a));},8.8f);
 for(float d:{-1.f,1.f})s.egg({-186,d*139,-202},{34,24,34},coal,LEATHER,13,8);
 // Reflected shoulder in the left foreground and a carved coffer at the mirror plane.
 s.egg({-256,-141,-14},{135,198,116},coal,CLOTH,16,8,pose({},.23f,0,-.24f));
 for(float d:{1.f,-1.f}){
   block(s,{d*193,5,142},{28,288,27},rust,WOOD,6);
   block(s,{d*178,5,159},{6,286,9},coal,LINE,6);
   block(s,{d*186,5,160},{3,286,7},maize,GOLD,6);
 }
 block(s,{0,-121,147},{491,24,13},coal,WOOD,6);
}
void cape(Stage&s){
 s.grid(63,21,CLOTH,[&](float u,float v){
   float a=u*tau,w=52+195*powf(v,.42f);
   V p={-11+w*sn(a),-116-164*v+11*sn(3*a)*v,cs(a)*(66+102*v+15*sn(a*16)*v)-21};
   return Point(p,mix(gown,bone,S(-.34f,.15f,sn(16*a+1.2f*v))),u*321,v*160);
 },true);
 torus(s,{-12,-117,-21},63,71,14,bone,SHIRT);
}
void run(Stage&s){
 float t=s.t,push=S(.037f,.83f,t),part=S(.136f,.497f,t),wake=S(.399f,.55f,t),fear=S(.532f,.651f,t),scream=S(.644f,.764f,t);
 float skew=s.control?0:.19f+.42f*wake+.69f*fear+.39f*g(t,.688f,.066f)+.11f*sn(28*t)*fear;
 s.cam=View(s.W,s.H,{-24+73*push,7+12*push,623-113*push},{-4+17*push,1,0},1.076f+.016f*push);
 s.def=sick;
 shop(s);cape(s);
 Client actor{s,t,wake,fear,scream,skew,part};actor.sitter();
 // Displace the same world before projecting the wall lights, the jaw and the cutter.
 if(!s.control)for(Vertex&v:s.verts){
   V p=v.p;float d=S(92,340,abs(p.x));
   float z=S(-68,-361,p.z);
   float tilt=skew*(.16f+.68f*d+.43f*z);
   float k=sn(.014f*p.x+.003f*p.y);
   v.p.x+=tilt*(-.31f*p.y-.19f*abs(p.y)*k+28*sn(.012f*p.y+1.4f*k));
   v.p.y+=tilt*(.29f*p.x+17*sn(.016f*p.x+.016f*p.y));
   v.p.z+=tilt*.14f*p.y;
 }
 s.develop([&](Surface a,int x,int y){
   float shock=s.control?0:skew;
   V n=a.n,p=a.p,c=a.c;
   if(a.mat==IRIS){
      float r=sqrt(sq(a.u)+sq(a.v));
      V ball=mix(bone,maize,.18f*S(5,16,r));
      if(r<9.8f-fear*1.23f)ball=iris;
      if(r<7-fear*2.51f)ball=coal;
      if(sq(a.u+1.22f)+sq(a.v-1.81f)<2.9f)ball=bone;
      return ball;
   }
   float l=dot(n,unit(V(-.68f,.69f,.38f)));
   float u=a.u,v=a.v;
   float sliver=fb(.049f*u+.167f*v,.013f*v-.025f*u);
   float scrape=n2(.294f*u+.423f*v,.031f*v);
   float gash=.19f*sliver+.13f*scrape;
   float q=l+gash;
   if(a.mat==WALL||a.mat==WOOD||a.mat==ARCH){
     float wedge=sn(.014f*(p.x+p.y*(.41f+.35f*shock))+.004f*p.z);
     c=mix(c,emerald,.79f*S(-.033f,.051f,wedge+gash));
     if(a.mat==WALL&&wedge<-.41f)c=mix(c,lime,.41f);
   }
   if(a.mat==FACE){
     c=mix(c,blackberry,.84f*S(-.14f,-.24f,q));
     c=mix(c,vermilion,.4f*S(-.17f,-.32f,q)*S(-.4f,-.86f,n.x));
     c=mix(c,lime,.45f*S(.37f,.44f,q));
     if(a.p.y<0)c=mix(c,rust,.26f*S(.24f,-.31f,q));
   }else if(a.mat!=LINE&&a.mat!=GLINT&&a.mat!=EYE){
     c*=.71f+.29f*S(.02f,.09f,q)+.16f*S(.57f,.64f,q);
   }
   if(a.mat==PETAL){
     c+=vermilion*.23f;
     c=mix(c,coal,.79f*rim(s,x,y,2,.004f));
   }
   if(a.mat==GLINT)return bone;
   if(!s.control){
     int r=max(1,int((2.7f+2.2f*shock+2.5f*sliver+1.9f*scrape)*s.W/2048));
     float edge=rim(s,x,y,r,.010f);
     if(a.mat!=EYE&&a.mat!=CREAM&&a.mat!=GLINT&&a.mat!=PETAL)c=mix(c,coal,max(edge,.78f*S(.26f,.12f,dot(n,a.view)+.22f*gash)));
     c*=1+.18f*sliver+.124f*scrape;
   }
   return c;
 });
 tooth(s,7.1f,3.86f,.136f);
}
}
