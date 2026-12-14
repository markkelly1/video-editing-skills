#include "pigment.hpp"
#include "chalk.hpp"
#include "lead.hpp"
#include "point.hpp"
#include "bucket.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<=0||h<=0||first<0||first+count>144)return 3;
 Paint page(w,h,w<720?3:2);
 for(int f=first;f<first+count;f++){
  page.reset();float t=float(f)/143;
  switch(*argv[1]){
   case 'a':Chalk(page,t).shoot();break;
   case 'b':Lead(page,t).shoot();break;
   case 'c':Point(page,t).shoot();break;
   case 'd':Bucket(page,t).shoot();break;
   default:return 4;
  }
 }
}
