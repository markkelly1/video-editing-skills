#include "optics.hpp"
#include "vend.hpp"
#include "drill.hpp"
#include "breath.hpp"
#include "elbow.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=first;i<first+count;i++){
  float t=i/143.f;
  switch(*argv[1]){
   case 'a':Vend(w,h,t);break;
   case 'b':Explode(w,h,t);break;
   case 'c':Organ(w,h,t);break;
   case 'd':Pipe(w,h,t);break;
   default:return 2;
  }
 }
}
