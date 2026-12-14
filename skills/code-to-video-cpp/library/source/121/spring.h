#pragma once
namespace bath{
enum{POOL=210,WALL,LATHER,SPLASH,MOSAIC,WET,STONEWARE,STONEEDGE,COPPER,SKINNY,SWIM,VELVET,RUBBER,GLAZED,CLOTHCAP,MOUTH,WINDOW,BRASSRAIL,WHITE};
const Ink water(0x20b6be,POOL),wet(0x075684,WALL),cream(0xffedb4,SWIM),navy(0x172146,SWIM),scarlet(0xd32526,SWIM),blue(0x1d7dac,SWIM),turban(0xdb3a20,CLOTHCAP);
const Ink ink(0x1b1421,VELVET),mahogany(0x492120,VELVET),white(0xfff5de,WHITE),bronze(0xbf7629,BRASS),brass(0xe1ae50,BRASSRAIL),foam(0xe2fff9,LATHER);
const Ink warm(0xd27a4f,SKINNY),rose(0xd45338,SKINNY),stone(0xddb387,STONE),green(0x0f6a70,GLAZED),burgundy(0x872435,GLAZED),enamel(0x149c94,GLAZED);
constexpr float bed=-1.314f,boardEnd=-1.077f,wallX=-3.817f;
const V impact{.361f,0,.251f};
float arch(float f,float a,float b){return max(0.f,1-sq((2*f-a-b)/(b-a)));}
float flex(float f){
 return -.063f-.074f*arch(f,9,27)-.031f*arch(f,34,58)-.279f*ease(64,84,f)+.443f*ease(84,92,f)
    -.221f*ease(92,98,f)+.192f*ease(98,105,f)-.114f*ease(105,112,f)+.063f*ease(112,121,f)-.019f*ease(121,132,f);
}
struct Moment{
 float f,look,load,launch,drop,tuck,sink,emerge,pinch,flinch,phase,ref;
 Basis well;
 Moment(float frame):f(frame){
   phase=tau*f/29;
   look=ease(9,67,f);
   load=pulse(62,83,85,92,f);
   launch=step(91,113,f);
   drop=step(113,119,f);
   tuck=pulse(91,100,121,138,f);
   sink=ease(113,119,f);
   emerge=ease(121,137,f);
   pinch=pulse(46,67,110,129,f);
   flinch=pulse(112,118,123,139,f);
   ref=1.349f+.099f*sinf(f*.056f);
   well=Basis{{-1.529f+.0341f*f,0,1.261f-.0153f*f+.124f*sin(f*.061f)}}.yaw(-.103f+.19f*sinf(.044f*f));
 }
 float rad(float phi)const{
   float u=cosf(phi)/1.364f,v=sinf(phi)/1.091f;
   return powf(p4(u)*sq(u)+p4(v)*sq(v),-.16666667f)+.013f*sinf(9*phi-.169f*f)+.009f*cosf(14*phi+.126f*f);
 }
 float rip(V p)const{
   float d=dist(p*V(1,0,1),impact);
   float wave=.024f*sin(p.x*4.31f-p.z*3.627f-.152f*f)+.011f*sin(p.x*10.79f+p.z*7.23f+.203f*f)+.019f*sin(p.z*5.92f+.131f*f);
   float after=f-113;
   wave+=.131f*ease(0,3,after)*cosf(10*d-1.01f*after)*bell((d-.108f*after)*1.017f)*expf(-.023f*max(0.f,after));
   return wave;
 }
 float deck(float x)const{
   float u=sat((x-wallX)/(boardEnd-wallX));
   return .884f+flex(f)*sq(u)*(.64f+.36f*u);
 }
};
void hand(Shape&s,Basis b,int k,Ink skin,float curl,bool small=false){
 s.oval(b,O,{.078f,.083f,.041f},skin,small?9:14,small?6:9);
 for(int q=0;q<4;q++){
  float x=(q-1.5f)*.034f,length=.077f+.027f*sinf((q+.5f)*pi/4);
  V a=b.at(x,.038f),c=b.at(x*(1.421f-.401f*curl),.065f+length*(1-.83f*curl),.014f+.066f*curl);
  s.wire(a,b.at(x*1.294f,.103f+length*.364f,.007f),c,.019f,skin,small?4:7,small?4:6);
  if(!small)s.ball(c,.018f,skin,7,4);
 }
 V tip=b.at(-k*(.102f-.034f*curl),.068f,.051f);
 s.wire(b.at(-k*.038f,-.021f),b.at(-k*.099f,-.018f,.027f),tip,.026f,skin,6,5);
}
void arm(Shape&s,V shoulder,V elbow,V wrist,Ink skin,bool small){
 s.loft({{shoulder,.117f,.125f},{mix(shoulder,elbow,.21f),.109f,.101f},{mix(shoulder,elbow,.612f),.096f,.091f},
    {elbow,.081f,.084f},{mix(elbow,wrist,.24f),.089f,.079f},{mix(elbow,wrist,.811f),.059f,.054f},
    {wrist,.044f,.048f}},Z,skin,small?10:21,small?2:4);
}
void cap(Shape&s,Basis h,Ink colour,bool hero,bool frilly,int seed){
 s.turn(h,{{.126f,.241f,.229f},{.198f,.254f,.221f},{.261f,.222f,.189f},{.328f,.141f,.134f},{.347f,.057f,.087f},{.351f,.006f}},colour,hero?32:15);
 s.torus(h.at(0,.146f),h.x,h.z*.916f,.249f,.018f,cream,hero?37:16,5);
 if(hero){
   for(int k:{-1,1}){
     s.wire(h.at(k*.041f,.127f,.241f),h.at(k*.121f,.394f,.194f),h.at(k*.129f,.379f,-.191f),h.at(k*.046f,.122f,-.238f),.023f,cream,23,7);
     s.oval(h,{.238f*k,.036f,.026f},{.062f,.102f,.093f},turban);
   }
   s.ball(h.at(0,.356f,-.029f),.061f,turban,19,12);
 }
 if(frilly){
   for(int j=0;j<18;j++){
     float t=tau*j/18;
     s.oval(h,xz(t)*.226f+Y*(.182f+.017f*sin(j+seed)),{.077f,.064f,.064f},colour,8,5);
   }
   V p=h.at(.167f,.246f,.133f);
   for(int i=0;i<6;i++)s.ball(p+xy(tau*i/6)*.061f,.047f,cream,8,5);
   s.ball(p+Z*.022f,.046f,gold);
 }
}
void face(Shape&s,Basis b,const Moment&m,Ink skin,Ink hat,int id,float gx,float gy,float gasp,float blink){
 bool hero=id==0;
 int detail=hero?32:15;bool curl=id%4==1,tuft=id%4==2,whisker=id%4==0||id%5==3;
 s.turn(b,{{-.274f,.024f,.034f},{-.261f,.129f,.144f},{-.197f,.202f,.186f},{-.064f,.253f,.218f},{.043f,.239f,.222f},
   {.163f,.233f,.216f},{.218f,.192f,.161f},{.256f,.039f}},skin,detail,id%3?.933f:.841f);
 Ink ruddy(mix(skin.color,rgb(0xc53d32),.324f),SKINNY);
 if(tuft){
   for(int j=0;j<9;j++){
     float t=tau*j/9;
     s.oval(b,xz(t)*.161f+Y*.196f,{.114f,.088f,.101f},hat,9,6);
   }
   s.oval(b,{.016f,.251f,.041f},{.201f,.16f,.168f},hat,11,8);
 }else cap(s,b,hat,hero,curl,id);
 for(int k:{-1,1}){
   Basis eye=b.shift({k*.102f,.029f,.207f}).yaw(k*.226f);
   s.oval(b,{k*.236f,-.018f,-.038f},{.066f,.081f,.058f},skin,hero?17:9,9);
   s.oval(b,{k*.254f,-.032f,.007f},{.029f,.041f,.023f},ruddy,9,6);
   s.oval(b,{k*.141f,-.054f,.173f},{.093f,.071f,.058f},ruddy,detail,hero?11:6);
   if(hero){
     s.torus(eye.p+eye.z*.029f,eye.x,eye.y*.917f,.093f,.015f,ink,26,7);
     s.torus(eye.p+eye.z*.038f,eye.x,eye.y*.936f,.09f,.008f,brass,24,6);
     s.rod(eye.at(.091f*k,.014f,.026f),b.at(k*.246f,.058f,.031f),.017f,ink,8);
   }
   float openness=(.066f+.012f*gasp)*blink;
   s.oval(eye,{0,.006f,.029f},{.079f,openness,.041f},white,detail,hero?12:8);
   V p=eye.at(.036f*gx,.004f+openness*.447f*gy,.064f);
   s.oval(p,eye.x*.037f,eye.y*.046f*blink,eye.z*.019f,ink,detail,hero?11:6);
   s.ball(p+eye.z*.018f+eye.y*(.014f*blink)-eye.x*.012f,.009f*blink,{ivory,LUME},8,5);
   float lid=.11f+.021f*gasp;
   s.wire(eye.at(-.069f*k,lid+.043f*gasp,.041f),eye.at(.043f*k,lid+.036f,.041f),eye.at(.085f*k,lid-.018f,-.007f),hero?.019f:.012f,ink,hero?11:5,6);
   if(whisker){
     float t=m.f*.31f+.76f*k;
     s.sweep([&](float u){return bz(b.at(.007f*k,-.087f,.267f),b.at(.102f*k,-.076f,.344f),b.at(.231f*k,-.204f+.017f*sin(t),.242f),
       b.at(.281f*k,-.086f+.059f*gasp+.029f*cosf(t),.107f),u);},[](float v){return .067f*(1-v)+.009f*sinf(pi*v)+.002f;},mahogany,hero?19:9,hero?9:6);
   }
 }
 float height=whisker?-.164f:-.119f;
 s.oval(b,{0,height,.19f},{.046f+.037f*(1-gasp),.014f+.041f*gasp,.021f},Ink(0x461322,MOUTH),detail,10);
 s.oval(b,{0,-.033f,.247f},{.077f,.078f,.091f},ruddy,detail,hero?14:8);
 if(hero)s.oval(b,{0,-.058f,.301f},{.081f,.063f,.074f},rose,26,13);
}
void trunks(Shape&s,Basis b,Ink body,Ink trim,bool hero){
 auto material=[&](float,float v){
  int j=int(floorf(v*17));
  if(j<5)return body;
  return (j%4<2)?trim:body;
 };
 // A knitted one-piece suit. Bands ride the barrel of the chest.
 s.mesh(hero?36:17,34,[&](float u,float v){
    float a=u*tau;
    float x=.313f+.089f*sinf(v*pi)-.189f*ease(.799f,1,v);
    float z=.266f+.098f*bell((v-.441f)*3.826f)-.141f*ease(.811f,1,v);
    return b.at(x*super(cosf(a),.881f),-.143f+.917f*v,z*super(sinf(a),.913f)+.062f*sq(sinf(pi*v)));
 },material,true);
 s.oval(b,{0,-.107f,0},{.306f,.128f,.237f},body,hero?21:13,9);
 s.turn(b,{{.642f,.169f},{.689f,.17f},{.871f,.136f}},hero?warm:trim,17);
 s.torus(b.at(0,.712f),b.x,b.z*.891f,.224f,.026f,body,22,6);
 if(!hero)return;
 s.turn(b,{{.053f,.388f,.348f},{.136f,.411f,.387f}},scarlet,32,.884f);
 s.slab(b,{0,.094f,.391f},{.152f,.092f,.033f},.014f,brass);
 for(int k:{-1,1})s.ball(b.at(k*.108f,.091f,.381f),.014f,gold);
}

struct Diver{
 Basis belly,skull;
 float x,turn,nod,gasp,motion;
 V takeoff;
 Diver(const Moment&m){
   float f=m.f,t=m.launch;
   x=-1.269f;
   float crouch=.079f*arch(f,7,27)+.341f*m.load;
   float deck=m.deck(x);
   float height=deck+.828f-crouch;
   float airborne=1.794f+3.031f*t-4.501f*t*t;
   float depth=.324f-1.39f*curve(m.drop)+.552f*m.emerge+.097f*sin(.36f*f)*m.emerge;
   if(f>=91)height=airborne;
   if(f>=113)height=depth;
   float yaw=1.118f+.113f*ease(17,63,f)-.47f*ease(82,107,f)-.411f*m.emerge;
   float pitch=.106f+.169f*arch(f,8,30)+.38f*m.load+.217f*m.tuck-.162f*m.emerge;
   float reach=.071f*arch(f,16,41)-.126f*m.load;
   takeoff={x,.937f,-.197f};
   V pos={mix(x,impact.x,t)+reach+.089f*m.sink,height,mix(takeoff.z,impact.z,t)};
   belly=Basis{pos}.yaw(yaw).pitch(pitch).roll(.056f*sin(m.phase)*m.load-.173f*arch(f,92,117));
   turn=-.956f+.898f*ease(3,63,f)-.338f*m.tuck+.581f*m.emerge;
   nod=.309f-.219f*m.load+.178f*ease(12,52,f)-.517f*ease(84,101,f)-.164f*m.emerge;
   float shake=.046f*sin(f*1.273f)*pulse(34,43,59,71,f);
   skull=belly.shift({0,1.027f,.034f}).yaw(turn+shake).pitch(nod).roll(.093f*sinf(f*.14f));
   gasp=.319f+.69f*max(pulse(7,18,59,73,f),m.emerge);
   motion=t;
 }
};
void diver(Shape&s,const Moment&m){
 Diver d(m);
 Basis b=d.belly;
 float f=m.f;
 trunks(s,b,navy,cream,true);
 V eyes=d.skull.inv(m.well.p);
 float blink=1-.94f*max(max(bell((f-24)*.686f),bell((f-59)*.666f)),pulse(99,106,127,136,f));
 float gx=sat(eyes.x*.663f)*2-1;
 face(s,d.skull,m,warm,turban,0,gx*(1-m.emerge),-.814f+1.07f*m.emerge,d.gasp,blink);
 for(int k:{-1,1}){
   V hip=b.at(.181f*k,-.009f,0);
   float standX=d.x+.084f*k;
   V foot0{standX,m.deck(standX)+.098f,d.takeoff.z-k*.143f};
   V foot=mix(foot0,b.at(k*.243f,-.472f,.284f),ease(91,98,f));
   foot=mix(foot,b.at(k*.247f,-.013f,.347f),m.sink);
   V knee=joint(hip,foot,b.dir({.263f*k,.289f,1}),.432f,.423f);
   knee=mix(knee,b.at(k*.261f,.181f,.494f),m.tuck);
   // Keep the bent knee ahead of the chest at the instant of entry.
   s.loft({{hip+b.y*.092f,.096f,.091f},{hip,.187f,.174f},{mix(hip,knee,.397f),.171f,.172f},
      {mix(hip,knee,.606f),.138f,.146f},{mix(hip,knee,.671f),.149f,.155f}},b.x,navy,25,4,.897f);
   s.tube(mix(hip,knee,.586f),mix(hip,knee,.647f),.157f,.153f,cream,19);
   s.loft({{mix(hip,knee,.581f),.108f,.119f},{mix(hip,knee,.884f),.121f,.112f},{knee,.119f,.116f},
       {mix(knee,foot,.273f),.098f,.11f},{mix(knee,foot,.576f),.086f,.084f},{foot,.067f,.066f}},b.x,warm,18,4);
   s.oval(knee,b.x*.113f,b.y*.111f,b.z*.124f,warm,17,12);
   Basis toe=Basis{foot}.yaw(1.221f+.119f*k).pitch(.661f*m.tuck);
   s.oval(toe,{0,-.021f,.044f},{.092f,.079f,.158f},warm,22,10);
   for(int j=0;j<5;j++)s.oval(toe,{(j-2)*.033f,-.063f,.163f+.018f*sinf(j*.72f)},{.022f,.029f,.053f-j*.003f},warm,9,6);
   V shoulder=b.at(k*.331f,.546f,.029f);
   float extend=ease(37,51,f);
   float tremor=.074f*sin(1.463f*f+k)*pulse(16,26,50,72,f);
   V palm=b.at(k*(.63f+.423f*extend),.171f+.312f*extend+tremor,.284f);
   palm=mix(palm,b.at(k*.937f,.311f,-.524f),m.load);
   palm=mix(palm,knee+b.z*.091f+b.x*(k*.022f),m.tuck);
   V plug=d.skull.at(.093f,-.096f,.384f);
   if(k==1)palm=mix(palm,plug,m.pinch);
   palm=mix(palm,b.at(k*.832f,.847f+.134f*sin(m.phase+k),.261f),m.emerge);
   V axis=k==1&&m.pinch>.71f?d.skull.y:unit(b.dir(V(k*.531f,.681f,.301f)));
   float pinch=k==1?m.pinch:0;
   V wrist=palm-axis*.054f;
   V elbow=joint(shoulder,wrist,b.dir({.733f*k,-1,-.119f}),.384f,.431f);
   elbow+=b.x*(k*.159f*m.tuck*(1-pinch));
   arm(s,shoulder,elbow,wrist,warm,false);
   s.oval(shoulder,b.x*.163f,b.y*.139f,b.z*.176f,navy,23,13);
   s.tube(shoulder,mix(shoulder,elbow,.281f),.146f,.128f,navy,21);
   s.tube(mix(shoulder,elbow,.234f),mix(shoulder,elbow,.304f),.137f,.134f,cream,21);
   Basis grasp=on(palm,axis,b.z);
   if(pinch>.01f){
     Basis palmPose={palm,d.skull.x,d.skull.y,d.skull.z};
     palmPose=palmPose.roll(.749f);
     grasp.x=unit(mix(grasp.x,palmPose.x,pinch));
     grasp.y=unit(mix(grasp.y,palmPose.y,pinch));
     grasp.z=unit(cross(grasp.x,grasp.y));grasp.x=unit(cross(grasp.y,grasp.z));
   }
   hand(s,grasp,k,warm,max(pinch,m.tuck),false);
 }
}
void spectators(Shape&s,const Moment&m){
 V positions[]={{-2.94f,0,-1.847f},{-1.77f,0,-2.684f},{-.531f,0,-2.156f},{.209f,0,-3.217f},{1.028f,0,-2.303f},{2.411f,0,-2.612f},{3.436f,0,-2.381f},{4.39f,0,-3.373f},
    {4.881f,0,1.897f},{3.387f,0,2.471f},{-2.926f,0,2.601f},{-1.417f,0,3.108f},{.897f,0,3.691f}};
 const unsigned skins[]={0xc76843,0x854425,0xe4a161,0xe2815c,0x653322};
 const unsigned bonnets[]={0xffc329,0xe64117,0x451726,0x00abc8,0x9d2748,0x184783};
 const unsigned costumes[]={0x074d65,0xc11423,0xfca921,0x19715e,0x922e36,0x254885};
 int id=0;
 for(V pos:positions){
   id++;
   float scale=.839f+.184f*randf(id,765);
   float age=m.f-2*dist(pos,impact);
   float reaction=pulse(109,116,123,135,age);
   float lift=.083f*sinf(m.phase*.797f+id*29)+.182f*reaction;
   V p=pos+V(.076f*sinf(m.f*.092f+id),-.756f*scale+lift,.082f*cosf(id+m.f*.119f));
   V look=mix(m.well.p,impact,ease(81,101,m.f));
   V v=look-pos;
   float faceAngle=atan2f(v.x,v.z);
   Basis b=Basis{p}.yaw(faceAngle-.247f*sinf(id)).roll(.073f*sinf(m.phase+id));
   b.x*=scale;b.y*=scale;b.z*=scale;
   Ink skin(skins[id%5],SKINNY);
   Ink capColour(bonnets[id%6],CLOTHCAP);
   Ink suit(costumes[(id*13+2)%6],SWIM);
   trunks(s,b,suit,cream,false);
   Basis h=b.shift({0,.973f,.041f}).yaw(.221f*sinf(id)).pitch(.064f-.154f*arch(m.f,88,112)-.243f*reaction);
   face(s,h,m,skin,capColour,id,.291f*sinf(id),-.236f+.631f*reaction,.247f+.671f*reaction,1-.862f*bell((age-112)*.616f));
   bool ring=id==1||id==6||id==10||id==11;
   if(ring){
     Basis rb=b.shift({0,.862f,0}).pitch(.071f*sinf(m.phase+id));
     s.torus(rb.p,rb.x,rb.z,.56f,.144f,id==6?scarlet:Ink(0xffaf1a,RUBBER),36,11);
     for(int i=0;i<5;i++)s.torus(rb.p,rb.x,rb.z,.56f,.148f,cream,7,9,i*tau/5,i*tau/5+.33f);
   }
   for(int k:{-1,1}){
     float paddle=.104f*sinf(.202f*m.f+id*7+k*1.719f);
     V sh=b.at(.323f*k,.576f,.036f);
     V hand0=b.at(k*(.621f+.131f*reaction),.712f+paddle+.439f*reaction+.221f*ring,.367f-.119f*k);
     V el=joint(sh,hand0,b.dir({k*.754f,-1,-.339f}),.383f,.364f);
     arm(s,sh,el,hand0,skin,true);
     s.ball(sh,.144f,suit);
     hand(s,Basis{hand0}.yaw(faceAngle).roll(k*.281f).pitch(1.19f-.931f*reaction),k,skin,.166f,true);
   }
 }
}

void hall(Shape&s,const Moment&m){
 Ink floor(0xd69e62,MOSAIC),deck(0xfac989,STONEWARE),edge(0xd18d52,STONEEDGE);
 s.box({1,bed-.074f,1},{11.27f,.148f,10.831f},floor);
 s.box({-5.564f,-.518f,.301f},{3.51f,1.568f,10.101f},green);
 s.box({1,-.528f,-4.841f},{16.41f,1.611f,1.521f},green);
 s.box({6.921f,-.528f,.301f},{1.907f,1.611f,10.824f},green);
 s.box({1,-.508f,5.61f},{16,1.688f,1.271f},green);
 s.box({1,4.971f,-6.781f},{22,13.194f,.391f},stone);
 s.box({-6.416f,4.741f,0},{.39f,12,17},green);
 s.firstCaster=s.tris.size();
 for(int j=-9;j<10;j++){
    float x=j*.721f+.199f;
    s.slab({{x,.277f,-4.569f}},O,{.715f,.101f,1.067f},.016f,deck);
    s.slab({{x,.206f,-4.009f}},O,{.716f,.125f,.119f},.021f,edge);
    if(abs(x)<5.4f){
      s.slab({{-4.171f,.286f,x}},O,{.811f,.118f,.719f},.022f,deck);
      s.slab({{-3.716f,.211f,x}},O,{.132f,.114f,.711f},.024f,edge);
    }
 }
 for(int j=-3;j<4;j++){
   V p={j*2.752f,.287f,-5.287f};
   Basis column{p};
   s.turn(column,{{0,.471f},{.167f,.493f},{.274f,.337f},{.321f,.297f},{.433f,.23f},{2.636f,.187f},{2.71f,.29f},{2.86f,.291f},{2.927f,.409f}},stone,19,1,false);
   for(float y:{.214f,.427f,2.723f,2.839f}){
     float r=y<.29f?.427f:y<.651f?.24f:.308f;
     s.torus(p+Y*y,X,Z,r,.041f,brass,18,6);
   }
   for(int i=0;i<12;i++){
    V u=p+xz(tau*i/12)*.211f;
    s.rod(u+Y*.404f,u+Y*2.733f,.025f,green,5);
   }
   V q=p+V(1.376f,2.961f,-.047f);
   s.ring(q,X,Y,1.012f,1.461f,0,pi,.477f,green,27);
   s.torus(q+Z*.244f,X,Y,1.101f,.052f,gold,33,6,0,pi);
   V pane=q+V(0,-.676f,-.812f);
   s.box(pane,{2.683f,4.129f,.117f},Ink(V(1.291f,1.659f,1.578f),WINDOW));
   for(int k=-3;k<=3;k++)s.box(pane+V(k*.397f,0,.086f),{.083f,4.2f,.094f},green);
   for(int k=-2;k<=2;k++)s.box(pane+V(0,k*.841f,.079f),{2.677f,.074f,.094f},green);
   s.box(p+V(1.376f,.63f,-.327f),{2.794f,1.257f,.627f},green);
   s.box(p+V(1.376f,1.27f,-.326f),{2.71f,.11f,.712f},stone);
   V ring=p+V(1.376f,.798f,.072f);
   s.torus(ring,X,Y,.413f,.103f,scarlet,33,11);
   for(int k=0;k<4;k++)s.torus(ring,X,Y,.414f,.108f,cream,7,8,k*pi/2-.231f,k*pi/2+.231f);
 }
 for(int side:{-1,1}){
   V p={3.81f+side*.364f,0,-3.581f};
   s.wire(p-Y*1.261f,p+Y*.779f,p+Z*.016f+Y*1.12f,p-Z*.448f+Y*.847f,.039f,brass,18,7);
   s.wire(p-Z*.448f+Y*.847f,p-Z*.661f+Y*.697f,p-Z*.622f+Y*.295f,.039f,brass,11,7);
   s.rod(p-Z*.622f+Y*.269f,p-Z*.622f+Y*.409f,.092f,bronze,13);
 }
 for(int k=0;k<5;k++)s.rod({3.466f,.193f-.273f*k,-3.581f},{4.146f,.193f-.273f*k,-3.581f},.052f,stone,12);
 V grate=impact+Y*(bed+.009f);
 s.rod(grate,grate+Y*.014f,.31f,bronze,36);
 for(float r:{.066f,.139f,.213f,.296f})s.torus(grate+Y*.019f,X,Z,r,.017f,brass,27,6);
 for(int j=0;j<20;j++){
    V dir=xz(j*tau/20);
    s.rod(grate+dir*.088f+Y*.027f,grate+dir*.271f+Y*.027f,.014f,ink,6);
 }
 for(int j=0;j<3;j++){
   V p={-3.948f,.348f,1.387f+j*.752f};
   Basis seat=Basis{p}.yaw(.862f+j*.241f);
   s.slab(seat,{-.117f,.132f,.006f},{.507f,.258f,.492f},.051f,j%2?scarlet:cream);
   s.torus(p+Y*.266f,X,Z,.31f,.103f,scarlet,22,8);
 }
 (void)m;
}
void board(Shape&s,const Moment&m){
 float l=boardEnd-wallX;
 auto point=[&](float t,float z,float h){
   float x=wallX-.711f+t*(l+.711f);
   return V(x,m.deck(x)+h,-.192f+z*.429f);
 };
 for(float h:{0.f,-.104f})s.mesh(32,9,[&](float u,float v){return point(u,2*v-1,h);},Ink(0xffcc65,STONEEDGE));
 for(int k:{-1,1}){
  s.mesh(32,4,[&](float t,float v){return point(t,k,-.104f*v);},burgundy);
  s.sweep([&](float t){return point(t,k*.844f,.001f);},[](float){return .014f;},scarlet,27,7);
  V p=point(.007f,k*.94f,0);
  s.slab({p},{0,-.293f,0},{.407f,.601f,.227f},.027f,green);
  s.wire(p-Y*.044f,p+Y*.918f,p+V(.007f,.868f,0),p+V(.777f,.829f,0),.041f,brass,14,8);
  s.wire(p+V(.777f,.829f,0),p+V(1.26f,.83f,0),p+V(1.23f,-.036f,0),.041f,brass,14,8);
 }
 s.box(point(1,0,-.051f),{.063f,.119f,.86f},burgundy);
 for(int j=0;j<17;j++){
   float x=1-.021f*j;
   s.rod(point(x,-.765f,.004f),point(x,.765f,.004f),.009f,cream,5);
 }
}
void pool(Shape&s,const Moment&m){
 if(control){
   s.mesh(141,142,[&](float u,float v){
     V p={mix(-3.806f,5.972f,u),0,mix(-4.065f,5.021f,v)};
     return p+Y*m.rip(p);
   },water);
   return;
 }
 auto at=[&](float phi,float v){
   V d=m.well.dir(xz(phi));float t=m.rad(phi);
   V p=m.well.p;
   float h=min(abs(d.x)<.00001f?999.f:((d.x>0?5.973f:-3.814f)-p.x)/d.x,abs(d.z)<.00001f?999.f:((d.z>0?5.031f:-4.076f)-p.z)/d.z);
   float w=mix(t,h,v*(.187f+.813f*v));
   p+=d*w;
   float delta=w-t;
   float height=m.rip(p);
   float ripple=.024f*sin(19*delta-.298f*m.f-phi*5)*expf(-delta*2.337f);
   float ridge=(.148f+.022f*sin(19*phi+.394f*m.f))*expf(-delta*14);
   p.y=height+ridge+ripple;
   return p;
 };
 s.mesh(272,114,[&](float u,float v){return at(tau*u,v);},water,true);
 s.mesh(272,31,[&](float u,float v){
    float phi=tau*u;V d=m.well.dir(xz(phi));
    V lip=at(phi,0);
    float y=mix(bed-.021f,lip.y,v);
    return V(lip.x,y,lip.z)+d*(-.138f*sq(1-v)+.072f*p4(v)+.029f*sinf(7*phi-.224f*m.f+v*2*pi))*sin(v*pi);
 },wet,true);
 s.sweep([&](float t){return at(tau*t,0);},[&](float u){return .019f+.008f*sin(17*u*tau-.162f*m.f);},foam,189,8,Y);
 for(int j=0;j<136;j++){
   float theta=j*tau/136;
   V q=at(theta,.011f*randf(j,52));
   float lift=fract(m.f*.063f+randf(j));
   float radius=.004f+.021f*sq(randf(j,9));
   q+=Y*(.142f*lift*(1-lift)+.014f)*(.76f+randf(j,98));
   s.ball(q,{radius,radius*.828f,radius},foam,7,4);
 }
}
void splash(Shape&s,const Moment&m){
 if(m.f<112)return;
 float f=m.f,t=step(112,138,f);
 float opening=step(112,123,f);
 auto crest=[&](float u,float v){
  float a=tau*u;
  float speed=.177f+.021f*cosf(7*a)+.046f*sinf(5*a+.638f);
  float wave=.034f*sin(4*a+v*4.81f)+.024f*cosf(23*a-3.17f*v)+.017f*sin(13*a+9*v);
  float delay=3*sq(sinf(a*3.5f+.219f));
  float age=max(0.f,f-112-delay*v);
  float h=speed*age-.01221f*sq(age);
  float fall=ease(118,130,f);
  float arc=.253f+.826f*t+(.562f+.419f*fall)*v*v+(wave-.219f*sq(sinf(pi*v)))*opening;
  float phi=a+.297f*v*opening;
  float y=-.148f+.293f*expf(-sq((age-7)*.139f))*(1-v);
  y+=v*(h+wave*2*opening)-.196f*fall*p4(v);
  return impact+V(-.199f*opening,0,0)+xz(phi)*arc+Y*y;
 };
 if(f<140){
   s.mesh(232,24,crest,[&](float u,float v){
     return v>.924f+.062f*sinf(26*pi*u-.11f*f)?foam:Ink(0x20c7cc,SPLASH);
   },true);
   s.sweep([&](float t){return crest(t,1);},[&](float u){return .026f+.009f*sin(tau*u*27+.363f*f);},foam,143,7);
 }
 // Sheets draw out into curved ropes. Each tip follows a ballistic arc.
 for(int i=0;i<14;i++){
   float phi=tau*(i+randf(i,2)*.428f)/14;
   float age=f-112-3.13f*randf(i);
   float velocity=.219f+.084f*randf(97,i);
   float lifetime=velocity/.01321f;
   if(age<=0||age>lifetime)continue;
   V direction=xz(phi);
   float spread=1.221f+.85f*randf(i,1);
   auto jet=[&](float v){
      float dt=max(0.f,age-(1-v)*4.471f);
      float h=velocity*dt-.01321f*sq(dt);
      return impact+direction*(.286f+.439f*v*v*step(0,8,age)+spread*dt/lifetime)+Y*(v*h-.03f)-X*(.21f*t);
   };
   auto width=[&](float u){return (.067f-.054f*u)*(.544f+.498f*sin(pi*age/lifetime));};
   s.sweep(jet,width,i%3?Ink(0x1498b6,SPLASH):foam,17,7);
   s.ball(jet(1),width(.817f)*1.832f,foam,11,6);
 }
 for(int j=0;j<373;j++){
  float phi=tau*randf(j,212);
  float a0=112+5.3f*randf(j);
  float len=11+15*randf(j,571);
  float time=step(a0,a0+len,f);
  if(time<=0||time>=1)continue;
  float speed=.63f+1.91f*randf(j,25);
  V p=impact+xz(phi)*(.248f+speed*time)-X*(.349f*time);
  float arc=(.381f+1.68f*randf(j,22))*time*(1-time)*4;
  p.y=arc;
  float size=.008f+.039f*sq(randf(j,524));
  s.ball(p,{size,size*(1+.779f*abs(time-.5f)),size},j%3?foam:Ink(0x299da9,SPLASH),8,5);
 }
}
V paving(V p){
 float u=(p.x-.376f)*8.2f,v=(p.z-.256f)*8.2f;
 int a=floorf(u),b=floorf(v);
 float x=a+.5f,y=b+.5f;
 float r=sqrtf(x*x+y*y),angle=atan2f(y,x);
 float wave=cosf(angle*10);
 float frame=abs(fract((y+12)/24)-.5f);
 V c=rgb(0xe39a53);
 if(frame>.39f)c=rgb(0xde5b38);
 if((a+b)%2==0)c*=.947f;
 if(r<13.38f){
   c=rgb(0xf5cd78);
   if(r>11.3f)c=rgb(0xd74829);
   if(abs(r-10.4f)<.651f||abs(r-5.2f)<.586f)c=rgb(0x174562);
   if(r<9.67f&&r<7.82f+1.98f*wave)c=wave>-.214f?rgb(0xc63228):rgb(0xf1a53f);
   if(r<4.53f)c=rgb(0xe9ad42);
 }
 float stripe=min(abs(fract(u+.5f)-.5f),abs(fract(v+.5f)-.5f));
 c*=.79f+.183f*ease(.018f,.076f,stripe)+.071f*signedf(a,b);
 return c;
}
struct Spa:Light{
 const Print* hall=nullptr;
 Moment m;
 Spa(Moment time):m(time){
   skyfill={.531f,.791f,.982f};bounce={.369f,.438f,.469f};rim={.736f,.461f,.271f};
   key={1.129f,.976f,.731f};zenith=rgb(0x51bbc8);horizon=rgb(0xf7d296);atmos=rgb(0xffcd85);haze=.29f;mist0=6;mist1=16;
   ambient=.821f;shine=.72f;occlusion=1.094f;
 }
 V surface(Pixel g,const Raster&r)const{
   V p=g.p,n=g.n;
   int kind=g.ink.mat;
   float u=p.x+.61f*p.z;
   if(kind==POOL||kind==WALL){
     float f=m.f;
     V reflected=reflect(g.ray,n);
     float sparkle=sin(p.x*7-p.z*5+.12f*f)+.613f*cosf(p.x*10+p.z*7-.17f*f)+.16f*sin(51*p.z+f*.39f);
     if(kind==WALL){
        float h=ease(bed,.086f,p.y);
        V wall=m.well.inv(p);
        float streak=sin(19*wall.x+wall.y+.226f*f)+.76f*cosf(17*wall.z-4*wall.y-.153f*f)+.283f*sin(wall.x*51+wall.z*32-.192f*f);
        float caustic=bell(streak*6.49f);
        V c=mix(rgb(0x053660),rgb(0x25d8cb),h*.917f);
        c+=V(.193f,.637f,.746f)*(.416f*caustic+.263f*p4(1-g.nv));
        c+=V(.749f,.936f,.976f)*(.563f*bell((p.y-bed)*27)+.437f*bell(p.y*19));
        c+=V(.049f,.149f,.211f)*(.543f*streak);
        return c;
     }
     float fx=g.x*.5f,fy=g.y*.5f;
     int id=clamp(int(fx),0,hall->w-1)+hall->w*clamp(int(fy),0,hall->h-1);
     float depth=max(0.f,hall->depth[id]-g.d);
     float distance=min(depth,1.66f);
     float bend=hall->w*.048f*distance;
     float x=fx+bend*(n.x+.034f*noise(p.x*8,p.z*8)),y=fy+bend*(n.z+.146f);
     V wet=hall->film.bilerp(x,y);
     float tint=ease(.037f,1.201f,distance);
     float broad=sin(reflected.x*17.994f+reflected.z*2.881f)+.24f*sin(reflected.z*26);
     float window=.671f*ease(.581f,.981f,broad)*ease(.206f,.672f,reflected.y);
     float caustic=bell(sparkle*3.627f)*.137f;
     V c=mix(wet*V(.761f,.929f,.91f),rgb(0x007992),.193f+.596f*tint);
     c+=V(.066f,.289f,.289f)*(.343f+.21f*noise(.97f*p.x,.872f*p.z));
     c+=V(.457f,.871f,.811f)*(window*.324f+caustic);
     c+=V(.619f,.932f,.978f)*(.217f*sq(1-g.nv)+.214f*p16(sat(dot(n,unit(V(.123f,.987f,.135f)))))*p4(sat(broad)));
     V dx=p-V(boardEnd-.898f,0,-.187f);
     c*=1-.357f*bell(dx.x*.691f)*bell(dx.z*2.12f);
     float wake=abs(dist(p,impact)-.089f*(m.f-113));
     c+=V(.261f,.571f,.626f)*bell(wake*16)*pulse(114,121,127,143,m.f);
     return c;
   }
   if(kind==MOSAIC){
      V c=paving(p);
      float d=dist(p,impact);
      return c*(.823f+.123f*g.l)*(1-.48f*bell((d-.226f)*5.03f));
   }
   if(kind==WINDOW)return g.ink.color;
   if(kind==SWIM||kind==CLOTHCAP||kind==STONEEDGE)g.ink.color*=.963f+.081f*noise(u*87,p.y*61+p.z*52);
   if(kind==GLAZED){
     float seam=min(abs(fract(u*5+.5f)-.5f),abs(fract(5*p.y+.5f)-.5f));
     g.ink.color+=V(.167f,.174f,.126f)*ease(.069f,.013f,seam);
   }
   V c=paint(g,r);
   if(kind==SKINNY){
    c+=g.ink.color*(.141f+.13f*sat(n.y));
    c+=V(.167f,.093f,.046f)*p16(sat(dot(n,unit(V(.638f,1,.826f)))));
   }
   if(kind==LATHER||kind==SPLASH){
     float t=sat(dot(n,unit(V(.493f,.762f,.419f))));
     c=mix(kind==LATHER?rgb(0x75bdbd):rgb(0x0488ad),V(1.071f,1.321f,1.341f),sat(.16f+.813f*t));
     c+=V(.141f,.271f,.314f)*sq(1-g.nv);
     if(kind==SPLASH&&hall){
       float us=.5f*g.x,vs=.5f*g.y;
       float shift=hall->w*.032f;
       V through=hall->film.bilerp(us+n.x*shift,vs+n.z*shift);
       V ref=reflect(g.ray,n);
       float whitecore=bell((ref.y-.519f)*8.35f)+.776f*bell((ref.x+.418f)*14.8f);
       float gloss=sq(1-g.nv);
       c=mix(through*V(.749f,.937f,.967f)+V(.019f,.125f,.179f),c,.191f+.267f*gloss);
       c+=V(.189f,.437f,.429f)*whitecore;
     }
   }
   if(kind==RUBBER||kind==CLOTHCAP)c+=V(.281f,.193f,.081f)*p8(sat(dot(n,unit(V(-.43f,.609f,1)))));
   if(kind==SWIM)c+=g.ink.color*.071f;
   if(kind==BRASSRAIL)c+=V(.21f,.146f,.026f);
   if(kind==WHITE)c+=V(.221f,.208f,.185f);
   return fog(c,g.d);
 }
};
Frame render(int w,int h,float f){
 Moment m(f);Shape dry,liquid,spray;
 hall(dry,m);board(dry,m);spectators(dry,m);diver(dry,m);splash(spray,m);pool(liquid,m);
 float wide=ease(3,56,f),side=ease(32,91,f),jump=ease(79,105,f),dip=ease(103,124,f),end=ease(124,146,f);
 V eye={1.171f+.918f*wide-2.984f*side+.693f*jump+1.471f*dip,
   3.683f+2.318f*wide+.679f*side-1.227f*jump-1.211f*dip-.478f*end,
   4.722f+1.281f*wide-.438f*side-.212f*jump-.316f*dip-.537f*end};
 V aim={-1.074f+.877f*wide+.398f*side+.091f*jump+.116f*dip,
  1.556f-.706f*wide-.184f*side+.94f*jump-1.051f*dip-.315f*end+.344f*arch(f,82,111)+.114f*arch(f,12,85),.053f+.201f*wide};
 Camera cam;cam.look(eye,aim,58.69f-1.496f*wide+1.26f*side+.869f*jump-3.19f*dip-1.893f*end,.036f*arch(f,87,116));
 Sun key={unit(V(-.63f,1,.47f)),{0,.439f,0},11,1252,.006f};
 Spa day(m);Print out(w,h),sea(w,h);
 out.expose(dry,cam,key,day);
 day.hall=&out;
 key.resolution=0;
 sea.expose(liquid,cam,key,day);
 for(int i=0;i<w*h;i++)if(sea.depth[i]<out.depth[i]){
    out.film.pix[i]=sea.film.pix[i];out.depth[i]=sea.depth[i];
 }
 if(!spray.tris.empty()){
   Print splashFrame(w,h);
   splashFrame.expose(spray,cam,key,day);
   for(int i=0;i<w*h;i++)if(splashFrame.depth[i]<out.depth[i]){
     out.film.pix[i]=splashFrame.film.pix[i];out.depth[i]=splashFrame.depth[i];
   }
 }
 out.soften(dist(eye,aim)-.197f,10.961f,1.849f,9);
 return out.finish(.371f,.194f,.009f,1.011f);
}
}
