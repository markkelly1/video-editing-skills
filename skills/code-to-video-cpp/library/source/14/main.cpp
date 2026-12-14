#include "light.hpp"
#include "flock.hpp"
#include "press.hpp"
#include "pinface.hpp"
#include "signal.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 char id=argv[1][0];int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<=0||h<=0||first<0||first+count>144)return 2;
 Canvas s(w,h,id=='c'?3:2);
 for(int i=first;i<first+count;i++){
  s.start(i);
  switch(id){
   case 'a': flock::render(s,i/143.f);break;
   case 'b': press::render(s,i/143.f);break;
   case 'c': pins::render(s,i/143.f);break;
   case 'd': cathode::render(s,i/143.f);break;
   default:return 3;
  }
 }
 return 0;
}
