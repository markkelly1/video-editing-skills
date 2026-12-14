namespace C{
const V honey=rgb(0xe38943),rust=rgb(0x693725),ivory=rgb(0xffda93),white=rgb(0xfbeaCA),ink=rgb(0x231624),red=rgb(0xd61e27),wine=rgb(0x90182b),brass=rgb(0xebad40),turq=rgb(0x116976),aqua=rgb(0x60ceba);
float punch(float f){return cue(f,{{23,0},{29,-.23f},{37,1},{40,.93f},{49,0}});}
float reply(float f){return cue(f,{{64,0},{72,.07f},{78,.035f},{85,.855f},{88,1},{94,.976f},{109,.51f},{120,.57f},{143,.245f}});}
struct Panel{
 Stage&d;float f,bulge;
 V place(float a,float y,float e){return {.989f+.816f*a-e,y,a};}
 float distance(float a,float y){
    float near=abs(frac((a+.70f)/1.4f)-.5f)*1.4f;
    float far=abs(frac((y+.53f)/1.06f)-.5f)*1.06f;
    float r=sqrtf(sq(near/1.42f)+sq(far));
    return min({.70f-near,.53f-far,abs(r-.375f)*.79f});
 }
 V cushion(float a,float y){
   float near=abs(frac((a+.70f)/1.4f)-.5f)*1.4f;
   float far=abs(frac((y+.53f)/1.06f)-.5f)*1.06f;
   float radius=sqrtf(sq(near/1.42f)+sq(far));
   float dist=distance(a,y);
   float pinch=control?0:.154f*bell(dist/.067f)+.15f*bell(radius/.16f);
   float phase=s(39,73,f),px=.192f+.521f*sn(phase*pi*1.84f),py=1.096f+.972f*phase-.205f*sn(2*pi*phase);
   float jab=max(0.f,punch(f))*.21f*bell((a-.17f)/.243f)*bell((y-1.156f)/.233f);
   float travel=pulse(35,43,68,79,f)*.291f*bell((a-px)/.212f)*bell((y-py)/.235f);
   return place(a,y,.241f-pinch-jab+travel-.06f*bulge*bell((y-1.49f)/.77f)*bell(a/.44f));
 }
 void wall(){
  d.grid(QUILT,242,212,[&](float u,float v){
    float a=u*5.75f-3.05f,y=4.1f*v-.21f,dist=distance(a,y);
    float near=abs(frac((a+.70f)/1.4f)-.5f)*1.4f;
    float far=abs(frac((y+.53f)/1.06f)-.5f)*1.06f;
    float r=sqrtf(sq(near/1.42f)+sq(far));
    V c=mix(turq,aqua,.16f+.45f*s(.396f,.355f,r));
    return Vertex{cushion(a,y),c,{a,y,bell(dist/.058f)}};
  });
  for(int i=-2;i<=2;i++)for(int j=0;j<4;j++){
    float x=i*1.4f,y=1.06f*j;
    V p=cushion(x,y);
    d.ell(METAL,p+V{-.016f,0,.01f},{.088f,.089f,.047f},brass,ry(-.83f),16);
    d.ell(CLOTH,p+V{-.047f,0,.04f},{.065f,.065f,.037f},wine,ry(-.83f),12);
    if(control)continue;
    for(int k=0;k<34;k++){
     auto pt=[&](float t){return cushion(x+.5325f*cs(t),y+.375f*sn(t))-X*.062f;};
     d.bar(THREAD,pt(k*tau/34),pt((k+.59f)*tau/34),.008f,ivory,5);
    }
  }
 }
 // The forearm and fist are padded channels. In the control, stitch valleys are filled to the same smooth outer volume.
 void glove(){
   float show=s(56,83,f),r=.068f+.475f*show;
   if(show<.01f)return;
   V centre{.945f-bulge*.96f,1.60f+.127f*sn(f*.147f),.014f};
   Prop g{d,centre,rz(.082f*sn(.14f*f))};
   auto size=[&](float u){
    return cue(u,{{0,.001f},{.046f,.54f},{.16f,.872f},{.32f,1.f},{.48f,.986f},{.63f,.78f},{.72f,.67f},{.89f,.663f},{1,.81f}});};
   auto sew=[&](float u,float a){
     float jac=.59f*bell(u,.635f,.021f)+.41f*bell(u,.708f,.019f)+.6f*bell(u,.851f,.026f);
     jac+=.74f*bell(sn(4*a+.37f)/.238f)*s(.60f,.20f,u);
     jac+=.56f*bell(sn(2*a)/.11f);
     return min(1.f,jac);
   };
   float L=1.48f+bulge*.59f;
   auto surface=[&](float u,float a,float pad=0){
      float rad=r*size(u)*(1-(control?0.f:.19f*sew(u,a)))+pad;
      V p{u*L-.463f*show+.18f*bell(f,85,3.8f)*s(.43f,0,u),rad*cs(a),rad*.868f*sn(a)};
      return g(p);};
   d.grid(QUILT,152,104,[&](float u,float v){
      float a=v*tau;
      return Vertex{surface(u,a),u<.636f?red:u<.717f?white:u<.87f?wine:red,{u*L,a*r,sew(u,a)}};
   },false,true);
   if(!control){
     for(int j=0;j<4;j++)for(int k=0;k<26;k++){
      float a=tau*j/4;
      d.bar(THREAD,surface(k/26.f,a,.046f),surface((k+.61f)/26.f,a,.046f),.011f,ivory,6);}
     for(float u:{.646f,.852f})d.tube(THREAD,108,7,[&](float v){return surface(u,v*tau,.041f);},white,.014f);
   }
   g.egg(CLOTH,{r*.12f,-.53f*r,r*.561f},{r*.633f,r*.421f,r*.356f},wine,rz(.37f),36,.021f);
   if(!control)g.pipe(THREAD,[&](float u){return V{.12f*r+.568f*r*sn(tau*u),-.53f*r+.37f*r*cs(tau*u)+.21f*r*sn(tau*u),.74f*r};},.012f,ivory,48,6);
 }
};
void head(Prop h,float f){
 float surprise=s(72,84,f),shut=bell(f,38,2)+pulse(81,84,96,102,f)+bell(f,110,2)+bell(f,137,2),eyes=max(.027f,1-shut);
 h.egg(CLOTH,{0,0,0},{.386f,.366f,.329f},honey,{},38,.031f);
 h.egg(CLOTH,{0,.019f,.232f},{.131f,.29f,.109f},white);
 for(float k:{-1.f,1.f}){
   Prop e=h.sub({k*.296f,.132f,-.091f},rz(k*(.95f+.47f*bell(f,90,8)-.41f*bell(f,111,6))));
   e.egg(CLOTH,{0,-.122f,0},{.124f,.24f,.112f},rust,{},24,.052f);
   h.egg(CLOTH,{k*.152f,.042f,.258f},{.164f,.171f,.079f},rust,ry(k*.33f));
   Prop g=h.sub({k*.146f,.055f,.294f},ry(.11f+.35f*k));
   g.egg(GLAZE,{0,0,.026f},{.1f,.102f*eyes,.067f},white);
   g.egg(EYE,{.026f-.032f*surprise,.017f*surprise,.063f},{.065f,.079f*eyes,.047f},ink);
   g.egg(BRIGHT,{0,.038f*eyes,.107f},{.013f,.014f*eyes,.011f},white);
   g.egg(CLOTH,{-.006f,.105f+.052f*surprise,.051f},{.124f,.025f,.029f},ink,rz(k*(.41f-.59f*surprise)));
   if(eyes<.37f)g.pipe(THREAD,[&](float u){return V{(u-.5f)*.203f,.008f*sn(pi*u),.115f};},.017f,ink);
   h.egg(CLOTH,{k*.107f,-.103f,.337f},{.154f,.131f,.126f},ivory,{},22,.025f);
   for(int j=0;j<3;j++)h.egg(MATTE,{k*(.131f+.049f*sn(tau*j/3)),-.114f+.038f*cs(tau*j/3),.455f},{.01f,.01f,.009f},rust,{},8);
 }
 h.egg(CLOTH,{0,-.204f,.306f},{.154f,.067f+.041f*surprise,.087f},ink);
 h.egg(SILK,{0,-.241f,.359f},{.076f,.031f+.033f*surprise,.049f},red);
 h.egg(GLAZE,{0,-.032f,.42f},{.104f,.071f,.089f},ink,{},22);
 for(float k:{-1.f,1.f})h.egg(MATTE,{k*.056f,-.043f,.493f},{.026f,.014f,.013f},rgb(0x090611));
 h.egg(CLOTH,{0,.258f,-.023f},{.339f,.154f,.331f},red,{},34);
 h.ring(CLOTH,{0,.227f,-.013f},rx(pi*.5f),.304f,.046f,white);
 h.egg(METAL,{0,.293f,.298f},{.059f,.061f,.022f},brass);
}
// The padding collapses under the arriving hips. Both use the same height.
float squeeze(float f){
 return cue(f,{{0,0},{106,0},{111,1},{117,.381f},{123,.714f},{129,.557f},{143,.622f}});
}
void boxer(Stage& d,float f){
 float hit=punch(f),knock=s(81,103,f),seat=s(96,114,f),aftermath=s(112,133,f);
 float air=pulse(83,96,96,106,f),bounce=.028f*sn(f*.37f)*(1-knock);
 float loaded=squeeze(f),sink=bell(f,111,4);
 float centreY=mix(.73f,.786f,knock)+.421f*air-.148f*loaded+bounce+.04f*hit;
 V butt{-.505f+.239f*hit-knock*1.067f,centreY,.021f*knock};
 float roll=-.091f-.21f*hit+.57f*bell(f,95,9)-.187f*seat-.241f*sink+.18f*bell(f,118,4);
 Prop chest{d,butt,rz(roll)*ry(.94f-.238f*knock+.128f*seat)};
 chest.egg(CLOTH,{0,.204f,0},{.299f,.368f,.215f},white,{},32);
 chest.egg(CLOTH,{0,.008f,0},{.29f,.238f,.236f},turq,{},26);
 chest.egg(SILK,{0,.102f,0},{.309f,.09f,.235f},red);
 chest.box(METAL,{0,.105f,.236f},{.079f,.069f,.021f},brass,.36f,14);
 for(float k:{-1.f,1.f}){
   V foot{-.469f-.234f*k+.027f*hit,.102f,-k*.198f};
   float kick=s(83,96,f),plant=s(102,112,f);
   V toe=butt+V{.594f+.084f*k,-.261f+.066f*k,.309f-.144f*k};
   foot=mix(foot,toe,kick);
   V rest{-1.572f+.313f+.105f*k,.098f,.277f-.161f*k};
   foot=mix(foot,rest,plant);
   V hip=chest.at(k*.135f,0,0),knee=lk(hip,foot,.431f,.387f,chest.R.z+Y*(.71f*kick)+Z*(.591f*plant));
   Prop boot{d,foot,ry(.916f-.194f*seat)*rx(-.936f*kick*(1-plant))};
   boot.box(CLOTH,{0,0,.048f},{.106f,.095f,.185f},wine,.55f);
   boot.box(MATTE,{0,-.071f,.048f},{.11f,.025f,.199f},ink,.4f);
   for(int j=0;j<3;j++)boot.rod(THREAD,{-.071f,.087f,.051f*j},{.071f,.087f,.051f*j},.009f,white);
   Prop line{d};
   line.limb(CLOTH,hip,knee,.153f,.11f,turq);
   line.limb(CLOTH,knee,foot,.092f,.071f,honey);
   d.ell(CLOTH,knee,{.11f,.097f,.106f},honey);
   line.limb(THREAD,foot,mix(foot,knee,.58f),.113f,.098f,white);
   V shoulder=chest.at(k*.245f,.401f,0);
   float lead=k<0?hit:0;
   V wrist=chest.at(k*.361f,.486f+.077f*sn(.25f*f+k),.339f);
   wrist=mix(wrist,{.981f,1.14f,.179f},max(0.f,lead));
   wrist=mix(wrist,butt+V{k*.438f+.101f,.517f+.223f*air,.264f},s(82,94,f));
   wrist=mix(wrist,butt+V{k*.312f+.178f,.157f+.046f*sn(.21f*f+k),.259f},seat);
   V elbow=lk(shoulder,wrist,.383f,.362f,-Y+chest.R.x*k*.55f);
   line.limb(CLOTH,shoulder,elbow,.091f,.081f,honey);
   d.ell(CLOTH,elbow,{.088f,.086f,.091f},honey);
   line.limb(CLOTH,elbow,wrist,.081f,.075f,honey);
   V dir=norm(wrist-elbow);
   line.limb(CLOTH,wrist-dir*.213f,wrist-dir*.061f,.122f,.143f,red);
   d.ring(THREAD,wrist-.121f*dir,orient(dir),.127f,.023f,white);
   Prop glove{d,wrist,orient(dir)};
   glove.egg(GLAZE,{0,0,.011f},{.178f,.187f,.184f},red,{},28,.031f);
   glove.egg(SILK,{-k*.117f,-.076f,-.027f},{.078f,.115f,.108f},wine);
   glove.pipe(THREAD,[&](float t){return V{.163f*sn(pi*t),.173f*cs(pi*t),.072f};},.006f,ivory);
 }
 head(chest.sub({0,.781f,.048f},ry(-.18f+.143f*sn(f*.119f)-.25f*seat+.16f*aftermath)*rx(.085f-.24f*bell(f,84,8)+.305f*bell(f,111,6))*rz(.236f*seat*sn(f*.234f))),f);
}
void set(Stage& d){
 d.grid(CLOTH,16,18,[&](float u,float v){V p{12*u-6,0,v*9-5};return Vertex{p,rgb(0xd8ac76),p};});
 for(int i=-4;i<6;i++)d.bar(THREAD,{i*1.f,0,-5},{i*1.f,0,5},.009f,white,6);
 Prop w{d};
 for(int j=0;j<3;j++){
  float y=.39f+.407f*j;
  V c=j==0?turq:j==1?white:red;
  d.bar(CLOTH,{-4,y,-1.29f},{1,y,-1.29f},.042f,c);
  d.bar(CLOTH,{-2.79f,y,-1.29f},{-2.79f,y,1.4f},.046f,c);
 }
 w.box(CLOTH,{-2.79f,.83f,-1.29f},{.106f,.83f,.11f},wine,.46f,18);
 float load=squeeze(d.frame),r=.326f+.069f*load;
 V p{-1.669f,.450f-.078f*load,-.063f};
 d.ell(SILK,p,{r*.865f,.107f-.070f*load,r*.865f},wine,{},36);
 d.ring(METAL,p-Y*.034f,rx(pi/2),r*.813f,.018f,brass,45);
 for(int j=0;j<4;j++){
   V dir{cs(tau*j/4),0,sn(tau*j/4)};
   V legTop=V{-1.669f,.297f,-.063f}+dir*.209f;
   d.bar(WOOD,legTop,legTop+dir*.078f-Y*.294f,.047f,rust,12,.035f);
   d.bar(METAL,legTop-Y*.067f,p+dir*.209f,.031f,brass,12);
 }
 d.ring(WOOD,{-1.669f,.265f,-.063f},rx(pi/2),.217f,.024f,rust,36);
 tile(d,MATTE,{-9,-2,-4},{9,-2,-4},{9,8,-4},{-9,8,-4},rgb(0x481634));
 for(int j=-12;j<=12;j++){
   float a=j*.612f;
   d.bar(METAL,{a,.0f,-3.86f},{a,4,-3.86f},.031f,brass);
   d.ell(LAMP,{a,2.64f+.362f*sn(3.1f*a),-3.77f},{.113f,.113f,.113f},rgb(0xffb547)*1.33f,{},12);
 }
}
void shoot(Stage&d){
 float f=d.frame,impact=bell(f,86,3),knock=s(85,105,f);
 V target{-.097f+.14f*bell(f,40,17)-.42f*knock,1.096f+.149f*bell(f,95,10),0};
 d.view(target+V{-1.731f+1.6f*s(4,143,f)-.491f*knock,.74f+.12f*knock,6.9f},target,4.394f+.692f*knock-.216f*bell(f,74,17),target,22,.018f+.021f*sn(f*1.66f)*impact);
 d.keep=.78f;d.sun({-.76f,1.f,.61f},target,6.37f);d.edge={.59f,.338f,.21f};d.ambient=.34f;d.fill=.164f;
 d.sky=rgb(0xc9d9ec);d.ground=rgb(0xd38966);d.fogColour=rgb(0x420f25);d.fogEnd=6.5f;d.bloom=.11f;d.grain=1.51f;
 set(d);Panel panel{d,f,reply(f)};panel.wall();panel.glove();boxer(d,f);
}
}
