#pragma once
#include "stage.hpp"
#include <functional>
const V ink=rgb(0x181321),cream=rgb(0xffe9ba),brass=rgb(0xdaa34b),chalk=rgb(0xfff4e5),peach=rgb(0xf1956b),sea=rgb(0x327b83);
inline V xy(float a){return {cs(a),sn(a),0};}
inline V xz(float a){return {cs(a),0,sn(a)};}
inline V refl(V i,V n){return i-2*n*dot(i,n);}
inline float value(float x,float y) {
 int i=floorf(x),j=floorf(y);x=smooth(x-i);y=smooth(y-j);
 return mix(mix(randpm(i,j),randpm(i+1,j),x),mix(randpm(i,j+1),randpm(i+1,j+1),x),y);
}
inline float wave(float x,float y){return .56f*value(x,y)+.28f*value(x*2.18f,y*2.13f)+.16f*value(x*5.2f,y*5.3f);}
inline float dot2(V v){return dot(v,v);}
inline float pow4(float v){return sq(sq(v));}
inline float spec(float d,float k=12){return expf((d-1)*k);}
inline float feather(float d,float w=1){return S(w,-w,d);}
inline float teeth(float d){return abs(frac(d+.5f)-.5f);}
inline float star(float x,float y,int k=5){return sqrt(x*x+y*y)*(1.44f-.56f*cs(k*(atan2f(y,x)-1.571f)));}
inline V turn(Frame f,V q){return f.dir(q);}
inline V bend(V a,V b,float upper,float lower,V pole){
 V d=b-a;float l=len(d); d=unit(d);
 float x=clamp(.5f*(l+(sq(upper)-sq(lower))/max(.01f,l)),.01f,upper);
 return a+d*x+unit(pole-d*dot(d,pole))*sqrt(pos(sq(upper)-x*x));
}
inline Frame lookY(V a,V b,V face=Z){
 V y=unit(b-a); if(abs(dot(y,face))>.998f)face=Y;
 V x=unit(cross(y,face));return {a,x,y,cross(x,y)};
}
inline Frame lookZ(V a,V b,V up=Y){
 V z=unit(b-a); if(abs(dot(z,up))>.998f)up=X;
 V x=unit(cross(up,z));return {a,x,cross(z,x),z};
}
struct Knot{float t,x,z,dx=0,dz=0;};
inline Knot curve(const vector<Knot>& ks,float t){
 int k=0,n=(int)ks.size();
 while(k<n-2 && t>ks[k+1].t)k++;
 Knot a=ks[max(0,k-1)],b=ks[k],c=ks[k+1],d=ks[min(k+2,n-1)];
 float v=lin(b.t,c.t,t);
 V p=spline(V(a.x,a.z,a.dx),V(b.x,b.z,b.dx),V(c.x,c.z,c.dx),V(d.x,d.z,d.dx),v);
 return {t,p.x,p.y,p.z,spline(a.dz,b.dz,c.dz,d.dz,v)};
}
struct Studio:Stage {
 float frame;
 Studio(int w,int h,int ss,int f,char take):Stage(w,h,ss,f/143.f,take),frame(f){}
 void eye(V from,V to,float focal,V up=Y){cam=View(W,H,from,to,focal,up);}
 void box(V p,V size,V c,Material m=MATTE,Frame f={}){
  V a=f.x*(size.x*.5f),b=f.y*(size.y*.5f),d=f.z*(size.z*.5f);
  for(float k:{-1.f,1.f}){
   for(int i=0;i<3;i++){
    V u=i==0?a:i==1?b:d,v=i==0?b:i==1?d:a,w=i==0?d:i==1?a:b;
    grid(1,1,m,c,2*len(u),2*len(v),[&](float x,float y){return p+u*(2*x-1)+v*(2*y-1)+w*k;});
   }
  }
 }
 void plank(V a,V b,float width,float depth,V c,Material m=MATTE,V front=Z){
  box((a+b)*.5f,{width,len(b-a),depth},c,m,lookY(a,b,front));
 }
 void cylinder(V a,V b,float r,float s,V c,Material m=MATTE,int n=24,bool ends=true){
  Frame f=lookZ(a,b);float l=len(a-b);
  grid(n,1,m,c,tau*(r+s)*.5f,l,[&](float u,float v){return f.dir(xy(tau*u))*mix(r,s,v)+mix(a,b,v);},true);
  if(ends)for(int i:{0,1})grid(n,1,m,c,1,1,[&](float u,float v){
   return (i?b:a)+f.dir(xy(tau*u))*(i?s:r)*max(v,.00001f);},true);
 }
 void ring(V p,V normal,float rad,float width,V c,Material m=GOLD,int n=32,int sides=8,float lo=0,float hi=tau,V up=Y){
  Frame f=lookZ(p,p+normal,up);
  grid(n,sides,m,c,rad*(hi-lo),tau*width,[&](float u,float v){
   return f(xy(mix(lo,hi,u))*(rad+width*sn(tau*v))+Z*(width*cs(tau*v)));
  },hi-lo>6.283f,true);
 }
 void profile(Frame f,float a,float b,vector<Knot> knots,V c,Material m, int n=24,int steps=18){
  float h=b-a;
  grid(n,steps,m,c,tau*knots[knots.size()/2].x,h,[&](float u,float v){
   auto k=curve(knots,v);return f(cs(tau*u)*k.x+k.dx,a+h*v,sn(tau*u)*k.z+k.dz);
  },true);
 }
 void limb(V a,V b,float r,V c,Material m,bool bottom=false,int n=14){
  profile(lookY(a,b),0,len(a-b),bottom ?
   vector<Knot>{{0,r*.76f,r*.82f},{.18f,r*.92f,r*1.02f},{.36f,r,r*1.07f,0,-.09f*r},{.65f,.64f*r,.7f*r},{.92f,.46f*r,.52f*r},{1,.49f*r,.52f*r}} :
   vector<Knot>{{0,r*.74f,r*.75f},{.18f,r,r*1.02f},{.45f,r*.98f,r*1.05f},{.75f,r*.8f,r*.81f},{1,.68f*r,.72f*r}},c,m,n,13);
 }
 template<typename R>void sweep(V a,V b,V e,V d,R radius,V c,Material m=MATTE,int n=20,int sides=9){
  tube(n,sides,m,c,[&](float v){return cubic(a,b,e,d,v);},radius);
 }
 float ao(int x,int y,float range=8)const{
  int i=x+W*y;float dep=hits[i].depth;
  int k=clamp(int(cam.lens*range*dep),3,34);
  if(min({x,y,W-1-x,H-1-y})<k)return 0;
  int l=max(1,k/3),r=k*3/4;
  auto q=[&](int j,float a){
   float z=hits[i+j].depth;
   float h=cam.lens*(z-dep)/(max(.00001f,z)*a);
   return sat((h-.58f)*.92f)*sat(1.3f-h*.14f);
  };
  return .125f*(q(l,l)+q(-l,l)+q(l*W,l)+q(-l*W,l)+q(r+l*W,r)+q(-r-l*W,r)+q(-l+r*W,r)+q(l-r*W,r));
 }
 void finish(float bloom=.24f,float vignette=.22f,float grain=1.5f,float focus=0,float aperture=0,V tint=white){
  vector<V> soft;
  if(aperture>0){
   auto ref=color;
   for(int i=0;i<w*h;i++){
    float radius=clamp(abs(focus*z[i]-1.f)*aperture*w/1024.f,0.f,16.f);
    if(radius<.7f)continue;
    int x=i%w,y=i/w;
    V acc=ref[i];float count=1;
    for(int j=1;j<=20;j++){
     V a=xy(2.39996f*j)*(radius*sqrt(j*.05f));
     int k=clamp(int(x+a.x+.5f),0,w-1)+clamp(int(y+a.y+.5f),0,h-1)*w;
     if(z[i]*1.01f<z[k] && abs(focus*z[k]-1)<.025f)continue;
     acc+=ref[k];count++;
    }
    color[i]=mix(ref[i],acc/count,S(.7f,1.6f,radius));
   }
  }
  if(bloom){
   soft=color;for(auto& c:soft)c*=clamp((luma(c)-145.f)/150.f,0.f,2.f);
   auto near=blur(soft,max(1,w/205),2);
   auto far=blur(near,max(2,w/54),2);
   for(int i=0;i<w*h;i++)color[i]+=(near[i]*.54f+far[i]*.65f)*bloom;
  }
  auto shoulder=[](float x){float y=pos(x-215);return min(215.f,x)+y*40/(40+y);};
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=x+y*w;
   V c=color[i]*tint*(1-vignette*(sq((x+.5f)/w-.5f)*3.2f+sq((y+.5f)/h-.5f)*1.6f));
   color[i]=V(shoulder(c.x),shoulder(c.y),shoulder(c.z))+white*(grain*randpm(x,y));
  }
 }
};
