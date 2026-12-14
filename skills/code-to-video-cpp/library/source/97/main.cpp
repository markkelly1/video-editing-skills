#include "optics.hpp"
#include "landing.hpp"
#include "ranks.hpp"
#include "rink.hpp"
#include "shutter.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=first;i<first+count;i++){
  float t=i/143.f;
  switch(*argv[1]){
   case 'a':Landing(w,h,t);break;
   case 'b':Ranks(w,h,t);break;
   case 'c':Rink(w,h,t);break;
   case 'd':Shutter(w,h,t);break;
   default:return 2;
  }
 }
}
