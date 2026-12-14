#include "camera.hpp"
#include "craft.hpp"
#include "lights.hpp"
#include "knead.hpp"
#include "circus.hpp"
#include "bandstand.hpp"
#include "dispatcher.hpp"
void Stage::run(int fi){
 int f=(id=='c'&&control)?fi:fi-fi%2;
 if(bytes.empty()||frame!=f){
  frame=f;verts.clear();faces.clear();
  if(id=='a')knead(*this);
  if(id=='b')circusScene(*this);
  if(id=='c')concert(*this);
  if(id=='d')reply(*this);
  raster<true>();raster<false>();resolve();print();
 }
 fwrite(bytes.data(),1,bytes.size(),stdout);
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
