#pragma once
#include "optics.hpp"
namespace cello {
struct Portamento{
 Lens& s;float f,distance,press,slide,release,heal,lift,cx,cy,angle,rattle,bend;
 static constexpr float radius=.754f;
 Portamento(Lens& s):s(s),f(s.f){
   press=S(7,26,f);slide=S(31,77,f);release=S(83,92,f);lift=S(84,111,f);heal=S(99,143,f);
   cx=-10+22.5f*slide+1.08f*sn((f-51)*.31f)*window(59,71,83,96,f);
   angle=.044f*sn(f*.08f)*(1-press)-.065f*slide-1.01f*S(87,116,f);
   bend=press*(1-release);
   rattle=sn((f-89)*1.61f)*S(88,92,f)*expf(-pos(f-92)*.087f);
   cy=4.67f*(1-press)-.76f*press+3.05f*release+4.91f*lift;
   if(s.control)cy=max(cy,height(cx,0)+.772f);
 }
 float height(float x,float offset)const{
   float rest=offset<-.1f?2.22f:1.92f;
   float support=1-S(4.8f,95,abs(x-cx));
   return rest-(rest-.781f)*bend*support+(offset==0?.63f*rattle*cs((x-cx)*.061f):0);
 }
 V stringPos(float x,float offset=0)const{
   return {x,height(x,offset),offset+(offset==0?.36f*rattle*sn((x-cx)*.118f+.8f):0)};
 }
 void strings(){
   for(float offset:{0.f,-10.6f}){
     float r=offset==0?radius:.59f,step=offset==0?.213f:.18f;
     float x0=floorf((cx-25)/step)*step;
     s.tube(140,24,METAL,rgb(0x756558),[&](float u){return stringPos(x0+52*u,offset);},r-.074f);
     if(!offset){
       // A continuous three-dimensional wrapping. Changing the starting turn
       // by whole pitches keeps the glints stationary as the camera tracks.
       float start=x0/step;
       s.tube(226*16,8,STEEL,rgb(0xe3d7c6),[&](float u){
         float turns=226*u,phase=tau*turns;
         return stringPos((start+turns)*step,offset)+V(0,sn(phase),cs(phase))*(r-.098f);
       },.104f,X);
     }
   }
 }
 // Lower hemisphere with a long, tapering distal phalanx above the nail bed.
 V neutral(float a,float q)const{
   float t=min(1.f,q),theta=t*pi*.5f;
   float h=7.85f*(1-cs(theta))+pos(q-1)*15;
   float v=sn(theta)*(1-.063f*g(h,14,4)+.063f*g(h,22,3));
   float x=8.65f*sn(a)*v-.11f*h;
   float z=7.04f*cs(a)*v-.15f*h+.014f*sq(h)*S(24,8,h);
   z-=1.16f*g(a,0,.61f)*S(2,7,h)*S(16,13,h);
   return {x,h,z};
 }
 V deform(V p,float& load)const{
   float compress=press*(1-S(86,98,f));
   float mark=press*(1-heal),dy=p.y;
   float groove=p.z+.12f*sn(p.x*1.07f)*release;
   float imprint=sqrt(pos(sq(.783f)-sq(groove)))+.816f;
   imprint=mix(imprint,.11f,S(.72f,1.2f,abs(groove)));
   float contact=S(4.25f,.12f,p.y)*S(4.65f,3.64f,abs(p.x));
   load=s.control?0:contact*mark*expf(-sq(groove/1.24f));
   if(!s.control){
    float floor=pos(.856f-dy)*compress;
    float lower=dy+floor;
    float target=mark*pos(imprint+.76f-max(.856f,dy))*(1-.47f*S(85,108,f));
    p.y=lower+target*contact;
    p.x+=.58f*compress*p.x*g(p.y,1.8f,2.45f)*.18f;
    p.z+=.33f*compress*p.z*g(p.y,1.5f,2.4f)*.17f;
   }
   V r=pitch(p,angle)+V(cx,cy,0);
   if(!s.control&&r.y<3.8f&&abs(r.z)<1.32f&&f<96){
    float toWire=r.z-stringPos(r.x).z;
    float seat=height(r.x,0)+sqrt(pos(sq(.772f)-sq(toWire)))-.42f*S(.69f,1.3f,abs(toWire));
    float t=S(1.32f,.757f,abs(toWire));
    r.y+=pos(seat-r.y)*t;
   }
   return r;
 }
 V tip(float a,float q)const{float d;return deform(neutral(a,q),d);}
 // Arc-length coordinates near the polar pad centre carry a pattern all the
 // way from the impression to the cuticle, including the rolled-up final pose.
 void finger(){
   s.grid(314,146,GRIP,[&](float u,float v){
      float a=(u-.5f)*tau,q=v*2.22f;
      V p=neutral(a,q);float load=0;
      V point=deform(p,load);
      float r=q*12.17f;
      float x=r*sn(a),z=r*cs(a);
      float blushing=S(2.66f,.3f,abs(p.z))*S(5,1.3f,p.y);
      V c=mix(rgb(0xe79168),rgb(0xed6853),.67f*blushing+.21f*g(p.y,5,3));
      c=mix(c,rgb(0xffd5a4),load*.98f+.14f*g(r,1,3));
      return Point(point,c,x,z);
   },true);
   auto nail=[&](float u,float v){
     float x=2*u-1;
     float a=x*(.675f+.058f*sn(pi*v))*(.94f+.06f*S(0,.23f,v));
     float q=.568f+.102f*x*x+(.765f-.201f*x*x)*v;
     return tip(a,q)+pitch(V(-.08f,.01f,.17f+sn(pi*u)*(.28f+.34f*sn(pi*v))),angle);
   };
   s.grid(70,57,NAIL,[&](float u,float v){
     float x=2*u-1;
     V c=mix(rgb(0xf5afa1),rgb(0xbc6254),sq(x)*.29f+.27f*v);
     c=mix(c,rgb(0xffedc7),.91f*S(.094f,.065f,v+.017f*sn(17*u)+.034f*sq(x)));
     c=mix(c,rgb(0xffd3ae),.64f*S(.81f,.838f,v-.21f*sq(x)));
     return Point(nail(u,v),c,u*10.5f,v*12);
   });
   for(int j=0;j<4;j++){
      s.tube(62,11,SKIN,j==0?rgb(0xffe7c8):rgb(0xe99878),[&](float u){
        if(j<2)return nail(u,j)+pitch(V(0,j?0:.05f,-.135f),angle);
        return nail(j-2,u)+pitch(V(0,0,-.08f),angle);
      },[&](float u){return (j==0?.178f:.26f)*(.71f+.34f*sn(pi*u));});
   }
   for(int j=0;j<53;j++){
    float u=noise(j,1),v=(j%3?u:1),a=(j%3?float(j%2):u);
    V p=nail(a,v),d=pitch(V(randpm(j,77)*.31f,.64f*noise(j,6),.31f),angle);
    s.arc(p,p+d*.2f,p+d*.64f+pitch(V(.04f,0,.11f),angle),p+d, [=](float t){return (.015f+.052f*noise(j,7))*(1-t);},rgb(0xf5c3a3),SKIN,5,4);
   }
 }
 void studio(){
  s.grid(93,61,WOOD,[&](float u,float v){
    float x=-83+171*u,z=-46+81*v;
    return Point({x,-.006f*sq(z),z},rgb(0x291c18),x,z);
  });
  for(int j=0;j<138;j++){
    float x=-34+noise(j)*68,z=randpm(j,21)*11;
    V p={x,.019f-.006f*sq(z),z};
    s.egg(p,{.012f+noise(j,16)*.044f,.013f+noise(j,37)*.026f,.024f},rgb(0xd3aa7e),DUST,7,4);
  }
  for(int j=0;j<32;++j){
    s.egg({-71+142*noise(j,427),3+19*noise(j,513),-46-30*noise(j,826)},V(.5f+noise(j,273)*3,1+noise(j,43)*2,2),mix(rgb(0xffb650),rgb(0xe7ffff),noise(j,3)),LAMP,12,9);
  }
  s.grid(30,10,WALL,rgb(0x905638),190,86,[&](float u,float v){return V(-95+190*u,86*v,-88+12*sn(17*u));});
 }
 V skin(Surface a,int x,int y){
   V n=a.n,v=a.view,p=a.p,dir=unit(s.light.f.p-p);
   float u=a.u,w=a.v,rough=.055f,sheen=.26f;
   float fl=fnoise(u*2.46f,w*2.46f),pore=fnoise(u*12,w*12),speck=fnoise(u*19.7f,w*19.7f);
   float nd=dot(n,dir),shade=s.visible(p,n,nd,.75f),occ=s.obscurance(p,n,x,y);
   if(a.mat==GRIP){
    float xx=u-.92f-.17f*w,yy=w-.3f+.45f*sn(.7f*xx);
    float R=sqrt(.51f*sq(xx)+1.19f*sq(yy)+.25f);
    R+=.138f*atan2f(yy,xx)*S(.68f,-.91f,cs(atan2f(yy,xx)+pi))*g(R,0,3.7f)+.105f*sn(.88f*w+.46f*xx)*cs(.55f*xx);
    R+=.16f*g(xx,-3.6f,.79f)*g(yy,1.2f,2.6f);
    float phase=(R+.11f*sn(1.05f*xx+.64f*yy)+.042f*fbm(.83f*u,.83f*w))*(tau/.393f);
    float ridge=sn(phase)+.13f*sn(2*phase),slope=cs(phase)+.26f*cs(2*phase);
    float split=S(.48f,.73f,fnoise(2.2f*u+8,2.4f*w-6));
    float furrow=S(-.21f,-1,ridge)*(.77f+.23f*fl);
    float contrast=1-.084f*furrow+.046f*ridge+.065f*fl+.064f*pore-.115f*S(.57f,.94f,speck)+.047f*fbm(.6f*u,.6f*w);
    a.c*=contrast;
    a.c=mix(a.c,rgb(0xc66051),.19f*split);
    V tang=pitch(unit(V(.48f*xx,.24f*yy,1.47f*yy)),angle);
    n=unit(n+tang*(.235f*slope)+V(fl*.09f,pore*.11f,speck*.087f));
   }else if(a.mat==NAIL){
    float buff=fnoise(18*u,.78f*w);
    n=unit(n+V(buff*.039f,.012f*fl,.018f*speck));
    a.c*=1+.028f*buff+.025f*fl;
    rough=.24f;sheen=.62f;
   }
   float nv=sat(dot(n,v)),nl=dot(n,dir);
   V light=s.sky*(.49f+.51f*sat(.5f+n.y*.5f))+s.bounce*(.45f+.55f*sat(-n.y));
   V red=V(.81f,.095f,.034f)*sq(sat(dot(n,unit(V(.64f,.24f,-.53f)))));
   V h=unit(v+dir);float glint=sat(dot(h,n));
   V ref=reflect(v,n);
   float windows=S(.22f,.09f,abs(ref.x+.45f))*S(-.5f,.06f,ref.y)*S(-.3f,.35f,ref.z);
   V spec=s.key*(rough*shade*mix(p16(glint),p64(glint),sheen))+K*(.83f*rough*windows);
   if(a.mat==NAIL)spec+=V(.51f,.71f,.87f)*g(ref.x,-.12f,.29f)*g(ref.y,-.32f,.097f);
   if(a.mat==GRIP)spec+=V(.24f,.19f,.15f)*S(.68f,.79f,pore)*p16(glint);
   V key=s.key*(shade*sat((nl+.27f)/1.27f));
   float back=sq(1-nv)*(.37f+.63f*sat(-n.y));
   return albedo(a.c)*((light+red)*occ*occ+key*(.49f+.51f*occ))+spec+V(.98f,.37f,.14f)*(.17f*back*occ);
 }
 V develop(Surface a,int x,int y){
  if(a.mat==GRIP||a.mat==NAIL||a.mat==SKIN)return skin(a,x,y);
  if(a.mat==LAMP)return albedo(a.c)*1.8f;
  V p=a.p,n=a.n,v=a.view;
  V dir=unit(s.light.f.p-p),r=reflect(v,n);
  float occ=s.obscurance(p,n,x,y),vis=s.visible(p,n,dot(n,dir));
  if(a.mat==METAL||a.mat==STEEL){
    float line=abs(r.x+.51f)*.45f+abs(r.y-.61f)*.74f;
    float soft=S(.39f,.17f,line),hard=S(.13f,.081f,line);
    float edge=S(.136f,.032f,abs(r.y+.28f))*S(-.7f,0,r.z);
    float small=g(r.x,.71f,.11f)*g(r.y,.41f,.12f);
    float trace=.83f+.061f*fnoise(a.u*15,a.v*25);
    V c=V(.16f,.145f,.13f)*sat(.54f+.75f*r.y)+V(.026f,.018f,.011f);
    c+=V(1.2f,1.48f,1.72f)*(soft*.53f+hard*2.21f)+V(1.76f,1.05f,.47f)*(edge*.5f+small*1.74f);
    c+=V(.34f,.1f,.05f)*g(p.x,cx,8)*S(.02f,.42f,r.y);
    return c*((.29f+.71f*vis)*trace*occ)*(a.mat==METAL?.14f:1.f);
  }
  if(a.mat==WOOD){
   float grain=fnoise(a.u*.38f,a.v*7)+.47f*fnoise(a.u*1.59f,a.v*16);
   V c=albedo(a.c)*(.78f+.21f*grain);
   float band=g(p.z,1,1.91f);
   c+=V(.149f,.171f,.21f)*band*(.63f+.27f*grain)*(.44f+.56f*sat(r.y));
   c+=V(.24f,.051f,.017f)*g(p.x,cx-.22f,6.4f)*g(p.z,2,5);
   c+=V(.04f,.082f,.14f)*g(p.x,cx-11,5.6f)*g(p.z,6,5);
   float wear=fbm(p.x*1.77f,p.z*8.1f);
   c+=V(.13f,.073f,.036f)*S(.26f,1.04f,wear)*(.21f+g(p.x,4,3)*g(p.z,5,3));
   return c*(.23f+.77f*vis)*sq(occ)*(1-.75f*bend*g(p.x,cx,4.9f)*g(p.z,1.7f,2.2f));
  }
  if(a.mat==WALL)return albedo(a.c)*(.2f+.35f*sq(sn(p.x*.21f)));
  return s.shade(a,x,y);
 }
 void run(){
   V aim(cx-.52f+1.04f*s.t,3.86f+1.59f*lift,0);
   V eye=aim+V(-19.8f+12.9f*s.t,-1.94f-1.4f*lift,37-2.8f*press);
   s.camera(eye,aim,53.8f,roll(Y,.19f-.043f*s.t));
   s.focus=len(eye-V(cx,1.78f+4.1f*lift,1.64f));s.keep=.89f;s.aperture=49;s.maxdisc=32;s.bloom=.057f;
   s.shadows(1180,{cx-30,19,22},{cx,3,0},1.47f);
   s.key={1.55f,1.49f,1.39f};s.sky={.21f,.21f,.26f};s.bounce={.17f,.094f,.059f};
   s.bias=.075f;s.penumbra=5;s.ao=.85f;s.contrast=1.084f;s.grain=1.4f;s.falloff=.91f;
   studio();finger();strings();
   s.shoot([&](Surface a,int x,int y){return develop(a,x,y);});s.focusPull();s.print();
 }
};
}
inline void celloShot(Lens& s){cello::Portamento(s).run();}
