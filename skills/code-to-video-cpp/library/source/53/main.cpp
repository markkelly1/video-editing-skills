#include "people.hpp"
#include "market.hpp"
#include "breakaway.hpp"
#include "balloon.hpp"
#include "tin.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=first;i<first+count;i++){
  Stage s(w,h,2,i,*argv[1]);
  switch(s.look){
   case 'a':tin::shot(s);break;
   case 'b':balloon::shot(s);break;
   case 'c':breakaway::shot(s);break;
   case 'd':market::shot(s);break;
   default:return 1;
  }
  s.emit();
 }
}
