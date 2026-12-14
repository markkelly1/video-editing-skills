#include "optics.hpp"
#include "velvet.hpp"
#include "lido.hpp"
#include "ridge.hpp"
#include "cello.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 64;
 int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),n=atoi(argv[5]);
 for(int i=a;i<a+n;++i){Lens s(w,h,2,i,argv[1][0]);switch(s.look){
  case 'a': velvet(s);break;
  case 'd': lidoShot(s);break;
  case 'c': ridgeShot(s);break;
  case 'b': celloShot(s);break;
  default:return 64;
 }s.emit();}
}
