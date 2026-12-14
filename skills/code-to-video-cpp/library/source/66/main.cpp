#include "kit.hpp"
#include "freight.hpp"
#include "lido.hpp"
#include "supper.hpp"
#include "maison.hpp"
V Stage::material(int m,V p,V n,V e,V col,V uv,int x,int y,float z){
 if(dot(n,e)<0)n=-n;
 if(id=='a')return Freight::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='b')return Lido::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='c')return Supper::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='d')return Maison::surface(*this,m,p,n,e,col,uv,x,y,z);
 return {};
}
V Stage::background(float x,float y){return mix(zenith,horizon,s(.01f,.79f,y/rh));}
void Stage::run(int fi){
 frame=fi; verts.clear(); faces.clear();
 if(id=='a')Freight::set(*this);
 if(id=='b')Lido::set(*this);
 if(id=='c')Supper::set(*this);
 if(id=='d')Maison::set(*this);
 raster<true>(); raster<false>(); resolve(); print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
