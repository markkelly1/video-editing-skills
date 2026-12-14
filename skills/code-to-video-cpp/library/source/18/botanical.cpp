#include "shared.hpp"
#include "corona.hpp"
#include "spindle.hpp"
#include "valves.hpp"
#include "sanctuary.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<8||h<8||first<0||first+count>144)return 1;
 for(int f=first;f<first+count;f++){
  switch(argv[1][0]){
   case 'a':corona::shoot(w,h,f).write();break;
   case 'b':spindle::shoot(w,h,f).write();break;
   case 'c':valves::shoot(w,h,f).write();break;
   case 'd':sanctuary::shoot(w,h,f).write();break;
   default:return 1;
  }
 }
 return 0;
}
