namespace B{
const V ink=rgb(0x181826),fur=rgb(0xfff2d8),rose=rgb(0xf27a77),gold=rgb(0xffb960),plum=rgb(0x620d39),cream=rgb(0xf7ead7);
struct Coat{
 Stage& d;float f;Prop h;
 float radius(float x,float a)const{
   return 1.004f+.057f*sn(3.7f*x+2*sn(a)+.44f*sn(f*.064f))+.032f*sn(7*a+.92f*x)+.095f*bell(x,.71f,.18f)-.081f*bell(x,.29f,.25f);}
 V cloth(float x,float a,float s=0)const{
   return V{x,0,0}+(Y*sn(a)+Z*cs(a))*(radius(x,a)+s);
 }
 void base(){
  d.grid(CLOTH,125,80,[&](float u,float v){float x=7.9f*u-7.1f,a=tau*v;
   return Vertex{h(cloth(x,a,-.019f)),ink*.36f,{x,a,0}};},false,true);
  d.grid(CLOTH,16,80,[&](float u,float v){float x=1.33f*u-.53f,a=tau*v;
   return Vertex{h(cloth(x,a,-.11f)),rgb(0x320e25)*(.3f+.7f*u),{x,a,0}};},false,true);
  d.grid(CLOTH,6,64,[&](float u,float v){
   float a=tau*v;return Vertex{h(cloth(-.36f,a)*u+X*(-.36f)*(1-u)),rgb(0x140712),{u,a,0}};},false,true);
  // Silk cuff with couched gold zigzag.
  d.grid(SILK,23,128,[&](float u,float v){float x=.38f+.42f*u,a=tau*v;V q=cloth(x,a,.003f);
   return Vertex{h(q),rgb(0x731d35),{x,a,0}};},false,true);
  for(float a:{.39f,.461f,.713f,.80f}){
    h.pipe(METAL,[&](float u){return cloth(a,u*tau,.026f);},a==.80f?.069f:.025f,gold,120,10);
  }
  for(int i=0;i<2;i++)h.pipe(THREAD,[&](float u){float a=u*tau,x=.592f+.091f*cs(21*a+pi*i);
   return cloth(x,a,.02f);},.012f,gold,368,6);
  for(int i=0;i<42;i++)h.egg(GLAZE,cloth(.59f,tau*i/42,.026f),{.035f,.035f,.035f},cream,{},10);
 }
};
struct Hare{
 float phase,hop,x,y,twist;
 Hare(float f){
   x=-4.51f+5.80f*sat((f-9)/88.f);phase=(x+4.51f)/1.96f*tau;
   hop=.5f-.5f*cs(phase);
   y=-.16f+.315f*hop;twist=sn(phase)*.15f;
 }
 float body(float a,float b)const{
   V p=rz(-twist)*V{a-x,b-y,0};
   float r=10;
   auto piece=[&](float x,float y,float w,float h,float spin=0){
    V local=rz(-spin)*(p-V{x,y,0});float t=sqrtf(sq(local.x/w)+sq(local.y/h));
    r=min(r,(t-1)*min(w,h));};
   piece(-.14f,.016f,.506f+.061f*hop,.261f-.045f*hop,.03f);piece(-.44f,-.057f,.306f,.292f,-.31f);
   piece(-.75f,.038f,.132f,.133f);
   piece(.40f,.116f,.24f,.229f);piece(.55f,.084f,.145f,.13f,-.14f);
   piece(.206f,-.025f,.151f,.273f,-.72f);
   for(float k:{-1.f,1.f}){
    float angle=.45f+.21f*k+.19f*sn(phase-.62f*k)+.21f*hop;
    piece(.356f-.321f*cs(angle),.27f+.278f*sn(angle),.364f,.078f,-angle);
    float sw=hop+.13f*sn(phase+k);
    piece(-.47f-sw*.25f,-.22f+.085f*sw+.045f*k,.226f+.12f*sw,.065f,.38f-.43f*hop+.14f*k);
    piece(.198f+sw*.26f,-.236f+.14f*sw+.045f*k,.229f+.113f*sw,.054f,-.27f+.28f*hop+.13f*k);
   }
   return max(r,.052f-len(p-V{.448f,.179f,0}));
 }
};
// Each disc rocks on a diameter through the two stitch holes. Store the exposed side in the local texture.
void spangles(Coat h){
 auto& d=h.d;
 Hare hare(h.f);
 for(int j=-31;j<=34;j++)for(int i=0;i<117;i++){
   int id=i*113+j*1217;
   float a=.050f*j,x=.35f-.056f*i+.028f*(j&1);
   float value=hare.body(x,a-.008f);
   float flip=pi*s(.048f,-.046f,value)*s(8,18,h.f);
   float hand=s(4,33,h.f)*2.04f-3.63f;
   float ripple=bell(x,hand,.28f)*bell(a,.35f,.46f)*s(56,22,h.f);
   float tilt=flip+.061f+.062f*bipolar(id+1)+.23f*ripple;
   V v=h.h(h.cloth(x,a,.024f+.005f*bipolar(id+9)));
   V axis=norm(h.cloth(x+.02f,a)-h.cloth(x-.02f,a)),side=norm(h.cloth(x,a+.021f)-h.cloth(x,a-.021f));
   V normal=norm(cross(axis,side));
   side=cross(normal,axis);
   V e=h.h.R*(side*cs(tilt)+normal*sn(tilt)),f=h.h.R*(normal*cs(tilt)-side*sn(tilt)),g=h.h.R*axis;
   V col=ink*(.74f+.32f*rnd(id+5));
   float white=cosf(flip)<0;
   int o=d.verts.size();
   d.verts.push_back({v,col,{0,0,white},f});
   for(int k=0;k<12;k++){
     float u=cs(tau*k/12),w=sn(tau*k/12);V edge=(g*u+e*w);
     d.verts.push_back({v+edge*.0358f+f*.0032f,col,{u,w,white},norm(f-edge*.132f)});
     d.faces.push_back({o,o+1+k,o+1+(k+1)%12,SPANGLE});
   }
 }
}
void glove(Coat c){
 float f=c.f;
 float hit=s(0,14,f),sweep=s(4,33,f),lift=s(26,51,f);
 if(f>60)return;
 float hand=sweep*2.04f-3.63f;
 Prop g=c.h.sub(c.cloth(hand,.27f,.062f+.25f*(1-hit)+.51f*lift)+Y*(3.1f*lift),rz(.49f-.33f*sweep+.3f*lift)*rx(.12f));
 // White glove enters palm down, the leading fingers reaching for separate contact points.
 V wrist{-.42f,1.09f,.101f},palm{-.183f,.67f,.011f};
 g.limb(CLOTH,wrist,wrist+V{-.52f,1.61f,-.29f},.318f,.52f,ink);
 g.limb(SILK,wrist-Y*.128f,wrist+Y*.29f,.241f,.311f,cream);
 g.ring(METAL,wrist+Y*.143f,rx(pi*.5f),.282f,.032f,gold);
 g.egg(CLOTH,palm,{.365f,.503f,.205f},cream,rz(.42f),34,.013f);
 for(int j=0;j<4;j++){
   float k=j-1.5f;
   float x=k*.161f;
   V root{-.09f+x,.458f-.051f*abs(k),.036f},knuckle=root+V{.052f+.031f*k,-.227f,.014f};
   V tip{x*1.26f+.043f,.01f+sq(k)*.055f+.063f*sn(f*.17f+j)*lift,.052f-.07f*cosf(sweep*pi)};
   float r=.092f-.007f*abs(k);
   g.shape(CLOTH,root,tip,[&](float u){
    V center=bez(root,knuckle,tip,u);float rad=r*(.99f+.064f*sn(11*u))*sqrtf(max(.0f,min(1.f,(1-u)*5)));
    return Vertex{center-mix(root,tip,u),cream,gray(rad)};},X,23,16);
   g.pipe(THREAD,[&](float u){return bez(root,knuckle,tip,u*.82f)+Z*r;},.006f,rgb(0xe1c9ae),9,5);
 }
 g.limb(CLOTH,{.01f,.73f,-.045f},{.29f,.524f,-.11f},.163f,.12f,cream);
 g.limb(CLOTH,{.247f,.557f,-.114f},{.42f,.316f,-.23f},.134f,.088f,cream);
 for(int j=-1;j<2;j++)g.pipe(THREAD,[&](float u){return V{-.324f+.249f*u+.14f*j,.915f-.42f*u,.177f+.048f*sn(pi*u)};},.008f,rgb(0xe1c9ae),12,6);
}
void solid(Coat c){
 float f=c.f;
 if(f<77)return;
 float go=s(78,116,f),rise=s(100,124,f),turn=s(114,138,f),blink=bell(f,131,1.31f);
 float scale=s(77,86,f);
 Prop b=c.h.sub({-.259f+1.879f*go,-.16f+.18f*rise+.026f*sn((f-120)*.31f)*rise,.026f+.105f*go},ry(1.18f-.58f*turn)*rx(-.18f+.16f*rise)*rz(-.075f-.064f*turn));
 // Neck stays attached to the dark cuff.
 c.h.limb(CLOTH,{.21f,-.19f,.036f},{-.17f+1.67f*go,-.082f,.212f},.568f*scale,.422f*scale,fur,X);
 // Two paws curl around the lower rim at different times.
 for(float k:{-1.f,1.f}){
   float grab=s(98+k*4,119+k*4,f);
   Prop paw=c.h.sub({.166f+.822f*grab,-.46f-.14f*grab,k*.428f},ry(-.08f*k)*rz(-.48f*grab));
   paw.egg(CLOTH,{-.119f,.023f,0},{.349f,.194f,.172f},fur);
   for(int j=0;j<3;j++)paw.egg(THREAD,{.137f,.016f,.086f*(j-1)},{.128f,.134f,.064f},fur,rz(-.08f),18);
   paw.egg(THREAD,{.036f,.155f,-.103f*k},{.126f,.077f,.081f},fur);
 }
 for(float side:{-1.f,1.f}){
   auto ear=b.sub({side*.215f,.244f,-.067f},rx(.05f+1.04f*(1-rise)-.22f+.17f*sn(f*.33f+side)*s(106,140,f))*rz(-side*(.23f+.112f*sn(f*.22f))));
   c.d.grid(THREAD,32,46,[&](float u,float v){
     float a=tau*u,r=sqrtf(max(.0002f,sn(pi*v))),w=.187f*r*(.82f+.235f*v);
     float x=w*sn(a),y=v*1.22f,z=.117f*r*cs(a)-.074f*pow8(sat(cs(a)))*r+.18f*v*v*v+.046f*sn(v*6+f*.26f);
     V p=V{x,y,z}*scale;
     V local=c.h.R.inv(ear(p)-c.h.o);
     float flatten=(1-s(.851f,1.54f,local.x));
     float clampRadius=1-.41f*flatten;
     local.y*=clampRadius;
     local.z*=1-.14f*flatten;
     return Vertex{c.h(local),mix(fur,rose,s(.66f,.81f,cs(a))*pulse(.04f,.18f,.84f,.98f,v)),p};
   },true);
 }
 auto& d=c.d;
 d.globe(CLOTH,44,28,[&](V u,float x,float y){
   V q=u*V{.514f*(1-.095f*u.y),.53f,.509f}*scale;
   q.z+=.122f*sq(sat(u.z))*(1-u.y)*scale;return Vertex{b(q),fur,q};
 });
 for(float k:{-1.f,1.f}){
   Prop g=b.sub({k*.272f,.081f,.444f},ry(.47f*k));
   g.egg(CLOTH,{0,.016f,-.037f},{.145f,.18f,.078f},rgb(0xdbb589));
   g.egg(EYE,{0,.015f,.004f},{.114f,.141f*(1-blink*.91f),.088f},rgb(0x2c1721));
   g.egg(BRIGHT,{-.028f,.073f*(1-blink),.083f},{.031f,.031f*(1-blink*.96f),.021f},rgb(0xfff4c6));
   b.egg(THREAD,{.159f*k,-.128f,.552f},{.197f,.145f,.137f},fur);
   for(int j=0;j<4;j++)b.pipe(THREAD,[&](float u){
    return V{k*(.198f+.542f*u),-.106f+.044f*(j-1.5f)*(1+2*u)-.063f*u*u+.016f*sn(f*.53f+j)*u,.647f+.041f*sn(4*u)-.161f*u};
   },.0064f,cream,19,5,.002f);
   b.pipe(CLOTH,[&](float u){return V{k*.16f*u,-.204f-.041f*sn(pi*u),.607f+.01f*cs(pi*u)};},.013f,ink);
 }
 b.egg(GLAZE,{0,-.066f+.013f*sn(f*.73f),.681f},{.085f,.053f,.062f},rose,{},28);
}
void wings(Stage&d){
 d.grid(SILK,230,6,[&](float u,float v){float x=27*u-13.5f,z=-4.51f+.411f*sn(x*4)+.05f*sn(19*x);return Vertex{{x,v*14-7,z},plum*(.75f+.32f*sn(3*x)),{x,v,z}};});
 for(int j=0;j<2;j++)for(int i=0;i<33;i++){
   float x=i*.74f-11,y=(j?1.f:-1.f)*(1.89f+.77f*cs(.72f*x));
   d.ell(LAMP,{x,y,-3.84f},{.121f,.121f,.121f},rgb(0xffb65a)*1.4f,{},10);
 }
}
void shoot(Stage&d){
 float f=d.frame,p=s(12,106,f),q=s(80,140,f),a=s(97,127,f);
 V target{-2.63f+3.87f*p+.14f*q,-.065f+.146f*q,.36f};
 d.view(target+V{2.f+1.48f*q,.94f-.36f*q,7.2f-1.32f*q},target,5.34f-.39f*p-.19f*q,target+Z*(.52f-.38f*q),30,-.087f+.115f*q);
 d.keep=.54f;d.sun({-.47f,1,.94f},target,6.4f);
 d.ground=rgb(0xd96c79);d.sky=rgb(0x94d7e5);d.key={.76f,.66f,.56f};d.ambient=.29f;d.fill=.142f;d.edge={.49f,.26f,.16f};
 d.fogColour=rgb(0x511528);d.fogAmount=.37f;d.fogEnd=8;d.grain=1.31f;d.bloom=.08f;
 wings(d);
 Coat c{d,f,Prop{d,{0,-.239f-.19f*a,.012f},rz(-.04f+.092f*sn(f*.048f))*rx(.04f*sn(.093f*f))}};
 c.base();spangles(c);glove(c);solid(c);
}
}
