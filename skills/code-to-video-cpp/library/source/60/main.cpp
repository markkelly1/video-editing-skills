#include "optics.hpp"
#include "chorus.hpp"
#include "coursing.hpp"
#include "checkpoint.hpp"
#include "listening.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 64;
 int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),n=atoi(argv[5]);
 for(int i=a;i<a+n;++i){Lens s(w,h,2,i,argv[1][0]);switch(s.look){
  case 'a': chorusShot(s);break;
  case 'c': coursingShot(s);break;
  case 'b': checkpointShot(s);break;
  case 'd': listeningShot(s);break;
  default:return 64;
 }s.emit();}
}
