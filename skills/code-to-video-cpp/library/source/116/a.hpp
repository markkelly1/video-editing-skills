// A course too far • the great feast at Shale Keep.
namespace feast{
V amber=rgb(0xf1ab3c),wine=rgb(0x8a203e),ruby=rgb(0xd73142),jade=rgb(0x157868),linen=rgb(0xffdfaa),tin=rgb(0xa6c9e1),berry=rgb(0x682343),navy=rgb(0x30203c),oak=rgb(0x542027),fork=rgb(0xe0edff);
V aFlesh=rgb(0xdb8450);
struct Plate{
 float f,u,lift,turn,roll;
 M Q;
 V roast;
 Plate(float f):f(f){
  u=s(54,136,f);lift=s(31,70,f);
  turn=.147f+.045f*s(3,27,f)-.413f*lift+.136f*s(94,134,f);
  roll=.38f*lift-.911f*s(72,132,f);
  Q=ry(.18f*s(52,112,f))*rz(turn)*rx(roll);
  roast={-2.416f-.337f+4.271f*u,.201f+.987f*lift+.167f*sin(pi*u),.166f+.617f*u};
 }
 V P(V v)const{return roast+Q*v;}
};
void dish(Stage&d,V p,float size,V c){
 d.turn(TILE,p,{},16,5,[&](float t){
   V q=keys<V>({{0,.009f,0},{.671f,.014f,0},{.972f,.161f,0},{1,.191f,0},{.649f,.076f,0},{0,.056f,0}},t);
   return Vertex{q*size,c,q};});
 d.ring(GOLD,p+Y*(size*.181f),rx(pi*.5f),size*.982f,size*.022f,amber,16,5);
}
void pheasant(Stage&d,Plate&b){
 V crisp=rgb(0xc5461a),gold=rgb(0xfe9c26);
 float lag=.151f*ringdown(b.f-44,.059f,.273f)-.14f*ringdown(b.f-105,.068f,.244f);
 float heave=.18f*arc(30,58,b.f);
 M R=b.Q*rz(lag)*rx(.79f*lag);
 auto H=[&](V q){return b.roast+R*(q*V{1+.3f*heave,1-heave,1+.28f*heave}+Y*.106f);};
 d.grid(DOUGH,13,10,[&](float u,float v){
  float a=u*tau;
  float r=keys<float>({.05f,.62f,.86f,.967f,1,.947f,.832f,.641f,.524f,.31f,.012f},v);
  V q={-.798f+1.531f*v,.347f+.512f*r*cosf(a)+.084f*v,.519f*r*sinf(a)};
  V col=mix(crisp,gold,.48f+.41f*cos(a)+.131f*sin(34*v));
  return Vertex{H(q),col,q};
 },true);
 for(float side:{-1.f,1.f}){
   V a={-.398f,.264f,.348f*side},z={-.943f,.704f+lag*.538f,.379f*side};
   d.loft(DOUGH,8,8,[&](float t){
    float r=keys<float>({.158f,.263f,.281f,.223f,.159f,.084f},t);
    return Vertex{H(mix(a,z,t)),mix(crisp,gold,t),gray(r)};
   });
   V end=z+V{-.17f,.089f,.02f*side};
   d.bar(TILE,H(z),H(end),.063f,linen,7);
   for(float h:{-.041f,.041f})d.ell(TILE,H(end+Z*h),{.081f,.088f,.066f},linen,R,7);
   d.ell(DOUGH,H({.31f,.279f,.416f*side}),{.414f,.207f,.171f},crisp,R*rz(-.31f),9);
   d.ell(DOUGH,H({.519f,.253f,.437f*side}),{.147f,.297f,.117f},gold,R*rz(.494f),7);
 }
 for(int i=0;i<4;i++){
  float t=.314f+.104f*i;
  d.tube(DOUGH,8,4,[&](float u){
    float a=(u-.4f)*2.12f;
    float v=t+.026f*sinf(2*a),r=keys<float>({.05f,.62f,.86f,.967f,1,.947f,.832f,.641f,.524f,.31f,.012f},v);
    return H({-.798f+1.531f*v,.347f+.506f*r*cosf(a)+.084f*v,.521f*r*sinf(a)});
  },rgb(0xa73416),.021f,.008f);
 }
 for(int i=0;i<4;i++){
  V p=H({-.28f+.153f*i,.873f+.038f*sinf(i),.08f});
  d.bar(MATTE,p,p+R*V{-.166f,.143f,.07f},.032f,jade,5,.006f);
  d.ell(LEAF,p+R*V{-.071f,.074f,.078f},{.162f,.037f,.071f},rgb(0x709238),R*rz(.271f+i*.31f),6);
 }
}
void serving(Stage&d,const Plate&b){
 float run=1.701f*(1-s(0,34,b.f));
 M R=b.Q;
 auto W=[&](V p){return b.P(p+X*run);};
 // Real silver, sectioned into three bevels across a tine, then gathered into a single chamfered haft.
 for(int i=-1;i<=1;i++){
  d.loft(STEEL,11,8,[&](float t){
   V q={-1.442f+2.636f*t,-.027f+.167f*pow4(t)+.132f*pow4(1-t),i*(.327f-.19f*pow4(t))};
   float w=.061f+.024f*t;
   return Vertex{W(q),fork,V{.041f*min(1.f,t*9),w*min(1.f,t*11),0}};
  },R.z);
 }
 d.loft(STEEL,21,8,[&](float t){
   float w=keys<float>({.283f,.301f,.146f,.086f,.078f,.093f,.119f,.121f,.132f,.198f,.168f,.012f},t);
   V q={1.026f+3.564f*t,.109f+.112f*sin(3*t)+.217f*t,0};
   return Vertex{W(q),fork,V{.057f+.031f*t,w,0}};
 },R.z);
 for(int i=0;i<4;i++){
    V p=W({3.559f+i*.085f,.339f,.011f});
    d.ring(GOLD,p,R*ry(.5f*pi),.111f,.022f,amber,9,5);
 }
 // Broad dorsal planes, four bent fingers closing over three faces of the stem and an opposing thumb.
 float squeeze=s(19,42,b.f);
 auto hand=[&](V q){return W(q+V{3.025f,.371f,0});};
 V skin=rgb(0xe48453);
 d.ell(HIDE,hand({.229f,.164f,-.125f}),{.456f,.233f,.296f},skin,R*rz(.094f),9);
 d.ell(HIDE,hand({.352f,-.044f,-.156f}),{.261f,.214f,.211f},skin,R,9);
 d.ell(HIDE,hand({.137f,-.115f,-.19f}),{.339f,.116f,.115f},skin,R*rz(.36f),9);
 for(int i=0;i<4;i++){
  float x=-.126f+.166f*i,w=.96f-i*.067f,t=.058f*(1-squeeze);
  V a={x,.226f,-.118f},b0={x-.065f,.201f+t,.153f},c={x-.08f,.019f,.23f+t},e={x-.049f,-.129f,.066f+t};
  d.loft(HIDE,9,7,[&](float u){
    V p=keys<V>({a,b0,c,e},u);
    float r=keys<float>({.096f,.089f,.072f,.066f},u)*w;
    return Vertex{hand(p),skin,gray(r)};
  },R.x);
  d.ell(HIDE,hand(e),gray(.063f*w),skin,R,7);
  d.ell(HIDE,hand(mix(c,e,.58f)+V{0,-.047f,.03f}),{.039f,.023f,.054f},rgb(0xf2ad7c),R*rx(-.69f),7);
  if(i==1){
   d.ring(GOLD,hand(mix(b0,c,.23f)),R*rx(1.27f),.096f,.02f,amber,10,5);
   d.ell(GLAZE,hand(mix(b0,c,.23f)+Z*.079f),{.069f,.077f,.052f},ruby,R,6);
  }
 }
 d.loft(CLOTH,9,11,[&](float u){
    float r=keys<float>({.198f,.318f,.352f,.291f,.252f,.35f},u);
    return Vertex{hand({.492f+2.613f*u,.147f+.348f*u,-.141f+.212f*u}),u<.22f?linen:wine,gray(r)};
 });
 d.ring(GOLD,hand({.737f,.167f,-.12f}),R*ry(pi*.5f),.307f,.043f,amber,11,5);
}
void guest(Stage&d,float f,int i){
 bool chef=i==0;
 float x=chef?-4.238f:-3.573f+i*1.264f,z=chef?0:-1.516f;
 float trigger=41+9*i;
 float bracing=chef?0:pulse(trigger-12,trigger-5,trigger,trigger+8,f);
 float duck=chef?0:pulse(trigger,trigger+9,trigger+28,trigger+41,f);
 float recoil=chef?0:ringdown(f-trigger-8,.14f,.41f);
 float arch=chef?s(27,71,f):0;
 float look=s(34+i*8,86+7*i,f);
 float a=chef?1.197f:mix(-.656f,.771f,look);
 M R=ry(a)*rx(.51f*duck-.16f*arch-.19f*bracing)*rz(-.308f*duck+.13f*bracing);
 V origin={x+.21f*duck,chef?.191f:.474f-.923f*duck+.181f*bracing-.106f*recoil,z-.367f*duck};
 auto p=[&](V q){return origin+R*q;};
 V shirt=chef?linen:i%2?jade:(i==2?navy:wine),beard=i==4?rgb(0xe58e3e):i%2?oak:navy,skin=i%3==2?rgb(0x91422b):aFlesh;
 d.box(WOOD,{x,-.061f,z-.211f},{.449f,.91f,.101f},oak,ry(a));
 d.loft(CLOTH,6,9,[&](float t){
   float r=keys<float>({.415f,.432f,.393f,.361f,.419f,.348f,.166f},t);
   return Vertex{p({0,-.83f+1.443f*t,0}),shirt,V{r,.241f,0}};
 },R.z);
 d.ring(GOLD,p({0,.528f,0}),R*rx(pi*.5f),.247f,.049f,amber,9,5);
 V h=p({-.028f,.886f+arch*.062f,.041f});
 auto H=[&](V q){return h+R*q;};
 d.grid(HIDE,10,7,[&](float u,float v){
  float t=tau*u;
  V r=keys<V>({{.04f,-.351f,.081f},{.211f,-.266f,.19f},{.244f,-.113f,.231f},{.272f,-.015f,.247f},{.257f,.104f,.211f},{.245f,.213f,.217f},{.198f,.273f,.18f},{.069f,.318f,.043f}},v);
  V q={r.x*sinf(t),r.y,r.z*cosf(t)};
  return Vertex{H(q),skin,q};
 },true);
 for(float side:{-1.f,1.f}){
   d.ell(MATTE,H({.106f*side,.019f,.217f}),{.052f,.071f-.045f*duck,.028f},linen,R,8);
   d.ell(MATTE,H({.094f*side+.019f*look,.012f,.24f}),{.022f,.039f-.023f*duck,.018f},navy,R,7);
   d.ell(HIDE,H({.108f*side,.103f+.031f*arch+.048f*bracing,.219f}),{.102f,.029f,.027f},beard,R*rz(-side*(.07f+.167f*duck)),7);
   d.ell(HIDE,H({.255f*side,-.025f,0}),{.068f,.086f,.046f},skin,R,7);
   if(i%3!=1)d.ell(HIDE,H({.091f*side,-.129f,.234f}),{.14f,.066f,.062f},beard,R*rz(-.299f*side),7);
 }
 d.ell(HIDE,H({0,-.044f,.259f}),{.073f,.096f,.081f},rgb(0xee6841),R,6);
 d.ell(HIDE,H({0,-.206f,.192f}),{.068f,.032f+.051f*arch,.039f},navy,R,8);
 if(chef){
   d.turn(CLOTH,H({0,.21f,0}),R,10,4,[&](float u){V q=keys<V>({{.281f,0,0},{.236f,.174f,0},{.334f,.309f,0},{.366f,.417f,0},{0,.49f,0}},u);return Vertex{q,white,q};});
   for(int i=0;i<7;i++)d.ell(CLOTH,H({.281f*sin(tau*i/7),.552f,.281f*cos(tau*i/7)}),{.159f,.196f,.158f},white,{},7);
 }else {
   d.ell(CLOTH,H({0,.221f,-.056f}),{.311f,.181f,.273f},beard,R,9);
   d.ring(GOLD,H({0,.291f,0}),R*rx(.5f*pi),.258f,.032f,amber,8,5);
   if(i%3==1){
    for(float b:{-1.f,1.f}){
      for(int j=0;j<4;j++)d.ell(HIDE,H({.226f*b,.188f-j*.111f,-.013f}),{.094f,.111f,.117f},beard,R,8);
      d.ell(GOLD,H({.289f*b,-.132f,.055f}),{.037f,.059f,.039f},amber,R,7);
    }
    d.grid(GOLD,12,1,[&](float u,float v){float a=u*tau;V q={.262f*cos(a),.268f+v*(.143f+.087f*cos(6*a)),.258f*sin(a)};return Vertex{H(q),amber,q};},true);
    d.ell(GLAZE,H({0,.393f,.26f}),gray(.043f),jade,R,6);
   }else if(i%3==2){
    d.ell(CLOTH,H({.053f,.322f,-.055f}),{.331f,.139f,.281f},shirt,R*rz(.262f),9);
    for(int j=0;j<2;j++)d.ell(LEAF,H({.228f,.493f,.02f*j}),{.061f,.21f,.033f},j?amber:jade,R*rz(-.873f+.689f*j),7);
   }else{
    d.ell(HIDE,H({0,-.269f,.11f}),{.182f,.207f,.124f},beard,R,7);
    d.turn(CLOTH,H({0,.268f,0}),R,9,5,[&](float u){
     V q=keys<V>({{.276f,0,0},{.243f,.147f,0},{.193f,.227f,0},{.018f,.339f,0}},u);
     return Vertex{q,ruby,q};});
   }
 }
 for(float side:{-1.f,1.f}){
  V arm=p({.33f*side,.348f,0});
  float shield=chef?0:min(1.f,bracing+duck);
  V fist=p({(.503f-.169f*shield)*side,.269f+.836f*shield+.258f*arch,.596f-.411f*shield});
  V elbow=ik(arm,fist,.439f,.453f,R*V{.531f*side,-1,0});
  d.bar(CLOTH,arm,elbow,.147f,shirt,8,.11f);
  d.ell(CLOTH,elbow,gray(.114f),shirt,{},7);
  d.bar(CLOTH,elbow,fist,.105f,shirt,8,.076f);
  d.ell(HIDE,fist,{.104f,.106f,.089f},skin,R,9);
  for(int j=0;j<4;j++)d.ell(HIDE,fist+R*V{.038f*side,.081f-j*.043f,.066f},{.061f,.026f,.037f},skin,R,6);
  if(chef){
    M K=R*rz(-side*(.229f+.53f*arch));
    d.bar(WOOD,fist-K.y*.145f,fist+K.y*.171f,.038f,oak,7);
    d.box(STEEL,fist+K*V{.072f,.383f,0},{.093f,.242f,.019f},tin,K);
    d.box(STEEL,fist+K*V{.159f,.383f,.019f},{.012f,.242f,.004f},white,K);
  }
 }
}
void banquet(Stage&d,float f){
 d.box(WOOD,{0,-.224f,0},{4.119f,.168f,1.136f},oak);
 d.box(CLOTH,{0,-.038f,0},{4.144f,.038f,1.147f},wine);
 for(float z:{-.924f,.924f}){
   for(int j=0;j<3;j++)d.box(GOLD,{0,.004f,z+j*.057f},{4.127f,.005f,.008f},amber);
 }
 d.grid(CLOTH,34,6,[&](float u,float v){
  float x=8.26f*u-4.13f;
  return Vertex{{x,-v*.908f,1.141f+v*(.073f+.168f*sin(x*6))},v>.71f&&v<.91f?amber:wine,{x,v,0}};
 });
 dish(d,{-2.77f,.001f,0},1.024f,tin);
 for(int i=0;i<33;i++){
  float a=i*tau/33;
  V p={-2.769f+.779f*cos(a),.179f,.779f*sin(a)};
  d.ell(LEAF,p,{.217f,.062f,.113f},i%2?jade:rgb(0x889d30),ry(-a),6);
  if(i%2)d.ell(DOUGH,p+Y*.047f,gray(.097f),i%3?ruby:amber,{},7);
 }
 for(int i=-3;i<4;i++){
  float x=i*1.237f;
  V a={x,.01f,-.731f};
  if(i>-2){
   dish(d,a,.349f,linen);
   for(int j=0;j<3;j++)d.ell(DOUGH,a+V{.176f*sin(j*2.09f),.103f,.183f*cos(j*2.09f)},{.117f,.092f,.154f},amber,ry(j),8);
  }
  V b={x+.715f,.014f,.827f};
  if(i%2==0||i==3) continue;
  d.turn(GOLD,b,{},8,10,[&](float u){
   V q=keys<V>({{.13f,.01f,0},{.026f,.059f,0},{.024f,.213f,0},{.143f,.274f,0},{.159f,.466f,0},{0,.466f,0}},u);
   return Vertex{q,u>.82f?wine:amber,q};
  });
 }
 for(int i=0;i<4;i++){
  V p={-.973f+1.253f*i,.012f,.51f};
  dish(d,p,.436f,tin);
  for(int j=0;j<12;j++){
    float t=j/12.f,r=.28f*sqrtf(1-t);
    d.ell(DOUGH,p+V{r*cos(i+j*2.42f),.131f+.129f*t,r*sin(i+j*2.42f)},gray(.104f+.027f*rnd(j*3+9)),i%2?berry:rgb(0x90ab31),ry(j*5),7);
  }
 }
 for(int j=0;j<7;j++){
   float x=j*1.41f-4.286f,z=-2.268f;
   d.box(MATTE,{x,1.54f,-3.42f},{.694f,3.251f,.167f},navy);
   d.box(WOOD,{x+.653f,1.432f,-3.146f},{.112f,3.61f,.187f},oak);
   d.box(GOLD,{x+.665f,1.241f,-2.981f},{.019f,3.524f,.032f},amber);
   d.box(CLOTH,{x,1.928f,-3.167f},{.417f,1.234f,.069f},j%2?jade:wine);
   d.box(GOLD,{x,1.466f,-3.083f},{.219f,.219f,.027f},amber,rz(.785f));
   for(int a=0;a<3;a++){ if(a!=1&&j%3!=0)continue;
    V p={x+.287f*(a-1),.908f+(a==1?.344f:0),z};
    d.bar(GOLD,p-Y*1.396f,p+Y*.491f,.031f,amber,7);
    d.bar(TILE,p+Y*.491f,p+Y*.968f,.061f,linen,7);
    d.ell(BRIGHT,p+Y*1.08f,{.064f,.154f+.019f*sin(f*.32f+j),.061f},rgb(0xffbb51)*2.04f,rz(.095f*sin(f*.27f+j)),6);
   }
 }
 for(int i=-4;i<4;i++){
  V p={-5.463f,1.267f,i*1.136f};
  d.box(WOOD,p,{.114f,3.58f,.57f},navy);
  if(i%2){
    d.box(BRIGHT,p+X*.15f,{.04f,1.231f,.446f},rgb(0xf4813d)*1.2f);
    d.box(MATTE,p+X*.21f,{.036f,1.234f,.048f},navy);
    d.box(MATTE,p+X*.21f,{.036f,.038f,.446f},navy);
  }
 }
}
}
V aSky(Stage&d,float x,float y){return feast::navy;}
V aShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float occ=z<d.focus+1.66f?d.ao(x,y,n,z):1;
 float key=dot(n,d.lamp);
 float sh=key>.01f?d.shade(p,n):0;
 V r=reflect(-eye,n);
 V light=V{.278f,.189f,.254f}+V{.102f,.088f,.132f}*n.y;
 light+=V{1.138f,.779f,.471f}*(sh*sat(key));
 V candles{};
 for(int i=0;i<4;i++){
  V v=V{-3.86f+i*2.387f,1.817f,-1.16f}-p;
  float a=len2(v)+.124f;
  V direction=v/sqrtf(a);
  float spe=pow16(sat(dot(norm(eye+direction),n)));
  light+=V{1,.529f,.211f}*(max(0.f,dot(n,direction))*1.47f/(.9f+a));
  candles+=V{273,139,56}*(spe/(.68f+.21f*a));
 }
 V out=c*sqrt3(light)*occ;
 if(m==GOLD||m==STEEL||m==GLAZE){
   float h=sat(.31f+1.349f*r.y);
   V stripe=mix(V{.39f,.217f,.222f},V{.681f,.813f,.911f},h);
   stripe+=V{1.46f,.847f,.381f}*(pow4(sat(1-3.1f*abs(r.y-.37f)))+.771f*pow8(sat(1-1.8f*abs(r.x+.521f))));
   out=mix(out,c*stripe*occ,.65f)+candles*.861f;
 }else out+=candles*(m==DOUGH?.34f:.082f);
 return mix(out,feast::navy,s(1.19f,7.143f,z-d.focus)*.639f);
}
void aScene(Stage&d){
 using namespace feast;
 float f=d.frame;Plate b(f);
 float move=s(3,67,f),pull=s(83,143,f);
 V target={-2.21f+1.938f*move+2.856f*pull,.849f+.443f*b.lift,.126f+.331f*pull};
 d.view({6.372f-5.923f*move+3.36f*pull,2.134f+.921f*move-.931f*pull,2.357f+5.477f*move-1.211f*pull},target,5.604f+3.116f*move-3.061f*pull,b.roast,16,.036f-.086f*move+.061f*pull);
 d.sun({-.391f,1.231f,.61f},{0,1,0},12.f);d.softness=.046f;
 d.grain=.74f;d.vignette=.411f;d.bloom=.142f;d.exposure=1.115f;d.keep=1.77f;
 banquet(d,f);
 for(int i=0;i<7;i++)guest(d,f,i);
 serving(d,b);pheasant(d,b);
}
void aFinish(Stage&d){}
