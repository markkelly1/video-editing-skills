// The second arrow cuts the first from the nock down. Each stave is a
// finite arc of constant length. The short faces are exposed only as the
// point parts them. Shafts and feathers occupy one shared object space.
#pragma once
#include "lens.hpp"
#include "aperture.hpp"
namespace gild{
enum Surface { Lacquer=1,Leaf,Pith,Target,Metal,Silk,Wall,Blade };
const V black=col(0x120f13), cinnabar=col(0xd12616),deeper=col(0x690e16),green=col(0x133731),rim=col(0xe8ad40),ivory=col(0xffeabc);
const V light=unit(V(-.44f,.85f,-.49f));
constexpr float LENGTH=.75f, STRIKE=47, STOP=98;
struct Arc{
 V p,x,n,b;
 V at(float r,float a)const{return p+(n*cosf(a)+b*sinf(a))*r;}
};
struct Shot{
 Lens& l;
 float t,f,elapsed,tip,front,focus,roll;
 Shot(Lens& l,int frame):l(l),f(frame){
  t=f/143;
  elapsed=f-STRIKE;
  float amp=elapsed>0?ease(STRIKE,STOP,f):0;
  tip=elapsed<0?LENGTH-.0112f*elapsed+.00024f*sq(elapsed):
    mix(LENGTH,-.034f,sat(elapsed/(STOP-STRIKE)));
  // instantaneous distance between the cutting edge and its crack
  front=std::clamp(tip-.042f*ease(-.03f,5.f,elapsed),.009f,LENGTH);
  float inspect=rise(f,-7,42,50,105);
  float lean=ease(56,114,f),settle=ease(95,143,f);
  float at= -.325f-.403f*inspect+.068f*lean-.116f*settle;
  at=mix(at,-tip-.067f,rise(f,49,63,77,105)*.51f);
  float range=1.39f-.96f*inspect-.19f*lean+.085f*settle;
  float view= .56f-.31f*ease(3,40,f)+.22f*lean+.19f*settle;
  float cant=.146f*cosf(t*5.03f)+.063f*sinf(t*9);
  float hit=max(f-STOP,0.f);
  float jolt=.032f*expf(-hit*.3f)*sinf(hit*1.64f);
  V aim=V(at,.004f+.016f*sinf(6*t)+jolt,-.016f);
  V eye=aim+range*unit(V(-sinf(view),.06f+.14f*sinf(t*7+.4f),-cosf(view)));
  l.cam=Camera(l.w,l.h,eye,aim,40.f,cant+jolt*.84f);
  focus=len(eye-V(mix(-.054f,at,ease(0,28,f)),0,0));
  focus=mix(focus,len(eye-V(-.215f,0,0)),ease(92,143,f));
  roll= .43f+1.65f*(tip-.28f)+.12f*sinf(t*4);
 }
 V shine(V p,V n,V c,float gloss=.19f)const{
  V d=unit(l.cam.eye-p);
  float key=dot(n,light),bounce=sat(-n.y),view=sat(dot(d,n));
  float sun=sat(.18f+.82f*key);
  float edge=powf(1-view,3);
  V r=::bounce(-d,n);
  float screen=.16f*ease(.11f,.0f,ring(r.x*1.94f))+.57f*rise(r.y,.14f,.22f,.51f,.64f)+powf(sat(dot(r,light)),22);
  if(control)screen=0;
  return c*(V(.36,.28,.25)+sun*V(.87,.82,.74)+bounce*V(.28,.13,.05))+
    V(1,.76,.44)*(screen*gloss+.13f*edge)+V(.18,.21,.24)*sq(edge)*.3f;
 }
 V gold(V p,V n,float seed=.75f)const{
  if(control)return rim*.86f;
  V d=unit(l.cam.eye-p),r=::bounce(-d,n);
  float lambert=sat(dot(n,light));
  float window=rise(r.x,-.69f,-.51f,.17f,.29f)*ease(-.84f,.0f,r.y);
  float glaze=.7f*window+powf(sat(dot(r,light)),9);
  float sheen=.16f+.33f*lambert+.28f*seed+.32f*glaze;
  return mix(col(0x632a09),col(0xffce5c),sat(sheen*1.13f))+V(1,.91,.69)*max(0.f,(sheen-.76f)*1.15f);
 }
 void ornament(V a,V b,float ra,float rb,V tone,int mat=Lacquer,int n=14){
  l.tag=mat;
  l.tube(a,b,ra,rb,[&](V p,V n,float,float){return mat==Leaf?gold(p,n):shine(p,n,tone,.41f);},n,1,true);
 }
 void setting(){
  // A deep leaf screen divided by ridges of smoke-dark lacquer. The leafy
  // sprays on this side of the screen cast their own changing silhouettes.
  l.tag=Wall;
  for(int i=-10;i<11;++i){
   V p(-.18f+i*.273f,-2.5f,1.64f+(i&1)*.059f);
   V side(.273f,0,i&1?-.059f:.059f);
   l.face(p,p+side,p+side+5*Y,p+5*Y,i&1?col(0xcc812a):col(0xf1b748));
  }
  Rng rng{3776};
  for(int i=-6;i<7;i++){
   V p(i*.37f-1,-1.57f,rng(.57f,1.46f));
   V delta=V(.23f*sinf(i*4.8f+t*.29f),2.95f,.1f);
   float r=rng(.019f,.043f);
   for(int j=0;j<7;j++){
    V a=p+delta*(j/7.f),b=p+delta*((j+1)/7.f);
    ornament(a,b,r*.97f,r*.91f,green,Lacquer,8);
    ornament(a,a+.014f*Y,r*1.06f,r*.97f,rim,Leaf,8);
    for(int side:{-1,1}){
     V root=b,end=b+V(side*rng(.08f,.37f),rng(-.09f,.23f),rng(-.05f,.17f));
     ornament(root,end,.005f,.001f,green,Lacquer,5);
     for(int n=0;n<6;n++){
      V base=mix(root,end,rng(.24f,1));
      V bend(rng(-.24f,.24f),rng(-.25f,.14f),rng(-.1f,.1f));
      bend.y+=.024f*sinf(7*t+i+n*.91f);
      V v=unit(cross(bend,V(-.22f,0,1)))*.018f;
      V mid=base+.4f*bend+Y*.061f;
      V tone=mix(col(0x052620),col(0x345132),rng());
      l.patch(2,4,[&](float u,float w){
       V p=mix(mix(base,mid,w),mix(mid,base+bend,w),w);
       p+=(v*(2*u-1)+Z*(.009f*sinf(pi*u)))*sinf(pi*w);
       return l.point(p,tone*(.86f+.4f*u+.17f*w));
      });
     }
    }
   }
  }
  for(float x:{-1.4f,.38f}){
   ornament({x,-1.62f,.39f},{x,1.6f,.39f},.067f,.067f,deeper);
   for(int i:{-1,1})ornament({x,.271f*i-.025f,.39f},{x,.271f*i,.39f},.074f,.074f,rim,Leaf);
  }
  for(int j=0;j<2;j++){
   V o=V(-2.f,-.439f+.073f*j,.55f);
   ornament(o,o+4*X,.027f,.027f,black);
   ornament(o+.024f*Y,o+.024f*Y+4*X,.004f,.004f,rim,Leaf);
  }
  for(int i=-14;i<12;++i){
   V p(-.9f+i*.128f,-.438f,.55f);
   ornament(p,p+.07f*Y,.009f,.009f,cinnabar);
  }
 }
 void wheel(float r0,float r1,float x0,float x1,int mat,V tone){
  l.tag=mat;
  l.patch(160,2,[&](float u,float v){
   V outward(0,cosf(u*tau),sinf(u*tau));
   V p=mix(x0,x1,v)*X+mix(r0,r1,v)*outward;
   V n=unit(-fabsf(r1-r0)*X+fabsf(x1-x0)*outward);
   V c=mat==Leaf?gold(p,n):shine(p,n,tone,.41f);
   return l.point(p,c);
  });
 }
 void target(){
  l.tag=Target;
  for(int i=0;i<180;++i){
   float a=i*tau/180,b=(i+1)*tau/180;
   l.flat(0,V(0,.505f*cosf(a),.505f*sinf(a)),V(0,.505f*cosf(b),.505f*sinf(b)),ivory);
  }
  wheel(.502f,.52f,0,-.009f,Leaf,rim);
  wheel(.52f,.538f,-.009f,.005f,Lacquer,deeper);
  wheel(.538f,.547f,.005f,.015f,Leaf,rim);
  wheel(.547f,.547f,.015f,.149f,Lacquer,black);
  for(int i=0;i<120;i++){
   float a=i*tau/120;
   V p(-.013f,.511f*cosf(a),.511f*sinf(a));
   l.tag=Leaf;
   l.oval(p,V(.004f,.005f,.005f),{},[&](V p,V n,V){return gold(p,n,.85f);},8,6);
  }
 }
 // Signed distance along the stationary shaft, measured backwards from the boss.
 float cut(int j)const{return .349f+.055f*j;}
 Arc stave(int j,float s)const{
  float a=.93f+j*tau/3;
  V n(0,cosf(a),sinf(a)),b(0,-sinf(a),cosf(a));
  bool free=s>cut(j)&&f>80;
  float root=free?.20070588f:front;
  float open=max(0.f,s-root);
  float hit=free?0.f:max(0.f,f-STOP);
  float flex=1+.18f*expf(-hit*.065f)*sinf(hit*1.06f+j*.5f)*ease(0,2,hit);
  float curvature=(1.53f+.25f*cosf(j*2.2f))*flex;
  float q=open*curvature;
  float axial=min(s,root)+sinf(q)/curvature;
  float off=(1-cosf(q))/curvature+.008f*ease(0,.048f,open);
  V p=-axial*X+n*off;
  V d=-X*cosf(q)+n*sinf(q);
  if(free){
   // The tip section tears loose where the outer curve can no longer bend.
   float dt=f-80;
   V pivot=V(-cut(j),0,0)+n*.04f;
   float angle=-dt*(.032f+.008f*j);
   p=pivot+rotate(p-pivot,b,angle)+
     V(.0023f*dt,-.00042f*dt*dt,.001f*j*dt)+n*(.0068f*dt);
   d=rotate(d,b,angle);
  }
  return {p,d,cross(d,b),b};
 }
 Arc arrow(float s)const{
  float after=max(0.f,f-STOP);
  float bend=ease(0,.67f,s)*.043f*expf(-after*.09f);
  float wave=bend*sinf(after*1.71f)*.82f;
  float arc=.0063f*sinf(f*.39f+7.84f*s)*s*ease(92.f,42.f,f);
  V p=V(-tip-s,wave+arc,bend*sinf(after*1.46f)*.49f);
  V normal=V(0,cosf(roll),sinf(roll));
  return {p,-X,normal,cross(X,normal)};
 }
 void feather(int j,bool incoming){
  // Individual overlapping barbs meet a bent quill along a ruled surface.
  float theta=incoming?tau*j/3:0.f;
  float start=incoming?.583f:.521f,run=.186f;
  auto point=[&](float u,float v){
   float height=(.002f+.043f*ease(-.05f,.66f,u))*ease(1.02f,.83f,u)*(.965f+.054f*sinf(7*u));
   float away=.0078f+v*height;
   float s=start+u*run+v*(.014f+.018f*(1-u))+.011f*sinf(v*pi)*sinf(u*pi);
   Arc axis=incoming?arrow(s):stave(j,s);
   return axis.at(away,theta+.23f*(u-.48f)+.075f*v*sinf(u*4-f*.09f));
  };
  for(int i=0;i<111;i++){
   float q=i/111.f;
   float following=(i+.988f)/111;
   float end=1-.077f*rand01(i*32+j*931);
   if(i%19==14)end-=.13f;
   V base=incoming?ivory:mix(cinnabar,col(0xff5f19),q);
   base*=.812f+.24f*rand01(i*301+j*13);
   if((q>.863f&&q<.928f)||(q>.711f&&q<.742f)||(q>.35f&&q<.39f))base=black;
   if(q>.839f&&q<.863f)base=rim;
   if(i%14==1)base*=.68f;
   l.tag=Silk;
   auto color=[&](float u,float v){
    V p=point(u,v),n=unit(cross(point(u+.001f,v)-p,point(u,v+.001f)-p));
    if(dot(n,l.cam.eye-p)<0)n=-n;
    V c=shine(p,n,base,.16f)+base*(v*.22f+.12f);
    if(v>.88f)c=gold(p,n,.62f);
    if(v<.1f)c*=.68f;
    if(v>.21f&&v<.66f&&q>.6f&&q<.8f)c*=.67f+.21f*sinf(47*u+3*v);
    return l.point(p,c);
   };
   for(int i=0;i<6;++i){
    float a=end*(i/6.f),b=end*((i+1)/6.f);
    l.quad(color(q,a),color(following,a),color(following,b),color(q,b));
   }
  }
  for(int i=0;i<12;i++)ornament(point(i/12.f,0),point((i+1)/12.f,0),.0015f,.0015f,rim,Leaf,6);
 }
 void split(){
  for(int j=0;j<3;j++){
   for(auto span:{std::pair{0.f,cut(j)},std::pair{cut(j)+.00001f,LENGTH}}){
    float a=span.first,b=span.second;
    l.tag=Lacquer;
    l.patch(22,79,[&](float u,float v){
     float s=mix(a,b,v),angle=(u-.5f)*tau/3;
     float notch=ease(.737f,.749f,s)*ease(.46f,.13f,fabsf(sinf(.93f+tau*j/3+angle)));
     s-=.009f*notch;
     Arc arc=stave(j,s);
     V p=arc.at(.0095f+.00037f*ease(.725f,.744f,s),angle);
     V n=unit(p-arc.p);
     bool band=(s>.465f&&s<.477f)||(s>.49f&&s<.501f)||(s>.704f&&s<.714f)||s>.74f||(s>.727f&&s<.731f);
     if(s>.703f&&s<.727f&&!band)return l.point(p,shine(p,n,black,.44f));
     return l.point(p,band?gold(p,n,1.f):shine(p,n,cinnabar,.58f));
    });
    for(float side:{-1.f,1.f}){
     l.tag=Pith;
     l.patch(3,42,[&](float u,float v){
      float s=mix(a,b,v);
      Arc arc=stave(j,s);
      V p=arc.at(.0095f*u,side*pi/3),n=arc.n*cosf(pi/3)+arc.b*(side*sinf(pi/3));
      return l.point(p,shine(p,n,mix(rim,ivory,u),.14f)+V(.19f,.14f,.065f));
     });
    }
    for(int i=0;i<12;i++){
     Arc arc=stave(j,b);
     float u=(i-6)*tau/36;
     if(b==LENGTH){
      float cut=.008f*ease(.46f,.13f,fabsf(sinf(.93f+tau*j/3+u)));
      V q=arc.at(.0095f,u)-cut*arc.x;
      float cut2=.008f*ease(.46f,.13f,fabsf(sinf(.93f+tau*j/3+u+tau/36)));
      V q2=arc.at(.0095f,u+tau/36)-cut2*arc.x;
      l.flat(arc.p-.009f*arc.x,q,q2,cut>.001f?black:col(0x79301e));
     } else {
      V q=arc.at(.0095f,u),q2=arc.at(.0095f,u+tau/36);
      float length=(.009f+.039f*rand01(j*13+i*37))*ease(80,84,f);
      l.flat(arc.p,q,q2,col(0xc07b39));
      l.flat(q,arc.at(.0079f,u)+arc.x*length,q2,i%3==1?ivory:cinnabar);
     }
    }
   }
   feather(j,false);
  }
 }
 void dart(){
  if(f<16)return;
  l.tag=Lacquer;
  l.patch(32,72,[&](float u,float v){
   float s=.052f+v*.758f;
   Arc a=arrow(s);
   V p=a.at(.0084f,tau*u),n=unit(p-a.p);
   bool band=v>.949f||(.498f<s&&s<.524f)||(.545f<s&&s<.563f)||(.09f<s&&s<.124f);
   return l.point(p,band?gold(p,n):shine(p,n,col(0x122b28),.87f));
  });
  Arc a=arrow(0),b=arrow(.067f);
  ornament(arrow(.044f).p,b.p,.006f,.011f,black,Metal,12);
  ornament(arrow(.059f).p,b.p,.012f,.012f,rim,Leaf,16);
  ornament(b.p,arrow(.115f).p,.011f,.009f,black,Metal,16);
  for(int k=0;k<5;++k){
   Arc b=arrow(.073f+k*.006f);
   ornament(b.p,arrow(.0744f+k*.006f).p,.0109f,.0109f,rim,Leaf,12);
  }
  l.tag=Blade;
  V spine=arrow(.042f).p;
  V axis=unit(a.at(1.f,-.78f)-a.p);
  V crosswise=cross(X,axis);
  for(float side:{-1.f,1.f})for(float sgn:{-1.f,1.f}){
   V edge=arrow(.061f).p+axis*(sgn*.023f);
   V shoulder=arrow(.046f).p+axis*(sgn*.007f);
   V center=spine+crosswise*(side*.0058f);
   V inner=mix(edge,center,.21f);
   V nose=mix(a.p,center,.1f);
   V n=unit(cross(center-a.p,edge-a.p));
   if(dot(n,l.cam.eye-center)<0)n=-n;
   V c=gold(center,n,.31f)*.91f;
   // A dark reflection on the underside separates the cutting plane from
   // the polished collar. Keep the hairline of exposed bevel lit.
   if(sgn<0&&!control)c=mix(c,col(0x3e170b),.58f);
   l.flat(a.p,edge,inner,ivory);
   l.flat(a.p,inner,nose,sgn<0&&!control?col(0x542113):col(0xf89830));
   l.flat(nose,inner,center,c);
   l.flat(center,inner,edge,rim*.65f);
   l.flat(center,edge,shoulder,col(0xb75510));
   l.flat(center,shoulder,b.p,c*.52f);
  }
  for(int j=0;j<3;j++)feather(j,true);
 }
 void debris(){
  Rng r{829};
  for(int i=0;i<395;i++){
   float at=r(STRIKE,STOP+.4f);
   float dt=f-at;
   float s=.75f-.784f*sat((at-STRIKE)/(STOP-STRIKE));
   float a=r(0,tau);
   V v(r(-.003,.009),r(.004f,.017f)*cosf(a)+.002f,r(.004f,.016f)*sinf(a));
   V bend=r.srandom(),spin=r.srandom(),axis=unit(r.srandom());
   float w=r(.00045f,.0032f),length=r(.0035f,.032f);
   bool gilt=(r()<.39f);
   if(dt<0||dt>71)continue;
   V p(-s,0,0);p+=v*dt-Y*(.00021f*dt*dt);
   V d=unit(rotate(X+bend*.34f,axis,dt*.13f));
   V n=unit(cross(spin,d)),b=cross(n,d);
   V c=gilt?gold(p,n):shine(p,n,mix(black,cinnabar,.92f),.32f);
   l.tag=gilt?Leaf:Pith;
   l.flat(p-d*length,p+d*length*.6f,p+b*w,c);
   l.flat(p-d*length,p+d*length*.6f,p-b*w+Y*w,gilt?c*.74f:rim*.95f);
  }
 }
 V boss(V p,float foil,float crack,float grit)const{
  float y=p.y,z=p.z;
  float rad=sqrtf(y*y+z*z),ang=atan2f(y,z);
  float oddity=crack*.0008f;
  float r=rad+oddity;
  float distance=ring(r*9.f);
  float lacquer=.73f+.15f*cosf(ang*2+f*.009f)+.09f*ease(-.34f,.2f,y);
  V ground=col(0x101d1e)*(.94f+.53f*noise(24*y,20*z));
  V verm=mix(deeper,cinnabar,lambert(.39f*y-.53f*z+.74f))*(.74f+.36f*foil);
  V leaf=mix(col(0xb2510c),col(0xffd67b),foil)*(.9f+.23f*grit);
  V c;
  if(r<.062f)c=verm;
  else if(r<.083f)c=leaf;
  else if(r<.104f)c=ground;
  else if(r<.183f)c=mix(ivory,col(0xf1a43f),.58f*foil);
  else if(r<.216f)c=ground;
  else if(r<.313f)c=verm;
  else if(r<.332f)c=leaf;
  else if(r<.421f)c=ground;
  else c=mix(ivory,leaf,.82f);
  if(r>.33f&&r<.422f){
   float spoke=frac(ang/tau*33+.5f)-.5f;
   float teardrop=sq(spoke/.35f)+sq((r-.38f)/.034f);
   if((teardrop<1&&teardrop>.76f)||fabsf(spoke)<.019f)c=leaf;
   if(teardrop<.21f)c=verm;
   if(ang>0&&fabsf(spoke)<.024f)c=leaf;
  }
  if(r>.124f&&r<.17f){
   float dd=fabsf(sinf(ang*41));
   if(dd<.173f&&fabsf(r-.149f)<.014f)c=col(0xad5723);
  }
  if(r>.435f&&r<.487f){
   float g=fabsf(sinf(7*ang+15*r)+.37f*cosf(23*ang-r*43));
   if(fabsf(r-.46f-.011f*g)<.0021f)c=deeper;
  }
  if(r>.222f&&r<.308f){
   float r0=fabsf(r-.263f)/.037f;
   float inner=fabsf(sinf(ang*21)+.78f*r0);
   if(inner<.085f&&r0<.98f)c=leaf;
  }
  if(distance<.014f)c=leaf;
  float fibre=.033f*cosf(1800*r+.95f*crack);
  float notch=rise(r,.09f,.093f,.097f,.1f);
  c=mix(c,leaf,notch);
  c*=lacquer+fibre+.26f*grit;
  // Shadow of the first shaft, then the offset new shaft and splayed staves.
  float shade=.67f*expf(-sq((z-.58f*(-y))/(.009f+r*.074f)))*ease(.006f,-.009f,y);
  float impact=ease(STOP-1,STOP+3,f);
  if(impact>0&&y<0) {
   float slope=z/(-y+.035f);
   float cast=.20f*ease(.006f,-.03f,y)*ease(.53f,.15f,r)*impact;
   shade+=cast*(ease(.07f,.02f,fabsf(slope-.45f))+ease(.07f,.021f,fabsf(slope-.78f)));
  }
  shade+=.27f*impact*ease(.062f,.0f,r);
  c*=1-shade;
  if(r<.013f+.005f*crack)c*=.31f;
  return c;
 }
 static float lambert(float f){return sat(f);}
 void surface(){
  for(int y=0,k=0;y<l.h;++y)for(int x=0;x<l.w;++x,++k){
   auto& a=l.P[k];
   if(a.mat==-1){a.c=black;continue;}
   V p=l.cam.world(x+.5f,y+.5f,a.z);
   if(a.mat==Wall||a.mat==Target||a.mat==Leaf){
    float u=p.y*23.4f,v=(p.z+.73f*p.x)*23.4f;
    float grit=noise(u*11,v*13),wrinkle=fbm(u*1.9f,v*1.43f);
    float facets=noise(floorf(u),floorf(v));
    float glint=cosf(2*p.z-1.1f*p.y+facets*.93f+f*.012f);
    float seam=1-.26f*ease(.026f,.001f,min(ring(u+.019f*wrinkle),ring(v-.012f*grit)));
    float foil=control?.59f:sat(.17f+.42f*wrinkle+.41f*glint+.19f*facets)*seam;
    if(a.mat==Target)a.c=boss(p,foil,wrinkle,grit);
    if(a.mat==Leaf)a.c*=.65f+.46f*foil+.23f*grit;
    if(a.mat==Wall){
     float r=noise(p.x*3.7f,p.y*3.7f);
     float cloud=.43f+.292f*cosf(17*p.y+1.02f*sinf(9*p.x));
     a.c=mix(a.c,col(0xffd783),.52f*cloud);
     a.c*=.53f+.49f*foil+.16f*wrinkle+.16f*r;
    }
   }
   if(a.mat==Lacquer||a.mat==Pith)a.c*=.91f+.16f*noise(53*p.x,270*p.y+180*p.z);
   if(a.mat==Wall||a.z>focus+.61f)
    a.c=mix(a.c,col(0x0e1514),.38f*ease(focus+.38f,focus+1.98f,a.z));
  }
 }
 void draw(Film& film){
  setting();target();split();dart();debris();surface();
  aperture(film,l,focus,.019f,.016f*film.w);
  auto highlights=film.glow(.63f,.39f,.0095f*film.w);
  film.process([&](V c,float x,float y,int k){
   float v=sq(x/film.w-.5f)+sq(y/film.h-.5f);
   return (c+.215f*highlights[k])*(1.026f-.74f*v)+(rand01(k+int(f)*707)-.5f)*.026f;
  });
 }
};
void render(Film& film,int frame){
 Lens l(film.w*film.ss,film.h*film.ss);
 Shot{l,frame}.draw(film);
}
} // namespace gild
