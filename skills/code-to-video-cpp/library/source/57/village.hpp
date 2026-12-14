#pragma once
#include "cast.hpp"
namespace village{
using namespace cast;
constexpr V dark=rgb(0x26323b),stone=rgb(0xa69c88),ivory=rgb(0xffebc4),iron=rgb(0x424947),foam=rgb(0xdef4de),leaf=rgb(0x487237),rubber=rgb(0x212124),orange=rgb(0xff840b),red=rgb(0xe53b20),ocean=rgb(0x149793),lemon=rgb(0xf1bd27);
inline V paint(int i){
 V dye[]={red,lemon,ocean,rgb(0x356895),rgb(0xb5275e),rgb(0x5e8837),rgb(0xdb6225)};
 return dye[abs(i)%7];
}
inline void crossing(Film&s){
 for(int i=-13;i<=13;i++){
   float x=i*984;
   s.box({x,-87,0},{984,174,5360},rgb(0x847e70),WALL);
   for(int d:{-1,1}){
    for(int j=0;j<2;j++)s.box({x-246+j*492,48,d*2640.f},{488,114,302},stone*(1+.13f*randpm(i,d,j)),ARCH);
    s.box({x,47,d*4900.f},{980,103,4352},stone*1.17f,ARCH);
    s.box({x,5,d*2261.f},{984,9,76},ivory,LINE);
    s.box({x,5,d*2361.f},{984,9,27},lemon,LINE);
    if(abs(i)>2)s.box({x,5,0},{515,9,39},ivory,LINE);
   }
 }
 for(int k=-4;k<=4;k++){
  Local stripe(s,pose({-661+65.f*k,0,493.f*k},.04f));
  s.box({0,5,0},{2487,8,301},ivory*.92f,LINE);
 }
 for(float d:{-1.f,1.f})for(int i=-4;i<=5;i++){
  int id=i+14+13*d;
  float x=i*2750+443*d;
  Local block(s,pose({x,95,d*(d>0?5100:4630)},d<0?0:pi));
  float h=2481+152*randpm(id);
  V c=paint(id);
  s.box({0,h*.5f,0},{2724,h,1681},mix(c,ivory,.58f),ARCH);
  s.box({0,942,851},{2513,1704,61},dark,GLASS);
  for(int j=0;j<9;j++)s.box({j*291.f-1164,979,902},{51,1726,65},ivory,ARCH);
  s.box({0,1799,910},{2673,142,254},c,ARCH);
  s.box({0,h,0},{2810,114,1970},dark,ARCH);
  for(float dir:{-1.f,1.f}){
    for(int j=0;j<9;j++){
      Local tile(s,pose({0,h+93+64*(8-j),dir*111*j},dir*.506f*0,dir*.517f));
      s.box({0,0,0},{2790,52,149},mix(rgb(0xcb4b27),stone,noise(j,id)*.29f),ARCH);
      for(int k=-7;k<=7;k++)s.pipe({k*180.f,27,-73},{k*180.f,29,73},17,21,rgb(0xe67344),ARCH,5);
    }
  }
  s.pipe({-1418,h+653,0},{1418,h+653,0},80,80,rgb(0xdd6238),ARCH,8);
  if(id%2)s.box({818,h+594,11},{262,862,249},rgb(0xad673b),ARCH);
  for(int j=0;j<13;j++){
   V colour=j%2?ivory:c;
   float left=-1281+197*j;
   auto canvas=[&](float u,float v){
    float y=1913-322*v-66*sn(v*pi)+12*sn(pi*u);
    return V(left+u*197,y,851+1215*v);
   };
   s.grid(4,7,CLOTH,colour,198,998,canvas);
   s.grid(6,2,CLOTH,colour,197,232,[&](float u,float v){return canvas(u,1)-Y*v*(143+72*sn(pi*u));});
  }
  s.box({0,431,1671},{2598,621,629},rgb(0x85532d),ARCH);
  for(int k=0;k<5;k++){
   V col=k%2?leaf:(k%3?lemon:red);
   for(int r=0;r<3;r++)s.box({(k-2)*498.f,222+r*179.f,1990},{482,144,43},rgb(0xd28c4d),CLOTH);
   for(int j=0;j<12;j++)s.egg({(k-2)*499.f+(j%4)*107.f-152,778+28*noise(k,j),1510+(j/4)*119.f},{62,72,65},col*(.85f+noise(k,j)*.22f),MATTE,6,4);
  }
 }
 for(int i=-4;i<=4;i++){
  float x=i*2290+628;
  if(i%2){
   V p(x,89,-2891);
   s.lathe(p,{{144,0},{127,62},{72,312},{39,611},{27,1851},{123,1918}},iron,STEEL,12);
   s.lathe(p,{{113,1908},{171,2231}},ivory,MATTE,6);
   s.lathe(p,{{212,2229},{14,2411}},iron,METAL,6);
   for(int k=0;k<6;k++){V a=yaw(Z,k*tau/6);s.pipe(p+Y*1908+a*113,p+Y*2231+a*171,11,13,iron,METAL,5);}
  }
  for(float d:{-1.f,1.f}){
   V p(x,103,2673*d);
   s.lathe(p,{{97,0},{106,48},{62,72},{57,431},{74,474},{39,522},{0,532}},iron,METAL,10);
   s.lathe(p,{{61,334},{62,412}},ivory,CREAM,10);
  }
 }
}
inline void wheel(Film&s,V axle,float dist,V col,bool front=false){
 Local rim(s,pose(axle));
 auto circle=[](float u,float r){return V(cs(tau*u)*r,sn(tau*u)*r,0);};
 s.grid(44,7,STEEL,rubber,2112,130,[&](float u,float v){return circle(u,315+25*cs(v*tau))+Z*22*sn(v*tau);},true);
 for(float d:{-1.f,1.f}){
  s.thread([&](float u){return circle(u,292)+Z*14*d;},8.f,ivory,METAL,38,4);
  for(int i=0;i<11;i++){
   float a=(i+d*.25f)/11.f-dist/(tau*340);
   s.pipe(circle(a+.11f,32)+Z*43*d,circle(a,292)+Z*11*d,3,3,foam,STEEL,3);
  }
 }
 s.pipe(-Z*82,Z*82,29,29,col,STEEL,8);
 s.thread([&](float u){return circle(.006f+u*.439f,362);},16.f,col,METAL,19,5);
}
inline void shoe(Film&s,V p,V col,bool hero){
 Local shoe(s,pose(p));
 s.lathe({0,-27,0},{{110,-27,43},{121,-21,48},{117,4,46}},ivory,MATTE,hero?22:9,0,8,.69f);
 s.lathe({0,-22,0},{{119,-4,48},{112,13,48},{81,35,42},{51,46,37}},col,CLOTH,hero?24:10,0,8,.72f);
 if(hero){
  for(int k=0;k<3;k++)s.thread([&](float u){return V(16+k*21.f,24-6.f*k+3*sn(pi*u),74*u-37);},4.f,ivory,CLOTH,7,5);
  for(int i=0;i<9;i++)s.box({i*20.f-83,-48,42},{6,7,13},dark,MATTE);
  for(float d:{-1.f,1.f})s.thread([&](float u){return V(-103+140*u,1+7*sn(pi*u),d*44);},3.5f,ivory,CLOTH,16,6);
 }
}
inline void bike(Film&s,float t,int id,float direction,bool hero){
 float f=hero?min(.814f,t):t;
 float travelled=hero?13780*(f-sq(pos(f-.515f))/.598f):t*17900;
 float x=hero?travelled-6294:direction*(travelled-8950+id*2702+231*randpm(id,direction));
 if(!hero&&direction>0&&id<0){
  float stop=min(.814f,t);float lead=13780*(stop-sq(pos(stop-.515f))/.598f)-6294.f;
  float limit=lead+id*2611.f;
  float gap=pos(1-abs(limit-x)/1661.f);
  float newX=min(x,limit)-415*gap*gap;travelled+=newX-x;x=newX;
 }
 if(abs(x)>10031)return;
 float base=hero?478:791+213*randpm(id,0,direction);
 float width=hero?1094:991+102*noise(id);
 float z=direction*(base+width*g(x,-652,2015));
 float slope=-width*g(x,-652,2015)*2*(x+652)/sq(2015);
 float bank=.152f*sn((x+761)/1060)*g(x,0,2350);
 V col=hero?ocean:paint(id*3+12+direction),jersey=hero?red:paint(id*5+23+2*direction);
 Local frame(s,pose({x,0,z},(direction>0?0:pi)-atanf(slope),bank));
 V a(-526,340,0),b(541,340,0),c(0,309,0),d(-132,853,0),e(401,833,0);
 wheel(s,a,travelled,col);wheel(s,b,travelled,col,true);
 for(float dir:{-1.f,1.f}){
   for(V p:{d,c})s.pipe(a+Z*(dir*61),p,13,18,col,STEEL,6);
   s.pipe(b+Z*dir*59,e,17,24,col,STEEL,6);
 }
 for(auto edge:{std::pair{c,d},std::pair{d,e},std::pair{c,e}})s.pipe(edge.first,edge.second,23,24,col,STEEL,7);
 s.pipe(d,d+Y*109,17,21,foam,METAL,7);
 s.egg(d+Y*112,{122,42,67},rgb(0x74361f),CLOTH,10,6);
 s.pipe(e,e+V(-27,154,0),22,23,iron,METAL,7);
 s.pipe({374,987,-265},{374,987,265},18,18,ivory,METAL,7);
 s.pipe(c-Z*37,c+Z*37,90,90,dark,METAL,12);
 s.pipe(a+Y*32+Z*43,c+Y*84+Z*42,9,9,rubber,MATTE,4);
 float foot=hero?S(.752f,.884f,t):0;
 float pedal=travelled/953.f;
 V hip(-99+foot*72,1058-92*foot+17*cs(2*pedal),0);
 V p=hip+V(91+93*foot,112,-18*cs(pedal));
 {
   Local body(s,pose(p,pi*.5f,.451f+.179f*foot,.075f*sn(pedal)));
   s.lathe({},{{155,-131,126},{139,7,119},{168,207,123},{192,302,116},{129,345,86},{24,366,25}},jersey,CLOTH,hero?21:10);
   s.lathe({},{{151,21,127},{161,83,129}},ivory,CLOTH,hero?21:10);
   s.pipe({0,315,0},{0,445,41},51,42,rgb(0xeba779),FACE,7);
   {
     Local head(s,pose({0,443,32},-.32f*foot,-.249f+.412f*foot));
     simpleHead(s,rgb(0xe6a275),dark,id%3==1,hero);
     s.lathe({0,52,0},{{96,-15,127},{104,18,136},{82,57,112},{14,74,16},{0,75}},hero?lemon:ivory,STEEL,hero?26:12);
     for(int i=-1;i<=1;i++)s.egg({i*43.f,108,0},{11,16,73},hero?dark:jersey,MATTE,9,5);
   }
 }
 for(float side:{-1.f,1.f}){
   V wrist(376,996,side*225),shoulder=p+V(132,254,side*162);
   sleeve(s,shoulder,wrist,V(-.42f,-.75f,.44f*side),jersey,56,CLOTH,hero,264,241);
   s.egg(wrist,{47,51,39},dark,CLOTH,9,5);
   V crank=c+V(166*cs(pedal)*side,-166*sn(pedal)*side,side*141);
   s.pipe(c+Z*side*61,crank,16,12,ivory,METAL,5);
   s.box(crank,{86,16,101},dark,MATTE);
   V boot=crank+V(-28,63,0);
   if(hero&&side>0)boot=mix(boot,V(173,248,256),foot)+Y*102*sn(pi*foot);
   V ankle=boot+V(-31,36,0),root=hip+Z*side*86,knee=bone(root,ankle,X,482,481);
   legs(s,root,knee,ankle,dark,89,CLOTH,hero?14:8);shoe(s,boot,hero?red:dark,hero);
 }
}
inline void bag(Film&s,float t){
 float drop=S(.072,.263,t),reach=window(.264,.54,.671,.91,t);
 V p(-967+132*reach,866-400*drop,-157);
 V skin=rgb(0xcf8757);
 {
  Local body(s,pose(p,1.32f,.24f+.481f*drop+.149f*reach));
  s.lathe({},{{203,-105,188},{153,41,136},{186,334,117},{154,402,99},{47,413,51}},lemon,CLOTH,21,4,9);
  s.lathe({},{{171,204,141},{182,277,137}},red,CLOTH,18);
  s.pipe({0,369,9},{0,495,6},57,51,skin,FACE);
  Local face(s,pose({0,496,7},-.28f*drop,-.18f*drop));
  simpleHead(s,skin,dark,true,true);
  s.lathe({0,54,0},{{211,0,189},{201,17,174},{116,29,97},{104,86,95},{39,114,31},{0,116}},rgb(0xd89b53),CLOTH,28);
  s.lathe({0,80,0},{{119,-5,103},{113,22,96}},red,CLOTH,23);
 }
 V point(-575,814-463*drop,107);
 for(float d:{-1.f,1.f}){
  V wrist=point+V(-23,41,125*d);wrist=mix(wrist,V(-328,261,175*d-32),reach);
  V shoulder=p+V(116+147*drop,306-108*drop,d*149);
  if(len(wrist-shoulder)>521)wrist=shoulder+unit(wrist-shoulder)*521;
  sleeve(s,shoulder,wrist,V(-.5f,-1,.38f*d),lemon,62);
  hand(s,wrist,unit(wrist-shoulder),-Z*d,d,skin,.47f,0);
  V hip=p+Z*89*d,boot=V(-987+122*d,56,-177+d*187);
  V knee=bone(hip,boot+Y*45,X,418,417);
  legs(s,hip,knee,boot,dark,93,CLOTH,10);shoe(s,boot,dark,false);
 }
 {
  Local parcel(s,pose(point,0,.16f,-.11f-1.23f*drop));
  for(int i=0;i<4;i++){
   Local side(s,pose({},i*pi*.5f));V paper=rgb(0xbd7b38)*(1+.07f*randpm(i));
   s.grid(13,9,CLOTH,paper,297,378,[&](float u,float v){
     return V((u-.5f)*286,409*(v-.5f)-26*sn(21*u)*sq(v),146+11*sn(u*11+v)+v*v*drop*82);
   });
  }
  s.box({0,-191,0},{286,12,276},rgb(0xb26833),CLOTH);
 }
 // Per-fruit release clocks and ballistic arcs on a common sloping plane.
 for(int i=0;i<21;i++){
   bool last=i==0;
   float r=last?95:62+21*noise(i,7),start=last?.227f:.114f+noise(i,1)*.145f;
   if(t<start)continue;
   float t0=t-start,f=last?min(1.f,t0/(.884f-start)):t0;
   float x=last?mix(-476.f,3053.f,.762f*f+.238f*f*f):-513+106*randpm(i,2)+t0*(1264+2084*noise(i,3))+t0*t0*930;
   float z=last?mix(101.f,774.f,f)+190*sn(pi*f):121+92*randpm(i,4)+t0*2841*randpm(i,5);
   float h=706-316*S(.11,.279,start);
   float y=r+pos(h-30247*t0*t0)+pos(sn((t0-sqrt(h/30247))*37))*144*expf(-9*pos(t0-.14f))*S(.104,.137,t0);
   V p(x,y,z);
   s.egg(p,{r,r*.99f,r},orange*(.91f+.18f*noise(i,9)),GEM,14,9);
   V off=roll(Y,-x/r)*r;
   s.egg(p+off,{r*.21f,r*.15f,r*.21f},leaf,MATTE,6,4);
 }
}
inline V surface(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 V sun=unit(s.light.f.p-p),sky=unit(V(-.33f,.84f,-.35f));
 float h=s.pcf(p,15,1.1f),k=pos(dot(n,sun)),edge=1-dot(n,v);
 float sheen=shiny(dot(unit(v+sun),n));
 V col=c*(V(.37f,.41f,.51f)+V(.95f,.818f,.571f)*(k*h)+white*(.117f*pos(dot(n,sky))+.09f*pos(-n.y)));
 col+=V(81,68,48)*(sheen*(.4f+.6f*h)+sq(edge)*.51f);
 if(m==METAL||m==GEM||m==STEEL)col+=V(160,125,85)*(gleam(dot(n,unit(v+sun)))*h+shiny(dot(n,unit(v+sky)))*.54f);
 if(m==GEM)col+=V(45,8,0);
 if(m==WALL||m==LINE){
  float mark=.093f*fBm2(p.x*.019f,p.z*.021f)+.064f*fBm2(p.x*.004f,p.z*.005f);
  col*=1+mark;
 }
 if(m==ARCH)col*=.96f+.08f*noise(int(u*.034f),int(w*.034f));
 return col;
}
inline void act(Film&s){
 float t=s.t,in=S(.38f,.965f,t),track=S(.20f,.905f,t);
 V target(-431+3467*track,557-297*in,222+546*track);
 V eye=target+V(-1354+1885*track,9840-8123*in,8621-6711*in);
 s.cam=View(s.W,s.H,eye,target,1.042f+.103f*in,V(-.187f+.116f*in,1,0));
 s.shadows(1856,{-10661,13641,10227},target,1.31f+2.19f*in);
 crossing(s);bag(s,t);
 for(int k=-5;k<=5;k++)for(int dir:{-1,1}){
   if(dir==1&&(k==1||k==0))continue;
   bike(s,t,k,dir,false);
 }
 bike(s,t,0,1,true);
 s.expose([&](Surface a,int x,int y){return surface(s,a);});
 s.contact(148,.61f);
 if(!s.control)s.lens([&](int x,int y,float q){
  V p=eye+s.ray(x*s.ss+1,y*s.ss+1)/max(1e-6f,q);
  float tilt=(p.z-target.z)-.59f*(p.y-target.y)+.084f*(p.x-target.x);
  return tilt*(.0036f+.0048f*in)*len(eye-target)*q;
 },32,24);
 s.flare(.046f,7,221);
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
   V c=s.color[i];float vignette=1-.49f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
   s.color[i]=mix(grey(luma(c)),c,1.20f)*1.14f*vignette-grey(7);
 }
}
}
