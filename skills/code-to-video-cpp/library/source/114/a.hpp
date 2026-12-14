// A Mend at First Light. The opening clips the actual triangles of a second set.
namespace seam{
V ink=rgb(0x15283b),copper=rgb(0xe18c3c),oak=rgb(0x66312c),gold=rgb(0xffc446),ember=rgb(0xcd332c),amber=rgb(0xf48834),jade=rgb(0x157877),sea=rgb(0x0b7585),ice=rgb(0xcef0f3),paper=rgb(0xffe4b1),skin=rgb(0xf29a66),rose=rgb(0xc44447),hair=rgb(0xf6d39f),steel=rgb(0xc1c3bc),navy=rgb(0x243549),moss=rgb(0x37655e),red=rgb(0xf51a29);
struct Loom{
 Stage&d; float f,lift,strain,pull,close,dx,roll; V eye; M N;
 Loom(Stage&d):d(d),f(d.frame){
  lift=s(-3,43,f);
  strain=s(51,72,f);
  pull=s(66,99,f);
  close=s(81,132,f);
  dx=5.74f-2.82f*close-.081f*ringdown(f-132);
  roll=.162f*(1-lift)-.086f*strain+.12f*pull+.057f*ringdown(f-103);
  eye={.246f*(1-lift)-.069f*pull,-2.147f+6.271f*lift+.108f*ringdown(f-43)-.289f*pull+.116f*close,0};
  N=ry(-.187f+.212f*lift-.093f*pull)*rz(roll);
 }
 V P(V q)const{return eye+N*q;}
 V hand(float side)const{
  float catchUp=s(42,63,f-1.34f*side),grab=s(55,71,f),tug=s(67,101,f+side*2);
  return {side*(1.011f-.709f*catchUp+.26f*tug),.21f-.896f*catchUp+1.124f*tug+.109f*side-.131f*s(114,137,f)+.069f*ringdown(f-101),-1.39f+.772f*grab-1.105f*tug};
 }
 void tailor(){
  int first=d.faces.size();
  auto E=[&](int m,V q,V r,V c,M B={},int seg=21){d.ell(m,P(q),r,c,N*B,seg);};
  auto bar=[&](int m,V q,V r,float w,V c){d.bar(m,P(q),P(r),w,c);};
  auto cub=[&](int m,V p,V r,V c,M B={}){d.box(m,P(p),r,c,N*B);};
  cub(WOOD,{0,0,-5.3f},{8,9,.216f},oak);
  // High mullion, bolts of cloth and a warm row of bobbins.
  cub(BRIGHT,{-.9f,.47f,-4.781f},{1.091f,2.414f,.151f},rgb(0xffd578)*1.23f);
  for(int i=-1;i<3;i++)cub(WOOD,{-.855f+.703f*i,.517f,-4.592f},{.039f,2.531f,.064f},copper);
  for(int i=-2;i<3;i++)cub(WOOD,{-.871f,.389f+.827f*i,-4.593f},{1.121f,.037f,.061f},oak);
  for(int i=-3;i<=3;i++){
   cub(WOOD,{1.788f,i*.783f,-4.338f},{1.184f,.049f,.651f},copper*.69f);
   for(int j=0;j<5;j++){
    V bob={.982f+j*.411f,i*.783f+.349f,-4.178f};
    bar(THREAD,bob-Y*.261f,bob+Y*.251f,.164f,array<V,5>{jade,gold,ember,amber,paper}[(j+i+5)%5]);
    bar(WOOD,bob+Y*.214f,bob+Y*.274f,.197f,hair);
   }
  }
  float lean=pulse(27,59,64,96,f),heave=s(68,101,f);
  V hip={.071f,-1.211f,-2.657f},heart={-.041f+heave*.209f,-.065f-.263f*lean,-2.116f-.498f*heave};
  M B=aimY(heart-hip);
  d.grid(CLOTH,54,23,[&](float u,float v){
    float a=tau*u,r=keys<float>({.756f,.601f,.694f,.737f,.821f,.687f,.294f},v);
    V q={r*cos(a),.02f+v*1.38f,r*.642f*sin(a)};
    V colour=abs(q.x)<.199f&&sin(a)>.12f?paper:jade;
    return Vertex{P(hip+B*q),colour,q};
  },true);
  // Close the waist and the bench beneath it. The wooden rim catches the cable.
  E(CLOTH,hip-Y*.399f,{.923f,.866f,.583f},jade*.79f);
  E(WOOD,hip+Z*.629f-Y*.294f,{2.683f,.146f,1.121f},copper);
  for(int j=0;j<4;j++){
    V p=hip+V{-.761f+j*.454f,-.018f,.997f};
    bar(THREAD,p-Y*.129f,p+Y*.129f,.119f,j==2?rose:gold);
    for(float s:{-1.f,1.f})bar(WOOD,p+Y*(s*.129f),p+Y*(s*.157f),.138f,paper);
  }
  for(int j=0;j<5;j++)E(GOLD,hip+B*V{.024f,.25f+.149f*j,.511f},gray(.036f),gold);
  for(float side:{-1.f,1.f}){
    d.grid(CLOTH,3,51,[&](float u,float v){
      V p=heart+V{side*(.312f+.142f*v+.068f*sin(v*8+side))+.111f*(u-.5f),.161f-1.092f*v,.24f+.263f*sin(pi*.878f*v)};
      return Vertex{P(p),int(v*50)%2&&u<.46f?oak:gold,p};});
  }
  float relieved=s(105,134,f);
  V skull=heart+V{-.116f+.072f*lean,.876f-.104f*lean+.156f*heave-.11f*relieved,.37f+.251f*lean};
  bar(HIDE,heart,skull,.211f,skin);
  M Q=ry(.156f*sin(f*.074f)+.148f*lean)*rx(.293f+.321f*lean-.236f*heave)*rz(-.17f+.19f*lean+.123f*heave-.175f*relieved);
  auto H=[&](V p){return skull+Q*p;};
  auto F=[&](int m,V q,V r,V c,M B={},int seg=23){E(m,H(q),r,c,Q*B,seg);};
  d.globe(HIDE,51,31,[&](V q,float u,float v){
    V p={.508f*q.x*(1-.221f*sq(min(q.y,0.f))),.621f*q.y,.479f*q.z+.083f*sq(min(q.y,0.f))};
    float blush=bell((abs(p.x)-.274f)*9)*bell((p.y+.128f)*9)*s(.18f,.291f,p.z);
    p.z+=.074f*blush;
    return Vertex{P(H(p)),mix(skin,rose,.574f*blush),p};
  });
  F(HAIR,{0,.233f,-.11f},{.561f,.554f,.498f},hair);
  F(HAIR,{-.091f,.728f,-.249f},{.382f,.38f,.389f},hair);
  for(int i=-5;i<=5;i++){
    float a=i*.276f;
    V start={-.217f,.571f,.231f};
    d.loft(HAIR,23,10,[&](float t){
      V q=bez(start,{.143f,.981f,.414f},{.612f*sin(a),.57f,.496f*cos(a)},{.511f*sin(a),.273f+.091f*cos(3*a),.416f*cos(a)},t);
      return Vertex{P(H(q)),mix(hair,paper,.476f+.313f*sin(7*a)),gray(.062f+.063f*sin(pi*t))};});
  }
  float blink=max(max(pulse(55,57,58,61,f),pulse(88,90,93,95,f)),pulse(121,124,128,132,f));
  for(float side:{-1.f,1.f}){
    V c={.211f*side,.039f,.434f};
    F(MATTE,c,{.126f,.099f*(1-.959f*blink),.059f},paper);
    V pupil=c+V{-.023f*side-.016f*lean+.028f*relieved,-.027f,.047f};
    F(IRIS,pupil,{.061f,.073f*(1-.949f*blink),.031f},ink);
    F(BRIGHT,pupil+V{.021f,.019f,.027f},gray(.015f*(1-.934f*blink)),white*1.18f);
    d.path(HAIR,P(H({.066f*side,.146f,.482f})),P(H({.173f*side,.189f+.092f*lean,.464f})),P(H({.271f*side,.234f,.429f})),P(H({.354f*side,.191f,.346f})),.036f,.013f,oak);
    d.ring(GOLD,P(H(c+V{0,-.058f,.114f})),N*Q*ry(side*.173f),.173f,.024f,ink,41,8);
    bar(GOLD,H({.381f*side,.008f,.517f}),H({.511f*side,.078f,.038f}),.017f,gold);
    F(HIDE,{.489f*side,-.063f,.026f},{.092f,.151f,.102f},skin);
    F(GOLD,{.487f*side,-.21f,.051f},gray(.06f),gold);
    F(GOLD,{.487f*side,-.341f,.103f},{.043f,.087f,.041f},gold);
    for(int i=0;i<3;i++){
      V pin={.024f*side,.831f,-.152f};
      V end=pin+V{side*(.61f-.083f*i),.213f+.046f*i,-.104f};
      bar(METAL,H(pin),H(end),.014f,steel);F(GOLD,end,gray(.037f),i%2?red:gold);
    }
  }
  bar(GOLD,H({-.057f,-.044f,.583f}),H({.057f,-.044f,.583f}),.018f,gold);
  F(HIDE,{0,-.112f,.49f},{.117f,.162f,.163f},mix(skin,rose,.21f),rx(-.314f));
  F(MATTE,{0,-.334f,.466f},{.107f-.033f*lean+.037f*relieved,.027f+.058f*lean+.013f*relieved,.032f},oak);
  d.path(HIDE,P(H({-.133f-.021f*relieved,-.289f+.028f*relieved,.43f})),P(H({-.037f,-.403f,.49f})),P(H({.073f,-.393f,.493f})),P(H({.146f+.021f*relieved,-.286f+.028f*relieved,.43f})),.014f,.023f,rose);
  for(float side:{-1.f,1.f}){
    V a=heart+V{.632f*side,-.017f,.019f},grip=hand(side);
    V wrist=grip+V{.282f*side,-.056f,-.189f};
    V e=ik(a,wrist,.776f,.877f,V{.741f*side,-1,.028f});
    d.loft(CLOTH,29,16,[&](float t){
      float r=.215f+.073f*sin(pi*t)+.011f*sin(t*29);
      return Vertex{P(mix(a,e,t)),jade,gray(r)};});
    E(CLOTH,e,gray(.211f),jade);
    d.loft(CLOTH,36,16,[&](float t){
      float r=keys<float>({.211f,.222f,.183f,.152f,.139f},t);
      return Vertex{P(mix(e,wrist,t)),t>.69f?(t>.864f?skin:paper):jade,gray(r)};});
    E(HIDE,wrist,gray(.132f),skin);
    float unfurl=1-s(51,64,f);
    M G=rz(side*(.52f-.67f*heave))*ry(-.131f*side);
    auto handPoint=[&](V q){return grip+G*q;};
    E(HIDE,handPoint({.143f*side,-.061f,-.032f}),{.181f,.201f,.159f},skin,G);
    for(int i=0;i<4;i++){
      float yy=.143f-i*.089f,r=.056f-.005f*i;
      V a=handPoint({.177f*side,yy,-.047f}),b=handPoint({-.032f*side,yy,.15f});
      V c=handPoint({-(.123f+.137f*unfurl)*side,yy-.027f+.035f*(1.5f-i)*unfurl,.041f+.145f*unfurl});
      d.path(HIDE,P(a),P(handPoint({.171f*side,yy,.126f})),P(handPoint({.101f*side,yy,.162f})),P(b),r,r,skin);
      d.bar(HIDE,P(b),P(c),r,skin,9,r*.781f);
      E(HIDE,b,gray(r),skin);E(HIDE,c,gray(r*.811f),skin);
    }
    E(HIDE,handPoint({.117f*side,.066f,.157f}),{.077f,.157f,.071f},mix(skin,rose,.113f),G*rz(-side*.631f));
    E(HIDE,handPoint({.052f*side,.151f,.218f}),{.042f,.054f,.013f},paper,G*rz(-side*.63f));
  }
  d.through(first);
 }
 void needle(){
   d.grid(METAL,113,24,[&](float u,float v){
     float a=tau*u,b=tau*v;
     V n=norm(V{1.81f*cosf(a),1.042f*sinf(a),0});
     float r=.167f+.081f*sq(max(-sinf(a),0.f));
     V q=V{1.211f*cosf(a),1.927f*sinf(a),0}+n*(r*cosf(b))+Z*(.161f*sinf(b));
     return Vertex{P(q),steel,q};},true,true);
   d.turn(METAL,P({}),N,37,25,[&](float u){
     float r=.142f+.158f*expf(-8*u);
     return Vertex{V{r,-1.886f-7.76f*u,0},steel,{}};});
   for(int j=0;j<4;j++)d.ring(METAL,P({0,-2.207f-.094f*j,0}),N*rx(pi*.5f),.243f-.011f*j,.018f,copper);
   if(!control){
     d.apertureMask(108,[&](float u){return P({1.218f*cosf(tau*u),1.931f*sinf(tau*u),0});});
     tailor();
   }
 }
 void strand(V a,V b,V c,V q,float phase){
   auto line=[&](float t){return bez(a,b,c,q,t);};
   float L=len(a-b)+len(b-c)+len(c-q);
   int k=max(31,int(22*L));
   d.tube(THREAD,k,11,line,red*.877f,.077f);
   for(int i=0;i<3;i++)d.tube(THREAD,k,7,[&](float t){
     float s=clamp(t,.003f,.997f);
     V n=norm(line(s+.002f)-line(s-.002f));
     M F=orient(n,V{.114f,1,.437f});
     float angle=phase+i*tau/3+t*L*17.3f;
     return line(t)+F*V{cosf(angle)*.053f,sinf(angle)*.053f,0};
   },i==1?red:red*.817f,.043f);
 }
 void cord(float side){
   V point={side*dx,0,0};
   V hook=point+V{side*-1.734f,1.976f,.979f};
   V seam=P({.152f*side,-1.499f-.083f*pull,.017f});
   float drag=1-strain,loose=(.82f*drag+.39f*(1-lift));
   float phase=21*pull+9.6f*strain+3.4f*lift;
   V bend=N*V{side*-.147f,.046f+pull*.053f,-.211f};
   strand(hook,mix(hook,seam,.27f)+V{side*(-.14f*drag),-loose-.461f*drag,.741f*drag},mix(mix(hook,seam,.701f)+V{side*.066f,-loose,1.039f*drag+.388f},seam-bend,.627f+.373f*strain),seam,phase);
   d.ring(GOLD,hook,ry(.51f*side),.249f,.068f,copper);
   d.box(WOOD,hook-Y*.451f,{.157f,.073f,.182f},oak);
   for(int j=0;j<4;j++){
     V p=hook+V{.104f*side,-.493f-.113f*j,.086f};
     d.bar(WOOD,p,p+V{.401f*side,-.247f,0},.039f,oak);
   }
   d.bar(METAL,hook-Y*.211f,hook-Y*.75f,.091f,ink,11);
   d.tube(THREAD,55,9,[&](float t){
     float a=t*9.417f;
     return hook+V{.179f*side*t,.114f*sin(a),.261f*cos(a)};
   },red,.063f);
   if(!control){
    int first=d.faces.size();
    V grip=P(hand(side));
    V guide=P({side*.28f,-.733f,-.637f});
    V hold=mix(guide,grip,s(43,61,f));
    strand(seam,seam+bend,mix(seam,hold,.78f)-Y*.172f,hold,phase);
    strand(hold,hold+Y*.266f,P({side*.697f,-.723f,-2.04f}),P({side*.963f,-2.51f,-3.311f}),phase);
    d.through(first);
   }else{
    strand(seam,seam+bend,seam+V{side*.413f,-.246f,-.677f},seam+V{side*.322f,-3.141f,-.844f},phase);
   }
 }
};
void cliff(Loom &L,float side){
 Stage&d=L.d;
 float x=side*L.dx;
 auto at=[&](float u,float v){return V{x+side*u,0,v};};
 // Pillow basalt and a broken rim of snow. The whole island travels with its iron.
 for(int i=-3;i<=4;i++)for(int j=-4;j<=3;j++){
   float u=i*.437f,v=j*.514f;
   int id=100*i-51*j+int(side)*1711;
   float r=len(V{u*.941f,0,v*.763f});
   if(r>1.746f)continue;
   float h=1.552f-.162f*max(0.f,r-1)+.134f*bipolar(id);
   V p=at(u,v)+V{.138f*bipolar(id+33),0,.118f*bipolar(id+11)};
   d.grid(WALL,9,8,[&](float a,float b){
     float th=tau*a;
     float rad=(.419f+.094f*noise2(i*8+a*5,j*9+b*5))*(1-.262f*b);
     V q={rad*cos(th)+.169f*(1-b)*bipolar(id),-1.375f+(h+1.375f)*b,rad*1.22f*sin(th)+.136f*(1-b)};
     return Vertex{p+q,mix(ink,rgb(0x66878b),rnd(id)*.673f+.117f*b),q};},true,false,.33f);
   d.ell(CLAY,p+Y*h,{.403f,.174f,.476f},ice,{},10,.127f);
   if(r>1.231f&&i!=-3){
     float H=.51f+.336f*rnd(id+1);
     V root=p+Y*(h+.087f);d.bar(WOOD,root,root+Y*H,.029f,oak,6);
     for(int m=0;m<3;m++){
       V q=root+Y*(m*.186f*H);
       d.grid(LEAF,18,4,[&](float u,float v){
          float a=u*tau;
          float w=(.221f-.026f*m)*H*(1-v)*(.786f+.174f*sin(8*a)+.088f*cos(5*a));
          V u0={w*cos(a),H*(v*.619f+.046f*sin(8*a)*(1-v)),w*sin(a)};
          return Vertex{q+u0,v>.24f?ice:moss,u0};},true,false,.71f);
     }
   }
 }
 d.ell(CLAY,at(0,0)+Y*1.469f,{1.751f,.253f,2.052f},ice,{},29,.038f);
 auto house=[&](int id,V p,float size,float angle,bool spire){
    M R=ry(angle);V trim=paper;
    auto P=[&](V q){return p+R*q*size;};
    auto box=[&](V q,V r,V c,M B={}){d.box(WOOD,P(q),r*size,c,R*B);};
    V colour=array<V,4>{ember,rgb(0xc6761f),jade,ember}[id%4];
    box({0,.273f,0},{.333f,.371f,.414f},colour);
    for(int m=0;m<6;m++){
      float y=.094f*m;
      box({0,.69f+m*.058f,0},{.319f-.058f*m,.047f,.412f},colour);
      if(m<4)box({0,.149f+y,.426f},{.333f,.006f,.007f},colour*.69f);
    }
    for(float side:{-1.f,1.f}){
      box({side*.204f,.843f,0},{.312f,.064f,.487f},ice,rz(-side*.767f));
      box({side*.323f,.361f,.416f},{.023f,.321f,.018f},trim);
      box({side*.182f,.444f,.428f},{.077f,.105f,.021f},trim);
      box({side*.182f,.444f,.455f},{.063f,.087f,.013f},ink);
      d.box(BRIGHT,P({side*.182f,.444f,.478f}),V{.047f,.071f,.013f}*size,gold*1.26f,R);
      for(int i:{-1,1}){
        box({side*.333f,.416f,.202f*i},{.016f,.121f,.091f},trim);
        d.box(BRIGHT,P({side*.352f,.416f,.202f*i}),V{.007f,.097f,.071f}*size,gold*1.37f,R);
      }
    }
    box({.006f,.182f,.432f},{.08f,.206f,.017f},oak);
    box({.132f,1.021f,-.217f},{.064f,.21f,.072f},ink);
    if(spire){
      box({0,.976f,.069f},{.131f,.527f,.134f},paper);
      d.bar(METAL,P({0,1.424f,.068f}),P({0,2.044f,.068f}),.234f*size,ink,7,.014f*size);
      d.ell(GOLD,P({0,2.018f,.068f}),gray(.061f*size),gold);
      box({0,1.24f,.206f},{.046f,.081f,.008f},ink);
    }
 };
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){
   V p=at(-.711f+i*.888f,-1.177f+j*.891f);
   float k=3*i+j;
   house(int(k)+(side<0?3:0),p+Y*1.667f,.707f+.319f*rnd(k+31),-.364f*side+.272f*bipolar(33*k),i==1&&j==1);
 }
 for(int i=0;i<3;i++){
   V p=at(-1.211f,.711f+i*.467f);
   d.bar(WOOD,p,p+Y*1.654f,.046f,oak);
   d.box(WOOD,p+V{-.113f*side,1.538f,0},{.481f,.062f,.257f},copper);
 }
 for(int i=0;i<51;i++){
   float a=tau*i/51;
   V p=at(1.943f*sinf(a),2.412f*cosf(a));
   float scale=(.141f+.119f*L.close)*(.414f+rnd(i*77));
   d.ell(CLAY,p+Y*(.043f+.029f*sin(i+L.f*.172f)),V{scale,.045f,scale*.56f},ice,ry(i*4.f),7);
 }
}
void coast(Loom&L){
 Stage&d=L.d;
 for(int j=0;j<3;j++){
   d.grid(WALL,177,39,[&](float u,float v){
    float x=(u-.5f)*52;
    float a=(x+.144f*j)*.213f;
    float h=1.37f+1.28f*j+2.213f*abs(sinf(a*2+j*2.391f))+.41f*noise2(x,3.16f*j)+.37f*noise2(x*3,42+j);
    h+=.231f*abs(x);
    float z=-13-8*j+3*sq(v)+1.76f*noise2(x*.22f,.131f*j);
    V p={x,h-(h+1)*v,z+.661f*noise2(x*1.61f,v*3)};
    float snow=s(.367f,.175f,v+.221f*noise2(x*1.921f,v*13));
    return Vertex{p,mix(rgb(0x425e78),ice,snow),p};
   },false,false,.61f);
 }
 d.grid(WATER,187,132,[&](float u,float v){
   float x=u*47-23.5f,z=24*v-15,r=sqrtf(x*x+z*z),f=L.f;
   float rise=sin(9.7f*r-.721f*f)*pulse(-.51f,.171f,1.113f,3.f,r-.119f*(f-13));
   float y=.026f*noise2(x*2.64f,z*7+.234f*f)+.051f*rise+.027f*sinf(4.78f*z-.189f*f);
   V p={x,y,z};
   return Vertex{p,sea,p};
 });
 for(float side:{-1.f,1.f})cliff(L,side);
 // Snowy spray attached to the needle's emergence, with a ring of foam on the fjord.
 for(int i=0;i<251;i++){
   float t=span(3+21*rnd(i*11),31+23*rnd(i*11+2),L.f);
   if(t<=0||t>=1)continue;
   float a=i*2.337f;
   float r=.631f+(1.54f*rnd(i+2)+.43f)*t;
   V p=V{r*sinf(a),.052f+(1.273f+.591f*bipolar(i*87))*4*t*(1-t),r*.62f*cosf(a)};
   d.ell(CLAY,p,V{.039f,.063f,.039f}*((.613f+rnd(i*51))*sin(t*pi)),ice,rz(a),7);
 }
}
}
V aSky(Stage&d,float x,float y){
 V v=d.ray(x,y);float u=s(-.211f,.347f,v.y);
 return mix(rgb(0xffc398),rgb(0x427595),u)+V{98,48,14}*pow16(sat(dot(v,norm(V{-.49f,.21f,-1}))));
}
V aShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 bool inside=m>=100;m%=100;
 if(m==BRIGHT)return c;
 V dir=inside?norm(V{-.72f,.83f,1}):d.lamp;
 float N=dot(n,dir);
 float sh=!inside&&N>0?d.shade(p,n):1;
 float sun=sat(N)*sh;
 float spec=pow16(sat(dot(n,norm(eye+dir))))*sh;
 float rim=pow4(1-sat(dot(n,eye)));
 V r=reflect(-eye,n);
 float oc=inside||z<d.focus+2?d.ao(x,y,n,z):1;
 if(m==METAL){
   V env=mix(rgb(0x214258),rgb(0xffdfb7),s(-.12f,.021f,r.y));
   env=mix(env,rgb(0x5b879e),s(.071f,.471f,r.y));
   env+=V{69,78,87}*s(.463f,.961f,r.y)+gray(113*pow8(sat(1-abs(r.x+.311f))));
   return (env*.857f+gray(31)+V{298,221,157}*(spec+rim*.241f))*oc;
 }
 if(m==WATER){
   float a=noise2(p.x*5.34f,p.z*19.8f+d.frame*.221f);
   V sky=mix(rgb(0x2c5b75),rgb(0xacf4de),s(-.34f,.68f,r.y+.311f*a));
   V mirror=mix(seam::sea,sky,.49f+.382f*rim);
   mirror=mix(mirror,rgb(0xddd9bc),.812f*pow16(sat(dot(r,norm(V{-.321f,.229f,-1})))));
   float wave=.36f*s(.571f,1,n.y)*s(.211f,.974f,a);
   return (mirror*(.63f+.49f*sun)+gray(wave*80)+V{287,217,138}*spec)*oc;
 }
 if(m==WALL)c=c*(1+.149f*noise(uv*8.3f)+.23f*noise(uv*2.6f));
 if(m==CLOTH||m==THREAD)c=c*(1+.107f*noise(uv*73));
 if(m==HAIR)c=c*(1+.141f*noise(uv*V{84,4,16}));
 V fill=inside?V{.594f,.371f,.361f}:V{.473f,.622f,.773f};
 V lit=c*(fill+V{.101f,.108f,.123f}*n.y+V{.886f,.716f,.523f}*sun);
 lit+=V{231,177,99}*(spec*(m==GOLD?.81f:m==WALL?.013f:.139f)+rim*(inside?.44f:.169f));
 if(m==THREAD)lit+=V{37,1,11};
 if(inside)lit+=V{38,23,13}*s(-.45f,.371f,n.x);
 return mix(lit*oc,rgb(0xacc4ce),s(1.53f,25,z-d.focus)*.753f);
}
void aScene(Stage&d){
 seam::Loom L(d);
 float f=d.frame,rise=s(1,42,f),in=s(31,74,f),out=s(82,132,f);
 V target={-.621f+.639f*rise,.824f+2.171f*rise+1.109f*in-1.215f*out,.021f};
 float width=14.32f-1.71f*rise-7.91f*in+7.82f*out;
 V eye=target+V{-1.43f+2.46f*rise-.571f*in-2.61f*out,2.611f-1.732f*rise-.496f*in+1.922f*out,11.97f-4.713f*in+3.024f*out};
 d.view(eye,target,width,target,4,.021f-.057f*rise+.091f*in-.075f*out);
 d.sun({-.639f,1,.42f},{0,1,0},16);d.softness=.053f;
 d.bloom=.092f;d.grain=1.37f;d.vignette=.326f;d.exposure=1.076f;
 seam::coast(L);L.needle();L.cord(-1);L.cord(1);
}
void aFinish(Stage&d){}
