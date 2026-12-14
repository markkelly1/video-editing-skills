#pragma once
#include "atelier.hpp"
namespace sweep{
const V tar=rgb(0x131522),pitchBlack=rgb(0x111114),ochre=rgb(0xe49821),vermilion=rgb(0xbd3023),rust=rgb(0x88372a),petrol=rgb(0x207779),sky=rgb(0x5e95a0),cream=rgb(0xfff1c6),whitePigment=rgb(0xfffcda),canvas=rgb(0xb99767);
struct Daub {V p;float r,h;};
template<typename Fn>void laid(Stage&s,V c,int n,int sides,Fn fn,bool wet=false){
 vector<Daub> strip(n+1);vector<V> across(n+1);
 for(int j=0;j<=n;j++)strip[j]=fn(j/float(n));
 for(int j=0;j<=n;j++){
    V axis=unit(strip[min(j+1,n)].p-strip[max(j-1,0)].p);
    across[j]=unit(cross(Y,axis));
 }
 s.grid(sides,n,wet?SILK:PAINT,[&](float u,float v){
   int i=int(v*n+.5f);auto k=strip[i];
   float a=u*2-1;
   V p=k.p+across[i]*(k.r*a)+Y*k.h*(1-.94f*powf(abs(a),2.7f));
   return Point(p,c,u,v);
 });
}
void field(Stage&s){
 Dice dice{1996};
 plane(s,{-24,0,-18},{24,0,-18},{24,0,16},{-24,0,16},canvas,GROUND,12,14);
 // Each long stroke is stored as a path with a load, a thumb of pooled pigment
 // at a turn and dry siblings which gradually peel away from its flanks.
 const V palette[]={petrol,vermilion,ochre,tar,pitchBlack,sky,rust,pitchBlack,ochre,tar,pitchBlack,cream};
 for(int k=0;k<82;k++){
   float a=dice(-1.13f,1.21f),size=dice(.31f,1.88f),theta=dice(0,tau);
   V seed={dice(-3.2f,3.2f),.0014f+.00031f*k,dice(-2.4f,2.4f)};
   V brush=palette[k%12]*(.79f+.2f*dice());
   float force=dice(.015f,.119f)*(k>40?.71f:1.67f);
   if(k>46)brush=k%4==0?petrol:k%7==0?rust:k%9==0?ochre:tar;
   float turns=dice(.9f,2.8f),wob=dice(.3f,1.7f);
   auto stroke=[&](float u){
    float b=theta+turns*u*tau;
    V p={size*(cs(b)*.93f+.59f*sn(b*1.51f)+.37f*cs(2.16f*b+wob))+(u-.5f)*3.26f,0,size*(.62f*sn(b)+.21f*cs(2.61f*b+wob))};
    return yaw(p,a)+seed;
   };
   int lanes=s.control?1:k<26?3:2;
   for(int j=0;j<lanes;j++){
    laid(s,j>0?brush*.89f:brush,90,j?2:5,[&](float u){
      V dir=unit(stroke(u+.003f)-stroke(u-.003f)),side=cross(Y,dir);
      float pulse=.13f+.7f*sq(cs(11*u+theta*2))+.63f*g(u,.47f+.14f*sn(a),.13f);
      float taper=powf(pos(sn(pi*u)),.44f);
      float drag=force*pulse*taper*(.87f+.17f*sn(u*104+theta));
      float kx=j==0?0:force*(j==1?1:-1)*(.97f+.54f*sn(9*u+wob));
      float radius=(j==0?drag:drag*.15f);
      if(s.control)radius=force*.83f;
      return Daub{stroke(u)+side*kx+Y*(.0008f*j),radius,.003f+.081f*radius};
    });
   }
   if(!s.control){
    for(int j=0;j<14;j++){
      float u=dice(),r=force*dice(.061f,.45f);
      V dir=unit(stroke(u+.003f)-stroke(u-.003f));
      V p=stroke(u)+dir*dice(.027f,.39f)+cross(Y,dir)*dice(-.29f,.29f);
      s.egg(p,{r,.32f*r,r*1.27f},brush,PAINT,7,4,pose({},atan2f(dir.x,dir.z)));
    }
   }else for(int j=0;j<56;j++)dice();
 }
 Dice ink{2511};
 for(int i=0;i<52;i++){
  V a={ink(-5,-2),.029f+.00012f*i,ink(-2.36f,2.36f)};
  V b={ink(-2,4),.030f+.00012f*i,ink(-4.1f,4.1f)};
  V c={ink(-1,4),.030f+.00012f*i,ink(-4.1f,4.1f)};
  V e={ink(2,5),.030f+.00012f*i,ink(-2.36f,2.36f)};
  float phase=ink(0,tau),force=ink(.0021f,.011f);
  laid(s,i%5?tar:cream,134,3,[&](float u){
    V p=cubic(a,b,c,e,u)+V(.09f*sn(32*u+phase),0,.19f*sn(48*u+phase));
    float width=force*(s.control?1:.76f+.42f*sn(39*u+phase)+.31f*sn(87*u));
    return Daub{p,width,.0019f};
  });
 }
}
V trail(float t){
 float u=(t+.126f)/.49f;
 return cubic(V(-3.87f,.039f,.23f),V(-3.02f,.039f,1.57f),V(-1.11f,.039f,1.08f),V(-.667f,.039f,.134f),u);
}
V brush(float t){
 if(t<=.364f)return trail(t);
 float u=lin(.364f,.571f,t);
 if(t<=.571f)return cubic(trail(.364f),V(-.419f,.139f,-.82f),V(.22f,.93f,-1.27f),V(1.48f,1.35f,-.91f),u);
 float k=(t-.571f)/.25f;
 return V(1.48f+3.68f*k,1.35f+.76f*k,-.91f+.92f*k);
}
V splat(float h){
 float a=pi+.088f+tau*h*1.039f;
 float sx=1.583f-.36f*h+.23f*sn(5*h);
 float sz=1.091f+.14f*sn(a*2+.1f);
 V p={.914f+sx*cs(a)+.09f*cs(3*a+.5f)+.123f*sn(8*h),.053f+.028f*h,.099f+sz*sn(a)+.245f*sn(2*a-.16f)};
 float end=S(.78f,1,h);
 p.x-=end*1.96f;p.z-=end*1.32f;
 return mix(trail(.364f),p,S(0,.051f,h));
}
struct Flight{V p;float wet;};
Flight airborne(float t,float h,float offset){
 float launch=.364f+.207f*h;
 float stop=launch+.367f*powf(h,.61f);
 V a=brush(launch),e=splat(h);
 float q=stop>launch?lin(launch,stop,t):1;
 V p=mix(a,e,q);
 float arc=4*q*(1-q);
 p+=V(.81f*sn(pi*h+.19f),1.03f,.46f*sn(6*h+.9f))*arc*powf(h,.69f);
 V tangent=unit(splat(h+.002f)-splat(h-.002f));
 p+=cross(Y,tangent)*offset*(.86f+.21f*sn(21*h)+.74f*arc);
 p.y+=offset*arc*sn(h*11);
 return {p,S(.897f,1,q)};
}
void release(Stage&s,float t){
 float end=lin(.364f,.571f,t);if(end<.0001f)return;
 for(int j=s.control?0:-5;j<=(s.control?0:5);j++){
  bool main=j==0;
  float off=j*.029f;
  int m=std::max(4,int(end*360));
  vector<Flight> row(m+1);
  for(int i=0;i<=m;i++){
    float h=i*end/m;
    row[i]=airborne(t,h,off*(.79f+.19f*sn(12*h+j*3)+.19f*sn(17*h)));
  }
  s.grid(main?17:7,m,SILK,[&](float u,float v){
    int i=int(v*m+.5f);
    auto [center,wet]=row[i];
    float h=v*end;
    V tangent=unit(row[min(m,i+1)].p-row[max(0,i-1)].p);
    V perp=unit(cross(Y,tangent)),normal=unit(cross(tangent,perp));
    if(normal.y<0)normal=-normal;
    float tube=.082f*(1.21f-h)*(.67f+.22f*sn(h*19)+.36f*sn(h*41+1)+.81f*g(h,.57f,.074f)+.11f*sn(113*h));
    float seed=noise(j,41);
    if(!main)tube=(.009f+seed*.008f)*(.68f+.33f*sn(h*69+18*j)+.32f*cs(h*111+j*41))*S(1.09f,.52f,h);
    tube=max(.00006f,tube);
    float rx=tube*(1+wet*.76f),ry=min(tube,mix(tube,.017f,wet));
    if(s.control){rx=.081f;ry=.025f;}
    float a=tau*u;
    V p=center+perp*(cs(a)*rx)+normal*(sn(a)*ry);
    return Point(p,main?whitePigment:mix(cream,whitePigment,seed),u,h);
  },true);
 }
 if(!s.control)for(int i=0;i<174;i++){
   float h=noise(i,73),dir=randpm(i,933),u=.364f+.207f*h;
   if(t<u)continue;
   float r=.003f+.022f*sq(noise(i,13));
   auto [p,wet]=airborne(t,h,dir*(.108f+.30f*noise(i,734)));
   float lap=lin(u,u+.367f*powf(h,.61f),t);
   p.y+=4*lap*(1-lap)*(.061f+.31f*noise(i,152));
   p.x+=.052f*sn(i*21);
   s.egg(p,{r*(1+1.49f*wet),r*(1-.62f*wet),r*(1+1.31f*(1-wet))},whitePigment,SILK,8,5,pose({},h*tau,.8f*h));
 }
}
void broom(Stage&s,float t){
 float q=std::min(.364f,t);
 auto pressure=[](float t){return .31f+.29f*sq(sn(t*12))+.62f*g(t,.32f,.08f);};
 for(int j=s.control?0:-11;j<=(s.control?0:11);j++){
   float off=j*.021f;
   laid(s,j==0?whitePigment:mix(cream,whitePigment,noise(j,23)),120,j==0?14:4,[&](float u){
    float at=mix(-.126f,q,u),force=pressure(at);
    V d=unit(trail(at+.0006f)-trail(at-.0006f)),a=unit(cross(Y,d));
    float spread=off*(.68f+.51f*force+.05f*sn(84*at+j));
    float thickness=(.74f+.12f*sn(97*at+j*.33f)+.32f*sn(49*at+j)+.18f*sn(at*114))*(.46f+.73f*force);
    float width=j==0?.116f*thickness:.0081f*thickness;
    if(s.control)width=.081f;
    return Daub{trail(at)+a*spread,width,j==0?.023f:.013f}; 
   },true);
 }
 if(t>.866f)return;
 V contact=brush(t);
 float lift=S(.32f,.542f,t),tension=pressure(q)*(1-lift);
 V dir=unit(trail(q+.0003f)-trail(q-.0003f)),axis=unit(cross(Y,dir));
 V root=contact+dir*(.31f+.47f*tension-.79f*lift)+Y*(.37f+.76f*lift-.1f*tension);
 V shaft=unit(Y+dir*.34f+axis*.13f);
 V handle=root+shaft*3.73f;
 spindle(s,root,handle,.082f,.081f,ochre,WOOD,25);
 spindle(s,root+shaft*.32f,root+shaft*.52f,.092f,.091f,vermilion,WOOD,24);
 for(int i=0;i<6;i++)spindle(s,root+shaft*(.21f+i*.013f),root+shaft*(.22f+i*.013f),.126f,.126f,tar,WOOD,18);
 {
   Local ferrule(s,::axis(root,shaft,dir));
   loft(s,{{-.061f,.257f,.117f},{-.047f,.26f,.119f},{.063f,.256f,.116f},{.133f,.241f,.108f},{.176f,.21f,.108f},{.21f,.143f,.105f},{.254f,.113f,.099f}},rust,WOOD,44,.201f);
   loft(s,{{-.07f,.248f,.103f},{-.061f,.27f,.132f},{-.046f,.268f,.13f},{.026f,.268f,.13f},{.036f,.267f,.13f},{.039f,.259f,.118f}},tar,LEATHER,46,.24f);
   for(float y:{-.056f,.017f})loft(s,{{y,.267f,.131f},{y+.004f,.272f,.135f},{y+.011f,.267f,.131f}},ochre,GOLD,44,.232f);
   for(int j=-3;j<=3;j++){
     s.egg({j*.061f,.079f,-.113f},{.018f,.019f,.01f},ochre,GOLD,10,6);
     s.egg({j*.061f,.079f,.113f},{.018f,.019f,.01f},ochre,GOLD,10,6);
   }
   
 }
 for(int j=0;j<232;j++){
    float lane=randpm(j,56),u=randpm(j,7);
    float flex=.26f+.073f*sn(t*8+lane*2);
    V a=root+axis*(lane*.244f)+dir*(u*.094f),b=root+axis*(lane*.25f)+dir*(u*.084f)-Y*(.4f+.246f*lift);
    V end=contact+axis*(lane*(.191f+.117f*tension))+dir*(u*.086f-.041f);
    end.y+=lift*.14f*u;
    V c=end+dir*(flex*(1-lift))+Y*(.23f*lift);
    auto splineAt=[&](float v){
      V p=cubic(a,b,c,end,v);
      p.y=max(p.y,.045f);return p;
    };
    V och=mix(rust,ochre,.41f+u*.26f);
    float wet=.31f+.14f*lane+.27f*noise(j,147);
    for(int k=0;k<2;k++)s.tube(11,s.control?18:5,k?SILK:HAIR,k?whitePigment:och,[&](float v){
      return splineAt(k?mix(wet,1.f,v):mix(0.f,wet,v));
    },[&](float v){return (k?.014f+.004f*u-.005f*v:.011f);});
 }
}
void run(Stage&s){
 float t=s.t,pull=S(.179f,.948f,t),rise=S(.227f,.956f,t);
 V a=brush(std::min(.364f,t));
 V target=mix(V(a.x+.24f,.19f,a.z-.06f),V(.13f,.18f,0),S(.234f,.662f,t));
 target+=Y*.411f*g(t,.548f,.136f);
 float angle=.483f+.993f*rise;
 float distance=2.37f+3.98f*pull+1.37f*g(t,.527f,.174f);
 V eye=target+V(.22f*cs(angle),sn(angle),cs(angle))*distance;
 s.cam=View(s.W,s.H,eye,target,.953f-.154f*pull);
 s.shadows(1072,{-3.8f,9.1f,3.4f},{.11f,0,.06f},1.31f);
 field(s);broom(s,t);release(s,t);
 s.develop([&](Surface a,int x,int y){
   V p=a.p,n=a.n,c=a.c;
   V L=unit(s.light.f.p-p),H=unit(L+a.view);
   float w=s.visibility(p,.019f),l=pos(dot(n,L)),spec=pos(dot(n,H));
   float sparkle=sq(sq(sq(sq(spec))));
   float gloss=sq(sq(sparkle));
   if(a.mat==GROUND){
     c*=.76f+.11f*n2(2*p.x,2*p.z)+.06f*n2(13*p.x,11*p.z)+.046f*sn(601*p.x)*sn(536*p.z);
     return c*(.63f+.33f*w);
   }
   if(a.mat==SILK||a.mat==PAINT){
    float wet=a.mat==SILK;
    c*=.69f+.036f*sn(118*a.u+13*sn(a.v*12))+.28f*l*w;
    c+=V(46,43,36)*sparkle*w+V(42,35,32)*gloss*w;
    return c*(.74f+.26f*w)+V(15,21,29)*sq(1-pos(dot(a.view,n)));
   }
   if(a.mat==WOOD)c*=.91f+.07f*sn(233*a.u+4*sn(a.v*37))+.118f*n2(193*a.u,21*a.v);
   if(a.mat==HAIR)c*=.87f+.22f*sn(a.v*17);
   return c*(.51f+.61f*l*w)+white*(71*gloss*w);
 });
 tooth(s,4.1f,2.04f,.129f);
}
}
