#include "theatre.hpp"
#include "lens.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
void Stage::run(int f){
 frame=f;verts.clear();faces.clear();
 switch(id){case 'a':A::shoot(*this);break;case 'b':B::shoot(*this);break;case 'c':C::shoot(*this);break;case 'd':D::shoot(*this);break;}
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage s(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int k=0;k<atoi(argv[5]);k++)s.run(atoi(argv[4])+k);
 return 0;
}
