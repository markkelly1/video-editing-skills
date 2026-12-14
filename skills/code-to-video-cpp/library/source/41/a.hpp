namespace A{
const V clay=rgb(0xb86238),slip=rgb(0xe2965a),wall=rgb(0x102931),bone=rgb(0xf8bd7d),skin=rgb(0xe38f69),mahogany=rgb(0x6b3521),steel=rgb(0x866e4f);
const int N=152,M=182;
float spin(float f){
  float coast=clamp(f-65,0.f,45.f);
  return .195f*(min(65.f,f)+coast*(1-coast/90));
}
float position(float f){return .439f+.535f*s(28,93,f);}
float pressure(float f){return pulse(22,34,86,102,f);}
float angular(float a,float y,float f){
  return a+spin(f)-.378f*sq(y)*s(107,75,f);
}
V radial(float a){return {sn(a),0,cs(a)};}
struct Wheel{
  Stage& d;float f,grip,tip,steady,pour,flinch;
  array<float,N*(M+1)> memory{};
  Wheel(Stage&d):d(d),f(d.frame){
    grip=pressure(f);tip=position(f);
    steady=s(28,84,f);pour=s(73,110,f);flinch=bell(f,121,4)-.36f*bell(f,131,5);
    history();
  }
  // Integrate a radial indentation and two displaced shoulders in material coordinates.
  void history(){
    for(int k=17;k<=int(f)&&k<104;k++){
      float force=pressure(k),touch=position(k);
      int first=max(0,int((touch-.108f)*M)),last=min(M,int((touch+.109f)*M));
      for(int j=first;j<=last;j++){
        float v=float(j)/M,z=(v-touch)*2.28f;
        float cut=bell(z/.059f)-.628f*bell(z,.079f,.039f)-.476f*bell(z,-.079f,.059f);
        for(int i=0;i<N;i++){
          float a=i*tau/N,phi=angular(a,v,k)-1.214f;
          float r=bell(sn(.5f*phi)/.147f)*force;
          auto& value=memory[j*N+i];
          value=clamp(value-.016f*cut*r,-.09f,.083f);
        }
      }
    }
  }
  float profile(float v){
   return cue(v,{{0,.484f},{.04f,.552f},{.092f,.536f},{.301f,.856f},{.426f,.875f},{.662f,.477f},{.735f,.388f},{.889f,.438f},{1,.552f}});
  }
  V surface(float u,float v,float depth=0){
    float a=u*tau,phi=angular(a,v,f),height=2.28f+.197f*steady;
    float dimple=cosf(phi-1.214f);
    float contact=grip*bell((v-tip)/.066f)*pow16(sat(dimple));
    float upper=pow4(v);
    float out=pour*upper*bell(sn((phi+.337f)*.5f)/.258f);
    float ridge=0;
    if(!control){
      int i=int(u*N+.5f)%N,j=clamp(int(v*M+.5f),0,M);
      float pitch=v*tau*16+a+.36f*sn(a*2+v*11);
      ridge=memory[j*N+i]+.016f*sn(pitch)+.0061f*sn(2*pitch+1.37f)+.0036f*sn(41*tau*v-a*2);
      ridge*=s(.019f,.121f,v);
    }
    float r=profile(v)+depth-.039f*contact+.038f*steady*(1-2*v)+ridge+.017f*cs(3*a+v*8)*v;
    r+=out*(.447f+.179f*flinch)-.085f*pour*upper*cs(2*phi+.71f);
    float offset=(.146f+.241f*bell(f,22,15))*(1-.913f*steady);
    V wobble=radial(angular(.457f,v,f))*offset*powf(v,2.26f);
    float y=height*v+upper*(.118f*sn(.771f+a)*(1-.797f*steady))+.063f*out-.019f*contact;
    y+=.158f*upper*pour*cs(phi+1.23f)-.137f*out*flinch;
    return V{-.183f*steady*v*v,y,.095f*steady*v*v}+wobble+radial(phi)*r;
  }
  void pot(){
    for(int i=0;i<2;i++)d.grid(WET,N,M,[&](float u,float v){
      V p=surface(u,v,i?-.081f:0);
      float a=tau*u;
      V original=radial(a)*profile(v)+Y*(2.28f*v);
      float swipe=noise2(sn(a)*1.406f,7*v+cosf(a));
      V colour=mix(clay,slip,.212f+.085f*swipe+.179f*s(.349f,.966f,v));
      if(i)colour=colour*(.381f+.448f*s(.741f,.978f,v));
      return Vertex{p,colour,original};
    },true);
    d.grid(WET,N,18,[&](float u,float v){
      float a=pi*v;
      V p=surface(u,1,-.04f+.043f*cs(a))+Y*.049f*sn(a);
      return Vertex{p,mix(slip,clay,v*.58f),radial(tau*u)*.566f+Y*v*.132f};
    },true);
    if(!control)for(int k=0;k<18;k++){
      float a=rnd(k+12),v=.429f+.545f*rnd(k+23);
      float r=.013f+.023f*rnd(k+28);
      if(v>tip+.018f)continue;
      float q=s(v-.032f,v+.044f,tip)*s(28,49,f);
      if(q<.01f)continue;
      d.ell(WET,surface(a,v,-.003f),V{r,r*1.38f,r}*q,slip,{},11);
    }
  }
  void hand(){
   float approach=s(6,32,f)-s(91,111,f);
   if(approach<=.001f)return;
   float a=frac((1.214f-angular(0,tip,f))/tau);
   V pad=surface(a,tip)+V{-.038f+2.69f*(1-approach),.036f-.54f*(1-approach)+.128f*sn(pi*(1-approach)),.036f};
   Prop h{d,pad,rz(-.266f-.284f*steady)*ry(-.067f)};
   // Palm, thenar pad and a bent thumb whose last phalanx shares the clay contact.
   h.limb(CAST,{1.101f,.062f,-.311f},{2.314f,.441f,-.37f},.332f,.317f,skin,X,.066f,28);
   h.shape(CLOTH,{1.626f,.268f,-.308f},{4.228f,.94f,-.208f},[&](float t){
    float w=.378f+.131f*t+.017f*sn(t*81)+.048f*bell(t,.049f,.044f);
    return Vertex{{},t<.021f?bone:rgb(0x2c494a),{w,w*1.061f,0}};
   },Z,48,26);
   h.egg(CAST,{1.037f,.033f,-.326f},{.667f,.338f,.477f},skin,rz(.133f),36,.016f);
   h.egg(CAST,{.921f,-.048f,-.032f},{.477f,.241f,.211f},skin,rz(-.169f),32,.017f);
   h.shape(CAST,{0,0,0},{1.086f,.018f,.133f},[&](float t){
      float r=cue(t,{{0,.023f},{.076f,.106f},{.137f,.125f},{.267f,.121f},{.405f,.104f},{.484f,.131f},{.581f,.128f},{.82f,.172f},{1,.185f}});
      float x=.062f*sn(pi*t)-.093f*sn(2*pi*t);
      float fold=.006f*sn(2*pi*27*t)*bell(t,.423f,.062f);
      return Vertex{{0,.092f*sn(t*tau*.641f),x},mix(slip,skin,s(.087f,.343f,t)),{r+fold,r*1.079f+fold,0}};
   },Z,72,34);
   h.egg(CAST,{.206f,.134f,.089f},{.145f,.064f,.044f},rgb(0xcb7c5a),rz(.277f),24);
   h.egg(CAST,{.19f,.136f,.098f},{.125f,.061f,.041f},rgb(0xf1b899),rz(.266f),24);
   h.pipe(WET,[&](float u){return V{.087f+.129f*u,.076f+.12f*u,.131f-.044f*u};},.012f,slip,12,6,.004f);
   for(int j=0;j<3;j++)h.pipe(CAST,[&](float t){return V{.439f+j*.026f-.013f*sn(t*pi),.13f-t*.168f,.099f+.046f*sn(t*pi)};},.0045f,mahogany,9,5);
   for(int i=0;i<4;i++){
     float y=.238f-.142f*i;
     V end{.267f+.127f*i,y-.142f,-.628f+.014f*i},b={.468f+.093f*i,y+.151f,-.813f},c={.731f,y+.106f,-.682f};
     d.loft(CAST,49,22,[&](float u){
       V root{1.136f,y,-.47f};
       V q=bez(root,c+Y*.05f,b-X*.146f+Y*.13f,end,u);
       float r=(.126f-.048f*u+.011f*bell(u,.616f,.123f))*(1-.73f*s(.934f,1.f,u));
       return Vertex{h(q),mix(skin,slip,i==0?s(.652f,.968f,u):0.f),gray(r)};
     });
     h.egg(CAST,end,{.041f,.045f,.05f},i==0?slip:skin,{},17);
   }
   if(!control)for(int k=0;k<8;k++){
    float q=(k+.5f)/8;
    V p=surface(a+.006f*sn(k*7),tip+.047f*(q-.5f),.001f);
    d.ell(WET,p,V{.029f,.019f,.057f}*max(.013f,grip),slip,{},11);
   }
  }
  void spit(){
    float pop=s(110,121,f);
    if(pop<.001f)return;
    V lip=surface(frac((-.337f-spin(f))/tau),1,-.072f)+Y*.043f;
    float dt=max(0.f,f-120)/23;
    auto motion=[&](float t){return lip+V{-1.118f*t,1.61f*t-3.201f*t*t,5.844f*t};};
    V tip=motion(dt);
    float linger=s(122,143,f);
    V strand=lip+Z*.118f-X*.044f-Y*(.041f+.367f*linger);
    if(linger>.001f){
      d.loft(WET,24,10,[&](float u){
       V q=bez(lip,lip+Z*.144f+Y*.094f-X*.052f,strand,u);
       return Vertex{q,slip,gray((.037f-.019f*u+.016f*bell(u,1,.084f))*sqrtf(linger))};
      });
      d.ell(WET,strand,V{.063f,.091f,.066f}*sqrtf(linger),slip,{},19);
    }
    if(dt<.36f)d.loft(WET,32,16,[&](float u){
      V q=mix(lip,tip,u)+Y*.062f*sn(pi*u);
      return Vertex{q,slip,gray(.099f*pop*(1-.81f*u)*s(.36f,.05f,dt))};
    });
    for(int i=0;i<10;i++){
     float a=i?rnd(i)*.45f:0;
     float t=max(0.f,dt-.219f*a);
     V q=motion(t)+V{bipolar(i+77),bipolar(i+32),bipolar(i+44)}*(a*t);
     float r=(i?.021f+.017f*rnd(i*37):.131f)*pop;
     d.ell(WET,q,V{r,r,1.38f*r},i?bone:slip,orient(V{-1.118f,1.58f-7.82f*t,5.844f}),21,.054f);
    }
  }
};
void table(Stage&d,float t){
  d.grid(GROG,112,34,[&](float u,float v){
    float a=tau*u+spin(t),r=1.63f*v;
    return Vertex{radial(a)*r-Y*.013f,mix(steel,clay,.46f+.333f*noise2(sn(tau*u)*7,r*4)),radial(tau*u)*r};
  },true);
  for(int j=0;j<6;j++)d.ring(WET,{0,-.009f,0},rx(pi/2),.589f+j*.178f,.014f,clay,101,8);
  d.bar(WOOD,{0,-.21f,0},{0,-.016f,0},1.63f,mahogany,94);
  d.ring(METAL,{0,-.131f,0},rx(pi/2),1.614f,.039f,steel,101,8);
  for(int j=0;j<96;j++){
   float a=rnd(j+7)*tau+spin(t),r=.012f+.051f*sq(rnd(j+4));
   d.ell(WET,radial(a)*(.57f+1.051f*rnd(j+3)),{r,r*.49f,r*1.12f},mix(clay,slip,rnd(j)*.68f),ry(a),10);
  }
  tile(d,MATTE,{-13,-3,-4},{13,-3,-4},{13,9,-4},{-13,9,-4},wall);
  for(int j=-1;j<=2;j++){
   float y=1.589f*j-.016f;
   Prop w{d};w.box(WOOD,{0,y-.133f,-2.974f},{8,.118f,.67f},mahogany*.583f,.272f,30);
   for(int i=-5;i<6;i++){
     int id=i+j*37;
     float x=i*1.354f-.226f,ht=.661f+.704f*rnd(id),r=.234f+.196f*rnd(id+93);
     V tint=mix(rgb(0x246365),rgb(0xa15132),rnd(id+41));
     w.shape(GROG,{x,y,-2.98f},{x,y+ht,-2.98f},[&](float u){
       float rad=cue(u,{{0,.66f},{.276f,1.026f},{.591f,.976f},{.819f,.537f},{.974f,.532f},{1,.628f}});
       return Vertex{{},tint,gray(r*rad)};
     },Z,12,16);
   }
  }
  for(int j=-2;j<3;j++){
   float x=3.485f*j-1.66f;
   d.bar(WOOD,{x,-1,-2.65f},{x,5,-2.65f},.102f,mahogany*.68f);
   d.ell(LAMP,{x,2.57f,-2.425f},{.089f,.156f,.091f},rgb(0xffb75b)*1.42f);
  }
}
void shoot(Stage&d){
 float f=d.frame,p=s(19,83,f),out=s(90,123,f);
 V target{.138f*p-.484f*out+.161f*s(125,143,f),1.254f+.597f*p+.142f*out,0};
 d.view(target+V{-.71f+1.157f*p,1.481f+1.135f*out,5.695f},target,5.191f-1.694f*p+.907f*out,target+Z*.343f,41,-.027f+.028f*p);
 d.keep=.731f;d.sun({-.684f,.776f,.835f},target,5.674f);d.ground=rgb(0xe08246);d.sky=rgb(0x9cb4c4);
 d.edge={.213f,.273f,.391f};d.fill=.111f;d.ambient=.208f;d.key={1.f,.809f,.632f};d.fogColour=rgb(0x163441);d.fogEnd=4.1f;d.fogAmount=.452f;d.aoStrength=1.062f;d.grain=1.459f;
 table(d,f);Wheel a(d);a.pot();a.hand();a.spit();
}
}
