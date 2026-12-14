namespace d{
enum{paper=1,suspension,cap,paint,plate,steel,rivet,spider,braid,tear,black,wood,rubber,led};
struct Driver{
 float f,beat,fault,release,hang,wobble;
 Driver(float frame):f(frame){
  float after=max(0.f,frame-96);
  beat=(.68f+.23f*sm(0,67,f)+.18f*sm(72,89,f))*sinf(f*.184f-.43f)*expf(-.027f*after);
  fault=sm(31,93,f);
  release=sm(84,102,f);
  wobble=.127f*sinf(after*.41f)*expf(-after*.065f);
  hang=release*(.52f+wobble-.054f*sm(112,141,f));
 }
 float radius(float u)const{return mix(.279f,1.186f,u);}
 float wedge(float a)const{
  float j=sin((a+.064f)*.5f);
  return q4(sat(1-sq(j/.411f)));
 }
 V cone(float a,float u)const{
  float r=radius(u),w=wedge(a),e=sm(.39f,1.156f,u);
  float flex=fault*w*.069f*e*(.48f+beat);
  float z=-.416f+.407f*u+.125f*beat*(1-.93f*sq(u))+flex;
  z+=.009f*sinf(16*u-.211f*f+4*sinf(a))*u*beat;
  z+=w*hang*e*(.969f+.054f*sin(19*a));
  z+=.015f*release*w*q8(u)*sin(129*a);
  r-=w*hang*.417f*e;
  r+=release*w*.038f*noise(94*sinf(a),.1f)*q16(u);
  return circle(a)*r+Z*z;
 }
 // A calibrated equivalent displacement map. The gross cone excursion
 // is amplified for staging, with the optical return expressed in waves.
 float phase(float angle,float u)const{
  float w=wedge(angle),b=sm(.36f,1.01f,u);
  float radial=(1.18f+.93f*beat)*sq(1-u)+.281f*beat*sinf(6.3f*u+2*angle);
  float local=w*b*(.46f+3.42f*fault+5.83f*hang)*(1+.18f*beat);
  float split=.42f*fault*w*sinf(angle*10+u*5-.041f*f)*u;
  return tau*(.15f+radial+local+split);
 }
};
// Coherent grain uses a seeded, band-limited complex amplitude field
// in the rest coordinates. Adding its rotated copy leaves stable nodes.
float interferogram(float x,float y,float phi,bool single){
 float a=noise(x*93,y*93),b=noise(103+x*96,91+y*96);
 float r=.68f+.43f*a,i=.41f+.43f*b;
 float rest=r*r+i*i;
 if(single)return rest;
 float c=cosf(phi),s=sinf(phi);
 float u=r+c*r-s*i,v=i+s*r+c*i;
 return .43f*(u*u+v*v)+.022f*rest;
}
void scene(Pass& g){
 Driver q(g.F);float push=sm(-11,137,g.F),fault=q.fault;
 V target={-.004f+.785f*sm(46,117,g.F),.04f,.005f};
 g.lens({1.372f+1.02f*push,-2.551f+1.36f*push,4.318f-1.04f*push},target,
        5.98f-2.933f*push,11.f,-.24f+.27f*push);
 g.sun({-.6f,.8f,.56f},ZERO,5.3f,1280,1.71f);
 g.focus-=.262f*sm(83,109,g.F);g.seamID=paper;
 g.bloom=.185f;g.aoGain=1.06f;g.vig=.24f;g.grain=.0047f;
 // Recess the cast basket through the baffle into a dark cavity.
 g.lathe(wood,{},Z,{{1.49f,-.55f},{1.49f,-.176f},{1.53f,-.124f},{6.7f,-.124f}},168);
 g.lathe(black,{},Z,{{0,-.86f},{.72f,-.86f},{1.395f,-.25f},{1.395f,-.082f}},140);
 g.lathe(plate,{},Z,{{1.221f,-.314f},{1.411f,-.312f},{1.685f,-.107f},{1.721f,-.075f},{1.721f,.062f},{1.7f,.086f},{1.315f,.086f},{1.252f,.05f},{1.237f,-.022f},{1.221f,-.314f}},176);
 for(int j=0;j<3;j++)g.ring(j==1?steel:black,Z*(.066f+j*.004f),Z,1.718f+j*.018f,.012f,166,8);
 g.ring(rivet,Z*.091f,Z,1.334f,.011f,180);
 g.ring(paint,Z*.087f,Z,1.646f,.013f,180);
 for(int i=0;i<10;i++){
  float a=(i+.36f)*tau/10;
  V d=circle(a),b=cross(Z,d),base=d*1.512f+Z*.084f;
  g.cylinder(black,base,base+Z*.019f,.11f,40,.006f);
  g.lathe(steel,base,Z,{{.085f,.017f},{.085f,.034f},{.071f,.053f},{.043f,.061f},{0,.061f}},40);
  Axis ax={d,b,Z};
  for(int k=0;k<2;k++)g.box(black,base+.061f*Z,k?V(.102f,.019f,.004f):V(.019f,.102f,.004f),.001f,ax);
  for(int j=0;j<7;j++){
   V t=circle(a+.136f+j*.059f);
   Axis basis={t,cross(Z,t),Z};
   g.box(black,t*1.494f+Z*.086f,{.215f,.041f,.011f},.005f,basis);
   g.box(paint,t*1.494f+Z*.093f,{.193f,.019f,.009f},.004f,basis);
  }
 }
 for(float sign:{-1,1}){
  for(int i=0;i<11;i++)g.box(paint,{sign*(1.85f+i*.081f),.07f,-.065f},{.052f,7.65f,.14f},.018f);
 }
 // Ochre corrugated centring spider below the paper and reveal.
 g.patch(spider,100,89,[&](float u,float v){
  float r=.42f+.858f*v;
  return circle(u*tau)*r+Z*(-.637f+.343f*v+.038f*sinf(60*v));
 },true);
 // Half roll stays on its basket while the paper lets go.
 g.patch(suspension,246,24,[&](float u,float v){
  float a=tau*u;float w=q.wedge(a);
  return circle(a)*(1.171f+.155f*v)+Z*(.086f*sm(.15f,1,v)+.116f*sinf(pi*v)+.012f*q.beat*(1-v)-.032f*w*(1-v)*q.release);
 },true);
 g.patch(paper,312,72,[&](float u,float v){return q.cone(tau*u,v);},true);
 V c=Z*(-.416f+.125f*q.beat);
 g.ell(cap,c,{.354f,.354f,.253f},84,37);
 g.ring(rubber,c+Z*.052f,Z,.344f,.013f,100);
 g.ring(braid,c+Z*.073f,Z,.34f,.007f,110);
 // Torn strands withdraw with the peeled edge. Corresponding stubs 
 // stay at the roll, with their length keyed to the local split.
 for(int i=0;i<127;i++){
  float a=-.622f+i*.00907f;
  float height=(.049f+.164f*random1(82+i))*q.wedge(a)*q.release;
  if(height<.001f)continue;
  V v=circle(a),b=cross(Z,v),o=q.cone(a,1);
  V pulled=v*(height*(.56f+.42f*rng(i+34)))+b*(height*rng(i+29)*.43f)-Z*height;
  g.tube(i%3?tear:braid,[&](float t){return o+t*pulled+v*height*.127f*sinf(6*t+i)*t+b*height*.093f*sinf(8*t+i*3)*t;},.0018f+.0029f*random1(87+i),5,4);
  if(i%3==0)g.tube(tear,[&](float t){return v*(1.193f-.041f*t)+Z*(height*.53f*t-.018f)+b*.015f*t*rng(i);},.0025f,5,4);
 }
 // Twin flexible copper leads loop into ceramic feed-throughs.
 for(int s:{-1,1}){
  V base={1.874f,.72f*s,-.045f};
  g.cylinder(steel,base,base+.128f*Z,.104f,28,.019f);
  g.cylinder(s>0?led:rubber,base+.099f*Z,base+.19f*Z,.086f,32,.009f);
  g.cylinder(braid,base+.169f*Z,base+.24f*Z,.036f,24);
  g.tube(s>0?led:rubber,[&](float u){
   return bez(base+Z*.22f,base+V(.36f,0,.24f),{2.16f,1.33f*s,.22f},{2.89f,1.34f*s,-.076f},u);
  },.032f,30,10);
 }
 g.develop([&](Hit h){
  V p=h.p,n=h.n,r=h.r;
  float lambert=h.sh*sat(dot(n,g.L)),angle=tau*h.u;
  float cool=sm(.246f,.041f,abs(r.y-.54f+r.x*.35f))*sm(.36f,-.55f,r.x);
  float side=sm(.192f,.061f,abs(r.x-.72f-r.y*.22f));
  float rim=q4(h.fres),key=q32(sat(dot(r,g.L)))*h.sh;
  V cold=V(.18f,.64f,1.35f)*(cool+.154f*rim+.52f*key);
  V hot=V(1.53f,.112f,.024f)*side;
  V sky=cold+hot;
  if(h.m==paper){
   float u=h.v,phi=q.phase(angle,u);
   V rest=circle(angle)*q.radius(u);
   float power=interferogram(rest.x,rest.y,phi,g.control);
   float pressure=.88f+.12f*cosf(57*u)+.049f*noise(54*rest.x,53*rest.y);
   float beam=bell((p.y-.085f)*.718f);
   V c=V(1.526f,.044f,.0075f)*(power*pressure*beam*(.495f+.45f*lambert+.17f*n.z));
   c+=V(.244f,.054f,.008f)*sq(power)*beam+cold*(.023f+.084f*rim)+V(.005f,.001f,.002f);
   return c*h.ao;
  }
  if(h.m==cap){
   float silk=.947f+.056f*sinf(p.x*308)*sinf(p.y*286)+.032f*noise(p.x*104,p.y*104);
   V c=V(.012f,.008f,.016f)+V(.12f,.006f,.002f)*(.76f+sin(5*p.y))*(.21f+.6f*lambert+.33f*rim);
   return (c+sky*.284f+V(.69f,.02f,.01f)*sq(h.fres))*silk*h.ao;
  }
  if(h.m==tear||h.m==braid){
   return (rgb(h.m==tear?0xeca571:0xe36e1c)*(.56f+.85f*lambert)+cold*.92f+hot*.27f)*h.ao;
  }
  if(h.m==spider)return (V(.72f,.204f,.028f)*(.32f+1.21f*lambert)+sky*.148f+V(.46f,.18f,.063f)*q8(sat(dot(h.r,norm({.61f,.17f,.47f})))))*h.ao;
  if(h.m==wood)return V(.009f,.012f,.019f)*(.34f+.41f*lambert+.14f*noise(p.x*84,p.y*7))*h.ao;
  if(h.m==steel||h.m==rivet)return (V(.024f,.059f,.094f)*(.46f+.88f*lambert)+sky*.66f+V(.21f)*key)*h.ao;
  V albedo=rgb(h.m==led?0xb5250c:h.m==black?0x06080e:h.m==plate?0x20323d:h.m==paint?0x273546:0x17151c);
  float gloss=h.m==black?.009f:h.m==plate?.109f:h.m==paint?.145f: .201f;
  float dust=noise(125*(p.x+p.z),121*p.y);
  V red=V(.218f,.005f,.001f)*(h.m==suspension?.74f:.23f)*sm(.33f,-.11f,dot(p,n));
  return (albedo*(.36f+.85f*lambert+.182f*dust)+sky*gloss+red)*h.ao;
 },[](V){return V(.002f,.003f,.007f);});
}
}
