namespace b {
enum{glass=1,stainless,bronze,ink,stem,brass,scale,leather,brushed,ruby,serrated,facet,patina,thread};
struct Cell{
 float f,rock,pinch,press,theta,touch;
 Cell(float frame):f(frame){
  rock=expf(-.024f*f)*sinf(f*.122f-.53f);
  press=.44f*sm(26,68,f)+.56f*sm(54,128,f);
  theta=press*9.85f;
  touch=sm(0,.438f,press);
  pinch=sm(.382f,.993f,press)+.022f*sinf(.34f*(f-118))*sm(110,122,f)*expf(-max(0.f,f-118)*.07f);
 }
 // Signed optical separation in micrometres. The little inclusion
 // raises one side while the shoulder of the spring bends the rim down.
 float gap(float x,float y)const{
  float cx=.29f*rock+.055f-.28f*pinch,cy=.13f*rock-.095f+.31f*pinch;
  float u=x-cx,v=y-cy;
  float bowl=3.31f*(sq(u*(1-.34f*pinch)-.23f*pinch*v)+sq(v*(1+.064f*pinch)));
  float inclusion=1.68f*expf(-5.1f*sq(x-.61f)-12.5f*sq(y-.125f-.22f*x));
  float depression=2.07f*expf(-5.8f*sq(x-.82f)-3.5f*sq(y+.162f));
  return .017f+.113f*sq(pinch)+bowl+pinch*(inclusion-depression+.63f*x*y+.11f*sinf(5*x+4*y))+.014f*rock;
 }
 V fringes(float gap,float incidence,bool plain)const{
  float phase=tau*2*(.686f*gap)*incidence;
  // Three narrow illuminant bands plus equal spectral neighbours.
  auto power=[&](float centre){
   if(plain)return .54f;
   float t=phase/centre;
   return .54f-.522f*cosf(t)*(.72f+.28f*cosf(t*.0275f));
  };
  V f={power(.642f),power(.54f),power(.451f)};
  V contrast=f*(f*.58f+V(.48f));
  return contrast*V(.91f,.988f,.997f);
 }
};
V ceiling(V d,V p){
 float u=d.x+.074f*p.x,v=d.y+.103f*p.y;
 float strip=sm(.21f,.13f,abs(u+.47f-.24f*v))*sm(-.33f,.21f,v);
 float window=sm(.142f,.057f,abs(v+.47f+.19f*u))*sm(.57f,.2f,abs(u-.21f));
 float rear=sm(.105f,.052f,abs(v-.82f+.27f*u));
 float spot=sm(.056f,.015f,abs(u-.72f))*sm(-.65f,-.45f,v);
 return rgb(0x0d121b)+V(.133f,.163f,.234f)*sm(-.57f,.52f,d.z)
       +V(2.33f,1.9f,1.39f)*strip+V(.38f,.64f,1.32f)*window+V(.95f,.86f,.74f)*rear+V(1.73f,1.75f,1.49f)*spot;
}
void scene(Pass& g){
 Cell cell(g.F);float t=sm(-17,167,g.F);
 float detail=sm(5,48,g.F)-sm(72,121,g.F);
 V camera=mix(V(1.13f-2.03f*t,-3.48f+2.12f*t,4.56f+1.01f*t),V(1.52f,-4.76f,2.014f),detail);
 V focus=mix(V(.56f-.48f*t,0,.179f),V(1.384f,0,.843f),detail);
 g.lens(camera,focus,mix(6.42f-2.89f*t,4.27f,detail),12.1f,.076f-.116f*t-.084f*detail);
 g.sun({-.68f,.57f,.88f},ZERO,5.6f,1450,2.1f);g.bloom=.126f;g.aoGain=.85f;g.vig=.226f;
 // Dovetailed bed, Vernier and cylindrical parts of the optical bench.
 g.box(leather,{0,0,-.681f},{14,10,.24f},.064f);
 for(int i=-1;i<=1;i+=2){
  g.box(patina,{0,i*1.44f,-.49f},{8,.172f,.146f},.032f);
  g.box(bronze,{0,i*1.44f,-.401f},{8,.061f,.024f},.01f);
  g.box(stem,{i*1.78f,0,-.365f},{.508f,3.34f,.32f},.056f);
  g.box(ink,{i*1.78f,0,-.201f},{.162f,3.26f,.112f},.021f);
  for(int j=-1;j<=1;j+=2){
   V o={i*1.78f,j*1.38f,-.154f};
   g.lathe(brass,o,Z,{{.023f,0},{.145f,0},{.148f,.052f},{.11f,.068f},{0,.068f}});
   g.lathe(stainless,o,Z,{{.093f,.055f},{.093f,.094f},{.074f,.112f},{0,.112f}});
   g.box(ink,o+Z*.112f,{.132f,.017f,.003f},0,along(Z));
  }
 }
 g.lathe(ink,Z*-.53f,Z,{{0,0},{1.581f,0},{1.602f,.03f},{1.602f,.193f},{1.524f,.213f},{1.489f,.31f},{1.46f,.475f},{0,.476f}},160);
 g.lathe(bronze,Z*-.53f,Z,{{1.599f,.024f},{1.615f,.052f},{1.615f,.144f},{1.6f,.15f},{1.6f,.18f},{1.56f,.195f},{1.52f,.199f}},184);
 g.lathe(brass,{},Z,{{1.482f,-.191f},{1.513f,-.158f},{1.511f,-.125f},{1.468f,-.092f},{1.467f,-.057f},{1.448f,-.039f},{1.167f,-.039f},{1.125f,-.066f}},200);
 g.lathe(scale,{},Z,{{1.433f,-.038f},{1.205f,-.038f}},224);
 for(float r:{1.447f,1.17f,1.127f})g.ring(brass,Z*-.024f,Z,r,.021f,192);
 // Ground optical flat, exposed bevel, curved watch crystal.
 g.lathe(facet,{},Z,{{0,-.08f},{1.124f,-.08f},{1.13f,-.061f},{1.13f,.001f},{1.102f,.024f},{0,.024f}},192);
 g.lathe(ink,{},Z,{{1.102f,.024f},{1.084f,.025f}},192);
 g.lathe(facet,{},Z,{{0,.027f},{1.064f,.027f},{1.083f,.048f},{1.083f,.077f},{1.054f,.091f},{1.045f,.096f}},256);
 g.grid(glass,204,23,[&](float a,float b){
  V d=circle(a*tau)*1.046f*b;
  return Pt{d+Z*(.096f+.053f*(1-b*b)+.015f*cell.rock*d.x),norm(d*.1f+Z-X*(cell.rock*.015f)),d.x,d.y};
 });
 // Three ruby bearings, the right-hand one seats under the lead screw.
 for(float a:{2.55f,3.85f}){
  V d=circle(a);Axis b={d,cross(Z,d),Z};V v=d*1.34f;
  g.cylinder(ink,v-.058f*Z,v+.133f*Z,.134f,44,.021f);
  g.box(brushed,d*1.179f+Z*.146f,{.498f,.124f,.08f},.026f,b);
  g.ell(ruby,d*.965f+Z*.13f,{.079f,.065f,.052f});
  g.cylinder(brass,v+Z*.165f,v+Z*.211f,.097f,48,.018f);
  g.box(ink,v+Z*.211f,{.136f,.019f,.004f},.001f,b);
 }
 // Inclined lead screw and spring-loaded ruby. A transverse steel
 // peg on the hand wheel makes its rotation readable in silhouette.
 V axis=norm({.829f,0,.576f}),side=Y,across=cross(axis,Y);
 V stop={.848f,.017f,.178f};
 V o=stop+axis*.857f;
 V foot=stop+axis*(.512f*(1-cell.touch));
 V wheel=stop+axis*(1.831f-.512f*cell.press);
 V seat={o.x,.017f,-.156f};
 g.box(patina,seat+Z*.255f,{.477f,.488f,.521f},.056f);
 for(int s:{-1,1}){
  g.box(bronze,seat+Z*.385f+Y*(s*.201f),{.309f,.114f,.754f},.041f);
  g.lathe(stainless,o+Y*(s*.256f),Y*s,{{0,0},{.102f,0},{.095f,.041f},{.074f,.057f},{0,.057f}},32);
 }
 g.lathe(bronze,o,axis,{{.091f,-.157f},{.226f,-.157f},{.26f,-.116f},{.26f,.118f},{.231f,.148f},{.091f,.148f}});
 g.ring(brass,o-axis*.132f,axis,.208f,.044f);
 g.ring(brass,o+axis*.139f,axis,.211f,.04f);
 g.cylinder(thread,foot+axis*.176f,wheel+axis*.051f,.086f,50);
 g.ell(ruby,foot,V(.089f),40,20);
 g.lathe(ink,foot,axis,{{.074f,.017f},{.123f,.038f},{.12f,.123f},{.079f,.219f},{0,.219f}});
 g.ring(brass,foot+axis*.049f,axis,.122f,.016f);
 g.cylinder(stainless,stop+axis*(.695f-.43f*cell.press),o,.127f,32,.015f);
 g.lathe(brass,wheel,axis,{{.079f,0},{.247f,.011f},{.304f,.049f},{.304f,.091f},{.254f,.112f},{.254f,.253f},{.302f,.283f},{.302f,.316f},{.268f,.334f},{0,.334f}});
 g.patch(serrated,176,4,[&](float u,float v){
  float th=tau*u+cell.theta;
  return wheel+axis*(.092f+.179f*v)+(cosf(th)*side+sinf(th)*across)*(.286f+.012f*cosf(u*tau*44));
 },true);
 V hand=side*cosf(cell.theta-.44f)+across*sinf(cell.theta-.44f);
 V shaft=wheel+axis*.168f;
 g.cylinder(stainless,shaft-hand*.452f,shaft+hand*.452f,.038f,24,.009f);
 for(int s:{-1,1})g.ell(s==1?ruby:brushed,shaft+hand*(s*.477f),V(.078f));
 g.develop([&](Hit h){
  V p=h.p;
  float u=p.x,v=p.y;
  float co=sat(dot(h.n,g.L)),ld=co*h.sh;
  if(h.m==glass){
   float rr=rad(u,v);
   float incidence=sqrtf(max(.08f,1.f-sq(.72f)*max(0.f,1-sq(dot(h.e,h.n)))));
   V c=cell.fringes(cell.gap(u,v),incidence,g.control);
   float reflection=sm(.17f,.06f,abs(u+.82f-.24f*v-.081f*h.r.x))*sm(.12f,.54f,v)*sm(1.12f,.84f,rr);
   c+=V(.36f,.38f,.41f)*reflection;
   float a=sm(1.066f,1.005f,rr);
   float pool=.64f+.41f*bell(rad(.17f+u,v+.08f)*.87f);
   c*=a*(.38f+.62f*h.sh)*pool;
   c+=V(.006f,.012f,.024f)+ceiling(h.r,p)*(.017f+.043f*q8(rr));
   float spot=rad(u-.674f,v-.252f);
   c=mix(c,V(.036f,.025f,.015f),sm(.012f,.006f,spot));
   c+=V(.91f,.89f,.72f)*sm(.006f,.001f,rad(u-.67f,v-.247f));
   return c*h.ao;
  }
  V env=ceiling(h.r,p);
  float matte=.2f+.77f*ld+.136f*h.n.z;
  float grit=noise(94*u,94*v);
  if(h.m==scale){
   float r=rad(u,v),angle=atan2f(v,u)*180/pi+180;
   float mark=sm(.21f,.04f,abs(saw(angle*.5f)))*sm(1.32f,1.312f,r);
   mark=max(mark,sm(.081f,.03f,abs(saw(angle*.1f)))*sm(1.393f,1.385f,r));
   mark=max(mark,sm(.023f,.01f,abs(saw(angle/30)))*sm(.027f,.015f,abs(r-1.379f)));
   float cut=1-.49f*sm(.006f,.002f,abs(r-1.225f));
   return mix(rgb(0xdbb879)*cut,rgb(0x2e1914),mark)*(.19f+.67f*ld+.044f*grit)*h.ao+env*.048f;
  }
  if(h.m==facet){
   float phi=atan2f(v,u);
   return (V(.01f,.063f,.079f)+env*.94f+V(.35f,.78f,.87f)*(.33f+.33f*sinf(7*phi+35*p.z)))*(.43f+.57f*h.sh)*h.ao;
  }
  if(h.m==leather)return rgb(0x15343a)*(matte+.16f*noise(27*u,27*v)+.14f*grit)*h.ao;
  if(h.m==ruby)return (V(.62f,.017f,.024f)*(.42f+.68f*ld)+env*(.125f+.62f*q4(h.fres)))*h.ao;
  if(h.m==ink||h.m==stem||h.m==patina){
   V paint=rgb(h.m==patina?0x196060:h.m==stem?0x36414b:0x111620);
   return (paint*(matte+.09f*grit)+env*(.025f+.243f*q4(h.fres)))*h.ao;
  }
  float grooves=1;
  if(h.m==thread){
   V arm=p-wheel;
   grooves=.54f+.44f*sinf(dot(arm,axis)*(6*9.85f/.512f)+6*(atan2f(dot(arm,across),dot(arm,side))-cell.theta));
  }
  V metal=rgb(h.m==bronze?0xc27c38:h.m==stainless||h.m==thread?0xb6c3d2:0xffbf62);
  float grain=.038f*noise(423.f*rad(u,v),11.f*v)+.027f*grit;
  V brassTint=metal*(V(.105f+.23f*ld+grain)+env*(.28f+.57f*h.sh));
  return (brassTint+V(1.f,.83f,.48f)*q32(sat(dot(h.r,g.L)))*h.sh)*h.ao*grooves;
 },[](V){return rgb(0x0b151a);});
}
}
