#pragma once
#include "musicHall.hpp"
namespace saloon{
struct Chorus{
 Lens&s;float f,b,time,join,reach,lift,lean,beat,shock;Actor A,B;V jug;
 V ivory=rgb(0xffedc9),coal=rgb(0x291d24);
 Chorus(Lens&s):s(s),A{s},B{s}{
  f=floorf(s.f*2/3.f)*1.5f;b=floorf(f/2.5f);time=f/143;
  join=S(91,108,f);reach=window(13,36,71,92,f);lift=S(34,68,f);lean=S(54,78,f);
  beat=sn(tau*(f+1.33f)/21);shock=window(60,69,81,96,f);
  jug={-8+16*sn(lift*pi),-5+287*lift,417+19*sn(pi*lift)};
  float x=-34-86*lean+6*beat;
  A.skull=pose({x,67+9*beat+26*shock,-15-45*shock},.061f+.56f*shock,-.11f*beat-.086f*shock,.08f*beat-.21f*shock);
  A.gaze=mix(V(0,67,860),V(244,68,158),window(57,63,87,98,f));
  A.wide=.72f;A.hair=rgb(0x201726);A.iris=rgb(0x4c3d39);A.skin=rgb(0xe7b985);A.lips=rgb(0xd38075);
  A.smile=.43f+.27f*join-.59f*shock;A.pout=.18f+.34f*shock+.2f*beat;A.open=.19f+.95f*S(-.74f,.56f,beat)+.37f*shock;
  A.blink=window(54,57,59,63,f)+window(86,87,89,95,f);
  A.alarm=.43f+1.3f*shock;A.brow=1.4f*beat;A.cheeks=.63f;
  float h=327-211*lean;
  B.skull=pose({h,40+31*lean+9*beat*join,-128+29*lean},-.51f+.36f*join,-.04f+.14f*beat*join,.28f*(1-join)-.12f*beat*join);
  B.gaze=mix(V(-80,67,73),V(0,0,803),join);B.iris=rgb(0x3a434c);B.hair=rgb(0x26232b);B.skin=rgb(0xf2c591);B.lips=rgb(0xba6758);
  B.alarm=.42f+1.1f*shock;B.brow=-1.8f+2.2f*join;B.pout=.31f*join;
  B.open=.079f+join*(.24f+.86f*S(-.51f,.73f,beat));B.smile=.45f*join;B.blink=window(80,84,88,94,f);
 }
 void set(){
  s.grid(141,14,CURTAIN,[&](float u,float v){
    float x=(u-.5f)*2300,y=(v-.5f)*1670;
    return Point({x,y,-742+29*sn(x*.061f+.5f*sn(v*8))},rgb(0x5f4b45),x,y);
  });
  for(float d:{-1.f,1.f}){
    for(int j=0;j<10;j++){
     float a=tau*(j/26.f)-.7f;
     s.egg({d*(375+207*cs(a)),79+302*sn(a),-541},{14,14,14},ivory,LAMP,10,7);
    }
    s.tube(76,11,METAL,rgb(0xb88a49),[&](float u){return V(d*(376+229*cs(u*pi-1)),79+323*sn(u*pi-1),-560);},9.f);
    s.egg({d*265,362,-560},{24,24,14},ivory,LAMP,9,6);
    for(int k=0;k<12;k++){
      float x=d*(202+45*k),r=13+7*noise(k);
      V p={x,-107,-404};
      s.tube(16,14,STEEL,rgb(0x967653),[&](float u){return p+Y*(u*(72+68*noise(k,6)));},[&](float u){return r*(1-.59f*S(.56f,.78f,u));});
      s.egg(p+Y*44,V(r*.85f,12,r*1.05f),ivory,MATTE,9,6);
    }
    s.block({d*451,-125,-420},{267,21,99},rgb(0x624634),WOOD);
  }
  s.block({0,-214,198},{760,35,204},rgb(0x604439),WOOD);
  s.block({0,-120,421},{346,15,65},rgb(0x704c34),WOOD);
  s.stick({-333,-111,486},{333,-111,486},4,ivory,METAL);
  for(float d:{-1.f,1.f})for(int j=0;j<2;j++){
    float y=-23+94*j;
    s.block({d*187,y,403},{64,3,31},rgb(0x423726),WOOD);
    s.stick({d*126,y,437},{d*248,y,437},2.7f,ivory,METAL);
    if(!j)for(int i=0;i<2;i++)s.stick({d*(128+i*119.f),-127,417},{d*(128+i*119.f),201,417},3.5f,ivory,METAL);
  }
 }
 void barman(){
  V chest={A.skull.p.x-9,-78,-63};
  Tailor t{s,A,chest};t.vest=rgb(0x5f5750);t.silk=rgb(0xc0725d);
  t.torso();A.head();t.pomade();t.moustache(.75f+.24f*beat);
  for(float d:{-1.f,1.f}){
    float theta=(d<0?-1:1)*beat;
    V start=chest+V(142*d,4,0);
    V palm=chest+V((121+29*theta)*d,32+70*theta+48*shock,244);
    if(d>0)palm.x+=43*(1-lean);
    V wrist=palm+V(-36*d,-34,-16);
    V elbow=t.joint(start,wrist,216,196,V(.43f*d,-1,.27f));
    t.arm(start,elbow,wrist,ivory,45);
    t.grasp(palm-X*41*d,X*d,Y,Z,A.skin);
    float sw=(.31f*theta-.19f)*d;
    Local prop(s,pose(palm+Z*18,0,.12f,sw));
    s.stick({0,-48,0},{0,81,0},5.5f,ivory,STEEL,10);
    if(d>0){
      s.stick({-38,72,0},{38,72,0},8,rgb(0x4a3530),WOOD,13);
      s.tube(65,7,STEEL,ivory,[&](float u){return V(11*cs(u*tau*5),80+82*u,11*sn(u*tau*5));},2.9f);
    }else s.egg({0,104,0},{17,36,8},ivory,METAL);
  }
 }
 void guest(){
  V chest=B.skull.p+V(42,-146,-67);
  Tailor t{s,B,chest};t.vest=rgb(0x211f2d);t.silk=rgb(0x7c8b72);
  t.torso();B.head();
  {
   Local head(s,B.skull);s.egg({0,39,-18},{77,74,74},B.hair,HAIR,31,19);Local hat(s,pose({0,60,0},0,.12f,-.108f));
   s.egg({0,12,0},{78,71,78},coal,CLOTH,34,19);
   s.egg({0,0,0},{99,10,97},coal,CLOTH,47,12);
   s.tube(15,43,TINT,ivory,[&](float u){return Y*(u*16+9);},78.f);
  }
  V start=chest+V(111,0,0),palm=chest+V(19,join*(135+69*beat)-42,238);
  V wrist=palm+V(36,-34,-16);
  t.arm(start,t.joint(start,wrist,206,194,V(1,-.7f,.11f)),wrist,coal,45);
  t.grasp(palm+X*41,-X,Y,Z,B.skin);
  {
    Local spoon(s,pose(palm+Z*18,0,0,.26f*beat));
    s.stick({0,-14,0},{0,138,0},4,ivory,METAL,10);
    s.egg({0,151,0},{15,28,6},ivory,STEEL,16,8);
  }
  if(reach>.002f&&f<75){
    V wrist=jug+V(72+442*(1-reach),109+38*(1-reach),53);
    V elbow=mix(start,wrist,.42f)+V(186+648*lift,-76+325*lift,-137);
    t.arm(chest+X*178+X*(471*lift),elbow,wrist,coal,43);
    V palm=wrist+V(-33,-2,0);
    t.grasp(palm,-X,Y,-Z,B.skin);
  }
 }
 V shade(Surface a,int x,int y){
  V c;
  if(a.mat==LAMP)c=K*2.6f;
  else if(a.mat==EYE)c=eyeLight(a,A.iris,s.key,unit(s.light.f.p-a.p),s.sky,1);
  else{
    if(a.mat==CURTAIN)a.c*=.46f+.52f*sq(sn(.031f*a.u));
    if(a.mat==CLOTH)a.c*=.81f+.042f*fnoise(a.u*.33f,a.v*.21f);
    if(a.mat==WOOD)a.c*=.87f+.13f*fbm(a.u*.017f,a.v*.147f);
    c=s.shade(a,x,y,.71f,.18f,.053f);
    if(a.mat==STEEL||a.mat==METAL)c+=K*(.1f+1.8f*high(dot(a.n,unit(V(.34f,.76f,.37f)))));
  }
  float l=luma(c);float red=a.mat==LIPS?1.f:a.mat==ROUGE?.93f:0;
  float green=a.mat==TINT||a.mat==THREAD?.91f:0;
  // Neutral silver density and two wet pigment mattes. All three travel
  // through the lens in one sample so the bottles also invert the brushwork.
  return {l,red,green};
 }
 struct Bottle{V p;float r;int idx;};
 vector<Bottle> bottles;
 void bottle(V p,float r,int index){
  int id=bottles.size();bottles.push_back({p,r,index});
  {
    Local bottle(s,pose(p,0,0,index<0?.074f*sn(pi*lift):0));
    s.grid(54,33,GLASS,[&](float u,float v){
      float a=tau*u,b=pi*(v-.5f);
      V q={sn(a)*cs(b),sn(b),cs(a)*cs(b)};
      return Point(q*r,V((float)id,0,0),q.x,q.y);
    },true);
    float h=index<0?1.36f:1.71f;
    s.grid(20,12,MIRROR,[&](float u,float v){
      float a=tau*u,w=(.277f+.26f*g(v,0,.23f)+.061f*sn(pi*v*2))*r;
      return Point({sn(a)*w,r*(.86f+(h-.86f)*v),cs(a)*w},ivory,u,v);
    },true);
    s.egg({0,r*h,0},{r*.36f,r*.107f,r*.36f},ivory,MIRROR,21,7);
    if(index>=0)s.egg({0,r*(h+.22f),0},{r*.24f,r*.29f,r*.24f},ivory,MIRROR,15,8);
    s.egg({0,-r*.99f,0},{r*.62f,r*.087f,r*.62f},ivory,METAL,28,7);
    s.tube(42,6,ROUGE,ivory,[&](float u){return V(sn(u*tau)*r*.29f,h*r*.89f,cs(u*tau)*r*.29f);},.056f*r);
  }
 }
 void refraction(){
  vector<V> base=std::move(s.color);auto dep=std::move(s.z);
  s.verts.clear();s.tri.clear();s.LS=0;
  bottle(jug,102,-1);
  int h=0;for(float d:{-1.f,1.f})for(int j=0;j<3;j++)for(int k=0;k<2;k++)bottle({d*(156+k*58.f),-76+j*94.f,414},27.6f,h++);
  V screen=s.cam.screen(A.skull(0,-29,52))/s.ss;
  s.shoot([&](Surface a,int x,int y){
    int i=(y/s.ss)*s.w+x/s.ss;
    if(-s.cam.f.inverse(a.p).z*dep[i]>1)return base[i];
    V r=reflect(a.view,a.n);
    float n=sat(dot(a.n,a.view)),fres=high(1-n);
    if(a.mat==ROUGE)return V(.49f,.97f,0);
    if(a.mat==METAL)return V(.19f+1.62f*high(r.y),0,.51f);
    if(a.mat==MIRROR)return V(.07f+.47f*sq(cs(6*r.x))+.87f*high(r.y),.01f,.04f);
    Bottle b=bottles[int(a.c.x+.5f)];
    float u=a.u,v=a.v,k=sq(u)+sq(v);
    float scale=(b.idx<0?145.f:88.f+7*sn(b.idx*2.f))*(1+.33f*k+.54f*k*k);
    // The observer sees the same bar through a constellation of convex bowls.
    float chief=b.idx<0?.034f:-.041f+.038f*sn(b.idx*1.5f);
    float sx=screen.x+(chief*b.p.x-scale*u)*s.w/905.f;
    float sy=screen.y+(scale*v+(b.idx<0?8.f:16.f+7*sn(2.1f*b.idx)))*s.w/905.f;
    V c=sample(base,s.w,s.h,sx,sy);
    float glint=g(u,-.59f,.062f)*g(v,.4f,.37f)+g(u,.61f,.043f)*g(v,.48f,.24f);
    float border=g(k,.83f,.046f)+.72f*g(k,.94f,.028f)+.39f*g(k,.67f,.045f);
    float sat=S(.71f,.93f,k);
    c.x=c.x*(.83f-.48f*sat)+.038f+2.4f*glint+.89f*border+.47f*fres+1.36f*sq(pos(r.y-.52f));
    c.y*=1-.76f*sat;c.z+=.39f*g(k,.82f,.09f)+.26f*g(v,-.72f,.077f);
    return c;
  },[&](int x,int y){return base[y*s.w+x];});
 }
 void dye(){
  auto negative=s.color;
  for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
   int i=y*s.w+x;
   float u=float(x)/s.w,v=float(y)/s.h;
   float dx=(1.75f*randpm((int)b,46)+1.64f*fnoise(u*41-v*6,v*23+b*2))*s.w/1024;
   float dy=(1.63f*randpm((int)b,29)+2.1f*fnoise(u*32+b*3,v*48))*s.w/1024;
   V base=negative[i];
   auto ink=[&](float x,float y){return sample(negative,s.w,s.h,x,y);};
   V stain=ink(x+dx,y+dy)*.47f;
   for(int k:{-1,1})stain+=ink(x+dx+k*2.2f,y+dy+k)*.155f+ink(x+dx+k,y+dy-k*2.1f)*.11f;
   float tooth=fnoise(u*286,v*178)+.63f*fnoise(u*136+v*51,v*23);
   float red=S(.059f,.83f,stain.y+.082f*tooth),green=S(.12f,.85f,stain.z+.087f*tooth);
   float wobble=.98f+.038f*randpm(int(f),81);
   float d=base.x;d=d/(.74f+d)*1.20f;
   d=sat((sqrt(d)-.065f)*1.11f);
   V c=V(1,.962f,.861f)*d+V(.022f,.02f,.023f);
   if(!s.control){
    c=mix(c,V(.48f+.65f*d,.016f+.15f*d,.06f+.18f*d),red*(.88f+.097f*tooth));
    c=mix(c,V(.025f+.18f*d,.46f+.57f*d,.27f+.34f*d),green*(.85f+.127f*tooth));
   }
   float vignette=1-.72f*(sq(u-.5f)+sq(v-.5f));
   float rounded=high(high(abs(u-.5f)*1.988f))+high(high(abs(v-.5f)*1.96f));
   float grain=randpm(i,int(f),93)+randpm(i,33,int(f));
   float scratch=.067f*g(u,.069f+.0021f*sn(.17f*f+.35f*v),.00078f)+.096f*g(u,.942f-.0013f*sn(.12f*f+v),.00069f);
   s.color[i]=(c*(wobble*vignette*(1-.85f*S(.95f,1.13f,rounded)))+K*(grain*.023f+scratch))*255;
  }
 }
 void run(){
  s.camera({0,0,937},{.42f*sn(f*1.13f),.61f*cs(f*1.17f),0},36.8f);
  s.shadows(1000,{-900,995,1286},{0,0,48},1.06f);
  s.key=V(1.54f,1.41f,1.32f);s.sky=K*.41f;s.bounce=K*.27f;s.rim=K*.58f;
  s.ao=.54f;s.bias=4;s.grain=0;
  set();barman();guest();
  s.shoot([&](Surface a,int x,int y){return shade(a,x,y);},[&](int,int){return V(.036f,0,0);});
  refraction();dye();
 }
};
}
inline void chorusShot(Lens&s){saloon::Chorus(s).run();}
