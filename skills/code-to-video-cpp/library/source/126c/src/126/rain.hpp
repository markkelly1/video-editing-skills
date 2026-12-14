#pragma once
#include "city.hpp"

// A moving stream of falling water with perspective length and individual scene occlusion.
struct Shower{
 Frame &cam; Buffer &out;
 void streak(V p,V end,V c,float radius){
  V q=cam.project(p)*.5f,u=cam.project(end)*.5f;
  int count=int(max(fabsf(q.x-u.x),fabsf(q.y-u.y)))+1;
  if(q.x<-30||q.y<-60||q.x>out.w+35||q.y>out.h+5)return;
  for(int i=0;i<count;i++){
   float f=(i+.5f)/count;
   V x=mix(q,u,f);int a=floorf(x.x),b=floorf(x.y);
   if(a<0||a>=out.w-1||b<0||b>=out.h-1)continue;
   if(cam.depth[(2*b)*cam.w+2*a]<p.z-.018f)continue;
   float gain=.29f+.71f*(1-sq(2*f-1));
   float dx=fr(x.x),dy=fr(x.y);
   V l=c*(gain*radius);
   out(a,b)+=l*((1-dx)*(1-dy));out(a+1,b)+=l*(dx*(1-dy));
   out(a,b+1)+=l*((1-dx)*dy);out(a+1,b+1)+=l*(dx*dy);
  }
 }
 void run(Car &car){
  RNG rand{6149};
  for(int k=0;k<10083;k++){
   float depth=rand(1.71f,35.7f),x=rand(-.67f,.67f)*depth;
   float t=car.t,v=rand(4.2f,10.41f),wind=rand(-1.6f,-.32f);
   float y=fr(rand()-t*v/11)*11;
   x+=wind*(.24f-y/v);
   if(fabsf(x)>6.91f)continue;
   V p={x,y,depth};
   V hue=blue*.081f;
   for(auto lamp:car.lamps){
    V d=lamp.p-p;float dist=dot(d,d);if(dist>29)continue;
    hue+=lamp.c*(.139f/(dist+.51f));
   }
   V h=p-car.head;float along=dot(h,car.forward);
   if(along>0&&along<11){
    float dist=dot(h,h)-along*along;
    hue+=amber*(1.3f*expf(-dist/(.055f+along*along*.076f))/(1+.38f*along));
   }
   float size=rand(.18,.87)*out.w/1024.f;
   streak(p,p+V(wind,-v,.31f)*min(.019f,y/v),hue,size);
  }
  // The rail throws a fine fan of water against the fender on the outer wheels.
  for(int j:{-1,1})for(int side:{-1,1})for(int i=0;i<135;i++){
   float dt=fr(rand()+car.t*5.4f)*.184f;
   float rise=rand(.24f,2.39f),v=rand(1.48,5.88);
   Axis w=track(car.s+j*3.05f+8*dt);
   V p=w.p(side*(.711f+rand(.51f,4.25f)*dt),dt*(rise-4.9f*dt)+.016f,-v*dt);
   if(p.y<=0)continue;
   streak(p,p+w.d({side*2.19f,rise-9.8f*dt,-v})*.006f,mix(blue,amber,rand()),rand(.022f,.24f));
  }
 }
};
inline void rainRipple(float x,float z,float t,float &dx,float &dy){
 // A drop falls from a wire onto the near puddle. Three damped waves share the collision.
 if(z>1.79f&&z<3.92f){
  for(int side:{-1,1}){
   const float tx=x-side*(side>0?.704f:.621f),tz=z-(side>0?2.494f:2.895f);
   float dist=sqrtf(tx*tx+tz*tz+.00001f);
   if(dist>.42f)continue;
   float u=fr(t*.717f+.39f*side);
   float d=dist-u*(.71f-.36f*u);
   if(d>.051f||d<-.157f)continue;
   float a=S(.0f,.056f,u)*(1-S(.17f,.72f,u));
   float slope=.018f*sin(101.f*d)*bump((d+.045f)*20)*a/dist;
   dx+=tx*slope;dy+=tz*slope;
  }
 }
 // Project a small rain basin on the street. Each impact has a leading ridge and a fading trough.
 for(int k=0;k<2;k++){
  float scale=k?3.33f:2.12f;
  float fx=x*scale+2.37f*k,fz=z*scale+.74f*k;
  int cellX=floorf(fx),cellZ=floorf(fz);
  float u=fr(fx)-.5f+.311f*(h2(cellX,cellZ+118)-.5f);
  float v=fr(fz)-.5f+.311f*(h2(cellX+162,cellZ)-.5f);
  float phase=fr(.917f*t+h2(cellX-712,cellZ+381));
  if(phase>.82f)continue;
  float l=sqrtf(u*u+v*v+.0000001f);
  float f=l-.47f*phase;
  if(f>.086f||f<-.132f)continue;
  float o=f*97.f;
  float v0=.013f*(1-S(.13,.82,phase))*S(0,.04,phase)*bump((f+.021f)*16)*sinf(o)/l;
  dx+=v0*u;dy+=v0*v;
 }
}
