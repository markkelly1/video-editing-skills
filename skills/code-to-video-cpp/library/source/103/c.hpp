namespace c{
enum{cloth=1,cobalt,porcelain,dark,tie,lace,nickel,wire,ink,port,top};
constexpr float spanX=1.95f,spanY=1.225f;
struct Cushion{
 float f,left,right,breakoff,flick,ring;
 Cushion(float frame):f(frame){
  float d=max(f-72,0.f);
  breakoff=sm(72,88,f);
  flick=sm(72,78,f);
  ring=sinf(.39f*d)*expf(-.061f*d);
  left=.133f+.744f*sm(-7,68,f)-.61f*sm(73,109,f)+.034f*ring;
  right=.125f+.083f*sm(9,67,f)+.714f*sm(73,114,f)-.043f*ring;
 }
 float z(float x,float y)const{
  float u=x/spanX,v=y/spanY;
  float edge=max(0.f,(1-q4(u))*(1-sq(v)));
  float ridge=.174f+.028f*v-.19f*breakoff;
  float a=x-ridge;
  float weight=sm(-.446f,.505f,a);
  float pressure=mix(left,right,weight);
  float pocket=.96f*expf(-sq(a/.412f));
  float side=(1-.16f*breakoff)*expf(-sq(a/.632f));
  float bridge=mix(1-pocket,1-.46f*side,breakoff);
  float wrinkles=.021f*(sinf(14.1f*x+4*sinf(2*v))*q4(v)+sinf(24.f*y+3.1f*x)*q4(u));
  float run=sm(0,.12f,edge);
  return .026f+pressure*sqrtf(edge)*bridge+wrinkles*run+.014f*ring*sinf(8.2f*a-2.1f*y)*edge;
 }
 V leash(int s,float t,int k)const{
  float fly=sm(72,88,f);
  float angle=1.65f*fly+.183f*ring*t+.136f*fly*sinf(5.5f*t);
  float toss=.478f*sinf(pi*fly)*t+.11f*abs(ring);
  float reach=spanY*t*sqrtf(1-toss*toss);
  float y=s*(spanY-reach*cosf(angle)),v=y/spanY;
  float x=.174f+.028f*v+s*reach*sinf(angle);
  float height=max(.05f+.051f*sm(1.176f,1.23f,abs(y)),z(x,y)+.047f)+toss*t*spanY;
  V offset={.013f*cosf(47*t+k*pi),0,.013f*sinf(47*t+k*pi)};
  return V(x,y,height)+offset;
 }
};
// Integrate the overlapping openings of two projected wire profiles over
// each local pitch, then keep the resolved edge from the finite pupil.
struct Grating{
 float pitch=.0215f,z=1.144f;
 float film(const Hit &h,V light,bool clear,float width)const{
  float d=z-h.p.z;
  float eye=(h.p.x+d*h.e.x/h.e.z)/pitch;
  float lamp=(h.p.x+d*light.x/light.z)/pitch;
  float envelope=sat(1-2*abs(saw(eye-lamp)));
  float pupil=sm(1.35f,4.2f,width);
  float visible=sm(.36f,.127f,abs(saw(eye)));
  float lit=sm(.39f,.13f,abs(saw(lamp)));
  if(clear)return .726f+.52f*pupil*(visible-.5f);
  return ( .012f+1.04f*envelope)*(.972f+.213f*pupil*(visible+lit-1));
 }
};
void scene(Pass& g){
 float f=g.F,phase=sm(-20,166,f);
 Cushion sheet(f);Grating mesh;
 float low=sm(0,57,f)-sm(81,128,f);
 V aim={-.108f+.34f*sm(70,119,f),0,.22f+.156f*low};
 float lensZ=28.5f-17.3f*low;
 g.lens({.061f*lensZ,-11.82f-18.18f*low,lensZ},aim,5.54f-.86f*low-.66f*sm(49,74,f)+.68f*sm(81,128,f),5,.035f-.069f*phase);
 g.sun({-.156f,.618f,1},ZERO,6.12f,1344,1.75f);g.aoGain=.84f;g.vig=.148f;g.bloom=.083f;
 g.box(ink,{0,0,-.87f},{10,19,.16f});
 for(int i=-14;i<=14;i++){
  g.box(dark,{i*.236f,-.26f,-.759f},{.167f,6.52f,.067f},.018f);
 }
 g.box(cobalt,{0,0,-.369f},{4.73f,2.97f,.73f},.127f);
 g.box(dark,{0,0,-.006f},{4.12f,2.67f,.066f},.034f);
 g.patch(cloth,215,121,[&](float u,float v){
  float x=(u*2-1)*spanX,y=(v*2-1)*spanY;
  return V{x,y,sheet.z(x,y)};
 });
 // Double-stitched selvage, pin rail, socket heads.
 for(int sign:{-1,1}){
  for(bool horizontal:{false,true}){
   V across=horizontal?X:Y,out=horizontal?Y:X;
   out*=sign;
   float width=horizontal?spanX:spanY,dist=horizontal?spanY:spanX;
   Axis a={across,out,Z};
   V ledge=out*(dist+.075f);
   g.box(cobalt,ledge,{2*width+.23f,.18f,.145f},.036f,a);
   g.box(porcelain,ledge+Z*.068f,{2*width+.13f,.066f,.021f},.009f,a);
   int n=horizontal?14:9;
   for(int i=0;i<=n;i++){
    V b=ledge+across*((2.f*i/n-1)*width)+Z*.078f;
    g.cylinder(nickel,b,b+.043f*Z,.051f,20,.008f);
    g.cylinder(ink,b+.042f*Z,b+.045f*Z,.028f,6);
   }
   for(int i=0;i<2;i++)g.tube(lace,[&](float t){
    V v=across*((2*t-1)*(width-.035f))+out*(dist-.036f-i*.022f);
    return v+Z*(sheet.z(v.x,v.y)+.004f);
   },.004f,100,6);
  }
  // Two lengths of plied red tie share a knot until the centre gives.
  for(int k=0;k<2;k++)g.tube(k?port:tie,[&](float t){return sheet.leash(sign,t,k);},.024f,80,9);
  V p={.174f+sign*.028f,sign*(spanY+.019f),.038f};
  g.ring(nickel,p,X,.036f,.012f,36);
  for(int i=0;i<4;i++){
   V tip=sheet.leash(sign,1,0);
   g.tube(port,[&](float t){return tip+sheet.breakoff*(t*V(.047f*rng(77+i),.069f*rng(13+i),.085f*rng(53+i)));},.0039f,5,5);
  }
  g.ell(tie,sheet.leash(sign,.977f,0),{.068f,.083f,.072f},24,12);
  // Hydraulic inlet, reference grid and corner towers.
  g.lathe(nickel,{sign*2.15f,0,-.32f},sign*X,{{.15f,0},{.155f,.25f},{.19f,.29f},{.19f,.41f},{.143f,.439f}},8);
  g.tube(port,[&](float t){return bez({2.55f*sign,0,-.32f},{3.22f*sign,0,-.32f},{2.75f*sign,-1.23f,-.32f},{2.76f*sign,-2.62f,-.32f},t);},.134f,32,16);
  for(int j:{-1,1}){
   V q={sign*2.208f,j*4.67f,.002f};
   g.box(cobalt,q-j*1.66f*Y-Z*.134f,{.308f,3.63f,.259f},.049f);
   g.cylinder(nickel,q,q+Z*mesh.z,.051f);
   g.ring(nickel,q+Z*.012f,Z,.107f,.024f,36);
   g.lathe(dark,q,Z,{{.126f,0},{.111f,.07f},{.064f,.126f},{.06f,.853f},{.117f,.924f},{.11f,1.068f}});
   g.cylinder(nickel,q+Z*1.01f,q+Z*1.14f,.097f,6,.021f);
  }
  g.box(top,{2.223f*sign,0,mesh.z},{.135f,9.47f,.096f},.027f);
  g.box(top,{0,4.67f*sign,mesh.z},{4.42f,.129f,.101f},.028f);
 }
 // Both reference and shadow are sampled at their ray intersections, 
 // including the grating extending over the enclosure and the tie.
 float width=g.fl*mesh.pitch/g.focus;
 g.develop([&](Hit h){
  V n=h.n,p=h.p;float lambert=sat(dot(n,g.L))*h.sh,nd=sat(dot(n,h.e));
  float key=(h.m==ink||h.m==dark?.04f:1.f)*q16(sat(dot(h.r,g.L))),fill=q32(sat(dot(h.r,norm({.86f,-.2f,.5f}))));
  float fabric=mesh.film(h,g.L,g.control,width);
  V onMesh=p+h.e*((mesh.z-p.z)/h.e.z);
  float through=onMesh.z>p.z&&abs(onMesh.x)<2.192f&&abs(onMesh.y)<4.613f ?
    1-.31f*sm(.118f,.406f,abs(saw(onMesh.x/mesh.pitch)))*sm(1.8f,3.7f,width):1.f;
  V lamp=V(1.f,.72f,.33f)*key*h.sh+V(.55f,.75f,1)*fill;
  if(h.m==cloth){
   float weave=.061f*cosf(h.u*tau*132)*cosf(h.v*tau*87)+.032f*noise(p.x*109,p.y*105);
   float breadth=.885f+weave+.19f*(1-nd);
   V base=mix(rgb(0xff7520),rgb(0xffdc80),sm(.015f,.761f,p.z+.31f*n.y));
   V colour=(base*V(1.28f,.93f,.71f)*(breadth*(.47f+.76f*lambert))+lamp*.35f)*fabric;
   // A stitched sleeve of opaque sailcloth behind the lashing
   // makes the point of failure readable in silhouette.
   float rib=abs(p.x-.174f-.028f*p.y/spanY);
   float seam=sm(.18f,.17f,rib);
   V strip=rgb(0xffdca5)*(.363f+lambert*.92f+weave);
   float stitch=sm(.008f,.003f,abs(rib-.143f))*sm(.37f,.21f,abs(saw(p.y*17.f)));
   strip*=1-.63f*stitch;
   colour=mix(colour,strip,seam);
   colour+=V(.011f,.007f,.009f)+V(.017f,.025f,.066f)*sq(1-nd);
   return colour*h.ao;
  }
  float grain=noise(54*(p.x+p.z),54*p.y);
  V edge=V(.26f,.58f,1.f)*q4(h.fres);
  if(h.m==ink&&p.z<-.72f)return V(.004f,.011f,.021f);
  if(h.m==nickel){
   float spec=sm(.041f,.006f,abs(h.r.x-.24f))+.6f*sm(.048f,.014f,abs(h.r.y+.46f));
   return (V(.26f,.37f,.49f)*(.34f+.49f*lambert)+V(.83f,.96f,1.f)*spec+lamp+edge)*h.ao*through;
  }
  int paint=h.m==top?0x215380:h.m==wire?0x242939:h.m==dark?0x142038:h.m==porcelain?0xf3deab:h.m==lace?0xfff6d2:h.m==tie?0x09152a:h.m==port?0xe92716:h.m==ink?0x081323:0x1465b5;
  V c=rgb(paint)*(.29f+.95f*lambert+.077f*grain)+lamp*(h.m==ink?.02f:.112f)+edge*.66f;
  return c*h.ao*through;
 },[](V){return V(.004f,.012f,.022f);});
}
}
