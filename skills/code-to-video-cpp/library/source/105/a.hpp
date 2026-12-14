#include "photometry.hpp"
namespace a {
enum{wing=1,trim,carbon,metal,rake,tunnel,wall,wire,flap,stud,lamp};
constexpr float lead=-1.58f,hinge=.246f,flapL=.797f,nozzle=-2.932f;
float dip(float f){return sm(37,57,f)+.037f*sinf(.49f*max(0.f,f-57))*expf(-.14f*max(0.f,f-57));}
float slope(float f){return -.012f-.671f*dip(f);}
float camber(float u){return .212f-.085f*u-.127f*sinf(pi*u);}
float thickness(float u){return .268f*sqrtf(max(u,0.f))*(1-u)*(1.66f-.83f*u)+.022f*u;}
float bend(float u,float f){return .127f+u*flapL*sinf(slope(f));}
float foot(float f){return hinge+flapL*cosf(slope(f));}
float label(int i){return -.976f+.208f*i;}
V nozzlePoint(int i){return {nozzle,label(i),-.354f+.072f*i};}
// Every strand is indexed by a fixed nozzle and a point of release.
// Follow the attached streamlines in chord coordinates, then integrate
// the angular velocity about a convected vortex centre in the wake.
struct Tunnel{
 float f,stage;
 bool bypass;
 Tunnel(float frame,bool plain):f(frame),stage(dip(f)),bypass(plain){}
 V freeStream(int i,int seed,float x)const{
  float y0=label(i),z0=nozzlePoint(i).z,sign=i<=5?-1:1;
  float span=fabsf(y0-.167f),rise=sm(nozzle+.075f,lead+.36f,x);
  float u=sat((x-lead)/(hinge-lead)),u0=max(.0f,u);
  float wrap=expf(-sq(span/1.3f));
  float belly=.205f*expf(-sq((x+.955f)/1.07f))+.032f*sinf(pi*u0);
  float y=y0+rise*wrap*(belly*sign-.101f*sinf(pi*u0));
  float w=max(0.f,x-hinge),release=f-w/.088f;
  float onset=(x-hinge)*sm(hinge-.309f,hinge+.36f,x)+.109f*bell((x-hinge)/.218f);
  float deflect=onset-.52f*((onset-.817f)+sqrtf(sq(onset-.817f)+.12f));
  float flap=sin(slope(release))*deflect*expf(-max(0.f,w-.72f)*.64f);
  y+=flap*wrap*(sign>0?.67f:1.12f);
  float len=x-nozzle,drift=sat(len*.61f);
  float b=.041f*seed;
  float a=4.19f*x-.332f*f+1.14f*i+b;
  float flutter=(.003f+.009f*drift+.027f*sm(.39f,2.7f,x));
  y+=flutter*drift*(sinf(a)*.65f+.41f*sinf(1.67f*a+.83f*seed))+(.0067f*seed+drift*(.009f*noise(a*1.7f,6.f*seed)+.004f*noise(a*3.1f,2.12f*i)));
  // Enforce the no-through condition on the near-wall streaks,
  // including the underside while the trailing flap is pitching.
  float xEnd=foot(f);
  if(x>lead-.22f&&x<xEnd+.36f){
   float c=x<hinge?camber(u0):.127f+tanf(slope(f))*(min(x,xEnd)-hinge);
   float d=x<hinge?thickness(u0):.041f;
   float clearance=sign*(y-c)-d-.057f;
   float correction=.5f*(sqrtf(clearance*clearance+.0016f)-clearance);
   y+=sign*correction*sm(lead-.22f,lead,x)*sm(xEnd+.36f,xEnd,x);
  }
  float z=z0+drift*(.025f*seed+.032f*cosf(a*.84f));
  return {x,y,z};
 }
 V streak(int i,int seed,float x)const{
  V p=freeStream(i,seed,x);
  if(x<.855f||bypass)return p;
  float age=max(0.f,f-51);
  float spin=sm(50,117,f);
  V centre={1.865f+.527f*sm(58,142,f),-.518f+.267f*sm(62,126,f),0};
  float width=.552f+.198f*sm(63,123,f);
  V d=p-centre;
  float r2=(sq(d.x)+sq(d.y))/(width*width);
  float excite=sm(.855f,1.64f,x);
  // Midpoint quadrature of the angular rate at invariant radius.
  float angle=0;
  for(int k=0;k<7;k++){
   float at=age*((k+.5f)/7);
   float speed=.178f*sm(0,21,at)*(.82f+.18f*cosf(.105f*at));
   angle+=speed*expf(-r2*(1.034f+.134f*sinf(.068f*at)))*(age/7);
  }
  angle*=excite*(1+.011f*seed+.038f*sinf(d.z*5+.061f*f));
  V v=rz(d,angle);
  float stream=6.23f*x+.475f*f+seed*.87f;
  float grain=.025f*spin*expf(-r2*.37f);
  v+=V(noise(3*d.x-d.y,stream*.34f),noise(2*d.y+d.x,stream*.34f),0)*grain;
  v.z+=spin*.191f*sinf(angle+.64f*i)*expf(-.518f*r2);
  return centre+v;
 }
};
struct Vapour{
 Pass& g;vector<float> cloud;
 Vapour(Pass &p):g(p),cloud(g.W*g.H){}
 void put(V q,float size,float density){
  float r=max(1.f,size*g.fl/q.z),ir=1/(r*r);
  int x0=max(0,int(q.x-r)),x1=min(g.W-1,int(q.x+r)),y0=max(0,int(q.y-r)),y1=min(g.H-1,int(q.y+r));
  for(int y=y0;y<=y1;y++){
   float y2=sq(y+.5f-q.y);
   for(int x=x0;x<=x1;x++){
    int k=y*g.W+x;float a=1-(sq(x+.5f-q.x)+y2)*ir;if(a<=0)continue;
    float z=g.depth[k];if(z>0&&q.z>z+size)continue;
    float transmit=z>0?sat(.66f+(z-q.z)/size):1;
    cloud[k]+=a*a*density*transmit;
   }
  }
 }
 void expose(const Tunnel &wind){
  for(int i=0;i<11;i++)for(int k=-2;k<=2;k++){
   V previous;bool first=true;
   for(int j=0;j<=666;j++){
    float x=nozzle+7.56f*j/666;
    V p=wind.streak(i,k,x);
    float age=sat((x-nozzle)/6.4f);
    float windx=x-.088f*wind.f;
    float pulse=.71f+.257f*noise(3.17f*windx,2.32f*i)+.27f*noise(9.7f*windx,3.19f*i+k)+.26f*sinf(4.9f*windx+2.3f*i)+.12f*sinf(13.72f*windx+3.8f*i);
    float size=(.019f+.006f*abs(k))*(.79f+.31f*age+.14f*noise(6*windx,i));
    float depth=.168f*max(.17f,pulse)/(1+.31f*abs(k));
    V q=g.project(p);
    if(!first){
     float gap=rad(q.x-previous.x,q.y-previous.y)*q.z/g.fl;
     int n=clamp(1+int(gap/(size*.585f)),1,18);
     float strength=depth*(.591f+.409f*min(3.14f,gap/.01135f))/n;
     for(int h=1;h<=n;h++)put(mix(previous,q,h/float(n)),size,strength);
     if(k==0)put(q,.088f*(.68f+age),.014f*pulse);
    }
    previous=q;first=false;
   }
  }
  for(int y=0;y<g.H;y++)for(int x=0;x<g.W;x++){
   int k=y*g.W+x;float d=cloud[k];
   if(d<1e-6f)continue;
   float alpha=1-expf(-d*1.52f);
   V glow=mix(V(.28f,.58f,.98f),V(1.13f,1.21f,1.23f),sat(d));
   g.im[k]=mix(g.im[k],glow,alpha);
  }
 }
};
void scene(Pass& g){
 Tunnel wind(g.F,g.control);
 float track=sm(20,135,g.F),drop=wind.stage;
 V eye={2.32f-2.8f*track,1.65f-.84f*track,9.91f};
 g.lens(eye,{- .166f+.618f*track,-.056f-.037f*track,0},7.86f-.94f*track,7.1f,.042f-.091f*track);
 g.sun({-.38f,.95f,.47f},ZERO,9.3f,1248,1.8f);
 g.bloom=.137f;g.vig=.26f;g.aoGain=.73f;
 g.box(tunnel,{0,0,-2.54f},{14,7,.311f});
 for(int j:{-1,1}){
  g.box(wall,{0,2.084f*j,-.84f},{15,.245f,5.4f},.068f);
  for(int i=0;i<3;i++)g.box(lamp,{0,j*1.934f,-2.19f+1.75f*i},{14,.041f,.044f});
  for(int i=-9;i<=9;i++)g.box(rake,{i*.758f,2.051f*j,-.55f},{.068f,.18f,4.74f},.022f);
 }
 for(int i=-4;i<=4;i++)g.box(wall,{i*1.27f,0,-2.376f},{.044f,4.04f,.046f},.017f);
 // Inverted cambered section, leading edge solid and a contrasting tip.
 float z0=-1.043f,z1=.86f;
 auto section=[&](float u,int sign,float z){
  float p=u*u;
  return V{mix(lead,hinge,p),camber(p)+thickness(p)*sign,z};
 };
 auto tail=[&](float u,int s,float z){
  float b=.021f*(1-.76f*u)+.021f*sinf(u*pi);
  return V{hinge,.127f,z}+rz({u*flapL,b*s},slope(g.F));
 };
 for(int s:{-1,1}){
  g.patch(wing,88,12,[&](float u,float v){return section(u,s,mix(z0,z1,v));});
  g.patch(flap,38,9,[&](float u,float v){return tail(u,s,mix(z0,z1,v));});
 }
 for(float z:{z0,z1}){
  g.patch(wing,93,3,[&](float u,float v){return mix(section(u,-1,z),section(u,1,z),v);});
  g.patch(trim,38,3,[&](float u,float v){return mix(tail(u,-1,z),tail(u,1,z),v);});
 }
 for(int j=0;j<2;j++){
  float z=j?z1:z0;
  for(int s:{-1,1})g.tube(trim,[&](float t){return section(t,s,z);},.008f,74,6);
 }
 g.cylinder(metal,{hinge,.127f,z0-.073f},{hinge,.127f,z1+.048f},.047f,32);
 for(float x:{-1.37f,-1.025f,-.61f,-.256f,.061f,hinge}){
  float y=camber((x-lead)/(hinge-lead));V o={x,y,z1};
  g.cylinder(carbon,o,o+Z*.022f,x==hinge?.074f:.034f,24,.005f);
  g.cylinder(stud,o+Z*.021f,o+Z*.031f,x==hinge?.044f:.018f,6);
 }
 // Rear strut attaches wing root to the balance, with a travelling ram.
 V root={-.51f,.067f,-.883f},fixed={-.012f,1.58f,-.865f},end=tail(.63f,1,-.864f);
 g.box(wing,root+Y*.897f,{.178f,1.983f,.172f},.082f);
 g.box(carbon,root+Y*1.703f,{.389f,.372f,.352f},.066f);
 g.cylinder(metal,root+Y*1.513f,fixed,.061f);
 g.cylinder(metal,fixed,end,.027f);
 g.cylinder(trim,fixed,mix(fixed,end,.512f),.069f,24,.014f);
 g.ell(metal,end,V(.055f));g.ell(stud,fixed,V(.103f));
 // A staggered comb of brass-lipped smoke probes.
 g.cylinder(rake,nozzlePoint(0)-Y*1.13f-X*.492f,nozzlePoint(10)+Y*1.26f-X*.492f,.105f);
 for(int i=0;i<11;i++){
  V o=nozzlePoint(i);
  g.cylinder(rake,o-X*.592f,o-X*.33f,.089f,20,.013f);
  g.lathe(metal,o,X,{{.06f,-.392f},{.06f,-.16f},{.038f,-.093f},{.038f,-.015f},{.026f,0},{.023f,0}},26);
  g.ring(trim,o-X*.023f,X,.039f,.007f,24,8);
 }
 g.develop([&](Hit h){
  V p=h.p;
  if(h.m==tunnel){
   float a=p.x*8,b=p.y*9.23f;
   float dotgrid=sm(.35f,.405f,rad(saw(a+(floorf(b+.5f)*.5f)),saw(b)));
   float grad=.76f*bell((p.y-.72f)*.77f)+.68f*bell((p.x-2.3f)*.469f);
   return (V(.009f,.034f,.071f)*(.32f+grad)+V(.0018f,.004f,.009f)*dotgrid)*h.ao;
  }
  if(h.m==lamp)return V(.22f,.38f,.61f);
  if(h.m==metal||h.m==stud)return brightMetal(h,g.L);
  if(h.m==wing||h.m==flap||h.m==trim){
   float stripe=h.m==wing?(abs(saw((p.x-.071f)*4))<.11f&&p.x<-.62f&&p.x>-1.027f&&p.z<.54f):0;
   V colour=rgb(stripe?0x1c2330:h.m==trim?0xff6711:h.m==flap?0xf09212:0xffc30f);
   return finish(h,g.L,colour,.147f,.58f);
  }
  return finish(h,g.L,rgb(h.m==rake?0x314559:h.m==carbon?0x101622:0x13273c),.061f,.19f);
 },[](V){return V(.002f,.006f,.013f);});
 Vapour smoke(g);smoke.expose(wind);
}
}
