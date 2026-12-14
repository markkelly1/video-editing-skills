#include "studio.hpp"
#include <memory>
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
// A short shutter widens towards the turn. Re-evaluate the pole, joints,
// camera and depth buffer at every exposure before the diffusion pass.
static void releaseShutter(Stage& scene,int i){
  float width=.289f*pulse(62,78,118,128,i);
  if(width<.012f){scene.run(i);return;}
  int n=i>=101&&i<=106?9:i>=93&&i<=114?5:3;
  vector<V> sum(scene.image.size());
  for(int k=0;k<n;k++){
    scene.frame=i+width*((k+.5f)/n-.5f);
    scene.t=scene.frame/143.f;
    scene.verts.clear();scene.faces.clear();scene.setup();
    scene.raster<true>();scene.raster<false>();scene.resolve();scene.composite();
    for(size_t j=0;j<sum.size();j++)sum[j]+=scene.image[j]*scene.image[j];
  }
  for(size_t j=0;j<sum.size();j++)scene.image[j]=sqrt3(sum[j]/n);
  scene.frame=i;
  scene.print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]);char id=*argv[1];std::unique_ptr<Stage>d;
 switch(id){
 case 'a':d=std::make_unique<FilmA>(id,w,h);break;
 case 'b':d=std::make_unique<FilmB>(id,w,h);break;
 case 'c':d=std::make_unique<FilmC>(id,w,h);break;
 case 'd':d=std::make_unique<FilmD>(id,w,h);break;
 default:return 3;
 }
 for(int i=0;i<atoi(argv[5]);++i){
    int frame=atoi(argv[4])+i;
    if(id=='d')releaseShutter(*d,frame);
    else d->run(frame);
 }
}
