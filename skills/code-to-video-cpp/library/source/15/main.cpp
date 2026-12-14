#include "smalto.hpp"
#include "latticino.hpp"
#include "echo.hpp"
#include "silver.hpp"
int main(int argc,char** argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    if(w<1||h<1||count<1||first<0||first+count>144)return 65;
    char look=argv[1][0];
    for(int i=first;i<first+count;i++){
        Stage s(w,h,2,(i/143.f)*143.f,look);
        switch(look){
        case 'a':smalto::run(s);break;
        case 'b':silver::run(s);break;
        case 'c':echo::run(s);break;
        case 'd':latticino::run(s);break;
        default:return 64;
        }
        s.emit();
    }
}
