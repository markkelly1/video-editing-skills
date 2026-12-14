#pragma once
struct Street{
 Paint &p;float f,s,duck,reach;
 V sun=rgb(0xffc036),paper=rgb(0xffefc8),ink=rgb(0x162841),blue=rgb(0x1a6175),sky=rgb(0x8fd1c9),tile=rgb(0xde5532),red=rgb(0xd92628),green=rgb(0x149a78),olive=rgb(0x637f48),skin=rgb(0xc67246),hair=rgb(0x40223d);
 const float curve=.114f;
 Street(Paint &p,float t):p(p),f(t*143){}
 Pose lane(float u){
  float t=curve*u;
  return Pose{{sinf(t)/curve,0,(1-cosf(t))/curve}}.turn(Y,-t);
 }
 V fan(V a){
  float t=atan2f(curve*a.x,1-curve*a.z)/curve-s;
  float z=1/curve-rad(a.x,1/curve-a.z);
  float h=a.y-.354f-.254f*z;
  float radius=2.44f-.54f*pulse(79,25,f),phi=t/radius;
  float k=p.h*.337f*(1+.101f*z);
  float x=k*(radius+h)*sinf(phi);
  float y=k*((radius+h)*cosf(phi)-radius);
  return {p.w*(.574f-.145f*pulse(67,17,f))+x,p.h*.735f-y,1/(5.57f-.24f*a.y-z+.042f*sq(t))};
 }
 void city(){
  p.clear(sky);
  // The street is a ring. Neighbouring floors and walls sample identical rays.
  int m=int(floorf(s/.51f));
  for(int j=m-10;j<m+12;j++){
   float a=j*.51f;
   for(int k=-7;k<5;k++){
    V dye=mix(rgb(0xe0ab6a),paper,.16f+.47f*rnd(61577*j+k));
    p.grid(4,2,[&](float x,float y)->Vert{
     float u=a+.509f*x+.247f*(k%2);return {lane(u)(0,0,.418f*(k+.979f*y)),dye};
    });
   }
   Pose b=lane(a);p.panel(b(0,.06f,-2.1f),b.x*.251f,Y*.067f,b.z*.109f,paper,782+j,3);
  }
  for(int j=-7;j<7;j++){
   float u=2.15f*j;
   if(fabsf(u-s)>6.37f)continue;
   U k=j*18131+93;
   V color=vector<V>{sun,rgb(0xff9444),rgb(0x89d2b2),rgb(0xd95b33),rgb(0xffd593)}[(j+20)%5];
   V tint=(j%2?red:j%4?green:blue);
   auto surface=[&](float x,float y,float z){return lane(u+x)(0,y,-2.58f+z);};
   auto face=[&](float x,float y,float z,float w,float h,V c){
    p.grid(12,4,[&](float a,float b)->Vert{return {surface(x+w*(2*a-1),y+h*(2*b-1),z),c*(.94f+.059f*sn(k+int(12*a)+int(4*b)*15))};});
   };
   const bool bakery=j==0||j==-1;
   face(0,2.04f,0,1.081f,2.22f,color);
   face(.0f,1.04f,.03f,.901f,.978f,ink);
   face(0,2.093f,.031f,1.025f,.142f,tint);
   for(float w:{-1.f,1.f}){
    if(!bakery)face(w*.494f,1.18f,.048f,.351f,.651f,blue);
    face(w*.48f,3.07f,.031f,.327f,.581f,ink);
    face(w*.48f,3.083f,.061f,.293f,.532f,rgb(0x6d9e98));
    face(w*.48f,3.063f,.079f,.027f,.526f,bone());
    face(w*.48f,2.936f,.081f,.302f,.027f,bone());
    face(w*.487f,2.505f,.097f,.396f,.059f,bone());
    face(w*.962f,1.025f,.102f,.045f,1.026f,tint);
    for(int l=0;l<6;l++){
     float x=w*(.17f+.11f*l);
     if(!bakery)p.line(surface(x,.73f,.086f),surface(x+.21f,1.46f,.086f),.011f,sky);
     V o=surface(x,2.61f,.199f);
     p.lump(o,X*.134f,Y*.117f,Z*.074f,l%3?olive:red,81+l,10);
    }
   }
   for(int i=0;i<14;i++){
    float x0=-1.063f+i*.152f;V c=i%2?tint:paper;
    p.grid(2,6,[&](float a,float b)->Vert{
     return {surface(x0+.152f*a,2.204f-.27f*sq(b),.073f+.771f*b),c*(1-.12f*b)};
    });
    V a=surface(x0+.075f,1.946f,.845f);
    p.lump(a,lane(u+x0).x*.102f,Y*.113f,lane(u+x0).z*.038f,c,85+i,10);
   }
   if(bakery){
    face(0,1.16f,.242f,1.087f,.857f,rgb(0x183555));
    face(0,.189f,.254f,1.071f,.182f,blue);
    face(0,.359f,.262f,1.05f,.028f,sun);
    continue;
   }
   face(0,.529f,.224f,.915f,.083f,ochre());
   for(int i=0;i<12;i++){
    float x=-.775f+i*.141f+.042f*sn(k+i);
    V o=surface(x,.634f+.119f*rnd(k+i),.142f);
    if(j%3==0)p.lump(o,X*.099f,Y*(.16f+.063f*sn(k+i)),Z*.088f,i%3?sun:tile,k+i,9);
    else{
     p.lump(o,X*.108f,Y*.107f,Z*.092f,i%4?(j%2?red:green):tile,k+i,12);
     p.line(o,o+Y*.156f+X*.047f,.012f,olive);
    }
   }
   if(j%2){
    face(-.42f,.971f,.312f,.43f,.908f,tint);
    face(-.42f,1.306f,.338f,.342f,.47f,ink);
    face(-.42f,.43f,.351f,.34f,.248f,blue);
    for(int a=0;a<3;a++)face(-.627f+.192f*a,1.304f,.372f,.086f,.444f,sky);
    V m=surface(-.16f,.749f,.377f);
    p.lump(m,X*.055f,Y*.055f,Z*.055f,sun,4,12);
   }
   if(j%3==0){
    Pose L=lane(u-.831f).translate({0,.432f,-2.106f});
    p.link(L(0,-.35f,0),L.o,.139f,.207f,0,tile,13);
    p.rim(L.o,L.x*.207f,L.z*.207f,.024f,paper);
    for(int i=0;i<15;i++){
     V d=L(.211f*sn(i+38),.187f+.201f*rnd(i+91),.16f*sn(i+283));
     p.arc(L.o,L.o+Y*.381f,d+Y*.23f,d,.038f,i%4?green:olive);
     p.lump(d,L.x*.05f,Y*.081f,L.z*.062f,i%2?tile:sun,76+i,10);
    }
   }
  }
 }
 V bone(){return paper;}V ochre(){return rgb(0xb97532);}V orange(){return tile;}
 void loaf(Pose R,float scale){
  R=R.scale(scale);
  p.lump(R.o,.309f*R.x,.118f*R.y,.131f*R.z,tile,81,20);
  for(int i=0;i<4;i++){
   float u=-.169f+i*.116f;
   p.arc(R(u,-.017f,.128f),R(u,.132f,.144f),R(u+.088f,.188f,-.031f),R(u+.109f,.04f,-.094f),.014f*scale,paper,.78f);
  }
 }
 void baker(){
  if(fabsf(s-.85f)>4.51f)return;
  Pose B=lane(.90f).translate({0,0,-1.62f}).turn(Y,-.44f);
  V shoulder=B(.04f+.102f*reach,1.273f-.061f*reach,0);
  for(float v:{-1.f,1.f}){
   V leg=B(.149f*v,.171f,0);
   p.link(leg,B(.127f*v,.81f,0),.084f,.103f,.031f,ink);
   p.lump(leg-Y*.072f,B.x*.122f,Y*.084f,B.z*.17f,hair);
  }
  p.lump(B(.022f,1.013f,.021f),B.x*.321f,H(.436f),B.z*.282f,paper,24,24);
  p.rim(B(.014f,.885f,.02f),B.x*.321f,B.z*.278f,.024f,tile);
  V skull=shoulder+B.vec({-.024f,.251f,.026f});
  p.lump(skull,B.x*.178f,Y*.197f,B.z*.161f,skin);
  p.lump(skull+B.z*.171f,B.x*.063f,Y*.056f,B.z*.071f,tile);
  for(float v:{-1.f,1.f}){
   V o=skull+B.z*.149f+B.x*.077f*v+Y*.039f;
   p.egg(o,B.x*.046f,Y*(.033f+.029f*reach),B.z*.019f,paper);
   p.egg(o-.013f*B.x+.021f*B.z,B.x*.018f,Y*.026f,B.z*.009f,ink);
   p.arc(skull-Y*.041f+B.z*.174f,skull+B.x*v*.066f-Y*.044f+B.z*.186f,skull+B.x*v*.128f-Y*.107f+B.z*.149f,skull+B.x*v*.199f+B.z*.103f,.026f,hair,.87f);
   p.lump(skull+Y*.182f+B.x*v*.102f,B.x*.149f,Y*.129f,B.z*.127f,paper,21,16);
  }
  p.lump(skull+Y*.221f,B.x*.137f,Y*.15f,B.z*.158f,paper,62,20);
  p.link(skull+Y*.084f,skull+Y*.17f,.171f,.179f,.011f,paper,21);
  V fulcrum=B(-.147f,1.034f+.153f*reach,.29f);
  float theta=.309f+.159f*reach;
  V axis=unit(V(-.79f,0,.736f))*cosf(theta)+Y*sinf(theta);
  V depth=unit(cross(axis,Y)),normal=cross(depth,axis);
  V tip=fulcrum+axis*1.781f;
  p.link(fulcrum-axis*.494f,tip,.032f,.041f,.007f,sun);
  Pose paddle={tip,axis,normal,depth};
  p.panel(tip,axis*.397f,normal*.047f,depth*.244f,sun,38,6);
  p.rim(tip+normal*.042f,axis*.315f,depth*.171f,.007f,skin);
  loaf(paddle.translate({.028f,.173f,.012f}),1.12f);
  for(float v:{-1.f,1.f}){
   V wrist=fulcrum-axis*v*.186f;
   V a=shoulder+B.x*v*.204f,b=solve(a,wrist,.348f,.344f,B.x*v-Y);
   p.link(a,b,.106f,.071f,.024f,paper);
   p.link(b,wrist,.066f,.043f,.021f,skin);
   p.lump(b,B.x*.084f,Y*.09f,B.z*.076f,paper);
   p.link(mix(b,wrist,.09f),mix(b,wrist,.246f),.082f,.079f,.007f,tile);
   for(int j=0;j<4;j++)p.rim(wrist+axis*(.026f*j-.035f),depth*.061f,normal*.062f,.016f,skin);
  }
 }
 V H(float x){return Y*x;}
 void bicycle(){
  Pose A=lane(s).turn(Y,.058f);
  auto pos=[&](float x,float y,float z=0.f){return A(x,y,z);};
  V c=pos(-.64f,.334f),saddle=pos(-.793f,.91f),front=pos(0,.352f),rear=pos(-1.06f,.352f),bars=pos(-.11f,.966f);
  for(auto o:{front,rear}){
   V shadow=o-Y*.347f;
   p.disk(shadow,A.x*.273f,A.z*.078f,rgb(0x977453));
   p.rim(o,A.x*.326f,Y*.326f,.027f,ink,1,76);
   p.rim(o,A.x*.291f,Y*.291f,.012f,paper);
   p.rim(o,A.x*.269f,Y*.269f,.006f,blue);
   for(int i=0;i<20;i++){
    float t=i*TAU/20-s/.351f;
    V radial=A.x*cosf(t)+Y*sinf(t);
    p.line(o+radial*.023f,o+radial*.281f,.0036f,blue);
    if(i%8==0)p.line(o+radial*.258f,o+radial*.297f,.012f,tile);
   }
   p.lump(o,A.x*.053f,Y*.053f,A.z*.063f,ink,28,16);
  }
  V axle=pos(-.164f,.843f);
  for(auto v:{pair{rear,saddle},pair{rear,c},pair{c,saddle},pair{c,axle},pair{axle,saddle},pair{front,bars}}){
   p.link(v.first,v.second,.024f,.022f,0,tile,9);
   p.line(v.first+A.z*.023f,v.second+A.z*.023f,.0074f,sun);
  }
  p.lump(saddle,A.x*.164f,Y*.042f,A.z*.071f,hair);
  p.link(bars-A.z*.31f,bars+A.z*.31f,.022f,.022f,.004f,blue,9);
  p.rim(c+A.z*.071f,A.x*.112f,Y*.112f,.013f,ink);
  p.line(c+Y*.113f+A.z*.073f,rear+.047f*Y+A.z*.073f,.006f,hair);
  p.line(c-Y*.113f+A.z*.073f,rear-.047f*Y+A.z*.073f,.006f,hair);
  // A satchel strapped to the rack.
  V bag=pos(-1.16f,.771f,.07f);
  p.panel(bag,A.x*.242f,Y*.161f,A.z*.171f,blue,58,4);
  p.panel(bag+Y*.079f,A.x*.249f,Y*.082f,A.z*.178f,green,23,3);
  for(float v:{-1.f,1.f}){
   V o=bag+A.x*v*.131f+A.z*.181f;
   p.line(o-Y*.128f,o+Y*.167f,.019f,ink);
   p.lump(o+A.z*.017f,A.x*.024f,Y*.026f,A.z*.01f,sun);
  }
  float cadence=-s*1.96f,flutter=.031f*sinf(.33f*f);
  V hip=saddle+Y*(.109f+.03f*sin(2*cadence))+A.x*.041f;
  V spine=unit(A.x*(.547f+.343f*duck)+Y*(.599f-.391f*duck));
  V chest=hip+spine*.493f;
  V neck=chest+spine*.14f;
  p.link(hip,chest,.131f,.149f,-.026f,red,17,9);
  p.lump(hip,A.x*.162f,Y*.124f,A.z*.167f,ink);
  p.lump(chest,Y*.149f,A.x*.153f,A.z*.171f,red);
  p.link(chest,neck,.071f,.067f,-.008f,skin);
  for(float v:{-1.f,1.f}){
   // Contact at the pedal belongs to crank and shoe.
   V pedal=c+v*(A.x*(.17f*cosf(cadence))+Y*(.17f*sinf(cadence))+A.z*.159f);
   p.line(c+A.z*.144f*v,pedal,.016f,ink);
   p.panel(pedal,A.x*.066f,Y*.016f,A.z*.043f,hair);
   V h=hip+A.z*v*.092f,ankle=pedal+Y*.074f-A.x*.05f;
   V knee=solve(h,ankle,.452f,.432f,A.x+.23f*Y);
   p.link(h,knee,.099f,.059f,.029f,ink);
   p.arc(h+A.z*v*.091f,h+A.z*v*.118f,knee+A.z*v*.078f,knee+A.z*v*.05f,.012f,sky,.38f);
   p.link(knee,ankle,.059f,.036f,.023f,blue);
   p.lump(knee,A.x*.062f,Y*.061f,A.z*.066f,ink);
   p.lump(pedal+.043f*Y,A.x*.126f,Y*.054f,A.z*.062f,paper);
   p.line(pedal+Y*.047f+A.z*.057f,pedal+.097f*A.x+Y*.043f+A.z*.048f,.012f,tile);
   V sh=chest+A.z*v*.138f,hand=bars+A.z*v*.218f;
   V elbow=solve(sh,hand,.269f,.271f,-A.x-Y+v*A.z*.411f);
   p.link(sh,elbow,.077f,.047f,.017f,red);
   p.lump(elbow,A.x*.053f,Y*.052f,A.z*.056f,red);
   p.link(elbow,hand,.054f,.042f,.011f,tile);
   p.lump(hand,A.x*.062f,Y*.058f,A.z*.072f,hair);
   p.link(mix(elbow,hand,.69f),mix(elbow,hand,.86f),.054f,.052f,.004f,paper);
  }
  V face=neck+Y*.102f+A.x*.047f;
  p.lump(face,A.x*.17f,Y*.211f,A.z*.164f,skin,41,24);
  p.lump(face-.083f*A.x+.028f*Y,A.x*.147f,Y*.176f,A.z*.184f,hair);
  p.lump(face+.163f*A.x-Y*.021f,A.x*.059f,Y*.041f,A.z*.042f,skin);
  for(float v:{-1.f,1.f}){
   V eye=face+A.x*.102f+Y*.032f+A.z*v*.125f;
   p.lump(eye,A.x*.047f,Y*.046f,A.z*.021f,paper,43,15);
   p.egg(eye+v*.019f*A.z+A.x*.017f+Y*.016f*pulse(69,8,f),A.x*.021f,Y*.029f,A.z*.012f,ink);
   p.line(eye-.041f*A.x+(.082f-.037f*duck+.028f*pulse(67,4,f))*Y,eye+.04f*A.x+Y*.044f,.011f,hair);
   if(duck<.33f)p.line(eye-Y*.093f,eye-Y*.111f+.043f*A.x,.007f,hair);
   else p.lump(eye-Y*.109f+A.x*.026f,A.x*.017f,Y*.022f*duck,A.z*.011f,hair,8,12);
  }
  p.lump(face+Y*.122f-A.x*.018f,A.x*.217f,Y*.146f,A.z*.205f,sun,55,20);
  p.lump(face+Y*.103f+A.x*.086f,A.x*.213f,Y*.029f,A.z*.177f,sun);
  for(int j=0;j<5;j++){
   float x=-.128f+.054f*j;
   p.arc(face+Y*.143f+A.x*x+A.z*.193f,face+Y*.267f+A.x*x+A.z*.118f,face+Y*.31f+A.x*x,face+Y*.18f+A.x*x-A.z*.143f,.009f,tile);
  }
  V a=face-.171f*A.x+.026f*Y;
  for(int i=0;i<8;i++){
   V x=a-A.x*.061f*i+Y*(.048f*sinf(.27f*f-.71f*i)-.01f*i);
   p.lump(x,A.x*.079f,Y*(.078f-.005f*i),A.z*.069f,hair,13,14);
  }
  p.grid(27,3,[&](float u,float v)->Vert{
   V x=neck-Y*.041f-A.x*(.13f+.918f*u)+A.z*.159f+Y*(.088f*sinf(7*u-.29f*f)*u+flutter*u+.059f*v);
   return {x,v>.8f?tile:paper};
  });
 }
 void shoot(){
  s=(f-80)*.112f;duck=ease(67,75,f)*(1-ease(91,108,f));
  reach=ease(74,82,f)*(1-ease(98,117,f));
  Pose A=lane(s);p.camera(A(-.38f,2.11f,5.28f),A(-.38f,.972f,0),31.2f);
  if(!p.control)p.alternate=[&](V a){return fan(a);};
  city();baker();bicycle();
  p.varnish(.027f);p.print(.068f,.084f,.003f);
 }
};
