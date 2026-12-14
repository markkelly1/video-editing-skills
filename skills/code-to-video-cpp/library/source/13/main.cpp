#include "ocean.h"
#include "shoal.h"
#include "cliff.h"
#include "lantern.h"
#include "regatta.h"
int main(int argc,char **argv){
    if(argc!=6)return 1;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    if(W<1||H<1||count<1||first<0||first+count>144)return 2;
    Film film(W,H,2);
    for(int i=first;i<first+count;i++){
        std::fill(film.img.begin(),film.img.end(),V{});
        switch(argv[1][0]){
            case 'a': shoal::render(film,i);break;
            case 'b': cliff::render(film,i);break;
            case 'c': lantern::render(film,i);break;
            case 'd': regatta::render(film,i);break;
            default:return 1;
        }
    }
}
