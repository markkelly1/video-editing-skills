#include "salon.hpp"
#include "orchard.hpp"
#include "stadium.hpp"
#include "supper.hpp"
#include "urn.hpp"

int main(int argc,char**argv){
    if(argc!=6) return 64;
    const int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int f=first;f<first+n;f++){
        Salon s(w,h,2,f/143.f,*argv[1]);
        switch(*argv[1]){
            case 'a':orchard(s); break;
            case 'b':stadium(s); break;
            case 'c':supper(s);  break;
            case 'd':urn(s); break;
            default:return 64;
        }
        s.emit();
    }
}
