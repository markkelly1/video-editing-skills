// A running stitch gathers a round roof from its hem.
struct FilmC:Stage{
 using Stage::Stage;
 enum {SATIN=SPECIAL,VEL, PATCH};
 float f,pull,gather,flutter,fall;
 V rose=rgb(0xcb243d),meringue=rgb(0xffebb1),sea=rgb(0x077878),gilt=rgb(0xe99533),vel=rgb(0x153265),lightBulb={377,236,121};
 V axis{.78f,0,-2.23f},loop,needle,snag;
 M hoopR;
 float draw(float t){return .21f*pulse(21,38,42,50,t)+.14f*s(26,48,t)+.86f*s(51,95,t)-.04f*s(100,116,t);}
 V background(float x,float y) override{
   V d=ray(x,y);
   float q=fb(5*d.x+.002f*f,14*d.y-.12f*cs(7*d.x));
   V c=mix(rgb(0xffab62),rgb(0x5b497c),s(-.12f,.235f,d.y+.092f*q));
   float a=len(d-norm(V{.288f,.056f,-1}));
   return c+rgb(0xffebb2)*(.47f*bell(a/.192f)+.8f*s(.045f,.043f,a)+.32f*s(.1f,.62f,q));
 }
 V custom(int m,V p,V n,V e,V col,V q,int x,int y,float z)override{
   float a=ao(x,y,n,z),sh=shade(p,n),d=dot(n,lamp),grazing=1-sat(dot(e,n));
   float thread=sn(660*q.x+1.3f*sn(q.y*28))*cs(498*q.y)+.76f*noise(q*189);
   if(m==SATIN){
      float u=q.x,v=q.y;
      float span=frac(u*24),stripe=frac(u*12);
      col=mix(rose,meringue,s(.47f,.5f,stripe)*s(1,.98f,stripe));
      float hem=max(s(.071f,.026f,min(span,1-span)),s(.944f,.96f,v));
      float diamond=abs(span-.5f)+abs(v-.81f)*3;
      col=mix(col,gilt,max(hem,s(.045f,.011f,abs(diamond-.23f))));
      col=mix(col,vel,s(.019f,.008f,abs(v-.934f)));
      float fill=sh*sat(.28f+.73f*d)+.38f*sat(-d);
      V l=V{.22f,.17f,.31f}+V{1.26f,.86f,.54f}*fill;
      float silk=pow4(sat(dot(n,norm(lamp+e))));
      return col*sqrt3(l)*((.56f+.44f*a)*(.974f+.039f*thread+.049f*noise(V{q.x*155,q.y*11,18})))+V{1,.73f,.29f}*(42*silk+44*sq(grazing));
   }
   if(m==PATCH){
      float dotL=.39f+.63f*sat(d+.36f);
      V c=col*(dotL*a*(.99f+.068f*thread+.1f*noise(q*126)));
      return c+V{1,.89f,.6f}*(33*cs(q.x*582+1.2f*sn(q.y*90))*.38f+27*sq(grazing)+25*pow4(sat(dot(n,norm(lamp+e)))));
   }
   return col*sqrt3(V{.39f,.29f,.45f}+key*(sh*sat(.27f+d)))*((.95f+.098f*thread+.057f*noise(q*228))*a)+rgb(0xb46070)*(.19f*sq(grazing));
 }
 V roof(float u,float v,float t){
   float g=control?0.f:draw(t-3.51f-4.f*(1-v))+flutter*sn(pi*v)*.031f;
   float a=tau*u,r=sn(12*a-1.21f*v+.32f*sn(.069f*t+3*a));
   float small=cs(24*a-2.8f*v+.096f*sn(11*a));
   float R=.12f+v*(2.94f-2.31f*g)+(r*.065f+small*.024f)*v;
   R+=g*sn(5*pi*v+.78f*r)*.312f*v+.37f*g*sn(pi*v)+.013f*sn(34*a+v*6);
   float y=3.44f-1.58f*v+.36f*sq(v)-.125f*abs(sn(12*a))*v;
   y+=g*(.55f*v+.221f*cs(5*pi*v+.78f*r)*v+.115f*r*v)+.057f*sn(4*a+f*.077f)*v;
   return axis+V{sn(a)*R,y,cs(a)*R};
 }
 void circus(){
   grid(SATIN,312,69,[&](float u,float v){return Vertex{roof(u,v,f),{},V{u,v,0}};},true);
   tube(GOLD,312,6,[&](float u){return roof(u,1,f);},gilt,.023f);
   for(int i=0;i<24;i++){
      float u=i/24.f;V end=roof(u,1,f);
      tube(THREAD,31,6,[&](float t){return roof(u,t,f)+Y*.012f;},gilt,.012f);
      V bob=end+V{flutter*.057f*sn(f*.23f+i),-.152f,flutter*.093f*cs(f*.21f+i)};
      bar(GOLD,end,bob,.011f,gilt);ell(BRIGHT,bob,gray(.038f),lightBulb,{},9);
   }
   for(int i=0;i<12;i++){
     float u=i/12.f;V foot=axis+horiz(tau*u)*3.08f;
     V tip=roof(u,1,f);
     if(cs(u*tau)<.31f){
       V p=foot+Y*2.05f;
       bar(MATTE,foot,p,.043f,sea);
       bar(GOLD,p,p+Y*.25f,.029f,gilt);
       ell(GOLD,p+Y*.275f,gray(.077f),gilt,{},10);
       bar(THREAD,p,tip,.011f,meringue);
     }
   }
   // Keep the dark backing of the open stage clear of the moving trapezes.
   grid(VEL,126,22,[&](float u,float v){
     float a=pi*(.44f+u*1.12f);float k=cs(a*49+v*1.1f);
     V p=horiz(a)*(3.19f+.062f*k)+Y*(v*(1.91f+.072f*cs(14*a)));
     return Vertex{axis+p,sea*(.65f+.16f*k),p};
   });
   prof(MATTE,axis,{{-.15f,3.29f},{.045f,3.29f},{.063f,3.16f},{.067f,0}},rgb(0xaf6541),{},98);
   for(float r:{2.49f,2.59f,3.25f})ring(GOLD,axis+Y*.067f,rx(pi/2),r,.026f,gilt,88,7);
   for(int i=0;i<36;i++){
     float a=i*tau/36;
     V p=axis+horiz(a)*2.31f+Y*.072f;
     for(int k=0;k<5;k++){
       float v=tau*k/5;
       V tip=p+horiz(v+a)*.112f;
       block(GOLD,mix(p,tip,.5f),{.025f,.008f,.065f},gilt,ry(v+a));
     }
   }
   for(int i=0;i<66;i++){
     float u=(i+.1f)/66;V p=axis+horiz(tau*u)*3.23f+Y*.07f;
     ell(BRIGHT,p,gray(.044f),lightBulb,{},8);
   }
   // Two lines of footlights, with a sag in each bay.
   for(int i=0;i<7;i++){
     auto festoon=[&](float t){float a=pi*(.43f+1.14f*(i+t)/7);return axis+horiz(a)*3.02f+Y*(1.85f-.34f*sn(t*pi));};
     tube(MATTE,15,5,festoon,rose,.012f);
     for(int j=0;j<10;j++)ell(BRIGHT,festoon(j*.1f),gray(.031f),lightBulb,{},8);
     V anchor=festoon(.5f),p=anchor+V{.057f*sn(f*.13f+i),-.19f,.04f};
     bar(GOLD,p,anchor,.009f,gilt,6);
     for(int k=0;k<5;k++){
        float a=k*tau/5;
        V p0=p+iris(a)*.11f;
        bar(GOLD,p,p0,.044f,gilt,6,.001f);
     }
   }
   bar(GOLD,axis+Y*2.93f,axis+Y*3.88f,.033f,gilt);
   ell(GOLD,axis+Y*3.5f,{.173f,.098f,.173f},gilt,{},20);
   grid(CLOTH,22,8,[&](float u,float v){
     V q{.84f*u,3.86f-.35f*v*(1-u)+.064f*sn(6*u-f*.16f)*u,.129f*sn(8*u-f*.2f)};
     return Vertex{axis+q,rose,q};
   });
 }
 float netY(float x,float z){
   float g=0;
   for(int d:{-1,1}){
     float bounce=control?0.f:bell(f,90+d*3,5.4f)-.37f*bell(f,99+d*3,5)+.65f*bell(f,115+d*3,5.3f);
     g+=bounce*bell(x,d*.92f,.54f)*bell(z,.91f,.52f);
   }
   return .426f+.17f*sq(x*.425f)+.11f*sq((z-.91f)*1.3f)-.163f*g;
 }
 void net(){
   for(int i=0;i<=40;i++){
     float x=(i/20.f-1)*2.35f;
     tube(THREAD,12,4,[&](float v){float z=.18f+1.52f*v;return axis+V{x,netY(x,z),z};},meringue,.009f);
   }
   for(int i=0;i<=12;i++){
     float z=.18f+1.52f*i/12.f;
     tube(THREAD,40,4,[&](float u){float x=(2*u-1)*2.35f;return axis+V{x,netY(x,z),z};},i==0||i==12?gilt:meringue,i%12?.008f:.022f);
   }
   for(int d:{-1,1})for(float z:{.18f,1.7f}){
     V p=axis+V{2.35f*d,0,z};bar(GOLD,p,p+Y*.84f,.036f,gilt);
     ell(BRIGHT,p+Y*.84f,gray(.06f),lightBulb,{},10);
   }
 }
 void acrobat(int d){
    float t=f-3*d;float tip=control?0:s(60,78,t),dt=control?0:s(66,90,t),turn=control?0:s(64,92,t),shake=sn(.092f*f+d);
    float a=d==1?.158f:.842f;
    V top=roof(a,.976f,f);
    V beamPt=axis+V{d*(1.63f+.131f*shake-.61f*tip),1.736f+.08f*cs(.092f*f+d)+.2f*tip,.94f};
    M Q=rz(d*(tip*1.48f+.12f*shake));
    for(int sgn:{-1,1}){
      V p=beamPt+Q*X*(.22f*sgn);
      bar(THREAD,top+X*(.097f*sgn),p,.015f,meringue);
    }
    bar(GOLD,beamPt-Q*X*.24f,beamPt+Q*X*.24f,.022f,gilt);
    V body=beamPt+rz(d*(.105f*shake+.25f*tip))*V{0,-.391f,0};
    float u=s(90,115,t),rise=control?0:s(114,138,t);
    float landY=netY(d*.92f,.91f)+.159f+.49f*4*u*(1-u);
    V end=axis+V{d*.92f,landY,.91f};
    V hip=mix(body,end,dt)+Y*(.15f*sn(dt*pi));
    M R=rz(d*(turn*1.61f+.71f*sn(dt*pi)+.23f*shake*(1-dt)-.58f*sn(u*pi)-1.33f*rise));
    auto A=[&](V p){return hip+R*p;};
    V suit=d<0?rgb(0xff4960):rgb(0xffbd11),tan=rgb(0xf9be8b),dark=rgb(0x291328);
    loft(SATIN+1,9,12,[&](float u){float r=.071f+.017f*cs(2*pi*u);return Vertex{A({0,.202f*u,0}),suit,{r,r*.81f,0}};});
    V head=A({0,.295f,0});ell(HIDE,head,{.072f,.085f,.069f},tan,R,14);
    ell(MATTE,A({.008f,.329f,-.014f}),{.076f,.079f,.073f},dark,R,14);
    ell(MATTE,A({d*.042f,.394f,-.023f}),gray(.044f),dark,R,11);
    ell(HIDE,A({-d*.038f,.276f,.059f}),{.014f,.011f,.018f},tan,R,9);
    for(int j:{-1,1}){
      ell(MATTE,A({.024f*j-d*.014f,.293f,.064f}),{.007f,.009f,.006f},dark,R,8);
      ell(GOLD,A({.071f*j,.266f,.014f}),gray(.012f),gilt,R,8);
    }
    ring(GOLD,A({0,.35f,-.014f}),R*rx(pi*.5f),.072f,.007f,gilt,14,5);
    ring(GOLD,A({0,.085f,0}),R*rx(pi*.5f),.06f,.009f,gilt,13,5);
    for(int j:{-1,1}){
      V shoulder=A({j*.068f,.175f,0});
      V grip=beamPt+Q*X*(.177f*j);
      V freeHand=A({j*(.223f-.1f*rise),.206f+.14f*sn(t*.154f+j)*sn(dt*pi)+rise*(j*d<0?.13f+.058f*sn(t*.45f):-.166f),.032f});
      V hand=mix(grip,freeHand,control?0:s(62,67,t));
      V elbow=mix(shoulder,hand,.5f)+R*V{.034f*j,.028f,.014f};
      bar(HIDE,shoulder,elbow,.029f,tan,9,.024f);bar(HIDE,elbow,hand,.024f,tan,8,.016f);
      ell(HIDE,hand,gray(.025f),tan,{},10);
      float splits=.077f+.118f*sn(dt*pi);
      V knee=A({j*(splits+.024f)*(1-rise)-d*.136f*rise,-.145f+.11f*dt+.114f*rise,.017f*j});
      V foot=A({j*((.119f+.173f*sn(dt*pi))*(1-rise)-d*j*.238f*rise),-.302f+.16f*dt,.014f*j});
      bar(MATTE,hip,knee,.049f,suit,10,.031f);bar(MATTE,knee,foot,.032f,suit,9,.017f);
      ell(GOLD,foot,{.047f,.022f,.022f},gilt,R,10);
    }
 }
 V clothPt(float x,float y){
   return loop+hoopR*V{x,y,.003f+.014f*cs(18*x+3*y)+.011f*sn(14*y+2*x)+pull*.083f*bell(x,.12f,.18f)*bell(y,.14f,.14f)};
 }
 V stitched(float u,float v){
    float x=(u*2-1)*(.374f-.19f*pull)*v+.146f*pull;
    float y=.315f-.31f*v+.094f*sq(v)+.13f*pull*v+.027f*sn(2*pi*5*u)*v*pull;
    return clothPt(x,y)+hoopR*Z*(.022f+.009f*sn(tau*9*u)+.012f*pull*cs(tau*6*v));
 }
 void sewing(){
   hoopR=rz(-.22f+.063f*pull)*rx(-.49f+.051f*sn(.061f*f))*ry(.28f);
   loop={-.91f+.047f*pull,1.014f+.056f*pull,3.52f};
   ring(WOOD,loop,hoopR,.628f,.046f,rgb(0xae4825),88,12);
   ring(GOLD,loop+hoopR*Z*.006f,hoopR,.584f,.014f,gilt,82,7);
   grid(VEL,116,31,[&](float u,float v){
     float x=cs(tau*u)*.62f*v,y=sn(tau*u)*.62f*v;return Vertex{clothPt(x,y),vel,{x,y,0}};
   },true);
   // Embroider the model in satin stitches, with a couched border.
   for(int i=0;i<66;i++){
     float u=(i+.5f)/66;
     tube(PATCH,17,7,[&](float v){return stitched(u,v);},i%12>=6?meringue:rose,.0073f);
   }
   for(int j=0;j<2;j++)tube(GOLD,67,6,[&](float u){return stitched(u,1-.082f*j)+Z*.012f;},gilt,.009f);
   for(int d:{-1,1}){
     V a=stitched(d<0?0:1,1);bar(THREAD,a,clothPt(.33f*d,-.126f),.011f,rose);
     for(int i=0;i<14;i++){
       float u=.18f+i*.166f;V p=clothPt(.49f*d*cs(u),.49f*sn(u))+Z*.022f;
       for(int k=0;k<5;k++)bar(THREAD,p,p+hoopR*iris(k*tau/5)*.029f,.0055f,gilt,5);
     }
   }
   snag=stitched(.595f,.84f)+Z*.019f;
   needle=snag+V{-.138f+.037f*sn(.072f*f),.127f+.683f*pull,.204f};
   V dir=norm(V{-.143f,.47f,-.108f}),hold=needle+dir*.188f;
   M B=rz(.286f);
   bar(STEEL,needle+dir*.053f,needle+dir*.477f,.012f,rgb(0xd0ebf1),12,.0012f);
   tube(STEEL,24,6,[&](float u){return needle+dir*(.035f+.037f*cs(u*tau))+B*X*(.019f*sn(u*tau));},rgb(0xd9f6fe),.006f);
   float slack=.106f*(1-pull);
   tube(PATCH,44,8,[&](float u){return mix(snag,needle+dir*.022f,u)+V{slack*sn(tau*u),-slack*sn(pi*u),slack*sn(pi*u)};},rgb(0xff9329),.0105f);
   spline(THREAD,needle+dir*.022f,needle-X*.096f,needle-X*.07f-Y*.317f,needle-X*.303f-Y*.338f,gilt,.006f);
   // The finger and thumb oppose one another around the shank.
   for(int d:{-1,1}){
     V q=hold+V{-.047f,.049f*d,.068f*d};
     V a=q+V{-.73f,.142f*d,.109f*d},b=q+V{-.38f,.224f*d,.101f*d};
     loft(HIDE,30,16,[&](float u){
       float r=(.085f+.009f*cs(u*9))*sqrtf(sat(1-sq(s(.81f,1,u))));
       return Vertex{bez(a,b,q-X*.102f,q+X*.079f,u),rgb(0xe7906c),{r,r*.84f,0}};
     });
     if(d>0)ell(GLAZE,q+V{-.065f,.046f,.091f},{.077f,.046f,.017f},rgb(0x92152d),rz(-.407f)*ry(.22f),20);
   }
 }
 void fair(){
   for(int i=0;i<54;i++){
     V p{bipolar(i)*13,.12f,-10.94f+2.64f*rnd(i+52)};
     float r=.59f+.43f*rnd(i*34);
     ell(LEAF,p,{r,r*2.74f,r},rgb(0x253147),{},16,.12f);
   }
   block(MATTE,{0,-.19f,-2},{15,.12f,10},rgb(0x643540));
   V c{-4.37f,1.41f,-6.81f};
   for(float r:{1.627f,1.77f})ring(GOLD,c,{},r,.026f,gilt,86,6);
   for(int i=0;i<18;i++){
     float a=i*tau/18+f*.0048f;
     V p=c+iris(a)*1.75f;
     bar(MATTE,c,p,.024f,rose,6);
     block(MATTE,p-Y*.157f,{.118f,.092f,.1f},i%2?sea:rose);
     ell(BRIGHT,p,gray(.047f),lightBulb,{},8);
   }
   for(int i=0;i<65;i++){
     float u=i/64.f;V p{-8+u*17,1.6f+.81f*cs(u*5*pi),-6.2f};
     ell(BRIGHT,p,gray(.041f),lightBulb,{},8);
   }
   for(int i=0;i<41;i++){
     V p{-7+14*rnd(i*77),.02f,-6.33f+7.11f*rnd(i+21)};
     if(abs(p.x-.78f)<3.48f)continue;
     block(MATTE,p,{.46f,.52f,.56f},i%3==0?rose:sea);
     prof(MATTE,p,{{.51f,.79f},{.64f,.61f},{1.12f,.02f}},i%3==0?meringue:rose,{},10);
     for(int d:{-1,1})block(BRIGHT,p+V{d*.23f,.21f,.565f},{.136f,.163f,.017f},lightBulb);
   }
 }
 void direct()override{
    f=frame;pull=draw(f);gather=control?0:draw(f-4.7f);flutter=sin(.35f*f)*pulse(47,88,102,143,f);
    float rack=s(24,58,f);
    V eye{-.083f+.19f*f/143,2.f,6.5f};
    V target{0,1.584f-.068f*rack,0};
    view(eye,target,len(eye-target)*1.037f,mix(V{-1,1,3.51f},axis+Y*1.8f,rack),mix(6.76f,1.38f,rack),-.014f*sn(f*.046f));
    sun({.73f,.96f,.59f},{0,1,-.58f},9.41f);
    ambient=.29f;fill=.132f;edge={.69f,.36f,.15f};key={1.31f,.91f,.56f};sky=rgb(0xffb77e);ground=rgb(0x8c392c);
    grain=2.2f;bloom=.123f;fogColour=rgb(0xf58056);fogStart=7.1f;fogEnd=17;fogAmount=.67f;vignette=.36f;
    fair();circus();net();for(int d:{-1,1})acrobat(d);sewing();
 }
};
