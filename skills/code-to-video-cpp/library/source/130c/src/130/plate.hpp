#pragma once
#include "lens.hpp"
enum {INK=1,EYEP,GLINT,VEIN,BELL,MOON,PLUME,EAR,EARWELL,CHEEK,BLUSH,SMILE,
      TONGUE,TAIL,BODY,VEST,COLLAR,TRIM,NOSE,FACE,WHITE,ARM,LIMB,PAW,FINGER,TOES,LEAF,STEM,DEBRIS};
const V line=rgb(0x461f2b),rose=rgb(0xed9181),fur=rgb(0xc87345),muzzle=rgb(0xffdb98),
        eyeWhite=rgb(0xfff5cf),dark=rgb(0x301622),blue=rgb(0x287893),
        gold=rgb(0xffb737),coral=rgb(0xe64729),lemon=rgb(0xffcb43),brown=rgb(0x9a412a);
inline float peak(float a,float b,float c){return gauss((a-b)/c);}
inline float arch(float a,float b,float c,float d,float f){return ss(a,b,f)-ss(c,d,f);}
inline float hump(float x,float power=.59f){return powf(sat(sin(PI*x)),power);}
template<class F>void pen(Stage& S,F loc,V color,float w,int tag=INK,int n=21){
 S.pipe(n,7,[&](float u){return Point{loc(u),color,w*(.031f+.97f*hump(u,.67f)),tag};});
}
void brush(Stage& S,V p,V a,V b,V q,V color,float w,int tag=INK){
 pen(S,[&](float u){return bez(p,a,b,q,u);},color,w,tag);
}
V elbow(V a,V b,float L,float R,V pole){
 V v=unit(b-a);
 V n=unit(pole-dot(v,pole)*v);
 float D=length(b-a);
 float h=(D*D+L*L-R*R)/max(.0001f,2*D);
 return a+v*h+n*sqrt(max(0.f,L*L-h*h));
}
// Colour flats are inked once, after visibility. Pressure belongs to the moving
// occlusion, measured along both sides, so the contour can run around a turn.
Frame cel(Stage &S,Frame& P){
 struct Mark{float coverage=0; V tint;};
 int W=P.w,H=P.h,w=S.w,h=S.h;
 float gain=W/1024.f,r=1.f/S.ss;
 Frame F(W,H);
 vector<Mark> page(W*H);
 auto stroke=[&](int i,int j,int k,int other,bool horiz){
  int a=k,b=other;
  if(S.z[b]<S.z[a])std::swap(a,b);
  int m=S.hit[a].tag,m2=S.hit[b].tag;
  if(m<=VEIN||(m2>0&&m2<=VEIN))return;
  if(m==m2&&S.z[b]-S.z[a]<.103f)return;
  if(m==FINGER&&m2==PAW)return;
  if(m==PAW&&m2==FINGER)return;
  if((m==PLUME&&m2==FACE)||(m==FACE&&m2==PLUME))return;
  float gap=S.z[b]-S.z[a];
  if((m==m2||(m==ARM&&m2==LIMB))&&gap<.186f)return;
  float x=(i+.5f+.5f*int(horiz))*r-.5f,y=(j+.5f+.5f*int(!horiz))*r-.5f;
  float occl=ss(.05f,.31f,gap);
  V out;
  float depth=S.z[a];
  for(int p=0;p<12;p++){
   float t=p*TAU/12;
   int xx=i+int(roundf(4*cos(t))),yy=j+int(roundf(4*sin(t)));
   if(xx<0||yy<0||xx>=w||yy>=h)continue;
   int l=yy*w+xx;
   if(S.z[l]>depth+.11f||(S.hit[l].tag!=m&&S.z[l]>=depth-.01f))out+=V(cos(t),sin(t),0);
  }
  out=unit(out);
  V local=S.hit[a].s;
  float pressure=ss(-.88f,1.2f,out.y-.22f*out.x);
  float flex=.90f+.106f*sin(7*local.y+3*local.x)+.055f*cos(12*local.z-4*local.x);
  float width=mix(.94f+.90f*pressure,1.68f+2.46f*pressure,occl)*flex;
  if(m==TAIL||m==LEAF||m==STEM)width*=.86f;
  if(m==DEBRIS)width*=.56f;
  if(m==FINGER||m==TONGUE||m==TOES||m==BELL||m==EARWELL)width*=.62f;
  if(m==WHITE||m==NOSE)width*=.85f;
  V tint=mix(S.hit[a].c*V(.43f,.22f,.35f)+rgb(0x2e111a),line,.36f+.53f*occl);
  if(m==LEAF||m==DEBRIS)tint=rgb(0x892823);
  if(m==TAIL)tint=rgb(0x74303b);
  if(m==WHITE||m==SMILE||m==NOSE)tint=dark;
  if(control){width=1.15f;tint=dark;}
  float radius=.5f*width*gain;
  for(int b=max(0,int(y-radius-.58f));b<min(H,int(y+radius+1.68f));++b)
  for(int a=max(0,int(x-radius-.58f));a<min(W,int(x+radius+1.68f));++a){
   auto& mark=page[b*W+a];
   float alpha=sat(radius+.55f-sqrt(sq(x-a)+sq(y-b)));
   if(alpha>mark.coverage)mark={alpha,tint};
  }
 };
 V sun=unit(V(-.57f,.91f,.53f));
 for(int j=0;j<h;++j)for(int i=0;i<w;++i){
  int k=j*w+i;
  int index=j/S.ss*W+i/S.ss;
  const Film &a=S.hit[k];
  V c=P.px[index];
  int m=a.tag;
  if(m){
   c=a.c;
   V n=unit(a.n); if(dot(n,S.eye.n)>0)n=-n;
   float q=dot(n,sun);
   if(m>VEIN&&m!=TONGUE&&m!=PLUME&&m!=NOSE&&m!=WHITE&&m!=EARWELL){
    V shadow=c*V(.79f,.72f,.79f)+V(.007f,.024f,.062f);
    float shade=ss(-.094f,-.056f,q);
    if(m==DEBRIS||m==LEAF){shadow=c*V(.91f,.74f,.98f);shade=ss(-.62f,-.42f,q);}
    c=mix(shadow,c,shade);
    if(m!=LEAF&&m!=DEBRIS)c=mix(c,c*V(1.08f,1.11f,1.04f)+V(.024f),ss(.75f,.83f,q)*.43f);
    float rim=ss(.69f,.84f,q)*ss(.26f,.05f,abs(dot(n,S.eye.n)));
    c=mix(c,rgb(0xffca6a),rim*.47f);
   }
  }
  F.px[index]+=c*sq(r);
  if(i+1<w&&(m!=S.hit[k+1].tag||abs(S.z[k]-S.z[k+1])>.103f))stroke(i,j,k,k+1,true);
  if(j+1<h&&(m!=S.hit[k+w].tag||abs(S.z[k]-S.z[k+w])>.103f))stroke(i,j,k,k+w,false);
 }
 for(int k=0;k<W*H;++k){
  Mark a=page[k];
  F.px[k]=mix(F.px[k],a.tint,a.coverage);
 }
 return F;
}
