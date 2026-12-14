#include "mirror.h"
#include "glacier.h"
#include "piazza.h"
#include "cravat.h"
#include "spring.h"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),n=atoi(argv[5]);
 if(w<16||h<16||start<0||n<1)return 2;
 for(int i=start;i<start+n;++i){
  switch(argv[1][0]){
   case 'a':glacier::render(w,h,i).output();break;
   case 'b':piazza::render(w,h,i).output();break;
   case 'c':cravat::render(w,h,i).output();break;
   case 'd':bath::render(w,h,i).output();break;
   default:return 2;
  }
 }
}
