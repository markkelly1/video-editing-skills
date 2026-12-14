#include "loom.hpp"
#include "flight.hpp"
#include "hill.hpp"
#include "weather.hpp"
#include "light.hpp"
#include "wake.hpp"
#include "wash.hpp"

void Stage::run(int fi){
 frame=fi; verts.clear(); faces.clear();
 wind::block(*this);
 wind::mountains(*this);
 wind::ledge(*this);
 wind::rowan(*this);
 wind::sail(*this);
 wind::petals(*this);
 raster<true>(); raster<false>(); resolve();
 wind::afterimage(*this);
 aFinish(*this);
 print();
}
int main(int argc,char** argv){
 if(argc!=5) return 2;
 Stage d('a',atoi(argv[1]),atoi(argv[2]));
 for(int i=0;i<atoi(argv[4]);i++) d.run(atoi(argv[3])+i);
}
