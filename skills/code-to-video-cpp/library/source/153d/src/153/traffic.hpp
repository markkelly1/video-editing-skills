#pragma once
#include "town.hpp"
struct Traffic:Kit{
 void tram(){
  box(Y*.571f,V(4.328f,.242f,.974f),coal,IRON);
  box(Y*1.112f,V(4.764f,.513f,1.138f),red,RED);
  box(Y*1.711f,V(4.756f,.105f,1.142f),cream);
  box(Y*2.414f,V(4.663f,.619f,.981f),cream);
  box(Y*1.919f,V(4.697f,.089f,1.138f),cream);
  box(Y*2.946f,V(4.725f,.087f,1.132f),cream);
  box(Y*1.621f,V(4.733f,.022f,1.141f),brass,CHROME);
  box(Y*.703f,V(4.733f,.031f,1.159f),brass,CHROME);
  box(Y*3.078f,V(4.829f,.087f,1.178f),red,RED);
  box(Y*3.195f,V(4.798f,.066f,1.132f),bleached);
  box(Y*3.321f,V(4.149f,.121f,.637f),iron);
  box(Y*3.449f,V(4.262f,.048f,.69f),cream);
  for(float d:{1.f,-1.f}){
   V off=Z*d;
   for(int i=-4;i<5;++i){
    V p=V(i*.982f,2.427f,d*1.113f);
    box(p-off*.094f,V(.497f,.46f,.035f),azure,GLASS);
    box(p+off*.001f+Y*.176f,V(.431f,.024f,.029f),brass,CHROME);
    for(float edge:{-1.f,1.f}){
     box(p+X*(edge*.458f)-off*.027f,V(.047f,.469f,.071f),cream);
     box(p+Y*(edge*.421f),V(.417f,.033f,.036f),bleached);
    }
    if(i%3!=0){
     V passenger=p-off*.037f+X*.051f-Y*.141f;
     ball(passenger-Y*.159f,V(.187f,.201f,.107f),colors[(i+8)%9],PERSON);
     ball(passenger+Y*.084f,V(.138f,.147f,.067f),col(0x9a643a),PERSON);
     ball(passenger+Y*.137f-X*.029f,V(.151f,.129f,.071f),coal,PERSON);
    }
    if(abs(i)==4){
     box(p-Y*1.277f+off*.051f,V(.415f,.451f,.027f),col(0x9d270b));
     box(p-Y*.604f+off*.099f,V(.027f,1.041f,.025f),iron);
     box(p-Y*1.752f+off*.081f,V(.521f,.048f,.219f),iron);
    }
   }
   for(float x:{-3.173f,-2.157f,2.157f,3.173f})wheel(V(x,.471f,.779f*d),.367f);
   for(float z:{-.547f,.547f}){
    V p=V(d*4.726f,2.414f,z);
    box(p,V(.024f,.531f,.484f),iron,IRON);
    box(p+X*d*.023f,V(.02f,.49f,.427f),navy,GLASS);
    ball(p-Y*1.283f+X*(.069f*d),V(.112f,.139f,.133f),brass,CHROME);
    ball(p-Y*1.283f+X*(.124f*d),V(.112f,.103f,.105f),V(1),BULB);
   }
   box(X*(d*4.778f)+Y*.733f,V(.107f,.104f,1.042f),iron);
   box(off*1.141f+Y*.816f,V(3.49f,.037f,.015f),cream);
   ball(off*1.139f+Y*1.246f,V(.252f,.223f,.022f),brass,CHROME);
   ball(off*1.173f+Y*1.246f,V(.176f,.162f,.022f),cream);
   rod(V(-4.701f,3.194f,1.071f*d),V(4.701f,3.194f,1.071f*d),.112f,bleached);
   for(float x:{-4.666f,4.666f}){
    V p=V(x,2.221f,d*1.133f);
    rod(p-Y*1.324f,p+Y*.692f,.039f,brass,CHROME);
   }
   for(float x:{-1.f,1.f}){
    V a=V(x*.21f-.94f,3.46f,.298f*d),b=V(x*1.096f-.94f,4.41f,.421f*d),c=V(-.94f,5.243f,.431f*d);
    rod(a,b,.048f,iron);rod(b,c,.047f,iron);
   }
  }
  rod(V(-.94f,5.269f,-.698f),V(-.94f,5.269f,.698f),.052f,coal);
  for(int i=0;i<4;++i){
   float x=1.062f+.508f*i;
   box(V(x,3.556f,0),V(.154f,.059f,.326f),bleached);
   box(V(x,3.62f,0),V(.13f,.019f,.297f),iron);
  }
 }
 void bicycle(float t){
  V rear(-.629f,.38f,0),front(.592f,.38f,0),crank(-.082f,.368f,0);
  V saddle(-.195f,1.f,0),bars(.402f,1.096f,0);
  for(V p:{rear,front}){
   hoop(p,X*.346f,Y*.346f,.041f,coal);
   hoop(p,X*.314f,Y*.314f,.016f,iron);
   ball(p,V(.068f),iron);
  }
  rod(rear,crank,.043f,red);rod(rear,saddle,.038f,red);rod(saddle,crank,.037f,red);
  rod(saddle-Y*.135f,bars-Y*.12f,.04f,red);rod(bars-Y*.12f,crank,.047f,red);
  rod(front,bars,.043f,iron);rod(bars-Z*.249f,bars+Z*.249f,.043f,iron);
  V shoulder(.166f,1.546f,.0f),head(.311f,1.739f,0);
  ball(head,V(.131f,.174f,.145f),col(0x875435),PERSON);
  ball(head+Y*.122f,V(.218f,.134f,.189f),red);
  rod(saddle,shoulder,.216f,saffron,PERSON,10);
  for(float s:{1.f,-1.f}){
   V foot=crank+V(cos(11*t)*s*.191f,sin(11*t)*s*.191f,s*.149f);
   V knee=V(.184f+.091f*s*cos(11*t),.782f+s*.136f*sin(11*t),s*.148f);
   rod(saddle+Z*.148f*s,knee,.103f,iron,PERSON);
   rod(knee,foot,.081f,navy,PERSON);
   rod(shoulder+Z*.167f*s,bars+Z*.211f*s,.07f,saffron,PERSON);
  }
 }
 void saloon(int id){
  V paint=colors[(id+9)%9];
  box(Y*.568f,V(1.697f,.312f,.768f),paint,ENAMEL);
  box(V(.083f,.865f,0),V(1.617f,.074f,.729f),paint,ENAMEL);
  box(V(-.19f,1.17f,0),V(.968f,.274f,.683f),iron,GLASS);
  box(V(-.182f,1.458f,0),V(1.012f,.065f,.701f),paint,ENAMEL);
  for(float s:{-1.f,1.f}){
   box(V(-.18f,1.128f,s*.691f),V(.031f,.246f,.028f),paint,ENAMEL);
   box(V(1.684f,.602f,s*.514f),V(.036f,.081f,.17f),white,BULB);
   box(V(-1.689f,.578f,s*.561f),V(.039f,.094f,.149f),red);
   box(X*s*1.711f+Y*.46f,V(.084f,.077f,.772f),bleached,CHROME);
   for(float x:{-1.094f,1.091f})wheel(V(x,.342f,s*.721f),.316f);
  }
 }
 void launch(){
  auto hull=[&](float u,float v,float d){
   float r=powf(max(0.f,sin(u*PI*.826f)),.681f)*(.584f+.416f*v);
   return V((u-.5f)*4.769f*(.77f+.23f*v),v*1.221f-.583f+.182f*sq(1.f-u),d*r);
  };
  for(float d:{-1.f,1.f}){
   S.mesh(41,9,[&](float u,float v){
    V p=hull(u,v,d);
    return Point{world(p),v>.76f?white:navy,p,ENAMEL};
   });
   S.pipe(49,7,[&](float u){return Point{world(hull(u,1,d)),tile,.07f,ENAMEL};});
  }
  S.mesh(23,3,[&](float u,float v){
   V p=hull(u,1,v*2-1);
   return Point{world(p),cream,p,STONE};
  });
  box(V(.173f,1.008f,0),V(.77f,.397f,.657f),white);
  box(V(.173f,1.368f,0),V(.751f,.244f,.609f),navy,GLASS);
  box(V(.173f,1.63f,0),V(.873f,.064f,.689f),saffron,ENAMEL);
  for(float s:{-1.f,1.f})for(float x:{-.581f,.24f,.898f})rod(V(x,1.17f,.628f*s),V(x,1.66f,.628f*s),.038f,white);
  rod(Y*1.622f,Y*2.373f,.041f,iron);
  hoop(V(.133f,1.759f,.016f),X*.26f,Z*.27f,.083f,red);
  box(V(1.967f,.802f,0),V(.196f,.283f,.248f),coal);
 }
};
