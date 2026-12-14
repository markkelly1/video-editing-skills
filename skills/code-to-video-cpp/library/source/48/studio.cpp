#include "studio.hpp"
#include "light.hpp"
#include "lens.hpp"
#include "fleece.hpp"
#include "solo.hpp"
#include "fold.hpp"
#include "bounce.hpp"
#include "shoal.hpp"
void Stage::run(int fi){
 frame=fi;beat=frame/143.f;verts.clear();faces.clear();
 if(id=='a')solo(*this);
 if(id=='b')farm::barn(*this);
 if(id=='c')orchard::bounce(*this);
 if(id=='d')shoal::expose(*this);
 raster<true>();raster<false>();resolve();finish();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
