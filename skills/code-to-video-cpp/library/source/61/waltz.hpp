#pragma once
#include "air.hpp"
namespace waltz{
using namespace cast;
using namespace air;
constexpr V ivory=rgb(0xffedce),silk=rgb(0xfff2e3),ribbon=rgb(0xdbb173),gold=rgb(0xb57434),black=rgb(0x121024),lapel=rgb(0x302239),scarlet=rgb(0xec151b),sole=rgb(0xf9eee0),blue=rgb(0x152546),skin=rgb(0xf2b88f),bulb(493,347,165);
inline V floorPoint(float t){
 float q=S(-.103f,.698f,t);
 return {-618+671*q,0,-1321+1061*q};
}
inline float turn(float t){return -1.96f+2.074f*S(-.106,.673,t)+.034f*sn(t*11);}
inline Frame position(int k,float t){
 float d=k?1:-1;
 Frame room=pose(floorPoint(t),turn(t));
 return room.child(pose({d*261+(k?72*S(.452,.673,t):0),0,-d*58},-d*pi*.5f));
}
constexpr float pad=132.f;
inline float transfer(float t){return S(.679f,.788f,t);}
inline float point(float t){return window(.794f,.886f,.913f,.998f,t);}
inline float push(float t){return window(.716f,.797f,.843f,.952f,t);}
// Offsets to the eight alternating floor marks per dancer. Keep the two
// rectangular soles apart along their shared lateral axis throughout the turn.
constexpr V marks[]={
 V(-4.4f,0,-0.2f), V(-126.6f,0,-33.7f), V(-60.7f,0,246.8f), V(0.0f,0,0.0f),
V(0.0f,0,0.0f), V(4.4f,0,-0.1f), V(64.3f,0,-90.1f), V(0.0f,0,0.0f),
V(155.1f,0,3.7f), V(68.5f,0,-32.9f), V(-0.0f,0,-0.1f), V(-2.1f,0,-21.8f),
V(-0.8f,0,-0.0f), V(-108.1f,0,104.4f), V(-17.1f,0,63.1f), V(2.2f,0,21.9f),
};
inline Frame foot(int k,float d,float t){
 V p{};float yaw0=0;bool first=true;
 float offset=d<0?.111f:0;
 float leave=0;
 for(int n=-1;n<3;n++){
  float a=n*.221f+offset,b=a+.105f;
  if(n==2&&d<0){a=.554f;b=.687f;}
  Frame q=position(k,clamp(b+.04f,0.f,.724f));
  V target=q(d*(k?61:95),0,(n%2==0?39:-17)+d*(n==2?39:12));
  if(!k&&n==2)target=q(d*93,0,d<0?17:-128);
  target+=marks[8*k+4*(d>0)+n+1];
  float yaw1=turn(clamp(b+.04f,0.f,.724f))+(k?pi:0)+d*.11f;
  float amount=first?1:S(a,b,t);
  p=mix(p,target,amount);yaw0=mix(yaw0,yaw1,amount);
  if(n<3&&t>a&&t<b)leave=sn(pi*lin(a,b,t));
  first=false;
 }
 // Keep the supporting corner exactly fixed in world space. Heel strike
 // precedes the front plant. Only then can the back shoe roll off its toe.
 p.y+=67*leave;
 float strike=(!k&&d<0)?.157f*window(.585f,.687f,.687f,.735f,t):0;
 float front=(!k&&d<0)?point(t):0;
 float back=(!k&&d>0)?push(t):0;
 float a=strike+.106f*leave-.338f*front-.399f*back;
 float yawDelta=front*.086f;
 float free=(!k&&d>0)?window(.787f,.842f,.858f,.934f,t):0;
 p+=yaw(V(88*free,49*free,-3*free),yaw0);
 Frame shoe=pose(p,yaw0+yawDelta,0,a);
 float hinge=a<=0?pad:-pad;
 shoe.p+=yaw(X*hinge,yaw0)-shoe.x*hinge;
 return shoe;
}
inline void trainer(Film&s,Frame f){
 Local step(s,f);
 // A compact high top. Rubber foxing, ribbed outsole, padded quarter and tongue.
 s.lathe({},{{.01f,.1f,.01f},{pad,0,48},{144,7,53},{151,19,55},{150,30,54},{126,37,45}},sole,CREAM,68,0,7,.7f);
 s.lathe({},{{pad,.05f,48.5f},{143,6.25f,53.4f}},rgb(0x512327),CLOTH,68,0,7,.69f);
 s.lathe({},{{151,17,55.5f},{152,21,55.5f}},scarlet*.71f,CLOTH,66,0,8,.7f);
 s.lathe({},{{141,31,51},{144,48,49},{121,66,45},{66,81,41},{33,85,39}},scarlet,CLOTH,64,0,8,.71f);
 s.lathe({-56,0,0},{{76,29,49},{84,74,51},{79,116,49},{69,148,48},{66,164,47},{53,165,38},{51,145,37}},scarlet,CLOTH,56,0,7,.68f);
 s.lathe({-56,0,0},{{64,155,47},{66,165,48},{61,171,47},{37,169,37},{35,154,33}},scarlet*.89f,CLOTH,52,0,7,.66f);
 s.lathe({-56,0,0},{{72,144,49},{70,150,49}},sole,CREAM,44,0,7,.68f);
 s.egg({97,45,0},{54,23,45},sole,CREAM,36,16);
 auto tongue=[&](float u,float v){
   return V(8+87*u-8*v*v,149-82*(1.4f*u-.4f*u*u)-8*v*v,(35-5*u)*v);
 };
 s.grid(26,17,CLOTH,scarlet*.82f,117,74,[&](float u,float v){return tongue(u,2*v-1);});
 for(float d:{-1.f,1.f}){
  // Cut the sloping quarters to meet the tongue. Keep the stitching on that last.
  auto upper=[&](float u,float v){
    V a=tongue(u,d),b=V(-69+164*u,49-7*u,d*(51-7*sq(u)));
    V r=mix(a,b,v); r.z+=d*8*sn(pi*v);
    return r;
  };
  s.grid(24,13,CLOTH,scarlet,157,85,upper);
  for(int j=0;j<2;j++)s.thread([&](float u){return upper(u,.056f+j*.044f)+Z*d;},.83f,ivory,CLOTH,33,5);
  for(int j=0;j<2;j++)s.thread([&](float u){return V(-116+216*u,42+3*j+2*sn(pi*u),d*(52-7*sq(2*u-1)));},.77f,ivory,CLOTH,32,6);
  for(int i=0;i<6;i++){
   float f=.063f+.153f*i;
   V p=tongue(f,d);
   s.egg(p,{5,5,5},gold,METAL,15,10);
   s.egg(p+Z*d*3.f,{3,3,3},black,STEEL,9,6);
   if(i<5)s.thread([&](float u){return tongue(f+.153f*u,d*(1-2*u))+Y*(4+2.7f*sn(pi*u));},2.7f,sole,CLOTH,16,8);
  }
  V knot=tongue(.04f,0)+Y*6;
  float swing=(4+7*g(s.t,.868f,.1f))*sn(s.t*32+d);
  s.thread([&](float u){return cubic(knot,V(9,192,64*d),V(66,140+swing,77*d),knot,u);},2.9f,sole,CLOTH,26,7);
  s.thread([&](float u){return cubic(knot,V(28,176,d*33),V(19,123,d*57),V(43+swing,78,d*(55+2*sn(32*s.t))),u);},2.6f,sole,CLOTH,24,7);
  for(int j=0;j<53;j++){
   float x=-124+4.7f*j;
   float z=55*powf(1-powf(abs(x/148),2.86f),.35f);
   s.pipe({x,6,d*(z-2)},{x,14,d*z},.86f,.81f,ivory*.85f,CREAM,5);
  }
  // Two crossed stems and five gold leaves on the quarter.
  for(int j=0;j<2;j++){
    auto stem=[&](float u){
      return V(-85+19*j+(18-19*j)*u+12*sn(pi*u),63+58*u,d*(52.6f-3*u*u));
    };
    s.thread(stem,1.05f,ribbon,CLOTH,21,6);
    for(int k=0;k<4;k++){
     float sign=(k%2?-1:1);
     V p=stem(.18f+.21f*k);
     s.grid(12,3,SILK,k%2?ivory:ribbon,18,6,[&](float u,float v){
      return p+V(sign*(12*u+4*(2*v-1)*sn(pi*u)),14*u-3.5f*(2*v-1)*sn(pi*u),d*1.01f*sn(pi*u));
     });
    }
  }
 }
}
inline V weight(bool bride,float t){
 float load=transfer(t);
 return V((bride?47:-88)*load,0,(bride?-1:1)*(-77+132*load+39*point(t))*S(.44f,.65f,t));
}
inline float boneLength(bool bride){return bride?381.f:414.f;}
inline float bodyHeight(float t){
 float phase=sn(t*27-1.16f);
 float lift=24*phase*(1-S(.585,.679,t))-49*window(.665,.735,.746,.825,t)+39*point(t);
 float drop=0;
 for(int k=0;k<2;k++){
  Frame a=position(k,t);
  Frame chest=a.child(pose(weight(k,t)+V(0,(k?1122.f:1216.f)+lift,0),0,.036f,-.028f*phase));
  for(float side:{-1.f,1.f}){
   V hip=chest(0,-294,0)+a.x*side*78;
   V ankle=foot(k,side,t)(-56,k?93.f:140.f,0);
   V span=hip-ankle;
   float limit=sqrt(pos(sq(boneLength(k)*2-1)-sq(span.x)-sq(span.z)));
   float correction=span.y-limit;
   drop=.5f*(drop+correction+sqrt(sq(drop-correction)+77));
  }
 }
 return lift-drop;
}
inline void couple(Film&s,float t){
 float phase=sn(t*27-1.16f);
 float lift=bodyHeight(t);
 Frame floor=pose(floorPoint(t),turn(t));
 V clasp=floor(-17+31*sn(10*t),1327+lift+29*sn(18*t),436-31*sn(11*t));
 for(int k=0;k<2;k++){
  bool bride=k;float d=k?1:-1;
  Frame a=position(k,t);
  V rock=weight(bride,t);
  Frame chest=a.child(pose(rock+V(0,(bride?1122.f:1216.f)+lift,0),0,.036f,-.028f*phase));
  V hips=chest(0,-294,0);
  V leg[2][3];
  for(float side:{-1.f,1.f}){
    Frame boot=foot(k,side,t);
    V hip=hips+a.x*side*78,ankle=boot(-56,bride?93.f:140.f,0);
    V knee=bone(hip,ankle,a.z+side*(bride?.53f:.08f)*a.x,boneLength(bride),boneLength(bride));
    auto path=leg[side>0];path[0]=a.inverse(hip);path[1]=a.inverse(knee);path[2]=a.inverse(ankle);
    if(!bride)trainer(s,boot);
    else s.egg(boot(12,44,0),{119,41,52},ivory,SILK,14,9,boot);
    legs(s,hip,knee,ankle,bride?skin:black,bride?63:73,CLOTH,21,bride?0.f:.29f);
  }
  if(bride){
    Local skirt(s,a);
    auto cloth=[&](float u,float v){
     float b=tau*u+.324f*sn(6*t)*sq(1-v),c=cs(b),w=sn(b);
     float ripple=sn(21*b+v*3+sn(b*4))+ .31f*sn(37*b+v*7);
     float r=128+315*powf(1-v,1.47f)+39*(1-v)*ripple+74*g(v,.441f,.235f)*pos(c);
     float height=36+(922+lift)*v+(1-v)*(14*ripple+14*sn(3*b+t*13)+24*point(t));
     float aspect=c>0?.71f:1.14f;
     // Support each pleat with a smooth envelope around the two bent legs.
     for(auto limb:leg){
      float f=lin(limb[0].y,limb[2].y,height);
      float joint=lin(limb[0].y,limb[2].y,limb[1].y);
      float spread=f<joint?lin(0,joint,f):lin(1,joint,f);
      V q=mix(limb[0],limb[2],f)+(limb[1]-mix(limb[0],limb[2],joint))*sn(.5f*pi*spread);
      q-=rock*S(0,.95f,v);
      float along=q.x*w+q.z*c/aspect,across=q.x*c-q.z*w/aspect;
      float need=along+88+16*sn(21*b+v*3+sn(b*4))-.0017f*across*across;
      need*=S(1,.79f,v);
      r=.5f*(r+need+sqrt(sq(r-need)+484));
     }
     float train=251*sq(1-v)*pos(-c);
     return V(r*w,height,r*c*aspect-train)+rock*S(0,.95f,v);
    };
    s.grid(192,34,SILK,[&](float u,float v){return Point(cloth(u,v),ivory,u*2119,v*938);},true);
    for(int i=0;i<4;i++)s.thread([&](float u){return cloth(u,.014f+i*.024f);},i?3.2f:9.f,i%2?ribbon:silk,CLOTH,188,6);
    for(int i=0;i<55;i++)s.thread([&](float u){return cloth((u+i)/55.f,.056f+.049f*sn(pi*u))+Y*3;},2.5f,ribbon,CLOTH,9,5);
  }
  {
   Local torso(s,chest);
   s.lathe({},{{bride?110.f:161.f,bride?-188.f:-342.f,bride?86.f:132.f},{bride?125.f:146.f,bride?-149.f:-191.f,102},{bride?119.f:157.f,-126,99},{182,92,128},{bride?169.f:217.f,204,124},{bride?142.f:193.f,263,99},{57,296,43}},bride?ivory:black,bride?SILK:CLOTH,46,2,9);
   if(bride){
    s.lathe({},{{166,176,129},{171,222,116},{156,256,103},{61,301,55}},skin,FACE,38);
    s.lathe({},{{135,-172,113},{140,-128,115},{142,-105,114}},ribbon,SILK,36);
    for(int i=-11;i<=11;i++)s.egg({106*sn(i*.135f),236+21*abs(i)*.17f,121*cs(i*.135f)},{8,8,8},ivory,GEM,8,6);
   }else{
    s.grid(21,13,CREAM,ivory,193,339,[&](float u,float v){
     float x=174*(u-.5f)*v;return V(x,-29+292*v,137-32*v*v-11*sq(u-.5f));
    });
    for(float e:{-1.f,1.f}){
     s.grid(17,11,SILK,lapel,89,271,[&](float u,float v){return V(e*(78+73*u)*v,-92+371*v,138-43*u*u-14*v*v);});
     s.egg({e*24,224,124},{27,17,19},black,SILK,18,10);
     for(int i=0;i<3;i++)s.egg({0.f,-48.f-74*i,122-i*9.f},{8,8,6},gold,METAL,12,7);
     s.grid(17,18,CLOTH,black,131,420,[&](float u,float v){return V(e*(132*u+23),-73-419*v,-93-88*v+44*sq(u));});
    }
   }
  }
  Frame skull=chest.child(pose({0,395,32},(-d)*-.126f,bride?-.21f:.207f,.08f*sn(7*t)*d));
  Player p{s,skull,chest(0,241,0),floor(-189*d,bride?1609:1494,0)};
  p.skin=skin;p.age=bride?.08f:.26f;p.wide=bride?-.21f:.87f;p.makeup=bride?.94f:.08f;p.smile=.72f+.21f*sn(t*11);p.light=true;p.blink=window(.172,.219,.231,.26,t);p.neck();
  {
   Local head(s,skull);
   p.head();coiffure(s,bride,bride?rgb(0x8f542f):rgb(0x35202b),3*sn(t*11),1);
   if(bride){
    s.egg({0,63,-82},{58,61,54},rgb(0x613526),HAIR,15,10);
    for(int j=-5;j<=5;j++)s.egg({73*sn(j*.297f),97,57*cs(j*.297f)},{17,14,16},ivory,GEM,10,7);
    s.grid(47,30,SILK,silk,412,608,[&](float u,float v){
      return V((u-.5f)*(181+294*v),73-566*v,-81-312*v+26*sn(31*u+v*4+t*9));
    });
   }
  }
  for(float side:{-1.f,1.f}){
   bool near=side*d>0;
   V sh=chest(side*166,209,0),wrist=near?clasp+floor.dir({d*68,-11,-d*17}):floor(-255*d,bride?1367:1197,-169);
   V e=sleeve(s,sh,wrist,near?floor.dir({d*.43f,-.91f,.46f}):-Z-Y*.52f,bride?skin:black,bride?43:65,bride?FACE:CLOTH,true,291,262);
   V ahead=unit(wrist-e);
   hand(s,wrist,near?floor.dir({-d,.27f,0}):ahead,near?floor.z*d:Z,d,skin,near?.61f:.36f);
   if(bride){
    {Local sleeveTop(s,axis(sh,unit(e-sh),-a.z));
    s.lathe({},{{1,-53},{48,-44},{66,-31},{75,1},{72,42},{56,65},{46,76},{44,97}},ivory,SILK,52,5,13);
    s.lathe({},{{51,78},{49,92}},ribbon,SILK,32);
    for(int j=0;j<16;j++)s.thread([&](float u){float z=(j+u)*tau/16;return V(48*sn(z),91+12*sn(pi*u),48*cs(z));},2.3f,ivory,CLOTH,8,5);
    }
    s.pipe(wrist-ahead*23,wrist-ahead*9,32,32,ribbon,METAL,19);
   }else s.pipe(wrist-ahead*42,wrist,43,39,ivory,SILK,21);
  }
 }
}
inline float tread(float z){return -148*max(0.f,ceilf(z/333.f));}
inline void stairs(Film&s){
 s.grid(72,36,WAX,rgb(0x753e3a),9780,6050,[](float u,float v){return V(9780*(u-.5f),0,-6050*v);});
 for(int j=0;j<11;j++){
  float z=333.f*j,y=-148.f*j;
  if(j)s.grid(64,4,WAX,rgb(0x773746),10124,333,[&](float u,float v){return V(10124*(u-.5f),y,z-v*333);});
  s.grid(72,2,ARCH,lapel,10124,148,[&](float u,float v){return V(10124*(u-.5f),y-v*148,z);});
  s.grid(56,8,METAL,gold,10844,56,[&](float u,float v){return V((u-.5f)*10844,y-13+11*cs(v*tau),z+11*sn(v*tau));});
  for(int i=-12;i<=12;i++)s.egg({i*288.f+139,y-68,z+2},{13,13,14},bulb,LAMP,8,5);
 }
 for(int j=-4;j<=4;j++){
  Local hall(s,pose({j*1692.f,0,-3701}));
  s.box({0,2374,-621},{1896,5419,168},blue,WALL);
  for(int i=-2;i<=2;i++)s.box({i*283.f,1721,-487},{29,3473,263},gold,METAL);
  for(int i=0;i<5;i++)s.thread([&](float u){
    float r=614+46*i;
    return V(cs(pi*u)*r,2056+r*sn(pi*u),17*i);
  },27.f,i==1?bulb:gold,i==1?LAMP:METAL,59,7);
  s.lathe({842,0,0},{{219,0},{212,113},{145,189},{126,351},{91,1761},{135,1863},{202,1963},{203,2138}},ribbon,WAX,42,12,14);
  for(int i=0;i<8;i++)s.egg({0,2326+i*111.f,0},{18,27,19},bulb,LAMP,8,6);
  for(int i=0;i<12;i++){
   float a=i*tau/12;V p(374*cs(a),2045,341*sn(a));
   s.thread([&](float u){return bez(V(0,2221,0),p-Y*136,p,u);},13.f,gold,METAL,12,6);
   s.pipe(p,p+Y*122,10,10,ivory,CREAM);
   s.egg(p+Y*161,{21,42,21},bulb,LAMP,12,6);
   for(int h=0;h<3;h++)s.egg(p-Y*(51+h*55),{17,27,17},ivory,GEM,7,5);
  }
 }
}
inline V glaze(Film&s,Surface a,const Frame* feet){
 auto [p,n,c,v,u,w,m]=a;
 if(m==LAMP||m==GLINT)return c;
 V l=unit(s.light.f.p-p),soft=unit(V(.47f,.66f,.41f)),rim=unit(V(.34f,.51f,-.81f));
 float shade=s.pcf(p,5,1.76f),b=pos(dot(n,l)),fill=pos(dot(n,soft));
 float edge=1-dot(n,v),spec=shiny(dot(n,unit(v+l))),occlusion=1;
 if(m==CLOTH)c*=.981f+.068f*fBm2(u*.75f,w*.84f);
 if(m==WAX&&abs(n.y)>.74f){
  float plank=frac((p.x+.61f*p.z)/236);
  c*=.83f+.17f*S(.01,.04,plank);
  c+=V(93,61,41)*g(frac((p.x-p.z*.14f)/1521),.6f,.094f);
  c*=.985f+.061f*fBm2(p.x*.024f,p.z*.36f);
  if(abs(p.y)<.1f){
   for(int i=0;i<2;i++){
    V q=feet[i].inverse(p);
    float shape=sq(q.x/167)+sq(q.z/82);
    float contact=expf(-shape*shape-.043f*abs(q.y));
    float tipDistance=len(V(pos(abs(q.x)-120),abs(q.z),0));
    float shadow=(1-.655f*S(69,35,tipDistance)*expf(-.073f*abs(q.y)));
    occlusion*=shadow;
    c+=V(68,5,2)*g(q.z,71,84)*g(q.x,0,143)*g(q.y,0,83);
    c*=1-.62f*contact;
    if(q.y<=2) c*=1-.81f*S(1.15f,.59f,sq(q.x/155)+sq(q.z/66))*expf(-.16f*abs(q.y));
   }
  }
 }
 V col=c*(V(.32f,.26f,.37f)+V(.81f,.61f,.41f)*b*shade+V(.54f,.55f,.63f)*fill);
 col+=V(87,62,47)*(spec*shade+hill(edge)+.65f*pos(dot(n,rim)));
 if(m==SILK)col*=.881f;
 if(m==METAL||m==SILK||m==GEM)col+=V(149,110,61)*(gleam(dot(n,unit(soft+v)))+spec*.65f+.74f*shiny(dot(n,unit(v+rim))));
 return col*occlusion;
}
struct Bank{
 static constexpr int nx=121,nz=123;
 static constexpr float spacing=46;
 float h[nz][nx]{},flux[nz][nx]{};
 Bank(Film&s){
  for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)h[j][i]=275+42*sn(i*.21f+j*.064f);
  for(int k=0;k<int(156*s.t);k++){
   float t=k/156.f,open=s.control?0:S(.232f,.567f,t);
   V p0=foot(0,-1,t).p,p1=foot(0,1,t).p,p2=foot(1,-1,t).p;
   for(int j=1;j<nz-1;j++){
    float z=(j-61)*spacing;float speed=244+open*(4315*S(-1881,-104,z)+701*S(0,522,z));
    for(int i=1;i<nx-1;i++){
     float x=(i-60)*spacing;float kick=0;
     for(V p:{p0,p1,p2})kick+=sat(1-sq((p.x-x)/218)-sq((p.z-z)/158));
     float mean=.5f*(h[j][i+1]+h[j][i-1]);
     float advection=(h[j-1][i]*(speed-open*133*S(-1833,-1141,z)*S(104,-404,z))-h[j][i]*speed)/7180;
     flux[j][i]=advection+.069f*(mean-h[j][i])-.022f*kick*h[j][i];
    }
   }
   for(int j=1;j<nz-1;j++)for(int i=1;i<nx-1;i++)h[j][i]+=flux[j][i];
  }
 }
 float thickness(float x,float z) const{
  x=clamp(x/spacing+60,0.f,nx-1.01f);z=clamp(z/spacing+61,0.f,nz-1.01f);
  int i=int(x),j=int(z);float u=frac(x),v=frac(z);
  return mix(mix(h[j][i],h[j][i+1],u),mix(h[j+1][i],h[j+1][i+1],u),v);
 }
};
inline void spill(Film&s,float t,V eye){
 Bank sheet(s);float flow=s.control?0:S(.232,.58,t);
 Mist mist(s,38,eye.z+2832,69,3.69f);
 mist.transport([&](V p,V ray,float z)->Haze{
  float level=tread(p.z);
  if(p.y>level+544||p.y<level-36)return {{},0};
  float h=sheet.thickness(p.x,p.z)*(1+.319f*S(.611,.36,t));
  // The open edge drains the low layer first. Spill over the second
  // riser continues after the ballroom floor has cleared.
  float drain=flow*S(.515f,.689f,t)*S(-983,-374,p.z)*S(717,238,p.z)
        *S(1133,569,abs(p.x+139));
  h*=1-drain;
  if(h<1)return {{},0};
  float stream=flow*pos(t-.142f);
  float edge=p.z>0?expf(-frac(p.z/333.f)*4):0;
  float roll=.0021f*(p.z-stream*4851);
  float curl=sn(roll*4+p.y*.031f)*28;
  float crest=flow*edge*(.66f+.34f*sn(12*t+p.x*.015f+roll*.42f));
  V air((p.x+curl)*.0051f,p.y*.0082f+edge*1.23f+crest*1.6f,roll*2+edge*.82f*sn(p.y*.019f+9*t));
  float density=noise3.billow(air);
  float top=level+h+177*edge+crest*57+std::min(h,181.f)*density*1.03f;
  float thick=S(top+46,top-32,p.y)*S(level-33,level+7,p.y);
  float fog=thick*(.76f+density*.712f)*S(0,62,h);
  float lamp=frac((p.x+.21f*p.z)/1761);
  float light=s.visibility(p,11);
  V colour=mix(V(127,138,171),V(236,221,188),(.51f+.49f*light)*(.49f+.41f*pos(density)+.27f*g(lamp,.76f,.18f)));
  colour+=V(31,21,9)*(crest-.47f*density);
  return {colour,fog*(.0103f+.0027f*S(.595,.27,t))};
 });
 mist.print();
}
inline void reflection(Film&s,const Frame *feet,float movement){
 if(movement<.27f)return;
 // A second pinhole projection of both shoes into the lacquer, then mix
 // through the roughness of the floorboards. No reflection beyond the lip.
 Film mirror(s.w,s.h,1,s.t,'b');
 mirror.cam=s.cam;mirror.cam.lens*=.5f;mirror.cam.w2*=.5f;mirror.cam.h2*=.5f;
 mirror.def={};mirror.F={V{},X,-Y,Z};
 for(int i=0;i<2;i++)trainer(mirror,feet[i]);
 mirror.expose([](Surface a,int,int){
   return a.c*(.61f+.32f*abs(a.n.z))*(1-S(18,169,-a.p.y));
 });
 auto reflected=mirror.blur(mirror.color,max(1,int(s.w*.0046f)),2);
 float shine=S(.27,.81,movement);
 for(int j=0,l=0;j<s.h;j++)for(int i=0;i<s.w;i++,l++){
  if(s.z[l]<=0)continue;
  V p=s.cam.f.p+s.ray(s.ss*(i+.5f),s.ss*(j+.5f))/s.z[l];
  if(abs(p.y)>.65f||p.z>0)continue;
  V r=reflected[l];s.color[l]+=r*(shine*.211f);
 }
}
inline void act(Film&s){
 float t=s.t,move=S(.221,.821,t);
 V root=floorPoint(t);
 V target=mix(root+V(0,932,0),V(-122,104,-199),move)-Y*(232*g(t,.576f,.102f));
 V eye=mix(V(-1548,1388,3938),V(-253,257,549),move)-Y*(311*g(t,.566f,.128f));
 s.cam=View(s.W,s.H,eye,target,1.231f-.414f*move);
 s.def=blue;s.shadows(1377,{-1611,2628,1139},target,.91f+.53f*move);
 stairs(s);couple(s,t);
 Frame feet[]={foot(0,-1,t),foot(0,1,t)};
 s.expose([&](Surface a,int,int){return glaze(s,a,feet);});
 s.contact(53,.67f);reflection(s,feet,move);
 spill(s,t,eye);
 float focus=mix(len(target-eye),len(feet[0](39,58,31)-eye),S(.611,.754,t));
 s.lens([&](int x,int y,float q){return (4.3f+1.7f*move)*(1-q*focus);},18,15);
 s.flare(.108f,9,183);
 grade(s,{1.149f,1.108f,1.09f},.65f,2.21f,8);
}
}
