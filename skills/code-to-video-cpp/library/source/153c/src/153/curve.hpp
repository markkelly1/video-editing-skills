#pragma once
#include "lens.hpp"
enum Material{SKIN=1,ENAMEL,SHUT,ALCANTARA,GLASS,TYRE,WHEEL,CHROME,DISC,BRAKE,GRILLE,LAMP,LED,TAIL,CARBON,MIRROR,COVER,INDICATOR,VENT,NOSE};
V lacquer=col(0xb71312),black=col(0x14151a),honey=col(0xe78419),nickel=col(0x978b80),alum=col(0xafa69f),iron=col(0x383945),anthracite=col(0x272833),tread=col(0x171719),light=V(.721f,.87f,1.0f);
float peak(float x,float a,float r){return gauss((x-a)/r);}
template<size_t N> V spline(const V(&P)[N],float x){
 int i=int(floor(x));float u=x-i;
 auto q=[&](int j){j+=i;return j<0?P[0]*2-P[1] : j>=int(N)?P[N-1]*2-P[N-2]:P[j];};
 return (q(-1)*cube(1-u)+q(0)*(4.f-6.f*u*u+3*cube(u))+q(1)*(4.f-6.f*sq(1-u)+3*cube(1-u))+q(2)*cube(u))/6.f;
}
struct Car {
 Stage&S;
 void rod(V a,V b,V c,float width,int type){
  S.pipe(3,8,[&](float u){return Point{mix(a,b,u),c,width,type};});
 }
 void hoop(V center,V x,V y,V color,float width,int type,int count=56){
  S.pipe(count,8,[&](float u){return Point{center+x*cos(u*TAU)+y*sin(u*TAU),color,width,type};});
 }
 void wheel(float x,float d,float radius){
  V hub(x,radius-.004f,(x<0?.805f:.825f)*d);
  V k=d*Z;
  auto along=[&](float z){return hub+k*z;};
  auto cylindrical=[&](float y1,float y2,float r1,float r2,V c,int m){
   S.mesh(92,2,[&](float u,float v){
    V p=along(mix(y1,y2,v))+(X*cos(u*TAU)+Y*sin(u*TAU))*mix(r1,r2,v);
    return Point{p,c,V(u,v,0),m};
   });
  };
  auto bead=[&](float z,float r,float width,V c,int m){hoop(along(z),X*r,Y*r,c,width,m,91);};
  const V profile[]={{.112f,.733f,0},{.138f,.747f,0},{.147f,.807f,0},{.146f,.89f,0},{.133f,.975f,0},{.112f,1.f,0},{.067f,1.f,0},{-.067f,1.f,0},{-.117f,1.f,0},{-.141f,.96f,0},{-.143f,.774f,0},{-.106f,.738f,0}};
  S.mesh(113,44,[&](float u,float v){
   float a=u*TAU;V f=spline(profile,v*11);
   V p=along(f.x)+(X*cos(a)+Y*sin(a))*(radius*f.y);
   return Point{p,tread,V(f.x,f.y,u),TYRE};
  });
  for(int i=0;i<4;++i)bead(.1451f,(.813f+.024f*i)*radius,.00163f,anthracite,TYRE);
  float r=.778f*radius;
  cylindrical(-.111f,.133f,r,r,anthracite,WHEEL);
  cylindrical(.127f,.142f,r-.018f,r,iron,WHEEL);
  bead(.138f,r,.0059f,nickel,CHROME);
  bead(.131f,r-.016f,.0057f,nickel,CHROME);
  cylindrical(-.09f,.067f,r*.79f,r*.79f,iron,WHEEL);
  cylindrical(.067f,.074f,r*.79f,.063f,alum,DISC);
  for(int i=0;i<37;++i){
   float a=i*TAU/37;
   for(int j=0;j<3;j++){
    a+=.028f;
    V p=along(.073f)+(X*cos(a)+Y*sin(a))*(r*(.58f+j*.064f));
    S.oval(p,V(.005f,.005f,.002f),black,SHUT,{},7);
   }
  }
  V caliper=along(.087f)+V(.164f,.049f,0);
  S.oval(caliper,V(.046f,.111f,.027f),honey,BRAKE,Axes{}.turn(Z,-.39f),21);
  // Forked spokes, extruded with a rolled outer edge.
  for(int i=0;i<7;i++){
   float a=TAU*(i+.164f)/7.f;
   V X0(cos(a),sin(a),0),Y0(-sin(a),cos(a),0);
   for(float branch:{-1.f,1.f}){
    S.mesh(17,18,[&](float u,float v){
     V c=along(.098f+.034f*v+.008f*sin(v*PI))+X0*mix(.027f,r-.019f,v)+Y0*(.042f*branch*v*v+.012f*v);
     float A=u*TAU;
     V p=c+Y0*((.011f+.009f*sq(1-v))*spow(cos(A),.42f))+k*(.014f*spow(sin(A),.49f));
     return Point{p,nickel,V(v,cos(A),sin(A)),WHEEL};
    });
   }
  }
  cylindrical(.073f,.131f,.061f,.055f,iron,WHEEL);
  cylindrical(.131f,.133f,.054f,0.f,iron,WHEEL);
  bead(.133f,.054f,.0036f,nickel,CHROME);
  bead(.139f,.026f,.0038f,alum,CHROME);
  S.oval(along(.139f),V(.027f,.027f,.01f),anthracite,WHEEL,{},22);
  for(int i=0;i<5;i++){
   float a=i*TAU/5;
   V p=along(.137f)+(X*cos(a)+Y*sin(a))*.041f;
   S.oval(p,V(.009f,.009f,.005f),alum,CHROME,{},9);
  }
  // Dark wheel wells and the rolled lip of the body.
  float outer=radius+.036f;
  auto arch=[&](float u){
   float a=PI*ss(.122f,.878f,u);
   float height=radius-.004f+sin(a)*outer-.209f*(ss(.116f,0.f,u)+ss(.884f,1.f,u));
   float xx=x+outer*cos(a);
   return V(xx,height,d*(width(xx)-.014f-.033f*ss(.611f,.78f,height)));
  };
  S.mesh(79,5,[&](float u,float v){V p=arch(u)-k*(v*.118f);return Point{p,black,p,SHUT};});
  S.pipe(77,9,[&](float u){return Point{arch(u),black,.007f,SHUT};});
  S.mesh(83,5,[&](float u,float v){
   V q=arch(u);
   V p=mix(V(q.x,min(.712f,q.y),d*.736f),V(q.x,.129f,d*.736f),v);
   return Point{p,black,p,SHUT};
  });
  S.oval(hub-k*.108f,V(.349f,.313f,.011f),black,SHUT,{},47);
 }
 float width(float x)const{
  return .826f+.149f*peak(x,-1.323f,.846f)+.168f*peak(x,1.387f,.883f)
   -.116f*ss(-1.803f,-2.354f,x)+.031f*ss(1.6f,2.232f,x);
 }
 V skin(float x,float u,float d)const{
  float w=width(x),f=peak(x,-1.332f,.649f),r=peak(x,1.346f,.709f);
  float nose=ss(-1.337f,-2.346f,x),rear=ss(1.713f,2.231f,x);
  float h=.703f-.205f*nose-.038f*f+.042f*ss(-1.f,1.1f,x)+.032f*r;
  float archY=.696f+.161f*f+.132f*r-.194f*nose+.081f*rear;
  float flute=peak(x,.394f,.658f);
  float duct=peak(x,.837f,.298f);
  // Cubic transverse splines maintain continuous highlights through both shoulders.
  const V nodes[]={
   {0,h,0},{.211f,h-.006f,0},{.489f,h-.034f,0},{.639f,h-.024f,0},
   {.762f,archY-.007f,0},{.877f,archY+.003f,0},{.954f,archY-.032f,0},
   {.989f,archY-.098f,0},{1.f,.547f-.101f*nose+.023f*r,0},
   {.98f-.047f*flute-.139f*duct,.386f+.052f*ss(-.721f,.81f,x),0},
   {.942f-.071f*flute-.131f*duct,.232f+.167f*peak(x,.682f,.47f),0},
   {.986f,.166f+.028f*flute,0},{1.004f,.133f,0},{.773f,.119f,0},{.0f,.126f,0}};
  V p=spline(nodes,u);
  float curve=(.307f*nose-.157f*rear)*sq(p.x)*sq(p.x)-.128f*rear*ss(.567f,.131f,p.y);
  return V(x+curve,p.y,d*p.x*w);
 }
 // Closed nose loft. The mesh folds back along rounded intake boundaries.
 float intake(float z,float y)const{
  auto box=[](float u,float v,float w,float h,float r){
   float a=abs(u)-w+r,b=abs(v)-h+r;
   return min(max(a,b),0.f)+sqrt(sq(max(a,0.f))+sq(max(b,0.f)))-r;
  };
  float center=box(z,y-.246f,.467f-.421f*(y-.235f),.098f-.076f*z,.024f);
  float corner=box(z-.584f-.226f*(y-.281f),y-.281f-.27f*(z-.58f),.087f,.104f,.026f);
  return min(center,corner);
 }
 V nose(float u,float v,float d)const{
  V top=skin(-2.36f,6.75f*u,d),corner=skin(-2.36f,6.75f,d),side=skin(-2.36f,mix(11.99f,6.75f,v),d);
  V p=top;
  p.z+=sq(u)*(side.z-corner.z);
  p.y=side.y+(top.y-corner.y)*v;
  p.x=-2.36f+.307f*sq(sq(p.z/width(-2.36f)))-(.027f*sin(v*PI)+.065f*(1-v))*(1-cube(u));
  p.x+=.026f*ss(.019f,-.013f,intake(abs(p.z),p.y));
  return p;
 }
 void shell(){
  for(float d:{-1.f,1.f}){
   S.mesh(255,125,[&](float u,float v){
    V p=skin(mix(-2.36f,2.24f,u),14*v,d);
    return Point{p,lacquer,p,SKIN};
   });
   S.mesh(151,72,[&](float u,float v){
    V p=nose(u,v,d);
    return Point{p,lacquer,p,NOSE};
   });
   for(float x:{2.24f}){
    S.mesh(87,26,[&](float u,float v){
     V p=skin(x,13*u,d);
     p=mix(V(x-.14f,.126f,0),p,v);
     return Point{p,lacquer,p,ENAMEL};
    });
   }
  }
 }
};
