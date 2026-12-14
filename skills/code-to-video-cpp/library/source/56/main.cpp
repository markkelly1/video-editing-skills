#include "mill.hpp"
#include "cutter.hpp"
#include "copper.hpp"
#include "bottling.hpp"
#include "concrete.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int f=first;f<first+count;f++){
  Studio s(w,h,2,f,argv[1][0]);
  switch(s.look){
   case 'a':cutter::shoot(s);break;
   case 'b':copper::shoot(s);break;
   case 'c':fizz::shoot(s);break;
   case 'd':concrete::shoot(s);break;
   default:return 2;
  }
  s.emit();
 }
}
