#pragma once
#include "tools.hpp"
namespace studyD {
struct Lode: Film {
 V gold=rgb(0xe29738),amber=rgb(0xffb822),brass=rgb(0x975825),dark=rgb(0x151232),red=rgb(0x8f2b2b);
 struct Gem {V p,n,hue;float r;};
 Gem stones[3]={
   {{-290,146,51},unit(V(.71f,.67f,.25f)),V(121,58,201),93},
   {{97,474,-24},unit(V(-.27f,-.95f,.18f)),V(101,45,181),93},
   {{295,333,26},unit(V(-.914f,-.34f,.21f)),V(77,55,197),109}};
 V centre={138,267,-50};
 float tipping,tilt;
 Lode(Stage&s):Film(s){
    tipping=window(6,41,89,126,t);
    float a=plain?54.f:109.f;
    tilt=-.055f+.37f*S(a,a+9,t)+.105f*g(t,a+11,4)-.075f*g(t,a+17,5)+.023f*g(t,a+24,6);
 }
 V tray(int d)const{return centre+xy(tilt)*176*d+V(0,-171,75);}
 Frame helmet(float f){
   float q=window(4,42,90,126,f);
   float a=-.13f-1.49f*q+.087f*sn(f*.26f)*window(23,42,80,96,f);
   V target(-116,332,4);
   Frame h=pose({},0,-.23f,a);
   h.p=target-h.dir({97,0,0})+V(-78,41,0)*(1-q);
   return h;
 }
 void mine(){
   for(int i=-4;i<=4;i++){
     V p(i*233,0,-416);
     V support=unit(V(i%2?.28f:-.28f,1,0));
     V c=V(74,40,54);
     rod(p,p+support*966,14,c,ARCH,6);
     for(int j=0;j<5;j++){
        V a=p+support*(j*152);
        rod(a,a+X*239,8,c,ARCH,6);
        rod(a,a+V(230,154),6,c,ARCH,6);
        if((i+j)%3==0){
          rod(a,a-Y*47,2,c,ARCH,6);
          egg(a-Y*49,{8,16,8},V(184,99,24),WINDOW,12,8);
        }
     }
   }
   for(int i=0;i<46;i++){
     V a(-1040+2020*noise(i,61),-161,-426-400*noise(i,4));
     V b=a+V(194*randpm(i,38),236+729*noise(i,18),0);
     float r=43+96*noise(i,811);
     V c=mix(V(27,28,84),V(114,67,146),noise(i,5));
     pole(a,b,r,r*.64f,c,WALL,6);
     pole(b,b+unit(b-a)*r*1.4f,.64f*r,1,c*.89f,WALL,6);
     if(i%4==0)rod(a+Z*r,b+Z*r*.64f,2.3f,V(127,92,180),WINDOW,5);
   }
   box({0,-75,0},{2137,149,1190},rgb(0x261735),FLOOR);
   for(int i=0;i<326;i++){
     V a(randpm(i,622)*834,0,randpm(i,133)*383);
     if(abs(a.x)<298&&abs(a.z)<99)continue;
     float h=7+39*noise(i,18);
     Local l(s,pose(a,i,.05f*sn(i),.47f*sn(91*i)));
     pole(O,Y*(h*1.3f),h*.9f,h*.7f,stones[i%3].hue*.47f,ARCH,5);
     pole(Y*(h*1.3f),Y*2.34f*h,h*.7f,1.f,stones[i%3].hue*.63f,ARCH,5);
   }
 }
 void prism(Gem stone,float L=440,float z=1){
    Frame local=alignY(stone.p,stone.n,X);Local l(s,local);
    float r=stone.r;V c=stone.hue;
    V a[7],b[7],d[7],e[7];
    for(int i=0;i<=6;i++){
       float angle=tau*i/6+.19f;
       a[i]=xz(angle)*r;
       b[i]=xz(angle)*(r*1.48f)-Y*r*(.54f+.19f*sn(2*angle));
       d[i]=xz(angle)*(r*1.58f)-Y*L;
       e[i]=xz(angle)*(r*.91f)+Y*3;
    }
    for(int i=0;i<6;i++){
       V glow=mix(c,V(226,174,248),.16f+.21f*noise(i,6));
       quad(O,e[i],e[i+1],e[i+1]*.49f,glow,ICE);
       quad(e[i],a[i],a[i+1],e[i+1],glow*1.47f,GEM);
       quad(a[i],b[i],b[i+1],a[i+1],c*(.72f+.49f*noise(i)),ICE);
       quad(b[i],d[i],d[i+1],b[i+1],c*(.59f+.44f*noise(i,2)),ICE);
       rod(a[i],a[i+1],1.5f*z,glow*1.8f,WINDOW,5);
       rod(b[i],b[i+1],1.6f*z,glow*1.52f,WINDOW,5);
       rod(a[i],b[i],1.67f*z,glow*1.63f,WINDOW,5);
       for(int j=0;j<8;j++){
          float u=j*.122f;
          V A=mix(b[i],b[i+1],u),B=mix(d[i],d[i+1],u);
          V n=unit(A+Y*r*.5f);
          rod(A+n,B+n,(j?.41f:1.4f)*z,glow*(j?.66f:1.37f),WINDOW,5);
       }
    }
 }
 void balance(){
    V base(138,0,-50);
    for(int j=0;j<4;j++)rod(base+Y*j*7,base+Y*(j+1)*7,83-11*j,j%2?bronze():gold,METAL,38);
    profile(base+Y*24,centre,[&](float u){float w=cue(u,{{0,38},{.18f,15},{.76f,11},{1,26}});return V(w,w);},gold,METAL,22,19);
    for(int j=0;j<8;j++){
       V a=base+Y*(42+j*24);
       ring(a,X,Z,14+8*p4(1-j/7.f),2.2f,bronze(),METAL);
    }
    V direction=xy(tilt);
    for(int i:{-1,1}){
       V a=centre+direction*176*i;
       beam(centre,a,11,13,gold,METAL);
       V b=centre+Y*36;
       cord(a,a-direction*89*i+Y*8,b+direction*75*i,b,3.6f,6,gold,METAL);
       ring(a,X,Y,11,3,amber,METAL);
       V p=tray(i);
       for(int j:{-1,1}){
          V hit=p+V(83*j,30,4);
          V b=a+X*(51*j)+Z*79;
          cord(a,b+Y*22,hit+Y*75,hit,1.9f,2.4f,gold,METAL);
          for(int l=0;l<6;l++)bead(cubic(a,b+Y*22,hit+Y*75,hit,l/6.f),3,brass,METAL,9);
       }
       // Concave dish and rounded lip with a small pointer directly under the fulcrum.
       s.grid(48,12,METAL,[&](float u,float v){
          V n=xz(u*tau);return Point(p+n*v*89+Y*sq(v)*29,mix(brass,amber,v),u*531,v*86);
       },true);
       ring(p+Y*29,X,Z,89,4,gold,METAL,48,9);
       ring(p+Y*23,X,Z,84,3,bronze(),METAL,48,9);
       egg(p-Y*4,{17,8,17},gold,METAL);
       if(i==1){
          rod(p,p+Y*45,46,bronze(),METAL,27);
          pole(p+Y*43,p+Y*57,45,16,gold,METAL,25);
          bead(p+Y*67,18,gold,METAL);
          ring(p+Y*26,X,Z,46,3,gold,METAL);
       }
    }
    V hub=centre+Z*11;
    pole(hub,hub+Z*20,34,34,bronze(),METAL,36);
    ring(hub+Z*23,X,Y,31,3,gold,METAL);
    for(int i=0;i<20;i++){
       V v=xy(i*tau/20);
       rod(hub+v*23+Z*21,hub+v*29+Z*21,1,gold,METAL,6);
    }
    pole(hub+Z*23,hub+Z*23+xy(pi*.5f+tilt*3)*29,4,1,red,CLOTH);
    bead(hub+Z*25,6,gold,METAL);
 }
 V bronze()const{return V(104,48,27);}
 void tipped(){
   Frame h=helmet(t);
   V hand=h(-41,-97,63);
   V sleeve=hand+V(-367,43,-9),wrist=hand+V(-96,18,8);
   limb(sleeve,wrist,77,44,rgb(0x283751),CLOTH,.08f);
   Frame sleeveTop=alignY(wrist,wrist-sleeve);
   for(int j=0;j<5;j++)ring(wrist-sleeveTop.y*(j*9),sleeveTop.x,sleeveTop.z,48+1*j,4,j%2?red:gold,j%2?CLOTH:METAL,26,6);
   cord(wrist,wrist+X*35,hand-X*42,hand,43,34,red,CLOTH);
   Local l(s,h);
   s.grid(48,20,METAL,[&](float u,float v){
      float a=v*pi*.46f;
      return Point(xz(tau*u)*(99*sn(a))-Y*(90*cs(a)),mix(brass,amber,v),u*615,v*154);
   },true);
   for(int i=0;i<14;i++){
      V v=xz(tau*i/14);
      arc(O,v,-Y*.91f,99,2.3f,.109f,1.45f,gold,METAL,12,6);
   }
   band({0,-11,0},X,Z,104,32,8,0,tau,gold,METAL,56);
   ring({0,-7,0},X,Z,119,3,gold,METAL,56);
   ring({0,-25,0},X,Z,97,4,dark,STEEL,56);
   // Helmet lamp with concentric glass prismatic lens.
   V p(0,-37,94);
   rod(p-Z*4,p+Z*28,31,bronze(),METAL,26);
   ring(p+Z*28,X,Y,31,5,gold,METAL);
   egg(p+Z*32,{29,29,9},V(277,185,76),WINDOW,26,13);
   for(float r:{14.f,21.f})ring(p+Z*40,X,Y,r,1.5f,brass,METAL,26);
   // Finger grip against the rim, thumb pressing the underside.
   egg({-53,-85,56},{44,34,31},red,CLOTH,24,16);
   for(int j=0;j<4;j++){
      V a(-70+j*17,-85,67),b(-80+j*16,-52,79);
      cord(a,a+V(-6,22,15),b+V(4,12,14),b,11,8,red,CLOTH,12,8);
      cord(a+Z*11,a+V(0,19,25),b+V(4,9,17),b+Z*3,1.2f,1,brass,METAL,12,6);
   }
   cord({-73,-89,53},{-98,-85,41},{-112,-54,46},{-99,-41,51},17,12,red,CLOTH,14,10);
 }
 void grain(V a,float r,float spin,int j,bool heavy){
    V col=heavy?V(11,10,24):mix(V(211,212,255),V(255,251,207),noise(j,4));
    Local l(s,pose(a,spin,spin*.71f,spin*1.31f));
    V v[6];for(int i=0;i<=5;i++)v[i]=xz(i*tau/5)*r*(.93f+.21f*noise(j,i%5))+Y*r*randpm(j,i%5)*.23f;
    for(int d:{-1,1})for(int i=0;i<5;i++){
      V top=Y*d*r*(d>0?1.1f:.87f);
      quad(top,v[i],v[i+1],(v[i+1]+top)*.5f,col*(.72f+.29f*noise(j,i)),heavy?INK:GRAIN);
    }
    if(heavy){
       for(int i=0;i<5;i++)rod(v[i],v[i+1],.87f,gold,METAL,5);
       ring({0,3,0},X,Z,r*.76f,1.3f,gold,METAL,12,5);
    }
 }
 // Predict each grain's flight twice. Change basin only for a clear distance advantage.
 int capture(V p,V v){
    int best=-1;
    for(float dt:{8.f,16.f}){
      V forecast=p+v*dt-Y*.105f*dt*dt;
      float low=1e6f;
      int choice=0;
      for(int i=0;i<3;i++){
        float L=len(stones[i].p-forecast)+(i==best?-36.f:0);
        if(L<low){low=L;choice=i;}
      }
      best=choice;
    }
    return best;
 }
 void pebbles(){
   constexpr int count=234;
   int slots[3]={};
   for(int j=0;j<=count;j++){
      bool heavy=j==count;
      float birth=heavy?87:27+58*j/float(count);
      float age=t-birth;
      Frame h=helmet(birth);
      float u=randpm(j,17),r=heavy?27.f:6.1f+noise(j)*4.3f;
      V p=h(91,0,u*31);
      V v(10.1f+16*randpm(j,19),-4.5f+8*randpm(j,22),randpm(j,27)*3);
      int i=capture(p,v);
      int n=slots[i]++;
      float spin=noise(j)*tau;
      if(age<0){
        Frame now=helmet(t);
        float turn=S(-21,-2,age);
        V rest=xz(j*2.39996f)*(heavy?0:79*sqrt(noise(j,34)))-Y*(heavy?43:13+29*noise(j,61));
        V q=now(mix(rest,V(91,0,u*31),turn*turn));
        grain(q,r,spin+j*.12f,j,heavy);continue;
      }
      V normal=Y,dest;
      float arrival;
      if(heavy||plain){
         float angle=2.39996f*j;
         float rr=heavy?0.f:66*sqrt(frac(j*.618034f));
         dest=tray(-1)+xz(angle)*rr+Y*(r+sq(rr/89)*29+(heavy?(plain?49.f:0.f):14*noise(j,18)+j*.076f));
         arrival=22;
         float f=sat(age/arrival);
         p=mix(p,dest,f)+Y*(111*f*(1-f))+Z*31*sn(pi*f)*u;
      }else{
         Gem gem=stones[i];normal=gem.n;
         Frame f=alignY(gem.p,normal,X);
         float radius=.756f*gem.r*sqrt(((n%63)+.55f)/63.f);
         V at=xz(2.4f*n)*radius;
         float pile=3+4*(1-radius/gem.r)+r+noise(j,2)*3+(n/63)*14;
         dest=f(at+Y*pile);
         arrival=20+len(dest-p)*.033f;
         float u=sat(age/arrival);
         V mid=p+v*6;
         p=cubic(p,mid,dest+normal*119+Y*(37*randpm(j,83)),dest,u);
      }
      float post=pos(age-arrival);
      p+=normal*((heavy?31.f:23.f)*abs(sn(.48f*post))*expf(-.165f*post));
      grain(p,r,spin+.17f*min(age,arrival)+.73f*(1-expf(-.24f*post)),j,heavy);
   }
 }
 V shade(Surface a,int x,int y){
    if(a.mat==WINDOW)return a.c;
    V p=a.p,n=a.n,v=a.view;
    float h=pos(dot(n,v)),r=sq(1-h);
    if(a.mat==ICE){
       V q=p+v*82+n*68;
       float v0=fb(q.x*.012f+q.z*.021f,q.y*.033f)+.41f*fb(q.y*.05f,q.z*.073f+q.x*.07f);
       float fissure=tile((q.y*.64f+q.x*.27f+q.z*.73f)*.031f+.099f*v0);
       V c=a.c*(.46f+.32f*v0+pos(dot(n,unit(V(.49f,.76f,.17f))))*.63f);
       c+=V(101,67,189)*sq(r)+V(69,111,175)*S(.388f,.492f,fissure)*(.44f+.69f*r);
       c+=V(128,83,208)*p8(pos(dot(n,unit(V(-.72f,.42f,.58f)))));
       V r0=n*(2*dot(n,v))-v;
       c+=V(218,126,61)*bell((r0.y+.35f+q.z*.0006f)*9)*(.64f+.32f*v0);
       c+=V(18,101,196)*S(.07f,.52f,r0.y)*(.61f+.54f*v0);
       float band=tile(q.x*.0033f+q.y*.0028f+.09f*sn(q.z*.052f));c+=V(56,24,106)*S(.37f,.46f,band);
       return c*contact(x,y,15);
    }
    V c=light(a,V(.31f,.24f,.44f),V(.94f,.69f,.44f),V(.31f,.46f,.77f),V(1.24f,.45f,.56f),2.21f);
    if(a.mat==INK)c=a.c*.89f+V(52,71,118)*r+V(58,46,79)*p32(pos(dot(n,unit(v+unit(V(-1,1,1))))));
    if(a.mat==GRAIN)return (a.c*(.81f+.37f*pos(n.y)+.14f*pos(n.x))+V(82,55,127)*r)*(.51f+.49f*contact(x,y,9));
    if(a.mat==METAL)c*=.77f;
    if(a.mat==FLOOR)c+=V(36,18,77)*(.8f+.32f*fb(p.x*.03f,p.z*.24f));
    if(a.mat==WALL)return c*.66f+V(17,12,34);
    return c*contact(x,y,14);
 }
 void print(){
   float settle=S(74,137,t);
   s.cam=View(s.W,s.H,{143-177*t/143,463,1417-116*settle},{-17,264-24*settle,0},1.29f);
   s.shadows(1309,{-456,889,936},{19,213,0},1.12f);
   mine();for(auto gem:stones)prism(gem);balance();tipped();pebbles();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V){return V(12,9,36);});
   soft(1630-211*settle,1890-211*settle,.0048f,.97f);
   finish(.29f,.019f,.32f,2.3f);
 }
};
inline void run(Stage&s){Lode(s).print();}
}
