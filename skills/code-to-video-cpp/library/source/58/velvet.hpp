#pragma once
#include "portrait.hpp"
namespace wings {
struct Debut{
 Lens& s;Actor A;float f,fall,wet,approach,release,joy,look;
 Debut(Lens& s):s(s),A{s},f(s.f){
   fall=S(11,58,f);wet=S(4,18,f)*(1-S(84,109,f));approach=S(48,81,f);release=S(107,135,f);joy=S(88,119,f);look=S(111,119,f);
   A.comic=true;A.age=1;A.hair=rgb(0x483131);A.wide=.15f;A.lips=rgb(0xc2202a);A.iris=rgb(0x6faab3);
   float turn=.18f-.05f*S(10,32,f)-.04f*S(61,99,f)+.16f*S(117,143,f);
   A.skull=pose({-4+5*look,2.7f*sn(f*.04f)+4*joy,4*S(60,107,f)},turn,.145f+.09f*S(20,66,f)-.29f*S(93,138,f),.048f+.06f*S(21,81,f)-.22f*joy);
   A.gaze=mix(V(124,13,440),V(0,-196,480),S(13,23,f));A.gaze=mix(A.gaze,V(347,78,574),look);
   A.blink=window(6,11,13,21,f)+window(76,83,92,105,f)+window(126,129,130,136,f);
   A.squint=.11f+.18f*joy;A.sad=1-.78f*joy;A.brow=1.6f-3*S(40,76,f)+3*look;A.alarm=.69f*look;
   A.smile=.23f-.31f*S(10,46,f)+.81f*joy;A.open=.09f+.18f*g(f,56,17)+.37f*look;
   A.asym=-S(26,65,f)+3.3f*joy;A.cut=S(38,58,f);A.push=S(80,101,f);A.press=window(72,80,104,112,f);
   A.tipX=33.4f+4.8f*A.push;A.tipY=-46.6f+15.1f*A.push;
 }
 float trail(float y)const{return 29.65f-.138f*y+1.6f*sn((y+4)*.168f)-1.15f*sn(y*.29f);}
 float end()const{return -1.5f-55*fall+7*g(f,37,7)-4.3f*S(58,87,f);}
 void curtains(){
   for(float d:{1.f,-1.f}){
    s.grid(209,31,CURTAIN,[&](float u,float v){
      float x=64+367*u,y=-375+811*v;
      float a=u*48+sn(6*v+u*3.1f)*.71f+.41f*sn(15*u-2*v)+.32f*sn(51*u);
      float z=-207+28*sn(a)+7*sn(2*a-.6f)+35*S(.32f,1,u);
      x+=28*sn(3.1f*v+1.6f+4.2f*u);
      return Point({x*d,y,z},rgb(0x9c1432)*(.52f+.45f*u),x,y);
    });
    for(int j=0;j<2;j++)s.tube(64,9,METAL,rgb(0xb57638),[&](float t){
      float x=64+28*sn(3.1f*t+1.6f)+j*4,y=-375+811*t,z=-188+28*sn(sn(6*t)*.71f+.41f*sn(-2*t));
      return V(x*d,y,z);
    },1.3f);
   }
   for(int k=-4;k<9;k++){
    s.egg({-139-14*sn(k*.47f),-185+41.f*k,-138},{5.4f,6.2f,5.4f},rgb(0xf38832),LAMP,13,8);
   }
   s.egg({0,-227,-32},{167,113,71},rgb(0x1e4860),CLOTH,45,26);
   A.neck({0,-157,-14});
   // Two concentric pleated lace ruffs pulled up around the neck.
   for(int j=0;j<2;j++)s.grid(396,16,SILK,[&](float u,float v){
     float a=(u-.5f)*tau+.04f*j,b=34*a+1.16f*j+.12f*sn(a*6+f*.04f);
     float r=42+(74-16*j)*v+5*sn(b)*v;
     float y=-111+14*j+12*v*cs(b)-13*v*v+sn(a*3)*5+4*cs(a*2)+2*sn(f*.045f);
     return Point({r*sn(a),y,r*.81f*cs(a)-13},mix(rgb(0xb6a993),rgb(0xffeccb),.7f*v),a*60,v*65);
   },true);
 }
 void locks(){
  Local head(s,A.skull);
  // Side tufts have an underlying dense mass and a cloud of curled guard hair.
  for(float d:{-1.f,1.f}){
   for(int j=0;j<11;j++){
    float v=j/10.f;
    V p={d*(65+8*sn(pi*v)-11*v),9+62*v,-1+15*sn(v*pi)};
    s.egg(p,{17,18,24},rgb(0x574137),HAIR,16,8);
   }
   for(int j=0;j<272;j++){
     float v=noise(j,14,5),u=randpm(j,87);
     V p={d*(67+8*sn(pi*v)-10*v),5+58*v,8+22*u};
     V c=mix(rgb(0x4a3631),rgb(0xead9bb),sq(noise(j,427)));
     float a=7*randpm(j,2),curl=4.1f+3*noise(j,11),r=.41f+.92f*noise(j,12);
     s.tube(18,4,HAIR,c,[&](float t){
       float angle=a+t*(6+6*noise(j,26));return p+V(d*(22*t+curl*sn(angle)),t*(16+12*randpm(j,44))+curl*cs(angle),t*11-curl*sn(angle));
     },[&](float t){return r*(1.02f-t*t);});
   }
  }
  // Tiny tilted bowler with a distressed gilt band.
  Local hat(s,pose({-13,68,2},0,.06f,.21f));
  s.egg({0,21,0},{55,49,54},rgb(0x302531),CLOTH,46,27);
  s.grid(76,9,CLOTH,rgb(0x332735),371,22,[&](float u,float v){
    float a=tau*u,r=48+21*v;return V(sn(a)*r,7*v*v+5*sq(sn(a)),cs(a)*r);
  },true);
  s.grid(66,8,SILK,rgb(0x926342),340,15,[&](float u,float v){
    float r=55+2*v;return V(sn(tau*u)*r,3+12*v,cs(tau*u)*r);
  },true);
 }
 void rouge(){
  Local head(s,A.skull);
  s.grid(53,33,NOSE,[&](float u,float v){
     float a=tau*u,b=(v-.5f)*pi;
     V p={sn(a)*cs(b),sn(b),cs(a)*cs(b)};
     return Point(V(0,-24.3f,86)+p*V(19.1f,15.4f,17.2f),rgb(0xbc1720),a*18,b*15);
  },true);
  float y=end();
  if(wet>.02f){
   s.grid(15,83,TEAR,[&](float u,float v){
     float yy=mix(y+1,1.f,v),x=trail(yy)+(u-.5f)*(2.1f+2.6f*g(v,0,.11f))*wet;
     return Point(A.front(x,yy,.68f+sn(pi*u)*.81f*wet),rgb(0xffe3b1),u,v);
   });
   V p=A.front(trail(y),y,1.65f);
   s.grid(28,18,TEAR,[&](float u,float v){
     float a=tau*u,b=(v-.5f)*pi;
     float k=3.8f*(1-.31f*sn(b))*wet;
     V q=V(sn(a)*cs(b)*k,sn(b)*(4.8f+2*sn(pi*fall))*wet,cs(a)*cs(b)*k);
     return Point(p+q,mix(rgb(0xffe8cb),rgb(0xde4837),S(-35,-46,y)),u,v);
   },true);
  }
 }
 void gesture(){
  if(f<42||f>141)return;
  Local head(s,A.skull);
  float a=approach-release,b=1-a;
  V target=A.front(A.tipX,A.tipY,0);
  // Tip approaches below the eye and compresses the cheek. The curled fingers
  // lag the extension, with the nail plane turned towards the camera.
  V joint=target+V(3,-5,8.5f)+V(69,-110,72)*b;
  V dir=unit(V(.55f,-.84f,.21f+.34f*b)),dp=unit(V(.31f,-.76f,.51f)),db=unit(V(.29f,-.86f,.25f));
  V p=joint-dir*9,q=p+dir*21,r=q+dp*19,k=r+db*28;
  V skin=rgb(0xca7950);
  ringFinger(s,p,q,r,k,Z,7.18f,skin,A.press);
  s.egg(k+V(15,-17,-9),{32,38,19},skin,HAND,30,17,pose({},.34f,.3f,.18f));
  for(int j=0;j<3;j++){
   float m=j+1;
   float curl=S(63+3*j,95+2*j,f)-S(109,130,f);V root=k+V(13.5f*m,-2.8f*m,-5.4f*m);
   V pip=root+unit(V(-.23f+.12f*j,.88f,.38f-.26f*curl))*((j==1?33.f:30.f)-j*2.1f);
   V dip=pip+unit(V(-.29f,.59f-.44f*curl,-.81f))*20;
   V tip=dip+unit(V(.17f,-.57f,-.78f))*17;
   ringFinger(s,tip,dip,pip,root,unit(V(.61f,.1f,.75f)),7.6f-j*.18f,skin);
  }
 }
 V paint(Surface a)const{
   float x=a.u,y=a.v;
   if(y>120)return a.c;
   float d=abs(x),u=d/44;
   float flake=fnoise(x*1.17f,y*1.17f)+.6f*fnoise(.41f*x,.41f*y);
   float line=-50+23*sq(u)+.88f*sn(x*.25f);
   float pull=x>0?A.cut*(1-A.push):0;
   line-=pull*14*g(x,36,9);
   float stroke=(9.85f-4.1f*sq(u)+1.3f*sn(.36f*x));
   float shape=abs(y-line)+1.22f*flake;
   float m=S(stroke+1,stroke-1,shape)*S(47,40,d+.93f*flake);
   float track=S(4.8f,1.8f,abs(x-trail(y))+flake*.69f)*S(end()-2,end()+3,y)*S(2,-1,y);
   m*=1-track*(1-.85f*A.push);
   m+=track*S(-36,-43,y)*S(-64,-57,y)*.47f;
   V c=mix(a.c,mix(rgb(0xb81622),rgb(0xd5212b),sn(x*.26f)*.27f+.37f),sat(m));
   float l=abs(d-30-.09f*y)+.69f*flake;
   float black=S(12,10,l+.54f*abs(y-4))*S(26,16,abs(y-4))*S(17,12,y);
   c=mix(c,rgb(0x174051),black*(1-.91f*track));
   float cheek=S(9,6,sqrt(sq(d-49)+sq(y+16))+.74f*flake);
   c=mix(c,rgb(0xcf5749),.63f*cheek);
   return mix(c,rgb(0xd89b78),track*.48f*(1-.77f*A.push));
 }
 V develop(Surface a,int x,int y){
  V p=a.p,n=a.n,v=a.view,dir=unit(s.light.f.p-p);
  float nd=dot(n,dir),occ=s.obscurance(p,n,x,y),sh=s.visible(p,n,nd),nv=sat(dot(n,v));
  float rough=.037f,wrap=.04f;
  V sheen;
  if(a.mat==LAMP)return albedo(a.c)*1.5f;
  if(a.mat==EYE)return eyeLight(a,A.iris,s.key,dir,s.sky+.02f*K,.31f+.69f*sh,1.31f);
  float f1=fnoise(a.u*2.1f,a.v*2.1f),f2=fnoise(a.u*1.24f+132,a.v*1.29f);
  if(a.mat==FACE||a.mat==SKIN||a.mat==SKIN2||a.mat==HAND||a.mat==LIPS||a.mat==NAIL){
   if(a.mat==FACE)a.c=paint(a);
   float pore=fnoise(4.4f*a.u,4.4f*a.v);
   a.c*=1+.047f*f1+.044f*S(.49f,.92f,pore)-.072f*S(.39f,.89f,f2);
   float k=a.mat==FACE?.092f:.057f;
   n=unit(n+V(f1,f2,pore)*k);
   wrap=.16f;rough=a.mat==LIPS?.16f:(a.mat==NAIL?.27f:.045f);
  }
  if(a.mat==TEAR){
    V reflection=reflect(v,n);
    V bulb=s.key*(3.6f*p32(sat(dot(reflection,dir))));float fres=high(1-nv);
    return albedo(a.c)*(.14f+.65f*sh*pos(nd))*(.42f+.58f*nv)+bulb+s.key*(.48f*p32(sat(dot(reflection,unit(V(-.85f,-.42f,.37f))))))+V(.74f,.94f,1.11f)*(fres*.68f+p32(sat(dot(reflection,unit(V(-.46f,.69f,.5f))))));
  }
  if(a.mat==NOSE){rough=.11f;wrap=.074f;n=unit(n+.041f*V(f1,f2,0));a.c*=1+.054f*f1;}
  if(a.mat==CURTAIN){
    a.c*=.48f+.036f*f1;rough=.005f;
    sheen=albedo(a.c)*(.48f*high(1-nv)+.02f);
  }
  if(a.mat==HAIR){a.c*=.89f+.19f*f1;rough=.083f;}
  if(a.mat==SILK){a.c*=1+.075f*f1;rough=.116f;}
  if(a.mat==METAL){rough=.27f;sheen=albedo(a.c)*.08f;}
  if(a.mat==LASH)rough=.009f;
  V refl=reflect(v,n);float nl=sat((dot(n,dir)+wrap)/(1+wrap));
  float blinn=sat(dot(n,unit(v+dir)));
  float spec=mix(p16(blinn),p64(blinn),a.mat==NOSE?.82f:.5f);
  float spot=.42f+.58f*g(p.y,-19,100)*g(p.z,61,150);
  V key=s.key*(spot*sh);
  V rim=s.rim*sq(sat(dot(n,s.rimDir)))*occ;
  V fill=mix(s.bounce,s.sky,sat(.5f+.5f*n.y))*sq(occ);
  if(s.control)fill+=V(1.46f,1.14f,.97f)*(.72f+.29f*nv)*occ;
  V res=albedo(a.c)*(fill+key*(nl*(.58f+.42f*occ))+rim)+key*(spec*rough)+rim*(.024f+.24f*high(1-nv))+sheen;
  return res;
 }
 void run(){
  float t=s.t;
  V aim=A.skull(6,-18,57);
  s.camera(V(-123+192*S(0,126,f),-4+13*S(63,138,f),497-54*S(4,99,f)),aim,51.2f);
  s.focus=len(s.cam.f.p-A.skull(23,-7,63));
  s.keep=19;s.aperture=63;s.maxdisc=28;
  s.shadows(1440,V(239,43,146),{8,-14,37},.74f);
  s.key=V(2.17f,1.26f,.7f);
  s.sky=V(.019f,.022f,.032f);s.bounce={.021f,.011f,.008f};
  s.rim=V(.09f,.14f,.22f);s.rimDir=unit(V(-.5f,.55f,-1));
  s.contrast=1.104f;s.bloom=.049f;s.grain=1.58f;s.falloff=.93f;s.ao=.82f;s.bias=1.2f;s.penumbra=6;
  curtains(); A.head(); locks();rouge();gesture();
  s.shoot([&](Surface a,int x,int y){return develop(a,x,y);});
  s.focusPull();s.print();
 }
};
}
inline void velvet(Lens& s){wings::Debut(s).run();}
