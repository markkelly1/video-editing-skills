#pragma once
#include "film.hpp"
namespace flight{
const V key=norm(V(.62,.395,-.55));
V haze(.243f,.275f,.31f);
V sky(V d){
 float x=atan2f(d.x,-d.z),y=d.y;
 float a=3.8f*x+8,b=10.4f*y+32;
 float bulk=fb(a,b,6)+.28f*fb(4*a,3*b,4);
 float cloud=S(.41,.78,bulk)*S(-.03,.11,y);
 float bleach=1-S(.00,.31,y);
 V c=mix(V(.024,.072,.143),V(.217,.302,.425),bleach);
 float glow=S(.47,1,dot(key,d));
 V slant=mix(V(.452,.376,.309),V(.089,.118,.152),S(.46,.93,bulk));
 c=mix(c,slant,cloud);
 c+=V(1.28,.8,.39)*(glow*glow*1.3f+.15f)*bump((bulk-.516f)*15)*S(0,.18,y);
 c+=V(.95,.49,.194)*sq(glow)*(.13f+.86f*S(.32,.77,y))*(1-.72f*cloud);
 c+=V(.42,.236,.094)*bump((y-.021f)*16)*(.42f+.62f*glow);
 return mix(V(.272,.298,.349),c,S(-.011,.032,y));
}
void airfield(Frame &f,V plane,float t){
 int W=f.w,H=f.h;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int k=y*W+x;
   V ray=f.ray(x+.5f,y+.5f);
   if(ray.y>=-.002f){f.c[k]=sky(norm(ray));continue;}
   float depth=-f.eye.y/ray.y;
   V p=f.eye+ray*depth; float u=p.x,v=p.z;
   float asphalt=.064f+.058f*n2(u*.16f,v*.15f)+.029f*n2(u,v*8);
   V c=V(.94,.91,.9)*asphalt;
   if(fabsf(v)<.32f && fr(u*.028f)<.56)c=V(.58,.535,.465);
   // Paint worn aiming marks on the near half of the strip. Their shorter
   // distance to the lens makes a second, faster layer under the long pan.
   if(fabsf(v-7.95f)<1.72f&&fr((u+11.f)/33.f)<.29f)
     c=mix(c,V(.62f,.57f,.49f),.86f-.30f*n2(u*1.2f,v*12));
   if(fabsf(fabsf(v)-17.9f)<.23)c=V(.67,.64,.57);
   if(abs(v)>18){
     c=V(.125,.106,.049)*(.44f+.9f*n2(.13f*u,.7f*v)+.32f*n2(u,9*v));
     if(abs(v+65)<7)c=V(.16,.155,.146);
   }
   V d=p-(plane-key*(plane.y/key.y));
   c*=1-.72f*bump(d.x/8)*bump(d.z/5);
   f.c[k]=mix(c,haze,1-expf(-depth*.0011f));f.depth[k]=depth;
 }
 auto col=[&](V p,V b){return mix(b,haze,1-expf(-.00095f*len(f.eye-p)));};
 auto visible=[&](V p,float r){
  V v=f.view(p);return v.z>5&&fabsf(v.x)<v.z*W*.5f+f.focal*r*1.2f;
 };
 for(int i=0;i<500;i++){
  // A tree, hangar or van keeps its own seed when another leaves the frustum.
  RNG rng{3321u+unsigned(i)*3u};
  float x=-1700.f+i*6.8f,z=rng(-490,-385),h=rng(4,13);
  V p(x,h,z);if(!visible(p,16))continue;
  V b=col(p,V(.028,.045,.033)*rng(.5,1.3));f.box(p-Y*8,{5,8,2},b);
  f.ball(p,X*6,Y*4,Z*4,[&](V,V n){return b*(.98f+.08f*n.y);},8,5);
 }
 for(int i=-28;i<=28;i++){
  RNG rng{4821u+unsigned(i+28)*17u};
  float x=42*i+rng(-4,4),z=rng(-280,-173),h=rng(6,13),wide=rng(10,20);
  V p(x,h*.5f,z);if(!visible(p,40))continue;
  V c=col(p,V(.308,.305,.289)*rng(.5,1.1));
  V deep=col(p,V(.028,.049,.066));
  f.box(p,{wide,h*.5f,11},c);
  f.box(p+Y*(h*.5f),{wide+.3f,.35f,11.6f},deep*1.2f);
  if(i%3==0)f.box(p+Y*(h*.5f+2),{wide*.3f,1.7f,3},c);
  int n=1+int(wide/4);
  for(int j=0;j<n;j++){
    V bay=p+X*(wide*((2*j+1.f)/n-1.f))+Z*11.1f;
    f.box(bay,{wide/n*.88f,h*.418f,.08},deep*rng(.85,1.4));
    f.box(bay+Y*(h*.185f)+Z*.22f,{wide/n*.86f,.22,.1},c*1.2f);
  }
  if(i%5==4){
   for(int j=0;j<6;j++){
    V w=p+X*((j-2.5f)*wide*.31f)+Z*11.5+Y*(h*.36f);
    f.box(w,{wide*.108f,.29f,.1},V(1.53,.69,.113));
   }
  }
  if(i%3==0){
    V m=p+X*wide+Z*14;float mast=rng(13,24);
    f.line(m,m+Y*mast,.31,col(m,.04));
    f.box(m+Y*mast,{1.7,.68,.36},col(m,.11));
    for(int j=-2;j<=2;j++)f.box(m+Y*mast+X*(j*.63f)+Z*.44f,{.25,.24,.1},V(4.6,2.42,.63));
  }
 }
 for(int i=-32;i<=32;i++){
  RNG rng{6388u+unsigned(i+32)};
  V p(i*14,0,-98-fabsf(6*sinf(i*1.3f)));if(!visible(p,12))continue;
  V c=col(p,V(.05,.076,.093));
  f.line(p,p+Y*2.5f,.036,c);f.line(p+Y*2,p+Y*2+X*14,.041,c);
  if(i%4==1){
   for(int j=0;j<7;j++)f.box(p+Y*(.4f*j+.2f),{.195,.2,.2},j&1?rgb(0xb2311f):V(.8));
  }
  if(rng()<.27f){
   V k=p+Z*16;
   f.box(k+Y*.9f,{2.7,.64,1},col(k,V(.34,.31,.22)));
   f.box(k+Y*1.58f+X*1.45f,{.96,.58,1},col(k,V(.17,.17,.15)));
   for(float d:{-1.6f,1.6f})f.box(k+Y*.41f+X*d,{.5,.41,1.1},c*.71f);
  }
 }
 for(int i:{-2,-1,0,1}){
  V base(i*184.f-110,0,-249);if(!visible(base,22))continue;
  V c=col(base,V(.31,.284,.242)),glass=col(base,V(.034,.072,.093));
  f.box(base+Y*13,{3.4,13,3.4},c);
  f.box(base+Y*21,{6,.64,6},c);
  f.box(base+Y*24,{5.64,2.4,5.64},glass);
  for(int j=-4;j<=4;j++)f.line(base+Y*21.5f+X*(1.28f*j)+Z*5.8,base+Y*26.5f+X*(1.4f*j)+Z*6.45,.082f,c);
  f.box(base+Y*26.5f,{6.57,.45,6.57},c);
  f.line(base+Y*27,base+Y*36,.18,c);
  f.box(base+Y*35,{2,.25,.25},glass);
 }
 for(int i=-4;i<=4;i++){
   V p(i*134.f+44,0,-81);
   if(!visible(p,15))continue;
   for(int j=0;j<14;j++)f.box(p+Y*(.76f*j+.38f),{.21,.38,.21},j&1?V(.59,.558,.467):rgb(0xa63918));
   for(int j=0;j<7;j++)f.tube(p+Y*10.6f+X*(.51f*j),p+Y*10.6f+X*(.51f*(j+1)),.42f-.034f*j,.386f-.034f*j,[&](V,V n,float){return (j&1?V(.65,.59,.51):V(.91,.165,.049))*(.6f+.38f*n.y);},8);
  }
 for(int i=-4;i<=4;i++){
   V p(i*42+13.f,0,17);if(!visible(p,2))continue;
   f.box(p+Y*.32,{.086,.32,.086},V(.12,.116,.091));
   f.box(p+Y*.69,{.12,.08,.12},V(12,1.18,.066));
 }
 for(int i=-14;i<=14;i++){
   V p(i*14.75f+4.5f,.19f,9.3f);if(!visible(p,2))continue;
   f.box(p,{.115f,.19f,.113f},V(.081f,.068f,.027f));
   f.box(p+Y*.20f,{.14f,.074f,.134f},V(9.8f,3.91f,.48f));
 }
}
struct Jet{
 Frame &f;V o;float bank,pitch,t;
 V rot(V p){return p.rx(bank).rz(pitch);}
 V wp(V p){return o+rot(p);}
 V inv(V p){return (p-o).rz(-pitch).rx(-bank);}
 V paint{.252,.28,.31},dark{.028,.038,.054},orange{.66,.079,.016},steel{.15,.143,.141};
 V shade(V p,V n,V color,float glint=.16f){
   V w=wp(p),v=norm(f.eye-w);
   n=rot(n);float ndl=dot(n,key);
   float h=sat(dot(norm(key+v),n));
   float panel=(.94f+.09f*n2(p.x*3.7,p.y*4+p.z*2));
   float ao=.96f-.45f*bump((fabsf(p.z)-.93f)*1.4f)*bump((p.x+1)*.26f);
   ao*=1-.35f*bump((fabsf(p.z)-1.07f)*2.f)*bump((p.x+5)*.83f)*bump((p.y-.48f)*2.f);
   ao*=1-.42f*bump((fabsf(p.z)-.58f)*1.9f)*bump((p.x-3.38f)*.64f)*bump((p.y-.49f)*2.f);
   V soft=mix(V(.112,.095,.077),V(.379,.477,.615),sat(.5f+n.y*.67f));
   V col=color*(soft*ao+V(2.72,1.91,1.08)*(max(ndl,0.f)*ao))*panel;
   col+=V(1,.85,.68)*(glint*(2.6f*powf(h,68)+13.f*powf(h,450)));
   V r=refl(-v,n);
   float fresnel=.048f+.51f*f5(1-sat(dot(n,v)));
   col+=V(.44,.494,.546)*(fresnel*S(-.06,.27,r.y)*(.41f+.53f*S(.08,.135,r.y)));
   col+=V(.172,.104,.046)*fresnel*bump(r.y*22.f);
   return mix(col,V(.193,.246,.312),.008f+.00022f*len(w-f.eye));
 }
 void line(V a,V b,float r,V c){f.line(wp(a),wp(b),r,c);}
 void tube(V a,V b,float r,float q,V color,int n=16){
  f.tube(wp(a),wp(b),r,q,[&](V p,V N,float x){return shade(inv(p),N.rz(-pitch).rx(-bank),color);},n);
 }
 struct Ring{float x,y,z,h,w;};
 void shell(vector<Ring> rings,V color,int n=40,float exponent=1,float spec=.17f){
   int m=rings.size()-1;
   auto body=[&](int i,float a){
    Ring r=rings[clamp(i,0,m)];
    auto pw=[&](float x){return sign(x)*powf(fabsf(x),exponent);};
    return V(r.x,r.y+r.h*pw(cosf(a)),r.z+r.w*pw(sinf(a)));
   };
   f.mesh(n,m,[&](float u,float v){
    int j=lroundf(v*m);float a=TAU*u;
    V p=body(j,a),normal=norm(cross(body(j,a+.018f)-body(j,a-.018f),body(j+1,a)-body(j-1,a)));
    V col=color;
    if(p.x>7.03f)col=V(.134,.145,.15);
    if(p.x>1.44f&&p.x<7.82f&&p.y>.197f+(p.x-5)*.024f)col*=.325f;
    if(p.x< -3.93f&&p.x>-6.71f&&fabsf(p.z)>.68f)col*=.77f;
    if(p.x< -6.75f)col*=.72;
    return f.pt(wp(p),shade(p,normal,col,spec));
   });
 }
 // Closed, tapered aerofoil swept back towards the tips.
 void foil(V start,V end,float ca,float cb,float th,V n,V base,bool fin=false,bool main=false){
  V span=end-start;int N=116,M=84;
  auto coord=[&](float u,float v,float side){
   float chord=mix(ca,cb,v);
   float hump=th*(1-.68f*v)*(1.44f*sqrtf(u)*(1-u)+.011f);
   return mix(start,end,v)-X*(chord*u)+n*(hump*side);
  };
  for(float side:{1.f,-1.f})f.mesh(N,M,[&](float u,float v){
   V p=coord(u,v,side);
   V a=coord(min(1.f,u+.015f),v,side)-coord(max(0.f,u-.015f),v,side),b=coord(u,v+.015f,side)-coord(u,v-.015f,side);
   V N=norm(cross(a,b));if(dot(n,N)*side<0)N=-N;
   V c=base;
   if(u<.056f)c*=.67;
   if(main){
    c*=.96f+.055f*n2(u*20,v*24);
    if(v>.87f)c=orange;
    if((v>.774f&&v<.807f)||(v>.91f&&v<.96f))c=dark;
    if(u<.094f)c=steel;
    if(u>.41f&&u<.43f&&v<.77f)c*=.55f;
    if(v>.34f&&v<.37f&&u<.68f)c*=.69f;
    if(v>.59f&&v<.68f&&u>.28f&&u<.49f)c=dark;
    if(v>.61f&&v<.66f&&u>.31f&&u<.47f)c=V(.44f);
   }
   if(fin){
    c=V(.044,.064,.103);
    if(v>.86f || (v>.12f+.44f*u&&v<.26f+.44f*u))c=orange;
    if(v>.77f&&v<.83f)c=V(.69,.67,.61);
   }
   if(u>.78f)c*=.79f;
   return f.pt(wp(p),shade(p,N,c));
  });
  for(float side:{1.f,-1.f}){
   V c=dark*1.11f;
   line(coord(.765f,.27f,side),coord(.765f,.97f,side),.012f,c);
   line(coord(.76f,.37f,side),coord(.99f,.37f,side),.013f,c);
   if(main)line(coord(.08f,.55f,side),coord(.77f,.55f,side),.014f,c);
  }
 }
 void build(){
  shell({{-8.05f,.03,0,.07,.08},{-7.5f,.03,0,.27,.36},{-6.5f,.05,0,.49,.51},{-4,.07,0,.66,.69},{-2,.08,0,.76,.85},{0,.04,0,.81,1.04},{1.5,.03,0,.825,.99},{3,.01,0,.815,.878},{4.45,.02,0,.776,.79},{5.35,.01,0,.715,.727},{6.21,-.045,0,.632,.634},{7.02,-.113,0,.51,.492},{7.1,-.12,0,.503,.486},{7.82,-.199,0,.375,.36},{8.44,-.28,0,.226,.207},{9.16,-.365,0,.018,.018}},paint,48);
  tube({9.12,-.36,0},{9.67,-.409,0},.027,.008,dark);
  for(float k:{-1.f,1.f}){
   shell({{-7.58,-.042f,.839f*k,.61,.614},{-6.56,-.04f,.829f*k,.697,.691},{-5.3,-.02f,.84f*k,.75,.789},{-3,.015f,.857f*k,.753,.845},{-1,-.047f,.895f*k,.709,.821},{.7,-.125f,.931f*k,.625,.707},{1.4,-.165f,.919f*k,.578,.634},{1.48,-.165f,.919f*k,.572,.629}},paint,44,.76f);
   // Split inlet, rim, recessed throat.
   V inlet(1.49f,-.166f,.923f*k);
   f.ball(wp(inlet),rot(X*.047f),rot(Y*.533f),rot(Z*.598f),[](V,V){return V(.018,.027,.035);},28,14);
   for(float side:{-1.f,1.f})line(inlet+V(.05f,-.49f,side*.484f),inlet+V(.18f,.48f,side*.484f),.065f,paint*.85f);
   foil({3.56,.18f,.56f*k},{-.72f,.095f,2.48f*k},4.94,2.83,.106,Y,paint);
   foil({1.13f,.15f,.95f*k},{-3.51f,-.12f,6.15f*k},6.51,1.21,.264,Y,paint,false,true);
   foil({-4.73f,.015f,.86f*k},{-7.33f,-.04f,3.97f*k},3.53,1.31,.123,Y,paint*.91f);
   foil({-3.72f,.44f,1.049f*k},{-6.57f,3.44f,1.893f*k},4.327,1.407,.179f,norm(V(0,-.274,k)),dark,true);
   line({-6.53f,3.46f,1.903f*k},{-8.04f,3.46f,1.903f*k},.043,dark);
   V tip(-4.4f,-.11f,6.16f*k);
   tube(tip-X*.97f,tip+X*.95f,.064,.085,dark);
   tube(tip+X*.95f,tip+X*1.23f,.085,.004,paint);
   for(float h:{.0f,.37f}){
      V lug(-1.8f-h*3.1f,-.15f, k*(2.682f+h*3.32f));
      foil(lug,lug-Y*.47f,1.33,.82,.057,Z,paint);
   }
   V nozzle(-7.46f,-.045f,k*.839f);
   tube(nozzle+X*.46f,nozzle-X*1.12f,.663,.513,steel,40);
   for(int i=0;i<24;i++){
    auto vec=[&](int j){return V(0,cosf(TAU*j/24),sinf(TAU*j/24));};
    V a=vec(i),b=vec(i+1),c=shade(nozzle,(a+b)*.5f,steel*(i%2?.69:1.f),.3);
    f.quad(wp(nozzle+a*.662),wp(nozzle+b*.662),wp(nozzle-X*1.17+b*.526),wp(nozzle-X*1.17+a*.526),c);
    line(nozzle+a*.664,nozzle-X*1.17+a*.529,.012,dark);
    f.tri(wp(nozzle-X*1.178),wp(nozzle-X*1.177+a*.505),wp(nozzle-X*1.177+b*.505),V(.073,.034,.011));
   }
   for(int i=0;i<6;i++){
     float r=.46f-.071f*i;
     f.ball(wp(nozzle-X*(1.182f+.008f*i)),rot(X*.007f),rot(Y*r),rot(Z*r),[&](V,V n){return V(4.1,1.41,.22)*(.18f+.22f*i)*(.74f+.22f*n.y);},24,12);
   }
   line({-6.61f,-.14f,1.55f*k},{-.11f,-.29f,1.72f*k},.016,dark);
   for(int j=0;j<10;j++){
    float x=-5.25f+j*.089f;
    line({x,.033f,1.65f*k},{x+.081f,.346f,1.586f*k},.015f,dark*.7f);
   }
   // Changing-radius panel bands and flush fasteners.
   for(auto r : vector<Ring>{{6.21,-.045,0,.633,.635},{7.02,-.113,0,.512,.494},{5.35,.01,0,.716,.728},{3,.01,0,.818,.882},{4.45,.02,0,.778,.792}}){
     auto p=[&](float a){return V(r.x,r.y+r.h*cosf(a),r.z+r.w*sinf(a)*k);};
     for(int i=0;i<34;i++)line(p(PI*i/34),p(PI*(i+1)/34),.008,dark);
   }
   for(int i=0;i<20;i++){
    float x=4.16f+.118f*i;
    line({x,-.045f,.034f*k+(.797f-.093f*(x-4.16f))*k},{x,-.032f,.034f*k+(.797f-.093f*(x-4.16f))*k},.011f,dark);
   }
   // Rescue chevron and panel breaks.
   for(int j=0;j<5;j++){
    float x=4.18f+j*.22f;
    line({x,-.007f,(.85f-.064f*j)*k},{x+.045f,.233f,(.844f-.064f*j)*k},.024,orange);
   }
   line({5.46f,.083f,.739f*k},{3.55f,.224f,.843f*k},.027,dark);
   line({3.6f,-.154f,.841f*k},{4.78f,-.189f,.768f*k},.017f,orange*1.45);
   for(int j=0;j<5;j++)line({3.94f+j*.128f,-.278f,.811f*k},{3.94f+j*.128f,-.386f,.787f*k},.019f,dark);
  }
  // Canopy framing follows a double curvature.
  auto glass=[](float u,float v){
   float a=TAU*u,b=PI*v,rad=sinf(b);
   return V(3.54f+cosf(b)*2.046f,.565f+.831f*cosf(a)*rad,.638f*sinf(a)*rad);
  };
  f.ball(wp({3.54,.56,0}),rot(X*2.174f),rot(Y*.401f),rot(Z*.684f),[&](V p,V n){return shade(inv(p),n.rz(-pitch).rx(-bank),dark*.57f);},46,24);
  f.mesh(68,64,[&](float u,float v){
    V p=glass(u,v);V n=norm((p-V(3.54,.565,0))*V(.25,1.447,2.457));V view=norm(f.eye-wp(p)),r=refl(-view,rot(n));
    float coat=f5(1-sat(dot(rot(n),view)));
    V g=mix(V(.004,.008,.012),V(.047,.112,.178),S(-.204,.85,r.y))+V(.427,.336,.135)*coat;
    g+=V(.195,.16,.094)*bump((r.y-.068f)*11.4f)*(.71f+.29f*sinf(r.x*18));
    if(p.x<2.43f||p.x>5.39f)g*=.48f;
    g+=V(22,16,8)*powf(sat(dot(r,key)),96.f);
    float q=bump((p.x-3.91f)*4.4f)*bump((p.y-1.146f)*9.f);
    if(p.y<.834f+.04f*(p.x-3.2f))g*=.21f;
    q*=S(.835,1.24,p.y);
    g+=V(.775,.59,.411)*q;
    g+=V(.55,.37,.17)*bump((p.y-.97f)*32.f)*bump((p.x-4.01f)*4.f);
    return f.pt(wp(p),g);
  });
  for(float v:{.155f,.317f,.717f,.786f})for(int i=-20;i<20;i++)
   line(glass(i/80.f,v),glass((i+1)/80.f,v),.038f,dark);
 }
};
// The minimum bank precedes the pressure bloom. The wingtip history must
// inherit the exact same roll to keep both trails attached through the turn.
float rollAt(float t){
 return .28f+.28f*cosf(5.8f*t)+.89f*S(.468f,.837f,t)
   -.12f*bump((t-.313f)/.081f)+.227f*bump((t-.494f)/.109f);
}
void draw(int w,int h,int frame){
 float t=frame/143.f;
 float x=(t-.489f)*185;
 float rise=max(0.f,x-13);
 float y=5.24f+.000142f*x*x+.00297f*rise*rise;
 V o{x,y,0};
 float pitch=.019f+.000284f*x+.00594f*rise;
 float bank=rollAt(t);
 float twitch=.09f*sinf(31*t)+.047f*sinf(64*t);
 V eye(0,1.52f,52.f),at=o+V(1.06f-.018f*x+.23f*sinf(13*t),.38f+twitch-.41f*sinf(9*t),0);
 float lens=2.34f-.27f*S(.22,.46,t)+.26f*S(.62,.83,t);
 Frame bg(w,h);bg.aim(eye,at,lens,Y,.009f*sinf(15*t)+.003f*sinf(36*t));
 airfield(bg,o,t);
 float rate=sq(52/len(eye-o));
 int smear=max(1,int((10.f*w/1024)*rate));
 bg.blur(smear,0);bg.blur(max(1,smear/2),0);
 // A wider streak for the asphalt and edge lights, leaving the skyline crisp.
 Buffer runway=bg;
 runway.blur(max(1,int(16.f*w/1024*rate)),0);
 for(int i=0;i<w*h;i++)bg.c[i]=mix(bg.c[i],runway.c[i],S(145,48,bg.depth[i]));
 Frame f(w*2,h*2);f.aim(eye,at,lens,Y,.009f*sinf(15*t)+.003f*sinf(36*t));
 Jet j{f,o,bank,pitch,t};j.build();
 Frame sun(1280,1120);sun.aim(o+key*146.f,o,7.41f);
 Jet shadows{sun,o,bank,pitch,t};shadows.build();
 // The airframe casts on itself. Reproject to a second lens along the sun.
 for(int v=0;v<f.h;v++)for(int u=0;u<f.w;u++){
  int i=u+f.w*v;
  if(f.depth[i]>500)continue;
  V point=eye+f.ray(u+.5f,v+.5f)*f.depth[i];V ls=sun.project(point);
  if(ls.x<3||ls.x>sun.w-4||ls.y<3||ls.y>sun.h-4)continue;
  float shade=0;
  for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
    int index=(int(ls.y)+y)*sun.w+int(ls.x)+x;
    shade+=S(.064f,.23f,ls.z-sun.depth[index])*.04f;
  }
  f.c[i]*=mix(V(1),V(.345,.452,.589),shade);
 }
 Buffer b(w,h);
 float vapor=S(.208,.461,t)*(1-S(.544,.763,t));
 V eyeL=j.inv(eye);
 for(int v=0;v<h;v++)for(int u=0;u<w;u++){
    V ray=bg.ray(u+.5f,v+.5f);
    V d=ray.rz(-pitch).rx(-bank);
    float q0=-dot(eyeL,d)/dot(d,d);
    V local=eyeL+d*q0;
    float radial=local.z*local.z+local.y*local.y;
    float farHeat=S(.037f,-.038f,ray.y);
    float hot=bump((local.y-.02f)/1.42f)*S(-7,-12,local.x);
    float heat=(1.04f*farHeat+5.4f*hot)*w/1024;
    V back=bg(u,v);
    if(heat>.025f){
     float i=u*8.f/w,j=v*24.f/w;
     back=bg.sample(u+heat*(n2(i*8+32*t,j*7)-.5f),v+heat*((n2(i*14-7*t,j*4)-.5f)+.6f*(n2(i*4,j*5+79*t)-.5f)));
    }
    V c{};float z=1e6;
    for(int a=0;a<2;a++)for(int l=0;l<2;l++){
      int k=(v*2+l)*f.w+u*2+a;z=min(z,f.depth[k]);
      c+=f.depth[k]<500.f?f.c[k]:back;
    }
    c*=.25f;
    if(local.x< -3&&radial<90){
      for(float k:{-1.f,1.f}){
       V c0(-8.64f,-.045f,k*.839f);
       float q=-dot((eyeL-c0)*V(.048,1,1),d)/dot(d*V(.048,1,1),d);
       V p=eyeL+d*q-c0;
       if(q<z&&p.x<0){
         float r=sqrtf(p.y*p.y+p.z*p.z);
         c+=V(2.11,.46,.088)*bump((p.x+.38f)/1.67f)*bump(r*2.61f);
         c+=V(.454,.219,.274)*bump(p.x/3)*bump(r*1.84f)*(.62f+.3f*cosf(4*p.x));
       }
      }
    }
    // The two tip trails follow the banking path of the aircraft, in metres.
    if(!control&&t>.302f&&local.x<8){
     for(float sign:{-1.f,1.f}){
      float q=(sign*6.16f-eyeL.z)/d.z;
      V p=eyeL+q*d;
      if(p.x>=-4.96f||p.x< -49.f)continue;
      float dt=(p.x+5.1f)/185.f;
      float tp=t+dt;
      float da=rollAt(tp)-bank;
      V k=V(0,-.11f,sign*6.16f).rx(da);
      float dist=-5.1f-p.x;
      k.y+=.00241f*sq(dist)*S(.5f,.766f,t)+.052f*dist*(n2(.23f*p.x+25*t,sign*14)-.5f);
      q=(k.z-eyeL.z)/d.z;p=eyeL+q*d;
      if(q>z)continue;
      float radius=.037f+dist*.018f;
      float amount=bump((p.y-k.y)/radius)*S(0,.97,dist)*expf(-dist*.102f);
      amount*=S(.32,.56,t)*mix(.28f,.769f,S(.54,.78,t))*(.92f+.13f*sinf(p.x*4+121*t));
      c=mix(c,V(1.05,.948,.79),amount);
     }
    }
    if(!control&&vapor>.001f&&local.x<9&&local.x>-16&&fabsf(local.y)<11){
      float a=max(0.f,q0-11),e=min(z,q0+11);
      float T=1;V sum{};
      float step=.252f;
      float phase=hash1(u+v*w);
      for(float q=a+step*phase;q<e;q+=step){
        V p=eyeL+d*q;
        if(p.x< -8.8f||p.x>2.8f)continue;
        float r=sqrtf(sq(p.z)+sq(p.y));
        float span=2.11f-p.x;
        float bnd=span*(.74f+.37f*vapor)-r;
        if(bnd< -1.4f||r>8.9f||r<.88f)continue;
        V fp=p*V(.475,.765,.765)+V(37*t,31,44);
        float noise=.66f*noise3(fp)+.25f*noise3(fp*2.87f)+.09f*noise3(fp*8.33f)-.5f;
        // Correlated scallops break up the outer lip of the condensation
        // without detaching it from the wing root or clouding the canopy.
        float curl=noise3(p*V(.37f,.63f,.63f)+V(11.f*t,13.f,-4.8f*t))-.5f;
        float dist=bnd+noise*1.92f+curl*(1.35f*S(1.9f,5.4f,r));
        float density=S(-.34f,.31f,dist)*(1-S(.27f,1.98f,dist));
        density+=.117f*S(.4,1.9,dist)*S(-7.7,-2.7,p.x);
        density*=S(1,2.44,r)*S(6.28f*vapor+noise*4.22f+curl*2.04f+.91f,3.33f*vapor+.28f,r);
        density*=.78f+.38f*S(-.27f,.21f,curl);
        density*=S(.09f,1.12f,eye.y+q*ray.y);
        if(density<=0)continue;
        float alpha=sat(.217f*density*vapor*(1+noise*1.71f));
        float edge=sat((p.y*.65f+p.z*.37f)/r+.32f+noise*.36f);
        V scatter=mix(V(.165,.239,.327),V(1.63,1.22,.865),edge);
        sum+=scatter*(alpha*T);T*=1-alpha;
        if(T<.022f)break;
      }
      c=c*T+sum;
      c+=V(.172,.113,.056)*(1-T)*S(.14,.92,dot(norm(ray),key));
    }
    float lensglow=bump((dot(norm(ray),key)-1)*16.f);
    c+=V(.243,.125,.052)*lensglow;
    b(u,v)=c;
 }
 b.glow(.132,roundf(.018f*w),.52,V(1,.77,.58));
 b.glow(.057,roundf(.074f*w),.26,V(1,.71,.55));
 Grade gr;gr.exposure=1.07f;gr.satn=1.18f;gr.grain=.0075f;gr.fall=.26f;
 gr.shadows=V(.006,.012,.023);gr.print(b,frame);
}
}
