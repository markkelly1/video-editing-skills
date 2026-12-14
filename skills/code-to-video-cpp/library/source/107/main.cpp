#include "darkroom.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int f=first;f<first+count;f++){
  Pass p(w,h,f);
  switch(argv[1][0]){
   case 'a':a::scene(p);break;
   case 'b':b::scene(p);break;
   case 'c':c::scene(p);break;
   case 'd':d::scene(p);break;
   default:return 1;
  }
  p.print();
 }
}
