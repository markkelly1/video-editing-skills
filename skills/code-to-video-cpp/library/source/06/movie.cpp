#include "common.hpp"
#include "rings.hpp"
#include "plasma.hpp"
#include "habitat.hpp"
#include "lens.hpp"
int main(int argc,char** argv){
    if(argc!=6)return 1;
    control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"));
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    if(w<16||h<9||first<0||count<0||first+count>144)return 2;
    for(int i=first;i<first+count;++i)switch(argv[1][0]){
        case 'a': rings::run(w,h,i);break;
        case 'b': plasma::run(w,h,i);break;
        case 'c': habitat::run(w,h,i);break;
        case 'd': lens::run(w,h,i);break;
        default: return 3;
    }
    return ferror(stdout)?4:0;
}
