// The heat and water grids live in the slab, independent of the two moving tools.
struct Thermal:Lab{
 enum {stone=61,lip,base,cast,wood,tungsten,mount,pad,line,hemp,hot,wick,weave,band,selenium};
 static constexpr int W=360,H=208;
 struct Cell{float heat,wet;};
 using Map=vector<Cell>;
 inline static vector<Map> history;
 static constexpr float dx=6.f/W;
 float f,rise,glide,temp;
 Basis shoe,mop;
 V ironCentre,rag;
 Ink chrome=Ink(0x8fa9c1,tungsten),brass=Ink(0xfba457,mount),shell=Ink(0x21536d,cast),burn=Ink(0xf65321,hot),ebony=Ink(0x241f32,wood);
 Thermal(int w,int h,float t):Lab(w,h),f(143*t){
  spans=true;
  rise=ease(46,72,f);
  glide=ease(53,89,f);
  temp=ease(6,37,f);
  ironCentre={-.367f+.367f*ease(-8,11,f)+2.66f*glide,.008f+1.087f*rise+.36f*sq(1-ease(-9,12,f)),-.19f+.19f*ease(-8,11,f)-1.29f*glide};
  shoe=Basis{ironCentre}.yaw(-.088f*rise+.492f*glide).roll(-.297f*rise);
  rag=path(f);mop=clothPose(f);
  simulate(int(roundf(f)));
  iron();cloth();bench();
  float a=ease(7,75,f),b=ease(77,148,f);
  V aim={-.045f+.181f*b,.284f-.28f*a,.128f-.041f*b};
  V eye=aim+V(-1.65f+2.62f*t,2.579f+1.781f*a-.763f*b,3.75f-2.419f*a+1.032f*b);
  cam.look(eye,aim,50.4f-2.35f*a+4.09f*b,-.217f-.132f*a+.17f*b);
  sun={unit(V(-.4f,1,.47f)),{0,.3,0},7.2f,1622,.0024f};
  stock={cam.focus,.92f,16,.234f,.23f,.012f,1.038f,.821f,.739f};
  width=.073f;foot=V(.31,.23,.424);bounce=V(.44,.479,.676);sunlight=V(.633,.716,.847);rim=V(.617,.714,1);
  shoot(*this);
 }
 static V path(float f){
  float d=(f-107)*.113f-.422f*atanf((f-105)*.174f);
  return {d,.0f,-.038f-.089f*d+.113f*sinf(3.28f*d)};
 }
 static float down(float f){
  return .32f+.68f*(ease(87,103,f)-ease(112,133,f));
 }
 static Basis clothPose(float f){
  float angle=.128f+.24f*sinf((f-105)*.138f)-.18f*bell((f-103)*.158f);
  return Basis{path(f)}.yaw(angle);
 }
 // A pressure shoe bears on the centre. The high-friction lower layer
 // gathers at the leading edge until the fold rolls out behind the shoe.
 static V clothPoint(Basis b,float a,float v,int j,float time){
  float u=a*2-1,w=v*2-1;
  float push=down(time),phase=(time-87)*.236f;
  float roll=u*12.1f-w*2.21f+phase+1.53f*sinf(3*w+1.26f*phase);
  float bunch=push*bell((u-.566f-.126f*sinf(1.31f*phase))/.424f);
  float x=u*(.76f-.19f*push)-.156f*w*w+.058f*sinf(4*w+phase)*sq(u)+.054f*bunch*cosf(roll)+.023f*j;
  float z=w*(.311f+.102f*push)+.052f*sinf(7*u+phase)+.038f*bunch*sinf(4*u-5*w+phase)+.027f*j;
  float bearing=ease(.121f,.275f,rad(x*.831f,z));
  float fold=.031f+.095f*bunch*sq(wave(roll))+.066f*sq(wave(12*w+4*u+1.63f*sinf(phase+3*u)))+.105f*sq(u)*wave(2*w+phase*.687f);
  float lift=max(0.f,bearing*(fold-.066f*push));
  float y=.0012f+j*.032f+lift+.006f*bearing*wave(25*x+19*z+phase);
  return b.at(x,y,z);
 }
 static float outline(float x){
   float t=sat((x+1.46f)/2.67f);
   float w=.079f+.739f*(1-powf(1-t,2.91f));
   if(x>1.039f)w-=.171f-sqrtf(max(0.f,.171f*.171f-sq(x-1.039f)));
   return w;
 }
 static float edgePoint(float u,int j){return mix(-1.375f,1.137f,u);}
 static float ventDistance(float x,float z){
   float m=2;
   for(int k=0;k<15;k++){
    float y=-1.131f+k*.146f;
    m=min(m,rad((x-y)*.82f,abs(z)-outline(y)+.167f));
   }
   for(int i=-1;i<=1;i++)m=min(m,rad(x-.995f,z-.198f*i));
   for(int i=-1;i<=1;i++)m=min(m,rad(x+.798f-.159f*i,z));
   return m;
 }
 static float pressure(float x,float z){
   float w=outline(x),d=min({w-abs(z),1.21f-x,x+1.46f});
   if(d<0)return 0;
   float weight=.885f+.084f*noise(x*2.82f,z*3.5f)+.034f*noise(x*29,z*34);
   float ring=bell((d-.052f)*62);
   float vent=ventDistance(x,z);
   float brace=bell((abs(z)-.229f)*37)*ease(-.13f,.34f,x)*ease(.949f,.69f,x);
   return max(.0f,weight+.194f*ring-.163f*brace)*ease(.042f,.071f,vent)*ease(0,.029f,d);
 }
 static void simulate(int frame){
   static Map imprint;
   if(history.empty()){
    history.push_back(Map(W*H));imprint.resize(W*H);
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
      float x=dx*(i-W/2),z=dx*(j-H/2);
      imprint[i+W*j]={pressure(x,z),noise(x*17.3f,z*19)+.36f*noise(x*68,z*76)};
    }
   }
   while(int(history.size())<=frame){
    int t=history.size();const auto &prev=history.back();Map next(W*H);
    V pos=path(t);Basis cloth=clothPose(t);vector<float> squeeze(W*H);
    if(abs(pos.x)<3.65f)for(int l=0;l<=88;l++)for(int m=0;m<=144;m++){
      V p=clothPoint(cloth,m/144.f,l/88.f,0,t);
      int i=roundf(p.x/dx+W/2),j=roundf(p.z/dx+H/2);
      if(i<1||j<1||i>=W-1||j>=H-1)continue;
      int n=i+j*W;
      float load=(1-ease(.006f,.041f,p.y))*(.32f+.64f*down(t))*(.86f+.139f*imprint[n].wet);
      squeeze[n]=max(squeeze[n],load);
    }
    for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
     int k=i+W*j;Cell c=prev[k];
     float mean=prev[k-1].heat+prev[k+1].heat+prev[k-W].heat+prev[k+W].heat;
     c.heat=(c.heat+.041f*(mean-4*c.heat))*.9969f;
     if(t>10&&t<49)c.heat+=.048f*(imprint[k].heat-c.heat);
     float wet=(squeeze[k]*4+squeeze[k-1]+squeeze[k+1]+squeeze[k-W]+squeeze[k+W])*.125f;
     c.wet=max(c.wet,wet);
     c.heat*=1-.449f*wet;
     float wick=(prev[k-W].wet+prev[k+W].wet+prev[k-1].wet+prev[k+1].wet)*.25f;
     c.wet=mix(c.wet,wick,.039f)*.991f;
     c.heat*=1-.056f*c.wet;
     next[k]=c;
    }
    history.push_back(std::move(next));
   }
 }
 Cell read(float x,float z)const{
    
    float i=clamp(x/dx+W/2,0.f,W-1.01f),j=clamp(z/dx+H/2,0.f,H-1.01f);
    int k=int(i)+W*int(j);const auto &buf=history[int(roundf(f))];
    auto a=buf[k],b=buf[k+1],c=buf[k+W],d=buf[k+W+1];
    float u=fract(i),v=fract(j);
    return {mix(mix(a.heat,b.heat,u),mix(c.heat,d.heat,u),v),mix(mix(a.wet,b.wet,u),mix(c.wet,d.wet,u),v)};
 }
 void iron(){
   Set&s=live;Basis b=shoe;
   struct Level{float height,rad;Ink paint;};
   Level l[]={{0,.994,burn},{.026,1,burn},{.071,1,chrome},{.103,.987,ebony},{.124,.987,brass},{.147,.974,shell},{.276,.961,shell},{.323,.918,shell},{.374,.883,shell},{.412,.736,shell},{.427,.641,shell}};
   for(int j=0;j<10;j++){
    auto lo=l[j],hi=l[j+1];V before,above;
    for(int i=0;i<=148;i++){
      float t=i<75?i/74.f:(148-i)/73.f;
      float x=mix(-1.46f,1.21f,t),z=outline(x)*(i<=74?1.f:-1.f);
      V p=b.at(x*lo.rad,lo.height,z*lo.rad),q=b.at(x*hi.rad,hi.height,z*hi.rad);
      if(i)s.quad(before,p,q,above,lo.paint);
      if(j==9&&i)s.tri(b.at(0,hi.height),q,above,hi.paint);
      if(j==0&&i)s.tri(b.p,p,before,burn);
      before=p;above=q;
    }
    for(float x:{-1.46f}){
     V a=b.at(x*lo.rad,lo.height,lo.rad*outline(x)),c=a-b.z*(2*lo.rad*outline(x)),d=b.at(x*hi.rad,hi.height,hi.rad*outline(x));
     s.quad(a,c,d-b.z*(2*hi.rad*outline(x)),d,lo.paint);
     if(j==9)s.tri(b.at(0,.427f),d,d-b.z*(2*hi.rad*outline(x)),shell);
    }
   }
   for(float sign:{-1.f,1.f}){
    for(int i=0;i<15;i++){
     float x=-1.131f+.146f*i;
     V o=b.at(x,.234f,sign*(outline(x)*.944f));
     s.rod(o-b.z*(sign*.043f),o+b.z*(sign*.017f),.033f,brass,11);
     s.rod(o,o+b.z*(sign*.022f),.022f,ebony,9);
     s.rod(b.at(x,-.001f,sign*(outline(x)-.167f)),b.at(x,.06f,sign*(outline(x)-.167f)),.058f,ebony,16);
    }
   }
   s.spline(b.at(-.45,.407),b.at(-.33,.964),b.at(-.453,1.013),b.at(.03,1.023),.09f,brass,19,14);
   s.spline(b.at(.827,.396),b.at(.717,.924),b.at(.97,1.03),b.at(.526,1.023),.093f,brass,18,14);
   s.turned(b.shift({-.283,1.026,0}).roll(-pi*.5f),{{0,.104},{.041,.173},{.073,.176},{.095,.134},{.179,.162},{.453,.177},{.704,.154},{.844,.146},{.936,.164},{.982,.119}},ebony,36);
   for(float x:{-.226f,-.132f,.472f,.619f})s.torus(b.at(x,1.026,0),b.y,b.z,.164,.014,brass,29,8);
   s.rod(b.at(.19,.414),b.at(.19,.571),.228f,chrome,36);
   s.rod(b.at(.19,.559),b.at(.19,.624),.187f,ebony,34);
   for(int j=0;j<24;j++){
    V d=along(j*tau/24,b.x,b.z);
    s.rod(b.at(.19,.632)+d*.121f,b.at(.19,.632)+d*.184f,.009,brass,5);
   }
   s.rod(b.at(.201,.631),b.at(.351,.631),.012,burn);
   s.rod(b.at(-.697,.32),b.at(-.697,.445),.122f,chrome,21);
   s.ball(b.at(-.697,.444),.091f,burn,18,9);
   s.spline(b.at(.911,.328),b.at(1.99,.722),{2.471,1.142,-.594},{4.3,.03,-1.71},.054f,Ink(0x53425a,hemp),34,11);
 }
 void cloth(){
   if(abs(rag.x)>4.724f)return;
   auto&s=live;Basis b=mop;
   const int U=74,N=52;
   for(int j=0;j<3;j++){
    V prev[U+1],pn[U+1],last,ln;
    auto form=[&](float a,float t){return clothPoint(b,a,t,j,f);};
    for(int k=0;k<=N;k++){
     V a{},an{};
     for(int i=0;i<=U;i++){
      float u=i/float(U),v=k/float(N);V q=form(u,v);
      V n=unit(cross(form(u+.002f,v)-form(u-.002f,v),form(u,v+.002f)-form(u,v-.002f)));
      if(k&&i){
        bool edge=i>U-10&&i<U-6||i==U-14||i==8||i==11;
        Ink colour=edge?Ink(0xe46e4c,band):Ink(0x77caed,weave);
        s.squad(a,prev[i],q,last,an,pn[i],n,ln,colour*(.82f+.086f*j));
      }
      if(i&&(k==0||k==N))s.rod(last,q,.009,Ink(0xd8ecec,weave),6,false);
      if(k&&(i==0||i==U))s.rod(prev[i],q,.01,Ink(0x64b3d5,weave),6,false);
      a=prev[i];prev[i]=last=q;an=pn[i];pn[i]=ln=n;
     }
    }
   }
   for(int k=0;k<42;k++){
    float v=k/42.f;V a=clothPoint(b,0,v,1,f);
    s.spline(a,a-X*.026f,a-X*.041f+Z*(.021f*signedf(k)),a-X*(.061f+.031f*randf(k))+Z*(.017f*signedf(k)),.0037f,Ink(0x97d5fa,weave),5,4);
   }
   // A little brass shoe compresses the terry folds. Its pivot changes angle
   // through the drag and unloads at the end of the stroke.
   V pivot=b.at(.012f,.172f,-.015f);
   Basis drive=lookAt(pivot,unit(V(.41f+.44f*ease(89,126,f),.721f,-.856f)),Y);
   s.ell(b.shift({0,.113f,0}),{.226,.069,.154},Ink(0x363748,cast),28,14);
   s.torus(b.at(0,.117f,0),b.x,b.z*.681f,.214f,.013f,brass,35,7);
   s.rod(pivot-b.z*.088f,pivot+b.z*.088f,.067f,brass,21);
   s.rod(pivot,drive.at(0,0,2.071f),.039f,chrome,18);
   s.rod(drive.at(0,0,.225f),drive.at(0,0,.826f),.069f,ebony,19);
   for(float d:{.201f,.243f,.77f,.814f})s.torus(drive.at(0,0,d),drive.x,drive.y,.069f,.009f,brass,20,7);
 }
 void bench(){
   auto &s=live;
   for(int i=0;i<74;i++){
    float x=signedf(i,41)*2.1f;
    float when=106+x/.092f;for(int j=0;j<5;j++)when+=(x-path(when).x)/.112f;float t=f-when;
    if(t<0)continue;
    float d=randf(i,38);
    float z=path(when).z+(i%2?1:-1)*(.142f+.237f*d)*ease(0,7,t);
    float R=(.008f+.018f*randf(i,77))*ease(0,4,t)*(1-.42f*ease(15,56,t));
    if(R>.001f)s.ball({x,.004f,z},{R*1.285f,R*.45f,R},Ink(0x1a3c64,selenium),10,6);
   }
   s.box({0,-.123,0},{12,.246,6.19},Ink(0x25324b,stone));
   for(float sign:{-1.f,1.f}){
    s.box({0,.036f,2.03f*sign},{11,.071,.064},chrome);
    for(int i=-16;i<=16;i++){
     V p={i*.343f,.042f,sign*2.03f};s.rod(p,p+Y*.054f,.03f,brass,8);
     if(i%5==0)s.rod(p+Z*(sign*.1f),p+Z*(sign*.3f),.017f,chrome,6);
    }
   }
   for(float x:{-2.21f,2.45f}){
    for(int j=0;j<12;j++){
     s.box({x,.0013f,.219f*j-1.184f},{j%4==0?.167f:.073f,.003,.011f},chrome);
    }
   }
 }
 static V heat(float v){
   V a=rgb(0x17203b);
   a=mix(a,rgb(0x65105c),ease(.006f,.152f,v));a=mix(a,rgb(0xf32139),ease(.102f,.321f,v));
   a=mix(a,rgb(0xff7b22),ease(.296f,.52f,v));a=mix(a,V(1.42,.965,.25),ease(.492f,.705f,v));
   return mix(a,V(1.51,1.21,.789),ease(.68f,.829f,v));
 }
 V surface(const Pixel&p,const Raster&r)const{
   V c=p.ink.color,u=p.p,q=shoe.inv(u);int m=p.ink.mat;
   if(m==stone){
    float x=u.x,z=u.z;
    Cell state=read(x,z);if(control)state.heat=0;
    float v=fb(x*4,z*4),fleck=noise(x*143,z*166),g=fb(x*39+.52f*v,z*27);
    float streak=bell((v+.13f*g-.216f)*48);
    V slab=paint(p,c*(.875f+v*.24f+fleck*.227f+.13f*g),.016f)+cold*(.065f*streak+.13f*ease(.71f,.906f,fleck));
    float energy=max(.0f,state.heat*(1+.089f*g+.034f*fleck-.036f*streak));
    V radiation=heat(energy);
    float edge=bell((state.wet-.18f+.025f*g)*37);
    V result=mix(slab,radiation,ease(.003f,.129f,energy));
    // Water changes the stone's reflectance. Its mineral grain remains legible.
    V wetStone=slab*V(.91f,1.163f,1.309f)+cold*(.091f*streak+.022f*fleck+.013f*g);
    result=mix(result,wetStone,.54f*ease(.13f,.81f,state.wet));
    float fine=fb(x*12,z*91+2*noise(x*4,z*17));
    float glint=bell((fine-.22f)*24)*state.wet;
    result+=cold*(.061f*edge*wave(x*48+z*16)+.12f*glint+.056f*state.wet*bell(fine*7));
    float lamp=rad((x-ironCentre.x)*.74f,z-ironCentre.z);
    return result+V(1,.213,.043)*(.441f*bell((lamp-.79f)*6)*(1-rise));
   }
   if(m==selenium)return c+cold*(.283f*sq(1-p.nv)+.75f*power(p.n,unit(V(-.26,1,.364)),12));
   if(m==tungsten||m==mount)return metal(p,c,.223f);
   if(m==wood)c*=1+.128f*noise(q.x*6,q.y*76+q.z*59)+.07f*noise(q.x*9,(q.y+q.z)*127);
   if(m==hot)return c*(1.17f+.34f*temp);
   if(m==weave||m==band){
    V k=mop.inv(u);
    float warp=cosf(446*k.x+113*k.y),weft=sinf(413*k.z+91*k.y);
    c*=.973f+.071f*warp+.068f*weft+.187f*noise(k.x*186,k.z*196);
    return paint(p,c,.12f)+V(.54,.031,.061)*(.14f*bell(k.z*3.4f));
   }
   if(m==hemp)c*=1+.109f*sinf(181*(u.x+u.z+.16f*u.y));
   if(m==cast){
    c*=1+.056f*noise(q.x*97,(q.y+q.z)*127);
    V R=reflect(p.ray,p.n);
    c+=cold*(.22f*bell((R.x+.46f)*9)+.12f*bell((R.z-.279f)*17)+.13f*sq(1-p.nv));
   }
   return paint(p,c,.358f)+V(.91,.163,.021)*(.32f*bell(q.y*5.4f))*(1-rise);
 }
};
