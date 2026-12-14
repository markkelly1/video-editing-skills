namespace orchard {
const V milk=gray(242),ink=gray(19),sole=gray(74),trouser=gray(111);
void apple(Stage& d,V p,M R,float r){
 d.globe(GLAZE,20,12,[&](V q,float u,float v){
  float z=r*(1+.151f*q.y+.021f*sinf(u*tau*5));
  V a{q.x*z,r*(q.y-.245f*pow8(max(0.f,q.y))+.084f*pow8(min(0.f,q.y))),q.z*z};
  return Vertex{p+R*a,gray(83),a};});
 V n=p+R.y*.68f*r,l=n+(R.y*.62f+R.x*.2f)*r;
 d.bar(MATTE,n,l,.09f*r,ink,6,.05f*r);
 d.lens(MATTE,l-R.y*.23f*r,l+R.x*.891f*r+R.y*.244f*r,.286f*r,.075f*r,gray(110),R.z,.88f,9);
}
void world(Stage& d,float f,V fork,float kick){
 d.box(MATTE,{0,-.185f,0},{27,.186f,20},gray(171),{},14,10);
 for(int i=-8;i<9;i++){
   float x=2.81f*i-1;
   V p{x,0,-7.41f+.76f*cosf(i*5)};
   float r=.75f+.47f*rnd(i+31);
   d.bar(MATTE,p,p+Y*3.5f*r,.312f,gray(84),9,.127f);
   d.ell(MATTE,p+Y*3.7f*r,{2.42f*r,2.04f*r,1.731f*r},gray(105+31*rnd(39+i)),{},15,.16f);
   for(int j=-2;j<=2;j++)d.ell(MATTE,p+V{j*.71f,3.1f*r+.5f*rnd(i+j),.341f},{1.041f,1.11f,1.4f},gray(147),{},12,.21f);
 }
 for(int i=-19;i<20;i++){
   float x=i*.653f;
   d.box(WOOD,{x,.516f,-3.74f},{.185f,.514f,.056f},gray(209),rz(.051f*bipolar(i+46)));
   d.solid(WOOD,{x,1.025f,-3.74f},{x,1.397f,-3.74f},.19f,gray(203),.005f,4);
   d.ell(MATTE,{x,2.46f+2.1f*rnd(310+i),-12.4f},{2.13f,.61f,.96f},milk,{},9);
 }
 d.box(WOOD,{0,.714f,-3.642f},{13,.073f,.061f},gray(198));
 for(int i=0;i<110;i++){
   V p{7.81f*bipolar(i+356),.031f,-2.91f+6.92f*rnd(i+387)};
   if(abs(p.z)<.913f)continue;
   for(int k=-1;k<=1;k++)d.lens(MATTE,p,p+V{k*.162f,.108f+.162f*rnd(k+211+i),.063f},.046f,.017f,gray(112),Z,.66f,4,-1.42f);
 }
 for(int k=0;k<21;k++){
   V q{.618f+.294f*bipolar(k+34),.32f+k%3*.243f,-2.46f+(k/3)*.573f};
   d.ell(MATTE,q,{.658f,.63f,.562f},gray(89+25*rnd(33+k)),{},13,.16f);
   for(int i=0;i<9;i++){
    float a=tau*rnd(k*401+i);
    V start=q+V{cosf(a)*.468f,.292f+.17f*rnd(k+i),sinf(a)*.432f};
    d.lens(MATTE,start,start+V{.241f*cosf(a),.241f*rnd(k+146+i),.291f*sinf(a)},.154f,.043f,gray(97+71*rnd(k*5+i)),Z,.93f,5);
   }
 }
 for(int i=0;i<29;i++){
    float q=i*.57f;
    V flower{.542f+.493f*cosf(q),1.084f+.266f*sinf(3*q),1.81f-.122f*i};
    if(i>15&&i%3)continue;
    M M0=ry(.44f*bipolar(i+36))*rx(-.78f+.47f*rnd(i+58));
    V stem=flower-M0.y*.246f;
    d.bar(MATTE,stem,flower,.017f,gray(89),4);
    for(int j=0;j<5;j++){
      V petal=(M0*rz(tau*j/5)).y;
      d.lens(MATTE,flower,flower+petal*.087f,.033f,.025f,milk,M0.z,.479f,5);
    }
    d.ell(MATTE,flower,gray(.031f),sole,{},8);
 }
 V tree{-4.15f,0,-.841f};
 d.loft(WOOD,21,18,[&](float u){
  return Vertex{tree+V{-.217f*sinf(2*pi*u),u*5.4f,.135f*u},gray(74),gray(.41f-.21f*u+.347f*pow8(1-u))};});
 V a=tree+Y*.861f;
 d.stroke(WOOD,a,a+V{1.8f,1.191f,0},fork-V{.632f,.716f,0},fork,gray(79),.218f,.094f);
 for(int j:{-1,1}){
  V end=fork+V{.19f*j,.391f,j*.116f};
  d.stroke(WOOD,fork,fork+Y*.17f,end-X*.086f*j,end,gray(69),.117f,.047f);
  d.lens(MATTE,end,end+V{j*.359f,.158f,.051f},.111f,.048f,gray(93));
 }
 for(int j=0;j<3;j++){
  V p=tree+V{.731f*j,4.539f+.339f*j+.127f*kick,-.167f};
  d.stroke(WOOD,tree+Y*2.342f,tree+V{.637f,3.819f,0},p-X*.37f,p,gray(73),.219f,.076f);
  for(int i=0;i<5;i++){
   V q=p+V{.914f*bipolar(j*19+i),.648f*bipolar(j*48+i),.89f*bipolar(i*4+j)};
   d.ell(MATTE,q,{1.071f,.741f,.744f},gray(71+59*rnd(j*7+i)),{},15,.18f);
   if(i<3)apple(d,q+V{.151f,-.592f,.471f},rz(.22f*bipolar(i+7)),.161f);
  }
 }
 V canopy{-1.21f,4.706f+.121f*kick,-.586f};
 d.stroke(WOOD,tree+Y*3.357f,tree+V{1.49f,4.35f,0},canopy-X*1.81f,canopy,gray(71),.179f,.069f);
 for(int i=-2;i<=2;i++){
   V q=canopy+V{i*.418f,.19f*abs(i),-.242f};
   d.ell(MATTE,q+Y*.39f,{.741f,.671f,.766f},gray(102+36*rnd(i+866)),{},14,.21f);
 }
}
void hat(Stage& d,V p,M B){
 d.ell(RUBBER,p,{.624f,.056f,.413f},ink,B,32);
 d.loft(RUBBER,16,28,[&](float u){
   float r=.399f-.136f*u+.052f*sinf(pi*u)+.063f*pow4(u);
   return Vertex{p+B.y*(u*.437f),ink,{r,r*.813f,0}};},B.z);
 d.ell(RUBBER,p+B.y*.437f,{.321f,.044f,.269f},ink,B,25);
 d.solid(MATTE,p+B.y*.089f,p+B.y*.174f,.414f,milk,.411f,26);
 d.ell(MATTE,p-B.y*.047f,{.385f,.041f,.288f},gray(45),B,28);
 d.ring(MATTE,p-B.y*.044f,B*rx(pi/2),.364f,.025f,sole);
}
void glove(Stage& d,V p,M B,float splay){
 d.ell(MATTE,p,{.216f,.203f,.144f},milk,B,23);
 for(int i=-1;i<=1;i++){
   V q=p+B*V{.106f*i,.11f,.008f};
   M C=B*rz(-i*(.168f+.505f*splay))*rx(.36f*(1-splay));
   V end=q+C.y*(.179f+.091f*splay-.074f*abs(i));
   d.lens(MATTE,q-C.y*.112f,end+C.y*.091f,.083f,.086f,milk,C.z,.462f,14);
   d.bar(MATTE,p+B*V{i*.072f,.013f,.143f},p+B*V{i*.085f,.094f,.141f},.009f,sole,5,.005f);
 }
 d.ell(MATTE,p+B*V{-.165f,.041f,.052f},{.103f,.157f,.105f},milk,B*rz(.939f),16);
}
void face(Stage& d,V p,M R,float blink,float alarm,float flap,float grin){
 auto L=[&](float x,float y,float z){return p+R*V{x,y,z};};
 for(int j:{-1,1}){
   V root=L(j*.26f,.426f,-.16f);
   M B=R*rz(.57f+.462f*flap-.46f*j)*rx(.121f*j);
   for(int k=0;k<2;k++)d.loft(k?MATTE:RUBBER,21,14,[&](float u){
     float t=k?.107f+.81f*u:u;
     float r=(k?.104f:.163f)*powf(max(0.f,sinf(pi*u)),.673f);
     V q{-.118f*flap*t*t,1.014f*t,.086f*sinf(pi*t)+(k?.086f:0)};
     return Vertex{root+B*q,k?milk:ink,{r,.63f*r,0}};},B.z);
 }
 d.globe(RUBBER,44,26,[&](V q,float u,float v){
  V a{.584f*q.x*(1-.147f*q.y),q.y*.606f,.506f*q.z};return Vertex{p+R*a,ink,a};});
 for(int j:{-1,1}){
   V q=L(j*.205f,.081f,.382f);
   M B=R*ry(j*.204f);
   d.ell(MATTE,q,{.271f,.383f,.118f},milk,B,25);
   float h=.228f*(1-blink*.94f);
   V eye=q+B*V{.046f,.048f+alarm*.041f,.116f};
   d.globe(INK,36,17,[&](V uv,float u,float v){
    float angle=atan2f(uv.y,uv.x);
    float cut=(angle>.08f&&angle<.94f)?0.f:1.f;
    V q{.116f*uv.x*cut,h*uv.y*cut,.038f*uv.z};
    return Vertex{eye+B*q,ink,q};},.16f);
   V t=L(j*.202f,.415f+.105f*alarm,.403f);
   d.stroke(RUBBER,t-R.x*.162f,t-R.x*.064f+R.y*.093f,t+R.x*.101f+R.y*.101f,t+R.x*.16f,ink,.029f,.016f);
 }
 V chin=L(.033f,-.271f,.4f);
 d.ell(MATTE,chin,{.477f,.266f,.317f},milk,R,28);
 d.ell(MATTE,L(.048f,-.177f,.653f),{.358f,.213f,.323f},milk,R,25);
 d.ell(RUBBER,L(.134f,-.105f,.901f),{.146f,.112f,.11f},ink,R,18);
 d.ell(BRIGHT,L(.115f,-.057f,.989f),{.037f,.018f,.009f},milk,R,10);
 auto smile=[&](float u,float v){
   float w=sinf(pi*u),x=-.392f+.634f*u;
   float y=-.289f-(.07f+.041f*grin)*w-v*(.097f+.052f*alarm)*w;
   float z=.4f+.317f*sqrtf(max(.002f,1-sq((x-.033f)/.477f)-sq((y+.271f)/.266f)));
   return V{x,y,z+.012f};};
 d.grid(INK,32,8,[&](float u,float v){V q=smile(u,v);return Vertex{p+R*q,ink,q};});
 d.grid(MATTE,16,4,[&](float u,float v){
   V q=smile(.248f+u*.39f,.964f-.338f*sinf(pi*u)*v)+Z*.003f;
   return Vertex{p+R*q,gray(139),q};});
 d.stroke(RUBBER,L(-.405f,-.319f,.547f),L(-.467f,-.214f,.547f),L(-.381f,-.185f,.547f),L(-.341f,-.182f,.56f),ink,.0141f,.006f);
}
void pipe(Stage& d,V a,V b,V c,V e,float radius,float reach,V bend){
 if(control){
   V axis=norm(e-a);
   V side=norm(bend-axis*dot(axis,bend));
   float z=sqrtf(max(.0005f,sq(reach*.5f)-.25f*len2(e-a)));
   V mid=(a+e)*.5f+side*z;
   for(V q:{a,e})d.bar(RUBBER,q,mid,radius,ink,14);
   d.ell(RUBBER,mid,gray(radius*1.11f),ink,{},17);
 }else{
   d.loft(RUBBER,29,16,[&](float u){return Vertex{bez(a,b,c,e,u),ink,gray(radius*(.938f+.22f*sq(u-.52f)))};});
 }
}
void bounce(Stage& d){
 float f=d.frame,a=2*floorf(f*.5f);
 float t=sat((a-29)/42),u=sat((a-73)/31),jump=4*t*(1-t),drag=4*u*(1-u),beat=sinf(a*pi/12);
 float wind=bell((a-25)/5),land=bell((a-104)/4),recover=bell((a-112)/4.71f);
 float snag=s(46,60,a),jerk=bell((a-72)/5),surprise=pulse(63,69,104,111,a);
 float x=-1.94f-.31f*wind+4.367f*t-4.641f*u+.066f*beat;
 float y=1.251f+.13f*beat-.585f*wind+1.413f*t+1.631f*jump-1.417f*u+.94f*drag-.566f*land+.134f*recover;
 float lean=-.237f-.47f*wind-.317f*jump+.501f*jerk+.581f*drag+.183f*beat;
 V hip{x,y,.32f};
 M A=rz(lean)*ry(.407f-.166f*drag);
 float tall=1-.261f*wind+.162f*jump-.143f*land;
 V neck=hip+A*V{0,.898f*tall,.041f};
 V skull=neck+A*V{.016f,.433f,.012f};
 float caught=pulse(57,67,73,92,a);
 float follow=s(19,77,f)-s(83,122,f);
 float air=s(25,58,f)-s(78,110,f);
 V aim{-.824f+1.672f*follow-.484f*s(90,135,f),1.943f+1.961f*air-.114f*s(113,143,f)+.138f*bell((f-37)/9),.047f};
 d.view(aim+V{-.78f+1.49f*follow,1.197f,13.219f},aim,8.84f+1.223f*air-.588f*s(115,143,f),aim+Z*.251f,25,.017f*sinf(f*.095f)*air);
 d.sun({-.617f,.989f,.6f},aim,13.6f);
 d.sky=d.ground=gray(164);d.edge=gray(.41f);d.key=gray(.96f);d.fogColour=gray(214);d.fogAmount=.83f;d.fogStart=.871f;d.fogEnd=9.51f;d.keep=1.066f;d.ambient=.381f;d.fill=.197f;d.grain=5.53f;d.vignette=.49f;d.horizon=gray(248);d.zenith=gray(139);d.bloom=.057f;
 float jolt=sinf((a-72)*.59f)*s(68,75,a)*s(125,72,a);
 V fork{-1.105f,1.616f+.061f*jolt-.437f*s(93,125,a),-.207f};
 world(d,a,fork,jolt);
 V anchor=fork+Y*.101f;
 V tail=hip-A.x*.172f;
 V hook=mix(tail+V{-1.914f,.32f+.425f*beat,-.39f},anchor,snag);
 hook=mix(hook,tail+V{-1.349f,.228f*beat-.113f,-.331f},s(86,106,a));
 V lead=tail+V{-.74f-.43f*caught,-.64f+.61f*jump+.281f*drag,-.479f};
 V back=hook+V{.16f+.659f*caught,-.759f+.913f*caught+.351f*drag,-.057f};
 d.loft(RUBBER,33,16,[&](float v){
    V q=bez(tail,lead,back,hook,v);q.y=max(.081f,q.y);
    return Vertex{q,ink,gray(.198f*(1-v)+.039f)};});
 d.stroke(RUBBER,hook,hook+V{-.12f,.046f,.072f},hook+V{-.257f,.433f,-.058f},hook+V{-.344f,.329f,-.18f},ink,.042f,.003f);
 d.globe(RUBBER,32,23,[&](V q,float u,float v){
    V a{.382f*q.x*(1-.346f*q.y),(.419f+q.y*.676f)*tall,q.z*.359f*(1-.163f*q.y)};
    return Vertex{hip+A*a,ink,a};});
 d.ell(MATTE,hip+A*V{0,.527f*tall,.281f},{.254f,.397f*tall,.115f},milk,A,23);
 d.ell(MATTE,hip-A.y*.094f,{.481f,.335f,.409f},trouser,A,28);
 d.ring(MATTE,hip+A.y*.069f,A*rx(pi/2),.412f,.043f,milk);
 for(int j:{-1,1}){
  d.ell(MATTE,hip+A*V{.137f*j,-.09f,.401f},{.058f,.072f,.024f},milk,A,15);
  float lift=s(27,38,a)-s(92,104,a);
  V toe=V{-1.937f+j*.421f-.261f*s(67,104,a),.201f,.456f-j*.261f};
  V kick=hip+V{j*(1.366f-.456f*jerk)+.224f*drag+.431f*caught,-.673f+.491f*jump+.384f*caught+.148f*beat*j+.117f*drag,-.121f*j};
  if(j<0)kick+=V{-.238f,.562f,.04f}*pulse(42,62,78,90,a);
  else kick+=Y*(.577f*bell((a-36)/5.41f)+.633f*bell((a-95)/5.1f));
  toe=mix(toe,kick,lift);
  V start=hip+A*V{j*.272f,-.188f,.023f};
  V end=toe+Y*.106f;
  V c=start+V{j*.844f+.34f*beat-.521f*drag,.01f+.38f*lift,.07f};
  V e=end+V{-.872f+.379f*jump+.68f*drag,.514f+.281f*beat*j,.132f};
  pipe(d,start,c,e,end,.102f,1.884f,V{.977f*j,.284f,.077f});
  d.ring(MATTE,end+Y*.041f,rx(pi/2),.141f,.048f,milk,22);
  M shoe=rz((-.113f+j*.303f+beat*.173f)*lift)*ry(.792f-.148f*j);
  d.ell(RUBBER,toe+shoe.z*.232f,{.235f,.209f,.499f},ink,shoe,27);
  d.ell(MATTE,toe+shoe.z*.228f-shoe.y*.124f,{.24f,.074f,.513f},sole,shoe,27);
  d.ell(MATTE,toe+shoe.z*.239f-shoe.y*.122f,{.241f,.027f,.525f},milk,shoe,25);
  V shoulder=neck+A*V{.209f*j,-.156f,.021f};
  V hand=shoulder+V{j*(1.018f+.382f*lift)+.381f*beat-.256f*drag,.164f+.457f*j*beat+.524f*lift+.23f*surprise,.318f};
  hand=mix(hand,V{-1.783f+.623f*j,1.164f+.161f*beat,.934f},s(100,128,a));
  V m=shoulder+V{j*.66f,.971f*beat*j-.749f+.482f*lift,.116f};
  V n=hand+V{-.219f*j,-.97f*beat*j-.478f+.531f*drag,.132f};
  M gloveB=rz(-j*.71f+.579f*beat)*ry(-.27f);
  V wrist=hand-gloveB.y*.158f;
  n=mix(n,wrist-gloveB.y*.54f,.279f+.448f*s(109,127,a));
  pipe(d,shoulder,m,n,wrist,.087f,2.143f,V{.206f*j,-.897f,.16f});
  d.ring(MATTE,wrist,gloveB*rx(pi/2),.117f,.05f,milk,19);
  glove(d,hand,gloveB,.174f+.798f*lift+.651f*s(113,125,a));
 }
 M H=rz(.119f*beat-.244f*jump+.159f*drag)*ry(.621f-.278f*surprise)*rx(-.121f*jump+.226f*land);
 face(d,skull,H,max(bell((a-25)/3),bell((a-104)/3)),surprise,beat*.32f+.662f*jump-.974f*drag,s(113,127,a));
 float toss=sat((a-67)/42);
 V cap=skull+H*V{0,.557f,.135f};
 V bowl={-.824f,.481f,.947f};
 V landed=mix(cap,bowl,toss)+V{.327f,2.731f,.262f}*(4*toss*(1-toss));
 hat(d,landed,rz(-.143f*(1-toss)+pi*toss)*ry(.418f*(1-toss))*rx(-.183f*toss));
 for(int k=0;k<3;k++){
    float u=sat((a-91-k*8)/23),hop=bell((a-118-k*8)/3);
    V start=V{-.984f+(k-1)*.581f,4.375f+.083f*jolt,-.483f};
    V end=bowl+V{.034f*(k%2),.174f+.354f*k+.157f*hop,.018f};
    apple(d,mix(start,end,u*u)+V{-.285f*(k-1),.16f,.662f}*sinf(pi*u),rz(.199f*(k-1)+tau*(1+k%2)*u+.174f*s(116,134,a)),.224f);
 }
}
}
