#include "craft.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char** argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    if(w<1||h<1||count<1||first<0||first+count>144)return 65;
    char look=argv[1][0];
    for(int i=first;i<first+count;i++){
        Stage s(w,h,2,(i/143.f)*143.f,look);
        switch(look){
        case 'a':a::run(s);break;
        case 'b':b::run(s);break;
        case 'c':c::run(s);break;
        case 'd':d::run(s);break;
        default:return 64;
        }
        s.emit();
    }
}
