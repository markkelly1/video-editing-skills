#include "studio.hpp"
#include "light.hpp"
#include "lens.hpp"
#include "fleece.hpp"
#include "clock.hpp"
#include "warbler.hpp"
#include "exposure.hpp"
void Stage::run(int fi){
 frame=fi;beat=frame/143.f;verts.clear();faces.clear();
 song::shot(*this);
 raster<true>();raster<false>();resolve();finish();print();
}
int main(int argc,char** argv){
 if(argc!=5)return 2;
 Stage d('a',atoi(argv[1]),atoi(argv[2]));
 for(int i=0;i<atoi(argv[4]);i++) d.run(atoi(argv[3])+i);
 return 0;
}
