#pragma once
namespace Question {
// The drum, shackle and beam all share the same hanging frame at pickup.
enum{BOOM=1160,RIM,ENAMEL,HOOK,FIELD,WHARF,LAMPBLACK,SEA,HAZE,CRATE,DIAL,ALLOY};
const V blue=rgb(0x13212d),tar=rgb(0x090f16),marine=rgb(0x173849),silver=rgb(0xbac7cb),pearl=rgb(0xffedd0),yellow=rgb(0xffc442),gold=rgb(0xe29332),tangerine=rgb(0xff5812),red=rgb(0xae2b12),peach=rgb(0xffad4c),cream=rgb(0xffe6ac),sea=rgb(0x177987);
const V anchor={0,6.049f,0};
const float rod=.071f,hoop=1.422f,radius=1.041f;
const M attachment=ry(-.615f),door=ry(.389f);
const V sunlight=norm({.268f,.128f,-1});
float time;
V background(Stage&d,float x,float y){
 V ray=norm(d.cam.axes*V{x-d.rw*.5f,d.rh*.5f-y,-d.cam.focal});
 float h=ray.y,theta=ray.x;
 float r=len(ray-sunlight);
 V haze=mix(rgb(0xfcb990),rgb(0xffe0af),s(-.02f,.116f,h));
 V sky=mix(haze,rgb(0x69a7b1),s(.104f,.354f,h));
 float clouds=noise2(5.11f*theta-time*.001f,h*45)+.329f*noise2(theta*13,h*175);
 sky=mix(sky,pearl,s(.331f,.948f,clouds)*pulse(.005f,.065f,.23f,.327f,h)*.43f);
 return sky+V{256,179,102}*(.414f*expf(-r*9)+ink(r-.032f,.001f));
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==SEA){
  float a=p.x*.706f,b=p.z*2.987f;
  float wave=.581f*noise2(a+time*.011f,b+time*.034f)+.31f*noise2(a*3.146f+3.61f,2.716f*b-time*.052f);
  float dist=s(6,61,z-d.focus);
  float ripple=sin(a*4+b*3+wave*13+time*.118f);
  float trace=gauss((e.x+.253f+wave*.037f)/.103f);
  V h=mix(rgb(0x185065),rgb(0x59a5a8),.546f+.278f*wave+.179f*ripple);
  h=mix(h,rgb(0xffb17b),sat(trace*(.244f+.581f*wave)+dist*.38f));
  return h+V{328,232,139}*s(.33f,.592f,wave)*(.23f+2.29f*trace);
 }
 if(m==HAZE)return mix(c,rgb(0xfbba8d),s(6,62,z-d.focus)*.704f);
 if(m==WHARF){
  float u=p.x*1.482f,v=p.z*.228f;
  float salt=noise2(p.x*6.83f,p.z*11.618f)+.417f*noise2(p.x*42,p.z*38);
  float plank=ink(abs(frac(u)-.5f)-.013f,.009f);
  float wet=gauss((p.x-.123f)/1.614f);
  c=mix(rgb(0x573c35),rgb(0x966451),.477f+.18f*salt+.18f*noise2(u*31,v*4.913f));
  c=c*(1-.541f*plank);
  float mask=gauss((p.x-.018f)/1.063f)*gauss(p.z/.773f);
  return c*((.726f+.417f*d.shade(p,n))*(1-.677f*mask*s(30,0,d.frame-65)))+V{56,38,24}*s(.23f,.653f,salt)*(wet+.217f);
 }
 if(m==BOOM||m==RIM||m==HOOK){
  float grit=noise(p*12.717f);
  float fleck=s(.551f,.835f,noise(p*44))*s(.077f,.78f,grit);
  float sh=d.shade(p,n),a=d.ao(x,y,n,z);
  float patina=1+.053f*grit-.39f*fleck;
  V li=c*((.731f+.211f*n.y+.233f*dot(e,n)+.279f*sat(dot(n,d.lamp))*sh)*(.547f+.453f*a)*patina);
  if(m==BOOM){
   float u=uv.x/1.06f;
   float seam=ink(abs(frac(u)-.5f)-.007f,.006f);
   float stud=ink(hypot2(abs(frac(u)-.5f)-.073f,(abs(uv.y)-.625f)*.83f)-.018f,.008f);
   li=li*(1-.38f*seam-.333f*stud);
  }
  float gloss=pow16(sat(dot(norm(e+d.lamp),n)));
  return li+V{155,127,104}*(.63f*gloss*sh+.171f*pow4(1-dot(n,e)))+gold*(.155f*sat(n.x));
 }
 if(m==DIAL){
  float r=hypot2(uv.x,uv.y);
  float a=atan2f(uv.y,uv.x)/tau;
  float t=frac(72*a);
  float tick=ink(abs(t-.5f)-.071f,.034f);
  float major=ink(abs(frac(12*a)-.5f/6)-.021f,.009f);
  c=mix(tar,cream,sat(s(.331f,.338f,r)*tick+s(.298f,.308f,r)*major)*s(.407f,.394f,r));
  if(r<.13f)c=gold;
  m=ENAMEL;
 }
 if(m==CRATE){
  float wave=frac((uv.x-.92f*uv.z)*4.596f);
  c=c*(.823f+.169f*s(.083f,.192f,wave)*s(.947f,.781f,wave));
  m=MATTE;
 }
 if(m==ENAMEL||m==ALLOY||m==LAMPBLACK){
  float sh=d.shade(p,n),a=d.ao(x,y,n,z);
  V r=reflect(-e,n);
  float rim=1-dot(e,n),stripe=pulse(.213f,.276f,.472f,.495f,r.y);
  float about=pulse(-.369f,-.331f,-.283f,-.241f,r.x)*s(.02f,.143f,r.y);
  V tint=mix(rgb(0x3b5667),rgb(0xffbb76),s(-.493f,.251f,r.x));
  float nl=sat(dot(n,d.lamp));
  float spec=pow16(pow4(sat(dot(norm(d.lamp+e),n))));
  V base=c*((.699f+.242f*n.y+.688f*nl*sh)*(.447f+.553f*a));
  float strength=m==LAMPBLACK?.164f:m==ALLOY?.677f:.298f;
  return base+tint*((.41f*sat(r.y)+.641f*stripe+1.034f*about+1.74f*pow4(rim))*a*strength)+V{247,171,87}*(spec*.941f*sh);
 }
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void strongbox(Local h,float f){
 // A short cylindrical safe with a rolling door, dog bolts and a cast bail.
 Local a=h.child({0,-hoop,0},door);
 Local drum=a.child(O,rx(.5f*pi));
 drum.spin({{.0f,-.55f,0},{.74f,-.55f,0},{.926f,-.542f,0},{1.028f,-.456f,0},{radius,-.317f,0},{radius,.311f,0},{1.016f,.441f,0},{.931f,.5f,0},{.839f,.497f,0},{.021f,.487f,0}},tar,ENAMEL,91);
 for(float k:{-1.f,1.f}){
  a.ring(Z*(k*.296f),1.017f,.033f,marine,LAMPBLACK,{},83);
  a.ring(Z*(k*.355f),1.01f,.021f,gold,ALLOY,{},84);
 }
 a.rod(Z*.41f,Z*.546f,.933f,blue,ENAMEL,78);
 a.ring(Z*.547f,.916f,.036f,tar,ENAMEL,{},77);
 a.ring(Z*.571f,.797f,.019f,gold,ALLOY,{},70);
 a.rod(Z*.552f,Z*.598f,.77f,tar,LAMPBLACK,76);
 a.ring(Z*.598f,.687f,.017f,blue,ALLOY,{},70);
 for(int i=0;i<20;i++){
  V p=xy((i+.5f)*tau/20)*.863f+Z*.548f;
  a.rod(p,p+Z*.033f,.025f,silver,ALLOY,6);
 }
 for(float k:{-1.f,1.f}){
  Local lock=a.child({-.793f,k*.336f,.521f},rz(-k*.38f));
  lock.box(O,{.242f,.147f,.119f},blue,.028f,LAMPBLACK);
  lock.rod({0,-.124f,.026f},{0,.124f,.026f},.066f,gold,ALLOY,17);
  lock.rod({0,-.077f,.026f},{0,.078f,.026f},.077f,tar,ENAMEL,17);
 }
 a.rod(Z*.589f,Z*.677f,.449f,gold,ALLOY,72);
 a.rod(Z*.676f,Z*.692f,.412f,blue,DIAL,76);
 a.rod(Z*.688f,Z*.761f,.187f,blue,ALLOY,34);
 a.rod(Z*.748f,Z*.804f,.132f,peach,ALLOY,26);
 a.rod(Z*.803f,Z*.823f,.088f,blue,LAMPBLACK,8);
 Local wheel=a.child(Z*.751f,rz(.261f+.027f*sinf(.38f*f)*pulse(68,79,98,121,f)));
 for(int i=0;i<5;i++){
  V v=xy(tau*i/5+.213f);
  wheel.rod(v*.133f,v*.523f,.038f,gold,ALLOY,13,.024f);
  wheel.rod(v*.469f,v*.583f,.059f,peach,ALLOY,18,.072f);
  wheel.ell(v*.579f,gray(.071f),gold,ALLOY);
 }
 wheel.ring(O,.493f,.024f,gold,ALLOY,{},65);
 h.path({{0,-.446f,-.34f},{0,-.156f,-.34f},{0,-.042f,-.298f},{0,0,-.191f},{0,0,.191f},{0,-.042f,.298f},{0,-.156f,.34f},{0,-.446f,.34f}},rod,gold,ALLOY,15,31);
 for(float side:{-1.f,1.f})h.box({0,-.436f,.332f*side},{.357f,.142f,.254f},blue,.036f,ENAMEL);
 h.rod({0,.002f,-.215f},{0,.002f,.215f},rod+.004f,peach,ALLOY,18);
}
void block(Local b){
 // The short point of the open hook passes below the horizontal bar.
 vector<V> profile={{.0f,.578f,0},{-.019f,.463f,0},{-.176f,.331f,0},{-.261f,.151f,0},{-.233f,-.049f,0},{-.108f,-.136f,0},{.026f,-.149f,0},{.157f,-.092f,0},{.216f,.014f,0}};
 b.d.loft(HOOK,54,17,[&](float u){
  float r=(.083f+.027f*gauss((u-.229f)/.18f))*(1-.709f*s(.744f,1,u));
  return Vertex{b.at(through(profile,u)),mix(silver,pearl,s(.34f,.891f,u)),{r,.93f*r,r}};
 });
 b.ell({.215f,.012f,0},gray(.024f),pearl,HOOK);
 b.rod(Y*.423f,Y*.628f,.139f,blue,ENAMEL);
 b.rod(Y*.431f,Y*.477f,.159f,peach,ALLOY);
 b.rod(Y*.561f,Y*.64f,.138f,yellow,HOOK);
 Local q=b.child(Y*.787f,ry(.263f));
 q.rod(-Z*.177f,Z*.177f,.209f,tar,ENAMEL,39);
 for(float k:{-1.f,1.f}){
  q.rod(Z*(k*.122f),Z*(k*.178f),.25f,tangerine,HOOK,44);
  q.rod(Z*(k*.176f),Z*(k*.205f),.151f,blue,ENAMEL,36);
  q.rod(Z*(k*.197f),Z*(k*.224f),.066f,peach,ALLOY,6);
 }
 q.box({0,-.148f,0},{.334f,.156f,.343f},tangerine,.021f,HOOK);
}
struct Travel{ float lift,drop,drift,swing; };
Travel clock(float f){
 float lift=smooth5(64,115,f)*2.362f+.062f*sin(.242f*(f-110))*pulse(102,114,116,140,f);
 float drop=.964f-1.083f*s(0,18,f)+.993f*s(19,33,f)-1.002f*s(33,49,f)+.128f*s(55,64,f);
 float drift=-.196f-.984f*s(0,12,f)+.497f*s(10,21,f)-.663f*s(20,30,f)+.876f*s(30,47,f)+.47f*s(48,58,f);
 float swing=.307f*sinf(pos(f-72)*.154f)*expf(-.038f*pos(f-72))*s(72,86,f);
 return {lift,drop,drift,swing};
}
void haul(Stage&d){
 Local world{d};
 float f=d.frame;auto a=clock(f);
 float cable=anchor.y-radius-hoop-a.lift;
 M orientation=attachment*rz(a.swing);
 V axis=anchor-orientation*(Y*cable);
 V shackle=axis+attachment*V{a.drift,a.drop,0}-X*(.247f*pulse(0,10,22,39,f));
 float rock=.115f*sinf(f*.271f+.4f)*s(55,19,f);
 Local hook=world.child(shackle,orientation*rz(rock));
 Local load=world.child(axis,orientation);
 strongbox(load,f);block(hook);
 for(float k:{-1.f,1.f}){
  V p=anchor+attachment*(X*(.179f*k));
  V q=hook.at(ry(.263f)*V{.181f*k,.839f,0});
  world.bar(p+Y*.037f,q,.026f,blue,ENAMEL,9);
  world.bar(p+Y*.037f+Z*.017f,q+Z*.017f,.012f,silver,ALLOY,7);
 }
}

// A sweep of a chamfered square maintains the apparent stroke through the bend.
const vector<V> bent={
 {-3.139f,10.057f,0},{-3.042f,10.968f,0},{-2.632f,11.759f,0},{-1.934f,12.37f,0},
 {-1.043f,12.763f,0},{.041f,12.891f,0},{1.177f,12.771f,0},{2.113f,12.426f,0},
 {2.859f,11.763f,0},{3.159f,10.883f,0},{3.112f,10.037f,0},{2.151f,9.095f,0},
 {1.004f,8.478f,0},{.256f,7.876f,0},{.009f,7.089f,0},{0,6.049f,0}};
V sectionPoint(float u){
  if(!control)return through(bent,u);
  // Exact circular fillets keep the flange from folding at the right angles.
  constexpr float r=.944f,h=12.891f,x=-3.139f,y=10.057f;
  float a=h-r-y,b=a+r*pi*.5f,c=b-x-2*r,e=c+r*pi*.5f;
  float t=sat(u)*(e+h-r-anchor.y);
  if(t<a)return {x,y+t,0};
  if(t<b)return V{x+r,h-r,0}+xy(pi-(t-a)/r)*r;
  if(t<c)return {x+r+t-b,h,0};
  if(t<e)return V{-r,h-r,0}+xy(.5f*pi-(t-c)/r)*r;
  return {0,h-r-(t-e),0};
}
struct Rail {V p,normal;float arc;};
constexpr int sections=227;
Rail line[sections+1];
void jib(Stage&d){
 Local gantry{d};
 float length=0;
 for(int i=0;i<=sections;i++){
  float t=float(i)/sections;
  V p=sectionPoint(t);
  V n=norm(cross(sectionPoint(t+.00071f)-sectionPoint(t-.00071f),Z));
  if(i)length+=len(p-line[i-1].p);
  line[i]={p,n,length};
 }
 auto station=[](float u){return line[int(u*sections+.5f)];};
 auto point=[&](Rail a,float x,float z){return a.p+a.normal*x+Z*z;};
 // Orange web and two square flanges surround a recessed maintenance track.
 vector<V> section={{-.832f,-.779f,0},{-.772f,-.842f,0},{.772f,-.842f,0},{.832f,-.779f,0},{.832f,.766f,0},{.774f,.836f,0},{.661f,.836f,0},{.631f,.739f,0},{-.631f,.739f,0},{-.661f,.836f,0},{-.774f,.836f,0},{-.832f,.766f,0},{-.832f,-.779f,0}};
 for(int j=0;j<int(section.size())-1;j++){
  bool web=j==7;
  V color=web?tangerine:j==3||j==11?red:j==4||j==10?peach:tangerine;
  d.grid(web?BOOM:RIM,sections,1,[&](float u,float v){
   auto g=station(u);
   V loc=mix(section[j],section[j+1],v);
   return Vertex{point(g,loc.x,loc.y),color,{g.arc,loc.x,loc.y}};
  });
 }
 for(float k:{-1.f,1.f}){
  d.tube(RIM,sections,6,[&](float u){auto a=station(u);return point(a,k*.765f,.839f);},peach,.027f);
  d.tube(RIM,sections,5,[&](float u){auto a=station(u);return point(a,k*.641f,.742f);},red,.017f);
  d.tube(RIM,sections,7,[&](float u){auto a=station(u);return point(a,k*.839f,-.476f);},tangerine,.071f);
 }
 for(int j=0;j<2;j++){
  auto g=line[j?sections:0];
  V t=cross(Z,g.normal);
  Local end=gantry.child(g.p,M{g.normal,t,Z});
  end.box(O,{1.683f,.136f,1.69f},red,.029f,RIM);
  for(int k=-2;k<=2;k++){
   V p={k*.308f,(j?.176f:-.176f),.754f};
   end.rod(p,p+Z*.049f,.061f,red,RIM,6);
  }
 }
 float last=-.02f;
 for(int i=0;i<=sections;i++){
  auto g=line[i];
  if(g.arc-last<.46f)continue;
  last=g.arc;
  for(float k:{-1.f,1.f}){
   V p=point(g,.702f*k,.839f);
   gantry.rod(p,p+Z*.038f,.039f,red,HOOK,6);
  }
 }
 // Lower head with a pair of sheaves, cable slots and a striped carriage.
 Local tip=gantry.child(anchor);
 tip.box({0,.272f,0},{1.816f,.511f,1.826f},tangerine,.063f,RIM);
 tip.box({0,.083f,.906f},{1.769f,.134f,.061f},blue,.013f,ENAMEL);
 for(int j=-4;j<=4;j++){
  tip.box({.178f*j,.084f,.943f},{.084f,.139f,.018f},yellow,.007f,RIM,rz(-.451f));
 }
 for(float k:{-1.f,1.f}){
  tip.rod({.497f*k,.341f,.897f},{.497f*k,.341f,.961f},.114f,red,HOOK,28);
  tip.rod({.497f*k,.341f,.96f},{.497f*k,.341f,.979f},.057f,peach,ALLOY,6);
 }
 tip.box({0,-.079f,0},{.746f,.191f,.582f},blue,.064f,LAMPBLACK);
 Local hinge=gantry.child(bent.front());
 hinge.box({0,-.084f,0},{1.511f,.236f,1.447f},blue,.04f,ENAMEL);
 hinge.rod({0,.461f,.727f},{0,.461f,.876f},.329f,red,RIM,45);
 hinge.rod({0,.461f,.874f},{0,.461f,.917f},.233f,peach,HOOK,41);
 hinge.rod({0,.461f,.912f},{0,.461f,.955f},.129f,tangerine,HOOK,6);
}
void mast(Stage&d){
 Local base{d,{-3.139f,0,0}};
 base.rod({-.529f,.0f,-.351f},{-.529f,.346f,-.351f},1.219f,blue,ENAMEL,55,1.102f);
 base.rod({-.529f,.311f,-.351f},{-.529f,.641f,-.351f},1.057f,marine,LAMPBLACK,44);
 base.rod({-.529f,.629f,-.351f},{-.529f,.723f,-.351f},1.068f,peach,HOOK,49);
 for(float k:{-1.f,1.f}){
  for(float j:{-1.f,1.f}){
   V p={-.529f+k*.691f,.619f,-.351f+.63f*j},q={k*.375f,9.962f,.321f*j};
   base.beam(p,q,.161f,.201f,marine,.018f,MATTE,Z);
   for(int a=0;a<7;a++){
    V aa=mix(p,q,a/7.f),bb=mix(p,q,(a+1)/7.f);
    base.bar(aa,bb-X*(k*mix(1.381f,.782f,(a+1)/7.f)),.038f,marine,MATTE,6);
    base.bar(aa,aa-Z*(j*mix(1.26f,.642f,a/7.f)),.039f,blue,MATTE,6);
   }
  }
 }
 for(int i=1;i<=3;i++){
  float y=i*2.552f;
  base.box({-.52f+.053f*y,y,-.351f+.035f*y},{1.951f-.092f*y,.116f,1.903f-.089f*y},marine,.018f);
 }
 base.box({0,9.828f,0},{1.213f,.267f,1.229f},blue,.033f);
 // The operator's cab hangs from the left of the lattice tower.
 Local cab=base.child({-1.011f,6.918f,.245f});
 cab.box(O,{1.274f,1.31f,1.51f},marine,.069f,ENAMEL);
 cab.box({0,.179f,0},{1.291f,.748f,1.521f},rgb(0x438390),.038f,ENAMEL);
 for(float z:{-.745f,.746f})for(float x:{-.621f,0.f,.621f})
  cab.box({x,.167f,z},{.061f,.831f,.074f},marine);
 cab.box({0,.684f,0},{1.391f,.131f,1.701f},blue,.031f);
 cab.box({0,-.297f,0},{1.347f,.082f,1.592f},gold,.022f,HOOK);
 cab.rod({-.479f,.713f,0},{-.479f,.944f,0},.098f,red,HOOK,11);
 cab.ell({-.479f,.955f,0},{.092f,.085f,.092f},cream,LAMP);
 cab.bar({.517f,.419f,0},{.517f,1.382f,0},.019f,marine);
 cab.box({0,-.638f,0},{1.83f,.096f,1.877f},marine,.019f);
 for(float k:{-1.f,1.f}){
  for(float j:{-1.f,1.f})cab.bar({.89f*k,-.64f,.906f*j},{.89f*k,-.142f,.906f*j},.032f,blue);
  cab.bar({-.89f,-.142f,.906f*k},{.89f,-.142f,.906f*k},.027f,marine);
  cab.bar({.89f*k,-.142f,-.916f},{.89f*k,-.142f,.916f},.027f,marine);
 }
 for(float k:{-1.f,1.f})base.bar({-.514f+k*.179f,.7f,.369f},{-.699f+k*.179f,6.365f,.597f},.024f,marine);
 for(int j=0;j<=16;j++){
  float v=j/16.f;V mid=mix(V{-.514f,.7f,.369f},V{-.699f,6.365f,.597f},v);
  base.bar(mid-X*.169f,mid+X*.169f,.024f,marine);
 }
}

void tug(Stage&d){
 float f=d.frame;
 Local b{d,{2.74f+f*.041f,-.863f+.075f*sinf(.142f*f),-7.983f},ry(-.189f)*rz(.033f*sinf(f*.128f))};
 const vector<V> hull={{-2.186f,.591f,0},{-1.736f,-.111f,0},{1.417f,-.111f,0},{2.237f,.753f,0},{.745f,.546f,0},{-1.936f,.461f,0},{-2.186f,.591f,0}};
 b.d.grid(MATTE,36,1,[&](float u,float v){V a=through(hull,u);return Vertex{b.at(a+Z*((v-.5f)*1.713f)),a.y>.25f?marine:red,a};});
 b.box({0,.227f,0},{3.721f,.612f,1.661f},marine,.123f);
 b.path({{-2.016f,.367f,.863f},{-1.574f,.283f,.863f},{.142f,.324f,.863f},{1.489f,.409f,.863f},{2.213f,.668f,.861f}},.06f,cream);
 b.box({.327f,.924f,0},{1.623f,.843f,1.286f},pearl,.06f);
 b.box({.419f,1.392f,0},{1.419f,.466f,1.231f},marine,.022f,ENAMEL);
 for(int j=-2;j<=2;j++)b.box({.419f+.323f*j,1.381f,.621f},{.042f,.55f,.047f},pearl);
 b.box({.411f,1.666f,0},{1.711f,.147f,1.412f},peach,.035f,HOOK);
 b.rod({-.943f,.568f,0},{-1.216f,1.727f,0},.236f,red,MATTE,22);
 b.rod({-1.208f,1.691f,0},{-1.263f,1.863f,0},.272f,blue,MATTE,22);
 b.bar({.19f,1.69f,0},{.19f,2.435f,0},.029f,marine);
 b.bar({-.126f,2.164f,0},{.547f,2.164f,0},.031f,marine);
 for(int i=-1;i<=1;i++)b.ring({.984f*i,.365f,.883f},.181f,.066f,blue,LAMPBLACK,{},14,6);
 for(int i=0;i<14;i++){
  float a=frac(i*.128f+f*.019f);
  b.ell({-2.08f-3.355f*a,.014f,.722f+.669f*a*bipolar(i)},{.168f+.221f*a,.049f,.179f},mix(pearl,sea,a),MATTE,{},7);
 }
}
void harbour(Stage&d){
 Local b{d};
 d.grid(SEA,31,24,[&](float u,float v){return Vertex{{-100+200*u,-.841f,-89+101*v},sea,O};});
 for(int i=-23;i<24;i++){
  float h=1.776f+5.912f*rnd(i*191+17);
  V c=mix(rgb(0x4f6064),rgb(0x704949),rnd(i*47));
  b.box({i*2.612f,h*.5f-1,-39-7*rnd(i*3+29)},{3.736f,h,3.661f},c,0,HAZE);
  if(rnd(i+91)<.4f)b.rod({i*2.612f,h-1,-39},{i*2.612f,h+1.319f,-39},.266f,c,HAZE,7,.169f);
 }
 for(int j=-4;j<5;j++)if(j!=0){
  Local berth=b.child({j*10.777f+4*bipolar(j*3),-.693f,-26+.777f*j});
  V c=rgb(0x364759);
  float h=5.413f+3.347f*rnd(718+j);
  berth.box({0,.807f,0},{8.991f,1.659f,5},c,0,HAZE);
  for(float x:{-1.f,1.f}){
   berth.beam({2.316f*x,1.39f,0},{.32f*x,h,0},.316f,.264f,c,0,HAZE);
   berth.bar({5.171f*x,h,0},{0,h+2.34f,0},.069f,c,HAZE,6);
  }
  berth.box({-.536f,h,0},{12.291f,.462f,.74f},c,0,HAZE);
  berth.bar({0,h,0},{0,h+2.347f,0},.144f,c,HAZE,6);
  berth.bar({-4.201f,h,0},{-4.201f,h*.417f,0},.043f,c,HAZE,6);
  berth.box({-4.201f,h*.417f,0},{1.54f,.863f,.962f},c,0,HAZE);
 }
 d.grid(WHARF,12,5,[&](float u,float v){return Vertex{{(u-.5f)*32,0,v*6.1f-2.883f},marine,O};});
 b.box({0,-.369f,.137f},{32,.721f,6.155f},blue,.039f);
 for(int i=-8;i<=8;i++){
  b.box({i*1.852f,-.498f,3.231f},{.361f,1.211f,.316f},marine,.042f);
  b.box({i*1.852f,-.045f,3.233f},{.397f,.074f,.344f},pearl,.012f);
 }
 for(float k:{-1.f,1.f}){
  b.box({k*.917f,.141f,0},{.596f,.253f,1.318f},marine,.038f,ENAMEL);
  b.box({k*.767f,.168f,0},{.417f,.196f,1.229f},peach,.024f,HOOK,rz(k*.475f));
  for(int i:{0,1,2}){
   Local p=b.child({k*(2.766f+i*3.27f),.0f,-2.146f});
   p.rod(O,Y*.379f,.171f,marine,MATTE,18);
   p.rod(Y*.379f,Y*.516f,.247f,gold,HOOK,24);
   p.rod(Y*.016f,Y*.081f,.451f,blue,MATTE,25);
  }
  for(int i=0;i<4;i++)for(int j=0;j<=min(i+int(k<0),2);j++){
    float w=3.852f;
    Local crate=b.child({k*(i*w+8.491f)+.213f*bipolar(i*3+j),.939f+1.894f*j,-.812f+1.02f*bipolar(i+16)},ry(.06f*bipolar(351+i)));
    V c=(i+j)%2==0?marine:(j==0?red:rgb(0x44858a));
    crate.box(O,{3.746f,1.846f,1.836f},c,.039f,CRATE);
    for(float v:{-1.f,1.f}){
     crate.box({0,v*.869f,.916f},{3.741f,.092f,.117f},c*.81f,.017f);
     crate.box({v*1.814f,0,.917f},{.095f,1.819f,.119f},c*.81f,.019f);
     for(float z:{-1.f,1.f})crate.bar({v*1.893f,-.874f,z*.411f},{v*1.893f,.894f,z*.411f},.033f,silver,ALLOY);
    }
    crate.box({1.237f,.528f,.941f},{.578f,.263f,.021f},pearl,.003f);
    crate.box({1.422f,.525f,.959f},{.172f,.178f,.022f},gold,0,HOOK,rz(.785f));
    for(int k=-1;k<=1;k++)crate.box({1.133f,.518f+.062f*k,.96f},{.21f+.037f*k,.029f,.021f},blue);
    for(float x:{-1.784f,1.784f})for(float y:{-.81f,.81f})crate.box({x,y,.982f},{.154f,.126f,.099f},blue,.011f);
    for(int k=0;k<4;k++)crate.box({-1.303f+.127f*k,-.633f,.963f},{.062f,.191f,.031f},pearl,0,MATTE,rz(-.472f));
  }
 }
 tug(d);
 // Three gulls beat on independent phases through the open sky.
 for(int i=0;i<3;i++){
  float t=.132f*d.frame+1.756f*i;
  Local gull=b.child({.119f*d.frame-14.436f-i*1.728f,12.037f+.971f*i+.489f*sinf(t*.339f),-12.344f+1.631f*i},ry(-.27f)*rz(.147f*sinf(t*.61f)));
  gull.ell(O,{.237f,.078f,.091f},tar,HAZE,{},12);
  for(float k:{-1.f,1.f})d.grid(HAZE,9,3,[&](float u,float v){
   V q={-.031f-.122f*u+.083f*sinf(pi*u)+.277f*(v-.5f)*(1-u),(.134f+.243f*sinf(t))*sinf(.691f*pi*u)-.14f*sq(u)+.248f*sq(u)*sinf(t-.538f),k*u*.851f};
   return Vertex{gull.at(q),tar,q};
  });
 }
}
void set(Stage&d){
 time=d.frame;float f=d.frame;
 float pull=smooth5(67,117,f),inset=pulse(28,47,54,72,f);
 V initial=V{-.113f,2.137f-.233f*s(29,55,f),.074f}+V{-.096f,.479f,0}*inset;
 V aim=mix(initial,V{.091f,6.759f,0},pull)+Y*(.215f*sin(pi*pull));
 V eye=mix(V{3.77f-1.846f*s(1,42,f),3.173f-.833f*s(3,46,f),9.646f},V{2.913f,5.972f,32.16f},pull);
 float width=mix(9.289f-.846f*s(1,33,f)-3.324f*inset,28.342f,pull);
 d.view(eye,aim,width,aim,24.688f,-.039f*(1-pull));
 d.sun({.579f,.643f,-.881f},{-.151f,6,0},21.371f);
 d.sky=rgb(0xddecf6);d.ground=rgb(0x997a62);d.ambient=.522f;d.fill=.291f;
 d.key={1.132f,.941f,.699f};d.edge={.861f,.417f,.219f};d.fogColour=rgb(0xf6b58e);d.fogAmount=.584f;
 d.fogStart=3.896f;d.fogEnd=38.19f;d.softness=.049f;
 d.keep=1.119f;d.grain=1.973f;d.bloom=.079f;d.vignette=.415f;
 harbour(d);mast(d);jib(d);haul(d);
}
}
