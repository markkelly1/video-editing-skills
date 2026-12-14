#pragma once
#include "lens.hpp"
// Depth-aware disk gather. Keep the lens at the same physical diameter as
// focus travels so the background opens up in closer framings.
inline void aperture(Film& film,const Lens& l,float focus,float diameter,float maxRadius=12){
 int w=film.w,h=film.h,s=film.ss;
 film.add(l);
 vector<V> src=film.im;
 static const auto disk=[](){
  std::array<std::pair<float,float>,29> v;
  for(int i=0;i<int(v.size());i++){
   float a=i*2.3999632f,r=sqrtf((i+.5f)/v.size());
   v[i]={r*cosf(a),r*sinf(a)};
  }
  return v;
 }();
 float base=l.cam.f*diameter/(2*s),threshold=.9f/base;
 for(int y=0;y<h;++y)for(int x=0;x<w;x++){
  int k=y*w+x;
  float z=l(x*s+s/2,y*s+s/2).z;
  float iz=1/z,dist=fabsf(1/focus-iz);
  if(dist<=threshold)continue;
  float r=min(maxRadius,dist*base),sum=1;
  V c=src[k];
  for(auto tap:disk){
   int u=std::clamp(x+int(roundf(r*tap.first)),0,w-1),v=std::clamp(y+int(roundf(r*tap.second)),0,h-1);
   float d=1/l(u*s+s/2,v*s+s/2).z;
   if(d>iz+.32f*dist)continue;
   c+=src[v*w+u];sum++;
  }
  film.im[k]=c/sum;
 }
}
