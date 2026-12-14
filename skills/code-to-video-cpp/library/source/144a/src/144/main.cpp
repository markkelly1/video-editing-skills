#include "bakery.hpp"
#include "gate.hpp"
// Cold street and warm shop photographed with a single colour balance.
constexpr V bulbs{1.46f,.726f,.316f},outside{.226f,.49f,1.03f};
void Stage::compose(float t){
 float move=s(-.54f,6.7f,t);
 V eye={-2.45f+1.387f*move,1.545f+.12f*move,6.07f-1.61f*move};
 V aim={-.366f+.183f*move,1.415f+.011f*sinf(t*.86f),.045f};
 view(eye,aim,6.72f-.43f*move,{-.021f,1.1f,.067f},13.6f,-.012f+.013f*move);
 sun({-.45f,1,-.43f},{0,1.3f,-.12f},7.4f);
 keep=.42f;softness=.18f;
 front(*this,t);racks(*this,t);
 box(SET,{0,-.109f,1.65f},{8,.079f,1.994f},dark,M{},32,5);
 box(PAINT,{0,.023f,-.146f},{5.402f,.166f,.2f},enamel*.58f);
 for(int i=0;i<14;i++)box(MATTE,{-4.722f+.737f*i,.01f,.311f},{.361f,.071f,.443f},ceramic*.53f);
 for(int k:{-1,1}){
  float x=k*4.66f;
  box(WOOD,{x,1.5f,-.4f},{1.47f,2.7f,.249f},oak*.29f);
  for(int i=0;i<25;i++){
   V p={x+1.61f*bipolar(i*19),.22f+2.26f*rnd(i+8174),-.12f};
   ell(LAMP,p,gray(.021f+.032f*rnd(i+14)),i%3?V{1.51f,.617f,.23f}:V{.185f,.461f,1.05f},M{},10);
  }
 }
}
V Stage::background(float x,float y){return outside*.068f;}
V Stage::material(int m,V p,V n,V E,V c,V uv,int x,int y,float z){
 if(m==LAMP||m==GLOW)return c;
 if(dot(n,E)<0)n=-n;
 V R=reflect(-E,n);
 float facing=sat(dot(E,n)),fres=pow4(1-facing);
 float slat=opening(time)-.042f;
 float outer=s(-.39f,.17f,p.z)+.29f*s(.03f,-.66f,p.z);
 float shadow=shade(p,n);
 float shadeLower=ao(x,y,n,z);
 float rough=noise(p*27);
 float timber=m==WOOD||m==PAINT?noise({p.x*7,p.y*165,p.z*25}):0;
 V C=c;
 C=C*(1+.029f*rough+.064f*timber);
 if(m==PASTE){
  float crumbs=octave(uv*17,3),flour=bell((uv.z-.15f)*1.65f)*sat(crumbs+.18f);
  C=mix(c,linen,flour*.54f)*(.84f+.35f*crumbs+.31f*sat(n.y));
 }
 float extraShine=m==METAL?.73f:m==PAINT?.14f:m==MATTE?.065f:.024f;
 V colour=C*outside*(.049f+.099f*sat(n.y+.4f))*(outer*(.69f+.31f*shadow));
 colour+=outside*((.017f+.14f*extraShine)*outer*sq(sat(R.y+.4f)));
 // Test a segment towards each pendant against the rolling shutter. Its
 // angular size supplies a penumbra where the warm rectangle meets the sill.
 for(int j=0;j<3;j++){
  V light={-.69f+1.12f*j,2.19f-.093f*(j%2),-.493f};
  V ray=light-p;float dr=len2(ray),d=sqrtf(dr);
  V L=ray/max(.001f,d);
  float trans=1;
  if(p.z>-.025f){
   V hit=p+ray*((p.z+.026f)/(p.z-light.z));
   trans=s(slat+.083f,slat-.066f,hit.y)*s(.74f,.838f,hit.y)*s(1.829f,1.756f,abs(hit.x-.41f));
   if(p.y<.694f&&p.z<.52f)trans*=.018f;
   if(p.x< -1.424f||p.x>2.267f)trans*=.045f;
  }
  float spec=pow16(sat(dot(L,R)));
  float direct=sat(dot(n,L));
  float diffuse=(.156f+.84f*direct)*trans;
  float bounce=.098f*s(.36f,-.18f,p.z)*trans;
  float falloff=.891f/(.26f+dr);
  colour+=bulbs*(C*(diffuse+bounce)+gray(extraShine*fabsf(spec)*trans))*(falloff*shadeLower);
 }
 if(m==PANE){
  float bars=sin(p.x*194)*.5f+.5f;
  float glow=bell((p.x+2.37f)/.493f)*bell((p.y-1.69f)/.272f);
  colour=outside*(.028f+.049f*bars)+V{.32f,.074f,.012f}*(.2f+.8f*bars)*glow;
  colour+=V{.046f,.031f,.007f}*noise({p.x*17,p.y*4,p.z});
 }
 float neon=1/(.145f+sq(p.x+2.37f)+sq(p.y-1.72f)+sq(p.z-.145f));
 colour+=V{.087f,.015f,.006f}*C*(neon*outer);
 if(m==SET){
  float f=octave({p.x*6,p.y,p.z*22},3);
  float open=s(1.14f,2.24f,slat);
  float amber=.35f*expf(-sq((p.x-.42f+f*.8f)/1.644f))*open;
  float seam=s(.008f,.022f,abs(frac(p.x*1.91f)-.5f))*s(.02f,.05f,abs(frac(p.z*3.70f)-.5f));
  colour=(outside*.049f+bulbs*(amber*.40f+.048f*neon)*(1+1.25f*f))*(.71f+.29f*seam);
 }
 // Blue skylight held on the painted door. Canopy bulbs make short arcs
 // across the brushed brass and scalloped cotton.
 float lampFall=1/(.58f+sq(2.57f-p.y)+sq(p.z-.80f));
 if(p.z>0){
  colour+=bulbs*C*((.087f*sat(n.y+.34f)+.023f)*lampFall);
  colour+=bulbs*(extraShine*.42f*lampFall*pow16(sat(R.y*.69f+R.z*.69f)));
 }
 if(m==CLOTH)colour+=C*(outside*.10f+bulbs*.178f)*(.92f+.08f*noise(p*206));
 if(m==METAL||m==PAINT){
  float rain=pow8(sat(.51f+.56f*noise({p.x*139,p.y*81,p.z*119})));
  colour+=outside*(.02f+extraShine*.21f)*rain;
 }
 if(m==PASTE)colour=colour+bulbs*(C*(.142f+.26f*sat(n.y)))*s(1.05f,1.41f,slat);
 if(m==METAL)colour+=outside*.019f+bulbs*.052f*(.3f+.7f*fres)*sat(.7f+R.x);
 if(m==PAINT&&p.z>-.07f&&p.z<.081f)colour+=outside*.031f*sat(1+rough*.22f);
 colour=colour*(.28f+.72f*shadeLower);
 return safe(colour);
}
void Stage::run(int f){
 expose((f+.5f)/24);
 bloomFilm(1.2f,{1,.26f,.088f},.224f,4.7f);
 bloomFilm(.64f,{1,.62f,.285f},.164f,14);
 bloomFilm(.78f,{1,.69f,.36f},.051f,38);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=x+y*w;float r=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
  V q=image[i]*(.98f-.67f*r);
  // Log exposure shoulders with unequal toe fog in the three dye layers.
  V c=filmcurve(q,.808f,.195f);
  c=mix(c,gray(luminance(c)),.05f);
  float n=bipolar(i+unsigned(f)*HZ);
  V dye={bipolar(f*HX+i),bipolar(f*HY+i),bipolar(f*HZ*3+i)};
  image[i]=V{.019f,.023f,.035f}+c*.958f+gray(n*.018f)+dye*.0081f;
 }
 writeRGB(image);
}
