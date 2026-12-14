#include "atelier.hpp"
#include "player.hpp"
#include "market.hpp"
#include "backing.hpp"
#include "brass.hpp"
#include "skyline.hpp"
int main(int argc,char**argv) {
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int frame=first;frame<first+count;frame++){
  Studio s(w,h,2,frame,argv[1][0]);
  switch(s.look){
   case 'a':market::shoot(s);break;
   case 'b':backing::shoot(s);break;
   case 'c':band::shoot(s);break;
   case 'd':skyline::shoot(s);break;
   default:return 2;
  }
  s.emit();
 }
}
