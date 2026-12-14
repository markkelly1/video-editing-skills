#include "optics.hpp"
#include "slip.hpp"
#include "carbon.hpp"
#include "memory.hpp"
#include "vacuum.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=first;i<first+count;i++){
  float t=i/143.f;
  switch(*argv[1]){
   case 'a':Slip(w,h,t);break;
   case 'b':Carbon(w,h,t);break;
   case 'c':Thermal(w,h,t);break;
   case 'd':Vacuum(w,h,t);break;
   default:return 2;
  }
 }
}
