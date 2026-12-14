#include "coachwork.hpp"
const V cool(.601f,.756f,1.f),warm(1.f,.789f,.629f);
struct Booth {
 float t,roll,pass,pilot;
 V eye,target;
 float width;
 Booth(float t):t(t){
  float slide=ss(.12f,5.92f,t);
  float theta=mix(-.937f,-.317f,slide);
  roll=-4.74f+9.38f*ss(.082f,5.629f,t);
  pass=3.214f-7.119f*ss(.86f,5.98f,t);
  pilot=ss(1.53f,1.858f,t);
  eye=V(7.92f*sin(theta),1.972f-.938f*slide,7.92f*cos(theta));
  target=V(-.081f,.614f,.0f);
  width=5.52f+.693f*slide;
 }
 // Intersect the reflected ray with moving and fixed softboxes.
 V studio(V p,V r,float softness)const{
  float h=1.f/max(.005f,r.y);
  V ceiling=p+r*((3.918f-p.y)*h);
  V back=p+r*((4.498f-abs(p.z))/max(.004f,abs(r.z)));
  auto card=[&](float x,float size,float f){
   return ss(size+f+softness,size-f-softness,abs(x));
  };
  V light=V(.017f,.025f,.04f)*(.34f+.69f*sat(r.y+.31f));
  float horizon=peak(r.y,.151f,.091f);
  light+=cool*(.36f*horizon);
  if(r.y>.015f){
   float strip=card(ceiling.x-roll+.223f*ceiling.z,.293f,.069f)*card(ceiling.z,4.593f,.514f);
   float broad=card(ceiling.x-pass-.23f*ceiling.z,.79f,.08f)*card(ceiling.z,2.8f,.346f);
   float cross=card(ceiling.z+2.627f,.419f,.13f)*card(ceiling.x,6.18f,.381f);
   light+=V(.93f,.974f,1.f)*(strip*7.43f)+warm*(broad*1.86f)+cool*(cross*4.82f);
   light+=cool*(.27f*peak(ceiling.z,-2.04f,3.f));
  }
  if(abs(r.z)>.051f){
   float x=r.z>0?1.47f*roll:2.91f;
   float broad=card(back.y-2.286f,.912f,.181f)*card(back.x-x,2.33f,.26f);
   float strip=card(back.y-1.363f-.131f*back.x,.137f,.061f)*card(back.x,5.f,.5f);
   float window=card(back.y-1.714f,1.49f,.161f)*card(back.x-roll*1.24f,.531f,.151f);
   light+=warm*(broad*2.34f)+cool*(strip*4.78f)+V(1.0f,.946f,.901f)*(window*6.802f);
  }
  if(r.x>.183f){
   V rear=p+r*((4.718f-p.x)/r.x);
   light+=cool*(card(rear.y-2.031f,1.586f,.249f)*card(rear.z+.713f,.771f,.096f)*2.926f);
  }
  return light;
 }
 V paint(Stage&S,int k,V p,V N,V E,Film a)const{
  if(a.tag==SKIN && p.y<.149f)return V(.0017f,.0021f,.0027f);
  if(a.tag==NOSE){
   float dist=Car{S}.intake(abs(p.z),p.y);
   if(dist<-.007f){a.tag=GRILLE;a.c=black;}
   else if(dist<.001f){a.tag=CARBON;a.c=anthracite;}
  }
  if(a.tag==COVER){
   float u=a.s.x,v=a.s.y;
   bool windscreen=(u<.413f-.205f*sq(v))&&v<.781f-.341f*ss(.215f,.376f,u);
   bool side=v>.466f&&v<.819f&&u>.378f-.172f*ss(.437f,.779f,v)&&u<.57f+.14f*ss(.474f,.786f,v);
   bool back=(u>.564f&&v<.432f-.074f*ss(.596f,.972f,u));
   if(windscreen||side||back){a.tag=GLASS;a.c=V(.007f,.013f,.023f);}
   else if(v<.411f){a.tag=CARBON;a.c=black;}
  }
  if(a.tag==LED)return light*(.376f+pilot*3.853f);
  if(a.tag==TAIL)return a.c*1.131f;
  float vis=1-.881f*S.occlusion(k,N,.232f);
  V r=reflect(-E,N);
  float mu=sat(dot(N,E)),fres=pow(1-mu,5.f);
  float key=sat(dot(N,unit(V(-.51f,.861f,.38f))));
  float rim=sat(dot(N,unit(V(.614f,.516f,-.42f))));
  float spot=peak(p.x-.227f*p.z,roll,1.351f);
  float bright=.067f+.702f*key+.308f*rim+spot*.778f;
  V c=a.c;
  if(a.tag==SHUT||a.tag==VENT)return c*(.13f+.242f*key)*vis;
  if(a.tag==GRILLE){
   float x=p.z*56.f,y=p.y*48.f;
   float mesh=ss(.33f,.39f,abs(frac(y+.5f)-.5f)+.31f*abs(frac(x+floorf(y+.5f)*.5f)-.5f));
   return c*(.06f+.713f*mesh)*vis;
  }
  if(a.tag==GLASS||a.tag==MIRROR||a.tag==LAMP){
   V env=studio(p,r,.018f);
   return (c*(.18f+.41f*key)+env*(.039f+.53f*fres))*vis;
  }
  if(a.tag==TYRE){
   float y=a.s.x;
   float groove=1-ss(.0021f,.0036f,abs(frac(25*y+.5f)-.5f)/25.f);
   V env=studio(p,r,.73f);
   return (c*(.26f+1.61f*key)+env*(.0031f+.011f*fres))*(1-.81f*groove)*vis;
  }
  if(a.tag==WHEEL||a.tag==CHROME||a.tag==DISC||a.tag==CARBON){
   float m=a.tag==CHROME?.911f:a.tag==WHEEL?.61f:a.tag==DISC?.43f:.069f;
   V env=studio(p,r,a.tag==CHROME?.034f:.24f);
   float rough=(a.tag==DISC?.36f+.072f*sin(289.f*a.s.y):1.f);
   return (c*(.187f*bright)+mix(c,V(1.f),.21f)*env*m)*vis*rough;
  }
  V env=studio(p,r,.021f);
  float flake=noise3(p*247);
  float spec=.051f+.689f*fres;
  V base=c*(bright*(.72f+.049f*flake))*(1-.602f*fres);
  base+=c*env*.15f;
  if(control)return c*(.49f+.431f*key);
  return (base+env*spec)*vis;
 }
 V floor(V r){
  V b=V(.0013f,.0021f,.0036f);
  float y=r.y;
  if(y>.009f)return b+V(.047f,.079f,.122f)*peak(y,.018f,.108f);
  if(y>-.07f)return mix(V(.046f,.076f,.112f),b+V(.047f,.079f,.122f)*peak(y,.018f,.108f),ss(-.07f,0.f,y));
  V p=eye+r*(-eye.y/y);
  float shade=ss(.663f,1.961f,norm2(V(p.x/2.365f,0,p.z/.974f)));
  for(float x:{-1.36f,1.341f})for(float z:{-.824f,.824f})
   shade*=1-.994f*peak(p.x,x,.331f)*peak(p.z,z,.219f);
  float key=peak(p.x,roll,1.72f);
  float shine=peak(p.x,0.f,4.317f)*peak(p.z,0.f,3.73f);
  V ambient=mix(V(.046f,.076f,.112f),V(.012f,.019f,.032f),shine);
  V c=ambient+V(.041f,.032f,.028f)*shine*key;
  c*=.084f+.916f*shade;
  return mix(b,c,ss(-.6f,-.193f,y)+.51f*ss(-.19f,-.48f,y));
 }
 void fill(Stage&S,bool mirror){
  V k(1,mirror?-1.f:1.f,1);
  S.aim(eye*k,target*k,width);
  Coupe model{S};
  model.build();
  S.resolve([&](int i,V p,V N,V E,Film a){return paint(S,i,p,N,E,a);},[&](V r){return mirror?V(0):floor(r);});
 }
};
void draw(int w,int h,int f){
 Booth studio(f/24.f);
 Stage S(w,h,2),ref(w,h,1);
 studio.fill(S,false);studio.fill(ref,true);
 ref.image.blur(max(1,w/263),2);
 for(int y=0;y<S.h;y++)for(int x=0;x<S.w;x++){
  int k=y*S.w+x;
  if(S.hit[k].tag==0)S.image.px[k]+=ref.image.sample(.5f*x,h-.5f*y)*.113f;
 }
 S.print(7.52f,2.51f,2.1f,.086f,.006f,1.129f,.951f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)draw(w,h,f+i);
}
