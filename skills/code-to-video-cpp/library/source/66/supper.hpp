#pragma once
namespace Supper {
enum{PAPER=301,MIRROR,FLOOR,STRAW,GLASS,BRASS,NAPKIN,BACK,INNER};
constexpr float radius=1.073f;
constexpr V hero{0,5.15f,7.34f};
const V porcelain=rgb(0xffebca),black=rgb(0x150b18),berry=rgb(0xc80d29),gold=rgb(0xe9ab57),steel=rgb(0xd7e6f2),teal=rgb(0x173445);
struct Drop {V base,straw;float lift;};
Drop path(float f){
 float t=sat((f+5)/53),b=pos(f-48);
 float lift=(1-sq(t))*2.78f+abs(sinf(.356f*b))*.347f*expf(-.177f*b);
 float slide=1-smooth5(5,66,f);
 float dip=smooth5(76,111,f)-.061f*s(129,143,f);
 V tip=mix(V{1.53f,3.73f,1.392f},V{.025f,.65f,1.102f},dip);
 tip.x+=.061f*sinf((f-109)*.198f)*s(111,119,f);
 return {{-.415f*slide,lift,.135f*slide},tip,lift};
}
// The cup register is cylindrical. Each point of the flat print must send a ray
// to the eye after reflection at the standing cylinder. Solve the horizontal
// reflection constraint for the contact azimuth, then recover the contact height.
V inverse(V q){
 float d=hypot2(q.x,q.z);
 if(control)return {q.x,(q.z-radius)*.964f,0};
 if(d<radius-.003f||q.z<-.5f||abs(q.x)>4.5f)return {9,9,0};
 float angle=atan2f(q.x,q.z)/(1+(1-radius/d)*hero.z/(hero.z-radius));
 for(int i=0;i<3;i++){
   float a=sinf(angle),b=cosf(angle);
   float L=q.x*b-q.z*a,N=q.x*a+q.z*b;
   float det=-N*(hero.z*b-radius)-2*L*hero.z*a-(N-radius)*hero.z*b;
   if(abs(det)<.005f)break;
   angle-=(L*(hero.z*b-radius)-(N-radius)*hero.z*a)/det;
 }
 float a=sinf(angle),b=cosf(angle);
 float depth=(q.x*a+q.z*b-radius)/(hero.z*b-radius);
 if(abs(angle)>1.152f || depth<-.001f)return {9,9,0};
 return {radius*a,hero.y*depth/(1+depth),radius*b};
}
V lithograph(V q){
 V h=inverse(q);float x=h.x,y=h.y;
 float u=abs(x);
 V colour=porcelain;
 if(y>2.04f||u>.96f||y<.13f)return colour;
 // Inked cut lips, a split reflection, curled ends and sleeping eyes.
 float height=y-.642f;
 if(u<.606f&&abs(height)<.389f){
   float l=sat(u/.542f);
   float cupid=.223f+.083f*gauss((l-.31f)/.184f)-.109f*gauss(l/.13f);
   float top=cupid*powf(1-sq(l),.812f)+.086f*sq(l);
   float bottom=-.247f*sqrtf(pos(1-sq(l)))+.086f*sq(l);
   float silhouette=max(u-.544f,max(height-top,bottom-height));
   float slit=.092f*sq(l)-.041f*gauss((l-.36f)/.184f);
   V lip=mix(rgb(0xab0626),rgb(0xe80d2c),s(-.026f,-.164f,height-slit));
   lip=mix(lip,rgb(0xf01d31),s(.01f,.14f,height-slit));
   colour=mix(colour,lip,ink(silhouette,.006f));
   float mouth=ink(abs(height-slit)-(.108f*gauss(l/.368f)+.012f*(1-l)),.005f)*ink(u-.535f);
   colour=mix(colour,black,mouth);
   float glint=ink(seg(x,height,-.232f,-.134f,-.127f,-.169f)-.023f)+ink(disk(x+.043f,height+.173f,.021f));
   glint+=ink(seg(x,height,-.23f,.156f,-.167f,.183f)-.017f);
   colour=mix(colour,porcelain,sat(glint));
 }
 float v=y-1.073f;
 float ledge=.071f*sinf(u*6.77f)+.245f*(u*u*u);
 float moustache=ink(max(abs(v-ledge)-(.156f*gauss((u-.183f)/.29f)+.026f),u-.679f),.006f);
 float r=hypot2(u-.654f,v-.16f);
 float coil=ink(abs(r-.118f)-.029f,.006f)*s(.562f,.599f,u)*s(-.003f,.04f,v);
 float seed=ink(disk(u-.604f,v-.208f,.053f),.006f);
 colour=mix(colour,black,max(moustache,max(coil,seed)));
 float brow=v-.512f+.049f*(u-.26f);
 float eye=ink(max(abs(brow-.47f*sq(u-.391f))-.035f,abs(u-.391f)-.174f),.006f);
 for(int i=0;i<3;i++){
   float k=.48f+i*.071f;
   eye=max(eye,ink(seg(u,brow,k-.041f,.004f,k,-.069f+.012f*i)-.013f,.006f));
 }
 colour=mix(colour,black,eye);
 float cheek=ink(disk((u-.823f)*1.02f,v-.438f,.07f),.009f);
 return mix(colour,rgb(0xf95447),cheek);
}
V strawDirection(float f){return norm(V{.298f+.119f*s(103,124,f),1,.11f});}
V candy(float y){
 float stripe=frac(y*3.46f);
 return mix(rgb(0xe51c35),porcelain,ink(stripe-.47f,.044f));
}
V room(V r){
 V c=mix(rgb(0x272031),rgb(0xe1a07a),s(-.18f,.81f,r.y));
 float window=pulse(-.53f,-.39f,.398f,.514f,r.x)*s(.17f,.42f,r.y);
 float strip=pulse(.35f,.39f,.573f,.64f,abs(r.x));
 return c+V{235,210,157}*(window+strip)+V{96,107,144}*s(.628f,.74f,abs(r.z));
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 Drop drop=path(d.frame);
 if(m==PAPER){
  c=lithograph(p);
  float r=hypot2(p.x,p.z);
  float mask=d.shade(p,n);
  float shadow=.65f+.35f*mask;
  float a=1-.53f*gauss((r-1.07f)/.145f)*gauss(drop.lift/.245f);
  if(r>4.616f&&r<4.723f)c=teal;
  if(abs(r-4.516f)<.016f)c=gold;
  return c*(a*shadow*(1+.018f*noise2(p.x*178,p.z*178)));
 }
 if(m==FLOOR){
  float weave=noise2(p.x*123,p.z*181);
  float f=abs(frac((p.x+p.z)*1.56f)-.5f),g=abs(frac((p.x-p.z)*1.56f)-.5f);
  c=c*(.88f+.12f*weave+.09f*ink(min(f,g)-.035f,.013f));
 }
 if(m==NAPKIN){
  float pin=min(abs(frac(uv.x*8)-.5f),abs(frac(uv.y*8)-.5f));
  c=mix(c,gold,ink(pin-.034f,.022f)*.55f);
 }
 if(m==MIRROR||m==BRASS||m==INNER){
   V r=reflect(-e,n);
   V env=room(r);
   if(r.y<-.06f){
    V tray=p-r*(p.y/r.y);
    float radial=hypot2(tray.x,tray.z);
    V visible=radial<4.77f?lithograph(tray):rgb(0x6a2536);
    if(radial>4.50f&&radial<4.75f)visible=gold;
    env=mix(env,visible,s(-.065f,-.13f,r.y));
   }
   V shaft=strawDirection(d.frame);V w=drop.straw-p;
   float j=dot(r,shaft),t=(dot(w,r)-dot(w,shaft)*j)/max(.001f,1-j*j),along=t*j-dot(w,shaft);
   if(t>0&&along>0&&along<2.08f&&len2(r*t-w-shaft*along)<sq(.055f))env=candy(along)*.882f;
   float fres=pow4(1-dot(n,e));
   float xdir=abs(r.x);
   float vertical=1-.69f*pulse(.76f,.833f,.944f,.973f,xdir);
   float keylight=pulse(-.92f,-.88f,-.846f,-.822f,r.x)*.61f+pulse(.887f,.917f,.934f,.965f,r.x)*.41f;
   float scratch=noise2(uv.y*354,uv.x*5);
   V v=env*V{.952f,.978f,1.f}*(vertical*.942f+.016f*scratch);
   v+=V{226,231,252}*(.045f+keylight+.39f*fres);
   if(m==MIRROR)return v*(.74f+.26f*s(.023f,.208f,p.y));
   if(m==INNER)return mix(v,rgb(0x2a1723),.54f)*(.57f+.43f*s(1.21f,2.17f,uv.y));
   return mix(v,gray(.64f*len(v)),.72f)*c*(1/221.f)+V{18,11,8};
 }
 if(m==STRAW){
   float u=uv.z+.089f*uv.x;
   c=candy(u);
   return d.base(GLAZE,p,n,e,c,uv,x,y,z);
 }
 if(m==GLASS){
  V r=reflect(-e,n);
  float vein=.5f+.5f*noise(uv*9),frost=ink(abs(uv.y+uv.z*.62f-.039f*vein)-.008f,.007f);
  float ice=pow4(1-abs(dot(n,e)));
  V transmitted=mix(rgb(0x699799),rgb(0xc5edfa),.53f+.482f*vein);
  return mix(transmitted,room(r),.235f+.46f*ice)+gray(49*frost+74*ice+pow16(sat(dot(d.lamp,r)))*169);
 }
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void pail(Stage&d){
 Drop a=path(d.frame);Local vessel{d,a.base};
 vessel.spin({{radius,.069f,0},{radius,.16f,0},{radius,1.612f,0},{radius,2.044f,0}},steel,MIRROR,154,8);
 vessel.spin({{radius-.06f,2.046f,0},{radius-.067f,1.99f,0},{.91f,.17f,0},{.01f,.17f,0}},steel,INNER,103,20);
 for(float h:{.055f,2.034f})vessel.ring(Y*h,radius-.017f,.054f,steel,BRASS,rx(pi/2),124,13);
 vessel.ring(Y*.149f,radius,.014f,gold,BRASS,rx(pi/2),112,8);
 vessel.ring(Y*1.955f,radius,.019f,gold,BRASS,rx(pi/2),120,8);
 vessel.rod(Y*.009f,Y*.142f,1.044f,steel,BRASS,72);
 for(float side:{1.f,-1.f}){
   Local handle=vessel.child({1.087f*side,1.377f,.014f},ry(pi*.5f*side));
   handle.rod({0,0,-.09f},{0,0,.116f},.173f,gold,BRASS,35,.118f);
   handle.rod({0,0,.11f},{0,0,.15f},.065f,black,MATTE,24);
   handle.ring({0,-.219f,.098f},.247f,.045f,gold,BRASS,ry(.41f*side),46,9);
 }
 for(int i=0;i<18;i++){
  V loc=xz(i*2.3999f)*(.713f*sqrtf((i+.5f)/18));
  float kick=pos(d.frame-48),h=1.89f+.109f*bipolar(193*i)+.39f*abs(sinf(kick*.211f))*expf(-kick*.141f);
  vessel.box(loc+Y*h,{.341f+.069f*bipolar(381*i),.365f+.058f*bipolar(711*i),.322f},steel,.047f,GLASS,ry(i*1.283f)*rx(i*.917f)*rz(i*.671f+kick*.014f*expf(-kick*.08f)));
 }
}
void set(Stage&d){
 float f=d.frame,t=smooth5(0,78,f);
 Drop drop=path(f);
 V aim=mix(V{.039f,.206f,.653f},V{0,1.012f,.0f},t);
 d.view(mix(V{2.84f,7.822f,5.388f},hero,t),aim,mix(6.62f,5.67f,t)-.193f*s(83,143,f),aim,42.f,-.082f*(1-t));
 d.sun({-.827f,1.f,.42f},O,12.4f);
 d.sky=rgb(0xf1dcce);d.ground=rgb(0x873249);d.ambient=.316f;d.fill=.138f;
 d.exposure=1.045f;d.softness=.038f;d.key={1.13f,.987f,.816f};d.edge={.512f,.342f,.233f};
 d.bloom=.106f;d.grain=1.81f;d.keep=1.011f;d.vignette=.61f;d.fogAmount=.139f;d.fogColour=rgb(0xc48e63);
 Local site{d};
 d.grid(FLOOR,10,10,[&](float u,float v){return Vertex{{18*u-9,-.26f,17*v-10},rgb(0x9f1930),O,Y};});
 site.rod({0,-.252f,0},{0,-.014f,0},4.922f,black,BRASS,116);
 site.rod({0,-.016f,0},{0,0,0},4.8f,porcelain,PAPER,121);
 site.ring(Y*.047f,4.807f,.065f,gold,BRASS,rx(pi/2),100,9);
 site.ring(-Y*.118f,4.894f,.087f,steel,BRASS,rx(pi/2),100,9);
 // Flaming folding napkin and a bell on the service tray.
 Local fan=site.child({-2.41f,.17f,-.936f},ry(-.328f)*rz(.08f));
 for(int i=-5;i<=5;i++){
   float a=i*.122f;
   V A={sinf(a-.066f)*1.71f,cosf(a-.066f)*1.71f,.096f*(i%2==0?1:-1)};
   V B={sinf(a+.066f)*1.71f,cosf(a+.066f)*1.71f,.096f*(i%2==0?-1:1)};
   d.grid(NAPKIN,5,5,[&](float u,float v){
    V p=mix(A,B,u)*v;return Vertex{fan.at(p),porcelain,p};
   });
 }
 fan.rod({0,-.172f,0},{0,.18f,0},.32f,gold,BRASS,44,.381f);
 fan.ring(Y*.175f,.371f,.034f,steel,BRASS,rx(pi/2));
 Local bell=site.child({2.113f,0,-.925f});
 bell.rod(O,Y*.152f,.764f,black,GLAZE,55);
 bell.ring(Y*.12f,.743f,.035f,gold,BRASS,rx(pi/2),48,9);
 bell.spin({{.669f,.173f,0},{.687f,.209f,0},{.598f,.469f,0},{.426f,.669f,0},{.249f,.757f,0},{.071f,.78f,0}},gold,BRASS,62,22);
 bell.rod(Y*.698f,Y*.941f,.079f,steel,BRASS);
 bell.ell(Y*.937f,{.217f,.064f,.217f},gold,BRASS);
 for(int i=-16;i<=16;i++){
  float x=i*.522f;
  site.box({x,2.f,-5.64f},{.494f,5.f,.302f},i%3?teal:black,.056f);
  site.bar({x,.0f,-5.439f},{x,4.1f,-5.439f},.023f,gold,BRASS);
  if(i%3==0)site.ell({x,1.23f,-5.37f},gray(.133f),V{427,285,114},LAMP);
 }
 pail(d);
 V slope=strawDirection(f);V elbow=drop.straw+slope*1.743f;
 V tip=elbow+V{.602f,.412f,-.096f};
 d.tube(STRAW,26,18,[&](float u){return mix(drop.straw,elbow,u);},porcelain,.058f);
 d.tube(STRAW,14,18,[&](float u){return mix(elbow,tip,u);},porcelain,.058f);
 site.ell(elbow,gray(.064f),berry,GLAZE);
 site.rod(tip-slope*.003f,tip,.051f,black);
}
}
