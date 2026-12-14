#pragma once
// Normal modes of a plucked string with fixed ends plus a torsional rocker.
namespace bridge{
constexpr float release=34.35f, contactX=-1.271f, peak=1.081f, r0=.044f,r1=.037f;
constexpr V pivot={1.609f,-.127f,0};
constexpr float rest=-.091f, stick=1.399f;
// Playback expands the two impulses. Slopes at the knots are in simulation frames per print frame.
float timeAt(float frame){
  struct Knot{float screen,real,slope;};
  constexpr Knot points[]={
    {0,0,1},{33,33,1},{39,37.357f,.329f},{44,38.125f,.081f},
    {52,39.869f,.328f},{63,42.65625f,.072f},{68,43.183f,.173f},
    {78,50.f,1.041f},{143,131.f,1.18f}
  };
  for(int j=1;j<9;j++)if(frame<=points[j].screen){
     auto a=points[j-1],b=points[j];
     float h=b.screen-a.screen;
     return bez(v(a.real,0),v(a.real+h*a.slope/3,0),v(b.real-h*b.slope/3,0),v(b.real,0),sat((frame-a.screen)/h)).x;
  }
  return 131;
}
float level(int id){return id?-.906f:.66f;}
float plane(int id){return id?-.187f:.138f;}
float half(int id){return id?3.834f:4.316f;}
float unit(int id,float x){return .5f+.5f*x/half(id);}
float load(float f){return s(11,release,f);}
float freq(int id){return id?.846f:.573f;}
V head(int id,float a){
 return pivot+rz(a)*v(-stick,id?-.133f:.133f,plane(id));
}
struct Wave{
 static constexpr int H=13;
 float coefficients[H+1]{};
 Wave(int id,float f,float launch,float strike,float excite){
   const float u0=unit(id,id?strike:contactX),t=f-launch;
   if(t<0&&id)return;
   float phase=max(0.f,t)*freq(id);
   float amp=id?excite:peak*load(f)*(1-.122f*s(4.76f,10.27f,t));
   for(int k=1;k<=H;k++){
     // A triangular bend gives the displacement coefficients. A short rounded tap supplies velocity.
     float q=sin(k*pi*u0);
     float elastic=2*q/(sq(k*pi)*u0*(1-u0));
     float tap=-q*expf(-.062f*(k*k-1))/k;
     float damping=max(t,0.f)*((id?.02281f:.0183f)+.00248f*(k*k-1));
     float start=id?tap*sinf(k*phase):elastic*cosf(k*phase);
     coefficients[k]=amp*start*expf(-damping);
   }
 }
 float at(float u)const{
   // Stable sine recurrence on [0,pi].
   float c=2*cosf(pi*u),p=0,q=0;
   for(int k=H;k>0;k--){
     float a=c*p-q+coefficients[k];q=p;p=a;
   }
   return sinf(pi*u)*p;
 }
};
struct Action{
 static constexpr float dt=1.f/32.f;
 float hit=1e4f,tap=1e4f,at=0,excite=0,spin=0;
 float angle[144]{};
 Action(){
   float v=0,a=rest;
   float previous=1;
   for(int i=0;i<144*32;i++){
     float f=i*dt;
     V up=head(0,a),dn=head(1,a);
     float gap=level(0)+wave(0,f).at(unit(0,up.x))-r0-up.y-.091f;
     if(f>release&&f<hit&&gap<0){
       hit=f;
       v+=clamp((previous-gap)*.436f/(dt*stick),.0737f,.1226f);
     }
     if(f>hit&&f<tap&&dn.y-.086f<=level(1)+r1){
       at=dn.x;tap=f;
       spin=v;
       excite=clamp(8.f*spin,.55f,.731f);
       v*=-.336f;
     }
     previous=gap;
     if(i%32==0)angle[i/32]=a;
     v+=dt*(-.002866f*(a-rest)-.05786f*v);
     a+=dt*v;
   }
 }
 float rocker(float f)const{int i=clamp(int(f),0,142);return mix(angle[i],angle[i+1],frac(f));}
 Wave wave(int id,float f)const{return {id,f,id?tap:release,at,excite};}
};
const Action& action(){static Action a;return a;}
}
