#include "bench.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 2;char id=*argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),s=atoi(argv[4]),n=atoi(argv[5]);
 control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"))==1;
 if(w<64||h<36||s<0||n<1||s+n>144)return 2;
 for(int i=s;i<s+n;i++)switch(id){
  case 'a': aurelia::frame(w,h,i);break;
  case 'b': press::frame(w,h,i);break;
  case 'c': vespers::frame(w,h,i);break;
  case 'd': kindling::frame(w,h,i);break;
  default:return 2;
 }
 return ferror(stdout)!=0;
}
