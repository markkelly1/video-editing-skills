#include "air.hpp"
#include "rotor.hpp"
#include "waltz.hpp"
#include "turbo.hpp"
#include "eyepiece.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),k=atoi(argv[4]),end=k+atoi(argv[5]);
 for(;k<end;k++){
  Film s(w,h,2,k/143.f,argv[1][0]);
  switch(argv[1][0]){
   case 'a':rotor::act(s);break;
   case 'b':waltz::act(s);break;
   case 'c':turbo::act(s);break;
   case 'd':planer::act(s);break;
   default:return 1;
  }
  s.emit();
 }
}
