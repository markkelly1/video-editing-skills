#pragma once
#include "loom.hpp"
namespace lacquer {
constexpr V ink=rgb(0x170b15),red=rgb(0xc52316),cinnabar=rgb(0xf23812),gold=rgb(0xf9bf55),shell=rgb(0xffebc6),ochre=rgb(0xcd7641),brown=rgb(0x641b15);
struct Flake{float gap,dust,cell;};
Flake broken(float x,float y){
    x+=.079f*sn(1.8f*y)+.037f*tex(x*4,y*3,51);y+=.056f*cs(x*2.7f)+.021f*tex(x*3,y*4,13);
    int i=int(floorf(x)),j=int(floorf(y));
    float d1=20,d2=21,colour=0;
    for(int a=i-1;a<=i+1;a++)for(int b=j-1;b<=j+1;b++){
        float d=sq(x-a-.483f-.413f*randpm(a,b,17))+sq(y-b-.524f-.404f*randpm(b,a,7));
        if(d<d1){d2=d1;d1=d;colour=noise(a,b,88);}
        else if(d<d2)d2=d;
    }
    return {sqrt(d2)-sqrt(d1),d1,colour};
}

// PISCES. Dimensions in units of the diaphragm housing's internal radius.
// Keep the lacquer study's broken shell, undercolour, panel-local binding,
// unbroken strip reflections, and load / hold / spring-release timing.
#include "inlay.inc"
#include "optics.inc"
#include "iris.inc"
}
