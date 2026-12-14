#include "salon.hpp"
#include "homeward.hpp"
#include "yawn.hpp"
#include "wellies.hpp"
#include "glove.hpp"

int main(int argc,char**argv){
    if(argc!=6) return 64;
    const int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int f=first;f<first+n;f++){
        Salon s(w,h,2,f/143.f,*argv[1]);
        switch(*argv[1]){
            case 'a':homeward(s); break;
            case 'b':yawn(s); break;
            case 'c':wellies(s);  break;
            case 'd':glove(s); break;
            default:return 64;
        }
        s.emit();
    }
}
