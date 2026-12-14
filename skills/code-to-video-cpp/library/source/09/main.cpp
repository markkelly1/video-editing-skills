#include "atelier.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    if(w<=0||h<=0||first<0||first+count>144)return 3;
    Pic pic(w,h);
    for(int f=first;f<first+count;f++){
        float t=float(f)/143;
        switch(*argv[1]){
        case 'a':Rose(pic,t).shoot();break;
        case 'b':Atrium(pic,t).shoot();break;
        case 'c':Service(pic,t).shoot();break;
        case 'd':Sugar(pic,t).shoot();break;
        default:return 4;
        }
    }
}
