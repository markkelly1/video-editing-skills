// One breath. Right-handed stage in head widths, +Y up, +Z towards the lens.
#include "studio.hpp"
#include "lens.hpp"

namespace swim {
const V skin=rgb(0xf4a882), flush=rgb(0xf17868);
const V brow=rgb(0x492124), lash=rgb(0x2b181d), hair=rgb(0x41202a);
const V rose=rgb(0xe33b4d), marigold=rgb(0xffbe38), milk=rgb(0xffede2);
constexpr float ex=.373f,ey=.082f,er=.357f,ew=.265f;
float bell2(float x,float y){return expf(-x*x-y*y);}
float roundAt(float r,float x,float y){return sqrtf(max(1.e-6f,r*r-x*x-y*y));}

struct Aperture{float lo,hi,u,w;};
struct Player{
 Stage& d; float t;
 float brave,startle,relax,smile,pucker,breathe,release,blink,open,chin,look,resolve,tilt;
 V base,target; M skull;
 Player(Stage& stage):d(stage),t(d.frame){
   // The eyes find the drop before the head. Only the second smile reaches the eyes.
   auto step=[&](float a,float b){return s(a,b,t);};
   auto hold=[&](float a,float b,float c,float e){return pulse(a,b,c,e,t);};
   brave=1-step(27,55);
   look=hold(22,26,96,100);
   startle=hold(29,49,68,82);
   breathe=hold(56,82,89,114);
   release=hold(90,103,112,124);
   relax=step(100,130);
   resolve=step(111,137);
   tilt=hold(31,58,69,99);
   smile=.66f*brave+.87f*relax+.115f*hold(6,17,25,34);
   pucker=.88f*release+.4f*hold(53,69,78,92);
   blink=max(hold(80,86,95,103),hold(16,18,19,22));
   open=.82f*hold(37,56,65,77)+.59f*release+.89f*step(117,136);
   chin=.044f*open-.014f*breathe;
   float yaw=.340f+.046f*sinf(.050f*t)+.156f*tilt-.191f*resolve;
   float pitch=-.012f-.037f*brave+.295f*tilt-.115f*breathe+.045f*resolve;
   float roll=-.09f+.059f*sin(.056f*t)+.096f*tilt+.143f*resolve;
   skull=ry(yaw)*rz(roll)*rx(pitch);
   base={-.32f+.064f*sinf(.046f*t)+.066f*tilt,.033f+.023f*sinf(.079f*t)-.103f*tilt+.094f*breathe-.041f*release,.227f*tilt+.075f*resolve};
   V glance{.084f-.054f*look-.204f*step(97,102)+.046f*step(124,128),.044f-.331f*look+.084f*tilt+.038f*step(97,104),1};
   glance.x+=.046f*hold(42,47,61,65);
   target=P(V{0,ey,.547f}+glance*8.5f);
 }
 V P(V p)const{return base+skull*p;}
 float wide(float y)const{
   float r=(y-.135f)/(1.09f+chin);
   return (.945f+.05f*bell((y+.237f)/.29f)-.089f*s(.32f,.90f,-y))*sqrtf(max(.00001f,1-r*r));
 }
 float corner(float side)const{return smile*(1+.137f*side)+.083f*side*brave-.025f*startle+.061f*side*pulse(12,21,32,42,t)*sinf(.51f*t);}
 Aperture lips(float q)const{
   float half=.258f+.142f*smile-.104f*pucker+.008f*startle;
   float x=clamp(q/half,-1.f,1.f), m=sqrtf(max(0.f,1-x*x));
   float curve=-.448f+.121f*corner(x)*x*x-.039f*startle*x*x-.011f*pucker;
   float gap=(.098f+.068f*pucker+.022f*relax)*open*m;
   return {curve-.78f*gap,curve+.22f*gap,x,m};
 }
 Aperture lids(float q)const{
   float u=clamp((abs(q)-ex)/ew,-1.f,1.f),m=powf(max(0.f,1-u*u),.65f);
   float side=q<0?-1:1;
   float axis=ey+.019f*u-.009f*u*u+.01f*side-.025f*look;
   float low=axis-m*(.105f-.038f*relax+.023f*startle-.013f*smile);
   float high=axis+m*(.173f-.024f*u+.038f*startle-.035f*tilt-.028f*relax+.009f*side-.019f*breathe);
   float seal=axis-m*(.069f-.071f*relax);
   float close=sat(blink*1.04f+.013f*side*blink);
   return {mix(low,seal,close),mix(high,seal,close),u,m};
 }
 V globeCentre(float side)const{return {(ex*wide(ey)-.039f)*side,ey+.01f*side,.498f};}
 V globeAt(float q,float y)const{
   V c=globeCentre(q<0?-1:1);
   float x=q*wide(y);
   return {x,y,c.z+roundAt(er,x-c.x,y-c.y)};
 }
 // The outer skin, lip volume and sockets share a single differentiable base shape.
 Vertex face(float q,float y,bool back=false)const{
   float x=q*wide(y),a=abs(x),side=q<0?-1.f:1.f;
   float z=.882f*sqrtf(max(.000001f,1-sq((y-.135f)/(1.09f+chin))))*sqrtf(max(0.f,1-q*q));
   if(back)return {P({x,y,-z-.048f*(1-q*q)}),skin,{q,y,-z}};
   float cheek=bell2((a-.49f)/.272f,(y+.208f-.073f*corner(side))/.232f);
   float socket=bell2((a-.362f)/.251f,(y-.103f)/.222f);
   float nose=bell2(x/.142f,(y+.133f)/.125f);
   float ala=bell2((a-.118f)/.073f,(y+.171f)/.068f);
   float bridge=bell2(x/.104f,(y-.001f)/.238f);
   float nostril=bell2((a-.085f)/.035f,(y+.207f-.20f*(a-.08f))/.0165f);
   float browRidge=bell2((a-.357f)/.34f,(y-.345f)/.121f);
   z+=.052f*bell2(x/.46f,(y+.49f)/.27f)+.097f*bell2(x/.298f,(y+.721f+chin)/.184f);
   z+=.161f*nose+.048f*ala+.077f*bridge-.026f*nostril;
   z+=(.088f+.057f*smile+.028f*breathe)*cheek+.023f*browRidge-.045f*socket;
   float groove=.37f*bell2((a-.183f-.48f*(-y-.202f))/.034f,(y+.288f)/.09f);
   z-=.012f*groove*smile;
   float philtrum=bell2(x/.033f,(y+.328f)/.083f);
   z-=.005f*philtrum;
   Aperture ap=lips(q);
   float ax=abs(q)-(.258f+.142f*smile-.104f*pucker+.008f*startle);
   float gap=y>=ap.hi?y-ap.hi:ap.lo-y;
   bool above=y>=ap.hi;
   float width=above?.041f+.014f*bell((a-.068f)/.053f):.068f;
   float mask=gap/(width*(.175f+.825f*ap.w));
   float lipstick=s(1.2f,.63f,mask)*s(.008f,-.009f,ax);
   float protrude=bell((mask-.47f)/.61f)*(.043f+.021f*pucker)*ap.w;
   float dimple=bell2(ax/.046f,(y-.5f*(ap.hi+ap.lo))/.037f);
   z+=protrude+.053f*pucker*bell2(x/.247f,(y+.461f)/.137f)-.015f*dimple*(.41f+smile);
   V col=mix(skin,flush,.57f*cheek+.59f*nose+.22f*ala);
   col=mix(col,rgb(0xab5048),.25f*socket);
   col=mix(col,above?rgb(0xb64846):rgb(0xe56a60),lipstick);
   col=mix(col,rgb(0x6d2526),.89f*nostril);
   col=col*(1-.067f*dimple-.053f*groove*smile-.051f*philtrum);
   col=mix(col,rgb(0x8b3539),.73f*s(.009f,.001f,gap)*s(.01f,-.008f,ax));
   // Wrap each lid around the globe, with a rolled wet inner rim.
   Aperture lid=lids(q);
   float outside=max(0.f,abs(abs(q)-ex)-ew);
   float v=y>=lid.hi?y-lid.hi:lid.lo-y;
   float dist=sqrtf(v*v+outside*outside);
   if(dist<.23f){
     float seam=q<0?-(ex+ew*lid.u):(ex+ew*lid.u);
     float along=(y>=lid.hi?lid.hi:lid.lo);
     V g=globeAt(seam,along);
     float zz=g.z+.010f+.007f*bell((dist-.026f)/.033f);
     float top=y>=lid.hi?1.f:0.f;
     float crease=bell((dist-.069f)/.018f)*lid.w*(1-.72f*blink);
     zz-=.007f*crease;
     zz-=.145f*dist*lid.w;
     z=mix(z,zz,s(.201f,.005f,dist));
     col=mix(col,rgb(0xaa5149),(.28f+.28f*top)*bell(dist/.058f));
     col=col*(1-.149f*crease);
     col=mix(col,rgb(0xec8e7d),.71f*s(.014f,.002f,dist));
   }
   return {P({x,y,z}),col,{q,y,z}};
 }
 void skinMesh(){
   auto sheet=[&](int parts,auto region){
     d.grid(SKIN,372,parts,[&](float u,float v){
       float q=sinf((u-.5f)*pi);
       return face(q,region(q,v));
     });
   };
   sheet(96,[&](float q,float v){return mix(-.955f-chin,lips(q).lo,sinf(v*pi*.5f));});
   sheet(108,[&](float q,float v){return mix(lips(q).hi,lids(q).lo,.5f-.5f*cosf(v*pi));});
   sheet(135,[&](float q,float v){return mix(lids(q).hi,1.225f+chin,1-cosf(v*pi*.5f));});
   d.grid(SKIN,70,64,[&](float u,float v){
     return face(sinf((u-.5f)*pi),.135f+(1.09f+chin)*sinf((v-.5f)*pi),true);});
   // Intraoral arch pinned to the upper jaw, the lower lip travels with the chin.
   d.grid(PITCH,100,31,[&](float u,float v){
     float q=(2*u-1)*(.258f+.142f*smile-.104f*pucker+.008f*startle);
     Aperture a=lips(q);float y=mix(a.lo,a.hi,v);
     V p=mix(face(q,a.lo).p,face(q,a.hi).p,v);
     p=p-skull.z*(.013f+.041f*a.w*sinf(pi*v));
     return Vertex{p,rgb(0x641924),{a.u,v,(a.hi-y)}};
   });
 }
 void eyes(float side){
   V centre=globeCentre(side);
   M axis=orient(skull.inv(target-P(centre)));
   auto lidAt=[&](float u,bool high){
     float q=side*(ex+ew*(2*u-1));
     auto a=lids(q);
     return globeAt(q,high?a.hi:a.lo);
   };
   if(blink<.992f)d.grid(EYE,107,53,[&](float u,float v){
      float q=side*(ex+ew*(2*u-1));
      auto a=lids(q);V p=globeAt(q,mix(a.lo,a.hi,v));
      V n=norm(p-centre);
      V pig=norm(n+V{-.081f*side,0,0});
      return Vertex{P(p),{u,v,1-blink},axis.inv(pig),skull*n};
   });
   for(bool high:{false,true}){
     d.loft(high?INK:GLAZE,65,9,[&](float u){
       V p=lidAt(u,high);
       float r=(.001f+powf(max(.0001f,sinf(pi*u)),.62f)*(high?.011f:.0056f));
       return Vertex{P(p+Z*(high?.014f:.012f)),high?lash:rgb(0xffb19a),gray(r)};
     },skull.z);
   }
   for(int i=0;i<26;i++){
      float u=.165f+.822f*(i+.3f*rnd(i+13))/26;
      V a=lidAt(u,true)+Z*.014f;
      float r=(.014f+.049f*powf(u,1.27f))*(.85f+.26f*rnd(i+72));
      V b=a+V{side*r*.42f,.33f*r,r*.71f};
      V c=a+V{side*r*.72f,r*(.94f-.6f*blink),r*.91f};
      d.tube(INK,6,5,[&](float v){return P(bez(a,b,c,v));},lash,.0047f,.0003f);
   }
   // Brows have separate tension and follow-through.
   auto browAt=[&](float u){
     float q=side*(.151f+.535f*u);
     float y=.334f+.102f*sinf(pi*(u+.07f))-.057f*u+.012f*side;
     y+=startle*(.081f*(1-u)+.027f+.031f*side)+.042f*brave*side-.038f*relax*(1-u)-.052f*blink;
     return face(q,y).p+skull.z*.011f;
   };
   d.loft(HAIR,47,12,[&](float u){
     float width=.036f*powf(max(.0001f,sinf(pi*u)),.37f)*(1.31f-.77f*u);
     return Vertex{browAt(u),brow,{width,width*.47f,0}};
   },skull.z);
   for(int i=0;i<38;i++){
      float u=.91f*rnd(i*3+33);
      V a=browAt(u)+skull*V{0,-.018f*bipolar(i+16),.009f};
      V b=browAt(u+.076f)+skull*V{0,.022f*(1-u),.015f};
      d.tube(HAIR,4,4,[&](float v){return bez(a,(a+b)*.5f+skull.y*.008f,b,v);},brow*(.97f+.27f*bipolar(i)),.0037f,.0002f);
   }
 }
 void ear(float side){
   V a{.897f*side,-.117f,-.041f};
   M L=ry(.82f*side)*rz(-.22f*side);
   d.globe(SKIN,52,30,[&](V q,float u,float v){
     V p=q*V{.162f,.247f,.113f};float hollow=bell2(q.x/.48f,(q.y-.13f)/.43f);
     p.z-=.074f*hollow*s(0,.5f,q.z);
     return Vertex{P(a+L*p),mix(skin,rgb(0xdc5850),.24f+.49f*hollow),p};
   });
   d.ell(GOLD,P(a+L*V{.049f*side,-.17f,.068f}),gray(.038f),marigold,{},27);
 }
 V capPoint(float a,float v)const{
   float rise=.5f+.502f*cosf(a)+.033f*cosf(4*a-.56f);
   float start=-.179f+.793f*rise;
   float b=mix(asinf((start-.165f)/1.153f),pi*.5f,v);
   float r=cosf(b)*(1+.0063f*sinf(31*a+2*v)*expf(-v*8)+.0022f*cosf(49*a-8*v)*expf(-v*4));
   return V{r*sinf(a)*1.014f,.165f+1.153f*sinf(b),r*cosf(a)*.975f-.024f};
 }
 void cap(){
   d.grid(MATTE,240,60,[&](float u,float v){
     float a=(u-.5f)*tau;
     V p=capPoint(a,v);
     float band=s(.070f,.057f,abs(p.x-.176f));
     V c=mix(rose,rgb(0xfa6f5d),.24f+.25f*sinf(8*a-2*v));
     c=mix(c,milk,.95f*band);
     return Vertex{P(p),c,p};
   },true);
   for(int i=0;i<3;i++){
     d.tube(MATTE,250,12,[&](float u){return P(capPoint((u-.5f)*tau,i*.013f));},
        i==0?rgb(0xb82b43):i==1?rgb(0xfa7760):rose,i==0?.017f:.011f);
   }
   // A cluster of moulded daisies on the left temple.
   auto bloom=[&](float a,float v,float r,int n){
     V base=capPoint(a,v);
     M R=orient(base-V{0,.165f,-.024f});
     for(int j=0;j<n;j++){
       float an=tau*j/n+.13f;
       M A=R*rz(an);
       V p=base+A*V{0,.63f*r,.021f};
       d.ell(SILK,P(p),{r*.305f,r*.519f,r*.157f},milk,skull*A*rx(.132f),26);
     }
     d.ell(GOLD,P(base+R.z*.047f),{.398f*r,.398f*r,.224f*r},marigold,skull*R,28);
   };
   bloom(-1.088f,.171f,.185f,8);bloom(-.680f,.212f,.118f,7);bloom(-1.322f,.345f,.095f,6);
 }
 void torso(){
   float rise=.131f*breathe-.052f*release;
   V shoulder=V{-.478f,-1.714f+rise,-.204f}+V{.047f*sinf(t*.046f),0,.119f*tilt};
   M chest=ry(.243f)*rz(-.055f+.032f*breathe);
   // A single loft meets the jaw and traverses the clavicle without a ring seam.
   auto profile=[&](float v){
     if(v<.5f)return bez({.394f,.963f,.357f},{.364f,.793f,.346f},{.35f,.661f,.372f},{.586f,.596f,.438f},v*2);
     return bez({.586f,.596f,.438f},{1.027f,.474f,.56f},{1.575f,.552f,.65f},{1.59f,-.065f,.706f},2*v-1);
   };
   auto body=[&](float a,float v,float extra){
     V r=profile(v);
     V drift=(base+skull*V{0,-.491f,-.133f})-(shoulder+chest*V{0,.963f,0});
     V q{(r.x+extra)*sinf(a),r.y+extra-.222f*s(.29f,.79f,v)*sq(cosf(a)),(r.z+extra)*cosf(a)};
     return shoulder+chest*q+drift*s(.621f,.018f,v);
   };
   d.grid(SKIN,198,89,[&](float u,float v){
     V p=body(tau*u,v,0);
     return Vertex{p,skin,p};
   },true);
   for(float side:{-1.f,1.f}){
     auto strap=[&](float u,float b){
       float x=.718f+.167f*u;
       float end=asinf(x/1.589f),a=mix(end,pi-end,b);
       float radius=x/sinf(a);
       float l=.5f,h=1.f;
       for(int i=0;i<15;i++){
         float m=.5f*(l+h);
         if(profile(m).x>radius)h=m;else l=m;
       }
       return body(side*a,.5f*(l+h),.012f);
     };
     d.grid(CLOTH,15,120,[&](float u,float v){
       return Vertex{strap(u,v),rose,{u,v,0}};
     });
     for(float x:{.046f,.954f})d.tube(CLOTH,100,8,[&](float v){return strap(x,v);},milk,.0092f);
   }
 }
 void damp(){
   for(float side:{-1.f,1.f}){
     // Hair follows the skull. Only the loose ends shift across the temple.
     for(int j=0;j<3;j++){
       float drape=j==0?.59f:j==1?.45f:.33f;
       auto lock=[&](float u){
         float a=.735f+.066f*j-.144f*(1-u)*(1-u)+.128f*sinf(pi*u);
         float y=.596f-.041f*j-drape*u;
         a+=.014f*sq(u)*sinf(t*.073f-2*u);
         V p=face(side*a,y).p;
         return p+skull*V{side*.012f,.0f,.008f}*(.3f+.73f*sinf(pi*u));
       };
       float r=j==0?.043f:j==1?.031f:.026f;
       V col=hair*(1-.136f*j);
       d.loft(HAIR,33,12,[&](float u){
         float w=r*powf(max(.0001f,1-u),.59f);
         return Vertex{lock(u),col,{w,.68f*w,0}};
       },skull.z);
       for(int i=0;i<7;i++){
         float b=bipolar(i*63+j);
         d.tube(HAIR,24,5,[&](float u){
            float f=sqrtf(max(0.f,1-u));
            return lock(u)+skull*V{side*b*.88f,.26f*b,.66f*(1-.41f*abs(b))}*(r*f);
         },col*(1.34f+.43f*b),.0032f,.0001f,skull.z);
       }
     }
     // A transparent bead borrows the body colour at its root and glints at its rim.
     for(int i=0;i<10;i++){
       float q=side*(.546f+.262f*rnd(i*51+9*int(side)));
       float y=.092f-.59f*rnd(71*i+111*int(side));
       if(y>-.14f)continue;
       auto v=face(q,y);
       float r=.004f+.012f*rnd(i*13+3);
       d.ell(SPECK,v.p,{r,1.28f*r,r},v.col,skull,14);
     }
   }
   for(int i=0;i<58;i++){
     float a=-1.95f+3.07f*rnd(731+i),v=.011f+.74f*rnd(i*14+52);
     V p=capPoint(a,v);
     float r=.004f+.021f*pow4(rnd(i*17+33));
     d.ell(SPECK,P(p),{r,r*1.35f,r},abs(p.x-.176f)<.065f?milk:rose,skull,15);
   }
 }
 void pose(){
   torso();skinMesh();eyes(-1);eyes(1);ear(-1);ear(1);cap();damp();
 }
};
void lido(Stage& d){
  // A deep bank of windows reflected in the tiled swimming hall.
  V aqua=rgb(0x278887), ceramic=rgb(0x173e59);
  d.box(SET,{0,0,-10},{9,6,.16f},aqua);
  for(int j=-4;j<=4;j++){
    float x=2.7f*j+.267f;
    d.box(PANE,{x,2.49f,-9.78f},{1.275f,2.5f,.03f},rgb(0x83ddec));
    for(int k=-1;k<=1;k++)d.box(SET,{x+.65f*k,2.49f,-9.67f},{.022f,2.5f,.023f},ceramic);
  }
  for(int i=0;i<4;i++)d.box(SET,{0,.157f+i*.899f,-9.58f},{9,.035f,.04f},ceramic);
  d.box(SET,{0,-.22f,-9.58f},{9,.119f,.05f},milk);
  d.box(SET,{0,-.58f,-9.55f},{9,.071f,.06f},rgb(0x144757));
  d.grid(SKY,182,116,[&](float u,float v){
    V p{u*22-11,-1.67f+.025f*sinf(51*u+11*v)*cosf(13*u-73*v),-9.56f+13*v};
    return Vertex{p,aqua,p};
  });
  for(int j=-16;j<=16;j++){
     V q{.425f*j,-1.63f,-5.5f+.16f*j};
     d.ell(DECOR,q,{.23f,.137f,.15f},(j%5+5)%5<2?rose:milk,{},18);
  }
  V a{-7,2.28f,-4.9f},b{7,1.67f,-5.3f};
  auto wire=[&](float u){return mix(a,b,u)-Y*(.704f*sinf(pi*u));};
  d.tube(DECOR,24,7,wire,milk,.021f);
  for(int i=0;i<24;i++){
    float u=i/24.f;
    d.grid(DECOR,8,8,[&](float f,float v){
      float n=u+.018f+.017f*(2*f-1)*(1-v);
      V p=wire(n)+V{.017f*v,-.492f*v,.034f*sinf(pi*f)*cosf(v*pi+i)};
      return Vertex{p,i%3==0?rose:i%3==1?milk:marigold,p};
    });
  }
}
} // namespace swim

