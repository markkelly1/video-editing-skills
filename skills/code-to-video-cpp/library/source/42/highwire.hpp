#pragma once
#include "people.hpp"
namespace cirque {
using namespace players;
const V scarlet=rgb(0xe32136),red=rgb(0xb41938),flame=rgb(0xff5c22),sun=rgb(0xffda78),cerise=rgb(0x9c1342),petrol=rgb(0x055f76),deep=rgb(0x183450),timber=rgb(0xa24923);
struct Walk{
 float f,t,dist,ring,rock,stall;
 struct Shoe{float z,up,wt,pitch;};
 Shoe p[2];
 Walk(float fi):f(fi){
   // Each foot bears weight for just over half a cycle.
   stall=pulse(46,68,90,118,f);
   t=(f-12.f*s(46,82,f))/43.f;
   dist=1.503f*t-2.14f;
   ring=dist+.854f+.072f*cosf(2*tau*t);
   rock=.106f*sinf(tau*t)+.306f*stall;
   for(int j=0;j<2;j++){
     float u=frac(t+j*.5f),land=s(.55f,.984f,u);
     float pos=1.503f*(t-u+.279f+land)-2.14f;
     float lift=sin(pi*land);
     p[j]={pos,.286f*lift,.999f-pulse(.543f,.606f,.945f,.999f,u),.72f*lift*(1-land)-.184f*lift*land};
   }
 }
 float pressure(float z)const{float g=0;for(auto x:p)g+=x.wt*bell((x.z+.038f-z)/.312f);return sat(g);}
 V line(float z)const{
   float dx=dist-z,load=pressure(z);return {.071f*rock*bell(dx/2.7f),.04f-.076f*load+.213f*s(0,3.27f,abs(dx)),z};}
};
void peaks(Stage&d,const Walk&a){
 // A layered limestone gulf. The sun lies behind its far rim.
 for(int i=0;i<34;i++){
   float t=2.39996f*i;
   V c{cosf(t)*(7.3f+12.5f*rnd(i*11)),0,-5-sinf(t)*13.03f};
   if(abs(c.x)<4.5f&&c.z> -8)continue;
   float h=-2.33f+4.393f*bipolar(i*37+7);
   float w=1.01f+1.83f*rnd(i*123+631);
   d.grid(MATTE,28,23,[&](float u,float v){
     float r=powf(1.001f-v,.205f)*w*(1.23f+.31f*sin(7.f*tau*u+3*t)+.184f*sinf(13*tau*u+v*9));
     V p{r*cosf(tau*u),h-13.336f*(1-v),r*sinf(tau*u)};
     float cut=noise(V{p.x*.9f,p.y*.331f,p.z*.9f});
     p.x+=1.4f*v*noise(c);p.y+=.574f*cut+.147f*sin(11*tau*u);
     V col=mix(deep,petrol,s(-.493f,.721f,cut))*(.8f+.32f*rnd(i*13));
     return Vertex{c+p,col,p};},true,false);
 }
 for(int j=0;j<4;j++){
   V c{1.86f+5.09f*j,(-1.06f+5.73f*rnd(j*173+81))+(j==1?1.86f:j==2?-1.41f:0.f),-10.79f+1.78f*j};
   float r=(j==1?.67f:j==2?.33f:.78f)*(.293f+.481f*rnd(j*46+211));
   d.grid(CLOTH,48,28,[&](float u,float v){float w=r*powf(max(.00002f,sinf(pi*v)),.57f)*(.68f+.762f*v);
    V q{w*cosf(tau*u),2.87f*r*v,w*sinf(tau*u)};
    return Vertex{c+q,(int(24*u)%4<2)?red:sun,q};},true);
   for(float h:{-1.f,1.f})d.bar(TWINE,c+X*h*r*.56f+Y*r*.406f,c+X*h*r*.231f-Y*r*.436f,.017f,timber,6);
   box(d,WOOD,c-Y*.47f*r,gray(.24f*r),timber);
 }
}
V hue(int i){const V colours[]={scarlet,sun,red,flame,scarlet,red,flame,ivory,red,scarlet,cerise,sun};return colours[i];}
void weaving(Stage&d,const Walk&a){
 V ring=a.line(a.ring);
 // The original shore remains fixed as the guide moves into open space.
 V shore{0,.253f,-12.36f};
 for(float h:{-1.f,1.f}){
   V p=shore+X*(.45f*h);
   turn(d,WOOD,p,{},timber,{{-13.f,.181f},{-.17f,.099f},{.13f,.227f},{.24f,.216f},{1.531f,.141f},{1.58f,.196f},{1.77f,.023f}},16);
   d.bar(WOOD,p-Y*1.73f,p-X*h*.9f-Y*4.07f,.077f,timber,7);
   d.ell(GOLD,p+Y*1.684f,gray(.209f),gold,{},16);
 }
 box(d,WOOD,shore-Y*.367f,{.902f,.152f,.626f},timber);
 d.bar(GOLD,shore-X*.632f,shore+X*.632f,.092f,gold,12);
 for(int j=0;j<3;j++){
    d.ring(TWINE,shore+Z*(j*.051f),{},.173f,.053f,timber,28,7);
 }

 d.ring(GOLD,ring,{},.227f,.029f,gold,48,8);
 d.ring(METALDARK,ring+Z*.061f,{},.252f,.021f,timber,41,8);
 for(int i=0;i<12;i++){
   float h=i%2?1:-1;
   float omega=3.14159f,off=tau*i/12;
   auto orbit=[&](float z){return off+omega*z*(control?1:h);};
   // A pair trades high and low at the precise angular crossings.
   auto crossing=[&](float z){return control?0.f:h*sin(6*omega*z);};
   auto track=[&](float z){
     float r=.139f+.043f*crossing(z),b=orbit(z),q=a.pressure(z);
     return a.line(z)+r*V{cosf(b)*(1+.181f*q),sinf(b)*(1-.226f*q),0};};
   V colour=hue(i);
   d.tube(TWINE,621,7,[&](float t){return track(mix(-12.36f,a.ring,t));},colour,.052f);
   float theta=orbit(a.ring);
   V axis{cosf(theta),sinf(theta),0};
   V side{-axis.y,axis.x,0};
   V turning=ring+Z*(1.87f+h*.415f)+axis*(1.571f+.238f*crossing(a.ring))+.031f*side*h;
   V begin=track(a.ring),dir=norm(turning-begin);
   d.tube(TWINE,23,8,[&](float t){return bez(begin,begin+Z*.32f+side*(h*.164f),turning-dir*.389f-Y*.137f,turning,t);},colour,.043f,.03f);
   // The brass shoe pulls down on the wooden spool, causing a short lag out of the exchange.
   V u=norm(.614f*dir-Y*1.13f+side*(.184f*h));
   V x=norm(cross(u,side));M B{x*.791f,u*.773f,cross(x,u)*.791f};
   turn(d,WOOD,turning,B,timber,{{-.072f,.001f},{-.048f,.143f},{.011f,.207f},{.069f,.201f},{.103f,.119f},{.571f,.114f},{.61f,.207f},{.68f,.217f},{.74f,.157f},{.79f,.064f},{.79f,.002f}},28);
   for(int j=0;j<13;j++){
     d.ring(TWINE,turning+B.y*(.117f+.0354f*j),B*rx(pi/2),.144f+.017f*sin(pi*j/12),.019f,j%5?colour:colour*.916f,20,5);
   }
   for(float t:{.027f,.644f})d.ring(GOLD,turning+B.y*t,B*rx(pi/2),.205f,.017f,gold,24,7);
   d.ell(GOLD,turning+B.y*.748f,{.123f,.097f,.122f},gold,B,15);
 }
}
void performer(Stage&d,const Walk&a){
 V hip=a.line(a.dist)+V{.157f*sin(tau*a.t),1.672f+.081f*cosf(tau*a.t*2),.0f};
 M spine=rz(a.rock)*ry(.162f*sin(tau*a.t));
 for(int j=0;j<2;j++){
   float h=j*2-1;
   auto shoe=a.p[j];
   V sole=a.line(shoe.z)+V{.019f*h,.259f-.038f*a.pressure(shoe.z)+shoe.up,0};M B=rx(shoe.pitch)*ry(h*.081f);
   V root=hip+spine.x*h*.17f;
   V ankle=sole-B.z*.059f+Y*.052f;
   V e=knee(root,ankle,.732f,.761f,V{h*.31f,0,1});
   anatom(d,CLOTH,root,e,deep,.159f,.108f);
   anatom(d,CLOTH,e,ankle,deep,.119f,.067f);
   d.globe(SILK,28,19,[&](V q,float u,float v){
     V p=q*V{.127f,.093f,.252f};p.y+=.057f*spow(q.z,3.1f)*s(.12f,.93f,q.z);
     p.z+=.057f;return Vertex{sole+B*p,q.y<-.42f?timber:red,p};});
   for(int i=0;i<2;i++)d.ring(THREAD,mix(ankle,e,.089f+i*.092f),orient(e-ankle),.084f,.019f,sun,21,5);
 }
 V neck=hip+spine.y*.929f;
 d.grid(SILK,48,32,[&](float u,float v){
   float b=tau*u;
   float width=.246f+.069f*sq(cosf(v*pi))+.47f*s(.45f,.0f,v)+.16f*bell((v-.223f)/.197f);
   float ripple=.073f*powf(1-v,4)*sin(11*b+.15f*a.f);
   V q{cosf(b)*(width+ripple),v*1.353f-.496f,sinf(b)*(width*.91f+ripple)};
   return Vertex{hip+rz(a.rock*(.29f+.71f*s(.08f,.424f,v)))*q,v<.089f?sun:v<.449f?scarlet:v<.506f?gold:red,q};
 },true);
 V shoulder=neck-spine.y*.161f;
 M yoke=rz(a.rock*.79f-.125f*a.stall)*ry(-.17f+.168f*sin(a.f*.084f));
 V bar=shoulder+Z*.392f-Y*.226f;
 auto cable=[&](float x){return bar+yoke*V{x,-.0471f*x*x,0};};
 d.tube(WOOD,48,11,[&](float t){return cable(5.87f*t-2.935f);},timber,.039f);
 for(float h:{-1.f,1.f}){
   V hand=cable(h*.613f);
   V arm=shoulder+spine.x*h*.271f;
   V joint=knee(arm,hand,.427f,.481f,-Y+X*h);
   anatom(d,SILK,arm,joint,scarlet,.111f,.113f);
   anatom(d,SILK,joint,hand,red,.097f,.067f);
   finger(d,FLESH,hand,yoke*ry(h*1.21f),h,blush,.909f,.981f);
   V tip=cable(h*2.932f);
   d.ell(GOLD,tip,gray(.093f),gold,{},19);
   for(int i=0;i<6;i++)d.tube(THREAD,15,5,[&](float t){
      return tip+V{.023f*(i-2.5f)*t+.091f*sin(3*t+a.f*.17f)*t,-.437f*t,-.182f*t};},i%2?red:sun,.013f);
 }
 V head=neck+spine.y*.259f;
 M B=spine*ry(-.228f)*rx(.197f+.17f*a.stall);
 anatom(d,FLESH,shoulder,head,blush,.118f,.092f);
 visage(d,head,B,blush,ebony,.908f,true,-.452f,.94f);
 for(int j=0;j<7;j++)d.ell(SILK,head+B*V{-.19f+.061f*cosf(tau*j/7),.176f+.058f*sinf(tau*j/7),-.178f},gray(.059f),scarlet,B,13);
 d.ring(SILK,neck,spine*rx(pi/2),.128f,.063f,sun);
 d.grid(SILK,14,66,[&](float u,float v){
   float r=3.31f*v-.084f*a.f;
   V q{-.174f-.424f*sin(r)*v+.228f*(u-.5f),.087f+.49f*sin(2.19f*r)*v-.42f*v+.087f*sin(7*u+r),-v*2.357f};
   return Vertex{neck+q,u<.074f||u>.926f?scarlet:sun,q};});
}
}
void crossing(Stage&d){
 using namespace cirque;
 Walk a(d.frame);
 float l=s(4,58,a.f),detail=s(106,143,a.f);
 V c{0,.088f+.817f*l-.751f*detail,a.dist+1.05f+.242f*detail};
 d.view(c+V{-7.23f+1.61f*l-2.743f*detail,2.76f-1.21f*l-.717f*detail,5.71f+1.787f*l-2.618f*detail},c,5.468f+4.93f*l-4.61f*detail,c,8.25f,-.061f+.083f*l-.036f*detail);
 d.sun({-.471f,1.06f,.731f},c,10.78f);
 d.key={1.28f,.993f,.752f};d.edge={.947f,.47f,.289f};d.fill=.219f;d.ambient=.36f;d.sky=rgb(0x86baf2);d.ground=rgb(0x9f7181);d.grain=2.03f;d.vignette=.49f;d.bloom=.051f;d.softness=.123f;
 d.fogColour=rgb(0x9bbbbf);d.fogEnd=19.33f;d.fogStart=3.11f;d.fogAmount=.779f;d.keep=1.81f;
 d.horizon=rgb(0xffcf98);d.zenith=rgb(0x699cbe);
 peaks(d,a);weaving(d,a);performer(d,a);
}
