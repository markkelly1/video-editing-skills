#include "photometry.hpp"
namespace c {
enum{bath=1,glass,metal,bronze,teeth,rubber,plinth,inkR,inkB,meniscus,white,scored};
const V A={-.551f,0},B={.551f,0};
constexpr float offset=.475f,outer=1.598f;
struct Mixer{
 float first,second,third,held;
 Mixer(float f){
  float k=min(f,143-f);
  first=4.84f*sm(1,26,k);
  second=-6.984f*sm(24,48,k);
  third=5.826f*sm(47,68,k);
  held=sm(116,123,f);
 }
 float speed(float r,float depth)const{
  float outer=.738f+.176f*depth;
  float body=.207f-.106f*depth;
  float inner=sm(outer,body,r);
  return inner+.192f*sm(1.f,.487f,r)*(1-inner)*(1.f-depth);
 }
 V undo(V p,V hub,float radians,float depth)const{
  V delta=p-hub;
  float r2=delta.x*delta.x+delta.y*delta.y;
  if(r2>1.012f||radians==0)return p;
  float r=sqrtf(r2),turn=speed(r,depth)*radians;
  return hub+rz(delta,-turn);
 }
 V rest(V p,float depth)const{
  p=undo(p,A,third,depth);
  p=undo(p,B,second,depth);
  p=undo(p,A,first,depth);
  return p;
 }
 V line(float u)const{
  V origin={-.966f+.372f*u,-.24f,.184f};
  V dye=A+rz(origin-A,first*speed(len((origin-A)*V(1,1,0)),.51f));
  V tip=A+circle(first+pi*.5f)*offset+Z*.192f;
  return mix(dye,tip+V(.096f*sinf(u*pi),.048f*sinf(u*tau),0),held*q4(1-u));
 }
 // Numerically tabulate the integral over one period of the two
 // stripe profiles. This integrates narrow folds without point shimmer.
 static V integrated(float y){
  constexpr int N=2048;
  static const auto lut=[](){
   array<V,N+1> table{};
   for(int i=0;i<N;i++){
    float y=.964f*(i+.5f)/N;
    float red=abs(saw((y+.238f)/.964f))*.964f,blue=abs(saw((y-.244f)/.964f))*.964f;
    float scarlet=sm(.112f,.074f,red)+.56f*bell((red-.135f)/.017f)+.28f*bell((red-.174f)/.014f);
    float indigo=sm(.109f,.063f,blue)+.54f*bell((blue-.132f)/.017f)+.37f*bell((blue-.176f)/.018f);
    table[i+1]=table[i]+V(scarlet,indigo)*(.964f/N);
   }
   return table;
  }();
  float cycles=y/.964f;
  float k=frac(cycles)*N;int i=clamp(int(k),0,N-1);
  return lut[N]*floorf(cycles)+mix(lut[i],lut[i+1],k-i);
 }
 V densities(V p,V ray)const{
  V dye;
  auto layer=[&](float f){
   V q=p+ray*(.241f*f);
   V label=rest(q,f);
   return label.y+.012f*sinf(3*label.x);
  };
  auto add=[&](float a,float b,float w){
   if(abs(b-a)<.001f)b=a+.001f;
   V c=(integrated(b)-integrated(a))/(b-a);
   dye+=c*w;
   if(c.x>.2f||c.y>.2f)dye.z=c.x>c.y?1:-1;
  };
  float prior=layer(0);
  constexpr int layers=6;
  for(int j=0;j<layers;j++){
   float end=(j+1.f)/layers;
   float q=layer(end),range=abs(q-prior);
   if(range>.161f){
    float mid=layer(end-.5f/layers);
    add(prior,mid,.5f/layers);add(mid,q,.5f/layers);
   }else add(prior,q,1.f/layers);
   prior=q;
  }
  return dye;
 }
 V absorb(V dye,bool bypass)const{
  if(bypass){
   float coverage=sm(.02f,.126f,dye.x+dye.y);
   return mix(WHT,dye.z>=0?rgb(0xe11f32):rgb(0x2f3276),coverage);
  }
  V tau=dye.x*V(.174f,5.91f,4.93f)+dye.y*V(5.73f,4.84f,1.063f);
  return V(expf(-tau.x),expf(-tau.y),expf(-tau.z));
 }
};
void stir(Pass& g,V hub,float angle,bool hook){
 V d=circle(angle),side=cross(Z,d);
 Axis tilt={d,side,Z};
 g.cylinder(metal,hub-Z*.17f,hub+Z*.34f,.072f,36,.009f);
 g.ring(bronze,hub+Z*.301f,Z,.081f,.019f);
 g.box(metal,hub+d*.006f+Z*.297f,{.961f,.062f,.041f},.016f,tilt);
 for(int j:{-1,1}){
  V p=hub+d*(j*offset);
  g.cylinder(metal,p+Z*.024f,p+Z*.32f,.037f,24,.009f);
  g.ell(j>0&&hook?inkR:bronze,p+Z*.323f,V(.053f),20,10);
  if(j==1&&hook)g.tube(bronze,[&](float f){return p+(d*(.037f-.037f*cosf(f*4.1f))+side*.064f*sinf(4.1f*f))+Z*.207f;},.011f,16,7);
 }
 g.lathe(bronze,hub,Z,{{.083f,.306f},{.108f,.322f},{.108f,.37f},{.091f,.392f},{0,.392f}},40);
 g.box(rubber,hub+Z*.392f,{.129f,.022f,.005f},.002f,tilt);
}
void scene(Pass& g){
 Mixer q(g.F);
 float high=sm(1,69,g.F)-.63f*sm(97,142,g.F);
 float end=sm(109,145,g.F);
 g.lens({1.09f-1.64f*g.t,-3.5f+2.84f*high,4.82f+1.41f*high},{-.599f*end,0,.145f},6.15f-.64f*high-2.77f*end,10,.017f-.053f*g.t);
 g.sun({-.66f,.542f,1.3f},ZERO,6.87f,1360,2.17f);
 g.aoGain=.58f;g.bloom=.048f;g.vig=.158f;g.exposure=.973f;
 g.box(plinth,{0,0,-.358f},{12,12,.36f},.09f);
 g.lathe(white,{},Z,{{0,-.181f},{1.604f,-.181f},{1.652f,-.13f},{1.655f,-.043f},{1.603f,-.017f},{0,-.017f}},192);
 g.cylinder(bath,Z*-.031f,Z*.001f,outer,210);
 g.cast=false;
 g.lathe(glass,{},Z,{{1.594f,-.13f},{1.651f,-.092f},{1.66f,.298f},{1.646f,.329f},{1.609f,.329f},{1.59f,.31f},{1.59f,.001f}},244);
 for(float z:{-.106f,.012f,.243f,.308f,.333f})g.ring(glass,Z*z,Z,z<.3f?1.613f:1.629f,z==.333f?.014f:.024f,194,9);
 g.cast=true;
 stir(g,A,pi*.5f+q.first+q.third,true);stir(g,B,-pi*.22f+q.second,false);
 // The hooked filament rides out the reversal, held at the red tine.
 if(q.held>0)for(int k=-4;k<=4;k++){
  g.tube(teeth,[&](float t){V p=q.line(t);
   return p+V(.0062f*k*sinf(pi*t),.002f*k,.003f*cosf(t*26+k));},.0051f*q.held,42,6);
 }
 for(int j:{-1,1}){
  V o={j*2.196f,j*.427f,-.168f};
  g.lathe(j==1?inkB:inkR,o,Z,{{0,0},{.341f,0},{.387f,.031f},{.395f,.298f},{.383f,.339f},{.324f,.382f},{0,.383f}},86);
  g.ring(glass,o+Z*.358f,Z,.353f,.035f);
  g.lathe(metal,o,Z,{{.21f,.37f},{.192f,.41f},{.182f,.48f},{.198f,.492f},{.198f,.556f},{.149f,.581f},{0,.581f}},74);
  g.ring(bronze,o+Z*.541f,Z,.196f,.015f);
  g.ell(rubber,o+Z*.579f,{.114f,.114f,.137f});
  V d=norm({-.34f*j,1,0});
  V p={2.086f*j,-.901f*j,-.093f};
  g.cylinder(glass,p-d*.411f,p+d*.302f,.049f,16);
  g.cylinder(j==1?inkB:inkR,p-d*.437f,p-d*.183f,.023f,12);
  g.cylinder(bronze,p+d*.209f,p+d*.352f,.067f,22,.013f);
  g.ell(rubber,p+d*.436f,{.09f,.09f,.18f},28,14,along(d));
 }
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==bath){
   V ray=h.e*.733f;ray.z=sqrtf(max(.01f,1-sq(ray.x)-sq(ray.y)));ray=ray/ray.z;
   V dye=q.densities(p,ray);
   V colour=q.absorb(dye,g.control);
   float r=rad(p.x,p.y),surface=sm(1.45f,1.59f,r);
   float caustic=1+.54f*sm(.054f,.01f,abs(r-1.513f));
   V gloss=windows(h.r,p)*(.012f+.128f*surface);
   V cross=p+ray*.241f;
   V left=A+circle(pi*.5f+q.first+q.third)*offset;
   V right=B+circle(-pi*.22f+q.second)*offset;
   float men=min(min(rad(cross.x-left.x,cross.y-left.y),rad(cross.x-right.x,cross.y-right.y)),
       min(rad(cross.x-2*A.x+left.x,cross.y-2*A.y+left.y),rad(cross.x-2*B.x+right.x,cross.y-2*B.y+right.y)));
   gloss+=V(.39f,.48f,.5f)*bell((men-.064f)/.009f);
   gloss+=V(.17f,.19f,.2f)*bell((men-.107f)/.013f);
   V lit=colour*V(.829f,.828f,.752f)*(.478f+.522f*h.sh)*caustic;
   return (lit+gloss+V(.005f,.008f,.019f))*h.ao;
  }
  if(h.m==glass){
   float s=rad(p.x,p.y),a=atan2f(p.y,p.x);
   V env=windows(h.r,p);
   V tinted=mix(rgb(0x6b9ba6),rgb(0xd1eddf),.5f+.5f*sinf(11*a+p.z*3));
   float edges=sm(.091f,.013f,abs(saw(a*2.384f+p.z*.45f)));
   V base=tinted*(.482f+.32f*h.n.z);
   if(s>1.55f&&s<1.71f&&p.z<.249f){
    V dye=q.absorb(q.densities(p,h.e),g.control);
    base=mix(base,dye*.51f,.706f);
   }
   return (base+env*(.47f+.56f*q4(h.fres))+V(.383f)*edges)*h.ao;
  }
  if(h.m==metal||h.m==bronze)return brightMetal(h,g.L,h.m==metal?V(.72f,.908f,1.f):V(1.01f,.55f,.173f));
  if(h.m==plinth){
   float caustic=bell((rad(p.x-.19f,p.y+.154f)-1.702f)/.042f);
   return (rgb(0xebddbe)*(.988f+.028f*noise(81*p.x,81*p.y))*(.45f+.55f*h.sh)+V(.58f,.62f,.52f)*caustic)*h.ao;
  }
  if(h.m==teeth)return V(.696f,.013f,.036f)*(.832f+.28f*sat(h.n.z))+.029f*windows(h.r,p);
  int clr=h.m==inkR?0xcd1812:h.m==inkB?0x132574:h.m==white?0xf7f7e8:0x141a28;
  return finish(h,g.L,rgb(clr),h.m==rubber?.037f:.139f,.289f);
 },[](V){return rgb(0xe3d8c1);});
}
}
