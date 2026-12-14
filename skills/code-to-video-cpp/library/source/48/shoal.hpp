namespace shoal {
struct Tide{
 float frame,build,emerge,lift,fall,sweep,burst,ridge,drain,drop;
 V hull;float tilt;
 Tide(float a):frame(a){
    build=s(8,42,a);emerge=s(14,54,a);lift=s(39,78,a);fall=s(78,91,a);sweep=s(90,125,a);
    burst=bell((a-101)/9);ridge=s(96,121,a);drain=s(93,129,a);drop=s(83,108,a);
    float bob=sin(a*pi/16)*(.056f+.042f*burst);
    tilt=.071f*sinf(a*.138f)-.147f*emerge+.329f*drop-.237f*ridge+.457f*burst;
    hull={-1.253f-.167f*build-.229f*burst,.238f+(2.18f*emerge+.134f*lift)*(1-drop)+1.191f*ridge+.846f*burst+bob-.066f*(1-burst),.026f};
 }
 V axis(float u){
    float high=(emerge*1.38f+.13f*lift);
    float curl=s(.615f,1,u);
    float early=s(-.66f,.18f,build-u*.24f);
    float y=-1.052f+high*1.55f+early*.41f-.318f*u-.698f*sq(u*2-1)+curl*(2.21f*lift-2.916f*fall)-2.988f*drop;
    return {-3.62f+6.21f*u+.422f*curl*(1-lift),y,-.127f+.123f*sinf(u*4)};
 }
 float girth(float u){
    float a=powf(max(.00004f,sinf(pi*u)),.522f);
    return a*(1.56f-1.539f*u)+.141f*pow4(u);
 }
 // A pressure front strips the table. The peaks just ahead and behind it are the displaced mass.
 V bed(float x,float z){
   float n=noise2(x*.92f,z*1.34f)+.24f*noise2(4*x,4*z);
   float y=.081f+.064f*n;
   float dist=sqrtf(sq(x-2.797f)+sq(z)+.001f);
   float sweepAge=(frame-89)-dist*4.15f;
   float flow=s(-1,6,sweepAge);
   float fill=s(3,21,sweepAge);
   float stroke=z+.149f*sinf(x*1.64f)+.517f*cosf(.436f*x)+.091f*n;
   float rake=pow4(sinf(6.692f*stroke+1.52f*sin(2.44f*stroke)));
   float edge=bell((abs(stroke)-1.648f)*3.1f);
   float wash=s(-.92f,1.07f,-x+build*10.69f-5.46f);
   float comb=pow4(sinf(dist*8.759f+.76f*n));
   float strip=s(2.03f,.32f,abs(stroke));
   float pre=(.091f+.105f*rake+.092f*n)*(1-.837f*strip*wash)+(.292f+.145f*rake)*edge*wash;
   float crest=(.343f+.1f*n)*bell((sweepAge-.1f)*.4f);
   float rawPost=.026f+.159f*comb*(1-.651f*fill)+.016f*n;
   float bank=bell((x+1.429f)*1.059f)*bell(4.61f*(z+.09f*sinf(x*2)))*ridge;
   y+=mix(pre,rawPost,flow)+crest+1.303f*bank;
   float mass=mix(.49f+.112f*n+.315f*rake-.501f*strip*wash+.57f*edge*wash,.061f+(.402f-.273f*fill)*comb+.117f*n,flow)+bank+crest*2;
   return {max(0.f,y),sat(mass),fill};
 }
};
void ship(Stage& d,Tide& t){
 V wood=rgb(0x793114),rust=rgb(0xb84813),sand=rgb(0xffcb64),dark=rgb(0x271929);
 M R=rz(t.tilt)*ry(-.171f+.1f*t.ridge)*rx(.044f);
 V p=t.hull;
 auto L=[&](float x,float y,float z){return p+R*V{x,y,z};};
 for(int j:{-1,1}){
   auto hull=[&](float u,float v){
     float x=(2*u-1)*(.914f+.192f*v);
     float b=pow4(2*u-1);
     float y=v*.331f+.126f*b+(.5f-u)*.056f;
     float z=(.235f+.143f*v)*(1-b)*j;
     return V{x,y,z};};
   d.grid(WOOD,34,5,[&](float u,float v){V q=hull(u,v);return Vertex{p+R*q,mix(wood,rust,v),q};});
   for(int k=0;k<3;k++)d.tube(WOOD,28,6,[&](float u){return p+R*hull(u,k*.5f);},k?dark:sand,.019f);
   for(int k=-3;k<=3;k++){
     V q=hull(k*.101f+.5f,.717f);
     d.ell(BRIGHT,p+R*q,gray(.034f),{301,173,48},R,9);
   }
   for(float x:{-.457f,.321f}){
     V q=hull(.5f+x*.5f,.571f);
     d.ring(MATTE,p+R*q,R,.104f,.032f,dark,20);
   }
 }
 d.grid(WOOD,35,5,[&](float u,float v){
   float x=(2*u-1),b=pow4(x);
   V q{x*1.104f,.328f+.126f*b+(.5f-u)*.056f,(v-.5f)*.751f*(1-b)};
   return Vertex{p+R*q,sand,q};});
 for(int k=0;k<4;k++){
   d.ring(WOOD,L(-.758f,.401f+.031f*k,0),R*rx(pi/2),.114f,.025f,k%2?sand:wood,17);
 }
 for(int i=-1;i<=1;i++)d.bar(MATTE,L(-.682f+i*.109f,.391f,.209f),L(-.682f+i*.109f,.556f,.209f),.008f,dark);
 d.bar(MATTE,L(-.796f,.561f,.209f),L(-.564f,.561f,.209f),.009f,dark);
 d.box(WOOD,L(.153f,.551f,0),{.348f,.19f,.261f},rust,R);
 d.box(WOOD,L(.016f,.512f,.267f),{.082f,.177f,.014f},dark,R);
 d.ell(BRIGHT,L(.052f,.51f,.285f),gray(.014f),sand);
 d.ring(WOOD,L(.292f,.519f,.278f),R,.096f,.034f,sand);
 d.box(WOOD,L(.134f,.815f,0),{.401f,.184f,.273f},dark,R);
 for(int i=0;i<4;i++)d.box(BRIGHT,L(-.165f+i*.198f,.82f,.271f),{.074f,.117f,.011f},{362,221,95},R);
 for(int i=0;i<3;i++)d.box(BRIGHT,L(-.269f,.821f,-.171f+i*.161f),{.004f,.118f,.063f},{337,188,33},R);
 d.box(WOOD,L(.148f,1.023f,0),{.474f,.047f,.363f},rust,R);
 d.solid(WOOD,L(.341f,1,0),L(.371f,1.298f,0),.126f,dark);
 d.solid(WOOD,L(.368f,1.171f,0),L(.371f,1.243f,0),.132f,sand);
 V mast=L(-.513f,1.766f,0);
 d.bar(WOOD,L(-.516f,.38f,0),mast,.036f,dark,11,.019f);
 d.bar(WOOD,L(-.856f,1.328f,0),L(-.21f,1.328f,0),.021f,dark);
 d.ell(BRIGHT,mast,gray(.054f),{364,237,111});
 for(int j:{-1,1}){
    V q=L(1.022f*j,.421f,.042f);
    d.bar(MATTE,mast-R.y*.103f,q,.009f,dark,6);
    d.bar(MATTE,L(-.521f+j*.311f,1.328f,0),mast,.008f,dark,5);
    d.bar(MATTE,q,q+R.y*.231f,.013f,dark);
 }
 d.grid(CLOTH,21,4,[&](float u,float v){
   V a{.648f*u,-.084f-.21f*v*(1-u)+.036f*sin(u*6+t.frame*.177f),.13f*sinf(u*11-t.frame*.145f)*u};
   return Vertex{mast+R*a,rust,a};});
}
void whale(Stage& d,Tide& t){
 auto surface=[&](float u,float a){
   V axis=t.axis(u);
   float r=t.girth(u);
   V q{0,r*sinf(a),r*cosf(a)};
   V d{6.21f*u,q.y,q.z};
   return Vertex{axis+q*(1+.024f*noise(d*4.4f)),{.995f,1,0},d};};
 d.grid(GRAIN,116,64,[&](float u,float v){
    float a=(v-.5f)*tau;
    auto w=surface(u,a);
    float wisp=pulse(.0f,.16f,.31f,.5f,u)*s(-.013f,-.191f,sinf(a));
    float grooves=pow4(cosf(11.2f*(a-.094f*sinf(u*9))));
    w.col.x-=wisp*(.381f+grooves*.39f);
    float lines=.151f+sin(33*a+.45f*cosf(u*27)+.943f*sinf(u*6));
    w.col.x-=.326f*s(.372f,.957f,sinf(a))*s(-.18f,.251f,lines)*pulse(.05f,.131f,.57f,.864f,u);
    w.col.x-=s(.783f,.976f,sinf(a))*.119f;
    return w;},false,true);
 V e=surface(.272f,.057f).p;
 d.ell(GRAIN,e,{.198f,.112f,.081f},{.29f,1,0},{},23,.081f);
 d.ell(GRAIN,e+Z*.064f,{.113f,.102f,.069f},{1,1,0},{},24);
 d.ell(BRIGHT,e+V{-.041f,.041f,.124f},gray(.024f),{332,228,86});
 d.tube(GRAIN,37,8,[&](float v){return surface(.004f+.246f*v,-.133f-.106f*sinf(pi*v)).p+Z*.011f;},{.24f,1,0},.021f,.012f);
 d.tube(GRAIN,20,8,[&](float v){return e+V{-.184f+.351f*v,.121f+.077f*sinf(v*pi),.029f-.084f*v};},{.587f,1,0},.044f,.01f);
 for(int j:{-1,1}){
   V flipper=surface(.354f,j>0?-.24f:pi+.24f).p;
   V tip=flipper+V{1.191f,-.831f-.332f*t.lift+.612f*t.fall,j*.832f};
   d.loft(GRAIN,31,14,[&](float u){
      V q=bez(flipper,flipper+V{.413f,.238f,.506f*j},tip-X*.716f,tip,u);
      float r=max(.001f,(1-u)*(.221f+.41f*sinf(pi*u)));
      return Vertex{q,{.864f+.111f*sinf(pi*u),1,0},{r,r*.36f,0}};},Z);
 }
 V fin=surface(.596f,.5f*pi).p;
 d.loft(GRAIN,20,16,[&](float u){
   V q=bez(fin-X*.116f,fin+Y*.476f,fin+V{.55f,.49f,0},u);
   return Vertex{q,{.892f,1,0},{.287f*(1-u),.116f*(1-u),0}};},Z);
 V axis=t.axis(1),ridge=axis+V{.091f,.071f,0};
 for(int j:{-1,1}){

   V end=axis+V{1.034f,.847f*float(j)+.193f-.173f*t.fall,j*.922f};
   d.loft(GRAIN,36,18,[&](float u){
     V q=bez(ridge,axis+V{-.217f,.55f*j,.591f*j},end-X*.721f,end,u);
     float r=.153f*(1-u)+.362f*powf(max(0.f,sinf(pi*u)),.72f);
     return Vertex{q,{.94f-.161f*u,1,0},{r,r*.268f,0}};
   },norm(V{.183f,-.914f,.844f}));
 }
}
void cascade(Stage& d,Tide& t){
 // Densely spaced 3D clumps ride a ballistic arc. Small grains persist in the troughs.
 for(int k=0;k<1541;k++){
   float x=2.696f+.546f*bipolar(k*17+7);
   float z=1.117f*bipolar(k*23+9);
   float release=87.f+8*rnd(k*19+73),span=13+24*rnd(k*57);
   float a=sat((t.frame-release)/span);
   float step=2.431f*bipolar(k*12+21);
   float range=1.53f+2.035f*rnd(k*2+63);
   x+=sinf(step)*range*a;z+=cosf(step)*range*.737f*a;
   float size=.007f+.024f*pow4(rnd(k*158+541));
   float y=.126f+4*a*(1-a)*(.271f+.054f*span*rnd(k*9+702));
   if(a>=1||a<=0)continue;
   d.ell(GRAIN,{x,y,z},gray(size),{.748f+.252f*rnd(k*76),1,0},{},5);
 }
 for(int k=0;k<1065;k++){
   float u=rnd(k*23+9),a=pi*rnd(k*12+49);
   auto axis=t.axis(u);float r=t.girth(u);
   float fall=s(31+u*47,71+42*u,t.frame);
   float size=.006f+.016f*pow4(rnd(k*18));
   V p=axis+V{0,cosf(a)*r,sinf(a)*r}*(1+size*.821f);
   p.y-=.32f*fall;
   p.z+=.213f*fall;
   if(p.y<=0)continue;
   d.ell(GRAIN,p,gray(size),{.669f+.34f*rnd(k*11),1,0},{},5);
 }
}
void expose(Stage& d){
 float f=d.frame,a=floorf(f*.5f)*2;
 Tide t(a);
 float dive=s(3,83,f),pull=s(0,54,f),in=s(108,143,f);
 V aim{-1.043f+1.204f*pull-1.542f*in,.576f+1.54f*t.emerge-.916f*t.drop+.619f*in,0};
 V eye=aim+V{-2.71f+3.32f*dive,7.75f-5.516f*dive+.547f*in,5.81f+5.173f*dive};
 d.view(eye,aim,6.191f+3.78f*pull-3.531f*in,t.hull,19,.032f-.065f*dive);
 d.sun({-1.211f,.661f,.23f},{0,1,0},11.67f);
 d.sky=rgb(0xffd99c);d.ground=rgb(0xcf7f35);d.key={1.196f,.941f,.622f};d.edge={.47f,.26f,.089f};d.ambient=.313f;d.fill=.117f;
 d.horizon=rgb(0xffedb5);d.zenith=rgb(0xf0b455);d.keep=.911f;d.vignette=.37f;d.grain=2.42f;d.bloom=.077f;
 d.fogStart=1.35;d.fogAmount=.91f;d.fogColour=rgb(0xffda8d);d.fogEnd=9;
 d.grid(GRAIN,246,187,[&](float u,float v){
   float x=(2*u-1),z=(2*v-1);
   x*=6.436f+29.347f*pow8(x);z*=5.438f+38.158f*pow8(z);
   V h=t.bed(x,z);
   return Vertex{{x,h.x,z},{h.y,0,h.z},{x,h.x*.437f,z}};});
 whale(d,t);ship(d,t);
 if(!control)cascade(d,t);
}
}
