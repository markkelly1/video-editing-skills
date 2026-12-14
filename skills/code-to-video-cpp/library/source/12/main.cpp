#include "scene.hpp"
#include "divide.hpp"
#include "solid.hpp"
#include "trichrome.hpp"
#include "rift.hpp"
#include "haboob.hpp"
int main(int argc,char** argv) {
    if(argc!=6)return 1;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    if(w<16||h<8||first<0||n<1||first+n>144)return 1;
    initNoise();
    std::unique_ptr<Study> scene;
    switch(argv[1][0]){
        case 'a':scene=std::make_unique<Divide>(w,h);break;
        case 'b':scene=std::make_unique<Trichrome>(w,h);break;
        case 'c':scene=std::make_unique<Rift>(w,h);break;
        case 'd':scene=std::make_unique<Haboob>(w,h);break;
        default:return 1;
    }
    for(int i=first;i<first+n;++i)scene->draw(i);
    return 0;
}
