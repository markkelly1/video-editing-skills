// Pigmented relief, worn elevation field and a fan brush. One chart in
// powder coordinates supplies each contact height, colour and shaving.
struct FilmB final:Stage {
 using Stage::Stage;
 enum{CAKE=100,BRISTLE,FLECK,BASE,SHINY,SATIN,LINER};
 const V coal=rgb(0x241832),gold=rgb(0xe29f71),cream=rgb(0xfff8e1),blush=rgb(0xf1a68a),wine=rgb(0xa52847);
 float travel,stroke,pressure,release,turn,upright;
 V grip;
 M diagonal=ry(-.211f);
 float polygon(float x,float z)const{return max({abs(x),abs(z),.752f*(abs(x)+abs(z))});}
 float step(float d,float r,float h)const{return s(r+.009f,r-.009f,d)*h;}
 float crossStreet(float u)const{return abs(frac((u+.198f)/.396f)-.5f)*.396f;}
 V pigment(float x,float z)const{
    float u=abs(x);
    V c= x<0 ? rgb(0x9f2450):rgb(0xe34430);
    if(u<.244f)c=rgb(0xe69214);
    else if(u<.328f)c=rgb(0xffd29a);
    else if(u<.624f)c=x>0?rgb(0xdb3c2a):rgb(0x9e204e);
    else if(u<.75f)c=rgb(0xfa9373);
    else if(u<.979f)c=rgb(0xe4a761);
    else if(u<1.19f)c=x<0?rgb(0xdb6246):rgb(0x8f2639);
    else c=x>0?rgb(0xe58173):rgb(0xb24654);
    if(u>1.04f&&abs(z)>.758f)c=mix(c,blush,.29f);
    if(u>1.47f)c=mix(c,coal,.19f);
    return c;
 }
 float height(float x,float z)const{
   float d=polygon(x,z);
   if(control)return .239f;
   float boulevard=abs(x),avenue=abs(z);
   float h=.117f+.029f*s(1.658f,1.634f,d);
   float r=sqrtf(x*x+z*z);
   float oct=max({boulevard,avenue,.705f*(boulevard+avenue)});
   // Central sun terrace. Repeated stairs flank the four processional streets.
   if(oct<.647f){
     for(int j=0;j<7;j++)h+=step(oct,.575f-.048f*j,.05f);
     h+=step(oct,.215f,.122f)+step(r,.183f,.057f)+step(r,.105f,.049f);
   }
   if(oct>.559f&&oct<1.562f){
     float cross=min(avenue,boulevard);
     float bridge=1.f-s(.086f,.142f,cross);
     float rise=s(.588f,.634f,oct)*s(1.571f,1.472f,oct);
     h+=rise*(.073f*bridge+.052f*s(.073f,.06f,cyc(oct*7))*bridge);
     float w=abs(cross-.184f);
     h+=step(w,.046f,.078f)*rise+step(w,.024f,.041f)*rise;
   }
   // Independent stepped quarters. Round bastions sit on the inner corners.
   if(oct>.572f&&min(avenue,boulevard)>.208f){
     float a=abs(boulevard-.883f),b=abs(avenue-.883f);
     float bounds=max({a,b,.716f*(a+b)});
     h+=step(bounds,.654f,.043f)+step(bounds,.567f,.061f);
     float dx=crossStreet(boulevard-.112f),dz=crossStreet(avenue-.112f);
     float lot=max(dx,dz);
     int i=roundf((x-signum(x)*.112f)/.396f),j=roundf((z-signum(z)*.112f)/.396f);
     float amount=.074f+.153f*rnd(891*i+227*j)+.056f*rnd(76*j);
     if(bounds<.597f&&oct>.631f){
       h+=step(lot,.161f,.052f)+step(lot,.124f,amount*.536f)+step(lot,.088f,amount*.41f);
       if(rnd(i+62*j)>.417f)h+=step(lot,.052f,amount*.482f);
     }
     float radius=sqrtf(sq(boulevard-.896f)+sq(avenue-.896f));
     if(radius<.211f)h=.324f+step(radius,.184f,.131f)+step(radius,.152f,.077f)+step(radius,.12f,.085f)+step(radius,.073f,.137f);
   }
   if(d>1.48f)h=.125f+step(d,1.637f,.111f)+step(d,1.582f,.037f);
   return h;
 }
 float loss(float x,float z)const{
   float v=travel-z+.039f*noise2(x*9,z*5)-.149f*x*x;
   return s(-.101f,.14f,v)*s(1.127f,.946f,abs(x))*s(-1.158f,-.851f,z)*s(1.174f,.941f,z);
 }
 float remaining(float x,float z)const{
   float f=loss(x,z);
   float path=.102f+.013f*noise2(x*97,z*1.22f)+.006f*sinf(x*284+z*2);
   return mix(height(x,z),path,f);
 }
 V world(V p)const{return diagonal*p;}
 void powder(){
   // Octagonal plan cut from a regular chart, with extra stations at the centre.
   auto surface=[&](float u,float v){
     float x=(u-.5f)*3.34f,z=(v-.5f)*3.34f;
     float sc=min(1.f,1.67f/max(.01f,.752f*(abs(x)+abs(z))));
     x*=sc;z*=sc;
     float wear=loss(x,z);
     float grist=noise2(x*183,z*191);
     float h=remaining(x,z)+grist*.007f+.002f*noise2(x*17,z*14);
     V colour=pigment(x,z)*(1+.106f*wear+.027f*grist);
     return Vertex{world({x,h,z}),colour,{x,z,wear}};
   };
   grid(CAKE,292,280,surface,false,false,.68f);
   grid(CAKE,224,2,[&](float u,float v){
    float x=cosf(tau*u),z=sinf(tau*u),s=1.668f/polygon(x,z);
    x*=s;z*=s;return Vertex{world({x,mix(.03f,height(x,z),v),z}),pigment(x,z),{x,z,0}};
   },true);
   // The last tufts let go on the upswing. Falling crumbs land back in
   // their own furrows rather than floating in front of the case.
   for(int i=0;i<147;i++){
     float x=bipolar(i+713)*.973f,age=(t-.764f-.144f*rnd(i+31))/.162f;
     if(age<=0||age>1.01f)continue;
     float z=1.043f-.129f*x*x+rnd(i+481)*.18f;
     float radius=.014f*(.37f+.83f*rnd(2*i))*s(0,.11f,age)*s(1.01f,.844f,age);
     float y=max(.13f,.564f+.376f*rnd(211*i)-.734f*age*age);
     V p=world({x+.063f*age,y,z+.062f*age});
     ell(FLECK,p,{radius,.891f*radius,1.19f*radius},pigment(x,z),rz(i+age*5),6);
   }
   // Pressed crumb crust at the trailing lip and flecks thrown by individual tufts.
   for(int i=0;i<412;i++){
    float u=rnd(71*i+17),a=bipolar(i+50);
    float x=1.103f*a,z=-.962f+1.931f*u;
    float flight=travel-z-.146f*x*x;
    float q=sat(flight/.548f);
    float h=hem(i)*4*q*(1-q);
    if(flight<-.126f||flight>1.592f)continue;
    z+=.217f*q;
    x+=bipolar(i+267)*q*.073f;
    float r=(.005f+.016f*sq(rnd(23*i)))*s(-.126f,.017f,flight);
    if(control)r*=.681f;
    V p=world({x,remaining(x,z)+h+.003f,z});
    ell(FLECK,p,{r,r*.691f,r*.799f},pigment(x,z),rz(i)*ry(32*q),6,.213f);
   }
 }
 float hem(int i)const{return (.057f+.297f*pow4(rnd(i+102)))*(control?.58f:1.f);}
 void compact(){
  for(int k=0;k<4;k++){
   float z=-.132f+.07f*k;
   float out=1.849f-.016f*k,in=1.635f+.008f*k;
   grid(k==0?SATIN:SHINY,144,12,[&](float u,float v){
    float a=tau*u,b=tau*v;
    float r=mix(in,out,.5f+.5f*spow(cosf(b),.181f));
    float y=z+.044f*spow(sinf(b),.319f);
    float x=cosf(a),z=sinf(a);r/=polygon(x,z);
    return Vertex{world({x*r,y,z*r}),k==2?coal:gold,{u,v}};},true,true);
  }
  block(BASE,{0,-.267f,0},{4.382f,.047f,4.47f},coal,.036f);
  for(float j:{1,-1}){
    disc(SHINY,world({.681f*j,.059f,-1.79f}),diagonal*X,.083f,.33f,gold,.012f);
    disc(SHINY,world({.681f*j,.059f,-1.79f}),diagonal*X,.088f,.227f,coal,.011f);
  }
  block(SHINY,world({0,.017f,1.784f}),{.249f,.058f,.092f},gold,.032f,diagonal,4);
  block(SATIN,world({0,.024f,1.862f}),{.107f,.044f,.016f},coal,.015f,diagonal);
 }
 void brush(){
  // Each fibre has a root in the flattened ferrule, a yielding bend and a
  // final contact projected onto the reduced powder height under the fan.
  V base={.55f-.34f*release,1.312f-.125f*pressure+.749f*release+.582f*(1-upright),travel+.129f+.372f*pressure-.331f*release};
  grip=base;
  M swivel=rz(-.416f+.227f*release)*rx(.147f+.148f*release);

  for(int i=0;i<595;i++){
    int layer=i%5;
    float across=((i/5)+.46f*rnd(i))/118.48f*2-1;
    float zz=(layer-2)*.023f+bipolar(i+197)*.011f;
    float x=across*(1.067f+.056f*pressure)+.044f*zz;
    float z=travel-.145f*x*x+zz*2.153f+.018f*bipolar(i+113);
    float h=remaining(x,z);
    float rise=.041f*sq(x)+.033f*bipolar(i+501);
    float floor=.121f+rise+.87f*(1-upright)+.733f*release+.135f*s(.878f,1.064f,t)+.052f*x*release;
    // Let the front fibres meet the leading wall before sweeping down it.
    float y=max(floor,h+rise*.36f-.012f);
    V end={x+.158f*release,y,z+.169f*release};
    V root=base+swivel*V{across*.281f,.04f,zz*.823f};
    V mid1=root+swivel*V{across*.311f,-.542f,.027f};
    V mid2=end+V{.092f-.031f*across,.282f-.166f*pressure,.372f*pressure};
    V stain=pigment(x,z);
    float length=(.261f+.076f*noise2(x*13.8f,zz*41)+.053f*bipolar(i+437))*s(-.931f,.298f,travel);
    float mass=0;
    V aggregate{};
    for(int k=0;k<12;k++){
      float f=-.976f+.159f*k;
      if(f>travel+.12f)break;
      float amount=pos(height(x,f)-.107f)*s(-.103f,.142f,travel-f);
      aggregate+=pigment(x,f)*amount;mass+=amount;
    }
    if(mass>.001f)stain=aggregate/mass;
    float load=s(.004f,.92f,mass);
    float sep=.78f+.22f*rnd(i+462);
    V colour=mix(rgb(0xecd2b7),cream,.46f+.49f*rnd(i+517));
    loft(BRISTLE,16,5,[&](float u){
      float wet=load*s(1-length-.043f,1-length+.046f,u);
      V p=bez(root,mid1,mid2,end,u);p.x+=.268f*s(.861f,1.173f,t)*u;
      p.x+=.013f*bipolar(i+173)*sinf(pi*u);
      if(u>.44f&&pressure>.004f){
        float wall=remaining(p.x,p.z);
        float intrusion=wall-p.y;
        p.y+=pressure*max(0.f,intrusion+.012f);
      }
      float r=sep*(.014f+.005f*pressure-.012f*s(.856f,1,u));
      V c=mix(mix(rgb(0x94534e),colour,s(.06f,.46f,u)),stain,wet);
      return Vertex{world(p),c,gray(r)};
    },diagonal*Z);
  }
  // Pinched ferrule, chased bands and a long oxblood handle.
  auto shape=[&](float v){return base+swivel*Y*v;};
  grid(SHINY,66,32,[&](float u,float v){float a=u*tau;
    V q={cosf(a)*mix(.307f,.111f,s(.031f,.96f,v)),v*.592f,sinf(a)*(.089f+.019f*v)};
    return Vertex{world(base+swivel*q),gold,q};
  },true);
  for(float d:{.014f,.061f,.431f,.483f,.527f})tube(SHINY,48,7,[&](float u){
    float r=mix(.307f,.111f,s(.031f,.96f,d/.592f));
    return world(shape(d)+swivel*V{cosf(tau*u)*r,0,sinf(tau*u)*(.092f+.019f*d/.592f)});
  },gold,.008f);
  bar(SATIN,world(shape(.55f)),world(shape(3.31f)),.112f,wine,34,.171f);
 }
 void setup()override{
   stroke=s(.148f,.826f,t);
   upright=s(.064f,.31f,t);
   pressure=s(.149f,.362f,t)*s(.796f,.596f,t);
   release=s(.686f,.929f,t);
   travel=-1.634f+2.999f*stroke;
   turn=s(-.064f,1.137f,t);
   V target=world({.0f,.222f+.544f*release,-.136f+.227f*stroke+.954f*release});
   V eye=target+V{-2.75f+4.31f*turn,2.63f+1.627f*gauss(t,.481f,.266f)-1.383f*release,5.22f-.47f*turn};
   view(eye,target,5.985f-1.977f*s(-.071f,.478f,t)-.574f*release,target,11.7f+.96f*turn,.051f-.137f*turn);
   sun({-1.016f,.844f,.201f},{0,.2f,0},5.67f);
   softness=.064f;keep=.569f;ambient=.183f;fill=.093f;ground=rgb(0xff935b);sky=rgb(0xe3bfde);key={1.053f,.881f,.793f};edge={.813f,.52f,.427f};
   fogStart=3.1f;fogEnd=11;fogAmount=.63f;fogColour=rgb(0xa6555a);
   bloom=.036f;grain=2.019f;vignette=.461f;exposure=1.004f;
   compact();powder();brush();
 }
 V background(float x,float y)override{return mix(rgb(0x412139),rgb(0x8b463d),s(0,rh,y));}
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   float rim=pow4(1-sat(dot(n,e)));
   V r=reflect(-e,n);
   if(m==CAKE||m==FLECK){
     float a=noise2(uv.x*327,uv.y*316),b=noise2(uv.x*81,uv.y*92);
     float chalk=noise2(uv.x*107,uv.y*3)*uv.z;
     float sparkle=s(.854f,.969f,a)*sat(dot(n,lamp));
     float pressedLine=s(.125f,.035f,cyc(18.5f*p.y))*(1-s(.52f,.72f,n.y));
     c=c*(1+.102f*a+.084f*b+.169f*chalk-.248f*pressedLine);
     n=norm(n+V{a*.11f+chalk*.14f,.031f*b,.16f*b});
     V out=Stage::material(MATTE,p,n,e,c,uv,x,y,z);
     float dust=.43f*pressure*gauss(uv.y,travel-.168f,.369f)*gauss(uv.x,0,.96f);
     return mix(out+W*(16*rim+62*sparkle),V{244,152,94},dust);
   }
   if(m==BRISTLE){
    float a=ao(x,y,n,z),b=shade(p,n);
    float silk=.029f*sin(uv.z*41+uv.x*179)+.114f*noise2(uv.x*798,uv.z*4);
    return c*((.775f+.237f*sat(n.y+.514f)+silk)*(.773f+.227f*b)*(.495f+.505f*a))+V{29,24,18}*(rim*a);
   }
   if(m==SHINY){
     float d=r.y+.226f*r.x;
     float g=s(.125f,.074f,abs(d-.147f))+.711f*s(.098f,.029f,abs(d-.716f));
     return (c*(.274f+.419f*sat(r.y)+.207f*sat(-r.y))+V{218,174,119}*(g+.186f*rim))*ao(x,y,n,z);
   }
   if(m==BASE)return V{32,18,35}*(.91f+.186f*noise2(31*p.x,28*p.z))*(.521f+.473f*shade(p,n));
   return Stage::material(GLAZE,p,n,e,c,uv,x,y,z);
 }
};
