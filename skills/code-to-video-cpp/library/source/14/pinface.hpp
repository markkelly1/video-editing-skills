#pragma once
#include "light.hpp"
namespace pins{
constexpr float pitch=.0208f, gap=.8660254f*pitch;
struct Face {
 float f,awake,squeeze,wince,jump,inhale,exhale,tail;
 Face(float frame):f(frame){
  awake=ease(31,42,f)*ease(84,69,f)+ease(109,128,f);
  squeeze=ease(66,88,f)*ease(110,101,f);
  wince=pulse(f,55,2.5f)+pulse(f,65,2.7f)+.65f*pulse(f,28,3);
  jump=pulse(f,98,3.7f);
  inhale=ease(64,91,f)*ease(97,91,f);
  exhale=ease(92,98,f)*ease(114,101,f);
  tail=ease(101,137,f);
 }
 float z(float x,float y)const{
  float r=sqrtf(x*x+y*y);
  float blast=ease(92,98,f)*pulse(.094f*(f-95)-r,0,.21f);
  float stone=.085f+.145f*blast;
  if(fabsf(x)>1.21f||fabsf(y)>1.6f)return stone;
  float baseX=x-.016f*sinf(.084f*f)*y;
  y+=.078f*jump-.033f*sinf(f*.11f)-inhale*.083f;
  float jaw=inhale*.102f+exhale*.088f;
  y+=jaw*ease(-.365f,-1.05f,y);
  float a=fabsf(baseX),side=sign(baseX);
  float shell=1-sq(baseX/(1.01f-.257f*ease(-.08f,-1.13f,y)))-sq((y-.054f)/1.37f);
  float ear=.45f*sqrtf(sat(1-sq((a-.966f)/.173f)-sq((y+.102f)/.338f)));
  ear*=1-.53f*pulse(a,1,.071f)*pulse(y,-.10f,.218f);
  if(shell<=0)return stone+ear;
  float face=.785f*sqrtf(shell);
  float eyeX=a-.397f,delta=side*.016f*awake;
  float eyeY=y-.202f+.013f*squeeze;
  float q=eyeX/.259f;
  float arch=1-q*q;
  float open=awake*(.87f+.15f*side*sin(.146f*f));
  float lid=.089f*open+.012f;
  float line=.029f*(q*q-.35f)*ease(1.32f,.8f,fabsf(q))+delta+.057f*squeeze*(1.f-q*q);
  float top=line+lid*sat(arch)*1.36f;
  float bot=line-lid*sat(arch)*.71f;
  float socket=pulse(eyeX,0,.331f)*pulse(eyeY,.011f,.205f);
  float brow=.467f+.096f*awake-.07f*squeeze+.077f*inhale-.008f*wince
              +.097f*sat(1.f-sq((a-.4f)/.347f))+.056f*side*awake+.18f*squeeze*eyeX;
  face+=.089f*pulse(a,.398f,.323f)*pulse(y,brow,.088f);
  face-=.071f*pulse(a,.391f,.294f)*pulse(y,brow+.061f,.034f);
  face+=.043f*inhale*pulse(a,.471f,.21f)*pulse(y,brow+.16f,.046f);
  face-=.141f*socket;
  float eyelids=ease(.362f,.211f,fabsf(eyeX));
  face+=.149f*sqrtf(sat(1-sq(eyeX/.285f)-sq(eyeY/.221f)));
  face-=.147f*eyelids*pulse(eyeY,top,.018f+.009f*(1-open));
  face-=.064f*eyelids*pulse(eyeY,bot,.022f);
  face+=.039f*eyelids*pulse(eyeY,top+.046f,.033f);
  face+=.054f*eyelids*pulse(eyeY,bot-.057f,.049f);
  float expose=ease(bot-.026f,bot+.016f,eyeY)*ease(top+.022f,top-.014f,eyeY)*ease(.026f,.20f,open)*ease(1.05f,.86f,fabsf(q));
  float irisX=-.103f+.081f*tail-.093f*side*tail;
  float irisY=-.026f+.035f*tail;
  float iris=sqrtf(sq(eyeX-irisX)+sq(eyeY-irisY));
  face+=expose*(.045f-.175f*ease(.089f,.067f,iris)-.066f*ease(.057f,.031f,iris));
  face+=.128f*expose*pulse(eyeX,irisX-.024f,.014f)*pulse(eyeY,irisY+.024f,.014f);
  // Cheek, nasolabial fold and pressure around the corner of the eye.
  face+=(.129f+.093f*squeeze+.063f*exhale)*pulse(a,.552f,.285f)*pulse(y,-.157f+.067f*squeeze,.246f);
  face-=.035f*(.37f+squeeze)*pulse(eyeY,-.239f+q*q*.033f,.027f)*eyelids;
  face-=.042f*(.56f+squeeze)*pulse(y,-.496f,.264f)*pulse(a,.466f+.36f*(y+.51f)*-1,.041f);
  // The underside of the nose overhangs the philtrum, with a mobile pair of alae.
  float ny=y+.132f-wince*.042f-squeeze*.052f;
  float nx=x+.017f*wince*cosf(f*.84f);
  float spread=.169f+.026f*inhale+.018f*exhale;
  face+=.235f*pulse(nx,0,.152f)*pulse(ny,.246f,.421f);
  face+=.336f*pulse(nx,0,.189f)*pulse(ny,.012f,.161f);
  face+=.139f*pulse(a,spread,.086f)*pulse(ny,-.047f,.098f);
  face-=.171f*pulse(a,spread-.025f,.048f+.012f*inhale)*pulse(ny,-.10f,.032f+.017f*inhale);
  face-=.054f*pulse(a,spread+.081f,.025f)*pulse(ny,-.05f,.088f);
  face+=.049f*pulse(a,.046f,.028f)*pulse(y,-.359f,.075f);
  // Chin and lips. The inhalation widens, then snaps to a round opening.
  face+=.113f*pulse(a,0,.42f)*pulse(y,-.53f,.226f);
  face+=.138f*pulse(a,0,.352f)*pulse(y,-.953f,.186f);
  float breath=.084f*(.5f+.5f*sinf(.111f*f))*(1-awake);
  float width=.443f-.108f*inhale-.263f*exhale-.181f*tail-.091f*awake;
  float lip=.012f+.032f*awake+.159f*inhale+.117f*exhale+.055f*tail+breath*.26f;
  float lips=1-sq(a/width);
  float center=-.558f+.082f*(1-awake-exhale)*sq(a/.45f)-.038f*awake-.028f*inhale;
  float ly=y-center,diam=lip*sqrtf(sat(lips));
  float vis=ease(width+.036f,width-.057f,a);
  float bow=.02f*pulse(a,.087f,.05f);
  face-=.26f*ease(diam+.018f,diam-.009f,fabsf(ly))*vis;
  face+=vis*(.087f+.097f*exhale)*pulse(ly,diam+.029f+bow,.052f);
  face+=vis*(.093f+.08f*exhale)*pulse(ly,-diam-.044f,.056f);
  face-=.036f*pulse(ly,-diam-.145f,.036f)*pulse(a,0,.218f);
  face-=.054f*pulse(a,width,.036f)*pulse(ly,0,.058f);
  float depth=face+.142f*jump-.147f*inhale+.041f*sinf(.11f*f);
  return stone+max(ear,max(0.f,depth)*ease(0,.087f,shell));
 }
 V normal(float x,float y,float span)const{
  return norm(V(z(x-span,y)-z(x+span,y),z(x,y-span)-z(x,y+span),2*span));
 }
 V point(float x,float y)const{return V(x,y,z(x,y));}
};
struct Peg {
 V p;
 float x,y,z;
};
struct Screen {
 int nx=327,ny=229;
 vector<float> relief;
 float top(int x,int y)const{
  return relief[std::clamp(y,0,ny-1)*nx+std::clamp(x,0,nx-1)];
 }
 float coordX(int i,int j)const{return pitch*(i-nx/2+.5f*(j&1));}
 float coordY(int j)const{return gap*(j-ny/2);}
 Screen(const Face& face):relief(nx*ny){
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   float a=coordX(i,j),b=coordY(j);
   relief[j*nx+i]=face.z(a,b)+.00084f*(random01(j*nx+i)-.5f);
  }
 }
 void draw(Canvas& s,const Face&,V bug)const{
  constexpr int n=8;
  V circle[n+1];float cap[n+1]{};
  for(int k=0;k<=n;k++){
   float a=k*tau/n;
   circle[k]=V(cosf(a),sinf(a),0)*pitch*.502f;
   cap[k]=sat(dot(norm(circle[k]),norm(V(-.68f,.711f,0))));
  }
  V light=norm(V(-.78f,.85f,.91f)),warm=norm(V(.96f,.32f,.22f));
  for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){
   V p(coordX(i,j),coordY(j),top(i,j));
   P ctr=s.proj(p,{});
   float radius=pitch*s.f*ctr.z;
   if(ctr.z<0||ctr.x<-radius*3||ctr.y<-radius*3||ctr.x>s.W+3*radius||ctr.y>s.H+3*radius)continue;
   V view=norm(s.eye-p);
   float ax=(top(i+1,j)-top(i-1,j))/(2*pitch);
   float ay=(top(i,j+1)-top(i,j-1))/(2*gap);
   V normal=norm(V(-ax,-ay,1));
   float lowest=p.z-.018f;
   float shade=0,occ=0;
   for(int d:{1,2,4,7,11}){
    float r=d*pitch;
    float a=(top(i-d,j+d)-p.z)/r;
    shade=max(shade,a);
    occ+=sat((top(i+d,j)+top(i-d,j)+top(i,j-d)+top(i,j+d)-4*p.z)/(2*r));
   }
   for(int k=-1;k<=1;k++)for(int l=-1;l<=1;l++)lowest=min(lowest,top(i+k,j+l)-.023f);
   float occlusion=(1-.155f*occ);
   float direct=sat(dot(normal,light))*(1-.8f*ease(.72f,1.49f,shade));
   float warmth=sat(dot(normal,warm));
   float spec=powf(sat(dot(normal,norm(view+light))),32);
   float intensity=.34f+.66f*sat(p.z/.72f);
   float edge=ease(.11f,.61f,p.z);
   float r=random01(i+j*nx);
   V ambient=mix(V(12,23,32),V(34,49,53),edge);
   V color=ambient+V(132,187,195)*direct+V(147,83,39)*warmth+V(134,154,140)*spec;
   color*=intensity*occlusion*(.93f+.11f*r);
   V b=bug-p;
   if(b.z>-.05f){
    float dist=sq((b.x+.37f*b.z)/.129f)+sq((b.y-.51f*b.z)/.115f);
    color*=1-.78f*expf(-dist)*ease(.38f,.074f,b.z);
   }
   if(s.control){
    if(i+1<nx-1&&j+1<ny-1){
     auto corner=[&](int x,int y){return s.proj({coordX(x,y),coordY(y),top(x,y)},color);};
     s.quad(corner(i,j),corner(i+1,j),corner(i+1,j+1),corner(i,j+1));
    }
    continue;
   }
   P tip=s.proj(p+Z*.0038f,color*1.25f+V(17,12,7)*occlusion);
   P po{},pu{},pb{};
   for(int k=0;k<=n;k++){
    V dir=norm(circle[k]);
    float lamp=cap[k],mirror=pulse(dot(dir,view),-.03f,.10f);
    V rim=color*(.23f+.57f*lamp)+V(132,105,49)*(lamp*lamp*lamp*occlusion);
    V shaft=mix(V(9,19,28),V(73,54,28),edge)+V(98,91,52)*mirror;
    shaft*=occlusion*(.48f+.33f*lamp+.21f*r);
    P a=s.proj(p+circle[k]*.804f+Z*.0021f,color*(.83f+.28f*lamp)+V(45,43,31)*sq(lamp)*occlusion);
    P b=s.proj(p+circle[k]-Z*.0002f,rim);
    P low=s.proj(V(p.x,p.y,lowest)+circle[k]*.778f,shaft*.21f);
    P mid=s.proj(p+circle[k]*.81f-Z*.0031f,shaft);
    if(k){
     s.tri(tip,pu,a);
     s.quad(pu,po,b,a);
     s.quad(po,pb,low,b);
    }
    (void)mid;po=b;pb=low;pu=a;
   }
  }
 }
};
#include "ladybird.hpp"
void render(Canvas& s,float t){
 float f=t*143;
 Face face(f);
 float back=ease(1,49,f),launch=ease(92,132,f);
 V bug=Scarab::perch(face);
 V at=mix(bug,V(-.03f,-.008f,.75f),back);
 V v=norm(V(-.39f+.625f*back-.44f*launch,-.40f+.418f*back,1));
 float distance=1.01f+3.26f*back-.49f*ease(52,92,f)+.57f*launch;
 s.look(at+v*distance,at,34,.033f*sinf(.041f*f));
 Scarab insect(face,s,bug);
 Screen screen(face);
 screen.draw(s,face,insect.origin+Z*.049f);
 float focus=.94f*ease(100,127,f);
 auto image=s.reduce();
 auto blur=boxBlur(std::move(image),s.w,s.h,max(1,int(s.w*(.00115f+.0054f*focus))),2);
 for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
  int i=y*s.W+x;
  if(s.d[i]<=0){s.c[i]=blur[(y/s.ss)*s.w+x/s.ss]*.93f;continue;}
  float z=1/s.d[i];
  float d=1-ease(.17f,.76f,fabsf(z-distance));
  float alpha=mix(.85f,.085f,d)*(1-focus)+focus;
  s.c[i]=mix(s.c[i],blur[(y/s.ss)*s.w+x/s.ss],alpha);
 }
 vector<V> streaks(s.w*s.h);
 insect.draw(s,face,streaks);
 auto beauty=s.reduce();
 for(int i=0;i<s.w*s.h;i++)beauty[i]+=streaks[i];
 s.write(beauty,1.37f,.22f);
}
}
