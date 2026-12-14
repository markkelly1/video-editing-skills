// 84c | A propagating defensive display on a hanging comb.
namespace Curtail {
enum {WAX=M01,NECTAR,STRIPES,HONEY,DOWN,ELYTRON,OBSIDIAN,ARMOUR,DRUM};
constexpr float sx=.335f,sy=.454f;
struct Site {
 int col,row;V p;float time;
};
vector<Site> hive;
float sticky(float x,float y){
  return .44f-.031f*x*x+.088f*cosf(x*1.58f+y*.78f)-.035f*y*y+.034f*sin(5*x+.4f*y);
}
V support(float x,float y){return{x,y,sticky(x,y)};}
float hem(float x){return -2.43f+.039f*x*x+.19f*sinf(x*1.54f)+.11f*cosf(3.52f*x);}
bool gap(float x,float y){return sq((x-.89f)*1.23f)+sq((y-.09f)*1.47f)<1;}
void glaze(Stage&g,Skin&f){
 V u=f.uv;
 if(f.m==STRIPES){
   float stripe=s(.23f,.39f,sinf(12.14f*u.y+1.73f+1.09f*u.z));
   float belly=s(.17f,-.09f,u.z);
   float dust=noise(u*16);
   V gold=mix(rgb(0xae5a1d),rgb(0xffc656),s(-.74f,.09f,u.y));
   f.c=mix(gold,rgb(0x452322),stripe*.93f);
   f.c=mix(f.c,rgb(0x23151c),s(-.71f,-.84f,u.y));
   f.c=mix(f.c,rgb(0x1e1725)*(1+.24f*cosf(21*u.y)),belly);
   float groove=s(.31f,.02f,abs(sinf(12.14f*u.y+1.62f+1.09f*u.z)));
   f.c=f.c*(1+.19f*dust-.19f*groove);
   f.glow+=V{.47f,.58f,.87f}*(belly*(76*pow4(1-f.nv)+48*pow8(sat(f.n.y*.72f+f.n.x*.64f))));
   f.sp=mix(.201f,.194f,belly);f.rough=mix(.41f,.75f,belly);
   f.n=norm(f.n+V{.052f*dust,.059f*dust+.095f*cosf(24.3f*u.y+2.18f*u.z),.028f*dust});f.wrap=.31f;
 }
 if(f.m==DOWN){
   float n=noise(u*16),b=noise(u*38);
   f.c=f.c*(1+.19f*n+.12f*b);
   f.n=norm(f.n+V{n*.17f,b*.21f,.19f*n});
   f.wrap=.29f;f.sp=.111f;
   f.glow=V{1,.67f,.27f}*(41*pow4(1-f.nv));
 }
 if(f.m==ELYTRON){
   V r=reflect(-f.e,f.n);
   float mark=s(.22f,.023f,abs(sinf(9*u.x+5*u.y+2.3f*sinf(6*u.y))));
   V c=mix(rgb(0x77493e),rgb(0x7f9bac),s(.26f,.91f,r.y));
   f.c=mix(c,rgb(0x351925),mark*.64f);
   f.sp=.22f;f.rough=.23f;
   f.glow=V{.79f,.86f,1}*(71*pow4(1-f.nv)+37*s(.4f,.09f,abs(r.y-.43f)));
 }
 if(f.m==ARMOUR||f.m==OBSIDIAN||f.m==DRUM){
   V d=reflect(-f.e,f.n);
   if(f.m==DRUM){
     float band=s(-.21f,.091f,sinf(10.61f*u.x-.71f+.62f*u.y));
     f.c=mix(rgb(0x211423),rgb(0xffbe22),band*(1-s(.83f,.96f,abs(u.x))));
     f.c=f.c*(.88f+.18f*s(.23f,.42f,abs(sinf(10.61f*u.x+.21f))));
   }
   float glint=pow8(sat(dot(d,norm(V{.46f,.77f,.31f}))));
   float window=s(.104f,.016f,len2(d-norm(V{-.62f,.34f,.59f})));
   f.glow=V{.81f,.89f,1}*((f.m==OBSIDIAN?181:73)*window+52*glint+25*sat(d.y)+19*pow4(1-f.nv));
   f.sp=.29f;f.rough=.31f;
 }
 if(f.m==WAX){
    float n=noise(f.p*56);
    f.c=f.c*(.69f+.093f*n);f.wrap=.33f;f.sp=.076f;
    f.glow=V{1,.52f,.16f}*(f.c.x*.054f);
 }
 if(f.m==NECTAR||f.m==HONEY){
    V d=reflect(-f.e,f.n);
    float sheen=pow8(sat(dot(d,norm(V{-.74f,.88f,.54f}))));
    f.glow=V{1,.84f,.39f}*((f.m==HONEY?186:67)*sheen+24*pow4(1-f.nv)+13*sat(d.y))+f.c*.09f;
    if(f.m==NECTAR)f.c=f.c*.72f;
    f.sp=.29f;f.rough=.29f;
 }
}
void sites(){
 if(!hive.empty())return;
 for(int i=-16;i<=16;i++)for(int j=-6;j<8;j++){
    int k=(i+17)*71+j+14;
    float x=sx*(i+.5f*(j&1))+.03f*bipolar(k);
    float y=sy*j+.061f*cosf(3.91f*x)+.043f*bipolar(k+1);
    if(y<hem(x)+.173f||gap(x,y)||rnd(k+2)<.038f)continue;
    float delay=len(V{x+3.36f,y-.49f,0})<.346f?16.f:1e3f;
    hive.push_back({i,j,support(x,y),delay});
 }
 // Orthogonal and diagonal paths compete around every vacant cell.
 for(int pass=0;pass<9;pass++)for(auto &a:hive)for(const auto &b:hive){
   if(abs(a.row-b.row)>1||abs(a.col-b.col)>2)continue;
   float r=len(a.p-b.p);
   if(r>.674f)continue;
   a.time=min(a.time,b.time+r*(9.27f+1.71f*rnd(71*a.col+13*b.row)));
 }
}
void cells(Stage&g,float t){
 const float radius=.129f;
 for(int i=-26;i<=26;i++)for(int j=-14;j<=20;j++){
    int k=73*(i+26)+j+14;
    float x=(i+.5f*(j&1))*radius*1.73205f,y=j*1.5f*radius;
    if(y<hem(x))continue;
    float z=sticky(x,y);
    V amber=mix(rgb(0xd37921),rgb(0xffcb57),rnd(k));
    float height=.037f*rnd(k+1);
    bool open=rnd(k+8)>.67f;
    int base=g.verts.size();
    const float scale[]={1.059f,.959f,.801f,.753f,.001f};
    const float depth[]={-.236f,0,.001f,-.044f,-.106f};
    for(int ring=0;ring<5;ring++)for(int h=0;h<6;h++){
       float a=tau*h/6+pi*.5f;
       float xx=x+radius*scale[ring]*cosf(a),yy=y+radius*scale[ring]*sinf(a);
       float zz=sticky(xx,yy)+depth[ring]+height;
       if(ring>=3&&open)zz-=.112f;
       V c=ring==0?rgb(0x8e401f):ring<3?amber:ring==3?rgb(0x8d3810):rgb(0x502029);
       if(ring>=3&&!open)c=mix(rgb(0x92360b),rgb(0xeaa027),rnd(k+5));
       V p{xx,yy,zz};
       V outward{cosf(a),sinf(a),0};
       V n=norm(Z*.72f+outward*(ring==0?1.f:ring==1?.63f:ring==2?-.36f:ring==3?-.83f:0.f));
       g.verts.push_back({p,c,p,n});
       if(ring<4){
         int s=base+ring*6+h,b=base+ring*6+(h+1)%6,m=ring==3&&!open?NECTAR:WAX;
         g.faces.push_back({s,b,s+6,m});g.faces.push_back({s+6,b,b+6,m});
       }
    }
    if(gap(x,y)&&rnd(k+4)<.27f)g.ell(NECTAR,{x,y,z-.019f},{.093f,.103f,.066f},rgb(0xd96b0c),{},12);
 }
 // The uncovered cells shed one syrup thread during the display.
 float drip=s(24,116,t);
 V root{.95f,.076f,sticky(.95f,.076f)+.03f};
 g.loft(HONEY,32,9,[&](float u){
    V p=root+V{.023f*sinf(8*u),-u*(.09f+.61f*drip),.031f*sinf(pi*u)+.012f*u};
    return Vertex{p,rgb(0xff8911),gray(.021f+.049f*sq(1-u)+.016f*sin(pi*u))};
 });
 g.ell(HONEY,root+V{.023f,-.09f-.61f*drip,.012f},{.063f,.112f,.061f},rgb(0xffad22),{},18);
}
void worker(Stage&g,Site const&a,float t){
 int k=(a.col+21)*97+a.row;
 float f=t-a.time;
 float alert=pulse(-4,3,17,26,f)+.87f*pulse(41,47,54,63,f);
 float flip=control?0:alert;
 V p=a.p+Z*.138f;
 V uv=g.cam.project(p);
 if(abs(uv.x*g.cam.focal)>uv.z*.52f*g.rw+.67f*g.cam.focal||abs(uv.y*g.cam.focal)>uv.z*.52f*g.rh+.67f*g.cam.focal)return;
 V n=norm(cross(support(p.x+.02f,p.y)-a.p,support(p.x,p.y+.02f)-a.p));
 M R=orient(n,Y)*rz(.098f+.327f*sinf(p.x*2.31f+p.y*1.47f)+.27f*bipolar(k)+.036f*sinf(t*.162f+k));
 auto P=[&](V v){return p+R*v;};
 V dark=rgb(0x1f1621),ochre=rgb(0xed9d37);
 M turn=R*rx(-.087f-2.614f*flip-.062f*sinf(t*.182f+k));
 V hinge=P({0,-.047f,.043f});
 g.globe(STRIPES,13,13,[&](V q,float u,float v){
    float seam=.021f*sinf(24.28f*q.y+1.46f*q.z);
    V w=q*V{.154f*(1+.13f*q.y+seam),.193f,.123f*(1+.08f*q.y+seam)};
    return Vertex{hinge+turn*((w-Y*.179f)*(.978f+.067f*rnd(k+721))),ochre,q};
 });
 g.ell(DOWN,P({0,.018f,0}),{.127f,.114f,.108f},mix(ochre,rgb(0x8e4225),.17f+.47f*rnd(k+8)),R,11);
 for(int m=0;m<47;m++){
   int id=(k+2011)*329+m;
   float x=.99f*bipolar(id*3),y=sqrtf(1-x*x)*bipolar(id*3+1);
   V a{x,y,sqrtf(max(0.f,1-x*x-y*y))};
   V root=P(V{0,.023f,.004f}+a*V{.121f,.103f,.105f});
   V tip=root+R*(a*(.013f+.032f*rnd(id*3+2))-Y*.019f);
   V tint=mix(rgb(0x693221),rgb(0xf1b153),rnd(id*5));
   g.strand(DOWN,1,[&](float u){return Vertex{mix(root,tip,u),tint,a,R*a};},.0061f,.0006f);
 }
 g.ell(ARMOUR,P({0,.136f,.023f}),{.098f,.071f,.081f},dark,R,9);
 for(int d:{-1,1}){
   g.ell(OBSIDIAN,P({.063f*d,.156f,.071f}),{.041f,.036f,.042f},dark,R,7);
   V antenna=P({.08f*d,.234f,.052f+.017f*sinf(.163f*t+k)});
   g.filament(ARMOUR,P({.031f*d,.175f,.031f}),antenna+Y*.033f,antenna,dark,.007f,.003f,3);
   for(int j=0;j<3;j++){
      V root=P({.059f*d,.076f-.071f*j,-.01f});
      V elbow=P({.153f*d,.114f-.119f*j,.012f});
      V foot=a.p+R*V{.152f*d,.181f-.174f*j,0};
      g.bar(ARMOUR,root,elbow,.014f,dark,4,.008f);
      g.bar(ARMOUR,elbow,foot,.011f,ochre,4,.006f);
   }
   g.grid(ELYTRON,3,7,[&](float u,float v){
      float x=.076f+.038f*v+.094f*v*alert+.034f*(2*u-1)*sinf(pi*v);
      float y=.073f-.351f*v;
      float z=.104f+.039f*sinf(pi*v)+.057f*v*(.27f+alert)*sinf(.28f*t+k);
      return Vertex{P({x*d,y,z}),dark,{u,v,0}};
   });
 }
}

V scout(float t){
 float f=s(-14,96,t),bolt=s(87,142,t);
 return {-3.52f+4.96f*f+3.26f*bolt,.319f-.48f*s(0,65,t)+.091f*sinf(.25f*t)+2.68f*bolt,1.56f-.18f*s(9,58,t)+.58f*s(73,111,t)-.26f*bolt};
}
void hunter(Stage&g,float t){
 V center=scout(t);
 float lift=pulse(70,91,109,139,t);
 float evade=s(75,116,t);
 M R=ry(.18f-.76f*evade)*rz(-.17f+.067f*sinf(t*.16f)+1.13f*lift)*rx(.24f+.38f*sinf(t*.09f)+2.76f*lift);
 auto P=[&](V p){return center+R*p;};
 V black=rgb(0x251627),gold=rgb(0xffb11c),red=rgb(0xc84717);
 float wave=sinf(t*1.426f);
 M A=R*rz(-.09f+.19f*sinf(t*.19f)-lift*.63f);
 auto abdomen=[&](V p){return P({-.157f,0,0})+A*p;};
 g.globe(DRUM,47,31,[&](V q,float u,float v){
   float bands=s(.11f,.021f,abs(frac((q.x+1)*3.19f)-.5f));
   float radius=(1+.17f*q.x)*(1-.051f*bands);
   V p=q*V{.421f,.187f*radius,.176f*radius};
   p.x-=.439f;p.y-=.128f*sq(p.x);
   return Vertex{abdomen(p),gold,q};
 });
 g.loft(ARMOUR,13,9,[&](float u){
   return Vertex{abdomen({-.837f-.163f*u,-.097f-.087f*u*u,0}),black,gray(.043f*(1-u)+.001f)};
 });
 g.globe(ARMOUR,33,26,[&](V q,float u,float v){
   V c=mix(black,gold,s(.21f,.113f,abs(q.x-.164f)+.16f*q.y));
   return Vertex{P(q*V{.281f,.237f,.209f}),c,q};
 });
 M head=R*rz(-.29f+.118f*sinf(.14f*t));
 V h=P({.329f,-.046f,0});
 auto H=[&](V q){return h+head*q;};
 g.globe(ARMOUR,30,22,[&](V q,float u,float v){
   V p=q*V{.181f,.203f,.237f};
   return Vertex{H(p),mix(red,gold,s(-.51f,.66f,q.x)),q};
 });
 for(int d:{-1,1}){
   g.ell(OBSIDIAN,H({.064f,.05f,d*.179f}),{.094f,.142f,.072f},black,head*rz(-.23f),23);
   V feeler=H({.111f,.139f,d*.063f}),joint=H({.26f,.32f,d*.144f}),tip=H({.499f,.248f+.06f*wave,d*.301f});
   g.bar(ARMOUR,feeler,joint,.018f,black,8,.014f);
   g.tube(ARMOUR,15,7,[&](float u){return bez(joint,joint+head.x*.116f,tip,u);},black,.015f,.007f);
   g.loft(ARMOUR,16,7,[&](float u){
      V p=H({.088f+.12f*u,-.085f-.138f*u,d*(.081f-.089f*sq(u)+.03f*sin(.22f*t))});
      return Vertex{p,black,gray(.061f*(1-u)+.005f)};
   });
   for(int j=0;j<3;j++){
      float x=.161f-.174f*j;
      V a=P({x,-.109f,d*.121f});
      V b=P({x+.126f-.109f*j,-.208f-.096f*lift,.264f*d});
      V c=P({x+.111f-.164f*j+.076f*sinf(t*.252f+j),-.409f+.033f*wave,d*.178f});
      V tip=c+R*V{-.153f+.06f*j,-.055f,d*.041f};
      g.bar(ARMOUR,a,b,.037f,black,8,.031f);g.bar(ARMOUR,b,c,.027f,red,8,.014f);
      g.ell(ARMOUR,b,gray(.039f),gold,R,10);
      g.bar(ARMOUR,c,tip,.014f,black,7,.006f);
      g.filament(ARMOUR,tip,tip+R.x*.044f-R.y*.051f,tip+R.x*.065f,black,.008f);
   }
   for(int l=0;l<2;l++){
     M wing=rx(-d*(.34f+.59f*wave-.14f*l))*ry(-d*.06f);
     V base{.091f-.18f*l,.147f,.107f*d};
     float span=.928f-.32f*l;
     auto membrane=[&](float u,float v){
        V q{-.54f*v+.37f*(u-.5f)*sinf(pi*v),.047f*sinf(pi*v)*sinf(pi*u),d*(span*v+.197f*(u-.5f)*sinf(pi*v))};
        return P(base+wing*q);
     };
     g.grid(ELYTRON,9,23,[&](float u,float v){return Vertex{membrane(u,v),gold,{u,v,0}};});
     for(int i=0;i<4;i++)g.tube(ARMOUR,16,5,[&](float v){return membrane(i/3.f,v);},i==0?gold:black,.007f,.002f);
   }
 }
}
void grove(Stage&g){
 for(int i=0;i<31;i++){
   V p{9*bipolar(i*7+1),-1.97f+4*bipolar(i*7+3),-3.46f-6*rnd(i*7+4)};
   g.bar(BARK,p-Y*7,p+Y*9+V{2,0,0},.11f+.53f*rnd(i*13+41),rgb(0x4d3541),9);
 }
}
}
void sceneC(Stage&g){
 using namespace Curtail;
 float t=g.frame,move=s(0,135,t),bank=s(69,133,t);
 V target{-1.64f+2.92f*move,-.13f+.314f*bank,.691f+.46f*bank};
 V dir=norm(V{.74f-.89f*pulse(0,39,55,113,t)+.29f*bank,-.067f+.24f*move,1});
 g.view(target+dir*8.87f,target,6.66f+1.39f*move-1.06f*bank,target,21,-.11f+.19f*move);
 g.keep=1.78f;g.ambient=.26f;g.fill=.18f;g.hue=1.04f;g.exposure=1.06f;
 g.sun({-.55f,1,.83f},{0,0,0},12.71f);
 g.edge={.74f,.42f,.21f};g.key={1.03f,.85f,.66f};g.sky=rgb(0xffd87c);g.ground=rgb(0x633456);
 g.zenith=rgb(0x263659);g.horizon=rgb(0x8f6484);g.fogColour=rgb(0x494768);
 g.fogAmount=.64f;g.fogStart=2.55f;g.fogEnd=11;g.grain=1.9f;g.vignette=.65f;g.paint=Curtail::glaze;
 grove(g);cells(g,t);sites();
 for(auto const&a:hive)worker(g,a,t);
 hunter(g,t);
}
