// Night Train • The Folded Alps. Camera coordinates match studio 48.
#include "studio.hpp"
#include "light.hpp"
#include "lens.hpp"
#include "fleece.hpp"
#include "fold.hpp"
#include "bench.hpp"
#include "binding.hpp"
#include "map.hpp"
#include "valley.hpp"
#include "town.hpp"
#include "engine.hpp"
#include "weather.hpp"
#include "direct.hpp"
void Stage::run(int fi){
 frame=fi;beat=frame/143.f;verts.clear();faces.clear();
 glows.clear(); for(auto& t:tile)t.clear();
 night::direct(*this);
 raster<true>();raster<false>();resolve();finish();print();
 if(fi%24==0)fprintf(stderr,"frame %d • %zu triangles\n",fi,faces.size());
}
int main(int argc,char** argv){
 if(argc!=5)return 2;
 Stage d('b',atoi(argv[1]),atoi(argv[2]));
 for(int i=0;i<atoi(argv[4]);i++)d.run(atoi(argv[3])+i);
 return 0;
}
