#include "base.hpp"
#include "grove.hpp"
#include "silver.hpp"
#include "well.hpp"
#include "cinder.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),i=atoi(argv[4]),n=atoi(argv[5]);
 initNoise();
 std::unique_ptr<Study> film;
 switch(argv[1][0]){
  case 'a':film=std::make_unique<Grove>(w,h);break;
  case 'b':film=std::make_unique<Silver>(w,h);break;
  case 'c':film=std::make_unique<Well>(w,h);break;
  case 'd':film=std::make_unique<Cinder>(w,h);break;
  default:return 1;
 }
 for(int f=i;f<i+n;f++)film->draw(f);
}
