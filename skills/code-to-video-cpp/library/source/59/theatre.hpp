#pragma once
#include "player.hpp"
#include <functional>
// Real units in mm. The colour at a mesh vertex denotes lit stock at middle exposure.
inline float fBm2(float x,float y,int key=0){
 int i=floorf(x),j=floorf(y);float a=smooth(x-i),b=smooth(y-j);
 return mix(mix(randpm(i,j,key),randpm(i+1,j,key),a),mix(randpm(i,j+1,key),randpm(i+1,j+1,key),a),b);
}
inline float spow(float x,float p){return copysignf(powf(abs(x),p),x);}
inline float hill(float x){return sq(sq(sat(x)));}
inline float shiny(float x){return hill(hill(x));}
inline float gleam(float x){return hill(shiny(x));}
inline V grey(float x){return white*x;}
inline V bone(V a,V b,V hint,float len1,float len2){
 V f=unit(b-a),v=unit(hint-f*dot(hint,f)); float length=len(b-a),dx=(sq(len1)+sq(length)-sq(len2))/(2*max(length,.01f));
 return a+f*dx+v*sqrt(pos(sq(len1)-sq(dx)));
}
inline V bez(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline Frame axis(V p,V y,V x=X){
 y=unit(y);V z=unit(cross(x,y));return {p,cross(y,z),y,z};
}
struct Film:Stage{
 using Stage::Stage;
 void quad(V a,V b,V c,V d,V col,Material m=MATTE){
  grid(1,1,m,col,len(b-a),len(d-a),[&](float u,float v){return mix(mix(a,b,u),mix(d,c,u),v);});
 }
 void box(V p,V size,V c,Material mat=MATTE){
  for(int i=0;i<3;i++){
   V x=(i==0?X:i==1?Y:Z)*size*.5f,y=(i==0?Y:i==1?Z:X)*size*.5f,z=(i==0?Z:i==1?X:Y)*size*.5f;
   for(int j:{-1,1}){V q=p+z*j;quad(q-x-y,q+x-y,q+x+y,q-x+y,c,mat);}
  }
 }
 template<typename A,typename R> void thread(A a,R r,V c,Material m=METAL,int n=14,int b=7){tube(n,b,m,c,a,r);}
 void lathe(V p,std::initializer_list<V> knots,V c,Material m,int n=32,float fluting=0,int reps=12,float square=1){
  grid(n,knots.size()-1,m,[&](float u,float v){
   V k=knots.begin()[int(v*(knots.size()-1)+.5f)];float a=tau*u;
   float x=sn(a),z=cs(a);if(square!=1){x=spow(x,square);z=spow(z,square);}
   return Point(p+V(x*k.x,k.y,z*(k.z?k.z:k.x))+V(x,0,z)*(fluting*cs(reps*a)),c,300*u,k.y);
  },true);
 }
 void pipe(V a,V b,float r1,float r2,V c,Material m=MATTE,int sides=10){
  V d=b-a;V e=unit(cross(abs(d.z)>abs(d.x)?X:Z,d)),f=cross(unit(d),e);
  grid(sides,1,m,c,tau*r1,len(d),[&](float u,float v){return a+d*v+(e*sn(tau*u)+f*cs(tau*u))*mix(r1,r2,v);},true);
 }
 // Planar angular jitter per sample and a full-resolution light map.
 float pcf(V p,float bias=3,float radius=1.f)const{
  if(!LS)return 1;
  V a=light.screen(p);float x=a.x-.5f,y=a.y-.5f;
  if(x<radius+1||y<radius+1||x>=LS-2-radius||y>=LS-2-radius)return 1;
  float m=1/(sq(a.z)*bias);
  auto read=[&](int i){return sat((a.z-shadow[i])*m+1.6f);};
  auto tap=[&](float x,float y){
    int i=int(x)+int(y)*LS;x-=int(x);y-=int(y);
    return mix(mix(read(i),read(i+1),x),mix(read(i+LS),read(i+LS+1),x),y);
  };
  float f=radius*.44f;
  return .25f*(tap(x+radius,y-f)+tap(x+f,y+radius)+tap(x-radius,y+f)+tap(x-f,y-radius));
 }
 V ray(float x,float y)const{return -cam.f.z+cam.f.x*((x-cam.w2)/cam.lens)+cam.f.y*((cam.h2-y)/cam.lens);}
 // Shade once per distinct covered surface of a pixel, preserving subpixel overlaps.
 template<typename Shader> void expose(Shader fn){
  if(LS)raster<true>();raster<false>();color.resize(w*h);z.resize(w*h);
  auto sample=[&](Hit a,int x,int y){return a.t<0?def:fn(surface(a),x,y);};
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int x=i*ss,y=j*ss,l=j*w+i,k=y*W+x;
   Hit a=hits[k];
   if(ss==1){color[l]=sample(a,x,y);z[l]=a.depth;continue;}
   Hit b=hits[k+1],c=hits[k+W],d=hits[k+W+1];z[l]=max(max(a.depth,b.depth),max(c.depth,d.depth));
   if(a.t==b.t&&a.t==c.t&&a.t==d.t){
    color[l]=sample({.5f*(a.depth+d.depth),.5f*(a.u+d.u),.5f*(a.v+d.v),a.t},x,y);
   }else color[l]=(sample(a,x,y)+sample(b,x+1,y)+sample(c,x,y+1)+sample(d,x+1,y+1))*.25f;
  }
 }
 // View-space occlusion uses finite, near-local occluders and preserves silhouettes.
 void contact(float mm,float strength){
  V taps[12];for(int k=0;k<12;k++){float a=2.4f*k; taps[k]=V(cs(a),sn(a))*(.12f+.88f*k/11);}
  for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++)if(z[i]){
   float q=1/z[i],radius=min(56.f,mm*z[i]*cam.lens/ss),ao=0;
   for(auto d:taps){
    int j=clamp(y+int(d.y*radius),0,h-1)*w+clamp(x+int(d.x*radius),0,w-1);
    float f=(q-1/max(.0000001f,z[j]))/mm;
    ao+=S(.065f,.45f,f)*S(2.2f,1.f,f);
   }
   color[i]*=1-ao*(strength/12);
  }
 }
 // Gather through a disk aperture, in signed projected defocus. The foreground can bleed
 // outwards but distant light cannot overrun an in-focus boundary.
 template<typename Focus> void lens(Focus radius,int nt=18,float maxR=24){
  vector<V> src=color;vector<float> coc(src.size());V disk[100];
  for(int i=0;i<nt;i++){
   float a=i*2.399963f;disk[i]=V(cs(a),sn(a))*sqrt((i+.48f)/nt);
  }
  for(int y=0,l=0;y<h;y++)for(int x=0;x<w;x++,l++)coc[l]=clamp(radius(x,y,z[l])*(w/1024.f),-maxR,maxR);
  for(int y=0,l=0;y<h;y++)for(int x=0;x<w;x++,l++){
   float r=abs(coc[l]);if(r<.6f)continue;
   V sum=src[l];float k=1;
   for(int j=0;j<nt;j++){
    float a=clamp(x+disk[j].x*r,0.f,w-1.01f),b=clamp(y+disk[j].y*r,0.f,h-1.01f);int i=int(b)*w+int(a);a-=int(a);b-=int(b);
    float q=.02f+.98f*S(-.4f,.83f,(abs(coc[i])+.25f)/r);
    if(z[i]>z[l]*1.06f)q*=.06f+.94f*S(.22f,1.f,abs(coc[i])/r);
    k+=q;sum+=mix(mix(src[i],src[i+1],a),mix(src[i+w],src[i+w+1],a),b)*q;
   }
   color[l]=sum/k;
  }
 }
 void flare(float amount,int r,float knee=177){
  vector<V> source(w*h);for(int i=0;i<w*h;i++)source[i]=color[i]*S(knee-36,knee+86,luma(color[i]));
  source=blur(source,max(1,r*w/1024),2);
  for(int i=0;i<w*h;i++)color[i]+=source[i]*amount;
 }
};
