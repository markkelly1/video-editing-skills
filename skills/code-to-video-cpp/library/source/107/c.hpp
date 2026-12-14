#include "photometry.hpp"
namespace c{
constexpr float step=.254f,radWasher=.066f,pegRadius=.027f,mouth=-.154f,floorY=-1.512f,thick=.048f;
constexpr int half=7,nb=1+half*2;
enum{panel=1,peg,brass,chrome,token,scored,stamp,roller,saddle,shadow,alarm,slate,glass,frame,handle,ivory};
struct Washer{
 V p,v;float turn=0,spin=0,flat=0;
 int index=-1,bin=99;
 float start=0;
};
struct Galton{
 vector<Washer> all;
 array<int,nb> hist{};
 vector<V> pegs;
 bool blocked=true;
 V begin={-.089f,.249f},end={.623f,-.043f};
 float extension=0;
 Galton(int frame,bool plain,int seed=774):blocked(!plain){
  for(int row=0;row<=5;row++)for(int x=-2-row;x<=2+row;x++){
   float px=(x+.5f*(row%2))*step;
   if(abs(px)<1.723f)pegs.push_back({px,1.243f-.175f*row});
  }
  for(int t=-20;t<=frame;t++){
   if(t<105&&(t+20)%5!=4){
    float x=((t+15)%2-.5f)*.221f+.081f*rng(271+t+seed);
    all.push_back({{x,1.617f},{.023f*rng(499+t+seed),-.119f},tau*random1(116+t),.114f*rng(318+t+seed)});
   }
   for(int k=0;k<7;k++)advance(t+k/7.f);
  }
 }
 void contact(Washer &a,V p,float radius,float bounce){
  V d=a.p-p;
  float dist=len2(d);
  if(dist>=radius*radius)return;
  V n=norm(d);
  a.p+=n*(radius-sqrtf(dist)+.00001f);
  float in=dot(a.v,n);
  if(in>=0)return;
  a.v-=n*((1+bounce)*in);
  V tangent=cross(Z,n);float slip=dot(a.v,tangent)-radWasher*a.spin;
  a.spin+=.111f*slip/radWasher;a.v-=.041f*slip*tangent;
 }
 void advance(float f){
  constexpr float dt=1.f/7;
  extension=blocked?sm(36,44,f):0;
  for(auto &a:all){
   if(a.index>=0){
    float y=floorY+(a.index+.5f)*thick;
    float x=a.bin*step;
    a.p.x=mix(a.p.x,x,.228f);
    a.flat=sm(a.start,a.start+3.6f,f);
    a.v.y-=.014f*dt;
    a.p.y+=a.v.y*dt;
    if(a.p.y<y){a.p.y=y;a.v.y=-.116f*a.v.y;if(a.v.y<.021f)a.v.y=0;}
    a.spin*=.885f;
   }else{
    a.v.y-=.031f*dt;a.v.x*=.997f;
    a.p+=dt*a.v;
    for(V peg:pegs)contact(a,peg,radWasher+pegRadius,.311f);
    if(extension>0){
     V d=end-begin;
     float u=clamp(dot(a.p-begin,d)/len2(d),0.f,extension);
     contact(a,begin+u*d,radWasher+.032f,.145f);
    }
    float limit=step*(half+.5f)-radWasher;
    if(abs(a.p.x)>limit){a.p.x=copysignf(limit,a.p.x);a.v.x*=-.31f;}
    if(a.p.y<mouth){
     a.bin=clamp(int(roundf(a.p.x/step)),-half,half);
     a.index=hist[a.bin+half]++;
     a.v.y=max(-.107f,a.v.y);
     a.start=f;
    }
   }
   a.turn+=dt*a.spin;
  }
  // Washer contact in the shallow part of the case.
  for(int i=0;i<int(all.size());i++)if(all[i].index<0){
   auto &a=all[i];
   for(int j=0;j<i;j++)if(all[j].index<0){
    auto &b=all[j];V d=a.p-b.p;
    if(len2(d)>=sq(2*radWasher))continue;
    V n=norm(d);float overlap=radWasher-.5f*len(d);
    a.p+=n*overlap;b.p-=n*overlap;
    float v=min(0.f,dot(a.v-b.v,n));
    a.v-=n*(.644f*v);b.v+=n*(.644f*v);
   }
  }
 }
};
void ringStock(Pass&g,const Washer&w,int id){
 float angle=w.flat*pi*.5f;
 V axis={0,sinf(angle),cosf(angle)};
 V side=rz(X,w.turn);
 V radial={side.x,side.y*cosf(angle),-side.y*sinf(angle)};
 V base=w.p+Z*.013f;
 float r=radWasher,d=thick*.5f;
 int ends=w.index<0?26:18;
 g.lathe(token,base,axis,{{.024f,-d},{r-.005f,-d},{r,-d+.005f},{r,d-.005f},{r-.005f,d},{.026f,d},{.024f,d-.004f},{.024f,-d}},ends);
 if(w.flat<.98f){
  for(int j:{-1,1}){
   V p=base+radial*(j*.046f)+axis*d;
   g.cylinder(stamp,p,p+axis*.0013f,.0072f,6);
  }
 }
}
void scene(Pass&g){
 Galton q(g.F+10,g.control);
 int caught=0;for(int n:q.hist)caught+=n;
 float arc=sm(1,119,g.F),expand=sm(1,50,g.F),settle=sm(105,145,g.F);
 V aim={.045f+.153f*arc,.706f-.783f*expand-.568f*settle,.013f};
 g.lens({.835f-1.613f*arc,1.833f-.627f*arc,6.488f},aim,3.321f+3.017f*expand-2.101f*settle,7.14f,-.087f+.119f*arc);
 g.sun({-.697f,.831f,1.311f},{0,0,.16f},5.2f,1460,1.46f);
 g.bloom=.097f;g.vig=.193f;g.aoGain=.827f;
 g.box(frame,{0,0,-.37f},{14,9,.257f});
 g.box(slate,{0,.044f,-.173f},{4.792f,3.718f,.243f},.076f);
 g.box(panel,{0,.042f,-.101f},{3.847f,3.37f,.113f},.052f);
 for(int side:{-1,1}){
  float o=step*(half+.5f);
  g.box(saddle,{side*(o+.136f),.022f,.004f},{.257f,3.483f,.253f},.042f);
  for(float k:{.021f,.191f,.238f})g.cylinder(brass,{side*(o+k),-1.731f,.122f},{side*(o+k),1.761f,.122f},.016f,12);
  for(int i=0;i<11;i++){
   V p={side*(o+.119f),-1.346f+.281f*i,.133f};
   g.cylinder(shadow,p,p+Z*.021f,.061f,20,.008f);
   g.lathe(i*10<=caught?ivory:chrome,p,Z,{{.041f,.012f},{.044f,.029f},{.034f,.043f},{0,.043f}},20);
  }
  for(int k:{-1,1}){
   V p={side*(o+.114f),k*1.592f,.127f};
   g.cylinder(brass,p,p+Z*.035f,.116f,24,.012f);
   g.cylinder(chrome,p+Z*.033f,p+Z*.067f,.08f,8,.011f);
   g.box(shadow,p+Z*.066f,{.109f,.014f,.003f},0);
  }
 }
 g.box(saddle,{0,-1.626f,-.024f},{3.84f,.223f,.221f},.033f);
 for(int i=0;i<3;i++)g.box(brass,{0,-1.547f-.055f*i,.094f},{3.856f,.023f,.024f},.008f);
 for(V p:q.pegs){
  g.cylinder(peg,p-Z*.065f,p+Z*.077f,pegRadius,14,.004f);
  g.cylinder(chrome,p+Z*.077f,p+Z*.091f,.031f,14,.004f);
  g.cylinder(shadow,p+Z*.091f,p+Z*.093f,.011f,8);
 }
 for(int i=-half;i<=half;i++){
  float x=i*step;
  V base={x,floorY,0};
  g.cylinder(roller,base+Z*.013f,{x,mouth-.214f,.013f},.014f,10);
  g.cylinder(brass,base,base+Y*.019f,.088f,20);
  for(int h=5;h<=25;h+=5){
   g.box(chrome,{x-.099f,floorY+h*thick,-.027f},{.045f,.013f,.037f},.005f);
  }
  for(int side:{-1,1}){
   V tip={x+side*(step*.5f-.013f),mouth-.014f,0};
   V lower={x+side*.078f,mouth-.142f,0};
   g.cylinder(brass,tip,lower,.012f,9);
   g.cylinder(roller,lower,lower+V(0,-1.211f),.009f,8);
   g.cylinder(peg,tip-Z*.048f,tip+Z*.067f,.019f,8);
  }
 }
 for(int j:{-1,1}){
  V a={j*1.512f,1.812f,.047f},b={j*.245f,1.449f,.044f};
  g.box(saddle,{j*1.092f,1.696f,.005f},{1.618f,.257f,.159f},.052f);
  g.cylinder(brass,a,b,.043f,18,.008f);
  g.cylinder(peg,b-Z*.083f,b+.147f*Z,.093f,24,.017f);
  g.cylinder(chrome,b+.144f*Z,b+.169f*Z,.057f,12,.007f);
 }
 // A striped diverter grows out of its socket across the central bins.
 g.box(saddle,{0,1.718f,.159f},{.764f,.513f,.139f},.041f);
 g.box(brass,{0,1.497f,.236f},{.687f,.035f,.041f},.011f);
 for(int j=-2;j<=2;j++)g.box(shadow,{.105f*j,1.661f,.233f},{.036f,.206f,.031f},.013f);
 V root=q.begin,dir=norm(q.end-q.begin),normal=cross(Z,dir);
 Axis bar={dir,normal,Z};
 if(q.extension>0)g.cylinder(shadow,root-.059f*Z,root+.106f*Z,.079f,24,.016f);
 else root.z=-.185f;
 if(q.extension>0){
  V reach=(q.end-q.begin)*q.extension;
  g.box(alarm,root+reach*.5f+Z*.012f,{len(reach),.066f,.127f},.009f,bar);
  for(int i=1;i<8;i++){
   V p=root+reach*(i*.125f)+Z*.079f;
   g.box(ivory,p,{.038f*q.extension,.063f,.008f},.001f,bar);
  }
  V tip=root+reach;
  g.cylinder(alarm,tip-Z*.038f,tip+Z*.094f,.046f,18,.011f);
 }
 g.cylinder(brass,root+.086f*Z,root+.131f*Z,.067f,16,.011f);
 g.cylinder(q.extension>0?alarm:shadow,root+.131f*Z,root+.14f*Z,.038f,16);
 int id=0;
 for(auto &w:q.all)ringStock(g,w,id++);
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==panel||h.m==frame){
   V colour=rgb(h.m==frame?0x27141c:0x114a44);
   if(h.m==panel){
    float band=sm(.092f,.012f,abs(saw((p.y-floorY)/(.24f))));
    float column=sm(.2f,.06f,abs(saw(p.x/step)));
    if(p.y<mouth)colour+=V(.024f,.036f,.032f)*band*column;
    float deco=sm(.053f,.017f,abs(saw(rad(p.x,p.y-1.63f)*7.61f)))*sm(.591f,1.25f,p.y)*sm(.71f,1.51f,abs(p.x));
    colour+=V(.131f,.077f,.018f)*deco;
   }
   return colour*(.22f+.67f*h.sh+.04f*noise(98*p.x,83*p.y))*h.ao;
  }
  if(h.m==token||h.m==brass){
   V tint=h.m==token?V(1.49f,.841f,.234f):V(.759f,.391f,.099f);
   V c=brightMetal(h,g.L,tint,.897f);
   float glint=sm(.158f,.019f,abs(h.r.x+h.r.z*.41f-.381f));
   c+=V(.862f,.689f,.38f)*glint*h.sh;
   if(h.m==token){
    float score=sm(.172f,.043f,abs(saw(h.u*36)));
    c+=V(.215f,.129f,.036f)*(.56f+.44f*score)*(.68f+.32f*h.sh);
   }
   return c;
  }
  if(h.m==chrome||h.m==peg||h.m==roller)return brightMetal(h,g.L,h.m==chrome?V(.684f,.919f,1.04f):V(.291f,.471f,.432f),.741f);
  if(h.m==ivory)return V(1.14f,1.02f,.739f)*h.ao;
  if(h.m==alarm)return V(1.45f,.059f,.016f)*(.567f+.45f*sat(dot(h.n,g.L)))+windows(h.r,h.p)*.055f;
  int colour=h.m==saddle?0x971e28:h.m==slate?0x6b2027:0x101716;
  return finish(h,g.L,rgb(colour),.067f,.39f);
 },[](V){return rgb(0x190e18);});
 if(getenv("HIST")){
  int count=0;
  for(auto n:q.hist){fprintf(stderr,"%d ",n);count+=n;}
  fprintf(stderr," | %d/%lu\n",count,q.all.size());
 }
}
}
