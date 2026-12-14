#pragma once
#include "portrait.hpp"
namespace lido {
struct SurfaceBreak{
 Lens& s;Actor A;float f,grip,peel,run,rise,smile,rollover;
 V cap=rgb(0xf49825),rim=rgb(0xe13a58),rubber=rgb(0x142b42),skin=rgb(0xb36d47);
 Frame cups[2];
 SurfaceBreak(Lens&s):s(s),A{s},f(s.f){
   grip=window(0,27,111,138,f);
   peel=window(25,52,87,118,f);run=window(29,38,55,65,f);
   rise=window(37,69,84,104,f);smile=window(46,67,105,137,f);
   rollover=.078f*sn(.04f*f)-.074f*rise;
   A.female=1;A.wide=.22f;A.hair=rgb(0x301a1d);A.skin=skin;A.flush=rgb(0xbd513d);A.lips=rgb(0xb32d42);A.iris=rgb(0x74462d);
   A.skull=pose({-16+7*sn(.041f*f),5-4*rise+3*cs(.095f*f),-37+34*rise+13*sn(.035f*f)},.071f+.16f*peel-.18f*smile,-.026f+.104f*rise,rollover);
   A.blink=window(11,16,27,36,f)+window(50,54,55,61,f)+window(97,101,113,124,f);
   A.squint=.22f+.51f*(1-peel)-.21f*rise;A.alarm=.24f+.91f*rise;A.wink=.9f*window(18,31,36,48,f);
   A.gaze=mix(V(-35,6,371),V(174,-76,299),window(20,41,49,60,f));A.brow=2.5f*peel;
   A.smile=smile;A.pout=.41f*(1-peel);A.asym=1.1f*smile;A.open=.04f+.73f*smile;A.seal=1-peel;
   for(int j=0;j<2;j++){
    float d=2*j-1,t=j*peel;
    cups[j]=pose({d*31+19*t,6+25*t,67+41*t},d*.27f+.47f*t,-.035f-.51f*t,.054f*d+.21f*t);
   }
 }
 void pool(){
  // Glazed lane tiles, wall bays, sawtooth clerestory and their wet coping.
  s.grid(27,11,POOL,rgb(0x0784aa),3840,1296,[&](float u,float v){return V(-1920+3840*u,-1296+1320*v,-1450);});
  s.grid(34,27,POOL,rgb(0x46b5b4),3960,2400,[&](float u,float v){return V(-1980+3960*u,-440,-1460+2400*v);});
  s.grid(1,1,WALL,rgb(0xf4dbb5),3300,720,[&](float u,float v){return V(-1650+3300*u,20+720*v,-1480);});
  for(int j=-5;j<=5;j++){
   s.block({j*235.f,429,-1440},{98,263,8},rgb(0x99e6fb),LAMP);
   s.block({j*235.f+106,420,-1406},{8,356,13},rgb(0x306478),CLOTH);
   s.block({j*235.f,253,-1410},{108,7,12},rgb(0x356372),CLOTH);
  }
  for(int k=0;k<2;k++)s.block({0,59.f+k*75.f,-1422},{1712,13,39},k?rgb(0x126581):rgb(0xf8f0e8),CLOTH);
  for(float d:{-1.f,1.f}){
    for(int i=0;i<26;i++){
      V p={d*(187+3*sn(.17f*i+f*.081f)),4*sn(i*.51f-f*.086f),-1364+i*56.f};
      V c=(i/3)%2?rgb(0xf94724):rgb(0xffde6e);
      s.grid(20,12,CLOTH,[&](float u,float v){
        float a=u*tau,r=22+7*sq(sn(v*pi*3));
        return Point(p+V(r*sn(a),r*cs(a),52*v),c,a*25,52*v);
      },true);
      s.egg(p+Z*30,{19,19,36},c,CLOTH,12,8);
    }
    s.tube(42,11,METAL,rgb(0xb6cdcf),[&](float u){return V(d*519,76+158*sn(pi*u),-1170+174*u);},12.f);
  }
 }
 void swimmer(){
  A.neck({-12,-162,-62},1.14f);
  s.egg({-11,-201,-56},{197,85,79},skin,SKIN,39,27);
  A.head();
  Local head(s,A.skull);
  s.grid(105,34,SILK,[&](float u,float v){
    float a=(u-.5f)*tau,b=.5f*pi*v;
    float low=-17+57*cs(a)+4*sn(5*a),y=low+(115-low)*sn(b);
    V p=A.profile(min(104.f,y-8));
    float ridge=(1.33f*sn(118*v+5*sn(a*3))+1.3f*sn(19*a+38*v))*S(.36f,.04f,v);
    float r=(p.x+4+ridge)*S(115.1f,111,y);
    V q={r*sn(a),y,-4+(r+8*S(115,103,y))*cs(a)};
    V c=v<.043f?rgb(0xe43b21):cap;
    return Point(q,c,a,v);
  },true);
  // Water pearls stay in cheek coordinates during the head roll.
  for(int k=0;k<94;k++){
    float x=randpm(k,6)*57,y=-43+80*noise(k,31);
    if(y>-7&&y<19)continue;
    float r=.17f+1.34f*high(noise(k,1));
    V p=A.front(x,y-r*S(2,137,f)*4,r*.31f+.46f);
    s.egg(p,{r,r*1.37f,r},rgb(0xf4e5d8),TEAR,7,6);
  }
 }
 V rimPoint(int j,float u,float r,float depth){
   float a=tau*u,d=2*j-1;
   float y=sn(a)*(16.46f+.71f*cs(a)),x=cs(a)*22.46f;
   V p=cups[j](x*r,y*r,depth+.061f*d*x);
   return p;
 }
 void goggles(){
  Local head(s,A.skull);
  for(int j=0;j<2;j++){
    float d=2*j-1;
    V start=rimPoint(j,j?0:.5f,1.15f,0);
    for(int k=0;k<2;k++){
      V band={0,4.7f*(k?1.f:-1.f),0};
      s.arc(start+band,V(86*d,14,63)+band,V(84*d,9,-18)+band*1.6f,V(62*d,14,-57)+band*1.9f,2.31f,rubber,TAPE,27,8);
    }
    s.grid(84,10,SHIELD,[&](float u,float v){
      float r=1.09f+.094f*sn(v*pi)+.06f*cs(v*3*pi);
      return Point(rimPoint(j,u,r,-6+12*v),mix(rubber,rgb(0x39475b),v),u,v);
    },true);
    s.tube(71,12,SHIELD,rim,[&](float u){return rimPoint(j,u,1.06f,6.5f);},2.72f);
    s.tube(71,9,SHIELD,rgb(0xffc358),[&](float u){return rimPoint(j,u,.949f,7.61f);},1.03f);
    s.tube(51,9,SHIELD,rubber,[&](float u){return rimPoint(j,u,1.007f,-5.f);},2.65f);
  }
  V p=rimPoint(0,0,1.06f,6),q=rimPoint(1,.5f,1.06f,6);
  s.arc(p,p+V(4,8,7),q+V(-4,6,9),q,2.7f,rim,SHIELD,25,9);
 }
 void fingers(){
   if(f>=139)return;
   Local head(s,A.skull);
   Frame g=cups[1];V d=V(125,-168,-47)*(1-grip);
   V lower=rimPoint(1,.93f,1.004f,3)+d,upper=rimPoint(1,.07f,1.045f,4)+d;
   V palm=g(67,-39,4)+d;
   s.egg(palm,{29,39,24},skin,HAND,29,16,pose({},.15f,.11f,-.32f));
   s.tube(13,19,SKIN,skin,[&](float t){return palm+V(49*t,-143*t,-35*t);},[](float t){return 24+11*t;});
   V n=unit(g.z+Z);
   V a=upper+g.dir({19,5,7}),b=a+g.dir({21,-5,-3}),c=palm+Y*19;
   ringFinger(s,upper,a,b,c,n,8.3f,skin,.68f);
   ringFinger(s,lower+V(-3,0,3),lower+g.dir({7,-9,8}),palm+V(-16,-9,11),palm+V(0,-18,6),n,10.1f,skin,.48f);
   for(int j=0;j<3;j++){
    V p=palm+V(6+9.f*j,16-5.f*j,4);
    V b=p+g.dir({11-5.f*j,32-3.f*j,8});
    V a=b+g.dir({-11,4,-10});
    ringFinger(s,a+g.dir({-12,-8,-7}),a,b,p,g.x,7.7f-.3f*j,skin);
   }
 }
 void water(){
   V p=A.skull(rimPoint(1,.742f,1,1));
   if(run>.01f){
    s.grid(21,34,TEAR,[&](float u,float v){
      float t=u*2-1;
      V q=p+V((t*7+1.4f*sn(16*v+.51f*f))*run*(1-v*v)+v*3,-v*(27+13*peel)*run,2.5f*sn(t*5+v*9+.47f*f)+9*v);
      return Point(q,rgb(0xe7faff),u,v);
    });
   }
   for(int k=0;k<128;k++){
    float t=(f-29-noise(k,683)*33)/14;
    if(t<=0||t>=1)continue;
    float r=(.54f+1.41f*noise(k,1))*sn(t*pi);
    V q=p+V(randpm(k,15)*(9+25*t),-104*t*t+18*noise(k,18)*t,6+t*(18+30*noise(k,69)));
    s.egg(q,V(r,r*(1.4f+t),r),rgb(0xddffff),TEAR,8,5);
   }
   for(int k=0;k<157;k++){
    float t=frac(f*.011f+noise(k,83)),r=sqrt(sn(pi*t))*(.56f+2.83f*sq(noise(k,61)));
    V q={randpm(k,356)*167+11*sn(t*8),-187+186*t,43+83*randpm(k,176)};
    s.egg(q,V(r*1.04f,r,r),rgb(0xa8e4fd),FOAM,9,7);
   }
 }
 V light(Surface a,int x,int y){
   V n=a.n,v=a.view,p=a.p,dir=unit(s.light.f.p-p),r=reflect(v,n);
   float nv=sat(dot(n,v)),sun=p32(sat(dot(r,dir))),pane=g(r.x,-.38f,.14f)*g(r.y,.63f,.24f);
   if(a.mat==LAMP)return albedo(a.c)*3.2f;
   if(a.mat==EYE)return eyeLight(a,A.iris,s.key,dir,s.sky,.52f+.48f*s.visible(p,n,dot(n,dir)),1.1f);
   if(a.mat==POOL){
    float joint=max(S(.466f,.5f,abs(frac(a.u/75)-.5f)),S(.466f,.5f,abs(frac(a.v/75)-.5f)));
    a.c=mix(a.c,rgb(0xfff0da),joint);
    a.c*=.91f+.21f*noise(floorf(a.u/75),floorf(a.v/75));
    if(abs(p.x)<91)a.c*=.27f;
   }
   if(a.mat==TEAR||a.mat==FOAM){
    V col=albedo(a.c);
    return col*(.099f+.86f*sq(1-nv)+.29f*sat(-r.y)+pane*1.7f+sun*2.1f);
   }
   if(a.mat==FACE||a.mat==HAND||a.mat==SKIN||a.mat==LIPS||a.mat==SKIN2){
    float dry=fnoise(a.u*.92f,a.v*.91f);
    a.c*=1+.052f*dry;
    if(a.mat==FACE)a.c=mix(a.c,rgb(0x5e261d),.47f*S(.46f,.84f,dry)*g(a.v,-13,9));
   }
   if(a.mat==SILK){
     float u=a.u,v=a.v;
     float k=sn(u*3.14f+v*8);
     a.c=mix(a.c,rgb(0xffe661),S(.55f,.58f,k));
   }
   float shine=a.mat==SHIELD||a.mat==METAL?.24f:.091f;
   V c=s.shade(a,x,y,.9f,.18f,shine);
   if(a.mat!=CLOTH&&a.mat!=WALL)c+=V(.84f,.94f,1.f)*((sun+pane)*shine*2.1f+high(1-nv)*.19f);
   return c;
 }
 void glass(){
   auto base=std::move(s.color);auto depth=std::move(s.z);
   s.verts.clear();s.tri.clear();s.LS=0;
   Local head(s,A.skull);
   for(int j=0;j<2;j++)s.grid(61,11,GLASS,[&](float u,float v){
    float x=cs(tau*u)*v,y=sn(tau*u)*v;
    return Point(rimPoint(j,u,v*.977f,7.16f+3*(1-v*v)),V(j,0,0),x,y);
   },true);
   s.shoot([&](Surface a,int x,int y){
    int i=(y/s.ss)*s.w+x/s.ss;float d=-s.cam.f.inverse(a.p).z;
    if(d*depth[i]>1)return base[i];
    V refl=reflect(a.view,a.n);
    float magn=1.76f,hot=g(refl.x,-.74f,.09f)*g(refl.y,.25f,.49f)+.93f*g(a.u,-.31f,.066f)*g(a.v,.54f,.23f);
    V through=sample(base,s.w,s.h,x/float(s.ss)-magn*a.u,y/float(s.ss)+magn*a.v);
    float r=sq(a.u)+sq(a.v),water=a.c.x>.5f?S(.21f,.14f,a.v+.13f*sn(a.u*4+f*.2f)+2.21f*peel):0;
    return through*V(.59f,.86f,.93f)+V(.013f,.081f,.133f)*(.62f+r)+V(.78f,.91f,1.f)*(hot+.13f*water);
   },[&](int x,int y){return base[y*s.w+x];});
   for(int j=0;j<s.w*s.h;++j)s.z[j]=max(s.z[j],depth[j]);
 }
 float line(float u){
  return .573f+.041f*sn(6.1f*u+f*.064f)+.024f*sn(14*u-.103f*f)-(.113f+.139f*sn(4.3f*u+.92f))*rise+.065f*sn(8.7f*u-.129f*f)*run+.008f*sn(38*u+.27f*f);
 }
 void meniscus(){
   vector<V> negative(s.color);
   for(int x=0;x<s.w;x++){
    float u=(x+.5f)/s.w,edge=line(u),der=(line(u+.001f)-line(u-.001f))*500;
    for(int y=0;y<s.h;y++){
     float v=(y+.5f)/s.h,dy=v-edge;
     if(dy<-.024f)continue;
     float h=s.h,w=s.w,a=(u-.5f)*w*s.ss/s.cam.lens,b=(v-.5f)*h*s.ss/s.cam.lens;
     // Snell through the flat port. The water bends the off-axis rays towards
     // the optical axis, widening the submerged part of the image.
     float k=s.control?1.f:1/sqrt(sq(1.333f)+(sq(1.333f)-1)*(sq(a)+sq(b)));
     float ripple=expf(-abs(dy)*25),r=(1.1f+der)*.006f*ripple;
     float sx=(.5f+(u-.5f)*k+r)*w;
     float sy=(.5f+(v-.5f)*k+.021f*ripple*sn(24*u+.073f*f))*h;
     V c=sample(negative,s.w,s.h,sx,sy);
     float q=u*19+v*7+.96f*sn(v*23+u*16+.086f*f);
     float wv=cs(q+sn(q-.062f*f))+.54f*sn(v*33-u*17-.1f*f)+.31f*sn(u*57+v*34+.15f*f);
     float caustic=1+.68f*g(wv,.27f,.12f)+.47f*g(wv,-.49f,.19f)+.24f*sn(q*1.8f+.09f*f);
     float dist=1/max(.00001f,s.z[clamp(int(sy),0,s.h-1)*s.w+clamp(int(sx),0,s.w-1)]);
     float fog=.057f+.46f*S(266,1640,dist);
     V deep=c*V(.53f,.91f,1.13f)*caustic+V(.002f,.057f,.097f)*(.54f+v);
     deep=mix(deep,V(.008f,.28f,.47f),fog);
     float lens=dy+.011f*sn(u*17-.091f*f);
     V air=sample(negative,s.w,s.h,(u-r*.76f)*w,(v+.037f*g(dy,.012f,.023f))*h);
     V refl=sample(negative,s.w,s.h,(u+.018f*der)*w,(edge+abs(lens)*2.5f+.029f)*h);
     float seam=.014f+.007f*sn(u*21+.21f*f);
     deep=mix(deep,refl*V(.19f,.42f,.61f),.81f*g(dy,seam,.014f));
     V out=mix(air,deep,S(-.004f,.003f,dy));
     out+=V(.76f,.96f,1.19f)*(g(dy,.001f,.0032f)*(.31f+.65f*sq(sn(42*u+f*.11f)))+.18f*g(dy,-.009f,.006f));
     s.color[y*s.w+x]=out;
    }
   }
 }
 void picture(){
  s.camera({0,0,364},{0,0,0},32.5f);
  s.focus=314-34*rise;s.keep=29;s.aperture=10;s.maxdisc=8;
  s.shadows(1270,{-344,452,396},{-8,0,23},1.39f);
  s.key={2.05f,1.85f,1.41f};s.sky={.39f,.57f,.72f};s.bounce={.33f,.41f,.4f};s.rim={.19f,.47f,.46f};
  s.contrast=1.111f;s.penumbra=4.8f;s.ao=.74f;s.bias=.97f;s.falloff=.69f;s.grain=.91f;s.bloom=.061f;
  pool();swimmer();goggles();fingers();water();
  s.shoot([&](Surface a,int x,int y){return light(a,x,y);},[&](int x,int y){return V(.64f,1.03f,1.36f);});
  glass();s.focusPull();meniscus();s.print();
 }
};
}
inline void lidoShot(Lens& s){lido::SurfaceBreak(s).picture();}
