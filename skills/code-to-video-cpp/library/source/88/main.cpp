#include "lens.hpp"
#include "brine.hpp"
#include "halite.hpp"
#include "alder.hpp"
#include "spring.hpp"
int main(int argc,char **argv){
 if(argc<6) return 1;
 initNoise();
 for(int i=0;i<atoi(argv[5]);++i){
  int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4])+i;
  switch(argv[1][0]){
   case 'a':alder::take(w,h,f);break;
   case 'd':brine::take(w,h,f);break;
   case 'c':halite::take(w,h,f);break;
   case 'b':spring::take(w,h,f);break;
   default:return 2;
  }
 }
}
