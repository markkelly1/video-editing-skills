#pragma once
#include "vapour.hpp"
namespace D{
using namespace Anatomy;
enum Mat {ENAMEL=1,STEEL,IRON,BAKELITE,BROTH,VEG,JERSEY,JAMB,SATIN,VANE,COVER,CONCRETE,WOOD,INDICATOR=30,SKYLIGHT,TOP};
const Ink red(0xdc3612,ENAMEL),black(0x10191e,BAKELITE),steel(0xc5d1da,STEEL),titanium(0xb7bdbf,SATIN),
bronze(0xf29b56,STEEL),grille(0x35414d,VANE),jet(0x13181d,IRON),housing(0x1b1f23,COVER),rail(0x251c16,JAMB);
struct Kitchen:Actor{
 void set(){
   // The long soft boxes reflect in the glass at the same grazing angle
   // as the pot. The dark slots between wall panels pick up their edges.
   for(int i=-11;i<=10;i++){
    Basis b{{i*1.243f,.007f,-9.542f}};
    box(b,{0,2.47f,0},{1.226f,4.941f,.11f},i%5?Ink(0x393b3d,CONCRETE):Ink(0x675346,WOOD));
    box(b,{-.596f,2.368f,.062f},{.009f,4.72f,.018f},titanium);
    box(b,{0,.089f,.041f},{1.223f,.178f,.091f},rail);
   }
   for(int i:{-1,1}){
     box(V(5.49f*i,1.86f,-1.383f),V(.403f,3.72f,11.37f),Ink(0x333037,WOOD));

   }
 }
 void overhead(){
   for(int i=0;i<3;i++){
    V p={-2.436f+i*2.48f,2.362f,-6.093f};
    box(p,V(.548f,.043f,5.731f),Ink(0xd3e3ef,SKYLIGHT));
    box(p+X*.373f,V(.033f,.043f,5.29f),Ink(0xebbd94,SKYLIGHT));
   }
 }
 void saucepan(Basis b,float f){
   turn(b,{{.001f,.003f},{.518f,.003f},{.579f,.008f},{.628f,.021f},{.669f,.052f},{.697f,.092f},{.715f,.149f},{.727f,.236f},{.743f,.548f},{.746f,.606f},{.759f,.643f},{.766f,.656f},{.764f,.666f},{.745f,.672f},{.722f,.669f},{.709f,.651f}},red,144);
   turn(b,{{.712f,.654f},{.705f,.639f},{.67f,.209f},{.586f,.141f},{.004f,.14f}},Ink(0x26201c,IRON),128);
   turn(b,{{.521f,.002f},{.581f,.001f},{.619f,.006f},{.632f,.014f},{.637f,.029f}},steel,126);
   hoop(b.at(0,.669f),b.x,b.z,.744f,.019f,steel,148,10);
   hoop(b.at(0,.641f),b.x,b.z,.762f,.009f,bronze,137,8);
   // A wide lacquer handle on the left, integral bent wire helper on the right.
   rounded(b,{-.786f,.484f,0},{.231f,.228f,.324f},.061f,steel,5);
   for(int j:{-1,1}){
    V a=b.at(-.731f,.468f,.112f*j);
    rod(a,a+b.z*j*.058f,.047f,bronze,22);
   }
   rounded(b,{ -1.309f,.486f,0},{1.004f,.202f,.247f},.091f,black,6);
   rounded(b,{-1.79f,.485f,0},{.14f,.182f,.244f},.067f,titanium,5);
   for(int i=0;i<8;i++)hoop(b.at(-.946f-.099f*i,.49f),b.z,b.y*.804f,.126f,.005f,jet,28,6);
   for(int j:{-1,1}){
    V a=b.at(.684f,.391f,.181f*j),k=b.at(1.064f,.138f,.142f*j);
    rod(a-b.x*.05f,a+b.x*.118f,.075f,steel,19);
    wire(39,12,[&](float t){return bez(a+b.x*.079f,b.at(.947f,.403f,.213f*j),b.at(1.034f,.139f,.216f*j),k,t);},.039f,steel);
    bulb(b,{.769f,.39f,.181f*j},V(.053f),bronze,19,12);
   }
   rod(b.at(1.064f,.138f,-.144f),b.at(1.064f,.138f,.144f),.04f,steel,22);
   for(int j:{-1,1})bulb(b,{1.064f,.138f,j*.145f},V(.04f),steel);
   rod(b.at(1.064f,.138f,-.087f),b.at(1.064f,.138f,.087f),.046f,black,24);
   // A shallow slosh and the smallest bubbles remain visible through the plume.
   float swing=.036f*sinf(.231f*f)*expf(-.077f*max(0.f,f-43));
   Basis liquid=b.shift(V(0,.597f)).roll(swing);
   rod(liquid.at(0,-.129f),liquid.at(),.703f,Ink(0xb8430f,BROTH),92);
   for(int j=0;j<5;j++){
     Basis basil=liquid.shift(xz(j*1.173f+.004f*f)*(.263f+.151f*sinf(j*4.71f))).yaw(1.031f*j);
     for(int k=-1;k<=1;k++){
      Basis leaf=basil.yaw(k*1.226f+.131f*sinf(.184f*f));
      grid(11,19,[&](float u,float v){
       float w=sinf(v*pi),x=2*u-1;
       return leaf.at(.061f*x*w,.023f+.018f*sinf(4*v)+.024f*x*x*w,.223f*v);
      },Ink(k==0?0x79b139:0x3b8b28,VEG));
      wire(18,4,[&](float u){return leaf.at(0,.025f+.018f*sinf(4*u),.21f*u);},.0038f,Ink(0xded65a,VEG));
     }
   }
   for(int i=0;i<91;i++){
    float a=randf(i+3)*tau+.00177f*f,r=sqrtf(randf(i+485))*.629f;
    V p=xz(a)*r;
    float sz=randf(i+36)*.023f+.019f;
    if(i%3==0){
      Basis veg=liquid.shift(p).yaw(a*2).pitch(.079f*sinf(.141f*f+randf(i+32)*tau));
      int col=i%2?0xffb031:0x719936;
      bulb(veg,O,V(sz*1.978f,.021f,sz*.836f),Ink(col,VEG),9,6);
    }else{
      float u=fract(f*.081f+randf(i+555)),t=sz*(1-p4(2*u-1));
      bulb(liquid,p+Y*(t*.31f),V(t,t*.867f,t),Ink(0xdd7725,BROTH),9,6);
    }
   }
 }
 void cook(Basis b,float f){
   skin={0xc48968,SKIN};crease={0x763f31,JOINT};nail={0xe4ac95,NAIL};
   float release=ease(43.f,65.f,f),rise=ease(52.f,79.f,f),slide=ease(57.f,90.f,f);
   Basis h=b.shift({-1.336f-1.664f*slide,.744f+.526f*rise,-.551f-.73f*slide});
   // An oval metacarpal section broadens under the knuckles before the
   // four contact loops wrap all the way around the handle.
   grid(64,47,[&](float u,float v){
     float a=tau*u;
     float x=copysignf(powf(fabsf(cosf(a)),.813f),cosf(a));
     float y=copysignf(powf(fabsf(sinf(a)),.774f),sinf(a));
     float cap=cosf(pi*.5f*ease(.727f,1,v)),crest=.5f+.5f*cosf(12.566f*x+pi);
     float width=.283f+.061f*ease(.16f,.79f,v);
     float depth=.172f+.021f*sinf(pi*v)-.045f*ease(.61f,.82f,v)+.017f*crest*ease(.47f,.872f,v);
     return h.at(x*width*cap,.031f-.054f*v+depth*y*cap,-.151f+.827f*v-.019f*x*x);
   },skin,true);
   bulb(h,{.195f,-.043f,.286f},{.167f,.172f,.263f},skin,29,22);
   // Kitchen sleeve, narrow rolled cuff and twin running seams.
   auto seam=[&](float u,float v){
     float d=1.53f*v,a=tau*u;
     V p=h.at(-d*.659f,.039f*d+.233f*d*d,-.96f*d);
     float wr=.021f*sinf(9*a+2*d)+.018f*cosf(33*d)*ease(.04f,.45f,d);
     return p+(h.dir({.811f,0,-.554f})*cosf(a)+h.y*(sinf(a)*.824f))*(.315f+.096f*d+wr);
   };
   grid(39,48,seam,Ink(0x376b64,JERSEY),true);
   for(int j:{0,1,2})wire(42,9,[&](float u){return seam(u,j*.043f);},j==1?.046f:.027f,Ink(j==1?0xeeece3:0x275854,JERSEY));
   for(int i=0;i<4;i++){
     float x=(i-1.5f)*.163f,g=ease(44.f+i,61.f+i,f);
     V m=h.at(x,.008f,.531f-.017f*abs(i-1));
     auto bend=[&](float a){return h.z*cosf(a)-h.y*sinf(a);};
     V n=m+bend(.447f-.412f*g)*.247f;
     V k=n+bend(1.51f-1.123f*g)*.219f;
     V d=bend(2.718f-1.84f*g);
     finger(m,n,k,k+d*(.156f-.007f*abs(i-1)),cross(d,h.x),.098f-.004f*abs(i-1),1-g);
   }
   V t=h.at(.262f,-.077f,.231f);
   finger(t,h.at(.319f,-.142f-.063f*release,.353f-.063f*release),
       h.at(.35f,-.246f,.381f-.099f*release),h.at(.352f,-.312f,.484f-.24f*release),
       -h.z,.118f,1-release,true);
 }
 void extractor(float f,Basis b){
   float h=height(f);
   // Cast the seam in the same plane as the worktop. Nothing below this
   // height participates in either view, including the unexposed vanes.
   rounded(duct,{0,.009f,0},{1.876f,.018f,.396f},.008f,titanium,3);
   rounded(duct,{0,.014f,0},{1.827f,.017f,.364f},.008f,jet,3);
   rounded(duct,{0,h+.019f,0},{1.79f,.043f,.33f},.019f,steel,4);
   rounded(duct,{0,h+.034f,0},{1.711f,.026f,.283f},.012f,housing,3);
   if(h>.018f){
    box(duct,{0,h*.5f,-.046f},{1.761f,h,.198f},jet);
    for(int j:{-1,1}){
     box(duct,{.852f*j,h*.5f,.067f},{.061f,h,.17f},titanium);
     box(duct,{.819f*j,h*.5f,.136f},{.009f,h,.017f},steel);
    }
    for(int i=0;i<7;i++){
      float y=h-.11f-.051f*i,lo=max(.019f,y-.017f),hi=y+.017f;
      if(hi<=lo)continue;
      box(duct,{0,(hi+lo)*.5f,.094f},{1.633f,hi-lo,.092f},grille);
      box(duct,{0,hi-.003f,.141f},{1.634f,.006f,.009f},titanium);
    }
    float height=min(.084f,h-.018f);
    box(duct,{0,h-.5f*height,.114f},{1.643f,height,.068f},housing);
    for(int j=-37;j<=37;j++){
      float lo=max(.019f,h-.432f),hi=h-.061f;
      if(hi>lo)box(duct,{.0215f*j,(hi+lo)*.5f,.055f},{.008f,hi-lo,.011f},grille);
    }
    if(h>.458f){
     float m=h-.432f;
     // A shallow concave shutter returns a moving slit of ceiling light.
     grid(28,38,[&](float u,float v){
      float x=(u*2-1)*.815f,y=mix(.019f,m,v);
      return duct.at(x,y,.144f+.011f*v-.058f*sq(v)-.026f*x*x);
     },housing);
     box(duct,{0,m-.019f,.126f},{1.636f,.028f,.041f},steel);
     box(duct,{0,m-.048f,.145f},{1.622f,.011f,.014f},Ink(V(.998,.821,.546)*(.214f+start(f)),INDICATOR));
    }
   }
   V knob={.375f,.009f,.121f};
   float y=min(.219f,b.at(1.064f,.138f,0).y-.046f);
   rod(knob,knob+Y*.027f,.151f,jet,49);
   hoop(knob+Y*.026f,X,Z,.138f,.009f,Ink(mix(V(.34,.33,.326),V(1.72,.451,.131),ease(37.f,45.f,f)),INDICATOR),49,9);
   rod(knob,knob+Y*(y-.038f),.089f,titanium,32);
   rounded({knob},{0,y-.031f,0},{.228f,.044f,.235f},.021f,steel,4);
   for(int j=0;j<5;j++){
    V p=mix(knob,duct.at(.163f,.012f,.16f),(j+1.f)/6);
    rod(p,p+Y*.007f,.013f,Ink(mix(V(.235,.237,.238),V(1.412,.651,.232),ease(43.f+2*j,46.f+2*j,f)),INDICATOR),10);
   }
 }
 void glass(){
   box({0,-.038f,-.5f},{12.5f,.076f,21.f},Ink(0x111720,TOP));
 }
};
struct Galley{
 Kitchen& scene;
 Frame* bounce=nullptr;
 float f,heat;
 V sky(V v){
  float h=ease(-.21f,.841f,v.y);
  return mix(rgb(0x10151b),rgb(0x5f737f),h);
 }
 V bank(V p,V r){
  V c=mix(V(.024f,.021f,.037f),V(.119f,.164f,.223f),ease(-.14f,.71f,r.y));
  float x=r.x+.114f*p.x;
  c+=V(1.41,1.35,1.19)*pulse(x-.61f,.148f,.031f)*ease(-.384f,.174f,r.y);
  c+=V(.91f,1.28f,1.83f)*pulse(x+.669f,.041f,.021f);
  c+=V(.661f,.327f,.187f)*pulse(x+.313f,.121f,.053f)*pulse(r.y-.237f,.267f,.118f);
  c+=V(.79,.894,.957)*pulse(r.y-.571f,.027f,.031f)*ease(-.11f,.34f,r.z);
  c+=V(.361,.384,.471)*pulse(r.y+.186f,.058f,.037f);
  return c;
 }
 V surface(Pixel a,const Raster& z){
  int m=a.ink.mat;V c=a.ink.color,n=a.n,p=a.p,r=reflect(a.ray,n);
  float sh=a.l*sat(a.nd),v=1-a.nv,ao=max(.13f,1-1.437f*a.ao);
  if(m>=SKIN)return scene.touch(a,z,V(.516,.408,.328),V(.906,.86,.846),V(1,.884,.747));
  if(m==TOP){
    V d=p-centre;
    float k=mag(d.x,d.z),r2=mag(p.x-1.29f,p.z-.964f);
    float ring=pulse(k-.816f,.0041f,.004f)+.41f*pulse(k-.786f,.0028f,.0033f)+.441f*pulse(r2-.626f,.003f,.0017f);
    float radiance=heat*expf(-sq((k-.686f)/.084f));
    V spec=V(.276f,.311f,.376f)*ring+V(1.46f,.161f,.033f)*radiance;
    if(control)return (rgb(0x202832)*(.963f+.08f*nr(p*114)+.146f*sh)+spec)*ao;
    V q=fromMap(*bounce,z,a);
    float fres=.449f+.437f*p4(v);
    return (q*V(.877,.921,.986)*fres+V(.017f,.022f,.032f)+spec)*ao;
  }
  if(m==INDICATOR)return c;
  if(m==SKYLIGHT)return c*1.23f;
  if(m==CONCRETE||m==WOOD){
    float d=p.x*1.174f,f1=ease(.18f,1.671f,p.y);
    float k=m==WOOD?.871f+.071f*noise(73*d,1.47f*p.y):.936f+.016f*nr(p*36);
    return c*(k*(.279f+.227f*f1)+.097f*sq(sinf(p.x*.83f)))+.004f;
  }
  V e=bank(p,r);
  if(m==STEEL||m==SATIN){
    float grain=m==STEEL?1.f:.81f+.127f*noise(duct.inv(p).x*13,p.y*293);
    V b=m==STEEL?V(.209f):V(.276f);
    return c*(e*(m==STEEL?1.117f:.649f)+b+V(.349f)*sh+V(.343f)*p4(v))*ao*grain;
  }
  if(m==COVER){
    V local=duct.inv(p);
    // Intersect the reflected ray with a hard overhead source. The bend in
    // the face squeezes its reflected width as the upper part emerges.
    float ray=(2.683f-p.y)/max(.036f,r.y);
    V intercept=duct.inv(p+r*ray);
    float band=pulse(intercept.x+1.539f,.723f,.034f)*ease(.067f,.256f,r.y);
    float edge=pulse(intercept.x-2.428f,.119f,.042f)*ease(.091f,.283f,r.y);
    float narrow=pulse(local.x+.392f,.023f,.016f);
    return (c*(.512f+.479f*sh)+e*(.134f+.26f*p4(v))+V(.741,.843,.937)*band+V(.242,.311,.326)*edge+V(.027f)*narrow)*ao;
  }
  if(m==VANE)return (c*(.734f+.433f*sh)+e*.079f)*ao;
  if(m==JAMB)return c*.5f;
  float lit=sat(.293f+.708f*a.nd)*(.311f+.689f*mix(1.f,a.l,ease(.057f,.334f,a.nd)));
  V light=V(.435f,.361f,.354f)+V(1.117f,.914f,.731f)*lit;
  if(m==ENAMEL){
    float low=heat*ease(.193f,.027f,p.y);
    float sparkle=normPow(dot(r,z.light.z),27);
    V paint=c*(V(.739f,.443f,.317f)+V(1.17f,.846f,.73f)*lit);
    paint+=V(.431f,.127f,.031f)*low+V(.941f,.884f,.747f)*sparkle;
    return (paint+e*(.261f+.437f*p4(v))+c*.012f*noise(181*p.x,181*p.y))*max(ao,.861f);
  }
  if(m==BROTH||m==VEG){
    if(m==BROTH)c*=.84f+.249f*noise(p.x*17,p.z*23+.036f*f);
    return (c*light+e*.161f+V(.572,.518,.399)*p8(sat(dot(r,z.light.z))))*ao;
  }
  if(m==JERSEY)c*=.924f+.173f*nr(p*139);
  if(m==BAKELITE||m==IRON)return (c*light+e*(.073f+.261f*p4(v)))*ao;
  return c*light*ao;
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,reach=ease(0.f,48.f,f),widen=ease(42.f,106.f,f),glide=ease(74.f,143.f,f);
 V target={-.724f+.386f*reach+.414f*widen,.563f-.202f*reach+.289f*widen-.292f*glide,.114f-.103f*widen};
 V eye=target+V(.059f+.831f*reach-1.626f*widen-.219f*glide,
          1.547f-.346f*reach-.706f*widen-.167f*glide,3.514f-.48f*reach+.786f*widen+.584f*glide);
 Camera cam;cam.look(eye,target,61.3f-8.04f*reach+6.74f*widen-.47f*glide,.009f*(1-reach));
 Sun sun={unit(V(-.429f,1,-.421f)),O,5.733f,1328,.00081f};
 Basis b=pot(f);
 Kitchen scene;scene.spans=true;
 scene.set();scene.saucepan(b,f);scene.cook(b,f);scene.extractor(f,b);
 Galley shader{scene,nullptr,f,ease(40.f,54.f,f)};
 Steam plume;plume.advect(f);
 Frame bounce;
 if(!control){
  // Flags cut direct sight of the strip boxes above the set.
  size_t before=scene.tris.size();scene.overhead();
  Camera virtualCam=mirror(cam,Y,0);
  bounce=expose(scene,virtualCam,sun,w,h,shader,1);
  plume.illuminate(bounce,virtualCam,scene,.93f);shader.bounce=&bounce;
  scene.tris.resize(before);
 }
 scene.glass();
 Frame top=expose(scene,cam,sun,w,h,shader,2,.012f);
 plume.illuminate(top,cam,scene);
 return finish(top,.163f,.182f,.0054f,.812f,.759f);
}
}
