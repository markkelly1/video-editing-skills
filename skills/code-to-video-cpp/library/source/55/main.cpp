#include "people.hpp"
#include "foil.hpp"
#include "marshal.hpp"
#include "rodeo.hpp"
#include "slit.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=first;i<first+count;i++){
  Stage s(w,h,2,i,*argv[1]);
  switch(s.look){
   case 'a':slit::shot(s);break;
   case 'b':rodeo::shot(s);break;
   case 'c':marshal::shot(s);break;
   case 'd':foil::shot(s);break;
   default:return 1;
  }
  s.emit();
 }
}
