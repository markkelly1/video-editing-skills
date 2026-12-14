#pragma once
#include "optics.hpp"
// Profiles interpolated through anatomical stations. A single cheek surface
// supports the facial relief, cosmetic paint, and actions against the face.
// Station method follows the Night Shift 08 maestro. New contours and masks.
struct Actor{
 Lens& s;Frame skull;V gaze;
 V skin=rgb(0xda9266),flush=rgb(0xc4553b),hair=rgb(0x452621),lips=rgb(0xb0423d),iris=rgb(0x488e94);
 float age=0,blink=0,squint=0,alarm=0,wink=0,sad=0,brow=0,smile=0,open=0,pout=0,asym=0,wide=0,female=0,cheeks=0,stubble=0;
 float cut=0,push=0,press=0,tipX=36,tipY=-34,seal=0;
 bool comic=false,fast=false,tint=false;
 V profile(float y)const{
  struct Shape{float y,w,f,b;};
  static constexpr Shape q[]={
    {-94,.8f,47,45},{-92,15,57,25},{-88,27,64,9},{-81,37,69,-11},{-73,46,69,-24},
    {-65,52,67,-36},{-54,59,68,-50},{-40,63,68,-64},{-29,65,66,-72},{-18,69,65,-78},
    {-7,72,63,-83},{4,73,63,-85},{17,73,66,-86},{30,74,67,-83},{45,72,66,-80},
    {59,68,61,-74},{73,61,54,-68},{85,51,43,-57},{96,36,27,-42},{103,18,11,-25},{105,.5f,-8,-9}};
  int a=0;while(a<19&&q[a+1].y<y)++a;
  auto key=[&](int i){auto v=q[clamp(i,0,20)];return V(v.w,v.f,v.b);};
  V out=spline(key(a-1),key(a),key(a+1),key(a+2),lin(q[a].y,q[a+1].y,y));
  out.x*=1+.1f*wide+(.14f*wide-.11f*female)*g(y,-65,28)+age*.05f*g(y,-49,21);
  out.y+=wide*2*g(y,-72,17);return out;
 }
 float relief(float x,float y)const{
  float a=abs(x),side=x>0?1:-1;
  float d=a-30,orb=g(d,0,18.8f),raise=alarm*4+brow*side+sad*(6-d*.45f);
  float z=-10*orb*g(y,5,11.5f)+(5.6f-1.6f*female)*g(d,-3,22)*g(y,20+raise+.16f*d,8);
  z-=g(a,62,11)*g(y,12,18)*2;
  z+=(8+4*smile+2*female+2*cheeks)*g(d,9,18)*g(y,-14+4*smile,15);
  z+=(2.5f+4*age+7*cheeks+wide)*g(a,45,16)*g(y,-35+3*smile,19);
  z-=age*1.9f*g(a,43,10)*g(y,-24,10);
  z+=orb*(1.6f+3.7f*age)*g(y,-5+.02f*sq(d),4);
  z-=age*1.85f*orb*g(y,-10.1f+.019f*sq(d),2.1f);
  // Alar arch, lifted nose tip and valley before the philtrum.
  float b=x-.56f*sn(y*.111f);
  z+=(16*g(y,-6,24)+14*g(y,-22,13)+10*g(y,-25,7))*g(b,0,8.4f+2*g(y,-25,7)+1.6f*wide)*S(-36,-28,y)*(1-.19f*female);
  z+=(12+4*wide-1.6f*female)*g(a,12.5f+wide*2,5.1f)*g(y,-27.5f,6.3f);
  z-=2.5f*g(a,11,3.5f)*g(y,-31,2.13f);
  z+=1.5f*g(a,3,2.5f)*g(y,-39,6.4f);
  z+=(3.5f+6.4f*pout)*g(a,0,21)*g(y,-46,15);
  float line=18+smile*4-.43f*(y+30)+wide*3+sn(.2f*y+.67f*side)*.5f;
  z-=(1.35f+1.05f*age+.84f*smile)*g(a,line,3.27f)*g(y,-43+smile*4,15);
  z+=(.84f+age*1.3f)*g(a,line+5,4.5f)*g(y,-44,17);
  z-=1.67f*g(a,0,18)*g(y,-61,4);
  z-=1.6f*g(a,29,11)*g(y,-61,12);
  z+=.9f*side*g(a,42,15)*g(y,-18,25);
  if(age>.15f){
    float l=(y-36-.0026f*a*a-.69f*sn(.18f*x+.05f*y));
    z+=age*g(l,0,13)*g(x,0,40)*(.55f*sn(.86f*l)+.19f*sn(1.8f*l+.6f));
    z-=age*g(a,4+.052f*y,1.6f)*g(y,24,9)*1.35f;
    float r=(y-4)-(a-45)*.13f;
    z+=age*.58f*sn(r*1.71f+.65f*sn(a*.7f))*g(a,49,8)*g(r,0,7);
  }
  if(press>0)z-=press*4.9f*g(x,tipX,8.2f)*g(y,tipY,8);
  if(seal>0)z-=seal*3*g(sqrt(sq(d)+sq((y-5)*1.35f)),21,3.2f);
  return z;
 }
 float jaw(float y)const{return y-8*open*S(-42,-77,y);}
 V front(float x,float y,float extra=0)const{
  V a=profile(y);float c=sqrt(pos(1-sq(x/a.x)));
  return {x,jaw(y),mix(a.z,a.y,.5f+.5f*c)+relief(x,y)*S(.04f,.69f,c)+extra};
 }
 V colour(float x,float y)const{
  float a=abs(x);
  V c=mix(skin,flush,(.43f+.25f*age)*g(a,40,17)*g(y,-18,18));
  c=mix(c,flush,.67f*g(a,0,16)*g(y,-27,11));
  c=mix(c,skin*V(.64f,.44f,.51f),.72f*g(a,29,19)*g(y,6,12));
  c=mix(c,c*V(.6f,.67f,.77f),stubble*S(-25,-58,y));
  if(comic)c=mix(c,rgb(0xf4e0bf),(.71f+.23f*g(x,0,57))*S(78,52,a));
  return c;
 }
 void head(){
  Local placement(s,skull);
  int n=fast?98:222,m=fast?68:159;
  s.grid(n,m,FACE,[&](float u,float v){
   float a=(u-.5f)*tau;a-=.648f*sn(a);float y=-94+199*v;
   V q=profile(y);float c=cs(a),x=sn(a)*q.x;
   V p={x,jaw(y),mix(q.z,q.y,.5f+.5f*c)+(c>0?relief(x,y)*S(.04f,.69f,c):0)};
   return Point(p,c>0?colour(x,y):skin*.72f,x,c>0?y:y+350);
  },true);
  for(float d:{-1.f,1.f}){
    if(s.look!='d'||skull.p.z< -500||d<0)ear(d);
    eye(d);
    if(!comic)s.grid(19,6,LASH,[&](float u,float v){
      float x=(6+wide*2+9*u)*d,y=-32.3f+1.5f*sn(pi*u)-.25f*u+2.25f*(v-.5f)*sn(pi*u);
      return Point(front(x,y,.84f),rgb(0x4d2018)*(1-.55f*sn(u*pi)),u,v);
    });
  }
  mouth();
 }
 void ear(float d){
  V p(69*d*(1+wide*.09f),-9,-7);V n=unit(V(d,0,.75f)),side=unit(V(d*.75f,0,-1));
  s.egg(p,{13,25,10},skin*.83f,SKIN,18,10);
  s.grid(32,16,SKIN,[&](float u,float v){
   float a=tau*u,x=cs(a)*v,y=sn(a)*v;
   float z=10+6*g(v,.79f,.126f)-3*g(v,.18f,.33f)-9*S(.88f,1,v);
   return Point(p+side*(x*(13+3*y)+4.3f*y)+Y*y*25+n*z,mix(flush*.75f,skin,S(.23f,.9f,v)),a*11,v*16);
  },true);
  s.tube(24,7,SKIN,skin*.93f,[&](float u){
   float a=pi*(u-.44f);return p+n*10+side*(cs(a)*6+sn(a)*2)+Y*sn(a)*14;
  },[&](float u){return 2.55f*sn(pi*u);});
  s.egg(p+n*11-side*3-Y*3,{3.6f,5,3},skin*.9f,SKIN,10,8);
 }
 void eye(float d){
   float centre=29.5f+2.1f*wide,width=15.8f+female*1.2f,cy=6+.58f*d;
   V eyeball={centre*d,cy,43},v=unit(skull.inverse(gaze)-eyeball);
   float ax=clamp(v.x,-.66f,.66f),ay=clamp(v.y,-.48f,.48f);
   float ix=centre*d+16*ax,iy=cy+.58f+14*ay;
   float amount=(1-sat(blink+max(0.f,wink)*(d>0)+max(0.f,-wink)*(d<0)))*(1-.65f*squint),raise=alarm*3+brow*d;
   auto edges=[&](float u){
     float a=2*u-1,h=powf(pos(1-a*a),.675f);
     float mid=cy+(1.4f+.83f*female-1.35f*age)*a+ay*2.4f-(1-amount)*h*2.1f;
     if(s.look=='c')mid=cy+.43f*a+ay*3.4f-(1-amount)*h*2.21f;
     return V(d*(centre+a*width),mid+h*amount*(6.5f+raise*.42f+1.4f*female-.8f*age-.65f*a-sad*1.35f*a),mid-h*amount*(4.72f+.58f*female-2.15f*smile));
   };
   auto cornea=[&](float x,float y){
     float a=(x*d-centre)/width,b=(y-cy)/14;
     V p=front(x,y,.71f);
     p.z=max(p.z,64.2f-7.1f*a+2.4f*(1-a*a)-5.4f*b*b)+1.16f*g(x,ix,6)*g(y,iy,7);
     return p;
   };
   if(amount>.005f){
    s.grid(fast?18:52,fast?8:24,EYE,[&](float u,float v){
     V e=edges(u);float y=mix(e.z,e.y,v);
     float shade=(.49f+.51f*S(1,.58f,v))*(.98f-.33f*sq(2*u-1));
     V c=mix(rgb(0xeb896e),rgb(0xf7e6dc),S(.04f,.24f,u))*shade;
     return Point(cornea(e.x,y),c,(e.x-ix)/(6.63f+.29f*female),(y-iy)/(6.98f+.29f*female));
    });
   }
   for(int side:{-1,1}){
    auto lid=[&](float u,float v){
      V e=edges(u);float y=side>0?e.y:e.z;
      float h=sqrt(pos(sn(pi*u)));
      V a=cornea(e.x,y)+Z*.94f,b=front(e.x+d*3.8f*(2*u-1),y+side*(2+h*(side>0?12:9)),-1.1f);
      float depth=(.7f+2.4f*h)*sn(pi*v)-1.84f*h*g(v,.67f,.114f);
      return mix(a,b,v)+Z*depth;
    };
    s.grid(fast?20:47,fast?6:16,SKIN2,[&](float u,float v){
      V c=side>0?mix(flush*.69f,rgb(0x5c3550),.67f*female):flush;
      if(s.look=='c')c=mix(skin,flush,side>0?.23f:.39f);
      if(comic)c=side>0?rgb(0x226378):rgb(0xa35747);
      return Point(lid(u,v),mix(c,colour(d*centre,cy+side*10),S(.23f,.95f,v)),u*37,v*13);
    });
    s.tube(33,7,LASH,side>0?hair*.45f:flush*.65f,[&](float u){return lid(u,.009f)+Z*.17f;},[&](float u){return (.23f+.75f*sn(pi*u))*(side>0?1.24f+.24f*female:.52f);});
    if(!fast)for(int k=0;k<(side>0?24:15);k++){
      float h=k/(side>0?24.f:15.f),u=.14f+.82f*h;
      V p=lid(u,.014f)+Z*.58f;
      float a=side>0?(1.9f+3.44f*female+2.1f*u)*(.65f+.64f*noise(k,1)):(1+noise(k,3));
      s.tube(5,4,LASH,hair*.52f,[&](float t){return p+V(d*(u-.28f)*a*t,side*(t*t-.9f*t*(1-amount))*a,a*t*.92f);},[&](float t){return (.22f+.1f*female)*(1-t);});
    }
   }
   auto arch=[&](float u){
    float x=10.5f+43.5f*u;
    float y=23.6f+raise+5.8f*sn(u*pi)+1.2f*d-2.7f*S(.73f,1,u)+sad*(7-13*u)+3.2f*female;
    if(s.look=='c')y=26.1f+3.4f*sn(u*pi)+sad*(5-10*u)-1.5f*S(.61f,1,u);
    return front(d*x,y,1.61f);
   };
   auto br=[&](float u){return .05f+(3.1f+age*1.68f-1.03f*female)*sqrt(pos(sn(pi*sqrt(u))));};
   V browcol=comic?rgb(0x31202a):hair;
   s.tube(fast?15:36,9,HAIR,browcol,[&](float u){return arch(u);},br);
   if(!fast)for(int k=0;k<42;k++){
     float u=.81f*noise(k,61),b=randpm(k,95);
     V p=arch(u)+V(0,b*br(u),br(u)*.92f);
     V e=arch(u+.172f)+V(0,(b*.82f+.5f)*br(u+.17f),br(u+.17f));
     s.arc(p,p+V(1*d,3,1.1f),e+Y*1.6f,e,[](float t){return .35f*(1-t*t);},mix(browcol,rgb(0xeac2a0),age*high(noise(k,0,5))*.74f),HAIR,6,4);
   }
 }
 void mouth(){
   float span=22.6f+smile*6-pout*10+wide*3+female;
   auto lip=[&](float u,float sign,float t){
    float q=2*u-1,x=q*span,h=sqrt(pos(1-q*q));
    float centre=-48.7f+smile*(9.6f*q*q-.8f)+asym*q-.84f*g(x,0,4)-1.8f*q*q-1.45f*sad*q*q;
    float aperture=h*(.49f+open*6.8f+pout*4);
    float thick=(sign>0?4.5f:5.4f)*h*(1+.3f*female+.18f*pout);
    if(sign>0)thick*=1+.36f*g(abs(x),5.5f,3);
    float y=centre+sign*(aperture+t*thick);
    V p=front(x,y);
    p.z+=.56f+h*(2.7f+2.5f*pout+2.36f*sn(pi*t))*(1-.91f*t*t);
    return p;
   };
   s.grid(42,7,LASH,rgb(0x240b0f),46,8,[&](float u,float v){return mix(lip(u,-1,0),lip(u,1,0),v)-Z*.18f;});
   if(open>.012f&&smile>.15f){
    for(int j=0;j<8;++j)s.grid(6,5,CREAM,[&](float u,float v){
      float a=.07f+(j+u)*.1075f,h=sn(pi*a);
      float k=v*S(.15f,.36f,smile)*min(.73f,.38f/(open+.01f))*(.95f+.05f*sn(pi*u));
      V p=mix(lip(a,1,0),lip(a,-1,0),k)+Z*(.07f+.16f*sn(pi*u));
      return Point(p,rgb(0xffefce)*((.72f+.25f*h)*(.86f+.14f*sn(pi*u))*(.58f+.42f*S(0,.48f,v))),a,v);
    });
   }
   for(float d:{-1.f,1.f})s.grid(fast?22:53,fast?7:15,LIPS,[&](float u,float v){
     V c=lips*(d<0?1.14f:.86f)*(.58f+.42f*S(0,.42f,v));
     return Point(lip(u,d,v),c,u*span*2,v*5);
   });
 }
 void neck(V p,float size=1){
  V end=skull(0,-33,-12);
  s.grid(43,18,SKIN,[&](float u,float t){
    float a=(u-.5f)*tau;
    V x=unit(mix(X,skull.x,.68f*t)),z=unit(cross(x,end-p));
    float r=size*(34+6*wide+12*sq(1-t)+2*t-2.4f*sn(pi*t)-female*6);
    V q=mix(p,end,t)+(x*sn(a)+z*cs(a)*.92f)*r+z*sq(sn(a*2))*1.8f;
    return Point(q,skin*(1-.36f*S(.2f,.9f,t)),a*34,t*88);
  },true);
 }
};
inline V eyeLight(Surface a,V iris,V key,V source,V fill,float sh,float glint=1){
 float x=a.u,y=a.v,r=sqrt(x*x+y*y),angle=atan2f(y,x);
 float fibre=sn(47*angle+1.7f*sn(angle*26+4*r))+.56f*sn(101*angle+5*r);
 V pigment=iris*(.9f-.31f*y+.13f*fibre+.17f*fnoise(52*angle,r*8));
 pigment=mix(pigment,rgb(0xbc8146),g(r,.58f,.1f)*.61f);
 pigment=mix(pigment,rgb(0x1c1218),max(S(.84f,1,r),S(.54f,.5f,r)));
 V base=mix(pigment*(a.c.y/228.f),a.c,S(.983f,1.034f,r));
 V ret=albedo(base)*(fill+key*(sh*sat(.28f+.72f*dot(a.n,source))));
 // Corneal curvature projects the box and the worklight as small moving glints.
 V refl=reflect(a.view,a.n);
 float a1=g(x,.34f,.122f)*g(y,.14f,.148f),a2=g(x,.51f,.051f)*g(y,-.075f,.068f);
 float spec=p64(sat(dot(refl,source)));
 return ret+key*(glint*(a1*2.9f+a2*1.15f+spec*.63f)*sh)+fill*(.1f+sq(sat(refl.y))*.36f);
}
inline void ringFinger(Lens& s,V tip,V a,V b,V c,V nailDirection,float radius,V colour,float force=0,Material mat=HAND){
 // Finger is lofted through the middle phalanx and covered with a separately
 // modelled nail. Fillet at the fingertip flattens under pressure.
 auto curve=[&](float u){
    if(u<.31f)return spline(2*tip-a,tip,a,b,u/.31f);
    if(u<.65f)return spline(tip,a,b,c,(u-.31f)/.34f);
    return spline(a,b,c,2*c-b,(u-.65f)/.35f);
 };
 auto shell=[&](float u,float t){
   V p=curve(u),d=unit(curve(u+.01f)-curve(u-.01f));
   V x=unit(cross(d,nailDirection)),z=unit(cross(x,d));
   float r=radius*(.96f+.12f*u+.09f*g(u,.31f,.04f)+.11f*g(u,.65f,.06f));
   float h=tau*t;
   float q=sqrt(pos(1-sq(pos(1-u/.169f))));
   float pad=cs(h)*q*(1.03f+.09f*g(u,.17f,.09f));
   pad=max(pad,-1.08f+force*.3f*g(u,.13f,.13f));
   return p+(x*sn(h)*q+z*pad)*r;
 };
 s.grid(24,42,mat,[&](float t,float u){
   float k=1-.14f*g(u,.3f,.042f)-.15f*g(u,.647f,.047f);
   return Point(shell(u,t),colour*k,t*tau*radius,u*radius*8);
 },true);
 s.grid(16,11,NAIL,[&](float t,float v){
   float x=2*t-1,u=.078f+.035f*x*x+(.151f-.056f*x*x)*v;
   V p=shell(u,x*.105f);
   V c=mix(mix(colour*V(1.06f,1.23f,1.29f),rgb(0xffdfbc),.29f),rgb(0xffefd8),S(.21f,.16f,v)*.65f);
   return Point(p+nailDirection*(.15f+.44f*sn(pi*v)*sn(pi*t)),c,t*radius,v*radius);
 });
}
