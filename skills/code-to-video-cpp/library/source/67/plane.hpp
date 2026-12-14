// Independent moving planes, hand-built cat, feline paw contacts in world space.
#pragma once
#include "forms.hpp"
namespace Plane {
enum {mineral,porcelain,battens,slate,fur,bib,skin,ocular,lens,highlight,farplane,blade};
const Ink tux(0x191b29,fur),snow(0xf8f7ee,bib),gum(0xd87871,skin),eye(0x98daac,ocular),black(0x10111b,lens),
  red(0xf22618,blade),blue(0x1044be,blade),yellow(0xffd510,blade),white(0xf5f1e6,porcelain),ink(0x121521,battens);
struct Room:Atelier{
 float t,slide,ledge,sill,jump,carry,land,compress,stretch;
 Basis face;
 V back,front,neck;
 float arch(float u){return 4*sat(u)*sat(1-u);}
 void plane(V p,V d,Ink c,float x=0,float y=0,float z=0){
   if(!control){
    box(p,d,c);
    if(x>0)box(p+V(.035f,d.y*.5f-.027f,d.z*.5f+.013f),{d.x+x,.05f,.06f},ink);
    if(y>0)box(p+V(-d.x*.5f+.018f,.04f,d.z*.5f+.02f),{.045f,d.y+y,.054f},ink);
    if(z>0)box(p+V(d.x*.5f-.018f,d.y*.5f-.030f,.02f),{.051f,.056f,d.z+z},ink);
   }else{
    V size={max(.14f,d.x),max(.14f,d.y),max(.14f,d.z)};
    box(p,size,c);
    if(y>0)box(p+Z*size.z*.43f,{size.x-.047f,size.y-.052f,.023f},c*.89f);
   }
 }
 void building(){
  // The opening reveals a sunken court and the roofs beyond.
  box({0,-.922f,-1.5f},{16,.23f,9},Ink(0xe6decc,mineral));
  for(int i=-10;i<10;i++){
    float a=.8f*i,b=.31f+.7f*randf(i+76);
    box({a,b*.5f-1.5f,-5.3f-randf(i)}, {.74f,b+1.f,.79f},Ink(0xc8c6b8,farplane));
    box({a,b-.935f,-5.14f-randf(i)}, {.80f,.074f,.58f},Ink(0x687483,farplane));
  }
  // Interior and upper clerestory.
  plane({-2.56f,-.089f,-.05f},{3.772f,.178f,2.29f},white,.71f,0,.35f);
  plane({-1.78f,-.393f,.33f},{.91f,.579f,1.12f},blue,0,.374f);
  plane({-2.43f,.971f,-1.21f},{1.77f,2.41f,.074f},red,.52f,.617f);
  plane({-1.29f,.47f,-1.87f},{1.79f,2.15f,.097f},white,.48f,.52f);
  plane({-2.84f,.355f,.31f},{.15f,2.91f,2.12f},yellow,0,.41f,.781f);
  plane({.11f,1.98f,-1.41f},{5.31f,.16f,1.91f},white,.839f,0,.5f);
  plane({1.369f,1.981f,-.986f},{1.88f,.427f,.17f},blue,0,.313f);
  plane({1.84f,1.887f,-1.791f},{3.994f,.102f,1.02f},white,.312f);
  plane({3.554f,.121f,-2.164f},{.161f,3.42f,1.64f},red,0,.292f,.419f);
  plane({.672f,.121f,-3.13f},{.091f,3.42f,1.41f},white,0,.922f);
  plane({2.781f,-.132f,-3.751f},{4.371f,.109f,1.334f},white,.491f);
  if(!control){
   for(int i=0;i<2;i++){
    box({-1.73f+i*1.49f,.617f,-1.512f},{.051f,3.02f,.055f},ink);
    box({2.441f+.474f*i,.514f,-3.089f},{.031f,2.173f,.037f},ink);
   }
   box({.124f,.102f,-1.41f},{7.74f,.036f,.04f},ink);
   box({-.612f,1.723f,-1.31f},{4.88f,.049f,.061f},ink);
  } else {
   box({-1.067f,.173f,-.68f},{.226f,2.79f,.513f},white);
   box({1.127f,.192f,-2.001f},{3.38f,2.991f,.238f},white);
  }
  // A red hinged room slides lengthwise, taking the white sill away from the jumping cat.
  float dx=2.491f*ease(24,61,t);
  plane({.504f+dx,1.001f,-1.062f},{1.356f,1.651f,.087f},red,.681f,.726f);
  plane({.232f,.432f,sill},{1.388f,.107f,1.076f},white,.261f,0,.34f);
  // Threshold and low black rails physically separate from the intersecting colour fields.
  if(!control){
   box({.74f,.325f,-.862f},{5.298f,.041f,.067f},ink);
   box({.372f,-.21f,-.451f},{4.706f,.057f,.074f},ink);
   box({1.271f,1.747f,-1.012f},{5.125f,.079f,.052f},ink);
   box({.44f,.284f,-1.719f},{.056f,.043f,3.62f},ink);
   box({3.071f,.204f,-.719f},{.071f,1.481f,1.19f},white);
   box({2.877f,.907f,-.809f},{.541f,.054f,1.592f},ink);
  }else{
   box({.841f,.31f,-.991f},{3.343f,.194f,.258f},white);
  }
  // The shelf and its blue carriage have a single drive.
  V shelf={ledge,.405f,.057f};
  if(!control){
    plane({ledge-.218f,.02f,-.667f},{1.15f,1.48f,.313f},blue,0,.482f);
    plane({ledge+.412f,-.208f,-.297f},{.108f,1.114f,.831f},blue,0,0,.324f);
    plane(shelf,{1.651f,.132f,1.074f},yellow,.456f,0,.218f);
    box(shelf+V(-.319f,-.126f,-.028f),{.046f,.137f,1.463f},ink);
    box(shelf+V(.213f,-.121f,-.091f),{2.037f,.054f,.047f},ink);
  }else{
    box({ledge,-.133f,-.02f},{1.651f,1.076f,.861f},blue);
    box(shelf,{1.651f,.132f,1.074f},yellow);
    for(int i=0;i<2;i++)box({ledge-.397f+i*.795f,-.128f,.419f},{.761f,.862f,.023f},Ink(0x173887,blade));
  }
 }
 void ear(int s,float lean){
   Basis e=face.shift({s*.118f,.103f,-.015f}).roll(-s*lean).pitch(-lean*.55f);
   mesh(18,10,[&](float u,float v){
     float a=tau*u,r=1-v*.993f;
     return e.at(cs(a)*(.087f*r+.007f*v),.179f*v,.052f*sn(a)*r+.031f*sq(v));
   },tux,true,true);
   mesh(9,8,[&](float u,float v){
     float w=2*u-1;return e.at(.058f*w*(1-.92f*v),.024f+v*.123f+.011f*w*w,.056f-.022f*v-.012f*w*w+.015f*v*v);
   },gum);
   for(int i=0;i<9;i++){
     float u=(i-4)*.009f;
     bow(e.at(u,.051f,.058f),e.at(u*.98f,.061f,.061f),e.at(u*.83f,.073f,.052f),e.at(u*.6f,.083f+.015f*randf(i),.044f),.0013f,.0001f,Ink(0xefd7c4,skin),4,4);
   }
 }
 void catface(){
   Basis f=face;
   loft(f,{{-.17f,.037f,.041f,.051f},{-.146f,.101f,.086f,.033f},{-.103f,.163f,.121f,.013f},{-.054f,.196f,.156f,.007f},{0,.186f,.158f,.006f},{.076f,.179f,.136f},{.123f,.143f,.111f},{.155f,.087f,.069f},{.17f,.021f,.021f}},tux,36);
   float blink=1.f-.956f*(gauss((t-11.f)/1.22f)+gauss((t-54.f)/2.092f)+gauss((t-122.f)/1.59f));
   float surprise=ease(24,36,t)*ease(103,77,t);
   float stare=cue(t,{{0,.32f},{24,.27f},{35,.67f},{43,.25f},{63,-.11f},{74,-.094f},{94,.411f},{116,.082f},{139,.313f}});
   for(int s:{-1,1}){
     ear(s,.16f+.482f*compress+.231f*jump+.224f*gauss((t-(s<0?81:89))/3.f)+.386f*gauss((t-(s<0?113:108))/4.f));
     Basis a=f.shift({s*.084f,.020f,.139f}).yaw(.364f*s).roll(s*.17f);
     float h=(.037f+.013f*surprise)*blink;
     globe(a,O,{.056f,h+.007f,.019f},black);
     globe(a,{0,0,.005f},{.047f,h,.021f},eye,24,16);
     globe(a,{stare*.017f,-.002f,.020f},{.012f+.013f*surprise,h*.941f,.011f},black,18,14);
     if(blink>.47f)globe(a,{-.014f,.013f*blink,.031f},{.0073f,.0073f,.004f},Ink(0xfffef9,highlight),12,8);
     globe(f,{s*.048f,-.081f,.121f},{.074f,.054f,.063f},snow);
     V corner=f.at(s*.045f,-.106f,.172f);
     bow(f.at(0,-.103f,.188f),f.at(s*.009f,-.123f,.188f),f.at(s*.038f,-.12f,.179f),corner,.004f,.002f,black,7,6);
     for(int i=0;i<5;i++){
      float y=-.079f+.009f*(i-2),x=.068f+.006f*(i%2);
      ball(f.at(s*x,y,.182f),.0031f,ink,6,4);
      bow(f.at(s*x,y,.178f),f.at(s*.14f,y+.03f,.198f),f.at(s*.22f,y+.046f+.017f*(i-2),.174f),f.at(s*(.272f+.013f*i),y-.012f+.021f*(i-2),.127f),.00198f,.00052f,snow,10,4);
     }
   }
   loft(f.shift({0,-.058f,.184f}),{{-.021f,.006f,.006f},{-.003f,.025f,.015f},{.006f,.032f,.012f},{.013f,.027f,.009f}},gum,12);
   rod(f.at(0,-.073f,.187f),f.at(0,-.106f,.187f),.0042f,black,7);
   globe(f,{0,-.121f,.114f},{.070f,.037f,.046f},snow);
 }
 void paw(V p,V foot,float pitch,int side){
   Basis b=base(p).yaw(-side*.082f).roll(pitch);
   globe(b,{-.003f,.041f,0},{.091f,.046f,.059f},snow,18,12);
   for(int i=-1;i<=1;i++){
    globe(b,{.046f-.016f*abs(i),.033f,.036f*i},{.052f,.032f,.024f},snow,13,9);
    if(pitch<-.39f)globe(b,{.055f,.003f,i*.036f},{.019f,.008f,.013f},gum,9,7);
   }
   V a=b.at(-.028f,.065f);
   tube(a,foot,.046f,.036f,snow,12);
 }
 void limb(bool lead,int side,V anchor,V p,float bend,float reach){
   V ankle=p+V(-.018f,.071f,0);
   float angle=-.366f*jump+.193f*reach*jump;
   paw(p,ankle,angle,side);
   if(lead){
    V elbow=hinge(anchor,ankle,.232f,.25f,{-1,-.12f,side*.177f});
    elbow=mix(elbow,mix(anchor,ankle,.5f)-X*.017f,ease(.447f,.48f,len(anchor-ankle)));
    vector<V> upper={anchor+Y*.031f,mix(anchor,elbow,.39f),mix(anchor,elbow,.792f),elbow,mix(elbow,ankle,.279f),mix(elbow,ankle,.69f)};
    vector<float> radii={.077f,.088f,.063f,.059f,.052f,.041f};
    trail([&](float u){return spine(upper,u);},[&](float u){return spine(radii,u);},tux,18,14,Z);
    V mid=upper.back();tube(mid,ankle,.043f,.041f,snow,14);
   } else{
    V knee=anchor+V(.123f+.059f*bend,-.135f+.052f*bend,side*.03f);
    V hock=mix(knee,ankle,.62f)+V(-.127f*(1-.85f*jump),.047f,0);
    Basis b=along(anchor,knee);float r=len(anchor-knee);
    loft(b,{{-.117f,.051f,.048f},{-.064f,.13f,.096f},{.012f,.154f,.103f},{r*.62f,.126f,.092f},{r,.087f,.069f},{r+.034f,.058f,.043f}},tux,17);
    V k=mix(knee,hock,.178f);
    Basis leg=along(k,hock);float d=len(k-hock);
    loft(leg,{{-.091f,.038f,.032f},{-.073f,.066f,.059f},{-.033f,.088f,.076f},{.006f,.091f,.072f},{.062f,.086f,.067f},{d*.81f,.059f,.051f},{d,.049f,.048f},{d+.028f,.031f,.032f}},tux,17);
    ball(knee,.079f,tux,17,13);ball(hock,.056f,tux,14,9);
    V mid=mix(hock,ankle,.64f);tube(hock,mid,.054f,.041f,tux,13);tube(mid,ankle,.043f,.039f,snow,13);
   }
 }
 void animal(){
   auto q=[&](Pts p){return cue(t,p);};
   float prep=q({{0,.076f},{8,.152f},{22,1.f},{31,.012f}}),flight=step(29,50,t);
   float center=-1.314f-.085f*prep+.188f*ease(19,29,t)+1.411f*flight+carry-.061f*compress-.048f*ease(97,116,t);
   float y=.444f-.167f*prep+.466f*flight+.528f*arch(flight)-.142f*compress+.044f*ease(61,77,t)-.035f*ease(104,124,t);
   float pitch=q({{0,-.091f},{14,-.142f},{22,.061f},{31,.481f},{37,.226f},{46,-.219f},{51,-.31f},{55,.012f},{64,.161f},{86,.104f},{112,-.038f},{142,.066f}});
   float span=.269f+.077f*jump-.052f*(prep+compress);
   back={center-span,y-pitch*.287f,.077f};
   front={center+span,y+pitch*.287f,.077f};
   Basis b=along(back,front,Z);float h=len(front-back);
   // Cross sections from rump to breast, blended into independently posed haunches.
   loft(b,{{-.19f,.018f,.041f},{-.161f,.107f,.104f},{-.111f,.145f,.137f},{0,.168f,.141f},{.119f,.178f,.157f},{h*.46f,.164f,.152f},{h*.73f,.179f,.16f},{h,.179f,.154f},{h+.092f,.129f,.117f},{h+.158f,.043f,.056f}},tux,28);
   V root=back-X*.109f+Y*.064f;float whip=t*.105f;
   float raised=q({{0,.86f},{15,.53f},{27,.05f},{36,-.32f},{50,.89f},{65,1.02f},{82,.541f},{105,.84f},{126,.95f},{143,.82f}});
   V tip=root+V(-.509f+.42f*raised,.568f*raised-.053f*cs(whip),.082f+.213f*sn(whip));
   auto tail=[&](float u){return bez(root,root+V(-.27f,.043f+.08f*raised,0),tip+V(-.462f*raised,.075f-.187f*raised,.198f*sn(whip-.72f)),tip,u);};
   trail([&](float u){return tail(u*.88f);},[](float u){return .067f-.022f*u;},tux,24,14);
   trail([&](float u){return tail(.878f+.122f*u);},[](float u){return .045f-.013f*u;},snow,8,12);ball(tip,.033f,snow,12,9);
   // Stagger toe-off and touchdown, then convert both pairs to carriage space.
   for(int s:{-1,1})for(bool lead:{false,true}){
    float lift=lead?24.f+s:30.f+s,land=lead?49.f+s:55.f+s;
    float v=step(lift,land,t);
    float start=lead?-.925f+.063f*s:-1.55f+.068f*s;
    float end=lead?.591f+.062f*s:-.054f+.065f*s;
    float reach=lead?.147f:-.137f;
    float u=mix(v,curve(v),.317f);
    float x=mix(start,end,u)+arch(v)*reach+carry;
    float height=.474f*v+arch(v)*(lead?.526f:.503f);
    // The forepads follow the last few centimetres of deceleration in shelf coordinates.
    x+=(ledge-.285f-carry)*ease(42,48,t)*ease(55,51,t);
    V p={x,height,.078f+s*(lead?.141f:.132f)};
    V anchor=(lead?front:back)+Z*float(s)*.104f;
    limb(lead,s,anchor,p,prep+compress,lead?1.f:-1.f);
   }
   float gaze=q({{0,1.092f},{16,1.009f},{30,1.260f},{48,.931f},{59,.683f},{74,.063f},{92,.338f},{111,1.147f},{127,.29f},{143,.091f}});
   float nod=q({{0,-.079f},{12,.134f},{26,-.176f},{44,.39f},{55,.286f},{65,-.115f},{82,.002f},{104,-.18f},{116,-.03f},{136,-.076f}});
   V head=front+V(.141f+.041f*jump,.187f-.08f*jump-.039f*prep+.028f*sn(t*.097f),.039f+.11f*cs(gaze));
   V throat=head-V(.025f,.072f,.026f);
   tube(front,throat,.162f,.124f,snow,24);
   V chest=front+V(.071f,-.04f,.023f);
   oval(chest,X*.118f,Y*.157f,Z*.122f,snow,21,14);
   face=base(head).yaw(gaze).pitch(nod).roll(.165f*sn(t*.098f)-.21f*ease(124,140,t));
   catface();
 }
 Room(float frame):t(frame){
   jump=arch(step(26,53,t));compress=pulse(t,49,55,56,65)+.239f*gauss((t-73)/4.3f)+.284f*gauss((t-119)/6.f);
   sill=.016f-2.59f*ease(23,43,t);
   slide=ease(29,52,t);carry=1.348f*ease(68,119,t);
   ledge=2.579f-2.294f*slide+carry;
   building();animal();
   float wide=pulse(t,11,35,54,91),pan=ease(16,60,t),dolly=ease(59,143,t);
   V target={-1.089f+1.538f*pan+carry*.934f,.479f+.471f*pan+.264f*pulse(t,22,36,43,64),.073f};
   float theta=.331f-.433f*pan+.386f*dolly;
   float dist=2.957f+.604f*wide+.359f*dolly;
   V camera=target+V(dist*sn(theta),.381f+.276f*wide-.437f*dolly,dist*cs(theta));
   cam.look(camera,target,47.f+3.f*wide+1.6f*dolly);
   sun={unit(V(-.583f,1,.697f)),target-Z*.163f,6.72f,1832,.004f};aoSize=.079f;
 }
 V sky(V ray)const{return mix(rgb(0xbcdde1),rgb(0x658faa),ease(-.17f,.39f,ray.y));}
 V surface(const Pixel&a,const Raster&r)const{
   V p=a.p,n=a.n,c=a.ink.color,v=-a.ray;
   int m=a.ink.mat;
   float shadow=a.l,ndl=pos(a.nd),diff=shadow*ndl,edge=pow4(1-a.nv);
   float spec=pos(dot(n,unit(v+sun.dir)));
   if(m==highlight)return V(1.46f,1.42f,1.35f);
   if(m==lens||m==ocular){
     float glint=pow32(spec)+.51f*pow64(pos(dot(n,unit(V(.183f,.39f,1.f)))));
     return c*(.735f+.38f*ndl-.314f*n.y)+V(.8f,.91f,1.f)*(glint*.73f+.142f*edge);
   }
   if(m==fur||m==bib||m==skin){
    if(m==fur){
      diff=ndl*mix(.908f,shadow,ease(.182f,.609f,ndl));
      V q=face.inv(p);
      if(q.z>.044f&&q.y>-.151f&&q.y<.118f){
        float blaze=ease(.006f,-.001f,fabsf(q.x)-(.087f-.075f*ease(-.082f,.011f,q.y))*(1-ease(.011f,.084f,q.y)));
        c=mix(c,snow.color,blaze*ease(.051f,.078f,q.z));
      }
    }
    float rim=pos(dot(n,unit(V(.592f,.729f,-.435f))));
    V colour=c*(V(.471f,.516f,.577f)+V(.61f,.567f,.497f)*diff+V(.121f,.118f,.125f)*pos(n.y));
    colour+=V(.243f,.251f,.292f)*(pow4(rim)+.72f*edge)+V(.114f,.093f,.057f)*(pos(-n.y)*.615f);
    colour+=V(.116f,.104f,.090f)*pow8(spec)*mix(1.f,shadow,ease(.245f,.595f,ndl));
    return colour*(1-.453f*a.ao);
   }
   if(m==porcelain||m==mineral||m==blade){
     float pen=.0037f;
     if(ndl>0){
       float off=1.02f/r.smul;
       float e=r.shadow(p+n*off+r.light.x*pen)+r.shadow(p+n*off-r.light.x*pen)+r.shadow(p+n*off+r.light.y*pen)+r.shadow(p+n*off-r.light.y*pen);
       diff=ndl*(.44f*shadow+.14f*e);
     }
   }
   V ambient=V(.503f,.553f,.612f)+V(.087f,.084f,.079f)*n.y;
   if(m==blade)ambient+=V(.184f,.141f,.108f);
   V lit=c*(ambient+V(.783f,.698f,.531f)*diff);
   if(m==blade&&n.y>.91f)lit=mix(lit,c,.223f);
   if(m==farplane)lit=mix(lit,sky(a.ray),.44f);
   if(m==battens)lit+=V(.041f,.043f,.049f)*pos(n.y);
   if(m==mineral)lit*=.945f+.02f*noise(p.x*29,p.z*31);
   return lit*(1-.457f*a.ao);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);grain(f,.009f,.121f);return f;
 }
};
}
