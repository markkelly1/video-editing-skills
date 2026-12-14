namespace A{
const V ink=rgb(0x201723),ivory=rgb(0xffe9c1),skin=rgb(0xb05d3b),blush=rgb(0xdf593a),lip=rgb(0x712428),velvet=rgb(0x751637),gold=rgb(0xd19747),wood=rgb(0x703122),wool=rgb(0xd9c8b2);
float twos(float f){return control?f:floorf(f*.5f)*2.f;}
float smirk(float f,float k){
 float a=twos(f);
 float val=cue(a,{{30,0},{41,.1f},{48,0},{59,.03f},{68,.33f},{76,.18f},{83,.07f},{94,.67f},{104,.31f},{121,1},{143,.86f}});
 float refuse=cue(a,{{0,0},{74,.01f},{78,.16f},{85,.05f},{94,.13f},{99,.38f},{110,.29f},{127,.99f},{143,.85f}});
 val=k>0?val:refuse;
 return control?val:roundf(val*5)/5.f;
}
void curl(Prop h,float r,float l,int n=14){
 h.limb(FIBRE,{0,0,-l},{0,0,0},r,r*.968f,wool,Y,.06f,n);
 h.egg(FIBRE,{0,0,-l*.088f},{r,r,r*.48f},wool*.86f,{},n);
 h.pipe(FIBRE,[&](float u){float a=11.47f*u;return V{r*cs(a)*u,r*sn(a)*u,r*(.37f-.28f*u)};},r*.19f,ivory,n*2,7,r*.3f);
}
void wig(Prop h,float scale,bool large){
 float r=scale;
 h.egg(FIBRE,{0,.55f*r,-.149f*r},V{.779f,.445f,.674f}*r,wool,{},38,.039f);
 for(float k:{-1.f,1.f}){
  for(int i=0;i<6;i++){
    float a=.081f+i*.259f;
    h.egg(FIBRE,V{k*.637f*sn(a),.713f-.228f*sq(a),.569f*cs(a)}*r,V{.134f,.235f,.245f}*r,ivory,ry(k*a)*rz(-k*(.371f+.363f*a)),large?22:12,.043f);
  }
  for(int j=0;j<(large?5:3);j++)for(int l=0;l<(large?2:1);l++){
    float x=.711f+.107f*l+.024f*cs(j*1.8f);
    V a{k*x,.427f-.24f*j,.352f-.36f*l-.014f*j};
    curl(h.sub(a*r,ry(.19f*k)*rx(.051f*sn(j*2.f))),(.108f+.02f*sn(1+j))*r,.517f*r,large?18:11);
  }
 }
}
void eye(Prop g,float k,float f,float sm){
 float blink=max({bell(twos(f),22,2.31f),bell(twos(f),80,2.2f),pulse(114,119,122,127,twos(f))});
 float stunned=pulse(39,49,58,70,f);
 float open=sat(.599f+.363f*stunned-.288f*sm+.05f*sn(f*.143f))*(1-blink);
 if(!control)open=roundf(open*5)/5;
 float look=cue(twos(f),{{0,.1f},{10,-.23f},{28,-.39f},{38,-.42f},{55,-.54f},{63,-.32f},{76,.16f},{88,-.31f},{117,-.19f},{143,-.338f}});
 float down=cue(twos(f),{{0,.1f},{12,.243f},{40,.179f},{61,.419f},{72,.272f},{93,.143f},{115,.28f},{143,.04f}});
 g.egg(CAST,{0,0,-.058f},{.239f,.216f,.147f},lip,{},30);
 auto pupil=g.sub({},ry(look-k*.087f)*rx(down));
 g.d.globe(EYE,72,52,[&](V q,float a,float b){
   float r=sqrtf(sq(q.x)+sq(q.y));
   V c=q.z<.3f||r>.62f?ivory:r<.43f?rgb(0x120d17):r<.57f?rgb(0x803715):ink;
   if(q.z>.05f)c=mix(mix(rgb(0x120d17),rgb(0x7d3921),s(.39f,.47f,r)),mix(ink,ivory,s(.592f,.658f,r)),s(.541f,.57f,r));
   return Vertex{pupil(q*.186f),c,q};
 });
 // The lid plate covers a real glass eyeball right to the lash line.
 for(float edge:{-1.f,1.f}){
  auto shell=[&](float u,float v,float plus=0){
     float a=(u-.5f)*pi,b=edge*mix(.77f*open*(edge<0?.76f:1.f),pi*.56f,v);
     return V{sn(a)*.197f,cs(a)*sn(b)*(.19f+plus),cs(a)*cs(b)*(.197f+plus)};
  };
  g.d.grid(CAST,38,12,[&](float u,float v){
    V q=shell(u,v);
    return Vertex{g(q),mix(ink,skin,s(.0f,.16f,v)),q};
  });
  if(!control)g.pipe(CAST,[&](float u){return shell(u,.0f,.006f);},.012f,edge>0?ink:lip,24,7);
 }
 float brow=.178f+.062f*stunned+.048f*sm+.026f*sn(.087f*twos(f)+k);
 g.shape(FIBRE,{-k*.191f,brow-.033f,.111f},{k*.184f,brow+.024f,.036f},[&](float u){
  return Vertex{{0,sn(pi*u)*(.063f+.061f*sm)+(.087f*u-.047f)*(1-1.88f*sm),.066f*sn(pi*u)},ivory,gray(.017f+.039f*sn(pi*powf(u,.59f)))};
 },Z,22,12);
}
void face(Prop h,float f){
 float left=smirk(f,-1),right=smirk(f,1),grin=(left+right)*.5f;
 float drop=cue(twos(f),{{0,0},{15,-.022f},{26,.021f},{35,0},{58,.019f},{99,0},{112,.033f},{118,.151f},{125,.073f},{132,.17f},{138,.061f},{143,.038f}});
 if(!control)drop=roundf(drop*27)/27;
 // A broad, pear-shaped casting, separate lower jaw, hand-bevelled cheek plates.
 h.d.globe(CAST,60,38,[&](V q,float u,float v){
   V p=q*V{.692f+.084f*bell(q.y,-.39f,.31f),.793f,.582f};
   p.z-=.08f*bell(q.y,.184f,.168f)*sq(q.z);
   return Vertex{h(p),skin,p};
 });
 h.egg(CAST,{0,-.497f-drop*.48f,.225f},{.494f,.267f,.384f},skin,{},40,.011f);
 for(float k:{-1.f,1.f}){
   float sm=k<0?left:right;
   Prop ear=h.sub({k*.651f,-.119f,0},ry(k*.62f));
   ear.egg(CAST,{0,0,0},{.176f,.198f,.129f},skin);
   ear.egg(CAST,{0,0,.099f},{.115f,.124f,.042f},lip);
   eye(h.sub({k*.268f,.108f,.497f},ry(.151f*k)),k,f,sm);
   Prop cheek=h.sub({k*.435f,-.198f+.08f*sm,.395f+.035f*sm},ry(.529f*k)*rz(.129f*k*sm));
   auto sculpt=[&](float u,float v){
     float a=tau*u;
     float rad=v*(1+.094f*cs(3*a));
     return V{.255f*rad*cs(a),(.191f+.027f*sm)*rad*sn(a),.037f+(.166f+.079f*sm)*sqrtf(max(.0001f,1-sq(v)))};
   };
   cheek.d.grid(CAST,48,25,[&](float u,float v){
     V q=sculpt(u,v);float rim=control?0:s(.87f,.98f,v);
     return Vertex{cheek(q),mix(mix(blush*(1+.089f*sm),skin,s(.38f,.86f,v)),lip,rim),q};
   },true);
   if(!control)cheek.pipe(CAST,[&](float u){return sculpt(u,.962f);},.017f,ink,50,8);
   h.egg(CAST,{.135f*k,-.252f,.498f},{.232f,.159f,.148f},skin,rz(sm*.421f*k),32,.012f);
   if(!control)h.pipe(CAST,[&](float t){return bez(V{k*.139f,-.155f,.61f},V{k*.404f,-.206f+.12f*sm,.612f},V{k*.376f,-.396f+.136f*sm,.489f},t);},.0075f,lip,23,6);
 }
 h.egg(CAST,{0,.026f,.554f},{.109f,.255f,.131f},skin,{},28);
 h.egg(CAST,{0,-.114f,.659f},{.211f,.147f,.173f},mix(skin,blush,.64f),{},34,.017f);
 for(float k:{-1.f,1.f})h.egg(CAST,{k*.139f,-.189f,.709f},{.054f,.031f,.049f},lip,{},16);
 // Fit a smile as a complete solid plate. Each corner comes from its own rack.
 float width=.298f+.102f*grin;
 auto border=[&](float u,float v){
    float x=u*2-1,sm=x<0?left:right;
    float y=-.392f+sq(x)*(.22f*sm-.061f)-drop*.059f;
    float gap=(.026f+drop+.036f*grin)*sqrtf(max(.0001f,1-sq(x)));
    return V{x*width,y-v*gap,.622f-.119f*sq(x)+.019f*sn(pi*v)};
 };
 h.d.grid(MATTE,44,12,[&](float u,float v){
   V q=border(u,v);return Vertex{h(q),v<.341f&&drop>.062f?ivory:v>.712f?lip:ink,q};});
 for(int j=0;j<2;j++)h.pipe(CAST,[&](float u){return border(u,j)+Z*.006f;},j?.024f:.017f,j?rgb(0xa23930):lip,42,9);
 h.egg(CAST,{0,-.576f-.59f*drop,.43f},{.297f,.143f,.178f},skin,{},30);
 wig(h,1,true);
}
void judge(Stage&d,float f){
 float laugh=s(108,119,f),bob=sn(.57f*twos(f))*laugh;
 float glance=s(18,41,f)-s(91,119,f);
 Prop torso{d,{.6f,.216f+.019f*bob,-.036f},ry(-.127f)};
 d.globe(FIBRE,56,32,[&](V q,float u,float v){
   V p=q*V{1.237f,.842f,.602f};
   return Vertex{torso(p),abs(q.x)>.677f?velvet:rgb(0x241622),p};
 });
 for(float k:{-1.f,1.f}){
  torso.pipe(FIBRE,[&](float u){return V{k*(.596f+.298f*u),.684f-.873f*u,.26f+.17f*sn(u*2.8f)};},.131f,wool,19,16);
  for(int j=0;j<4;j++)torso.egg(FIBRE,{k*(.616f+.079f*j),.59f-.185f*j,.406f+.107f*sn(j*.9f)},{.024f,.055f,.018f},ink,{},10);
 }
 for(int j=0;j<4;j++)d.grid(CLOTH,102,15,[&](float u,float v){
   float dx=u*2-1,w=.314f+.051f*j+.091f*v;
   V q{dx*w,.481f-.103f*j-.19f*v+.118f*sq(dx),.629f+.029f*sn(14*pi*u+j*.61f)-.092f*sq(dx)+.062f*v};
   return Vertex{torso(q),v>.943f?gold:ivory,q};
 });
 Prop head=torso.sub({-.087f*glance,1.256f+.038f*bob-.042f*glance,.124f},ry(-.203f*glance+.069f*sn(f*.102f))*rx(.111f+.10f*glance+.043f*bob-.17f*laugh)*rz(-.041f+.056f*sn(.084f*f)+.094f*laugh));
 face(head,f);
}
void accused(Stage&d,float f){
 float tug=s(23,47,f),drop=s(42,65,f),surprise=bell(f,58,8);
 Prop body{d,{-1.21f,.552f+.038f*sn(.191f*f),.788f},ry(.343f)};
 V mouse=rgb(0x92685a);
 body.egg(FIBRE,{0,.021f,0},{.309f,.343f,.229f},mouse);
 body.egg(CLOTH,{0,-.096f,.021f},{.342f,.347f,.257f},rgb(0x267077));
 Prop h=body.sub({0,.362f,.066f},ry(.219f+.393f*drop)*rx(-.183f+.241f*surprise-.174f*drop)*rz(.11f*sn(f*.126f)+.157f*surprise));
 h.egg(FIBRE,{0,0,0},{.284f,.255f,.216f},mouse,{},32,.016f);
 for(float k:{-1.f,1.f}){
  h.egg(FIBRE,{k*.241f,.152f,-.067f},{.16f,.161f,.081f},mouse);
  h.egg(CAST,{k*.241f,.152f,-.013f},{.125f,.124f,.061f},rgb(0xde9074));
  h.egg(EYE,{k*.128f,.028f,.173f},{.052f,.069f,.043f},ink);
  h.egg(BRIGHT,{k*.128f-.013f,.043f,.212f},{.013f,.014f,.009f},ivory);
  for(int j=0;j<3;j++)h.pipe(THREAD,[&](float u){return V{k*(.071f+.292f*u),-.071f+(j-1)*(.021f+.064f*u),.325f-.144f*u};},.004f,wool,10,5,.002f);
  body.egg(FIBRE,{.224f*k,-.079f,.286f},{.083f,.073f,.071f},mouse);
 }
 h.limb(FIBRE,{0,-.067f,.129f},{0,-.067f,.342f},.144f,.062f,wool);
 h.egg(GLAZE,{0,-.047f,.338f},{.071f,.053f,.054f},lip);
 V wigPos=mix(h.at(0,.081f,-.036f),{-1.804f,.521f,1.129f},drop)+V{-.119f*tug*(1-drop),.139f*sn(pi*drop)+.045f*bell(f,70,4),.093f*tug};
 wig({d,wigPos,rz(.47f*tug+2.62f*drop+.137f*bell(f,69,3))*ry(.42f+.612f*drop)},.389f,false);
}
void set(Stage&d){
 Prop w{d};
 w.box(WOOD,{0,.014f,1.074f},{3.1f,.282f,.192f},wood,.16f,32);
 for(float y:{.186f,.264f})d.bar(METAL,{-4,y,1.266f},{4,y,1.266f},.017f,gold);
 w.box(WOOD,{0,1.42f,-2.04f},{5.77f,3.82f,.157f},wood*.73f,.16f);
 for(int i=-7;i<=7;i++){
   float x=.753f*i+.218f;
   d.bar(WOOD,{x,-1,-1.72f},{x,4,-1.72f},.133f,rgb(0x4f1a19),16);
   for(float y:{.73f,2.56f})d.ring(METAL,{x,y,-1.72f},rx(pi/2),.133f,.036f,gold,21,6);
   if(i%3==0){
    d.ell(LAMP,{x,2.26f,-1.266f},{.136f,.241f,.138f},rgb(0xffad47)*1.27f);
    d.bar(METAL,{x,1.32f,-1.263f},{x,2.09f,-1.263f},.039f,gold);
   }
 }
 d.ring(METAL,{.681f,1.831f,-1.317f},{},1.31f,.044f,gold,80,8);
 d.ring(METAL,{.681f,1.831f,-1.317f},{},1.45f,.028f,gold,80,8);
}
void shoot(Stage&d){
 float f=d.frame,p=s(58,143,f);
 V target{.041f+.389f*p,1.244f+.183f*p,.437f};
 d.view(target+V{-.646f+.51f*p,.441f-.451f*p,6.8f-.52f*p},target,4.736f-.947f*p,target+Z*.161f,24);
 d.keep=.612f;d.sun({-.796f,1,.844f},target,5.28f);d.ground=rgb(0xc36a47);d.sky=rgb(0xa5b9e5);
 d.edge={.7f,.39f,.26f};d.key={.864f,.783f,.671f};d.ambient=.334f;d.fill=.201f;d.aoStrength=.876f;d.fogColour=rgb(0x421621);d.fogEnd=6;d.grain=1.421f;
 set(d);judge(d,f);accused(d,f);
}
}
