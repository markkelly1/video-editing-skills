namespace C{
const V leaf=rgb(0x6cae24),sour=rgb(0x939e26),mint=rgb(0xc5de5b),dark=rgb(0x173c29),maw=rgb(0x471529),rose=rgb(0xf15557),wine=rgb(0x9f0c30),red=rgb(0xd4162d),egg=rgb(0xffe3ac),ivory=rgb(0xfff5db),gold=rgb(0xeaad42),ink=rgb(0x1b1626),blue=rgb(0x174271),hair=rgb(0x903823),skin=rgb(0xf2a971);
struct Act{
 Stage&d;float f,reach,gape,tug,pull,rise,surprise;
 V hook;M yaw;Prop h;
 Act(Stage&d):d(d),f(d.frame),h{d}{
  reach=cue(f,{{0,.11f},{14,.25f},{28,0},{43,1}});
  gape=cue(f,{{0,.17f},{11,.34f},{21,.09f},{35,1},{40,.974f},{46,0}});
  tug=bell(f,59,7)-.42f*bell(f,68,5);
  pull=s(67,96,f)+.086f*bell(f,99,4)-.056f*bell(f,109,4);
  rise=s(82,104,f)+.142f*bell(f,110,4)-.061f*bell(f,120,7);
  surprise=bell(f,79,9)+.6f*bell(f,114,10);
  hook={.586f-.193f*tug+.149f*pull+.062f*sn(f*.139f),1.05f+.91f*pull+.036f*cs(f*.214f),.337f};
  yaw=ry(1.017f+.041f*sn(f*.054f)-.48f*pull)*rz(.056f*sn(f*.319f)-.137f*pull);
  h.o=hook-yaw*V{0,0,.851f}-.612f*(1-reach)*X+Y*(1-reach)*.072f*sn(f*.164f);h.R=yaw;
 }
 V cloth(float u,float v){
   float fan=.209f+.791f*s(.0f,.63f,v);
   float r=sn(26*u+1.8f*v),l=.09f*cs(v*5+f*.113f);
   return hook+V{(1.277f*sq(v)+u*3.25f*fan)+.147f*v*l,4.81f*v-.205f*sn(5*u)*fan+.451f*u*fan,-.322f*v+.153f*r*fan-.393f*u*fan};
 }
 void curtain(){
  d.grid(SILK,120,74,[&](float u,float v){
    V p=cloth(u,v);
    return Vertex{p,mix(red,wine,.45f+.416f*cs(u*26)),{u*3.25f,4.81f*v,0}};
  });
  for(float a:{.001f,.038f})d.tube(THREAD,60,7,[&](float t){return cloth(a,t)+Z*.008f;},gold,a>.01f?.011f:.027f);
  d.tube(METAL,80,8,[&](float u){return cloth(u,.004f);},gold,.033f);
  for(int j=1;j<=40;j++){
    float u=j/40.f;V p=cloth(u,.005f);
    V q=p+V{.091f*sn(f*.196f+u*3)*(.2f+surprise),-.114f-.082f*cs(21*u),.026f};
    d.bar(THREAD,p,q,.012f,gold,6);
    d.ell(METAL,q,{.018f,.022f,.018f},gold,{},9);
  }
 }
 void jaw(float k){
   Prop pad=h.sub({},rx(-k*(.45f*gape+.008f)));
   float reach=.883f-.048f*gape;
   auto skin=[&](float u,float v){
     float a=tau*u,lip=s(0,.86f,v);
     float z=reach*v,w=.431f-.124f*v+.029f*cs(7*v);
     float p=sqrtf(max(.0001f,1-sq(v)));
     float pleat=control?0.f:sn(25*v+2*cs(a))*(1-v)*(.015f+.016f*gape);
     float seam=control?0.f:bell((abs(sn(a))-.976f)/.061f);
     float r=(k>0?.249f:.146f)*p+.019f*lip;
     return V{sn(a)*p*(w+pleat)*(1-.084f*seam),k*(.011f+r*(1+.984f*cs(a))+.041f*(1-lip))+pleat*cs(a),z};
   };
   d.grid(QUILT,64,47,[&](float u,float v){
     V p=skin(u,v);
     V col=cs(tau*u)<-.58f?maw:k<0?mint:leaf;
     return Vertex{pad(p),col,{u*2.87f,v,control?0.f:bell((abs(sn(tau*u))-.976f)/.061f)}};
   },true);
   // Keep the same thread, ear piping and seams in the comparison.
   auto rim=[&](float t){
    float a=pi*(t-.5f);
    return V{sn(a)*(.406f-.098f*cs(a)),k*(.041f+.028f*abs(sn(a))),reach*cs(a)};
   };
   pad.pipe(CLOTH,rim,.043f,k<0?mint:sour,44,8);
   for(int j=0;j<22;j++){
      float t=(j+.3f)/22;V a=rim(t),b=rim(t+.026f);
      a.y+=k*.041f;b.y+=k*.026f;
      pad.rod(THREAD,a,b,.009f,dark,6);
   }
   if(k<0){
     pad.egg(SILK,{0,-.031f,.452f},{.203f,.046f,.245f},rose);
     for(float j:{-1.f,1.f})
        pad.shape(CAST,V{j*.27f,-.064f,.535f},V{j*.305f,.154f,.539f},[&](float t){
          return Vertex{Z*.038f*sn(pi*t),ivory,gray(.071f*(1-.97f*t))};
        },Z,12,13);
   }else{
      pad.egg(CLOTH,{0,.231f,.593f},{.266f,.13f,.191f},leaf,{},22,.016f);
      for(float j:{-1.f,1.f})pad.egg(CLOTH,{j*.137f,.291f,.701f},{.037f,.031f,.04f},dark);
   }
 }
 void ogre(){
   h.egg(FIBRE,{0,.111f,-.025f},{.478f,.447f,.401f},leaf,{},42,.028f);
   jaw(-1);jaw(1);
   d.grid(CLOTH,28,14,[&](float u,float v){
     float dx=(u-.5f)*.604f;
     float dz=.417f+.108f*sq(dx/.302f)+.042f*cs(v*tau);
     V p{dx,(.5f-v)*(.198f+.576f*gape)+.042f,dz};
     return Vertex{h(p),maw*(.71f+.38f*sq(dx/.302f)),p};
   });
   for(float k:{-1.f,1.f}){
     // Accordion gusset closes the cheek from lip to jaw joint.
     auto cheek=[&](float u,float v){
       float z=.036f+.442f*u,phase=tau*(3.5f*v+.11f*sn(4*u));
       float amp=(control?0.f:.051f)*(1-.54f*gape);
       float w=.451f-.111f*u+amp*sn(phase)*sn(pi*u)-.032f*u*u; z-=.082f*sn(pi*v)*u;
       return V{k*w,(.5f-v)*(.268f+.583f*gape*u)+.011f,z};
     };
     d.grid(QUILT,30,32,[&](float u,float v){
       V q=cheek(u,v);
       return Vertex{h(q),leaf,{u,v,control?0:.84f*bell(cs(3.5f*tau*v)/.416f)}};
     });
     {
       h.pipe(THREAD,[&](float v){return cheek(.746f,v);},.011f,dark,28,6);
       for(int j=0;j<8;j++)h.rod(THREAD,cheek(.721f,j*.125f)+X*k*.026f,cheek(.818f,j*.125f+.056f)+X*k*.026f,.008f,egg,6);
     }
     Prop e=h.sub({k*.189f,.437f+.067f*gape,.209f},ry(k*.32f));
     float blink=bell(f,44,2.583f)+bell(f,122,1.86f),open=1-.957f*blink;
     e.egg(FIBRE,{0,0,-.036f},{.215f,.215f,.184f},dark);
     e.egg(CLOTH,{0,.022f,.01f},{.194f,.195f*open,.173f},ivory);
     V aim{-.041f*k-.068f*pull,.011f+.053f*surprise,.163f};
     e.egg(EYE,aim,{.079f,.093f*open,.049f},ink);
     e.egg(BRIGHT,aim+V{-.021f,.031f*open,.043f},{.019f,.019f*open,.012f},ivory);
     e.egg(FIBRE,{0,.184f+.067f*surprise,.011f},{.197f,.051f,.107f},dark,rz(k*(.329f-.261f*pull)),26,.093f);
     Prop ear=h.sub({k*.37f,.253f,-.066f},rz(k*(.084f*sn(.23f*f)+.18f*surprise)));
     ear.shape(CLOTH,{0,0,0},{k*.382f,.219f,-.133f},[&](float t){
       return Vertex{Y*(-.079f*sn(pi*t)),leaf,{.183f*(1-t*.956f),.082f*(1-t*.949f),0}};
     },Z,17,16);
     ear.egg(SILK,{k*.096f,.041f,.079f},{.164f,.078f,.031f},rose,rz(.426f*k));
     ear.pipe(THREAD,[&](float t){return V{k*.373f*t,.207f*t-.08f*sn(pi*t),.076f-.2f*t};},.011f,cream(),14,6);
   }
   for(int j=0;j<7;j++)h.egg(FIBRE,{-.282f+.093f*j,.514f+.067f*sn(j*1.481f),-.137f},{.076f,.173f,.103f},dark,rx(-.57f)*rz(.083f*(3-j)),15,.096f);
 }
 V cream(){return egg;}
 V wrist(){
   return h.o+V{-.192f-.057f*tug,-.742f-.093f*pull,-.154f};
 }
 void glove(){
   V p=wrist(),q=h.o+V{0,.051f,-.044f};
   auto sew=[&](float u,float v){
      float a=u*tau,s=.346f+.051f*cs(pi*v)+.078f*bell(v,.841f,.092f);
      float wave=17.81f*v+4.16f*sn(a)+.117f*f;
      float fold=control?0:(.043f-.024f*pull)*sn(1.419f*wave)*(.62f+.36f*sn(a*3));
      float dart=control?0:bell(sn(3*a+.93f*v)*7);
      float radius=s+fold-.051f*dart;
      V centre=bez(p,p+V{.19f+.061f*tug,.451f,.181f},q,v);
      return centre+V{sn(a)*radius,-.079f*sn(a*2+v)+fold*.73f,cs(a)*radius};
   };
   d.grid(QUILT,108,79,[&](float u,float v){
    V pos=sew(u,v);float a=tau*u;
    return Vertex{pos,cs(3*a+.93f*v)>.0f?blue:rgb(0x277690),{u*2,v,control?0.f:bell(sn(3*a+.93f*v)*9)}};
   },true);
   for(int j=0;j<6;j++)for(int a=0;a<13;a++){
      auto pt=[&](float v){float u=(j*pi-.93f*v)/3;return sew(u/tau,v)+V{sn(u),0,cosf(u)}*(control ? .007f : .048f);};
      d.bar(THREAD,pt(a/13.f),pt((a+.6f)/13),.013f,egg,6);
   }
   d.tube(SILK,91,11,[&](float t){return sew(t,.037f);},gold,.048f);
   d.tube(CLOTH,91,11,[&](float t){return sew(t,.091f);},rose,.037f);
   for(float k:{-1.f,1.f}){
      V root=mix(p,q,.472f)+k*X*.272f;
      V end=root+V{k*(.469f+.069f*sn(f*.094f+k)),-.23f+.296f*sn(.123f*f+k)-.192f*pull,.127f};
      V elbow=lk(root,end,.358f,.303f,-Y+Z*.217f);
      Prop w{d};w.limb(CLOTH,root,elbow,.163f,.123f,blue);w.limb(CLOTH,elbow,end,.133f,.092f,blue);
      d.ell(CLOTH,elbow,{.112f,.118f,.113f},blue);d.ring(SILK,end,orient(end-elbow),.094f,.027f,gold);
      V palm=end+norm(end-elbow)*.103f;
      d.ell(CLOTH,palm,{.118f,.136f,.098f},leaf,rz(-.33f*k),22);
      d.ell(CLOTH,palm+Z*.079f,{.067f,.089f,.062f},mint);
   }
 }
 void player(){
   Prop p{d,{-1.10f-.066f*sn(.083f*f),-.791f+1.254f*rise,-.133f},ry(.356f+.117f*sn(f*.213f))*rx(-.267f*rise-.061f*sn(f*.24f))*rz(-.119f*rise)};
   V elbow{-.332f,-.389f+.574f*rise,-.492f};
   V top=wrist();
   Prop w{d};
   w.limb(CLOTH,p.at(.38f,-.53f,0),elbow,.205f,.177f,ink);
   w.limb(CLOTH,elbow,top,.183f,.144f,ink);
   d.ell(CLOTH,elbow,{.184f,.183f,.18f},ink);
   d.ell(CLOTH,top,{.184f,.184f,.176f},ink);
   d.ring(SILK,top,orient(top-elbow),.178f,.051f,ivory);
   p.egg(CLOTH,{0,-.615f,.014f},{.463f,.389f,.287f},ink);
   p.egg(CAST,{0,0,0},{.322f,.411f,.323f},skin,{},38);
   p.egg(FIBRE,{0,.169f,-.076f},{.357f,.322f,.31f},hair,{},32,.031f);
   for(int j=0;j<9;j++){
     float a=j*.374f-1.57f;
     p.egg(FIBRE,{.31f*sn(a),.237f+.042f*sn(j*3.7f),.232f*cs(a)-.054f},{.117f,.148f,.122f},hair*(.84f+.21f*rnd(j)),rz(.366f),18,.06f);
   }
   p.egg(CAST,{0,-.082f,.313f},{.075f,.089f,.081f},rgb(0xe87958));
   for(float k:{-1.f,1.f}){
      Prop e=p.sub({k*.128f,.016f,.243f},ry(.231f*k));
      e.egg(CAST,{0,.02f,.015f},{.112f,.121f,.085f},ivory);
      e.egg(EYE,{.026f,.067f+.017f*sn(f*.221f),.084f},{.052f,.062f,.03f},ink);
      e.egg(FIBRE,{0,.149f+.023f*surprise,.026f},{.11f,.024f,.04f},hair,rz(k*-.25f));
      e.ring(METAL,{0,.003f,.111f},M{},.124f,.012f,gold);
      p.egg(CAST,{.319f*k,-.039f,0},{.066f,.097f,.055f},rose);
   }
   p.egg(CAST,{0,-.222f,.279f},{.073f,.087f+.016f*sn(f*.151f),.035f},maw);
 }
};
void stage(Stage&d){
 Prop w{d,{0,.076f,0}};
 w.box(WOOD,{0,-.563f,.981f},{3.65f,.529f,.241f},blue,.217f,32);
 for(float y:{-.076f,.062f})d.bar(METAL,{-4,y,1.216f},{4,y,1.216f},.043f,gold);
 for(int j=-9;j<=9;j++){
   V p{j*.428f,-.008f,1.221f};d.ell(GLAZE,p,{.046f,.047f,.042f},rose,{},12);}
 d.grid(CLOTH,210,8,[&](float u,float v){float x=17*u-8.5f,y=v*11-4,z=-3.37f+.17f*cs(9*x);return Vertex{{x,y,z},rgb(0x173451),{x,y,z}};});
 for(float side:{-1.f,1.f}){
   d.grid(SILK,52,14,[&](float u,float v){float y=5*v-1,x=side*(2.97f+u*2.4f+.36f*sn(pi*v)),z=-1.55f+.247f*sn(28*u+v*4);return Vertex{{x,y,z},wine,{u*2.4f,y,z}};});
   d.tube(METAL,38,8,[&](float v){return V{side*(2.97f+.36f*sn(pi*v)),5*v-1,-1.55f+.247f*sn(4*v)};},gold,.031f);
 }
 for(int i=0;i<27;i++){
   float x=4.11f*cs(tau*i/27),y=3.552f-2.254f*sn(tau*i/27);
   d.ell(LAMP,{x,y,-3.04f},{.084f,.087f,.085f},gold*1.33f,{},10);
 }
}
void shoot(Stage&d){
 Act a(d);
 V target{-.015f-.124f*a.pull,.899f+.489f*a.pull,.197f};
 d.view(target+V{.436f-.623f*a.pull,.338f,6.88f},target,4.22f+1.59f*a.pull,target,27,-.026f+.037f*a.pull);
 d.keep=.712f;d.sun({-.493f,.932f,1.f},target,6.47f);d.ground=rgb(0xe0986e);d.sky=rgb(0xb9dfff);
 d.key={.9f,.819f,.671f};d.ambient=.294f;d.fill=.166f;d.edge={.689f,.41f,.137f};d.grain=1.42f;d.fogColour=rgb(0x29163d);d.fogEnd=6;
 stage(d);a.curtain();a.ogre();a.glove();a.player();
}
}
