#include "atelier.hpp"
#include "clock.hpp"
int main(int argc,char** argv){
    if(argc<5)return 2;
    int w=atoi(argv[1]),h=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]);
    if(w<=0||h<=0||first<0||first+count>144)return 3;
    Pic pic(w,h,argc>5?atoi(argv[5]):2);
    for(int f=first;f<first+count;f++){
        float t=float(f)/143;
        Clock(pic,t).shoot();
    }
}
