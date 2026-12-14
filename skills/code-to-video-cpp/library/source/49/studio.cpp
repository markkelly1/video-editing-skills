#include "studio.hpp"
#include "ray.hpp"
#include "booth.hpp"
#include "light.hpp"
#include "lens.hpp"
#include "cabinet.hpp"
#include "fair.hpp"
#include "gallery.hpp"
V Stage::mirror(int m,V p,V n,V incident,float z){
 if(id=='d')return booth::path(*this,p,incident);
 return cabinet::trace(*this,m,p,n,incident);
}
void Stage::run(int fi){
 frame=fi;beat=frame/143.f;verts.clear();faces.clear();
 if(id=='a')cabinet::exhibit(*this);
 if(id=='b')fair::display(*this);
 if(id=='c')gallery::shoot(*this);
 if(id=='d')booth::perform(*this);
 raster<true>();raster<false>();resolve();finish();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
