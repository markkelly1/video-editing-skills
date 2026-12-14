#include "tools.hpp"
#include "lighting.hpp"
#include "resolve.hpp"
#include "crush.hpp"
#if __has_include("arch.hpp")
#include "arch.hpp"
#endif
#if __has_include("jelly.hpp")
#include "jelly.hpp"
#endif
#if __has_include("split.hpp")
#include "split.hpp"
#endif
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();later=0;
 if(id=='a')crush(*this);
#if __has_include("arch.hpp")
 if(id=='b')arch(*this);
#endif
#if __has_include("jelly.hpp")
 if(id=='c')jelly(*this);
#endif
#if __has_include("split.hpp")
 if(id=='d')split(*this);
#endif
 if(later) raster<false>(later);
 else {raster<true>();raster<false>();}
 resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
