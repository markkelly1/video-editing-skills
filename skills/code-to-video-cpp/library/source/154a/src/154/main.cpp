#include "escapement.hpp"
struct Atelier{
 Stage&S;
 float t,sweep,phase;
 V key,view;
 Axes R;
 Atelier(Stage&S,float t):S(S),t(t){
  phase=ss(0.f,5.962f,t);
  sweep=mix(-1.519f,1.494f,ss(.18f,5.75f,t));
  view=V(2.721f-2.072f*phase,-1.92f+2.64f*phase,6.82f);
  R=Axes{}.turn(Z,-.58f+.162f*phase);
  V at=V(.032f,-.034f+.026f*phase,0);
  S.aim(view,at,mix(4.673f,4.251f,phase));
  key=unit(V(-.973f+1.481f*ss(0,6,t),.742f,.754f));
  S.light(key,V(0),3.241f,1422);
 }
 V cards(V p,V r,float blur)const{
  // Reflections in the crystal and polished steel come from the same cards.
  auto bar=[&](float x,float width,float edge){
   return ss(width+edge+blur,width-edge-blur,abs(x));
  };
  V q=p+r*3.61f;
  V out=V(.027f,.031f,.052f)+V(.046f,.043f,.039f)*peak(r.y,.407f,.555f);
  float panel=bar(q.x-2.07f*sweep+.39f*q.y,.47f,.163f)*ss(-.6f,.56f,r.z);
  float strip=bar(q.x+.05f-1.14f*q.y+.817f,.139f,.034f)*ss(-.5f,.42f,r.z);
  float rim=bar(r.x,-.021f+.162f,.019f)*ss(.09f,-.54f,r.z);
  float roof=bar(q.y-2.772f-.229f*q.x,.734f,.087f);
  float side=bar(q.x+2.948f,.684f,.09f);
  float kicker=bar(q.x-3.012f,.489f,.09f);
  out+=V(1.23f,1.09f,.95f)*(1.522f*panel+1.17f*side+.91f*rim);
  out+=V(.796f,.912f,1.f)*(1.32f*roof+1.871f*strip+1.09f*kicker);
  out+=V(1.397f,1.456f,1.577f)*peak(r.y,-.338f,.084f);
  return out;
 }
 V engrave(V p,V E,V q,float shade,float rake)const{
  float r=len(q.x,q.y),a=atan2f(q.y,q.x);
  V Xr=R(unit(V(q.x,q.y,0))),Xa=cross(Z,Xr);
  float u=TAU*39.6f*r+5.61f*sin(17*a-11*r)+.45f*sin(34*a-22*r);
  float g=sin(u);
  float derivative=cos(17*a-11*r);
  float raised=ss(.094f,.202f,r)*ss(.665f,.637f,r);
  V ripple=Xr*(.283f+.212f*derivative)+Xa*(.24f*derivative);
  V N=unit(Z+ripple*(g*raised));
  float shine=sat(dot(reflect(-E,N),key));
  float anis=powf(sat(1.f-abs(dot(Xa,unit(E+key)))),2.3f);
  float band=r>.688f&&r<.8f?1.f:0.f;
  float intensity=(.235f+.622f*shade+.41f*rake)*(.687f+.282f*raised*cos(u)+.43f*anis);
  V c=mix(col(0x0f3060),col(0x147799),.47f+.39f*Xr.y-.23f*Xr.x);
  if(band)c=col(0x12314e);
  c*=.92f+.057f*noise(q.x*236,q.y*236);
  c*=intensity*(.36f+.64f*ss(.897f,.744f,r));
  float jewel=pow(shine,34.f)*.64f;
  c+=V(.21f,.411f,.572f)*(jewel*(.53f+.47f*rake)+.156f*anis);
  c+=V(.019f,.247f,.317f)*(rake*raised*(.327f+.48f*ss(.21f,.97f,g)));
  return c;
 }
 V leather(V p,V N,V E,V q,float shade)const{
  float x=q.x*4.9f,y=abs(q.y)*8.13f;
  float v=y+.101f*sin(4*x+.513f*y)+.061f*noise(5*x,6*y);
  float u=x+.23f*floorf(v)+.071f*sin(6*y+.74f*x);
  float f=abs(frac(u)-.5f),g=abs(frac(v)-.5f);
  float e=pow(f*2,5.f)+pow(g*2,4.f);
  float bump=ss(1.15f,.272f,e);
  float grain=noise3(q*161);
  V c=cognac*(.286f+.54f*bump+.133f*grain);
  V r=reflect(-E,N);
  return c*(.33f+.92f*shade)+cards(p,r,.754f)*(.012f+.009f*bump+.007f*grain)*shade;
 }
 V paint(int k,V p,V N,V E,Film a){
  V q=R.local(p);
  float rake=peak(p.x+.321f*p.y,sweep,.372f);
  float shade=S.shade(p,.006f,2.f);
  float ao=1-.813f*S.occlusion(k,N,.061f);
  if(a.tag==DIAL)return engrave(p,E,q,shade,rake)*ao*(.48f+.502f*shade);
  if(a.tag==LEATHER)return leather(p,N,E,q,shade)*ao;
  if(a.tag==THREAD)return a.c*ao*(.261f+.47f*shade);
  if(a.tag==LUME)return a.c*(.379f+.583f*shade);
  if(a.tag==SECOND)return a.c*V(1.716f,1.183f,.917f)*(.586f+.539f*shade);
  if(a.tag==ONYX)return black*ao;
  V r=reflect(-E,N);
  float n=sat(dot(N,key));
  float soft=a.tag==BRUSH?.32f:.029f;
  V spec=cards(p,r,soft);
  float edge=pow(1-sat(dot(E,N)),4.f);
  V tint=a.c;
  if(a.tag==BRUSH)tint*=.876f+.127f*noise3(q*V(187,187,391));
  float polished=a.tag==GOLD||a.tag==ROSE||a.tag==BRUSH?1.f:.0f;
  V scattering=tint*(.037f+.143f*shade*(.42f+n)+.298f*rake);
  V reflection=mix(tint,V(1.f),edge*.496f)*spec*(.897f+.168f*shade);
  V highlight=V(1.4f,1.27f,1.163f)*(1.27f*pow(sat(dot(r,key)),147.f))*shade;
  if(polished>.5f){
   float angle=-1.34f+1.921f*ss(0,4.9f,t);
   V gleam=Z*.139f+radial(angle)*.946f;
   highlight+=V(3.881f,3.101f,2.179f)*gauss(length(gleam-p)/.061f);
  }
  if(a.tag==RUBY)return ao*(ruby*(.911f+.891f*p.y*p.y)+.36f*spec+highlight);
  if(a.tag==BASE||a.tag==BLUED)return a.c*(.751f+.117f*shade)+.031f*spec;
  if(control)return a.c*(.733f+.11f*n);
  return (scattering+reflection+highlight)*ao;
 }
 void crystal(){
  // A gently domed crystal above the hands with a narrow Fresnel rim.
  for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
   int k=i+j*S.w;
   V dir=S.eye.ray(i+.5f,j+.5f);
   float d=(view.z-.137f)/(-dir.z);
   if(d>S.z[k])continue;
   V p=view+dir*d;
   float r=len(p.x,p.y);
   if(r>.89f)continue;
   V n=unit(V(p.x*.083f,p.y*.083f,1));
   V env=cards(p,reflect(unit(dir),n),.316f);
   float alpha=.021f+.107f*ss(.86f,.89f,r);
   S.image.px[k]+=env*alpha;
  }
 }
 V background(V r)const{
  V p=view+r*((-1.086f-view.z)/r.z);
  float fold=.093f*fbm(4*p.x,4*p.y,4);
  float glow=peak(p.x+.37f*p.y,-1.32f,.451f)+.618f*peak(p.x-.341f*p.y,1.63f,.379f);
  return V(.009f,.023f,.041f)*(.441f+1.142f*glow+fold);
 }
 void shoot(){
  Housing casing{S,R};casing.make();
  Movement train{S,R};train.hands(t);
  S.resolve([&](int k,V p,V N,V E,Film a){return paint(k,p,N,E,a);},[&](V r){return background(r);});
  crystal();
  float focus=dot(S.eye.n,iris*.31f-view);
  S.print(focus,28.f,8,.071f,.006f,1.147f,.865f).write();
 }
};
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i){Stage S(w,h,2);Atelier studio(S,(f+i)/24.f);studio.shoot();}
}
