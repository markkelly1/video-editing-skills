#pragma once
#include "forms.hpp"
// Reflect the whole camera in the floor before adding its geometry. Surface slopes then perturb the result.
struct Mirror:Atelier{
 Frame duplicate{1,1};bool inMirror=false;
 template<class SceneT> void silver(SceneT& scene,int w,int h,float floor=0.f,int detail=2){
   Camera v=cam;v.b.p.y=2*floor-v.b.p.y;v.b.x.y*=-1;v.b.y.y*=-1;v.b.z.y*=-1;
   Sun s=sun;s.resolution=0;
   inMirror=true;duplicate=develop(scene,v,s,w/detail,h/detail,1,scene);inMirror=false;
 }
 V image(const Pixel&a,const Raster&r,float dx=0,float dy=0)const{
    return duplicate.bilerp((a.x+.5f)*duplicate.w/r.w+dx-.5f,(a.y+.5f)*duplicate.h/r.h+dy-.5f);
 }
};
