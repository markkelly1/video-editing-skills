#pragma once
namespace bellhop{
enum{FELT=107,JACKET,ONYX,PORCELAIN,TEETH,TILE,RECEPTION,BOX0=120};
const Ink navy(0x171632,JACKET),red(0xc5192c,JACKET),glove(0xffedc4,PORCELAIN),faceInk(0xd97c45,SKIN),hair(0x301422,ONYX),braid(0xffb830,GILT),wood(0x3e1224,WOOD);
unsigned uniforms[]={0x283e86,0x079085,0xe6242c};
struct Deco:Light{
 Deco(){
  ambient=.758f;skyfill={.46f,.429f,.569f};bounce={.47f,.192f,.152f};key={1.03f,.896f,.619f};rim={.67f,.428f,.16f};
  horizon=rgb(0xffc552);zenith=rgb(0x5a1436);mist0=5;mist1=16;haze=.39f;atmos=rgb(0x431833);
 }
 V surface(Pixel a,const Raster&r)const{
  V c=paint(a,r),n=a.n,p=a.p;
  if(a.ink.mat==TILE){
   float u=p.x+p.z,v=p.x-p.z;
   int i=floorf(u),j=floorf(v);
   float seam=min(abs(fract(u)-.5f),abs(fract(v)-.5f));
   V col=(i+j)%2?rgb(0xffcb91):rgb(0x211933);
   col*=.89f+.08f*noise(8*u,7*v)+.064f*sinf(48*p.x+2*noise(7*v,8*u));
   if(seam<.012f)col=mix(col,rgb(0xffbf67),.35f);
   c=col*(.48f+.33f*a.l)*(1-.86f*a.ao);
   c+=V(.47f,.31f,.083f)*sq(1-a.nv);
  }
  if(a.ink.mat==JACKET||a.ink.mat==FELT){
    c+=a.ink.color*(.21f*sat(a.nv)+.067f*noise(183*p.x+61*p.y,p.y*97-p.z*112));
    c+=V(.21f,.125f,.11f)*p4(1-a.nv);
  }
  if(a.ink.mat==SKIN){
    c+=V(.15f,.053f,.026f)*sq(sat(n.z));
    c+=V(.023f,.029f,.064f)*sat(1-n.z);
  }
  if(a.ink.mat==PORCELAIN)c+=V(.087f,.104f,.138f)*a.nv;
  if(a.ink.mat==ONYX)c*=.61f;
  return fog(c,a.d);
 }
};
void pillbox(Shape&s,Basis b,int color,bool small=false){
 Ink wool(uniforms[color],FELT);
 s.turn(b,{{-.014f,.296f,.259f},{.014f,.326f,.293f},{.066f,.312f,.282f},{.175f,.291f,.267f},{.196f,.272f,.235f},{.202f,.004f,.004f}},wool,small?24:34);
 for(float y:{.019f,.163f})s.torus(b.at(0,y,0),b.x,b.z*.899f,y<.03f?.321f:.294f,y<.03f?.022f:.013f,braid,27,5);
 s.tube(b.at(0,.089f,.26f),b.at(0,.089f,.298f),.051f,.048f,braid,12);
 s.ball(b.at(0,.089f,.301f),.023f,{ivory,LUME},7,4);
 for(int k:{-1,1})s.wire(b.at(0,.088f,.286f),b.at(.168f*k,.022f,.331f),b.at(.28f*k,.121f,.116f),.012f,braid,8,5);
}
void portrait(Shape&s,Basis b,float f,float gazeX,float gazeY,float surprise,float squint,bool small){
 // Nose, bridge and cheeks share the turning skull. The brim sits on the flat crown.
 int m=small?17:28;
 s.turn(b,{{-.329f,.054f,.071f},{-.321f,.15f,.181f},{-.271f,.234f,.234f},{-.164f,.291f,.28f},
   {-.062f,.328f,.302f},{.071f,.316f,.289f},{.218f,.292f,.263f},{.279f,.226f,.218f},{.298f,.001f}},faceInk,m,.89f);
 s.oval(b,{0,.121f,-.078f},{.333f,.222f,.286f},hair,m,10);
 s.oval(b,{0,-.183f,.251f},{.091f,.013f+.058f*surprise,.028f},0x39111b,15,9);
 for(int k:{-1,1}){
  s.oval(b,{k*.309f,-.021f,-.03f},{.087f,.124f,.071f},faceInk,13,10);
  s.oval(b,{k*.346f,-.018f,.016f},{.039f,.071f,.031f},Ink(0xa33021,SKIN),11,7);
  s.oval(b,{k*.283f,.111f,.072f},{.047f,.136f,.114f},hair,13,8);
  s.oval(b,{k*.189f,-.069f,.229f},{.104f,.08f,.062f},Ink(0xd86437,SKIN),13,8);
  float height=(.089f+.027f*surprise)*squint;
  Basis e=b.shift({k*.128f,.049f,.269f}).yaw(k*.212f);
  s.oval(e,O,{.107f,.121f,.042f},Ink(0xa54232,SKIN),m,10);
  s.oval(e,{0,.003f,.03f},{.1f,height,.057f},glove,m,11);
  V pp=e.at(gazeX*.043f,.004f+gazeY*height*.42f,.078f);
  s.oval(pp,e.x*.051f,e.y*.061f*squint,e.z*.026f,{0x61310e,PLAIN},m,8);
  s.oval(pp+e.z*.013f,e.x*.039f,e.y*.048f*squint,e.z*.021f,hair,m,8);
  s.ball(pp+e.z*.031f+e.y*(.024f*squint)-e.x*.014f,.014f*squint,{V(2,1.82f,1.34f),LUME},8,5);
  float lift=.141f+.034f*surprise+.015f*k*gazeX;
  s.sweep([&](float t){return bz(e.at(-.103f*k,lift,.029f),e.at(.026f*k,lift+.079f,.074f),e.at(.123f*k,lift-.017f,.005f),t);},
           [](float t){return .009f+.023f*sinf(pi*t);},hair,9,6);
  s.sweep([&](float t){return bz(b.at(.014f*k,-.094f,.345f),b.at(.093f*k,-.109f,.376f),b.at(.207f*k,-.205f,.337f),b.at(.263f*k,-.091f+.026f*sinf(f*.33f),.287f),t);},
           [](float t){return .007f+.061f*(1-t)+.009f*sinf(pi*t);},hair,12,8);
  if(!small)for(int j=0;j<4;j++){
    float g=.008f*j;
    s.wire(b.at(k*.051f,-.062f-g,.392f),b.at(k*.137f,-.134f-g,.414f),b.at(k*.221f,-.136f,.341f),.003f,Ink(0x70322b),7,4);
  }
 }
 s.oval(b,{0,-.002f,.303f},{.051f,.129f,.067f},faceInk,13,9);
 s.oval(b,{0,-.057f,.361f},{.093f,.078f,.093f},{0xd65a39,SKIN},m,13);
}
void hand(Shape&s,Basis b,bool palm,int sign=1){
 s.oval(b,O,{.102f,.061f,.128f},glove,15,10);
 for(int j=0;j<4;j++){
   float h=(j-1.5f)*.046f;
   float len=.113f+.028f*sinf(pi*(j+.4f)/4);
   V p=b.at(h,0,.048f),q=b.at(h*1.24f,palm?.018f:.071f,len+.082f);
   s.sweep([&](float u){return bz(p,b.at(h*1.1f,-.024f,.17f),q,u);},[](float u){return .03f-.003f*u;},glove,6,6);
   s.ball(q,.027f,glove,7,5);
 }
 s.wire(b.at(.051f*sign,0,-.016f),b.at(.16f*sign,.027f,.021f),b.at(.139f*sign,.056f,.117f),.037f,glove,7,6);
 s.ball(b.at(.139f*sign,.056f,.117f),.034f,glove,8,5);
}
void sleeve(Shape&s,V shoulder,V elbow,V wrist,Ink cloth){
 s.loft({{shoulder+Y*.067f,.092f,.071f},{shoulder,.139f,.14f},{mix(shoulder,elbow,.54f),.131f,.123f},
  {mix(shoulder,elbow,.84f),.095f,.106f},{mix(shoulder,elbow,.896f),.119f,.134f},{elbow,.109f,.121f},
  {mix(elbow,wrist,.163f),.119f,.126f},{mix(elbow,wrist,.29f),.095f,.105f},
  {mix(elbow,wrist,.49f),.109f,.114f},{wrist,.087f,.092f}},Z,cloth,17,3,.92f);
 Basis cuff=on(mix(elbow,wrist,.88f),wrist-elbow,Y);
 s.turn(cuff,{{-.063f,.102f},{.042f,.107f}},navy,14);
 for(float y:{-.046f,.013f})s.torus(cuff.at(0,y,0),cuff.x,cuff.z,.107f,.014f,braid,16,5);
}
void jacket(Shape&s,Basis b,int color){
 Ink cloth(uniforms[color],JACKET);
 s.turn(b,{{-.04f,.263f,.178f},{0,.334f,.231f},{.325f,.307f,.211f},{.604f,.382f,.236f},{.719f,.372f,.196f},{.815f,.121f,.137f}},cloth,27,.847f);
 s.turn(b,{{.722f,.192f,.186f},{.828f,.169f,.168f},{.841f,.117f,.114f}},navy,21);
 s.torus(b.at(0,.822f,0),b.x,b.z,.169f,.019f,braid,19,6);
 for(int k:{-1,1}){
  s.oval(b,{k*.329f,.704f,0},{.163f,.056f,.134f},braid,14,8);
  for(int j=0;j<6;j++){
   V p=b.at(k*(.329f+.142f*cosf(j*pi/5)),.667f,.103f*sinf(j*pi/5));
   s.rod(p,p-b.y*.099f,.014f,braid,5);
  }
  for(int j=0;j<4;j++)s.ball(b.at(k*.102f,.166f+j*.135f,.217f),.031f,braid,10,7);
 }
 for(int j=0;j<4;j++){
  float y=.167f+j*.135f;
  s.wire(b.at(-.123f,y,.22f),b.at(0,y-.079f,.276f),b.at(.123f,y,.22f),.013f,braid,9,5);
 }
 s.torus(b.at(0,.053f,0),b.x,b.z*.711f,.331f,.018f,braid,25,5);
}
float moving(float f){return min(f,102.f)+13*ease(102,137,f);}
struct State{
 float frame,walk,sag,lilt;
 V stand,tray;
 Basis boxes;
 State(float f){
  frame=f;walk=moving(f);sag=pulse(94,110,116,134,f);
  lilt=sin(walk*pi/14)*ease(122,84,f);
  stand={-.869f+.044f*lilt,.758f+.041f*lilt*lilt-.179f*sag,-1.37f+walk*.029f};
  tray=stand+V(1.385f+.039f*lilt,.233f-.023f*lilt,.122f);
  boxes=Basis{tray}.roll(.025f*lilt-.036f*sag);
 }
};
float radius(int j){return .812f-.072f*j;}
constexpr float height=.692f;
void porter(Shape&s,State a){
 float f=a.frame;
 Basis b=Basis{a.stand}.roll(-.089f-.052f*a.sag);
 jacket(s,b,2);
 float see=ease(119,135,f);
 float turn=ease(4,28,f)-1.37f*see,concern=pulse(24,37,51,62,f)+pulse(78,97,139,156,f);
 float lookY=.67f-1.44f*ease(38,95,f)+.71f*see;
 Basis h=b.shift({0,1.102f,.012f}).yaw(.52f*turn).roll(.197f*lookY+.093f*a.sag).pitch(-lookY*.214f);
 float blink=1-.95f*max(bell((f-8)*.65f),bell((f-101)*.67f));
 portrait(s,h,f,.84f*turn,lookY,concern,blink,false);pillbox(s,h.shift({.056f*see,.247f,0}).roll(-.31f*see),2);
 for(int k:{-1,1}){
   float cycle=(a.walk+14*(k==1))/28.f;
   float t=fract(cycle);
   float z=(floorf(cycle)-(k==1?.5f:0)+.254f+ease(.5f,1,t))*.812f-1.37f;
   V foot{a.stand.x+k*.177f,.091f+.137f*sin(pi*step(.5f,1,t)),z};
   V hip=b.at(k*.167f,0,0),knee=joint(hip,foot,Z,.384f,.391f);
   s.loft({{hip,.149f,.15f},{mix(hip,knee,.67f),.138f,.128f},{knee,.117f,.12f},{mix(knee,foot,.59f),.118f,.097f},{foot,.116f,.093f}},X,navy,16,4);
   s.oval(foot+Z*.067f,X*.134f,Y*.099f,Z*.234f,0x1a1420,19,11);
   s.oval(foot+Z*.071f-Y*.061f,X*.143f,Y*.037f,Z*.242f,0x100e1c,17,7);
   V shoulder=b.at(k*.333f,.62f,.012f);
   V wrist=k>0?a.tray+V(-.478f,-.136f,.481f):b.at(-.622f,-.101f,.06f-.251f*a.lilt);
   V elbow=joint(shoulder,wrist,k>0?-Y+Z*.21f:-X*.71f-Z,.466f,.481f);
   sleeve(s,shoulder,elbow,wrist,red);
   if(k>0){
     hand(s,Basis{wrist+X*.085f}.yaw(pi*.5f),true);
     s.sweep([&](float u){return bz(wrist-X*.048f,wrist+V(-.296f,.079f,.16f),a.tray+V(-.563f,.018f,.642f),u);},
       [](float u){return .048f-.016f*u;},glove,10,7);
     s.ball(a.tray+V(-.563f,.018f,.642f),.039f,glove);
   }
   else hand(s,Basis{wrist-Y*.081f}.pitch(pi*.5f),false);
 }
 Basis hbox=a.boxes;
 s.turn(hbox,{{-.062f,.734f},{-.025f,.867f},{.033f,.89f},{.046f,.005f}},gold,62);
 for(int j=0;j<3;j++){
  float y=j*height+.046f,r=radius(j);
  V p=hbox.at(0,y,0);
  s.tube(p,p+hbox.y*height,r,r,Ink(0xa99077,BOX0+j),96);
  for(float v:{.021f,height-.041f}){
   s.torus(p+hbox.y*v,hbox.x,hbox.z,r,.023f,braid,78,7);
  }
  s.tube(p+hbox.y*(height-.068f),p+hbox.y*(height-.008f),r+.006f,r+.007f,Ink(uniforms[j],FELT),72);
  for(float k:{-1.f,1.f}){
    V h=hbox.at(k*r,y+.339f,0);
    s.oval(h,hbox.x*.049f,hbox.y*.071f,hbox.z*.097f,braid,14,8);
    s.torus(h+hbox.x*(k*.033f)-hbox.y*.07f,hbox.y,hbox.z,.089f,.016f,gold,14,6);
  }
 }
}
void lobby(Shape&s,float f,bool reflected){
 s.box({0,-.076f,-1},{23,.147f,22},{ivory,TILE});
 for(int k=-4;k<=4;k++){
  Basis b{{k*2.66f,0,-4.366f+(reflected?1.72f:0)}};
  s.box(b,{0,2.67f,0},{2.67f,5.38f,.24f},wood);
  s.slab(b,{0,1.77f,.088f},{2.08f,3.5f,.16f},.052f,navy);
  for(int j=-4;j<=4;j++){
    float x=j*.21f;
    s.box(b,{x,1.68f,.216f},{.032f,3.34f,.033f},braid);
    for(int sign:{-1,1})s.beam(b.at(x,.91f,.237f),b.at(x+sign*.185f,1.66f,.237f),.022f,.024f,braid);
  }
  s.box(b,{0,.47f,.239f},{1.96f,.91f,.069f},wood);
  for(float y:{.11f,.191f,.917f,3.27f,3.383f,3.593f})s.box(b,{0,y,.274f},{2.58f,.053f,.079f},braid);
  for(int k:{-1,1}){
    s.box(b,{1.119f*k,2.73f,.26f},{.23f,5.58f,.21f},navy);
    s.box(b,{1.119f*k,2.73f,.38f},{.075f,5.58f,.11f},gold);
  }
  s.tube(b.at(0,2.49f,.265f),b.at(0,2.49f,.331f),.456f,.434f,gold,34);
  s.arc(b.at(0,2.49f,.339f),X,Y,0,.373f,0,tau,{V(1.44f,.832f,.33f),LUME},36);
  s.rod(b.at(0,2.49f,.366f),b.at(0,2.49f,.366f)+xy(1.826f-.008f*f)*.287f,.023f,navy);
 }
 for(int side:{-1,1})for(int n=0;n<7;n++){
   V p{side*3.02f,0,n*1.61f-3.78f};
   s.tube(p,p+Y*4.5f,.214f,.214f,wood,18);
   for(float y:{.15f,.36f,2.61f,3.33f,3.63f})s.torus(p+Y*y,X,Z,.236f,.041f,gold,20,6);
   V lamp=p-X*(side*.36f)+Y*2.34f;
   s.turn({lamp},{{-.323f,.058f},{-.29f,.134f},{.29f,.137f},{.32f,.047f}},Ink(V(1.64f,.904f,.438f),LUME),8,1,false);
   for(int k:{-1,1})s.tube(lamp+Y*(k*.278f),lamp+Y*(k*.37f),.148f,.036f,gold,8);
   for(int k=0;k<8;k++)s.rod(lamp+xz(k*tau/8)*.137f-Y*.3f,lamp+xz(k*tau/8)*.137f+Y*.3f,.011f,braid,5);

 }
}
float hop(float f,float a,float b){return max(0.f,1-sq((2*f-a-b)/(b-a)));}
float headAt(int j,float f){
 if(control)return .458f;
 float y=.443f;
 if(j==1)y-=.104f*ease(34,48,f)+.117f*hop(f,41,49)-.104f*ease(65,81,f);
 if(j==0)y-=.146f*ease(82,103,f)+.194f*hop(f,94,110)-.037f*hop(f,110,124);
 return y;
}
float throwX(int j,float f){return (j==2?.489f:-.503f)*pulse(j==2?10:57,j==2?26:73,j==2?31:78,j==2?47:96,f);}
V capAt(int color,float f){
 float y0=headAt(0,f),y1=headAt(1,f),y2=headAt(2,f);
 if(color==0)return {0,y0+.251f,0};
 float x=throwX(1,f),y=mix(1.251f+y1,.251f+y0+.167f,ease(71,96,f))+.031f*hop(f,57,77)-.079f*hop(f,69,81);
 if(color==1)return {x,y,0};
 float x2=throwX(2,f);
 float yRed=mix(2.251f+y2,1.251f+y1+.167f,ease(25,45,f))+.057f*hop(f,10,31)-.073f*hop(f,21,34);
 return mix(V(x2,yRed,0),V(x,y+.167f,0),ease(46,58,f));
}
Frame world(int j,float f){
 // Each hat state is in one shared vertical coordinate. Consecutive
 // reflected lobbies sample adjacent unit intervals as the hat crosses.
 int w=384,h=202;
 Print p(w,h);Shape s;lobby(s,f,true);
 float y=headAt(j,f);
 float age=f-(j==2?13:j==1?57:97);
 float gaze=control?.11f:j==2?-ease(15,32,f):j==1?1-2*ease(46,67,f):1-ease(103,126,f);
 float reveal=ease(9,17,f);
 float interest=control?.062f:pulse(-7,2,23,36,age)*reveal;
 // A shared glance and blink precede the first disobedient gesture.
 float sharedTurn=ease(4,28,f);
 float roll=.043f*(1-reveal)+.025f*sin(f*pi/14)*(1-reveal);
 float swivel=-.52f*sharedTurn*(1-reveal);
 float blink=1-.95f*max(bell((f-8)*.65f),bell((age-7)*.61f));
 float gx=mix(-.84f*sharedTurn,control?.14f:(j==1?-.73f:.63f)*interest,reveal);
 gaze=mix(.67f,gaze,reveal);
 Basis b{{0,y,0}};
 b=b.roll((j==1?1:-1)*.083f*interest+roll).yaw(swivel).pitch(-.142f*(1-reveal));
 jacket(s,b.shift({0,-1.102f,0}),control?2:j);
 portrait(s,b,f,gx,gaze,interest,blink,true);
 for(int k:{-1,1}){
   float h=control?0:max(interest,j==0?pulse(92,105,115,141,f):0.f);
   V shoulder=b.at(.334f*k,-.437f,0);
   V handoff=b.at(k*(.414f+.052f*h),-.572f+.62f*h,.173f);
   int carrier=j==1?-1:1;
   if(!control&&k==carrier&&j>0){
     V cap=capAt(j,f)-Y*float(j);
     V target=cap+V(.159f*k,-.123f,.213f);
     handoff=mix(handoff,target,pulse(-7,1,17,26,age));
   }
   V wrist=handoff+V(.011f*k,-.116f,0);
   V elbow=joint(shoulder,wrist,V(k*.43f,-.6f,-.24f),.414f,.438f);
   sleeve(s,shoulder,elbow,wrist,Ink(uniforms[control?2:j],JACKET));
   hand(s,Basis{handoff}.roll(k*(.143f+.12f*h)).pitch(-pi*.46f),false,k);
 }
 if(control)pillbox(s,b.shift({0,.246f,0}),2,true);
 else for(int i=0;i<3;i++){
  V c=capAt(i,f)-Y*float(j);
  if(j==0)c.y-=.034f*i*ease(84,103,f);
  if(c.y<-.48f||c.y>1.33f)continue;
  Basis hat=Basis{c}.roll(c.x*(i==2&&f<46?-.4f:.36f)+roll).yaw(swivel).pitch(-.142f*(1-reveal));
  if(j==0)hat.y*=1-.27f*ease(84,103,f);
  pillbox(s,hat,i,true);
 }
 Camera cam;cam.look({0,.49f,5.6f},{0,.49f,0},24.42f);
 Sun sun={unit(V(-.57f,.98f,.735f)),{0,.58f,0},3.6f,432,.004f};
 Deco light;light.mist0=6.01f;light.mist1=8.61f;light.haze=.48f;
 p.expose(s,cam,sun,light,false);
 p.soften(5.6f,21,.39f,8);
 return std::move(p.film);
}
struct MirrorRoom:Deco{
 Basis stack;
 vector<Frame> archive;
 MirrorRoom(State a):stack(a.boxes){
   for(int k=0;k<(control?1:3);k++)archive.emplace_back(world(k,a.frame));
 }
 V surface(Pixel a,const Raster&r)const{
   if(a.ink.mat<BOX0)return Deco::surface(a,r);
   int j=a.ink.mat-BOX0;
   auto& picture=archive[control?0:j];
   float radius0=radius(j);
   V eye=stack.inv(r.cam.b.p)-Y*(.046f+height*(j+.5f));
   V dir=V(dot(a.ray,stack.x),dot(a.ray,stack.y),dot(a.ray,stack.z));
   // Intersect the true cylinder and trace the reflected direction to the lobby wall.
   V A=dir*V(1,0,1),B=eye*V(1,0,1);
   float qa=len2(A),qb=dot(A,B),qc=len2(B)-radius0*radius0;
   float t=(-qb-sqrtf(max(0.f,qb*qb-qa*qc)))/qa;
   V p=eye+dir*t,n=unit(p*V(1,0,1)),bounce=reflect(dir,n);
   V centre=unit(B),right=cross(Y,centre);
   float den=dot(centre,bounce);
   float raylength=(1.286f*radius0-dot(p,centre))/max(.12f,den);
   V hit=p+bounce*raylength;
   float x=dot(hit,right)/radius0+.246f*centre.x;
   float y=(p.y+(bounce.y+eye.y/len(eye))*.54f*raylength)/height;
   float sx=(.5f+.265f*x)*picture.w,sy=(.5f-.802f*y)*picture.h;
   V colour=picture.bilerp(sx,sy);
   float edge=ease(.11f,.66f,den);
   float u=dot(n,right);
   float highlight=.61f*bell((u+.649f)*24)+.44f*bell((u-.591f)*31)+.47f*bell((u-.89f)*17);
   float reflection=dot(bounce,X)+.173f*p.y+.061f*eye.z;
   highlight+=.086f*bell((reflection-.417f)*15)+.138f*bell((reflection+.81f)*27)+.047f*bell((reflection+.02f)*39);
   colour.z=picture.bilerp(sx+1.12f*u,sy).z;
   colour=mix(mix(rgb(0x523540),rgb(0xe7ba83),.5f+.5f*sin(u*27)),colour,edge);
   colour=colour*V(.91f,.936f,1.071f)+V(.039f,.052f,.071f);
   float ribbon=reflection-.15f*sin(1.13f*eye.z)-.46f;
   float sheen=.126f*bell(ribbon*4)+.072f*bell((ribbon-.228f)*51);
   return colour+V(.94f,1.077f,1.24f)*sheen+V(1.52f,.957f,.526f)*highlight+V(.31f,.246f,.213f)*p4(1-a.nv);
 }
};
Frame render(int w,int h,float f){
 State state(f);
 Shape s;lobby(s,f,false);porter(s,state);
 float approach=ease(2,48,f),finish=ease(58,121,f);
 V eye={-.911f+.314f*approach-.419f*finish,1.936f+.493f*approach-.91f*finish,state.stand.z+6.163f-2.19f*approach-.25f*finish};
 V aim={-.06f+.137f*approach+.059f*finish,1.514f+.618f*approach-.66f*finish-.139f*state.sag,state.stand.z+.23f};
 Camera cam;cam.look(eye,aim,61.6f+1.83f*approach,-.013f*state.lilt);
 Sun sun={unit(V(-.57f,.82f,.89f)),aim,8.1f,1152,.005f};
 Print out(w,h);MirrorRoom room(state);
 out.expose(s,cam,sun,room);
 out.soften(len(eye-aim)-.41f,15.6f,.77f,12.5f);
 return out.finish(.45f,.213f,.008f,1.082f);
}
}
