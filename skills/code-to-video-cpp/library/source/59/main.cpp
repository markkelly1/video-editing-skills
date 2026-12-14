#include "cast.hpp"
#include "clay.hpp"
#include "rink.hpp"
#include "pit.hpp"
#include "bed.hpp"
int main(int argc,char **argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),k=atoi(argv[4]),end=k+atoi(argv[5]);
 for(;k<end;k++){
  Film s(w,h,2,k/143.f,argv[1][0]);
  switch(argv[1][0]){
  case 'a':clay::act(s);break;
  case 'b':rink::act(s);break;
  case 'c':pit::act(s);break;
  case 'd':bed::act(s);break;
  default:return 1;
  }
  s.emit();
 }
}
