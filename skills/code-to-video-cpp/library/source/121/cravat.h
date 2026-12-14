#pragma once
#include "solid.h"
namespace cravat{
enum{CREAM=189,GLAZE,STUD,VELVET,STONEWARE,MARBLE,BERRY,JET,HOT,BUBBLE};
const Ink porcelain(0xf4f4db,STONEWARE),metal(0xc8d2d6,IRON),navy(0x091d3b,VELVET),blue(0x1a346a,VELVET),brass(0xdd9b32,GILT),strawberry(0xc62332,BERRY),golden(0xffc939,STUD),whip(0xfff2ca,CREAM);
float hop(float f,float a,float b){return max(0.f,1-sq((2*f-a-b)/(b-a)));}
struct Fitting{
 float f,x,y,step,angle,travel,settle,sit,bounce,shake,fold;
 Basis body,hanger;
 Fitting(float frame):f(frame){
   travel=min(82.f,f)+8.5f*ease(82,97,f);
   x=-2.217f+travel*.033f;
   step=travel/32.21f;
   angle=step*tau;
   settle=ease(81,96,f);
   sit=ease(94,113,f);
   bounce=hop(f,113,124)-.51f*hop(f,124,132)+.25f*hop(f,132,138);
   y=1.088f+.063f*sq(cosf(angle))*(1-settle)-.569f*sit+.086f*bounce;
   float lean=.103f+.063f*sinf(angle)*(1-settle)+.521f*hop(f,89,110)-.379f*ease(103,115,f)+.177f*ease(115,130,f);
   float yaw=.858f+.107f*cosf(angle)*(1-settle)-.963f*ease(60,85,f)+.891f*ease(84,108,f);
   body=Basis{{x-.189f*sit,y,0}}.yaw(yaw).pitch(lean).roll(.06f*sinf(angle)*(1-settle));
   hanger=body.shift({0,.819f,.182f}).roll(.063f*sin(f*.49f)+.437f*hop(f,113,127));
   hanger.p.y+=.281f*hop(f,114,133);
   fold=ease(103,119,f);
   shake=kf(f,{{0,0},{102,0},{113,-.138f},{121,.078f},{129,-.039f},{138,.014f},{143,.003f}});
 }
 V sole(int k)const{
   float t=fract(step+(k<0?.5f:0));
   float u=::step(.447f,1.f,t);
   float z=-.172f*k;
   V p{x+(.209f-t+curve(u))*1.063f*(1-ease(59,86,f))+k*.203f*ease(63,81,f),.113f+.194f*sq(sin(pi*u)),z};
   V seated={x+.081f+.423f*sit+k*.181f,.113f,-.172f*k+.219f*sit};
   return mix(p,seated,ease(75,94,f));
 }
};
void jacket(solid::Negative&air,Shape&studs,const Fitting&a){
 Shape s;
 Basis b=a.body;
 // Separate closed pieces let the near sleeve overlap the jacket without
 // removing the intervening jelly twice. The buttonholes float at real depth.
 s.turn(b,{{-.171f,0,0},{-.167f,.327f,.205f},{-.103f,.352f,.216f},{.167f,.294f,.186f},{.256f,.28f,.179f},
   {.514f,.337f,.211f},{.658f,.392f,.182f},{.729f,.406f,.18f},{.788f,.263f,.141f},{.801f,.133f,.094f},{.808f,0}},navy,53,.698f);
 air.remove(s);
 s.turn(b,{{.767f,0},{.776f,.16f,.123f},{.856f,.141f,.111f},{.866f,0}},navy,34);
 air.remove(s);
 for(int k:{-1,1}){
   // Fitted cuffs, pressed trouser legs and an empty brogue at the end.
   V hip=b.at(k*.161f,-.019f,.002f),foot=a.sole(k);
   V forward=mix(X,b.z,a.settle);
   V knee=joint(hip,foot,forward,.568f,.524f);
   V outer=(hip+foot)*.5f+V(.05f*k,.031f,-.034f*k);
   knee=mix(knee,outer,.386f*(1-a.sit));
   s.loft({{hip+Y*.064f,.0001f,.0001f},{hip,.156f,.159f},
      {mix(hip,knee,.458f),.148f,.144f},{mix(hip,knee,.868f),.107f,.127f},
      {knee,.121f,.129f},{mix(knee,foot,.128f),.113f,.122f},{mix(knee,foot,.829f),.091f,.096f},
      {mix(knee,foot,.876f),.106f,.108f},{mix(knee,foot,.963f),.111f,.109f},{foot,.0001f,.0001f}},Z,navy,27,4,.832f);
   air.remove(s);
   Basis shoe=Basis{foot}.yaw(1.327f-1.254f*ease(57,87,a.f)+.938f*a.sit+.161f*k);
   s.turn(shoe.shift({0,-.018f,.065f}),{{-.061f,0,0},{-.056f,.094f,.167f},{-.032f,.112f,.189f},{.009f,.107f,.196f},{.051f,.089f,.149f},{.086f,.033f,.096f},{.09f,0}},navy,24,.774f);
   air.remove(s);
   float swing=sin(a.angle+k*1.571f)*(1-a.settle);
   V shoulder=b.at(k*.362f,.661f,0);
   V wrist=b.at(k*.469f,-.094f+.146f*abs(swing),.077f+.397f*swing);
   float adjust=k<0?ease(66,81,a.f)*ease(99,85,a.f):0;
   wrist=mix(wrist,b.at(-.152f,.71f,.329f),adjust);
   wrist=mix(wrist,mix(hip,knee,.874f)+V(k*.16f,.218f,-.182f*k+.136f),a.sit);
   V elbow=joint(shoulder,wrist,b.dir(V(.421f*k,-.219f,-.793f)),.431f,.418f);
   elbow=mix(elbow,b.at(-.521f,.343f,.219f),adjust);
   s.loft({{shoulder+b.y*.103f,.0001f,.0001f},{shoulder+b.y*.059f,.103f,.11f},{shoulder,.126f,.128f},
     {mix(shoulder,elbow,.37f),.11f,.113f},{mix(shoulder,elbow,.82f),.091f,.109f},{elbow,.111f,.106f},
     {mix(elbow,wrist,.21f),.093f,.094f},{mix(elbow,wrist,.798f),.081f,.084f},
     {mix(elbow,wrist,.94f),.096f,.089f},{wrist,.095f,.092f},{wrist+(wrist-elbow)*.007f,.0001f,.0001f}},b.z,blue,24,4,.869f);
   air.remove(s);
   Basis cuff=on(wrist,wrist-elbow,b.z);
   s.turn(cuff,{{-.019f,0},{-.018f,.079f},{.052f,.073f},{.053f,0}},navy,17);
   air.remove(s);
   studs.oval(cuff,{.062f*k,.021f,.029f},{.023f,.027f,.024f},golden,16,8);
   // A sharp satin lapel forms a shallow prism pressed into the cavity.
   V patch[]={b.at(k*.023f,.249f,.184f),b.at(k*.273f,.581f,.205f),b.at(k*.191f,.629f,.214f),
     b.at(k*.257f,.688f,.181f),b.at(k*.121f,.806f,.124f),b.at(k*.059f,.501f,.224f)};
   V mid=b.at(k*.129f,.577f,.278f);
   for(int j=0;j<6;j++){
      s.tri(patch[j],patch[(j+1)%6],mid,navy);
      s.tri(patch[j],patch[(j+1)%6],mid-b.z*.178f,navy);
   }
   air.remove(s);
 }
 for(int i=0;i<4;i++){
   V p=b.at(.018f,-.021f+.147f*i,.217f-.026f*sinf(.936f*i));
   studs.rod(p-b.z*.016f,p+b.z*.019f,.046f,golden,21);
   studs.torus(p+b.z*.023f,b.x,b.y,.039f,.007f,brass,20,6);
   for(int k:{-1,1})studs.ball(p+b.z*.017f+b.x*(k*.012f),.007f,navy,7,5);
 }
 Basis q=a.hanger;
 for(int k:{-1,1}){
   Basis wing=q.roll(k*.061f);
   studs.loft({{wing.at(k*.028f,0),.024f,.036f},{wing.at(k*.072f,0),.039f,.059f},
     {wing.at(k*.173f,0),.041f,.119f},{wing.at(k*.216f,0),.039f,.102f},{wing.at(k*.229f,0),.011f,.01f}},wing.z,blue,24,4,.717f);
   studs.wire(wing.at(k*.039f,0,.031f),wing.at(k*.129f,-.013f,.063f),wing.at(k*.197f,.047f,.039f),.012f,navy,9,6);
 }
 studs.slab(q,O,{.119f,.126f,.124f},.027f,navy);
 studs.ball(q.at(0,0,.066f),.029f,golden,12,7);
 Basis pocket=b.shift({.224f,.517f,.203f});
 for(int j=0;j<3;j++){
   studs.slab(pocket.shift({.037f*(j-1),.019f*sinf(float(j)),0}).roll(.62f+(j-1)*.16f),O,{.07f,.078f,.019f},.007f,whip);
 }
}
void aerate(Shape&traps,const Fitting&a){
 for(int i=0;i<103;i++){
   float x=signedf(i,17)*2.181f*(1+.109f*a.fold);
   float y=.119f+randf(i,416)*1.911f;
   float d=abs(x-a.x);
   float z=i<76?.584f*signedf(i,771):.626f+.065f*signedf(i,771);
   float local=ease(99+2.491f*d,118+1.621f*d,a.f);
   float scale=1-(.287f+.086f*bell((x-a.x)*1.361f))*local;
   y=(y+.031f*cosf(x*2.46f+.113f*a.f))*scale;
   float rad=.006f+.018f*sq(randf(i,214));
   traps.ball({x,y,z},{rad,rad*1.12f*scale,rad},whip,10,7);
 }
}
void aspic(Shape&s,const Fitting&a){
 float f=a.f;
 s.mesh(224,74,[&](float u,float v){
    float g=tau*u,p=pi*(v-.5f);
    float h=.5f+.5f*sinf(p);
    float r=powf(max(0.f,1-p8(2*h-1)),.125f);
    float c=cosf(g),s=sinf(g),scale=r*powf(p8(c)+p8(s),-.125f);
    float x=2.457f*c*scale;
    float z=.816f*s*scale;
    float d=abs(x-a.x);
    float squash=ease(99+2.491f*d,118+1.621f*d,f);
    float wave=a.shake*cosf(d*1.927f-f*.23f);
    float drive=.018f*sin(x*4.611f-a.f*.41f)*bell((x-a.x)*1.113f);
    float height=2.297f-.677f*squash-.264f*bell((x-a.x)*1.361f)*squash+wave+drive;
    float mass=.81f+.36f*bell((h-.3f)*2.1f);
    float edge=1+(.13f*squash-.313f*wave)*mass-.089f*(h-.44f);
    float ripple=sin(19*x+.7f*sin(2.1f*h));
    z*=edge*(1+.142f*squash+.017f*ripple)+.028f*sin(6*h+.269f*f)*bell((x-a.x)*1.314f);
    x*=edge;
    if(v<.0001f||v>.9999f)x=z=0;
    return V(x+.043f*sq(h)*sin(.42f*f-1.51f*x),.013f+height*h,z);
 },Ink(0xd81a18),true);
}

void berry(Shape&s,Basis b,float r){
   b.x*=r;b.y*=r;b.z*=r;
   s.turn(b,{{-.984f,.031f},{-.841f,.386f},{-.53f,.592f},{.142f,.866f},{.463f,.893f},
      {.748f,.822f},{.896f,.521f},{.957f,.146f}},strawberry,24);
   for(int j=0;j<6;j++){
     V d=xz(tau*j/6);
     s.leaf(b.at(0,.881f),b.at(d*.447f+Y*1.268f),b.at(d*.761f+Y*.798f),r*.219f,.489f,{0x397840,LEAF});
   }
   for(int j=0;j<33;j++){
    float a=j*2.39996f,y=-.711f+j*.044f;
    V u=xz(a)*(.844f-.317f*sq(y-.366f));
    s.oval(b,u+Y*y,{.038f,.07f,.041f},golden,7,4);
   }
}
void cream(Shape&s,V p,float radius){
 s.mesh(58,33,[&](float u,float v){
   float a=u*tau+v*3.461f;
   float r=(.741f+.228f*sinf(5*v))*(1-.624f*v-.304f*v*v)*(.864f+.191f*sinf(tau*u*9));
   return p+(xz(a)*r+V(.201f*p4(v),v*(.801f+.104f*sin(u*tau*9)+.521f*v),0))*radius;
 },whip,true);
}
void service(Shape&s,float f){
 s.box({0,-.451f,-1},{21,.181f,15},Ink(0x61ada6,MARBLE));
 s.box({0,3.087f,-5.335f},{26,7.1f,.39f},Ink(0x215458,PLAIN));
 for(int i=-6;i<=6;i++){
   float x=i*1.92f;
   s.slab({{x,2.87f,-5.107f}},O,{1.81f,5.918f,.076f},.033f,Ink(i%2?0x679f90:0x4c847b));
   s.slab({{x,2.481f,-4.994f}},O,{1.534f,4.403f,.091f},.043f,Ink(0x195452));
   for(int k:{-1,1})s.rod({x+.726f*k,.357f,-4.918f},{x+.726f*k,4.81f,-4.918f},.026f,brass,9);
   for(float y:{1.39f,2.127f,2.801f}){
    Basis b{{x,y,-4.893f}};
    for(int k=0;k<7;k++){
      float a=(k-3)*.237f;
      V p=b.at(sinf(a)*.923f,cosf(a)*.88f);
      s.rod(b.p,p,.018f,brass,7);
      s.ball(p,.038f,brass,8,5);
    }
    s.torus(b.p,X,Y,.91f,.022f,brass,21,6,.838f,2.303f);
   }
 }
 // A row of dairy lights and tiered pastry stands in soft focus.
 for(int k:{-1,1}){
  V p={k*3.61f,-.369f,-2.69f};
  Basis d{p};
  s.turn(d,{{.011f,.547f},{.073f,.583f},{.117f,.272f},{.361f,.107f},{1.121f,.094f},{1.311f,.265f},{1.351f,.719f},{1.41f,.784f},{1.44f,.071f}},brass,28);
  for(int j=0;j<7;j++){
    V h=p+Y*1.442f+xz(tau*j/7)*.486f;
    s.turn({h},{{0,.151f},{.297f,.198f},{.345f,.201f},{.352f,.061f}},j%2?Ink(0xda3954,VELVET):Ink(0x94542f),18);
    cream(s,h+Y*.281f,.204f);
    s.ball(h+Y*.507f,.068f,strawberry,12,7);
  }
  s.turn({p+Y*1.38f},{{0,.11f},{.38f,.071f},{.736f,.039f},{.859f,.102f},{.926f,.008f}},brass,20);
  for(int j=0;j<2;j++){
   V light={k*(2.27f+1.927f*j),2.742f-.671f*j,-3.911f};
   s.rod(light,light+Y*4,.041f,brass,8);
   s.turn({light},{{-.081f,.27f},{.281f,.193f},{.561f,.064f}},brass,21);
   s.ball(light-Y*.11f,.221f,Ink(V(1.801f,1.421f,.761f),HOT),17,12);
  }
 }
 s.firstCaster=s.tris.size();
 s.turn({},{{-.357f,2.957f,1.502f},{-.278f,3.29f,1.641f},{-.176f,3.511f,1.73f},
   {-.066f,3.861f,1.832f},{.074f,3.932f,1.913f},{.101f,3.944f,1.942f},{.119f,3.821f,1.873f},
   {.041f,3.676f,1.762f},{-.017f,3.401f,1.567f},{-.017f,.002f,.001f}},porcelain,123,.474f);
 for(float t:{0.f,.105f}){
   s.sweep([&](float u){return V((3.89f-t)*super(cosf(tau*u),.474f),.112f-.211f*t,(1.914f-.659f*t)*super(sinf(tau*u),.474f));},
     [](float){return .022f;},brass,181,7);
 }
 for(int j=0;j<146;j++){
   float theta=tau*j/146;
   s.ball({3.813f*super(cosf(theta),.474f),.096f,1.879f*super(sinf(theta),.474f)},.028f,brass,8,5);
 }
 for(int side:{-1,1})for(int j=0;j<5;j++){
   V p{side*(2.99f+.187f*cosf((j-2)*.671f)),.029f,(j-2)*.53f};
   cream(s,p,.361f);
   berry(s,Basis{p+V(.188f*side,.267f,.051f)}.roll(.7f*side).pitch(.394f),.189f);
   for(int i=0;i<3;i++)s.leaf(p,p+V(.274f*side,.281f,.141f*i),p+V(.482f*side,.074f,.28f*(i-1)),.107f,.557f,{0x428645,LEAF});
 }
 for(int i=0;i<19;i++){
   float x=(i-9)*.289f;
   V p{x,.004f,1.453f+.057f*sin(i*1.82f)};
   if(i%4==0){
    s.ball(p+Y*.063f,.096f,strawberry,13,9);
    s.wire(p+Y*.088f,p+V(.061f,.212f,0),p+V(.114f,.196f,.071f),.009f,Ink(0x355e18),8,6);
   }else cream(s,p,.136f+.043f*signedf(i,77));
 }
 (void)f;
}
struct Tea:Light{
 Fitting a;
 Tea(Fitting pose):a(pose){
  skyfill={.631f,.876f,1.044f};bounce={.594f,.31f,.343f};key={1.161f,.911f,.673f};rim={.432f,.253f,.178f};
  zenith=rgb(0xccefeb);horizon=rgb(0xd4896a);
  occlusion=1.33f;ambient=.78f;atmos=rgb(0x49aaa0);mist0=6.763f;mist1=13.341f;haze=.604f;
 }
 V surface(Pixel g,const Raster&r)const{
   V p=g.p;
   int m=g.ink.mat;
   if(m==MARBLE){
    float q=p.x+p.z*.843f+noise(p.x,p.z)*.718f;
    float v=sin(q*3.7f+.313f*sin(61*q)+noise(8*p.x,p.z*6)*.963f);
    g.ink.color+=V(.139f,.201f,.147f)*bell(v*6);
    g.ink.color*=.914f+.077f*noise(31*p.x,p.z*18);
   }
   if(m==HOT)return g.ink.color;
   V c=paint(g,r);
   if(m==VELVET)c+=V(.021f,.129f,.229f)*sat(g.nv);
   if(m==CREAM)c+=V(.119f,.083f,.064f)*sat(.73f+g.n.y);
   if(m==STUD)c+=V(.371f,.206f,.068f);
   if(m==BERRY)c+=V(.611f,.173f,.137f)*p16(sat(dot(unit(V(.419f,.638f,1)),g.n)));
   if(m==STONEWARE||m==MARBLE){
     float sx=abs(p.x)/(2.497f+.341f*a.fold),sz=abs(p.z)/(.87f+.242f*a.fold);
     float k=p8(sx)+p8(sz);
     float glow=bell((k-.873f)*.56f);
     c*=1-.341f*ease(2.134f,.106f,k);
     c+=V(.613f,.122f,.036f)*glow;
     c+=V(.116f,.182f,.186f)*p4(1-g.nv);
   }
   return fog(c,g.d);
 }
};

V streak(V d,float parallax){
 float x=d.x+.121f*d.y+.146f*parallax;
 float y=d.y+.183f*d.z;
 float bar=.95f*bell((x+.604f)*26)+.63f*bell((x+.459f)*67)+.928f*bell((x-.643f)*14)+.486f*bell((x-.564f)*47);
 float strip=.812f*bell((y-.609f)*18)+.381f*bell((y+.41f)*26);
 return V(1.21f,1.084f,.882f)*bar*ease(-.26f,.409f,d.y)+V(.701f,1.123f,1.182f)*strip;
}
void subtract(Print&out,const Print&solid,const solid::Shell& jelly,const solid::Shell& traps,const solid::Negative& layers,int ss,const Fitting&pose){
 const Frame base=out.film;
 int w=out.w,h=out.h;
 float scale=w/1024.f;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int id=y*w+x;
   bool solidAt=solid.depth[id]<100;
   V behind=solidAt?solid.film.pix[id]:base.pix[id];
   float far=solidAt?solid.depth[id]:out.depth[id];
   bool inside=false;
   V ray=out.ray(x,y);
   float meanDepth=100,stretch=1/max(.03f,dot(ray,out.cam.b.z));
   V color;
   for(int k=0;k<ss*ss;k++){
      int xx=x*ss+k%ss,yy=y*ss+k/ss;
      auto hit=jelly.at(xx,yy);
      if(!hit||hit->leave<=hit->enter||hit->enter>far){color+=behind;continue;}

      V n=hit->front;
      if(dot(n,ray)>0)n=-n;
      float incidence=-dot(ray,n);
      float fresnel=p4(1-incidence);
      float dx=dot(n,out.cam.b.x),dy=dot(n,out.cam.b.y);
      // A ray entering the soft outer mould bends before it reaches the suit.
      // Limit the recovered parallax to avoid duplicating a cuff near a ridge.
      V wall=out.cam.b.p+ray*(hit->enter*stretch);
      constexpr float eta=1/1.343f;
      V insideRay=ray*eta+n*(eta*incidence-sqrtf(1-eta*eta*(1-sq(incidence))));
      float estimate=min(.881f,.436f*(hit->leave-hit->enter)*stretch);
      V q=out.screen(wall+insideRay*estimate);
      float warp=.306f*ease(.037f,.407f,incidence)*ease(.67f,.31f,abs(n.y))*ease(.116f,.621f,estimate);
      int ox=xx+int(roundf(clamp((q.x-x)*warp,-12.f*scale,12.f*scale)*ss));
      int oy=yy+int(roundf(clamp((q.y-y)*warp,-9.f*scale,9.f*scale)*ss));
      int pick=clamp(ox/ss,0,w-1)+w*clamp(oy/ss,0,h-1);
      bool solidAt=solid.depth[pick]<100;
      float exit=min(hit->leave,solidAt?max(hit->enter+.036f,solid.depth[pick]):out.depth[id]);
      float t=(exit-hit->enter)*stretch;
      if(t<.0001f){color+=behind;continue;}
      inside=true;
      auto cut=layers.at(ox,oy);
      float removed=cut?stretch*cut->between(hit->enter,exit):0;
      float optical=max(0.f,t-removed);
      V refracted=solidAt?solid.film.pix[pick]:base.bilerp(x-dx*scale*43,y+dy*scale*36);
      V kappa=solidAt?V(.101f,.384f,.528f):V(.173f,1.482f,1.388f);
      V transmission=solid::absorption(kappa,optical);
      V bounce=reflect(ray,n);
      V reflection=streak(bounce,x/float(w));
      V tint=V(.886f,.043f,.021f)*(1-expf(-optical*.784f));
      V c=refracted*transmission+tint*(solidAt?.104f:1.f);
      if(!solidAt){
        float seam=sin(wall.x*16.751f+wall.y*3.972f+6*dx)+.716f*sin(wall.x*7.632f+.376f*wall.y);
        float streak=bell(seam*5)*(.612f+.415f*sat(wall.y));
        c*=V(.717f,.757f,.736f)+V(.268f,.178f,.22f)*sat(.032f+.83f*wall.y);
        c+=V(.196f,.043f,.027f)*streak*p4(sat(1-abs(dx)));
        c+=V(.224f,.041f,.014f)*bell((wall.y-.139f)*16);
      }
      c+=V(.176f,.033f,.009f)*bell((t-1.48f)*1.77f)*(.41f+.462f*incidence);
      if(removed>.0003f&&!solidAt){
         V a=cut->front,b=cut->back;
         if(dot(a,ray)>0)a=-a;
         if(dot(b,ray)>0)b=-b;
         float lip=1-sat(-dot(a,ray));
         float edge=p4(lip);
         float slab=ease(.001f,.056f,removed);
         float soft=.218f+.782f*sat(dot(a,unit(V(-.527f,.67f,.722f))));
         V caustic=streak(reflect(ray,a),.5f)+streak(reflect(ray,b),-.5f)*.51f;
         float focus=.761f+.239f*sat(dot(b,unit(V(.271f,-.669f,1))));
         // Illuminate the cut through both faces. An interior ray sees the
         // dining room at a different angle through the air than through syrup.
         V bend=a*.703f-b*.527f;
         V image=base.bilerp(x+scale*157*dot(bend,out.cam.b.x),y-scale*181*dot(bend,out.cam.b.y));
         V light=mix(V(1.021f,.064f,.024f),image*V(1.191f,1.038f,.933f),sat(removed*1.926f+.139f));
         float cross=dot(a,b);
         V inner=light*(.66f+.367f*soft+.087f*focus);
         inner+=V(.144f,.041f,.022f)*sat(cross);
         inner*=1-.711f*bell((lip-.378f)*8.91f);
         inner+=V(1.39f,1.042f,.911f)*edge;
         inner+=V(1.169f,1.008f,.862f)*caustic*(.342f+.586f*lip);
         inner+=V(.633f,.368f,.154f)*p8(sat(dot(a,unit(V(.421f,-.573f,.722f)))));
         float frontGel=sat((cut->p[0].a-hit->enter)*stretch);
         V stain=solid::absorption(V(.08f,.367f,.514f),frontGel);
         inner=inner*stain+V(.519f,.016f,.009f)*(1-expf(-frontGel*.613f));
         inner+=V(.041f,.198f,.206f)*edge;
         c=mix(c,inner,.938f*slab);
      }
      float wave=wall.y-.487f-.217f*wall.x+.116f*sin(wall.x*3.162f-pose.f*.113f)+.233f*sin(pose.f*.269f)*pose.fold;
      float lens=bell((wave+.61f*dy)*8)*(.083f+.186f*pose.fold);
      c=mix(c,V(.926f,.031f,.013f),lens*sat(1.15f*optical));
      c+=V(.213f,.041f,.022f)*bell((wave+.611f*dy+.093f)*33);
      c+=reflection*((solidAt?.068f:.135f)+.814f*fresnel);
      c+=V(.728f,.262f,.184f)*fresnel;
      c+=V(.819f,.361f,.199f)*(solidAt?.068f:1.f)*p16(sat(dot(n,unit(V(-.041f,.832f,.574f)))));
      if(!solidAt){
         const auto *bubble=traps.at(xx,yy);
         if(bubble&&bubble->enter>hit->enter&&bubble->enter<hit->leave&&(!removed||bubble->enter<cut->p[0].a)){
            V v=bubble->front;
            if(dot(v,ray)>0)v=-v;
            float redge=sat(dot(v,ray)+1);
            c=mix(c,V(.364f,.04f,.01f),.514f*sat(1-v.y));
            c+=V(1.037f,.797f,.362f)*(sq(redge)*.51f+p4(sat(-.39f*v.x+.84f*v.y+.361f*v.z)));
         }
      }
      c*=.924f+.076f*incidence;
      color+=c;
      meanDepth=min(meanDepth,hit->enter);
   }
   out.film.pix[id]=color*(1.f/(ss*ss));
   out.depth[id]=inside?meanDepth:far;
 }
}
Frame render(int w,int h,float f){
 Fitting pose(f);
 float sweep=ease(0,117,f),exit=ease(94,143,f);
 V eye={-2.411f+4.302f*sweep+.411f*exit,1.139f+.526f*sweep+.721f*exit,5.508f-.184f*sinf(f*pi/143)+.173f*exit};
 V aim={-.716f+1.067f*sweep,1.132f-.267f*exit,0};
 Camera camera;camera.look(eye,aim,59.93f+3.482f*exit,-.019f*sin(f*pi/143));
 Sun key={unit(V(-.634f,.849f,.896f)),{0,1,0},9,1024,.006f};
 Shape set,block,buttons,traps;
 service(set,f);
 aspic(block,pose);
 Tea lights(pose);Print picture(w,h),accents(w,h);
 picture.expose(set,camera,key,lights);
 picture.soften(dist(eye,aim)-.336f,21,.937f,11);
 constexpr int ss=2;
 solid::Shell outside(block,camera,w*ss,h*ss);
 aerate(traps,pose);
 solid::Shell bubbles(traps,camera,w*ss,h*ss);
 solid::Negative air(camera,w*ss,h*ss,{pose.x,1.081f,0},{1.047f,1.16f,.87f});
 jacket(air,buttons,pose);
 key.resolution=576;
 accents.expose(buttons,camera,key,lights);
 subtract(picture,accents,outside,bubbles,air,ss,pose);
 picture.soften(dist(eye,aim)-.41f,5.33f,1.113f,7);
 return picture.finish(.389f,.216f,.01f,.982f);
}
}
