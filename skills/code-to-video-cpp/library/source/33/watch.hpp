#pragma once
#include "atelier.hpp"
#include "player.hpp"
namespace watch{
V abyss=rgb(0x0a1222),blue=rgb(0x15384b),teal=rgb(0x317575),gold=rgb(0xf5a336),pale=rgb(0xffefc2),tomato=rgb(0xcf4329),brown=rgb(0x552434);
void cap(Stage&s,Player&p){
 for(float d:{-1.f,1.f}){
   trace(s,{d*68,62,-2},{d*70,46,24},{d*69,27,26},{d*68,-16,18},10,1,abyss,HAIR,24,5);
   for(int i=0;i<4;i++)trace(s,{d*66,54,32.f-i*2},{d*68,44,33.f-i*2},{d*69,29,31.f-i},{d*69,-14.f+i*3,20},.8f,.2f,teal,LINE);
 }
 Local hat(s,pose({0,42,-8},0,.057f,-.069f));
 loft(s,{{-1,77,81},{6,78,83},{23,83,86},{30,87,91},{37,93,96},{45,94,97,0,3},{51,90,93,0,6},{61,66,76,0,6},{64,.1f,.1f}},blue,CLOTH,64,.91f);
 loft(s,{{1,79,84},{21,84,88}},abyss,LEATHER,62,.91f);
 for(float y:{1.f,21.f,41.f})torus(s,{0,y,y>30?2.f:0.f},y<5?80:y<25?85:94,y<5?85:y<25?90:97,y>30?1.8f:1.3f,teal,LINE,60);
 auto brim=[](float u,float v){
  float a=(u-.5f)*2.97f;
  return V((78+v*6)*sn(a),3-14*v*cs(a)+5*sq(sn(a)),(87+v*49)*cs(a));
 };
 s.grid(62,15,LEATHER,abyss,205,45,brim);
 for(float j:{.04f,.88f,1.f})s.tube(66,6,GOLD,j>.9f?gold:teal,[&](float u){return brim(u,j)+Y*.43f;},j>.9f?1.55f:.58f);
 for(float d:{-1.f,1.f}){
   s.egg({d*71,12,44},{6,6,6},gold,GOLD,12,9);
   for(int i=0;i<3;i++)trace(s,{d*72,12.f+i*2,44},{d*56,1.f+i*2,85},{d*22,4.f+i*2,93},{0,5.f+i*2,93},1,.8f,gold,GOLD,22,.25f);
 }
 Local badge(s,pose({0,24,90},0,.24f));
 s.egg({0,0,0},{13,17,3},gold,GOLD,28,12);
 s.egg({0,0,1.7f},{10,14,2},abyss,LEATHER,24,12);
 for(int i=0;i<8;i++){
   float a=tau*i/8;plank(s,{0,0,3.6f},{7*sn(a),9.5f*cs(a),3.6f},1.75f,1,gold,GOLD);
 }
 s.egg({0,0,4},{3.5f,4.6f,1.4f},tomato,GEM,14,7);
}
void watchman(Stage&s,float t){
 float lean=S(.18f,.63f,t),turn=S(.54f,.736f,t),smile=S(.656f,.858f,t);
 Player p{s};
 p.root={-45,-135,-21};
 p.skull=pose({-46+12*lean,-6+7*lean-3*smile,17*lean},.39f-.268f*turn,-.046f+.032f*sn(t*9)-.027f*smile,.017f+.077f*smile);
 p.gaze=mix(V(280,25,380),V(-14,0,530),S(.491f,.566f,t));
 p.makeup=0;p.open=.826f+.15f*turn;p.frown=.83f-.66f*smile;p.arch=-.1f+.31f*smile;p.aside=-.21f*smile;
 p.age=1.5f;p.wide=.51f;p.leanness=.56f;p.bridge=1.2f;
 p.wink=window(.757f,.796f,.872f,.926f,t);
 p.blink=.985f*g(t,.277f,.021f);
 p.smile=.85f*smile;p.laugh=.058f*smile;
 p.skin=pale;p.iris=blue;p.rouge=tomato;p.sclera=pale;p.flush=gold;p.brow=abyss;
 p.neck(1.18f);
 {
  Local head(s,p.skull);
  p.head();cap(s,p);
  for(float d:{-1.f,1.f}){
    for(int i=0;i<3;i++)s.tube(14,5,LINE,brown,[&](float u){float x=d*(21+25*u),y=-8-2.7f*i-1.9f*sn(pi*u)+p.smile*u*1.7f;return p.front(x,y,.52f);},[&](float u){return .54f*sn(pi*u);});
    for(int i=0;i<3;i++)s.tube(22,6,LINE,brown,[&](float u){float x=d*(18.4f+1.8f*i+17*u),y=-31-23*u+smile*3*u;return p.front(x,y,.66f);},[&](float u){return (.94f-.25f*i)*sn(pi*u);});
    for(int i=0;i<6;i++)s.tube(14,6,HAIR,i%3==1?blue:abyss,[&](float u){float x=d*(1+28*u+1.1f*i),y=-37-1.15f*i-6*sn(pi*u*.88f)+smile*4.2f*u;return p.front(x,y,4+2*sn(pi*u));},[&](float u){return (.9f+sn(pi*u)*1.55f)*(1-.92f*sq(u));});
    for(int i=0;i<11;i++){
      s.tube(12,5,LINE,blue,[&](float u){float x=d*(43+1.38f*i+5*u),y=-28-i*1.31f-9*u;return p.front(x,y,.84f);},[&](float u){return .43f*sn(pi*u);});
    }
  }
 }
 Local tunic(s,pose({-54,-126,-32},.148f));
 loft(s,{{-134,189,115},{-31,191,104},{0,163,93},{26,92,72},{35,54,51}},blue,CLOTH,46,.73f);
 loft(s,{{9,71,78},{41,59,63},{45,58,61}},abyss,LEATHER);
 torus(s,{0,37,0},60,66,1.7f,gold,GOLD);
 for(float d:{-1.f,1.f}){
   plane(s,{d*17,10,83},{d*73,34,36},{d*124,6,73},{d*42,-43,108},teal,CLOTH,7,3);
   trace(s,{d*124,6,74},{d*113,1,100},{d*57,-26,109},{d*42,-43,108},2,1,gold,GOLD);
   s.egg({d*71,-9,102},{8,8,4},gold,GOLD,16,8);
 }
}
void index(Stage&s,V tip,float rise,float angle){
 V joint=tip+V(-25,-16,8),knuckle=joint+V(-11,-32,2),wrist=knuckle+V(-13,-82,14);
 auto digit=[&](V a,V b,V c,V d,float r){
   s.tube(24,12,FACE,pale,[&](float u){return cubic(a,b,c,d,u);},[&](float u){return r*(1.04f-.29f*u+.059f*sn(u*tau*2));});
   s.egg(d,{r*.755f,r*.745f,r*.742f},pale,FACE,14,8);
 };
 V j=joint+V(-1,2,1);
 digit(knuckle+V(-2,-10,0),knuckle+V(0,10,3),j-Y*8,j,10.3f);
 digit(j-Y*5,j+V(2,11,0),tip+V(-11,-2,1),tip,9.9f);
 s.egg(tip+V(-5,1,5.6f),{7,4.2f,1.9f},brown,LINE,16,9,pose({},.02f,-.01f,.39f));
 {
  Local l(s,axis(wrist,knuckle-wrist));
  loft(s,{{-11,23,17},{8,26,19},{23,30,20,-4},{52,36,25,-8},{66,31,21,-9},{75,22,16,-6},{82,4,7,1}},pale,FACE,24);
 }
 for(int i=0;i<3;i++){
  V a=knuckle+V(-14-i*12,-12-i*9,3-i*3);
  V b=a+V(-1,24-i*2,5);
  V c=a+V(13,11,28);
  digit(a-Y*8,b+Y*7,b+V(12,6,15),c,10.2f-i*.71f);
  digit(c,c+V(2,-7,1),c+V(-1,-13,-1),c+V(-5,-17,-8),8.f-i*.43f);
 }
 digit(wrist+V(16,16,3),wrist+V(38,42,9),knuckle+V(22,-10,27),knuckle+V(6,-6,24),14);
 spindle(s,wrist,wrist+V(-21,-118,7),33,54,abyss,CLOTH,18,8);
 spindle(s,wrist,wrist+V(-3,-18,2),31,33,pale,SHIRT,21);
}
void run(Stage&s){
 float t=s.t,move=S(.254f,.683f,t),rise=S(.024f,.275f,t),ease=S(.56f,1,t);
 float phi=-.403f+1.481f*move+.09f*g(t,.657f,.039f);
 V locator={124,6,75};
 s.cam=View(s.W,s.H,{1-28*ease,2,477-42*ease},{0-13*ease,-5+6*ease,10},1.02f+.071f*ease);
 V light={1,.19f,.64f};
 watchman(s,t);
 V tip=locator+roll(V(-23,7,0),phi)+V(-14,-159,25)*(1-rise);
 index(s,tip,rise,phi);
 int blade=s.tri.size();
 for(int j=-8;j<9;j++){
   Local slat(s,pose(locator+V(0,j*47,-123),0,0,phi));
   block(s,{},V(46,2.9f,246),blue,WOOD);
   for(float x:{-22.6f,22.6f})block(s,{x,0,0},V(1,3,249),pale,EDGE);
 }
 for(int i:{1,2}){
   float z=75.f-i*20;
   s.stick({124,-290,z},{124,290,z},1.36f,teal,CORD);
   for(int j=-8;j<9;j++){V o=locator+V(0,47*j,-i*20);s.egg(o,{3.4f,4,3.4f},gold,GOLD,10,6);}
 }
 block(s,{178,0,-41},{5,595,444},gold,LAMP);
 block(s,{-150,0,-173},{672,594,4},blue,WALL);
 for(int i=0;i<13;i++)block(s,{-420.f+i*42,-2,-146},{6,520,6},teal,BRICK);
 for(int i=0;i<11;i++)block(s,{-201,-220.f+i*44,-151},{481,6,5},teal,BRICK);
 for(int i=0;i<5;i++)block(s,{-293+19.f*i,-5,-142},{7,539,2},teal,BRICK);
 V pivot={-42,21,12};
 s.shadows(1240,pivot+light*820,pivot,2.84f);
 s.endTri=blade;
 s.develop([&](Surface a,int x,int y){
   V n=a.n,p=a.p;
   float l=dot(n,unit(light)),r=dot(n,unit(V(-1,.1f,-.31f)));
   float line=rim(s,x,y,3,.009f);
   float shadow=s.visibility(p,2.9f);
   float z=p.z+.64f*(124-p.x);
   float beam=(p.y+.19f*(124-p.x)-6.f);
   float span=23*abs(sn(phi)-.19f*cs(phi))+1.45f*abs(cs(phi)+.19f*sn(phi));
   float off=pd(beam/47)*47-span;
   float vis=s.control?1:S(-.2f,.4f,off);
   float exposed=vis*S(.28f,.47f,shadow)*S(.024f,.077f,l);
   V c=abyss;
   switch(a.mat){
    case WALL:case BRICK:{
     c=a.mat==WALL?blue*.71f:abyss;
     if(a.mat==WALL)c=mix(c,teal*.79f,vis*.51f);
     return c;
    }
    case LAMP:return gold;
    case WOOD:case CORD:return l>.42f?gold:mix(abyss,blue,S(-.53f,.3f,l));
    case EDGE:return pale;
    case FACE:
     c=mix(abyss,blue,S(-.23f,-.13f,l)*.89f);
     c=mix(c,teal,S(.31f,.4f,l)*.72f*shadow);
     c=mix(c,pale,exposed);
     if(r>.53f&&dot(a.view,n)<.54f&&p.x<-65)c=mix(c,tomato,.83f);
     if(!s.control&&off<0&&off>-.98f&&shadow>.45f&&l>0)c=gold;
     if(line>.59f)c=abyss;
     return c;
    case EYE:{
     float iris=sqrt(sq(a.u)+sq(a.v));
     c=iris>.99f?pale:iris>.54f?rgb(0xc87728):abyss;
     if(iris>.85f&&iris<1.03f)c=abyss;
     return c*(.68f+.32f*vis);
    }
    case GLINT:return pale;
    case GOLD:return mix(rgb(0xc76025),pale,vis*.84f);
    case LIPS:return mix(brown,tomato,.21f+.79f*exposed);
    case LASH:case LINE:case HAIR:return mix(abyss,blue*.7f,exposed*.55f);
    case GEM:return tomato;
    case SHIRT:case CREAM:return mix(teal,pale,exposed);
    default:c=a.c*(.57f+.59f*S(.06f,.14f,l));if(exposed>.49f)c=mix(a.c,teal,.88f);
   }
   if(r>.78f)c=gold;
   return mix(c,abyss,line*.7f);
 });
 tooth(s,4.8f,2.8f,.088f);
}
}
