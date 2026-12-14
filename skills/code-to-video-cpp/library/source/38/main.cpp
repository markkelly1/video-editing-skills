#include <tuple>
#include <numeric>
#include "studio.hpp"
#include "cavalry.hpp"
#include "canes.hpp"
#include "kiln.hpp"
#include "rubber.hpp"
int main(int argc,char**argv){
    if(argc!=6)return 1;
    char k=argv[1][0];
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=first;i<first+count;i++){
        Stage s(w,h,2,i,k);
        switch(k){
            case 'a': cavalry::take(s); break;
            case 'b': cane::take(s); break;
            case 'c': casting::take(s); break;
            case 'd': peel::take(s); break;
            default: return 2;
        }
        s.emit();
    }
}
