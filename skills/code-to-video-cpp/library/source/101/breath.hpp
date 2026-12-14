// A parcel of wind inside the organ. Ceramic skin and interior are depth-tested independently.
struct Organ:Lab{
 enum {porcelain=41,label,solid,wood,brass,lip,shadowIron,ruby,cloth,cream,welt,air,ray,lung,satin,lining,stained,bright};
 Ink dark=Ink(0x321e28,shadowIron),oak=Ink(0x873b23,wood),bronze=Ink(0xc16b34,brass),gold=Ink(0xffc979,brass);
 Ink ceramic=Ink(0xe5f0db,porcelain),pipe=Ink(0x8bb2af,porcelain),frameInk=Ink(0x598681,ruby),wire=Ink(0xb2fcfc,ray);
 float f,top,pressure,airFront,airTail;
 const float axis=1.04f,post=2.287f,zPost=.288f,yPost=4.657f;
 Basis stocking;
 Organ(int w,int h,float t):Lab(w,h),f(143*t){
   spans=true;
   pressure=ease(9,61,f)-.7f*ease(92,144,f);
   top=1.532f-1.065f*pressure;
   airFront=-.129f+.526f*ease(-8,24,f)+3.371f*ease(17,92,f)+2.896f*ease(73,96,f);
   airTail=-2.144f+2.481f*ease(23,64,f)+3.418f*ease(51,108,f)+2.884f*ease(95,123,f);
   bellows();flue();sock();wind();church();
   float a=ease(3,62,f),b=ease(45,110,f),c=ease(94,136,f);
   float track=ease(83,104,f),fall=ease(106,130,f);
   V aim={-.946f+1.238f*a+.744f*b+.913f*track+.61f*fall,1.236f+.201f*a+3.24f*b+.66f*track-.672f*fall,.276f*c};
   aim.y+=.146f*(ease(75,88,f)-ease(106,114,f));
   V eye=aim+V(-1.23f+2.46f*t,1.016f-2.28f*a+1.913f*b+.55f*c,5.46f+1.173f*a-.334f*b-2.383f*c);
   cam.look(eye,aim,49.7f+5.73f*a-4.46f*b-8.39f*c,-.045f+.093f*b-.123f*c);
   stock={cam.focus,.86f,19,.286f,.261f,.013f,1.138f,.842f,.709f};
   sun={unit(V(-.68f,1,.84f)),{aim.x,aim.y,0},8.322f,1570,.0038f};
   width=.057f;
   foot=V(.49,.297,.29);bounce=V(.56,.592,.68);sunlight=V(.862,.672,.398);rim=V(1,.673,.389);
   shoot(*this);
 }
 void bellows(){
   auto&s=live;auto&g=ghost;
   for(float h:{.087f,top}){
     float x=-1.227f;
     s.trim({{x,h,0}},{2.369,.128,1.441},.05,oak);
     s.box({x,h,.718},{2.216,.027,.037},gold);
     for(int i=-6;i<=6;i++)s.rod({x+.17f*i,h,.713f},{x+.17f*i,h,.752f},.024,bronze,8);
   }
   for(int i=0;i<16;i++){
     float y0=mix(.154f,top-.067f,i/16.f),y1=mix(.154f,top-.067f,(i+1)/16.f);
     float r0=i%2?.117f:0,r1=.117f-r0;
     auto p=[&](float x,float z,float y,float r){return V(-1.227f+x*(1.055f+r),y,z*(.561f+r));};
     for(float sign:{-1.f,1.f}){
       g.quad(p(-1,sign,y0,r0),p(1,sign,y0,r0),p(1,sign,y1,r1),p(-1,sign,y1,r1),i%2?ceramic:pipe);
       g.quad(p(sign,-1,y0,r0),p(sign,1,y0,r0),p(sign,1,y1,r1),p(sign,-1,y1,r1),i%2?ceramic:pipe);
       if(i%2){
        g.rod(p(-1,sign,y0,r0),p(1,sign,y0,r0),.0095f,Ink(0xbaf5f7,label),6);
        s.rod(p(sign,-1,y0,r0),p(sign,1,y0,r0),.011f,bronze,6);
       }
     }
   }
   for(float sign:{-1.f,1.f}){
    float x=-1.216f+sign*1.154f;
    s.rod({x,.14,.691},{x,1.794,.691},.031,bronze,13);
    for(float y:{.152f,top})s.rod({x,y-.042f,.69},{x,y+.047f,.69},.059f,gold,14);
    s.rod({x,.06,.174},{x,-.61,.174},.067,dark,12);
   }
   // Treadle, rocker shaft and a mechanical last pressing the toe.
   V hinge={-2.578,1.775,0};
   float tilt=-.252f*pressure;
   Basis p=Basis{hinge}.roll(tilt);
   s.rod(hinge-Z*.824f,hinge+Z*.824f,.107f,gold,22);
   s.trim(p.shift({.928f,.06,0}),{1.993,.187,.748},.061f,oak);
   s.box(p,{1.084,.169,0},{1.713,.056,.612},dark);
   for(int i=0;i<13;i++)s.box(p,{.35f+.111f*i,.204,0},{.033,.027,.546},gold);
   for(float z:{-.251f,.251f}){
    s.rod(p.at(1.405,-.021,z),{-1.175f,top+.057f,z},.061f,bronze,13);
    s.rod(p.at(1.405,-.03,z-.068),p.at(1.405,-.03,z+.068),.093f,gold,15);
   }
   Basis boot=p.shift({.98,.253,0});
   s.ell(boot.shift({.131,.054,0}),{.812,.074,.297},dark,31,11);
   s.ell(boot.shift({.37,.163,0}),{.568,.166,.303},frameInk,32,14);
   s.ell(boot.shift({-.167,.273,0}).roll(-.35f),{.48,.223,.284},frameInk,26,12);
   s.turned(boot.shift({-.398,.119,0}),{{0,.214},{.196,.271},{.376,.229},{.618,.252},{.879,.288},{.914,.292}},frameInk,28);
   s.torus(boot.at(-.398,.995),boot.x,boot.z,.306,.036,gold,29,7);
   s.rod(boot.at(-.398,.892),boot.at(-.398,7.993),.193f,oak,20);
   for(int i=0;i<5;i++)s.rod(boot.at(.128+.06*i,.367-.018*i,-.162),boot.at(.128+.06*i,.367-.018*i,.162),.017,gold,7);
   for(int i=0;i<12;i++){
    V d=along(tau*i/12,boot.x,boot.z);
    s.rod(boot.at(-.398,.661)+d*.279f,boot.at(-.398,.975)+d*.296f,.014f,gold,7);
   }
 }
 V centre(float t){
   if(t<0)return {-.146f+t,mix(.373f,(top+.117f)*.5f,ease(0,-.39f,t)),0};
   if(t<.746f)return {-.146f+t,.373f,0};
   const float r=.44f,L=.746f+.44f*pi*.5f;
   if(t<L){
    float a=(t-.746f)/r;
    return {.6f+r*sinf(a),.373f+r*(1-cosf(a)),0};
   }
   return {axis,.813f+t-L,0};
 }
 float bore(float t){return .119f+.321f*ease(1.386f,2.186f,t);}
 void flue(){
   auto&s=live;auto&g=ghost;
   float end=4.623f;
   auto path=[&](float u){return centre(end*u);};
   g.wire(92,48,path,[&](float u){return bore(end*u);},ceramic,Z);
   for(float sign:{-1.f,1.f})g.wire(92,6,[&](float u){
     V v=unit(cross(Z,path(u+.001f)-path(u-.001f)));
     return path(u)+v*(bore(end*u)*sign);
   },.008f,Ink(0xffe99a,label));
   for(float i:{.128f,.248f,.71f,1.54f,1.616f,2.194f,2.259f,4.624f}){
     V d=unit(centre(i+.01f)-centre(i-.01f)),q=centre(i);
     s.torus(q,Z,cross(d,Z),bore(i)+.013f,.024f,gold,46,9);
   }
   for(float sign:{-1.f,1.f}){
    V pivot={.28f,.368f+sign*.114f,0};
    V end=pivot+V(.238f,-sign*(.108f-.086f*pressure+.019f*pressure*sinf(f*2)),0);
    s.beam(pivot,end,.145f,.025f,bronze,Y);
    s.rod(pivot-Z*.13f,pivot+Z*.126f,.035f,gold,11);
   }
   for(int i=0;i<20;i++){
     float a=tau*i/20;
     V p=centre(4.562f)+xz(a)*.444f;
     s.oval(p,Y*.024f,xz(a)*.016f,cross(xz(a),Y)*.029f,gold,9,6);
   }
 }
 void wind(){
  if(airTail>=4.617f)return;
  int N=156,M=32;
  V prev[33],last;
  for(int i=0;i<=N;i++){
   float u=i/float(N),t=mix(airTail,min(airFront,4.614f),u);
   V c=centre(t),side=unit(cross(Z,centre(t+.001f)-centre(t-.001f)));
   float edge=powf(sat(1-q8(2*u-1)),.31f),w=ease(-.042f,-.51f,t);
   float pleat=.834f+.114f*wave(u*97+f*.091f);
   float ry=mix(bore(t)*.904f,(top-.22f)*.51f,w)*edge*pleat;
   float rz=mix(bore(t)*.901f,.562f,w)*edge*pleat;
   V a;
   for(int j=0;j<=M;j++){
    float ang=tau*j/M;
    V q=c+side*(cosf(ang)*ry)+Z*(sinf(ang)*rz);
    V pigment=mix(rgb(0x00809e),rgb(0x79f7ed),.143f+.29f*wave(3*ang+u*29)+.46f*wave(u*97+f*.09f));
    if(i&&j)live.quad(a,prev[j],q,last,Ink(pigment,air));
    if(i&&j%8==2)live.rod(prev[j],q,.005f,wire,5,false);
    a=prev[j];prev[j]=last=q;
   }
  }
 }
 // A weighted toe trails the cuff through a half somersault. Once the cuff
 // catches on the lip, the travelling fold pushes the air out of the stocking.
 void sock(){
   float up=step(76,104,f);
   float swell=ease(84,95,f),flip=ease(85,114,f),run=ease(80,117,f);
   float strike=ease(117,122,f),settle=ease(121,133,f);
   float rise=2.505f*(2*up-up*up)-sq(max(0.f,(min(f,117.f)-104)/28.f))*2.505f;
   float angle=pi*flip;
   V pivot={mix(axis,post,run),3.224f+rise,mix(.02f,zPost,run)};
   V cuff=pivot+V(sinf(angle),cosf(angle),0)*.53f;
   float recoil=.045f*sinf(.63f*(f-122))*expf(-.181f*max(0.f,f-122))*ease(120,123,f);
   cuff.y-=.206f*strike-recoil;
   stocking=Basis{cuff}.roll(-angle);
   const int U=144,VN=56;
   V row[U+1];row[0]=cuff;
   float lowest=10.f;
   for(int i=0;i<U;i++){
    float t=(i+.5f)/U;
    float drag=ease(83+t*8,114+t*3,f);
    float angle=-pi+pi*drag+1.574f*ease(.378f,.612f,t);
    angle+=sinf(t*6-f*.297f)*.189f*swell*(1-ease(106,116,f));
    angle+=sinf(2.93f*t+f*.42f)*.378f*swell*ease(.44f,.87f,t)*(1-ease(110,117,f));
    float fold=ease(116+6*t,124+7*t,f);
    float swing=.788f*sinf((f-125)*.356f)*expf(-.112f*max(0.f,f-127))*ease(123,127,f);
    float drape=1.58f*ease(.085f,.351f,t)+(1.626f+swing)*ease(.402f,.714f,t);
    angle=mix(angle,drape,fold);
    float span=1.523f*(1-.2f*fold*bell((t-.208f)*3.5f)-.132f*fold);
    float x=sinf(angle)*mix(1.f-(.617f*ease(.387f,.72f,t)),1.f,swell);
    row[i+1]=row[i]+V(x,cosf(angle),.16f*sinf(t*8+.17f*f)*swell*(1-settle)+.244f*fold*ease(.26f,.54f,t))*(span/U);
   }
   V prev[VN+1],n0[VN+1];
   for(int i=0;i<=U;i++){
    float t=i/float(U);
    V o=row[i],d=unit(row[min(U,i+1)]-row[max(0,i-1)]),n=unit(cross(d,Z)),m=cross(n,d),last,pN;
    V pp,pn;
    float fold=ease(115+8*t,122+9*t,f);
    float pressure=fold*(.74f+.26f*wave(f*.447f-4*t));
    float radius=.19f+.06f*bell((t-.044f)*22)+.016f*bell((t-.56f)*19)-.029f*bell((t-.394f)*7);
    float end=.832f+.059f*swell;
    radius*=.009f+.991f*sqrtf(sat(1-sq(max(0.f,(t-end)/(1-end)))));
    for(int k=0;k<=VN;k++){
      float a=tau*k/VN,coa=cosf(a),sia=sinf(a);
      float rib=.017f*cosf(23*a)+.021f*sinf(158*t+sin(a));
      float wrinkle=(.152f*sinf(71*t+coa*1.47f)+.06f*wave(36*t-6*a))*pressure;
      float flat=1-.56f*pressure*ease(.24f,.59f,t);
      float r=radius*(1+rib+wrinkle);
      V q=o+(n*(coa*flat)+m*sia)*r;
      if(strike>0&&q.y<yPost+.135f){
       V dx=V(q.x-post,0,q.z-zPost);float rho=len(dx);
       float amount=.214f+min(0.f,(yPost-.007f-q.y)*.3f)-rho;
       if(amount>0){
         float vertical=.03f+yPost-q.y;
         float up=ease(-.022f,.026f,amount-vertical);
         q+=(Y*(max(0.f,vertical)*up)+unit(dx)*(amount*(1-up)))*strike;
       }
      }
      if(t>.374f)lowest=min(lowest,q.y);
      V N=unit(n*coa+m*(sia*flat)+d*(.348f*pressure*cosf(71*t+coa*1.47f)));
      bool pale=t<.098f||(t>.165f&&t<.208f)||(t>.236f&&t<.273f)||t>.797f||(t>.444f&&t<.657f&&coa<-.391f);
      V tint=rgb(pale?0xffe8b4:0xf11e23);
      Ink c(tint*(.949f+.08f*cosf(22*a)+.047f*cosf(167*t)),pale?cream:cloth);
      if(i&&k)live.squad(pp,prev[k],q,last,pn,n0[k],N,pN,c);
      if(!i&&k)live.tri(o+d*.131f,last,q,Ink(0x75212a,lining));
      pp=prev[k];pn=n0[k];prev[k]=last=q;n0[k]=pN=N;
    }
   }
   float contact=lowest+(.746f+.44f*pi*.5f-.813f);
   airFront=f<75.99f?min(airFront,contact-.042f):contact+.021f;
   V h=unit(cross(row[1]-row[0],Z));
   live.torus(cuff,h,Z,.225+.027*strike,.034,Ink(0xffe1ab,cream),42,9);
 }
 void perch(){
   auto&s=live;V p={post,0,zPost};
   s.rod(p,p+Y*(yPost-.238f),.258f,frameInk,42);
   s.rod(p+Y*(yPost-.254f),p+Y*yPost,.168f,frameInk,34);
   s.rod(p+Y*(yPost-.031f),p+Y*(yPost+.005f),.148f,dark,29);
   s.torus(p+Y*yPost,X,Z,.166f,.031f,gold,44,9);
   for(float h:{.25f,.32f,.611f,.64f,1.437f})s.torus(p+Y*(yPost-h),X,Z,.258f,.023f,gold,44,9);
   for(int i=0;i<16;i++){
     V q=xz(i*tau/16),b=p+q*.255f;
     s.rod(b+Y*(yPost-1.421f),b+Y*(yPost-.67f),.013f,bronze,7);
     s.oval(b+Y*(yPost-.451f),Y*.084f,q*.017f,cross(q,Y)*.046f,gold,10,7);
   }
 }
 void column(V q,float r,float h,int j){
   auto&s=live;
   s.tube(q,q+Y*(.39f*h),r*.32f,r,Ink(0x744126,lip),20);
   s.rod(q+Y*(.39f*h),q+Y*h,r,Ink(j%2?0x90482b:0x77452d,lip),28);
   for(float a:{.39f,.45f,.938f,.991f})s.torus(q+Y*(h*a),X,Z,r,.021f,gold,28,6);
   s.rod(q+Y*h,q+Y*(h+.011f),r*.98f,dark,24);
   s.box(q+Y*(h*.546f)+Z*(r*.99f),{r*1.11f,.179,.032},dark);
   for(int i=0;i<8;i++){
    float a=tau*i/8;
    s.rod(q+Y*(.611f*h)+xz(a)*r,q+Y*(.903f*h)+xz(a)*r,.011f,bronze,6);
   }
 }
 void church(){
  auto&s=live;
  s.box({0,-.231f,0},{18,.32,8.3},oak);
  for(int i=-5;i<6;i++){
   V p={i*.292f,-.021f,.88};
   s.box(p,{.236,.119,1.216},i%4?oak:dark);
  }
  s.box({0,-.58f,-.946f},{16,1.24,.21},dark);
  for(int i=-8;i<=7;i++){
   float x=i*.713f;
   column({x,0,-1.269f},.295f,4.631f+.071f*i+.42f*wave(i*.826f),i);
  }
  perch();
  for(int i=-3;i<=3;i++){
    V p={2.219f*i,0,-3.404f};
    s.rod(p,p+Y*10,.205f,oak,17);
    s.rod(p+Z*.17f,p+Z*.17f+Y*10,.047f,gold,12);
    for(int k=0;k<3;k++){
      V o=p+X*1.11f+Y*(6.634f+.293f*k);
      s.ring(o,X,Y*1.5f,.821f,.997f,0,pi,.12,oak,37);
      s.torus(o,X,Y*1.5f,.827,.028f,gold,37,7,0,pi);
    }
    for(int k=0;k<7;k++)for(int j=0;j<11;j++){
      unsigned colors[]={0xd66c21,0x196c71,0xa12a38,0xffae42,0x992f14};
      V q=p+V(.342f+.261f*k,3.408f+.367f*j,-.277f);
      s.block(q,V(.122,.175,0),V(-.122,.175,0),Z*.037f,Ink(colors[(j*3+k*7+331)%5],stained));
    }
  }
 }
 V sky(V ray)const{return rgb(0x2b1720);}
 V surface(const Pixel&p,const Raster&r)const{
   V c=p.ink.color,q=p.p;
   int m=p.ink.mat;
   if(m==air)return c*(1.01f+.359f*abs(p.nd))+.051f*ivory;
   if(m==ray)return c*1.472f;
   if(m==brass||m==lip){
    float lens=m==lip?.51f:.89f;
    return metal(p,c,.396f)*lens+ivory*(m==lip?.046f:.037f);
   }
   if(m==stained)return c*(.417f+.239f*wave(q.y*1.38f));
   if(m==wood)c*=.835f+.12f*noise((q.x+q.z)*6,q.y*56)+.082f*noise(q.x*53,q.y*17);
   if(m==cream||m==cloth){
    V u=stocking.inv(q);
    c*=.956f+.088f*sinf(192*u.x+4*sinf(u.y*216)+71*u.z)+.124f*noise(u.x*219,u.y*157);
    return paint(p,c,.046f)+ivory*(.16f*sq(1-p.nv));
   }
   return paint(p,c,.135f);
 }
 V layer(V val,const Pixel&p,float behind,int m)const{
   float rim=1-p.nv;
   V c=p.ink.color;
   if(control)return paint(p,c,.25f)+ivory*(.068f*rim);
   if(p.ink.mat==label)return mix(val,c*1.332f,.621f);
   float roll=bell((reflect(p.ray,p.n).x+.328f)*14);
   float a=.089f+.81f*q4(rim)+.286f*roll;
   V white=V(.855,1,1)*(.801f+.4f*p.n.y+.32f*rim);
   return mix(val,white,a)+cold*(.124f*sq(rim)+.08f*roll);
 }
};