V Stage::background(float x,float y){return rgb(0x65c2ce);}
V Stage::material(int m,V p,V N,V eye,V c,V uv,int x,int y,float z){
 using namespace swim;
 if(dot(N,eye)<0)N=-N;
 float a=dot(N,lamp),view=sat(dot(N,eye)),fres=sq(1-view);
 V R=reflect(-eye,N);
 if(m==PANE)return mix(rgb(0x225b7d),rgb(0xfff4d3)*1.081f,s(.34f,2.95f,p.y+.731f*p.x));
 if(m==SET)return c*(.62f+.3f*s(-1,1,p.y));
 if(m==SKY){
    float pat=noise2(4.1f*p.x+.051f*frame,7.1f*p.z-.044f*frame);
    return mix(rgb(0x14929b),rgb(0x70ccda),.5f+.5f*pat)+rgb(0xe0f3f1)*s(.61f,.9f,pat)*1.28f;
 }
 if(m==DECOR)return c*(.845f+.21f*a);
 float occ=ao(x,y,N,z),visibility=shade(p,N);
 float rim=sat(dot(N,norm(V{.95f,.48f,-.42f})));
 float reflectance=pow4(sat(dot(R,lamp)));
 if(m==EYE){
    const float radius=.483f;
    float r=sqrtf(sq(uv.x)+sq(uv.y))/radius;
    float theta=atan2f(uv.y,uv.x);
    float iris=s(1.005f,.969f,r)*s(.01f,.72f,uv.z);
    float pupil=s(.566f,.528f,r);
    float stroma=.46f*noise2(cosf(theta)*25,sinf(theta)*25+r*6)+.33f*noise2(cosf(theta)*74,sinf(theta)*74+r*8);
    float grad=.51f-.91f*uv.y+.22f*uv.x+.39f*stroma;
    V amber=mix(rgb(0x492429),rgb(0xd88d37),grad);
    amber=mix(amber,rgb(0x331e25),s(.80f,.96f,r));
    amber=mix(amber,rgb(0x170f1d),pupil);
    float canthus=s(.147f,0,c.x)+s(.82f,1,c.x);
    V ivory=mix(rgb(0xfff4eb),rgb(0xe0958b),.52f*canthus);
    float shadow=1-.29f*s(.47f,.95f,c.y)-.16f*s(.3f,0,c.y);
    V eyeTone=mix(ivory,amber,iris)*shadow*(.876f+ .163f*a)*(.51f+.49f*occ);
    float radius1=len2(R-norm(V{-.026f,.319f,1}));
    float radius2=len2(R-norm(V{-.26f,.388f,1}));
    float windows=s(.42f,.73f,R.y)*s(.07f,.64f,R.z)*(.35f+.57f*s(.052f,.11f,abs(frac(R.x*3+.1f)-.5f)));
    float caustic=s(.26f,.47f,-R.y)*s(.62f,.46f,-R.y)*s(.25f,.5f,R.z);
    return eyeTone+V{238,252,255}*(1.055f*s(.027f,.014f,radius1)+.83f*s(.0037f,.0014f,radius2)+.305f*windows)+V{74,181,203}*(.21f*caustic+.18f*fres+.965f*s(.015f,.007f,len2(R-norm(V{.285f,-.38f,1}))));
 }
 if(m==PITCH){
    float edge=1-s(.0f,.006f,uv.z);
    float white=s(.048f,.035f,uv.z)*s(.008f,.044f,uv.z/max(.0001f,1-uv.y))*s(.98f,.71f,abs(uv.x))*s(.05f,.24f,uv.y);
    float tongue=s(.45f,.15f,uv.y);
    return mix(mix(c,rgb(0xcb5a65),.65f*tongue),rgb(0xfff1da),white)*(.78f+.25f*uv.y-.12f*edge)*(.89f+.11f*occ);
 }
 if(m==SPECK){
    float glint=s(.27f,.017f,len2(R-lamp));
    return c*(.87f-.16f*N.y-.35f*fres)+V{224,241,252}*(glint+.25f*s(.47f,.82f,N.y)+.21f*fres);
 }
 if(m==GLAZE)return c*(.64f+.17f*a)+V{255,234,212}*(.46f*pow4(sat(dot(R,lamp)))+.38f*s(.19f,.04f,len2(R-norm(V{.3f,.6f,1}))));
 if(m==INK)return c*(.65f+.16f*a)+V{28,17,12}*reflectance;
 
 float wrap=s(-.69f,.96f,a)*(.44f+.56f*visibility);
 V direct={.712f,.656f,.546f};
 V sky={.121f,.169f,.246f};
 V bounce={.071f,.179f,.263f};
 float pool=.58f+.29f*sinf(13*p.x+6*p.z+.1f*frame)+.18f*sinf(17*p.z-19*p.y-.062f*frame);
 float low=s(.22f,-.81f,N.y);
 V env=sky*(.81f+.34f*N.y)+bounce*(low*(.61f+.69f*pool))+V{.193f,.096f,.085f};
 V light=env*(.53f+.47f*occ)+direct*wrap;
 V add=V{253,202,138}*(1.57f*pow4(rim)*(.33f+.68f*fres));
 float spec=pow4(reflectance);
 if(m==SKIN){
    float cheek=bell2((abs(uv.x)-.492f)/.251f,(uv.y+.171f)/.112f);
    float freckle=0;
    for(int i=0;i<2;i++){
      float u=uv.x*(i?40.f:24.f),v=uv.y*(i?39.f:29.f);
      int ix=floorf(u),iy=floorf(v);
      uint32_t id=ix*HX+iy*HY+17*i;
      float k=rnd(id);
      if(k>.31f)continue;
      freckle+=s(.21f+.077f*rnd(id+23),.07f,len(V{frac(u)-.5f-.21f*bipolar(id+1),frac(v)-.5f-.24f*bipolar(id+2),0}))*(.29f+.4f*k);
    }
    c=c*(1-freckle*(cheek+.29f*bell2(uv.x/.31f,(uv.y+.129f)/.092f))+.026f*noise(uv*123.f)+.024f*noise(uv*23.f));
    add+=V{42,12,2}*(.64f*bell((a-.076f)/.43f)+.75f*fres+.26f*low);
    add+=V{255,223,190}*((.103f*spec+.028f*reflectance)*visibility)+V{40,77,92}*(fres*(.46f+.16f*N.y));
 }else if(m==HAIR){
    add+=V{69,39,25}*(.3f*reflectance+.59f*fres);
 }else if(m==GOLD){
    add+=V{255,238,195}*(.67f*pow8(reflectance)+.16f*spec+.27f*fres);
 }else{
    add+=V{255,224,207}*((.18f*spec+.095f*reflectance)*visibility+.11f*fres);
    if(m==CLOTH)c=c*(1+.026f*sinf(uv.x*91)+.025f*noise(uv*127));
 }
 return (c*light+add)*(.53f+.47f*occ);
}
// A diffusion kernel across skin only. Prevent red from spilling into cornea and lips.
void Stage::diffuse(){
 vector<unsigned char> flesh(w*h);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x,idx=samples[(2*y)*rw+2*x].i;
   flesh[i]=idx>=0&&faces[idx].m==SKIN;
 }
 for(int dir:{1,w}){
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=y*w+x;
     if(!flesh[i]||x<9||y<9||x>=w-9||y>=h-9)continue;
     auto a=depths[i];V sum=a.light;float wt=1;
     for(int j=-7;j<=7;j++)if(j){
        int k=i+j*dir;
        if(!flesh[k])continue;
        float f=bell(j/4.7f)*s(.085f,0,abs(depths[k].z-a.z));
        wt+=f;sum+=depths[k].light*f;
     }
     work[i]=a.light+(sum/wt-a.light)*V{.73f,.45f,.28f};
   }
   for(int y=9;y<h-9;y++)for(int x=9;x<w-9;x++)if(flesh[y*w+x])depths[y*w+x].light=work[y*w+x];
 }
}
void Stage::run(int fi){
  frame=fi;beat=frame/143.f;verts.clear();faces.clear();
  swim::Player swimmer(*this);
  swimmer.pose();swim::lido(*this);
  V aim{.008f,.025f+.035f*swimmer.breathe,0};
  view({.114f*sinf(frame*.016f),.098f,8.46f},aim,5.69f-.178f*s(20,84,frame)+.106f*swimmer.relax,swimmer.P({0,.062f,.749f}),37.f);
  sun({-.958f,.729f,1.04f},swimmer.base,3.78f);
  softness=.312f;aoStrength=.572f;keep=.49f;bloom=.041f;grain=.85f;vignette=.48f;
  raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage studio('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)studio.run(atoi(argv[4])+i);
 return 0;
}
