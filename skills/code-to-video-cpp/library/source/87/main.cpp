#include "base.hpp"
#include "blackwater.hpp"
#include "duet.hpp"
#include "tide.hpp"
#include "night.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),i=atoi(argv[4]),n=atoi(argv[5]);
 initNoise();
 std::unique_ptr<Study> film;
 switch(argv[1][0]){
  case 'a':film=std::make_unique<Blackwater>(w,h);break;
  case 'b':film=std::make_unique<Duet>(w,h);break;
  case 'c':film=std::make_unique<Tide>(w,h);break;
  case 'd':film=std::make_unique<Night>(w,h);break;
  default:return 1;
 }
 for(int f=i;f<i+n;f++)film->draw(f);
}
