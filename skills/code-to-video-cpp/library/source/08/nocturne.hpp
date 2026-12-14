// C. A scraped and burnished plate. The gust springs the ribs and frees the hook.
#pragma once
#include "media.hpp"
namespace burr {
enum {Iron=1,Brass,Glass,Stone,Timber,Slate,Window,Shingle,Canopy,Bone,Rod,Drop,Slab,Tower,Chain,Smoke,Fan,Spike,Pearl,Post,Button,Shaft,Hub};
constexpr V peg={-1.04f,1.094f,.296f};
const V luna=unit(V(.345f,.516f,-1));
inline V grayscale(float f){return V(f);}
void brick(Screen&r,int id,V p,V size,V a,Basis b={}){
 for(int k=0;k<3;k++)for(int h:{-1,1}){
  V n=(k==0?X:k==1?Y:Z)*h,ex=k==0?Z:X,ey=k==1?Z:Y;
  float sx=dot(ex,size),sy=dot(ey,size);
  r.patch(id,1,1,[&](float u,float v){
   V q=(n*.5f+ex*(u-.5f)+ey*(v-.5f))*size;
   return Sample{p+b(q),a,u*sx,v*sy};
  });
 }
}
void turned(Screen&r,int id,V p,initializer_list<pair<float,float>>profile,V a,int N=16){
 vector<pair<float,float>> ring(profile);
 r.patch(id,N,(int)ring.size()-1,[&](float u,float v){
  auto [h,rad]=ring[int(v*(ring.size()-1)+.5f)];
  return Sample{p+V{rad*c(tau*u),h,rad*s(tau*u)},a,u,h};
 },true);
}
struct Gale {
 float t,bend,off,free,corkscrew;
 V hand,rod,cap,axis,across,out,center;
 Gale(float t):t(t){
  float f=sat((t-.476f)/.524f);f=(f-.053f*(1-expf(-f/.053f)))/.947f;free=f;
  float pin=min(t,.476f);
  float wiggle=.067f*s(33*pin)+.038f*c(19*pin);
  float tension=smooth(.20f,.43f,pin);
  float a=.193f+wiggle+.462f*tension;
  float z=-.533f+.115f*s(16*pin);
  bend=smooth(.292f,.434f,t);
  off=smooth(.394f,.49f,t);
  corkscrew=.09f*s(26*t)+.47f*tension+3.31f*f;
  float theta=a+6.96f*(1.42f*f-.42f*f*f);
  float dz=z*(1-smooth(.0f,.38f,f))+.41f*s(f*7.7f);
  axis=unit(V{c(theta),s(theta),dz});
  across=unit(cross(Z,axis));out=cross(axis,across);
  V x=unit(V{c(a),s(a),z}),y=unit(cross(Z,x));
  // Seat the inside of the tilted hook against the round end of
  // the peg. Draw it axially clear before the first free rotation.
  constexpr float button=.068f,grip=.042f;
  V pinHome=peg+x*(.134f-button-grip)+Z*(.071f+.225f*off);
  V start=pinHome-y*.133f+x*1.24f;
  V flight={5.63f*f*(.51f+.49f*sqr(f)),6.03f*f*(1.65f-.65f*f),-2.66f*f*f};
  center=start+flight;
  rod=center-axis*1.24f;hand=rod+across*.133f;cap=rod+axis*1.624f;
 }
 V fan(float a,float u,float v)const{
  float phi=(a+v)*tau/9.f+corkscrew;
  float flare=smooth(.304f+.037f*c(3*phi),.422f+.031f*c(phi+1),t);
  float sweep=.573f*(2*flare-1)+.086f*s(17*t+phi*2)*hump(bend);
  float radius=sqr(1.052f*1.052f-sq(sweep));
  float y=sweep*sq(u)*(.8f+.2f*u);
  V d=across*c(phi)+out*s(phi);
  float pulse=.051f*(.28f+.72f*u)*s(22*t+3*phi);
  float x=radius*u*(1-.073f*hump(v));
  y+=.052f*(1-1.57f*flare)*hump(v)*u+pulse*u+.024f*hump(v)*s(16*u+33*t)*u;
  return cap+d*x+axis*y;
 }
};
void brolly(Screen&r,const Gale&g){
 float t=g.t;
 auto hook=[&](float u){
  float a=u*3.766f;
  return g.hand-.134f*(g.axis*s(a)+g.across*c(a));
 };
 r.pipe(Rod,hook,[&](float u){return .033f+.009f*hump(u);},V(.81f),29,9);
 r.ball(Brass,hook(1),V(.041f),V(1.f),{},13);
 r.link(Rod,g.rod,g.rod+.267f*g.axis,.036f,V(.41f),12,10);
 for(int k=0;k<4;k++)r.link(Brass,g.rod+g.axis*(.159f+.027f*k),g.rod+g.axis*(.17f+.027f*k),.038f,V(.81f),2,11);
 r.link(Shaft,g.rod+.25f*g.axis,g.cap+.151f*g.axis,.0215f,V(.66f),18,15);
 r.ball(Brass,g.cap+g.axis*.151f,V(.031f),V(.8f),{},12);
 float ring=.51f-.272f*g.bend;
 V collar=g.cap-g.axis*ring;
 r.link(Hub,collar-g.axis*.056f,collar+g.axis*.083f,.039f,V(.82f),10,12);
 for(int j=0;j<9;j++){
  r.patch(Canopy,35,18,[&](float u,float v){
   return Sample{g.fan(j,u,v),V(.86f+.07f*rnd(j)),u,v};
  });
  auto rib=[&](float u){return g.fan(j,u,.0f)-g.axis*.004f;};
  r.pipe(Iron,rib,[&](float f){return .011f-.004f*f;},V(.21f),27,6);
  r.link(Bone,collar,rib(.61f),.009f,V(.30f),6,7);
  r.ball(Brass,rib(.61f),V(.022f),V(.47f),{},9);
  r.pipe(Iron,[&](float v){return g.fan(j,1,v);},[&](float f){return .008f;},V(.15f),19,6);
  r.ball(Brass,rib(1),V(.021f),V(.91f),{},11);
 }
 r.ball(Hub,g.cap,V(.061f),V(.88f),{},14);
 // Rain shaken off the perimeter at the snap, following separate ballistic arcs.
 Rng R{211};
 for(int j=0;j<360;j++){
  float birth=R(.326f,.438f),age=t-birth;
  if(age<=0||age>.18f)continue;
  // Deterministic streams as droplets are born.
  Gale at(birth);
  V p=at.fan(j%9,.82f+.17f*hsh(j,1),hsh(j,2));
  V vel=at.axis*(3.3f+5*hsh(j,3))+(p-at.cap)*(1+5*hsh(j,4))+Y*(2+4*hsh(j,5));
  V now=p+vel*age-Y*(42*age*age);
  float rad=(.003f+.009f*hsh(j,6))*smooth(.18f,.115f,age);
  r.ball(Pearl,now,V(rad,rad*1.42f,rad),V(1.4f),{},6);
 }
}
void gaslight(Screen&r,V base,float size){
 auto P=[&](float x,float y,float z){return base+V{x,y,z}*size;};
 turned(r,Iron,base,{{0,.119f},{.171f,.131f},{.408f,.106f},{.467f,.121f},{.53f,.076f},{1.913f,.048f},{1.949f,.088f},{2.015f,.064f},{2.083f,.11f},{2.141f,.15f},{2.197f,.202f}},V(.106f),14);
 for(int j=0;j<6;j++){
  auto edge=[&](float u,float v){
   float a=(j+u)*tau/6;
   float rad=(.157f+.083f*v);
   return P(rad*c(a),2.213f+v*.43f,rad*s(a));
  };
  r.patch(Glass,2,2,[&](float u,float v){
   return Sample{edge(u,v),V(2.19f),u,v};
  });
  r.link(Iron,edge(0,0),edge(0,1),.014f,V(.04f),5);
  r.link(Iron,edge(0,0),edge(1,0),.023f,V(.04f),5);
  r.link(Iron,edge(0,1),edge(1,1),.029f,V(.04f),5);
 }
 turned(r,Iron,base,{{2.643f,.232f},{2.674f,.283f},{2.727f,.231f},{2.792f,.14f},{2.834f,.076f},{2.878f,.095f},{2.904f,.05f},{3.011f,.012f}},V(.18f),6);
 for(float h:{-1.f,1.f}){
  r.pipe(Iron,[&](float u){
   float phi=u*7.89f;
   return P(h*(.107f-.138f*(1-.93f*u)*c(phi)),2.026f-.142f*(1-u)*s(phi),0);
  },[&](float u){return .012f;},V(.35f),21,6);
 }
}
void promenade(Screen&r){
 r.patch(Slab,56,39,[&](float u,float v){
  float x=u*29-12,z=v*6.55f-1.24f;
  return Sample{{x,0,z},V(.175f),x,z};
 });
 brick(r,Stone,{.2f,.139f,-1.11f},{19,.27f,.37f},V(.18f));
 r.link(Iron,{-11,.936f,-1.09f},{12,.936f,-1.09f},.042f,V(.085f),74,10);
 for(int i=-10;i<=16;i++){
  float x=.535f*i;
  r.link(Iron,{x,.241f,-1.09f},{x,.947f,-1.09f},.021f,V(.09f),5,6);
  for(int h:{-1,1}){
   r.pipe(Iron,[&](float u){
    float a=u*7.69f;
    return V{x+h*(.127f-.123f*(1-.85f*u)*c(a)),.539f+.314f*(1-u)*s(a),-1.09f};
   },[&](float u){return .014f;},V(.09f),21,6);
  }
 }
 for(int i=-1;i<=2;i++)gaslight(r,{i*4.67f-2.051f,0,-1.09f},1);
 V root={peg.x,0,.086f};
 turned(r,Post,root,{{0,.139f},{.082f,.144f},{.146f,.12f},{.18f,.109f},{.21f,.131f},{.29f,.098f},{.922f,.062f},{.955f,.088f},{1.064f,.083f},{1.09f,.088f},{1.137f,.081f},{1.162f,.121f},{1.211f,.123f},{1.23f,.069f}},V(.166f),19);
 r.ball(Brass,root+Y*1.291f,V(.097f),V(.48f),{},17);
 r.link(Brass,peg-Z*.19f,peg+Z*.082f,.051f,V(.44f));
 r.ball(Button,peg+Z*.071f,V(.068f),V(.48f),{},20);
 for(int h:{-1,1}){
  auto chain=[&](float u){return root+V{h*3.16f*u,1.013f-.597f*hump(u),-.1f};};
  r.pipe(Chain,chain,[&](float){return .013f;},V(.13f),38,7);
  for(int i=1;i<23;i++){
   float u=i/23.f;V p=chain(u);
   r.ball(Chain,p,V(.032f,.021f,.023f),V(.14f),{},7);
  }
  turned(r,Iron,root+V(h*3.16f,0,-.1f),{{0,.091f},{1.014f,.064f},{1.088f,.091f},{1.102f,.042f}},V(.143f),12);
 }
}
void rooftops(Screen&r){
 r.casts=false;Rng R{650};
 for(int depth=0;depth<3;depth++)for(int j=-11;j<=14;j++){
  float x=j*2.27f+R(-.25f,.25f)+depth*.39f,z=-8.9f-depth*6.24f+R(-.42f,.42f);
  float ht=R(.44f,2.09f)+.76f*depth,w=R(1.86f,2.65f),a=R(.085f,.192f);
  brick(r,Window,{x,ht-3,z},{w,6,2.19f},V(a));
  brick(r,Slate,{x,ht-.042f,z},{w+.106f,.135f,2.32f},V(.075f));
  float pitch=R(.34f,.94f);
  for(float h:{-1.f,1.f}){
   r.patch(Shingle,4,5,[&](float u,float v){
    return Sample{V{x+(u-.5f)*w,ht+pitch*v,z+h*1.12f*(1-v)},V(.21f),u,v};
   });
  }
  for(int i=0;i<3;i++){
   float q=R(-.96f,.96f),y=ht+R(.63f,1.64f);
   brick(r,Slate,{x+q,(y+ht)*.5f,z-.12f},{.207f,y-ht,.23f},V(.04f));
   brick(r,Stone,{x+q,y,z-.12f},{.282f,.113f,.279f},V(.24f));
  }
 }
 auto belfry=[&](V base,float height,float w){
  V top=base+Y*height;
  brick(r,Window,base+Y*((height-6)/2),{w*1.49f,6+height,w*1.41f},V(.048f));
  for(float h:{-.7f,-.24f,.0f})brick(r,Stone,top+Y*h,{w*1.67f,.094f,w*1.62f},V(.082f));
  turned(r,Tower,top,{{0,.778f*w},{.144f,.85f*w},{.21f,.697f*w},{.805f,.246f*w},{1.37f,.079f*w},{1.41f,.09f*w},{1.52f,.171f*w},{1.59f,.078f*w},{2.34f,.015f*w}},V(.081f),8);
  for(float x:{-1.f,1.f})for(float z:{-1.f,1.f}){
   V q=top+V(.642f*x*w,0,.637f*z*w);
   turned(r,Tower,q,{{-.28f,.088f},{.291f,.146f},{.97f,.012f}},V(.067f),6);
  }
  r.link(Iron,top+V(-.178f,2.11f,0),top+V(.178f,2.11f,0),.032f,V(.12f));
 };
 belfry({-4.83f,0,-8.1f},3.49f,1.05f);
 belfry({3.15f,0,-10.81f},4.68f,.84f);
 belfry({14.94f,0,-7.06f},7.961f,.96f);
 belfry({-3.115f,0,-10.21f},6.16f,.844f);
 belfry({9.36f,0,-10.43f},3.16f,1.08f);
 belfry({16.12f,0,-17.06f},11.82f,1.68f);
 r.casts=true;
}
void storm(Screen&r){
 Rng R{7290};float t=r.t;
 r.casts=false;
 for(int j=0;j<6130;j++){
  float z=R(-6.6f,3.31f);
  float x0=R(0,19),y0=R(0,13.1f);
  float dx=R(10,20),dy=R(23,31);
  float x=-5.2f+19*fract((x0+t*dx+4.48f*s(2.34f*t-.75f))/19);
  float y=-.01f+13.1f*fract((y0-t*dy)/13.1f);
  float amount=R(.105f,.541f),length=R(.048f,.182f),thick=R(.001f,.0054f);
  V D=unit(V(dx+10.48f*c(2.34f*t-.75f),-dy,0)),normal=unit(cross(r.view.z,D));
  V p={x,y,z};
  r.patch(Drop,1,1,[&](float u,float v){return Sample{p+u*length*D+(v-.5f)*thick*normal,V(amount),u,v};});
 }
 r.casts=true;
}
struct Plate{
 // Staggered rows of pits in a rocked plate. Raising the tone burnishes the deepest grain last.
 static constexpr int N=1024;
 vector<float> rough;
 Plate():rough(N*N){
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){
   float d=rnd(x,y);
   float a=noise(.47f*x+.23f*y,.92f*y-.274f*x);
   float b=noise(.84f*x-.52f*y,.32f*y+.18f*x);
   float k=.46f*d+.54f*a+.42f*b;
   rough[x+y*N]=sat(.49f+.84f*k);
  }
 }
 V operator()(float l,int x,int y)const{
  V paper=V(255,249,227),iron=V(6,9,17);
  if(control)return mix(iron,paper,sat(l));
  float rank=rough[(x&1023)+(y&1023)*N];
  float v=sat(l);
  float p=smooth(rank-.108f,rank+.108f,v);
  float f=sat(v+(.252f+.112f*hump(v))*(p-v));
  V ink=mix(iron,paper,f)+V(-12,-1,21)*hump(f);
  return ink;
 }
};
float clouds(V dir,float t){
 float x=dir.x/(.26f-dir.z),y=dir.y/(.26f-dir.z);
 return fbm(x*4.16f-.42f*t,y*12.8f)+.24f*fbm(x*12.82f-.84f*t,y*32.1f);
}
float sky(V dir,float t){
 float k=dot(dir,luna),rho=2-2*k;
 float mass=clouds(dir,t);
 float f=.239f+.219f*mass+.278f*expf(-rho*6.7f);
 f+=.088f*bell(0,.23f,dir.y);
 if(rho<.0352f){
  float feature=fbm(41*dir.x+7,41*dir.y+26);
  float maria=fbm(18*dir.x+23,18*dir.y+51)+.21f*feature;
  feature-=.71f*smooth(.18f,.64f,maria);
  f=1.019f+.135f*feature+.26f*min(.0f,mass)-.078f*pow4(rho/.0352f);
 }
 return f;
}
void draw(Screen&r){
 float t=r.t;
 Gale g(t);
 float air=smooth(.424f,.97f,t),flight=g.free;
 V look=V{-.044f,1.166f,.128f}+(g.center-V{-.011f,1.35f,.0f})*V{.8f, .77f,.81f};
 look+=V{.18f,.141f,0}*g.bend;
 look.y+=.151f*(1-air)+.254f*bell(.581f,.058f,t)+.234f*bell(.753f,.079f,t);
 V eye={.40f+1.897f*air,1.12f+2.328f*air,5.044f+.42f*air};
 look=mix(look,V{4.76f,7.012f,-2.49f},smooth(.76f,1.f,t));
 float height=2.995f+.167f*g.bend+1.87f*air;
 r.lens(eye,look,height,luna,6.92f,unit(V(.047f*s(4*t)*air,1,.0f)));
 rooftops(r);promenade(r);brolly(r,g);storm(r);
 static Plate plate;
 V bulb1={-2.051f,2.428f,-1.09f},bulb2={2.619f,2.428f,-1.09f};
 V ray1=unit(bulb1-eye),ray2=unit(bulb2-eye);
 float d1=len(bulb1-eye),d2=len(bulb2-eye);
 r.print([&](const Hit&f,V n,V p,V ray,int i,int x,int y){
  V dir=unit(ray);
  float l=0;
  if(!f.id)l=sky(dir,t);
  else{
   float nl=dot(n,luna),edge=pow4(1-sat(-dot(n,dir)));
   float r1=dot(p-bulb1,p-bulb1),r2=dot(p-bulb2,p-bulb2);
   float lamp=1/(.115f+r1)+1/(.115f+r2);
   float light=abs(nl);
   float wet=pow4(pow4(sat(dot(n,unit(luna-dir)))));
   float cav=r.cavity(i,r.F/(f.z*3.42f));
   float sh=(f.z<9.6f?r.shadow(p,.011f+.023f*(1-light)):1);
   l=f.a.x*(.058f+.575f*sat(nl)*sh+.193f*lamp);
   l+=.072f*edge+.311f*wet*sh;
   if(f.id==Window){
    float u=fract(2.254f*f.u),v=fract(1.42f*f.v);
    float h=hsh(int(2.254f*f.u)+int(f.a.x*2131),int(1.42f*f.v));
    if(u>.236f&&u<.76f&&v>.15f&&v<.824f){
     l=(h<.256f?.82f:.019f)*(abs(u-.5f)<.036f||abs(v-.41f)<.043f?.27f:1.f);
    }
   }
   if(f.id==Glass)l=1.37f;
   if(f.id==Brass)l+=.127f+.325f*edge+.31f*light;
   if(f.id==Hub){
    // Keep the sliding collar in dark steel so it connects the shaft
    // to the ribs even against a middle-grey patch of sky.
    float fall=1-smooth(.036f,.206f,flight);
    float strip=pow4(pow4(sat(dot(n,unit(unit(bulb1-p)-dir)))));
    l=.021f+fall*(.091f*light+.62f*strip+.14f*wet);
   }
   if(f.id==Post||f.id==Button){
    V toward=unit(bulb1-p);
    float burnish=pow4(pow4(sat(dot(n,unit(toward-dir)))));
    if(f.id==Button)l=.287f+.704f*sat(dot(n,toward))+.93f*burnish+.221f*wet;
    else{
     float band=bell(.948f,.015f,p.y)+bell(1.149f,.021f,p.y)+bell(.209f,.016f,p.y);
     // Reflect the left gas mantle as a slender wet stripe on iron.
     V lampNormal=unit((toward-dir)*V(1,0,1));
     float line=pow4(pow4(sq(sat(dot(n,lampNormal)))));
     l+=.344f*line+.16f*burnish+.10f*sat(dot(n,toward))+.493f*band*(.42f+.58f*light);
    }
   }
   if(f.id==Rod||f.id==Bone||f.id==Shaft){
    l=mix(.414f+.605f*light+.224f*edge,.013f+.064f*light+.099f*edge,smooth(.036f,.204f,flight));
    l+=.186f*pow4(light)*bell(.132f,.08f,flight);
    if(f.id==Shaft){
     // Leave a line of burr on the underside to cut across the
     // pale gores, then let the unlit silhouette take over.
     float side=dot(n,g.across),fall=1-smooth(.091f,.218f,flight);
     l=mix(l,.973f,.72f*fall*smooth(.04f,.66f,side));
     l=mix(l,.023f,fall*smooth(.028f,.282f,-side));
    }
   }
   if(f.id==Canopy){
    float fall=1-smooth(.067f,.426f,flight);
    float gloss=pow4(1-sat(-dot(n,dir)));
    float tint=.277f+.988f*lamp+.312f*light+.186f*abs(dot(n,unit(bulb1-p)));
    l=f.a.x*tint*fall+.018f+(.051f+.14f*fall)*gloss+.117f*pow4(sat(nl));
    l*=1-.24f*bell(.5f,.231f,f.v);
    float hem=abs(f.u-.918f);
    if(hem<.017f||abs(f.u-.871f)<.006f)l*=.241f;
    if(f.v<.009f||f.v>.991f)l=.032f;
   }
   if(f.id==Slab){
    float h=noise(p.x*19,p.z*22)+.6f*noise(p.x*37,p.z*83);
    float u=fract(1.82f*p.x+.48f*floor(p.z*3.4f));
    float v=fract(3.4f*p.z);
    float r1=sq(dir.x-ray1.x)+sq(dir.z-ray1.z),r2=sq(dir.x-ray2.x)+sq(dir.z-ray2.z);
    float mir=expf(-36*r1)+expf(-43*r2)+.29f*expf(-28*sq(dir.x-luna.x));
    l=.064f+(.35f+.45f*h)*mir+.059f*h+.21f*wet;
    if(u<.022f||v<.032f)l*=.14f;
   }
   if(f.id==Drop)l=(dot(dir,luna)>.982f?.37f:.19f+f.a.x*(.705f+.64f*lamp));
   if(f.id==Pearl)l=.955f;
   float mist=smooth(5.8f,21.6f,f.z);
   if(f.id==Window||f.id==Stone||f.id==Slate||f.id==Shingle||f.id==Tower){
    float fog=.384f+.192f*bell(.42f,2.1f,p.y)+.039f*s(2.21f*p.x+2*p.z);
    l=mix(l,fog,mist*.69f);
   }
   if(f.id!=Drop)l*=1-.372f*cav;
  }
  auto haze=[&](V u,float z){
   float dis=max(0.f,2-2*dot(dir,u));
   return (.628f*expf(-105*dis)+.161f*expf(-14*dis))*smooth(z*.62f,z,f.z);
  };
  l+=(haze(ray1,d1)+haze(ray2,d2))*(f.id==Iron?.24f:1);
  l*=1-.31f*sq((x+.5f)/r.W*2-1)-.121f*sq((y+.5f)/r.H*2-1);
  V ink=plate(l,x,y);
  if(f.id==Rod||f.id==Bone||f.id==Shaft)ink=mix(ink,V(238,239,232)*sat(l),.587f);
  return ink;
 },3.61f);
}
}
