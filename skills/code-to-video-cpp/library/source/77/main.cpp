#include "optics.hpp"
#include "hand.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char **argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),k=atoi(argv[4]),n=atoi(argv[5]);
 if(w<16||h<16||k<0||n<1)return 2;
 for(int i=k;i<k+n;i++){
  float t=i/143.f;
  switch(argv[1][0]){
   case 'a': A::shot(w,h,t).output(); break;
   case 'b': B::shot(w,h,t).output(); break;
   case 'c': C::shot(w,h,t).output(); break;
   case 'd': D::shot(w,h,t).output(); break;
   default: return 2;
  }
 }
}
