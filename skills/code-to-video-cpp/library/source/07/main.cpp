#include "studio.hpp"
#include "hammer.hpp"
#include "passage.hpp"
#include "velocity.hpp"
#include "mineral.hpp"

int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),n=atoi(argv[5]);
    if(w<16||h<9||a<0||n<0||a+n>144)return 2;
    for(int i=a;i<a+n;i++){
        Image target(w,h);
        float t=i/143.f;
        switch(argv[1][0]){
            case 'a':hammer::render(target,t);break;
            case 'b':passage::render(target,t);break;
            case 'c':velocity::render(target,t);break;
            case 'd':mineral::render(target,t);break;
            default:return 2;
        }
        target.print();
    }
    return 0;
}
