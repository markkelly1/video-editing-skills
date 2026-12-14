#pragma once
#include "shavings.hpp"
namespace planer{
// Annular extractor. An open central sight glass, six inlet shoes, and six
// curved gates that nest underneath the shoes on one rotating race.
inline void duct(Film&s){
 float t=shutter(s.t),period=tau/slots;
 auto face=[&](float start,float end,V col,Material material,std::initializer_list<V> knots,int n=22){
  s.grid(n,knots.size()-1,material,[&](float u,float v){
    V k=knots.begin()[int((knots.size()-1)*v+.5f)];
    return Point(vector2(mix(start,end,u))*k.x+Z*k.y,col,k.x,u*(end-start)*k.x);
  });
 };
 auto spoke=[&](float a,float r,float z){return vector2(a)*r+Z*z;};
 auto hook=[&](float a,float b,float r,float z,float width,V col,Material m,int n=32){
  s.thread([&](float u){return spoke(mix(a,b,u),r,z);},width,col,m,n,9);
 };
 auto bolt=[&](float a,float r,float z,float w){
  Local fix(s,pose(spoke(a,r,z),0,pi*.5f));
  s.lathe({},{{1.2f*w,-.8f},{1.21f*w,.03f},{w,.4f},{.71f*w,.45f}},night,STEEL,14);
  s.lathe({},{{.84f*w,.2f},{.87f*w,1.02f},{.74f*w,1.22f},{.05f,1.22f}},brass,METAL,6);
  s.box({0,1.23f,0},{1.32f*w,.04f,.41f},night);
 };
 // Outflow manifold behind the outer brass scallops. A spiral wire
 // reinforces the canvas exhaust hose on the right of the frame.
 s.egg({97,3,-19},{28,28,25},teal,STEEL,24,14);
 {
  Local attach(s,pose({114,14,-19},0,0,-.31f));
  s.lathe({},{{24,-14},{23,-9},{24,2},{22.4f,5},{18,6}},teal,STEEL,39);
  s.lathe({},{{23,2.7f},{24.3f,3.4f},{24.3f,6.7f},{22.3f,7.4f},{20,7.4f}},brass,METAL,41);
 }
 auto hose=[&](float u){return cubic(V(115,11,-19),V(132,55,-19),V(91,73,-29),V(167,173,-28),u);};
 s.thread(hose,19.6f,iron*.63f,CLOTH,52,26);
 s.thread([&](float u){
  float a=24*tau*u;
  V n=unit(cross(hose(u+.001f)-hose(u-.001f),Z));
  return hose(u)+(n*sn(a)+Z*cs(a))*20;
 },1.18f,brass*.58f,METAL,580,7);
 for(int d:{-1,1}){
  V mid=V(d*163.f,-31,-36);
  s.box(mid,{178,21,18},teal,STEEL);
  s.box(mid+V(0,-12,5),{177,4,10},copper,METAL);
  for(int j=0;j<7;j++)s.egg({d*(106+11.f*j),-31,-26},{1.8,1.8,1},brass,METAL,9,6);
 }
 face(0,tau,teal,STEEL,{{76,-11},{79,-22},{93,-22},{98,-15},{98,2},{96,6},{86,9},{77,9},{76,6}},150);
 face(0,tau,iron*.21f,MATTE,{{55,-10},{57,-17},{81,-16},{82,-8},{72,3},{71,4},{57,4},{54,2}},146);
 face(0,tau,brass,METAL,{{54,-6},{52,-5},{51.3f,-1},{51.1f,7},{51.8f,9},{53.4f,10.2f},{54.5f,10.2f},{55,9},{55,2}},148);
 hook(0,tau,76,9,1.6f,brass,METAL,155);
 hook(0,tau,96,6,1.18f,copper,METAL,184);
 hook(0,tau,88,8,1.5f,night,STEEL,177);
 hook(0,tau,83.7f,9.1f,.39f,brass,METAL,183);
 for(int k=0;k<slots;k++){
  float a=offset+k*period;
  // Visible inlet vanes lie in the shade below each blade.
  for(int j=-6;j<=6;j++){
   float b=a+.0333f*j;
   s.pipe(spoke(b-.054f,54,4.2f),spoke(b+.026f,72,4.5f),.67f,.44f,iron*.49f,STEEL,7);
  }
  float b=a+.499f*t;
  face(b-.266f,b+.266f,copper,METAL,{{54.9f,4.7f},{54.9f,7.47f},{55.6f,8.04f},{69.4f,7.82f},{71.7f,7},{72,5.1f}},18);
  for(int j=0;j<4;j++)hook(b-.231f,b+.222f,57.11f+j*3.68f,7.84f,.38f,j==0?honey:varnish,METAL,13);
  for(int d:{-1,1}){
   float m=b+.248f*d;
   s.pipe(spoke(m,55.6f,7.56f),spoke(m,71,7.38f),.85f,.73f,brass,METAL,9);
  }
  // A bevel along both edges of the stationary baffle catches reflected light.
  face(a+.201f,a+period-.201f,teal,STEEL,{{54,7},{54,9.5f},{57,11},{71,11},{76,9},{77,-3}},23);
  for(int j=0;j<3;j++){
   float r=59.34f+5*j;
   hook(a+.274f,a+period-.273f,r,11,.61f,iron*.47f,STEEL,24);
  }
  for(int d:{-1,1}){
   float m=a+.203f*d;
   s.pipe(spoke(m,54,8.4f),spoke(m,74,7.9f),1.35f,1.86f,brass,METAL,11);
   s.pipe(spoke(m,55.6f,9.55f),spoke(m,73.5f,9.32f),1.04f,1.19f,brass,METAL,11);
  }
  float centre=a+.5f*period;
  for(int j:{-1,1})bolt(centre+j*.182f,64.4f,11.1f,1.78f);
  // An eccentric drives the visible runner. The pivot is fixed in the casing.
  float c=centre-.131f;
  V hub=spoke(c,86,10.2f);
  
  float motion=-1.32f+1.715f*t;
  V driven=hub+vector2(c+pi+motion)*8.2f;
  float rail=a-.178f+.402f*t;
  V link=spoke(rail,80.3f,12.21f);
  s.egg(hub,{5.6f,5.6f,2.7f},copper,METAL,18,7);
  s.pipe(hub,driven,3.2f,2.12f,honey,METAL,10);
  V handle=driven+Z*1.25f;
  s.pipe(handle,link,1.19f,1.19f,honey,METAL,11);
  s.pipe(handle,handle+unit(link-handle)*12.4f,1.82f,1.81f,brass,METAL,11);
  s.pipe(handle+unit(link-handle)*10.7f,handle+unit(link-handle)*12.2f,2.06f,2.06f,copper,METAL,11);
  s.egg(driven+Z*1.11f,{2.06f,2.06f,1.37f},iron,STEEL,11,6);
  s.egg(link,{3,3,1.69f},copper,METAL,15,7);
  bolt(c,86,12.34f,2.29f);bolt(rail,80.3f,13.53f,1.34f);
  for(int j=0;j<13;j++){
   float b=a-.43f+.067f*j;
   s.pipe(spoke(b,j%3?90.3f:89.7f,8),spoke(b,93.44f,6.8f),.33f,.33f,brass,METAL,6);
  }
  bolt(a+.209f,92,7.7f,1.56f);
 }
}
inline void joinery(Film&s){
 // A timber sash in front of the blue yard and cross rail for the hand tools.
 s.box({0,2,-1164},{930,692,15},rgb(0xfbdfa4),GLASS);
 for(int j=-3;j<=3;j++){
  float x=j*132+12;
  s.box({x,0,-994},{14,687,24},varnish,ARCH);
  s.box({x,0,-976},{9,687,15},wood,ARCH);
  s.box({x-9,0,-994},{3,687,13},brass,METAL);
 }
 for(int j:{-1,1}){
  s.box({0,j*88.f,-988},{900,15,14},varnish,ARCH);
  s.box({0,j*88.f,-975},{900,9,15},wood,ARCH);
 }
 s.box({0,-128,-684},{790,22,203},varnish,ARCH);
 s.box({0,139,-753},{670,27,23},wood,ARCH);
 for(int j=-4;j<6;j++){
  if(j==0)continue;
  V p(j*39.f+19,136,-738);
  s.stick(p,p+Z*44,4,night,STEEL,8);
  Local tool(s,pose(p+Z*34,0,0,.08f*sn(j*.94f)));
  if(j==2){
   // Sliding bevel.
   s.box({0,-78,0},{17,169,14},varnish,ARCH);
   s.box({0,1,0},{20,20,17},brass,METAL);
   s.pipe({0,1,7},{0,1,13},4,5,night,STEEL,10);
   s.box({0,-82,8},{8,103,3},night);
   Local blade(s,pose({0,-125,8},0,0,1.1));
   s.box({0,-82,0},{14,199,2},iron,STEEL);
  }else{
   s.lathe({},{{3,-91},{7,-78},{8,-61},{10,-19},{7,-6},{3,0}},j%3?teal:varnish,ARCH,20,0,1,.84f);
   s.lathe({},{{4,-94},{7,-93},{7,-80},{5,-79}},brass,METAL,16);
   s.box({0,-121,0},{float(5+j%3*2),68,5},iron,STEEL);
   s.box({0,-160,0},{float(11+j%3*3),15,5},pale,STEEL);
  }
 }
}
}
