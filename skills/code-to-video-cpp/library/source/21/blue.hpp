#pragma once
// Blue ink accumulates along wandering elliptical paths on a posed volume.
// An inner paper shell masks lines behind each form.
struct Blue{
 Canvas &p;float f,breath,burst,hit,vibrato,blink;
 Pose neck,horn;
 V page=rgb(0xfff9e9),chalk=rgb(0xfffdf3),cobalt=rgb(0x173ec4),blue=rgb(0x07259d),navy=rgb(0x09174f);
 V key=unit(V(-.52f,.84f,.61f));
 Blue(Canvas &p,float time):p(p),f(time*143){}
 void coil(U seed,V o,V a,V b,V c,int loops,float strength=.75f,float dark=0,V accent=V(-1),float gloss=0){
  if(accent.x<0)accent=blue;
  V A=a/(dot(a,a)+1e-8f),B=b/(dot(b,b)+1e-8f),C=c/(dot(c,c)+1e-8f);
  auto place=[&](V n){return o+a*n.x+b*n.y+c*n.z;};
  auto grad=[&](V n){return unit(A*n.x+B*n.y+C*n.z);};
  auto shade=[&](V n){
   float form=dot(key,n);
   return sat(.45f-.51f*form+.23f*(1-fabsf(dot(n,p.forward)))+dark);
  };
  p.oval(o,a*.957f,b*.957f,c*.957f,34,[&](V x,V n,float,float){
   return mix(chalk,accent,(.018f+.16f*sq(shade(n))+.32f*sat(dark))*strength);
  });
  for(int i=0;i<loops;i++){
   U k=i*3199+seed*1991;
   float y=sn(k),w=sqrtf(max(0.f,1-y*y)),t=TAU*rnd(k+13);
   V n={w*sinf(t),y,w*cosf(t)},N=grad(n),dir=unit(p.eye-place(n));
   float view=dot(N,dir);
   if(view<-.55f)continue;
   float theta=TAU*rnd(k+31);V v=unit(cross(n,V(.23f,.92f,.42f))),u=cross(n,v);
   V m=v*cosf(theta)+u*sinf(theta),r=cross(n,m);
   float W=.07f+.26f*rnd(k+26),H=W*(.13f+.80f*rnd(k+27)),wander=.21f+.44f*rnd(k+81);
   float phi=TAU*rnd(k+48),d=shade(N),a0=(.16f+.82f*d)*strength*(.64f+.57f*rnd(k+16));
   if(gloss>0)a0*=1-gloss*q8(sat(dot(N,unit(dir+key))));
   if(a0<.02f)continue;
   V pigment=mix(accent,cobalt,.43f*rnd(k+4));
   float pen=.00153f+.00107f*rnd(k+3);
   if(p.control){
    p.line(place(unit(n-m*wander)),place(unit(n+m*wander)),pen,pigment,a0);
   }else{
    int count=24;V last;
    for(int j=0;j<=count;j++){
     float q=float(j)/count,x=phi+q*(TAU*2.07f);
     V coord=unit(n+m*(.85f*wander*(2*q-1)+W*sinf(x+.06f*sinf(2*x)))+r*(H*cosf(x)+.124f*sinf(3.1f*q+theta)));
     V pos=p.project(place(coord*(1+.005f*sinf(1.38f*x+phi))));
     if(j)p.segment(last,pos,pen*last.z*p.focal,pen*pos.z*p.focal,pigment,pigment,min(1.f,a0));
     last=pos;
    }
   }
  }
 }
 void rim(V o,V a,V b,float r,V color,int n=4,float wobble=.007f){
  for(int i=0;i<n;i++){
   float d=sn(i+6)*wobble;
   p.stroke(52,[&](float t){float u=t*TAU;
    return o+(a*cosf(u)+b*sinf(u))*(1+d+.68f*wobble*sinf(u*5+i));
   },r,color,.75f,.00023f);
  }
 }
 void line(V a,V b,V c,V d,float r,V col,int times=1,float bias=0){
  for(int i=0;i<times;i++){
   V j=V(sn(i*51+1),sn(i*17+83),0)*r*1.81f;
   p.arc(a+j,b-j*3,c+j*4,d-j,r,col,.71f,.91f,bias);
  }
 }
 void swept(U k,V a,V b,V c,V d,V spread,float r,int hairs,V col){
  for(int i=0;i<hairs;i++){
   float x=sn(k+i*31),j=sn(k+i*91);
   V shift=spread*x;
   p.arc(a+shift*.41f,b+shift,c+shift*.78f+Y*(r*5*j),d+shift*.34f,r*(.72f+.48f*rnd(k+i)),col,.67f,.87f);
  }
 }
 void coat(){
  V ctr={-.45f,-1.02f,.008f};
  coil(100,ctr,X*1.18,Y*(.59f+.044f*breath),Z*.51f,1643,.74f,.01f);
  coil(101,ctr+V(0,.41f,.05f),X*(.319f+.09f*breath),Y*.48f,Z*.39f,770,1.14f,.18f);
  for(float s:{-1.f,1.f}){
   V e=ctr+X*s*.71f;
   coil(44,e+Y*.026f,X*.51f,Y*.552f,Z*.526f,1260,1.1f,.44f,navy);
   Pose L=Pose{ctr+V(s*.53f,.046f,.399f)}.turn(Z,-s*.42f);
   coil(47,L.o,L.x*.25f,L.y*.56f,L.z*.115f,870,1.14f,.45f,navy);
   swept(32,L(-s*.167,.49,.017),L(-s*.215,.23,.14),L(-s*.21,-.034,.14),L(-s*.21,-.56,.035),L.x*.015,.0017f,14,blue);
   Pose C=Pose{ctr+V(s*(.188f+.066f*burst),.432f,.387f)}.turn(Z,s*(.57f+.34f*burst));
   coil(33,C.o,C.x*.176f,C.y*.236f,C.z*.083f,321,.83f,-.24f);
   // Jacquard bow, stitched ticks and centre knot.
   Pose W=Pose{{-.45f+s*(.154f+.037f*hit),-.649f+.04f*breath,.484f}}.turn(Z,s*(.044f+.19f*hit));
   coil(35,W.o,W.x*.144f,W.y*.108f,W.z*.051f,312,1.35f,.37f,navy);
   for(int j=0;j<11;j++){
    float phi=j*.58f;
    p.arc(W(-s*.113f,0,.03f),W(-s*.03f,.053f*sinf(phi),.059f),W(s*.052f,.093f*sinf(phi),.057f),W(s*.118f,.106f*sinf(phi),.01f),.0024f,page,.81f);
   }
  }
  coil(34,{-.45f,-.648f+.04f*breath,.517f},X*.073f,Y*.069f,Z*.046f,151,1.13f,.32f);
  for(float s:{-1.f,1.f}){
   auto placket=[&](float t){return V(-.45f+s*(.045f+.084f*burst*bell(t)),-.63f-.58f*t,.365f+.165f*sinf(t*2.48f));};
   p.stroke(13,placket,.0038f,blue);
   for(int i=0;i<19;i++){
    V a=placket(i*.051f);
    p.line(a+Z*.002f,a+V(.012f*s,-.006f,0),.0018f,cobalt);
   }
  }
 }
 void face(){
  Pose H=neck;
  coil(1,H.o,H.x*.567f,H.y*.671f,H.z*.527f,1910,.93f,.03f);
  coil(2,H(0,-.257f,.113f),H.x*.478f,H.y*.372f,H.z*.437f,910,1.f,.086f);
  // Swept-back quiff with curled ends.
  coil(3,H(0,.491f,-.11f),H.x*.579f,H.y*.326f,H.z*.571f,1611,1.36f,.46f,navy);
  for(int i=0;i<92;i++){
   U k=i*78;float u=sn(k+91),j=.084f*sn(k+18);
   V a=H(u*.49f,.37f+j,.245f),b=H(u*.52f,.92f+j+hit*.121f,.883f-.33f*u*u),c=H(u*.59f,1.03f+j,-.35f),d=H(.41f*u,.36f,-.59f);
   swept(k,a,b,c,d,H.y*.051f,.0023f,7,blue);
  }
  for(float s:{-1.f,1.f}){
   Pose ear=H.translate({s*.55f,-.052f,-.133f}).turn(Y,s*.91f).turn(Z,-s*.18f);
   coil(73,ear.o,ear.x*.144f,ear.y*.214f,ear.z*.091f,232,1,.03f);
   rim(ear(0,.021f,.078f),ear.x*.084f,ear.y*.147f,.002f,blue,5,.047f);
   line(ear(-.061f,.079f,.09f),ear(.017f,.114f,.106f),ear(.063f,.024f,.101f),ear(0,-.025f,.099f),.004f,blue,4);
   swept(36,H(s*.39f,.511f,.192f),H(s*.64f,.36f,.053f),H(s*.625f,.21f,.102f),H(s*.553f,.02f,.062f),H.z*.108f,.003f,83,navy);
   // Eye white is a closing convex lid bounded by two changing curves.
   Pose E=H.translate({s*.211f,.087f,s>0?.409f:.45f}).turn(Y,s*.36f);
   float op=.95f-.73f*breath-.15f*blink+.69f*hit;
   float h=.103f*max(.055f,op);
   V o=E(0,0,.041f);
   p.egg(o,E.x*.132f,E.y*h,E.z*.064f,chalk,28);
   float follow=ease(98,107,f);
   V iris=o+E.z*.064f+E.x*(-.033f+.035f*hit-.021f*follow)+E.y*(h*(.21f-.55f*hit-.36f*follow));
   p.egg(iris,E.x*.053f,E.y*min(.062f,h*.83f),E.z*.011f,navy);
   p.egg(iris-E.x*.018f+E.y*.013f+E.z*.014f,E.x*.013f,E.y*min(.013f,h*.32f),E.z*.004f,chalk);
   for(float w:{-1.f,1.f}){
    line(E(-.148f,.0f,.046f),E(-.064f,w*h*1.33f,.123f),E(.082f,w*h*1.25f,.114f),E(.143f,.008f,.035f),w>0?.0052f:.0027f,navy,6);
    for(int j=0;j<6;j++){
     V a=E(.135f*s,0,.046f);
     line(a,a+E.x*.031f*s,E(.17f*s,-.027f+j*.017f,.025f),E(.208f*s,-.07f+j*.03f,-.014f),.0017f,cobalt);
    }
   }
   float arch=.161f-.061f*breath+.097f*hit+.041f*s*hit;
   swept(17,E(-.178f*s,arch-.05f,.076f),E(-.047f*s,arch+.026f,.108f),E(.061f*s,arch+.134f,.057f),E(.193f*s,arch,-.032f),E.y*.046f,.0034f,54,navy);
   Pose C=H.translate({s*(.306f+.112f*breath),-.192f,.326f+.031f*breath}).turn(Y,s*.49f);
   float w=.216f+.164f*breath;
   coil(s<0?22:23,C.o,C.x*w,C.y*(.193f+.114f*breath),C.z*(.221f+.073f*breath),1151,1.06f,.0f,blue,.91f);
   for(int j=0;j<8;j++){
    V a=C(.086f*s,.033f+j*.003f,.271f);
    p.arc(a,a+H.y*.013f,C(.16f*s,.085f,.219f),C(.188f*s,.079f+j*.005f,.207f),.0012f,blue,1);
   }
  }
  // Bridge, nostrils and compressed embouchure.
  coil(13,H(0,.043f,.524f),H.x*.104f,H.y*.194f,H.z*.103f,239,.91f,.01f);
  coil(14,H(0,-.064f,.636f),H.x*.139f,H.y*.103f,H.z*.134f,292,1.f,.04f,blue,.84f);
  coil(15,H(0,-.275f,.563f),H.x*.211f,H.y*.112f,H.z*.142f,351,1.1f,.16f);
  for(float s:{-1.f,1.f}){
   p.egg(H(.085f*s,-.118f,.705f),H.x*.036f,H.y*.018f,H.z*.018f,navy);
   swept(6,H(.012f*s,-.18f,.669f),H(.115f*s,-.172f,.711f),H(.155f*s,-.27f,.65f),H(.238f*s,-.199f,.592f),H.y*.054f,.0025f,56,navy);
   line(H(.196f*s,-.264f,.542f),H(.114f*s,-.269f,.694f),H(.084f*s,-.289f,.701f),H(.031f*s,-.278f,.705f),.0067f,navy,5);
  }
  for(int i=0;i<4;i++){
   float y=.264f+i*.025f;
   line(H(-.235f,y,.38f),H(-.116f,y-.036f,.544f),H(.091f,y+.001f,.537f),H(.21f,y,.38f),.0018f,blue);
  }
 }
 template<class Fn>void metal(Fn path,float r,int N=24){
  auto n=[&](float t){return unit(path(t+.0005f)-path(t-.0005f));};
  V first=unit(cross(n(0),V(.31f,.80f,.19f)));
  p.wire(N,19,path,r,[&](V a,V normal,float t,float v){
   float light=dot(key,normal);
   return mix(chalk,cobalt,.12f+.36f*wave(light*6)+.14f*wave(v*11));
  });
  for(int j=0;j<10;j++){
   V a=first,prev;
   for(int i=0;i<=N;i++){
    float t=float(i)/N;V tangent=n(t);a=unit(a-tangent*dot(a,tangent));
    V q=path(t)+r*1.038f*around(a,tangent,j*TAU/10+.055f*sinf(12*t+j));
    if(i)p.line(prev,q,.00188f,blue,.93f,.00017f);
    prev=q;
   }
  }
 }
 void trumpet(){
  Pose T=horn;
  auto tube=[&](V a,V b,float r){
   metal([&](float t){return mix(a,b,t);},r,11);
  };
  // Cup, leadpipe and return bend.
  for(int i=0;i<23;i++){
   float t=float(i)/22;
   rim(T(0,0,.14f*t),T.x*(.024f+.059f*sq(1-t)),T.y*(.024f+.059f*sq(1-t)),.0035f,i%4?blue:cobalt,2,.031f);
  }
  tube(T(0,0,.12f),T(0,0,1.026f),.029f);
  metal([&](float u){return T(0,-.148f*(1-cosf(u*PI)),1.012f+.15f*sinf(u*PI));},.033f);
  tube(T(0,-.293f,.35f),T(0,-.293f,1.034f),.033f);
  metal([&](float u){return T(.045f*(1-cosf(u*PI)),-.102f-.19f*cosf(u*PI),.35f-.178f*sinf(u*PI));},.038f);
  tube(T(.09f,.09f,.35f),T(.09f,.09f,1.181f),.045f);
  for(int j=0;j<3;j++){
   float z=.47f+.133f*j, y=.222f-.065f*ease(-.26f,.31f,sinf(.38f*f+1.2f*j))+.016f*hit;
   tube(T(0,-.315f,z),T(0,.103f,z),.057f);
   tube(T(0,.088f,z),T(0,y,z),.021f);
   coil(64+j,T(0,y,z),T.x*.054f,T.y*.017f,T.z*.055f,46,.76f,.09f);
   for(int l=0;l<4;l++)rim(T(0,-.276f+.095f*l,z),T.x*.059f,T.z*.059f,.003f,navy,2);
   // Three individually depressed curved fingers.
   V tip=T(-.013f,y+.049f,z),kn=T(-.255f,y+.071f,z),mid=T(-.135f,y+.137f,z);
   coil(41+j,tip,T.x*.061f,T.y*.046f,T.z*.047f,73,1,.13f);
   coil(51+j,mix(tip,mid,.5f),unit(mid-tip)*.104f,unit(cross(mid-tip,T.z))*.053f,T.z*.048f,91,.9f);
   coil(61+j,mix(mid,kn,.5f),unit(kn-mid)*.118f,unit(cross(kn-mid,T.z))*.058f,T.z*.054f,117,1.04f,.06f);
   coil(71+j,mix(kn,T(-.26f,-.014f,z),.5f),T.x*.068f,T.y*.181f,T.z*.058f,139,1,.09f);
  }
  coil(66,T(-.237f,-.074f,.563f),T.x*.12f,T.y*.211f,T.z*.209f,435,.92f,.12f);
  Pose sleeve=T.translate({-.277f,-.438f,.56f}).turn(Z,-.22f);
  coil(48,sleeve(0,-.259f,0),sleeve.x*.195f,sleeve.y*.627f,sleeve.z*.213f,762,1.13f,.31f,navy);
  coil(49,sleeve(0,.211f,0),sleeve.x*.188f,sleeve.y*.083f,sleeve.z*.212f,216,.85f,-.023f);
  for(int j=0;j<3;j++){
   V a=sleeve(-.158f,.19f,.088f+j*.015f);
   p.arc(a,a+sleeve.y*.008f,sleeve(-.191f,-.18f,.08f),sleeve(-.156f,-.65f,.044f),.003f,page,.54f);
  }
  coil(888,sleeve(-.172f,.186f,.088f),sleeve.z*.033f,sleeve.y*.035f,sleeve.x*.021f,63,1.2f,.45f);
  auto bellSkin=[&](float a,float t){
   float r=.047f+.325f*q4(t);
   return T(.09f+cosf(a)*r,.09f+sinf(a)*r,.958f+.624f*t);
  };
  p.grid(72,38,[&](float u,float t)->Vert{
   float a=u*TAU;
   return {bellSkin(a,t),mix(chalk,cobalt,.15f+.16f*wave(5*a)+.13f*wave(t*24))};
  });
  for(int i=0;i<123;i++){
   float a=i*TAU/123;
   p.stroke(45,[&](float t){return bellSkin(a+.024f*sinf(14*t+i),t);},.0019f,i%4?blue:navy,.92f,.00043f);
  }
  // Dark throat rendered on a second, inset surface.
  Pose B=T.translate({.09f,.09f,1.582f});
  p.grid(76,18,[&](float u,float t)->Vert{
   float a=u*TAU;
   return {B(.367f*t*cosf(a),.367f*t*sinf(a),-.177f*sq(1-t)),mix(navy,page,sq(t)*.94f)};
  });
  for(int i=0;i<119;i++){
   float t=i/119.f;
   V o=B(0,0,-.177f*sq(1-t)+.003f);
   if(p.control)continue;
   rim(o,B.x*.366f*t,B.y*.366f*t,.0017f,i%6?blue:cobalt,2,.032f);
  }
  rim(B.o,B.x*.372f,B.y*.372f,.006f,navy,6,.013f);
  rim(B.o+B.z*.008f,B.x*.359f,B.y*.359f,.004f,chalk,5,.009f);
 }
 void button(){
  float q=max(0.f,(f-95)/36),u=q+.14f*sq(q);
  V pin={-.45f,-.838f,.534f};
  V o=pin+V(.533f*u,1.754f*u-.934f*u*u,2.82f*u);
  if(u>1.266f)return;
  Pose B=Pose{o}.turn(Y,.05f+8.3f*u).turn(X,3.1f*u+.08f*hit).turn(Z,4.3f*u);
  for(int i=0;i<11;i++)rim(B(0,0,(i-5)*.0026f),B.x*.067f,B.y*.067f,.002f,navy,2);
  for(float s:{-1.f,1.f}){
   V O=B(0,0,s*.014f);
   p.disk(O,B.x*.068f,B.y*.068f,chalk);
   rim(O,B.x*.072f,B.y*.072f,.0028f,navy,4);
   rim(O,B.x*.054f,B.y*.054f,.0018f,cobalt,4);
   for(float a:{-1.f,1.f})for(float b:{-1.f,1.f}){
    V ctr=O+B.x*(a*.017f)+B.y*(b*.017f)+B.z*s*.001f;
    p.disk(ctr,B.x*.009f,B.y*.009f,navy,16);
    rim(ctr,B.x*.011f,B.y*.011f,.0012f,cobalt,2);
   }
  }
  for(int i=0;i<4;i++){
   V a=B(.017f*(i%2?1:-1),.017f*(i<2?1:-1),.017f);
   float d=sat(u*3),r=sinf(u*16+i*2)*.068f;
   p.arc(a,a+V(r*d,.13f*d,.027f),a+V(-r*d,-.19f*d,-.043f),a+V(.086f*d*sinf(i),-.19f*d,-.071f),.0018f,blue,.26f);
  }
 }
 void set(){
  p.clear(page);
  // Old ruled music paper curving around the pit.
  for(int j=0;j<10;j++)for(int i=0;i<5;i++){
   float h=-3.9f+.842f*j+i*.085f;
   p.stroke(56,[&](float u){float x=-9+18*u;return V(x,h+.23f*sinf(x*.95f+j*.38f),-3.7f+.037f*x*x);},.005f,rgb(0xb4c4da));
  }
  for(int j=0;j<10;j++)for(int k=0;k<21;k++){
   int i=k+631*j;if(rnd(i+331)>.49f)continue;
   float x=-6+k*.611f,h=-3.9f+.842f*j+.0425f*floorf(8*rnd(i));
   V o=V(x,h+.23f*sinf(x*.95f+j*.38f),-3.685f+.037f*x*x);
   V ink=rgb(0x9daed4),a={.104f,.037f,0},b={-.011f,.052f,0};
   rim(o,a,b,.006f,ink,4,.088f);
   if(k%5)p.egg(o,a,b,Z*.003f,ink);
   V r=o+a,t=r+V(.027f,.307f+.063f*sn(i+86),.01f);
   p.line(r,t,.009f,ink);p.arc(t,t+X*.108f,t+X*.18f-Y*.13f,t+X*.091f-Y*.18f,.019f,ink,.92f);
  }
 }
 void shoot(){
  float inhale=ease(8,42,f),high=ease(52,91,f);
  hit=pulse(103,8,f);burst=ease(92,99,f);vibrato=sinf(f*1.91f);
  breath=(.17f+.44f*inhale+.385f*high+.045f*sinf(.47f*f)+.013f*vibrato)*(1-ease(96,107,f))+.07f*ease(119,143,f);
  blink=pulse(13,2,f)+pulse(72,8,f);
  float tilt=.007f-.133f*breath-.092f*hit+.074f*ease(103,128,f)+.025f*sinf(.134f*f);
  neck=Pose{{-.488f,.113f+.048f*breath+.064f*hit,.01f}}.turn(Y,.879f-.131f*breath-.216f*ease(96,139,f)).turn(X,tilt).turn(Z,-.09f*breath);
  horn=neck.translate({0,-.27f,.688f}).turn(X,-.089f*breath+.009f*vibrato+.139f*ease(101,127,f));
  p.camera({-.15f+.31f*ease(0,141,f),.07f,4.28f-.183f*breath},{.12f,.012f,.34f},34.3f-.32f*high,.032f+.015f*hit);
  set();coat();face();trumpet();button();p.paper(.011f,.017f,.036f);p.print(0,.023f,.006f);
 }
};
