#pragma once
#include "light.hpp"
namespace cathode{
inline V cubic(V a,V b,V c,V d,float t){
 return mix(b,c,smooth(t))+.5f*t*(1-t)*((1-t)*(c-a)-t*(d-b));
}
struct Section {
 V p;float a,b;
};
struct Gallop {
 float f,phase,air,pitch,alt,free,pace;
 V center;
 Gallop(float frame):f(frame){
  pace=(f-76.f)*4.42f/19.f;
  phase=(f-58)/19;
  phase=mix(phase,(f-88)/19+.285f+1.f,ease(65,87,f));
  float u=ramp(62,89,f);
  air=u*(1-u)*4;
  free=ease(54,67,f)*ease(94,87,f);
  float gait=sinf(tau*(phase-.559f));
  pitch=.039f*sinf(tau*(phase-.12f))*(1-free)+.236f*pulse(f,65,7)-.28f*pulse(f,85,6);
  alt=.108f*gait*(1-free)+1.18f*air-.094f*pulse(f,59,3.2f)-.133f*pulse(f,91,3.f);
  // Compression follows first contact, then travels through the
  // withers, poll and finally the nose as the lead foreleg takes over.
  float weight=ease(87,90.4f,f)*ease(95,90.4f,f);
  alt-=.046f*weight;
  pitch-=.054f*weight;
  center={0,1.22f+alt,0};
 }
 V point(float x,float y,float z)const{return center+rz(V(x,y-1.22f,z),pitch);}
 V hoof(bool front,float side)const{
  float offset=(front?.276f:0)+(side>0?.105f:0);
  // Arrive on the far forefoot a beat earlier. Hold phase offset
  // constant over its entire stance to match the running deck.
  if(front&&side<0)offset-=.061f*ease(76,84,f)*ease(99,94,f);
  float ph=frac(phase-offset);
  // local horizontal contact displacements use the track velocity exactly
  float start=front?.607f:.666f;
  constexpr float duty=.245f;
  V p(start-ph*4.42f,0,0);
  if(ph>duty){
   V fore[]={{-.33f,0,0},{start-duty*4.42f,0,0},{-.826f,.113f,.30f},{-.882f,.384f,.98f},{-.656f,.534f,1.f},{-.264f,.583f,.84f},{.143f,.519f,.49f},{.557f,.391f,.264f},{.856f,.203f,.057f},{.869f,.065f,0},{start,0,0},{.28f,0,0}};
   V rear[]={{-.24f,0,0},{start-duty*4.42f,0,0},{-.781f,.123f,.39f},{-.883f,.352f,.8f},{-.694f,.498f,.91f},{-.311f,.51f,.75f},{.052f,.432f,.43f},{.425f,.33f,.31f},{.729f,.206f,.13f},{.913f,.076f,0},{start,0,0},{.28f,0,0}};
   float r=9*ramp(duty,1,ph);
   int j=min(8,int(r));auto q=front?fore:rear;
   p=cubic(q[j],q[j+1],q[j+2],q[j+3],r-j);
  }
  float x=front?.62f:-.7f;
  V leap;
  if(front){
   float thrust=ease(70,84,f+side*1.7f);
   leap=V(-.207f+1.17f*thrust-.31f*ease(82,87,f)+.055f*side,.493f-.204f*thrust-.204f*ease(81,87,f)+.067f*side,.95f-.89f*thrust);
  }else{
   float tuck=ease(72,88,f+side*1.7f);
   leap=V(-1.109f+1.38f*tuck+.102f*side,.29f+.258f*tuck-.058f*side,.82f-.376f*tuck);
  }
  V jp=point(x+leap.x,leap.y,side*.19f);
  float recover=side<0?ease(86.5f,82.1f,f):ease(89.4f,85,f);
  float blend=front?ease(54,64,f)*recover:ease(63.66f+side,70,f)*ease(99.5f,94.5f,f);
  V world=mix(V(x+p.x,max(0.f,p.y),p.z),V(jp.x,jp.y,leap.z),blend);
  world.y=max(world.y,0.f);
  return world; // x, height above ground, fetlock roll
 }
};
struct Horse {
 Canvas& s;Gallop rig;
 V key=norm(V(-.34f,.79f,.44f));
 V nearLight=norm(V(.92f,.23f,.16f));
 V back=norm(V(-.65f,.77f,-.64f));
 static constexpr V blue{41,151,203},white{123,227,238},ice{164,237,249},hot{247,68,56},hoofBlue{35,69,133},dark{4,13,40};
 V shade(V p,V n,V pigment){
  V view=norm(s.eye-p);
  float wrap=1-sat(dot(n,view)),rim=wrap*wrap;
  float a=dot(key,n),b=dot(nearLight,n);
  float bounce=sat(-n.y);
  float lit=.31f+.63f*sat(a)+.19f*sat(b);
  float spec=powf(sat(dot(n,norm(key+view))),23);
  V color=pigment*lit+V(10,10,27);
  color+=V(92,130,165)*(rim*.93f+spec*.51f);
  color+=V(202,31,65)*(sq(sat(dot(back,n)))*.53f+.13f*bounce);
  color+=V(184,32,47)*sat(-n.y+.15f)*rig.air*sat(1.25f-fabsf(rig.pace)*.28f);
  color*=.724f+.276f*ease(-.17f,.225f,p.z);
  return color;
 }
 void ell(V center,V r,float angle,V pigment,int res=24){
  s.grid(res,res/2,[&](float u,float v){
   float a=tau*u,b=pi*(v-.5f);
   V n=V(cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b));
   V p=center+rz(n*r,angle);
   V normal=norm(rz(n*V(1/r.x,1/r.y,1/r.z),angle));
   return s.proj(p,pigment.x<0?pigment:shade(p,normal,pigment));
  });
 }
 // Cross-sections follow each changing bone tangent. Bellies, hocks, tendons and
 // the coronet have separate radii and the axis need not be straight.
 void sweep(const vector<Section>& body,V pigment,int longitudinal=32,int radial=18,float groove=0){
  int m=body.size()-1;
  auto at=[&](float u,float v){
   float k=sat(u)*m;int i=min(m-1,int(k));
   const auto&a=body[max(0,i-1)],b=body[i],c=body[i+1],d=body[min(m,i+2)];
   float f=k-i; V point=cubic(a.p,b.p,c.p,d.p,f);
   V tangent=norm(cubic(a.p,b.p,c.p,d.p,f+.005f)-cubic(a.p,b.p,c.p,d.p,f-.005f));
   V width=norm(cross(Z,tangent)),depth=norm(cross(tangent,width));
   V rad=cubic(V(a.a,a.b,0),V(b.a,b.b,0),V(c.a,c.b,0),V(d.a,d.b,0),f);
   float shape=1+groove*(.57f*sinf(v*9+u*7)+.39f*cosf(5*v-4*u));
   return point+(width*(rad.x*cosf(v))+depth*(rad.y*sinf(v)))*shape;
  };
  s.grid(radial,longitudinal,[&](float a,float b){
   float z=a*tau,u=.0004f+.9992f*b;
   V p=at(u,z),dv=at(u,z+.002f)-p,du=at(u+.00027f,z)-p;
   V n=norm(cross(dv,du));
   return s.proj(p,shade(p,n,pigment));
  });
 }
 void rope(V a,V b,float radius,V color){
  V w=norm(cross(b-a,s.F))*radius;
  s.flat(a-w,b-w,b+w,a+w,color);
 }
 void leg(bool front,float side){
  const auto& q=rig;
  V foot=q.hoof(front,side);
  float baseX=front?.608f:-.746f;
  V root=q.point(baseX,front?1.342f:1.309f,.223f*side);
  float bend=foot.z;
  V toe(foot.x,foot.y+.052f,side*(.227f+.027f*bend));
  V ankle=toe+rz(V(-.093f,.137f,0),bend*-1.18f);
  float dx=std::clamp(ankle.x-root.x,-1.f,1.f);
  float h=front?.36f*dx-.32f:.525f+.42f*dx;
  h+=front?.15f*bend:-.048f*bend;
  V a=root+rz(V(0,front?-.434f:-.509f,.031f*side),h);
  if(front){
   // Retract the humerus under the landing load. Without this first
   // rotation the carpus jackknifes while a hoof is still bearing weight.
   float load=ease(84+side,88+side,q.f)*ease(96+side,92+side,q.f);
   V reach=ankle-root;
   float r=max(.001f,len(reach)),upper=.434f;
   float target=.953f;
   float along=std::clamp((r*r+upper*upper-target*target)/(2*r),0.f,upper);
   V folded=root+norm(reach)*along-norm(cross(Z,reach))*sqrtf(max(0.f,upper*upper-along*along));
   V off=folded-root;
   float angle=std::clamp(atan2f(off.x,-off.y),-1.34f,.17f);
   a=root+rz(V(0,-upper,.031f*side),mix(h,angle,load));
  }
  float A=front?.528f:.534f,B=.484f;
  V v=ankle-a;
  float distance=len(v);
  if(distance>A+B-.001f){
   V d=norm(v);
   a=ankle-d*(A+B-.001f);
   v=ankle-a;distance=len(v);
  }
  V ex=norm(v),ey=norm(cross(Z,v));
  float lenA=std::clamp((distance*distance+A*A-B*B)/(2*distance),0.f,A);
  V knee=a+ex*lenA+ey*((front?1:-1)*sqrtf(max(0.f,A*A-lenA*lenA)));
  V start=q.point(baseX+(front?-.099f:-.038f),front?1.52f:1.481f,.169f*side);
  V tint=side>0?V(117,221,239):V(44,145,212);
  float broad=front?.143f:.203f;
  sweep({{start,.046f,.071f},{root,broad*1.16f,.164f},{mix(root,a,.6f),broad,.139f},{a,broad*.72f,.083f},
   {mix(a,knee,.292f),front?.093f:.122f,.071f},{mix(a,knee,.73f),.057f,.048f},{knee,.069f,.057f},
   {mix(knee,ankle,.21f),.044f,.04f},{mix(knee,ankle,.7f),.034f,.032f},{ankle,.054f,.05f},
   {mix(ankle,toe,.57f),.044f,.036f},{toe,.061f,.051f}},tint,58,16,.029f);
  V hoofNormal=rz(Y,-.98f*bend),hoofFront=rz(X,-.98f*bend);
  s.grid(18,4,[&](float u,float t){
   float a=u*tau;
   V local=hoofFront*(cosf(a)*(.092f-.031f*t))+Z*(sinf(a)*(.069f-.018f*t));
   V p=toe+local+hoofNormal*(t*.111f-.052f)-hoofFront*(t*.036f);
   V color=mix(V(239,114,76),hoofBlue,ease(.12f,.52f,t));
   return s.proj(p,shade(p,norm(local+Y*.031f),color));
  });
  if(foot.y<.051f){
   float pressure=ease(.051f,.009f,foot.y);
   for(int i=0;i<7;i++){
    V p=toe+V(.08f-i*.019f,-.042f,.041f*(i%3-1));
    rope(p,p-X*(pressure*(.09f+.312f*random01(i))),.004f,V(265,91,44)*pressure);
   }
  }
 }
 void hair(V base,V stream,float breadth,float depth,int count,float phase){
  Random draw{3817};
  for(int i=0;i<count;i++){
   float r=draw(),a=draw.uni(),b=draw.uni();
   V p=base+V(.046f*a,b*breadth*.46f,depth*a*.54f);
   V q=p;
   float shift=draw()*2*pi;
   V col=mix(V(27,110,202),V(157,230,240),r);
   if(i%3==0)col=mix(V(254,38,71),V(255,157,92),r);
   for(int j=1;j<=20;j++){
    float u=j*.05f;
    V wave(0,(.131f*sinf(phase-u*6.1f)+.075f*cosf(shift-u*8.7f+phase*1.5f))*u,.101f*sinf(phase*1.2f+shift-7*u)*u);
    V h=p+stream*(u*(.57f+.53f*r))+wave+V(0,-.12f*u*u+b*self(u)*breadth,.038f*a*u);
    rope(q,h,(.0051f+.0061f*r)*(1.1f-.861f*u),-col*(1.31f-.89f*u));
    q=h;
   }
  }
 }
 static float self(float t){return t*(1-.4f*t);}
 void draw(){
  auto q=rig;
  auto P=[&](float x,float y,float z=0.f){return q.point(x,y,z);};
  float nod=cosf(q.phase*tau-.42f);
  float lift=.075f*nod+.155f*pulse(q.f,64,6)-.104f*pulse(q.f,80,7)-.044f*pulse(q.f,91.5f,2.35f);
  leg(true,-1);leg(false,-1);
  // Croup, loin, barrel, withers and breast.
  sweep({
   {P(-1.067f,1.292f),.016f,.021f},
   {P(-.981f,1.275f),.241f,.203f},
   {P(-.762f,1.257f),.343f,.312f},
   {P(-.537f,1.222f),.302f,.284f},
   {P(-.258f,1.174f),.311f,.329f},
   {P(.059f,1.171f),.352f,.346f},
   {P(.367f,1.206f),.389f,.351f},
   {P(.596f,1.21f),.39f,.311f},
   {P(.77f,1.199f),.318f,.272f},
   {P(.861f,1.21f),.182f,.14f},
   {P(.907f,1.232f),.01f,.012f}},white,75,43,.007f);
  float stretch=.121f*q.free-.08f*nod;
  V poll=P(1.144f+stretch,1.917f+lift);
  V neck=P(.821f+stretch*.48f,1.62f+lift*.57f);
  sweep({{P(.479f,1.24f),.222f,.194f},
         {P(.664f,1.408f),.316f,.267f},
         {neck,.262f,.215f},
         {mix(neck,poll,.56f),.194f,.153f},
         {poll,.146f,.119f},
         {poll+X*.039f,.088f,.071f}},white,38,24,.016f);
  float tilt=q.pitch-.758f-.19f*nod+.126f*q.free;
  auto H=[&](float x,float y,float z=0.f){return poll+rz(V(x,y,z),tilt);};
  sweep({{H(-.128f,-.027f),.056f,.077f},{H(.006f,-.061f),.169f,.119f},
         {H(.133f,-.089f),.191f,.161f},{H(.246f,-.057f),.143f,.114f},
         {H(.382f,-.045f),.111f,.096f},{H(.511f,-.059f),.116f,.103f},
         {H(.592f,-.058f),.069f,.091f},{H(.621f,-.058f),.012f,.018f}},
         ice,42,24,.008f);
  for(float side:{-1.f,1.f}){
   auto head=[&](float x,float y,float z=0.f){return H(x,y,side*z);};
   
   ell(head(.183f,.006f,.141f),V(.051f,.039f,.018f),tilt+.24f,-dark);
   ell(head(.191f,.017f,.157f),V(.017f,.013f,.012f),tilt,V(-360,-164,-74),12);
   ell(head(.516f,-.021f,.098f),V(.044f,.022f,.014f),tilt+.52f,-dark);
   rope(head(.454f,-.115f,.075f),head(.587f,-.101f,.091f),.006f,V(-11,-13,-22));
   V earBase=head(-.015f,.025f,.074f),tip=earBase+rz(V(-.036f+.102f*side,.229f,.055f*side),q.pitch+.059f*nod);
   sweep({{earBase,.055f,.041f},{mix(earBase,tip,.53f),.042f,.032f},{tip,.005f,.003f}},ice,13,11);
  }
  leg(true,1);leg(false,1);
  hair(P(-.962f,1.41f),V(-1.35f,-.264f+.131f*nod,0),.174f,.116f,78,q.phase*tau);
  for(int i=0;i<10;i++){
   float u=i/9.f;
   V p=mix(P(.412f,1.564f),poll,u)+Y*(.031f+.096f*sinf(pi*u));
   hair(p,V(-.608f-.25f*u,.063f*u,.08f),.053f,.094f,15,q.phase*tau-2.1f*u);
  }
 }
};
}
