// A courtship on the last light of the lake.
#include "lake.hpp"
#include "barb.hpp"
V shine(V a,V b,float l){return V(expf(-norm2(a-b)*l));}
V pigment(Stage& S,int k,V p,V n,V eye,Film a){
 V R=reflect(-eye,n);
 V dye=a.c;
 float sun=sat(dot(n,sol)+.19f);
 float front=.51f+.53f*dot(key,n);
 float f=sq(sat(1-dot(n,eye)));
 if(a.tag==EYE){
  float radius=sqrt(sat(1-sq(dot(n,unit(a.c)))));
  float goldRing=ss(.78f,.69f,radius)*ss(.47f,.53f,radius);
  V c=mix(col(0x130d1d),mix(col(0x71272a),col(0xf8ad44),ss(.17f,-.68f,n.y)),goldRing);
  c=mix(c,col(0x492532),ss(.79f,.89f,radius));
  c+=V(.072f,.14f,.239f)*ss(.11f,.78f,R.y);
  c+=V(3.61f,3.41f,2.92f)*shine(R,unit(V(-.59f,.67f,1)),33.f);
  c+=V(.89f,1.27f,1.41f)*shine(R,unit(V(.39f,.54f,1)),89.f);
  c+=V(1.9f,.87f,.31f)*shine(R,sol,44.f);
  return c;
 }
 if(a.tag==SPLIT)return dye*.39f;
 if(a.tag==EDGE)return dye;
 float occlusion=1-.76f*S.occlusion(k,n,.349f);
 float v=S.shade(p,.017f,2.26f);
 V fill=V(.123f,.147f,.282f)+V(1.01f,.783f,.717f)*front;
 V c=dye*fill;
 V warm=V(1.31f,.52f,.179f);
 c+=warm*(dye+.096f)*(sun+f*.47f)*v;
 if(a.tag==MANDIBLE){
  c+=V(.97f,.66f,.31f)*shine(R,key,21)*.32f;
  c+=V(1.74f,.91f,.42f)*shine(R,sol,13)*v;
  c+=V(.19f,.12f,.08f)*f;
  return c*occlusion;
 }
 if(a.tag==WING||a.tag==NAPE||a.tag==AURORA){
  float x=a.s.x,y=a.s.y,s=a.s.z;
  float j=y-abs(x)*.21f;
  float floss=.046f*sin(j*219+7*s)+.057f*noise(109*j+32*s,x*3);
  float satin=.17f+.26f*sq(dot(n,unit(key+eye)));
  c*=.82f+.21f*y+floss;
  c+=dye*V(.24f,.67f,.86f)*satin*ss(-.09f,.08f,x);
  c+=dye*.27f*gauss(x/.064f);
  c+=V(.68f,.36f,.16f)*(.21f*v*ss(.68f,.94f,abs(x))+.054f*ss(.74f,1,y));
  if(a.tag==WING)c*=.71f+.42f*ss(.15f,.92f,y);
  if(a.tag==AURORA)c+=warm*(.16f+.37f*sat(-dot(n,sol)))*ss(.17f,.94f,y)*v;
 }
 if(a.tag==FACE||a.tag==SHELL){
  c*=.94f+.089f*noise3(a.s*V(98,164,74));
  c+=warm*(.47f*f*v);
 }
 return c*occlusion;
}
void frame(int f,int w,int h){
 float t=f/24.f;
 Pair P(t);
 Stage S(w,h,2);
 S.aim(V(-.41f+.63f*t/6,.28f,10.3f),V(.0f,.231f+.096f*ss(.83f,3.77f,t),.0f),8.08f-.183f*ss(3.1f,5.88f,t));
 S.light(sol,V(0,-.39f,0),8.7f,1504);
 P.build(S);
 Frame lakeLight=lake(S,t);
 S.resolve([&](int k,V p,V n,V e,Film a){return pigment(S,k,p,n,e,a);},[&](V ray){
  float d=dot(ray,S.eye.n);
  return lakeLight.sample((S.w*.5f+S.eye.f*dot(S.eye.u,ray)/d)/2.f,(S.h*.5f-S.eye.f*dot(S.eye.v,ray)/d)/2.f);
 });
 if(!control){P.dark.fibres(S);P.pearl.fibres(S);}
 motes(S,t);
 S.print(10.08f,14.f,3.6f,.067f,.008f,.86f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)frame(f+i,w,h);
}
