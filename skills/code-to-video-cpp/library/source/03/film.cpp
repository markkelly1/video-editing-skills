#include "atelier.h"
#include "court.h"
#include "tide.h"
#include "ember.h"
#include "parcel.h"
int main(int argc,char**argv){
  if(argc!=6)return 2;
  int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
  if(w<32||h<18||first<0||first+count>144||count<1)return 2;
  control=getenv("STUDY_CONTROL") && atoi(getenv("STUDY_CONTROL"))==1;
  stock();
  for(int frame=first;frame<first+count;frame++){
    Workshop a(w,h,frame/143.f);
    switch(argv[1][0]){
      case 'a': court(a);break;
      case 'b': tide(a);break;
      case 'c': ember(a);break;
      case 'd': parcel(a);break;
      default: return 2;
    }
    a.print();
  }
}
