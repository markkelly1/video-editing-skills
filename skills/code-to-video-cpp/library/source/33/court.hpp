#pragma once
#include "atelier.hpp"
namespace court{
const V ink=rgb(0x20213d),deep=rgb(0x1a2437),wine=rgb(0x9f2051),teal=rgb(0x07586c),rose=rgb(0xdc3149),ochre=rgb(0xf4ab46),gold=rgb(0xffcf6a),cream=rgb(0xffedd1),skin=rgb(0xf88a54);
void shoe(Stage&s,V a,V d,bool skirt){
 Local frame(s,pose(a,atan2f(d.x,d.z),-d.y));
 loft(s,{{-.008f,.001f,.008f,0,.05f},{0,.052f,.121f,0,.057f},{.035f,.054f,.128f,0,.063f},{.051f,.046f,.109f,0,.053f},{.072f,.046f,.066f,0,.016f},{.123f,.043f,.046f},{.127f,.01f,.018f}},ink,SHOE,18,.76f);
 if(skirt)s.egg({0,.056f,.109f},{.046f,.019f,.019f},ochre,GOLD,10,6);
}
void mask(Stage&s,bool f,float time,float reach){
 V hair=f?ink:rgb(0x332034);
 loft(s,{{-.127f,.012f,.019f,0,.051f},{-.122f,.041f,.043f,0,.048f},{-.098f,.066f,.081f,0,.017f},{-.055f,.079f,.097f,0,.002f},{-.022f,.087f,.102f},{.012f,.085f,.101f},{.06f,.09f,.109f},{.105f,.079f,.082f},{.127f,.045f,.059f},{.137f,.006f,.006f}},skin,FACE);
 loft(s,{{-.052f,.008f,.006f,0,.098f},{-.042f,.016f,.021f,0,.11f},{-.033f,.013f,.022f,0,.11f},{.011f,.01f,.011f,0,.095f}},skin,FACE,14);
 for(float d:{-1.f,1.f}){
  s.egg({d*.082f,-.021f,-.017f},{.017f,.028f,.018f},skin,FACE,10,8);
  if(f)s.egg({d*.09f,-.061f,-.017f},{.009f,.016f,.009f},gold,GOLD,10,6);
  trace(s,{d*.017f,-.002f,.102f},{d*.03f,.002f,.103f},{d*.044f,.004f,.088f},{d*.066f,.006f,.075f},.001f,.0001f,ink,LASH,12,.004f);
  trace(s,{d*.016f,.014f,.103f},{d*.031f,.024f,.103f},{d*.048f,.03f,.087f},{d*.067f,.023f,.07f},.002f,.0001f,hair,LASH,10,.003f);
  if(!f)trace(s,{0,-.056f,.108f},{d*.016f,-.048f,.11f},{d*.041f,-.078f,.106f},{d*.058f,-.053f,.102f},.006f,.0005f,hair,HAIR,15,.004f);
 }
 s.egg({0,-.077f,.098f},{.022f,.009f,.011f},wine,LIPS,12,8);
 s.egg({0,.044f,-.046f},{.106f,.117f,.112f},hair,HAIR);
 for(int i=0;i<13;i++){
  float a=i*.47f;
  s.egg({.082f*sn(a),.042f+.028f*cs(a)+.01f*sn(a*4),.084f*cs(a)-.019f},{.037f,.048f,.048f},hair*(.87f+.17f*noise(i)),HAIR,12,8);
 }
 if(f){
   s.egg({0,.08f,-.178f},{.091f,.107f,.096f},ink,HAIR);
   for(int i=0;i<7;i++){
    float a=i*tau/7;
    s.egg({.081f*sn(a),.105f+.05f*cs(a),-.128f},{.032f,.031f,.034f},i%2?rose:ochre,PETAL,9,6);
   }
   for(int i=0;i<3;i++) {
    float e=i-1;
    trace(s,{0,.155f,-.08f},{e*.05f,.23f,-.076f},{e*.04f,.285f,-.232f},{e*.06f,.235f-.032f*i,-.307f-.032f*sn(21*time)},.004f,0,i?rose:ochre,PETAL,19,.019f);
   }
 }else{
   Local hat(s,pose({0,.083f,0},0,-.055f-.16f*reach,.06f));
   loft(s,{{-.016f,.001f,.001f},{-.013f,.153f,.184f},{.001f,.168f,.188f},{.006f,.115f,.13f},{.069f,.12f,.138f},{.138f,.122f,.137f},{.153f,.105f,.115f},{.154f,.003f,.003f}},deep,LEATHER,32,.84f);
   loft(s,{{.017f,.122f,.14f},{.055f,.125f,.143f}},teal,SILK);
   torus(s,{0,.054f,0},.125f,.144f,.0038f,ochre,GOLD);
   for(int j=0;j<3;j++)
    trace(s,{.105f,.033f,-.052f},{.108f,.088f,-.122f},{.085f,.168f-j*.034f,-.146f},{.066f,.175f-j*.036f,-.264f+.036f*j},.004f,.001f,j==1?rose:ochre,PETAL,14,.014f);
 }
}
void dancer(Stage&s,float side,float reach,float t){
 bool f=side<0;float h=f?0:.07f;
 float step=5*S(-.104f,.59f,t),stride=.225f;float start=2.955f;
 auto ankle=[&](int i){
  float j=floorf((step-i)*.5f)*2+i;
  float k=lin(j,j+1,step);
  float dist=mix(max(0.f,j-1),min(4.f,j+1),smooth(k));
  return V(side*(start-dist*stride),.003f+.08f*sn(k*pi),i?.091f:-.091f);
 };
 V a=ankle(0),b=ankle(1);
 V root={side*(start-stride*(sat(step/4)*4)-.017f*reach),.922f+.015f*sq(sn(step*pi))+.009f*reach,.016f*cs(pi*step)};
 root.x=(a.x+b.x)*.5f+side*(.022f*sn(tau*step)-.015f*reach);V forward=-X*side;float angle=-side*(1.37f-.21f*reach);
 V z=yaw(Z,angle),x=yaw(X,angle);
 V torso=root+Y*(.507f+h)+z*(.025f+.067f*reach);
 V cloth=f?wine:teal,trim=f?rose:ink;
 for(int i:{0,1}){
  V foot=i?b:a;
  V hip=root+Z*(i?.073f:-.073f);
  V knee=hinge(hip,foot+Y*.087f,.429f,.423f,forward);
  shoe(s,foot,forward+Y*(.4f*foot.y),f);
  spindle(s,hip+Y*.04f,knee-Y*.043f,f?.052f:.102f,f?.048f:.072f,ink,CLOTH,14,.014f);
  spindle(s,knee+Y*.048f,foot+Y*.065f,.069f,.058f,f?wine:deep,CLOTH,14,.014f);
 }
 {
 Local body(s,pose(root,angle,reach*.088f+.018f,0));
 if(f){
  auto skirt=[&](float a,float v){
    float q=.163f+.281f*powf(1-v,1.33f)+.031f*sq(sn(pi*v));
    float R=q*(1+.045f*sn(a*12+v*3)+.035f*cs(a*7-v*4+t*5));
    float y=mix(-.827f,.154f,v)+.035f*(1-v)*sn(a*5+v+t*11);
    return V(.88f*R*sn(a),y,R*cs(a)+(.048f+.095f*sq(sn(step*pi)))*sn(pi*v)-(.08f+.068f*sq(sn(step*pi*.5f))+.038f*sn(6*t+a))*sq(1-v));
  };
  s.grid(120,30,CLOTH,[&](float u,float v){float a=u*tau;return Point(skirt(a,v),mix(wine,rose,.25f+.18f*sn(8*a-3*v)),a,v);},true);
  for(float v:{.03f,.056f,.144f})s.tube(120,6,GOLD,v>.05f?rose:gold,[&](float u){return skirt(tau*u,v);},v>.1f?.014f:.007f,Y);
 }else{
   loft(s,{{-.305f,.205f,.177f,0,-.051f},{-.23f,.199f,.145f,0,-.016f},{-.026f,.177f,.138f},{.171f,.148f,.112f}},teal,CLOTH);
 }
 loft(s,{{-.064f,.17f,.135f},{.067f,.175f,.127f},{.17f,.144f,.11f},{.3f,.169f,.129f},{.405f+h,.196f,.153f,0,.015f},{.49f+h,.218f,.127f},{.555f+h,.158f,.094f},{.586f+h,.07f,.071f}},cloth,CLOTH,30,.9f);
 loft(s,{{.137f,.159f,.122f},{.175f,.154f,.122f},{.188f,.154f,.124f}},trim,SILK);
 torus(s,{0,.186f,0},.153f,.122f,.006f,ochre,GOLD);
 for(int i=0;i<4;i++)s.egg({0,.233f+i*.065f,.131f+i*.013f},{.012f,.012f,.012f},gold,GOLD,8,6);
 loft(s,{{.53f+h,.079f,.067f},{.654f+h,.057f,.06f},{.7f+h,.065f,.069f}},skin,FACE);
 loft(s,{{.509f+h,.142f,.111f},{.554f+h,.128f,.103f},{.613f+h,.08f,.075f}},cream,SHIRT,21,1,.084f,9);
 if(!f)for(float d:{-1.f,1.f})s.egg({.036f*d,.552f+h,.108f},{.043f,.036f,.026f},rose,SILK,11,7);
 Local skull(s,pose({0,.729f+h,.011f},-side*.195f,-.08f*reach+.05f*sn(pi*step),.042f*sn(11*t)));
 mask(s,f,t,reach);
 }
 // One hand lifted. The other keeps a ribbon of the sash or the handle of a cane.
 for(float near:{-1.f,1.f}){
  V shoulder=torso+x*(near*(-side)*.181f);
  float wave=sn(step*pi)*near;
  V wrist=shoulder-Y*(.573f-.052f*sq(wave))+forward*(.178f*wave+.073f)+Z*.109f*near;
  if(near>0) wrist=mix(wrist,V(side*(1.494f+.037f*cs(12*t)),1.417f+.135f*S(.77f,1,t)+.017f*side,.155f),reach);
  else wrist+=(-forward*.208f+Y*.116f)*reach;
  V bend=hinge(shoulder,wrist,.324f,.294f,-forward*.76f-Y+Z*.34f*near);
  V distal=unit(wrist-bend);
  spindle(s,shoulder+unit(shoulder-bend)*.045f,bend,.083f,.064f,cloth,CLOTH,18,f?.021f:.011f);
  s.egg(shoulder,{.092f,.091f,.103f},cloth,CLOTH,15,9);
  s.egg(bend,{.068f,.07f,.072f},cloth,CLOTH,14,9);
  spindle(s,bend,wrist,.064f,.042f,cloth,CLOTH,17,.005f);
  spindle(s,wrist-.07f*distal,wrist+.004f*distal,.056f,.061f,cream,SHIRT,17);
  spindle(s,wrist-.077f*distal,wrist-.059f*distal,.059f,.058f,ochre,GOLD,17);
  V fingers=near>0?unit(mix(distal,forward+Y*(.54f+.42f*side+.3f*sn(11*t)),reach)):distal;
  V lateral=unit(cross(fingers,Z));
  V palm=wrist+fingers*.053f;
  s.egg(palm,{.049f,.071f,.027f},cream,SHIRT,14,8,axis({},fingers));
  for(int i=0;i<4;i++){
   float off=(i-1.5f)*.021f*(.66f+.34f*reach);
   V q=palm+lateral*off+fingers*.039f;
   trace(s,q,q+fingers*.04f,q+fingers*(.074f-.016f*abs(i-1))+lateral*off*.45f,q+fingers*(.096f-.013f*abs(i-1))+lateral*off*.74f-Z*(near>0?.052f-.037f*reach:.046f),.011f,.006f,cream,SHIRT,7);
  }
  V up=unit(lateral*(-side));trace(s,wrist+up*.022f,palm+up*.053f,palm+fingers*.023f+up*.085f,palm+fingers*.055f+up*.084f,.019f,.008f,cream,SHIRT,8);
  if(near>0&&f)for(int j=0;j<2;j++){
    s.grid(45,5,SILK,j?ochre:rose,1,1,[&](float u,float v){
      float a=10*u-9*t+2*j;
      return wrist+V(-.13f*u+.091f*u*sn(a),-.374f*u+.044f*u*cs(a*1.1f),u*(.04f*sn(a*1.4f)+.017f*j))+V(cs(a),.15f,sn(a))*(v-.5f)*.048f;
    });
  }
 }
}
void garden(Stage&s){
 V wall=rgb(0xffdfab),biscuit=rgb(0xefbb80),brick=rgb(0xba513f),sage=rgb(0x286760);
 block(s,{0,3,-4.16f},{12,6,.32f},wall,WALL,6);
 for(int i=0;i<3;i++)block(s,{0,.065f*(3-i),-3.67f+i*.28f},{12,.13f*(3-i),.65f},i==0?biscuit:wall*.93f,BRICK);
 for(int j=0;j<3;j++)block(s,{0,.47f+.088f*j,-3.943f},{12,.085f,.142f-.038f*j},j==1?brick:biscuit,BRICK);
 plane(s,{-10,0,-4},{10,0,-4},{10,0,8},{-10,0,8},wall,TILE,4);
 for(float d:{-1.f,1.f}){
   float x=4.55f*d;
   block(s,{x,2.27f,-3.84f},{1.96f,4.54f,.44f},brick,BRICK);
   block(s,{x,2.55f,-3.591f},{1.38f,3.86f,.08f},deep,ARCH);
   for(int i=0;i<10;i++)block(s,{x,1.54f+i*.25f,-3.542f},{1.38f,.028f,.08f},teal,ARCH);
   for(float e:{-1.f,1.f}){
     Local col(s,pose({x+e*.799f,.37f,-3.48f}));
     loft(s,{{0,.29f,.28f},{.129f,.29f,.28f},{.164f,.22f,.22f},{.232f,.209f,.209f},{.28f,.178f,.178f},{2.911f,.134f,.134f},{2.967f,.21f,.209f},{3.13f,.266f,.27f},{3.24f,.29f,.29f}},biscuit,BRICK,24);
     for(float y:{.128f,.202f,2.953f,3.1f})torus(s,{0,y,0},.215f,.22f,.029f,wall,BRICK);
   }
   for(int j=0;j<2;j++){
     float r=3.5f+.091f*j;
     s.tube(44,8,BRICK,j?brick:biscuit,[&](float u){return V(r*d*cs(u*pi*.5f),2.62f+2.21f*sn(u*pi*.5f),-3.944f);},j?.026f:.068f);
   }
   for(int j=0;j<27;j++){
     float a=pi*.5f*(j+.5f)/27;
     Local q(s,pose({3.74f*d*cs(a),2.62f+2.36f*sn(a),-3.96f},0,0,d*(a+pi*.25f)));
     block(s,{},V(.085f,.085f,.027f),j%2?brick:sage,BRICK);
   }
   Dice rng{int(d*228)};
   for(int i=0;i<29;i++){
    V p={d*rng(3.39f,5.4f),rng(3.74f,4.74f),rng(-3.566f,-2.93f)};
    V o=p+V(d*rng(-.84f,.33f),-rng(.3f,1.48f),.18f);
    auto vine=[&](float u){return mix(p,o,u)+X*.08f*sn(9*u+7*p.y);};
    s.tube(14,5,LEAF,sage,vine,.012f);
    for(int j=0;j<9;j++){
     float u=j/9.f;V m=vine(u);
     V tip=m+V((j%2?1:-1)*rng(.09f,.27f),-rng(.04f,.17f),rng(-.05f,.08f));
     s.egg((m+tip)*.5f,{.064f,len(tip-m)*.66f,.02f},j%4?sage:teal,LEAF,7,5,axis({},tip-m));
     if(rng()<.3f)s.egg(tip,{.066f,.062f,.051f},j%2?rose:ochre,PETAL,8,6);
    }
   }
 }
}
void run(Stage&s){
 float t=s.t,k=S(.22f,1,t);
 s.cam=View(s.W,s.H,{-1.23f+.99f*k,1.72f+.41f*k,11.55f-.77f*k},{.24f*(1-k),1.83f+.084f*k,-1.5f},1.50f+.021f*k);
 garden(s);
 int left=s.tri.size();dancer(s,-1,S(.405f,.746f,t),t);
 int right=s.tri.size();dancer(s,1,S(.48f,.789f,t),t);
 int size=1488;
 s.shadows(size,{-2.673f,.116f,3.35f},{-1.82f,2,-4},.862f);
 s.startTri=left;s.endTri=right;s.raster<true>();
 auto red=std::move(s.shadow);View first=s.light;
 s.shadows(size,{2.673f,.116f,3.35f},{1.82f,2,-4},.862f);
 s.startTri=right;s.endTri=-1;s.raster<true>();
 auto opacity=[&](V p,View L,const vector<float>& buf){
   V q=L.screen(p);int x=floor(q.x),y=floor(q.y);
   if(x<0||x>=size||y<0||y>=size)return 0.f;
   return buf[y*size+x]>q.z?1.f:0.f;
 };
 s.develop([&](Surface a,int x,int y){
  V p=a.p,n=a.n;float dotN=dot(n,unit(V(-.43f,.87f,.49f)));
  if(a.mat==WALL||a.mat==TILE||a.mat==BRICK||a.mat==ARCH){
    float rr=opacity(p,first,red),bb=opacity(p,s.light,s.shadow);
    V c=a.c;
    if(a.mat==TILE){
      float u=(p.x+p.z)*1.62f,v=(p.x-p.z)*1.62f;
      float gap=min(pd(u),pd(v));float r=min(pd(u+.5f),pd(v+.5f));
      float checker=frac((floorf(u)+floorf(v))*.5f);
      c=mix(rgb(0xf4b475),rgb(0xc16649),checker*1.04f);
      c=mix(c,deep,.57f*S(.024f,.006f,gap)+.5f*S(.058f,.045f,pd(u)+pd(v)));
      c+=white*(9*randpm(floorf(u),floorf(v)));
      c*=1-.29f*S(-.7f,1.63f,p.z);
    }else{
      float ux=p.x+.014f*sn(p.y*16),uy=p.y+.009f*sn(p.x*21);
      c*=.83f+.19f*S(-.24f,.66f,dotN)+.05f*n2(ux*2,uy*2)+.032f*n2(ux*11,uy*12);
      if(a.mat==WALL){
        c=mix(c,ochre,.16f*sat(.42f-.31f*uy+.05f*sq(ux)));
        float U=ux*1.46f,W=uy*1.46f;
        float a=pd(U),b=pd(W);
        float star=max(max(a,b),.7071f*(a+b));
        float repeat=max(max(.5f-a,.5f-b),.7071f*(1-a-b));
        float ring=min(abs(star-.292f),abs(repeat-.292f));
        float lattice=.145f*S(.019f,.004f,ring)+.069f*S(.245f,.231f,min(star,repeat));
        c=mix(c,rgb(0xad5246),lattice);
      }
      if(a.mat==BRICK)c*=.81f+.18f*dotN;
    }
    V r=mix(c*V(1.05f,.235f,.37f),wine,.22f);
    V b=mix(c*V(.06f,.52f,.96f),teal,.18f);
    if(s.control){
      if(rr||bb)c=bb?rgb(0x125984):rgb(0xb42e4c);
    }else if(rr||bb)c=rr&&bb?mix(rgb(0x4e1e71),c*.26f,.12f):(rr?r:b);
    return c;
  }
  V c=a.c;
  float light=.57f+.25f*S(-.29f,-.19f,dotN)+.18f*S(.35f,.46f,dotN);
  c=c*light+V(14,1,9)*(1-light);
  if(a.mat==GOLD||a.mat==PETAL)c=a.c*(.83f+.24f*light);
  if(a.mat==CLOTH&&dotN>.43f)c+=V(39,24,12)*S(.41f,.93f,dotN);
  return mix(c,deep,rim(s,x,y,2,.004f)*.61f);
 });
 tooth(s,6,5,.105f);
}
}
