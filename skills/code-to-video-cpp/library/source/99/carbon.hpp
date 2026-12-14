// A slotted proof press. All four leaves share one impression, then four fingers fan them apart.
struct Carbon:Lab{
 enum {shaft=40,copper,brass,iron,blue,pad,resin,bakelite,bolt,die,ivory,trim,gleam,bg,card=81};
 Ink dark( )const{return Ink(0x14233c,iron);}
 Ink cu=Ink(0xc97843,copper),go=Ink(0xeaa94a,brass),metalInk=Ink(0xc7c9c1,shaft),tooth=Ink(0x33516a,iron),gold=Ink(0xc17934,brass),ink=Ink(0x142552,die);
 Basis sheet[4];float angle[4],released[4],f,crush,printed,splay,blow;
 V axle={0,-2.47,-.18};V pivot={0,-.939,.257};
 Carbon(int w,int h,float t):Lab(w,h),f(t*143){
  spans=true;float k=f-34;
  crush=ease(30,34,f)-ease(37,42,f);printed=ease(32,35,f);
  splay=ease(52,129,f);
  blow=1.882f*(1-ease(4,35,f))+2.63f*ease(37,65,f)+.073f*bell((f-71)*.095f)*sinf((f-68)*.29f);
  for(int i=3;i>=0;i--)leaf(i);
  firstTool=live.tris.size();tool();machine();
  float a=ease(4,45,f),b=ease(43,124,f);
  V aim={0,-1.022f+1.236f*a-.659f*b,.875f-.881f*a-.009f*b};
  V eye=aim+V(-1.475f+.98f*a+1.12f*b,1.418f-.92f*a+.251f*b,3.346f+.039f*a+4.978f*b);
  cam.look(eye,aim,48.6f+1.1f*b,.078f-.13f*b);
  stock={cam.focus,.47f+.298f*b,19,.094f,.192f,.011f,1.051f,.827f,.842f};
  sun={unit(V(-.673f,.81f,1)),{0,-.19f,0},8.71f,1640,.0031f};
  width=.094f;foot=V(.348,.348,.47);bounce=V(.522,.526,.585);sunlight=V(.935,.777,.488);rim=V(.86,.788,.681);
  shoot(*this);
 }
 static V point(int j){return xy(pi*.5f+j*pi/5.f)*(j%2?.259f:.609f);}
 static float distance(float x,float y){
   float a=atan2f(x,y);a=abs(saw(a/(tau/5.f)))*(tau/5);
   V q=V(rad(x,y)*sinf(a),rad(x,y)*cosf(a),0),a0=point(0),a1=point(-1);
   float t=sat(dot(q-a0,a1-a0)/len2(a1-a0));
   return len(q-mix(a0,a1,t))*(cross(a1-a0,q-a0).z<0?-1.f:1.f);
 }
 static float buttons(float u,float v){
  return min({rad(u+.116f,v+.04f),rad(u-.116f,v+.04f),rad(u,v-.105f)});
 }
 V curl(int i,float x,float y)const{
   float spread=released[i];
   float z= -.044f*crush*bell(rad(x,y)*1.42f);
   z+=spread*(.038f*sq(x)+.027f*x*y+.037f*y*y+.039f*wave(4*x+3*y+i)*sinf(.24f*f-i*1.6f)*sq(y));
   z+=spread*.033f*sinf(.074f*f+i)*sinf(2*y+4*x);
   z-=.099f*sq(y)*(1-.87f*spread);
   z-=printed*.0043f*ease(.025f,-.018f,distance(x,y))*(control?1.f:1-i*.3333f);
   return sheet[i].at(x,y,z);
 }
 void leaf(int i){
   Set&s=live;
   float l=56+i*5;
   float c=ease(l,l+51,f),bounce=.061f*sinf((f-l-45)*.157f)*bell((f-l-52)*.076f)*c;
   float t=(1.5f-i)*.566f*(c+bounce);
   angle[i]=t;released[i]=c;
   Basis arm=Basis{axle+Z*(.166f-.048f*i+.089f*(1-i)*c)}.roll(t).pitch(.021f*c*(1.5f-i));
   sheet[i]=arm.shift({0,2.687f,.0});
   auto &b=sheet[i];
   // Nested brass spring arms under the stock. Keep fasteners in the fibres as the sheet flexes.
   s.box(arm,{0,.941,-.131},{.119,1.98,.053},tooth);
   s.box(arm,{0,.989,-.101},{.042,1.76,.015},gold);
   s.rod(arm.at(0,0,-.121),arm.at(0,0,-.023),.163,cu,30);
   unsigned papers[]={0xffebc3,0xffc786,0xf4b5a5,0xafd7d2};
   Ink paper(papers[i],card+i);
   const int a=48,bn=58;
   V prev[a+1]{};
   for(int j=0;j<=bn;j++){
     V last{},corner{};
     float y=-1.149f+2.12f*j/bn;
     for(int k=0;k<=a;k++){
      float u=(k/float(a)-.5f)*1.641f;
      u*=1-.022f*q4(q4((y+.089f)*.9434f));
      V q=curl(i,u,y);
      if(k&&j)s.quad(corner,prev[k],q,last,paper);
      if(k>0&&(j==0||j==bn))s.rod(last,q,.007f,Ink(papers[i],trim),5,false);
      if(j>0&&(k==0||k==a))s.rod(prev[k],q,.007f,Ink(papers[i],trim),5,false);
      corner=prev[k];prev[k]=q;last=q;
     }
   }
   for(float x:{-.26f,.26f}){
    V v=curl(i,x,-.97f);
    s.rod(v+b.z*.003f,v+b.z*.019f,.072f,go,20);
    s.rod(v+b.z*.021f,v+b.z*.027f,.038f,dark(),18);
   }
   V q=curl(i,0,-.952f);
   s.box({q-b.z*.046f,b.x,b.y,b.z},O,{.778,.144,.034},metalInk);
 }
 void gear(V o,float r,int n){
   auto&s=live;
   s.ring(o,X,Y,.71f*r,r,0,tau,.14,gold,n*3);
   s.rod(o-Z*.151f,o+Z*.126f,r*.328f,cu,24);
   s.rod(o+Z*.128f,o+Z*.16f,r*.182f,metalInk,12);
   for(int i=0;i<n;i++){
    float a=tau*i/n+.14f*blow;
    V d=xy(a),v=cross(Z,d);
    s.block(o+d*r,d*(r*.115f),v*(r*1.56f/n),Z*.062f,go);
    if(i%4==0)s.rod(o+Z*.081f+d*r*.86f,o+Z*.093f+d*r*.86f,r*.042f,dark(),8);
    if(i%(n/6)==0)s.block(o+d*r*.48f,d*(r*.296f),v*(r*.061f),Z*.049f,cu);
   }
 }
 void tool(){
  auto&s=live;
  Basis a=Basis{pivot}.pitch(blow),b=a.shift({0,1.156f,-.202f-crush*.052f});
  s.rod(pivot-X*.482f,pivot+X*.482f,.071f,metalInk,22);
  for(float k:{-1.f,1.f}){
   s.rod(pivot+X*(k*.28f),pivot+X*(k*.329f),.104f,go,20);
   s.rod(a.at(k*.191,0,0),a.at(k*.341,.949,-.13),.056f,cu,16);
   s.rod(a.at(k*.154,.073,0),a.at(k*.288,.949,-.13),.017f,metalInk,10);
   s.spline(a.at(.196*k,0),a.at(.27*k,.279,.25),a.at(.142*k,.556,.19),a.at(0,.721,.0),.019f,go,14,8);
  }
  s.trim(b.shift({0,0,.16}),{1.381,1.324,.251},.083,cu);
  s.trim(b.shift({0,0,.293}),{1.22,1.201,.085},.042,dark());
  s.ring(b.at(0,0,.345),b.x,b.y,.395,.456,0,tau,.047,go,48);
  for(int i=0;i<12;i++){
   V q=b.at(xy(i*tau/12)*.423+Z*.373f);
   s.rod(q,q+b.z*.013f,.015f,dark(),8);
  }
  s.rod(b.at(0,0,.328),b.at(0,0,.428),.197,metalInk,18);
  s.tube(b.at(0,0,.43),b.at(0,0,.468),.17,.138,go,6,true,false);
  s.box(b,{0,0,.033},{1.288,1.274,.027},gold);
  for(int i=0;i<10;i++){
   V p=point(i),q=point(i+1);
   s.tri(b.at(0,0,-.063),b.at(p-Z*.063f),b.at(q-Z*.063f),ink);
   s.quad(b.at(p-Z*.063f),b.at(q-Z*.063f),b.at(q*1.054f+Z*.035f),b.at(p*1.054f+Z*.035f),go);
   s.rod(b.at(p*.828f-Z*.067f),b.at(q*.828f-Z*.067f),.012f,go,8);
  }
  for(V v:{V(-.116,-.04,0),V(.116,-.04,0),V(0,.105,0)})s.rod(b.at(v-Z*.063f),b.at(v-Z*.078f),.042f,go,14);
  // Escapement falls away below the opening fan.
  if(f>=45){
   float z=ease(45,64,f);int n=s.tris.size();
   for(int i=firstTool;i<n;i++){Face &g=s.tris[i];V v=Y*(1.174f*z);g.p-=v;g.q-=v;g.r-=v;}
  }
 }
 int firstTool=0;
 void machine(){
  auto&s=live;
  s.rod({-4.6,.07,-1.585},{4.6,.07,-1.585},1.023,Ink(0x2e3451,pad),72);
  for(int i=-9;i<=9;i++){
   V p={i*.477f,.07,-1.585f};
   if(abs(i)>4)s.rod(p-X*.016f,p+X*.016f,1.036,go,72);
   if(abs(i)==8)gear(p+Z*1.062f,.742f,42);
  }
  for(float sign:{-1.f,1.f}){
   V c={sign*2.396f,1.667f,-1.522f};
   s.rod(c-Z*.34f,c+Z*.31f,.701,Ink(0x1d2551,resin),49);
   s.ring(c+Z*.335f,X,Y,.64f,.744f,0,tau,.058,cu,61);
   s.rod(c,c+Z*.419f,.12f,go,24);
   for(int j=0;j<8;j++){
    V d=xy(j*pi/4+.13f*blow);
    s.rod(c+d*.109f+Z*.34f,c+d*.686f+Z*.34f,.038,metalInk,9);
   }
   s.rod({sign*1.354f,-3.2f,-.48f},{sign*1.354f,2.11f,-.48f},.033f,cu,12);
  }
  s.box({0,0,-2.57},{24,14,.391},Ink(0x162036,bg));
  s.rod({-4,1.203,-.728},{4,1.203,-.728},.089,metalInk,24);
  for(int i=-29;i<=29;i++){
   V p={i*.116f,1.196f,-.717};
   s.box(p,{.043,.249f+(i%5==0?.113f:.011f),.163},gold);
  }
  s.rod(axle-Z*.39f,axle+Z*.476f,.138,cu,18);
  s.rod(axle+Z*.452f,axle+Z*.506f,.213f,go,26);
  for(int j=-34;j<=34;j++){
    V p=axle+Z*(-.792f),q=xy(pi*.5f+j*.037f);
    s.rod(p+q*.382f,p+q*2.112f,.023f,metalInk,9);
    s.block(p+q*2.081f,q*.179f,cross(q,Z)*.026,Z*.115f,tooth);
  }
  for(int row=0;row<4;row++)for(int j=-9;j<=9;j++){
    V p={j*.492f+.213f*(row%2),-2.12f-.39f*row,.046f+.557f*row};
    V d=unit(V(0,1,.44));
    s.rod(p-d*.662f,p,.045f,cu,9);
    s.rod(p,p+d*.119f,.19f,dark(),20);
    s.rod(p+d*.119f,p+d*.139f,.186f,go,20);
    s.rod(p+d*.14f,p+d*.153f,.159f,Ink(0xf4d7a6,ivory),20);
  }
 }
 V sky(V ray)const{return rgb(0x071121);}
 V surface(const Pixel&p,const Raster&r)const{
   auto m=p.ink.mat;V c=p.ink.color,q=p.p;
   if(m>=card){
    int i=m-card;V local=sheet[i].inv(q);
    float x=local.x,y=local.y;
    float fibre=noise(x*167,y*191)+.611f*noise(x*83,y*471),bleed=fb(x*31,y*39);
    float d=distance(x,y),t=buttons(x,y);
    float border=min(.743f-abs(x),.871f-abs(y+.017f));
    float stamp=ease(.004f,-.004f,d+fibre*.005f);
    float knurl=bell(173*border)+.74f*bell(208*(border-.028f));
    c*=.924f+.043f*fibre+.043f*bleed;
    c=mix(c,rgb(0xac6039),sat(knurl*.76f));
    if(abs(x)>.681f&&abs(x)<.734f&&abs(y)<.794f){
      float hole=rad(abs(x)-.712f,saw(y*8)/8);
      c*=1-.689f*ease(.017,.01,hole);
    }
    // Pressed pigment survives only where the die has enough local height.
    float fillet=1-ease(.008f,.016f,abs(d+.035f));
    float pressure=.693f+.25f*(-d/.184f)+.147f*fillet+.22f*bleed+.131f*fibre;
    float dot=ease(.046f,.035f,t);
    pressure+=.77f*dot;
    float threshold[]={.29f,.719f,.907f,1.347f};
    float pigment=stamp*ease(-.084f,.071f,pressure-threshold[control?0:i])*printed;
    V dye=mix(rgb(0x0d1d46),rgb(0x303975),.46f+.43f*bleed+.13f*fibre);
    dye*=1+.48f*fillet-.214f*dot;
    V res=paint(p,mix(c,dye,pigment),.034f);
    return res+::ivory*(.083f*printed*bell(d*131)*(1-(control?0:i)*.333f));
   }
   if(m==copper||m==brass||m==shaft){
    V res=metal(p,c,.36f);
    return res*(.95f+.058f*noise((q.x+q.z)*136,q.y*201))*(1-.33f*ease(-.152f,-1.17f,q.z));
   }
   if(m==pad||m==resin)c*=.784f+.089f*noise(q.x*231,(q.y+q.z)*84)+.107f*wave(247*q.x);
   if(m==die)c*=1+.171f*noise(q.x*169,q.y*167);
   return paint(p,c,m==iron?.21f:.082f)*(.76f+.25f*ease(-1.4f,0,q.z));
 }
};
