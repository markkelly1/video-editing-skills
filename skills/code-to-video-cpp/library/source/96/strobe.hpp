// Time-resolved workshop. Camera and subject share the source's path clock.
#pragma once
namespace strobe {
enum {IRON,BULB,MIRROR,COPPER,SKIN,TACK,METAL,HAIR,EYE,PUPIL,RUNNER};
Ink cream(0xffebc5,SKIN), mane(0x163a49,HAIR),gold(0xe4ad4e,METAL),teal(0x048793,TACK),leather(0xcb2433,TACK),hoof(0x1b2632,TACK);
Ink black(0x202136,IRON), brass(0xb16e42,COPPER);
void pony(Press &s,Basis b){
 auto P=[&](float x,float y,float z=0){return b.at(x,y,z);};
 auto oval=[&](V p,V radii,Ink m,float angle=0,int nu=32){
   Basis r=b.roll(angle);s.oval(b.at(p),r.x*radii.x,r.y*radii.y,b.z*radii.z,m,nu,nu*2/3);
 };
 auto line=[&](V a,V k,V l,V d,float r,float e,Ink ink){
  s.cord(b.at(a),b.at(k),b.at(l),b.at(d),r,e,ink,22,9,b.z);
 };
 // Rocking shoes are concentric arcs about the same centre as the body.
 for(int side:{-1,1}){
  V c=P(0,3.25,.34*side);
  s.ring(c,-b.y,b.x,3.09,3.25,-.568,.568,.125,leather,72);
  s.ring(c,-b.y,b.x,3.201,3.213,-.575,.575,.129,gold,72);
  s.ring(c,-b.y,b.x,3.09,3.126,-.575,.575,.129,gold,72);
  for(int i=-8;i<=8;i++){
    float a=i*.063f;
    V normal=b.x*sinf(a)-b.y*cosf(a);
    V center=c+normal*3.16f+b.z*.066f*side;
    s.oval(center,b.x*.024f,b.y*.024f,b.z*.014f,gold,12,7);
  }
  for(int k:{-1,1}){
    float a=k*.572f;
    V tip=c+(b.x*sinf(a)-b.y*cosf(a))*3.17f;
    s.oval(tip,b.x*.093f,b.y*.093f,b.z*.07f,gold,22,14);
    s.oval(tip+b.z*.055f*side,b.x*.055f,b.y*.055f,b.z*.029f,teal,18,10);
  }
 }
 for(float x:{-.94f,0.f,.92f})s.rod(P(x,.102f+x*x/6.3f,-.345f),P(x,.102f+x*x/6.3f,.345f),.044,gold,14);
 s.lathe(b,gold,{{.12,.074},{.167,.107},{.201,.097},{.221,.062},{.245,.050},{.295,.077},{.348,.052},{.514,.035},{.663,.042},{.74,.078},{.784,.063},{.815,.044},{.84,.075},{.946,.13},{1.16,.046}},32);
 // A single carved barrel with a tucked belly, a full shoulder and a dropped rump.
 s.patch(54,72,cream,[&](float a,float u){
   float x=cosf(u*pi)*1.035f,r=powf(max(.00001f,sinf(u*pi)),.66f);
   float ch=bell((x+.64f)*3.4f),hip=bell((x-.73f)*3.29f);
   return P(x,1.416f+.046f*ch+.04f*hip+.049f*x+r*(.393f+.152f*ch+.162f*hip-.076f*x)*cosf(tau*a),sinf(tau*a)*r*(.331f+.086f*hip+.09f*ch));
 },true);
 // Swept chest and poll with deeper outside curve.
 s.sweep(43,39,cream,[&](float t){return bez(P(-.524f,1.42f),P(-.468,1.83),P(-.561,2.64),P(-.973,2.59),t);},
  [](float t){return V(.478f-.298f*t+.028f*sinf(pi*t),.331f-.177f*t,.0f);},b.z);
 oval({-.942f,2.493f,0},{.326f,.299f,.236f},cream,.46f,48);
 s.sweep(22,37,cream,[&](float t){return bez(P(-1.023,2.544),P(-1.228,2.484),P(-1.337,2.173),t);},
  [](float t){return V(.247f-.112f*t,.187f-.064f*t,0);},b.z);
 oval({-1.353f,2.174f,0},{.172f,.142f,.163f},cream,.27f);
 oval({-1.328f,2.107f,0},{.144f,.073f,.135f},leather,.32f);
 for(int side:{-1,1}){
   float k=side;
   // Hindquarter and two differently flexed forelegs on carved stays.
   bool front=side>0;
   V A={.66f,1.445f,.211f*k},knee=front?V(1.02,.862,.315):V(1.121,.88,-.29),foot=front?V(.945,.415,.335):V(1.405,.618,-.34);
   auto leg=[&](V a,V B,V c,V d,float rad,float end,float fullness){
     s.sweep(18,23,cream,[&](float t){return b.at(bez(a,B,c,d,t));},
       [&](float t){float h=mix(rad,end,t)+fullness*sinf(pi*t);return V(h,h*.84f,0);},b.z);
   };
   leg(A,A+V(-.164,-.29,0),knee+V(-.256,.186,0),knee,.222,.089,.024);
   oval(knee,V(.103,.112,.095),cream);
   leg(knee,knee+V(.069,-.13,0),foot+V(-.072,.123,0),foot,.091,.091,-.035);
   auto shoe=[&](V f,float ang){
     Basis a=b.shift(f).roll(ang);
     s.lathe(a,hoof,{{.026,.068},{.008,.097},{-.051,.119},{-.10,.124},{-.133,.103},{-.133,0}},26);
     s.tor(a.at(0,-.03),a.x,a.z,.117,.012,gold,31);
     s.tor(a.at(0,.012),a.x,a.z,.092,.011,leather,31);
   };
   shoe(foot,front?.10f:.42f);
   V shoulder={-.61f,1.42f,.205f*k};
   V wrist=front?V(-1.25,1.147,.335):V(-.63,.89,-.319),ankle=front?V(-1.09,.772,.33):V(-.655,.348,-.34);
   leg(shoulder,shoulder+V(-.051,-.149,0),wrist+V(.197,.073,0),wrist,.185,.095,.009);
   oval(wrist,{.109f,.11f,.101f},cream);
   leg(wrist,wrist+V(-.057,-.094,0),ankle+V(-.018,.18,0),ankle,.089,.09,-.028);
   shoe(ankle,front?.91f:-.32f);
   if(front)s.rod(P(-1.01,.29,.34),P(-.976,.72,.34),.024,gold,16);
   oval({-.999f,2.509f,.216f*k},{.087f,.056f,.026f},hoof,.36f);
   oval({-1.011f,2.519f,.234f*k},{.042f,.042f,.022f},Ink(0x482519,EYE));
   oval({-1.018f,2.519f,.247f*k},V(.026f),Ink(0x030419,PUPIL));
   oval({-1.032f,2.539f,.263f*k},V(.01f),Ink(0xfff4c1,SKIN));
   oval({-1.438f,2.216f,.121f*k},{.035f,.021f,.019f},hoof,.48f);
   // Carved ears, contrasting insets.
   V ear={-.89f,2.654f,.115f*k};
   s.sweep(20,16,cream,[&](float t){return b.at(ear+V(-.034f*t+.062f*sq(t),.303f*t,.078f*k*t));},
    [](float t){return V(.098,.073,0)*(.7f+.36f*sinf(4.5f*t)-.36f*t);},b.z);
   oval({-.918f,2.823f,.188f*k},{.032f,.083f,.019f},leather,.178f);
   // Bridle and reins.
   line({-1.399f,2.339f,.075f*k},{-1.319f,2.316f,.163f*k},{-1.247f,2.178f,.167f*k},{-1.191f,2.138f,.081f*k},.025,.02,leather);
   line({-1.322f,2.243f,.15f*k},{-1.064f,2.316f,.24f*k},{-.79f,2.453f,.317f*k},{-.799f,2.731f,.102f*k},.016,.023,leather);
   line({-1.271f,2.229f,.149f*k},{-1.164f,1.761f,.468f*k},{-.636f,1.729f,.404f*k},{-.169f,1.901f,.269f*k},.015,.013,leather);
   s.tor(P(-1.266,2.21,.165*k),b.x,b.y,.065,.011,gold,28);
   for(int j=0;j<9;j++){
      float a=tau*j/9;s.oval(P(-.916+cosf(a)*.064,2.417+sinf(a)*.064,.244*k),b.x*.028f,b.y*.027f,b.z*.021f,gold,10,7);
   }
   oval({-.916f,2.417f,.248f*k},V(.049f),leather);
   // Scalloped cloth with a beaten-gold fringe, raised saddle and stirrup.
   s.patch(36,22,teal,[&](float u,float v){
     float a=.5f*pi*v*(1.095f+.056f*cosf(6*pi*u)+.16f*sinf(pi*u));
     return P(-.35f+.885f*u+.058f*v,1.446f+.442f*cosf(a),k*(.392f+.044f*u)*sinf(a));
   });
   for(int j=0;j<24;j++){
     float u=j/23.f,a=.5f*pi*(1.095f+.056f*cosf(6*pi*u)+.16f*sinf(pi*u));V z={-.292f+.885f*u,1.446f+.442f*cosf(a),k*(.392f+.044f*u)*sinf(a)};
     oval(z,V(.03f),gold,0,12);
     if(j%3==0)line(z,z-Y*.032f,z-Y*.078f+Z*.018f*k,z-Y*.133f+Z*.036f*k,.012,.034,gold);
   }
   for(int j=0;j<3;j++){
      V z={-.17f+j*.296f,1.483f,k*(.408f+.011f*j)};
      s.box(b.shift(z).roll(.7854f),O,V(.128,.128,.029),gold);
      s.box(b.shift(z+Z*k*.018f).roll(.7854f),O,V(.078,.078,.022),leather);
   }
   line({.197f,1.81f,.201f*k},{.15f,1.605f,.499f*k},{.041f,1.38f,.492f*k},{.005f,1.13f,.446f*k},.036,.027,leather);
   s.tor(P(.005,1.034,.45*k),b.x*.74,b.y,.113,.018,gold,32);
   if(!front) continue;
   // Curving planes of the mane and pointed strands spilling over the rump.
 }
 oval({.087f,1.863f,0},{.416f,.112f,.304f},leather,-.04f);
 oval({-.221f,1.929f,0},{.099f,.114f,.29f},leather,.2f);
 oval({.447f,1.889f,0},{.093f,.144f,.289f},leather,-.29f);
 for(int j=0;j<18;j++){
   float t=j/17.f;
   V r=bez(V(-.915f,2.665f,.013),V(-.464f,2.897f,0),V(-.182f,2.143f,0),V(-.136f,1.814f,.056),t);
   V a=V(.35f-.126f*t,.241f-.548f*t,.15f*signedf(j+23));
   Ink c=(j%3==1?Ink(0x2c606d,HAIR):mane);
   line(r,r+a*.34f+Y*.132f,r+a*.72f-Y*.023f,r+a,.115f,.008f,c);
   line(r+Z*.102,r+a*.34f+Y*.135f+Z*.071,r+a*.72f-Y*.027f+Z*.029,r+a,.008,.004,gold);
 }
 for(int j=0;j<14;j++){
   float t=j/13.f;
   V a={.797f,1.664f,.102f*signedf(j)},p={1.28f+.235f*t,2.016f-.265f*t,.11f*signedf(j+5)};
   V q={1.346f+.22f*t,.686f+.36f*t,.169f*signedf(j+44)},d={1.775f-.269f*t,.96f+.53f*t,.11f*signedf(j+4)};
   line(a,p,q,d,.122,.009,(j%3?mane:Ink(0x346a76,HAIR)));
   if(j%2==0)line(a+Z*.091,p+Z*.123,q+Z*.113,d,.013,.003,gold);
 }
}
struct Route{
 std::array<V,5> path={V(-4.23,.73,.31),V(-2.78,3.31,-.83),V(-1.618,.667,.855),V(-.473,2.417,-.824),V(2.08,1.48,0)};
 float station[5]={};V cam;float f,clock;
 Route(float frame,V eye,float focus):cam(eye),f(frame){
   for(int i=1;i<=4;i++)station[i]=station[i-1]+len(path[i]-path[i-1]);
   clock=focus-1.05f+frame*.148f-.055f*max(0.f,frame-64)+.050f*max(0.f,frame-104);
 }
 float total(V p,int j)const{return station[j]+len(p-path[j])+len(cam-p);}
 // A prompt return with two weaker replicas and a phosphor afterglow.
 float signal(float t,float width,float hold)const{
   if(control)return .75f;
   float q=t/width;
   return bell(q)+.57f*bell((t-1.54f)/(1.2f*width))+.38f*bell((t-3.29f)/(1.23f*width))+hold*ease(-width,.36f,t)*expf(-max(0.f,t)*.43f);
 }
 float pulse(V p,int j)const{return signal(clock-total(p,j),.34f,.44f);}
 void apparatus(Press&s){
  s.box({0,-.19,0},V(21,.375,10),black);
  for(int i=-8;i<8;i++)for(float x:{-3.9f,-2.08f,-.58f}){
    float z=i*.541f;
    s.tube({x,.002f,z},{x,.007f,z},.068,.068,brass,12);
    s.tube({x,.007f,z},{x,.012f,z},.049,.049,Ink(0x060919,IRON),6);
  }
  for(int i=1;i<=3;i++){
    V p=path[i],n=unit(unit(path[i-1]-p)+unit(path[i+1]-p)),u=orthogonal(n),v=cross(n,u);
    V stem=p-n*.13-Z*.55;stem.y=0;s.rod(stem+Y*p.y,p-n*.174,.071,brass,18);
    Basis b={p,u,n,v};
    s.lathe(b,brass,{{-.215,.052},{-.168,.177},{-.17,.481},{-.148,.508},{-.092,.51},{-.082,.466},{-.046,.502},{.02,.484},{.032,.438},{-.012,.419}},60,false);
    s.tube(p-n*.012,p,.438,.438,Ink(0x5da4c6,MIRROR),64);
    s.tor(p+n*.012,u,v,.452,.018,Ink(0xff8b51,COPPER),72);
    s.lathe({stem},black,{{0,.28},{.103,.28},{.117,.24},{.122,.145},{.25,.118},{.28,.105},{.289,.066},{p.y-.186,.063},{p.y-.128,.094},{p.y,.096}},36);
    for(int j=0;j<3;j++)s.tor(stem+Y*(.15f+j*.044f),X,Z,.124f,.008,brass);
    s.rod(stem+Y*.34f,stem+Y*.34f+X*.186f,.044,brass,16);
    s.rod(stem+Y*.338f+X*.183f,stem+Y*.338f+X*.26f,.076,black,18);
  }
  V p=path[0],n=unit(path[1]-p),u=orthogonal(n),v=cross(n,u);
  s.lathe({p,u,n,v},black,{{-.95,.295},{-.9,.314},{-.61,.32},{-.52,.342},{-.486,.246},{-.07,.253},{-.047,.219},{-.02,.216}},48);
  s.tube(p-n*.036f,p,.194,.194,Ink(0xe0feff,BULB),48);
  for(int i=0;i<5;i++)s.tor(p-n*(.084f+.083f*i),u,v,.263,.016,brass);
  // A sprung guillotine with brass guides lifting just ahead of the pulse.
  float q=ease(48,63,f)-ease(108,135,f);
  V slot=mix(path[3],path[4],.316f);
  for(float side:{-.64f,.64f}){
    V a=slot+Z*side;
    s.box(a+Y*.214f,V(.11,1.9,.075),brass);
    s.rod(a+Y*1.22f,V(a.x,4.84f,a.z),.044,black,16);
    s.tor(a+Y*1.078f,X,Z,.066,.013,brass,16);
  }
  s.box(slot+Y*(.51f+q*.514f),V(.094,1.29,1.279),black);
  s.box(slot+Y*(-.12f+q*.514f),V(.109,.052,1.279),brass);
  s.box(slot-Y*.579,V(.103,.461,1.279),black);
  s.box(slot-Y*.367,V(.114,.026,1.279),brass);
  for(int i=-4;i<=4;i++)s.box(slot+V(.05,.382f+q*.514f,.081f*i),V(.013,.738,.021),brass);
  // Steel trusses, cabinets, indicator lamps and a distant Fresnel condenser.
  for(int i=-12;i<=12;i++){
    float x=i*.77f; s.box({x,2,-5},V(.765,8,.175),Ink(i%2?0x232034:0x192036,IRON));
    s.rod({x,-.08,-4.44},{x,6,-4.43},.048,brass,10);
    for(int j=0;j<3;j++){
      V l={x+.126f*j,.6f+2*(i%2==0)+.15f*signedf(i),-4.33f};
      s.ball(l,V(.046f),Ink(j%2?0x69c4ff:0xff5624,BULB),8,6);
    }
  }
  for(float y:{.285f,.473f,3.656f,3.889f})s.rod({-10,y,-4.03},{10,y,-4.03},.051,black);
  for(int j=0;j<6;j++)s.tor({1.75,1.42,-3.83},X,Y,1.694f+j*.132f,.043,Ink(0x673d32,COPPER),96);
  for(float x:{-5.28f,4.755f})for(int j=0;j<3;j++){
    V p={x,.06f,-2+j*1.15f};s.rod(p,p+Y*5,.25,black,24);for(int i=0;i<7;i++)s.tor(p+Y*(.64f*i),X,Z,.25,.034,brass);
  }
 }
 void trails(Lens&l){
   int w=l.w,h=l.h;
   for(int j=0;j<4;j++){
     V a=path[j],b=path[j+1];float rad=j==3?1.76f:.42f;
     V axis=unit(b-a);float L=len(b-a);if(j==3)L+=1.42f;
     V u=l.cam.screen(a,w,h),v=l.cam.screen(a+axis*L,w,h);
     int R=int(rad*w/l.cam.focus/(2*tanf(l.cam.fov*pi/360)))+4;
     for(int y=max(0,int(min(u.y,v.y))-R);y<=min(h-1,int(max(u.y,v.y))+R);y++)
     for(int x=max(0,int(min(u.x,v.x))-R);x<=min(w-1,int(max(u.x,v.x))+R);x++){
       V ray=unit(l.ray(x,y)),m=cam-a;
       float den=dot(ray,axis),t=(den*dot(m,axis)-dot(m,ray))/(1-den*den);
       float z=clamp(dot(m,axis)+den*t,0.f,L);
       V p=a+axis*z;
       t=dot(p-cam,ray);
       if(t>l.depth[y*w+x]/dot(ray,l.cam.b.z)+.062f)continue;
       V q=cam+ray*t;
       float d=len(q-p);
       if(d>rad)continue;
       float spread=j==3?max(0.f,z-.726f)*.194f:0;
       float g=signal(clock-station[j]-z-t,.39f,.28f);
       float dust=1+.19f*noise(q.x*87+q.z*37,q.y*83)+.13f*noise(z*7.41f,d*27);
       float c=bell(d/(.017f+spread))*.98f+bell(d/(.063f+spread*1.6f))*.58f+bell(d/(.184f+1.88f*spread))*.193f;
       c*=dust*g/(1+6.86f*spread);
       l.f.at(x,y)+=mix(V(.27f,.72f,1.13f),V(1.24f,.72f,.46f),ease(2.75f,3.91f,j+z/len(b-a)))*c;
     }
   }
 }
};
void take(int f,int w,int h){
 Lens l(w,h);Press s;float t=f/143.f,pan=ease(21,119,f);
 V center={-.565f+2.694f*pan,1.68f-.18f*pan,0};
 V eye=center+V(-.064f-3.9f*pan,1.253f-.322f*pan,12.3f-1.724f*pan);
 l.view(eye,center,9.69f-3.55f*pan,.047f*(1-pan));
 l.light({-.76,1,-.56},{},12);
 Route beam(f,eye,l.cam.focus);beam.apparatus(s);
 float age=max(0,f-86);
 float theta=-.184f*sinf(age*.135f)*expf(-age*.017f);
 V pivot=V(2.145f-3.25f*theta,3.25,0);
 Basis body=Basis{pivot}.roll(theta).shift({0,-3.25f,0});
 pony(s,body);
 auto shader=[&](Sample a){
   float rim=pow4(1-a.nv),sun=a.sh*sat(a.nl);
   float spec=pow16(sat(dot(a.ref,l.sun.dir)));
   float oc=1-.49f*a.ao;V p=a.p;
   float edge=bell((a.ref.x+.44f)/.12f)*ease(-.2f,.3f,a.ref.y);
   if(a.m>=SKIN){
     float dt=beam.clock-beam.total(p,3);
     float pulse=beam.signal(dt,.265f,.19f);
     V q=body.inv(p);
     V col=a.base;
     float nl=sat(dot(a.n,unit(beam.path[3]-p))+.16f);
     float paint=1+.044f*noise(q.x*46+q.y*12,q.z*49-q.y*119)+.026f*noise(q.x*7,q.y*16);
     if(a.m==SKIN)col*=paint*(1-.26f*ease(-.055f,-.25f,q.z));
     float phosphor=control?.72f:ease(-.15f,.53f,dt)*(.67f+.23f*expf(-max(0.f,dt)*.71f));
     V cold=V(.17f,.36f,.62f)*(.46f+.49f*sun+.23f*sat(a.n.y));
     V warm=V(1.21f,.943f,.673f)*(.38f+.28f*sun+.38f*nl+.23f*sat(a.n.y))*phosphor;
     V flash=V(1.36f,.923f,.51f)*((.78f+.35f*nl+.22f*rim)*pulse);
     float env=(edge*.75f+rim*.47f+spec*1.42f)*oc;
     if(a.m==METAL)col*=.45f+.53f*sat(a.ref.y+.18f)+env+.27f*bell((a.ref.y-.26f)*12);
     float gloss=a.m==SKIN?.29f:a.m==PUPIL?.39f:a.m==METAL?.86f:.52f;
     return col*(cold+warm+flash*.85f)*oc+(V(.29,.65,.89)*env+V(1,.74,.42)*(pulse*spec+rim*.23f))*gloss;
   }
   if(a.m==BULB)return a.base*(.4f+1.25f*beam.pulse(p,0)+.28f*a.nv);
   float led=0;
   for(int i=0;i<4;i++){
     V v=p-beam.path[i];float rr=len2(v);
     if(rr<3.4f)led+=beam.pulse(beam.path[i],i)/(1.f+rr*11);
   }
   if(a.m==MIRROR)return V(.214f,.32f,.45f)*(.48f+.55f*noise(p.x*1.7f,p.y*1.4f)+.56f*edge)+V(.65f,.94f,1.19f)*led*2.51;
   float bands=bell((a.ref.y-.25f)/.071f)+.33f*bell((a.ref.y+.7f)/.14f);
   float d=.135f+.42f*sat(a.ref.y)+.37f*sun;
   V col=a.base*d+V(.32f,.45f,.8f)*(.56f*spec+.24f*bands+.24f*edge+.094f*rim);
   if(a.m==COPPER)col+=V(.85f,.483f,.26f)*(.43f*bands+.28f*edge);
   if(p.y<.004f&&a.n.y>.7f){
     float d=0;
     for(int i=0;i<4;i++){
       V q=beam.path[i]-p;float off=len2(cross(unit(q),a.ref));
       d+=beam.pulse(beam.path[i],i)*.4f*bell(sqrtf(off)/.21f);
     }
     float warm=control?1:ease(73,96,f);
     col+=V(.21,.47,.9)*d+V(.48,.225,.15)*(.23f*warm*bell((p.x-2.1f)/1.72f)*bell((p.z-.11f)/1.29f));
     col*=1+.13f*noise(p.x*36,p.z*82);
   }
   return col*oc+V(.27,.67,1)*led*.72f+V(.02,.034,.07)*sat(a.n.y+.5f);
 };
 l.shoot(s,shader,[](V p){return V(.009,.016,.061);});
 l.lensblur(l.cam.focus,38,.66f,14);
 beam.trails(l);
 l.f.halo(.17,.53,.019);
 l.print(.55,.008,.76,1.19);
}
}
