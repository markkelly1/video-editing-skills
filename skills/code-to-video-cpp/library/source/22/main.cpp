#include "atelier.hpp"
#include "lacquer.hpp"
#include "proofs.hpp"
#include "impasto.hpp"
#include "charcoal.hpp"
int main(int argc,char**argv) {
    if(argc != 6) return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    if(w<1 || h<1 || n<1 || f<0 || f+n>144) return 64;
    for(int k=0;k<n;++k){
        Stage s(w,h,2,float(f+k)/143,*argv[1]);
        switch(s.look){
            case 'a': charcoal::draw(s); break;
            case 'b': impasto::draw(s); break;
            case 'c': proofs::draw(s); break;
            case 'd': lacquer::draw(s); break;
            default:return 64;
        }
        s.emit();
    }
}
