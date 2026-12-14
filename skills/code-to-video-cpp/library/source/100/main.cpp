#include "bench.hpp"
#include "catchment.hpp"
#include "access.hpp"
#include "sunlight.hpp"
#include "fault.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
 for(int i=f;i<f+n;i++){
  switch(argv[1][0]){
   case 'a': catchment::take(i,w,h);break;
   case 'b': access::take(i,w,h);break;
   case 'c': sunhours::take(i,w,h);break;
   case 'd': fault::take(i,w,h);break;
   default:return 3;
  }
 }
}
