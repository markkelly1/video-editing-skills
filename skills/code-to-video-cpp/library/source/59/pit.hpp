#pragma once
#include "cast.hpp"
namespace pit{
using namespace cast;
constexpr V ink=rgb(0x101026),foam=rgb(0x323243),chalk=rgb(0xf2efe9),rose=rgb(0xfb315f),jade=rgb(0x00a7a7),ochre=rgb(0xe58723),skin=rgb(0xe19b6a);
inline float rise(float t){return S(.617f,.829f,t);}
inline float squeeze(float t){return window(.622f,.724f,.845f,.922f,t)+.59f*S(.938f,.988f,t);}
inline V centre(float t){
 return {-351+29*sn(9*t),-317+577*rise(t)+32*sn(40*t)*g(t,.846f,.109f),35+18*cs(t*12)};
}
inline Frame bodyAt(float t){
 float x=712-701*S(-.156f,.45f,t);
 float y=1466-9226*sq(t);
 if(t>.36f){
   float u=lin(.36f,.552f,t);y=270-737*(1.73f*u-.46f*u*u-.27f*u*u*u)+188*S(.681f,.846f,t);
  }
 float twist=.153f+.446f*S(.164,.386,t);
 Frame basis{{x,y,38},-Z,-X,Y};
 return basis.child(pose({},twist*(1-S(.326f,.576f,t)),-.84f+.909f*S(.026f,.38f,t)+.27f*S(.413f,.617f,t),.141f*sn(12*t)));
}

#include "grip.hpp"
#include "arms.hpp"
inline void block(Film&s,Frame axis,V size,V c,float press,int id,bool prize=false,bool far=false){
 Local position(s,axis);
 int res=prize?53:far?4:6;
 for(int j=0;j<3;j++)for(float side:{-1.f,1.f}){
  V ax=j==0?X:j==1?Y:Z,up=j==0?Y:j==1?Z:X,across=j==0?Z:j==1?X:Y;
  s.grid(res,res,WAX,[&](float u,float v){
   auto edge=[](float t){return .5f+.5f*sn((t-.5f)*pi);};
   float x=2*edge(u)-1,y=2*edge(v)-1;
   V p=ax*side+up*x+across*y;
   float bevel=s.control?.037f:.176f;
   auto core=[&](float x){return clamp(x,bevel-1,1-bevel);};
   V m(core(p.x),core(p.y),core(p.z));
   V b=(m+unit(p-m)*bevel)*size;
   if(prize){
    b=Grip{s.t,s.control}.mould(b);
   }else{
    b.x+=press*6*cs(2.9f*p.y)*p.x;
    b.z+=press*6*cs(3*p.y)*p.z;
    b.y-=press*11*sn(p.x*2+.6f*id)*cs(2*p.z);
   }
   float dip=prize?g(abs(p.x),1,.14f)*g(p.y,-.11f,.78f)*g(p.z,.11f,.74f):0;
   float powder=0;
   if(prize&&p.z>.72f){
    float d=p.x<0?-1:1;Grip grip{s.t,s.control};
    float trace=grip.high(d)/108;
    powder=.16f*g(abs(p.x),.87f,.27f)*g(p.y,trace,.53f);
    for(int k=0;k<4;k++){
     float centre=grip.digitY(d,k)/108+.104f*(1-abs(p.x));
     powder+=.73f*g(abs(p.x),.76f+.06f*sn(k),.26f)*g(p.y,centre-.066f,.059f);
    }
   }
   V colour=mix(c,chalk,dip*.33f+powder)*(.84f+.16f*S(-1,.22,p.y));
   return Point(b,colour,(dot(b,up)+id*239),(dot(b,across)+id*193));
  });
 }
}
struct Cube{
 V rest,p,vel,spin;
 float pressure=0;
 int id=0;
};
struct Pit{
 static constexpr int Nx=24,Nz=16;
 std::array<Cube,Nx*Nz> balls;
 bool hard;
 Pit(Film&s):hard(s.control){
  for(int j=0;j<Nz;j++)for(int i=0;i<Nx;i++){
   int id=j*Nx+i;
   V p((i-Nx*.5f+.5f)*206+19*randpm(id,1),-43+61*randpm(id,3),(j-Nz*.5f+.5f)*211+17*randpm(id,2));
   balls[id]={p,p,{},V(.34f*randpm(id),1.21f*randpm(id,4),.27f*randpm(id,5)),0,id};
  }
  int count=int((s.t-.263f)*315);
  for(int time=0;time<count;time++)advance(.263f+(time+1)/315.f);
 }
 void advance(float t){
  constexpr float dt=1/315.f;
  Frame body=bodyAt(t);V token=centre(t);
  for(auto &b:balls){
   V g=b.p-b.rest;
   float dist=sqrt(sq((b.rest.x-34)/941.f)+sq(b.rest.z/412.f));
   float wave=t-.388f-dist*.046f;
   float load=(hard?.12f:.983f)*gated(wave,dist);
   V displacement((b.rest.x/920.f),0,b.rest.z/381.f);
   float kick=gForce(wave,.012f,.036f);
   float scatter=gForce(dist,.79f,.465f);
   V impulse=unit(displacement)*(.52f+.91f*scatter)+Y*(1.22f+.72f*randpm(b.id,7))*scatter;
   // Local foam springs absorb the falling back, then return the stored compression.
   float pressure=load*expf(-dist*dist);
   V goal=b.rest-Y*((hard?104:386)*pressure);
   if(t>.555f){
    V d=b.p-token;d.y=0;float distance=len(d);
    goal+=unit(d)*pos((hard?342:267)-distance)*S(.629f,.781f,t)*.99f;
    pressure+=S(.541,.684,t)*gForce(distance,134,141)*.45f;
   }
   b.pressure=hard?0:mix(b.pressure,sat(pressure*1.29f),.206f);
   float amplitude=hard?127746.f:61952.f;
   V force=(goal-b.p)*321-b.vel*V(20,14,20)+impulse*(kick*amplitude);
   if(dist>2.31f)force=(b.rest-b.p)*314-b.vel*22;
   b.vel+=force*dt;
   b.p+=b.vel*dt;
   b.spin+=V(b.vel.z,b.vel.y,b.vel.x)*(.00161f*dt);
  }
  for(int repeat=0;repeat<2;repeat++)for(int j=1;j<Nz-1;j++)for(int i=1;i<Nx-1;i++){
   int k=j*Nx+i;auto &a=balls[k];
   for(int l:{k+1,k+Nx,k+Nx+1,k+Nx-1}){
    auto &b=balls[l];V d=b.p-a.p;
    float sep=hard?216:199-26*(a.pressure+b.pressure);
    float length=len(d);if(length>=sep)continue;
    V push=d*((sep-length)*(hard?.479f:.176f)/max(length,1.f));
    a.p-=push;b.p+=push;
    if(!hard){a.pressure=sat(a.pressure+.005f*(sep-length));b.pressure=sat(b.pressure+.005f*(sep-length));}
   }
  }
 }
 static float gForce(float x,float c,float w){return bell((x-c)/w);}
 static float gated(float t,float d){return window(-.045,.017,.076,.249,t);}
 void draw(Film&s);
};
#include "schedule.hpp"
inline void Pit::draw(Film&s){
  s.box({0,-414,0},{6000,270,4200},ink,MATTE);
  auto &movie=motion(hard);int frame=int(s.t*143+.5f);
  auto pad=[&](Frame f,V size,V c,float q,int id,bool far,V rest){
    f.p+=movie.offset(frame,id);
    block(s,f,size,c,q,id,false,far);
  };
  for(auto b:balls){
   V v=s.cam.screen(b.p);
   if(v.x< -319||v.y< -324||v.x>s.W+329||v.y>s.H+329)continue;
   V dye=foam*(.69f+.41f*noise(b.id,6));
   if(noise(b.id,8)<.014f)dye=jade*.54f;
   bool far=abs(b.p.x)>1380||abs(b.p.z)>1030;
   float q=b.pressure;
   V size=V(103+9*q,105-52*q,101+11*q)*(.96f+.07f*noise(b.id,7));
   Frame axis=pose(b.p,b.spin.y,b.spin.x,b.spin.z);
   pad(axis,size,dye,q,b.id,far,b.rest);
   if(!far){
    V below=b.rest+V(96,-202,81);
    pad(pose(below,b.id*.74f,b.spin.x,b.spin.z),{109,101,111},dye*.63f,.1f,b.id+913,true,below);
   }
  }
 }
inline void diver(Film&s,float t){
 Frame torso=bodyAt(t);float tuck=window(-.07f,.119f,.209f,.448f,t),splay=S(.16,.407,t);
 {
  Local body(s,torso);
  s.lathe({},{{99,-117,88},{169,-74,114},{163,37,115},{121,161,92},{139,266,104},{161,334,122},{151,392,83},{62,436,61}},jade,SILK,48,2,14);
  s.lathe({},{{23,-146,16},{149,-116,103},{192,-36,121},{177,58,126},{155,91,114}},ink,CLOTH,34);
  for(int i=0;i<3;i++)s.lathe({},{{155-i*5.f,86+i*12.f,114-i*4.f},{152-i*5.f,95+i*12.f,112-i*4.f}},i==1?rose:chalk,SILK,35);
  for(float d:{-1.f,1.f}){
   for(int i=0;i<5;i++)s.thread([&](float u){return bez(V(d*154,378-i*14.f,33),V(63*d,359-i*27.f,145),V(-d*73,191-i*12.f,92),u);},i==2?11.f:3.f,i==2?rose:chalk,SILK,25,6);
   V hip(d*86,-41,0); s.egg(hip,{93,106,103},ink,CLOTH,19,10);
   V knee=hip+unit(V(.08f*d+.126f*d*splay,-1+.76f*tuck,.35f+1.18f*tuck+.26f*d))*397;
   V ankle=knee+unit(V(d*.071f,-1,-.27f-1.61f*tuck+.26f*d))*381;
   legs(s,hip,knee,ankle,ink,82,CLOTH,16);
   V shin=unit(knee-ankle);
   s.pipe(ankle,ankle+shin*95,45,49,jade,CLOTH,18);
   s.pipe(ankle+shin*26,ankle+shin*44,47,47,rose,SILK,17);
   V toe=unit(-shin+Z*.63f);
   s.egg(ankle+toe*51,{41,108,42},chalk*.9f,CLOTH,18,11,axis({},toe));
  }
  float emerge=S(.718f,.832f,t),laugh=.5f+.5f*sn(t*69);
  Player woman{s,pose({0,548,26},-.81f+emerge*(.25f+.048f*sn(t*26)),-.128f+.104f*emerge,-.15f-.127f*emerge),{0,397,0},mix(V(-428,780,743),V(-77,362,601),emerge)};
  woman.skin=skin;woman.frown=.37f;woman.age=.12f;woman.bridge=.87f;woman.makeup=.29f;
  woman.smile=.82f+emerge*.16f;
  woman.laugh=mix(.74f,.18f+.77f*laugh,emerge);
  woman.blink=S(.287,.364,t)*(1-emerge)+emerge*(.12f+.68f*window(.873,.902,.912,.946,t));
  woman.light=true;
  woman.neck();Local head(s,woman.skull);woman.head();
  s.egg({0,32,-37},{86,111,71},ink,HAIR);
  s.egg({0,101,-92},{62,59,57},ink,HAIR);
  s.lathe({0,73,-68},{{57,-9},{58,7}},rose,SILK);
  for(int i=0;i<8;i++)s.egg({61*sn(i*.785f),65.f+7*sn(i),43*cs(i*.785f)},{26,32,34},ink,HAIR,14,8);
 }
 float grip=S(.471f,.601f,t);
 V prize=centre(t);
 Grip sculpt{t,s.control};Frame token=pose(prize,0,.093f*sn(11*t),-.17f+.12f*sn(18*t));
 float amount=s.control?0:squeeze(t);
 
 if(grip>.01f)block(s,token,{109,108,110},foam*1.14f,amount,713,true);
 for(float d:{-1.f,1.f}){
  Arm limb(t,d,s.control);
  V shoulder=limb.shoulder,wrist=limb.wrist,dir=limb.dir;
  V elbow=sleeve(s,shoulder,wrist,limb.pole,jade,51,SILK,true,284,248,65);
  V e=unit(wrist-elbow);
  s.pipe(wrist-83*e,wrist-9*e,37,36,rose,CLOTH,22);
  s.pipe(wrist-54*e,wrist-37*e,38,37,chalk,CLOTH,22);
  if(grip>.993f){
   s.egg(wrist,{28,22,29},mix(skin,chalk,.6f),FACE,19,13);
   Local local(s,token);sculpt.hand(s,d);
  }else hand(s,wrist,dir,unit(-d*X+Z*.11f),-d,mix(skin,chalk,.746f),.18f+.19f*amount);
 }
 // Powder shakes free of the wrists as their upward motion checks.
 for(int i=0;i<1138;i++){
   float born=.702f+.159f*noise(i);float age=t-born;if(age<0)continue;
   float d=i%2?1:-1;
   V p=centre(born)+V(125*d,62*randpm(i,3),59*randpm(i,5));
   p+=V(d*840*noise(i,2),1237*noise(i,14)-6401*age,661*randpm(i,11))*age;
   float r=.43f+.85f*noise(i,4);
   s.egg(p,{r,r,r},chalk,DUST,4,3);
 }
}
inline void room(Film&s){
 for(float d:{-1.f,1.f}){
  s.box({0,48,d*1772},{5851,274,294},rose*.72f,CLOTH);
  s.box({d*2601,48,0},{252,274,3466},jade*.72f,CLOTH);
  for(int i=-7;i<=7;i++)s.box({363.f*i,92,d*1914},{153,41,71},chalk,MATTE);
 }
 for(float d:{-1.f,1.f}){
  for(int j=0;j<2;j++){
    V p(1544*d+411*j,1403,-1661);
    s.pipe(p+Y*159,p+Y*2390,14,14,ink,CLOTH);
    s.thread([&](float u){return p+V(131*cs(tau*u),131*sn(tau*u),31*cs(tau*u));},18.f,ochre,WAX,34,8);
  }
 }
 s.box({0,2110,-3804},{10872,5582,112},ink,WALL);
 for(int k=-8;k<=8;k++){
  float x=k*451;
  s.pipe({x,-114,-2682},{x,3902,-2682},42,42,foam,STEEL,8);
  s.box({x,1781,-3161},{332,4176,72},k%3?jade*.62f:rose*.6f,ARCH);
  for(int j=0;j<4;j++)s.box({x,2610-j*672.f,-3107},{306,46,46},chalk*1.28f,LAMP);
 }
}
inline V grade(Film&s,Surface a){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP||m==DUST)return c;
 V l=unit(s.light.f.p-p),left=unit(V(-.81f,.41f,.75f)),warm=unit(V(.83f,.32f,.41f));
 float nd=pos(dot(n,l)),k=s.pcf(p,6,1.12f),f=1-dot(v,n);
 float a1=pos(dot(n,left)),a2=pos(dot(n,warm));
 V col=c*(V(.23f,.25f,.39f)+V(.54f,.93f,1.22f)*(nd*k)+V(.94f,.441f,.274f)*a2+V(.42f,.49f,.61f)*a1);
 if(m==WAX){
  float grain=fBm2(u*.63f,w*.63f),pore=randpm(int(floorf(u*.79f)),int(floorf(w*.79f)));
  col*=.99f+.164f*grain+.105f*pore;
  col+=V(34,71,81)*(sq(f)*(.23f+.77f*k)+.28f*nd*k)*(1+.29f*grain);
 }else{
  float shine=shiny(dot(n,unit(l+v)));
  col+=V(73,149,167)*(.74f*sq(f)+.69f*shine)+V(87,36,24)*shiny(dot(n,unit(warm+v)));
  if(m==FACE||m==CREAM){col=col*.875f+V(11,5,4);col.x=min(col.x,249.f);}
  if(m==SILK)col+=V(23,82,83)*shiny(dot(n,unit(left+v)));
  if(m!=WALL)col*=1-.624f*S(8,-263,p.y);
 }
 return col;
}
inline void act(Film&s){
 float t=s.t,fall=S(.033f,.476f,t),zoom=S(.533f,.974f,t);
 V follow=bodyAt(t).p;
 V target(mix(follow.x-53,-325.f,zoom),mix(1468.f,74.f,fall)+204*zoom,16);
 V eye=target+V(606-329*fall-223*zoom,736+1269*fall-1514*zoom,3163-754*fall-1617*zoom);
 s.cam=View(s.W,s.H,eye,target,.976f,V(.118f-.18f*fall,1,0));
 s.shadows(1496,{-1151,2176,-2253},target,1.14f+.56f*zoom);
 room(s);Pit pile(s);pile.draw(s);diver(s,t);
 s.expose([&](Surface a,int,int){return grade(s,a);});
 s.contact(94,.89f);
 s.lens([&](int x,int y,float q){return (4.8f+4*zoom)*(1-q*(len(eye-target)-74));},17,17);
 s.flare(.079f,8);
 for(int y=0,i=0;y<s.h;y++)for(int x=0;x<s.w;x++,i++){
   float f=.99f-.66f*(sq(x/float(s.w)-.5f)+sq(y/float(s.h)-.5f));
   s.color[i]=s.color[i]*(f*1.135f)-grey(7-2.1f*randpm(i,int(t*143)));
 }
}
}
