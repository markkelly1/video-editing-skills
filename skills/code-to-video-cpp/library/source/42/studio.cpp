#include "camera.hpp"
#include "craft.hpp"
#include "lights.hpp"
#include "dance.hpp"
#include "souk.hpp"
#include "highwire.hpp"
#include "cascade.hpp"
void Stage::run(int fi){
  frame=fi;verts.clear();faces.clear();
  if(id=='a')ballroom(*this);
  if(id=='b')sunset(*this);
  if(id=='c')crossing(*this);
  if(id=='d')blueRoom(*this);
  raster<true>();raster<false>();resolve();print();
  fwrite(bytes.data(),1,bytes.size(),stdout);
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
