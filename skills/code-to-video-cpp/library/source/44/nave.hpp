#pragma once
#include "craft.hpp"
#include "people.hpp"
namespace nave {
using players::anatom;using players::visage;using players::finger;
const V clay=rgb(0xc65835),stucco=rgb(0xffdfa6),red=rgb(0x97281d),blue=rgb(0x215473),white=rgb(0xf5e4c8),rose=rgb(0xbd7860),shade=rgb(0x32202b),oak=rgb(0x9c5026),iron=rgb(0x443132),pine=rgb(0x184446),verdigris=rgb(0x5ba197),brass=rgb(0xc38936);
constexpr int N=19;
constexpr float pitch=pi/N;
V radial(float a){return V{sinf(a),cosf(a),0};}
void timber(Stage&d,V a,V b,float h,float w,V c){
 M B=orient(a-b,Z);box(d,WOOD,(a+b)*.5f,{h,w,len(b-a)*.501f},c,B);
}
void loggia(Stage&d,V center,float w,float h,float depth,V colour=stucco){
 box(d,STONE,center,{w,h,depth},colour);
 box(d,STONE,center+Y*h,{w+.076f,.096f,depth+.076f},white);
 int n=2+int(w*1.1f);
 for(int q=0;q<int(h*1.12f);q++){
   for(int i=0;i<n;i++){
     V p=center+V{2*w*((i+.5f)/n-.5f),h-.75f-1.41f*q,depth};
     box(d,MATTE,p,{.152f,.309f,.048f},shade);
     box(d,STONE,p-Y*.337f,{.212f,.046f,.106f},white);
     if(q==0){
       V base=p-Y*.37f+Z*.156f;
       box(d,MATTE,base,{.344f,.044f,.164f},pine);
       V accent=(int(center.x)+i)%3==0?rgb(0xd9a74f):rgb(0x1d7470);
       for(int l=-2;l<=2;l++){
         auto band=base+V{l*.148f,.877f,.057f};
         box(d,LINEN,band,{.074f,.039f,.354f},l%2?stucco:accent,rx(.33f));
       }
       box(d,MATTE,base+Y*.16f+Z*.103f,{.34f,.027f,.029f},shade);
       for(int k=-2;k<=2;k++)d.bar(MATTE,base+X*.14f*k+Z*.102f,base+X*.14f*k+Z*.102f+Y*.178f,.018f,iron,5);
       d.ell(MATTE,p+Y*.273f,{.151f,.175f,.05f},shade,{},8);
       for(float hand:{-1.f,1.f})box(d,MATTE,p+X*(.235f*hand),{.064f,.295f,.064f},pine);
     }
   }
 }
}
void city(Stage&d){
 box(d,STONE,{0,-8.15f,-.18f},{30,.13f,30},rgb(0xcd986c));
 for(int i=-15;i<=15;i++) for(int j=-3;j<=7;j++){
   box(d,i%3==1?TILE:STONE,{.864f*i,-8.f,-.884f*j},{.42f,.08f,.433f},(i+j)%2==0?rgb(0xc47849):rgb(0xf1be7a));
 }
 // Four receding belts of terracotta, with broad walls in between.
 for(int j=0;j<4;j++)for(int i=-6;i<=6;i++){
    int k=i*191+j*73;
    float x=i*3.54f+1.32f*(j%2),z=-8.7f-j*4.212f;
    float h=3.42f+1.01f*j+1.263f*bipolar(41+k);
    float w=1.522f+.157f*bipolar(k+31),v=1.798f;
    V center{x,h-8.f,z};
    V hue=mix(stucco,rgb(0xb46c47),rnd(k+38));
    if(j==0||(abs(x)<16&&j<3))loggia(d,center,w,h,v,hue);
    else box(d,STONE,center,{w,h,v},hue);
    for(float side:{-1.f,1.f}){
      V rise=V{0,.46f,0};
      V c=center+Y*h+rise+Z*((v*.5f+.058f)*side);
      M B=rx(.386f*side);
      box(d,MATTE,c,{w+.168f,.09f,v*.627f},mix(red,clay,rnd(k-13)),B);
      if(j<2)for(int r=-7;r<=7;r++){
        V a=c+B.y*.087f+X*(w*r/6.5f);
        d.bar(MATTE,a-B.z*(v*.631f),a+B.z*(v*.631f),.064f,clay,5);
      }
    }
    if(rnd(k+12)>.27f){
     V p=center+V{.78f*bipolar(k+11),h+1.195f,.5f*bipolar(k+21)};
     box(d,MATTE,p,{.149f,.54f,.202f},stucco*.77f);
     box(d,MATTE,p+Y*.537f,{.203f,.09f,.279f},clay);
    }
 }
 for(float sign:{-1.f,1.f})for(int j=0;j<4;j++){
    V base{sign*6.747f,-4.756f,-3.96f*j+3.1f};
    loggia(d,base,1.52f,3.272f,1.92f,stucco);
    M B=rz(.335f*sign);
    for(int k=-9;k<=9;k++){
      V p=base+Y*3.957f+Z*(k*.207f);
      d.bar(MATTE,p-B.x*1.722f,p+B.x*1.722f,.089f,red,6);
    }
    box(d,MATTE,base+Y*3.856f,{1.718f,.109f,1.98f},clay,B);
    V foot{sign*(4.148f+.39f*bipolar(j)), -6.f,-3.708f*j+1.3f};
    for(int r=0;r<3;r++){
      V position=foot+Z*(.74f*r)+X*(.316f*bipolar(r));
      d.ell(GRASS,position,{.456f,2.569f+.744f*bipolar(45*r+j),.452f},pine,{},14,.23f);
    }
 }
 for(int i=0;i<3;i++){
   V base=i==0?V{4,3,-10}:i==1?V{-7,1.64f,-7.6f}:V{-1,5,-18.66f};
   float r=i==0?1.476f:1.1f;
   turn(d,STONE,base,{},stucco,{{-12,r},{-1.33f,r},{-1.217f,r*1.15f},{-1.138f,r*1.15f},{-1.085f,r},{.18f,r},{.25f,r*1.11f},{.42f,r*1.11f},{.48f,r},{.48f,0}},16,.86f);
   for(int ring=0;ring<3;ring++){
      float y=-1.49f-2.38f*ring;
      d.ring(STONE,base+Y*y,rx(pi/2),r,.076f,stucco,24,6);
      d.ring(TILE,base+Y*(y-.24f),rx(pi/2),r,.116f,verdigris,24,6);
      for(int l=0;l<12;l++){
        M C=ry(l*tau/12);
        V a=base+C.z*r+Y*(y-1.45f);
        box(d,MATTE,a,{.103f,.353f,.016f},iron,C);
        d.ell(STONE,a+C.z*.012f+Y*.421f,{.174f,.076f,.122f},white,C,7);
      }
    }
   for(int j=0;j<12;j++){
     M B=ry(j*tau/12);V p=base+B.z*r-Y*.516f;
     box(d,MATTE,p,{.152f,.486f,.035f},shade,B);d.ell(MATTE,p+Y*.46f,{.151f,.21f,.049f},shade,B,9);
     d.bar(STONE,p+B.x*.217f-Y*.59f,p+B.x*.217f+Y*.745f,.073f,white,7);
   }
   float height=i==1?1.52f:1.92f;
   d.grid(METALDARK,64,18,[&](float u,float v){
     float a=tau*u,rad=r*powf(cosf(pi*.5f*v),1.1f)*(1+.018f*cosf(16*a));
     V q{rad*sinf(a),.47f+height*v,rad*cosf(a)};return Vertex{base+q,verdigris*(.89f+.094f*cosf(16*a)),q};},true);
   V p=base+Y*(height+.41f);d.ell(GOLD,p,gray(.124f),brass);
   d.bar(GOLD,p,p+Y*.894f,.0334f,brass);d.bar(GOLD,p+V{-.24f,.59f,0},p+V{.24f,.59f,0},.036f,brass);
 }
 V fount{.48f,-7.904f,-3.466f};
 turn(d,STONE,fount,{},white,{{0,1.66f},{.15f,1.73f},{.32f,1.57f},{.39f,1.697f},{.47f,1.694f},{.47f,1.502f},{.32f,1.494f},{.28f,0}},24,.74f);
 d.ell(GLAZE,fount+Y*.307f,{1.525f,.079f,1.525f},rgb(0x4aa5be),{},32);
 turn(d,STONE,fount,{},white,{{.3f,.27f},{.58f,.278f},{1.2f,.159f},{1.39f,.769f},{1.46f,.82f},{1.49f,.038f},{2,.156f},{2.173f,.016f}},24);
 for(int j=0;j<8;j++){
    V aim=ry(tau*j/8).z;
    d.tube(GLAZE,15,5,[&](float u){return fount+Y*(1.464f-1.11f*u*u)+aim*(.775f+.52f*u);},rgb(0x99d6df),.028f);
 }
 // Pigeons lift from the cloister in the wake of the hammer blow.
 for(int i=0;i<14;i++){
    float t=sat((d.frame-38-11*rnd(i*18+7))/96.f);
    float flap=.78f*sinf(.63f*d.frame+33*i);
    V p{-4.55f+9.16f*t+.93f*bipolar(i+1),-1.16f+6.83f*t+.59f*bipolar(i*22),-5.94f+1.277f*bipolar(i*3)};
    M B=ry(1.48f)*rx(-.46f);V hue=i%3?white:rgb(0x656582);
    d.ell(FUR,p,{.052f,.064f,.177f},hue,B,9);
    for(float g:{-1.f,1.f}){
      M wing=B*rz(g*flap);
      d.ell(FUR,p+wing.x*(.18f*g),{.218f,.019f,.106f},hue,wing*ry(.23f*g),8);
    }
 }
}
float weight(int i,float f){
 float delay=i==0?60.f:39.5f+(9-abs(i))*1.998f+(i<0?1.98f:0);
 float run=max(0.f,f-delay);
 float travel=min(1.f,sq(run/7.6f))-.103f*bell((run-9.1f)/1.48f)-.021f*bell((run-13.1f)/1.6f);
 return (i==0?.217f:.173f)*travel;
}
void voussoir(Stage&d,int index){
 float f=d.frame,theta=index*pitch;
 float settle=weight(index,f);
 bool key=index==0;
 float crown=sq(cosf(theta));
 V sink{-.048f*sinf(2*theta)*settle/.217f,-crown*settle,0};
 float a=pitch*.5f;
 float half=control?a: a-.0023f;
 float lo=3.098f-(key?.124f:0),hi=4.036f+(key?.115f:0);
 M R=rz(-theta);
 float width=key?.777f:.621f;
 float jolt=key?(.033f*bell((f-13)/1.67f)+.064f*bell((f-33)/1.77f)):0;
 sink.y-=jolt;
 V stone=mix(rgb(0xf4d697),rgb(0xd7965b),.42f*rnd(index+16));
 if(index%2==0)stone=mix(stone,rgb(0xbf633c),.68f);
 if(key)stone=rgb(0xf6c95c);
 if(control)stone=rgb(0xe8ba80);
 auto at=[&](float u,float radius,float z){return sink+R*(radial(u)*radius+Z*z);};
 // A full wedge is left behind the narrow projecting beds.
 auto band=[&](float a0,float r0,float z0,float a1,float r1,float z1,float hue=1.f){
   d.grid(STONE,6,1,[&](float u,float v){
     float rad=mix(r0,r1,v),angle=(2*u-1)*mix(a0,a1,v),z=mix(z0,z1,v);
     V q=radial(angle)*rad+Z*z;
     return Vertex{sink+R*q,stone*hue,q+X*(index*2.f)};});
 };
 band(half,lo,-width,half,hi,-width);
 for(float side:{-1.f,1.f}){
  float z=width-(control?0:.107f);
  band(half,side<0?hi:lo,-width,half,side<0?hi:lo,z);
  d.grid(STONE,1,1,[&](float u,float v){
     float rad=mix(lo,hi,v);V q=radial(half*side)*rad+Z*mix(-width,z,u);
     return Vertex{sink+R*q,stone*(control?1.f:.721f),q};});
  if(!control)d.grid(STONE,1,1,[&](float u,float v){
     float rad=mix(lo+u*.053f,hi-u*.063f,v);V q=radial((half-u*.013f)*side)*rad+Z*mix(z,width,u);
     return Vertex{sink+R*q,stone*.93f,q};});
 }
 if(control){band(half,lo,width,half,hi,width);return;}
 band(half,lo,width-.107f,half-.013f,lo+.053f,width);
 band(half,hi,width-.107f,half-.013f,hi-.063f,width);
 band(half-.013f,lo+.053f,width,half-.013f,hi-.063f,width);
 // Reeds and hollows turn into the intrados. A separate short tool pitch on each wedge.
 for(int i=0;i<4;i++){
   float r=i==0?lo+.102f:i==1?lo+.236f:i==2?hi-.207f:hi-.102f;
   float rad=i==1?.075f:i==3?.051f:.028f;
   d.tube(STONE,8,12,[&](float u){return at((2*u-1)*(half-.011f),r,width+.016f);},stone*(i==3?1.11f:.978f),rad,-1,R.z);
 }
 for(int i=0;i<3;i++){
   float z=(i-1)*.384f;
   float rad=i==1?.165f:.074f;
   d.tube(STONE,8,11,[&](float u){return at((2*u-1)*(half-.002f),lo,z);},stone*.95f,rad,-1,R.z);
 }
 V center=at(0,.51f*(lo+hi),width+.021f);
 float scale=key?1.277f:.841f;
 for(int k=0;k<6;k++){
   M Q=R*rz(k*tau/6);
   d.ell(STONE,center+Q.y*(scale*.115f),V{.046f,.099f,.052f}*scale,stone*1.073f,Q,10,.081f);
 }
 d.ell(STONE,center+Z*.039f,gray(scale*.061f),stone*1.11f,R,11,.062f);
 for(float side:{-1.f,1.f})for(int i=0;i<4;i++){
   float u=(half-.018f)*side;
   d.bar(STONE,at(u,.5f*(lo+hi)+.062f*(i-1.5f),width),at(u*.613f,.5f*(lo+hi)+.062f*(i-1.f),width+.006f),.014f,stone*.718f,4,.004f);
 }
}
}
namespace nave {
void scaffold(Stage&d){
 float f=d.frame;
 for(float side:{-1.f,1.f}){
   V p{side*3.58f,0,0};
   for(int i=0;i<14;i++){
    box(d,STONE,p-Y*(.244f+i*.501f),{.499f+.025f*(i%2),.247f,.629f},i%2?stucco:rgb(0xc77450));
   }
   for(int j=0;j<3;j++)box(d,STONE,p-Y*(.055f+.104f*j),{.74f-.079f*j,.052f,.836f-.083f*j},stucco);
   // Folding centring frames turn about pins at each springing.
   for(int rank=0;rank<2;rank++){
     float z=-.37f+.74f*rank+side*.091f;
     float start=35+(side<0?1:7)+rank*2.f;
     float t=sat((f-start)/32.f);
     float swing=side*(2.127f*t*t-.063f*bell((t-.92f)/.059f));
     V pivot{2.76f*side,.014f,z};
     auto point=[&](V q){V rel=q+Z*z-pivot;return pivot+rz(swing)*rel-Y*(8.6f*sq(max(0.f,(f-start-23)/31.f)));};
     auto rib=[&](float u){return radial(side*(.018f+1.548f*u))*2.838f;};
     auto brace=[&](V a,V b,float half,V hue){timber(d,point(a),point(b),half,.078f,hue);};
     for(int i=0;i<8;i++){
       float u=i/8.f,v=(i+1)/8.f;
       brace(rib(u),rib(v),.122f,oak);
       V q=point(rib(u));
       d.ell(METALDARK,q+Z*.082f,gray(.049f),iron,{},8);
     }
     brace({.048f*side,.063f,0},rib(1),.104f,oak*.8f);
     brace({.063f*side,0,0},rib(0),.107f,oak);
     brace({.063f*side,.069f,0},rib(.5f),.071f,oak*.84f);
     brace(rib(0),rib(1),.071f,oak*1.146f);
     brace(rib(.258f),{1.18f*side,0,0},.057f,oak);
     brace(rib(.729f),{.031f*side,1.151f,0},.059f,oak);
     d.bar(METALDARK,pivot+Z*.02f,pivot+.368f*side*X+Z*.02f,.064f,iron,9);
     d.ell(METALDARK,pivot+Z*.083f,gray(.099f),iron,{},14);
   }
 }
 // Lagging boards lose support in order. Each tumbles about its own displaced centre.
 for(int i=-10;i<=10;i++){
    float a=i*pi/21.f;
    float release=36.f+5*abs(sinf(a))+(i<0?0:5)+rnd(i+3)*4;
    float t=max(0.f,(f-release)/24);
    V p=radial(a)*2.961f;
    V c=p+V{-.3f*t*p.x,-6.241f*t*t,t*.25f*bipolar(i+7)};
    M B=rz(-a+t*4.483f*bipolar(i+2))*ry(3.9f*t*bipolar(i+9))*rx(t*2.94f*bipolar(i+5));
    box(d,WOOD,c,{.21f,.064f,.732f},oak*(.78f+.239f*rnd(i+5)),B);
 }
 for(int i=0;i<55;i++){
    int a=i*77;float start=41.f+rnd(a)*25;
    if(f<start)continue;
    float r=(f-start)/24.f;
    V c=radial(1.27f*bipolar(a+3))*2.931f+V{r*.53f*bipolar(a+122),-.12f*r-4.91f*r*r,.41f+.873f*r*rnd(a+11)};
    box(d,WOOD,c,{.012f,.012f,.041f+.077f*rnd(a+81)},clay,rz(11.6f*r)*rx(9.42f*r*bipolar(a+23)));
 }
}
struct Strike{V grip,axis;};
Strike mason(Stage&d,float f,bool draw=true){
 int nf=d.faces.size(),nv=d.verts.size();
 float tap=bell((f-13)/4.261f)+bell((f-33)/4.963f);
 float alarm=s(35,52,f),surge=bell((f-71)/6.41f);
 float rattled=pulse(45,57,80,108,f);
 float tilt=.339f*rattled*sinf((f-38)*.188f);
 float wipe=s(105,135,f),brow=pulse(104,117,131,141,f);
 float bend=.739f*(1-alarm)+.15f*tap+.537f*surge+.164f*wipe;
 M T=rz(tilt)*rx(bend)*ry(-.14f-.26f*rattled*sinf(f*.143f));
 float jump=.197f*bell((f-60)/5.14f);
 V middle{-.18f*tilt,4.051f-weight(1,f)+.844f-.429f*bend+jump,-.12f-.199f*bend};
 auto at=[&](V q){return middle+T*q;};
 V skin=rgb(0xbc7544),shirt=rgb(0xffdfaf),denim=rgb(0x8b3423),hide=rgb(0x562628),flag=rgb(0x187c81);
 for(float side:{-1.f,1.f}){
    V a=at({.181f*side,0,0});
    V boot{.496f*side,4.089f-weight(int(side),f),.084f*side};
    M B=rz(-.14f*side)*ry(side*.529f);
    V joint=knee(a,boot,.466f,.481f,{.612f*side,.14f,1});
    anatom(d,CLOTH,a,joint,rgb(0x263a47),.162f,.131f);
    anatom(d,CLOTH,joint,boot,rgb(0x2b4150),.126f,.089f);
    d.ell(HIDE,boot+Y*.067f,{.119f,.164f,.121f},hide,B,16);
    d.ell(HIDE,boot+B.z*.067f,{.123f,.101f,.232f},hide,B,17);
    d.ell(MATTE,boot+B.z*.061f-B.y*.072f,{.133f,.042f,.242f},shade,B,17);
    for(int i=0;i<3;i++)d.bar(HIDE,boot+B*V{-.083f,.09f,.058f+.037f*i},boot+B*V{.083f,.09f,.058f+.037f*i},.012f,oak);
 }
 auto cut=[&](float y,float r,float dep,int mat,V colour){
   lathe(d,mat,at({0,y,0}),T,4,27,colour,[&](float u){
    V q[5]={{-.054f,r*.844f,dep*.844f},{-.051f,r,dep},{0,r*1.046f,dep*1.046f},{.054f,r,dep},{.056f,r*.84f,dep*.84f}};
    return q[int(u*4+.5f)];});};
 d.ell(CLOTH,at({0,.055f,0}),{.316f,.211f,.232f},denim,T,24);
 lathe(d,LINEN,middle,T,19,31,shirt,[&](float u){
    float folds=1+.024f*sinf(tau*4*u),front=.186f+.057f*s(0,.43f,u)-.081f*s(.77f,1,u);
    float w=.26f+.079f*s(.33f,.87f,u)-.164f*s(.866f,1,u);
    return V{.857f*u,w*folds,front*folds};});
 d.grid(CLOTH,18,21,[&](float u,float v){
    float y=-.251f+.979f*v,a=(2*u-1)*(.57f+.8f*s(.66f,.18f,v));
    V q{.351f*sinf(a),y,(.297f+.123f*s(.27f,0,v))*cosf(a)+.022f*sinf(8*u+v)};
    return Vertex{at(q),denim,q};});
 cut(.143f,.313f,.284f,HIDE,hide);
 box(d,GOLD,at({0,.145f,.302f}),{.085f,.057f,.017f},brass,T);
 for(float side:{-1.f,1.f})d.bar(HIDE,at({.198f*side,.668f,.186f}),at({.191f*side,.773f,-.083f}),.045f,hide);
 V neck=at({0,.835f,0});
 d.ell(FLESH,neck,{.133f,.198f,.131f},skin,T,18);
 cut(.781f,.201f,.199f,CLOTH,flag);
 d.grid(CLOTH,17,4,[&](float u,float v){
   V q{-.12f-.714f*u,.813f+.069f*sinf(f*.22f-u*6)+(v-.5f)*(.16f-.041f*u)-.134f*u,-.082f-.31f*u-.124f*sinf(f*.132f-3*u)};
   return Vertex{at(q),flag,q};});
 V center=neck+T.y*.212f+Y*.119f;
 M H=rz(tilt*.62f)*ry(.15f*sinf(f*.133f)+.431f*rattled)*rx(.538f-.74f*rattled+.257f*surge-.429f*wipe);
 float blink=1-.95f*(bell((f-13)/1.84f)+bell((f-32)/1.64f)+bell((f-70)/2.61f)+bell((f-123)/2.39f));
 visage(d,center,H,skin,rgb(0xb7998a),1.125f,false,.82f*rattled,blink,.78f*rattled+.092f);
 for(float sign:{-1.f,1.f}){
    V hair=rgb(0xffecc4);
    for(int i=0;i<8;i++){
      float a=i*.106f;
      d.ell(HAIR,center+H*V{sign*(.081f+.162f*sinf(a*2.06f)),-.291f+.091f*a,.251f-.171f*a},{.078f,.169f-.058f*a,.106f},hair*(.78f+.233f*rnd(i*11)),H*rz(sign*(.223f+.27f*a)),13,.136f);
    }
    d.ell(HAIR,center+H*V{.057f*sign,-.325f,.252f},{.104f,.152f,.131f},hair,H*rz(-sign*.22f),14,.119f);
    d.ell(HAIR,center+H*V{.149f*sign,-.147f,.271f},{.091f,.052f,.061f},hair,H*rz(-.454f*sign),14,.078f);
    d.ring(GOLD,center+H*V{.116f*sign,-.027f,.294f},H*ry(.13f*sign),.08f,.009f,brass,22,6);
    d.bar(GOLD,center+H*V{.193f*sign,-.024f,.281f},center+H*V{.263f*sign,.027f,.042f},.008f,brass);
    d.bar(GOLD,center+H*V{.044f*sign,.001f,.302f},center+H*V{0,.009f,.329f},.008f,brass);
 }
 d.ell(CLOTH,center+H*V{-.023f,.322f,-.067f},{.335f,.234f,.354f},flag,H*rz(.174f),25,.066f);
 for(int i=0;i<4;i++){
    auto crown=H*rz(.14f-.062f*i)*rx(.18f-.123f*i);
    d.ring(CLOTH,center+H*V{-.011f,.22f+.068f*i,-.061f},crown*rx(pi/2),.302f-.005f*i,.061f,flag*(1-.067f*i),35,9);
 }
 d.ell(GOLD,center+H*V{0,.296f,.275f},{.047f,.063f,.026f},brass,H);
 d.ell(GLAZE,center+H*V{0,.296f,.298f},{.031f,.043f,.015f},red,H);
 V grip{},axis{};
 for(float side:{-1.f,1.f}){
    V shoulder=at({side*.287f,.682f,0});
    V work=side>0?V{.541f-.152f*tap,5.27f-.823f*tap,.529f}:V{-.478f,4.349f,.372f};
    V balance=shoulder+V{side*(.737f-.107f*surge),.481f*sin(.234f*f+side)+.029f,.26f+.27f*surge};
    V rest=shoulder+V{side*.096f,-.788f,.23f};
    V goal=mix(work,mix(balance,rest,s(86,107,f)),s(36,50,f));
    if(side>0)goal=mix(goal,center+H*V{-.067f,.123f,.52f},brow);
    goal=shoulder+norm(goal-shoulder)*min(.872f,len(goal-shoulder));
    V elbow=knee(shoulder,goal,.436f,.452f,{side*.452f,-.77f,-.56f});
    anatom(d,LINEN,shoulder,elbow,shirt,.158f,.109f);
    V cuff=mix(elbow,goal,.192f);
    anatom(d,LINEN,elbow,cuff,shirt*.92f,.116f,.129f);
    anatom(d,FLESH,cuff,goal,skin,.099f,.071f);
    M hand=orient(goal-elbow,T.y)*rz(side*.52f);
    if(side<0||f>=56){
      if(side>0&&brow>.01f)hand=orient(norm(mix(hand.z,V{-.843f,.41f,.032f},brow)),Y);
      finger(d,FLESH,goal,hand,side,skin,1.06f,.31f);
    }
    if(side>0){
      grip=goal;
      axis=norm(mix(V{.543f,.97f,.06f},V{-.374f,-.215f,.02f},tap));
      axis=norm(mix(axis,V{.16f,1,.18f},s(37,52,f)));
      if(f<56){
        M C=orient(axis,Z);
        d.ell(FLESH,goal-C.y*.038f,{.102f,.069f,.105f},skin,C,14);
        for(int k=-1;k<=2;k++){
          V digit=goal+C.z*((k-.5f)*.045f);
          d.tube(FLESH,9,7,[&](float u){float a=4.01f*u-.748f;return digit+C*V{.075f*cosf(a),.075f*sinf(a),0};},skin,.031f,.024f);
        }
        d.ell(FLESH,goal-C.x*.078f+C.z*.063f,{.046f,.095f,.044f},skin,C*rx(.34f),11);
      }
    }
 }
 if(!draw){d.faces.resize(nf);d.verts.resize(nv);return {grip,axis};}
 if(f<97){
   float time=max(0.f,(f-56)*.041667f);
   if(time>0){auto frozen=mason(d,56,false);grip=frozen.grip;axis=frozen.axis;}
   M rot=rz(-6.423f*time)*rx(3.74f*time)*orient(axis);
   V c=grip+V{1.671f*time,1.71f*time-5.631f*time*time,2.611f*time};
   d.bar(WOOD,c-rot.z*.203f,c+rot.z*.396f,.043f,oak,11);
   box(d,METALDARK,c+rot.z*.417f,{.159f,.099f,.084f},iron,rot);
   for(float g:{-1.f,1.f})box(d,STEEL,c+rot.z*.417f+rot.x*(g*.162f),{.017f,.102f,.087f},rgb(0x837c73),rot);
 }
 return {grip,axis};
}
}
void fallOfTruss(Stage&d){
 using namespace nave;
 float f=d.frame;
 float orbit=ease(0,143,f),dive=s(26,84,f);
 float push=s(79,142,f),bump=bell((f-14)/2.23f)+bell((f-34)/2.17f)+bell((f-66)/2.33f);
 float distance=8.036f+4.426f*s(23,55,f)-6.73f*push;
 V aim{0,4.051f-.924f*dive+1.894f*push+.09f*bell((f-60)/7)-.05f*bump,0};
 V camera=aim+V{-3.146f+6.751f*orbit,1.464f+6.914f*dive-6.122f*push,10.574f};
 d.view(camera,aim,distance,{.12f,3.954f,.109f},19-8.7f*dive+8.74f*push,.033f*sinf(orbit*pi*2.f));
 d.sun({-.74f,1,.566f},{0,2.88f,0},12.2f);
 d.key={1.227f,1.055f,.811f};d.edge={1.039f,.647f,.423f};d.sky=rgb(0x9eb7d3);d.ground=rgb(0xa0644e);
 d.ambient=.268f;d.fill=.118f;d.vignette=.428f;d.aoStrength=1.14f;d.exposure=1.027f;d.grain=2.056f;
 d.fogColour=rgb(0xe6c1a3);d.fogStart=2.5f;d.fogEnd=23.12f;d.fogAmount=.692f;
 d.zenith=rgb(0xa3ccd4);d.horizon=rgb(0xffdeac);
 city(d);scaffold(d);
 for(int i=-9;i<=9;i++)voussoir(d,i);
 mason(d,f);
}
