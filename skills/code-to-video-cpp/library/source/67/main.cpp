#include "counter.hpp"
#include "gantry.hpp"
#include "plane.hpp"
#include "ballet.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=std::atoi(argv[2]),h=std::atoi(argv[3]),first=std::atoi(argv[4]),n=std::atoi(argv[5]);
 for(int i=0;i<n;i++){
   float t=(first+i)/143.f;
   switch(argv[1][0]){
    case 'a':Ballet::Stage(t*143.f).print(w,h).output();break;
    case 'b':Plane::Room(t*143.f).print(w,h).output();break;
    case 'c':Gantry::Iron(t*143.f).print(w,h).output();break;
    case 'd':Counter::Station(t*143.f).print(w,h).output();break;
    default:return 2;
   }
 }
}
