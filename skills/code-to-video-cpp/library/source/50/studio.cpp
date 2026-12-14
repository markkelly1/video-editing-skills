#include "studio.hpp"
#include "nib.hpp"
#include "wedding.hpp"
#include "kitchen.hpp"
#include "balcony.hpp"
#include "painter.hpp"
#include "light.hpp"
#include "lens.hpp"
void Stage::run(int fi){
 frame=fi;beat=frame/143.f;verts.clear();faces.clear();
 if(id=='a')wedding::perform(*this);
 if(id=='b')kitchen::perform(*this);
 if(id=='c')balcony::perform(*this);
 if(id=='d')painter::perform(*this);
 raster<true>();raster<false>();resolve();finish();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++) d.run(atoi(argv[4])+i);
 return 0;
}
