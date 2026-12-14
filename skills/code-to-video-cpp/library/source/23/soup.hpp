#pragma once
// A tempera table with reverse perspective. Project height above the same
// bent plane as every contact. The cutlery and cloth share the bowl's datum.
struct Supper{
 Paint &p;float f,roll,close,hoist,refuse;
 V salt=rgb(0xfff0b9),gold=rgb(0xffc551),plum=rgb(0x411934),scarlet=rgb(0xc4312b),wine=rgb(0x832031),lilac=rgb(0x704769),green=rgb(0x146857),leaf=rgb(0x82aa59),blue=rgb(0x1f3768),pool=rgb(0x1f8990);
 V skin=rgb(0xe88e56),light=rgb(0xffc075),shade=rgb(0xab4838),hair=rgb(0x2f1a32);
 V soup;
 int local=0;
 Supper(Paint &p,float time):p(p),f(time*143){}
 V reverse(V a){
  float z=clamp(a.z,-1.58f,1.72f),depth=1/(5.f-a.z-a.y*.316f);
  float k=p.control?1.291f/(1-.277f*z):1.288f-.82f*z+.127f*z*z;
  if(local==1){
   float relative=p.control?1.074f:.931f;
   k=relative+(k-relative)*.081f;
  }
  if(local==2){
   float z=soup.z;
   k=p.control?1.291f/(1-.277f*z):1.288f-.82f*z+.127f*z*z;
  }
  if(local==3)k=mix(p.control?1.036f:1.989f,k,.23f);
  float sx=a.x*k,sy=-.294f-.437f*a.z+a.y*k;
  return {p.w*.5f+sx*p.h*.469f,p.h*(.5f-.469f*sy),depth};
 }
 void gild(V o,V x,V y){
  for(float s:{-1.f,1.f}){
   p.line(o-s*x,o+s*y,.004f,gold);p.line(o-s*x,o-s*y,.004f,gold);
  }
  p.disk(o,x*.21f,y*.21f,gold,11);
 }
 void room(){
  p.clear(rgb(0xc98639));
  p.plane({0,.048f,-1.677f},X*2.1f,Y*1.44f,rgb(0xb67933),33,1,0,32);
  for(int j=-22;j<=22;j++){
   float x=.108f*j;
   for(int i=0;i<19;i++){
    float y=i*.116f-1.287f;
    V o={x,y,-1.628f};
    if((i+j)%2){
     V tint=rgb(0xcfa047);
     for(float x:{-1.f,1.f}){
      p.line(o+x*X*.043f,o+Y*.048f,.0024f,tint);
      p.line(o+x*X*.043f,o-Y*.048f,.0024f,tint);
     }
     p.disk(o,X*.012f,Y*.011f,tint,8);
    }
   }
  }
  // Azure domestic arch and a band of punched gold.
  for(float s:{-1.f,1.f}){
   V o={s*.827f,.088f,-1.551f};
   p.panel(o,X*.224f,Y*.965f,Z*.091f,pool,28);
   for(int j=0;j<4;j++){
    V a=o+X*(.10f*j-.15f)+Z*.104f;p.line(a-Y,a+Y,.007f,gold);
   }
   for(int j=0;j<17;j++)gild(o+Y*(j*.093f-.761f)+Z*.119f,X*.078f,Y*.041f);
  }
  p.plane({0,-.058f,0},X*.812f,Z*1.459f,wine,27,1,0,29);
  for(float x:{-1.f,1.f})p.plane({x*.791f,-.189f,0},Y*.176f,Z*1.411f,wine,46,1,0,22);
  p.plane({0,0,0},X*.812f,Z*1.401f,scarlet,464,1,0,29);
  for(float s:{-1.f,1.f}){
   float x=s*.684f;
   p.plane({x,.002f,0},X*.092f,Z*1.392f,wine,86,1,0,29);
   for(float d:{-1.f,1.f})p.stroke(42,[&](float u){return V(x+d*.088f,.004f,-1.395f+2.79f*u);},.0055f,gold);
   for(int j=0;j<19;j++)gild({x,.011f,-1.303f+j*.144f},X*.063f,Z*.054f);
   for(int j=0;j<14;j++){
    float z=-1.174f+j*.192f;
    V a={.519f*s,.009f,z};
    p.arc(a,a-X*.18f*s,a+Z*.192f-X*.131f*s,a+Z*.194f,.0094f,wine,.84f);
    p.disk(a,X*.019f,Z*.017f,gold,9);
   }
  }
  // Spoon, crumbs and bread on a small cobalt plate.
  V o={.499f,.037f,.477f};
  p.disk(o-Y*.023f,X*.226f,Z*.21f,wine);
  p.disk(o,X*.205f,Z*.198f,blue);
  p.rim(o,X*.2f,Z*.198f,.009f,gold);
  p.lump(o+Y*.079f,X*.182f,Y*.089f,Z*.123f,skin,34);
  for(int j=0;j<4;j++)p.arc(o+X*(.084f*j-.159f)+Z*.079f+Y*.103f,o+X*(.084f*j-.142f)+Y*.21f,o+X*(.084f*j-.116f)+Y*.18f,o+X*(.084f*j-.104f)-Z*.074f+Y*.113f,.012f,salt);
  for(int j=0;j<16;j++){
   V a=o+X*sn(337*j)*.197f+Z*(.182f+.263f*rnd(j*79))-Y*.019f;
   p.lump(a,X*.012f,Y*.009f,Z*.014f,gold,7,9);
  }
  V a={.282f,.023f,.761f};
  p.lump(a,X*.076f,Y*.021f,Z*.091f,salt);
  p.link(a,a+Z*.398f-X*.066f,.013f,.026f,.0f,gold);
 }
 void basin(){
  V o=soup;
  V shadow=V(o.x+.037f,.011f,o.z+.037f);
  p.disk(shadow,X*(.249f+.11f*hoist),Z*.173f,wine,42);
  p.disk(shadow-Y*.003f,X*.291f,Z*.215f,mix(wine,scarlet,.48f),42);
  p.link(o,o+Y*.036f,.126f,.13f,0,blue,47);
  auto bowl=[&](float a,float t){
   float r=.126f+.202f*sinf(t*1.31f);
   return o+V(r*cosf(a),.027f+.226f*t,r*sinf(a));
  };
  p.grid(96,32,[&](float u,float t)->Vert{
   float a=u*TAU;V dye=mix(blue,pool,.55f+.34f*cosf(a*3));
   if(t>.32f&&t<.72f)dye=mix(dye,blue,.48f);
   return {bowl(a,t),p.light(dye,{cosf(a),-.37f,sinf(a)})};
  });
  for(float t:{.11f,.258f,.718f,.789f,.918f,1.f})
   p.stroke(89,[&](float u){return bowl(TAU*u,t);},t==1?.014f:.006f,t==.789f?salt:gold,1,.00026f);
  for(int j=0;j<16;j++){
   float a=j*TAU/16;
   p.stroke(32,[&](float u){return bowl(a+.156f*sinf(TAU*u),.498f+.171f*cosf(TAU*u));},.0052f,gold,1,.00069f);
   V v=bowl(a,.49f),dir=unit(v-o-Y*.13f);p.lump(v+dir*.009f,Y*.024f,X*.014f,Z*.019f,salt,867+j,9);
  }
  V centre=o+Y*.244f;
  float wave=.016f*(pulse(49,11,f)+pulse(96,16,f))*sinf(.68f*f);
  auto broth=[&](float t,float a){return centre+V(t*.318f*cosf(a),wave*t*sinf(a),t*.318f*sinf(a));};
  p.grid(75,8,[&](float u,float v)->Vert{
   return {broth(v,TAU*u),mix(gold,rgb(0xef7c1a),.22f+.66f*sq(v))};
  });
  p.stroke(120,[&](float t){return broth(.811f*t,2.82f*TAU*t+f*.013f)+Y*.008f;},.008f,salt);
  for(int j=0;j<3;j++){
   float a=TAU*j/3+.05f*f;
   V v=broth(.191f,a)+Y*.017f;
   p.lump(v,V(.051f*cosf(a),0,.051f*sinf(a)),Y*.009f,V(-.028f*sinf(a),0,.028f*cosf(a)),green);
  }
  for(int j=0;j<14;j++){
   V v=broth(.26f+.596f*rnd(j*75),TAU*rnd(j*219))+Y*.012f;
   p.lump(v,.013f*X,.009f*Y,.013f*Z,j%3?red():green,235+j,9);
  }
 }
 V red(){return scarlet;}
 void adult(float s){
  float gap=.094f*(1-close),height=.121f*hoist;
  V palm={.134f+s*(.368f+gap),.129f+height,-.849f-.082f*(1-close)};
  V wrist=palm+V(.063f*s,.133f,-.232f);
  V sleeve={s*.568f+.089f,.623f,-1.31f};
  p.link(sleeve,wrist,.226f,.127f,.036f,green,23);
  V arm=unit(wrist-sleeve),x=unit(cross(arm,Y)),y=cross(arm,x);
  for(int i=0;i<6;i++){
   float u=.506f+i*.092f;
   p.rim(mix(sleeve,wrist,u),x*(.222f-.0151f*i),y*(.222f-.0151f*i),.006f,gold);
  }
  p.link(wrist,palm,.087f,.104f,-.007f,skin);
  p.lump(palm,X*.104f,Y*.112f,Z*.168f,skin,81);
  for(int j=0;j<4;j++){
   float y=.063f-.042f*j;
   V a=palm+V(-s*.019f,y,.061f);
   V b=a+V(-s*(.029f+.018f*j),.007f,.114f);
   V c=b+V(-s*(.081f+.01f*j),.008f,.077f-.009f*j);
   V d=c+V(-s*.044f,-.006f,.018f);
   p.stem([&](float u){return bez(a,b,c,d,u);},.034f,.024f,.004f,light,11,10);
   p.lump(d,X*.031f,Y*.023f,Z*.028f,light,17,12);
   p.lump(mix(c,d,.59f)+Z*.027f,X*.022f,Y*.011f,Z*.004f,salt,419,10);
   p.arc(b+Z*.016f,b+Y*.023f+Z*.029f,c+Y*.021f+Z*.031f,d+Y*.011f+Z*.03f,.0034f,shade);
   if(j==2){
    V a=bez(palm,b,c,d,.71f);
    p.rim(a,Z*.036f,Y*.034f,.009f,gold);
    p.lump(a+Z*.041f,X*.017f,Y*.019f,Z*.012f,plum,19,11);
   }
  }
  V a=palm+V(-.002f*s,.048f,.027f),b=palm+V(-.078f*s,.167f,.062f);
  p.stem([&](float u){return tubeArc(a,palm+V(-s*.038f,.164f,.018f),b,u);},.061f,.039f,.004f,skin);
  p.lump(b,X*.039f,Y*.041f,Z*.04f,light);
  p.lump(b+Y*.031f+Z*.022f,X*.024f,Y*.011f,Z*.012f,salt);
 }
 void child(){
  float lean=pulse(49,16,f),blink=pulse(26,3,f)+pulse(75,5,f),squint=pulse(44,14,f);
  Pose C=Pose{{-1.12f+.121f*lean,.411f,.509f-.068f*lean}}.turn(Y,.52f-.34f*refuse).turn(Z,-.086f*lean);
  V chair={-1.297f,.264f,.268f};
  p.lump(chair,X*.361f,Y*.791f,Z*.124f,wine,81,20);
  p.rim(chair+Z*.134f,X*.284f,Y*.691f,.018f,gold);
  for(float s:{-1.f,1.f}){
   V o=chair+X*.247f*s;
   p.link(o-Y*.921f,o+Y*.717f,.041f,.046f,0,wine);
   p.lump(o+Y*.717f,X*.056f,Y*.071f,Z*.048f,gold);
  }
  p.lump(C.o,C.x*.338f,C.y*.437f,C.z*.246f,blue);
  for(int i=0;i<3;i++){
   V b=C(0,.138f-i*.069f,.237f);
   p.lump(b,C.x*.016f,C.y*.019f,C.z*.014f,gold,31,9);
  }
  for(int i=0;i<32;i++){
   float t=i*TAU/32;
   V o=C(.269f*cosf(t),-.229f,.213f*sinf(t));
   p.disk(o,X*.013f,Y*.029f,gold,9);
  }
  p.link(C(0,.13f,0),C(0,.396f,0),.091f,.127f,.01f,skin);
  for(int j=0;j<15;j++){
   float a=TAU*j/15;
   p.lump(C(.206f*sinf(a),.249f,.208f*cosf(a)),C.x*.081f,C.y*.049f,C.z*.058f,salt,42+j,13);
  }
  Pose H=C.translate({0,.521f,.067f}).turn(Y,.173f-.586f*refuse).turn(X,.136f-.276f*refuse).turn(Z,.093f*refuse);
  p.lump(H.o,H.x*.326f,H.y*.346f,H.z*.303f,light,84,29);
  p.lump(H(0,.142f,-.144f),H.x*.362f,H.y*.332f,H.z*.267f,hair);
  for(int j=0;j<18;j++){
   float a=j*TAU/18,x=.289f*cosf(a),t=.133f+.143f*sinf(a);
   V v=H(x,t,.126f*sinf(a));
   p.lump(v,H.x*.108f,H.y*.147f,H.z*.091f,hair,237+j,14);
   p.arc(v+H.x*.077f+H.z*.069f,v+H.y*.121f+H.z*.093f,v-H.x*.079f+H.z*.095f,v-H.y*.071f+H.z*.094f,.011f,wine,.978f);
  }
  for(float s:{-1.f,1.f}){
   V ear=H(.284f*s,-.041f,.087f);
   p.lump(ear,H.x*.066f,H.y*.089f,H.z*.039f,skin);
   V cheek=H(.174f*s,-.092f,.227f);
   p.lump(cheek,H.x*.076f,H.y*.048f,H.z*.021f,rgb(0xe26641));
   Pose E=H.translate({s*.126f,.043f,.274f}).turn(Y,s*.298f);
   float h=(.064f-.033f*squint)*(1-.92f*blink);
   p.lump(E.o,E.x*.082f,E.y*h,E.z*.023f,salt,66,16);
   V iris=E(.023f-.047f*refuse,-.011f+.019f*refuse,.019f);
   p.egg(iris,E.x*.04f,E.y*min(h,.047f),E.z*.014f,hair);
   p.egg(iris-E.x*.009f+E.y*.014f+E.z*.014f,E.x*.01f,E.y*.011f,E.z*.005f,salt);
   p.arc(E(-.091f,0,.012f),E(-.032f,h*1.34f,.047f),E(.041f,h*1.31f,.035f),E(.082f,0,.013f),.011f,hair,.75f);
   p.arc(E(-.081f*s,.086f,.024f),E(-.027f*s,.107f,.032f),E(.048f*s,.141f+.034f*refuse,.018f),E(.094f*s,.106f,.004f),.015f,hair,.84f);
  }
  p.lump(H(0,-.039f,.312f),H.x*.038f,H.y*.044f,H.z*.045f,skin);
  p.arc(H(-.113f,-.194f,.226f),H(-.066f,-.119f,.301f),H(.076f,-.136f,.302f),H(.118f,-.19f,.236f),.013f,plum,.38f);
  for(float s:{-1.f,1.f}){
   V shoulder=C(.246f*s,.117f,.043f);
   V contact=soup+V(-.269f,.164f,.129f);
   V palm=s<0?C(.179f,-.03f,.267f):mix(C(-.081f,-.061f,.312f),contact,ease(2,19,f)*(1-ease(49,68,f)));
   V elbow=solve(shoulder,palm,.358f,.397f,Y*(-1)+s*C.x);
   p.link(shoulder,elbow,.143f,.097f,.033f,blue);
   p.link(elbow,palm,.098f,.071f,.014f,pool);
   p.lump(elbow,X*.107f,Y*.109f,Z*.11f,blue);
   p.link(mix(elbow,palm,.72f),mix(elbow,palm,.84f),.096f,.087f,.002f,salt);
   p.lump(palm,X*.069f,Y*.076f,Z*.091f,light);
   for(int i=0;i<4;i++){
    V q=palm+Y*(.053f-.032f*i)+Z*.027f;
    p.arc(q-X*.038f,q+Y*.012f+Z*.029f,q+X*.055f+Z*.042f,q+X*.084f+Z*.022f,.018f,skin,.172f);
   }
  }
 }
 void shoot(){
  roll=ease(23,96,f);
  close=ease(81,103,f);hoist=ease(103,136,f);refuse=ease(53,81,f);
  soup=V(-.19f+.324f*roll,.015f+.121f*hoist,.694f-1.421f*roll);
  p.camera({0,1.71f,4.31f},{0,.27f,0},30);
  p.alternate=[&](V x){return reverse(x);};
  room();local=1;child();local=3;adult(1);adult(-1);local=2;basin();
  p.varnish(.032f);p.print(.051f,.093f,.004f);
 }
};
