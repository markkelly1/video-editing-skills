#include "bench.hpp"
#include "tank.hpp"
#include "scene.hpp"
#include "photo.hpp"
int main(int argc,char**argv){
 if(argc!=5)return 2;
 int w=atoi(argv[1]),h=atoi(argv[2]),a=atoi(argv[3]),n=atoi(argv[4]);
 tank::Tank bath;
 for(int f=a;f<a+n;f++){
    bath.simulate(f);
    bath.focus();
    harp::take(bath,f,w,h);
 }
}
