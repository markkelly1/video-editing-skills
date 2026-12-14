#include "studio.hpp"
#include "light.hpp"
#include "sneeze.hpp"
#include "pinch.hpp"
#include "proof.hpp"
#include "barber.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 if(id=='a')sneeze(*this);
 if(id=='b')pinch(*this);
 if(id=='c')proof(*this);
 if(id=='d')barber(*this);
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
