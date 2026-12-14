#pragma once
#include "film.hpp"
struct Skate{
 Frame &b;float t; bool flash;
 V axis,side,centre;
 float angle,spin;
 V ivory={.941f,.838f,.663f},cherry={.64f,.011f,.013f},leather={.069f,.016f,.009f},caramel={.56f,.224f,.061f};
 V gold={.93f,.48f,.086f},steel={.22f,.31f,.39f},rubber={.019f,.014f,.02f};
 Skate(Frame& b,float t,bool flash):b(b),t(t),flash(flash){
  float u=t-2.714f;
  float s=.139f*tanhf(1.49f*u)+.024f*u;
  float rho=.468f;
  angle=.171f-s/rho;
  centre={rho*(sinf(.171f)-sinf(angle)),0,rho*(cosf(.171f)-cosf(angle))};
  axis=X.ry(angle);side=Z.ry(angle);
  spin=-s/.033f;
 }
 V T(float x,float y,float z){return centre+axis*x+Y*y+side*z;}
 V shade(V p,V n,V c,float polish=.1f){
  V eye=norm(p-b.eye),r=refl(eye,n);
  if(!flash){
   float edge=powf(sat(1+dot(n,eye)),1.884f);
   float teal=sat(dot(n,norm(V(.231f,.69f,-.321f))));
   float rim=sat(dot(n,norm(V(-.521f,.41f,.67f))));
   return c*(V(.003f,.011f,.032f)+V(.001f,.381f,.742f)*teal+V(1.423f,.214f,.003f)*(rim*rim+edge*.54f));
  }
  float key=sat(dot(n,norm(V(.28f,.748f,-.929f))));
  float hemi=sat(dot(n,norm(V(-.86f,.52f,-.096f))));
  V diff=V(.14f,.091f,.057f)+V(1.047f,1.13f,1.21f)*(.79f*key)+V(.21f,.097f,.019f)*hemi;
  diff+=V(.913f,.036f,.006f)*bump((p.y-.045f)*24.16f)*(.41f+.39f*sat(-n.y));
  float card=1.32f*powf(sat(dot(r,norm(V(.51f,.94f,-.684f)))),24);
  float strip=bump((r.x+.731f)*16.3f)*S(.13f,.57f,r.y);
  float edge=sq(sat(1+dot(eye,n)));
  return c*diff*(.897f+.189f*noise3(p*1753))+polish*(V(.52f,.721f,1.231f)*(card+.47f*edge)+V(1.57f,.311f,.062f)*strip);
 }
 void rivet(V p,float r,V c){
  if(!flash)return;
  b.ball(p,axis*r,Y*r,side*r,[&](V p,V n){return shade(p,n,c,.618f);},14,9);
 }
 void rod(V a,V e,float r,V c,float shine=.18f){
  b.tube(a,e,r,r,[&](V p,V n,float){return shade(p,n,c,shine);},flash?22:8);
 }
 // Height, heel, toe and lateral radius of the last, in millimetres.
 struct Last{float h,l,r,w;};
 const Last stations[17]={
  {0,-143,159,47},{5,-142,159,49},{17,-141,155,49},{28,-140,143,50},
  {35,-139,116,49.8f},{42,-138,83,49},{57,-136,39,47},{68,-136,14,46},
  {84,-133,-7,43},{96,-130,-13,42},{109,-127,-17,43},{124,-126,-19,44},
  {144,-126,-18,45},{161,-127,-16,46},{171,-128,-13,47},{183,-131,-9,49},{192,-132,-7,51}};
 V skin(float a,float h,float inflate=0){
  int i=0;while(i<15&&stations[i+1].h<h)++i;
  Last u=stations[i],v=stations[i+1];
  float t=ramp(u.h,v.h,h);
  auto value=[&](float Last::*m){
   Last lo=stations[max(0,i-1)],hi=stations[min(16,i+2)];
   float x0=u.*m,x1=v.*m,a=(x1-lo.*m)*(v.h-u.h)/(v.h-lo.h),b=(hi.*m-x0)*(v.h-u.h)/(hi.h-u.h);
   return mix(x0,x1,s(t))+t*(1-t)*((1-t)*a-t*b);
  };
  float back=value(&Last::l),toe=value(&Last::r),half=value(&Last::w);
  float c=cosf(a),sn=sinf(a),e=.761f;
  float x=.5f*(back+toe)+.5f*(toe-back)*sign(c)*powf(abs(c),e)+inflate*c;
  float z=sign(sn)*powf(abs(sn),.862f)*(half+inflate)*(.94f+.1f*S(-51,77,x));
  float heel=S(-2,-111,x);
  float y=92+h+heel*(19.f-7.9f*S(21,142,h))+7*S(119,161,x);
  float roll=S(153,189,h);
  y+=roll*(-10.23f*S(-44,-131,x)+5.21f*S(-21,-3,x));
  return T(x*.001f,y*.001f,z*.001f);
 }
 V normal(float a,float h){
  V p=skin(a+.014f,h)-skin(a-.014f,h);
  V q=skin(a,min(h+.37f,192.f))-skin(a,max(h-.37f,0.f));
  return norm(cross(q,p));
 }
 void upper(){
  b.mesh(flash?178:49,flash?102:36,[&](float x,float y){
   float a=(x-.5f)*TAU,h=y*192.f;
   V p=skin(a,h);
   V n=normal(a,h);
   float seam=abs(a);
   V dye=ivory;
   if(seam<.575f&&h>24)dye=cherry;
   if(seam>.568f&&seam<.904f&&h>22)dye=caramel;
   if(seam>2.447f)dye=cherry;
   if(h<4.1f)dye=cherry;
   if(h>155&&h<162)dye=cherry;
   if(h>163&&h<169)dye=gold;
   if(h>175)dye=cherry;
   if(seam>.937f&&seam<2.231f&&h>56&&h<143)n=norm(n+Y*(.092f*sinf(h*.62f+a*5)));
   return b.pt(p,shade(p,n,dye,.081f));
  });
  for(float k:{-1.f,1.f}){
   for(int j=0;j<3;j++){
    float width=j==0?21:j==1?16.5f:10;
    b.mesh(flash?114:24,4,[&](float x,float y){
     float h=mix(12.f,132.f,x);
     float a=k*(1.115f+1.467f*x+.238f*sinf(PI*x)+(2*y-1)*(width*.012f)*(.48f+.52f*x));
     V p=skin(a,h,1.41f+.53f*j);
     return b.pt(p,shade(p,normal(a,h),j==0?caramel:j==1?gold:cherry));
    });
   }
  }
  V ankle=T(-.071f,.266f,0);
  b.mesh(79,8,[&](float x,float y){
   V p=skin(x*TAU,192);
   return b.pt(mix(p,ankle,y),mix(cherry*.31f,V(.014,.006,.005),S(0,.219f,y)));
  });
  for(int k:{0,1}){
   b.mesh(flash?121:41,6,[&](float x,float y){
    float a=x*TAU;
    V p=skin(a,0,3.8f-k*1.31f)-Y*(.0068f*y+.0068f*k);
    V n=normal(a,0);
    V c=k==0?caramel:leather;
    return b.pt(p,shade(p,n,c,.083f)*(.758f+.234f*sin(PI*y)));
   });
  }
  // Curved binding with paired saddle stitches.
  if(!flash)return;
  for(float side:{-1.f,1.f})for(float a:{.557f,.903f,2.468f}){
   V prev=skin(a*side,23,1);
   for(int j=1;j<=84;j++){
    V p=skin(a*side,23+.001f+j*1.976f,1);
    rod(prev,p,.00131f,a==2.468f?cherry:caramel,.046f);
    if(j%2)b.line(prev+Y*.00093f,p+Y*.00078f,.00055f,ivory*.619f);
    prev=p;
   }
  }
  for(int i=0;i<2;i++){
   float h=i?189:4;
   V last=skin(0,h,1);
   for(int j=1;j<=180;j++){
    float a=j*TAU/180;
    V p=skin(a,h,1);
    rod(last,p,i?.0036f:.00146f,i?cherry:ivory,.114f);
    last=p;
   }
  }
 }
 void laces(){
  const float H[]={30,37,44,52,62,75,91,109,127,146,166};
  if(!flash)return;
  for(float k:{-1.f,1.f})for(int j=0;j<11;j++){
   float h=H[j];
   V c=skin(k*.721f,h,1.1f);
   V n=normal(k*.721f,h),u=norm(cross(n,Y)),v=cross(n,u);
   b.mesh(21,8,[&](float x,float y){
    V a=u*cosf(x*TAU)+v*sinf(x*TAU);
    V d=a*cosf(y*TAU)+n*sinf(y*TAU);
    V p=c+a*.0048f+d*.00141f;
    return b.pt(p,shade(p,d,gold,.81f));
   });
   rivet(c,.003f,rubber);
   if(j>9){
    V knot=skin(0,163,6.75f);
    rivet(knot,.0063f,ivory);
    V a=knot;
    for(int i=1;i<=73;i++){
     float t=i/73.f;
     V q=skin(k*(.89f*sinf(PI*t)+.061f*sinf(TAU*t)),164+9.9f*sinf(TAU*t),6.8f+5.2f*sinf(PI*t));
     rod(a,q,.00257f,ivory,.051f);
     a=q;
    }
    for(int i=1;i<=34;i++){
     float t=i/34.f;
     V q=skin(k*(1.37f*sinf(1.34f*t)),164-(k>0?27.8f:37.1f)*t*t,6.8f+8.5f*sinf(PI*t));
     rod(a,q,.00204f,i>30?gold:ivory,.06f);
     a=q;
    }
    continue;
   }
   V last=skin(k*.721f,h,2.61f);
   for(int i=1;i<=35;i++){
    float u=i/35.f,a=k*mix(.721f,-.721f,u);
    V p=skin(a,mix(h,H[j+1],u),2.71f)+normal(a,mix(h,H[j+1],u))*sinf(PI*u)*(k>0?.0063f:.0026f);
    rod(last,p,.00247f,ivory,.031f);
    last=p;
   }
  }
 }
 void wheel(float x,float z){
  float k=sign(z);
  V p=T(x,.033f,z);
  float phi=spin*(1-k*.053f/.468f);
  b.mesh(flash?96:36,flash?17:5,[&](float u,float v){
   float a=u*TAU;
   V d=axis*cosf(a)+Y*sinf(a);
   float radius=.033f-.002f*(S(.21f,0,v)+S(.79f,1.f,v));
   V q=p+d*radius+side*((v-.5f)*.031f);
   V n=norm(d+side*(S(.84f,1,v)-S(.16f,0,v)));
   V col=flash?V(.283f,.021f,.003f)+shade(q,n,cherry,.331f):V(.131f,.017f,.006f);
   return b.pt(q,col);
  });
  V o=p+side*(.0157f*k);
  b.mesh(flash?91:33,flash?27:9,[&](float u,float v){
   float a=u*TAU,r=v*.0311f;
   V d=axis*cosf(a)+Y*sinf(a);
   V q=o+d*r+side*(k*(.0009f*sinf(v*16)));
   float spoke=powf(sat(cosf((a-phi)*6)),11);
   V c=V(1.6f,.071f,.003f)*(.134f+.61f*spoke);
   if(v<.422f)c=steel*.391f;
   if(v>.843f&&v<.967f)c=V(7.17f,1.731f,.041f);
   if(v>.55f&&v<.633f)c=V(3.17f,.139f,.004f);
   if(flash)c=c*.213f+shade(q,norm(side*k+d*.31f),cherry*.68f,.225f);
   return b.pt(q,c);
  });
  if(flash){
   V hub=o+side*(k*.0031f);
   b.ball(hub,axis*.012f,Y*.012f,side*.005f,[&](V p,V n){return shade(p,n,steel,.819f);},25,17);
   rivet(hub+side*(k*.0031f),.0058f,rubber);
   rivet(hub+side*(k*.0065f),.0037f,steel);
  }
 }
 void build(){
  upper();laces();
  for(float x:{-.103f,.087f})for(float k:{-1.f,1.f})wheel(x,k*.049f);
  if(flash){
   b.cube(T(-.092f,.085f,0),axis*.043f,Y*.013f,side*.037f,leather*1.32f);
   b.cube(T(-.012f,.073f,0),axis*.119f,Y*.005f,side*.033f,steel);
   for(float k:{-1.f,1.f}){
    V a=T(-.131f,.071f,k*.033f),e=T(.107f,.071f,k*.033f);
    rod(a,e,.0029f,steel,.851f);
    rod(a+Y*.0051f,e+Y*.0051f,.0011f,ivory*.63f,.76f);
    for(float x:{-.091f,-.061f,-.021f,.019f,.069f}){
     V p=T(x,.073f,k*.032f);
     rivet(p,.0036f,steel);
    }
   }
   for(float x:{-.103f,.087f}){
    V p=T(x,.033f,0);
    rod(p+side*.064f,p-side*.064f,.011f,steel,.913f);
    rod(p,p+Y*.037f,.023f,steel,.831f);
    rod(p+Y*.021f,p+Y*.026f,.025f,rubber);
   }
   V stop=T(.144f,.039f,0);
   rod(T(.104f,.079f,0),stop,.011f,steel,.617f);
   rod(stop-(-axis+Y)*.003f,stop+(-axis+Y)*.009f,.026f,cherry,.127f);
   rod(stop+(axis-Y)*.004f,stop+(axis-Y)*.006f,.025f,rubber,.037f);
  }
 }
};
