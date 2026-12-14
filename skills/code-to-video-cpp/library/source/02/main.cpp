#include "kitchen.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"

int main(int argc,char **argv) {
    if(argc!=6) return 1;
    int w=std::atoi(argv[2]),h=std::atoi(argv[3]),first=std::atoi(argv[4]),count=std::atoi(argv[5]);
    if(w<1||h<1||first<0||count<1||first+count>144) return 2;
    for(int i=first;i<first+count;i++) {
        switch(argv[1][0]){
        case 'a': { Break::Take take; take.draw(w,h,i/143.f); break; }
        case 'b': { Pour::Take take; take.draw(w,h,i/143.f); break; }
        case 'c': { Citrus::Take take; take.draw(w,h,i/143.f); break; }
        case 'd': { Fire::Take take; take.draw(w,h,i/143.f); break; }
        default: return 3;
        }
    }
}
