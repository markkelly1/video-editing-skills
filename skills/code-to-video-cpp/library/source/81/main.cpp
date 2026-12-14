#include "film.hpp"
#include "pool.hpp"
#include "pan.hpp"
#include "bell.hpp"
#include "barrel.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
 std::unique_ptr<Study> film;
 switch(*argv[1]){
 case 'a':film.reset(new Pool(w,h)); break;
 case 'b':film.reset(new Pan(w,h)); break;
 case 'c':film.reset(new Bell(w,h)); break;
 case 'd':film.reset(new Barrel(w,h)); break;
 default:return 1;
 }
 for(int i=f;i<f+n;i++)film->draw(i);
}
