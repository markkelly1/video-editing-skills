#include "optics.hpp"
#include "pocket.hpp"
#include "mille.hpp"
#include "infusion.hpp"
#include "thunder.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 64;
 int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),n=atoi(argv[5]);
 for(int i=a;i<a+n;++i){
   Lens s(w,h,2,i,argv[1][0]);
   switch(s.look){
    case 'a': pocketShot(s);break;
    case 'b': milleShot(s);break;
    case 'c': infusionShot(s);break;
    case 'd': thunderShot(s);break;
    default:return 64;
   }
   s.emit();
 }
}
