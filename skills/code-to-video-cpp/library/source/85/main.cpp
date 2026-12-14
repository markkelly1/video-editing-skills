#include "film.hpp"
#include "roots.hpp"
#include "under.hpp"
#include "slip.hpp"
#include "crown.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
 std::unique_ptr<Study> film;
 switch(*argv[1]){
 case 'a':film.reset(new Crown(w,h)); break;
 case 'b':film.reset(new Slip(w,h)); break;
 case 'c':film.reset(new Under(w,h)); break;
 case 'd':film.reset(new Roots(w,h)); break;
 default:return 1;
 }
 for(int i=f;i<f+n;i++)film->draw(i);
}
