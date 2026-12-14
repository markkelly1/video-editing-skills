#include "film.hpp"
#include "flight.hpp"
#include "goal.hpp"
#include "night.hpp"
#include "cab.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 1;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<=0||h<=0||first<0||first+count>144)return 2;
 control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"));
 for(int f=first;f<first+count;++f){
  switch(argv[1][0]){
  case 'a':flight::draw(w,h,f);break;
  case 'b':goal::draw(w,h,f);break;
  case 'c':night::draw(w,h,f);break;
  case 'd':cab::draw(w,h,f);break;
  default:return 3;
  }
 }
}
