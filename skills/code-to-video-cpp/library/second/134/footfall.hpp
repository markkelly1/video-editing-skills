#pragma once
#include "forms.hpp"
namespace Terminal {
// A crossing is timed to the hidden door behind the leading edge of the portal.
// Rehearsal is in seconds. A negative Z velocity goes through a gate.
struct Curve {
 V p,v;
};
inline V at(float x,float z){return V(x,0,z);}
inline Curve join(Curve a, Curve b,float u,float dt){
 float s=1-u;
 return {a.p*(s*s*(3-2*s))+b.p*(u*u*(3-2*u))+a.v*(dt*s*s*u)-b.v*(dt*u*u*s),
         (b.p-a.p)*(6*s*u/dt)+a.v*(s*(s-2*u))+b.v*(u*(u-2*s))};
}
struct Waypoint {float t;V p,v;};
struct Route {
 int id;
 bool hero=false; int lane=0, rank=0, group=0;
 float size,phase;
 vector<Waypoint> points;
 struct Plant{float t;V p,f;};
 vector<float> times,stride;
 void add(float t,V p,V v){points.push_back({t,p,v});}
 Curve pos(float t)const{
  auto b=points.front();
  if(t<b.t)return {b.p+b.v*(t-b.t),b.v};
  for(int k=1;k<points.size();++k){
   auto a=b;b=points[k];
   if(t<b.t)return join({a.p,a.v},{b.p,b.v},(t-a.t)/(b.t-a.t),b.t-a.t);
  }return {b.p+b.v*(t-b.t),b.v};
 }
 V forward(float t) const {
  // The late passenger brakes, scans the sign and wheels to the right.
  if(hero&&t>2.254f&&t<3.351f){
   float a=mix(-1.808f,-1.55f,ease(2.254f,2.67f,t));
   a=mix(a,.171f,ease(2.515f,2.951f,t));
   return unit(mix(xz(a),unit(pos(t).v),ease(3.09f,3.351f,t)));
  }
  return unit(pos(t).v);
 }
 static constexpr float hz=96.f;
 float walk(float t) const{
  float j=(t+.9f)*hz;
  int i=std::clamp(int(j),0,(int)stride.size()-2);
  return mix(stride[i],stride[i+1],sat(j-i));
 }
 float planted(float step) const{
  int j=std::lower_bound(stride.begin(),stride.end(),step)-stride.begin();
  j=std::clamp(j,1,int(stride.size())-1);
  return mix(times[j-1],times[j],sat((step-stride[j-1])/max(.0001f,stride[j]-stride[j-1])));
 }
 Route(int id):id(id){
  hero=id==0;phase=randf(id,180)*2;
  size=hero?1.02f:.976f+.071f*signedf(id,80);
  float dx=signedf(id,13),dz=signedf(id,17);
  if(hero){
    group=2;
    add(0,at(-3.05f,7.829f),at(-.624f,-2.652f));
    add(2.08f,at(-4.516f,2.09f),at(-.717f,-2.882f));
    add(2.58f,at(-4.712f,1.142f),at(-.029f,-.082f));
    add(2.87f,at(-4.633f,1.109f),at(.794f,.056f));
    add(3.349f,at(-3.075f,1.302f),at(5.133f,.581f));
    add(4.202f,at(1.67f,1.081f),at(5.633f,-1.309f));
    add(4.998f,at(5.107f,-1.832f),at(2.281f,-5.431f));
    add(5.515f,at(5.445f,-4.69f),at(.0f,-5.324f));
    add(6.528f,at(5.35f,-8.031f),at(0.f,-2.04f));
    for(auto &pt:points) {
      if(pt.t>2.84f){
        pt.t-=.194f*ease(2.74f,5.52f,pt.t);
        pt.v*=1.081f;
      }
    }
  } else if (id>20){
    group=0;lane=id-21;
    float px=-5.35f+.798f*(lane==0?1:-1);
    float arrival=lane==0?2.981f:3.265f;
    add(arrival-3.040f,at(lane==0?-1.457f:-3.701f,lane==0?2.016f:2.238f),at(-1.232f,-1.948f));
    add(arrival-.823f,at(px+.256f,-2.604f),at(-.669f,-2.573f));
    add(arrival,at(px,-4.69f),at(0.f,-2.574f));
  } else if (id<=11) {
    group=0;lane=(id-1)%3;rank=(id-1)/3;
    float px=-5.35f+.827f*(lane-1)+dx*.106f;
    float arrival=.238f+.684f*rank+.118f*lane+.131f*dz;
    if(id==11)arrival+=.395f;
    if(id==1)px+=.086f;
    if(id==3)arrival-=.158f;
    float speed=2.21f+.141f*dx;
    add(arrival-3.01f,at(px+2.706f+.509f*(lane-1),1.933f),at(-1.393f,-1.861f));
    add(arrival-.71f,at(px+.144f,-4.69f+speed*.71f),at(-.428f,-speed));
    add(arrival,at(px,-4.69f),at(.0f,-speed));
  } else {
    group=1;lane=(id-12)%3;rank=(id-12)/3;
    float px=5.35f+.847f*(lane-1)+dx*.062f;
    float flush=1.593f+.097f*rank-.075f*lane+.147f*dz;
    float through=3.571f+.421f*rank+.046f*lane+.098f*dx;
    float z=-.961f+1.295f*rank+.368f*lane+.283f*dz;
    float x=-2.186f+1.107f*lane+.249f*rank+.226f*dx;
    if(id==12){x-=.264f;z-=.308f;through-=.083f;}
    if(id==13){z+=.106f;px+=.078f;}
    if(id==14){x+=.20f;}
    if(id==17){x+=.17f;z+=.312f;}
    V initial=at(-1.74f+.13f*dz,-1.689f+.116f*dx);
    add(flush-.539f,at(x+.196f,z+.725f),initial);
    add(flush,at(x,z),at(1.558f,-.838f));
    add(through,at(px,-4.69f),at(0,-3.56f));
    add(through+1.08f,at(px,-7.829f),at(0,-2.314f));
  }
  // Integrate cadence along the blocking path. Ankle support is sampled at an
  // inverse arc-time, leaving the planted foot fixed even while the body turns.
  float n=phase;
  for(int i=0;i<=int(8.f*hz);i++){
    float t=i/hz-.9f;
    float speed=len(pos(t).v);
    float length=size*(.579f+.121f*speed+.084f*ease(3.7f,5.8f,speed));
    float rate=speed/length;
    if(hero)rate+=1.84f*pulse(t,2.32f,2.51f,2.745f,3.03f);
    times.push_back(t);stride.push_back(n);
    n+=rate/hz;
  }
 }
};
inline vector<Route> routes(){
 vector<Route> list;for(int i=0;i<=22;i++)list.emplace_back(i);
 return list;
}
}
