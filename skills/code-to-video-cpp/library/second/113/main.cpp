#include "brass.hpp"
int main(int argc,char**argv){
 if(argc!=5)return 2;
 int w=std::atoi(argv[1]),h=std::atoi(argv[2]),first=std::atoi(argv[3]),n=std::atoi(argv[4]);
 for(int i=0;i<n;i++){
   Brass::Stage s(float(first+i));
   if(w>0) s.print(w,h).output();
 }
}
