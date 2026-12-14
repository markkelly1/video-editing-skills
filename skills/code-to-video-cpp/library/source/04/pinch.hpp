#pragma once
namespace lathe {
V brass=rgb(0xd09443),bright=rgb(0xf2c777),black=rgb(0x222735),pewter=rgb(0x8f9fab),oxide=rgb(0x396371),ivory=rgb(0xf6d9a2),copper=rgb(0xc16c38);
void bolt(Stage& d,V p,M m,float size,V col,float angle=0){
 d.ring(GOLD,p,m,.87f*size,.139f*size,col,16,5);
 d.ell(STEEL,p,{size*.79f,size*.79f,.39f*size},pewter,m,14);
 V x=m*V{cosf(angle),sinf(angle),0};
 d.bar(MATTE,p-x*.59f*size+m.z*.31f*size,p+x*.59f*size+m.z*.31f*size,size*.092f,black,5);
}
void spur(Stage&d,V p,M R,float radius,int teeth,float turn,V colour){
 R=R*rz(turn);
 float outer=.90f,inner=.725f;
 for(int i=0;i<4;i++){
  d.grid(METAL,teeth*6,1,[&](float u,float v){
    float tooth=frac(u*teeth+.5f);
    float f=outer+.1f*pulse(.08f,.23f,.62f,.78f,tooth);
    float b=i==0||i==2?v:i==1?1.f:0.f;
    float h=i==3||i==1?v:i==0?0.f:1.f;
    float a=tau*u;
    V q=V{cosf(a)*mix(inner,f,b),sinf(a)*mix(inner,f,b),.18f*(h-.5f)}*radius;
    return Vertex{p+R*q,colour,q};},true);
 }
 d.ring(GOLD,p+R.z*(radius*.094f),R,.75f*radius,.022f*radius,bright,teeth*3,5);
 for(int i=0;i<6;i++){
    V X=(R*rz(i*tau/6)).x;
    d.bar(METAL,p,p+X*(.775f*radius),.088f*radius,colour,6,.061f*radius);
 }
 bolt(d,p+R.z*.08f*radius,R,radius*.28f,colour,turn*2);
}
void feather(Stage&d,V root,M R,float length,float width,V colour,bool stripe,int level=0){
 // V-shaped folded sheet. Independent edge bands, central quill and etched chevrons.
 auto sheet=[&](float u,float t){
    float r=powf(max(.00056f,sinf(pi*powf(t,.87f))),.79f);
    float w=width*r;
    float scallop=1-.071f*pow4(sat(sinf(58.f*t+3.2f*u)))*pow4(abs(u));
    V q{length*t,w*(u*scallop-.24f*sinf(3.4f*t)),w*(.24f-.255f*abs(u))+.035f*sinf(pi*t)};
    return q;
 };
 d.grid(METALDARK,8,26,[&](float u,float t){
   float a=u*2-1;
   V q=sheet(a,t);
   V c=stripe?mix(colour,ivory,pulse(.43f,.5f,.72f,.76f,t)):colour;
   return Vertex{root+R*q,c*(.82f+.16f*a+.14f*t),q};},false,false,.24f);
 for(float a:{-1.f,0.f,1.f})
  d.tube(GOLD,16,5,[&](float t){return root+R*sheet(a,t);},a==0?bright:brass,a==0?.014f:.0085f,.0032f);
 if(level<2)for(int j=0;j<7;j++){
  float u=.26f+.084f*j;
  for(float a:{-1.f,1.f})d.tube(level==0?GOLD:STEEL,4,3,[&](float t){return root+R*(sheet(t*a*.87f,u+t*.101f)+Z*.003f);},level==0?brass:pewter,.0042f,.002f);
 }
}
void spool(Stage&d,V p,float r,float h,V colour,M R={}){
 V a=p+R.y*(h*.05f),b=p+R.y*(h*.95f);
 d.bar(WOOD,a,b,r*.8f,rgb(0x754629),24);
 for(float t:{.06f,.94f}){
  V o=p+R.y*(h*t);
  d.ell(WOOD,o,{r,.063f*h,r},rgb(0xd99e58),R,26);
  d.ring(METAL,o,R*rx(.5f*pi),r*.94f,r*.033f,brass,28,5);
  d.ell(MATTE,o+R.y*.055f*h,{r*.24f,.011f,r*.24f},black,R,12);
 }
 d.grid(THREAD,24,54,[&](float u,float v){
  float a=tau*u,k=.84f+.031f*noise2(1,v*12+u)+.022f*cosf(154.f*v+2*a);
  V q{r*cosf(a)*k,h*(.12f+.76f*v),r*sinf(a)*k};
  return Vertex{p+R*q,colour*(.91f+.08f*cosf(a*2+108*v)),q};},true);
}
void box(Stage&d,int mat,V p,V half,V col,M R={}){
 for(auto A:{R,R*ry(.5f*pi),R*rx(.5f*pi)})for(float side:{-1.f,1.f}){
  d.grid(mat,1,1,[&](float u,float v){
   V q=R.inv(A*V{2*u-1,2*v-1,side})*half;
   return Vertex{p+R*q,col,q};});
 }
}
void shop(Stage&d,float f){
 d.grid(WOOD,10,10,[&](float u,float v){V p{(u-.5f)*14,0,-6+v*9.85f};return Vertex{p,rgb(0x84432e),p};});
 box(d,MATTE,{0,2.3f,-5.4f},{8,4,.28f},rgb(0x2e3541));
 // A dressmaker's rack cuts a few shafts of afternoon light.
 for(int i=-2;i<=2;i++){
    V p{i*2.83f,1.76f,-4.89f};
    box(d,WOOD,p,{.107f,2.82f,.36f},rgb(0x523424));
 }
 for(int j=0;j<3;j++){
   float y=.23f+j*1.78f;
   box(d,WOOD,{0,y,-4.49f},{6.9f,.087f,.59f},rgb(0x663f2e));
   for(int i=0;i<17;i++){
    int k=j*217+i*7;
    if(rnd(k+1)<.23f)continue;
    V col=mix(rgb(0x226374),rgb(0xa04a33),rnd(k+2));
    spool(d,{-.5f*13+i*.78f,y+.08f,-4.41f},.33f+.08f*rnd(k+3),.64f+.72f*rnd(k+4),col);
   }
 }
 for(int j=0;j<2;j++)for(int i=0;i<3;i++){
   V p{2.11f+i*.94f,2.76f+j*1.49f,-3.87f};
   box(d,BRIGHT,p,{.417f,.659f,.012f},V{.97f,.65f,.32f}*(178+32*rnd(i+16*j)));
 }
 for(int i=0;i<7;i++){
   float x=i<4?-4.09f+i*.78f:2.37f+(i-4)*.82f;
   V col=i<4?mix(rgb(0x234664),rgb(0x8f3526),rnd(26*i)):i==5?rgb(0xd88744):rgb(0x14617a);
   spool(d,{x,0,-2.3f+.56f*bipolar(i+1)},.412f,.972f+.85f*rnd(i+7),col);
 }
 spool(d,{3.34f,0,-.19f},.56f,1.53f,rgb(0x167479));
 spool(d,{-3.26f,0,.3f},.409f,.79f,rgb(0x8e3940));
 for(int i=0;i<6;i++){
   V p{2.38f+.57f*bipolar(i+54),.034f,.31f+.68f*bipolar(i*11)};
   M R=rx(-.5f*pi)*rz(float(i));
   d.ell(METAL,p,{.147f,.147f,.037f},i%2?brass:copper,R,18);
   d.ring(GOLD,p+Y*.03f,R,.111f,.012f,bright,18,5);
   for(int j=0;j<4;j++)d.ell(MATTE,p+R*V{.042f*cosf(pi*j*.5f),.042f*sinf(pi*j*.5f),.034f},gray(.015f),black,{},8);
 }
 d.tube(CLOTH,170,5,[&](float u){float t=tau*u;return V{3.13f-6.7f*u+.34f*sinf(4*t),.026f+.024f*sinf(2.3f*t),1.31f+.49f*cosf(2.8f*t)+.84f*sinf(1.1f*t)};},rgb(0xb4462e),.012f);
 for(int i=0;i<56;i++){
  int k=i*23+11;
  V p{bipolar(k)*4.7f+.15f*sinf(f*.019f+i),.35f+3.95f*rnd(k+1)-f*.0018f,-.96f-2.66f*rnd(k+2)};
  float q=.004f+.017f*rnd(k+3);
  d.ell(BRIGHT,p,gray(q),rgb(0xffd18b)*(.67f+.79f*rnd(k+4)),{},6);
 }
}
}
namespace lathe {
struct Move {
 float f,inspect,peck,pull,lift,release,land,strain,panic,flap,squash,height;
 V seat,pin,tip,head,chest;M pad,beak,body;
 float gape;
 Move(float frame){
  f=frame;
  inspect=pulse(3,13,21,36,f);
  peck=s(25,41,f);
  strain=pulse(43,55,64,73,f);
  pull=s(61,77,f);
  lift=s(68,81,f);
  release=s(105,109,f);
  panic=pulse(73,81,113,127,f);
  // The loaded spring yields just before the grip opens. Drop with that
  // inherited speed plus uniform gravity, with the first free frame at 106.
  constexpr float letGo=105, impact=116;
  float give=.042f*sq(sat((f-101)/4));
  float air=sat((f-letGo)/(impact-letGo));
  land=s(impact-2,impact+1,f);
  float fall=.278f*air+.722f*sq(air);
  float bump=max(0.f,f-impact);
  float bounce=abs(sinf(.41f*bump))*expf(-.155f*bump);
  float curve=lift*(1-fall);
  squash=1-.072f*strain-.18f*bell((f-impact)/1.7f)-.045f*bell((f-impact-8)/1.43f);
  float pendulum=f<letGo?f:letGo+5*(1-expf((letGo-f)/5));
  float swing=(.46f*sinf((pendulum-68)*.168f)+.105f)*lift*expf(-.017f*max(0.f,f-84))*(1-land)-.13f*bounce;
  pad=rz(swing)*rx(.042f*curve);
  height=1.09f+.073f*pull;
  seat=V{1.31f-.112f*pull+.067f*curve*sinf(.16f*f)-.025f*strain,.414f*squash+(.86f-give)*curve+.23f*bounce,.06f};
  seat.x-=pad.y.x*height;
  seat.y+=(1-pad.y.y)*height;
  seat.z-=pad.y.z*height;
  seat.x+=.118f*s(letGo,impact+1,f);
  pin=seat+pad.y*height;
  // A single control point determines the pin, the crossing of the mandibles and the neck linkage.
  V prospect={.88f+.21f*inspect-.15f*pulse(16,25,28,33,f),2.17f-.37f*inspect+.14f*pulse(16,25,28,33,f),.135f};
  tip=mix(prospect,pin,peck);
  // Once released, the unloaded neck and falling pin have separate paths.
  if(f>letGo)tip={1.198f+.067f*sinf(.16f*letGo),.414f+.86f-.042f+height,.06f};
  float yank=s(letGo,111,f);
  tip=mix(tip,V{1.03f-.14f*bell((f-116)/7),2.20f+.22f*bell((f-116)/6)-.28f*s(122,131,f),.14f},yank);
  float dip=mouthAngle();
  beak=rz(dip)*ry(-.095f-.13f*inspect-.06f*panic)*rx(.12f*inspect-.09f*panic);
  head=tip-beak.x*1.446f;
  float flex=.006f*sinf(1.9f*f)*strain;
  gape=.014f+.159f*pulse(26,35,37,41,f)+.052f*pulse(36,41,105,111,f)+.279f*pulse(105,112,117,122,f)+.073f*panic*release;
  flap=panic*(.73f+.27f*sinf((f-77)*.45f)*pulse(73,77,104,114,f));
  chest={-1.004f+.123f*peck-.231f*pull+.028f*panic+.074f*s(124,138,f),1.352f-.307f*peck+.269f*pull+.032f*sinf(.32f*f)*panic-.055f*strain+flex,.022f};
  body=rz(.29f-.128f*inspect-.34f*peck+.39f*pull-.197f*release+flex);
 }
 float mouthAngle()const{
  return -.335f-.16f*inspect-.151f*peck+.354f*pull-.23f*s(117,132,f)+.015f*strain*sinf(f*1.65f);
 }
};
void cushion(Stage&d,Move a){
 const V red=rgb(0xb8232b),carmine=rgb(0x791426);
 auto point=[&](float u,float v){
    float theta=tau*u,beta=(v-.5f)*pi;
    float r=.865f*spow(cosf(beta),.75f)*(1-.139f*pow4(sat(cosf(8*theta))))*(1+.34f*(1-a.squash));
    float y=.434f*spow(sinf(beta),.81f)*(1-.098f*pow4(sat(cosf(8*theta)))*pow4(cosf(beta)))*a.squash;
    return V{r*cosf(theta),y,r*sinf(theta)};
 };
 d.grid(THREAD,112,48,[&](float u,float v){
   V q=point(u,v);
   float groove=pow4(sat(cosf(8*tau*u)));
   float bef=sin(tau*38*v+4*sinf(tau*6*u)); 
   V c=mix(red,carmine,groove)*(.97f+.065f*bef);
   return Vertex{a.seat+a.pad*q,c,q};},true);
 for(int j=0;j<8;j++){
  d.tube(CLOTH,26,6,[&](float t){return a.seat+a.pad*(point(j/8.f,t)*1.017f);},rgb(0xffbb5a),.0145f);
  for(int k=0;k<11;k++){
   float u=(j+(k+.16f)/11)/8;
   d.tube(THREAD,3,5,[&](float t){return a.seat+a.pad*(point(u+t*.006f,.498f+.029f*sinf(pi*t))*1.008f);},rgb(0xf6b462),.008f);
  }
 }
 d.tube(CLOTH,136,8,[&](float t){return a.seat+a.pad*point(t,.5f);},rgb(0x720d19),.021f);
 for(int i=0;i<7;i++){
  float theta=i*2.4f+.51f;
  V n{cosf(theta),0,sinf(theta)};
  V p=a.seat+a.pad*(n*.471f+Y*.259f);
  V dir=a.pad*norm(n*(.54f+.26f*rnd(i*11))+Y);
  V end=p+dir*(.381f+.113f*bipolar(7+i*3));
  d.bar(STEEL,p,end,.0115f,pewter,8);
  d.ell(GLAZE,end,gray(.049f),i%2?rgb(0x4bafbd):rgb(0xeed281),{},14);
 }
 d.bar(STEEL,a.seat+a.pad.y*.21f,a.pin,.023f,rgb(0xb2c7d1),12,.019f);
 d.ell(GOLD,a.pin-a.pad.y*.114f,{.031f,.026f,.031f},brass,a.pad,17);
 d.ell(GOLD,a.pin,gray(.093f),bright,{},23);
}
void clockface(Stage&d,const Move& a){
 M R=a.beak;V p=a.head;
 d.globe(METALDARK,44,26,[&](V q,float u,float v){
    V k=q*V{.588f,.507f,.491f};k.x+=.09f*sq(q.y);
    V col=mix(black,oxide,s(.35f,.87f,q.y)*.6f);
    return Vertex{p+R*k,col,k};},.32f);
 // A chased seam running over the poll.
 d.tube(GOLD,52,6,[&](float t){float b=tau*t;return p+R*V{-.14f,.487f*cosf(b),.477f*sinf(b)};},brass,.013f);
 for(float h:{-1.f,1.f}){
   V o=p+R*V{.068f,.041f,h*.426f};
   M B=R*ry(h<0?pi:0);
   d.ell(METAL,o,{.331f,.331f,.094f},brass,B,29);
   d.ring(GOLD,o+B.z*.063f,B,.281f,.028f,bright,42,9);
   d.ring(STEEL,o+B.z*.096f,B,.231f,.018f,black,44,8);
   for(int j=0;j<15;j++){
    float u=tau*j/15;
    d.ell(STEEL,o+B*V{.284f*cosf(u),.284f*sinf(u),.092f},gray(.016f),pewter,B,8);
   }
   M iris=B*rz(a.inspect*-.51f+a.panic*.66f+.46f*a.strain+.34f*a.release);
   float dilate=1-.66f*pulse(11,14,19,25,a.f)-.79f*pulse(54,61,66,72,a.f)+.32f*a.panic-.56f*s(127,131,a.f);
   float r=.11f*dilate;
   d.ell(GLAZE,o+B.z*.073f,{.221f,.221f,.077f},rgb(0xea8a18),B,30);
   for(int j=0;j<12;j++){
     float t=j/12.f;
     d.grid(GOLD,3,4,[&](float x,float y){
       float u=(t+.0801f*x)*tau+y*(.44f+.18f*dilate),rad=mix(r,.212f,y);
       V q{rad*cosf(u),rad*sinf(u),.161f-.033f*y+.004f*x};
       return Vertex{o+iris*q,brass*(.63f+.53f*x),q};});
   }
   d.ell(GLAZE,o+B.z*.157f,{r,r,.051f},rgb(0x100f18),B,23);
   V gleam=o+B*V{-.32f*r,.44f*r,.205f};
   d.ell(BRIGHT,gleam,gray(.019f+.071f*r),rgb(0xfff8ec),{},9);
   bolt(d,p+R*V{-.335f,-.096f,h*.385f},B,.067f,brass,a.f*.05f);
 }
 for(int i=0;i<4;i++){
   V root=p+R*V{-.13f,.401f-.032f*i,.089f-i*.059f};
   feather(d,root,R*rz(3.04f-.161f*i-.23f*a.panic+.122f*a.strain),.591f-.062f*i,.064f,i%2?oxide:brass,false,2);
 }
 // The two beak halves rotate around separate pins at the cheek.
 for(float h:{-1.f,1.f}){
   V a0=p+R*V{.39f,h*.017f,0};
   M b=R*rz(h*a.gape);
   auto profile=[&](float t,float v){
     float w=(1-t)*(.163f+.087f*sinf(pi*t))+.013f;
     float height=(h>0?.185f:.133f)*(1-t)+.04f*sinf(t*pi);
     V q{(h>0?1.147f:1.010f)*t,h*(height*(1-powf(abs(v),1.41f))+.028f*sinf(t*pi)),v*w};return q;};
   d.grid(METAL,25,8,[&](float t,float u){
      V q=profile(t,2*u-1);return Vertex{a0+b*q,h>0?bright:brass,q};},false,false,.31f);
   d.grid(METALDARK,15,1,[&](float t,float u){V q=profile(t,2*u-1);return Vertex{a0+b*q,copper,q};});
   for(float v:{-1.f,1.f})d.tube(GOLD,16,6,[&](float u){return a0+b*profile(u,v);},bright,.019f,.004f);
   bolt(d,a0+b*V{.113f,h*.041f,.165f},b,.047f,copper);
 }
}
void bird(Stage&d,const Move&a){
 V chest=a.chest;M R=a.body;
 for(float h:{-1.f,1.f}){
   V foot{-1.071f+h*.312f,.09f,.362f*h};
   V hip=chest+R*V{h*.139f,-.367f,h*.28f};
   V mid=mix(foot,hip,.5f),n=norm(hip-foot);
   float bend=sqrtf(max(.008f,.326f-len2(foot-hip)*.25f));
   V knee=mid+norm(cross(n,Z))*(-bend);
   for(V p:{foot,hip}){
     d.bar(METAL,knee,p,.079f,brass,10,.046f);
     d.bar(STEEL,knee+X*.077f,p+X*.069f,.026f,pewter,8);
     M rot=orient(knee-p);
     d.ring(GOLD,mix(knee,p,.32f),rot,.066f,.015f,bright,18,5);
   }
   for(V p:{foot,knee,hip}){
     d.ell(METAL,p,{.114f,.106f,.09f},copper,{},16);
     bolt(d,p+Z*.079f,{},.061f,bright);
   }
   for(int j=-1;j<=2;j++){
     V q=foot+V{j<2?.324f+.04f*(1-abs(j)):-.228f,-.081f,j<2?j*.138f:0.f};
     d.tube(GOLD,9,7,[&](float t){return bez(foot,mix(foot,q,.54f)+Y*.086f,q,t);},brass,.041f,.009f);
   }
 }
 // Spring neck and separate nested rings around a steel spine.
 V a0=chest+R*V{.41f,.184f,0},a1=a.head;
 V m0=mix(a0,a1,.59f)-X*.21f;
 auto neck=[&](float t){return bez(a0,m0,a1,t);};
 d.tube(METALDARK,11,14,neck,black,.282f,.243f);
 for(int j=0;j<10;j++){
   float t=(j+.3f)/10;
   d.ring(j%3?METAL:STEEL,neck(t),orient(neck(t+.01f)-neck(t)),.264f+.066f*(1-t),.043f,j%3?brass:pewter,28,6);
 }
 d.globe(METALDARK,48,24,[&](V q,float u,float v){
  V k=q*V{.958f,.646f,.554f};k.y*=1+.16f*q.x;
  V c=mix(oxide,ivory,s(-.21f,-.45f,q.y-.31f*q.x));
  return Vertex{chest+R*k,c,k};},.39f);
 for(int i=0;i<6;i++){
    float u=(i-2.5f)*.057f;
    V root=chest+R*V{-.686f,.005f,.049f*i-.109f};
    M m=R*rz(pi-.416f+u-.17f*a.strain+.1f*a.panic)*ry(u*1.6f);
    feather(d,root,m,1.561f-i*.087f,.193f,i%2?oxide:black,i==2,1);
 }
 for(float h:{-1.f,1.f}){
   V joint=chest+R*V{.291f,.064f,h*.514f};
   for(int j=0;j<9;j++){
    float u=j/8.f,fan=a.flap;
    float theta=pi+.338f-.676f*u-fan*(.28f+.856f*u);
    float z=(h>0?1:-1)*(.02f+j*.009f);
    M m=R*rz(theta)*ry(h*(.131f+fan*.18f));
    feather(d,joint+R.z*z,m,1.53f-.463f*u,.212f-.047f*u,j%2?oxide:rgb(0x213947),j>3,j%3);
   }
   M m=R*ry(h<0?pi:0);
   d.ell(METALDARK,joint+m.z*.071f,{.422f,.401f,.101f},black,m,28);
   spur(d,joint+m.z*.167f,m,.377f,23,a.f*.026f+1.47f*a.pull+.59f*a.panic,brass);
   spur(d,joint+m.z*.203f+m.x*.447f-m.y*.201f,m,.169f,12,-a.f*.052f-2.82f*a.pull-1.08f*a.panic,copper);
 }
 clockface(d,a);
}
}
void pinch(Stage&d){
 float f=d.frame,u=f/143;
 lathe::Move motion(f);
 d.view({.86f-.71f*u,2.667f+.14f*s(56,109,f),9.76f},{-.04f+.08f*u,1.54f,.02f},7.44f-.41f*s(14,83,f)+.32f*s(110,130,f),{0,1.4f,.34f},48.f,.018f);
 d.sun({.76f,1.09f,.41f},{0,1.3f,0},8.9f);
 d.key={1.22f,.78f,.47f};d.edge={.61f,.36f,.16f};d.fill=.19f;
 d.sky=rgb(0x9ebee5);d.ground=rgb(0xba6746);d.ambient=.264f;
 d.fogStart=1.03f;d.fogEnd=6.78f;d.fogColour=rgb(0x192330);d.fogAmount=.55f;
 d.zenith=rgb(0x181e34);d.horizon=rgb(0xab845c);d.vignette=.86f;d.exposure=1.04f;d.bloom=.099f;d.keep=.81f;
 lathe::shop(d,f);
 lathe::cushion(d,motion);
 lathe::bird(d,motion);
}
