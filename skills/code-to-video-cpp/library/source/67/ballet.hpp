// Equilibrium, one actor. Dimensions in metres. Vitreous mask, ribbed lacquer and tensioned silk.
#pragma once
#include "forms.hpp"
namespace Ballet {
enum {flock, satin, paint, gilt, ivory, silk, marley, wall, enamel, steel, podium, matte};
const Ink velvet(0x171826,flock),shoe(0x1c1a22,satin),rubber(0x121321,matte),cream(0xffefcf,ivory),brass(0xf4b41d,gilt),
  red(0xf12a1b,enamel),gold(0xffcb03,paint),blue(0x164cbf,paint),chrome(0x9297a6,steel),white(0xf3eacf,paint),jet(0x191a25,enamel);
struct Stage:Atelier{
 size_t firstFace,lastFace,rotorStart;float t;V toe,freeToe,hip,axle,hand;
 Basis torso,rotor;
 void set(){
  // Three risers on one blue lift. The wings and painted backcloth receive the same profile key.
  box({0,-.08f,0},{16,.16f,12},Ink(0xb9ac91,marley));
  box({0,1.9f,-1.63f},{18,7,.10f},Ink(0xf3e5c3,wall));
  for(int i=0;i<3;i++){
    float x=-.858f-.564f*i-(i?.465f:0.f),top=.42f+.315f*i,depth=1.08f+.09f*i;
    Basis f=base({x-1.6f,top*.5f,-.13f});
    rounded(f,{3.2f,top,depth},.007f,Ink(i==0?0x174ed1:0x1644b8,podium),2);
    box(f,{0,top*.5f-.029f,depth*.5f+.002f},{3.2f,.012f,.003f},Ink(0x132752));
    box(f,{0,top*.5f-.008f,depth*.5f+.002f},{3.2f,.004f,.003f},blue);
  }
  for(int i=0;i<3;i++)box({-1.76f-.19f*i,1.84f,-.82f},{.042f,4.1f,.06f},rubber);
  disc({-1.73f,1.57f,-.932f},Z,.37f,.075f,red,80);
  disc({-1.73f,1.57f,-.87f},Z,.034f,.086f,jet,24);
  for(int i=0;i<2;i++){
    float x=2.39f+.12f*i;
    rod({x,0,-1.21f},{x,3.55f,-1.21f},.016f,rubber,16);
  }
  box({3.32f,1.6f,-1.4f},{1.35f,4.2f,.14f},Ink(0x1d202e));
  // Concentric inlaid brass and black marley strips around the toe mark.
  for(int i=0;i<2;i++)ring({.15f,.0005f,0},X,Z,1.30f+i*.075f,1.319f+i*.075f,0,tau,.0004f,i?brass:jet,180);
 }
 void mask(Basis b){
  // A two-part shell with a raised ridge down the ivory half and a brass sight slit.
  globe(b,{0,0,-.014f},{.138f,.151f,.132f},jet,44,28);
  Basis a=b.shift({0,0,.020f});
  loft(a,{{-.14f,.034f,.026f,.040f},{-.127f,.071f,.049f,.040f},{-.078f,.099f,.084f,.033f},{-.037f,.118f,.109f,.020f},{.012f,.127f,.121f,.012f},{.066f,.122f,.108f,.012f},{.11f,.093f,.076f,.012f},{.135f,.048f,.041f,.01f},{.145f,.006f,.01f}},cream,46);
  for(int s:{-1,1}){
   disc(b.at(s*.137f,.003f,-.005f),b.x,.057f,.033f,brass);
   disc(b.at(s*.157f,.003f,-.005f),b.x,.046f,.014f,red);
   disc(b.at(s*.165f,.003f,-.005f),b.x,.012f,.006f,jet,18);
   // Narrow black glass eye set on a rising diagonal.
   globe(a.roll(s*.09f),{s*.049f,.010f,.110f},{.031f,.011f,.0115f},jet,22,12);
   globe(a,{s*.048f,.016f,.120f},{.004f,.004f,.003f},cream,10,8);
  }
  V p=a.at(0,.041f,.128f),q=a.at(-.019f,-.038f,.126f),r=a.at(.019f,-.038f,.126f),d=a.at(0,-.031f,.166f);
  tri(p,q,d,brass);tri(p,r,d,brass);tri(q,r,d,jet);
  globe(a,{0,-.079f,.115f},{.020f,.008f,.006f},red,20,10);
  // A tipped black saucer and off-axis pompon.
  Basis h=b.shift({-.014f,.110f,-.024f}).roll(.29f);
  disc(h.p,h.y,.162f,.027f,jet,64);
  torus(h.p,h.x,h.z,.158f,.005f,brass,62);
  globe(h,{-.045f,.041f,-.018f},{.087f,.09f,.087f},red,32,20);
  disc(h.at(.059f,.029f,0),h.y,.024f,.046f,jet,20);
 }
 void danceHand(V wrist,V end,V up,float fold,bool grasp){
  Basis b=along(wrist,end,up);float h=len(end-wrist);
  loft(b,{{-.009f,.023f,.019f},{.009f,.026f,.017f},{h*.66f,.037f,.020f},{h,.031f,.015f}},cream,16);
  for(int i=0;i<4;i++){
   float k=(i-1.5f)/1.5f,l=.071f-.016f*(i==0)-.008f*(i==3);
   V p=b.at(k*.0265f,h,.003f),q=p+b.y*(l*.5f)+b.x*(k*.012f*(1-fold))+b.z*(fold*l*.25f);
   V r=q+b.y*(l*(.5f-.42f*fold))+b.z*(l*(.56f*fold-.09f))+b.x*k*.012f*(1-fold);
   if(grasp)r+=b.z*.013f-b.y*.009f;
   bow(p-b.y*.011f,q*1.55f-p*.55f,q,r,.0093f,.0061f,cream,6,7);ball(r,.0064f,cream,7,5);
  }
  V p=b.at(-.021f,.021f,.002f);bow(p,p-b.x*.023f+b.y*.008f,p+b.y*.033f-b.x*.027f,p+b.y*.048f-b.x*.012f+b.z*(.011f+.026f*fold),.014f,.008f,cream,6,8);
  disc(wrist,b.y,.034f,.025f,brass,20);
 }
 void arm(V shoulder,V wrist,V bend,V fingers,V up,bool grip){
  V e=hinge(shoulder,wrist,.31f,.294f,bend);
  Basis a=along(shoulder,e,torso.z),b=along(e,wrist,torso.z);float h=len(e-shoulder),l=len(wrist-e);
  loft(a,{{-.042f,.020f,.026f},{0,.058f,.059f},{.07f,.062f,.063f},{.145f,.054f,.056f},{h-.061f,.041f,.042f},{h,.04f,.039f},{h+.02f,.032f,.032f}},velvet,18);
  loft(b,{{-.024f,.031f,.032f},{0,.04f,.041f},{.057f,.048f,.049f},{.129f,.044f,.039f},{l-.026f,.026f,.025f},{l,.025f,.024f}},velvet,18);
  ball(e,.044f,jet,18,10);
  if(grip){ball(shoulder,.088f,red,26,18);disc(a.at(0,.096f),a.y,.068f,.023f,jet);}
  else {ball(shoulder,.106f,blue,28,18);disc(a.at(0,.113f),a.y,.074f,.031f,brass);}
  for(int i=0;i<(grip?3:5);i++)disc(b.at(0,l-.041f-.023f*i),b.y,(.031f+.0037f*i),.010f,i%2?jet:white,22);
  danceHand(wrist,fingers,up,grip?1.f:cue(t,{{0,.14f},{16,.59f},{29,.01f},{45,.2f},{64,.62f},{87,.0f},{140,.10f}}),grip);
 }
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
 void drum(Basis b){
  // Sculpted ribcage under concentric collar and graduated hoop corset.
  loft(b,{{-.111f,.077f,.066f},{-.069f,.145f,.102f},{.014f,.170f,.123f},{.082f,.145f,.103f},{.167f,.106f,.086f},{.234f,.118f,.091f},{.36f,.151f,.108f,.018f},{.405f,.169f,.102f,.020f},{.468f,.179f,.081f},{.507f,.103f,.062f},{.525f,.061f,.057f},{.612f,.052f,.049f}},velvet,36);
  for(int i=0;i<4;i++)torus(b.at(0,.485f+i*.022f,0),b.x,b.z,.148f-.020f*i,.011f,i==0?brass:white,40);
  if(control){
   mesh(80,20,[&](float u,float v){float a=u*tau,r=.113f+v*(.262f+.026f*sn(12*a+t*.12f));return b.at(r*cs(a),.163f-.42f*v+.017f*sn(6*a),r*sn(a));},Ink(0xd72514,silk),true,true);
   torus(b.at(0,.138f),b.x,b.z,.124f,.017f,brass);return;
  }
  for(int i=0;i<6;i++){
   float y=.191f-.045f*i,r=.119f+i*.031f;
   torus(b.at(0,y),b.x,b.z,r,.0125f,i==0||i==5?brass:i==3?white:jet,62);
   if(i)tube(b.at(0,y),b.at(0,y+.045f),r-.004f,r-.035f,i==4?blue:rubber,60,false);
  }
  disc(b.at(0,.215f),b.y,.126f,.027f,red,36);
 }
 void sunwheel(float top,float sweep){
   // A front crank on the leading spoke hauls the pleated hem round its circular track.
   Basis w=rotor;V c=w.p,z=w.z;
   const float R=.819f;auto radial=[&](float a){return w.x*cs(a)+w.y*sn(a);};
   torus(c,w.x,w.y,R,.034f,gold,144,14);
   torus(c-z*.015f,w.x,w.y,R-.056f,.0075f,jet,144,8);
   torus(c+z*.004f,w.x,w.y,R+.052f,.006f,brass,144,8);
   for(int i=0;i<12;i++){
     V d=radial(top+i*tau/12);
     rod(c+d*(R-.055f)-z*.015f,c+d*(R+.05f),.007f,chrome,8);
     rod(c+d*R-z*.038f,c+d*R+z*.039f,.012f,i%3==0?brass:jet,12);
   }
   V spindle=c+w.z*.003f;
   rod(spindle-z*.046f,hip,.047f,chrome,18);
   disc(spindle,z,.164f,.056f,jet,44);
   for(float a:{top,top-sweep,top+pi}){
    V d=radial(a);rod(c+d*.067f+z*.023f,c+d*(R-.012f)+z*.023f,a==top+pi?.010f:.014f,a==top+pi?jet:gold,12);
   }
   disc(c+radial(top-sweep)*.754f+z*.042f,z,.051f,.03f,brass);
   disc(c+radial(top-sweep)*.754f+z*.061f,z,.032f,.022f,jet);
   disc(c+radial(top-sweep)*.754f+z*.073f,z,.010f,.012f,cream);
   V handle=c+radial(top)*.824f;
   rod(handle,hand+z*.013f,.012f,brass,12);
   disc(handle+z*.028f,z,.054f,.022f,red);
   disc(hand+z*.025f,z,.019f,.020f,jet,18);
   const int N=42;
   // Equal lengths between alternate mounting lugs determine the out of plane displacement.
   float pleat=.5f*sqrtf(pos(sq(.088f)-sq(sweep/N)));
   auto panel=[&](int i,float r){
     float a=top-sweep*i/N;
     float h=(i%2?1.f:-1.f)*r*pleat;
     return c+radial(a)*r+z*(h-.019f+.035f*sn((r-.127f)*5.f));
   };
   for(int j=0;j<N;j++){
     float s=.13f;
     for(int k=0;k<10;k++){
       float r=k<7?.13f+.077f*(k+1):k==7?.689f:k==8?.711f:.756f;
       quad(panel(j,s),panel(j,r),panel(j+1,r),panel(j+1,s),
         k==7?jet:k==8?Ink(0xffb21b,silk):Ink(j%2?0xf12614:0xdf180f,silk));
       if(j%2==0)rod(panel(j,s)+z*.001f,panel(j,r)+z*.001f,.0016f,Ink(0x951a0e,enamel),5,false);
       s=r;
     }
   }
 }
 void perform(){
  auto q=[&](Pts p){return cue(t,p);};
  float take=step(20,37,t),flight=take*(1-take);
  float lift=ease(9,21,t);
  float x=-1.148f+.179f*lift+.942f*take+.087f*ease(37,46,t)-.157f*ease(46,68,t)+.087f*ease(65,84,t)+.040f*sn((t-85)*.13f)*expf(-pos(t-85)*.04f)*ease(83,93,t);
  float y=t<20?q({{0,1.383f},{6,1.406f},{15,1.212f},{20,1.462f}}):
   t<37?mix(1.462f,1.036f,take)+.89f*flight:q({{37,1.036f},{43,.802f},{55,.957f},{70,1.022f},{83,.916f},{100,1.068f},{111,.989f},{124,1.062f},{143,1.053f}});
  float yaw=q({{0,1.037f},{16,1.255f},{24,1.245f},{48,-.53f},{67,-.278f},{89,.324f},{106,-.192f},{128,.04f},{143,.116f}});
  float lean=q({{0,.14f},{8,.28f},{18,-.17f},{27,.116f},{45,-.585f},{62,.14f},{75,.489f},{87,.11f},{102,-.185f},{116,.252f},{134,.34f},{143,.31f}});
  float pitch=q({{0,-.082f},{16,.19f},{26,-.15f},{43,.269f},{63,-.131f},{79,-.03f},{92,.15f},{118,-.091f},{143,-.08f}});
  hip={x,y,-.023f+.186f*take+.117f*flight};
  // The right toe owns the floor mark while the ankle rises onto pointe.
  toe=mix(V(-.905f,.42f,.084f),V(.198f,0,.259f),take)+Y*(.94f*flight);
  V F=unit(mix(V(.813f,0,.582f),V(.62f,0,.79f),take));
  float rise=q({{0,.007f},{15,.007f},{20,.959f},{27,1.189f},{37,.89f},{42,.003f},{52,.03f},{68,.547f},{84,.165f},{98,1.193f},{109,.398f},{123,1.116f},{143,1.122f}});
  V ankle=foot(toe,F,rise);
  Basis belt=base(hip).yaw(yaw*.57f).roll(lean*.32f);
  V planted=belt.at(.084f,-.012f,0);
  float dy=planted.y-ankle.y,slack=pos(dy-sqrtf(pos(.906f*.906f-len2(planted-ankle-Y*dy))));
  hip.y-=slack;planted.y-=slack;belt.p=hip;
  leg(planted,ankle,unit(F+X*.21f),false);
  V freeRoot=belt.at(-.087f,-.013f,0);
  float liftLeg=q({{0,0},{13,0},{25,.683f},{32,.891f},{46,.398f},{60,.732f},{73,1.28f},{86,.275f},{94,.45f},{114,1.261f},{129,1.759f},{143,1.718f}});
  float reach=q({{0,.858f},{16,.707f},{27,.887f},{43,.784f},{56,.698f},{73,.866f},{90,.478f},{99,.476f},{122,.899f},{143,.901f}});
  float fold=q({{0,.02f},{16,.122f},{27,1.022f},{46,.581f},{73,.847f},{89,1.357f},{123,1.351f},{143,1.363f}});
  V fdir=unit(V(-.91f,0,.404f));float ang=fold-(liftLeg-.72f)*.82f*ease(12,24,t);
  V toeToAnkle=-fdir*(.169f*cs(ang)-.06f*sn(ang))+Y*(.169f*sn(ang)+.06f*cs(ang));
  V freeAim=freeRoot+(fdir*sn(liftLeg)-Y*cs(liftLeg))*reach;
  float out=ease(13,24,t);
  freeToe=mix(V(-1.259f,.42f,.089f),freeAim-toeToAnkle,out);
  freeToe.y=max(freeToe.y,.096f+.347f*ease(42,33,t)+.072f*pulse(t,33,36,37,41))*(out)+freeToe.y*(1-out);
  freeToe.y+=.12f*pulse(t,56,64,66,73)+.17f*pulse(t,72,77,79,85);
  V loose=foot(freeToe,fdir,ang);
  leg(freeRoot,loose,unit(V(-.47f,.37f,1)),true);
  torso=base(hip).yaw(yaw).roll(lean).pitch(pitch);
  drum(torso);
  float look=q({{0,.062f},{12,-.192f},{22,-.493f},{40,.231f},{49,.598f},{68,.91f},{80,.28f},{94,-.617f},{111,-.333f},{132,.435f},{143,.55f}});
  float nod=q({{0,.087f},{11,.234f},{26,-.21f},{41,.401f},{51,.325f},{68,-.238f},{83,.099f},{94,.13f},{112,-.064f},{135,-.217f},{143,-.19f}});
  Basis head=torso.shift({0,.702f,.022f}).roll(-lean*.63f).yaw(look).pitch(nod);
  mask(head);
  // Free arm arrests the turn. The working arm pulls a crank on the brass rim.
  float elev=q({{0,.53f},{12,.927f},{21,.074f},{32,.77f},{48,.53f},{63,-.711f},{75,-.068f},{91,.93f},{103,.864f},{116,.28f},{131,.339f},{143,.286f}});
  float open=q({{0,.545f},{13,.431f},{25,.563f},{43,.603f},{60,.497f},{75,.591f},{90,.438f},{116,.588f},{143,.601f}});
  V ls=torso.at(-.173f,.458f),rs=torso.at(.173f,.458f);
  V ldir=unit(torso.dir({-cs(elev),sn(elev),.121f+.173f*sn(t*.1f)}));
  V lw=ls+ldir*open;
  V lf=lw+unit(ldir+torso.y*q({{0,-.48f},{17,.23f},{31,-.18f},{48,.29f},{70,-.61f},{89,.24f},{112,-.721f},{138,.549f}}))*.066f;
  arm(ls,lw,-torso.y+torso.z*.47f-torso.x*.27f,lf,torso.z,false);
  float sweep=q({{0,.31f},{15,.14f},{32,.585f},{45,.261f},{79,3.166f},{93,2.571f},{115,3.207f},{128,3.031f},{143,3.101f}});
  float lag=.28f*sn((t-31.f)*.125f)*ease(14,31,t)*expf(-pos(t-36.f)*.029f);
  float top=lean+q({{0,.519f},{15,.441f},{26,.871f},{43,.441f},{72,1.204f},{86,.736f},{100,.881f},{121,1.191f},{143,1.152f}});
  float swivel=yaw+lag;
  axle=hip-base(O).yaw(swivel).z*.283f+Y*max(.033f,(.898f+.424f*ease(39,30,t))-hip.y);
  rotor=base(axle).yaw(swivel).pitch(lag*.343f);
  V radial=rotor.dir(xy(top));
  hand=axle+radial*.824f+rotor.z*.261f;
  V wrist=hand-unit(hand-rs)*.066f-rotor.z*.022f;
  rotorStart=tris.size();if(!control)sunwheel(top,sweep);
  lastFace=tris.size();arm(rs,wrist,-torso.y+torso.z*.814f+torso.x*.312f,hand-rotor.z*.025f,-rotor.z,true);
  if(std::getenv("POSE"))fprintf(stderr,"%g %.5f %.5f %.5f %.5f %.5f %.5f\n",t,len(wrist-rs),len(freeRoot-loose),len(planted-ankle),hip.y,freeToe.x,freeToe.y);
 }
 Stage(float frame):t(frame){
  set();firstFace=tris.size();perform();
  float a=ease(0,119,t),b=ease(17,67,t);
  float theta=.437f-.545f*a;
  V aim={-.883f+1.132f*ease(12,58,t),1.286f-.294f*ease(24,49,t)+.098f*pulse(t,14,27,31,43)+.061f*pulse(t,81,98,102,117),-.15f};
  float dist=4.934f-.182f*b;
  V eye=aim+V(sn(theta)*dist,-.386f+.543f*b,cs(theta)*dist);
  cam.look(eye,aim,50.9f+4.55f*pulse(t,14,30,38,57)+.3f*sn(t*.029f)-1.4f*b+3.8f*pulse(t,81,98,102,117));
  sun={unit(V(-.769f,.316f,1)),{0,1,-.35f},5.87f,2100,.0024f};aoSize=.061f;
 }
 V surface(const Pixel&a,const Raster&r)const{
   V P=a.p,n=a.n,c=a.ink.color,v=-a.ray;
   int m=a.ink.mat;
   float shadow=a.l;V l=sun.dir;
   float diff=pos(a.nd)*shadow,up=.5f+.5f*n.y;
   float edge=pow4(1.f-a.nv);
   V h=unit(l+v);
   float gloss=pos(dot(n,h)),rim=pos(dot(n,V(.74f,.55f,-.38f)));
   if(m==wall||m==marley){
     // A small penumbra at the throw of the theatrical profile.
     float width=m==wall?.004f:.0024f;
     float d0=2.f/r.smul;
     float pass=r.shadow(P+n*d0+r.light.x*width)+r.shadow(P+n*d0-r.light.x*width)+r.shadow(P+n*d0+r.light.y*width)+r.shadow(P+n*d0-r.light.y*width);
     diff=pos(a.nd)*(.28f*shadow+.18f*pass);
     // Tungsten profile projecting a precise field stop across the painted cyclorama and boards.
     float u=P.x-.365f,w=(m==wall?P.y-.985f:-.985f-(P.z+1.58f)*.586f);
     float d=sq(u)+sq(w),pool=ease(3.125f,2.975f,d);
     if(m==marley)pool=ease(4.7f,1.72f,sq(P.x)+sq(P.z+.29f))*.86f;
     float light=.143f+.780f*pool+.143f*ease(5.f,.15f,d);
     float stain=.014f*noise(P.x*34.f,(P.y+P.z)*31.f)+.007f*noise(P.x*9.f,(P.y+P.z)*7.f);
     if(m==marley){
      stain+=noise(P.x*8.f,P.z*125.f)*.026f-.057f*ease(.020f,0.f,fabsf(fract(P.z*5.79f)-.5f));
      stain-=.221f*gauss((P.x+.858f)*11)*gauss(P.z*2.3f);
     }
     V base=V(.25f,.273f,.312f)*(.561f+.439f*pool);
     V lit=base+c*(diff*(m==wall?.896f:2.06f)*light+stain);
     if(m==marley)lit+=V(.23f,.192f,.167f)*edge;
     return lit*(1.f-.313f*a.ao);
   }
   V lit=c*(V(.227f,.258f,.328f)+V(.202f,.209f,.217f)*up+V(.779f,.709f,.598f)*diff);
   lit+=c*V(.267f,.232f,.172f)*pos(-n.y);
   float shine=m==gilt?.76f:m==enamel?.63f:m==steel?.98f:m==flock?.137f:m==silk?.156f:.28f;
   float key=pow32(gloss)*(.31f+.93f*pow64(gloss))*shadow;
   V reflected=reflect(a.ray,n);
   float strip=gauss((reflected.x-.682f)*9.f)*ease(-.5f,.4f,reflected.y)*ease(.24f,.72f,reflected.z);
   V spec=m==gilt?V(1.f,.852f,.493f):V(1.f,.958f,.872f);
   lit+=spec*(key+strip*.628f+edge*.231f)*shine;
   if(m==flock||m==satin)lit+=V(.268f,.285f,.321f)*(pow4(rim)*.98f+pow8(1.f-a.nv)*.423f);
   if(m==flock||m==satin)lit+=V(.093f,.047f,.032f)*pow4(pos(dot(n,V(-.65f,.38f,-.653f))));
   if(m==silk)lit+=V(.193f,.042f,.018f)*(.67f+.33f*edge);
   if(m==steel||m==gilt)lit+=spec*(.491f*gauss((reflected.y-.3f)*11.f)+.29f*gauss((reflected.y+.47f)*7.f));
   if(m==podium)lit+=V(.016f,.039f,.125f)*(1.f+noise(P.x*84.f,P.y*81.f)*.185f);
   return lit*(1.f-a.ao*.39f);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.23f,.789f,.0072f);grain(f,.017f,.169f,.013f);return f;
 }
};
}
