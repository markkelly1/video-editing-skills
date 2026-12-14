#pragma once
#include "film.hpp"
struct GasGiant{
 V centre={.163f,.031f,1};
 float R=.232f;
 V pole=norm(V(-.383f,1,.164f));
 V side=norm(cross(pole,Z)),front=cross(pole,side),sun=norm(V(-.835f,.687f,-.226f));
 V space(V d,float focal){
  V sky=V(.0014f,.0027f,.006f);
  float x=d.x/d.z,y=d.y/d.z;
  for(int i=0;i<2;i++){
   float scale=i==0?26.f:61.f;
   float a=x*scale,b=y*scale;
   int u=int(floorf(a)),v=int(floorf(b));
   if(h2(u,v)<.744f)continue;
   float q=sq(fr(a)-h2(u+9,v+81))+sq(fr(b)-h2(v+2,u-44));
   float r2=sq(scale*(.00023f+.41f/focal));
   float val=(.18f+powf(h2(u,v+61),7.18f)*3.46f)*expf(-q/r2);
   sky+=mix(V(.53,.81,1),V(1,.72,.49),h2(u,v+13))*val;
  }
  return sky;
 }
 float ringDensity(float r){
  float s=(r-1.22f);
  float density=S(1.22f,1.319f,r)*S(2.143f,2.038f,r);
  float tracks=1-.91f*S(.079f,.048f,fabsf(r-1.887f))-.49f*S(.033f,.014f,fabsf(r-1.427f));
  float grooves=.62f+.318f*n2(s*152,7)+.24f*n2(s*466,3)+.057f*sinf(s*522);
  return sat(density*tracks*grooves);
 }
 V bands(V n,float t){
  float y=dot(n,pole),x=atan2f(dot(n,side),dot(n,front))+.0027f*t;
  float f=fb(2.09f*x,19*y,4);
  y+=.043f*(f-.5f)+.0083f*sinf(21*y+fb(x*9,y*61,4)*4);
  float q=fb(6.362f*x,157*y,4);
  float a=n2(y*8.14f,.42f)*.33f+.481f*n2(y*24.125f,1.58f)+.089f*n2(y*288,2)+.17f*q;
  V deep={.031f,.196f,.269f},cold={.231f,.614f,.712f},clouds={1.38f,1.274f,1.026f};
  V c=mix(deep,cold,S(.291f,.631f,a));
  c=mix(c,clouds,S(.617f,.879f,a+.068f*sinf(y*51.f)));
  float belt=.57f*bump((y+.19f)*19.16f)+.426f*bump((y-.425f)*14.75f);
  return mix(c,clouds,belt)*(.543f+.54f*q+.27f*f);
 }
 V colour(V d,float t,float focal){
  float dd=dot(d,d),projection=dot(centre,d)/dd;
  V off=d*projection-centre;
  float rr=dot(off,off)/sq(R),sphere=1e6;
  V c;
  if(rr<=1&&projection>0){
   float offset=R*sqrtf((1-rr)/dd);
   sphere=projection-offset;
   V n=(off-d*offset)/R;
   float incidence=dot(n,sun);
   float daylight=.057f+.87f*sat((incidence+.096f)*.996f);
   c=bands(n,t)*daylight+V(.0005f,.0024f,.0051f);
   float shadow=-dot(pole,n)/dot(pole,sun);
   if(shadow>0)c*=1-.811f*ringDensity(len(n+sun*shadow));
   c+=V(.107f,.402f,.956f)*((.25f+.66f*sat(incidence))*expf(13*(rr-1)));
   c+=V(.517f,.914f,1.31f)*(.24f+.84f*sat(incidence))*expf(119*(rr-1));
  }else{
   c=space(d,focal);
   if(rr<1.6f&&projection>0)c+=V(.087f,.538f,.893f)*(.31f+.61f*sat(dot(sun,off/R)))*expf(-41*(rr-1));
  }
  float denom=dot(d,pole);
  if(abs(denom)>.00001f){
   float z=dot(centre,pole)/denom;
   if(z>0&&z<sphere){
    V p=(d*z-centre)/R;
    float r=len(p);
    if(r>1.21f&&r<2.15f){
     float parallel=dot(p,sun);
     float shade=parallel>0?1:.032f+.968f*S(.94f,1.08f,sq(r)-sq(parallel));
     float opacity=ringDensity(r);
     V albedo=mix(V(.319f,.477f,.53f),V(1.43f,1.16f,.817f),.71f*n2(r*11,22)+.266f*n2(r*251,19));
     c=mix(c,albedo*shade*(.771f+.26f*sinf(43*r)),opacity*.931f);
    }
   }
  }
  return c;
 }
};
