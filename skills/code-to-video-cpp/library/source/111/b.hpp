#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyB {
struct Sun:Film{
 V red=rgb(0xed1830),wine=rgb(0x630524),gold=rgb(0xffc158),skin=rgb(0xf5a370),night=rgb(0x283449),hair=rgb(0x34172c);
 float D=146,H=43;
 float land(int i)const{return i==0?33.f:46.f+16*i;}
 float dip(int i,float f)const{
   float d=f-land(i);
   if(d<0)return 0;
   return (i==0?53.f:i==5?31.f:22.f)*S(0,i==0?7:3,d)*expf(-.125f*pos(d-(i==0?7:3)))*cs(.33f*pos(d-(i==0?7:3)));
 }
 float px(float f)const{
   if(f<33)return -268+f*7.16f;
   if(f<47)return -31.72f+49*S(33,47,f);
   if(f<62)return 17.28f+100.72f*powf((f-47)/15,1.32f);
   if(f<126)return 118+(f-62)*(D/16);
   return 702+37*(1-expf(-(f-126)*.21f));
 }
 V root(float f)const{
   float x=px(f),y;
   if(f<33)y=177+(33-f)*(4.3f+f*.132f)+86*sn(pi*f/33);
   else if(f<62)y=cue(f,{{33,177},{40,94},{48,154},{53,194},{57,232},{62,209}})-dip(0,f);
   else if(f<126){
     int i=min(4,1+int((f-62)/16));float d=f-land(i);
     y=i*H+cue(d,{{0,166},{3,144},{7,176},{11,227},{16,209}})-dip(i,f);
   }else y=5*H+cue(f,{{126,166},{130,141},{139,180},{143,178}})-dip(5,f);
   return {x,y,0};
 }
 V ankle(int d)const{
    int side=d==1?0:1;
    V p=root(t);
    if(t<33){
       float reach=S(0,33,t);
       return p+V(mix(d==1?75.f:-91.f,d==1?31.72f:-86.f,reach),-mix(87.f,d==1?161.f:111.f,reach),d*17.f);
    }
    auto foot=[&](int i){return V(i*D,H*i+16-dip(i,t),d*17.f);};
    int i=side;
    if(side==1&&t<62){
       float a=S(33,62,t);
       return mix(V(-117.72f,66,17*d),foot(1),a)+Y*(37*sn(pi*a)-51*g(t,40,5)*S(33,37,t));
    }
    while(i<=3&&t>=land(i+2))i+=2;
    if(i==5)return foot(5);
    float off=i==0?51:land(i)+7;
    if(t<=off)return foot(i);
    if(i==4){
       V f=V(p.x-169,p.y+44,31);
       V a=mix(foot(4),f,S(off,141,t));
       return p+unit(a-p)*min(len(a-p),177.f);
    }
    float u=lin(off,land(i+2),t);
    V a=V(i*D,H*i+16-dip(i,off),d*17);
    V b=mix(a,foot(i+2),smooth(u))+Y*(52*sn(pi*u)+31*g(u,.235f,.17f)*sn(pi*u))+X*(-14*sn(pi*2*u));
    return p+unit(b-p)*min(177.f,len(b-p));
 }
 Sun(Stage& s):Film(s){}
 void leg(V hip,int d){
    V a=hip+Z*d*16,foot=ankle(d);
    V knee=ik(a,foot,{1,0,.08f*d},88,93);
    float swing=sin(t*.245f);
    profile(a+Y*8,knee-Y*5,[&](float u){return basis(u,{{17,22},{19,24},{16,21},{13,15},{10,11},{9,9}});},wine,CLOTH,24,18,X);
    profile(knee+Y*6,foot,[&](float u){return basis(u,{{9,11},{10,11},{11,14},{9,10},{6,7},{5,6}});},red,CLOTH,22,16,X);
    bead(knee,10,wine,CLOTH);
    for(int i:{0,1}){
       V v=unit(knee-foot);
       rod(foot+v*(16+8*i),foot+v*(20+8*i),7.8f,gold,METAL);
    }
    float toe=t<33?.57f*S(33,15,t):d>0?window(51,59,70,78,t)*.77f+window(85,95,104,110,t)*.85f+S(117,126,t)-.56f*S(130,141,t):window(32,40,55,62,t)*.42f+window(69,78,87,94,t)*.79f+window(101,110,119,126,t)*.78f;
    toe*=1+.12f*swing;
    Local f(s,pose(foot,0,0,-toe));
    profile({-9,-7,0},{29,-12,0},[&](float u){return basis(u,{{2,4},{8,10},{8,6},{7,4},{6,4},{1,1}});},gold,METAL,20,14,Y);
    egg({0,-4,0},{8,10,7},wine,CLOTH);
    cord({-6,-4,0},{2,-15,d*7.f},{9,-9,d*6.f},{18,-11,d*6.f},2,1,gold,METAL);
 }
 void arm(V a,int d,float lean){
    float phase=(t-62)*pi/16+.08f;
    float sweep=-1.1f+1.19f*cs(phase)*d;
    float up=cue(t,{{0,1.64f},{16,1.23f},{23,1.6f},{32,d>0?-.2f:2.74f},{41,d>0?-2.7f:-.49f},{52,d>0?-.8f:1.1f},{62,sweep}});
    up=mix(up,sweep,S(52,62,t));
    up=mix(up,d>0?-3.84f:.84f,S(124,141,t));
    float out=window(21,34,46,56,t)+S(123,141,t);
    float bend=.15f+.82f*window(40,55,121,137,t)+.06f*lean;
    V dir=unit(xy(up)+Z*(d*(.15f+.66f*out)));
    V elbow=a+dir*65;
    V hand=elbow+unit(roll(dir,bend)+Z*d*.09f)*62;
    limb(a,elbow,12,8,red,CLOTH,.08f);
    bead(elbow,8.1f,red,CLOTH);
    limb(elbow,hand,8,4.5f,skin,FACE,.14f);
    V w=unit(hand-elbow);
    rod(hand-w*5,hand-w*13,7,gold,METAL);
    V v=unit(roll(w,.21f));
    Local l(s,alignY(hand,v));
    egg({0,6,0},{6,9,3.7f},skin,FACE);
    for(int i=0;i<4;i++){
       float j=i-1.5f;
       cord({j*2.65f,11,0},{j*3.3f,15,0},{j*3.9f,21-abs(j),2},{j*4,24-abs(j)*2,4},1.52f,.97f,skin,FACE,5,5);
    }
    cord({4,5,0},{7,6,2},{8,10,5},{8,12,6},2.6f,1,skin,FACE,5,5);
 }
 void aerialist(){
   V p=root(t);float lean=cue(t,{{0,-.24f},{21,.06f},{31,.17f},{40,.96f},{54,.24f},{118,.32f},{130,.71f},{142,.17f}})+.054f*sn(t*.392f);
   float twist=.19f*sn((t-58)*pi/16)+.32f*S(128,142,t);
   Frame spine;
   // Pitch positive towards the direction of travel.
   spine=pose(p,pi*.5f-.26f-twist,lean,0);
   leg(p,1);leg(p,-1);
   for(int d:{-1,1})arm(spine(-d*31,99,0),d,lean);
   {Local body(s,spine);
     auto waist=[&](float u){
        return basis(u,{{14,15},{32,24},{28,23},{21,17},{24,18},{31,26,3},{34,21},{25,16},{10,9}});
     };
     profile(-Y*15,Y*118,waist,red,CLOTH,40,28);
     for(int i=0;i<12;i++){
        s.tube(24,6,METAL,gold,[&](float u){
           float v=.21f+.63f*u,a=(i+u*.45f)*tau/12;
           V q=waist(v);
           return V((q.x+.8f)*cs(a),-15+v*133,(q.y+.8f)*sn(a)+q.z);
        },i%3?1.f:1.9f);
     }
     for(int j=0;j<3;j++){
       s.grid(72,7,CLOTH,[&](float u,float v){
         float a=tau*u,r=28+v*(26+6*j)+2*sn(a*14)*v;
         V q(r*cs(a),24-j*6-v*(9+6*sn(14*a+j)+6*cs(a+t*.3f)+j*4),.79f*r*sn(a));
         return Point(q,mix(j==2?red:wine,red*(1.3f-.28f*j),sn(pi*v)),a*33,v*25);
       },true);
     }
     ring(Y*25,X,Z*.88f,29,4,gold,METAL);
     pole(Y*106,Y*138,13,10,skin,FACE,18);
     for(int i=0;i<3;i++)ring(Y*(114+3*i),X,Z,14,1.9f,gold,METAL);
   }
   Frame skull=pose(spine(0,141,4),1.12f-.22f*S(117,143,t),cue(t,{{0,-.44f},{21,-.64f},{30,.29f},{41,.52f},{50,-.11f},{126,-.23f},{143,-.42f}}),-.04f);
   {Local h(s,scaled(skull,.322f));
     Player pl{s,{}, {},{115,4,400}};pl.skin=skin;pl.age=0;pl.makeup=1;pl.light=true;pl.smile=S(44,87,t);pl.pout=window(13,24,34,47,t);pl.blink=g(t,41,2);pl.arch=.8f;pl.head();
     egg({0,38,-17},{85,85,85},hair,HAIR,32,24);
     egg({0,75,-97},{58,57,52},hair,HAIR,24,16);
     for(int i=0;i<14;i++){
       float a=i*tau/14;
       cord({54*cs(a),83+34*sn(a),-88},{110*cs(a),88+49*sn(a),-12},{78*cs(a),39+53*sn(a),65},{47*cs(a),32+31*sn(a),58},17,7,hair*(.94f+.16f*sn(a)),HAIR,14,10);
     }
     ring({0,68,-12},X,Z,79,6,gold,METAL);bead({0,64,72},13,red,GEM);
     for(int d:{-1,1})ring({81.f*d,-39,-4},Z,Y,16,4,gold,METAL);
   }
   // Each strip remembers where the collar was, then falls behind the spin.
   for(int d:{-1,1}){
     s.grid(62,8,SILK,[&](float u,float v){
       float age=17*u,phase=u*12-t*.22f;
       V q=spine(8*d,109,-7)+(root(t-age)-p)*.59f+V(-142*u,(-66+26*d)*u+sn(phase)*19*u,cs(phase)*u*22*d);
       q+=V(2,sn(phase*.64f),cs(phase*.64f))*(v-.5f)*18*(1-u*.71f);
       return Point(q,v<.12f||v>.88f?gold:red,u*190,v*15);
     });
   }
 }
 void gallery(){
   V teal=rgb(0x26334e),col=rgb(0x623450);
   // Slatted roof and tall iron trusses above a sunken audience.
   box({0,-771,-310},{9000,100,5200},night,WALL);
   for(int j=0;j<1;j++){
     float z=-1020-j*362;
     box({0,142,z-114},{9000,3300,32},teal*(.47f+.18f*j),WALL);
     for(int i=-3;i<=6;i++){
       V p(i*329.f,-375,z);
       pole(p,p+Y*1400,29,22,col,ARCH,12);
       for(int k=0;k<4;k++){
         float top=381*k;
         V a=p+Y*top;
         for(float dy:{1.f,15.f,347.f})rod(a+Y*dy-X*26,a+Y*dy+X*342,5,gold,METAL,6);
         for(int e=0;e<7;e++)rod(a+X*(28+43*e)+Y*19,a+X*(28+43*e)+Y*78,3,copper(),METAL,6);
         arc(a+V(165,163),X,Y,156,23,0,pi,night,ARCH,22,6);
         arc(a+V(165,163,18),X,Y,153,5,0,pi,gold,METAL,22,6);
         for(int w=0;w<9;w++){
           V v=a+V(165,163,29)+xy(w*pi/8)*151;
           bead(v,6+4*noise(i,w,k),V(322,138,51),WINDOW,7);
         }
         for(int side:{-1,1}){
           s.grid(12,9,CLOTH,rgb(0x991433),90,150,[&](float u,float v){
             float w=(95+55*v)*u;
             return a+V(165+side*(149-w),313-v*232+cs(pi*u)*28*v+58*u*u,22-32*u+11*sn(14*u+v));});
         }
       }
     }
   }
   for(int i=-4;i<8;i++){
      V p(i*D+458,820+i*H,-767);
      beam(p-X*73,p+X*73,61,65,night,ARCH);
      for(int k=0;k<3;k++){
        V a=p+Y*(k*19)+Z*(k*18+45);
        beam(a-X*69,a+X*69,8,45,gold,METAL);
      }
      for(int j=-1;j<=1;j+=2)rod(p+X*70*j-Y*70,p+X*70*j+Y*120,7,copper(),ARCH);
   }
   for(int i=-3;i<6;i++){
     V a(i*412.f,-802,-673);
     pole(a,a+Y*2100,16,10,rgb(0x1e2533),ARCH,10);
     for(int j=0;j<12;j++)ring(a+Y*(101*j),X,Z,20,5,copper(),METAL,12,6);
     for(int j=0;j<5;j++){
       V v=a+Y*(j*377);
       rod(v,v+V(410,357),6,copper(),ARCH,7);rod(v+Y*357,v+X*410,6,copper(),ARCH,7);
     }
   }
   float phase=.048f*(t-6);
   V trap(-188+224*sn(phase),625+197*(1-cs(phase)),0);
   for(int d:{-1,1}){
      V p=trap+Z*d*91;
      rod(p,p+V(-240*sn(phase),664,0),4,gold,METAL);
      bead(p,12,gold,METAL);
   }
   rod(trap-Z*104,trap+Z*104,7,red,CLOTH,20);
 }
 V copper(){return rgb(0x985b44);}
 // Fields of parallel sun. A rounded hinge develops near z=0 and releases a light wave.
 V beamPoint(int i,float u,float v,float height){
   float f=t-land(i),h=i*H;
   float z=-896+v*1680;
   float activate=plain?0:S(-17,-2,f);
   float fall=pos(-z-95)-pos(z-111);
   float y=h+mix(-z*.86f,fall*.94f,activate);
   float x=i*D+mix(-z*.59f,fall*.635f,activate)+(u-.5f)*129;
   float amp=activate*dip(i,t);
   y-=amp*bell(z/114)*(.43f+.57f*sn(pi*u));
   y-=height*(plain?103:35);
   float q=S(-17,-1,f)*S(69,11,f);
   y+=activate*7*q*sn(.044f*z-f*.54f)*bell((z-12*f)*.005f)*sn(pi*u);
   return {x,y,z};
 }
 void beams(){
   auto keep=std::move(s.hits);
   s.verts.clear();s.tri.clear();
   for(int i=0;i<6;i++){
     float f=t-land(i);
     auto panel=[&](float u,float v,float e,float a){
        V p=beamPoint(i,u,v,e);
        float shine=plain?0:S(-17,0,f);
        float l=shine*(.43f+.9f*bell(f*.093f));
        return Point(p,V(l,e,a),u,p.z);
     };
     s.grid(22,130,WAVE,[&](float u,float v){return panel(u,v,0,1);});
     if(!plain){
       for(float side:{0.f,1.f})s.grid(6,130,WAVE,[&](float u,float v){return panel(side,v,u,.52f);});
     }
   }
   s.raster<false>();
   vector<V> add(s.w*s.h),dim(s.w*s.h);
   for(int j=0;j<s.H;j++)for(int i=0;i<s.W;i++){
     int k=j*s.W+i,o=(j/2)*s.w+i/2;
     auto h=s.hits[k];
     if(h.t<0||h.depth<keep[k].depth)continue;
     auto a=s.surface(h);
     float u=a.u,v=a.v,l=a.c.x,e=a.c.y;
     float fade=S(-890,-535,v)*S(660,85,v);
     float rib=tile(u*7+.018f*sn(v*.018f));
     float shaft=.28f+.45f*sn(u*pi)+.09f*sn(u*47)+.13f*sn(u*17)+.09f*sn(v*.024f+t*.12f);
     float edge=(S(.461f,.498f,tile(u))+.28f*S(.42f,.49f,rib));
     float hot=bell(v/139);
     float lith=l*(.7f+1.3f*hot);
     V sunlit=V(180,109,44)*shaft;
     if(!plain){
       if(a.c.z<.8f){
         sunlit=V(170,62,26)*(.77f+.21f*sn(e*46+v*.03f))+V(220,173,49)*S(.36f,.492f,tile(e*2));
         sunlit*=.43f+.66f*lith;
       }else{
         sunlit+=V(141,108,46)*lith+V(187,154,92)*edge*(.43f+lith)+V(58,39,29)*lith*S(9,0,abs(abs(v)-97));
       }
     }else sunlit*=1.21f;
     float coverage=(plain?.51f*sn(pi*u):.42f+.24f*lith)*fade;
     dim[o]+=white*(.25f*sat(coverage));
     add[o]+=sunlit*(.25f*fade);
   }
   for(int i=0;i<s.w*s.h;i++)s.color[i]=s.color[i]*(white-dim[i])+add[i];
 }
 void print(){
   V r=root(t);float x=px(t-2)*.77f+83;
   float y=410-253*S(14,36,t)+211*S(44,135,t);
   s.cam=View(s.W,s.H,{x-491+188*S(6,86,t),y+233,1386},{x,y,0},1.18f+.14f*S(13,40,t));
   s.shadows(1110,{1227,1313,734},{r.x,r.y+50,0},1.4f);
   gallery();aerialist();
   auto shade=[&](Surface a,int x,int y){
      if(a.mat==WINDOW)return a.c*.92f;
      V c=light(a,V(.35f,.3f,.41f),V(1.12f,.94f,.63f),V(.32f,.42f,.72f),V(1.34f,.64f,.34f),2.8f);
      if(a.p.z< -501){
        c=mix(c*.46f,V(27,30,60),.34f+.39f*S(-498,-1340,a.p.z));
      }else{
        c+=V(208,88,24)*p4(1-dot(a.n,a.view))*pos(dot(a.n,unit(V(-.43f,.62f,-.46f))));
        c+=a.c*V(.46f,.19f,.06f)*pos(-a.n.y);
        if(a.mat==FACE)c+=V(21,11,9);
      }
      return c*contact(x,y,9);
   };
   expose(shade,[](V){return V(33,21,51);});soft(1850,2310,.0033f,.98f);
   beams();
   finish(.32f,.027f,.25f,2.4f);
 }
};
inline void run(Stage&s){Sun(s).print();}
}
