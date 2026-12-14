#pragma once
#include "film.hpp"
// A cut brass key. The bow and shoulder are chased, not decals.
struct Key{
 Frame &b; float t; V origin=V(-.21,.321,1.03);
 V right,up,deep;
 Key(Frame& b,float t):b(b),t(t){
  float a=-.121f+.291f*cosf(2.811f*t-.7f)*expf(-.325f*t);
  float yaw=.18f+.415f*sinf(2.349f*t+.4f);
  right=X.ry(yaw).rz(a);up=Y.rz(a);deep=cross(right,up);
 }
 V P(V p)const{return origin+right*p.x+up*p.y+deep*p.z;}
 V metal(V p,V n,float pot=1){
  V v=norm(p-b.eye),r=refl(v,n);
  float n1=noise3(p*531),n2=noise3(p*93),s=1-.38f*n1-.16f*n2;
  float sun=5.13f*powf(sat(dot(r,norm(V(.63,1,.14)))),22.f);
  float edge=3.21f*bump((r.x+.757f)*18)*S(-.53f,.52f,r.y);
  float card=2.24f*S(.79f,.89f,r.x)+2.04f*S(.911f,.989f,r.y);
  float dark=.021f+.061f*n2+.153f*S(-.68f,-.97f,r.z)+.46f*S(.14f,.45f,r.y);
  float line=2.67f*bump((r.y+.48f)*17.46f)*sat(.4f+r.x);
  float hot=3.f*bump((r.x-.31f)*36.34f)*S(-.26f,-.82f,r.z);
  V c=V(1,.556,.143)*(dark+sun+card+line+hot)+V(.42,.711,1.14)*edge;
  return c*(s*pot)+V(.002,.009,.014);
 }
 void hoop(V p,float a,float d,float r,float yaw=0,int flutes=0){
  V centre=P(p),u=right*cosf(yaw)-deep*sinf(yaw),j=cross(u,up);
  b.mesh(198,32,[&](float x,float y){
   float h=x*TAU,l=y*TAU;
   V i=norm(u*(cosf(h)*d)+up*(sinf(h)*a)),n=i*cosf(l)+j*sinf(l);
   float etch=flutes?.5f+.5f*cosf(h*flutes+2*l):1;
   V q=centre+u*(a*cosf(h))+up*(d*sinf(h))+n*(r*(.835f+.165f*etch));
   n=norm(n+cross(j,i)*(.168f*sinf(h*flutes+2*l)*(flutes>0)));
   return b.pt(q,metal(q,n,.682f+.318f*etch));
  });
 }
 void shaft(float h0,float h1,float r0,float r1,float patina=1){
  b.mesh(91,7,[&](float u,float v){
   float h=u*TAU;
   V d=right*cosf(h)+deep*sinf(h);
   V q=P({0,-mix(h0,h1,v),0})+d*mix(r0,r1,v);
   return b.pt(q,metal(q,norm(d+up*((r1-r0)/(h1-h0))),patina));
  });
 }
 void tooth(float x0,float x1,float h0,float h1){
  V c=P(V(.5f*(x0+x1),-.5f*(h0+h1),0));
  V A=right*(.5f*(x1-x0)),B=up*(.5f*(h1-h0)),D=deep*.008f;
  for(int i=0;i<3;i++)for(float j:{-1.f,1.f}){
   V axis[3]={A,B,D},u=axis[i]*j,v=axis[(i+1)%3],w=axis[(i+2)%3];
   b.mesh(31,21,[&](float x,float y){
    V n=norm(norm(u)+norm(v)*(.47f*(S(.88f,1,x)-S(.12f,0,x)))+norm(w)*(.47f*(S(.88f,1,y)-S(.12f,0,y))));
    V p=c+u+v*(2*x-1)+w*(2*y-1)+n*.00101f;
    return b.pt(p,metal(p,n,1.14f));
   });
  }
 }
 void cast(){
  for(int i=0;i<6;i++)hoop({0,-.021f*i,0},.0095f,.015f,.0033f,.567f+(i%2)*PI/2);
  hoop({0,-.128f,0},.015f,.013f,.0049f,0,12);
  hoop({0,-.208f,0},.082f,.069f,.012f,0,37);
  hoop({0,-.208f,0},.068f,.055f,.0035f);
  hoop({0,-.208f,0},.096f,.083f,.0029f);
  for(int i=0;i<20;i++){
   float a=i*TAU/20;
   V c=P({.082f*cosf(a),-.208f+.069f*sinf(a),-.00983f});
   b.ball(c,right*.0042f,up*.0042f,deep*.0042f,[&](V p,V n){return metal(p,n,1.4f);},14,12);
  }
  for(int j:{-1,1}){
   hoop({.043f*j,-.208f,0},.024f,.023f,.0046f);
   hoop({.043f*j,-.208f,0},.017f,.016f,.0023f);
  }
  for(int i:{-1,1})hoop({0,-.208f+i*.036f,0},.018f,.018f,.0031f);
  hoop({0,-.208f,0},.021f,.02f,.0048f,0,18);
  b.ball(P({0,-.208f,-.003f}),right*.018f,up*.018f,deep*.012f,[&](V p,V n){
   V r=refl(norm(p-b.eye),n);
   return V(.65f,.008f,.004f)*(.148f+.819f*sat(-r.y)+.09f*noise3(p*355))+V(3.18f,2.82f,2.74f)*powf(sat(dot(r,norm(V(-.65,1,.1)))),44.f);
  },42,30);
  const float profile[][2]={{.274,.018},{.286,.021},{.288,.022},{.29,.022},{.291,.018},{.3,.02},{.305,.025},{.31,.026},{.315,.025},{.321,.019},{.323,.023},{.326,.023},{.327,.02},{.335,.014},{.342,.012},{.415,.012},{.416,.015},{.42,.015},{.421,.011},{.426,.012},{.43,.015},{.432,.015},{.433,.012},{.516,.012},{.518,.009},{.522,.008},{.523,.0001}};
  for(int i=1;i<int(size(profile));i++)shaft(profile[i-1][0],profile[i][0],profile[i-1][1],profile[i][1]);
  tooth(.009f,.048f,.446f,.508f);
  tooth(.04f,.071f,.446f,.459f);
  tooth(.04f,.059f,.467f,.476f);
  tooth(.04f,.072f,.489f,.508f);
  tooth(.018f,.043f,.438f,.451f);
  tooth(.024f,.034f,.464f,.498f);
 }
};
