#include "media.hpp"
#include "garden.hpp"
#include "amphora.hpp"
#include "nocturne.hpp"
#include "scales.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<1||h<1||first<0||count<1||first+count>144)return 2;
 for(int j=first;j<first+count;j++){
  Screen frame(w,h,j/143.f,2);
  switch(argv[1][0]){
   case 'a':garden::draw(frame);break;
   case 'b':garum::draw(frame);break;
   case 'c':burr::draw(frame);break;
   case 'd':poissonnier::draw(frame);break;
   default:return 2;
  }
 }
 return 0;
}
