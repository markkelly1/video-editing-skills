// A little extra cymbal. One frame clock in 24ths, metres, +Y up, +Z through the proscenium.
#pragma once
#include "forms.hpp"
namespace Brass {
enum {flock, satin, paint, gilt, ivory, silk, marley, wall, enamel, steel, podium, matte, alloy, hide};
const Ink velvet(0x171826,flock),shoe(0x1c1a22,satin),rubber(0x121321,matte),cream(0xffefcf,ivory),brass(0xf4b41d,gilt),
  red(0xf12a1b,enamel),gold(0xffcb03,paint),blue(0x164cbf,paint),chrome(0x9297a6,steel),white(0xf3eacf,paint),jet(0x191a25,enamel);
struct Stage:Atelier{

 float t;
 Basis torso;
 V hip,encore;
 V foot(V tip,V forward,float rise){
  V F=unit(forward),d=-F*cs(rise)+Y*sn(rise),n=F*sn(rise)+Y*cs(rise);
  Basis b={tip,cross(d,n),d,n};
  loft(b,{{-.001f,.018f,.002f,.007f},{0,.033f,.015f,.016f},{.04f,.044f,.025f,.026f},{.086f,.041f,.030f,.032f},{.138f,.031f,.032f,.044f},{.179f,.035f,.044f,.049f},{.212f,.033f,.033f,.049f},{.223f,.012f,.016f,.047f}},shoe,18);
  loft(b,{{.016f,.041f,.021f,.022f},{.029f,.044f,.0235f,.024f}},brass,22);
  V ankle=b.at(0,.169f,.060f);
  ball(ankle,{.036f,.039f,.037f},velvet,14,10);return ankle;
 }
 void leg(V root,V ankle,V bend,bool free){
  V k=hinge(root,ankle,.462f,.446f,bend);
  Basis b=along(root,k,bend),c=along(k,ankle,bend);
  float u=len(k-root),v=len(ankle-k);
  loft(b,{{-.037f,.069f,.072f},{0,.089f,.086f},{.083f,.091f,.093f},{.19f,.08f,.086f,.005f},{.324f,.063f,.074f,.006f},{u-.048f,.049f,.055f,.002f},{u,.046f,.052f},{u+.021f,.041f,.039f}},velvet,20);
  loft(c,{{-.019f,.044f,.043f},{.007f,.048f,.055f},{.057f,.054f,.057f,-.004f},{.13f,.059f,.063f,-.010f},{.193f,.055f,.058f,-.011f},{.295f,.038f,.041f,-.003f},{v-.037f,.029f,.029f},{v+.015f,.030f,.031f}},velvet,20);
  if(free)for(int i=0;i<4;i++)disc(c.at(0,v-.056f-.025f*i),c.y,.034f+.003f*i,.012f,white,20);
  else disc(c.at(0,v-.05f),c.y,.042f,.046f,red,24);
 }
 // One score drives the heads, the two mallet tips, the click of the ratchet
 // and the springs. The left and right hands alternate all the way across.
 struct Hit{ int when,which; };
 static constexpr Hit hits[]={{8,0},{16,1},{22,0},{27,1},{31,1},{35,2},{39,2},{42,3},{45,3},{48,4}};
 static constexpr V tom[]={{-.758f,1.075f,.24f},{-.417f,1.009f,.485f},{-.027f,.929f,.565f},{.388f,.858f,.456f},{.774f,.774f,.16f}};
 static constexpr float radiusTom[]={.16f,.166f,.179f,.193f,.219f};
 static constexpr float strikes[]={56,67,76,83,89,94,98,102,106};
 static constexpr V hub={0,1.065f,-1.22f};
 static constexpr float R=1.019f, origin=.031f, last=pi-origin;
 static float angle(float i){return mix(origin,last,i/8);}
 float q(Pts p)const{return cue(t,p);}
 static float bounceAt(int i,float t){
   float y=0;
   for(Hit h:hits)if(h.which==i && t>=h.when){
     float dt=t-h.when;
     y-=.043f*expf(-dt*.43f)*sn(dt*1.28f);
   }
   return y;
 }
 static float dentAt(int i,float t){
   float dent=0;
   for(Hit h:hits)if(h.which==i && t>=h.when)
     dent+=.018f*expf(-.78f*(t-h.when))*cs(1.56f*(t-h.when));
   return dent;
 }
 static V impact(int i,float time){
   return tom[i]+Y*(bounceAt(i,time)+.006f-dentAt(i,time)+.053f);
 }
 float angleAt(float time)const{
   if(time<56)return origin-.011f*ease(50,55,time)+.011f*ease(55,56,time);
   if(time>=106)return last+.128f*sn((time-106)*.42f)*expf(-.125f*(time-106));
   int k=0;while(k<7 && time>strikes[k+1])k++;
   float v=step(strikes[k],strikes[k+1],time);
   return angle(k+.66f*v+.34f*curve(v));
 }
 V crank(float time)const {return hub+xy(angleAt(time))*R+Z*1.535f;}
 void drumhead(V p,float r,float h,Ink shell,int N,int idx=-1){
   const bool small=idx>=0;
   float b=small?.016f:.029f, groove=small?.044f:.065f;
   V q=p-Y*h;
   disc((p+q)*.5f,Y,r,h-.042f,shell,small?60:128);
   for(int s:{0,1}){
     V cap=s?q:p;V inward=s?Y:-Y;
     ring(cap+inward*.012f,X,Z,r-.009f,r+.005f,0,tau,.028f,jet,small?60:128);
     torus(cap-inward*.002f,X,Z,r-.003f,b*.78f,s?brass:cream,small?56:128,7);
     torus(cap+inward*.029f,X,Z,r+.005f,.006f,brass,small?56:128,7);
     disc(cap+inward*(groove+.003f),Y,r+.002f,.009f,s?gold:white,small?56:128);
   }
   if(!small)disc(p+Y*.005f,Y,r-.01f,.014f,Ink(0xeadaba,hide),132);
   else {
     // A concave drum skin is tensioned to its hoop. Each depression is an
     // actual surface, with the contact point shared with the mallet.
     float dent=dentAt(idx,t);
     mesh(52,10,[&](float u,float v){
       return p+xz(tau*u)*(v*(r-.006f))+Y*(.006f-dent*sq(1-v*v));
     },Ink(0xffefcf,hide),true,true);
   }
   for(int j=0;j<N;j++){
     V normal=xz(tau*(j+.5f)/N),d=normal*(r+.012f);
     V a=p+d-Y*.034f,v=q+d+Y*.034f;
     rod(a,v,small?.0055f:.008f,chrome,8);
     for(float k:{.084f,.916f}){
       V w=mix(a,v,k);
       disc(w,Y,small?.012f:.018f,small?.027f:.059f,brass,10);
       rod(w-normal*.026f,w,small?.011f:.018f,jet,8);
     }
     if(!small){
       V end=q+xz(tau*(j+1.f)/N)*(r+.018f)+Y*.058f;
       rod(a-Y*.024f,end,.008f,white,8);
       rod(p+xz(tau*(j+1.5f)/N)*(r+.012f)-Y*.058f,end,.008f,white,8);
     }
   }
   if(!small){
     for(float u:{.76f,.873f})ring(p+Y*.013f,X,Z,r*u,r*u+.009f,0,tau,.0007f,jet,120);
   }
 }
 void set(){
   box({0,-.68f,0},{16,.12f,12},Ink(0xb9ac91,marley));
   box({0,1.6f,-1.95f},{18,7,.10f},Ink(0xf3e5c3,wall));
   for(int s:{-1,1}){
     float x=s>0?3.64f:-2.77f;
     for(int i=0;i<3;i++)rod({x+s*i*.084f,-.62f,-1.33f},{x+s*i*.084f,4.3f,-1.33f},.018f,jet,12);
     box({x+s*1.53f,1.72f,-1.69f},{2.3f,5.01f,.22f},Ink(0x202336,matte));
   }
   drumhead({0,-.012f,0},1.18f,.591f,Ink(0x1646bb,podium),22);
   for(int s:{-1,1}){
     drumhead({s*1.813f,-.156f,-.376f},.591f,.45f,s>0?red:blue,12);
     drumhead({s*2.807f,-.312f,-.712f},.429f,.297f,s>0?blue:red,10);
   }
   for(int i=0;i<5;i++){
     V p=tom[i]+Y*bounceAt(i,t);float h=.218f+.036f*i;
     V foot=tom[i]-Y*tom[i].y+X*(i==1?-.118f:i==3?.126f:i==2?.12f:0);
     disc(foot+Y*.022f,Y,.095f,.02f,rubber);
     disc(foot+Y*.047f,Y,.06f,.033f,brass);
     V post=foot+Y*(p.y-h-.065f);
     rod(foot+Y*.042f,post,.019f,jet,12);
     rod(post,p-Y*(h+.046f),.019f,brass,12);
     ball(post,.021f,jet,16,10);
     rod(p-Y*(h+.057f),p-Y*h,.018f,chrome,12);
     disc(foot+Y*.183f,Y,.033f,.022f,brass,16);
     disc(p-Y*(h+.021f),Y,.065f,.042f,jet,18);
     drumhead(p,radiusTom[i],h,i%2?blue:red,8,i);
   }
   // The axle sits on the drum stage itself. Keep the space behind the
   // player's wrists clear of any straight rods crossing the light.
   for(int s:{-1,1}){
     V base=V(s*.32f,.012f,-.986f);
     rod(base,hub-X*.005f,.024f,jet,16);
     disc(base,Y,.073f,.032f,brass);
   }
 }
 // Spun bell, shallow bow, turned ripples and a rolled edge. These plates
 // pivot about their actual felt bushings and cast their own cutouts.
 void cymbal(Basis b,float radius,int id){
   Ink bronze(0xf3ad2a,alloy),dark(0xaf5e11,alloy);
   auto h=[](float v){return .238f*expf(-sq(v*3.85f))+.124f*(1-v*v)+.011f*cs(v*29.f);};
   mesh(72,30,[&](float u,float v){
     return b.at(radius*v*cs(u*tau),radius*h(v),radius*v*sn(u*tau));
   },bronze,true,true);
   for(float v:{.35f,.74f,.88f,.95f,1.f}){
     torus(b.at(0,h(v)*radius),b.x,b.z,v*radius,v==1?.0042f:.00125f,v==1?brass:dark,64,6);
   }
   disc(b.at(0,.28f*radius),b.y,.026f,.14f*radius,rubber,18);
   disc(b.at(0,.388f*radius),b.y,.027f,.013f,jet,20);
   disc(b.at(0,.432f*radius),b.y,.021f,.014f,id<0?brass:red,20);
   rod(b.at(0,.358f*radius),b.at(0,.525f*radius),.006f,chrome,10);
   rod(b.at(-.017f,.5f*radius),b.at(.017f,.5f*radius),.005f,cream,8);
 }
 void machine(){
   float top=angleAt(t),bottom=origin-.207f,sweep=top-bottom;
   disc(hub,Z,.171f,.117f,jet,58);
   disc(hub+Z*.077f,Z,.094f,.05f,brass,40);
   torus(hub,X,Y,R,.031f,gold,120,10,bottom,pi-bottom);
   torus(hub-Z*.016f,X,Y,R-.052f,.009f,jet,120,8,bottom,pi-bottom);
   torus(hub-Z*.011f,X,Y,R+.044f,.005f,brass,120,8,bottom,pi-bottom);
   for(int j=0;j<17;j++){
     V D=xy(angle(j*.5f));
     rod(hub+D*(R-.055f)-Z*.016f,hub+D*(R+.053f)-Z*.009f,.0067f,chrome,10);
     disc(hub+D*R+Z*.031f,Z,.016f,.017f,j%2?jet:brass,12);
   }
   for(int i=0;i<9;i++){
     V d=xy(angle(i));
     float dt=pos(t-strikes[i]),accent=pos(t-113);
     float strike=expf(-dt*.102f)*sn(.682f*dt);
     float hit=expf(-accent*.129f)*sn(.642f*accent);
     float lift=.207f*expf(-dt*.103f)*sn(.393f*dt)+.087f*hit;
     float pitch=.164f+.066f*sn(i*2.18f)+.303f*ease(0,6,dt)+1.35f*strike+1.053f*hit;
     float roll=.08f*cs(i*1.71f)-.132f*d.x+(i%2?-1:1)*(.875f*strike+.494f*hit);
     Basis b=base(hub+d*(1.369f+lift)+Z*.119f).roll(roll).pitch(pitch);
     V pivot=b.at(0,.057f);
     rod(hub+d*(R+.016f)-Z*.018f,pivot-Z*.125f,.014f,jet,12);
     rod(hub+d*(R+.02f)-Z*.018f,hub+d*1.14f-Z*.018f,.028f,brass,16);
     rod(pivot-Z*.125f,pivot,.015f,chrome,12);
     ball(pivot,.025f,jet,14,8);
     cymbal(b,.208f+.012f*cs(i*pi*.5f),i);
   }
   if(control)return;
   // Each silk fold takes up slack in depth until the latch is fully open.
   const int N=42;
   float pleat=.5f*sqrtf(pos(sq(.092f)-sq(sweep/N)));
   auto panel=[&](int i,float r){
     float a=bottom+sweep*i/N;
     float h=(i%2?1.f:-1.f)*r*pleat;
     return hub+xy(a)*r+Z*(h-.022f+.036f*sn((r-.16f)*4.8f));
   };
   for(int i=0;i<N;i++){
     float a=.155f;
     for(float r:{.25f,.41f,.58f,.73f,.813f,.842f,.858f,.928f}){
       quad(panel(i,a),panel(i,r),panel(i+1,r),panel(i+1,a),
          r==.842f?jet:r==.858f?Ink(0xffb21b,silk):Ink(i%2?0xf12614:0xdf180f,silk));
       if(i%2==0)rod(panel(i,a)+Z*.001f,panel(i,r)+Z*.001f,.0019f,Ink(0x91190d,enamel),6,false);
       a=r;
     }
   }
   for(float a:{bottom,top}){
     V tip=hub+xy(a)*R;
     rod(hub+Z*.039f,tip+Z*.039f,.016f,gold,14);
     disc(tip+Z*.062f,Z,.065f,.044f,jet,28);
     disc(tip+Z*.094f,Z,.048f,.022f,red,26);
     if(a==top){
       V handle=crank(t)-Z*(1.32f*ease(77,84,t));
       rod(tip+Z*.097f,handle-Z*.087f,.012f,brass,12);
       torus(handle-Z*.072f,X,Y,.058f,.011f,jet,32,8);
       disc(handle-Z*.063f,Z,.043f,.027f,cream,26);
     }
   }
 }
 void mask(Basis b){
   // Off-white articulated mask on a black shell. A brass pyramid nose and
   // a stamped carmine mouth survive the nearly profile glance.
   globe(b,{0,0,-.014f},{.151f,.155f,.138f},jet,42,28);
   Basis a=b.shift({0,0,.014f});
   loft(a,{{-.148f,.043f,.041f,.042f},{-.127f,.083f,.069f,.040f},
      {-.076f,.117f,.091f,.033f},{-.024f,.132f,.114f,.021f},{.033f,.134f,.126f,.012f},
      {.084f,.124f,.108f,.012f},{.124f,.093f,.076f,.012f},{.14f,.041f,.04f}},cream,54);
   for(int s:{-1,1}){
     V ear=b.at(.144f*s,.005f,-.008f);
     disc(ear,b.x,.068f,.029f,brass);
     disc(ear+b.x*(s*.018f),b.x,.052f,.021f,red);
     disc(ear+b.x*(s*.031f),b.x,.019f,.012f,jet,18);
     // Black oval glass eyes behind the visor and blushing lacquer cheeks.
     globe(a,{s*.055f,.016f,.121f},{.014f,.021f,.0094f},rubber,24,14);
     globe(a,{s*.052f,.022f,.130f},{.0042f,.0042f,.003f},white,12,9);
     globe(a.yaw(s*.65f).shift({0,-.027f,.131f}),O,{.019f,.019f,.008f},red,16,12);
   }
   V p=a.at(0,.037f,.136f),u=a.at(-.022f,-.032f,.137f),v=a.at(.022f,-.032f,.137f),w=a.at(0,-.029f,.185f);
   tri(p,u,w,brass);tri(p,v,w,brass);tri(u,v,w,jet);
   globe(a,{0,-.083f,.123f},{.0195f,.014f,.008f},red,22,12);
   globe(a,{0,-.084f,.129f},{.012f,.008f,.005f},rubber,18,10);
   // The tenth instrument is the crown of the shako. Its coil is visible
   // only after the player has made quite certain the show is over.
   Basis h=b.shift({0,.097f,-.019f}).roll(-.152f);
   disc(h.at(0,0,.026f),h.y,.175f,.025f,jet,68);
   torus(h.at(0,-.006f,.026f),h.x,h.z,.171f,.005f,brass,56);
   tube(h.at(0,.009f),h.at(0,.149f),.12f,.143f,blue,56);
   for(float k:{.018f,.119f,.142f})disc(h.at(0,k),h.y,.122f+k*.17f,.009f,brass,52);
   for(int i=-1;i<=1;i++){
     V a=h.at(i*.044f,.073f,.124f-i*i*.008f);
     rounded(Basis{a,h.x,h.y,h.z}.yaw(i*.325f).pitch(.16f),{.019f,.073f,.012f},.004f,white,2);
   }
   float time=pos(t-121);
   float e=ease(121,126,t);
   float l=.018f+e*(.396f+.121f*expf(-.126f*time)*sn((time-2.f)*.555f));
   V q=h.at(0,.149f);
   disc(q,h.y,.144f,.016f,jet,48);
   float drop=e*(.897f+.352f*sn((time-3.f)*.624f)*expf(-.112f*time));
   auto centre=[&](float v){V away=h.dir({drop*l*v*v,l*v*(1-.56f*drop*v),0});
      away.z=mix(away.z,(.17f-q.z)*v,ease(121,128,t));
      away.x+=v*e*(.026f+.038f*ease(127,134,t));
      return q+away;};
   auto coil=[&](float v){float a=v*12*pi;return centre(v)+h.roll(-drop*v).dir({.043f*cs(a),0,.043f*sn(a)});};
   trail(coil,[](float){return .0095f;},jet,112,7);
   V tip=centre(1);
   float crash=pos(t-135.f),ring=expf(-crash*.174f)*sn(crash*.857f);
   Basis bell=Basis{tip,h.x,h.y,h.z};
   if(e>=1){
     float cant=-1.274f+.45f*sn(time*.623f)*expf(-time*.117f)+.367f*ring;
     float pitch=.722f+.714f*sn(time*.869f)*expf(-time*.132f)-.421f*pulse(t,131,135,135.01f,139)+.864f*ring+.761f*ease(135,141,t);
     bell=base(tip).roll(cant).pitch(pitch);
   }else {
     float a=ease(121,126,t);
     bell=base(tip).yaw((1-a)*.033f).roll(mix(-.291f,-1.282f,a)).pitch(mix(.147f,.370f,a));
     if(t<=121)bell=Basis{tip,h.x,h.y,h.z};
   }
   disc(tip,bell.y,.054f,.027f,jet,18);
   cymbal(bell,.166f,-1);
   // The surprise asks for one last, very precise, extra stroke.
   float rho=.761f;
   float face=.166f*(.238f*expf(-sq(rho*3.85f))+.124f*(1-rho*rho)+.011f*cs(rho*29.f));
   encore=bell.at(.166f*rho,face+.053f,0);
   ball(bell.at(0,.092f),.031f,red,20,14);
 }
 void jacket(){
   Basis b=torso;
   loft(b,{{-.129f,.102f,.083f},{-.072f,.173f,.119f},{.023f,.184f,.135f},{.152f,.145f,.108f},
       {.194f,.14f,.104f},{.348f,.18f,.139f,.011f},{.427f,.202f,.127f,.012f},
       {.47f,.221f,.112f},{.504f,.135f,.08f},{.521f,.074f,.061f},{.627f,.063f,.061f}},velvet,36);
   for(int i=0;i<4;i++)torus(b.at(0,.5f+i*.021f),b.x,b.z,.152f-.023f*i,.011f,i==0?brass:white,40);
   for(int i=0;i<3;i++){
     V a=b.at(0,.282f+i*.071f,.14f+.014f*(i==1));
     disc(a,b.z,.018f,.024f,brass,18);disc(a+b.z*.015f,b.z,.009f,.006f,cream,14);
   }
   for(int s:{-1,1}){
     V a=b.at(s*.096f,.47f,.086f),u=b.at(s*.056f,.42f,.142f),v=b.at(s*.064f,.336f,.137f),w=b.at(s*.049f,.24f,.105f);
     bow(a,u,v,w,.007f,.005f,brass,18,8);
   }
   disc(b.at(0,.177f),b.y,.16f,.06f,red,44);
   for(int j=0;j<4;j++){
     float y=.145f-.044f*j,r=.17f+j*.016f;
     torus(b.at(0,y),b.x,b.z,r,.0095f,j==1?white:brass,52);
     if(j)tube(b.at(0,y),b.at(0,y+.044f),r-.004f,r-.02f,j==2?blue:jet,50,false);
   }
 }
 // Fists made around the shaft, with four separate curled fingers and
 // an opposing thumb. Grip, stick length and striking surface share one frame.
 void grip(V hand,V wrist,V shaft,int s){
   V up=unit(cross(shaft,X*float(s)));
   if(len2(up)<.5f)up=Z;
   V n=unit((wrist-hand)-shaft*dot(wrist-hand,shaft));
   if(len2(n)<.5f)n=up;
   Basis b={hand,unit(cross(shaft,n)),shaft,n};
   globe(b,{0,-.004f,.032f},{.044f,.053f,.026f},cream,26,15);
   rod(wrist,b.at(0,-.016f,.028f),.031f,cream,18);
   for(int i=0;i<4;i++){
     float y=(i-1.5f)*.021f;
     V p=b.at(s*.027f,y,.027f),q=b.at(s*.034f,y,-.01f),r=b.at(-s*.009f,y,-.024f),u=b.at(-s*.022f,y,.003f);
     wire({p,q,b.at(s*.016f,y,-.025f),r,u},.011f,cream,16,9);ball(u,.011f,cream,10,8);
   }
   bow(b.at(-s*.031f,-.012f,.024f),b.at(-s*.052f,.019f,.013f),b.at(-s*.043f,.034f,-.033f),b.at(s*.006f,.047f,-.028f),.019f,.012f,cream,12,10);
 }
 void arm(int s,V tip,float kick){
   V shoulder=torso.at(.188f*s,.448f,.001f);
   V d=tip-shoulder;
   float freedom=ease(49,61,t);
   V shaft=unit(mix(V(d.x*.85f-s*.15f,d.y*.64f+.56f*kick,pos(d.z)+.116f),
                    V(d.x-s*.098f,d.y+.068f,pos(d.z)*.55f+.074f),freedom));
   // If the tip is far away, align the mallet to its reachable cone.
   float dist=len(d);
   const float u=.32f,v=.294f,palm=.075f,stick=.374f;
   const float maxReach=u+v+palm-.001f;
   if(len(d-shaft*stick)>maxReach){
     V dir=d/dist,side=unit(shaft-dir*dot(shaft,dir));
     float cosA=sat((dist*dist+stick*stick-maxReach*maxReach)/(2*dist*stick));
     shaft=dir*cosA+side*sqrtf(pos(1-cosA*cosA));
   }
   V hand=tip-shaft*stick;
   V e=hinge(shoulder,hand,u,v+palm,unit(V(s*.91f,-.88f,-.272f)));
   V wrist=hand-unit(hand-e)*palm;
   if(std::getenv("POSE"))fprintf(stderr,"%.0f %d %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n",t,s,len(e-shoulder),len(wrist-e),len(hand-shoulder),tip.x,tip.y,tip.z,hand.x,hand.y,hand.z,dot(shaft,unit(hand-e)));
   Basis a=along(shoulder,e,torso.z),b=along(e,wrist,torso.z);
   loft(a,{{-.04f,.012f,.026f},{0,.067f,.061f},{.072f,.068f,.07f},{.164f,.061f,.059f},
       {u-.053f,.043f,.043f},{u,.041f,.040f},{u+.019f,.033f,.033f}},velvet,22);
   loft(b,{{-.019f,.032f,.033f},{0,.046f,.047f},{.066f,.057f,.056f},{.142f,.047f,.046f},
       {v-.035f,.032f,.032f},{v,.03f,.028f}},velvet,22);
   ball(shoulder,.107f,s<0?blue:red,30,18);
   disc(a.at(0,.096f),a.y,.076f,.027f,brass,26);
   ball(e,.047f,jet,18,14);
   for(int i=0;i<5;i++)disc(b.at(0,v-.04f-.021f*i),b.y,.037f+.0033f*i,.011f,i%2?jet:white,24);
   disc(wrist,b.y,.043f,.034f,brass,22);
   grip(hand,wrist,shaft,s);
   rod(hand-shaft*.113f,tip,.011f,brass,14);
   rod(hand-shaft*.105f,hand+shaft*.069f,.014f,rubber,16);
   ball(hand-shaft*.111f,.017f,cream,16,9);
   rod(tip-shaft*.099f,tip,.015f,jet,16);
   disc(tip-shaft*.087f,shaft,.017f,.012f,white,16);
   ball(tip,.053f,red,26,16);
   Basis head=along(tip,tip+shaft);
   torus(tip,head.x,head.z,.0514f,.0033f,white,30,6);
 }
 V endPoint(int s,float &kick){
   int i=s<0?0:1;
   auto mark=[&](int k){
     int j=hits[k].which;
     return impact(j,hits[k].when);
   };
   if(t<hits[i].when){
     float a=step(0,hits[i].when,t);
     kick=1-a*a;
     V p=s<0?V(-.863f,1.694f,.187f):V(.263f,1.711f,.307f);
     return mix(p,mark(i),a*a)+Y*(.107f*sn(pi*a));
   }
   for(;i<8;i+=2)if(t<hits[i+2].when){
     float a=step(hits[i].when,hits[i+2].when,t);
     kick=4*a*(1-a);
     return mix(mark(i),mark(i+2),curve(a))+
       V(s*.077f,(hits[i+2].when-hits[i].when)*.046f,-.056f)*kick;
   }
   float f=hits[i].when;
   kick=ease(f,f+5,t);
   if(s>0){
     if(t<56)return mix(mark(9),crank(56),step(48,56,t))+V(.017f,-.011f,.151f)*sn((t-48)*pi/8);
     if(t<=76)return crank(t);
     if(t>=128.f){
       V p={.639f,1.201f,.427f};
       if(t<=135.f){
         float u=step(128,135,t);
         return mix(p,encore,u*u)+V(.075f,.158f,.07f)*sn(pi*u);
       }
       float u=step(135,143,t);
       return mix(V(.2597f,1.5054f,.1852f),V(.655f,1.283f,.354f),u)
               +V(.151f,.118f,.128f)*sn(pi*u);
     }
     return mix(crank(76),V(q({{76,.705f},{82,.562f},{90,1.024f},{102,.865f},{110,.494f},{118,.748f},{123,.629f},{132,.639f},{142,.589f}}),
         q({{76,1.736f},{82,1.954f},{90,1.288f},{102,1.174f},{110,1.576f},{118,1.309f},{123,.988f},{131,1.264f},{138,1.137f},{143,1.212f}}),
         q({{76,.315f},{84,.424f},{103,.261f},{116,.457f},{143,.41f}})),ease(76,81,t));
   }
   return mix(mark(8),V(q({{45,.388f},{56,-.54f},{69,-.799f},{83,-.929f},{95,-.648f},{106,-1.052f},{114,-.423f},{123,-.868f},{132,-1.01f},{139,-1.016f}}),
       q({{45,.898f},{52,1.414f},{61,1.591f},{72,1.419f},{84,1.432f},{95,1.795f},{106,1.365f},{114,1.374f},{123,1.467f},{131,1.581f},{139,1.598f}}),
       q({{45,.456f},{53,.627f},{72,.247f},{98,.428f},{106,.261f},{126,.429f},{143,.365f}})),
       ease(45,49,t))+Y*(.115f*pulse(t,45,47,47.2f,50));
 }
 void play(){
   float hit=0;
   for(Hit h:hits) if(t-h.when<6)hit+=pulse(t,h.when-3,h.when+1,h.when+1.2f,h.when+5);
   float shift=q({{0,-.062f},{11,-.181f},{21,-.177f},{30,-.085f},{40,.081f},{49,.159f},{56,.134f},
         {69,.086f},{79,-.055f},{88,-.111f},{104,-.159f},{113,-.022f},{125,-.132f},{143,-.19f}});
   float height=q({{0,.914f},{12,.864f},{19,.914f},{32,.878f},{48,.803f},{52,.854f},{55,.791f},
         {72,.924f},{81,.882f},{88,.805f},{99,.937f},{107,.786f},{114,.878f},{117,.891f},
         {124,.692f},{129,.788f},{135,.756f},{138,.706f},{143,.768f}})-.032f*hit;
   float yaw=q({{0,-.57f},{11,-.552f},{22,-.71f},{35,.132f},{48,.857f},{56,.676f},{75,.338f},{84,.08f},
         {98,-.472f},{106,-.627f},{117,.109f},{143,.058f}});
   float lean=q({{0,.05f},{8,.286f},{16,.08f},{22,.279f},{33,.13f},{39,-.076f},{48,-.385f},{56,-.207f},
         {67,-.121f},{79,.162f},{87,-.045f},{97,.106f},{106,.332f},{113,-.147f},{123,.014f},{132,.168f},{143,.108f}});
   float pitch=q({{0,.051f},{8,.214f},{22,.17f},{32,.275f},{41,.31f},{48,.239f},{56,.066f},{72,-.072f},
         {86,.024f},{105,.047f},{113,-.099f},{121,-.012f},{124,.092f},{130,-.083f},{143,.033f}});
   hip={shift,height,-.128f};
   V ankles[2];
   for(int side:{-1,1}){
     float rise=side<0?q({{0,.07f},{15,.003f},{36,.018f},{47,.812f},{74,1.098f},{84,.069f},{109,.017f},{116,.513f},{125,.03f},{138,.064f}}):
       q({{0,.081f},{12,.706f},{27,.443f},{39,.014f},{54,.009f},{74,.85f},{89,.045f},{104,.749f},{117,.177f},{124,.013f},{140,.204f}});
     float lower=.003f;
     V toe={side*.344f,lower,.058f};
     V ankle=foot(toe,unit(V(side*.386f,0,.923f)),rise);
     ankles[side>0]=ankle;
     V root=hip+V(.084f*side,-.023f,0);
     float dy=root.y-ankle.y;
     hip.y-=pos(dy-sqrtf(pos(sq(.906f)-len2(root-ankle-Y*dy))));
   }
   for(int side:{-1,1})leg(hip+V(.084f*side,-.023f,0),ankles[side>0],V(.49f*side,0,1),side<0);
   torso=base(hip).yaw(yaw).roll(lean).pitch(pitch);
   jacket();
   // Eyes lead the crank round, the ribs follow. A little held breath
   // before the last, plainly unplanned reply from the hat.
   float gaze=q({{0,-.555f},{8,-.44f},{17,-.736f},{26,-.235f},{33,.227f},{42,.843f},{56,1.163f},{65,.77f},
      {76,.307f},{85,-.19f},{97,-.852f},{106,-1.091f},{111,-.726f},{117,.027f},{123,.033f},{133,.639f},{143,.644f}});
   float nod=q({{0,.182f},{8,.504f},{17,.327f},{28,.486f},{43,.583f},{49,.28f},{55,.324f},{66,-.191f},{78,-.582f},{85,-.567f},
      {95,-.104f},{106,.31f},{118,-.023f},{122,.112f},{124,.289f},{132,-.267f},{143,-.236f}})+hit*.056f;
   V neck=torso.at(0,.705f,.019f);
   Basis head=base(neck).yaw(gaze).roll(lean*.53f+q({{0,.084f},{50,0},{83,-.185f},{105,.082f},{118,-.03f},{123,-.213f},{127,-.597f},{133,-.481f},{142,-.666f}})).pitch(nod);
   mask(head);
   for(int s:{-1,1}){
     float kick=0;
     V tip=endPoint(s,kick);
     arm(s,tip,kick);
   }
 }
 Stage(float frame):t(frame){
   set();machine();play();
   // Track the descending roll closely before opening the house on the
   // larger half-circle. The counterweight in the composition is a shadow.
   float out=ease(28,72,t);
   float theta=-.51f+.59f*ease(1,80,t)+.031f*ease(78,143,t);
   V aim={q({{0,-.26f},{18,-.227f},{36,.035f},{57,.396f},{70,.474f},{109,.442f},{143,.451f}}),
       q({{0,1.254f},{21,1.212f},{48,1.039f},{68,1.15f},{108,1.127f},{141,1.106f}}),
       mix(.19f,-.11f,out)};
   float close=ease(110,139,t);
   aim=mix(aim,V(.129f,1.415f,-.28f),close);
   float dist=mix(3.39f,6.255f,out)-close*1.515f;
   V eye=aim+V(sn(theta)*dist,mix(1.081f,.419f,out),cs(theta)*dist);
   if(const char* p=std::getenv("ANGLE"))eye=aim+V(sn(atof(p))*dist,1.305f,cs(atof(p))*dist);
   cam.look(eye,aim,mix(45.8f,47.4f,out)+pulse(t,38,49,54,65)*2.7f);
   sun={unit(V(-1.178f,.277f,1)),{.39f,1,-.46f},7.f,2360,.0025f};
   aoSize=.061f;
 }
 #include "varnish.inc"
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,w<600?1:2,*this);
   f.halo(.23f,.789f,.0072f);grain(f,.016f,.169f,.013f);return f;
 }
};
}
