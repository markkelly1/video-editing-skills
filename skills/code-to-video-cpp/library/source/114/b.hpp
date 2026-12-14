// A very small municipal bath. The roof and tabletop share the fractured rim.
namespace bath{
V navy=rgb(0x102536),charcoal=rgb(0x203647),sea=rgb(0x14879a),aqua=rgb(0x55c7c3),foam=rgb(0xc2f4dc),cream=rgb(0xffedcb),rose=rgb(0xff4f41),orange=rgb(0xff9214),gold=rgb(0xefaf44),chrome=rgb(0xc8d9db),tile=rgb(0x17616c),cobalt=rgb(0x203f8a),cedar=rgb(0x874124),tea=rgb(0x682019);
constexpr float ceiling=3.716f;
struct Scoop{
 Stage&d;float f,drop,sweep,splash,breakout,rise,skim,roll,wobble,relief;
 M R;V center;
 Scoop(Stage&d):d(d),f(d.frame){
   drop=s(2,39,f);sweep=s(33,65,f);splash=pulse(22,38,49,70,f);
   rise=s(65,120,f);skim=s(59,74,f);
   breakout=s(6,29,f);relief=s(111,143,f);
   wobble=.097f*ringdown(f-67,.058f,.374f)+.071f*ringdown(f-116,.087f,.373f);
   roll=1.064f*(1-sweep)-.061f*rise+.065f*relief+wobble;
   R=ry(-.281f+.348f*sweep-.227f*rise)*rz(roll)*rx(-.024f*rise);
   center={3.192f-.532f*drop-2.66f*sweep+.71f*rise,
           6.62f-6.159f*drop-.604f*sweep+8.19f*rise+.131f*ringdown(f-120),
           -.381f+.381f*sweep+.271f*rise};
 }
 V B(V p)const{return center+R*p;}
 V water(float x,float z)const{
   float t=.046f*sinf(4.6f*x+2.71f*z+f*.193f)+.039f*sin(3.9f*z-f*.179f);
   float y=-.111f+(t-.31f*wobble*x)*(1-sq(x/2.421f)-sq(z/1.713f));
   return B({x,y,z});
 }
 void bowl(){
   for(int side:{-1,1}){
    d.grid(METAL,103,32,[&](float u,float v){
      float a=tau*u;
      V p={v*(2.483f+.311f*cos(a))*cos(a),(-.958f+.031f*side)*(1-sq(v))+.041f*side,1.726f*v*sin(a)};
      return Vertex{B(p),chrome,p};
    },true);
   }
   d.tube(METAL,121,10,[&](float t){
     float a=tau*t;
     return B({(2.483f+.311f*cos(a))*cos(a),0,1.726f*sin(a)});},chrome,.052f);
   auto h=[](float t){return V{2.557f+t*12,.296f+.053f*t+1.941f*t*t-.312f*expf(-14*t),0};};
   d.loft(METAL,69,19,[&](float t){
     float w=.249f+.374f*bell((t-.92f)*11)+.136f*expf(-21*t);
     return Vertex{B(h(t)),chrome,{.099f,w,0}};
   });
   for(float side:{-1.f,1.f})d.tube(GOLD,46,7,[&](float t){return B(h(t)+V{0,.071f,side*.158f});},gold,.023f);
   if(skim>0){
    d.grid(WATER,93,31,[&](float u,float v){
      float a=tau*u,r=v*.91f*skim;
      float x=r*(2.483f+.311f*cosf(a))*cosf(a),z=1.726f*r*sinf(a);
      return Vertex{water(x,z),aqua,V{x,f*.01f,z}};
    },true);
    for(int i=0;i<81;i++){
     float a=i*2.411f+f*.012f;
     float r=.874f-.079f*rnd(i*21);
     V p=water(r*(2.483f+.311f*cosf(a))*cosf(a),1.726f*r*sinf(a));
     float k=.039f*skim*(.573f+rnd(i*9));
     d.ell(CLAY,p,{k,.43f*k,k},foam,{},7);
    }
   }
   for(int i=0;i<133;i++){
     float a=2.43567f*i;
     float phase=frac(f*.064f+rnd(i*412));
     float x=(2.483f+.311f*cosf(a))*cosf(a),z=1.726f*sinf(a);
     float size=pulse(66,73,88,119,f)*(.016f+.057f*rnd(i*39))*(1-phase*.866f);
     if(size<.003f)continue;
     V p=B({x,-.021f,z})+V{phase*.279f*cosf(a),-.313f*phase-4*sq(phase),.317f*phase*sinf(a)};
     d.ell(GLAZE,p,V{1,1.37f+1.798f*phase,1}*size,aqua,{},8);
   }
 }
};
struct Swimmer{
 Stage&d;V base,cap;M A;float f,S,alarm,stroke;int id;V clap{};
 V P(V p)const{return base+A*p*S;}
 void ell(V p,V ext,V c,int m=HIDE,M B={},int n=20){
   d.ell(m,P(p),ext*S,c,A*B,n);
 }
 void draw(){
   float g=id<2?s(117,133,f):0;
   float meet=(id==0?1.f:-1.f);
   float turn=mix(.254f*sin(.137f*f+id)-.684f*alarm,.419f*meet,g);
   float bob=.05f*sinf(stroke);
   M Q=ry(turn)*rx(-.167f-.514f*alarm+.17f*g);
   V head={0,.658f+.153f*alarm+bob,.092f};
   auto H=[&](V p){return head+Q*p;};
   d.globe(HIDE,34,26,[&](V q,float u,float v){
    V p=q*V{.42f*(1-.22f*q.y),.671f,.399f};
    float line=abs(q.x)+.23f*q.y+.34f*pow4(q.y);
    V c=q.z>.18f&&line<.732f?cream:navy;
    if(q.y<-.132f)c=(q.y<-.26f&&q.y>-.42f)?cream:cap;
    return Vertex{P(p),c,p};});
   ell(head,{.423f,.431f,.389f},navy,HIDE,Q,29);
   for(float side:{-1.f,1.f}){
     ell(H({.135f*side,.031f,.249f}),{.202f,.287f,.165f},cream,HIDE,Q);
     V eye=H({.161f*side,.092f,.407f});
     float blink=1-.969f*pulse(43+id*6,45+id*6,47+id*6,50+id*6,f);
     ell(eye,{.086f,.092f*blink,.051f},white,MATTE,Q);
     ell(eye+Q*V{-.021f,.026f*alarm,.038f},{.051f,.062f*blink,.023f},navy,EYE,Q);
     ell(eye+Q*V{-.014f,.052f*alarm+.022f,.061f},gray(.012f*blink),white,BRIGHT,Q,9);
     d.ring(RUBBER,P(eye+Q.z*.036f),A*Q*ry(.134f*side),.119f*S,.021f*S,navy,27,7);
     d.bar(RUBBER,P(eye+Q.x*(side*.107f)),P(H({.416f*side,.083f,-.027f})),.021f*S,navy);
     V shoulder={side*.321f,.311f,.055f};
     M flipper=rz(side*(.438f+.424f*sin(stroke+side)+1.616f*alarm))*rx(-.413f-.28f*sin(stroke));
     d.loft(HIDE,23,11,[&](float v){
      V p=shoulder+flipper*V{side*.189f*sq(v),-.693f*v,.18f*v};
      float rad=(.091f+.043f*sin(v*pi))*(1-pow4(v));
      V point=P(p);
      if(id<2)point.y=mix(point.y,max(point.y,base.y+.223f*S-.034f*sin(v*pi)),s(.02f,.49f,v));
      if(side==meet&&id<2){
        float connect=s(119,135,f);
        V goal=clap+V{-meet*.175f,.204f,.217f}*arc(119,135,f);
        V curve=mix(P(shoulder),goal,v)+V{-meet*.076f,.028f,.129f}*sin(v*pi);
        point=mix(point,curve,connect);
        rad+=.033f*connect*sq(v);
      }
      return Vertex{point,navy,V{rad*.49f,rad,0}*S};
     });
     float kick=.214f*sin(stroke+side*pi/2);
     if(id==3){
       V root=P({.152f*side,-.49f,.012f});
       V foot=P({.152f*side,-.621f,.118f+kick*.927f});
       foot.y=.149f+.176f*max(0.f,side*sin(stroke));
       d.bar(HIDE,root,foot,.067f,orange,11,.059f);
       d.ell(HIDE,foot,{.119f,.061f,.196f},orange,A*rx(kick));
     }
   }
   d.bar(RUBBER,P(H({-.067f,.107f,.456f})),P(H({.064f,.107f,.456f})),.017f*S,navy);
   for(float side:{-1.f,1.f}){
     M Hinge=Q*rx(-(.334f*alarm+.292f*g)*side);
     ell(H({0,-.061f,.34f})+Hinge*V{0,side*.039f,.11f},{.139f,.052f,.173f},side>0?orange:rgb(0xe66326),HIDE,Hinge);
   }
   d.grid(RUBBER,38,14,[&](float u,float v){
      float a=tau*u,b=v*pi*.5f;
      V p={.433f*cos(a)*cos(b),.188f+.257f*sin(b)+.051f*sin(a),.411f*sin(a)*cos(b)};
      return Vertex{P(H(p)),u>.39f&&u<.461f?cream:cap,p};
   },true);
   ell(H({0,.439f,0}),gray(.063f),cap,RUBBER,Q);
 }
};
void company(Scoop&k){
 auto&d=k.d;
 float f=k.f;
 for(int i=0;i<2;i++){
   float side=i==0?-1.f:1.f;
   float t=f-i*4.3f;
   float look=pulse(9,19,27,47,t)+pulse(63,79,111,131,t);
   float dive=pulse(27,41,52,68,t);
   float x=side*(.739f+.041f*sin(.13f*f))-.688f*pulse(17,39,54,72,t)-.129f*side*s(118,135,f);
   float z=.12f+(side*.199f+.118f*sinf(.095f*t))*(1-s(113,132,f));
   V p=mix(V{x,-.198f+.048f*sin(.229f*t)-.214f*dive,z},k.water(x,z)-Y*(.123f-.044f*s(115,134,f)),k.skim);
   float roll=side*(.126f+.274f*look)+.087f*sin(t*.36f)-.324f*s(116,131,f)*side;
   M A=ry(-.382f*side+.18f*sin(.095f*t)+.361f*look)*rz(roll)*rx(.417f*dive-.131f*look);
   Swimmer{d,p,i==0?rose:gold,A,f,.906f+.102f*i,look,.41f*t,i,k.water(.021f,.031f)+V{0,.721f+.096f*ringdown(f-135),.389f}}.draw();
 }
 // A third swimmer on the coping scampers out of the splash.
 float leave=s(15,53,f);
 float phase=leave*16.62f;
 V p={-2.431f-4.86f*leave,.789f+.057f*sq(sin(phase)),-2.402f-.361f*leave};
 M A=ry(.718f-1.99f*s(12,26,f))*rz(.175f*sin(phase));
 Swimmer{d,p,rgb(0xd52479),A,f,.917f,pulse(9,24,34,62,f),phase,3}.draw();
}
void tiles(Scoop&k){
 auto&d=k.d;float f=k.f;
 auto oval=[](float a){return V{3.31f*cosf(a),0,2.479f*sinf(a)};};
 // Recessed, drained basin with an enamel tide line.
 d.grid(TILE,98,18,[&](float u,float v){
    V p=oval(u*tau)+Y*(.133f-1.476f*v);
    return Vertex{p,v<.19f?tile:foam,V{u*64,v*13,0}};
 },true);
 d.grid(TILE,39,28,[&](float u,float v){
    V p={8*u-4,-1.324f,6*v-3};
    return Vertex{p,tile,p*2};
 });
 float depth=-.041f-1.073f*s(68,87,f);
 d.grid(WATER,119,43,[&](float u,float v){
   V p=oval(tau*u)*(v*1.013f);
   float wave=.027f*sin(8.18f*p.z+.239f*f)+.031f*noise2(p.x*4,p.z*8-.11f*f);
   p.y=depth+wave+.082f*k.splash*sin(9*len(p-X*1.447f)-f*.23f);
   return Vertex{p,sea,p};
 },true);
 for(int i=0;i<78;i++){
    float a=tau*i/78;
    V p=oval(a);
    d.box(TILE,p+Y*.129f,{.192f,.093f,.124f},i%3?cream:gold,ry(-atan2f(p.z,p.x)));
 }
 d.grid(TILE,49,18,[&](float u,float v){
   V p=oval(tau*u)*(1+4.9f*v);
   p.y=.086f;
   return Vertex{p,tile,p*1.412f};
 },true);
 for(float side:{-1.f,1.f}){
  d.grid(TILE,43,14,[&](float u,float v){
    V p={side*(side<0?7.711f:14.646f),v*ceiling,u*17-8};
    return Vertex{p,tile,V{p.z*2,p.y*2,0}};
  });
 }
 for(int i=-6;i<=9;i++){
   float x=1.614f*i;
   V p={x,0,-4.88f};
   d.box(WALL,p+Y*1.815f,{.841f,2,.19f},navy);
   d.box(TILE,p+Y*.361f+Z*.31f,{.836f,.369f,.141f},aqua);
   for(float side:{-1.f,1.f}){
      V a=p+V{.758f*side,.096f,.633f};
      d.bar(METAL,a,a+Y*3.7f,.113f,gold,13);
      for(int k=0;k<4;k++)d.bar(GOLD,a+Y*(.39f+k*.813f),a+Y*(.563f+k*.813f),.142f,gold,15);
   }
   d.box(BRIGHT,p+Y*1.816f+Z*.219f,{.546f,.896f,.033f},rgb(0x8bead8));
   d.ell(BRIGHT,p+V{0,2.683f,.223f},{.552f,.512f,.049f},foam,{},21);
   for(int j=-2;j<=2;j++)d.box(WOOD,p+V{.251f*j,1.924f,.297f},{.023f,.976f,.014f},tile);
   d.tube(GOLD,26,8,[&](float u){return p+V{.611f*cos(u*pi),2.674f+.587f*sin(u*pi),.361f};},gold,.043f);
   for(int k=0;k<3;k++)d.box(WOOD,p+V{0,1.162f+.549f*k,.317f},{.536f,.036f,.017f},tile);
 }
 // Rocking ladder, hinged at its two brass deck mounts.
 V lock={-3.523f,.162f,1.042f};
 M B=ry(-.321f)*rz(.277f*ringdown(f-46,.057f,.413f)+.321f*ringdown(f-79,.048f,.431f));
 auto A=[&](V p){return lock+B*p;};
 for(float side:{-1.f,1.f}){
    V n={0,0,side*.314f};
    d.bar(GOLD,A(n-Y*.111f),A(n+Y*.098f),.104f,gold);
    d.path(METAL,A(n),A(n+Y*1.37f),A(n+V{.691f,1.37f,0}),A(n+X*.693f),.046f,.046f,chrome);
    d.bar(METAL,A(n+X*.693f),A(n+V{.693f,-1.403f,0}),.046f,chrome);
 }
 for(int j=1;j<=4;j++)d.bar(METAL,A({.692f,-j*.328f,.321f}),A({.692f,-j*.328f,-.321f}),.036f,chrome);
}
void vault(Scoop &k){
 Stage&d=k.d;
 float f=k.f;
 // All pieces spring from one line of fracture. Keep the unbroken outside continuous.
 constexpr int n=53;
 auto edge=[&](int i){
   i=i%n;
   float a=tau*i/n,r=.98f+.128f*bipolar(i*91);
   V q={6.239f*r*cos(a),0,(sin(a)>0?7.81f:5.137f)*r*sin(a)};
   q.x+=8*pow16(sat(cosf(a)));
   return q;
 };
 V c={1.177f,ceiling,0};
 for(int i=0;i<n;i++){
   V a=edge(i),b=edge(i+1);
   for(float side:{-1.f,1.f})d.grid(side>0?CLOTH:WALL,3,19,[&](float u,float v){
      V p=c+mix(a,b,u)*(1+6*v)+Y*(side>0?.276f:0);
      return Vertex{p,side>0?cream:tile,p};});
   d.grid(WALL,3,1,[&](float u,float v){
      V p=c+mix(a,b,u)+Y*(.278f*v);
      return Vertex{p,cedar,p};});
   // Let the fracture travel from the spoon tip to the rough outer rim.
   auto split=[&](int j){return s(7+rnd(j%53+17)*3,21+9*rnd(j%53*19),f);};
   V fracture={2.371f,ceiling,-.096f};
   float ta=split(i),tb=split(i+1);
   V la=mix(fracture,a+c,ta),lb=mix(fracture,b+c,tb);
   if(min(ta,tb)<.999f){
     for(float side:{-1.f,1.f})d.grid(side>0?CLOTH:WALL,2,14,[&](float u,float v){
        V p=mix(mix(la,lb,u),c+mix(a,b,u),v)+Y*(side>0?.281f:0);
        return Vertex{p,side>0?cream:tile,p};});
     d.grid(WALL,2,1,[&](float u,float v){
        V p=mix(la,lb,u)+Y*(.279f*v);
        return Vertex{p,cedar,p};});
   }
   for(int j=0;j<2;j++){
     int id=111*i+7*j;
     float t=(f-7-14*rnd(id+1))*.049f;
     if(t<0||t>1.161f||a.z>2.937f)continue;
     V p=fracture+(c+a-fracture)*(.184f+.574f*rnd(id)+t*.115f)+Y*(.161f*t-4.217f*t*t);
     if(p.y<0)continue;
     M R=rz(i*2.51f+t*9)*rx(j-t*13);
     d.box(WALL,p,V{.263f,.091f,.151f}*(.149f+.729f*rnd(id+2)),i%2?tile:cream,R);
   }
 }
}
void kitchen(Scoop&k){
 Stage&d=k.d;
 if(control){
   d.grid(WALL,111,48,[&](float u,float v){
     float a=tau*u;
     V p={16*sin(a),26*v,-15*cos(a)};
     p+=norm(V{p.x,0,p.z})*(noise(p*.591f)+1.23f*noise(p*.127f));
     return Vertex{p,rgb(0x4d5768),p};},true,false,.82f);
   d.grid(WALL,39,41,[&](float u,float v){
     V p={u*38-19,21,v*38-19};
     p.y-=4*noise(p*.27f);
     return Vertex{p,charcoal,p};},false,false,.8f);
   return;
 }
 float top=ceiling+.274f;
 // Cup and saucer. A blue painted line on both rims fixes the scale change.
 V p={-4.813f,top,-6.219f};
 d.turn(CLAY,p,{},76,23,[&](float t){
    V q=keys<V>({{.014f,.053f,0},{3.33f,.078f,0},{5.117f,.639f,0},{5.237f,.789f,0},{5.171f,.881f,0},{3.196f,.316f,0},{0,.226f,0}},t);
    return Vertex{q,t>.687f&&t<.768f?cobalt:cream,{}};
 });
 V cup=p+Y*.326f;
 d.turn(CLAY,cup,{},83,69,[&](float t){
    V q=keys<V>({{0,.081f,0},{1.693f,.081f,0},{2.039f,.234f,0},{2.727f,1.017f,0},{3.155f,2.327f,0},{3.249f,3.93f,0},{3.198f,4.338f,0},{3.029f,4.367f,0},{2.997f,4.249f,0},{2.918f,2.39f,0}},t);
    return Vertex{q,t>.541f&&t<.637f?cobalt:t>.683f&&t<.779f?gold:cream,{}};
 });
 d.turn(GLAZE,cup+Y*3.928f,{},69,16,[&](float t){
    return Vertex{V{t*3.121f,.039f*sin(17*t-k.f*.144f),0},t>.909f?cedar:tea,{}};
 });
 d.path(CLAY,cup+V{-3,3.521f,0},cup+V{-6.807f,4.839f,0},cup+V{-5.193f,.337f,0},cup+V{-2.54f,.877f,0},.331f,.221f,cream,37,12);
 for(int i=0;i<26;i++){
   float a=tau*i/26;
   V pin=cup+V{3.157f*sin(a),2.469f,3.157f*cos(a)};
   d.ell(CLAY,pin,{.107f,.187f,.062f},cobalt,ry(a)*rz(.306f),11);
 }
 // Breakfast. A cut grapefruit, a toast rack and an egg in its painted cup.
 V egg={4.493f,top,-6.207f};
 d.turn(CLAY,egg,{},52,24,[&](float t){
   V q=keys<V>({{0,.018f,0},{1.787f,.091f,0},{1.756f,.239f,0},{.46f,.638f,0},{.31f,1.284f,0},{1.531f,2.018f,0},{1.971f,3.173f,0},{1.851f,3.532f,0},{1.691f,3.419f,0},{.94f,2.314f,0}},t);
   return Vertex{q,t>.697f&&t<.831f?gold:aqua,{}};
 });
 d.globe(DOUGH,57,37,[&](V q,float u,float v){
   V p=q*V{1.832f,2.557f,1.797f};p.x*=1-.172f*q.y;p.z*=1-.172f*q.y;
   return Vertex{egg+Y*4.253f+p,cream,p};
 });
 V fruit={.673f,top+.972f,-9.522f};
 M B=rx(1.007f)*rz(.138f);
 d.ell(DOUGH,fruit,{2.588f,1.347f,2.599f},orange,B);
 d.ell(CLAY,fruit+B.y*.918f,{2.274f,.217f,2.274f},cream,B);
 for(int j=0;j<12;j++){
   d.grid(GLAZE,11,7,[&](float u,float v){
     float a=tau*(j+.05f+.913f*u)/12;
     V q={v*2.132f*sinf(a),1.123f+.146f*v,v*2.132f*cosf(a)};
     return Vertex{fruit+B*q,mix(rose,orange,rnd(j)),q};});
 }
 V rack={10.219f,top,-7.21f};
 for(int i=0;i<4;i++){
   V p=rack+Z*(1.161f*i);
   d.box(DOUGH,p+Y*2.679f,{2.374f,2.697f,.443f},cedar,rx(-.186f));
   d.ell(DOUGH,p+Y*5.093f-Z*.491f,{2.7f,1.616f,.427f},cedar,rx(-.186f));
   d.box(DOUGH,p+Y*2.679f+Z*.431f,{2.1f,2.597f,.094f},rgb(0xebae61),rx(-.186f));
   d.ell(DOUGH,p+Y*5.093f-Z*.044f,{2.381f,1.384f,.113f},rgb(0xebae61),rx(-.186f));
   for(int j=0;j<53;j++){
     float x=1.831f*bipolar(37*j);
     float y=.28f+5.63f*rnd(37*j+18);
     d.ell(DOUGH,p+V{x,y,.959f-.187f*y},gray(.043f+.062f*rnd(31*j+72)),rgb(0xbd763b),{},7);
   }
 }
 for(int j=-4;j<=4;j++){
   float x=5.41f*j;
   V p={x,11.125f,-17.412f};
   d.box(BRIGHT,p,{2.653f,8.771f,.11f},rgb(0xfdf6bf)*1.12f);
   d.box(WOOD,p+X*2.646f,{.131f,8.872f,.271f},cedar);
   for(int i=0;i<4;i++)d.box(WOOD,p+Y*(i*4.17f-5.21f),{2.617f,.137f,.341f},cedar);
 }
}
void splash(Scoop &k){
 for(int i=0;i<127;i++){
   float l=k.f-23.f-18*rnd(i*91);
   if(l<0||l>27)continue;
   float t=l/27,a=i*2.412f;
   float r=.43f+2.103f*t;
   V p={1.294f+r*cos(a),4*t*(1-t)*(.318f+1.028f*rnd(i*39)),r*sin(a)};
   k.d.ell(GLAZE,p,V{.031f,.056f,.031f}*(.813f+rnd(i*342)),aqua,rz(a+t),8);
 }
}
}
V bSky(Stage&d,float x,float y){
 V ray=d.ray(x,y);
 return control?bath::charcoal:mix(rgb(0xffb169),rgb(0xfff7c2),s(-.41f,.238f,ray.y));
}
V bShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float hot=s(2.789f,5.79f,p.y);
 if(control)hot*=.241f;
 V r=reflect(-eye,n);
 float sh=dot(n,d.lamp)>.0f?d.shade(p,n):0;
 float key=sh*sat(dot(n,d.lamp));
 float spec=pow16(sat(dot(n,norm(d.lamp+eye))))*(.391f+.609f*sh);
 float rim=pow4(1-sat(dot(n,eye)));
 float oc=z<d.focus+2?d.ao(x,y,n,z):1;
 V light=mix(V{.571f,.711f,.78f},V{.847f,.661f,.576f},hot)+V{.072f,.113f,.124f}*n.y+V{.637f,.524f,.336f}*key;
 if(m==METAL){
   V env=mix(rgb(0x193240),rgb(0xe4f3e5),s(-.193f,.243f,r.y));
   env=mix(env,rgb(0x254169),s(.118f,.256f,r.y)*s(.971f,.473f,r.y));
   env+=mix(V{26,87,97},V{108,54,13},hot)*s(-.21f,.3f,r.y);
   env+=V{162,156,157}*(.617f*pow8(sat(1-abs(.233f+r.x)))+spec);
   if(p.y>4.1f)env=mix(env,V{53,73,92},.673f*s(-.19f,.526f,r.y)*s(.71f,.12f,abs(r.x)));
   return env*oc;
 }
 if(m==WATER){
   float u=noise2(p.x*4,p.z*5+d.frame*.19f);
   c=mix(c,bath::foam,.487f*s(.053f,.614f,u+.314f*r.y));
   c+=gray(156*spec+51*rim);
 }
 if(m==TILE){
  float x=frac(uv.x),y=frac(uv.y+uv.z);
  float t=min(min(x,1-x),min(y,1-y));
  c=mix(c,bath::foam,.506f*s(.044f,.007f,t));
  c=c*(1+.129f*bipolar(int(floorf(uv.x))*61+int(floorf(uv.y+uv.z))*773));
 }
 if(m==WALL)c=c*(1+.23f*noise(uv*3)+.113f*noise(uv*17));
 if(m==DOUGH)c=c*(1+.11f*noise(uv*71)+.096f*noise(uv*7));
 if(m==CLOTH){
   float a=s(.17f,.149f,abs(wrap(uv.x*.267f))),b=s(.17f,.149f,abs(wrap(uv.z*.267f)));
   c=mix(c,bath::rose,.419f*(a+b));
 }
 float caustic=pow4(sat(1-abs(noise2(p.x*2.61f+.1f*d.frame,p.y*2.71f+p.z*1.77f))*3.32f));
 V result=c*light*oc+V{247,211,171}*(spec*(m==GLAZE||m==GOLD?.846f:.232f)+rim*.118f);
 result+=V{54,171,164}*(caustic*.216f*s(1.519f,-.214f,p.y));
 return mix(result,mix(rgb(0x22777a),rgb(0xffd192),hot),.441f*s(2.77f,16,z-d.focus));
}
void bScene(Stage&d){
 bath::Scoop k(d);float f=k.f;
 float dip=s(18,50,f),u=s(52,87,f),up=s(69,121,f),close=s(114,143,f);
 V target={.473f+.031f*(1-dip)+.31f*up,1.381f-.866f*dip+7.887f*up,.129f};
 V eye={-1.819f+3.559f*dip-3.661f*u+.73f*close,1.267f+.671f*dip+.957f*u+8.634f*up+.461f*close,7.841f-4.031f*u+4.019f*up};
 d.view(eye,target,11.24f-3.061f*dip+.33f*u+3.94f*up-4.34f*close,target,11,.018f-.088f*dip+.181f*u-.164f*up);
 d.sun({-.441f,1,.398f},target,16);d.softness=.096f;d.keep=.684f;
 d.grain=1.148f;d.bloom=.076f;d.exposure=1.021f;d.vignette=.369f;
 bath::tiles(k);bath::vault(k);bath::kitchen(k);k.bowl();bath::company(k);bath::splash(k);
}
void bFinish(Stage&d){
 if(control||d.frame<82)return;
 // Two shallow plumes of vapour, accumulated in projected volumes and depth tested.
 for(int j=0;j<3;j++)for(int k=0;k<27;k++){
   float u=frac(k/27.f+d.frame*.013f),a=j*2.19f+u*5;
   V p={-4.219f+1.017f*cosf(a)+.357f*sin(13*u-.144f*d.frame),8.249f+4.61f*u,-5.933f+1.05f*sinf(a)};
   V q=d.screen(p);float r=d.cam.focal*.5f*(.231f+.38f*u)/q.z;
   float x=q.x*.5f,y=q.y*.5f;
   for(int h=max(0,int(y-r));h<=min(d.h-1,int(y+r));h++)
   for(int w=max(0,int(x-r));w<=min(d.w-1,int(x+r));w++){
     int i=h*d.w+w;
     if(d.depths[i].z<q.z)continue;
     float t=sat(1-(sq(h-y)+sq(w-x))/(r*r));
     d.image[i]=mix(d.image[i],V{306,287,261},.186f*t*t*sin(u*pi));
   }
 }
}
