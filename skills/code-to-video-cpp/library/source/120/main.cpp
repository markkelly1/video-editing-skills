#include "salon.hpp"
#include "riviera.hpp"
#include "courts.hpp"
#include "ridgeway.hpp"
#include "goldensun.hpp"

int main(int argc,char**argv){
    if(argc!=6) return 64;
    const int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int f=first;f<first+n;f++){
        Salon s(w,h,2,f/143.f,*argv[1]);
        switch(*argv[1]){
            case 'a':riviera(s); break;
            case 'b':courts(s); break;
            case 'c':ridgeway(s);  break;
            case 'd':goldensun(s); break;
            default:return 64;
        }
        s.emit();
    }
}
