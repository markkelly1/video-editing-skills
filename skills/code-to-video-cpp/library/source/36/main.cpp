#include <tuple>
#include <numeric>
#include "studio.hpp"
#include "wolf.hpp"
#include "grotto.hpp"
#include "ewer.hpp"
#include "bells.hpp"
int main(int argc,char**argv){
    if(argc!=6)return 1;
    char k=argv[1][0];
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=first;i<first+count;i++){
        Stage s(w,h,2,i,k);
        switch(k){
            case 'a': foundry::take(s); break;
            case 'b': grotto::take(s); break;
            case 'c': ewer::take(s); break;
            case 'd': bells::take(s); break;
            default: return 2;
        }
        s.emit();
    }
}
