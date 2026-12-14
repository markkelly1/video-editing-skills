#pragma once
#include "film.hpp"
constexpr V silver{.91f,.842f,.702f},orange{1.14f,.095f,.012f},redspot{.91f,.024f,.008f};
const V sun=norm(V{-.291f,.893f,-.359f});
inline float caustic(V p,float t){
 float u=p.x*16.3f+.811f*sinf(22.1f*p.z+t*1.21f),v=p.z*19.4f+1.2f*sinf(17*p.x-t);
 float m=sinf(u+v*.37f)+.582f*sinf(v-u*.81f+t*.51f)+.412f*cosf(2.17f*v+.314f*u);
 return bump(m*5.88f);
}
struct Koi{
 Frame &b;float t;
 array<V,141> spine;array<V,141> lateral;
 Koi(Frame &b,float t):b(b),t(t){
  spine[0]={-.019f+.131f*t,-.137f+.015f*sinf(t*1.876f),-.068f+.257f*S(.01,4.81,t)};
  for(int i=0;i<=140;i++){
   float u=i/140.f;
   float yaw=.313f*cosf(.61f*t)+(.116f+.72f*u*u)*sinf(t*4.63f-u*7.15f);
   V d={cosf(yaw),.041f*cosf(u*3.1f-t*1.4f),sinf(yaw)};
   if(i)spine[i]=spine[i-1]-d*(.742f/140);
   lateral[i]=norm(cross(d,Y));
  }
 }
 V P(float u){float q=sat(u)*140;int i=min(139,int(q));return mix(spine[i],spine[i+1],q-i);}
 V L(float u){return lateral[int(140*sat(u)+.5f)];}
 float girth(float u){
  float h=S(-.007f,.179f,u)*(1-S(.267f,.809f,u));
  return .0166f+.061f*h+.011f*bump((u-.109f)*17.1f);
 }
 V pigment(float u,float v){
  float a=sinf(v),k=cosf(v);
  float grain=fb(u*15.3f+a*.17f,a*3.71f+k*.371f,4);
  float mask=0;
  for(auto q:{V(.143f,.05f,.09f),V(.34f,.42f,.069f),V(.391f,-.622f,.055f),V(.474f,-.046f,.07f),V(.624f,-.43f,.067f),V(.643f,.728f,.049f)}){
   mask=max(mask,1-sq((u-q.x)/q.z)-sq((a-q.y)/.781f));
  }
  V c=mix(silver,mix(orange,redspot,S(.266f,.55f,grain)),S(-.049f,.071f,mask+1.48f*(grain-.441f))*S(-.42f,.067f,k));
  float du=u*55.f,dv=v*5.72958f;
  float x=fr(du+.5f*floorf(dv)),y=fr(dv)-.5f;
  float rim=.79f-.91f*y*y;
  float scale=1+.099f*sinf(4.31f*x)*cosf(3.27f*y)-.239f*bump((x-rim)*16)+.21f*bump((x-rim+.092f)*14);
  return c*mix(1.f,scale,S(.168f,.266f,u))*(.91f+.19f*grain);
 }
 void fish(){
  b.mesh(399,201,[&](float a,float v){
   float u=.808f*a,theta=v*TAU;
   V n=Y*cosf(theta)+L(u)*sinf(theta);
   float r=girth(u);
   V p=P(u)+L(u)*(sinf(theta)*r)+Y*(r*cosf(theta)*1.24f);
   V normal=norm(n+cross(Y,L(u))*((girth(u+.005f)-girth(u-.005f))/.00816f));
   float direct=sat(dot(normal,sun));
   float glint=powf(sat(dot(normal,norm(sun+norm(b.eye-p)))),43.f);
   float shine=caustic(p,t);
   V c=pigment(u,theta)*(.176f+.682f*direct+.207f*shine);
   return b.pt(p,c+V(.058,.129,.145)*glint+V(.001,.004,.006));
  });
  auto membrane=[&](V a,V c,V d,V e,int n,float weight){
   b.mesh(n*4,28,[&](float u,float v){
    V p=bez(a,c,d,u),q=mix(a,e,u);
    V tip=mix(p,q,v);
    tip.y+=.008f*sinf(PI*v)*sinf(PI*u)+.0027f*sinf(u*TAU*n);
    float bright=1-.29f*bump((fr(u*n)-.5f)*7);
    return b.pt(tip,mix(silver,V(.593f,.213f,.068f),v*.79f)*weight*bright);
   });
  };
  V D=norm(P(1)-P(.77f));
  for(int side:{-1,1}){
   V base=P(.722f);
   V tip=P(1)+Y*(side*.104f)+D*.022f+L(1)*(.032f*sinf(t*4.8f));
   membrane(base,mix(base,tip,.67f)+Y*(side*.041f),tip,P(.933f),12,.56f);
   float u=.262f;
   V A=P(u)+L(u)*(.046f*side)-Y*.018f;
   V outer=A+L(u)*(.142f*side)+D*.053f+Y*(.027f*sinf(t*4.71f+side));
   membrane(A,A+L(u)*(.128f*side)-Y*.009f,outer,P(.396f)+L(.396f)*(.053f*side),17,.46f);
   membrane(P(.516f)-Y*.029f,P(.55f)+L(.55f)*(.135f*side),P(.626f)+L(.626f)*(.11f*side),P(.69f),11,.28f);
   V eye=P(.119f)+L(.119f)*(side*.066f)+Y*.017f;
   auto sphere=[&](V o,float r,V c){b.ball(o,X*r,Y*r,Z*r,[&](V p,V n){return c*(.446f+.617f*max(0.f,n.y));});};
   sphere(eye,.0135f,V(.98,.76,.236));
   sphere(eye+L(.12f)*(.0069f*side)+Y*.0034f,.0105f,V(.003,.005,.007));
   sphere(eye+L(.12f)*(.012f*side)+Y*.011f,.00284f,V(2));
   V a=P(.02f)+L(.02f)*(.019f*side);
   for(int j=1;j<=18;j++){
    float u=j/18.f;
    V p=P(.017f)+L(.021f)*(.053f*side)+X*.009f;
    V q=bez(P(.018f)+L(.018f)*(.0184f*side),p+X*.017f,p-X*.029f-Y*.027f,u);
    b.line(a,q,.0016f*(1-.548f*u),silver*.516f);a=q;
   }
  }
  b.mesh(95,4,[&](float s,float v){
   float u=.283f+s*.404f;
   V p=P(u)+Y*(1.19f*girth(u)+.043f*v*sinf(s*PI))+L(u)*(.011f*v);
   return b.pt(p,silver*(.39f+.253f*v+.129f*cosf(s*128)));
  });
 }
};
struct Garden{
 Frame &b; float t;
 void maple(V p,V dir,int order,RNG &g){
  V q=p+dir;
  b.tube(p,q,len(dir)*.056f,len(dir)*.037f,[&](V p,V n,float){return V(.034f,.022f,.012f)*(.5f+.38f*dot(n,sun));},7);
  if(order>0){
   for(int i=0;i<3;i++){
    V u=norm(dir+V(g(-1.15,1.15),g(-.67,.83),g(-1.03,1.03)))*len(dir)*g(.54,.851);
    maple(mix(p,q,g(.61,1)),u,order-1,g);
   }
  }else for(int k=0;k<49;k++){
   V c=q+V(g(-.26,.26),g(-.22,.22),g(-.217,.217));
   float scale=g(.062,.186f);
   V d=norm(V(g(-1,1),g(-1,1),g(-1,1)))*scale;
   V u=norm(cross(d,X))*(scale*.329f);
   V leaf=mix(V(3.47f,.218f,.022f),V(9.24f,4.836f,.311f),g())*g(.23,1.21);
   b.quad(c-d,c+u,c+d*.61f,c-u,leaf);
   b.tri(c+d*.18f-u*.6f,c+d,c+d*.36f+u*.767f,leaf*.81f);
  }
 }
 void shore(){
  RNG g{10086};
  maple({-1.52f,0,1.53f},{-.247f,1.243f,.369f},4,g);
  maple({1.73f,0,1.71f},{-.343f,1.127f,.379f},4,g);
  for(int side:{-1,1})for(int k=0;k<6;k++){
   float x=side*g(2.27f,5.97f);
   V p={x,0,g(2.11f,5.414f)};
   b.tube(p,p+Y*8,g(.084f,.191f),.061f,[&](V,V n,float){return V(.069f,.083f,.031f)*(.82f+.32f*n.y);},9);
  }
  // Reflect the branches across a bright blue opening.
  for(int i=0;i<56;i++){
   V p={g(-6.f,6.f),g(2.14f,5.51f),g(5.f,7.36f)};
   if(fabsf(p.x)<1.63f)continue;
   float R=g(.28f,.861f);
   b.ball(p,X*R,Y*R,Z*R,[&](V,V n){return V(.34,.826,.311)*(.31f+.41f*n.y);},13,9);
  }
 }
 void pad(V p,float R,float angle){
  b.mesh(97,14,[&](float x,float y){
   float a=.137f+x*(TAU-.271f);
   V dir=X*cosf(angle+a)+Z*sinf(angle+a);
   float length=R*(.888f+.097f*cosf(a)+.017f*sinf(17*a)+.007f*sinf(43*a));
   float wave=.014f*S(.63f,1,y)*(.61f+.39f*cosf(a*4+t));
   V q=p+dir*(y*length)+Y*(wave+.0021f*sinf(a*19)*y);
   V c=mix(V(.018,.078,.042),V(.137,.297,.057),y*.86f+.13f*cosf(13*a));
   float vein=bump(sinf(a*10.5f+.14f*sinf(11*y))*12);
   return b.pt(q,c*(.72f+.566f*vein+.084f*sinf(a*44)+.09f*sinf(a*141+23*y)));
  });
 }
 void surface(){
  for(int i=0;i<6;i++){
   float a=i*1.209f;
   pad({-.574f+.139f*cosf(a),.001f*i,.477f+.183f*sinf(a)},.128f+.046f*cosf(5.26f*i),a+.25f*t*.1f);
   pad({.47f+.118f*cosf(a),.002f*i,-.401f+.144f*sinf(a)},.139f+.037f*sinf(i*2.65f),a);
  }
  RNG dew{417};
  for(int h:{-1,1})for(int i=0;i<38;i++){
   float x=h*(.47f+dew(-.082f,.087f)),z=h>0?-.438f:.431f;
   V p={x,.013f,z+dew(-.032,.08)};
   float R=dew(.0014f,.0073f);
   b.ball(p,X*R,Y*R*.66f,Z*R,[&](V q,V n){
    float r=max(0.f,dot(n,norm(sun+norm(b.eye-q))));
    return V(.058f,.181f,.071f)+V(.94f,1.42f,1.71f)*powf(r,16.f);
   },7,5);
  }
  V p={.31f+.011f*sinf(.536f*t),.023f+.004f*cosf(t*4.92f),-.373f};
  for(int j=0;j<36;j++){
   float a=j*2.39996f;
   V D=X*cosf(a)+Z*sinf(a),A=cross(Y,D);
   float row=(j/12)*.5f;
   b.mesh(15,9,[&](float u,float v){
    float z=2*v-1;
    float height=.092f*(.37f+.49f*row)*u*u+.015f*z*z;
    V q=p+(D*(.037f+(1-row)*.057f)+Y*.006f)*u+A*(.024f*z*powf(sinf(PI*u),.72f))+Y*height;
    V c=mix(V(.711f,.064f,.079f),V(1.24f,.916f,.971f),u);
    return b.pt(q,c*(.66f+.36f*u+.16f*z));
   });
  }
  b.ball(p+Y*.036f,X*.023f,Y*.018f,Z*.023f,[&](V,V n){return V(1.246f,.583f,.024f)*(.85f+.55f*n.y);});
 }
};
