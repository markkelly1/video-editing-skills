#include "people.hpp"
#include "velvet.hpp"
#include "projection.hpp"
#include "plate.hpp"
#include "precipice.hpp"

int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=first;i<first+count;i++){
  Stage s(w,h,2,i,*argv[1]);
  switch(s.look){
   case 'a':plate::shot(s);break;
   case 'b':precipice::shot(s);break;
   case 'c':projection::shot(s);break;
   case 'd':velvet::shot(s);break;
   default:return 1;
  }
  s.emit();
 }
}
