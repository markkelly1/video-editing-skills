#include "stage.hpp"
#include "light.hpp"
#include "sceneA.hpp"
#include "sceneB.hpp"
#include "sceneC.hpp"
#include "sceneD.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 if(id=='a')sceneA(*this);
 if(id=='b')sceneB(*this);
 if(id=='c')sceneC(*this);
 if(id=='d')sceneD(*this);
 raster<true>();if(id=='d')Fiddlers::mirror(*this);raster<false>();resolve();if(id=='b')Pharos::scatter(*this);print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
