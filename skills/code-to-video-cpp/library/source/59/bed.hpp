#pragma once
#include "cast.hpp"
namespace bed{
using namespace cast;
constexpr V skin=rgb(0xedb17e),sole=rgb(0xff9568),suit=rgb(0x18978d),black=rgb(0x122435),band=rgb(0xfe4724),straw=rgb(0xffcd33),whiteKit=rgb(0xf6f1dc);
inline float arc(float t){
 if(t<.309f)return 1781*pos(1-sq(t/.309f));
 if(t<.733f)return -654*sn(pi*(t-.309f)/.424f);
 return 2257*(1-sq((.997f-t)/.264f));
}
inline float load(float t){return pos(-arc(t)/654);}
inline V footprint(float side){return {side*123,0,-7+side*21};}
struct Net{
 static constexpr int nx=96,nz=60,N=nx*nz;
 static constexpr float pitch=21.5f;
 std::array<float,N> h{},v{},weights{};
 float push;
 Net(float t):push(load(t)){
  for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){
   float x=(i-(nx-1)*.5f)*pitch,z=(j-(nz-1)*.5f)*pitch;
   for(float d:{-1.f,1.f}){
    V p=yaw(V(x,0,z)-footprint(d),-.16f*d);
    float dist=sqrt(sq(p.x/54)+sq(p.z/131));
    weights[i+j*nx]=max(weights[i+j*nx],S(1.41f,.93f,dist));
   }
  }
  if(t<.309f)return;
  int n=ceilf((t-.309f)*540);
  for(int k=1;k<=n;k++){
   float r=.309f+(t-.309f)*k/n;
   float target=min(arc(r),0.f);
   for(int j=1;j<nz-1;j++)for(int p=j*nx+1;p<(j+1)*nx-1;p++){
    float lap=h[p-1]+h[p+1]+h[p-nx]+h[p+nx]-4*h[p];
    v[p]=.953f*v[p]+.32f*lap;
   }
   for(int i=0;i<N;i++){
    float trial=h[i]+v[i];
    float y=mix(trial,min(trial,target),weights[i]);
    if(r<.733f&&weights[i]>.15f)y=mix(y,target,weights[i]);
    v[i]=y-h[i];h[i]=y;
   }
  }
 }
 V location(int i,int j)const{
  int k=j*nx+i;
  float x=(i-(nx-1)*.5f)*pitch,z=(j-(nz-1)*.5f)*pitch;
  float y=h[k];
  V p(x,y,z);
  // The stretched knots draw in towards the pressure pads, leaving a taut boundary.
  for(float d:{-1.f,1.f}){
   V a={x-123*d,0,z+7-d*21};
   float dist=len(a);
   float stress=S(75,265,dist)*S(623,91,dist);
   p-=unit(a)*(92*push*stress);
  }
  return p;
 }
 void warp(Film&s){
  s.grid(nx-1,nz-1,CLOTH,[&](float u,float v){
   int i=int(u*(nx-1)+.5f),j=int(v*(nz-1)+.5f);
   V p=location(i,j);
   float stress=.5f*(len(location(min(i+1,nx-1),j)-p)+len(location(i,min(j+1,nz-1))-p))/pitch;
   return Point(p,V(stress,0,0),u*(nx-1),v*(nz-1));
  });
 }
};
inline void foot(Film&s,float d,float t,V base){
 float loadNow=load(t);
 Local body(s,pose(base,.16f*d,-.332f*(1-S(537,0,arc(t))),-.04f*d));
 // Heel, waist, metatarsal heads. A shallow medial arch remains clear.
 auto form=[&](float u,float v){
  float a=tau*v,z=-118+207*u;
  float wide=29+17*g(u,.846f,.216f)+8*g(u,.18f,.14f)+6*loadNow;
  wide*=sqrt(pos(1-powf(abs(2*u-1),6)));
  float x=spow(sn(a),.81f)*wide+8*d*sn(u*pi);
  float arch=g(u,.451f,.151f)*S(23,-19,x*d);
  float low=2.4f+(1-.62f*loadNow)*19*arch+9*S(.112f,0,u)+3*S(.83f,1,u);
  float high=72-21*S(.25f,.91f,u)+21*g(u,.34f,.21f)-28*S(.12f,0,u);
  float b=.5f+.5f*spow(cs(a),.73f);
  float pad=4.6f*g(u,.771f,.114f)*g(x,5*d,38)+3.7f*g(u,.162f,.103f)*g(x,0,29);
  float y=mix(low+4.4f-pad,high,b);
  V c=mix(skin,sole,(1-b)*(.29f+.57f*loadNow));
  float ridges=g(u,.54f,.094f)+.67f*g(u,.876f,.038f);
  float waves=sn(z*.87f+x*.07f+.001f*x*x);
  c=c*(1+.121f*ridges*waves);
  c=mix(c,V(236,98,65),.74f*loadNow*sat(pad*.26f)*(1-b));
  y+=.71f*waves*ridges;
  V p={x,y,z};
  float weight=(g(u,.23f,.214f)+g(u,.76f,.19f))*loadNow;
  float ix=p.x+123*d,iz=z-7+d*21;
  float gaps=sq(sn(pi*(ix/Net::pitch+.5f))*sn(pi*(iz/Net::pitch+.5f)));
  p.y-=weight*gaps*S(.24f,0,b)*4;
  return Point(p,c*(1+.068f*weight*gaps),x,z);
 };
 s.grid(72,90,FACE,form);
 for(int i=0;i<5;i++){
  float r=13.3f-1.45f*i,w=23-2.3f*i;
  V root((-32.f+19.1f*i)*d,12-1*loadNow,93-4.67f*i);
  s.egg(root,{r,r*.91f,w},mix(skin,sole,.73f),FACE,19,12,pose({},.06f*i*d));
  s.egg(root+V(0,0,w*.58f),{r*.96f,r*.89f,w*.66f},sole,FACE,16,10);
 }
 s.egg({0,65,-63},{37,55,40},skin,FACE,26,15);
}
inline void athlete(Film&s,float t){
 float f=load(t),y=arc(t),spread=S(110,1702,y);
 V hip(56*sn(11*t),y+862-221*f-312*spread,61+97*f+319*spread);
 Local spin(s,pose({0,0,0},1.38f*(S(.329f,0,t)-S(.718f,1,t))));
 for(float d:{-1.f,1.f}){
  V base=footprint(d)+V(d*144*spread,y,127*d*spread-186*spread);
  foot(s,d,t,base);
  V ankle=base+V(0,86,-62),knee=bone(hip+X*d*87,ankle,V(.28f*d,0,1),417,409);
  legs(s,hip+X*d*87,knee,ankle,black,92,CLOTH,22);
  V e=unit(knee-ankle);s.pipe(ankle,ankle+e*37,51,56,band,CLOTH,24);
  s.pipe(ankle+e*37,ankle+e*55,56,58,straw,CLOTH,24);
 }
 Frame torso=pose(hip,.23f*spread,.42f*f+.21f+.63f*spread,0);
 Local body(s,torso);
 s.lathe({},{{133,-113,114},{179,-36,131},{145,122,98},{192,336,133},{216,402,119},{91,482,93}},suit,SILK,36,4,9);
 s.lathe({},{{159,33,131},{153,81,123}},band,CLOTH,36);
 s.pipe({0,429,0},{0,537,0},48,43,skin,FACE,14);
 {
  Local face(s,pose({0,548,26},-.18f,.54f+.38f*f));
  simpleHead(s,skin,black,false,true);
  s.lathe({0,19,0},{{81,0,88},{85,27,89}},band,CLOTH,21);
 }
 for(float d:{-1.f,1.f}){
  V q(d*183,388,21),p=q+unit(V(d*(1.01f-.51f*spread),.83f*spread-f*.91f,.36f+.81f*f))*517;
  sleeve(s,q,p,-Y*.7f-Z,suit,64,SILK,true,278,245);
  s.pipe(mix(q,p,.941f),p,46,44,straw,CLOTH,14);
  hand(s,p,unit(p-q),-Z,d,skin,.29f);
 }
}
inline void hall(Film&s){
 s.def=rgb(0xb8e0df);
 // A shallow clerestory with steel ribs, purlins and hanging banners.
 {Local truss(s,pose({},.281f));
 for(int i=-7;i<=7;i++){
  float x=1210*i;
  for(int j=-5;j<=5;j++){
   float z=1290*j,y=8420-.26f*abs(z);
   V colour=mix(rgb(0x7fb0c8),rgb(0xffdfac),noise(i,j));
   s.box({x,y,z},{1201,65,1366},colour*1.11f,GLASS);
  }
  for(int d:{-1,1}){
   V p={x,7711,0},q={x,6051,d*6741.f};
   for(int j=0;j<2;j++)s.pipe(p+Y*j*493,q+Y*j*493,41,41,black,STEEL,7);
   for(int j=0;j<13;j++){
    V a=mix(p,q,j/13.f)+Y*(j%2?0:491),b=mix(p,q,(j+1)/13.f)+Y*(j%2?491:0);
    s.pipe(a,b,21,21,black,STEEL,6);
   }
  }
 }
 for(int j=-4;j<=4;j++){
  float z=j*1291,y=7940-.267f*abs(z);
  s.pipe({-8700,y,z},{8700,y,z},31,31,black,STEEL);
  if(j%2)for(int i=-6;i<=6;i++)s.box({i*1431.f,6831,z},{894,113,157},whiteKit*1.57f,LAMP);
 }
 }
 for(float d:{-1.f,1.f}){
  s.box({0,0,d*689},{2477,117,104},band,CLOTH);
  s.box({d*1073,0,0},{114,117,1481},band,CLOTH);
  s.pipe({-1156,-61,d*679},{1156,-61,d*679},17,17,black,METAL);
  for(int i=0;i<=36;i++){
    V p(-1004+i*56.f,-9,d*646);s.pipe(p,p+Z*d*123,6,6,whiteKit,METAL,5);
  }
 }
}
inline V grade(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP||m==GLASS)return c;
 V light=unit(V(-.41f,.88f,.37f)),rim=unit(V(.73f,-.22f,.61f));
 V col=c*(V(.43f,.46f,.52f)+V(.94f,.73f,.51f)*pos(dot(n,light))+white*.35f*pos(dot(n,rim)));
 if(m==FACE)col+=V(78,42,17)*(.26f+.71f*pos(dot(v,n)));
 col+=V(84,79,61)*sq(1-dot(n,v));
 return col;
}
inline void weave(Film&s,Net& net){
 vector<V> through=s.color;
 s.verts.clear();s.tri.clear();net.warp(s);s.raster<false>();
 auto knot=[&](Hit h){
  if(h.t<0)return V(-9999,-9999);
  auto tr=s.tri[h.t];auto &a=s.verts[tr.a],&b=s.verts[tr.b],&c=s.verts[tr.c];
  float j=h.u*s.pro[tr.b].z/h.depth,k=h.v*s.pro[tr.c].z/h.depth;
  V uv=V(a.u,a.v,a.c.x)*(1-j-k)+V(b.u,b.v,b.c.x)*j+V(c.u,c.v,c.c.x)*k;
  if(s.control){
   V p=a.p*(1-j-k)+b.p*j+c.p*k;
   V q=mix(s.cam.f.p,p,-s.cam.f.p.y/(p.y-s.cam.f.p.y));
   uv=V(q.x/Net::pitch+.5f*(Net::nx-1),q.z/Net::pitch+.5f*(Net::nz-1),1);
  }
  return uv;
 };
 auto strand=[](float t,float half,float filter){
  float x=frac(t+.5f)-.5f;
  return S(half+filter,half-filter,abs(x));
 };
 float air=S(70,1197,arc(s.t));
 for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
  int l=j*s.w+i,x=i*s.ss,y=j*s.ss,k=y*s.W+x;
  V uv=knot(s.hits[k]);if(uv.x< -9998)continue;
  V du=knot(s.hits[k+1])-uv,dv=knot(s.hits[k+s.W])-uv;
  float fu=clamp(len(V(du.x,dv.x))*(1.18f+air*2.72f),.009f,.34f);
  float fv=clamp(len(V(du.y,dv.y))*(1.18f+air*2.72f),.009f,.34f);
  uv+=(du+dv)*.5f;
  float half=.086f/sqrt(max(.76f,uv.z));
  float a=strand(uv.x,half,fu),b=strand(uv.y,half,fv);
  if(a+b<.001f)continue;
  float under=cs(pi*uv.x)*cs(pi*uv.y);float coverage=a+b-a*b;
  float side=under>0?a:1-b;
  float twist=side*sn(uv.x*tau*4)+(1-side)*sn(uv.y*tau*4);
  float chord=abs(mix(frac(uv.y+.5f)-.5f,frac(uv.x+.5f)-.5f,side));
  float glint=hill(1-chord/(1.33f*half))*(1-.43f*air);
  V yarn=mix(V(8,26,32),V(19,41,54),side)+V(18,23,29)*(glint+.32f*twist)*(.74f+.26f*under);
  float column=roundf(uv.x),row=roundf(uv.y);
  bool stripe=abs(column-47.5f)==12.5f||abs(row-29.5f)==9.5f;
  if(stripe){
   float amount=max(abs(column-47.5f)==12.5f?a:0.f,abs(row-29.5f)==9.5f?b:0.f);
   yarn=mix(yarn,band*.87f+V(35,21,7)*glint,amount);
  }
  if(abs(uv.x-47.5f)>45||abs(uv.y-29.5f)>27)yarn=band*.56f;
  s.color[l]=mix(through[l],yarn,coverage*(.93f-.41f*air));
 }
}
inline void act(Film&s){
 float t=s.t;
 V eye(21*sn(4*t),-1198,13);
 s.cam=View(s.W,s.H,eye,{0,80,0},.821f,Z);
 hall(s);athlete(s,t);
 s.expose([&](Surface a,int,int){return grade(s,a);});
 s.contact(53,.35f);
 s.lens([&](int x,int y,float q){
  float air=S(217,1256,arc(t));
  return (3.61f+5.28f*(1-air))*S(1/4620.f,1/7336.f,q);
 },19,11);
 Net net(t);weave(s,net);
 s.flare(.083f,9,209);
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
   float vignette=1-.48f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
   s.color[i]=s.color[i]*vignette*1.087f-grey(5);
 }
}
}
