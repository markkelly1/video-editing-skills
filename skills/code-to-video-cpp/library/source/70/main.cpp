#include "kit.hpp"
#include "cadence.hpp"
#include "knot.hpp"
#include "gutter.hpp"
#include "interrogative.hpp"
V Stage::material(int m,V p,V n,V e,V col,V uv,int x,int y,float z){
 if(dot(n,e)<0)n=-n;
 if(id=='a')return Cadence::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='b')return Knot::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='c')return Gutter::surface(*this,m,p,n,e,col,uv,x,y,z);
 if(id=='d')return Question::surface(*this,m,p,n,e,col,uv,x,y,z);
 return {};
}
V Stage::background(float x,float y){if(id=='d')return Question::background(*this,x,y);return mix(zenith,horizon,s(.01f,.79f,y/rh));}
void Stage::run(int fi){
 frame=fi; verts.clear(); faces.clear();
 if(id=='a')Cadence::set(*this);
 if(id=='b')Knot::set(*this);
 if(id=='c')Gutter::set(*this);
 if(id=='d')Question::set(*this);
 raster<true>(); raster<false>(); resolve(); print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d(argv[1][0],atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
