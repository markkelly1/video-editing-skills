#include "studio.h"
#include "express.h"
#include "harbour.h"
#include "crystal.h"
#include "salt.h"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 const int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),n=atoi(argv[5]);
 if(w<16||h<16||start<0||n<1)return 2;
 for(int i=start;i<start+n;i++){
   float t=i/143.f;
   switch(argv[1][0]){
    case 'a':Express::render(w,h,t,i).output();break;
    case 'b':Harbour::render(w,h,t,i).output();break;
    case 'c':Crystal::render(w,h,t,i).output();break;
    case 'd':Salt::render(w,h,t,i).output();break;
    default:return 2;
   }
 }
}
