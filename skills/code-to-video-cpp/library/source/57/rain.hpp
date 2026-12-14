#pragma once
#include "cast.hpp"
namespace rain{
using namespace cast;
constexpr V black(13,12,16),coat(41,39,47),silver(186,180,169);
inline void canopy(Film&s,V centre,float r,float roll,float pitch,float phase,V tone,bool hero){
 Local cloth(s,pose(centre,phase,pitch,roll));
 int ribs=10;
 auto panel=[&](float u,float v){
   float a=u*tau,f=frac(u*ribs);float b=sn(pi*f);
   float d=r*v*(1-.026f*b*v);
   return V(sn(a)*d,r*(-.11f*v-.351f*sq(v)+b*(.053f*v-.099f*sq(v))*.92f),cs(a)*d);
 };
 s.grid(hero?110:40,hero?17:6,SILK,[&](float u,float v){
  return Point(panel(u,v),tone*(.92f+.08f*cs(tau*u*ribs)),u*ribs,v);
 },true);
 for(int i=0;i<ribs;i++){
  float u=i/float(ribs);V end=panel(u,1);
  s.thread([&](float a){return panel(u,a)-Y*1.15f;},hero?3.4f:3.f,tone*1.7f,STEEL,hero?15:5,hero?6:4);
  if(hero){
   s.pipe({0,-.32f*r,0},panel(u,.556f),2,2,grey(66),STEEL,5);
   s.thread([&](float a){return panel((a+i)/ribs,1);},2.6f,grey(98),STEEL,12,6);
   s.egg(end,{5,7,5},silver,METAL,8,5);
  }
 }
 s.pipe({0,53,0},{0,-r*1.33f,0},5,7,grey(68),STEEL);
 if(hero)s.thread([&](float u){return V(45*(1-cs(u*pi)),-1.33f*r-45*sn(u*pi),0);},10.f,grey(66),STEEL,24,10);
}
inline float ground(float x){return (x< -420?floorf((x+420)/360.f):x>420?ceilf((x-420)/360.f):0)*134.f;}
inline void station(Film&s){
 for(int i=-11;i<=23;i++){
  float x=(i==0?0:(i<0?-240:240)+360*i),y=i*134;
  s.box({x,y-1250,-2900},{i==0?840.f:360.f,2500,8270},grey(210+randpm(i)*10),WALL);
  s.box({x-(i==0?420:180)+16,y-9,-2900},{34,21,8272},grey(223),STEEL);
 }
 // A glazed railway shed, trusswork and doors, and an illuminated dial.
 s.box({0,3850,-7075},{32000,13800,200},grey(31),WALL);
 for(int i=-6;i<=6;i++){
  float x=i*1740;
  s.box({x,3180,-6810},{1510,9160,240},grey(93+noise(i)*68),GLASS);
  for(int j=-2;j<=2;j++)s.box({x+j*266,3350,-6670},{34,9300,51},grey(20),MATTE);
  for(int j=-2;j<8;j++)s.box({x,584.f*j,-6630},{1530,37,44},grey(37),MATTE);
  s.box({x+843,3240,-6440},{182,9112,530},grey(39));
  for(int j=0;j<5;j++)s.pipe({x+843,2730+624.f*j,-6280},{x-897,3400+624.f*j,-6290},33,33,grey(22),STEEL,6);
  s.egg({x+783,2216,-6222},{62,62,62},grey(375),LAMP,8,6);
 }
 V dial(-2420,2770,-5090);
 s.egg(dial,{623,623,84},grey(28),METAL,64,10);
 s.egg(dial+Z*33,{569,569,83},grey(280),LAMP,64,10);
 for(int i=0;i<60;i++){
  V v=roll(Y,tau*i/60);s.stick(dial+Z*113+v*(i%5?492:413),dial+Z*113+v*537,i%5?6:16,black,MATTE,6);
 }
 for(float a:{.23f,1.53f})s.pipe(dial+Z*132,dial+Z*132+roll(Y,a)*(a==.23f?453:308),26,16,black,STEEL);
 for(int j=0;j<2;j++){
  V p(-5230,870,-2050-3000.f*j);
  for(int k=-1;k<=1;k++){
   V b=p+Y*(117*k);s.pipe(b,b+V(12200,4560,0),k?17:39,k?17:39,black,STEEL,8);
  }
  for(int i=0;i<58;i++){
   V b=p+V(i*212.f,i*79.f,0);s.pipe(b-Y*1560,b+Y*97,i%4?12:33,i%4?12:33,grey(24),STEEL,8);
  }
 }
}
inline void passer(Film&s,float t,int i,int j,bool cop=false){
 int id=i*73+j*391;
 float speed=cop?-7360:4340+312*j;
 float x=(cop?0:j==0?-262:j*117)+(cop?0:i*1490)-speed*(t-(cop?.886f:.5f));
 if(abs(x)>(((s.cam.f.p.z+1306*j+1380)*.7f+1320)))return;
 float step=x/360.f,r=step*.5f;float z=(cop?268:-1250-j*1306)+85*randpm(id)+26*sn(pi*step);
 float y=cop?-115:134*std::copysign(pos(abs(x)-240)/360.f,x);
 float phase=cs(tau*r);
 V p(x,y+1207+38*randpm(id,2)+21*sn(r*2*tau+.82f),z);
 bool lady=noise(id)>.53f;
 float turn=cop?1.11f:-1.32f+.18f*sn(r*tau);
 Local all(s,pose(p,turn,.05f+.044f*cs(r*tau),.03f*phase));
 V suit=grey(cop?27:24+73*noise(id,3)),skin=grey(cop?126:111+40*noise(id,54));
 overcoat(s,lady,suit,1,cop);
 s.pipe({0,219,0},{7,401,13},56,51,skin,FACE);
 {
  Local head(s,pose(V(0,385,41),.08f*sn(r*tau),.29f));
  if(!cop)simpleHead(s,skin,black,lady,false);
  else {
   Player officer{s,s.F,p,p+V(1025,-136,240)};
   officer.age=.82f;officer.makeup=0;officer.wide=1;officer.light=true;officer.frown=.78f;officer.skin=grey(141);officer.head();
   s.egg({0,0,-39},{77,78,63},black,HAIR,15,11);
  }
  if(cop)cap(s,grey(34),grey(116));
 }
 if(cop){
  s.pipe({-184,249,76},{177,-140,137},21,21,grey(16),STEEL);
  s.egg({-109,128,132},{28,42,10},grey(235),METAL,12,8);
 }
 for(float d:{-1.f,1.f}){
  V hip(d*85,-323,0);
  float q=frac(r+(d>0?.5f:0.f)),lift=sn(pi*S(.5f,1.f,q));
  float along=(q<.5f?176-711*q:-179+355*S(.5f,1,q));V ankle(d*97,-p.y+ground(x-along)+85+123*lift,along);
  V knee=bone(hip,ankle,Z,436,431);
  legs(s,hip,knee,ankle,suit*.6f,88,CLOTH,8);
  s.egg(ankle+V(0,-33,52),{59,55,122},black,STEEL,8,5);
  V shoulder(d*184,219,4),wrist=(!cop&&d>0)?V(112,-74,213):V(d*211,-275,-210*phase*d);
  V elbow=sleeve(s,shoulder,wrist,-Z,suit,71,CLOTH,false);
  s.egg(wrist,{34,66,34},skin*.69f,FACE,8,6);
 }
 if(!cop)canopy(s,{112,790+81*noise(id,6),203},608+66*randpm(id,5),.12f*sn(phase+id),.02f+.07f*phase,id,grey(23+16*noise(id,7)),false);
}
inline void lovers(Film&s,float t){
 // The two heads close on a single lip contact in world space. The umbrella has one grip.
 float arrive=S(-.10f,.436f,t),catchup=S(.19f,.47f,t),lift=window(.16,.45,.58,.73,t);
 float hide=window(.57f,.746f,.861f,1.f,t),kiss=window(.474f,.636f,.893f,.978f,t);
 float turn=window(.29f,.466f,.756f,.901f,t);
 float breath=sn(t*tau*1.37f);
 V lips(0,1607+breath*4,23);
 V grip,top;float tilt=.02f-.143f*lift+.307f*hide;
 float angle=-.176f-.031f*lift+.07f*hide;
 for(int k=0;k<2;k++){
  bool lady=k==0;float d=lady?-1:1;
  float walk=1-arrive,x=d*((lady?189:207)+(lady?1330:1482)*walk);
  float phase=(x-d*201)/360.f;
  float y=134*phase*S(.68f,1.58f,abs(phase))+22*sn(phase*tau)*S(.07f,.57f,abs(phase));
  V p(x,y+(lady?1216:1286)+breath*4, (lady?35:-49)+21*sn(phase*pi));
  V dye=lady?grey(188):grey(51),skin=lady?rgb(0xffd7ab):rgb(0xd89f76);
  float facing=-d*(1.22f+.18f*arrive)-.16f*kiss;
  Frame torso=pose(p,facing,.065f+.053f*cs(pi*phase)+.094f*kiss,.018f*sn(phase*pi));
  V root=torso(0,271,8);
  float panic=(lady?0.f:1.f)*window(.01,.205,.26,.394,t);
  float look=window(.912,.986,1.23,1.33,t);
  float a=-d*(1.22f+.23f*arrive)-.312f*kiss+(lady?-.48f:.49f)*look+1.41f*panic;
  float b=(lady?-.183f:.169f)*arrive+d*.158f*kiss+.062f*cs(phase*pi)+.211f*panic;
  Frame skull=pose({},a,b,(lady?.103f:-.085f)*kiss);
  V h=p+V(-d*(51+10*turn),lady?387:406,lady?-8:14);
  skull.p=mix(h,lips-skull.dir({0,-49,74}),kiss);
  Player actor{s,skull,root,lips+V(-d*271,lady?68:-19,15)};
  actor.skin=skin;actor.age=lady?.07f:.44f;actor.wide=lady?-.23f:1.19f;actor.bridge=lady?.84f:1.05f;actor.makeup=lady?1.02f:.21f;
  actor.flush=lady?rgb(0xcf7369):rgb(0xb56049);actor.rouge=lady?rgb(0x8f1620):rgb(0x944231);
  actor.blink=max(window(.375f,.395f,.408f,.43f,t),window(lady?.537f:.58f,.637f,.896f,lady?.932f:.95f,t));
  actor.arch=.31f*turn+.53f*panic+.24f*look;actor.smile=.56f*turn*(1-kiss)+.64f*look;actor.pout=.49f*kiss;actor.frown=.37f*(1-arrive);actor.laugh=.22f*panic+.18f*look;
  if(look>.01f)actor.gaze=mix(actor.gaze,V(1000,1690,710),look);
  actor.neck(lady?1.f:1.16f);
  {
   Local face(s,skull);actor.head();
   coiffure(s,lady,grey(lady?39:19),8*breath);
  }
  {
   Local body(s,torso);overcoat(s,lady,dye);
   if(!lady){
    s.egg({0,223,107},{26,32,18},black,SILK);
    s.pipe({0,214,128},{0,104,143},12,23,black,SILK);
   }
  }
  if(lady){
    grip=p+V(-151+21*lift,125+49*lift-22*hide,260+38*turn);top=grip+pose({},0,tilt,angle).y*963;
  }
  for(float side:{-1.f,1.f}){
   V shoulder=torso(side*(lady?163:191),217,4);
   bool near=side*d>0;
   V wrist=torso(side*195,-277,163*side*sn(phase*pi)),up=-Y,ahead=torso.x*-side;
   float close=.39f;
   if(lady&&near){up=pose({},0,tilt,angle).y;ahead=-Z;wrist=grip-up*70-ahead*25;close=1;}
   if(!lady&&near){
    wrist=mix(wrist,V(-56,1457,240),catchup);up=unit(mix(-Y,V(-.7f,.17f,0),catchup));ahead=-Z;close=.59f;
   }
   if(!near){wrist=mix(wrist,V(-d*127,1268,-210),catchup);up=unit(mix(-Y,V(-d,.25f,0),catchup));ahead=Z;}
   sleeve(s,shoulder,wrist,-Y*.9f+V(d*.41f,0,near?.28f:-.18f),dye,lady?61:73);
   hand(s,wrist,up,ahead,side,lady?grey(37):skin,close);
   float q=frac(abs(phase*.5f)+(side<0?.5f:0.f));
   float step=mix(-1.f,1.f,q<.5f?1-2*q:S(.5f,1.f,q));float liftFoot=sn(pi*S(.5,1,q));
   V hip=torso(side*85,-334,0);
   V ankle=p+V(-d*step*181,-p.y+ground(x-d*step*181)+100+144*liftFoot,-d*side*97);
   V knee=bone(hip,ankle,-X*d,lady?437.f:463.f,lady?417.f:440.f);
   legs(s,hip,knee,ankle,dye*.54f,86);
   s.egg(ankle+V(-d*59,-46,0),{129,54,58},black,STEEL,12,9);
  }
 }
 canopy(s,top,805,angle,tilt,0,grey(25),true);
}
inline V print(Film&s,Surface a,float sweep){
 auto [p,n,c,view,u,v,m]=a;
 float stock=luma(c);
 if(m==GLINT||m==GEM||m==LAMP)return grey(stock*1.22f);
 if(m==GLASS)return grey(stock*(1+.37f*g(p.y,1870,1140)+.09f*fBm2(p.x*.01f,p.y*.005f)));
 V l=unit(s.light.f.p-p),half=unit(l+view);
 float nd=dot(l,n),nv=dot(n,view);
 float key=s.pcf(p,4.3f,1.f);
 // A bank of prison-bar shadows. The bright gap lands on the near eye just before concealment.
 float beam=frac((p.x+(.38f*p.y)-p.z*sweep+1240*s.t-801)/351);
 float bars=S(.168f,.203f,beam)*S(.94f,.893f,beam);
 float focus=g(p.x+290,350,2190)*g(p.y,1410,1870);
 float back=dot(unit(V(-.44f,.76f,-.88f)),n);
 float rim=pos(back)*(.12f+sq(1-nv));
 float rough=(m==CLOTH||m==HAIR||m==SILK)?.26f*fBm2(u*.33f,v*.31f,21):0;
 float fac= (m==FACE||m==LIPS||m==EYE||m==LASH)?1.f:0.f;
 float spec=shiny(dot(n,half));
 float wet=(m==STEEL||m==SILK||m==METAL);
 if(m==SILK){
  float sample=fBm2(u*210,v*222);
  rough=sample+.56f*sn(v*641+sn(u*24)*2);
  stock+=6*rough+10*g(frac(u),.5f,.35f);
  spec+=.62f*shiny(dot(n,unit(V(.08f,.97f,.285f))))*(.53f+.46f*fBm2(u*58,v*31));
 }
 float glint=(.21f+.79f*wet)*spec;
 float direct=(s.control?.62f:key*bars)*focus*(1.09f-.62f*fac);
 float bounce=.144f+.18f*pos(-n.y)+.202f*pos(n.y)+fac*.157f;
 float result=stock*(bounce+direct*pos(.11f+nd)+.125f*rough+rim*.92f)+glint*(19+151*direct);
 result+=(87+123*wet)*rim+fac*58*pos(dot(n,unit(V(.64f,-.16f,.67f))))*focus;
 float fill=pos(dot(n,unit(V(p.x<0?.81f:-.81f,-.31f,.66f))));
 if(fac)result+=stock*.28f*fill*focus;
 if(fac&&m!=EYE&&m!=LASH){
  float h=pos(result-139);
  result=min(result,139+73*h/(h+73));
 }
 if(m==HAIR)result+=31*fill*fill; if(m==EYE)result*=.87f;
 if(p.z>84&&p.z<380&&s.t>.765f&&s.t<.94f&&(m==FACE||m==CLOTH))result*=1-.36f*window(.765f,.802f,.893f,.94f,s.t)*S(132,271,p.z)*S(1030,1460,p.y);
 if(m==WALL){
  float water=fBm2(p.x*.039f,p.z*.03f);
  result=stock*(.16f+.37f*pos(n.y)+direct*(.2f+.69f*pos(n.y))+.11f*water)+rim*174;
 }
 if(s.control)result=mix(result,stock*.92f+46*pos(n.y),.67f);
 if(p.z< -833&&p.z> -6100&&m!=WALL)result+=14+9*pos(n.y);
 float far=S(-500,-6600,p.z);
 return grey(mix(result,154.f,far*.315f));
}
inline void rain(Film&s){
 for(int i=0;i<21004;i++){
  float d=noise(i,4);float x=8500*randpm(i,1),y=frac(noise(i,2)-s.t*5.36f)*7130-622;
  V p(x+y*.233f,y,920-d*6200);
  if(p.y<ground(p.x))continue;
  V v=s.cam.screen(p);if(v.x<0||v.y<0||v.x>=s.W||v.y>=s.H)continue;
  V a=v/s.ss,b=s.cam.screen(p+V(34,130,0))/s.ss;
  float k=clamp(len(a-b)*.58f,2.f,32.f);
  for(int j=0;j<k;j++){
   float f=j/k;V q=mix(a,b,f);int x=int(q.x),y=int(q.y);
   if(x<0||y<0||x>=s.w-1||y>=s.h)continue;
   int l=y*s.w+x;if(s.z[l]>v.z)continue;
   float opacity=(.25f+.3f*noise(i,5))*(.4f+.6f*d)*sn(pi*f);
   opacity*=S(450,1800,abs(p.x)+abs(p.y-1570))*.81f+.19f;
   for(int h=0;h<2;h++)s.color[l+h]=mix(s.color[l+h],grey(256),opacity*(h?frac(q.x):1-frac(q.x)));
  }
 }
}
inline void act(Film&s){
 float t=s.t,m=S(0,.741f,t),e=S(.85f,1.f,t);
 float z=mix(4210.f,1410.f,m)+221*e;
 V eye(-473+348*m,1186+348*m,z),target(-102+93*m,1265+343*m,0);
 s.cam=View(s.W,s.H,eye,target,.91f+.30f*m,V(-.141f+.083f*m,1,0));
 s.shadows(1480,{-2510+3130*t,2921,3649},{0,1340,0},1.09f);
 station(s);
 for(int j=0;j<2;j++)for(int i=-6;i<=6;i++)passer(s,t,i,j);
 lovers(s,t);passer(s,t,0,0,true);
 s.expose([&](Surface a,int x,int y){return print(s,a,-.22f+.82f*t);});
 rain(s);s.contact(87,.53f);
 s.lens([&](int x,int y,float q){return (2.02f+m*4.13f)*(1-q*(z-90));},14,17);
 s.flare(.106f,10);
 for(int j=0,i=0;j<s.h;j++)for(int k=0;k<s.w;k++,i++){
  float p=s.color[i].x;float v=1-.43f*(sq(k/float(s.w)-.5f)+sq(j/float(s.h)-.5f));
  p=pos((p-15)*1.19f);p=min(p,207+48*(1-expf(-pos(p-207)/48)));
  p=p*v+4+randpm(i, int(t*143+.5f))*4.3f;
  s.color[i]={p*.988f,p,p*1.025f};
 }
}
}
