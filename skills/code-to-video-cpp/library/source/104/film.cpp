#include "tools.hpp"
#include "lighting.hpp"
#include "resolve.hpp"
#include "workshop.hpp"
#if __has_include("tower.hpp")
#include "tower.hpp"
#endif
#if __has_include("roller.hpp")
#include "roller.hpp"
#endif
#if __has_include("court.hpp")
#include "court.hpp"
#endif
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();later=0;
 if(id=='a')workshop(*this);
#if __has_include("tower.hpp")
 if(id=='b')tower(*this);
#endif
#if __has_include("roller.hpp")
 if(id=='c')roller(*this);
#endif
#if __has_include("court.hpp")
 if(id=='d')court(*this);
#endif
 if(later) raster<false>(later);
 else {raster<true>();raster<false>();}
 resolve();if(id=='b')shutter(*this);print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
