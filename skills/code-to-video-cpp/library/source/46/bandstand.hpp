#pragma once
namespace parade {
const V poppy=rgb(0xbb1e2e),ruby=rgb(0xe52e28),velvet=rgb(0x073751),midnight=rgb(0x161837),gold=rgb(0xffb846),brass=rgb(0xd99531),silk=rgb(0xffd981),bone=rgb(0xfff5d6),ink=rgb(0x261724),walnut=rgb(0x73351f),amber=rgb(0xe7a369),green=rgb(0x075961),shoe=rgb(0x412323);
constexpr float beats[7]={8,24,40,54,66,78,84};
struct Music{
 float f,lean,kick,bend,surprise,eye,turn,wince,weight;
 V bell;
 Music(float t):f(t){
   kick=0;
   for(float beat:beats)kick+=bellShape(beat,t);
   lean=.055f*sinf(t*.161f)+.113f*kick-.102f*s(84,102,t);
   bend=.51f*pulse(101,112,115,134,t)+.107f*s(113,122,t);
   surprise=s(88,99,t);
   eye=s(112,121,t);
   turn=pulse(103,110,119,137,t);
   wince=pulse(100,105,109,113,t);
   weight=kick*.026f;
   bell={.942f-.139f*turn,2.923f-bend,.26f};
 }
 static float bellShape(float beat,float t){return ::bell((t-beat)/2.97f);}
};
void set(Stage&d,const Music&a){
 d.grid(WOOD,20,8,[&](float u,float v){V p{u*20-10,-.03f,12*v-6};return Vertex{p,rgb(0x9f4c2c),rx(pi/2)*p};});
 for(int j=-7;j<=6;j++){
   float x=j*1.08f;
   d.grid(VELVET,14,8,[&](float u,float v){V p{x+u*1.083f,7*v,-4.2f+.176f*cosf(tau*u)};return Vertex{p,green*(.65f+.17f*cosf(5*u+j)),p};});
   turn(d,GOLD,{2*x,0,-2.91f},{},brass,{{0,.22f},{.34f,.21f},{.46f,.12f},{4.53f,.12f},{4.69f,.185f},{4.75f,.19f}},18);
   if(j%2==0){
    V c{x,1.16f,-3.62f};
    d.ring(GOLD,c,{},1.174f,.067f,brass,58,9);
    for(int i=0;i<17;i++){
      V p=c+rz(i*tau/17)*Y*1.17f;
      d.ell(LAMP,p+Z*.073f,gray(.053f),rgb(0xffc573)*1.7f,{},11);
    }
    for(int i=0;i<9;i++)d.ell(WOOD,c+rz(i*tau/9)*Y*.55f,{.104f,.493f,.086f},rgb(0x328483),rz(i*tau/9),15);
   }
 }
 for(int i=0;i<27;i++){
   V c{(i-13)*.53f,.039f,-2.46f};
   d.ell(LAMP,c,gray(.116f),rgb(0xffbc51)*1.76f,{},12);
 }
 for(float v:{3.4f,4.74f})box(d,WOOD,{0,v,-3.28f},{12,.13f,.164f},rgb(0x603224));
}
constexpr float drumY=1.501f;
V drumC{-.864f,drumY,.26f};
void drum(Stage&d,const Music&a){
 V center=drumC;
 turn(d,WOOD,center,{},poppy,{{-1.12f,0},{-1.12f,1.16f},{-1.05f,1.17f},{-.05f,1.17f},{-.01f,1.13f}},72);
 for(int i=0;i<18;i++){
   float h=tau/18;
   V p=center+ry(h*i)*Z*1.159f;
   d.grid(CLOTH,7,5,[&](float u,float v){
      V q=ry((i+u)*h)*Z*1.173f-Y*(.069f+v*.937f);
      return Vertex{center+q,i%2?velvet:poppy,q};});
   d.ell(GOLD,p+ry(h*i)*Z*.039f-Y*.547f,{.102f,.157f,.044f},gold,ry(h*i)*rz(pi/4),16);
   for(int k=0;k<2;k++){
     V o=center+ry((i+.5f)*h)*Z*1.201f-Y*(.063f+k*.981f);
     V t=center+ry((i+1.49f)*h)*Z*1.201f-Y*(.063f+(1-k)*.981f);
     d.bar(THREAD,o,t,.022f,silk,7);
     d.ell(GOLD,o,gray(.05f),brass,{},13);
   }
 }
 for(float h:{0.f,-1.089f}){
   d.ring(GOLD,center+Y*h,rx(pi/2),1.171f,.059f,gold,74,11);
   d.ring(WOOD,center+Y*(h==0?-.115f:-.964f),rx(pi/2),1.171f,.041f,ruby,70,8);
 }
 for(float h:{-1.f,1.f})for(float j:{-1.f,1.f}){
   V p=center+V{h*.73f,-1.f,j*.71f};
   turn(d,WOOD,p,{},walnut,{{-.5f,.09f},{-.473f,.122f},{-.36f,.088f},{-.251f,.14f},{0,.146f}},16);
 }
 d.grid(LINEN,80,38,[&](float u,float v){
   float a0=tau*u;V q=V{cosf(a0),0,sinf(a0)}*(v*1.16f);
   q.y-=.07f*a.kick*(1-v*v)*(.6f+.4f*cosf(q.x*9.f));return Vertex{center+q,bone,q};},true);
}
struct Player{
 bool tuba;V stand,head,hip;M face,body;V coat,pants,trim,faceCol;
 float W,eye,bend;
 Player(bool trumpet,const Music&a):tuba(trumpet){
   W=tuba?1.06f:.93f;
   stand=tuba?V{2.25f,0,-.144f}:V{-2.473f,0,.079f};
   bend=tuba?a.bend:.041f*a.kick;
   hip=stand+V{tuba?.108f*a.turn:.05f*sinf(a.f*.14f),1.094f-bend,0};
   float lean=tuba?.07f+.176f*a.turn:-.057f-a.lean;
   body=rz(lean)*ry(tuba?-.377f:.566f);
   head=hip+body*(V{0,1.389f,.051f}*W);
   face=rz(lean+(tuba?-.157f*a.eye:.087f*a.surprise))*ry(tuba?-.34f-.342f*a.eye:.48f+.159f*a.surprise)*rx(tuba?.054f*a.turn:.15f+.055f*a.kick-.356f*a.surprise);
   coat=tuba?velvet:poppy;pants=tuba?poppy:midnight;trim=tuba?poppy:velvet;faceCol=tuba?rgb(0xb66a46):amber;
   eye=1-.953f*(tuba?a.wince+pulse(55,57,58,60,a.f):pulse(77,80,85,89,a.f)+pulse(28,31,32,35,a.f)+pulse(131,133,134,137,a.f));
 }
 V link(V p)const{return hip+body*(p*W);}
 V cheek(V p)const{return head+face*(p*W);}
};
void braid(Stage&d,V a,V b,V c,float r,V colour){
 d.tube(THREAD,17,7,[&](float u){return bez(a,b,c,u);},colour,r);
 for(int j=0;j<11;j++){
    float t=(j+.27f)/11;
    V o=bez(a,b,c,t),p=bez(a,b,c,t+.047f);
    d.bar(THREAD,o,p,r*1.21f,silk,7);
 }
}
void tailor(Stage&d,const Player&p,const Music&a){
 for(float h:{-1.f,1.f}){
   V leg=p.link({.224f*h,0,0}),sole=p.stand+V{h*.327f,.146f,.089f};
   M toe=ry((p.tuba?-.33f:.56f)+h*.221f);
   V k=knee(leg,sole,.531f,.534f,toe*V{h*.77f,0,.88f});
   d.ell(WOOD,sole,{.167f,.203f,.186f},shoe,toe);
   d.ell(GLAZE,sole+toe.z*.132f-Y*.055f,{.19f,.135f,.32f},shoe,toe);
   d.ell(WOOD,sole+toe.z*.132f-Y*.129f,{.196f,.047f,.334f},ink,toe);
   d.ell(GOLD,k,gray(.127f),brass,{},17);
   for(V link:{leg,sole}){
     d.loft(CLOTH,11,14,[&](float t){float r=.127f+.056f*t+.013f*sinf(t*5*pi);return Vertex{mix(k,link,t),p.pants,gray(r)};});
     d.tube(THREAD,8,6,[&](float t){return mix(k,link,t)+X*h*(.127f+.042f*t);},gold,.024f);
   }
   V s=p.link({.38f*h,.844f,0});
   d.ell(THREAD,s,{.247f,.114f,.31f},gold,p.body,21);
   for(int j=0;j<11;j++){
    float b=(j-5)*.28f;
    V o=s+p.body*V{.222f*h*cosf(b),0,.278f*sinf(b)};
    d.bar(THREAD,o,o-Y*(.133f+.032f*sin(13.f*j)),.023f,silk,8);
   }
 }
 M R=p.body;
 lathe(d,CLOTH,p.hip,R,29,36,p.coat,[&](float v){
  float t=1.15f*v-.178f;
  float r=.461f+.052f*cosf(v*tau)-.11f*v-.069f*bell((v-.38f)/.11f);
  return V{t*p.W,r*p.W,(r*.76f+.022f)*p.W};});
 V k=p.link({0,.99f,0});
 turn(d,CLOTH,k,R,p.trim,{{-.103f,.341f},{.132f,.308f}},28);
 d.ring(THREAD,k+R.y*.089f,R*rx(pi/2),.321f,.026f,gold,28,6);
 for(int i=0;i<4;i++){
   V c=p.link({0,.339f+.144f*i,.288f});
   V u=c+R*V{-.243f,.036f,-.059f},v=c+R*V{.243f,.036f,-.059f};
   braid(d,u,c+R*V{0,-.128f,.135f},v,.023f,gold);
   for(V q:{u,v})d.ell(GOLD,q,gray(.062f),gold,R,12);
 }
 for(float z:{.127f,-.09f})d.ring(THREAD,p.link({0,z,0}),R*rx(pi/2),z>.1f?.393f:.463f,.029f,silk,33,6);
}
void carve(Stage&d,const Player&p,const Music&a){
 V c=p.head;M B=p.face;float w=p.W;
 auto piece=[&](int m,V o,V r,V col,M R={},int n=24){d.ell(m,p.cheek(o),r*w,col,B*R,n);};
 d.globe(WOOD,39,30,[&](V q,float u,float v){
    V r=q*V{.464f,.483f,.443f};
    r.x*=1-.14f*q.y; r.z+=.057f*sq(q.y)*s(.17f,-.95f,q.y);
    return Vertex{c+B*r*w,p.faceCol,r};},.26f);
 float look=p.tuba? .156f-.69f*a.eye:.43f;
 for(float h:{-1.f,1.f}){
   piece(WOOD,{.462f*h,-.038f,0},{.098f,.165f,.118f},p.faceCol);
   piece(WOOD,{.501f*h,-.041f,.067f},{.054f,.113f,.066f},walnut);
   for(int j=0;j<4;j++)piece(WOOD,{(.362f+.03f*j)*h,.18f-.048f*j,.011f*j},{.106f,.123f,.101f},ink);
   piece(MASK,{.276f*h,-.122f,.332f},{.123f,.092f,.043f},rgb(0xcf4935),ry(h*.43f),21);
   V eye{.177f*h,.055f,.409f};
   M R=ry(look-.082f*h)*rx(p.tuba?-.03f:.26f-.57f*a.surprise);
   piece(GLAZE,eye,{.141f,.179f,.122f},bone);
   piece(EYE,eye+R.z*.111f,{.079f,.094f,.033f},ink,R);
   V up=eye+V{0,.187f+(p.tuba?.023f*a.turn-.089f*h*a.eye:.049f*a.surprise),.017f};
   piece(WOOD,up,{.141f,.037f,.043f},ink,rz((p.tuba?.27f*a.eye:-.24f)*h));
   // A painted wooden eyelid rotates around a pin at the centre of the bead.
   d.grid(WOOD,19,10,[&](float u,float v){
     float alpha=(u-.5f)*pi,beta=(1-v)*pi*.5f+v*(p.eye*2.69f-1.536f);
     V q{.15f*cosf(beta)*sinf(alpha),.188f*sinf(beta),.162f*cosf(beta)*cosf(alpha)};
     return Vertex{p.cheek(eye+q),v>.9f?ink:p.faceCol,q};});
 }
 piece(WOOD,{0,-.071f,.507f},{p.tuba?.146f:.13f,.151f,p.tuba?.189f:.241f},rgb(0xe28252),rx(.173f),22);
 piece(WOOD,{0,-.268f,.381f},{.129f,.067f+.04f*a.surprise,.051f},ink);
 if(!p.tuba)piece(MASK,{0,-.293f,.427f},{.059f,.03f,.022f},ruby);
 V cap=p.cheek({0,.28f,0});
 M tilt=B*rz(p.tuba?.04f:-.102f);
 turn(d,CLOTH,cap,tilt,p.trim,{{-.019f,.406f},{.077f,.448f},{.38f,.479f},{.448f,.456f},{.467f,.03f}},39);
 piece(GLAZE,{0,.265f,.304f},{.41f,.043f,.281f},ink,rx(.146f));
 for(float h:{.038f,.392f})d.ring(THREAD,cap+tilt.y*h,tilt*rx(pi/2),h>.1f?.473f:.432f,.023f,gold,41,7);
 for(int i=0;i<12;i++){
    M R=tilt*ry(i*tau/12);
    V o=cap+R*V{0,.2f,.464f};
    d.ell(GOLD,o,{.054f,.087f,.027f},gold,R*rz(.3f),12);
 }
 V pin=cap+tilt*V{0,.339f,.44f};
 d.ell(GOLD,pin,gray(.117f),gold,tilt,18);
 float sway=(p.tuba?.47f*a.turn:a.lean*2.04f)+.054f*sinf(.42f*a.f);
 for(int i=0;i<8;i++){
    M A=tilt*rz(sway+.052f*(i-4));
    d.loft(THREAD,19,8,[&](float t){
     V q=bez(pin,pin+A*V{-.1f,.32f,.07f},pin+A*V{.156f,.596f-.045f*abs(i-3),-.082f},t);
     float r=.013f+.032f*sinf(t*pi);
     return Vertex{q,i%2?p.coat:silk,gray(r)};});
 }
}
void sleeve(Stage&d,const Player&p,V palm,V axis,float h,float lag){
 V shoulder=p.link({h*.402f,.765f,0});
 V joint=knee(shoulder,palm,.61f,.653f,V{h*.76f,-.695f,-.388f});
 d.ell(GOLD,joint,gray(.137f),brass,{},16);
 for(V q:{shoulder,palm}){
   
   float b=sat(.5f+.5f*dot(norm(palm-joint),norm(shoulder-joint)));
   d.loft(CLOTH,26,15,[&](float v){
     float r=(.144f+.027f*v+.024f*(.7f+b)*sin(39.f*v+2*lag)*bell((v-.266f)/.23f))*p.W;
     return Vertex{mix(joint,q,v),p.coat,gray(r)};});
 }
 V dir=norm(palm-joint);
 M B=orient(dir);
 V cuff=palm-dir*(.204f+.061f*lag);
 d.bar(CLOTH,cuff-dir*.066f,cuff+dir*.091f,.193f,p.trim,21);
 for(float t:{-.057f,.068f})d.ring(THREAD,cuff+dir*t,B,.189f,.018f,gold,25,6);
 M G=orient(axis);
 d.ell(WOOD,palm,{.14f,.145f,.16f},bone,G,21);
 for(int i=0;i<4;i++)
  d.ell(WOOD,palm+G*V{0,.068f,.065f*i-.101f},{.118f,.087f,.049f},bone,G,14);
 d.ell(WOOD,palm+G*V{h*.101f,.08f,.091f},{.067f,.079f,.127f},bone,G*rx(.66f),15);
}
void blow(Stage&d,const Player&p,const Music&a){
 V bell=a.bell;
 M B=rz(.251f+.098f*a.turn)*rx(.223f);
 auto flare=[&](float v){return .127f+.076f*v+.498f*powf(v,5.3f);};
 d.grid(GOLD,54,40,[&](float u,float v){
   float r=flare(v);
   V q{r*cosf(tau*u),v*1.19f-1.19f,r*sinf(tau*u)};
   return Vertex{bell+B*q,gold,q};
 },true);
 d.grid(METALDARK,54,28,[&](float u,float v){
   float r=flare(v)-.024f;V q{r*cosf(tau*u),v*1.187f-1.187f,r*sinf(tau*u)};
   return Vertex{bell+B*q,mix(rgb(0x391522),brass,s(.45f,1.07f,v)),q};
 },true);
 d.ring(GOLD,bell,B*rx(pi/2),.696f,.034f,silk,61,8);
 V bottom=bell-B.y*1.175f, body=bell+V{.63f,-1.581f,.026f};
 auto uPipe=[&](V a0,V middle,V end,float r,V hue){
   d.tube(GOLD,32,13,[&](float t){return bez(a0,middle,end,t);},hue,r);};
 uPipe(bottom,body+V{-.48f,-.724f,0},body+V{.308f,-.221f,0},.132f,gold);
 V right=body+V{.459f,.472f,.082f};
 uPipe(body+V{.308f,-.221f,0},body+V{.58f,-.091f,0},right,.132f,gold);
 V mouth=p.cheek({0,-.269f,.446f});
 uPipe(right,right+Y*.54f,mouth,.08f,brass);
 d.ell(STEEL,mouth,gray(.093f),bone,{},18);
 for(int i=0;i<3;i++){
  V t=body+V{-.19f+.182f*i,.53f,.178f};
  d.bar(GOLD,t-Y*.52f,t,.073f,gold,15);
  d.ell(STEEL,t+Y*.065f,{.066f,.042f,.066f},bone,{},16);
  d.bar(GOLD,t,t+Y*.063f,.029f,gold);
  d.tube(GOLD,24,10,[&](float u){
    float r=tau*u;return body+V{(.166f+i*.073f)*cosf(r),(.246f+.076f*i)*sinf(r),.062f-i*.05f};
  },brass,.044f);
 }
 sleeve(d,p,body+V{-.119f,.351f,.227f},X,-1,a.turn);
 sleeve(d,p,right+V{.016f,-.128f,.103f},Y,1,a.turn);
}
void spank(Stage&d,const Player&p,const Music&a){
 for(int j=0;j<2;j++){
  float h=1-2*j;
  auto phrase=[&](float t){
    float hit=0;
    for(int i=0;i<7;i++)if(i%2==j||i==6)hit=max(hit,bell((t-beats[i])/3.75f));
    return hit;
  };
  float hit=phrase(a.f),lag=phrase(a.f-2)-hit;
  float lift=1-hit;
  float settle=s(91,114,a.f);
  V grip{(j? -1.612f:-1.938f)+.078f*lift+.083f*settle,1.811f+.212f*lift-.29f*settle,j?.005f:.737f};
  float theta=-.239f+(.94f+.276f*j)*lift+.29f*settle;
  V axis=norm(V{cosf(theta),sinf(theta),-.035f*h});
  V tip=grip+axis*.854f;
  if(j==0){tip.z+=.02f;grip.z+=.02f;}
  sleeve(d,p,grip,axis,-h,lag);
  d.bar(WOOD,grip-axis*.27f,tip,.049f,amber,15,.039f);
  d.ell(GOLD,grip-axis*.267f,gray(.067f),gold,{},18);
  d.ell(THREAD,tip,gray(.159f),bone,{},24);
  d.ring(THREAD,tip,orient(axis),.149f,.024f,poppy,24,7);
 }
}
void beans(Stage&d,const Music&a){
 for(int i=0;i<22;i++){
   int k=i*39+671;
   float h=bipolar(k),z=bipolar(k+2),r=.077f+.031f*rnd(k+6);
   float x=-1.23f+h*.364f,y=drumY+r*.783f+.125f*bell(h/.72f)*bell(z/.54f)*rnd(k+4);
   float spin=rnd(k+11);
   for(int j=0;j<6;j++){
     float dt=(a.f-beats[j])/(j==5?5.93f:7.42f+rnd(k+5)*3.72f);
     float t=sat(dt);x+=(.122f+.034f*z)*t;
     y+=4*t*(1-t)*(.189f+.356f*rnd(k+17+j*49));
     spin+=2.8f*t;
   }
   V pos{x,y,drumC.z+z*.382f};
   float fly=sat((a.f-84-.37f*(i%6))/(15.52f+6.92f*rnd(k+9)));
   V target=a.bell+V{.31f*h,-.264f,z*.242f};
   pos=mix(pos,target,fly)+Y*((5.42f+.78f*h)*fly*(1-fly));
   if(fly>=1)continue;
   M B=rx(spin+6*fly)*rz(4*h+8*fly)*ry(spin*.7f);
   d.globe(GLAZE,15,9,[&](V q,float u,float v){
    V z=q*V{1.11f,.666f,.851f};z.y+=.276f*sq(q.x);
    return Vertex{pos+B*z*r,i%4?ruby:rgb(0xba0425),q};});
 }
}
}
void concert(Stage&d){
 using namespace parade;
 Music a(d.frame);float track=s(0,127,a.f);V c{-.253f+.472f*track,1.843f+.163f*a.surprise,.02f};
 d.view(c+V{-2.02f+3.25f*track,2.761f-.44f*track,11.18f},c,7.94f+.256f*pulse(68,86,103,121,a.f),c+Z*.41f,31.f,.016f-.031f*track);
 d.sun({-.628f,1.14f,1.04f},c,9.91f);
 d.key={.983f,.751f,.53f};d.edge={.6f,.8f,.91f};d.sky=rgb(0x8a9dd4);d.ground=rgb(0xd77948);
 d.fill=.153f;d.ambient=.261f;d.keep=1.07f;d.fogStart=1.44f;d.fogEnd=8.3f;d.fogColour=rgb(0x282440);d.fogAmount=.4f;
 d.zenith=rgb(0x334753);d.horizon=rgb(0x183042);d.grain=2.11f;d.bloom=.053f;d.vignette=.67f;
 parade::set(d,a);drum(d,a);
 Player p(false,a),q(true,a);
 for(auto x:{p,q}){tailor(d,x,a);carve(d,x,a);}
 spank(d,p,a);blow(d,q,a);beans(d,a);
}
