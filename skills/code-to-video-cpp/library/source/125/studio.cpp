#include "studio.hpp"
#include "light.hpp"
#include "field.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();direct();
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 auto draw=[&]<class T>(){T d(argv[1][0],atoi(argv[2]),atoi(argv[3]));for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);};
 switch(*argv[1]){
  case 'a':draw.operator()<FilmA>();break;
  case 'b':draw.operator()<FilmB>();break;
  case 'c':draw.operator()<FilmC>();break;
  case 'd':draw.operator()<FilmD>();break;
  default:return 2;
 }
 return 0;
}
