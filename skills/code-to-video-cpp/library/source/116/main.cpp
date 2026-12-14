#include "loom.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
#include "light.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 if(id=='a')aScene(*this);
 if(id=='b')bScene(*this);
 if(id=='c')cScene(*this);
 if(id=='d')dScene(*this);
 raster<true>();raster<false>();resolve();
 if(id=='a')aFinish(*this);
 if(id=='b')bFinish(*this);
 if(id=='c')cFinish(*this);
 if(id=='d')dFinish(*this);
 print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
