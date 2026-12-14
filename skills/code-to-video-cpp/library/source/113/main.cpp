#include "a.hpp"
#if __has_include("b.hpp")
#include "b.hpp"
#endif
#if __has_include("c.hpp")
#include "c.hpp"
#endif
#if __has_include("d.hpp")
#include "d.hpp"
#endif
int main(int argc,char** argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    if(w<1||h<1||count<1||first<0||first+count>144)return 65;
    char letter=argv[1][0];
    for(int i=first;i<first+count;i++){
        Stage s(w,h,2,float(i),letter);
        switch(letter){
        case 'a':studyA::run(s);break;
#if __has_include("b.hpp")
        case 'b':studyB::run(s);break;
#endif
#if __has_include("c.hpp")
        case 'c':studyC::run(s);break;
#endif
#if __has_include("d.hpp")
        case 'd':studyD::run(s);break;
#endif
        default:return 64;
        }
        s.emit();
    }
}
