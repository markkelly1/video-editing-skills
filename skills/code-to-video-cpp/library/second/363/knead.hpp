#pragma once
namespace kneadfilm {
const V orange=rgb(0xff9124),pool=rgb(0x16d5ce),cherry=rgb(0xf52449),lemon=rgb(0xffdd11),citron=rgb(0xc9e838),grape=rgb(0x7f44da),ink=rgb(0x251332),milk=rgb(0xffffef);
const V hues[]={cherry,pool,orange,lemon,citron,grape};
void lump(Stage&d,V loc,V size,V col,M R={},int res=32,float rough=.055f){
 d.globe(DOUGHSKIN,res,max(6,res/2),[&](V q,float u,float v){
    V a=q*size;
    float w=control?0.f:rough*(noise(q*1.63f)+.43f*noise(q*4.9f)+.125f*noise(q*13.7f));
    return Vertex{loc+R*(a*(1+w)),col,a};});
}
}
