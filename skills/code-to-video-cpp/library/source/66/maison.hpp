#pragma once
#include "anatomy.hpp"
namespace Maison {
enum{BISQUE=401,KOHL,PERFUME,SATIN,VELVET,EMBER,SKIN,BOUCLE,BRONZE,PEARL,MIRRORBAND,RUBY,HAT,WELT};
const V pearl=rgb(0xfff3da),velvet=rgb(0x170f1c),slate=rgb(0x262738),dark=rgb(0x130c19),red=rgb(0xb90921),wine=rgb(0x740c21),ruby=rgb(0xe62a31),gold=rgb(0xffb95f),russet=rgb(0xc9764b);
float reveal(float f){return s(74,96,f);}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==BRIGHT||m==LAMP)return c;
 float nv=sat(dot(n,e)),rim=pow4(1-nv),nl=dot(d.lamp,n),a=d.ao(x,y,n,z);
 float sh=d.shade(p,n);
 V r=reflect(-e,n);
 float hair=pow16(sat(dot(n,norm(V{.52f,.81f,-.42f}))));
 float edge=sq(sat(dot(n,norm(V{-.6f,.52f,-.58f}))));
 float wall=sat(.58f*n.y+.24f*n.z+.42f);
 V lit=mix(V{.55f,.44f,.427f},V{.803f,.83f,.844f},wall)+V{.42f,.347f,.285f}*(sh*sat(.12f+nl))+V{.32f,.207f,.092f}*edge;
 float shine=pow16(sat(dot(n,norm(e+d.lamp))));
 if(m==PERFUME)return c*(.64f+.32f*sat(n.y)+.32f*shine);
 if(m==BISQUE||m==KOHL||m==RUBY||m==HAT){
   float clay=noise(uv*91);
   V c1=c*lit*(.79f+.21f*a+.021f*clay);
   if(m==BISQUE){
     c1=c1*(.82f+.18f*s(.34f,1.93f,p.y));
     c1+=V{39,25,18}*(rim+shine*.5f);
     c1=mix(c1,rgb(0xe9837c),.248f*gauss((abs(uv.x)-.763f)/.311f)*gauss((uv.y-1.763f)/.262f)*s(.65f,1.17f,uv.z));
   }
   if(m==KOHL)c1+=V{31,11,4}*(shine+edge);
   if(m==RUBY)c1+=V{102,69,39}*(pow8(shine)+rim*.43f);
   if(m==HAT)c1=c1+V{34,18,17}*(.44f*shine+rim)*(.91f+.22f*clay);
   return c1;
 }
 if(m==BRONZE){
  V metal=d.base(GOLD,p,n,e,c,uv,x,y,z);
  return metal*(.84f+.15f*sh)+V{79,36,14}*(rim+.52f*pow4(sat(.99f-abs(r.y)*2)));
 }
 if(m==MIRRORBAND){
  float j=hypot2(p.x*.78f,p.z-.26f);
  V wash=mix(rgb(0x211627),rgb(0x03050d),s(.08f,3.7f,j));
  float band=ink(abs(j-1.765f)-.015f,.012f)+ink(abs(j-1.824f)-.008f,.009f);
  float refl=gauss((abs(p.x)-2.588f-.31f*sin(p.z*1.3f))/.693f);
  float step=gauss((j-1.75f)/.036f);
  return (wash+V{89,72,48}*refl+V{200,121,49}*(band+.16f*step))*(.41f+.59f*sh)*a;
 }
 // The model crosses the fixed slit of light at the front of the window.
 float spot=s(-1.486f,-.027f,p.z)*reveal(d.frame);
 float edgeCue=s(32,50,d.frame)*(1-s(81,99,d.frame));
 if(m==WELT)return mix(rgb(0x05040a),mix(c,c*lit,1-edgeCue),sat(edgeCue+spot));
 float mid=pow4(sat(.92f-abs(n.x+.47f*n.y+.18f)*.77f));
 if(m==SATIN && uv.z>3 && uv.y>.944f){m=EMBER;c=ruby;}
 V res{};
 if(m==SATIN||m==VELVET||m==EMBER){
  float silk=sin(uv.x*245.f+.82f*sin(uv.y*3));
  float fold=mid*(.83f+.14f*silk)+.12f*edge+.14f*hair;
  V glint=V{44,41,67}*(.18f+fold)+V{108,73,41}*(rim*.56f+shine*.29f);
  res=c*(.31f+.59f*sat(nl+.12f)+.284f*mid)+glint*(m==VELVET?.38f:1.f);
  if(m==EMBER)res=c*(.53f+.36f*sh+.32f*mid)+glint*.52f;
 }else if(m==SKIN){
   res=c*lit*(.66f+.41f*sh)+V{47,28,19}*(shine+.63f*rim);
 }else if(m==BOUCLE){
   res=c*(.551f+.61f*sh)+(V{53,29,20}*(.34f+shine+rim+edge))*(1+.12f*noise(uv*105));
 }else if(m==PEARL){
   res=d.base(GOLD,p,n,e,c,uv,x,y,z)+c*(rim*.26f+.38f);
 }else return d.base(m,p,n,e,c,uv,x,y,z);
 if(m==PEARL && p.y<2.169f)spot=max(spot,edgeCue*.314f);
 if((m==SATIN||m==EMBER)&&uv.z>=2.5f){
   float side=pow4(abs(sinf(uv.x)));
   V contour=V{245,31,45}*(.037f+.57f*side)+V{37,24,41}*(mid+.302f*shine);
   if(m==EMBER)contour=V{252,42,33};
   return mix(mix(rgb(0x05040a),contour,edgeCue),res*(.76f+.24f*a),spot);
 }
 
 return mix(rgb(0x05040a),res*(.74f+.26f*a),spot);
}
// Analytic profile, fused with the cheek ellipsoid by distance from the midline.
constexpr float centre=2.133f;
V porcelain(float y,float a){
 float ca=cosf(a),sn=sinf(a);
 float breadth=.856f+.397f*s(.12f,2.22f,y)+.061f*gauss((y-1.816f)/.571f);
 float dome=sqrtf(pos(1-sq(pos(y-2.447f)/1.26f)));
 float lateral=sn*breadth*dome;
 float r0=1.051f+.391f*s(.08f,1.85f,y)+.013f*gauss((y-2.52f)/.429f);
 float bottom=s(.028f,.916f,y);
 float outline=1.226f-.707f*bottom-.062f*gauss((y-.873f)/.18f);
 outline-=.095f*s(.936f,1.217f,y);
 outline-=.041f*gauss((y-1.212f)/.108f)+.061f*gauss((y-1.385f)/.101f);
 outline+=.033f*gauss((y-1.296f)/.043f);
 float nose=gauss((y-1.713f)/(y>1.713f?.253f:.109f));
 outline-=.184f*nose;
 outline+=.063f*gauss((y-2.143f)/.213f);
 outline-=.077f*gauss((y-2.486f)/.152f);
 outline+=.257f*s(2.48f,2.856f,y);
 float face=pos(ca),front=centre-outline;
 float broad=.923f+.766f*s(.068f,1.48f,y)-.146f*s(2.377f,2.823f,y);
 float core=mix(broad,front,gauss(lateral/(.371f-.163f*nose)));
 float depth=mix(r0,core,s(-.287f,.42f,ca))*ca*dome;
 depth-=.103f*gauss((abs(lateral)-.495f)/.342f)*gauss((y-2.091f)/.248f)*face;
 depth+=.103f*gauss((abs(lateral)-.607f)/.38f)*gauss((y-1.741f)/.352f)*face;
 if(control)depth=ca*(.811f+.866f*sqrtf(pos(1-sq((y-1.907f)/1.739f))))*dome;
 return {lateral,y,depth};
}
void stand(Stage&d,float side){
 float f=d.frame,t=smooth5(0,44,f),unmask=smooth5(75,126,f);
 float turn=(.46f+.54f*t-.148f*unmask)*pi*.5f;
 Local h{d,{side*(centre+.078f*(1-t)+.58f*unmask), .139f,0},ry(-side*turn)};
 d.grid(BISQUE,130,142,[&](float u,float v){V p=porcelain(v*3.7f,tau*u);return Vertex{h.at(p),pearl,p};},true);
 // Paint lips and eyelids on the sculpted relief. Their ridges stand proud.
 for(float j:{1.f,-1.f}){
  if(j>0)for(int layer=0;layer<2;layer++){
   int which=layer;
   d.grid(RUBY,55,8,[&](float u,float v){
     float a=(u-.5f)*.653f;
     float m=1-sq(u*2-1);
     float y=1.302f-.036f*(1-m);
     float height=which?.124f-.029f*gauss(a/.077f):-.114f;
     y+=height*v*m;
     V q=porcelain(y,a)+Z*(.024f*(1+.65f*m*sinf(pi*v)));
     return Vertex{h.at(q),which?red:wine,q};
   });
  }
  auto lash=[&](float u,float y){
    float a=(.138f+.699f*u)*j;
    return porcelain(y,a)+Z*.027f;
  };
  d.grid(KOHL,42,5,[&](float u,float v){
    float y=2.104f+.172f*sq(u-.294f)+.068f*sq(u)+.098f*sqrtf(pos(1-sq(u*2-1)))*v;
    V q=lash(u,y);return Vertex{h.at(q),dark,q};
  });
  d.grid(KOHL,37,4,[&](float u,float v){
    float y=2.384f+.139f*sinf(.973f*pi*u)+.072f*(1-u)*v;
    V q=lash(u,y);return Vertex{h.at(q),velvet,q};
  });
  for(int i=0;i<5;i++){
    float t=.51f+i*.085f;
    V p=lash(t,2.139f+.173f*sq(t-.311f)+.043f*t*t);
    h.bar(p,p+V{j*(.044f+i*.01f),.088f,.147f+i*.017f},.021f,dark,KOHL,9,.002f);
  }
  V ear={j*1.216f,1.89f,.065f};
  h.ell(ear,{.165f,.365f,.203f},pearl,BISQUE);
  h.ring(ear+V{j*.126f,-.168f,.086f},.184f,.041f,gold,BRONZE,ry(pi/2),36);
  h.ell(ear+V{j*.145f,-.179f,.081f},gray(.149f),ruby,RUBY);
  h.ring(ear+V{j*.125f,-.543f,.077f},.176f,.027f,gold,BRONZE,ry(pi/2),36);
  h.ell(ear+V{j*.15f,-.581f,.078f},{.099f,.218f,.111f},ruby,RUBY);
 }
 Local hat=h.child({0,2.803f,.026f},rx(.071f)*rz(-side*.127f));
 hat.ell({0,.359f,-.099f},{1.403f,.853f,1.61f},velvet,HAT,{},58);
 hat.ell({0,.044f,-.101f},{1.62f,.106f,1.904f},velvet,HAT,{},66);
 for(int i=0;i<3;i++){
  float y=.13f+i*.064f;
  hat.arc({0,y,-.093f},X*1.412f,Z*1.673f,0,tau,.019f,gold,BRONZE,71);
 }
 hat.arc({0,.036f,-.091f},X*1.626f,Z*1.904f,0,tau,.029f,gold,BRONZE,76);
 Local rosette=hat.child({side*1.158f,.386f,.886f},ry(pi*.334f*side)*rx(-.22f));
 for(int i=0;i<14;i++){
  float a=i*2.39997f,w=i/14.f;
  Local petal=rosette.child(xy(a)*(.122f+.245f*w)+Z*(.074f*(1-w)),rz(a)*ry(-.477f+.401f*w));
  petal.ell(O,{.177f+.116f*w,.098f+.057f*w,.052f},i%2?red:ruby,RUBY);
 }
 rosette.ell(Z*.213f,gray(.146f),gold,BRONZE);
 for(int j=0;j<5;j++)h.ring(Y*(.081f+j*.054f),.954f+.021f*j,.028f,gold,BRONZE,rx(pi/2),61);
}
struct Walk{float z,x,t,angle,beat;};
Walk walk(float f){
 float t=smooth5(61,132,f),advance=smooth5(63,126,f);
 float u=s(94,133,f);
 return {-2.117f+3.87f*t,.087f*sinf(t*5*pi),t,.21f*sinf(t*4*pi)+1.19f*u,.025f*cosf(t*10*pi)};
}
void couturier(Stage&d){
 float f=d.frame;
 Walk a=walk(f);
 Local body{d,{a.x,0,a.z},ry(a.angle)};
 V hip={0,1.593f+a.beat,0};
 float flourish=smooth5(89,137,f);
 Local upper=body.child(hip,rz(.045f*sinf(a.t*3*pi)));
 auto dressline=[](float h){
  static const vector<V> shape={{1.601f,.393f,.301f},{1.727f,.312f,.227f},{1.868f,.243f,.178f},{2.021f,.277f,.186f},{2.176f,.353f,.219f},{2.316f,.364f,.217f},{2.411f,.433f,.171f},{2.493f,.29f,.146f},{2.576f,.142f,.119f},{2.708f,.119f,.114f}};
  return through(shape,h);
 };
 d.grid(SKIN,49,25,[&](float u,float v){
   V h=dressline(.184f+.816f*v);V p={h.y*sinf(tau*u),h.x-1.595f,h.z*cosf(tau*u)};
   return Vertex{upper.at(p),russet,p};
 },true);
 d.grid(SATIN,56,32,[&](float u,float v){
   float k=tau*u;
   V h=dressline(.172f+v*.404f);float cap=.109f*abs(sinf(2*k))-.068f;
   V p={(h.y+.014f)*sinf(k),h.x-1.593f+cap*pow4(v),(h.z+.038f)*cosf(k)};
   return Vertex{upper.at(p),dark,{k,v,3}};
 },true);
 d.tube(WELT,92,9,[&](float u){
   float k=tau*u;V h=dressline(.576f);
   float cap=.109f*abs(sinf(2*k))-.068f;
   return upper.at({(h.y+.024f)*sinf(k),h.x-1.593f+cap,(h.z+.042f)*cosf(k)});
 },V{286,49,39},.025f);
 for(float sg:{-1.f,1.f}){
   upper.path({{sg*.276f,.766f,.181f},{sg*.343f,.892f,.118f},{sg*.365f,.908f,.015f},{sg*.332f,.863f,-.112f},{sg*.277f,.766f,-.161f}},.028f,ruby,WELT);
 }
 for(int k=0;k<3;k++)upper.ring(Y*(.225f+k*.037f),.25f-.004f*k,.015f,gold,PEARL,rx(pi/2),44);
 // The train lags the waist. Its outer flutes lift to show the lining.
 auto gown=[&](float u,float v,float inside){
  float theta=tau*u;
  float angle=theta-.96f*flourish*sq(v)-.142f*sin(13*a.t-3*v)*v;
  float fan=pow4(sat(.52f-.5f*cosf(theta+.56f)));
  float base=.385f-.108f*(1-s(0,.117f,v))+.216f*v+.489f*pow4(v)+.196f*sq(v);
  float lift=.613f*flourish*pow4(sat(.47f-.52f*cosf(theta+1.25f)))*sq(v);
  float pleat=(.013f+.128f*sq(v))*sinf(13*theta+v*.931f+.79f*sinf(4*theta));
  float skirt=base+pleat+(.289f+1.036f*flourish)*fan*sq(v)+inside*.036f;
  float y=(hip.y+.226f)*(1-v)+(.033f+lift+.057f*sq(sinf(6*theta+v)))*v;
  V q={skirt*sinf(angle),y,skirt*cosf(angle)*.796f-.17f*v};
  return q;
 };
 for(int j=0;j<2;j++){
  d.grid(j?EMBER:SATIN,142,43,[&](float u,float v){
   V q=gown(u,v,j?-1.f:0.f);
   return Vertex{body.at(q),j?red:velvet,{tau*u,v,4}};
  },true);
 }
 
 d.tube(WELT,188,7,[&](float u){return body.at(gown(u,.94f,.39f));},gold,.016f);
 // Profile and hair are carved separately to keep the eyelids crisp on the turn.
 Local face=upper.child({0,1.251f,.048f},ry(-.47f*flourish)*rx(.129f-.161f*flourish));
 d.globe(SKIN,44,28,[&](V q,float u,float v){
   float g=.869f+.132f*s(-.69f,.393f,q.y);
   V p={.213f*q.x*g,.285f*q.y,.216f*q.z+.054f*pos(-q.y)};
   p.z+=.048f*gauss(p.x/.042f)*gauss((p.y+.037f)/.083f)*s(.0f,.126f,p.z);
   return Vertex{face.at(p),russet,p};
 });
 face.ell({0,.102f,-.076f},{.257f,.264f,.255f},dark,BOUCLE,{},34);
 face.ell({0,.297f,-.194f},{.182f,.203f,.19f},velvet,BOUCLE);
 for(int j=0;j<12;j++){
   float v=j/11.f;
   V p={-.182f+v*.347f,.226f+.026f*cosf(v*5),.096f+.057f*sinf(v*pi)};
   face.ell(p,{.049f,.129f-.054f*v,.052f},velvet,BOUCLE,rz(.94f),14);
 }
 face.ell({0,-.127f,.211f},{.061f,.022f,.021f},rgb(0xea0921),EMBER);
 for(float side:{-1.f,1.f}){
  float vis=s(98,109,f);
  Local glance=face.child({side*.086f,.015f,.191f},ry(side*.373f)*rz(.119f*side));
  glance.ell({0,.002f,0},{.066f,.011f+.021f*vis,.011f},dark,BOUCLE);
  if(vis>.02f){
    glance.ell({0,-.003f,.007f},{.047f,.022f*vis,.012f},pearl,SKIN);
    glance.ell({-.009f,-.001f,.018f},{.023f,.021f*vis,.008f},dark,VELVET);
    glance.ell({-.014f,.004f,.025f},gray(.006f*vis),pearl,PEARL);
  }
  face.path({{.012f*side,-.126f,.218f},{.038f*side,-.123f,.208f},{.071f*side,-.101f,.196f}},.009f,ruby,EMBER,7);
  face.path({{side*.039f,.072f,.201f},{side*.091f,.089f,.18f},{side*.141f,.074f,.136f}},.009f,dark,BOUCLE);
  face.ell({side*.208f,-.041f,.014f},gray(.043f),gold,PEARL);
  face.ell({side*.219f,-.139f,.021f},{.027f,.086f,.032f},pearl,PEARL);
  V sh=upper.at({side*.387f,.794f,.01f});
  float gest=s(80,122,f),fall=s(122,143,f);
  V dir=norm(body.b*V{side*(.085f+gest*(side>0?.65f:1.21f)),-1+.329f*gest,.018f-.237f*side*sinf(5*pi*a.t)});
  V joint=sh+dir*.465f;
  V wrist=joint+norm(body.b*V{side*(.053f+gest*1.17f),-.818f+1.18f*gest-.377f*fall,.282f+.77f*gest})*.438f;
  V tip=wrist+norm(body.b*V{side*(.112f+1.22f*gest),-.922f+.886f*gest,.419f})*.234f;
  arm(d,sh,joint,wrist,body.b.z,russet,SKIN,.987f);
  tendon(d,mix(sh,joint,.645f),joint,body.b.z,{{-.056f,.083f,.082f},{.009f,.088f,.081f},{.493f,.076f,.061f},{1.13f,.066f,.064f}},dark,SATIN);
  tendon(d,joint,wrist,body.b.z,{{-.07f,.06f,.067f},{.13f,.079f,.066f},{.413f,.073f,.061f},{1.06f,.047f,.041f}},dark,SATIN);
  palm(d,wrist,tip,body.b.z*side,dark,side,VELVET);
  d.ring(PEARL,mix(wrist,joint,.176f),orient(wrist-joint),.062f,.014f,gold,26);
 }
 for(int j=0;j<=24;j++){
  float t=j*pi/24;
  upper.ell({.223f*cosf(t),.913f-.152f*sin(t),.193f*sinf(t)},gray(.024f),pearl,PEARL,{},11);
 }
}
void set(Stage&d){
 float t=smooth5(0,46,d.frame),sweep=smooth5(90,149,d.frame);
 V aim={-.047f*sweep,1.939f-.154f*sweep,.086f+1.15f*sweep};
 d.view(mix(V{2.2f,2.396f,14.6f},V{0,2.168f,15.2f},t)+V{1.22f,.958f,-1.056f}*sweep,aim,7.566f+.444f*sweep-.837f*t*(1-smooth5(68,112,d.frame)),aim,32.f,.025f*(1-t)-.035f*sweep);
 d.sun({-.611f,1,.953f},{0,1.85f,0},11.31f);
 d.ambient=.353f;d.sky=rgb(0xf1ddb8);d.ground=rgb(0x762539);d.softness=.084f;
 d.exposure=1;d.bloom=.072f;d.vignette=.45f;d.grain=1.961f;d.keep=.956f;
 Local stage{d};
 stage.box({0,2,-4.82f},{22,8,.24f},rgb(0x05040a),0,BRIGHT);
 d.grid(MIRRORBAND,11,9,[&](float u,float v){return Vertex{{u*22-11,0,v*16-8},velvet,O};});
 for(float j:{-1.f,1.f}){
  stage.rod({j*(centre+.58f*smooth5(75,126,d.frame)),0,0},{j*(centre+.58f*smooth5(75,126,d.frame)),.157f,0},1.39f,velvet,GLAZE,60);
 }
 stand(d,-1);stand(d,1);
 int first=d.verts.size();couturier(d);
 float k=1+.114f*(1-smooth5(73,108,d.frame));
 for(int i=first;i<int(d.verts.size());i++)d.verts[i].p=V{d.verts[i].p.x*k,d.verts[i].p.y,d.verts[i].p.z};
}
}
