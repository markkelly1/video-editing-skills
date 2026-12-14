#include "lens.hpp"
#include "conch.hpp"
#include "dawn.hpp"
#include "silk.hpp"
#include "burrow.hpp"
int main(int argc,char **argv){
 if(argc<6) return 1;
 initNoise();
 for(int i=0;i<atoi(argv[5]);++i){
  int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4])+i;
  switch(argv[1][0]){
   case 'a':burrow::take(w,h,f);break;
   case 'd':conch::take(w,h,f);break;
   case 'c':dawn::take(w,h,f);break;
   case 'b':silk::take(w,h,f);break;
   default:return 2;
  }
 }
}
