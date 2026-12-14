// A weighted rocker. The lower arc of the turned body rolls without slipping.
#include "craft.hpp"
const V beech=rgb(0xffc885),oak=rgb(0xd68443),walnut=rgb(0x8b4526),paint=rgb(0xfb6020);
constexpr float floorY=-1.153f,R=.793f;
struct Rocker{
 Stage& d;float t,angle,spin,hop,after,wing;
 V pivot,nut;M plane;
 Rocker(Stage& studio):d(studio),t(studio.frame){
   after=max(0.f,t-54);
   plane=ry(-.157f);
   // Draw back, accelerate into the tap and absorb the impulse in a damped roll.
   float anticipation=-.216f*s(1,24,t);
   float fall=sat((t-23)/31);
   float reach=1-cosf(1.46f*fall);
   angle=anticipation+1.059f*reach;
   if(t<=54)angle+=.018f*(54-t)*s(50,54,t);
   if(t>54)angle=.726f*expf(-.0336f*after)*cosf(.137f*after);
   spin=12.796f*(1-expf(-.051f*after));
   hop=.086f*arch(after,0,12)+.024f*arch(after,12,19);
   wing=-.133f*wind(t,54,19,.176f);
   pivot=plane*V{-.891f+R*angle,floorY+R,0};
   nut=plane*V{1.5058f+.291f*(1-expf(-.084f*after)),floorY+hop,.138f*s(54,102,t)};
   d.heroX=pivot.x;d.heroY=pivot.z;d.heroH=nut.x;d.lean=nut.z;
 }
 template<class F>void lathe(Rig axis,int m,V c,F profile,int steps=63,int sides=103){
   axis.patch(m,sides,steps,[&](float u,float v){
      float a=tau*u;
      V q=profile(v);
      V p{q.x*cosf(a),q.y,q.x*sinf(a)};
      return Vertex{p,c,p};
   },true);
 }
 void body(){
   Rig duck{d,pivot,plane*rz(-angle)};
   lathe(duck,WOOD,beech,[&](float t){
      float a=pi*(t-.5f);
      float y=R*sinf(a);
      return V{R*cosf(a)*(1+.048f*s(0,.36f,y)),y,0};
   });
   auto band=[&](float a,float r,V c){
      d.ring(WOOD,duck.P({0,R*sinf(a),0}),duck.axes*rx(pi*.5f),R*cosf(a),r,c,112,11);
   };
   band(-.482f,.013f,walnut);
   band(-.528f,.006f,walnut);
   Rig tail=duck.frame({-.569f,.303f,0},rz(.994f));
   lathe(tail,WOOD,beech,[&](float v){
      float r=.251f*sqrtf(max(.0f,1-sq(2*v-1)))*(1-.518f*v);
      return V{r,.526f*v,0};
   },26,48);
   for(float side:{-1.f,1.f}){
      Rig paddle=duck.frame({-.108f,.171f,side*.722f},rz(.09f+wing)*rx(side*.147f));
      paddle.egg(WOOD,{}, {.454f,.291f,.111f},oak,{},64);
      paddle.egg(WOOD,{.172f,0,side*.081f},{.069f,.069f,.044f},beech,{},37);
   }
   Rig head=duck.frame({.359f,1.012f,0});
   head.egg(WOOD,{},gray(.554f),beech,{},93);
   for(float side:{-1.f,1.f}){
     V out=norm(V{.651f,.139f,side*.776f});
     M pupil=orient(out);
     head.egg(INK,out*.542f,{.087f,.087f,.067f},rgb(0x311e17),pupil,44);
   }
   Rig bill=head.frame({.429f,-.103f,0},rz(-pi*.5f));
   bill.patch(MATTE,86,31,[&](float u,float v){
     float theta=tau*u;
     float b=pi*(v-.5f);
     float x=.169f+.303f*sinf(b);
     float y=.114f*cosf(b)*cosf(theta)*(1-.251f*sinf(b));
     float z=.244f*cosf(b)*sinf(theta);
     V p={y,x,z};
     return Vertex{p,paint*(1-.221f*bell((y-.024f)/.008f)),p};
   },true);
 }
 void acorn(){
    float tilt=.313f*expf(-after*.054f)*(1-expf(-after*.773f));
    M roll=rz(-tilt*cosf(spin))*rx(tilt*sinf(spin))*ry(spin);
    V centre=nut+Y*.279f;
    Rig seed{d,centre,plane*roll};
    lathe(seed,WOOD,rgb(0xe99e54),[&](float v){
       float b=(v-.5f)*pi;
       float y=.333f*sinf(b)+.054f;
       return V{.268f*cosf(b)*(1+.22f*sinf(b)),y,0};
    });
    Rig cap=seed.frame({0,.191f,0});
    cap.patch(WOOD,196,42,[&](float u,float v){
       float a=tau*u,b=pi*(v-.5f);
       float r=.325f*cosf(b)*(1-.313f*sinf(b));
       float groove=.015f*sq(sinf(12*a+.181f*sinf(b)))*cosf(b);
       V p{(r-groove)*cosf(a),.196f*sinf(b)+.104f,(r-groove)*sinf(a)};
       return Vertex{p,walnut*(1-3.8f*groove),p};
    },true);
    d.ring(WOOD,cap.P({0,.05f,0}),cap.axes*rx(pi*.5f),.323f,.017f,walnut,72,9);
    cap.sculpt(WOOD,23,[&](float u){
      return bez(V{0,.248f,0},V{.019f,.407f,.018f},V{-.137f,.462f,.027f},u);
    },[](float u){return gray(.049f-.027f*u);},walnut);
 }
 void build(){
   body();acorn();
   d.grid(SET,5,7,[&](float u,float v){
      V p{(2*u-1)*12,floorY,mix(6.f,-20.f,v)};
      return Vertex{p,gray(1),p,Y};
   });
 }
};
// One continuous cut through slow growth rings and longer, finer rays.
V timber(V p,V c){
   V q={p.x+.011f*noise(p*6.3f),p.y+.131f+.04f*noise(p*2.4f),p.z-.236f+.061f*noise(p*1.971f)};
   float y=q.y+.221f*q.x+.011f*noise(q*5);
   float z=q.z+.127f*q.x;
   float r=sqrtf(y*y+z*z);
   float ring=r*22+.076f*noise(q*V{3,11,7})+.052f*noise(q*V{3,14,26});
   float fine=noise(q*V{14,134,152}),grain=noise(q*V{3,56,48});
   float late=bell((frac(ring)-.69f)/.138f);
   float ray=bell((frac(ring*2.183f)-.433f)/.094f);
   float shade=.947f+.019f*sinf(ring*tau)-.078f*late-.028f*ray+.041f*fine+.036f*grain;
   return c*shade+V{7,4,2}*fine;
}
V Stage::background(float x,float y){
   return mix(rgb(0x71b1ac),rgb(0xc1dbbe),s(.0f,.633f,y/rh));
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
   if(dot(n,eye)<0)n=-n;
   float occ=ao(x,y,n,z),lit=shade(p,n);
   if(m==SET){
      auto pool=[&](float a,float b,float r){
        float u=(p.x-a)/r,v=(p.z-b)/r;
        return .501f*expf(-sq(u)-sq(v))+.225f*expf(-.49f*sq(u-.726f)-.587f*sq(v+.28f))+.514f*expf(-sq(u*3.1f)-sq(v*3.1f));
      };
      float density=pool(heroX,heroY,.562f)+pool(heroH,lean,.284f);
      V sweep=background(x,y);
      V tint=V{.901f,.784f,.776f}*sat(density);
      return sweep*(gray(1)-tint)*(.79f+.21f*occ);
   }
   float key=s(-.3f,.97f,dot(lamp,n))*(.37f+.63f*lit);
   float bounce=s(-.12f,-.82f,n.y);
   float fill=s(.0f,.81f,dot(n,norm(V{.543f,.117f,.751f})));
   V light=V{.428f,.391f,.413f}+V{.669f,.685f,.671f}*key+V{.136f,.183f,.147f}*fill+V{.089f,.171f,.173f}*bounce;
   V R=reflect(-eye,n);
   float fres=pow4(1-sat(dot(eye,n)));
   float spec=sat(dot(R,lamp));
   if(m==WOOD)c=timber(uv,c);
   V shine=V{255,244,213}*(.096f*pow8(spec)+.104f*fres+.061f*pow4(sat(R.y)));
   if(m==INK){
       V soft=norm(V{-.218f,.461f,.695f});
       shine=gray(244)*s(.117f,.056f,len2(R-soft))+V{171,206,241}*(.274f*s(.39f,.95f,R.y));
   }
   V rim=V{102,97,71}*pow8(sat(dot(n,norm(V{.882f,.499f,-.529f}))));
   float contact=s(.173f,.0f,p.y-floorY);
   return (c*light+shine+rim)*(.32f+.68f*occ)*(1-.513f*contact);
}
void Stage::run(int f){
   frame=f;verts.clear();faces.clear();
   Rocker play(*this);play.build();
   V aim{.043f,.017f,0};
   view({.779f-.759f*s(0,124,frame),1.81f,9.836f},aim,5.614f-.171f*pulse(14,47,53,106,frame),play.pivot+Y*.78f,6.3f);
   sun({-.689f,.936f,.831f},aim,5.64f);
   grain=.63f;vignette=.327f;aoStrength=.671f;bloom=.028f;softness=.236f;
   raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage studio('r',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)studio.run(atoi(argv[4])+i);
 return 0;
}
