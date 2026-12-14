#pragma once
#include <array>
namespace whirl{
constexpr float L=4.367f,R=.207f,omega=8.617f,damping=.066f,ecc=.181f;
constexpr float clearance=1.171f,inner=clearance+R;
constexpr float collar=.083f,halfWidth=.252f;
inline float drive(float t){return omega*(.42f+.53f*s(0,54,t)+.12f*s(51,99,t)+.704f*s(90,145,t));}
constexpr float freeEnd=L-.337f;
inline float elapsed(float f){return f-1.15f*pulse(98,107,109,133,f);}
inline float shape(float x){return cosf(.5f*pi*x/freeEnd);}
inline float gap(float f){return 1.418f*(1-pulse(2,39,94,131,f));}
struct Instant{
 float phase=0;
 V p{},v{};
 float load=0,dust=0;
};
struct Study{
 static constexpr int N=128;
 static constexpr float dt=1.f/N;
 static constexpr int count=(144+8)*N;
 array<Instant,count> data;
 float first=1e4f,last=-1.f;
 Study(){
    V p={},velocity={};
    float dust=0;
    double phase=0;
    for(int i=0;i<count;i++){
      float t=i*dt-4,w=drive(t);
      V n=v(0,cosf(phase),sinf(phase));
      V force=n*(ecc*sq(w))-p*sq(omega)-velocity*(2*damping*omega);
      float g=gap(t); V rel=p-Y*clamp(p.y,-g,g);
      float d=len(rel);
      float reaction=0;
      if(d>clearance && abs(p.y)>g){
         V q=rel/d;
         reaction=(d-clearance)*13*sq(omega)+max(0.f,dot(q,velocity))*1.11f*omega;
         force=force-q*reaction-norm(velocity)*(.173f*reaction);
         dust=sat(dust+reaction*dt*.012f);
         first=min(first,t);last=t;
      }
      data[i]={float(phase),p,velocity,reaction,dust};
      velocity+=force*dt;
      p+=velocity*dt;
      phase+=dt*drive(t+.5f*dt);
    }
 }
 Instant moment(float f)const{
   float k=(f+4)*N;int i=clamp(int(k),0,count-2);float t=frac(k);
   auto a=data[i],b=data[i+1];
   return {mix(a.phase,b.phase,t),mix(a.p,b.p,t),mix(a.v,b.v,t),mix(a.load,b.load,t),mix(a.dust,b.dust,t)};
 }
 float lock(float f)const{
   float phase=moment(f).phase;
   float mark=.141f*f-2.814f;
   float target=mark+tau*roundf((phase-mark)/tau);
   float q=f;
   for(int j=0;j<3;j++)q+=(target-moment(q).phase)/drive(q);
   return q;
 }
};
const Study& model(){static Study a;return a;}
}
