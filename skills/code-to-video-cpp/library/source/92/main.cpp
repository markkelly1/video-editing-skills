#include "lens.hpp"
#include "quilt.hpp"
#include "baleen.hpp"
#include "shoal.hpp"
#include "coldfire.hpp"
int main(int argc,char **argv){
 if(argc<6) return 1;
 initNoise();
 for(int i=0;i<atoi(argv[5]);++i){
  int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4])+i;
  switch(argv[1][0]){
   case 'a':coldfire::take(w,h,f);break;
   case 'd':quilt::take(w,h,f);break;
   case 'c':baleen::take(w,h,f);break;
   case 'b':shoal::take(w,h,f);break;
   default:return 2;
  }
 }
}
