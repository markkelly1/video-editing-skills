namespace a{
enum{shell=1,chromium,rubber,red,shaft,gasket,window,steel,handle,grip,letter,edge};
struct Press{
 float F,dent,draw,hammer,ringing,lift;
 V mount;
 Press(float f):F(f){
  auto strike=[&](float q){return sq(ramp(q-19,q,f))*(1-.11f*sm(q,q+4,f))*(1-sm(q+1,q+15,f));};
  auto tug=[&](float q){return sm(q-.6f,q+1.5f,f)-sm(q+2,q+12,f);};
  hammer=1.241f*(strike(24)+strike(59)+sq(ramp(73,88,f))*(1-.09f*sm(88,93,f)));
  float snap=sm(87,91,f),r=max(f-90,0.f);
  lift=sm(108,145,f);
  ringing=expf(-.135f*r)*sinf(.82f*r);
  dent=1-.09f*sm(22,32,f)-.14f*sm(56,65,f)-.77f*snap;
  draw=.055f*tug(24)+.083f*tug(59)+.122f*tug(88)*(1-snap);
  mount={-.47f*lift,-2.48f*sq(lift),-.254f*dent+draw+.057f*ringing+lift*2.4f-.004f};
 }
 float sheet(float x,float y)const{
  float k=x+.18f*y,d=rad(k*.91f,y*1.12f);
  float z=-.026f*sq(y+.1f)-.009f*x*x-.11f*sm(.96f,1.38f,y);
  z+=.009f*sm(1.04f,1.1f,y)-.036f*sm(1.115f,1.165f,y);
  float central=sm(.37f,1.27f,d);
  float wave=bell((d-.96f)/.17f)*(.017f+.011f*cosf(5*x+3*y));
  z+=dent*(-.254f*(1-central)+wave-.025f*bell((d-.64f)/.12f)*cosf(5*y));
  z+=draw*(1-sm(.39f,.86f,d))+.057f*ringing*(1-sm(.42f,1.57f,d))*(1-1.32f*sm(.48f,.92f,d));
  float seam=abs(x-1.96f-.07f*y);
  z-=.024f*bell(seam/.026f);
  return z;
 }
 // The inspection light is a cylindrical cove around the door.
 V cove(V x,V r,bool uniform,float width=0)const{
  float aa=max(.001f,r.x*r.x+r.z*r.z),b=x.x*r.x+x.z*r.z;
  float t=(-b+sqrtf(max(0.f,b*b+aa*(25-x.x*x.x-x.z*x.z))))/aa;
  V p=x+r*t;
  float j=atan2f(p.x,p.z)*5.f+.4f*p.y;
  float band=abs(saw(j*1.13f+.16f));
  float smooth=.064f+width;
  float strip=uniform?.46f:sm(.233f+smooth,.233f-smooth,band);
  V dark=rgb(0x131e2e)+V(.008f,.012f,.016f)*sm(-3,5,p.y);
  V hot=mix(rgb(0xb7d8f0),V(1.64f,1.74f,1.63f),sm(-3,2,p.y));
  float ceiling=sm(3.3f,3.39f,p.y),floor=sm(-2.8f,-3.25f,p.y);
  V c=mix(dark,hot,strip);
  c=mix(c,rgb(0x1b3444)+V(.15f,.17f,.18f)*sm(3.3f,9,p.y),ceiling);
  c=mix(c,rgb(0x151924)+V(.095f,.067f,.036f)*sm(-3,-6,p.y),floor);
  c+=V(2.8f,1.48f,.48f)*sm(.16f,.02f,abs(p.y-3.65f));
  c+=V(.92f,.39f,.16f)*sm(.23f,.02f,abs(p.y+3.28f));
  return c;
 }
 V mirror(V p,V r,V c)const{
  if(r.z<.005f)return c;
  // Intersections with the cup skirt and the moving slide weight.
  auto trace=[&](float lo,float hi,float width,V colour){
   float a=(mount.z+lo-p.z)/r.z,b=(mount.z+hi-p.z)/r.z;
   if(b<0)return;
   V v=p-mount;
   float h=clamp(-(v.x*r.x+v.y*r.y)/(.00001f+r.x*r.x+r.y*r.y),a,b);
   float d=rad(v.x+h*r.x,v.y+h*r.y);
   float near=max(a,h-sqrtf(max(0.f,width*width-d*d)/(.0001f+r.x*r.x+r.y*r.y)));
   V crossing=v+near*r;float dz=crossing.z-lo;
   float glint=q16(sat(dot(norm({crossing.x,crossing.y}),norm({.2f,1.f}))));
   colour=colour*(.47f+.34f*crossing.y/width)+V(.39f,.42f,.51f)*glint;
   if(lo>.5f&&dz>.128f&&dz<.47f)colour=V(.013f)+V(.035f)*sin(84*dz)*sin(84*dz);
   float blur=.012f+.014f*max(h,0.f);
   c=mix(c,colour,sm(width+blur,width-blur,d));
  };
  trace(.29f,2.46f,.056f,rgb(0x77889a));
  trace(.534f+hammer,1.151f+hammer,.184f,rgb(0xb22e13));
  trace(.08f,.38f,.259f,rgb(0xbf220b));
  trace(.02f,.098f,.37f,rgb(0x0e1017));
  return c;
 }
};
void scene(Pass& g){
 float f=g.F;Press q(f);
 float move=sm(-34,163,f),strike=q.ringing;
 V eye={2.05f+1.51f*move,.86f-.4f*move,5.2f-.61f*move};
 g.lens(eye+Y*(strike*.022f),{.0f,.115f,.1f},4.47f-.52f*sm(0,80,f)+.86f*sm(89,143,f),9,-.084f+.07f*move);
 g.sun({-.54f,1,.64f},{0,0,.1f},6.9f,1344,1.85f);g.aoGain=.64f;g.bloom=.074f;
 g.patch(shell,474,168,[&](float u,float v){float x=-7.02f+10.37f*u,y=-2.3f+3.54f*v;
  return V(x,y,q.sheet(x,y));});
 // Door moulding and rolled glass seal.
 for(auto d:vector<V>{{1.194f,.061f,-.079f},{1.245f,.041f,-.10f},{1.286f,.029f,-.128f},{-1.049f,.036f,.011f},{-1.107f,.019f,.002f}}){
  g.tube(d.x==1.286f?gasket:chromium,[&](float u){float x=-7.03f+10.83f*u;return V(x,d.x,d.z-.009f*x*x);},d.y,60,16);
 }
 g.patch(window,55,8,[](float u,float v){float x=-7+11*u;return V(x,1.22f+v*2.5f,-.19f-.82f*v-.009f*x*x);});
 for(int k=0;k<3;k++)g.tube(k==1?gasket:chromium,[&](float u){return V(2.f+.076f*k+.38f*u,1.25f+u*2.5f,-.191f-.82f*u);},k==1?.073f:.03f,8,12);
 for(int i=0;i<2;i++){
  V c={1.055f+.64f*i,.815f,-.052f};
  g.ell(gasket,c,{.119f,.099f,.066f});g.ell(chromium,c+Z*.046f,{.102f,.086f,.095f});
 }
 g.tube(handle,[](float u){return bez({1.046f,.815f,.007f},{.84f,.845f,.268f},{1.77f,.845f,.199f},{1.71f,.815f,.018f},u);},.054f,42,18);
 g.lathe(shaft,{1.7f,.815f,.053f},Z,{{.066f,0},{.064f,.068f},{.05f,.079f},{0,.079f}});
 g.box(gasket,{1.71f,.815f,.134f},{.012f,.058f,.006f});
 // Puller, black neoprene suction seal, cast body and polished slide rod.
 V o=q.mount;
 g.lathe(rubber,o,Z,{{0,0},{.36f,0},{.384f,.012f},{.385f,.037f},{.376f,.044f},{.345f,.049f},{.315f,.112f},{.266f,.136f},{0,.14f}},100);
 for(int i=0;i<3;i++)g.ring(gasket,o+Z*(.059f+i*.019f),Z,.343f-.01f*i,.009f,96,8);
 g.lathe(red,o,Z,{{0,.095f},{.304f,.095f},{.322f,.114f},{.318f,.137f},{.289f,.153f},{.243f,.229f},{.172f,.271f},{.13f,.294f},{.127f,.35f},{.112f,.365f},{0,.365f}},96);
 for(int i=0;i<12;i++){
  float a=i*tau/12;V d=circle(a);
  g.tube(red,[&](float t){return o+d*(.103f+.186f*t)+Z*(.322f-.174f*t);},.022f,8,8);
 }
 g.lathe(steel,o,Z,{{.093f,.339f},{.103f,.36f},{.103f,.427f},{.09f,.44f},{0,.44f}},6);
 g.cylinder(shaft,o+Z*.428f,o+Z*2.518f,.049f,36);
 g.lathe(steel,o,Z,{{.047f,2.392f},{.145f,2.392f},{.158f,2.406f},{.158f,2.464f},{.14f,2.48f},{0,2.48f}});
 V h=o+Z*(.534f+q.hammer);
 g.lathe(red,h,Z,{{.054f,0},{.148f,0},{.183f,.025f},{.186f,.112f},{.162f,.154f},{.162f,.47f},{.186f,.483f},{.186f,.583f},{.154f,.617f},{.055f,.617f}});
 g.lathe(grip,h,Z,{{.155f,.126f},{.171f,.138f},{.171f,.46f},{.155f,.48f}});
 for(int i=0;i<8;i++)g.ring(rubber,h+Z*(.148f+i*.043f),Z,.17f,.01f,48,8);
 for(float z:{.031f,.574f})g.ring(letter,h+Z*z,Z,.183f,.008f,64,8);
 g.develop([&](Hit s){
  float ambient=sm(-.86f,1,s.n.y),lambert=s.sh*sat(dot(s.n,g.L));
  V k=s.r,p=s.p;
  if(s.m==shell){
   float seam=abs(p.x-1.96f-.07f*p.y);
   V env=q.cove(p,k,g.control);
   env=q.mirror(p,k,env);
   float rough=.016f*noise(184*p.x,184*p.y)+.02f*noise(61*p.x,61*p.y);
   V c=(env*V(.75f,.825f,.9f)+V(.007f,.021f,.044f)*(.57f+lambert))*(.47f+.53f*s.sh+rough)*s.ao;
   return mix(rgb(0x080b11),c,sm(.008f,.017f,seam));
  }
  V strip=q.cove(p,k,true,.12f)*(.31f+.76f*sm(-.37f,.71f,k.y));
  float key=q32(sat(dot(k,g.L))),edge=q64(sat(dot(k,norm({.88f,.5f,-.15f}))));
  V spec=V(1.3f,1.12f,.91f)*(key*s.sh)+V(.62f,.79f,1.1f)*edge;
  if(s.m==window)return (.08f*strip+rgb(0x09222c)+V(.022f,.051f,.057f)*sm(1.3f,2,p.y))*s.ao;
  if(s.m==chromium||s.m==steel||s.m==shaft||s.m==handle){
   float shine=.95f;
   if(s.m==steel||s.m==shaft)shine=.47f+.036f*noise(s.v*291,s.u*62);
   return (shine*strip+spec+V(.029f,.053f,.069f)*ambient)*s.ao*(.58f+.42f*s.sh);
  }
  V albedo=rgb(s.m==red?0xeb3711:s.m==letter?0xffce7a:s.m==rubber?0x181723:0x0b0f14);
  float mott=.03f*noise(282*s.u,292*s.v);
  V c=albedo*(.28f+.36f*ambient+1.11f*lambert+mott);
  c+=spec*(s.m==red?.72f:.22f)+strip*(.02f+q4(s.fres)*.38f)+(s.m==red?V(.12f,.014f,.003f):V(.004f))*s.sh;
  return c*s.ao;
 },[](V d){return rgb(0x172433);});
}
}
