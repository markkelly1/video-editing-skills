#include "night.hpp"
int main(int argc,char **argv) {
    if(argc<3)return 2;
    const int first=atoi(argv[1]), count=atoi(argv[2]), w=argc>3?atoi(argv[3]):1024;
    for(int i=first;i<first+count;i++){
        Film film(w,w*9/16,getenv("FAST")?1:2,i/143.f,'a');
        night::shot(film);
        film.emit();
    }
}
