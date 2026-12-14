#pragma once
#include "bench.hpp"
namespace kindling {
struct Beat{
 float t,down,drag,lift,spark,burn,gust,out,heat,ash;
 V head;
 Basis axes;
 Beat(float t):t(t){
  down=step(.016f,.144f,t);drag=step(.146f,.346f,t);lift=step(.298f,.518f,t);
  spark=step(.194f,.248f,t)*(1-step(.33f,.48f,t));
  burn=step(.224f,.363f,t);
  gust=step(.718f,.828f,t);out=step(.777f,.864f,t);
  heat=(.79f+.056f*sinf(t*67)+.04f*sinf(t*119)+.62f*expf(-sq((t-.368f)/.101f)))*burn*(1-out);
  ash=step(.343f,.803f,t);
  head=V(-.971f+1.56f*drag+.227f*lift-.102f*gust,.079f-.143f*drag+.11f*lift,.531f-.312f*down+.823f*lift+.032f*step(.56f,.83f,t));
  float angle=.484f-.222f*down-.581f*lift+.093f*gust;
  axes=Basis().spin(.117f-.197f*drag-.061f*lift).ry(angle).rx(.239f+.168f*drag-.208f*lift);
 }
};
enum {phosphor=1,birch,sand,cardboard,lacquer,print,base,spent,stick,grain,soot,ashgrey,cold,sparks=32};
struct Prop:Shop{
 void slab(int m,V o,V d){
  V x=X*d.x,y=Y*d.y,z=Z*d.z;
  quad(o+x-y+z,o+x+y+z,o-x+y+z,o-x-y+z,m);
  for(float i:{-1.f,1.f}){
   V p=o+x*i;quad(p-y-z,p+y-z,p+y+z,p-y+z,m);
   p=o+y*i;quad(p-x-z,p+x-z,p+x+z,p-x+z,m);
  }
 }
 void box(){
  V o(-.515f,0,0);
  slab(cardboard,o-Z*.378f,V(2.316f,.586f,.361f));
  slab(lacquer,o-Z*.396f-Y*.589f,V(2.316f,.005f,.269f));
  for(int i:{-1,1})slab(print,o-Z*(.396f+i*.203f)-Y*.596f,V(2.316f,.005f,.008f));
  for(int j=0;j<35;j++){
   V p=o+V(-2.22f+j*.132f,-.604f,-.398f);
   quad(p-X*.045f,p+Z*.106f,p+X*.045f,p-Z*.106f,print);
  }
  for(int i:{-1,1})wire(cardboard,.023f,2,10,[&](float t){return o+X*(4.551f*(t-.5f))+Y*(.567f*i)-Z*.029f;},Z);
  grid(sand,274,68,[&](float u,float v){
   float x=(u-.5f)*4.501f,y=(v-.5f)*1.036f;
   float z=.008f*noise(x*68,y*68)-.004f;
   return Vertex{o+V(x,y,z),Z};
  });
  // Sharp grit along the rim plus small pieces released by the strike.
  for(int i=0;i<5670;i++){
   U id=i*7919+69941;
   float x=(rn(id+2)-.5f)*3.773f,y=(rn(id+3)-.5f)*1.026f;
   V p=o+V(x,y,.003f);
   float r=.0024f+.007f*sq(rn(id));
   V a=p+dir(rn(id+5)*tau)*r,b=p+dir(rn(id+5)*tau+2.f)*r,c=p+dir(rn(id+5)*tau+4.f)*r,top=p+Z*(r*(.46f+rn(id+12)));
   for(auto q:{pair(a,b),pair(b,c),pair(c,a)})tri(q.first,q.second,top,unit(cross(q.second-q.first,top-q.first)),grain);
  }
  slab(base,V(0,0,-.929f),V(8,7,.179f));
  for(int i=0;i<16;i++){
   V a=V(-3.84f+.51f*i+rn(i)*.15f,1.856f+rn(i+21)*1.335f,-.514f);
   Basis b=Basis().spin(-1.487f+.674f*(rn(i+9)-.5f)).rx(.17f*rn(i+25));
   ball(i==8||i==6?spent:cold,a,V(.319f,.193f,.205f),b,18,13);
   for(int k=0;k<4;k++){
    auto corners=[&](int j){return b.y*(.124f*cosf(pi*j/2+pi/4))+b.z*(.124f*sinf(pi*j/2+pi/4));};
    V start=a-b.x*3.51f;
    quad(start+corners(k),start+corners(k+1),a+corners(k+1),a+corners(k),stick);
   }
  }
 }
 void match(Beat const& beat){
  auto world=[&](V p){return beat.head+beat.axes.to(p);};
  // Chamfered square splint, split into four continuous grain surfaces.
  auto outline=[&](float a,float u){
   float c=cosf(a),s=sinf(a),r=.107f-.019f*beat.ash*step(.724f,.291f,u);
   return V(u,r*c,r*s)*V(1,powf(power(c,s),-.125f),powf(power(c,s),-.125f));
  };
  grid(birch,64,115,[&](float j,float i){
   float u=.064f+i*3.62f,a=j*tau;
   V p=outline(a,u);p.z+=.012f*sq(i)*sinf(2*i+beat.t*3);
   V n=unit(V(0,powf(abs(p.y/.11f),7)*copysignf(1,p.y),powf(abs(p.z/.11f),7)*copysignf(1,p.z)));
   float w=noise(p.y*341+p.z*369,u*9);
   return Vertex{world(p+n*(.003f*(w-.50f))),beat.axes.to(n)};
  });
  // Irregular granular head with a distinct shoulder at the wood.
  auto cap=[&](float a,float t){
   float s=sinf(t),c=cosf(t),x=.303f*s;
   float h=.211f*c*(1+.193f*s)+.016f*step(.021f,.252f,x);
   V p=V(x,h*cosf(a),h*sinf(a));
   float charred=step(.166f,.699f,beat.t);
   float bump=(.036f+.023f*charred)*(n3(p*20)-.5f)+.013f*(n3(p*82)-.5f)+.011f*(n3(p*145)-.5f);
   V n=unit(V(s*.689f,c*cosf(a),c*sinf(a)));
   return p+n*(bump-.018f*charred);
  };
  grid(phosphor,224,141,[&](float j,float i){
   float a=j*tau,t=pi*(i-.5f)*.999f;V p=cap(a,t);
   V d=cap(a+.033f,t)-cap(a-.033f,t),e=cap(a,t+.019f)-cap(a,t-.019f);
   V N=unit(cross(d,e));if(dot(N,p)<0)N=-N;
   return Vertex{world(p),beat.axes.to(N)};
  });
 }
 static float power(float x,float y){return sq(sq(sq(x)))+sq(sq(sq(y)));}
 void spray(Beat const& now){
  for(int i=0;i<163;i++){
   U id=137713u*i+525;
   float born=.203f+.144f*sq(rn(id));float a=(now.t-born)*5.1f;
   if(a<=0||a>1.f)continue;
   Beat then(born);
   V start=then.head+V(-.067f,(rn(id+3)-.5f)*.18f,-.192f);
   V velocity=V(-.535f-2.88f*rn(id+5),1.55f*(rn(id+7)-.5f),.54f+2.17f*rn(id+11));
   if(i%11==2)velocity.x=.80f*rn(id+1);
   auto trace=[&](float t){return start+velocity*(t*(1-.188f*t))-Z*(2.458f*t*t);};
   V p=trace(a);if(p.z<0)continue;
   float length=.012f+.042f*rn(id+73),r=.0016f+.0038f*sq(rn(id+77));
   if(i%7==1||i%8==1)ball(soot,p,V(r*1.75f,r,r*.42f),Basis().spin(a*11).ry(a*31),6,4);
   else wire(sparks+i,r*(1-.73f*a),4,6,[&](float u){return trace(max(.001f,a-u*length));},Y);
  }
 }
};
} // namespace
