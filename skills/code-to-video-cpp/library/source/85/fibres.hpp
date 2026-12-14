#pragma once
// A cantilever of saturated red soil. Geometry lives in a common
// material frame so the sidewalls of a fresh cut continue to match.
struct Lip{
 static constexpr int count=11;
 struct State{ float angle,omega; };
 struct Tie {
  V a,b;
  float length,k,diameter,phase;
 };
 array<Tie,count> ties;
 array<array<State,count>,144> motion;
 static constexpr float release=55;
 V pivot{0,.293f,.434f};
 float crown(float x)const{
  return 1.049f+.072f*sin(x*4.93f)+.066f*noise(4.62f*x,61)+.031f*noise(x*12.31f,7);
 }
 float foot(float x)const{return .279f+.066f*noise(x*2.72f,23)+.037f*noise(x*8.3f,13);}
 float notch(float x,float y,float frame)const{
  float strength=ss(3.1f+7.46f*x,release+4.82f*x,frame);
  float lane=ss(1.75f,.48f,abs(x));
  return (.072f+.539f*strength*lane)*bell(y-.174f,.217f);
 }
 V material(float u,float v,float w,float frame)const{
  float x=-.91f+u*1.82f;
  float irregular=.049f*noise(x*4.29f,v*4.39f)+.057f*noise(w*3+x,1.187f*v)+.024f*noise(x*6.14f+w*5.4f,7.02f*v);
  float y=mix(foot(x),crown(x),v)+.027f*noise(x*11,w*6)+.023f*noise(x*4,w*4);
  float front=.105f+.052f*sin(4.45f*x)+.064f*noise(x*6.3f,4.07f*y)+.032f*fbm(x*18.1f,y*12.73f,3)+notch(x,y,frame);
  float back=.693f+.093f*cos(2.68f*x+.26f)+.071f*sin(5.791f*x+.46f)+.061f*noise(x*3.17f,2.58f*y)+.049f*fbm(x*8.34f,y*11.9f,4);
  front=min(front,back-.116f);
  // Broad at the overhanging rim, narrow at the foot. No planar cuts.
  y+=.076f*w*ss(.441f,.981f,v)+.057f*noise(3.69f*x,w*4.289f)*ss(.64f,1,v);
  float toe=ss(.99f,.04f,v)*.173f+.136f*ss(.07f,.98f,w);
  irregular+=-.633f*x*toe+.081f*sin(5.17f*v+2.3f*x+.73f*w)
             +.051f*noise(6.38f*v+5.3f*x,w*4.281f);
  
  return {x+irregular+.061f*sin(x*2.67f+v*3.11f)+.139f*w+.073f*(v-.5f),y,mix(front,back,w)};
 }
 V turn(V p,float angle)const{
  Axes skew=rz(.046f);
  return pivot+skew*rx(-angle)*skew.inv(p-pivot)+V(-.032f,-.021f,-.037f)*ss(.13f,1.51f,angle)+V(-.019f,-.076f,-.073f)*ss(.006f,.213f,angle);
 }
 static float abscissa(int j){return -1.f+2.f*(j+.5f)/count;}
 static float failure(float x){
  return 47.4f+17.3f*ss(-.867f,.841f,x)+1.87f*noise(4.13f*x,6.317f);
 }
 static float pry(float x,float f){
  float a=failure(x);
  // The root mat creeps forward as each unsupported section starts
  // to open, several frames before losing its last clay ligament.
  return (.197f+.053f*noise(x*3.487f,21))*ss(a-23,a,f);
 }
 float twist(float x,int frame)const{
  float u=clip((x+1)*count*.5f-.5f,0,count-1.001f);
  int i=int(u);
  auto row=motion[frame].data();
  return cat(row[max(0,i-1)].angle,row[i].angle,row[i+1].angle,row[min(count-1,i+2)].angle,u-i);
 }
 V carry(V p,float frame)const{return carried(p,frame,p.x);}
 V carried(V p,float frame,float anchor)const{
  float a=twist(anchor,std::clamp(int(frame),0,143));
  if(control){
   // Once the last section releases, the unsupported heel drops as
   // one mass. Drag slows its descent as it enters the water.
   float dt=up((frame-64)/24);
   V fall(.046f*dt,-1.316f*(1-expf(-3.723f*dt*dt)),-.261f*dt);
   return turn(p,a)+fall;
  }
  return turn(p,a);
 }
 void roots(){
  RNG r{641};
  for(int j=0;j<count;j++){
   float u0=(j+.51f)/count;
   float u=mix(u0,j<4?.163f:j<8?.514f:.867f,.623f);
   float attached=clip(u0+r.s()*.093f,.054f,.952f);
   float upper=r.span(.851f,.987f),lower=r.span(.521f,.894f);
   V a=material(u,upper,1.07f,release);
   V b=material(attached,lower,.849f,release);
   float diameter=r.span(.008f,.021f)*(j%3==1?2.1f:1.f);
   ties[j]={a,b,r.span(.939f,1.186f),diameter*657,diameter,r.span(-PI,PI)};
  }
 }
 static float exposed(const Tie& tie,float frame){
  float slip=.037f*ss(79,97,frame)+.089f*ss(99+tie.phase,109+tie.phase,frame);
  return tie.length*(.897f+slip);
 }
 // Eleven strips bend independently above the washed-out heel. Neighbouring
 // strips exchange equal and opposite torques through the connected turf.
 void solve(){
  array<State,count> q{};
  for(int frame=0;frame<144;frame++){
   motion[frame]=q;
   for(int sub=0;sub<10;sub++){
    const float dt=1.f/240, f=frame+sub*.1f;
    array<State,count> next=q;
    for(int j=0;j<count;j++){
     float x=abscissa(j),a=q[j].angle,w=q[j].omega;
     if(f<failure(x)){
      next[j]={pry(x,f+.1f),(pry(x,f+.1f)-pry(x,f))*240};
      continue;
     }
     float torque=(9.81f*(.39f*sin(a)+.087f*cos(a))-.146f*w-.087f*w*abs(w))/count;
     for(int k:{j-1,j+1}){
      if(k<0||k>=count)continue;
      torque+=6.61f*(q[k].angle-a)+.249f*(q[k].omega-w);
     }
     const auto& t=ties[j];
     V p=turn(t.b,a);
     float d=length(p-t.a);
     float strain=up(d-exposed(t,f));
     if(!control&&strain>0){
      float slope=dot((p-t.a)/d,(turn(t.b,a+.001f)-p)*1000);
      float force=t.k*up(strain+.071f*w*slope);
      torque-=slope*force;
     }
     if(control)torque-=.42f*w*ss(66,74,f);
     w+=torque*dt*count/.303f;
     a+=w*dt;
     next[j]={a,w};
    }
    q=next;
   }
  }
 }
 Lip(){roots();solve();}
};
