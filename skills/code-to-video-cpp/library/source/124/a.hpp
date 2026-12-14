// House lights. The wave travels over the stalls before the stage swallows it.
struct FilmA:Stage{
 using Stage::Stage;
 enum{PLUSH=SPECIAL,FLOOR,CHAIR};
 V ink=rgb(0x171226),silk=rgb(0xee322e),paper=rgb(0xffedc7),gilt=rgb(0xfcc16d),oak=rgb(0xb05932),green=rgb(0x18524f);
 V bulb={422,221,94},skin=rgb(0xffba7f);
 float f,squash,lift,spit,exitHouse,part,landing;
 float floorY=.597f;
 V keyPoint,foot;
 V atmosphere(V c,V p,float z,int m)override{
   float h=p.y-floorY;V offset=p-keyPoint+V{.27f*h,0,-.43f*h};
   float cone=s(1.07f,.77f,len(V{offset.x,0,offset.z*.87f})+.044f*h);
   if(m==BRIGHT)return c;
   float pool=bell((p.x-.232f)/2.17f)*bell((p.z+.73f)/1.78f);
   V filter=V{.52f,.32f,.412f}+V{.59f,.54f,.414f}*cone+V{.26f,.23f,.192f}*pool;
   V l=c*filter;
   float fly=control?0:pulse(76,84,107,112,f)*bell(p.x/.77f)*s(.62f,1.4f,p.y);
   if(m==MATTE||m==HIDE||m==GLAZE||m==CLOTH||m==PLUSH)l+=c*(.81f*fly)+V{21,19,32}*fly;
   if(m==GOLD)l+=c*.125f;
   if(m==CHAIR)l+=c*.186f;
   return mix(l,rgb(0x4a1719),s(8,15,z)*.52f);
 }
 V custom(int m,V p,V n,V e,V col,V q,int x,int y,float z)override{
   float A=ao(x,y,n,z),sh=shade(p,n),rim=sq(1-sat(dot(e,n))),d=sat(.164f+.83f*dot(n,lamp));
   float velvet=sn(287*q.x+cs(q.y*17))*cs(181*q.y+q.x*5)+.57f*noise(q*168);
   V c;
   if(m==FLOOR){
     float u=q.z*5.21f,v=q.x*.59f+floorf(u)*.274f;
     float board=s(.018f,.003f,min(abs(frac(u)-.5f),abs(frac(v)-.5f)));
     float grain=noise2(q.x*2.6f,q.z*93+sn(q.x*5))+noise(q*92)*.44f;
     V wood=col*(.95f-.36f*board+.098f*grain+.073f*noise2(floorf(v),floorf(u)));
     c=wood*sqrt3(V{.25f,.23f,.31f}+key*(sh*d))*(.28f+.72f*A);
     c+=V{1,.75f,.43f}*(.76f+.24f*grain)*(38*pow16(sat(dot(n,norm(e+lamp))))+23*rim);
   }else{
     float silk=pow4(sat(.52f*rim+.61f-.13f*n.y));
     c=col*sqrt3(V{.157f,.117f,.164f}+V{1.28f,.76f,.41f}*(sh*d))*(A*(.96f+.043f*velvet+.041f*noise(q*14)));
     c+=V{1,.54f,.27f}*(72*silk*A+19*rim*sh+13*pow16(sat(dot(n,norm(e+lamp)))));
   }
   return atmosphere(c,p,z,m);
 }
 float wave(float x,float z,float time=-1){
    if(control)return 0;
    return bell(((time<0?f:time)-(39.6f+(3.81f-z)*10.25f+abs(x)*3.48f))/6.49f)*bell(x/1.47f);
 }
 V deck(float x,float z,float at=-1){
    float u=z+.72f,h=wave(x,z,at);
    float lift=at<0?this->lift:pulse(73,82,83,98,at);
    float squash=at<0?this->squash:pulse(49,74,78,96,at);
    float tip=bell(x/.944f)*lift;
    return {x*(1-.107f*squash),floorY+.196f*h+tip*(.664f+.243f*u)-.178f*squash*bell(x/1.49f),z-.19f*h-.311f*tip};
 }
 void seating(){
   V wine=rgb(0xc42734),deep=rgb(0x8d1029);
   for(int row=0;row<9;row++){
     for(int i=-7;i<=7;i++){
       float x=i*.461f, z=.439f+row*.495f-.054f*x*x;
       if(z<.328f)continue;
       float wv=wave(x,z);
       V p{x*(1-.073f*wv),-.179f+.196f*z+.91f*wv,z-.26f*wv};
       M B=ry(-.108f*x)*rx(-.069f-.73f*wv),seat=B*rx(1.04f*wv);
       auto A=[&](V q){return p+B*q;};
       block(MATTE,A({0,-.113f,0}),{.164f,.17f,.135f},ink,B);
       block(CHAIR,A({0,.127f,.112f}),{.197f,.224f,.055f},wine,B,.053f);
       block(CHAIR,p+seat*V{0,.008f,-.063f},{.199f,.047f,.166f},deep,seat,.04f);
       spline(GOLD,A({-.192f,.187f,.124f}),A({-.19f,.425f,.121f}),A({.19f,.425f,.121f}),A({.192f,.187f,.124f}),gilt,.012f,.012f,11,5);
       block(GOLD,A({0,.26f,.168f}),{.039f,.024f,.009f},gilt,B);
       for(int d:{-1,1}){
        V a=A({.204f*d,.066f,.093f});
        bar(GOLD,a,a-B*Z*.277f,.019f,gilt,5);
        bar(MATTE,a-B*Z*.217f,a-B*Z*.217f-B*Y*.277f,.022f,oak,5);
       }
     }
   }
   block(MATTE,{0,-.77f,1.74f},{4,.34f,3.86f},ink);
 }
 V frame(float x,int d){
   float k=1-sq(x),p=squash;
   float y=d==1?2.55f+.994f*k-.96f*p*k*s(82,72,f)+.22f*lift:floorY-.128f+.211f*x*x+.244f*p*k+.28f*lift*k;
   float dz=d==1?-1.56f:.206f;
   return {x*3.01f*(1-.225f*p),y,dz+.18f*cs(2*x)-.54f*x*x+.283f*p*k};
 }
 void stage(){
   grid(FLOOR,84,45,[&](float u,float v){
      float x=(u*2-1)*4.3f,z=-4.06f+v*(4.37f-.38f*sq(x/3));
      return Vertex{deck(x,z),rgb(0xe9a15e),V{x,0,z}};
   });
   grid(PLUSH,92,19,[&](float u,float v){
      float x=(u*2-1)*3.18f;
      V p=deck(x,.322f-.38f*sq(x/3))-Y*(1.14f*v)+Z*(.027f*cs(93*u));
      return Vertex{p,rgb(0x831826),V{u*6,v,0}};
   });
   for(int d:{-1,1}){
     grid(PLUSH,110,22,[&](float u,float v){
       float x=2*u-1;V p=frame(x,d);
       float radius=.132f+.119f*squash;
       V q{0,radius*cs(tau*v),radius*.96f*sn(tau*v)};
       return Vertex{p+q,silk,V{x*3,q.y,q.z}};
     },false,true);
     for(int l:{-1,1})tube(GOLD,87,7,[&](float u){return frame(2*u-1,d)+V{0,l*(.136f+.104f*squash),.059f};},gilt,.025f);
     for(int i=0;i<44;i++){
       float x=(i+.5f)/22-1;V p=frame(x,d)+Z*(.141f+.113f*squash);
       ell(GOLD,p,gray(.048f),gilt,{},8);
       ell(BRIGHT,p+Z*.043f,gray(.029f),bulb*(.82f+.18f*sn(8*x-f*.125f)),{},8);
     }
   }
   for(int d:{-1,1}){
     // Raked velvet, gathered into both sides when the magician leaves.
     auto curtain=[&](float u,float v){
       float gather=part*(1-.54f*sq(v));
       float x=.005f+u*3.96f+gather*.916f*(1-u);
       float a=u*15.43f*tau+.51f*sn(6*v+u*10)+.43f*part;
       float z=-2.15f+.076f*cs(a*2)+.138f*sn(a)-.17f*sq(v)+.16f*squash;
       return V{x*d,.532f+v*4.19f+.041f*sn(a*1.54f),z};
     };
     grid(PLUSH,148,44,[&](float u,float v){return Vertex{curtain(u,v),rgb(0xcd1533),{4*u,4*v,0}};});
     tube(GOLD,42,6,[&](float t){return curtain(.0f,t)+Z*.025f;},gilt,.025f);
     for(float h:{.032f,.05f})tube(GOLD,147,6,[&](float u){return curtain(u,h)+Z*.019f;},gilt,.018f);
   }
   block(BRIGHT,{0,2.14f,-5.73f},{6,4,.07f},rgb(0x3e727b));
   block(FLOOR,{0,.539f,-4.53f},{4.3f,.051f,.96f},oak);
   for(int d:{-1,1}){
     for(int j=0;j<5;j++){
        V c{(.4f+.32f*j)*d,1.73f,-5.19f};
        block(MATTE,c,{.049f,1.86f,.061f},green);
        for(int i=0;i<12;i++)ell(BRIGHT,c+V{0,i*.231f-.891f,.089f},gray(.037f),V{95,194,166}, {},8);
     }
   }
   for(int i=0;i<5;i++){
     auto scallop=[&](float u,float v){
       float x=((i+u)/5.f)*6.6f-3.3f;V e=frame(x/3.37f,1);
       return V{x,e.y+.61f*v-.237f*sn(pi*u)*(1-v)+.022f*sn(63*u),-1.64f+.114f*sn(43*u)+.165f*sn(pi*u)};
     };
     grid(PLUSH,49,8,[&](float u,float v){return Vertex{scallop(u,v),rgb(0xb51f29),{2*u,v,0}};});
     for(float y:{0.f,.11f})tube(GOLD,48,6,[&](float u){return scallop(u,y)+Z*.018f;},gilt,.021f);
     for(int j=0;j<23;j++){
       V p=scallop((j+.5f)/23,0);
       bar(GOLD,p,p-Y*.11f,.012f,gilt,5,.022f);
     }
   }
 }
 void boxes(){
    for(int d:{-1,1}){
     for(int i=0;i<2;i++){
       float x=d*(2.494f-.432f*squash+i*.36f);
       V p{x,.41f,-1.15f+.09f*i};
       prof(GOLD,p,{{-.25f,.224f},{0,.245f},{.19f,.185f},{.3f,.139f},{2.3f,.118f},{2.47f,.196f},{2.59f,.232f},{2.64f,.118f},{2.88f,.098f}},gilt,{},24);
       for(int j=0;j<7;j++){
          tube(GOLD,52,5,[&](float t){return p+horiz(t*12+j*tau/7)*.144f+Y*(.319f+t*1.96f);},bronze(),.018f);
       }
       for(int j=0;j<7;j++){
         V q=p+Y*(.5f+.272f*j)+Z*.169f;
         ell(GOLD,q,gray(.053f),gilt,{},9);ell(BRIGHT,q+Z*.046f,gray(.031f),bulb,{},8);
       }
     }
     block(PLUSH,{d*3.43f,1.47f,.12f},{.28f,2.62f,3.7f},rgb(0x91142c));
     for(int j=0;j<2;j++)for(int k=0;k<4;k++){
       V p{d*3.04f,.007f+j*1.73f,-1.41f+1.81f*k};
       M R=ry(.21f*d);
       prof(PLUSH,p,{{0,.53f},{.144f,.72f},{.437f,.765f},{.581f,.81f}},rgb(0xae1c2a),R,29);
       for(float a:{.14f,.44f,.57f})ring(GOLD,p+Y*a,rx(pi/2),.72f+.146f*(a-.14f),.037f,gilt,29,6);
       for(int i=0;i<19;i++){
         V a=p+horiz(tau*i/19)*.76f;
         bar(GOLD,a+Y*.14f,a+Y*.46f,.021f,gilt,6);
         ell(BRIGHT,a+Y*.51f,gray(.037f),bulb,{},8);
       }
       V c=p+Y*1.19f-X*(.226f*d);
       ring(GOLD,c,ry(-1.12f*d),.16f,.028f,gilt,25,7);
       ell(BRIGHT,c,{.086f,.15f,.086f},bulb,{},14);
     }
    }
 }
 V bronze(){return rgb(0xa05022);}
 void performer(){
   float nod=pulse(5,26,43,55,f)+pulse(53,66,72,81,f);
   float panic=control?0:s(61,78,f);
   float throwTime=control?0:sat((f-81)/27);
   float spin=throwTime*tau;
   V p=deck(.013f,-.798f);
   if(!control&&f>81)p=foot+V{-.43f*throwTime,.47f*4.f*throwTime*(1-throwTime)+(floorY-foot.y)*throwTime,-3.42f*throwTime};
   M D=rx(-spin)*rz(.318f*sn(throwTime*pi));
   float squat=.116f*panic*(1-throwTime);
   p+=(Y-D*Y)*(.59f-squat);
   V hip=p+D*Y*(.59f-squat);
   M B=D*ry(-.28f+.124f*sn(.074f*f))*rx(nod*1.129f-.17f*panic)*rz(.069f*sn(.118f*f));
   auto A=[&](V q){return hip+B*q;};
   V navy=rgb(0x183252);
   for(int d:{-1,1}){
     V ankle=p+D*V{d*.109f,.058f,0},knee=p+D*V{d*.105f,.298f-squat*.49f,.028f+.144f*panic};
     V root=hip+D*X*(.063f*d);
     loft(MATTE,16,11,[&](float u){
        V j=sampleSpline({ankle,knee,root},u);float q=.045f+.019f*u+.011f*cs(3*tau*u)+.021f*u*u;
        return Vertex{j,navy,{q,q*.99f,0}};
     });
     ell(GLAZE,ankle+D*Z*.062f,{.069f,.052f,.139f},ink,D*ry(.31f*d),16);
     ell(GOLD,ankle+D*Y*.033f+D*Z*.072f,{.045f,.018f,.013f},gilt,D,12);
     grid(MATTE,6,16,[&](float u,float v){
       V q{d*(.012f+.129f*u)*(1-.67f*v),.071f-.463f*v,-.077f-.158f*v-.061f*sn(v*4+f*.169f)};
       return Vertex{A(q),navy,q};
     });
   }
   prof(MATTE,hip,{{-.058f,.136f},{.039f,.143f},{.145f,.109f},{.306f,.18f},{.387f,.201f},{.408f,.149f},{.43f,.077f}},navy,B,28,.71f);
   grid(CLOTH,10,8,[&](float u,float v){V q{(u-.5f)*v*.199f,.076f+.344f*v,.083f+.061f*v-.01f*sq(2*u-1)};return Vertex{A(q),paper,q};});
   for(int d:{-1,1}){
      grid(MATTE,5,9,[&](float u,float v){
        V q{d*(.011f+v*(.087f+.066f*u)),.083f+v*.312f,.097f+.061f*v-.044f*u};return Vertex{A(q),green,q};
      });
      ell(PLUSH,A({.043f*d,.392f,.15f}),{.052f,.039f,.023f},silk,B*rz(.24f*d),12);
      V shoulder=A({d*.168f,.36f,0});
      float reach=(d>0?.0f:.21f)*nod;
      V hand=A({d*(.448f-.426f*reach*4.76f),.201f+.09f*sn(.115f*f)+.069f*nod+.256f*panic,.097f+.08f*nod+.059f*reach});
      V elbow=mix(shoulder,hand,.5f)+B*V{d*(.053f+.342f*reach),-.098f-.18f*reach,-.047f};
      loft(MATTE,15,11,[&](float u){
         V q=sampleSpline({shoulder,elbow,hand},u);
         float r=.062f-.021f*u+.009f*cs(u*6*pi);
         return Vertex{q,navy,{r,r*.96f,0}};
      });
      V h=norm(hand-elbow);
      bar(CLOTH,hand-h*.038f,hand+h*.019f,.051f,paper,12,.048f);
      V m=hand+h*.062f;M R=orient(h,B*Y);
      ell(CLOTH,m,{.032f,.059f,.065f},paper,R,14);
      for(int k=0;k<4;k++){
         V j=m+R*Y*((k-1.5f)*.024f);
         bar(CLOTH,j,j+h*(.081f+.02f*sn((k+1)*pi/5))+R*Y*((k-1.5f)*.014f),.015f,paper,8,.01f);
      }
      bar(CLOTH,m,m+R*X*.037f+R*Y*.073f,.022f,paper,8,.014f);
   }
   for(int i=0;i<3;i++)ell(GOLD,A({0,.174f+.067f*i,.147f}),gray(.013f),gilt,{},8);
   M H=B*rx(-.469f*nod-.157f*panic)*ry(.22f*sn(f*.072f));
   V head=A({0,.577f,.04f});
   auto h=[&](V p){return head+H*p;};
   bar(HIDE,A({0,.354f,0}),head,.079f,skin);
   globe(HIDE,31,24,[&](V q,float u,float v){
     V p=q*V{.146f*(.89f+.17f*q.y),.166f,.143f};p.z+=.012f*bell(q.y,-.78f,.26f);
     return Vertex{h(p),skin,p};
   });
   ell(HIDE,h({0,-.011f,.142f}),{.044f,.051f,.072f},rgb(0xff8953),H,20);
   ell(MATTE,h({0,-.088f,.13f}),{.048f,.011f+.034f*panic,.015f},ink,H,14);
   for(int d:{-1,1}){
     ell(HIDE,h({d*.126f,-.012f,.003f}),{.037f,.048f,.025f},skin,H,13);
     ell(MATTE,h({d*.098f,.051f,-.03f}),{.042f,.12f,.099f},ink,H,16);
     V p=h({d*.054f,.034f,.129f});float open=1-.74f*nod;
     ell(GLAZE,p,{.036f,.044f*open,.025f},paper,H,15);
     ell(GLAZE,p+H*V{.003f,-.009f,.024f},{.015f,.024f*open,.009f},ink,H,11);
     spline(MATTE,h({.029f*d,.068f+.024f*panic,.128f}),h({.052f*d,.106f,.129f}),h({.074f*d,.108f,.1f}),h({.083f*d,.063f,.088f}),ink,.013f,.005f);
     spline(MATTE,h({0,-.042f,.155f}),h({d*.061f,-.022f,.186f}),h({.117f*d,-.11f,.175f}),h({.124f*d,-.01f,.154f}),ink,.024f,.003f);
   }
   // The hat inherits the acceleration of the stage and comes back alone.
   V hat=h({0,.118f,-.011f});M HR=H;
   if(!control&&f>81){
      float u=sat((f-81)/36);
      M qb=ry(-.28f+.124f*sn(.074f*81))*rx(-.17f)*rz(.069f*sn(.118f*81));
      V start=foot+Y*.474f+qb*V{0,.577f,.04f}+qb*rx(-.157f)*ry(.22f*sn(81*.072f))*V{0,.118f,-.011f};
      hat=mix(start,V{.29f,.616f,-.177f},u)+Y*(2.49f*u*(1-u)+.282f*landing)+X*(.87f*sn(pi*u));
      HR=rz(-tau*u+.31f*landing)*rx(.61f*sn(tau*u)-.33f*(1-u));
   }
   prof(MATTE,hat,{{-.012f,.01f},{-.011f,.216f},{.005f,.219f},{.018f,.133f},{.205f,.158f},{.237f,.151f},{.238f,0}},ink,HR,36,.9f);
   prof(PLUSH,hat,{{-.013f,.087f},{-.013f,.001f}},silk,HR,30,.91f);
   prof(PLUSH,hat,{{.021f,.138f},{.083f,.144f}},silk,HR,36,.91f);
   ell(GOLD,hat+HR*V{.088f,.066f,.108f},gray(.031f),gilt,HR,14);
 }
 void direct()override{
    f=Stage::frame;float dolly=s(18,51,f)-.471f*s(101,143,f);
    squash=control?0:pulse(49,74,78,96,f);
    lift=control?0:pulse(73,82,83,98,f);
    part=control?0:pulse(74,90,98,113,f);
    landing=pulse(117,124,124,131,f)+.32f*pulse(131,136,136,141,f);
    float dive=s(104,143,f);
    V eye{.782f-.83f*dolly,2.11f+1.69f*dolly,4.6f+1.67f*dolly};
    V look{0,1.377f-.492f*dolly+.45f*pulse(67,84,97,111,f)-.264f*dive,-.69f};
    view(eye,look,len(eye-look)*(.777f+.151f*dolly),{0,1.29f,-.72f},3.78f,.022f*sn(.032f*f));
    sun({-.54f,1.71f,.87f},{0,.94f,-.43f},8.44f);
    keyPoint={.023f+.246f*s(103,126,f),.52f,-.73f+.58f*s(103,126,f)};
    grain=2.04f;ambient=.294f;fill=.206f;edge={.56f,.411f,.16f};key={1.36f,1.06f,.78f};ground=rgb(0xe48862);sky=rgb(0x958cac);
    bloom=.134f;vignette=.54f;softness=.052f;
    foot=deck(.013f,-.798f,81);
    boxes();stage();seating();performer();
 }
 void mist()override{
    for(int i=0;i<29;i++){
      float h=3.9f*i/28.f;V p=keyPoint+V{-.27f*h,h,.43f*h};
      splat(p,1.091f-.039f*h,V{295,191,91},.0106f,true,.21f);
    }
 }
};
