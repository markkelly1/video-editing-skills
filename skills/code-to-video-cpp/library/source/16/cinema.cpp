#include "canvas.h"
#include "sun.h"
#include "festival.h"
#include "straw.h"
#include "pilgrimage.h"
int main(int argc, char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]); 
 if(w<1||h<1||start<0||count<1||start+count>144)return 3;
 for(int f=start;f<start+count;f++){
  switch(argv[1][0]){
   case 'a': salute(w,h,f);break;
   case 'b': festival(w,h,f);break;
   case 'c': straw(w,h,f);break;
   case 'd': pilgrimage(w,h,f);break;
   default:return 4;
  }
 }
}
