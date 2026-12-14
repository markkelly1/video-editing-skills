#include "photometry.hpp"
namespace b{
enum{sea=1,brass,pivot,black,ivory,red,paint,blue,steel,window,light,timber,rail,ring,front};
constexpr float centre=1.696f,R=.821f,step=.267f;
struct Pair{
 V a,b,u,v;float rot,travelA,travelB;
 Pair(float f){
  float approach=sm(-2,26,f),repulse=sm(22,54,f);
  float r=max(0.f,f-113),join=sq(sm(87,113,f));
  travelA=.281f*approach-.932f*repulse+1.062f*join;
  travelB=-.243f*approach+.839f*repulse-.844f*join;
  float settle=.067f*sinf(.52f*r)*expf(-r*.113f)+.521f*sm(117,149,f);
  rot=pi*sm(54,87,f);
  a={-1.036f+travelA+settle,0,.29f};
  b={1.1f+travelB+settle,0,.29f};
  u=X;v=-circle(rot);
  // Use the coupler spacing, including both buffers, for final contact.
  if(f>83){
   float corr=(1.51f-((1.1f-.243f+.839f-.844f)-(-1.036f+.281f-.932f+1.062f)))*join;
   a.x-=.5f*corr;b.x+=.5f*corr;
  }
 }
 V field(V p,V o,V m)const{
  V d=p-o;float rr=len2(d)+.052f;
  return (d*(3*dot(d,m)/rr)-m)/(rr*sqrtf(rr));
 }
};
float needle(V p,const vector<Pair>& frames,bool plain){
 float bias=1.35f+.019f*noise(p.x*6,p.y*6);
 if(plain)return bias;
 float angle=bias,speed=0;
 for(int i=-34;i<(int)frames.size();i++){
  auto &s=frames[max(0,i)];
  V flux=s.field(p,s.a,s.u)+s.field(p,s.b,s.v)+V(.011f,.024f);
  float strength=rad(flux.x,flux.y);
  float torque=(cosf(angle)*flux.y-sinf(angle)*flux.x)/(.017f+strength);
  speed=.712f*speed+.207f*torque;
  angle+=speed;
 }
 return angle;
}
void arrow(Pass&g,V p,float angle){
 V x=circle(angle),y=cross(Z,x);
 for(int s:{-1,1}){
  V end=p+x*(s*.122f),high=p+Z*.027f;
  int material=s==1?red:ivory;
  for(int side:{-1,1}){
   V mid=p+y*(side*.046f),normal=norm(cross(mid-high,end-high));
   g.tri(material,{mid,normal},{end,normal},{high,normal});
   g.quad(material,{mid,norm(mid-p)},{end,norm(mid-p)},{end-Z*.009f,norm(mid-p)},{mid-Z*.009f,norm(mid-p)});
  }
 }
 g.cylinder(pivot,p+Z*.024f,p+Z*.039f,.018f,7,.004f);
}
void loco(Pass&g,V origin,V forward,float travelled,int colour){
 V x=forward,y=cross(Z,x);Axis frame={x,y,Z};V base=origin-Z*.29f;
 auto point=[&](float a,float b,float c){return base+x*a+y*b+Z*c;};
 auto block=[&](int m,V o,V size,float bevel){g.box(m,base+frame*o,size,bevel,frame);};
 block(black,{0,0,.246f},{1.248f,.412f,.157f},.042f);
 block(brass,{0,0,.32f},{1.291f,.463f,.043f},.016f);
 block(colour,{-.223f,0,.582f},{.573f,.446f,.506f},.049f);
 block(black,{-.213f,0,.817f},{.704f,.555f,.064f},.026f);
 block(ivory,{-.213f,0,.855f},{.704f,.55f,.057f},.028f);
 block(steel,{.304f,0,.482f},{.552f,.358f,.319f},.061f);
 block(colour,{.29f,0,.483f},{.525f,.376f,.298f},.042f);
 block(brass,{.313f,0,.632f},{.495f,.342f,.022f},.011f);
 g.lathe(black,point(.384f,0,.639f),Z,{{0,0},{.051f,0},{.041f,.141f},{.064f,.16f},{.062f,.196f},{0,.196f}},22);
 for(int s:{-1,1}){
  block(s==1?red:ivory,{s*.662f,0,.252f},{.152f,.449f,.156f},.021f);
  block(s==1?red:ivory,{s*.738f,0,.252f},{.034f,.377f,.132f},.015f);
  block(black,{-.212f,s*.227f,.64f},{.456f,.024f,.259f},.012f);
  for(int k:{-1,1})block(window,{-.213f+k*.109f,s*.239f,.648f},{.18f,.017f,.202f},.007f);
  block(brass,{-.209f,s*.242f,.507f},{.469f,.038f,.024f},.008f);
  for(int k=0;k<7;k++)block(black,{.151f+k*.052f,s*.19f,.494f},{.022f,.009f,.136f},.004f);
  block(window,{-.214f+s*.298f,0,.657f},{.028f,.341f,.207f},.01f);
  V cap=point(.561f,s*.103f,.538f);
  g.cylinder(brass,cap,cap+x*.049f,.049f,14,.007f);
  g.cylinder(light,cap+x*.043f,cap+x*.059f,.034f,14,.005f);
  for(float k:{-.384f,.344f}){
   V hub=point(k,s*.181f,.179f);
   g.cylinder(black,hub-y*(s*.056f),hub+y*(s*.061f),.129f,28,.009f);
   g.cylinder(steel,hub+y*(s*.06f),hub+y*(s*.072f),.096f,24,.006f);
   g.cylinder(brass,hub+y*(s*.068f),hub+y*(s*.083f),.041f,16,.005f);
   for(int i=0;i<5;i++){
    float a=tau*i/5+travelled/.129f;
    V bolt=hub+y*(s*.074f)+.068f*(x*cosf(a)-Z*sinf(a));
    g.cylinder(black,bolt,bolt+y*(s*.006f),.012f,7);
   }
  }
 }
 block(brass,{-.203f,0,.889f},{.228f,.27f,.036f},.014f);
 for(int i=-2;i<=2;i++)block(black,{-.202f+.034f*i,0,.909f},{.011f,.191f,.008f},.003f);
}
void scene(Pass& g){
 vector<Pair> history;for(int i=0;i<=g.F;i++)history.emplace_back(i);
 Pair &s=history.back();float t=sm(-10,134,g.F),lift=sm(22,67,g.F)-sm(86,141,g.F);
 g.lens({-.67f+1.43f*t,-5.01f+4.01f*lift-.66f*sm(112,142,g.F),5.52f+1.6f*lift-.83f*sm(112,142,g.F)},{.42f*sm(114,145,g.F),0,.112f},5.77f+.61f*lift-.85f*sm(97,143,g.F),8.5f,.026f-.051f*t);
 g.sun({-.774f,.81f,1.51f},ZERO,8.11f,1496,1.21f);g.aoGain=.71f;g.bloom=.104f;g.vig=.158f;
 g.box(sea,{0,0,-.174f},{12,8,.237f},.081f);
 for(int j=-12;j<=12;j++)for(int i=-21;i<=21;i++){
  V p={i*step,j*step,.018f};
  if(fabsf(p.y)<.335f||len(p-X*centre)<R+.096f)continue;
  g.cylinder(brass,p-Z*.073f,p-Z*.013f,.021f,6);
  arrow(g,p,needle(p,history,g.control));
 }
 // Turntable gear and embedded approach rails.
 V hub={centre,0,-.059f};
 g.lathe(ring,hub,Z,{{0,0},{R+.029f,0},{R+.029f,.023f},{R,.038f},{0,.038f}},128);
 g.ring(brass,hub+Z*.044f,Z,R-.021f,.017f,126);
 g.cylinder(timber,hub+Z*.024f,hub+.063f*Z,R-.046f,104,.012f);
 for(int i=0;i<40;i++){
  V p=hub+circle(tau*i/40+s.rot)*(R-.083f);
  g.cylinder(i%5?black:brass,p+Z*.062f,p+Z*.073f,.014f,7);
 }
 V along=circle(s.rot),side=cross(Z,along);
 Axis frame={along,side,Z};
 for(int j=-15;j<=15;j++){
  if(abs(j*.286f-centre)<.841f)continue;
  g.box(timber,{j*.286f,0,-.02f},{.124f,.607f,.062f},.014f);
 }
 for(int i=-2;i<=2;i++)g.box(timber,X*centre+along*(.286f*i)+Z*.011f,{.131f,.588f,.028f},.006f,frame);
 for(int j:{-1,1}){
  for(auto seg:vector<V>{{-5.f,centre-.79f},{centre+.79f,5.f}}){
   g.box(rail,{(seg.x+seg.y)*.5f,j*.199f,.024f},{seg.y-seg.x,.05f,.052f},.011f);
   g.box(brass,{(seg.x+seg.y)*.5f,j*.199f,.049f},{seg.y-seg.x,.047f,.004f},.001f);
  }
  g.box(rail,X*centre+side*(j*.199f)+Z*.03f,{1.58f,.051f,.042f},.009f,frame);
  g.box(brass,X*centre+side*(j*.199f)+Z*.051f,{1.58f,.047f,.004f},.001f,frame);
 }
 loco(g,s.a,s.u,s.a.x+1.036f,paint);
 loco(g,s.b,s.v,g.F<87?1.1f-s.b.x:s.b.x+1.1f-2*centre,blue);
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==brass||h.m==pivot||h.m==rail||h.m==steel)return brightMetal(h,g.L,h.m==steel?V(.76f,.89f,1.f):V(.97f,.582f,.191f),.67f);
  if(h.m==sea){
   float r=rad(saw(p.x/step),saw(p.y/step));
   float circle=sm(.034f,.011f,abs(r-.448f))*(abs(p.y)>.33f);
   V c=mix(rgb(0x183c45),rgb(0x436467),circle);
   return c*(.64f+.55f*h.sh+.038f*noise(p.x*123,p.y*123))*h.ao;
  }
  if(h.m==light)return V(2.4f,1.61f,.559f);
  if(h.m==timber){
   float u=p.x,v=p.y;
   if(rad(u-centre,v)<R){V q=frame.inv(p-X*centre);u=q.x;v=q.y;}
   return finish(h,g.L,rgb(0xa85829)*(.8f+.18f*noise(u*6,v*71)),.035f,.32f);
  }
  if(h.m==window)return (rgb(0x082331)+windows(h.r,p)*.193f)*h.ao;
  int paintCode=h.m==red?0xef2a17:h.m==ivory?0xfff6d0:h.m==paint?0xffc523:h.m==blue?0x289cd5:h.m==ring?0x9e6946:0x141622;
  return finish(h,g.L,rgb(paintCode),h.m==black?.024f:.093f,.441f);
 },[](V){return rgb(0x132d35);});
}
}
