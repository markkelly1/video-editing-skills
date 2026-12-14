// No studio fill. The one hot coil supplies the direct light and a warm bounce.
#include "nest.hpp"
V tone(Stage&S,int k,V p,V N,V E,Film a){
 V V0=lamp-p,L=unit(V0);
 float fall=1.77f/(.26f+norm2(V0));
 V R=reflect(-E,N);
 float n=sat(dot(L,N));
 float v=S.shade(p,.018f,4.21f);
 float ao=1-.789f*S.occlusion(k,N,.38f);
 float glint=sat(dot(R,L));
 if(a.tag==COIL)return V(11.87f,6.34f,1.01f);
 if(a.tag==PUPIL){
  V c=V(.008f,.004f,.006f)*(.65f+.46f*n);
  return c+V(.053f,.024f,.013f)*ss(.36f,.88f,R.x)+V(4.9f,3.1f,1.7f)*pow(glint,82.f)+V(.43f,.22f,.11f)*pow(glint,6.f);
 }
 if(a.tag==SLIT)return V(.016f,.006f,.002f);
 V c=a.c;
 float shiny=.047f,rough=18;
 if(a.tag==OAK){
  float g=fbm3(p*V(12,1.64f,4.6f),3);
  float stripe=sin(183.f*(p.y>.02f?p.x:p.z)+5*g);
  c*=.63f+.18f*stripe+.17f*noise3(p*94)+.164f*g;
  if(p.z<-.97f)c*=.29f;
  rough=23;shiny=.026f;
 }
 if(a.tag==HAY)c*=.926f+.123f*noise3(p*63);
 if(a.tag==BRASS||a.tag==STEM){
  c*=.71f+.21f*noise3(p*57);
  shiny=1.28f;rough=47;
 }
 if(a.tag==GRAPHITE){shiny=.78f;rough=38;}
 if(a.tag==BILL){shiny=.34f;rough=32;}
 if(a.tag==SHELL){
  c*=.89f+.076f*noise3(a.s*118)+.048f*fbm3(a.s*7,3);
  float fleck=ss(.67f,.77f,noise3(a.s*46)+.184f*noise3(a.s*132));
  c=mix(c,col(0x985625),fleck*.86f);
 }
 V bounce=V(.262f,.125f,.067f)*(.46f+.65f*sat(-N.y))/(.51f+sq(p.x-1.1f)+sq(p.y));
 V color=c*(tungsten*(v*n*fall)+bounce+V(.038f,.022f,.014f));
 color+=tungsten*(shiny*pow(glint,rough)*fall*v);
 if(a.tag==DOWN)color+=V(.194f,.081f,.012f)*fall*(.63f+v);
 if(a.tag==SHELL||a.tag==MEMBRANE)color+=V(.084f,.022f,.004f)*fall*(.59f+.42f*n);
 if(control)color=c*V(.84f,.579f,.343f)*(.57f+.47f*sat(N.z));
 return color*ao;
}
void glass(Stage&S){
 // Thin borosilicate. A pair of weak reflected strips and a grazing line
 // preserve the view of the coil through both sides of the envelope.
 V C=lamp+Y*.048f;
 float r=.481f;
 for(int j=0;j<S.h;j++)for(int i=0;i<S.w;i++){
  V origin=S.eye.p-C;
  V dir=unit(S.eye.ray(i+.5f,j+.5f));
  float b=dot(origin,dir),disc=b*b-dot(origin,origin)+r*r;
  if(disc<0)continue;
  float d=-b-sqrt(disc);
  int k=i+j*S.w;
  if(S.z[k]<d)continue;
  V n=unit(origin+dir*d),p=C+n*r,R=reflect(dir,n);
  float fog=pow(sat(1+dot(n,dir)),2.1f);
  float panel=peak(R.x,-.91f,.064f)*peak(R.y,.034f,.23f);
  float halo=peak(R.x,.73f,.086f)*peak(R.y,.442f,.27f);
  float stripe=peak(n.y,.77f,.022f)*peak(n.x,.35f,.14f);
  S.image.px[k]+=V(.97f,.62f,.26f)*(.58f*fog+.23f*panel+.14f*halo+.38f*stripe);
 }
}
void draw(int w,int h,int f){
 float t=f/24.f;
 Hatch chick(t);
 Stage S(w,h,2);
 S.aim(V(.681f-.85f*ss(0,6,t),1.43f,6.39f),V(-.174f,1.042f+.091f*chick.emerge,0),5.21f-.462f*ss(.5f,5.96f,t));
 S.light(V(1,0,0),V(0),6,1250);
 S.key.aim(S.ls,S.ls,lamp,egg,4.61f);
 bench(S);chick.bird(S);chick.halves(S);tidelamp(S);
 S.resolve([&](int k,V p,V N,V E,Film a){return tone(S,k,p,N,E,a);},[&](V d){return V(.004f,.001f,.0006f);});
 chick.fluff(S);glass(S);
 V l=S.eye.scan(lamp);
 for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
  float r2=(sq(i-l.x)+sq(j-l.y))/sq(S.eye.f/6.31f);
  S.image(i,j)+=tungsten*(.31f/(1+16*r2)+.029f/(1+1.21f*r2));
 }
 S.print(6.19f,11,4,.091f,.008f,1.06f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)draw(w,h,f+i);
}
