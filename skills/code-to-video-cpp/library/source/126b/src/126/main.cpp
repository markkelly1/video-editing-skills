// Under the bar. A continuous moving spine carries the surface, eye sockets and gaze.
#include "studio.hpp"
#include "lens.hpp"

namespace bow{
constexpr float hurdle=1.38f,barRadius=.131f,bodyH=1.86f;
const V pearl=rgb(0xfff2d3),carmine=rgb(0xef4c32),sea=rgb(0x23757b);
float sqrPulse(float start,float end,float t){
 float u=sat((t-start)/(end-start));return 4*u*(1-u);
}
float softMin(float a,float b,float r){
 float h=sat(.5f+.5f*(b-a)/r);
 return mix(b,a,h)-r*h*(1-h);
}
float radius(float u){
 // Uniform body rings become denser towards the shoulders, where the curve turns inward.
 float foot=powf(max(0.f,1-expf(-14.2f*(u+.010f))),.47f);
 float belly=.666f+.068f*bell((u-.272f)/.242f);
 float crown=.25f*sqrtf(max(.000002f,1-sq((u-.561f)/.439f)));
 return foot*mix(belly,crown,s(.196f,.826f,u));
}
struct Drop{
 Stage& d;
 float t,x,y,height,tilt,curl,duck,travel,lift,blink,heading,attention,delight,bump,bounce;
 Drop(Stage& stage):d(stage),t(d.frame){
   auto move=[&](float a,float b){return s(a,b,t);};
   auto hold=[&](float a,float b,float c,float e){return pulse(a,b,c,e,t);};
   auto beat=[&](float at,float width){return bell((t-at)/width);};
   float hop=sqrPulse(10,24,t), recoil=sqrPulse(33,46,t),rejoice=sqrPulse(108,122,t);
   bump=hold(21,25,30,40);
   bounce=hold(103,111,114,125);
   travel=move(72,109);
   duck=hold(62,75,106,115);
   lift=beat(56,4)+.66f*beat(126,6);
   delight=move(122,137);
   x=-1.296f-.051f*beat(7,3)+.859f*move(9,26)-.756f*move(31,46)+2.426f*travel+.09f*move(109,121);
   float scoot=duck*sinf(4*pi*travel);
   x-=.128f*scoot;
   y=.156f*hop+.114f*recoil+.184f*rejoice;
   float stretch=-.151f*beat(8,2.55f)+.089f*beat(14,3)-.105f*beat(26,2.97f)+.064f*beat(36,4)
      -.135f*beat(47,2.5f)+.024f*lift-.333f*duck+.022f*scoot+.096f*bounce-.115f*beat(123,2.63f)+.037f*beat(128,3.5f)-.031f*beat(135,2.8f);
   height=bodyH*(1+stretch+.008f*sinf(t*.181f));
   tilt=.042f+.094f*beat(5,4)-.128f*beat(11,3)+.25f*beat(22,5)+.173f*bump-.255f*beat(39,5)+.08f*beat(47,3)
      -.083f*beat(53,4)+.171f*duck+.018f*scoot-.188f*beat(116,5)+.113f*beat(122,4)-.215f*delight;
   curl=-.151f-.14f*beat(13,4)+.13f*beat(21,3)-.17f*bump+.202f*beat(38,4)-.18f*beat(48,4)+.587f*duck+.041f*scoot
       +.175f*beat(116,4)-.13f*beat(125,4)+.329f*delight+.025f*sinf(.151f*t-.785f);
   blink=max({hold(7,9,10,13),hold(22,24,29,33),hold(57,59,60,62),hold(66,73,99,108),hold(120,123,124,128)});
   attention=hold(31,36,41,52)+.62f*hold(51,58,62,68);
   heading=.298f+.135f*move(1,7)+.047f*beat(20,5)-.742f*move(34,52)+.694f*move(55,65)-1.326f*move(109,125)+.67f*move(131,143);
   d.heroX=x;d.heroY=y;d.heroH=height;d.lean=tilt;
 }
 // Tangent frames turn with the crest. The lower rings stay level at the ground.
 V surface(float a,float u,float relief=0) const{
   float high=max(0.f,(u-.37f)/.63f);
   float bowed=duck*pow4(u);
   float dx=tilt*(1.44f*powf(max(u,.0001f),.44f))+curl*3.49f*powf(high,1.2f);
   float dy=height*(1-.79f*duck*u*u*u);
   float angle=atan2f(dx,dy)*s(.485f,.921f,u)*.727f;
   V pivot{x+tilt*powf(u,1.44f)+curl*powf(high,2.2f),y+height*(u-.1975f*bowed),0};
   float r=radius(u)*sqrtf(bodyH/height);
   r*=1+.032f*duck*bell((u-.23f)/.29f)*cosf(4*pi*travel-3*a)*s(.031f,.22f,u);
   float drift=.064f*duck*sinf(4*pi*travel-2*pi*u)*s(.04f,.36f,u);
   pivot.x+=drift;
   V axis{cosf(angle),-sinf(angle),0};
   V p=pivot+(axis*sinf(a)+Z*cosf(a))*(r+relief);
   if(t<58){
      // The approaching surface compresses against the near side of the cylinder.
      float r2=barRadius+.078f;
      float oy=(p.y-hurdle);
      if(abs(oy)<r2){
        float edge=-barRadius+.5f*sq(oy)/barRadius+.128f*pow4(oy)/(barRadius*barRadius*barRadius);
        p.x=mix(p.x,softMin(p.x,edge,.074f),s(r2,r2-.049f,abs(oy)));
      }
   }
   return p;
 }
 struct Eye{float a,u,ra,ru,joy;};
 Eye face(float side)const{
   float u=.459f+.085f*attention+.033f*delight-.016f*bump;
   float joy=.914f*delight+blink*.44f;
   return {heading+side*.361f,u+.005f*side,  .136f+.015f*joy,(.061f+.008f*attention)*(1-.87f*blink)*(1-.858f*joy)*(1-(side>0?.45f:.09f)*pulse(37,42,45,50,t))/sqrtf(height/bodyH),joy};
 }
 void sculpt(){
   Eye a=face(-1),b=face(1);
   d.grid(MATTE,196,138,[&](float f,float v){
      float angle=tau*(f-.5f);
      float u=.5f-.5f*cosf(pi*v);
      float r=0;
      for(Eye eye:{a,b}){
        float x=(angle-eye.a)/.18f;
        float q=(u-eye.u)/.092f;
        r-=.017f*expf(-x*x-q*q);
        r+=.011f*eye.joy*expf(-sq(x/1.43f)-sq(q+1.036f));
      }
      V p=surface(angle,u,r);
      return Vertex{p,pearl,{angle,u,r}};
   },true);
   for(float side:{-1.f,1.f}){
     Eye e=face(side);
     // Broad recessed ovals can fold into a curved squint, with the base still in its socket.
     d.grid(EYE,56,16,[&](float f,float v){
       float a=f*tau;
       float xp=cosf(a)*v,yp=sinf(a)*v;
       float theta=e.a+e.ra*xp;
       float u=e.u+e.ru*yp+.021f*e.joy*(.45f-xp*xp);
       float relief=-.003f+.041f*(1-v*v)*(1-.85f*blink-.71f*delight);
       V p=surface(theta,u,relief);
       return Vertex{p,rgb(0x15232c),{xp,yp,max(blink,delight*.93f)}};
     },true);
   }
 }
};
void gate(Stage& d){
  // The cantilever is one bent rod with a softly rounded end.
  const float turn=.287f,back=-1.221f,end=1.009f;
  d.grid(GLAZE,72,104,[&](float u,float v){
    float a=tau*u,r=barRadius;
    V c,n;
    if(v<.25f){
       c={0,mix(-.059f,hurdle-turn,v*4),back};n=-Z;
    }else if(v<.50f){
       float b=(v-.25f)*2*pi;
       c={0,hurdle-turn+turn*sinf(b),back+turn*(1-cosf(b))};
       n=Y*sinf(b)-Z*cosf(b);
    }else if(v<.75f){
       c={0,hurdle,mix(back+turn,end,(v-.5f)*4)};n=Y;
    }else{
       float b=(v-.75f)*2*pi;
       c={0,hurdle,end+.78f*barRadius*sinf(b)};n=Y;r=barRadius*cosf(b);
    }
    V offset=(X*cosf(a)+n*sinf(a))*r;
    return Vertex{c+offset,carmine,{a,v,0}};
  },true);
}
void room(Stage& d){
 d.grid(SET,8,64,[&](float u,float v){
    float x=(u-.5f)*24;
    float a=(v-.5f)*pi;
    V p=v<=.5f?V{x,0,9-26*v}:V{x,7.f*(1-cosf(a)),-4-7*sinf(a)};
    return Vertex{p,sea,p};
 });
}
} // namespace bow
V Stage::background(float,float){return bow::sea;}
V Stage::material(int m,V p,V n,V eye,V colour,V uv,int x,int y,float z){
 using namespace bow;
 if(dot(n,eye)<0)n=-n;
 float view=sat(dot(n,eye)),fres=sq(1-view);
 V R=reflect(-eye,n);
 float incidence=dot(n,lamp);
 float shadow=1;
 if(m==SET){
   float wall=s(.2f,-6.9f,p.z);
   float spot=bell((p.x+.46f+.4f*p.z)/3.07f);
   V floor=mix(rgb(0x17616a),rgb(0x66c6c0),spot*(.799f-.093f*p.z));
   floor=mix(floor,rgb(0x19515c),wall*.76f);
   auto shadowLoft=[&](V a,V b,float softness,float height){
     V axis=b-a,diff=p-a;float u=sat(dot(diff,axis)/len2(axis));
     float dist=len(diff-axis*u);
     return s(barRadius+softness*(height+u),barRadius*.43f-.065f*height,dist);
   };
   V dir=-lamp/lamp.y+Y;
   V base{0,0,-1.221f},knee=base+dir*hurdle,tip=knee+Z*2.23f;
   float gate=max(shadowLoft(base,knee,.25f,.15f),shadowLoft(knee,tip,.115f,2.25f));
   float post=bell(p.x/.255f)*bell((p.z+1.221f)/.255f);
   V start{heroX,0,0};
   V delta=p-start-dir*heroY;
   float footSize=sqrtf(bodyH/heroH);
   float distance=len(delta)/footSize;
   float footprint=bell(distance/.477f)*(.81f+.19f*s(.5f,.22f,distance))*bell(heroY/.168f);
   float shade=0;
   for(float u:{.175f,.389f,.631f,.812f,.955f}){
     V offset=dir*(u*heroH)+X*(lean*u);
     float width=radius(u)*footSize;
     float blur=.167f+.35f*(u*heroH+heroY);
     float shadow=s(width+blur,width-.71f*blur,len(delta-offset));
     shade=max(shade,shadow*(.84f-.326f*u));
   }
   return floor*(1-.57f*footprint-.299f*shade-.238f*gate-.43f*post);
 }
 // Feather the gate's shadow over the broad key instead of sampling a hard edge.
 V dir=lamp/lamp.y;
 V projected=p+dir*(hurdle-p.y);
 float height=hurdle-p.y;
 float gap=len(V{projected.x,0,projected.z-clamp(projected.z,-1.15f,1.009f)});
 float shade=barRadius+.153f*max(.0f,height);
 if(m==MATTE)shadow=1-s(.02f,.155f,height)*s(shade+.07f,.037f,gap)*.628f;
 float aoLight=ao(x,y,n,z);
 float keyLight=s(-.58f,.98f,incidence)*(.46f+.54f*shadow);
 float top=s(-.67f,1,n.y);
 float shine=pow4(sat(dot(R,lamp)));
 if(m==EYE){
   float glint=s(.106f,.018f,len2(R-norm(V{-.56f,.781f,1})));
   return colour*(.53f+.3f*top)+V{250,247,226}*((.965f*glint+.133f*shine+.354f*s(.027f,.005f,len2(R-norm(V{-.21f,.57f,1}))))*(1-uv.z)+.054f*fres);
 }
 V tint=V{.206f,.244f,.295f}+V{.171f,.221f,.251f}*top+V{.615f,.527f,.474f}*keyLight;
 float rim=pow4(sat(dot(n,norm(V{.83f,.55f,-.42f}))));
 V glow=V{255,230,190}*(.135f*shine+.55f*rim);
 if(m==MATTE){
    float nearBar=bell((len(V{p.x,p.y-hurdle,0})-barRadius)/.319f);
    float ground=s(.279f,0,p.y);
    glow+=V{44,17,8}*(.23f+.61f*fres+.36f*s(.3f,-.59f,n.y));
    tint+=V{.156f,.211f,.276f}*s(.3f,-.8f,n.y)+V{.21f,.047f,.009f}*nearBar;
    tint=tint*(1-.25f*ground-.28f*nearBar);
 }else{
    glow+=V{255,183,123}*(.37f*pow4(shine)+.115f*fres);
    tint=tint*(1-.34f*s(.24f,0,p.y));
 }
 return (colour*tint+glow)*(.72f+.28f*aoLight);
}
void Stage::run(int f){
 frame=f;verts.clear();faces.clear();
 bow::Drop actor(*this);
 actor.sculpt();bow::gate(*this);bow::room(*this);
 V camera{-2.56f,1.861f,9.08f},target{.014f,1.053f,0};
 view(camera,target,5.53f,{actor.x,.806f,0},6.f);
 sun({-.69f,1.261f,.58f},{0,.75f,0},6.4f);
 softness=.294f;keep=1.5f;aoStrength=.746f;
 vignette=.354f;bloom=.027f;grain=.51f;
 raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage set('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)set.run(atoi(argv[4])+i);
 return 0;
}
