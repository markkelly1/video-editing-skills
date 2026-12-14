namespace C{
const V fired=rgb(0xc85e36),mud=rgb(0x9c402e),raw=rgb(0xe77239),lining=rgb(0xf5d79b),charcoal=rgb(0x231a2c);
const V skin=rgb(0x92402a),lapis=rgb(0x0c4971),sea=rgb(0x11aead),indigo=rgb(0x152046),bronze=rgb(0xce8231),cream=rgb(0xffe9bd);
constexpr float lift=.493f,R=2.446f,step=.429f;
V out(float a){return {cs(a),0,sn(a)};}
M basis(float a){return ry(-a);}
float height(float a){return a*lift/tau+.012f*sn(a*8)+.008f*cs(a*13);}
float course(float i){return ((i-8)*step-.553f)/R;}
float speed(float f){
 if(f<79)return f/11.f;
 float a=sat((f-79)/18.f);
 return (79+18*a-9*a*a)/11.f;
}
float settle(float f){return s(74,102,f);}
float away(float f){return s(105,145,f)*3.92f;}
struct Man{
 float f,g,lay,exit,turn,bend,a,y,waist;
 V foot[2],hip,chest,head,hand[2];
 M body,shoeDir[2];
 Man(float f):f(f),g(speed(f)),lay(settle(f)),exit(away(f)),turn(s(96,121,f)*1.56f),bend(lay*(1-s(102,118,f))),a(course(g)),y(height(a)){
    float distance=max(0.f,exit-.28f)*.403f;
    float shift=.024f*sn((g+exit)*pi);
    float bob=.049f*sq(sn((g+exit)*pi))*(1-bend);
    float x=R+distance+shift;
    float z=.049f*exit;

    body=basis(a)*ry(turn);
    float y0=mix(y,.031f,s(.3f,.93f,exit));
    waist=.607f+bob-.258f*bend;
    hip=basis(a)*V{x+.147f*bend,y0+waist,z};
    V lean=V{-.249f*bend,.426f-.235f*bend,.102f+.167f*bend};
    chest=hip+body*lean;
    head=chest+body*V{.029f-.087f*bend,.201f-.024f*bend,.018f+.055f*bend};
    for(int j=0;j<2;j++){
      float side=2*j-1;
      float p=floorf((g+j)*.5f)*2-j,delta=g-p;
      float stepU=s(.978f,1.97f,delta);
      float anchor=p+.5f+2*stepU,theta=course(anchor);
      V initial=basis(theta)*V{R+side*.104f,height(theta)+.055f+.143f*sn(pi*stepU),0};
      float last=floorf(.5f*(exit+j))*2-j;
      float v=s(.933f,1.98f,exit-last);
      float travel=(last+.5f+2*v-.28f)*.403f;
      V final=basis(course(8))*V{R+travel,mix(height(course(8)),.031f,s(.06f,.48f,travel))+.074f+.141f*sn(pi*v),-side*.111f+.052f*max(0.f,last+.5f+2*v)};
      float leave=s(101+j*9,110+j*8,f);
      shoeDir[j]=basis(theta)*ry(1.56f*leave);
      foot[j]=mix(initial,final,leave)+Y*(.077f*sn(pi*leave));
      V free=hip+body*V{side*.234f,-.181f,-side*.253f*cs(pi*exit)};
      float q=lay,wr=.429f-.182f*j;
      float radial=2.112f-.167f*q-.108f*sn(pi*q);
      float slope=(1.029f+waist-.607f-.189f*sq(wr/.553f))*(1-q);
      float centre=y+mix(.264f,.197f,q)+slope;
      float r=mix(.146f,.282f,q)+.026f;
      float gripAngle=j?mix(-.819f,.387f,q):mix(3.384f,6.997f,q);
      V carry=out(a+wr/R)*(radial+r*cs(gripAngle))+Y*(centre+r*sn(gripAngle));
      hand[j]=mix(carry,free,s(100,118,f));
    }
 }
};
float widthNoise(float a){return .029f*sn(a*11.6f)+.012f*cs(a*29.2f)+.007f*sn(61.27f*a);}
void pot(Stage&d,const Man&m){
 // The last top tread is left broad. Its lower turns are pinched into each other along their outer halves.
 if(control){
    // The comparison is one uninterrupted wall meeting the same top tread.
    d.grid(ADOBE,232,68,[&](float u,float v){
        float a=(u-1)*tau,y=height(a)-.09f-11.6f*v;
        float r=1.59f-.98f*s(-.45f,-9.29f,y);
        V col=fired*(1-.78f*s(-1.1f,-9.f,y));
        return Vertex{out(a)*r+Y*y,col,{a*2.06f,y,.016f}};
    },false);
 }
 for(int j=0;j<(control?1:24);j++){
   int count=j==0?489:j<5?288:j<12?182:121;
   d.grid(ADOBE,count,j==0?66:j<5?24:16,[&](float u,float v){
      float a=(u-1-j)*tau,b=v*tau;
      float inner=s(.12f,-.76f,cs(b)),top=s(.09f,.93f,sn(b));
      float rhythm=widthNoise(a);
      float q=spow(cs(b),.669f);
      float h=spow(sn(b),.671f);
      float y=height(a)-.261f;
      float radius=2.221f+(.602f+rhythm)*q;
      float irregular=noise2(a*23.7f,5*v);
      radius+=.007f*irregular;
      float inside=bell(b,2.71f,.231f);
      radius-=inside*(.029f+.013f*sn(a*19));
      float offset=.268f*h+.01f*irregular+.009f*sn(a*15.1f+v*7.9f);
      if(j==0)offset=mix(offset,.261f-.008f*abs(q)+.003f*irregular,s(1,.51f,abs(q))*top);
      float pressure=bell(radius,R,.219f)*bell(a,m.a,.186f)*top;
      float stamp=0;
      if(j==0){
       float part=(a*R+.553f)/step+8;
       float side=(int(floorf(part))&1)?1.f:-1.f;
       float x=(radius-R-.104f*side)/.081f;
       float z=(frac(part)-.5f)*step;
       float age=s(-.623f,-.238f,m.g-part);
       float heel=bell(x)*bell((z+.063f)/.055f);
       float toe=bell(x*.89f)*bell((z-.073f)/.096f);
       stamp=(toe+heel)*age*top;
       offset-=stamp*.036f;
       offset+=.016f*age*top*bell(abs(x),1.46f,.49f)*bell(z/.131f);
      }
      if(j==0){offset-=.017f*pressure;radius+=.026f*pressure;}
      float join=s(-.107f,0.f,a);
      radius=mix(radius,1.939f+.286f*spow(cs(b),.812f),join);
      offset=mix(offset,-.032f+.235f*spow(sn(b),.815f),join);
      float depth=s(-1.1f,-9.f,y);
      float seam=.106f*pow4(abs(h))*inner;
      float flat=control?(j>0?1.f:1-top)*s(.183f,-.167f,q):0;
      radius=mix(radius,1.603f,flat);
      radius-=.98f*s(-.45f,-9.29f,y);
      offset=mix(offset,.263f*h,flat);
      V col=mix(fired,mud,.316f+.208f*sn(2.073f*a)+.039f*rhythm);
      col=mix(col,fired,flat)*(1-.281f*stamp);
      col=col*((1-.78f*depth)*(.996f-seam*(1-flat)+.036f*irregular));
      return Vertex{out(a)*radius+Y*(y+offset),col,{a*2.06f,mix(v*1.81f,y+offset,flat),.016f}};
   },false,true);
 }
 d.grid(MOSAIC,266,48,[&](float u,float v){
    float r=2.741f+5.167f*v,a=u*tau;
    V p=out(a)*r+Y*(.031f+.008f*noise2(11*a,16*v)-.017f*sq(sn(54*a)));
    return Vertex{p,lining,p};
 },true);
 d.grid(ADOBE,254,10,[&](float u,float v){
    V p=out(u*tau)*2.741f+Y*(.039f-1.22f*v);
    return Vertex{p,mud,{u*14,v,0}};
 },true);
 for(int i=0;i<96;i++){
    float a=tau*rnd(HY*i),v=rnd(HX*i);
    float r=2.881f+.251f*v;
    float size=.009f+.047f*sq(rnd(HZ*i));
    if(a>5.858f)continue;
    d.ell(GROG,out(a)*r+Y*.042f,{size,.481f*size,.801f*size},i%4?mud:lining,ry(12*a),9,.266f);
 }
}
void rope(Stage&d,const Man&m){
 // A moving saddle. Behind it the wet roll slumps and widens as its load transfers to the lower course.
 float front=m.a+.568f/R;
 d.grid(ADOBE,38,548,[&](float v,float u){
   // Attach the earthen pigment to material angle through the moving saddle.
   float a=mix(-tau,front,u);
   float delta=R*(a-m.a);
   float x=s(-1.93f,.015f,delta),free=x*(1-m.lay);
   float wobble=.038f*sn(a*17)+.012f*sn(32*a);
   float support=1.029f+m.waist-.607f;
   float rise=(support*x-.157f*sn(pi*x)-.189f*sq(max(0.f,delta/.553f)))*(1-m.lay);
   float rad=mix(1.948f+.436f*wobble,2.109f,free)-.108f*sn(pi*m.lay)*x;
   float r=mix(.282f+.41f*wobble,.146f,free);
   float h=mix(.229f+.279f*wobble,.147f,free);
   float tip=sat((front-a)/.06f);
   float innerY=height(a)+mix(.197f,.264f,free);
   float k=v*tau;
   float lump=.009f*noise2(a*31,v*8);
   V centre=out(a)*rad+Y*(innerY+rise);
   float seal=.5f+.5f*cs(3*k+12.7f*a);
   float side=(r+lump)*spow(cs(k),.831f);
   float level=(h+lump)*spow(sn(k),.816f);
   float bevel=sqrtf(max(.00000001f,1-sq(1-tip)));
   centre+=basis(a).z*(.068f*(1-tip));
   V pos=centre+bevel*(out(a)*side+Y*level);
   V colour=mix(raw,fired,.198f+.136f*sn(5*a)+.201f*seal);
   return Vertex{pos,colour,{a*2.1f,1.27f*v,.529f+.386f*free}};
 },true);
}
void mason(Stage&d,const Man&m){
 M B=m.body;Prop base{d,m.hip,B};
 V hip=m.hip,chest=m.chest;
 V upright=norm(chest-hip);
 M shoulders=orient(B.z,upright);
 Prop bust{d,chest,shoulders};
 base.egg(CLOTH,{},{.178f,.137f,.156f},indigo,{},24);
 for(int j=0;j<2;j++){
   float k=j*2-1;
   V anchor=hip+B.x*(k*.084f),foot=m.foot[j];
   V knee=lk(anchor,foot,.341f,.345f,B.z+B.x*(k*.195f));
   Prop world{d};
   world.limb(CLOTH,anchor,knee,.108f,.086f,lapis,B.x,.18f,19);
   world.limb(CLOTH,knee,foot,.092f,.054f,indigo,B.x,.21f,16);
   d.ell(CLOTH,knee,{.09f,.09f,.102f},lapis,B,17);
   Prop shoe{d,foot,m.shoeDir[j]};
   shoe.box(GROG,{0,-.047f,.039f},{.076f,.03f,.143f},charcoal,.43f,18);
   shoe.egg(GROG,{0,-.013f,.032f},{.077f,.062f,.146f},rgb(0x7b3423),rx(.07f),18);
   shoe.box(CLOTH,{.002f,.019f,-.015f},{.063f,.051f,.079f},lining,.569f,15);
   V shoulder=chest+shoulders.x*(k*.167f)-upright*.065f;
   V hand=m.hand[j];
   V elbow=lk(shoulder,hand,.302f,.308f,B.x*k*.46f-Y*1.08f+B.z*.175f);
   V hold=hip+B*V{-.225f-.163f*m.lay,.193f-.269f*m.lay,.197f};
   if(!j)elbow=mix(elbow,hold,1-s(.55f,.98f,m.lay));
   d.ell(CLOTH,shoulder,gray(.099f),lapis,B,18);
   world.limb(CLOTH,shoulder,elbow,.091f,.081f,lapis,B.x,.18f,20);
   world.limb(CAST,elbow,hand,.066f,.054f,skin,B.x,.143f,17);
   world.egg(CLOTH,elbow,gray(.079f),lining,{},18);
   M sleeve=orient(hand-elbow);
   world.ring(METAL,mix(elbow,hand,.743f),sleeve,.058f,.012f,bronze,23);
   world.egg(CAST,hand,{.062f,.048f,.076f},skin,sleeve,17);
   for(int t=0;t<4;t++)
      world.egg(CAST,hand+B*V{k*.028f,.017f*t-.019f,.051f},{.042f,.013f,.024f},skin,B,9);
 }
 d.loft(CLOTH,30,28,[&](float u){
   float x=cue(u,{{0,.204f},{.286f,.149f},{.819f,.202f},{1,.091f}});
   V col=u<.082f?sea:u<.143f?cream:lapis;
   return Vertex{mix(hip-upright*.131f,chest,u)+B.z*(.038f*sn(pi*u)),col,{x,x*.821f,0}};
 },B.z);
 for(int i=0;i<4;i++){
   float frac=.232f+.032f*i;
   V c=mix(hip-upright*.131f,chest,frac)+B.z*(.038f*sn(pi*frac));
   d.ring(SILK,c,orient(upright,B.z),.143f,.018f,i%2?sea:bronze);
 }
 bust.ring(CLOTH,{0,-.018f,0},rx(pi/2),.109f,.054f,cream);
 bust.rod(CAST,{0,-.023f,0},{0,.178f,.017f},.073f,skin,18);
 Prop head{d,m.head,B*ry(-.158f+.226f*sn(.093f*m.f))*rx(-.284f+.782f*m.bend)};
 head.egg(CAST,{},{.137f,.162f,.136f},skin,{},28,.018f);
 head.egg(CLOTH,{.003f,-.093f,.047f},{.141f,.099f,.136f},charcoal,{},24,.074f);
 for(float k:{-1.f,1.f}){
   head.egg(CAST,{k*.134f,-.01f,.017f},{.033f,.044f,.023f},skin);
   head.egg(EYE,{k*.058f,.001f,.131f},{.019f,.018f,.018f},charcoal);
   head.egg(CLOTH,{k*.058f,.021f,.131f},{.037f,.009f,.012f},charcoal,rz(k*.134f));
 }
 head.egg(CAST,{0,-.019f,.144f},{.036f,.04f,.039f},rgb(0xae4c2a));
 head.egg(CLOTH,{0,.109f,-.022f},{.183f,.137f,.185f},lining,{},26);
 for(int i=0;i<7;i++){
   float r=.167f-.041f*sq((i-2)/4.f);
   float height=.063f+.024f*i;
   head.ring(CLOTH,{0,height,-.019f},rz(.17f*sn(i))*rx(pi*.5f+.177f*cs(i*2.3f)),r,.035f,i==2?sea:cream,38,11);
 }
 head.egg(METAL,{.029f,.124f,.178f},{.042f,.044f,.019f},bronze);
 head.egg(GLAZE,{.029f,.124f,.195f},{.022f,.028f,.013f},sea);
 d.grid(CLOTH,48,7,[&](float u,float v){
    float blow=sn(8*u-.27f*m.f)*(.658f-.29f*m.bend);
    V q{.064f+.114f*blow*u,.037f-.826f*u+.071f*sn(6*u-m.f*.26f)*u,-.162f-.335f*u-.093f*sn(8*u)};
    q+=V{.117f,.041f*blow,.013f}*(v-.5f);
    return Vertex{head(q),v<.16f||v>.86f?bronze:sea,q};
 });
}
void town(Stage&d){
 V biscuit=rgb(0xbd7646),blue=rgb(0x2d7784),light=rgb(0xe8a465);
 for(int j=0;j<30;j++){
    float a=tau*j/30;
    V e=out(a);
    float w=.746f+.316f*rnd(j*318),h=.54f+1.73f*rnd(j*749);
    Prop block{d,e*(7.21f+.87f*sn(4*a)),basis(a)};
    block.box(GROG,{0,h*.5f-.24f,0},{.782f,h*.5f+.2f,w},mix(biscuit,light,rnd(HX*j)),.129f,10);
    block.box(GROG,{0,h,0},{.832f,.061f,w+.093f},light*.92f,.146f,10);
    block.box(GROG,{0,h-.11f,0},{.813f,.043f,w+.052f},j%2?blue:mud,.17f,9);
    block.box(GROG,{0,.117f,0},{.823f,.139f,w+.06f},mud,.17f,9);
    if(j%3)block.egg(GLAZE,{0,h+.04f,0},{.653f,.674f,.635f},blue*.92f,{},18);
    for(int k=-1;k<=1;k++){
       V shade=rgb(0x452b34);
       block.box(GROG,{-.796f,h-.373f,k*.509f},{.037f,.193f,.102f},lining,.14f,9);
       block.box(GROG,{-.831f,h-.373f,k*.509f},{.025f,.171f,.078f},shade,.379f,10);
       block.box(GROG,{-.848f,h-.553f,k*.509f},{.066f,.031f,.116f},lining,.228f,8);
       block.box(WOOD,{-.874f,h-.192f,k*.509f},{.124f,.037f,.146f},j%4?mud:blue,.26f,8);
       if(h>1.24f){
         block.box(WOOD,{-.804f,.441f,k*.509f},{.051f,.39f,.174f},shade,.26f,10);
         block.egg(WOOD,{-.805f,.807f,k*.509f},{.035f,.191f,.187f},shade,{},10);
       }
    }
 }
}
void shoot(Stage&d){
 float f=d.frame;Man m(f);
 float follow=s(95,142,f);
 float close=s(3,58,f)*(1-s(90,129,f));
 float angle=m.a+.153f*sn(f*.038f)+.089f*follow;
 M B=basis(angle);
 V center=B*V{1.14f+1.47f*follow+.794f*close,.123f+.551f*close,.196f};
 V eye=B*V{-.039f+1.522f*follow-.311f*close,4.74f-2.761f*close,1.009f+2.082f*close};
 M axes=orient(eye-center);
 float roll=atan2f(dot(axes.y,B.x),dot(axes.x,B.x))*(1-.847f*close);
 d.view(eye,center,6.19f-2.219f*close+.421f*follow,m.hip,15+11*close,roll+.079f*sn(f*.026f));
 d.sun({-.13f,1.13f,.872f},B*V{.747f,-.26f,0},8.69f);
 d.keep=.726f;d.key={1.07f,.968f,.71f};d.fill=.137f;d.ambient=.323f;d.ground=rgb(0xb74c2f);d.sky=rgb(0xacc3dd);
 d.edge={.192f,.11f,.036f};d.grain=1.637f;d.vignette=.52f;
 d.zenith=d.horizon=d.fogColour=rgb(0x0b0916);d.fogStart=1.24f;d.fogEnd=14.32f;d.fogAmount=.976f;
 d.zenith=d.horizon=rgb(0xffdba0);
 d.fogColour=rgb(0x0b0916);
 d.ell(FOG,{0,-10.46f,0},{1.81f,.213f,1.81f},rgb(0x0b0916),{},25);
 town(d);
 pot(d,m);rope(d,m);mason(d,m);
}
}
