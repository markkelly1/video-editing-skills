#pragma once
// Two readings of one head. The shared socket pins the turning nose and jaw.
struct Ace {
 Paint &p;
 float f,peek,second,shame,gaze,worry,lid;
 V black=rgb(0x10152a),navy=rgb(0x142947),light=rgb(0xfff0bf),bone=rgb(0xffedc8),wine=rgb(0x7b1b30),red=rgb(0xea3927),ochre=rgb(0xffad39),blush=rgb(0xce5a2d);
 V cobalt=rgb(0x206d91),sea=rgb(0x54bdba),mint=rgb(0x8ad5bc),jade=rgb(0x05554f),orange=rgb(0xed7b2a);
 Pose H;
 Ace(Paint &p,float t):p(p),f(t*143){}
 V head(V a,float u=0){
  V pivot={.174f,.111f,.488f};
  float phase=p.control?0:u;
  return H(pivot+rotY(a-pivot,1.137f*phase)+V(.269f,.017f,-.061f)*phase);
 }
 void cut(V a,V b,V c,V dye,int id=0){p.facet(a,b,c,dye,id);}
 void shape(V a,V b,V c,V d,V dye){
  p.facet(a,b,c,dye,1);p.facet(c,d,a,dye,3);
 }
 void eye(float s){
  float yaw=(s<0?-.12f:.22f)+(s>0&&!p.control?.27f:0);
  Pose E=H.translate({s*.211f+.022f,.108f,.504f}).turn(Y,yaw).turn(Z,s*.07f);
  if(!p.control&&s>0)E.o+=H.vec({.0f,.019f,.203f});
  float high=(.088f+.056f*shame+.027f*worry-.025f*peek)*(1-.92f*lid);
  float w=.161f;
  auto curve=[&](float t){float x=(t*2-1)*w;return V(x,0,.04f*bell(t));};
  for(int j=0;j<19;j++){
   float a=j/19.f,b=(j+1)/19.f;
   V l=E(curve(a)+Y*(high*bell(a))),r=E(curve(b)+Y*(high*bell(b)));
   V u=E(curve(a)-Y*(high*.83f*bell(a))),v=E(curve(b)-Y*(high*.83f*bell(b)));
   p.polygon({l,u,v,r},light);
   p.line(l,r,.0135f,black);p.line(u,v,.0062f,black);
  }
  V pupil=E(-.027f-.014f*peek+.077f*gaze,-.037f*gaze+.012f*(1-shame),.046f);
  p.lump(pupil,E.x*.055f,E.y*min(high*.91f,.077f),E.z*.012f,black,7,18);
  p.egg(pupil-E.x*.016f+E.y*.016f+E.z*.013f,E.x*.013f,E.y*.016f,E.z*.006f,light);
  float rise=.136f+.107f*shame+(s>0?.078f*worry:-.03f*peek);
  V a=E(-s*.176f,rise-.041f,.031f),b=E(s*.016f,rise+.046f,.031f),c=E(s*.224f,rise+.012f,-.04f);
  shape(a,b,c,E(s*.031f,rise-.048f,.031f),black);
  p.arc(a,b+E.y*.053f,c+E.y*.044f,c,.0094f,black,.94f);
  p.arc(E(-s*.163f,-high*.73f,.024f),E(.012f,-high*1.52f,.043f),E(s*.152f,-high*1.32f,.03f),E(s*.169f,-high*.46f,.006f),.006f,black);
 }
 void portrait(){
  // Rows are chin, jaw, cheek, orbital ridge, hairline and crown.
  V axis[]={{.014f,-.614f,.18f},{-.071f,-.416f,.467f},{.013f,-.143f,.526f},{-.026f,.127f,.506f},{.044f,.413f,.471f},{-.061f,.661f,.221f},{0,.704f,-.06f}};
  V mid[]={{.164f,-.547f,.193f},{.322f,-.384f,.313f},{.443f,-.108f,.344f},{.437f,.15f,.369f},{.397f,.359f,.343f},{.302f,.583f,.176f},{.218f,.624f,-.084f}};
  V out[]={{.261f,-.483f,.02f},{.422f,-.293f,.047f},{.514f,-.12f,.035f},{.556f,.081f,.061f},{.493f,.407f,.141f},{.399f,.591f,.037f},{.284f,.596f,-.199f}};
  V cool[]={rgb(0x18717e),cobalt,sea,mint,rgb(0x3cacc3),navy};
  V warm[]={blush,rgb(0xf08832),ochre,rgb(0xffc244),orange,blush};
  for(float s:{-1.f,1.f}){
   float u=s>0?1:0;
   auto side=[&](V a){a.x*=s;return head(a,u);};
   for(int i=0;i<6;i++){
    float hinge=i==5?.31f:1.f;
    V a=head(axis[i],u*hinge),b=side(mid[i]),c=side(out[i]),d=head(axis[i+1],u*(i>=5?.0f:i==4?.31f:1.f)),e=side(mid[i+1]),g=side(out[i+1]);
    V dye=u?warm[i]:cool[i],dark=u?wine:navy;
    cut(a,b,e,dye,i);cut(a,e,d,mix(dye,light,.14f),i+1);
    cut(b,c,e,mix(dark,dye,.62f),i+5);cut(c,g,e,mix(dark,dye,.38f),i+7);
    V h=head(V(0,out[i].y,-.34f)),j=head(V(0,out[i+1].y,-.34f));
    shape(c,g,j,h,dark);
    p.line(c,g,.009f,black);
    if(u){
     V f0=head(axis[i]),f1=head(axis[i+1]);
     cut(f0,a,d,i%2?blush:orange,i);cut(f0,d,f1,i%2?ochre:orange,i);
     p.line(a,d,.006f,black);
    }
   }
   V ear=side({.517f,.021f,.009f});
   V x=unit(side({.61f,.021f,.009f})-ear),y=H.y;
   p.lump(ear,x*.122f,y*.201f,H.z*.071f,u?orange:mint,22,13);
   p.arc(ear+x*.012f-y*.101f+H.z*.075f,ear+x*.167f+H.z*.081f,ear+x*.069f+y*.186f+H.z*.079f,ear-x*.066f+y*.057f+H.z*.077f,.019f,black);
   if(!u){
    for(int j=0;j<9;j++){
     V a=side({.227f+j*.012f,-.147f,.451f-.007f*j});
     p.line(a,a+H.vec({-.091f,.064f,-.028f}),.0048f,navy);
    }
   }
  }
  // A projecting hooked bridge closes two differently viewed halves.
  float shift=p.control?0:.098f;
  V bridge=head({-.047f+shift,.239f,.562f}),tip=head({.052f,-.137f,.803f},1),nose=head({-.004f,-.178f,.652f},1),root=head({.016f,.192f,.568f},1);
  V left=head({-.133f,-.157f,.549f}),right=head({.139f,-.15f,.545f},1);
  cut(bridge,left,nose,cobalt);cut(bridge,nose,tip,orange);cut(bridge,tip,root,ochre);
  cut(tip,root,right,blush);cut(nose,tip,right,wine);cut(left,right,nose,black);
  p.line(root,tip,.011f,black);p.line(tip,nose,.013f,black);
  p.arc(left,left+.085f*H.y,nose-H.y*.004f,nose,.017f,black);
  for(float s:{-1.f,1.f})eye(s);
  // Two blades of moustache grow into the hinge wedge.
  V m=head({.021f,-.213f,.581f},.51f);
  for(float s:{-1.f,1.f}){
   float u=s<0?0:.73f;
   V a=head({s*.114f,-.189f,.613f},u),b=head({s*.256f,-.238f,.536f},u),c=head({s*.417f,-.123f,.386f},u);
   shape(m,a,c,b,black);p.arc(m,a,b,c,.033f,black,.87f);
  }
  V r=head({.034f,-.329f,.557f},.49f);
  V u=unit(head({.244f,-.344f,.51f},.55f)-head({-.223f,-.344f,.506f},0));
  float h=.034f+.059f*shame;
  p.lump(r,u*(.119f-.053f*shame),H.y*h,H.z*.029f,wine,11,12);
  p.egg(r+H.z*.021f,u*(.1f-.055f*shame),H.y*h*.76f,H.z*.014f,black);
  // Heavy blue-black hair and a tilted flat cap.
  Pose hat=H.translate({-.048f,.481f,-.023f}).turn(Z,.206f+.061f*worry-.05f*shame);
  p.lump(hat.o,hat.x*.618f,hat.y*.262f,hat.z*.565f,navy,143,15);
  p.lump(hat(-.078f,.141f,-.067f),hat.x*.647f,hat.y*.211f,hat.z*.523f,black,67,14);
  p.lump(hat(.031f,-.029f,.302f),hat.x*.621f,hat.y*.05f,hat.z*.322f,black,76,17);
  p.rim(hat(0,.037f,0),hat.x*.639f,hat.z*.586f,.016f,red);
  p.lump(hat(-.048f,.357f,0),hat.x*.071f,hat.y*.039f,hat.z*.071f,red);
  for(int j=0;j<15;j++){
   float x=-.49f+.049f*j;
   p.arc(hat(x,.037f,.386f),hat(x+.1f,.217f,.542f),hat(x+.13f,.279f,.394f),hat(.08f,.351f,.041f),.007f,j%3?navy:cobalt,.91f);
  }
 }
 void heart(Pose A,float scale){
  auto pt=[&](float t){return A.o+scale*(A.x*(sinf(t)*sq(sinf(t)))+A.y*(.8125f*cosf(t)-.3125f*cosf(2*t)-.125f*cosf(3*t)-.0625f*cosf(4*t)));};
  for(int i=0;i<40;i++)p.tri({A.o,red},{pt(i*TAU/40),red},{pt((i+1)*TAU/40),red});
 }
 void card(Pose A){
  p.panel(A.o,A.x*.224f,A.y*.327f,A.z*.008f,bone,46);
  for(float s:{-1.f,1.f}){
   p.line(A(s*.211f,-.316f,.01f),A(s*.211f,.316f,.01f),.0024f,wine);
   p.line(A(-.211f,s*.314f,.01f),A(.211f,s*.314f,.01f),.0024f,wine);
   Pose L=A.translate({-s*.149f,s*.255f,.012f}).turn(Z,s<0?PI:0);
   p.line(L(-.036f,-.037f,0),L(0,.046f,0),.008f,red);
   p.line(L(.034f,-.037f,0),L(0,.046f,0),.008f,red);
   p.line(L(-.021f,-.01f,0),L(.02f,-.01f,0),.007f,red);
   heart(L.translate({0,-.084f,.001f}),.033f);
  }
  heart(A.translate({0,.008f,.013f}),.132f);
 }
 void deal(){
  Pose A=Pose{{-.337f-.449f*peek-.033f*shame,.003f-.371f*peek-.028f*shame,.994f+.043f*worry}}.turn(Y,.161f-.173f*peek).turn(Z,.212f+.259f*peek-.29f*shame);
  card(A);
  V palm=A(-.171f,-.25f,-.063f),wrist=A(-.289f,-.416f,-.146f),elbow={-1.338f,-.832f,.097f};
  p.link(elbow,wrist,.19f,.113f,.035f,navy);
  p.link(mix(wrist,elbow,.23f),wrist,.119f,.105f,.009f,bone);
  p.lump(palm,A.x*.151f,A.y*.195f,A.z*.073f,sea);
  p.link(wrist,palm,.086f,.116f,.012f,cobalt);
  for(int j=0;j<4;j++){
   float y=-.077f-j*.074f;
   V base=A(-.225f,y,-.07f),kn=A(-.247f,y,.021f),tip=A(-.163f-.021f*j,y+.021f,.052f);
   p.link(palm,base,.038f,.041f,.011f,cobalt,9);
   p.link(base,kn,.028f,.042f,.007f,mint,9);
   p.link(kn,tip,.04f,.028f,.004f,sea,9);
   p.lump(tip,A.x*.033f,A.y*.027f,A.z*.03f,mint);
   shape(tip+A.z*.027f-A.x*.021f-A.y*.012f,tip+A.z*.027f+A.x*.018f-A.y*.013f,tip+A.z*.028f+A.x*.016f+A.y*.018f,tip+A.z*.029f-A.x*.023f+A.y*.017f,bone);
  }
  V t=A(-.061f,-.213f,.041f);
  p.link(A(-.147f,-.344f,.013f),t,.059f,.043f,.006f,sea,12);
  p.lump(t,A.x*.042f,A.y*.053f,A.z*.043f,mint);
  p.rim(A(-.103f,-.283f,.03f),A.z*.061f,(A.x*.83f-A.y*.45f)*.061f,.014f,ochre);
  V o={1.078f,-.714f,.468f};
  p.link({.45f,-.565f,-.08f},o,.219f,.208f,.067f,black,12);
  V cuff={.655f,-.768f,.832f};
  p.link(o,cuff,.178f,.124f,.051f,navy,14);
  p.link(mix(o,cuff,.83f),cuff,.143f,.131f,.007f,light);
  V hand={.49f,-.781f,.904f};
  p.lump(hand,X*.194f,Y*.093f,Z*.122f,blush);
  for(int j=0;j<4;j++){
   V a=hand+V(-.029f*j,.043f,.107f-.061f*j);
   V b=a+V(-.162f-.021f*sn(j),-.017f-.036f*worry,.023f);
   p.link(a,b,.046f,.032f,.007f,orange,11);
   p.lump(b,X*.049f,Y*.034f,Z*.039f,ochre);
  }
  for(int j=0;j<6;j++){
   V a={.461f+.064f*j,-.479f-.019f*j,.046f};
   p.arc(a,a+Y*.12f,o+Y*.184f,o-X*.024f*j+Z*.143f,.0051f,cobalt,.35f);
  }
  Pose C=Pose{{1.032f+.033f*second,-1.35f+.94f*second,.684f}}.turn(Y,-.42f+.319f*second).turn(Z,-.16f-.29f*second+.091f*worry);
  card(C);
 }
 void set(){
  p.clear(jade);p.plane({0,0,-2.43f},X*5,Y*3,jade,471);
  for(int j=0;j<11;j++){
   float x=-4+j*.79f;
   V a={x,-1.63f,-2.41f},b={x+.44f,2.27f,-2.34f};
   cut(a,b,b+X*.55f,j%3?cobalt:navy,j);
   p.line(a,b,.014f,ochre);
   for(int k=0;k<17;k++){
    V u=mix(a,b,k/17.f)+X*.237f+Z*.035f;
    shape(u+Y*.124f,u+X*.093f,u-Y*.111f,u-X*.093f,j%2?jade:navy);
   }
  }
  for(float s:{-1.f,1.f}){
   V lamp={s*1.814f,.72f,-1.23f};
   p.link(lamp,lamp+Y*.391f,.452f,.186f,.033f,ochre,9);
   p.line(lamp,lamp+Y*1.62f,.024f,black);
   p.lump(lamp,X*.43f,Y*.068f,Z*.407f,bone);
   p.lump(lamp-Y*.079f,X*.11f,Y*.12f,Z*.11f,light);
   for(int i=0;i<12;i++){
    float a=i*TAU/12;
    V u=lamp+X*.445f*cosf(a)+Z*.445f*sinf(a);p.line(u,u-Y*.106f,.009f,red);
   }
  }
  p.plane({0,-.902f,.444f},X*3,Z*1.71f,rgb(0x186756),36);
  for(int i=0;i<13;i++){
   if(i>6&&i<10)continue;
   V o={-1.67f+.23f*i,-.889f,.78f+.47f*sn(i*573)};
   for(int j=0;j<1+(i*5)%6;j++){
    V a=o+.039f*j*Y;V c=i%2?red:ochre;
    p.link(a,a+.035f*Y,.105f,.105f,0,c,18,1);
    p.disk(a+.035f*Y,X*.105f,Z*.105f,c);p.rim(a+.036f*Y,X*.071f,Z*.071f,.005f,bone);
    for(int k=0;k<8;k++){V b=a+X*(.106f*cosf(k*PI*.25f))+Z*(.106f*sinf(k*PI*.25f));p.line(b,b+Y*.035f,.008f,bone);}
   }
  }
 }
 void suit(){
  V t={-.064f,-.884f,-.049f};
  p.lump(t,X*.976f,Y*.554f,Z*.397f,navy,611,16);
  p.link(t,H(0,-.32f,-.144f),.19f,.225f,.073f,cobalt);
  for(float s:{-1.f,1.f}){
   V m=t+V(.291f*s,.472f,.131f),v=t+V(.616f*s,.376f,.08f),b=t+V(.155f*s,-.013f,.431f);
   shape(t-Z*.022f+Y*.343f,m,b,t+Z*.437f,bone);
   cut(m,v,b,black);
   for(int i=0;i<7;i++){
    float u=i*.091f;
    p.line(mix(v,m,u)+Z*.087f,mix(b,v,.01f)+Z*.031f,.007f,cobalt);
   }
   V knot=t+V(.016f,.176f,.397f);
   cut(knot,knot+V(.219f*s,.121f,.013f),knot+V(.17f*s,-.044f,.038f),red);
   p.lump(knot,X*.056f,Y*.053f,Z*.057f,wine);
  }
 }
 void shoot(){
  peek=ease(21,53,f);second=ease(69,94,f)+.046f*pulse(95,4,f);
  shame=ease(96,110,f);gaze=ease(89,95,f);worry=pulse(104,6,f);
  lid=pulse(11,2,f)+pulse(54,2,f)+pulse(99,1.8f,f);
  H=Pose{{-.144f+.229f*peek-.176f*shame,.14f+.021f*sinf(f*.11f)+.044f*worry,0}}.turn(Y,-.166f-.104f*peek+.761f*shame+.117f*worry).turn(X,-.032f+.225f*shame).turn(Z,-.014f+.129f*peek-.185f*shame);
  p.camera({.066f,.412f,4.57f-.32f*peek+.358f*shame},{.013f,.011f,.176f},30.49f,.016f-.039f*shame);
  set();suit();portrait();deal();p.varnish(.033f);p.print(.057f,.116f,.004f,.76f);
 }
};
