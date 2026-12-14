#pragma once
#include "whirl.hpp"
#include "exposure.hpp"
namespace whirl{
const V mint=rgb(0x30766e),chipped=rgb(0x579280),pine=rgb(0x163839),deep=rgb(0x122928);
const V steel=rgb(0xb6b8b0),gun=rgb(0x465553),brass=rgb(0xc48e41),straw=rgb(0xffb211);
const V ivory=rgb(0xffefce),charcoal=rgb(0x211d1a),oxide=rgb(0x771d0c),red=rgb(0xee1611);
enum{IRON=131,CHALK,TILE,BED,WIPE,TACH};
V paint(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 float nv=sat(dot(n,eye)),graze=pow4(1-nv),sh=d.shade(p,n),ao=d.ao(x,y,n,z);
 float nl=sat(dot(n,d.lamp)),spec=pow16(sat(dot(n,norm(eye+d.lamp))));
 float fine=noise2((uv.x+uv.y)*71,uv.z*84+uv.y*21);
 float scar=noise2((uv.x+uv.y)*36,uv.z*41-uv.y*33);
 V env=strip(reflect(-eye,n),d.sky,d.ground,.133f);
 if(m==CHALK){
    float powder=noise2(uv.z*96.f,uv.y*107.f);
    return col*(.74f+.26f*sh*nl+.112f*scar+.081f*fine+.08f*powder)*(.681f+.319f*ao)+v(29,27,24)*graze;
 }
 if(m==TACH){
    return col*(.931f+.038f*fine)+env*(.049f+.171f*graze);
 }
 if(m==TILE){
   float seam=max(s(.488f,.497f,abs(frac(uv.x*.731f)-.5f)),s(.481f,.498f,abs(frac(uv.y*1.468f)-.5f)));
   float grout=.73f-.229f*seam+.063f*scar+.19f*noise2(uv.x*1.12f,uv.y*.27f);
   return col*(grout*ao*(.41f+.59f*sh))+env*.061f;
 }
 if(m==WIPE){
   float stripe=s(.437f,.493f,frac(uv.x*1.637f+uv.y*1.659f+.014f*fine));
   col=mix(deep,straw,stripe);
 }
 float grime=noise2((uv.x+uv.y)*3.4f,uv.z*4.f+uv.y*4.7f);
 float pit=s(.79f,1.025f,scar+.38f*fine+.22f*grime);
 col=mix(col,rgb(0x66271b),.89f*pit);
 float wet=.91f+.071f*fine+.15f*grime+.091f*scar;
 V c=col*(wet*(.37f+.29f*ao+.54f*nl*sh)*ao);
 float chrome=.129f+.28f*graze;
 c+=env*(chrome*ao*(.91f+.31f*scar))+v(131,127,119)*(sh*spec*ao);
 return mix(c,d.fogColour,.24f*s(2,9,z-d.focus));
}
struct Axial{
 V p,t,screen;
 float x=0;
};
Axial knot(Exposure& e,Instant m,float x){
   V p=X*x+m.p*shape(x);
   V t=norm(X-m.p*((.5f*pi/freeEnd)*sinf(.5f*pi*x/freeEnd)));
   return {p,t,e.project(p),x};
}
// Evaluate the projected tube in narrow spans. The front face angle includes the
// longitudinal shift of the nearest point on the tilted cylinder.
void flash(Exposure& e,Instant m,float weight){
 Stage& d=e.d;
 Axial a=knot(e,m,-freeEnd);
 const int N=132;
 for(int i=1;i<=N;i++){
   Axial b=knot(e,m,-freeEnd+2*freeEnd*i/N);
   V span=b.screen-a.screen;
   if(span.x<.0001f){a=b;continue;}
   float slope=span.y/span.x;
   float h=sqrtf(1+sq(slope));
   int x1=min(d.w,int(ceilf(b.screen.x)));
   for(int x=max(0,int(ceilf(a.screen.x)));x<x1;x++){
     float u=(x-a.screen.x)/span.x;
     float xc=mix(a.x,b.x,u);
     V p=mix(a.p,b.p,u),T=norm(mix(a.t,b.t,u));
     V c=mix(a.screen,b.screen,u);
     V eye=norm(d.cam.eye-p),side=norm(cross(eye,T)),front=cross(T,side);
     float cosTheta=dot(T,eye),invSine=1/sqrtf(max(.02f,1-sq(cosTheta)));
     V upright=norm(cross(Z,T)),tangent=cross(T,upright);
     float rad=R*e.lens*h/c.z;
     float occlusion=.58f+.42f*s(.019f,.389f,freeEnd-abs(xc));
     int y1=min(d.h-1,int(floorf(c.y+rad+.616f)));
     for(int y=max(0,int(ceilf(c.y-rad-.616f)));y<=y1;y++){
       float dy=y-c.y,n=-clamp(dy/rad,-1.f,1.f),r=sqrtf(1-sq(n));
       float along=dy*slope/sq(h)*(b.x-a.x)/span.x;
       float offset=r*R*cosTheta*invSine;
       float local=xc+along+offset*T.x;
       V normal=side*n+front*r;
       float angle=atan2f(dot(normal,tangent),dot(normal,upright))-m.phase;
       float phase=frac(angle/tau+.851f*local);
       float stripe=pulse(.026f,.047f,.437f,.456f,phase);
       float pin=pulse(.513f,.529f,.561f,.579f,phase);
       V paint=mix(v(239,202,151),red,sat(stripe+pin));
       float light=.41f+.41f*r+.23f*max(n,0.f)+.09f*n;
       float spec=bell((n-.461f)*12.f)+.36f*bell((n+.84f)*17.f);
       float width=abs(local-collar);
       float dust=0;
       if(width<.47f&&m.dust>.001f){
          float p=noise2(local*59,cosf(angle)*61.f);
          float scratch=noise2(local*131,9*sinf(angle)+p*.27f);
          float radial=s(halfWidth+.139f,halfWidth+.013f,width+.093f*p);
          dust=sat(radial*m.dust*(1.08f+.116f*scratch+.091f*p));
          paint=paint*(1-.17f*m.dust*bell(19*(width-.349f-.043f*p)));
       }
       V alb=mix(paint,v(298,293,281),dust);
       V col=alb*(occlusion*light)+v(166,184,183)*(spec*(1-.81f*dust));
       col+=v(63,56,34)*(pow4(1-r)*occlusion);
       float coverage=sat(rad+.516f-abs(dy));
       float z=c.z-(r*R*invSine+along*cosTheta/max(.4f,T.x));
       if(coverage>0)e.add(y*d.w+x,col,z,weight*coverage);
     }
   }
   a=b;
 }
}
void strobe(Stage& d){
 Exposure e(d);
 const Study& a=model();
 int N=control?218:7;
 float t=elapsed(d.frame);
 float f=control?t:a.lock(t);
 float duration=control?1.f:.096f/drive(f);
 for(int i=0;i<N;i++)flash(e,a.moment(f+duration*((i+.5f)/N-.5f)),1.f/N);
 e.develop();
}
void meter(Rig g,float f){
  g.cyl(BRASS,-Y*.49f,O,.063f,brass,18);
  g.cyl(STEEL,-Y*.451f,-Y*.338f,.091f,steel,6);
  g.cyl(IRON,-Z*.139f,Z*.143f,.428f,deep,53,-1,true,.024f);
  g.cyl(STEEL,Z*.121f,Z*.177f,.451f,steel,52,-1,true,.019f);
  g.sweep(BRASS,.18f*Z,X,Y,.392f,.041f,brass,46);
  g.cyl(TACH,Z*.167f,Z*.183f,.38f,ivory,48);
  for(int i=0;i<=30;i++){
     float a=3.75f-4.353f*i/30;
     V q=xy(a);
     bool longer=i%5==0;
     g.beam(TACH,q*(longer?.239f:.283f)+Z*.186f,q*.338f+Z*.186f,longer?.021f:.009f,.01f,i<23?deep:oxide);
  }
  V q=xy(3.75f-4.353f*inc(0,16.f,drive(f)));
  g.cyl(PAINT,-q*.129f+Z*.192f,q*.321f+Z*.192f,.019f,red,10,.008f);
  g.cyl(BRASS,Z*.181f,Z*.216f,.049f,brass,14);
}
void pillow(Rig base,int sign,float f){
  // Cast pillow block. The inner races are precisely coaxial with the modal end points.
  Rig g=base.at(v(sign*L,0,0),M{sign*X,Y,sign*Z});
  g.box(IRON,{.672f,-1.211f,0},{1.396f,1.176f,1.821f},mint,.151f);
  g.box(IRON,{.666f,-1.671f,0},{1.805f,.296f,2.793f},pine,.077f);
  g.box(IRON,{.665f,-1.811f,0},{1.784f,.099f,2.816f},chipped,.027f);
  g.cyl(IRON,X*.021f,X*1.334f,1.053f,mint,68,-1,true,.066f);
  g.box(IRON,v(.661f,-.396f,0),v(1.31f,.842f,2.063f),mint,.069f);
  for(int side:{-1,1}){
    float z=side*.995f;
    g.box(IRON,{.653f,.105f,z},{1.381f,.269f,.624f},chipped,.052f);
    g.box(IRON,{.653f,-.12f,z},{1.381f,.151f,.62f},pine,.029f);
    g.box(GRAPHITE,{.653f,-.037f,z},{1.371f,.03f,.641f},charcoal,.007f);
    for(float x:{.251f,1.043f}){
       g.bolt({x,.239f,z},.141f,steel,Y);
       g.bolt({x,-1.531f,side*1.217f},.113f,steel,Y);
       g.box(IRON,{x,-.901f,side*1.003f},{.106f,1.23f,.177f},pine,.021f,rx(-.191f*side));
    }
    g.box(BRASS,{.659f,-.784f,side*1.026f},{.573f,.277f,.04f},brass,.017f);
    for(float x:{.45f,.879f})g.bolt({x,-.771f,side*1.051f},.036f,steel,Z*side);
    for(float x:{.594f,.671f,.748f})g.box(GRAPHITE,{x,-.788f,side*1.052f},{.03f,.129f,.012f},deep);
  }
  for(float a:{0.f,1.383f}){
    float q=a<1?-1:1;
    g.cyl(IRON,X*a,X*(a+.11f*q),.937f,pine,68,-1,true,.03f);
    g.cyl(PLATE,X*(a+.09f*q),X*(a+.122f*q),.827f,steel,66);
    g.cyl(IRON,X*(a+.12f*q),X*(a+.177f*q),.745f,mint,66,-1,true,.034f);
    g.cyl(GRAPHITE,X*(a+.163f*q),X*(a+.214f*q),.49f,deep,58);
    g.sweep(BRASS,X*(a+.221f*q),Y,Z,.491f,.047f,brass,48);
    g.cyl(STEEL,X*(a+.209f*q),X*(a+.307f*q),.391f,steel,54,-1,true,.021f);
    g.sweep(GRAPHITE,X*(a+.299f*q),Y,Z,.298f,.046f,charcoal,43);
    g.cyl(PLATE,X*(a+.286f*q),X*(a+.379f*q),.254f,steel,46,-1,true,.022f);
    for(int j=0;j<8;j++){
       V p=v(a+.172f*q,.636f*cosf(j*pi*.25f),.636f*sinf(j*pi*.25f));
       g.bolt(p,.071f,steel,X*q);
    }
  }
  g.box(IRON,{.741f,1.038f,0},{.661f,.162f,.411f},mint,.043f);
  g.cyl(BRASS,{.746f,1.063f,0},{.746f,1.318f,0},.139f,brass,6);
  if(sign<0)meter(base.at({-L-.721f,1.697f,0},ry(.159f)),f);
  else{
    g.lathe(BRASS,{.746f,1.287f,0},{{.126f,0},{.134f,.099f},{.211f,.124f},{.216f,.225f},{.171f,.281f},{.043f,.337f},{0,.338f}},brass,23);
  }
  // A small external test spindle and retaining nut.
  g.rod(STEEL,X*1.66f,X*2.471f,.204f,steel,23);
  g.cyl(BRASS,X*1.961f,X*2.321f,.277f,brass,6,-1,true,.017f);
}
void shoe(Rig base,float f,int sign){
 float travel=gap(f);
 Rig g=base.at(v(collar,sign*travel,0),rx(sign<0?pi:0));
 auto p=[&](float t,float r,float x){
   float a=pi*(t-.5f);
   return v(x,cosf(a)*r,sinf(a)*r);
 };
 auto band=[&](int m,float r,float w,float r1,float w1,V color){
   g.d.grid(m,62,1,[&](float u,float t){
     V x=p(u,mix(r,r1,t),mix(w,w1,t));return Vertex{g(x),color,x};
   });
 };
 band(CHALK,inner,-halfWidth,inner,halfWidth,ivory);
 band(IRON,inner+.291f,-.172f,inner+.291f,.172f,pine);
 for(int s:{-1,1}){
   band(CHALK,inner,s*halfWidth,inner+.136f,s*halfWidth,ivory);
   band(CHALK,inner+.136f,s*halfWidth,inner+.136f,s*.174f,ivory);
   band(IRON,inner+.136f,s*.174f,inner+.293f,s*.174f,straw);
   band(IRON,inner+.166f,s*.181f,inner+.207f,s*.181f,deep);
   for(int j=0;j<9;j++)g.bolt(p((j+.5f)/9,inner+.242f,s*.174f),.034f,steel,s*X);
   g.box(IRON,{0,.11f,s*(inner+.253f)},{.431f,.211f,.293f},mint,.023f);
   for(float x:{-.117f,.117f})g.bolt({x,.106f,s*(inner+.402f)},.047f,brass,Z*s);
 }
 g.box(IRON,{0,inner+.304f,0},{.641f,.175f,.648f},mint,.047f);
 g.cyl(STEEL,Y*(inner+.397f),Y*(4.88f-travel),.171f,steel,28);
 for(int j=0;j<4;j++)g.sweep(BRASS,Y*(inner+.452f+.043f*j),X,Z,.173f,.019f,brass,22);
 base.cyl(IRON,v(collar,3.441f*sign),v(collar,6.67f*sign),.326f,mint,32);
 base.cyl(BRASS,v(collar,3.381f*sign),v(collar,3.551f*sign),.343f,brass,32);
}
void grit(Rig g,float frame){
 const Study& a=model();
 for(int j=0;j<327;j++){
    int seed=1109*j+711;
    float t=65.4f+35.61f*rnd(seed);
    float age=frame-t;
    if(age<0||age>41)continue;
    Instant at=a.moment(a.lock(t));if(at.load<.43f)continue;
    float sign=bipolar(seed+51)>0?1:-1;
    V o=X*(collar+sign*(halfWidth+.012f))+norm(at.p)*inner;
    V v0=v(sign*(.029f+.11f*rnd(seed+21)),.071f*bipolar(seed+32),.031f*bipolar(seed+13))+norm(at.v)*(.056f+.138f*sq(rnd(seed+31)));
    V p=o+v0*((1-expf(-.041f*age))/.041f)-Y*(.00286f*age*age);
    float size=(.0061f+.029f*pow4(rnd(seed+9)))*pulse(-.1f,1.6f,19,41,age);
    if(size<.001f)continue;
    g.orb(CHALK,p,{size*1.971f,size,size*.661f},ivory,5,0,rz(.38f*j+.23f*age)*rx(.42f*age));
 }
}
void shop(Rig g){
 g.box(TILE,{0,0,-8},{65,22,.31f},pine);
 g.box(IRON,{0,-4.671f,-2},{37,.211f,22},deep);
 // Foundry windows and sill.
 for(int j=-8;j<=8;j++){
    float x=j*2.18f;
    g.box(IRON,{x,.188f,-7.641f},{.128f,17,.173f},deep);
    for(int k=0;k<5;k++){
       float y=1.631f+k*1.381f;
       V q=mix(v(104,152,146),v(237,231,186),.097f*k+.419f*rnd(41*j+13*k));
       g.box(WALL,{x+1.091f,y,-7.711f},{2.092f,1.31f,.051f},q);
    }
 }
 g.box(IRON,{0,.861f,-7.377f},{39,.211f,.617f},mint);
 for(int j=0;j<5;j++){
    float y=-3.571f+.329f*j;
    g.cyl(j==0?int(BRASS):int(IRON),{-14,y,-5.87f},{14,y,-5.87f},.123f,j?pine:brass,14);
    for(int k=-4;k<=4;k++)g.sweep(IRON,{k*2.847f,y,-5.87f},Y,Z,.134f,.038f,mint,15,6);
 }
 for(int side:{-1,1}){
    float x=side*5.368f;
    g.box(IRON,{x,0,-4.633f},{.451f,16,.38f},pine,.042f);
    g.box(IRON,{x,0,-4.419f},{.638f,16,.091f},mint,.028f);
    for(int k=-7;k<8;k++)g.bolt({x,k*.568f,-4.371f},.067f,gun);
    g.box(IRON,{x,-2.148f,.016f},{3.11f,.562f,4.141f},mint,.071f);
    g.box(IRON,{x,-1.911f,.016f},{3.231f,.142f,4.182f},chipped,.046f);
    g.box(WIPE,{x,-2.133f,2.107f},{3.018f,.217f,.039f},straw);
    g.box(IRON,{x,-3.481f,.059f},{2.791f,2.209f,3.76f},pine,.142f);
    for(int j=0;j<6;j++)g.box(IRON,{x, -2.652f-j*.228f,1.933f},{2.32f,.111f,.172f},deep,.039f);
    for(float dx:{-.879f,.873f})g.bolt({x+dx,-2.131f,2.13f},.061f,steel);
    V apex=v(3.161f*side,3.31f,-4.16f);
    g.cyl(IRON,apex,apex+Y*4.61f,.034f,deep,11);
    g.lathe(IRON,apex,{{.076f,.279f},{.182f,.261f},{.196f,.043f},{.439f,-.101f},{.571f,-.166f},{.571f,-.24f}},mint,36);
    g.orb(NEON,apex-Y*.251f,{.387f,.131f,.387f},v(359,283,189),17);
 }
}
}
void shaft(Stage& d){
 using namespace whirl;
 float f=elapsed(d.frame);
 float pull=s(-8,53,f),step=s(92,146,f),orbit=s(2,114,f);
 V target=v(-1.61f*(1-pull)+.241f*step,.04f+.213f*(1-pull),0);
 float pan=.524f-.118f*orbit-.726f*s(91,144,f);
 float tilt=.216f-.142f*pull+.066f*step;
 V view=v(sinf(pan)*cosf(tilt),sinf(tilt),cosf(pan)*cosf(tilt));
 float size=10.79f+2.616f*pull-3.699f*step;
 d.view(target+view*(16.61f-1.527f*step),target,size,target,19.7f,.061f*(1-pull)-.023f*orbit);
 d.keep=1.57f;
 d.method=whirl::paint;d.expose=strobe;
 d.sun(v(-.59f,.961f,.713f),O,13.421f);
 d.sky=rgb(0xffdda8);d.ground=rgb(0x503b26);d.key=v(1.046f,.916f,.717f);d.edge=v(.584f,.563f,.433f);
 d.fogAmount=.14f;d.fogColour=rgb(0x4a6965);d.fill=.147f;d.ambient=.218f;
 d.grain=2.43f;d.vignette=.641f;d.bloom=.077f;d.softness=.067f;
 Rig g{d};shop(g);
 for(int sign:{-1,1}){pillow(g,sign,f);shoe(g,f,sign);}
 grit(g,f);
}
