#pragma once
namespace snip {
V saddle=rgb(0x63301b),caramel=rgb(0xa35225),butter=rgb(0xe7ad69),oat=rgb(0xffdda1),tawny=rgb(0xd58e42);
V hide=rgb(0xeea271),pink=rgb(0xf3a28b),black=rgb(0x211b24),chrome=rgb(0xadbcc7),brass=rgb(0xce9143),red=rgb(0xb72027),wine=rgb(0x53181a);
V chose(int i){float k=rnd(i*77+35);return mix(caramel,butter,.14f+.85f*k);}
float wiggle(float f,float k){return cosf(k*f)*expf(-max(0.f,f)*.103f);}
struct Act{
 float f,look,stroke,buzz,cut,lost,blink,shock,follow,grin,cold,bladeY,angle,panic;
 V p;M R;
 Act(float frame):f(frame){
    look=s(8,22,f);
    stroke=s(30,69,f);
    buzz=pulse(20,26,76,79,f)*sinf(f*2.71f);
    cut=s(40,67,f);
    lost=s(74,90,f);
    shock=pulse(53,68,103,120,f);
    follow=s(88,95,f);
    grin=s(119,129,f);
    cold=s(97,111,f);
    blink=max({pulse(50,53,59,63,f),pulse(88,90,92,95,f),pulse(110,112,114,117,f)});
    bladeY=mix(1.743f,3.853f,cut);
    panic=wiggle(f-73,.56f)*s(70,74,f);
    angle=.074f*sinf(.14f*f)*s(36,18,f)-.132f*grin+.045f*panic;
    p={-.076f+.052f*panic,2.088f+.061f*sinf(f*.22f)*s(41,16,f)-.078f*stroke+.143f*lost+.079f*panic-.11f*grin,.04f};
    R=rz(angle)*ry(.035f*panic-.14f*pulse(89,94,99,105,f)+.22f*pulse(100,106,109,114,f))*rx(.083f*look-.138f*shock+.113f*cold-.116f*grin);
 }
 V P(V local)const{return p+R*local;}
 V scalp(float x,float y,float z=0)const{
   float f=sqrtf(max(.0001f,1-sq(x/1.109f)-sq((y-.141f)/1.118f)));
   return {x,y,.899f*f+z};
 }
};
void lock(Stage&d,const Act&a,V start,V end,float radius,V colour,int seed,bool trim=false,int quality=1){
 float lean=bipolar(seed*331+7),phase=tau*rnd(seed*12+6);
 float wave=(.043f+.079f*rnd(seed*5+4))*min(1.f,len(start-end)*1.46f);
 float swing=.075f*sinf(a.f*.23f+phase*.54f)*s(40,27,a.f)+.024f*a.buzz+.086f*a.panic;
 const bool beard=start.y<0;
 float sever=1;
 if(trim&&a.cut>0){
   float gap=start.y+a.p.y-a.bladeY;
   sever=.195f+.805f*sat(gap/(start.y-end.y+.0001f));if(gap<0)sever*=s(-.084f,.017f,gap);
   if(sever<.009f)return;
 }
 auto center=[&](float t){
   float h=t*sever;
   float q=beard?h:sat((h-.195f)/.805f);
   V p=mix(start,end,q);
   p.x+=wave*(sinf(q*6.4f+phase)-sinf(phase))*.74f+swing*q*q;
   p.z+=.116f*sinf(pi*q)+.037f*sinf(7*q+phase)*q;
   p.y+=.038f*sinf(4*q+phase)*q;
   if(trim){
     float z=mix(start.z,1.351f,s(-.031f,.84f,q));
     p.z=z+.129f*sinf(pi*q)+(.074f*lean+.036f*cosf(7*q+phase))*q;
   }
   if(h<.195f&&!beard){
     V k=start+V{trim?-.04f*start.x:-.232f*copysignf(1.f,start.x),-.39f,-.374f};
     V cap=start+V{-.047f*start.x,.164f+.045f*lean,-.269f};
     V arch=start+V{.041f*start.x,.166f,.016f};
     p=bez(k,cap,arch,start,h/.195f);
   }
   return p;
 };
 int n=quality==2?26:quality==1?21:16;
 V curve[30],normal[30];
 for(int j=0;j<=n;j++)curve[j]=center(float(j)/n);
 for(int j=0;j<=n;j++){
   V tangent=curve[min(n,j+1)]-curve[max(0,j-1)];
   normal[j]=norm(V{0,tangent.z,-tangent.y});
 }
 // A distinct clump plus individually curling strands anchored on the cut section.
 if(!control){
   d.grid(HAIR,9,n,[&](float u,float t){
     float q=t*sever,phi=tau*u+1.47f*lean*q;
     float w=radius*(.78f+.32f*sinf(pi*q))*(1-.91f*pow4(q))*(.031f+.969f*s(0,.104f,q));
     int j=int(t*n+.5f);V v=curve[j]+X*(w*cosf(phi))+normal[j]*(.73f*w*sinf(phi));
     return Vertex{a.P(v),colour*(.78f+.21f*q+.12f*cosf(4*phi)),V{u,q,phase}};
   },true);
 }else{
   d.tube(MATTE,n,7,[&](float u){return a.P(center(u));},colour,radius,.031f);return;
 }
 int count=quality==2?8:quality==1?5:2;
 for(int j=0;j<count;j++){
   float phi=tau*rnd(763*seed+11*j+13),loose=.8f+.47f*rnd(j*47+seed+7);
   float v=1.31f*bipolar(72*seed+26*j);
   V c=colour*(.72f+.53f*rnd(j*32+seed*46));
   float r=(.005f+.011f*rnd(812*seed+55*j));
   d.tube(HAIR,n,3,[&](float t){
     float q=t*sever,g=phi+q*v;
     float w=radius*(.94f+.32f*sinf(q*pi))*loose*(1-.66f*pow4(q))*s(0,.068f,q);
     int ix=int(t*n+.5f);V p=curve[ix]+V{w*cosf(g),.024f*q*v+.04f*sin(phase+v)*pow4(q),0}+normal[ix]*(.89f*w*sinf(g));
     return a.P(p);
   },c,r,.0011f);
 }
}
void coat(Stage&d,const Act&a){
 // Back and side coats curl underneath the velvet collar.
 for(int side:{-1,1}){
   float k=float(side);
   V ear=a.P({1.141f*k,.036f,.027f});
   d.ell(HAIR,ear,{.506f,1.002f,.487f},caramel,a.R*rz(-k*.168f),32,.042f);
   for(int j=0;j<51;j++){
      int h=j*7+100+side*67;float u=(j%13)/12.f,v=rnd(h+4);
      float width=.86f+.578f*u+.059f*bipolar(h+1);
      V root{k*width,.65f+.41f*v-.342f*u,.086f+rnd(h+3)*.36f};
      V tip{k*(width+.22f+.19f*bipolar(h+5)), -1.023f+.33f*bipolar(h+7)+.19f*u,.55f+.24f*bipolar(h+9)};
      V c=mix(saddle,chose(h),(.13f+.47f*rnd(h+11))*(1-.31f*u));
      lock(d,a,root,tip,.126f+.033f*rnd(h+6),c,h,false,j%4?0:2);
   }
   // Long locks outside the path of the blade frame the newly bare stripe.
   for(int j=0;j<36;j++){
      int h=57+j*29+111*side;
      float x=.751f+.39f*rnd(h+10);
      float low=.175f*rnd(h+12),top=1.073f-.435f*(x-.75f)+low;
      V root{x*k,top,.334f+.157f*rnd(h+9)};
      V end{k*(x+.143f*bipolar(h+1)+.061f),-.681f-.27f*rnd(h+3),.807f+.081f*bipolar(h+8)};
      lock(d,a,root,end,.108f+.039f*rnd(h+5),mix(chose(h),oat,.094f),h,false,2);
   }
 }
 for(int j=0;j<85;j++){
   int h=j*19+22;float x=.709f*bipolar(h+5);
   float y=1.336f-.148f*x*x+.125f*bipolar(h+6);
   V near{x,y,.417f+.34f*rnd(h+7)};
   V far{x+.119f*bipolar(h+8),-.14f+.211f*bipolar(h+9),1.052f+.21f*rnd(h+2)};
   V col=mix(chose(h),oat,.21f*rnd(h+1));
   lock(d,a,near,far,.093f+.025f*rnd(h+3),col,h,true,j%4?1:2);
 }
 // Fine roots that remain inside the clipper's lane.
 if(a.cut>.02f&&!control)for(int j=0;j<605;j++){
   int h=j*19+937;float x=bipolar(h+3)*.784f,y=.393f+.969f*rnd(h+5);
   if(sq(x/1.109f)+sq((y-.141f)/1.118f)>.999f)continue;
   if(y+a.p.y>a.bladeY)continue;
   V p=a.scalp(x,y,-.003f),n=norm(p-Y*.141f);
   d.bar(HAIR,a.P(p),a.P(p+n*(.017f+.022f*rnd(h+6))+V{-.009f,.009f,0}),.0059f,chose(h)*.77f,4,.0006f);
 }
}
void dog(Stage&d,const Act&a){
 // Separate brow, blunt muzzle, retracting lips and a heavy, dimpled nose.
 d.globe(HIDE,80,54,[&](V q,float u,float v){
   V p=V{0,.141f,0}+q*V{1.109f,1.118f,.899f};
   V col=mix(hide,pink,s(.08f,.53f,q.y));
   float r=s(.14f,.65f,q.z)*bell(q.x*1.67f);
   float folds=s(.29f,.74f,q.y)*s(.96f,.71f,q.y);
   p.z+=r*folds*.019f*sinf(46*q.y+2.21f*sq(q.x));
   return Vertex{a.P(p),col,p};
 });
 d.ell(HIDE,a.P({0,-.409f,.523f}),{.879f,.574f,.6f},hide,a.R,43,.044f);
 for(float i:{-1.f,1.f}){
   V c=a.P({.346f*i,.238f,.868f});
   float stare=pulse(87,93,99,102,a.f)-pulse(99,104,107,112,a.f);
   float fear=s(71,79,a.f)*s(98,93,a.f);
   M G=a.R*ry(.52f*stare-.217f*i*a.grin)*rx(-.63f*fear-.44f*a.grin);
   d.ell(HIDE,c-a.R.z*.078f,{.345f,.354f,.296f},rgb(0xd58d65),a.R,38,.035f);
   d.globe(IRIS,37,26,[&](V q,float u,float v){
      return Vertex{c+G*(q*.277f),V{.45f+.113f*a.shock,.677f+.084f*a.shock,0},q,G*q};
   });
   for(float e:{-1.f,1.f}){
     float wide=(e>0?1.06f:.93f)+.29f*a.shock-(e>0?.73f*a.grin:0.f)*(i>0?.51f:1.f);
     float phi=e*mix(wide,-.024f,a.blink)-.032f;
     auto lid=[&](float u,float v){
       float x=(u-.5f)*pi,y=mix(phi+.12f*i*sinf(x)*a.grin,e*1.89f,v);
       return V{sinf(x),cosf(x)*sinf(y),cosf(x)*cosf(y)}*.291f;
     };
     d.grid(HIDE,32,12,[&](float u,float v){V p=lid(u,v);return Vertex{c+a.R*p,mix(hide,pink,.51f),p};});
     d.tube(HIDE,29,7,[&](float u){return c+a.R*lid(u,0);},rgb(0x653025),.014f);
   }
   V jowl=a.P({i*.308f,-.327f,.949f});
   d.ell(HIDE,jowl,{.396f,.302f,.306f},oat,a.R,25,.036f);
 }
 d.ell(RUBBER,a.P({0,-.591f,1.048f}),{.48f,.198f,.198f},black,a.R,31);
 float tongue=pulse(-6,7,38,53,a.f)+.76f*s(122,134,a.f);
 if(tongue>0){
   V p=a.P({.058f,-.599f-.162f*tongue,1.212f});
   d.ell(HIDE,p,{.168f,.221f*tongue,.084f},rgb(0xf17372),a.R*rz(.233f),25,.031f);
   if(tongue>.13f)d.bar(HIDE,p+a.R*V{-.012f*tongue,.054f*tongue,.084f},p+a.R*V{.023f*tongue,-.111f*tongue,.076f},.0081f*tongue,rgb(0xa8454d),6);
 }
 for(int i=0;i<3;i++){
   float x=.158f*i-.196f;
   d.ell(GLAZE,a.P({x,-.534f+.023f*i,1.249f}),{.073f,.119f,.063f},oat,a.R*rz(.24f*(i-1)),15);
 }
 for(float i:{-1.f,1.f}){
  for(int j=0;j<34;j++){
    int h=453+j*7+int(i)*67;
    float y=-.326f+.177f*bipolar(h+4);
    V p{(.214f+.252f*rnd(h+5))*i,y,1.174f+.075f*bipolar(h+11)};
    V end{p.x+i*(.19f+.34f*rnd(h+7)),p.y-.214f-.45f*rnd(h+8),1.014f+.212f*rnd(h+10)};
    lock(d,a,p,end,.068f+.027f*rnd(h+6),mix(oat,butter,rnd(h+12)),h,false,1);
  }
 }
 V n=a.P({0,-.225f,1.284f});
 d.globe(RUBBER,47,26,[&](V q,float u,float v){
   V p=q*V{.393f,.261f,.26f};p.x*=1+.307f*q.y;
   return Vertex{n+a.R*p,black,p};});
 for(float i:{-1.f,1.f}){
   d.ell(MATTE,n+a.R*V{.19f*i,-.018f,.216f},{.091f,.061f,.031f},rgb(0x090608),a.R*rz(.31f*i),19);
   d.tube(RUBBER,14,6,[&](float u){
      float t=u*pi;
      return n+a.R*V{(.191f+.101f*cosf(t))*i,-.018f+.074f*sinf(t),.223f-.043f*cosf(t)};
   },rgb(0x4b3642),.015f);
 }
}
void chair(Stage&d,const Act&a){
 d.ell(TILE,{0,1.12f,-.855f},{2.143f,1.201f,.414f},wine,{},34);
 for(float i:{-1.f,1.f}){
   d.ell(TILE,{2.018f*i,.738f,-.451f},{.312f,.743f,.561f},red,rz(.217f*i),27);
   d.tube(GOLD,24,10,[&](float u){return V{i*(2.035f+.148f*sinf(u*pi)),1.056f-u*1.45f,.107f+.34f*u};},brass,.086f);
   d.ell(TILE,{2.147f*i,.584f,.422f},{.289f,.184f,.833f},wine,{},27);
   d.bar(GOLD,{2.147f*i,-.32f,.85f},{2.147f*i,.554f,.85f},.078f,brass,12);
 }
 d.grid(CAPE,197,27,[&](float u,float v){
   float phi=tau*u;
   float g=.63f+1.45f*powf(v,.67f)+.068f*sinf(14*phi+3*v)+.037f*cosf(33*phi);
   V p={g*cosf(phi),1.439f-1.91f*v+.139f*sinf(v*pi)+.059f*cosf(13*phi)*v,1.021f*g*sinf(phi)};
   p.y+=.032f*a.panic*sinf(33*phi);
   return Vertex{p,oat,V{u,v,0}};
 },true);
 d.ring(CLOTH,{0,1.331f,0},rx(.5f*pi),.716f,.101f,oat,48,9);
}
void clippers(Stage&d,const Act&a){
 float enter=s(16,38,a.f),leave=s(68,86,a.f);
 float f=a.f;
 float pivot=1.43f*s(59,68,f);
 V top{a.p.x+.009f*a.buzz, mix(-.99f,a.bladeY,enter),1.58f+.18f*(1-enter)-.45f*s(39,52,f)-.62f*s(56,68,f)};
 top.x+=2.37f*(1-enter)+5.8f*leave;
 top.y-=.72f*leave;
 top.z+=.51f-.33f*enter+.7f*leave;
 M R=rz(-.51f*(1-enter)-.59f*leave)*rx(-.29f-pivot*.72f);
 auto P=[&](V q){return top+R*q;};
 if(leave<1&&enter>0){
   // Bevelled lacquer motor housing with a fluted steel blade carriage.
   d.globe(TILE,35,27,[&](V q,float u,float v){
     V k=V{.421f*spow(q.x,.64f),.738f*spow(q.y,.64f)-1.006f,.284f*spow(q.z,.67f)+.147f};
     k.x*=1+.16f*q.y+.11f*s(.09f,.69f,q.y);
     return Vertex{P(k),red,k};
   });
   // The comb stays full width. The narrow drive leaves the fresh cut
   // exposed along either side, even before the motor clears the brow.
   lathe::box(d,STEEL,P({0,-.177f,.027f}),{.72f,.085f,.126f},chrome,R);
   lathe::box(d,STEEL,P({0,-.311f,.027f}),{.431f,.116f,.124f},chrome,R);
   lathe::box(d,METALDARK,P({0,-.187f,.167f}),{.678f,.046f,.041f},black,R);
   for(int i=0;i<25;i++){
     V p{-.713f+i*.0594f,-.071f,0};
     lathe::box(d,STEEL,P(p),{.018f,.091f,.077f},chrome,R);
     lathe::box(d,STEEL,P(p+V{a.buzz*.019f,-.033f,.071f}),{.017f,.091f,.041f},rgb(0xfff5dd),R);
   }
   for(float x:{-.59f,.59f})lathe::bolt(d,P({x,-.194f,.218f}),R,.061f,brass,.27f);
   for(int j=0;j<4;j++){
     float y=-.66f-.104f*j;
     d.tube(STEEL,16,6,[&](float u){float x=(u-.5f)*.678f;return P({x,y,.437f-.438f*x*x});},chrome,.017f);
   }
   d.ell(RUBBER,P({.01f,-1.30f,.452f}),{.139f,.197f,.041f},black,R,21);
   d.ell(GLAZE,P({.01f,-1.261f,.483f}),{.078f,.112f,.022f},rgb(0x55b6a3),R,17);
   // Side-entry strain relief leads the cord along the lifting arm.
   V socket=P({.225f,-1.56f,.16f});
   V boot=socket+R*V{.238f,-.122f,.067f};
   d.bar(RUBBER,socket,boot,.096f,black,14,.071f);
   float swing=s(46,63,f);
   d.tube(RUBBER,36,8,[&](float u){
      return bez(boot,boot+R*V{.49f+.55f*swing,-1.04f+.72f*swing,0},boot+V{2.26f,-1.47f+.72f*swing,0},{4.8f,-.43f,1.65f},u);
   },black,.057f);
   V axis=P({.298f,-1.328f,.042f});
   V hinge={2.13f+2.16f*leave+1.261f*(1-enter),.77f+1.223f*a.cut,1.819f};
   // Articulated mechanical arm bolted to a chromed pedestal.
   for(V end:{axis,V{4.41f,-.55f,.941f}}){
     d.bar(STEEL,hinge,end,.096f,chrome,12);
     d.bar(METALDARK,hinge,mix(hinge,end,.76f),.172f,rgb(0x235366),14,.146f);
     M m=orient(end-hinge);
     for(int j=0;j<3;j++) d.ring(GOLD,mix(hinge,end,.71f-.07f*j),m,.145f,.014f,brass,19,6);
   }
   d.ell(STEEL,hinge,{.282f,.282f,.21f},chrome,{},23);
   lathe::bolt(d,hinge+Z*.191f,{},.14f,brass,a.cut*1.73f);
   lathe::bolt(d,axis,R,.117f,brass);
 }
 // Each sheared group tumbles individually under gravity in front of the casing.
 for(int i=0;i<160;i++){
   int h=i*37+55;float t0=42+18*rnd(h+1),dt=(f-t0)/24;
   if(dt<=0||dt>.88f)continue;
   float x=.624f*bipolar(h+2);
   V p={a.p.x+x+(x+.499f*bipolar(h+3))*dt*2.86f,1.84f+s(40,67,t0)*2.18f+.23f*dt-8.8f*dt*dt,1.41f+2.34f*dt+.31f*rnd(h+4)};
   if(p.y<-.27f)continue;
   float v=.35f+.21f*bipolar(h+5),angle=dt*14*bipolar(h+6);
   V col=chose(h);
   M m=rz(angle)*rx(dt*9);
   d.loft(HAIR,7,4,[&](float u){
     V q={.104f*sinf(5*u)*u,-v*u,0};float r=(.012f+.023f*rnd(h+7))*(1-.86f*u);
     return Vertex{p+m*q,col,gray(r)};
   });
 }
}
void salon(Stage&d,float f){
 // Mint tile, an arch of dressing lamps, old bottles and a spinning barber pole.
 lathe::box(d,MATTE,{0,1.8f,-4.41f},{8,5,.11f},rgb(0x235062));
 for(int j=0;j<9;j++)for(int i=0;i<15;i++){
   V p{(i-7)*.92f,.68f*j-.32f,-4.218f};
   V co=mix(rgb(0x165160),rgb(0x428e8e),rnd(j*53+i));
   lathe::box(d,TILE,p,{.448f,.329f,.029f},co);
 }
 for(int i=-1;i<=1;i++){
   float x=3.917f*i;
   V p{x,2.667f,-3.91f};
   d.ell(MATTE,p,{1.439f,2.019f,.143f},rgb(0x112a3b),{},33);
   for(float gap:{0.f,.11f}){
     d.tube(GOLD,55,8,[&](float u){
       return p+V{(1.42f+gap)*cosf(tau*u),(2.01f+gap)*sinf(tau*u),.14f};
     },brass,.051f);
   }
   for(int j=0;j<16;j++){
     float t=tau*j/16;
     V b=p+V{1.466f*cosf(t),2.04f*sinf(t),.21f};
     d.ell(BRIGHT,b,gray(.104f),rgb(0xffd595)*(1.07f+.12f*rnd(63*i+j)),{},11);
   }
 }
 lathe::box(d,WOOD,{0,.78f,-2.84f},{7.17f,.141f,.514f},rgb(0x61332b));
 lathe::box(d,MATTE,{0,.02f,-2.96f},{7,.69f,.42f},rgb(0x361c22));
 for(int i=0;i<18;i++){
    float x=(i-8.55f)*.529f;
    V p{x,.926f,-2.82f+.07f*bipolar(i+7)};
    float height=.356f+.491f*rnd(i+3);float r=.148f+.063f*rnd(i+71);
    V col=mix(rgb(0x13878d),rgb(0xd06538),rnd(i*33+3));
    d.ell(TILE,p+Y*(height*.47f),{r,.58f*height,r},col,{},15);
    d.bar(GLAZE,p+Y*height*.91f,p+Y*height*1.23f,.48f*r,col,12);
    d.bar(GOLD,p+Y*height*1.16f,p+Y*height*1.25f,.68f*r,brass,9);
    d.bar(MATTE,p+Y*height*.27f,p+Y*height*.619f,r*1.01f,rgb(0xe8b784),15);
 }
 V p={-3.573f,2.73f,-2.27f};
 for(float i:{-1.f,1.f}){
   d.ell(STEEL,p+Y*i*.904f,{.362f,.271f,.357f},chrome,{},23);
   d.ring(METAL,p+Y*i*.814f,rx(.5f*pi),.35f,.071f,brass,23,7);
 }
 d.grid(TILE,42,100,[&](float u,float v){
   float a=u*tau;
   V q{.31f*sinf(a),1.64f*(v-.5f),.31f*cosf(a)};
   float stripe=frac(u+3.19f*v-f/125.f);
   V c=stripe<.33f?rgb(0xd9222f):stripe<.52f?rgb(0x275281):oat;
   return Vertex{p+q,c,q};},true);
}
}
void barber(Stage&d){
 float f=d.frame;
 snip::Act a(f);
 d.view({.412f-.82f*s(21,105,f),2.31f,9.83f},{0,1.94f+.14f*s(36,76,f),0},7.26f-.927f*s(72,108,f),{0,2,1.02f},40.f,.006f);
 d.sun({-.7f,.97f,.81f},{0,1.8f,.3f},8.42f);
 d.sky=rgb(0xb1dcf5);d.ground=rgb(0xcf8363);d.key={1.17f,.89f,.72f};d.edge={.64f,.53f,.34f};
 d.ambient=.263f;d.fill=.132f;d.fogColour=rgb(0x194552);d.fogStart=1.12f;d.fogEnd=7;d.fogAmount=.548f;
 d.vignette=.604f;d.exposure=1.01f;d.bloom=.051f;d.keep=.801f;d.softness=.112f;
 snip::salon(d,f);snip::chair(d,a);snip::dog(d,a);snip::coat(d,a);snip::clippers(d,a);
}
