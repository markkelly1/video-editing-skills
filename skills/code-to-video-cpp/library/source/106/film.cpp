#include "tools.hpp"
#include "lighting.hpp"
#include "resolve.hpp"
#include "chladni.hpp"
#if __has_include("stringing.hpp")
#include "stringing.hpp"
#endif
#if __has_include("crown.hpp")
#include "crown.hpp"
#endif
#if __has_include("shaft.hpp")
#include "shaft.hpp"
#endif
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();later=0;
 if(id=='a')chladni(*this);
#if __has_include("stringing.hpp")
 if(id=='b')stringing(*this);
#endif
#if __has_include("crown.hpp")
 if(id=='c')crown(*this);
#endif
#if __has_include("shaft.hpp")
 if(id=='d')shaft(*this);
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
