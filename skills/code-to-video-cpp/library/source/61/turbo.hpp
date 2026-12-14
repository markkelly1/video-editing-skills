#pragma once
#include "luggage.hpp"
namespace turbo {
inline void turbine(Film&s){
 Frame main=nozzle(s.t);
 Local engine(s,main);
 // Swept wing skin and pylons. The nozzle sits forward of the flap hinge.
 s.grid(54,18,WAX,whitecoat,18000,3240,[&](float u,float v){
   float x=-9110+17618*u;
   return V(x,1729+abs(x)*.062f+181*sn(v*tau),-1727+abs(x)*.318f-2731*cs(v*tau));
 });
 for(int i=-4;i<=4;i++){
   V p(1867*i,1642+abs(1867*i)*.062f,941+abs(1867*i)*.318f);
   s.egg(p,{142,127,556},ash,STEEL,12,8);
 }
 s.grid(12,11,STEEL,whitecoat,2146,691,[](float u,float v){
  return V(-204+408*sn(u*tau)+181,913+931*v,-1631+1314*cs(u*tau)+616*v);
 },true);
 // Each lathed section uses the engine axis as local Y.
 {
  Local axial(s,pose({},0,pi*.5f));
  s.lathe({},{{914,-473},{1023,-498},{1129,-744},{1187,-1290},{1214,-2117},{1198,-2773},{1151,-3025},{1082,-3071},{1010,-2962}},cyan,WAX,99);
  s.lathe({},{{947,-465},{1046,-533},{1105,-668},{1126,-736}},nickel,METAL,99);
  s.lathe({},{{1128,-735},{1154,-928}},marine,STEEL,99);
  s.lathe({},{{1189,-1271},{1196,-1434}},whitecoat,WAX,99);
  s.lathe({},{{1204,-1579},{1208,-1612}},sunny,METAL,99);
  s.lathe({},{{1196,-2596},{1186,-2801},{1120,-3022}},nickel,METAL,99);
  s.lathe({},{{961,-469},{946,-674},{919,-1274},{884,-1398},{0,-1397}},marine*.52f,STEEL,84);
  s.lathe({},{{657,-1233},{658,-939},{614,-583},{581,-445},{536,-284}},ash,STEEL,83);
  s.lathe({},{{596,-464},{579,-372},{546,-271}},marine,STEEL,83);
  s.lathe({},{{562,-354},{548,-257},{537,-126},{485,40},{454,32},{446,-392},{208,-392}},nickel,METAL,83);
  s.lathe({},{{557,-293},{545,-181}},black,STEEL,83);
  s.lathe({},{{528,-95},{525,-86}},black,STEEL,83);
  s.lathe({},{{461,23},{452,-44},{432,-330},{251,-348}},black,STEEL,68);
  s.lathe({},{{271,-437},{278,-249},{249,-31},{208,166},{146,296},{90,364},{11,427},{0,430}},ash,STEEL,65);
  s.lathe({},{{191,209},{165,263}},black,STEEL,65);
  s.lathe({},{{146,297},{95,361},{28,414},{0,427}},nickel,METAL,65);
  for(int k=0;k<19;k++){
    float a=k*tau/19;
    s.grid(8,6,STEEL,ash*.58f,303,104,[&](float u,float v){
     float angle=a+.093f*sq(u)+.077f*v;
     return V((611+346*u)*sn(angle),-818+177*v+54*sn(pi*u),(611+346*u)*cs(angle));
    });
  }
  for(int k=0;k<42;k++){
    float a=tau*k/42+.54f*s.t+2.21f*sq(s.t);
    s.grid(6,5,METAL,ash*.54f,196,98,[&](float u,float v){
      float angle=a-.19f*u+.087f*v;
      return V((264+166*u)*sn(angle),-247+97*v,(264+166*u)*cs(angle));
    });
  }
  for(int i=0;i<58;i++){
   float a=tau*i/58;
   V d(sn(a),0,cs(a));
   s.egg(d*1025-Y*518,{13,13,13},black,STEEL,6,4);
   s.egg(d*521-Y*65,{8,8,8},black,STEEL,6,4);
   s.pipe(d*580-Y*441,d*545-Y*282,3,4,black,STEEL,5);
  }
  for(int i=0;i<12;i++){
   V d(sn(tau*i/12),0,cs(tau*i/12));
   s.thread([&](float u){return d*(1189+28*sn(pi*u))-Y*(1288+1450*u);},4.f,marine,STEEL,13,5);
  }
 }
}
inline void commuter(Film&s,V offset,float yawPlane,V tail){
 Local distant(s,pose(offset,yawPlane));
 s.grid(43,18,WAX,whitecoat,19201,5139,[&](float u,float v){
   float a=tau*v,r=1241*sqrtf(pos(1-powf(abs(u*2-1),4.63f)));
   return V((u-.5f)*20583,2389+873*hill(u)+r*sn(a),r*cs(a));
 });
 s.grid(12,8,WAX,tail,4692,3902,[](float u,float v){
  return V(5653+(4656-2752*v)*u+2632*v,3293+4470*v,89*sn(pi*u));
 });
 for(int j=0;j<3;j++){
  s.grid(19,7,WAX,j==1?whitecoat:sunny,4351,322,[&](float u,float v){
    float t=.29f+j*.081f+.046f*v+.14f*sq(u);
    return V(5653+(4656-2752*t)*u+2632*t,3293+4470*t,117);
  });
 }
 for(int i=-13;i<12;i++){
  float x=i*534.f,r=1251*sqrtf(pos(1-powf(abs(x/10291),4.63f)));
  s.egg({x,2607+708*hill(.5f+x/20583),r-39},{113,163,61},marine,GLASS,7,5);
 }
 for(int j=0;j<4;j++){
  s.grid(8,4,GLASS,marine,364,327,[&](float u,float v){
    float x=-9913+392*j+358*u+184*v;
    float t=.5f+x/20583,y=141+308*v;
    float r=1243*sqrtf(pos(1-powf(abs(t*2-1),4.63f)));
    return V(x,2389+y,sqrt(pos(r*r-y*y))+19);
  });
 }
 s.egg({1537,2185,2544},{2320,169,6150},nickel,WAX,21,9);
 s.egg({-1011,1432,3616},{1539,795,768},tail,WAX,22,13);
 for(float d:{-1.f,1.f}){
  s.pipe({d*5191,1729,0},{d*5191,330,0},127,131,marine,STEEL);
  s.egg({d*5191,483,0},{263,326,201},marine,STEEL,12,8);
  s.egg({d*5191,368,0},{373,372,325},black,CLOTH,12,9);
 }
}
inline void airport(Film&s){
 s.grid(132,57,WALL,ash,72000,49000,[](float u,float v){return V((u-.5f)*72000,0,8918-v*48000);});
 for(int i=-6;i<=6;i++){
  for(int k=0;k<3;k++){
   V p(i*2617.f,0,-14383+4586*k);
   s.lathe(p,{{94,0},{91,127},{43,179},{24,281}},marine,STEEL,8);
   s.egg(p+Y*283,{71,64,71},k==0?V(98,297,489):k==1?V(407,131,51):V(471,330,184),LAMP,8,6);
  }
 }
 for(int k=-8;k<=1;k++){
   Local concourse(s,pose({k*3196.f-3112,0,-25621-490.f*k},-.152f));
   s.box({0,2123,-191},{3212,4330,621},marine,WALL);
   for(int i=-2;i<=2;i++)for(int j=0;j<4;j++){
     V pane(641*i,1146+881*j,144);
     s.box(pane,{611,828,58},mix(marine,ash,.18f+.29f*noise(i,j,k)),GLASS);
     if(j%2&&noise(i,k,j)<.47f)s.box(pane+V(0,221,63),{363,37,26},V(311,196,87),LAMP);
   }
   for(float sign:{-1.f,1.f}){
    s.pipe({1336*sign,0,378},{0,2839,392},116,97,whitecoat,STEEL);
    s.pipe({0,2839,395},{1354*sign,4266,1182},97,76,whitecoat,STEEL);
   }
   s.pipe({0,0,392},{0,3891,405},112,131,whitecoat,STEEL);
   s.box({0,4275,415},{3226,119,2051},nickel,METAL);
 }
 commuter(s,{12231,0,-33577},.24f,marine);
 commuter(s,{-19548,0,-21913},-.135f,grape);
 for(int i=-3;i<=3;i++){
   if(i==1)continue;
   V p(i*10355+1854,0,-25892);
   s.pipe(p,p+Y*7389,97,51,ash,STEEL);
   for(int j=-1;j<=1;j++)s.box(p+V(j*298,7222,0),{235,274,168},nickel,METAL);
 }
}
inline V colour(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP||m==GLINT)return c;
 V sun=unit(V(1,.484f,-.69f)),shine=unit(V(.12f,.49f,.71f));
 V bounced=unit(V(-.61f,-.43f,.69f)),r=n*(2*dot(n,v))-v;
 float soft=pos(dot(shine,n)),hot=pos(dot(sun,n)),edge=hill(1-dot(n,v));
 float shadow=s.pcf(p,17,1.39f);
 if(m==WALL&&p.y<.1f){
  float grain=fBm2(p.x*.094f,p.z*.071f)+.46f*fBm2(p.x*.026f,p.z*.021f);
  c=V(93,94,101)*(.938f+grain*.118f);
  float lane=abs(p.z+1861+.336f*p.x);
  float footprint=max(7.f,(s.cam.f.p.z-p.z)*s.ss/(s.cam.lens*max(.061f,v.y)));
  float paint=S(174+footprint,174-footprint,lane)+S(39+footprint,39-footprint,abs(lane-307));
  c=mix(c,V(249,183,48)*(.91f+.12f*grain),sat(paint));
  c=mix(c,whitecoat,S(76+footprint,76-footprint,abs(p.z+5632)));
  if(frac(p.x/4394)<.57f)c=mix(c,whitecoat,S(224+footprint,224-footprint,abs(p.z+9369)));
  float joint=min(abs(frac(p.x/5512)-.5f),abs(frac(p.z/3741)-.5f));
  c*=.651f+.349f*S(.001f,.003f,joint);
  V base=c*(V(.371f,.441f,.562f)+V(.72f,.46f,.208f)*shadow);
  float spec=g(r.x,.224f,.11f)*(.4f+.17f*grain);
  base+=V(164,86,39)*(spec*shadow);
  float cx=p.x-3430+7157*s.t;
  float occlude=g(p.z,-4546-68*sn(s.t*4),724)*g(frac((cx+1239)/2479),.5f,.412f)*S(-1696,-653,cx)*S(9216,7199,cx);
  base*=1-.746f*occlude;
  return mix(base,V(243,175,133),S(-4197,-32100,p.z)*.64f);
 }
 V light=V(.298f,.352f,.463f)+V(.53f,.542f,.48f)*soft+V(1.13f,.674f,.344f)*(hot*shadow)+V(.253f,.149f,.088f)*pos(dot(n,bounced));
 V col=c*light;
 if(m==CLOTH)col*=.976f+.062f*fBm2(u*.144f,w*.133f);
 if(m==METAL||m==STEEL||m==GLASS){
  float strip=S(-.14f,-.081f,r.y)*S(.392f,.264f,r.y),fres=1-dot(n,v);
  V env=mix(V(44,38,43),V(77,111,143),S(-.32,.81,r.y));
  env+=V(257,154,72)*strip+V(103,117,143)*g(r.y,.67f,.083f);
  env+=V(411,212,128)*shiny(dot(r,sun))*shadow;
  col=mix(col,env*(.194f+luma(c)*.0047f),m==METAL?.65f:m==GLASS?.73f:.302f+.11f*fres);
 }
 col+=V(155,87,44)*(edge*.73f+shiny(dot(n,unit(sun+v)))*shadow*.76f);
 if(m==WAX||m==CREAM)col+=V(138,163,172)*(shiny(dot(n,unit(shine+v)))+.37f*edge);
 float weather=S(-5542,-42005,p.z);
 return mix(col,V(237,178,149),weather*.72f);
}
inline void act(Film&s){
 float t=s.t,go=S(.161,.912,t);
 V eye(-331*go,1359-342*go,10037);
 V target(-163-833*go,1252-307*go,-2368);
 s.cam=View(s.W,s.H,eye,target,1.571f+.238f*go);
 s.shadows(1782,{16311,8531,-13821},{-243,875,-3100},1.31f);
 airport(s);int n0=s.tri.size();procession(s);int n1=s.tri.size();turbine(s);
 s.raster<true>();
 auto geometry=std::move(s.tri);
 Image apron(s),carts(s),plane(s);
 auto shader=[&](Surface a){return colour(s,a);};
 s.tri.assign(geometry.begin(),geometry.begin()+n0);apron.shoot(true,shader);
 s.tri.assign(geometry.begin()+n0,geometry.begin()+n1);carts.shoot(false,shader);
 s.tri.assign(geometry.begin()+n1,geometry.end());plane.shoot(false,shader);
 Exhaust media(s);media.develop(apron,carts,plane);
 s.contact(249,.63f);
 s.lens([&](int,int,float z){return 3.21f*(1-z*mix(10437.f,14380.f,S(.037,.476,t)));},13,14);
 s.flare(.169f,13,183);
 grade(s,{1.103f,1.084f,1.094f},.52f,2.04f,9);
}
}
