#include "d.hpp"
#include "c.hpp"
#include "b.hpp"
#include "a.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 64;
 int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
 if(w<=0||h<=0||start<0||start+count>144)return 65;
 char look=argv[1][0];
 for(int f=start;f<start+count;f++){
  Stage s(w,h,look=='a'?1:2,f/143.f,look);
  switch(look){
   case 'a':waltz::run(s);break;
   case 'b':promenade::run(s);break;
   case 'c':harvest::run(s);break;
   case 'd':azure::run(s);break;
   default:return 65;
  }
  s.emit();
 }
}
