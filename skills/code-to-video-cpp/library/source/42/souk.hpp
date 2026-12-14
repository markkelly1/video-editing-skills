#pragma once
#include "people.hpp"
namespace souk {
using namespace players;
const V terracotta=rgb(0xc45a37),tile=rgb(0x018793),ink=rgb(0x153148),hemp=rgb(0xe4a65a),linen=rgb(0xf9dd9e),wood=rgb(0x89452d),sand=rgb(0xefa75e),mulberry=rgb(0x871d3f);
float sweep(float x){return .058f+max(.0f,x-6.26f)/2.33f;}
V road(float x){
  float a=sweep(x),z=min(x,6.26f);
  return V{-.321f+z*sin(.058f)+2.33f*(cosf(.058f)-cosf(a)),0,-6.31f+z*cosf(.058f)+2.33f*(sinf(a)-sinf(.058f))};
}
struct Escape{
 float f,tug,wind,spin,bow,course,twist,z;
 V root;
 Escape(float t):f(t){
   tug=ease(8,35,f);wind=s(25,116,f);
   spin=s(73,137,f);
   bow=pulse(52,82,98,133,f);
   course=ease(0,139,f,.153f);
   twist=sweep(9.185f*course);
   z=-6.31f+9.185f*course;
   root=road(9.185f*course);
 }
};
void square(Stage&d,V o,M R,float w,V a,V b,int res=12){
  if(control)return;
  // Two half knots of opposite hand bind a fixed pair of standing ends.
  for(float side:{-1.f,1.f}){
    d.bar(TWINE,o+R*V{.398f*side,-1.56f,0}*w,o+R*V{.398f*side,1.56f,0}*w,.355f*w,b);
    for(float hand:{-1.f,1.f}){
      d.tube(TWINE,res,6,[&](float t){
         float phase=(t-.5f)*1.57f*pi;
         V q{hand*(.663f+1.17f*cosf(phase)),.528f*side-.384f*cosf(phase)*hand,side*.948f*sinf(phase)};
         return o+R*q*w;
      },hand*side>0?a:b,w*.442f);
    }
    d.bar(TWINE,o+R*V{-1.07f,side*.464f,.85f}*w,o+R*V{1.066f,side*.496f,.733f}*w,.346f*w,a);
  }
}
}
namespace souk {
void bazaar(Stage&d,Escape a){
 d.grid(GRANITE,26,42,[&](float u,float v){
   V q{25*u-12,-.036f,28*v-21};
   return Vertex{q,mix(sand,linen,.45f+.23f*noise(q*2)),q};});
 for(int j=0;j<4;j++)for(float h:{-1.f,1.f}){
   V o{(5.96f+(j==0&&h>0?1.874f:0.f))*h,0,1.2f-4.8f*j};M wall=ry(-pi/2*h);
   V adobe=mix(terracotta,sand,.33f+.56f*rnd(j+int(h)+7));
   box(d,WOOD,o+Y*3.42f,{2.39f,3.51f,1.012f},adobe,wall);
   for(int i=0;i<5;i++)box(d,WOOD,o+wall*V{(i-2)*.993f,7.11f,.663f},{.332f,.324f,.353f},adobe,wall);
   for(int i=-1;i<=1;i++){
     V p=o+wall*V{i*1.36f,4.12f,1.04f};
     box(d,WOOD,p,{.417f,.736f,.106f},ink,wall);
     for(float j:{-1.f,1.f})box(d,WOOD,p+wall*V{j*.484f,0,.21f},{.153f,.78f,.05f},tile,wall*ry(-j*.561f));
     d.tube(GLAZE,21,8,[&](float t){return p+wall*V{.477f*cosf(pi*t),.736f+.497f*sinf(pi*t),.018f};},linen,.095f);
     box(d,WOOD,p+wall*V{0,-.793f,.082f},{.576f,.067f,.209f},linen,wall);
   }
   for(int i=0;i<11;i++){
     d.grid(CLOTH,5,6,[&](float u,float v){
       V q{.433f*(i+u)-2.381f,3.45f-1.23f*v-.122f*sin(pi*u),1.f+1.85f*v};
       return Vertex{o+wall*q,i%2?linen:j%2?tile:mulberry,q};});
   }
   for(int i=-2;i<=2;i++){
    V p=o+wall*V{i*.77f,-.046f,2.296f};
    turn(d,MASK,p,{},i%2?tile:terracotta,{{.01f,.203f},{.143f,.287f},{.522f,.354f},{.719f,.311f},{.863f,.19f},{.909f,.197f},{.974f,.16f}},16);
    d.ring(LINEN,p+Y*.631f,rx(pi/2),.333f,.034f,linen,16,6);
    if(i%2==0)d.ell(TWINE,p+Y*.95f,{.18f,.242f,.173f},i==0?gold:rose,{},12,.083f);
   }
 }
 for(int i=0;i<18;i++){
  V p{bipolar(i+35)*8,1.711f+rnd(i+5)*2.7f,-15.22f};
  box(d,WOOD,p,{.766f,p.y,.991f},mix(sand,terracotta,rnd(i)));
  if(i%3==0)d.ell(GLAZE,p+Y*p.y,{.711f,1.526f,.79f},tile,{},24);
 }
 for(float h:{-1.f,1.f})for(int i=0;i<4;i++){
   V p{h*3.17f,0,-1.78f-2.69f*i};
   turn(d,WOOD,p,{},wood,{{-.03f,.158f},{.26f,.214f},{.342f,.134f},{4.894f,.102f},{4.99f,.166f},{5.102f,.008f}},14);
   for(int j=0;j<7;j++)d.ring(TWINE,p+Y*(4.29f+.048f*j),rx(pi/2),.137f,.038f,i%2?linen:tile,13,6);
 }
 for(int i=0;i<97;i++){
   int k=i*271;
   V p{2.87f*bipolar(k+32),.002f,6.39f*bipolar(k+1)};
   d.ell(WOOD,p,V{.103f,.042f,.083f}*rnd(k+3),i%3?terracotta:linen,{},7,.27f);
 }
}
V crest(const Escape&a,float x,float z){
 float g=max(.0f,1-sq(x/3.17f));
 float t=a.f-7.6f*(z+10);
 float drop=2.117f*s(19,57,t);
 float f=4.474f-(.389f+drop)*(coshf(1.085f)-coshf(x*.342f))/.65f;
 return {x,f-.104f*sin((z+1.78f)*2.33f)*g,z};
}
void arch(Stage&d,const Escape&a){
 for(int k=0;k<17;k++){
   float z=-1.78f-.524f*k;
   d.tube(TWINE,31,7,[&](float u){return crest(a,u*6.34f-3.17f,z);},k%3?hemp:mulberry,.059f);
   if(k>0&&k%4!=0){
    d.grid(CLOTH,24,4,[&](float u,float v){
     V p=crest(a,u*6.34f-3.17f,z+.528f*v);p.y+=.034f*cosf(pi*2*v);
     return Vertex{p,k%2?linen:tile,p};});
   }
 }
 for(int j=0;j<=12;j++){
   float x=-3.17f+6.34f*j/12.f;
   d.tube(TWINE,45,6,[&](float t){return crest(a,x,-1.78f-8.37f*t);},hemp,.049f);
   for(int k=0;k<17;k+=2)square(d,crest(a,x,-1.78f-.524f*k),rx(pi/2),.069f,hemp,k%4?tile:mulberry,8);
 }
 // The final hanging gate feeds down behind the cart. Alternate the working pair in each row.
 auto node=[&](int i,int j){
   float x=-3.17f+6.34f*(i+.5f*(j%2))/12.f;
   V p=crest(a,x,-1.75f);
   float v=j/7.f;
   float drop=s(41+4*j,97+5*j,a.f);
   p.y=mix(p.y, max(.25f,p.y-1.53f-1.14f*drop),v);
   p.z+=.312f*v+.116f*v*sinf(2.46f*x-.08f*a.f);
   return p;
 };
 for(int j=0;j<=7;j++)for(int i=0;i<=12-(j%2);i++){
   V p=node(i,j);
   V hue=(i+(j/2))%3?hemp:linen;
   square(d,p,{},.067f,hue,j%3?linen:mulberry);
   if(j<7){
     for(int k=0;k<2;k++){
       int next=i+k-1+j%2;
       if(next<0||next>12-(1-j%2))continue;
       V q=node(next,j+1);
       for(int r=0;r<2;r++)d.tube(TWINE,6,6,[&](float t){
        return mix(p,q,t)+V{.019f*(2*r-1),-.042f*sin(pi*t),.021f*sin(tau*t+pi*r)};
       },k?hemp:hue,.024f);
     }
   }else{
     for(int k=-2;k<=2;k++){
       V q=p+V{.049f*k,-.186f-.027f*rnd(k+i),.046f*sin(k*14+a.f*.174f)};
       d.bar(TWINE,p,q,.022f,k%2?mulberry:linen,6);
     }
   }
 }
 // Sliding release hitch and weighted free end.
 V post{-3.17f,0,-1.78f};
 for(int i=0;i<2;i++)d.tube(TWINE,42,9,[&](float t){
   float x=-3.17f+.413f*t+.051f*(i*2-1)*sin(tau*t*7);
   return V{x,4.328f-(3.04f+.694f*a.tug)*t,-1.599f+.367f*t};},i?linen:mulberry,.067f);
 V hitch=post+V{.334f,2.31f-.885f*a.tug,.432f};
 square(d,hitch,rz(-.22f),.198f,linen,terracotta,23);
 if(a.f<53){
   float release=s(27,53,a.f);
   V grip=hitch+V{-.073f-2.19f*release,-.491f-.83f*release,.114f+1.79f*release};
   V elbow=grip+V{-1.021f,-.623f,.563f};
   anatom(d,CLOTH,elbow,grip,ink,.282f,.206f);
   V hand=grip+V{.066f,-.023f,.06f};
   d.ell(FLESH,hand,{.22f,.194f,.108f},copper,rz(.196f));
   for(int i=0;i<4;i++){
      V o=hand+V{.082f,.065f*(i-1.5f),.029f};
      V m=o+V{.129f,.023f,-.04f};
      V e=m+V{.019f,.006f,-.154f+.093f*release};
      anatom(d,FLESH,o,m,copper,.045f,.046f);anatom(d,FLESH,m,e,copper,.046f,.04f);
   }
   anatom(d,FLESH,hand+V{-.167f,.072f,.069f},hand+V{.023f,.183f,.112f},copper,.073f,.058f);
   d.ring(GOLD,mix(elbow,grip,.871f),orient(grip-elbow),.221f,.023f,gold,20,6);
 }
 if(!control){
  d.tube(TWINE,37,9,[&](float t){
    float r=(.261f-.201f*a.tug)*sin(pi*t);
    return hitch+V{.847f*r,1.21f*r*cosf(pi*t),r*sinf(tau*t)};},linen,.058f);
 }
 for(int i=0;i<15;i++){
   V c=post+V{.413f,1.296f-.694f*a.tug,.54f};
   d.bar(TWINE,c,c+V{.106f*bipolar(i),-.421f,.113f*bipolar(i*7)},.027f,i%3?terracotta:gold,6);
 }
}
}
namespace souk {
V trader(const Escape&a){return a.root+ry(a.twist)*Z*1.667f;}
void barrow(Stage&d,const Escape&a){
 M R=ry(a.twist);V C=a.root;
 auto cart=[&](V q){return C+R*q;};
 float speed=9.185f*a.course/.578f;
 for(float h:{-1.f,1.f}){
   V hub=cart({h*.836f,.559f,0});M B=R*rx(speed+h*1.43f*a.twist)*ry(pi/2);
   d.ring(WOOD,hub,B,.53f,.071f,wood,39,9);
   d.ring(GOLD,hub,B,.59f,.033f,rgb(0xb57a48),39,7);
   for(int j=0;j<12;j++)d.bar(WOOD,hub,hub+B*rz(tau*j/12)*X*.522f,.027f,hemp,7);
   d.ell(WOOD,hub,{.166f,.149f,.18f},tile,B,19);
   d.ell(GOLD,hub+B.z*(h*.178f),gray(.082f),gold,{},11);
   for(int j=0;j<3;j++)box(d,WOOD,cart({h*.718f,.786f+j*.139f,0}),{.052f,.058f,.721f},j%2?tile:wood,R);
   for(float k:{-1.f,1.f})box(d,WOOD,cart({.663f*h,.921f,.622f*k}),{.061f,.29f,.056f},hemp,R);
   box(d,WOOD,cart({0,.924f,.68f*h}),{.671f,.218f,.061f},tile,R);
   for(int i=0;i<7;i++){
      V q=cart({(i-3)*.184f,.938f,h*.747f});
      d.ell(MASK,q,{.078f,.086f,.022f},i%2?linen:sand,R*rz(.7f),10);
   }
 }
 d.bar(WOOD,cart({-.942f,.561f,0}),cart({.942f,.561f,0}),.079f,wood);
 box(d,WOOD,cart({0,.695f,0}),{.778f,.077f,.784f},wood,R);
 for(int j=0;j<4;j++)for(int x=0;x<5-j;x++)for(int z=0;z<5-j;z++){
   int i=x+z*5+37*j;
   V o=cart({.282f*(x-2+.5f*j),.955f+.198f*j+.018f*bipolar(i)+j*.022f*sin(a.f*.37f+i),.261f*(z-2+.5f*j)});
   d.ell(MASK,o,{.146f,.137f,.151f},i%4?rgb(0xff9021):rgb(0xdf4822),{},14,.029f);
   d.ell(CLOTH,o+V{.037f,.133f,.026f},{.044f,.016f,.093f},rgb(0x417636),ry(i*3.5f)*rx(.4f),8);
 }
 V root=trader(a);
 float cycle=(9.185f*a.course+.527f*(a.twist-.058f))/1.141f;
 V hip=root+Y*(1.032f-.211f*a.bow+.062f*cosf(tau*cycle*2));
 M body=R*rx(.231f+.539f*a.bow)*ry(.105f*sin(cycle*tau));
 V shoulder=hip+body*Y*.643f;
 for(float h:{-1.f,1.f}){
   float dt=frac(cycle+(h<0?.5f:0.f));
   float q=cycle-dt+(h<0?0.f:0.f),foot=s(.49f,1.f,dt);
   float length=1.141f*(q+.262f+foot);
   if(length>6.26f)length=6.26f+(length-6.26f)/(1+.527f/2.33f);
   V sole=road(length)+ry(sweep(length))*V{.196f*h,.049f+.239f*sinf(pi*foot),1.667f};
   V leg=hip+body.x*(.159f*h);
   V e=knee(leg,sole,.542f,.576f,R*Z);
   anatom(d,CLOTH,leg,e,ink,.164f,.121f);
   anatom(d,CLOTH,e,sole,ink,.132f,.075f);
   d.ell(WOOD,sole+R.z*.066f,{.111f,.089f,.224f},mulberry,R);
   V grip=cart({h*.426f,.933f,1.679f});
   V arm=shoulder+body.x*(.238f*h);
   d.bar(WOOD,cart({h*.563f,.677f,.071f}),grip+R.z*.197f,.041f,wood,11);
   V elbow=knee(arm,grip,.422f,.457f,-R.z+X*h*.5f);
   anatom(d,CLOTH,arm,elbow,linen,.125f,.128f);
   anatom(d,FLESH,elbow,grip,copper,.097f,.072f);
   V palm=grip+R*V{h*.014f,.017f,0};
   d.ell(FLESH,palm,{.076f,.091f,.11f},copper,R,16);
   for(int j=0;j<4;j++)d.ell(FLESH,palm+R*V{-.043f*h,-.046f,(j-1.5f)*.042f},{.052f,.067f,.025f},copper,R,10);
   d.ell(FLESH,palm+R*V{.066f*h,-.018f,.042f},{.037f,.06f,.057f},copper,R,12);
 }
 d.grid(CLOTH,36,22,[&](float u,float v){float r=.292f+.064f*cosf(tau*v)+.008f*cosf(21*u*tau);
   V q{r*sinf(tau*u),v-.221f,r*cosf(tau*u)*.76f};
   return Vertex{hip+body*q,v>.44f?mulberry:v<.34f?ink:tile,q};},true);
 for(int j=0;j<5;j++){
   V p=hip+body*V{0,.288f+.076f*j,.221f-.014f*sin(pi*j/4.f)};
   d.ell(GOLD,p,gray(.021f),gold,body,10);
 }
 for(float y:{.119f,.205f})d.grid(THREAD,25,1,[&](float u,float v){
   V q{.259f*sinf(u*tau),y+.028f*v,.201f*cosf(u*tau)};return Vertex{hip+body*q,gold,q};},true);
 d.ell(CLOTH,shoulder+body.y*.116f,{.362f,.062f,.286f},mulberry,body,21);
 d.ell(CLOTH,shoulder+body.y*.153f,{.242f,.093f,.212f},ink,body,20);
 d.ring(THREAD,shoulder+body.y*.157f,body*rx(pi/2),.219f,.016f,gold,22,6);
 V head=shoulder+body.y*.397f;
 M face=body*rx(-.16f-.341f*a.bow)*ry(-.356f*sin(a.f*.098f)-.414f*a.spin);
 anatom(d,FLESH,shoulder,head,copper,.124f,.096f);
 visage(d,head,face,copper,ebony,.889f,false,-.11f,.86f,.39f);
 for(int i=0;i<8;i++)d.ell(HAIR,head+face*V{(i-3.5f)*.039f,-.211f,.228f-.019f*abs(i-4)},{.063f,.115f+.025f*sin(i*3.f),.082f},ebony,face,12);
 for(int j=0;j<4;j++){
   M B=face*rz((j%2?1:-1)*.24f);
   d.ell(CLOTH,head+B*Y*(.162f+j*.049f),{.306f-.015f*j,.117f,.302f-.013f*j},j%2?tile:ink,B,22);
 }
 d.loft(CLOTH,25,12,[&](float t){V q=V{.279f+.084f*sinf(t*5+a.f*.129f),.18f-.742f*t,-.732f*t};
  return Vertex{head+face*q,tile,{.071f,.021f,0}};});
}
}
void sunset(Stage&d){
 using namespace souk;
 Escape a(d.frame);
 float u=s(3,63,a.f),w=s(61,130,a.f);
 V c{-1.952f+1.906f*u+.917f*w,2.374f-.693f*u-.316f*w,-1.58f+3.89f*w};
 d.view(c+V{1.641f-2.346f*u-3.19f*w,.046f+.913f*w,8.62f},c,4.27f+3.89f*u-1.09f*w,c,16,.028f*sin(a.f*.029f));
 d.sun({-.763f,.974f,1.21f},c,13.24f);
 d.key={1.32f,.829f,.427f};d.edge={.91f,.62f,.31f};d.fill=.176f;d.ambient=.29f;d.sky=rgb(0x799ad3);d.ground=rgb(0xfe7044);d.grain=2.13f;d.vignette=.56f;d.bloom=.042f;d.softness=.086f;
 d.fogColour=rgb(0xf4aa73);d.fogEnd=14.2f;d.fogStart=2.38f;d.fogAmount=.626f;d.keep=2.04f;
 d.horizon=rgb(0xffdb96);d.zenith=rgb(0x73c3c9);
 bazaar(d,a);arch(d,a);barrow(d,a);
}
