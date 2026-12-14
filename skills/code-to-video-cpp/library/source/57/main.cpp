#include "theatre.hpp"
#include "rain.hpp"
#include "chorus.hpp"
#include "dye.hpp"
#include "village.hpp"
int main(int argc,char **argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),k=atoi(argv[4]),end=k+atoi(argv[5]);
 for(;k<end;k++){
   Film s(w,h,2,k/143.f,argv[1][0]);
   switch(argv[1][0]){
   case 'a':rain::act(s);break;
   case 'b':chorus::act(s);break;
   case 'c':dye::act(s);break;
   case 'd':village::act(s);break;
   default:return 1;
   }
   s.emit();
 }
}
