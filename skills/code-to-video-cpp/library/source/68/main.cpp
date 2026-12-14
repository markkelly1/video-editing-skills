#include "kit.hpp"
#include "crinkle.hpp"
#include "snap.hpp"
#include "bout.hpp"
#include "sugar.hpp"
V Stage::material(int m,V p,V n,V e,V col,V uv,int x,int y,float z){
 if(dot(n,e)<0)n=-n;
 if(id=='a')return Crinkle::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='b')return Snap::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='c')return Bout::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='d')return Sugar::surface(*this,m,p,n,e,col,uv,x,y,z);
 return {};
}
V Stage::background(float x,float y){return mix(zenith,horizon,s(.01f,.79f,y/rh));}
void Stage::run(int fi){
 frame=fi; verts.clear(); faces.clear();
 if(id=='a')Crinkle::set(*this);
 if(id=='b')Snap::set(*this);
 if(id=='c')Bout::set(*this);
 if(id=='d')Sugar::set(*this);
 raster<true>(); raster<false>(); resolve(); print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
