// Slit scan lathe. The enamelled trails are actual intersections with a narrow vertical gate.
struct Shutter:Lab{
 enum {casework=60,ivoryware,knurled,bronze,polish,letter,light,grip,rubber,flash,lens,backcloth,wire,detail,paper};
 Ink alloy=Ink(0xd2d8cd,polish),iron=Ink(0x284542,polish),yellow=Ink(0xffc133,casework),painted=Ink(0x18776a,casework),gold=Ink(0xf7a547,bronze);
 Ink red=Ink(0xdc4223,casework),dark=Ink(0x223433,rubber),white=Ink(0xfce5b4,ivoryware);
 float f,a,stop;
 V hub={.975,1.39,.021};
 float R=1.044f,slit=.759f;
 Shutter(int w,int h,float t):Lab(w,h),f(t*143),a(phase(f)),stop(ease(59,80,f)){
   spans=true;rig();wheel();chart();room();
   float d=ease(-.08f,.66f,t),b=ease(.47f,1.08f,t);
   V aim={.509f-.778f*d-.194f*b,1.44f+.028f*b,.083};
   cam.look(aim+V(-.936f+2.09f*d+.664f*b,1.328f-.832f*d+.36f*b,4.02f+1.613f*d-.318f*b),aim,54.7f+.9f*d,-.058f+.119f*t);
   sun={unit(V(-.77f,1,.7f)),{0,1.3,0},7.52f,1536,.0019f};
   width=.095;stock={cam.focus,.914f,22,.19f,.183f,.014f,1.052f,.82f,.755f};
   foot=V(.46,.382,.32);bounce=V(.535,.606,.605);sunlight=V(.741,.654,.433);rim=V(.78,.79,.654);
   shoot(*this);
 }
 static float integrated(float f,float a,float b){
   float t=step(a,b,f);return (b-a)*t*t*t*(1-t*.5f)+max(0.f,f-b);
 }
 static float phase(float f){
   return 1.2f-.084f*f-.059f*integrated(f,6,44)+.143f*integrated(f,75,98)+.013f*ease(98,110,f);
 }
 void nut(V o,float r=.04f){
   auto&s=live;s.rod(o,o+Z*r*.19f,r*1.11f,alloy,14);s.tube(o+Z*r*.19f,o+Z*r*.66f,r,r*.92f,gold,6,true,false);
   s.rod(o+Z*r*.63f,o+Z*r*.721f,r*.58f,iron,12);
 }
 void rig(){
   auto&s=live;
   s.trim({{.976,.116,-.23}},{2.28,.174,1.24},.069,painted);
   s.trim({{.976,.203,-.21}},{2.19,.048,1.173},.019,gold);
   for(float side:{-1.f,1.f}){
    V end=hub+V(side*.68f,-1.116f,-.392f);
    s.tube(hub-Z*.36f,end,.074f,.146f,painted,18);
    s.rod(end-Y*.042f,end+Y*.046f,.174f,iron,18);
    s.rod(end+Y*.039f,end+Y*.066f,.155f,gold,18);
   }
   s.rod(hub-Z*.46f,hub+Z*.33f,.062,alloy,20);
   // Twin brake calipers work over both faces of the rim.
   V o=hub+V(.566,1.163,0);
   s.rod(o-Z*.41f,o+Z*.16f,.089f,painted,22);
   s.tube(o-Z*.41f,{1.947,.24,-.38},.066,.099,painted,18);
   for(float side:{-1.f,1.f}){
    V x=unit(V(.37,.92,0)),t=unit(cross(x,Z));
    V pad=hub+x*1.001+Z*(side*(.249f-.155f*stop));
    V joint=o+Z*.123f*side;
    s.spline(joint,joint+X*.075f,pad+x*.11f,pad,.041,red,14,12);
    Basis b={pad,t,x,Z};
    s.trim(b,{.265,.126,.067},.022,red);
    s.box(b,{0,0,-side*.051f},{.244,.093,.038},dark);
    for(int k=-2;k<=2;k++)s.box(b,{.041f*k,0,side*.034f},{.018,.084,.014},gold);
   }
   s.rod(o+Z*.179f,o+Z*.209f,.091,alloy,22);nut(o+Z*.211f,.064);
   V lever=o+Z*.13f+xy(1.113f+.60f*stop)*.234f;
   s.rod(o+Z*.13f,lever,.027,alloy,9);
   s.ball(lever,.045f,red,12,7);
   s.spline(lever,lever+Y*.465f,lever+V(.38,.825,-.33),V(1.893,1.2,-.466),.021f,dark,27,8);
 }
 V spoke(V radial,int j,float k)const{
  float tilt=j%2?1:-1;
  return hub+radial*(R*k)+Z*(.035f+tilt*(1-k)*.172f);
 }
 Ink enamel(int j)const{
   switch(j%4){
    case 0:return Ink(0xff5731,wire);case 1:return Ink(0x15584f,wire);
    case 2:return Ink(0xc7802a,wire);default:return Ink(0x173c4a,wire);
   }
 }
 void wheel(){
  auto&s=live;
  s.torus(hub,X,Y,1.092,.091,dark,144,18);
  s.torus(hub+Z*.064f,X,Y,1.091,.029f,white,144,10);
  s.torus(hub+Z*.08f,X,Y,1.103,.012f,red,144,8);
  s.ring(hub,X,Y,.968,1.045,0,tau,.062,alloy,142);
  s.torus(hub+Z*.035f,X,Y,.981,.011,gold,142,6);
  for(int i=0;i<110;i++){
    float t=a+tau*i/110;V r=xy(t),v=xy(t+.5f*pi);
    s.rod(hub+1.174f*r-.041f*Z-v*.011f,hub+1.174f*r+.041f*Z+v*.011f,.008f,Ink(0x35433c,rubber),5);
    if(i%11<4)s.arc(hub+Z*.095f,X,Y,1.072,1.09,t,t+.057,Ink(i%11==3?0x16816f:0xfc4c1d,grip),4);
  }
  for(int j=0;j<24;j++){
   V u=xy(a+tau*j/24),p=spoke(u,j,.137),q=spoke(u,j,.935),v=cross(Z,u);
   s.rod(p,q,.0095f,iron,8);
   s.rod(p+Z*.004f,q+Z*.004f,.0079f,enamel(j),7);
   s.rod(q-u*.064f,q+u*.025f,.013f,gold,8);
   s.rod(p,p+u*.065f,.013f,alloy,8);
   if(j%8==0){
     V mid=spoke(u,j,.751f);
     s.trim({mid,u,v,Z},{.176,.054,.039},.012,j?yellow:red);
     for(int l=-3;l<=3;l++)s.rod(mid+u*(l*.02f)+Z*.023f-v*.018f,mid+u*(l*.02f)+Z*.023f+v*.018f,.0038f,white,5);
   }
  }
  s.rod(hub-Z*.143f,hub+Z*.16f,.115,iron,32);
  for(float z:{-.129f,.166f}){
    V o=hub+Z*z;
    s.rod(o-Z*.019f,o+Z*.018f,.178,painted,42);
    s.torus(o+Z*.02f,X,Y,.164,.017,gold,42,8);
    for(int i=0;i<12;i++)nut(o+xy(tau*i/12+a)*.128f+Z*.017f,.017f);
  }
  s.rod(hub+Z*.188f,hub+Z*.258f,.097f,alloy,30);
  nut(hub+Z*.263f,.082f);
 }
 void chart(){
  auto&s=live;
  V axis={-3.54,.0,.03};
  V start=hub-X*slit+Z*.235f;
  const float span=53;
  float edge=sqrtf(R*R*.937f*.937f-slit*slit);
  float length=min(1.f,(f+11.f)/span);
  s.trim({start+axis*.5f-Z*.35f},{3.742,1.901,.078},.028,painted);
  s.box(start+axis*.5f-Z*.302f,{3.64,1.76,.02},Ink(0xf8e9c3,paper));
  for(int i=0;i<50;i++){
    V o=start+axis*(i/49.f);
    for(float side:{-1.f,1.f}){
      s.rod(o+Y*(side*.833f)-Z*.29f,o+Y*(side*.833f)-Z*.28f,.022f,iron,8);
      s.box(o+Y*(side*.924f)-Z*.314f,{.012f,i%5==0?.082f:.038f,.008f},white);
    }
  }
  for(float side:{-1.f,1.f}){
   V o=start+Y*(side*.89f);
   s.rod(o,o+axis,.059f,gold,18);
   s.rod(o-axis*.016f,o+axis*.032f,.084f,iron,13);
   s.rod(o+axis*.927f,o+axis*1.019f,.099f,painted,16);
   s.rod(start+axis*.989f-Y*.947f,start+axis*.989f+Y*.947f,.041f,painted,18);
   V rail=start+Y*(side*edge);
   s.rod(rail,rail+axis*length,.022f,iron,8);
   s.rod(rail+Y*(side*.047f),rail+axis*length+Y*(side*.047f),.013f,gold,8);
   s.trim({o},{.167,.242,.249},.021,painted);
   nut(o+Z*.126f,.052);
   s.box(o-Y*(side*.153f),{.106,.052,.127},Ink(0xff6526,flash));
   for(float x:{.06f,.92f}){
    V h=start+axis*x-Y*.896f-Z*.16f;
    s.rod(h,h-Y*.392f,.054f,painted,12);
    s.rod(h-Y*.411f,h-Y*.453f,.126f,iron,14);
   }
  }
  V roller=start+axis*.995f+Z*.062f;
  s.rod(roller-Y*.846f,roller+Y*.846f,.082f,painted,22);
  for(float m:{-1.f,1.f}){
    s.rod(roller+Y*(m*.812f),roller+Y*(m*.921f),.091f,gold,18);
    s.rod(roller+Y*(m*.746f),roller+Y*(m*.779f),.094f,iron,18);
  }
  s.rod(start-Y*.747f,start+Y*.747f,.009,Ink(0xfe6421,flash),8);
  // Each strand starts and ends at a real spoke/rim intersection.
  // The sample at the mouth moves with the wheel. The old samples travel down the platen.
  for(int j=0;j<24;j++){
   int N=max(1,int(length*319));
   float K=-1;
   auto hit=[&](float age){
    float x=phase(f-(control?0.f:age*span))+tau*j/24;
    V u=xy(x);float k=-slit/(R*min(-.1f,u.x));
    return V(k,u.y*R*k,.035f+(j%2?1.f:-1.f)*(1-k)*.172f);
   };
   auto coord=[&](float u){auto q=hit(u);return start+axis*u+Y*q.y+Z*q.z;};
   auto run=[&](float u,float v){
    if(v-u<.0003f)return;
    int n=std::max(2,int((v-u)*169));
    s.wire(n,8,[&](float t){return coord(mix(u,v,t));},.0148f,enamel(j),Z);
    s.wire(n,5,[&](float t){return coord(mix(u,v,t))+Z*.014f;},.0037f,alloy,Z);
    for(float q:{u,v})s.ball(coord(q),V(.019f),gold,8,5);
   };
   for(int i=0;i<=N;i++){
    float age=i*length/N;
    bool inside=hit(age).x<=.937f;
    if(inside==(K>=0))continue;
    float lo=max(0.f,age-length/N),hi=age;
    for(int k=0;k<9;k++){float q=(lo+hi)*.5f;if((hit(q).x<=.937f)==inside)hi=q;else lo=q;}
    if(inside)K=hi;else{run(K,lo);K=-1;}
   }
   if(K>=0)run(K,length);
  }
 }
 void room(){
  auto&s=live;
  s.box({0,-.096f,0},{23,.21,16},Ink(0xac8251,backcloth));
  s.box({0,2,-2.43},{24,9,.08},Ink(0x759580,letter));
  for(int i=-7;i<6;i++){
   V q={i*.988f,1.78,-2.23};
   s.trim({q},{.951,2.71,.292},.054,Ink(0x5b8675,ivoryware));
   V o=q+Y*.425f+Z*.162f;
   s.rod(o,o+Z*.079f,.381f,iron,24);
   s.rod(o+Z*.079f,o+Z*.09f,.339f,white,36);
   s.torus(o+Z*.09f,X,Y,.352,.022,gold,36,7);
   for(int j=0;j<=27;j++){
    V l=xy(-.338f+j*.14f);
    s.rod(o+l*(j%3==0?.231f:.267f)+Z*.1f,o+l*.301f+Z*.1f,.007f,iron,5);
   }
   s.rod(o+Z*.101f,o+xy(2.37f-sinf(.32f*i)-.43f*stop)*.272f+Z*.101f,.0147f,red,7);
   nut(o+Z*.107f,.055);
   for(int j=0;j<6;j++)s.box(q+V(0,-.73f+j*.085f,.147),{.597,.039,.021},iron);
   s.rod(q-Y*1.28f,q-Y*1.75f,.094f,iron,14);
  }
  for(int i=-4;i<4;i++){
    V o={i*1.431f,.14f,1.1};
    s.trim({o},{1.392,.141,.271},.024,iron);
    for(int j=0;j<20;j++)s.box(o+Y*.074f+X*(.063f*j-.59f),{.009f,.011f,j%5?.079f:.167f},white);
  }
 }
 V sky(V ray)const{return rgb(0x688979);}
 V surface(const Pixel&p,const Raster&r)const{
  V c=p.ink.color,u=p.p;int m=p.ink.mat;
  if(m==flash)return c*2.2f;
  if(m==bronze||m==polish)return metal(p,c,.29f)*.85f;
  if(m==paper){
    float grid=bell(21*saw((u.x+.021f)*9))+bell(21*saw(u.y*9));
    c*=.964f+.046f*noise(u.x*134,u.y*134)-.145f*grid;
    c=mix(c,rgb(0xb49662),bell(138*(u.y-hub.y))*.54f);
    return paint(p,c,.03f)+c*(1-p.l)*.16f;
  }
  if(m==wire)return paint(p,c,.367f)*1.13f+ivory*(.058f+.1f*q4(1-p.nv));
  if(m==backcloth)c*=1+.16f*fb(u.x*3,u.z*56)+.079f*noise(12*u.x,111*u.z);
  if(m==rubber)c*=1+.13f*noise((u.x+u.z)*78,u.y*77);
  V out=paint(p,c,m==rubber?.073f:.26f);
  return out*(1-.49f*ease(-.5f,-2.f,u.z));
 }
};
