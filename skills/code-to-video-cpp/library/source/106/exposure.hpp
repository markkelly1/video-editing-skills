#pragma once
// Finite shutter integration. For a rotating object the covered span is monotone
// in projected abscissa. Test every instant against the opaque stage before exposing film.
struct Exposure{
 Stage& d;
 vector<V> sum;
 vector<float> mass;
 vector<float> near;
 float lens;
 Exposure(Stage& d):d(d),sum(d.w*d.h),mass(d.w*d.h),near(d.w*d.h,1e4f),lens(d.cam.focal*.5f){}
 V project(V p) const{
   V q=d.cam.project(p);
   return v(.5f*(d.w-1)+lens*q.x/q.z,.5f*(d.h-1)-lens*q.y/q.z,q.z);
 }
 void add(int k,V c,float z,float w){
    if(d.depths[k].z+.003f<z)return;
    near[k]=min(near[k],z);
    sum[k]+=c*c*w;
    mass[k]+=w;
 }
 void develop(){
   for(int i=0;i<d.w*d.h;i++)if(mass[i]>.0001f){
      auto& q=d.depths[i];
      float coverage=sat(mass[i]);
      q.light=sqrt3(q.light*q.light*(1-coverage)+sum[i]*min(1.f,1/mass[i]));
      q.z=min(q.z,near[i]);
      float defocus=max(0.f,abs(q.z-d.focus)-d.keep);
      float blur=min(d.w*(29.f/1024.f),defocus/q.z*d.aperture);
      q.coc=mix(q.coc,blur,min(1.f,coverage*7.f));
   }
 }
};
