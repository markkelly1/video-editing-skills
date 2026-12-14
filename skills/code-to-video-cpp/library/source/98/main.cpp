#include "bench.hpp"
#include "sonar.hpp"
#include "confocal.hpp"
#include "baggage.hpp"
#include "pulse.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
 for(int i=f;i<f+n;i++){
  switch(argv[1][0]){
   case 'a': sonar::take(i,w,h);break;
   case 'b': confocal::take(i,w,h);break;
   case 'c': luggage::take(i,w,h);break;
   case 'd': echo::take(i,w,h);break;
   default:return 3;
  }
 }
}
