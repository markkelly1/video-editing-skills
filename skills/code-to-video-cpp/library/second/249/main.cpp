#include "a.hpp"
int main(int argc,char**argv){
 if(argc!=5)return 64;
 int w=atoi(argv[1]),h=atoi(argv[2]),start=atoi(argv[3]),count=atoi(argv[4]);
 if(w<=0||h<=0||start<0||start+count>144)return 65;
 for(int f=start;f<start+count;f++){
  Stage s(w,h,1,f/143.f,'a');
  harbour::run(s);s.emit();
 }
}
