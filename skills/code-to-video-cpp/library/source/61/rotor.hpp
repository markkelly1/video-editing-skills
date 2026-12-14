#pragma once
#include "air.hpp"
namespace rotor{
using namespace air;
constexpr V ochre=rgb(0xff9e0d),cream=rgb(0xffefca),bodyBlue=rgb(0x14313d),glass=rgb(0x17333f),steel=rgb(0x566467),red=rgb(0xff3619),orange=rgb(0xcb460d);
inline V section(float x){
 // Local centreline, half height, half width.
 static constexpr V q[]={{1294,170,162},{1316,292,271},{1357,573,559},{1361,771,751},{1356,851,887},{1355,872,934},{1341,854,963},{1305,806,932},{1223,694,851},{1143,561,725},{1087,431,562},{1048,236,338},{1025,7,11}};
 if(x>1876){
   float q=sqrt(pos(1-sq((x-1876)/373.f)));
   return V(1048+16*q,247*q+7,351*q+15);
  }
  float t=clamp((x+2216)/372,0.f,11.9999f);
 int i=int(t);return spline(q[max(i-1,0)],q[i],q[i+1],q[min(12,i+2)],t-i);
}
inline V hull(float x,float a,float dr=0){
 V r=section(x);return {x,r.x+spow(cs(a),.836f)*(r.y+dr),spow(sn(a),.936f)*(r.z+dr)};
}
inline void cockpit(Film&s,float x0,float x1,float a0,float a1,float side){
 auto pane=[&](float u,float v){
  float x=mix(x0,x1,u)+94*(v-.5f)+28*sn(pi*u)*sn(pi*v);
  float a=mix(a0,a1,v);
  return hull(x,side*a,17);
 };
 s.grid(17,15,GLASS,glass,820,880,pane);
 for(int i=0;i<2;i++){
  s.thread([&](float u){return pane(i,u);},21.f,bodyBlue,WAX,29,8);
  s.thread([&](float u){return pane(u,i);},23.f,bodyBlue,WAX,26,8);
 }
}
inline void craft(Film&s,float t){
 s.grid(67,62,WAX,[&](float u,float v){
  float x=mix(-2216.f,2245.f,v),a=tau*u;
  V p=hull(x,a);
  V col=p.y<884?bodyBlue:p.y<971?cream:ochre;
  return Point(p,col,x,a*662);
 },true);
 for(float d:{-1.f,1.f}){
  cockpit(s,463,1261,.31f,1.726f,d);
  cockpit(s,1317,2024,.068f,1.763f,d);
  cockpit(s,-551,396,.72f,1.604f,d);
  cockpit(s,-1344,-615,.82f,1.658f,d);
  s.thread([&](float u){return hull(-1531+3427*u,d*1.933f,19);},22.f,cream,WAX,41,7);
  s.thread([&](float u){return hull(-1455+3318*u,d*2.057f,17);},11.f,bodyBlue,WAX,41,6);
  for(int i=-1;i<=1;i++){
   float x=445+1028*i;
   s.thread([&](float u){return hull(x,d*mix(.523f,2.4f,u),8);},6.f,bodyBlue,METAL,31,6);
   s.thread([&](float u){return hull(x-207+141*u,d*1.776f,34);},14.f,bodyBlue,STEEL,13,6);
  }
  for(int i=0;i<27;i++)s.egg(hull(-1674+i*81,d*1.886f,21),{6,6,6},cream,METAL,6,4);
  for(int i=0;i<9;i++){
   V a=hull(-1341+i*37,d*2.11f,8);
   s.pipe(a,a+V(8,-51,-24*d),8,6,steel,METAL,6);
  }
  s.thread([&](float u){return hull(1686+75*sn(u*pi),d*mix(.038f,1.77f,u),36);},9.f,bodyBlue,STEEL,25,6);
  s.thread([&](float u){return hull(764+1046*u,d*2.231f,18);},9.f,steel,METAL,31,5);
  // Twin pearl skid shoes, cross tubes and boarding step.
  auto rail=[&](float u){return V(-1631+3597*u,57+284*S(.833,1,u)+53*S(.101,0,u),963*d);};
  s.thread(rail,56.f,bodyBlue,STEEL,57,15);
  s.thread([&](float u){return rail(.013f+.764f*u)-Y*24;},31.f,steel,METAL,26,8);
  s.egg(rail(1),{54,55,54},cream,STEEL,14,10);
  for(int i:{-1,1}){
   V p=rail(i<0?.27f:.731f);
   s.thread([&](float u){return bez(p,p+V(-86,421,-68*d),p+V(-157,678,-473*d),u);},48.f,steel,STEEL,31,9);
   s.pipe(p-X*96,p+X*86,66,66,bodyBlue,METAL,14);
   for(int j=-1;j<=1;j++)s.pipe(p+X*(j*51.f-9),p+X*(j*51.f+8),69,69,cream,STEEL,14);
  }
  s.pipe({-803,328,917*d},{727,328,917*d},23,23,bodyBlue,STEEL);
  for(float x:{-803.f,727.f})s.pipe({x,328,917*d},{x,119,963*d},18,18,steel,STEEL,8);
  for(int i:{-1,1})s.pipe({i*605.f,329,917*d},{i*549.f,728,472*d},19,24,bodyBlue,STEEL);
  for(int i=0;i<13;i++){
   V a=rail(.43f+.021f*i);s.pipe(a-X*4,a+X*7,57,57,steel,STEEL,12);
  }
  V pod(-909,2154,d*358);
  s.egg(pod,{893,338,341},ochre,WAX,32,14);
  s.egg(pod+V(458,24,191*d),{463,254,196},bodyBlue,STEEL,22,10);
  for(int k=-3;k<=3;k++)s.pipe(pod+V(-246+k*87.f,-115,318*d),pod+V(-183+k*87.f,113,318*d),22,22,bodyBlue,METAL,8);
  s.pipe(pod-X*622,pod-X*1033+Y*93,188,147,steel,METAL,16);
  s.pipe(pod-X*699,pod-X*1052+Y*99,141,124,bodyBlue,STEEL,16);
 }
 // Rear drive shaft, stabilisers and Fenestron housing.
 s.pipe({-1555,1331,0},{-6218,1930,0},399,124,ochre,WAX,33);
 for(int i=0;i<3;i++){
  V p(-4321-i*188.f,1683+i*24.f,0);s.pipe(p,p-X*101+Y*13,245-12*i,237-12*i,i==1?bodyBlue:cream,WAX,24);
 }
 s.grid(31,13,WAX,ochre,1850,1130,[&](float u,float v){
  float a=tau*u;return V(-5898-464*v+(482-262*v)*sn(a),1516+1671*v,98*cs(a));
 },true);
 s.pipe({-4931,1748,-1142},{-4931,1748,1142},96,96,bodyBlue,STEEL,15);
 s.egg({-5235,1790,0},{411,81,937},ochre,WAX,27,14);
 s.pipe({-6113,2186,-171},{-6113,2186,246},89,87,steel,METAL);
 s.egg({-6366,3161,0},{91,68,68},V(495,77,32),LAMP,14,8);
 // Transmission and pitch links.
 s.lathe({-157,2092,0},{{441,0},{396,224},{208,308},{74,329},{68,649},{229,673},{221,738},{0,754}},steel,STEEL,31);
 for(int i=0;i<4;i++){
  Local head(s,pose({-157,2853,0},i*pi*.5f+179*t));
  s.pipe({18,-372,46},{396,-61,24},19,21,bodyBlue,STEEL);
  s.pipe({21,-6,0},{529,2,0},88,44,bodyBlue,METAL);
 }
 s.egg({1964,752,0},{139,99,211},bodyBlue,STEEL);
 s.egg({2077,732,32},{68,74,107},cream*1.56f,LAMP,17,11);
}
inline void shutters(Film&s,Frame body,float angle,int count,float radius,float inner,V col){
 // Integrate a finite blade arc in the disk plane, clipped against measured surface depth.
 V eye=body.inverse(s.cam.f.p);float arc=.724f,period=tau/count;
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
  V ray=s.ray(x*s.ss+1,y*s.ss+1);
  V d(dot(ray,body.x),dot(ray,body.y),dot(ray,body.z));
  if(eye.y*d.y>=0)continue;
  float t=-eye.y/d.y;if(t*s.z[i]>1)continue;
  V p=eye+d*t;
  float r=len(p);
  if(r>radius||r<inner)continue;
  float a=atan2f(p.z,p.x)+angle;
  float width=178/max(80.f,r),x0=(frac(a/period+.5f)-.5f)*period;
  float alpha=pos(min(arc*.5f,x0+width)-max(-arc*.5f,x0-width))/arc;
  s.color[i]=mix(s.color[i],r>radius*.931f?ochre:col,sat(alpha*1.23f));
 }
}
inline void basecamp(Film&s,float t){
 s.def=rgb(0x8cc3cd);
 for(int m=0;m<2;m++)s.grid(311,14,ARCH,[&](float u,float v){
  float x=(u-.5f)*93913;
  float h=2961+811*m+527*sn(7*u+3*m)+1813*fBm2(u*21,7.71f*m)+278*fBm2(u*133,3.13f*m);
  return Point(V(x,v*h,-32763.f-3160*m+1117*sn(u*11+v*6)),rgb(0xb98867),u,v);
 });
 for(int i=-8;i<=8;i++){
  V p(i*5141.f,0,-23761-3776*noise(i));
  float h=2240+2624*noise(i,12);
  s.grid(43,24,ARCH,[&](float u,float v){
    float a=tau*u;float b=(1-v)*5961+1011;
    return Point(p+V(b*sn(a),h*v+313*sn(5*a+v*4)+491*sn(3*a)+187*sn(11*a+v),b*cs(a)),rgb(0x995843)*(1+.21f*sn(i)),u,v);
  },true);
 }
 for(int i=-8;i<=8;i++){
  float x=i*3133;
  V c=(i%2?rgb(0xab714c):rgb(0xb9966c));
  s.box({x,876,-15472},{2900,1712,2811},c,ARCH);
  for(int j=0;j<8;j++)s.box({x-1289+377*j,995,-14009},{227,421,164},bodyBlue,ARCH);
  s.box({x,1836,-15477},{3074,174,3101},cream,ARCH);
 }
 for(int j=0;j<2;j++){
  V p(-5207-j*711.f,0,-11517);
  s.pipe(p,p+Y*5782,62,24,steel,STEEL);
  for(int i=0;i<6;i++)s.pipe(p+V(-661,2191+i*566.f,0),p+V(652,2191+i*566.f,0),27,27,steel,METAL);
 }
 s.grid(80,64,WALL,[&](float u,float v){
  float x=mix(-16200.f,17300.f,u),z=mix(-21630.f,2623.f,v);
  return Point({x,-2,z},rgb(0xd88a40),x,z);
 });
 for(int k=0;k<2;k++){
  V p(-1037-k*324.f,0,696+k*67.f);
  s.pipe(p,p+Y*(1622-k*427.f),13,13,bodyBlue,STEEL,10);
  s.lathe(p,{{137,0},{126,41},{56,126},{0,132}},steel,METAL,16);
  s.grid(32,9,CLOTH,[&](float u,float v){
   float phase=t*117-15*u+k*4;
   V q=p+V(-414*u,1541-k*427-273*v-112*u+112*sn(phase*.53f)*u,226*sn(phase*.651f+v)*u);
   return Point(q,mix(red,cream,S(.26f,.29f,u)*S(.43f,.4f,u)),u,v);
  });
 }
}
inline V shade(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;if(m==LAMP)return c;
 float fog=S(3100,24143,-p.z);
 V l=unit(s.light.f.p-p),rim=unit(V(-.79f,.26f,-.55f)),key=unit(V(.51f,.14f,.84f));
 float f=1-dot(v,n),k=s.pcf(p,16,1.27f),hi=shiny(dot(n,unit(v+l)));
 if(m==WALL){
  float tone=.19f*fBm2(u*.0031f,w*.004f)+.077f*fBm2(u*.039f,w*.05f);
  float track=g(frac((u+.43f*w)/736),.54f,.032f);
  c*=.973f+tone-.07f*track;
  float r=sqrt(sq(p.x)+sq(p.z));
  c=mix(c,cream,.64f*g(r,2677,91));
  float rubber=pos(1-abs(p.z-1338)/65.f)*g(p.x,632,1251);
  c*=1-.21f*rubber-.083f*noise(int(u*.21f),int(w*.21f));
 }
 V col=c*(V(.34f,.37f,.422f)+V(.84f,.72f,.497f)*(pos(dot(n,l))*k)+V(.54f,.44f,.334f)*pos(dot(n,key)));
 col+=V(81,62,33)*(sq(f)*.67f+hi*k+.41f*pos(dot(n,rim)));
 if(m==GLASS){
  V reflection=n*(2*dot(v,n))-v;
  float sky=S(-.23f,.024f,reflection.y);
  col=mix(V(11,29,32),V(37,88,98),sky)+V(74,97,118)*sq(f)+V(99,81,54)*g(reflection.y,.052f,.055f);
  col+=V(26,29,33)*g(reflection.y,.67f,.163f)*(1+.56f*sn(reflection.x*12));
  col*=1-.41f*g(u,386,183)*g(w,516,243);
  col+=V(115,109,83)*gleam(dot(reflection,l));
 }
 if(m==WAX||m==STEEL||m==METAL)col+=V(79,69,49)*(hi+gleam(dot(n,unit(v+key)))+.53f*sq(f));
 return mix(col,V(230,175,120),.76f*fog);
}
inline void downwash(Film&s,V hub,float t){
 Mist field(s,108,17890,77,3.42f);
 float start=S(.025f,.468f,t),settle=S(.67f,.966f,t);
 float ring=3622+2150*start+511*settle;
 field.transport([&](V p,V ray,float depth)->Haze{
  if(p.y<0||p.y>4714)return {{},0};
  V a=p-hub;float radius=sqrt(sq(a.x)+sq(a.z));
  if(radius>8831)return {{},0};
  float x=radius-ring,angle=atan2f(a.z,a.x);
  float radial=sn(5*angle+t*5.1f)+.72f*sn(9*angle-t*8);
  float launch=g(p.y,43,243)*window(486,2179,5471,7473,radius);
  float height=1261+399*radial;
  float dy=p.y-height;
  float ringZone=expf(-sq((x+441*radial)/1210)-sq(dy/1340));
  if(s.control)ringZone=0;
  if(ringZone+launch<.004f)return {{},0};
  float spin=4.91f*t*ringZone;
  V cloud=V((x*cs(spin)+dy*sn(spin))*.00238f,a.x*.0021f+a.z*.00092f,(dy*cs(spin)-x*sn(spin))*.0022f);
  float d=noise3.billow(cloud+V(-2.31f*t,.37f*t,-.88f*t));
  float density=(ringZone*1.42f+launch*.82f)*start*(1-.53f*settle)*(.042f+2.89f*S(-.18f,.32f,d));
  float extinction=density*.00091f;
  float sun=s.visibility(p,39);
  float back=S(-921,1738,p.y-.11f*x);
  V colour=mix(V(77,37,20),V(254,197,127),(.24f+.76f*sun)*(.46f+.54f*back));
  colour+=V(61,47,23)*(d+back*.4f);
  return {colour,extinction};
 });
 field.print();
}
inline void act(Film&s){
 float t=s.t,enter=S(-.071f,.85f,t),push=S(.359,.97,t);
 V hub(-1460+1707*enter,2113*(1-S(.021,.864,t))+92*sn(t*18)*window(.05,.251,.472,.687,t),-7497+7333*enter);
 Frame helicopter=pose(hub,-.496f-.267f*enter,.039f*sn(t*9)*(1-enter),.078f*(1-enter));
 V target=mix(hub+V(-337,1297,0),V(913,366,705),push);
 V eye(413+22*sn(42*t)*push,311-155*push,3163-398*push);
 s.cam=View(s.W,s.H,eye,target,1.019f-.346f*enter,V(-.031f*(1-enter),1,0));
 s.shadows(1712,hub+V(7512,10261,-2916),hub,.951f);
 basecamp(s,t);
 for(int i=0;i<7679;i++){
  float r=frac(noise(i)+1.72f*t)*6622;
  float a=tau*noise(i,7)+.024f*sn(36*t+i);
  float h=powf(noise(i,2),3)*1391*S(871,5132,r)*S(6128,4711,r)*S(.11,.48,t);
  V p=hub*V(1,0,1)+V(r*sn(a),h,r*cs(a));
  V q=s.cam.screen(p); if(q.x<0||q.y<0||q.x>s.W||q.y>s.H||q.z>.0018f)continue;
  float size=1.5f+4.3f*noise(i,9);
  s.egg(p,{size,size*.74f,size},mix(cream,orange,noise(i,31)),DUST,4,3);
 }
 {Local h(s,helicopter);craft(s,t);}
 s.expose([&](Surface a,int,int){return shade(s,a);});
 for(int y=0,l=0;y<s.h;y++)for(int x=0;x<s.w;x++,l++)if(!s.z[l]){
  V ray=s.ray(x*s.ss,y*s.ss);
  s.color[l]=mix(V(247,209,161),V(71,154,182),S(.009f,.61f,ray.y));
 }
 shutters(s,helicopter.child(pose({-157,2853,0})),179*t,4,4891,469,bodyBlue);
 shutters(s,helicopter.child(pose({-6113,2186,256},0,pi*.5f)),143*t,3,919,115,steel);
 s.contact(130,.69f);downwash(s,hub,t);
 s.lens([&](int x,int y,float q){return (2.03f+1.29f*push)*(1-q*(len(target-eye)-613*push));},10,12);
 s.flare(.098f,10);
 grade(s,{1.14f,1.076f,1.059f},.61f,3.31f,8);
}
}
