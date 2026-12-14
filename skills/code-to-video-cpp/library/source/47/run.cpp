#include "loom.hpp"
#include "kente.hpp"
#include "pottery.hpp"
#include "quilt.hpp"
#include "grass.hpp"
int main(int ac,char** av) {
 if(ac!=6)return 64;
 int w=atoi(av[2]),h=atoi(av[3]),first=atoi(av[4]),count=atoi(av[5]);
 if(w<1||h<1||count<1||first<0||first+count>144)return 65;
 for(int i=first;i<first+count;i++){
  Stage s(w,h,2,(i/143.f)*143.f,av[1][0]);
  switch(s.look){
   case 'a':kente::run(s);break;
   case 'b':pottery::run(s);break;
   case 'c':quilt::run(s);break;
   case 'd':grass::run(s);break;
   default:return 64;
  }
  s.emit();
 }
}
