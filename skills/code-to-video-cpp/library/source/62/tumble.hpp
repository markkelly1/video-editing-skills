#pragma once
#include "kitchen.hpp"
namespace kitchen::thunder {
// World space in mm, time in exposure intervals. The saucepan's centre
// follows the handle, rolling around its long axis as it tips to pour.
constexpr float R=53,H=68,M=9.25f,plateRadius=99;
constexpr V dish(84,8,19);
inline float burst(float f){return S(43,56,f);}
inline float lift(float f){return S(-2,27,f);}
inline float tip(float f){return S(50,91,f);}
inline Frame pan(float f){
 float r=tip(f);
 float stop=pos(f-90);
 float shake=sn(.62f*f)*window(0,8,20,31,f)*.013f+sn(.59f*f)*window(37,43,49,53,f)*.0091f;
 float angle=.216f+shake+1.92f*r+.075f*sn(.27f*stop)*expf(-.063f*stop)-.16f*S(108,142,f);
 V center={-84+79*r-36*S(105,143,f),106+24*r+14*S(109,143,f),-24+17*r};
 Frame basis=pose(center,-.32f,-.012f,-angle);
 basis.p=basis(0,-H*.5f,0);
 return basis;
}
inline Frame lid(float f){
 Frame p=pan(min(32.f,f));
 float l=lift(f);float j=sn(.61f*f)*window(-3,2,11,17,f);
 Frame domed=p.child(pose(V(-114*S(6,27,f),H+.19f+132*l+.58f*j,-22*S(6,27,f)),0,-.32f*l,.41f*l+.011f*j));
 domed.p.y+=9.6f*pos(f-19)*S(19,25,f);
 return domed;
}
inline float radius(V p){return sqrt(p.x*p.x+p.z*p.z);}
inline float plateHeight(V p){float d=radius(p-dish)/plateRadius;return d<1?dish.y+plateRadius*.104f*S(.62f,.98f,d):0;}
struct Kernel{
 V p,v,w;
 float size=M;
 Frame body;
 void turn(float dt){
   V a=body.x+cross(w,body.x)*dt,b=body.y+cross(w,body.y)*dt;
   body.x=unit(a);body.z=unit(cross(body.x,b));body.y=cross(body.z,body.x);
 }
};
struct Spill{
 static constexpr int N=123;
 using State=std::array<Kernel,N>;
 std::array<State,144> path;
 State now;
 void pack(){
   int i=0;
   now[0].size=4.47f;
   for(int level=0;level<9&&i<N-1;level++){
     float y=9+16.11f*level;
     for(int ring=0;ring<3&&i<N-1;ring++){
       int count=ring==0?1:(ring==1?7:14);
       for(int k=0;k<count&&i<N-1;k++){
         i++;
         float a=tau*(k+.48f*(level%2))/count+level*.093f;
         float r=ring*20.11f;
         V origin={cs(a)*r+randpm(i,81),y+randpm(i,77),sn(a)*r+randpm(i,82)};
         auto& b=now[i];
         b.size=7.71f+2.38f*noise(i,13);
         b.p=pan(-1)(origin);
         b.body=pose({},tau*noise(i,21),tau*noise(i,22),tau*noise(i,23));
       }
     }
   }
 }
 // Contact impulse, inelastic normal collision and drag against the moving
 // metal wall. Use a rolling moment from the residual tangential velocity.
 static void hit(Kernel& b,V n,float overlap,V metal,float rest){
    if(overlap<=0)return;
    b.p+=n*overlap;
    V v=b.v-metal;
    float h=dot(v,n);
    V slip=v-n*h;
    float force=pos(-h)*(1+rest);
    if(h>0)return;
    float take=min(.37f,(.51f*force+.001f)/(len(slip)+.001f));
    b.v+=n*force-slip*take;
    b.w=mix(b.w,cross(n,slip)/b.size,min(.37f,take*1.76f));
    b.w*=.963f;
 }
 static void pair(Kernel&a,Kernel&b,bool fixed){
    V d=a.p-b.p;
    float q=dot(d,d),r=a.size+b.size;
    if(q>=r*r||q<1.e-7f)return;
    float l=sqrt(q);
    V n=d/l;
    float h=(r-l)*.91f;
    float fraction=fixed?1:.5f;
    a.p+=n*(h*fraction);
    if(!fixed)b.p+=n*(-h*fraction);
    V rel=a.v-b.v;
    float impulse=dot(rel,n);
    if(impulse>=0)return;
    V slip=rel-n*impulse;
    float friction=min(.29f,-.36f*impulse/(.0001f+len(slip)));
    V impact=n*(-impulse*1.29f)-slip*friction;
    V spin=cross(n,slip)*(.33f*friction);
    a.v+=impact*fraction;a.w+=spin/a.size;
    if(!fixed){b.v+=impact*(-fraction);b.w+=spin/b.size;}
 }
 void obstacle(Kernel& b,Frame prev,Frame panNow,float dt,float f){
    V p=panNow.inverse(b.p);
    V metal=(b.p-prev(p))/dt;
    float r=radius(p),size=b.size;
    V out=unit(panNow.dir({p.x,0,p.z}));
    if(p.y<H){
      float dist=R-r;
      if(dist>=0){
        hit(b,-out,size*1.13f-dist,metal,.28f);
        hit(b,panNow.y,size*1.11f-p.y,metal,.28f);
      }else hit(b,out,size+2+dist,metal,.36f);
    }else{
      V radial=out*(r-R)+panNow.y*(p.y-H);
      hit(b,unit(radial),size+1.21f-len(radial),metal,.31f);
    }
    if(f<8&&r<R+3){
      float ceiling=H-1+25.4f*pos(1-sq(r/R))+lift(f)*134;
      hit(b,-unit(panNow.y+out*(r*.014f)),p.y+size-ceiling,metal,.19f);
    }
    if(b.p.y<34){
      float y=plateHeight(b.p);
      float d=radius(b.p-dish)/plateRadius;
      float s=lin(.62f,.98f,d);
      V axis=unit(V(b.p.x-dish.x,0,b.p.z-dish.z));
      V n=unit(Y-axis*(s*(1-s)*1.733f));
      hit(b,n,y+size-b.p.y,{},d<1?.39f:.25f);
    }
 }
 void anchor(float f){
    float h=burst(f),tick=window(32,39,44,48,f);
    V seat=unit(V(48,0,28))*53.24f;
    float pulse=sn(.92f*f)*tick;
    auto& a=now[0];
    a.size=4.43f+6.31f*h;
    a.p=pan(f)(seat+Y*(H+6.37f+4.41f*S(51,56,f)+.42f*pulse));
    a.body=pan(f).child(pose({},.22f*h,-.22f*h,.084f*pulse-.13f*h));
    a.body.p={};
 }
 void step(float f,float dt){
    const float release=54;
    auto& a=now[0];
    bool lock=f<=release;
    Frame before=pan(f-dt),after=pan(f);
    if(lock){
      V p=a.p;
      anchor(f);
      a.v=(a.p-p)/dt;
    }else if(f-dt<=release+.001f){
      a.v={3.62f,4.68f,.34f};a.w={-.113f,.131f,-.191f};
    }
    for(int i=lock?1:0;i<N;i++){
      auto& b=now[i];
      b.v.y-=.521f*dt;
      b.v*=1-.0042f*dt;
      b.p+=b.v*dt;
      b.w*=1-.006f*dt;b.turn(dt);
    }
    for(int pass=0;pass<3;pass++){
      for(int i=1;i<N;i++)for(int j=0;j<i;j++)pair(now[i],now[j],j==0&&lock);
      for(int i=lock?1:0;i<N;i++)obstacle(now[i],before,after,dt,f);
    }
 }
 Spill(){
   pack();anchor(-92);
   for(int i=-91;i<144;i++){
      for(int j=1;j<=3;j++)step(i-1+j/3.f,1.f/3);
      if(i>=0)path[i]=now;
   }
   if(getenv("CORN_TRACE")){
     for(int i=0;i<144;i+=4){
       int outside=0,landed=0,falling=0,over=0;
       float widest=-1000,worst=0;
       auto& a=path[i][0];
       for(auto& b:path[i]){
        auto p=pan(i).inverse(b.p);
        if(p.y>H+b.size||radius(p)>R+b.size)outside++;
        if(b.p.y<35)landed++;
        if(b.v.y<-1.2f)falling++;
        if(radius(b.p-dish)<plateRadius)over++;
        widest=max(widest,b.p.x);
        worst=max(worst,len(b.v));
       }
       fprintf(stderr,"%3d hero %6.1f %6.1f %6.1f   out%3d landed%3d fall%3d plate%3d edge%6.1f maxspeed%5.1f\n",i,a.p.x,a.p.y,a.p.z,outside,landed,falling,over,widest,worst);
     }
   }
 }
};
inline const Spill::State& moment(int i){static Spill physics;return physics.path[i];}
}
