// The water harp. World Y is up, water Y=0. The soundboard sits behind
// the strings, leaving the lowest pin of the solo cable free on the water.
#pragma once
namespace harp {
using namespace tank;
enum { TABLE, WATER, BRASS, DARK, IVORY, STRING, SOLO, STONE, SPRAY, CROWN, FIRE, RUBY, SUN, ENAMEL, MOTES, BACK, RAYS };
const Ink gilt(0xffad32,BRASS),bright(0xffcf68,BRASS),copper(0xb6592f,BRASS),bronze(0x73412b,BRASS),
     black(0x0b2a35,DARK),cherry(0x8c2f1a,DARK),pearl(0xffefd2,IVORY),teal(0x00888d,ENAMEL),
     midnight(0x082c34,TABLE),pool(0x219491,WATER),wire(0xfff3c4,STRING),redWire(0xe7390d,STRING),
     bass(0xffaf0c,SOLO),opal(0xff9417,SUN),spark(0xfff8bc,FIRE),bubbles(0xc5f5f7,SPRAY);
constexpr float left=.285f,right=3.33f,wireZ=.0f,heel=2.473f,post=3.29f;
constexpr int first=-9,last=3;
float xwire(int i){return heel+i*.206f+(i<0?-.046f:i>0?.032f:0.f);}
float head(float x){
 float t=(x-left)/(right-left);
 return 2.13f+.25f*bell((t-.07f)*9.f)-.29f*bell((t-.345f)*5.9f)+1.10f*ease(.35f,.94f,t);
}
float foot(float x){return max(.097f,2.205f-(x-left)*1.024f);}
float incline(float x){float m=(head(x+.001f)-head(x-.001f))*500;return atanf(m);}
float progress(float f){float t=step(96,130,f);return mix(t,curve(t),.52f);}
struct Action {
 Tank& water;
 float f,q,gain,arrival,kick,early,heelY,bend,noteTime;
 V peg,knot,drop;Basis pebble;
 Action(Tank& b,int frame):water(b),f(frame){
   // The wave field's caustic passes the receiver on frames 70, 89 and
   // 95. Its trough pulls the sounding float down, rebound launches light.
   noteTime=f-b.launch+96;
   q=progress(noteTime);
   gain=control?0.f:ease(-1,4,f-b.confluence)*ease(134,129,noteTime);
   arrival=control?0.f:ease(125,130,noteTime);
   kick=control?0.f:expf(-max(0.f,noteTime-130)*.132f)*ease(126,130,noteTime);
   early=control?0.f:sat((b.light.read(C,0)-1.f)*.095f)*ease(-1,0,f-b.touch)*ease(5,0,f-b.confluence);
   heelY=.064f+clamp(water.bob*.80f,-.058f,.081f);
   bend=clamp(water.pitch*.50f,-.194f,.193f);
   peg=V(heel,head(heel),wireZ);
   knot=string(0,q);
   // Accelerating descent meets the surface at frame ten. Water brakes
   // the stone; it settles after a single small rocking rebound.
   float sub=max(f-10,0.f),free=max(10-f,0.f);
   float py=.155f+.0288f*(100.f-sq(min(f,10.f)))-.60f*(1-expf(-sub*.70f))+.075f*window(13,16,16,21,f);
   drop=V(-C-.023f*free+.062f*ease(10,21,f),py,.01f+.038f*ease(9,19,f));
   pebble=Basis{drop}.roll(-.44f+.125f*free-.24f*ease(10,21,f)).yaw(.12f+.082f*free);
 }
 V string(int i,float t)const{
    float x=xwire(i);float lo=i?foot(x):heelY;
    float age=max(0.f,noteTime-95.f);
    float direct=max(0.f,f-water.touch-(x-heel)*11.f);
    float pulse=.046f*sinf(1.27f*direct)*expf(-.122f*direct)+.108f*sinf(.89f*age)*expf(-.044f*age);
    float echo=.04f*sinf(age*.60f-.56f*abs(i))*ease(-1,4,age-1.55f*abs(i))*expf(-.04f*age);
    float disp=sinf(pi*t)*(i?echo:pulse+.062f*sin(tau*(t-q)*1.42f)*gain*bell((t-q)*4.f));
    if(!i)disp+=.08f*bend*(1-t);
    return V(x+disp,mix(lo,head(x),t),wireZ+.30f*disp);
 }
};
void tankbody(Press&s){
 s.patch(44,36,midnight,[](float u,float v){return V(52*u-26,-.46f,12-46*v);});
 // Distant brass and midnight-blue panels behind the elevated soundboard.
 s.patch(16,4,Ink(0x082d3b,BACK),[](float u,float v){return V(33*u-14,-.48f+12*v,-8.84f);});
 for(int i=0;i<26;i++){
   float x=i*1.05f-10.f;
   s.rod({x,-.43f,-8.7f},{x,10,-8.7f},.047f,Ink(0x4e5e55,BACK),9);
   for(int j=0;j<4;j++){
     V pos=V(x+.15f*signedf(i,j),.37f+j*2.6f+.33f*signedf(j,i),-8.59f);
     s.ball(pos,V(.09f+.06f*randf(i,j)),Ink(j%2?0xffad35:0xf6cd83,MOTES),11,7);
   }
 }
 s.patch(220,1,pool,[](float t,float r){return V(cosf(t*tau)*(A+.015f)*r,0,sinf(t*tau)*(B+.015f)*r);},true);
 auto edge=[](float a){return V(A*cosf(a),0,B*sinf(a));};
 auto out=[](float a){return unit(V(B*cosf(a),0,A*sinf(a)));};
 auto rim=[&](float d,float h,float r,Ink m){
  s.patch(236,12,m,[&](float t,float v){return edge(t*tau)+out(t*tau)*(d+r*cosf(v*tau))+Y*(h+r*sinf(v*tau));},true,true);
 };
 auto shell=[&](float d,float y,float e,float z,Ink m){
  s.patch(236,1,m,[&](float t,float v){return edge(t*tau)+out(t*tau)*mix(d,e,v)+Y*mix(y,z,v);},true);
 };
 shell(.003,-.46,.003,.112,pearl);
 shell(.003,.112,.318,.103,black);
 shell(.318,.103,.317,-.46,black);
 rim(.02,.114,.036,bright);rim(.044,.117,.024,pearl);
 rim(.276,.107,.024,pearl);rim(.314,.108,.04,gilt);
 rim(.31,-.272,.032,copper);rim(.29,-.419,.058,gilt);
 // Each enamel section carries a hammered lozenge and two ivory wings.
 for(int i=0;i<84;i++){
   float a=tau*i/84;V p=edge(a)+out(a)*.158f+Y*.118f;
   V u=out(a),v=cross(Y,u);
   if(i%3==0){
      s.oval(p,u*.091f,Y*.032f,v*.08f,gilt,16,9);
      s.oval(p+Y*.019f,u*.066f,Y*.038f,v*.054f,teal,16,9);
   }else for(float k:{-1.f,1.f})s.oval(p+u*.031f*k,(u+.44f*k*v)*.058f,Y*.013f,(v-.44f*k*u)*.021f,k<0?bright:pearl,10,6);
   s.rod(edge(a)+u*.324f-Y*.05f,edge(a)+u*.323f-Y*.229f,.015f,gilt);
 }
}
void rock(Press&s,Action&a){
 if(a.drop.y>-.26f) {
   auto b=a.pebble;
   s.patch(60,38,Ink(0xbe4620,STONE),[&](float u,float v){
     float z=cosf(v*pi),r=sinf(v*pi),x=r*cosf(tau*u),y=r*sinf(tau*u);
     float mass=(1+.031f*cosf(x*7+z*3)*cosf(y*5)-.15f*x*y+.086f*y*z);
     return b.at(V(.247f*x,.169f*y,.191f*z)*mass);
   },true);
 }
 V origin={-C,0,0};
 float age=a.f-10;
 if(age>=0&&age<14){
    float u=age/14;
    auto arc=[&](float a,float y){
      float h=(.48f+.14f*cosf(a*8+.3f)+.075f*cosf(a*13-.85f))*4*u*(1-u);
      float r=.17f+.55f*u+.08f*y*y+.045f*cosf(a*5)*y;
      return origin+xz(a)*r+Y*(y*h-.022f);
    };
    s.patch(128,9,Ink(0x85dfe4,CROWN),[&](float t,float y){return arc(t*tau,y);},true);
    s.sweep(128,6,bubbles,[&](float t){return arc(t*tau,1);},[&](float t){return V(.014f+.007f*cosf(8*tau*t));},Y);
 }
 for(int i=0;i<68;i++){
    float u=(age-randf(i,19)*5)/(11.f+12.f*randf(i,11));
    if(u<0||u>1)continue;
    float a=randf(i,75)*tau,r=.009f+.031f*randf(i,77);
    V p=origin+xz(a)*(.24f+u*(.67f+.71f*randf(i,10)))+Y*(4*u*(1-u)*(.37f+.72f*randf(i,232)));
    s.ball(p,V(r,r*(1+.79f*abs(2*u-1)),r),bubbles,12,8);
 }
}
void sunpin(Press&s,Action&a){
 V p=a.peg+Z*.121f;
 s.rod(a.peg-Z*.165f,p,.09f,gilt,32);
 s.tor(p-Z*.056f,X,Y,.122f,.027f,bronze,42,10);float turn=a.arrival*.4f+.39f*ease(128,143,a.f);
 // A tiny enamel sunflower unfolds on the highest note.
 for(int i=0;i<12;i++){
   float ang=i*tau/12+turn;
   V n=xy(ang),side=xy(ang+pi*.5f);
   float size=.041f+a.arrival*.054f+a.kick*.019f;
   s.oval(p+n*(.127f+size*.52f)-Z*.011f,n*size,side*(.03f+.016f*a.arrival),Z*.025f,Ink(i%2?0xf1972c:0xffc459,RAYS),18,12);
 }
 s.tor(p,X,Y,.137f,.026f,gilt,48,10);
 s.ball(p,V(.133,.133,.04),black,36,22);
 s.tor(p+Z*.03f,X,Y,.097f,.013f,bright,42,8);
 s.ball(p+Z*.043f,V(.089,.089,.054),opal,36,26);
}
void harpframe(Press&s,Action&a){
 // Fluted forepillar and a turned foot.
 V k={post,0,-.172f};float high=head(post);
 s.lathe({k},black,{{-.14f,.233f},{.08f,.245f},{.17f,.199f},{.33f,.155f},{.49f,.137f},{1.47f,.118f},{2.59f,.133f},{2.86f,.182f},{3.25f,.174f},{3.30f,0.f}},48);
 for(auto [y,r]:std::initializer_list<std::pair<float,float>>{{.088f,.24f},{.16f,.216f},{.303f,.168f},{.414f,.15f},{.52f,.143f},{2.583f,.134f},{2.753f,.167f},{2.835f,.188f},{2.941f,.206f}})s.tor(k+Y*y,X,Z,r,.025f,gilt,44,10);
 for(int i=0;i<10;i++){
   s.sweep(40,9,i%2?gilt:bright,[&](float t){return k+Y*mix(.42f,2.81f,t)+xz(tau*i/10+.26f*sinf(tau*t))*(.117f+.035f*pow4(2*t-1));},[](float t){return V(.0135f+.021f*pow8(2*t-1));},Z);
 }
 s.lathe({k},gilt,{{2.80f,.143f},{2.91f,.223f},{3.17f,.202f},{3.30f,.22f},{3.43f,.103f},{3.47f,0.f}},46);
 s.ball(k+Y*3.438f,V(.116,.118,.116),teal,28,20);
 s.tor(k+Y*3.429f,X,Z,.111f,.018f,bright);
 // Swept shoulder with twin polished edges and a lacquer channel.
 auto neck=[&](float t){float x=mix(left,right,t);return V(x,head(x),-.179f);};
 auto normal=[](float x){return xy(incline(x)+pi*.5f);};
 s.sweep(130,20,cherry,neck,[](float t){return V(.145f+.053f*pow4(2*t-1),.137f,0);});
 for(float k:{-1.f,1.f}){
   s.sweep(130,12,gilt,[&](float t){V p=neck(t);return p+normal(p.x)*k*(.133f+.051f*pow4(2*t-1))+Z*.04f;},[](float){return V(.037f);});
   s.sweep(130,8,bright,[&](float t){V p=neck(t);return p+normal(p.x)*k*(.098f+.029f*pow4(2*t-1))+Z*.102f;},[](float){return V(.013f);});
 }
 // Sloping resonator, behind the course of strings.
 auto box=[&](float t){return V(mix(left,heel+.047f,t),mix(2.21f,-.075f,t),-.202f);};
 V up=unit(V(2.285f,heel+.047f-left,0));
 V along=unit(box(1)-box(0));
 s.sweep(67,34,black,box,[](float t){return V(.131f+.114f*t,.155f+.036f*t,0);});
 for(float k:{-1.f,1.f}){
   s.sweep(64,12,gilt,[&](float t){return box(t)+up*(.118f+.099f*t)*k+Z*.03f;},[](float t){return V(.024f+.018f*t);});
   s.sweep(64,8,bright,[&](float t){return box(t)+up*(.097f+.078f*t)*k+Z*(.109f+.022f*t);},[](float){return V(.011f);});
 }
 for(int i=0;i<8;i++){
   float t=(xwire(first+i)+.104f-left)/(heel+.047f-left);
   V p=box(t)+Z*(.155f+.036f*t)+up*.021f;
   s.oval(p,along*.094f,up*(.055f+.031f*t),Z*.013f,gilt,20,10);
   s.oval(p+.009f*Z,along*.076f,up*(.043f+.016f*t),Z*.016f,i%3?teal:pearl,18,12);
 }
 // Left scroll and fixed brass bridge.
 V cur=neck(.03f)+Z*.082f+Y*.003f;
 s.ball(cur,V(.214,.214,.115),gilt,36,24);s.ball(cur+Z*.078f,V(.166,.166,.075),black,32,24);
 s.sweep(84,9,bright,[&](float t){return cur+xy(3.32f+tau*1.48f*t)*(.145f-.119f*t)+Z*.152f;},[](float){return V(.019f);});
 s.cushion({{2.855f,.013f,-.18f}},{1.267f,.213f,.333f},.083f,black);
 s.rod(V(2.23,.104,-.094),V(3.36,.104,-.094),.036f,gilt,16);
 for(int i=first;i<=last;i++){
   float x=xwire(i);V p=a.string(i,1),lo=a.string(i,0);
   if(i){
      s.rod(p-Z*.171f,p+Z*.033f,.043f,gilt,18);
      s.tor(p+Z*.018f,X,Y,.042f,.013f,bright,18,7);
      s.ball(p+Z*.049f,V(.032,.032,.019),black,14,10);
      s.rod(lo-Z*.207f,lo,.036f,gilt,12);
      s.ball(lo,V(.048,.045,.04),bright,15,9);
   }else {
      Basis b=Basis{lo}.roll(a.bend);
      s.lathe(b,gilt,{{-.121f,.089f},{-.06f,.156f},{.001f,.139f},{.027f,.069f},{.059f,.043f},{.097f,.03f},{.098f,0.f}},36);
      s.tor(lo,b.x,b.z,.134f,.021f,bright,36,10);
      s.tor(lo+Y*.054f,b.x,b.z,.055f,.017f,teal,26,8);
   }
   s.sweep(88,i?9:18,i?(i==-4||i==3?redWire:wire):bass,[&](float t){return a.string(i,t);},[&](float){return V(i?.0087f:.0225f);});
 }
 sunpin(s,a);
}
void note(Press&s,Action&a){
 if(a.gain>0){
  // Colliding caustics form interlaced strands that follow the same
  // anchored, moving cable. A narrower curl runs against their winding.
  float q=a.q;
  for(int k=0;k<2;k++){
    auto path=[&](float t){
      float u=mix(max(.0f,q-.104f),min(1.f,q+.095f),t);
      float d=(u-q)*6.f;
      float phi=k*pi+tau*d*.89f+.153f*a.f;
      float r=(.106f+.027f*cosf(tau*(d*1.7f+.02f*a.f)))*sinf(pi*t)*a.gain;
      return a.string(0,u)+xz(phi)*r;
    };
    s.sweep(86,11,Ink(k?0xffc051:0xfff5bc,FIRE),path,[&](float t){return V(.002f+.014f*a.gain*powf(sat(sinf(pi*t)),.65f));},X);
    for(int j=1;j<=5;j++){
       float t=fract(.21f*j+.024f*a.f);
       s.ball(path(t),V(.021f*sinf(pi*t)*a.gain),spark,12,8);
    }
  }
  // The brightest loop curls through the middle of the two strands.
  s.sweep(88,10,Ink(0xffa924,FIRE),[&](float t){
     float phi=tau*t;
     V d=xz(phi)*(.162f+.016f*sinf(2*phi)) + Y*(.119f*sinf(phi+.159f*a.f));
     return a.knot+d*a.gain;
  },[&](float t){return V((.0088f+.004f*cosf(t*tau*3))*a.gain);},Y);
  // The bright core is the real wire. Track specular condensate only.
  for(int i=0;i<35;i++){
   float t=fract(randf(i,61)+a.f*.037f),u=a.q-.21f*t;
   if(u<0||u>1)continue;
   float r=(.003f+.010f*randf(i,6))*sinf(t*pi)*a.gain;
   V p=a.string(0,u)+xz(randf(i,89)*tau+a.f*.07f)*(.068f+t*.26f);
   s.ball(p,V(r,r*1.6f,r),Ink(0xffcf62,FIRE),8,6);
  }
 }
 for(int i=0;i<43;i++){
   float u=(a.noteTime-95-3.f*randf(i,78))/(10+12.f*randf(i,29));if(u<=0||u>=1)continue;
   V p=V(heel,.0f,0)+xz(tau*randf(i,45))*(.09f+.36f*u)+Y*(4*u*(1-u)*(.134f+.35f*randf(i,3)));
   s.ball(p,V(.015,.022,.015),i%3||control?bubbles:spark);
 }
}
}
