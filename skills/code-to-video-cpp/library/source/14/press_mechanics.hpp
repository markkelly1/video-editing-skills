// Compound rigid bodies on a compositor's stone. xy is the plane of the chase.
// Rotation, momentum, applied impulse and angular velocities use SI conventions.
#pragma once
#include "light.hpp"
namespace press{
struct Q {
 float x=0,y=0;
 Q operator+(Q b) const{return {x+b.x,y+b.y};}
 Q operator-(Q b) const{return {x-b.x,y-b.y};}
 Q operator-() const{return {-x,-y};}
 Q operator*(float k)const{return {x*k,y*k};}
 Q& operator+=(Q b){return *this=*this+b;}
 Q& operator-=(Q b){return *this=*this-b;}
};
inline Q rot(Q p){return {-p.y,p.x};}
inline Q turn(Q p,float a){float c=cosf(a),s=sinf(a);return {p.x*c-p.y*s,p.x*s+p.y*c};}
inline float dot(Q a,Q b){return a.x*b.x+a.y*b.y;}
inline float det(Q a,Q b){return a.x*b.y-a.y*b.x;}
inline float length(Q a){return sqrtf(dot(a,a));}
struct Bar{Q p;float w,h,angle;};
struct Glyph{
 char ch;float w,h,thick;vector<Bar> bars;
 Glyph(char letter,float height,float width,float depth):ch(letter),w(width),h(height),thick(depth){
  auto add=[&](float x,float y,float a,float b){bars.push_back({{x*width,y*height},a*width*.5f,b*height*.5f,0});};
  auto slant=[&](float x,float y,float X,float Y,float rad){
   Q d={(X-x)*width,(Y-y)*height};
   bars.push_back({{.5f*(x+X)*width,.5f*(y+Y)*height},rad*width*.5f,length(d)*.5f,-atan2f(d.x,d.y)});
  };
  auto foot=[&](float x){add(x,.042f,.29f,.084f);};
  if(ch=='I'){add(0,.5f,.58f,.89f);add(0,.047f,1,.094f);add(0,.953f,1,.094f);}
  if(ch=='T'){add(0,.435f,.253f,.87f);add(0,.917f,1,.166f);add(0,.05f,.63f,.10f);for(int s:{-1,1})add(.445f*s,.82f,.11f,.20f);}
  if(ch=='E'||ch=='F'||ch=='L'){
   add(-.287f,.5f,.26f,.89f);
   for(int side:{-1,1}){
    bool shortarm=(side==1&&ch=='L')||(side==-1&&ch=='F');
    add(shortarm?-.26f:0,.5f+side*.439f,shortarm?.48f:1,.122f);
    if(!shortarm)add(.435f,.5f+side*.334f,.13f,.153f);
   }
   if(ch!='L'){add(.04f,.52f,.60f,.122f);add(.29f,.52f,.102f,.293f);}
  }
  if(ch=='H'||ch=='N'){
   for(int s:{-1,1}){add(.325f*s,.5f,.194f,.9f);foot(.349f*s);add(.349f*s,.958f,.29f,.084f);}
   if(ch=='H')add(0,.53f,.573f,.137f);
   else slant(-.321f,.917f,.32f,.083f,.173f);
  }
  if(ch=='A'){
   slant(-.39f,.058f,-.01f,.941f,.133f);slant(.362f,.046f,-.006f,.933f,.226f);
   add(.004f,.956f,.169f,.088f);add(0,.381f,.51f,.103f);foot(-.345f);foot(.345f);
  }
  if(ch=='X'){slant(-.367f,.066f,.386f,.94f,.143f);slant(.359f,.072f,-.341f,.943f,.237f);for(int s:{-1,1}){foot(.34f*s);add(.339f*s,.956f,.318f,.088f);}}
  if(ch=='Z'){add(0,.937f,1,.126f);add(0,.063f,1,.126f);slant(-.351f,.101f,.356f,.899f,.21f);}
  if(ch=='Y'){
   slant(-.377f,.94f,0,.43f,.22f);slant(.375f,.94f,0,.43f,.146f);add(0,.23f,.224f,.46f);
   add(0,.045f,.53f,.09f);for(int s:{-1,1})add(.34f*s,.955f,.313f,.09f);
  }
  if(ch=='U'){
   add(0,.077f,.50f,.154f);
   for(int k:{-1,1}){
    add(.331f*k,.608f,.203f,.68f);
    add(.331f*k,.952f,.326f,.096f);
    slant(.33f*k,.32f,.175f*k,.076f,.194f);
   }
  }
  if(ch=='B')add(0,.5f,1,1);
 }
};
struct Body{
 Glyph glyph;
 Q p,offset,v{};
 float a=0,omega=0,im=0,ii=0,r=0,z=0;
 int mat=1;
 Body(Glyph g,float x,float base,float m):glyph(std::move(g)),p{x,base}{
  im=m>0?1/m:0;mat=1;
  if(glyph.ch=='O'){r=glyph.h*.5f;offset={0,r};ii=im/(.79f*r*r);}
  else {
   float total=0,inertia=0;
   for(auto b:glyph.bars){float a=b.w*b.h;offset+=b.p*a;total+=a;}
   offset=offset*(1/max(1e-7f,total));
   for(auto b:glyph.bars){float a=b.w*b.h;Q d=b.p-offset;inertia+=a*(dot(d,d)+(sq(b.w)+sq(b.h))/3);}
   ii=im*total/max(1.e-7f,inertia);
  }
  p+=offset;
 }
 Q at(Q q)const{return p+turn(q-offset,a);}
 Q vel(Q q)const{return v+rot(q-p)*omega;}
 void impulse(Q pt,Q j){v+=j*im;omega+=ii*det(pt-p,j);}
 float bound()const{return max(glyph.w,glyph.h);}
};
struct Rect{
 Q p,x,y;
 float w,h;
 Rect(const Body&b,const Bar& r):p(b.at(r.p)),x{cosf(b.a+r.angle),sinf(b.a+r.angle)},y(rot(x)),w(r.w),h(r.h){}
 float width(Q n)const{return fabsf(dot(n,x))*w+fabsf(dot(n,y))*h;}
 void corners(Q *q)const{
  q[0]=p+x*w+y*h;q[1]=p-x*w+y*h;q[2]=p-x*w-y*h;q[3]=p+x*w-y*h;
 }
 bool inside(Q q)const{Q d=q-p;return fabsf(dot(d,x))<w+.0004f&&fabsf(dot(d,y))<h+.0004f;}
};
struct Manifold{
 Body *a,*b;Q p,n;
 float depth,bias,kn,kt,hit=0,slide=0;
 float K(Q t){return a->im+b->im+a->ii*sq(det(p-a->p,t))+b->ii*sq(det(p-b->p,t));}
 Manifold(Body &a,Body &b,Q p,Q n,float penetration):a(&a),b(&b),p(p),n(n),depth(penetration){
  kn=1/K(n);kt=1/K(rot(n));
  float velocity=dot(b.vel(p)-a.vel(p),n);
  bias=.16f*240*max(0.f,depth-.00065f);
  if(velocity<-1.7f)bias+=-.14f*velocity;
 }
 void solve(){
  Q t=rot(n);
  Q relative=b->vel(p)-a->vel(p);
  float dh=max(-hit,kn*(bias-dot(relative,n)));hit+=dh;
  float bound=((!a->im||!b->im)?.87f:.29f)*hit;
  float ds=std::clamp(slide-kt*dot(relative,t),-bound,bound)-slide;slide+=ds;
  Q j=n*dh+t*ds;a->impulse(p,-j);b->impulse(p,j);
 }
};
inline void collide(vector<Manifold>& m,Body& a,Body& b){
 if(a.r>0&&b.r>0)return;
 if(b.r>0){collide(m,b,a);return;}
 for(const Bar& bb:b.glyph.bars){
  Rect B(b,bb);
  if(a.r>0){
   Q d=a.p-B.p;
   Q u=B.p+B.x*std::clamp(dot(d,B.x),-B.w,B.w)+B.y*std::clamp(dot(d,B.y),-B.h,B.h);
   float r=length(u-a.p);
   if(r<a.r&&r>1e-6f)m.emplace_back(a,b,u,(u-a.p)*(1/r),a.r-r);
   continue;
  }
  for(const Bar& aa:a.glyph.bars){
   Rect A(a,aa);
   float pen=1e5f;Q normal{};
   for(Q n:{A.x,A.y,B.x,B.y}){
    float sep=dot(B.p-A.p,n),depth=A.width(n)+B.width(n)-fabsf(sep);
    if(depth<pen){pen=depth;normal=n*sign(sep);}
   }
   if(pen<0)continue;
   Q q[4]; int count=0;
   A.corners(q);for(auto p:q)if(B.inside(p)){m.emplace_back(a,b,p,normal,pen);count++;}
   B.corners(q);for(auto p:q)if(A.inside(p)){m.emplace_back(a,b,p,normal,pen);count++;}
   if(!count)m.emplace_back(a,b,(A.p+B.p)*.5f,normal,pen);
  }
 }
}
struct World{
 vector<Body> bodies;
 World(){
  bodies.emplace_back(Glyph('B',1,70,6),0,-1,0);
  bodies.emplace_back(Glyph('O',3.44f,3.44f,.77f),-13.f,0,13.5f);
  bodies.back().v={5.15f,0};bodies.back().omega=-5.15f/(3.44f/2);bodies.back().mat=3;
  const char seq[]="IIIII";
  for(int j=0;j<5;j++){
   float h=2.31f+j*.185f,w=(seq[j]=='I')?.93f:1.64f;
   bodies.emplace_back(Glyph(seq[j],h,w,.78f),j*1.84f,0,1.2f+.25f*j);
   bodies.back().mat=j%2==0?1:2;
   bodies.emplace_back(Glyph("AEIUY"[j],.85f,.82f,.46f),j*1.84f,h,.34f);
   bodies.back().mat=4;
  }
 }
 void advance(){
  constexpr float dt=1.f/240;
  for(auto& b:bodies)if(b.im>0)b.v.y-=9.81f*dt;
  vector<Manifold> m;
  for(size_t i=0;i<bodies.size();i++)for(size_t j=i+1;j<bodies.size();j++){
   Body&a=bodies[i];Body&b=bodies[j];
   Q d=a.p-b.p;if(dot(d,d)>sq(a.bound()+b.bound()))continue;
   collide(m,a,b);
  }
  for(int j=0;j<12;j++)for(auto&c:m)c.solve();
  for(auto& b:bodies){b.p+=b.v*dt;b.a+=b.omega*dt;}
 }
};
inline World sample(float f){
 static auto cache=[](){
  World w;vector<World> data;
  for(int j=0;j<=1690;j++){data.push_back(w);w.advance();}
  return data;
 }();
 int i=std::clamp(int(std::round(f*10)),0,1690);return cache[i];
}
}
