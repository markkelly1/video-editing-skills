#include "mirror.h"
#include "pool.h"
#include "bellhop.h"
#include "parlor.h"
#include "tower.h"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),n=atoi(argv[5]);
 if(w<16||h<16||start<0||n<1)return 2;
 for(int i=start;i<start+n;++i){
  switch(argv[1][0]){
   case 'a':pool::render(w,h,i).output();break;
   case 'b':bellhop::render(w,h,i).output();break;
   case 'c':parlor::render(w,h,i).output();break;
   case 'd':tower::render(w,h,i).output();break;
   default:return 2;
  }
 }
}
