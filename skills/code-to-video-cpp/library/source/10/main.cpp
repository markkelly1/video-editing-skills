#include "atelier.hpp"
#include "pass.hpp"
#include "mend.hpp"
#include "gale.hpp"
#include "rise.hpp"
int main(int argc,char**argv){
  if(argc!=6)return 2;
  int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
  if(w<8||h<8||first<0||first+count>144||count<1)return 2;
  Studio studio(w,h,2,w>=880?1728:1104);
  for(int i=0;i<count;i++){
    float t=(i+first)/143.f;
    switch(argv[1][0]){
    case 'a': Pass{studio,t}.shoot();break;
    case 'b': Mend{studio,t}.shoot();break;
    case 'c': Gale{studio,t}.shoot();break;
    case 'd': Rise{studio,t}.shoot();break;
    default:return 2;
    }
  }
}
