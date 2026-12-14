#include "camera.hpp"
#include "craft.hpp"
#include "lights.hpp"
#include "dog.hpp"
#include "nave.hpp"
#include "chain.hpp"
#include "terrazzo.hpp"
void Stage::run(int fi){
  frame=fi;verts.clear();faces.clear();
  if(id=='a')bracken(*this);
  if(id=='b')fallOfTruss(*this);
  if(id=='c')veinQuarry(*this);
  if(id=='d')streetRun(*this);
  raster<true>();raster<false>();resolve();print();
  fwrite(bytes.data(),1,bytes.size(),stdout);
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
