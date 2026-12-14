#include "bench.hpp"
#include "schlieren.hpp"
#include "strobe.hpp"
#include "tank.hpp"
#include "seam.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
 for(int i=f;i<f+n;i++){
  switch(argv[1][0]){
   case 'a': air::take(i,w,h);break;
   case 'b': strobe::take(i,w,h);break;
   case 'c': tank::take(i,w,h);break;
   case 'd': seam::take(i,w,h);break;
   default:return 3;
  }
 }
}
