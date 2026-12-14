// 03a. Standing strips of French paper form linked drop coils, scrolls and eyes.
#pragma once
namespace Peacock {
constexpr int HEAD=53;
const Mat turquoise(0x3fdfc6),sky(0x64f9eb),blue(0x2759b0),dark(0x10244c),ink(0x101437),jade(0x047979),verdi(0x139f94);
const Mat copper(0xe18446,FOIL),gold(0xffcb64,FOIL),pale(0xffefb5,EDGE),coral(0xec4a4f),violet(0x842f68);
template<class FN> void curl(Workshop&A,Basis b,FN curve,int n,F width,F thick,Mat side,Mat edge){
 A.strip([&](F t){return b(curve(t));},n,b.z*(control?.005f:width),thick*len(b.x),side,edge);
}
void petal(Workshop&A,Basis b,F r,F l,F reach,F thick,Mat side,Mat edge,F bend=0,int n=30){
 curl(A,b,[&](F t){F f=t*tau,y=.5f-.5f*cosf(f);return V(r*sinf(f)*(.48f+.87f*y)+bend*y*y,l*y,0);},n,reach,thick,side,edge);
}
void roll(Workshop&A,Basis b,F radius,F height,F turns,F angle,F reach,F thick,Mat side,Mat edge,int n=45){
 curl(A,b,[&](F t){F f=angle+turns*t*tau,r=1-.91f*t;return V(sinf(f)*radius*r,cosf(f)*height*r,0);},n,reach,thick,side,edge);
}
void leafBacking(Workshop&A,Basis b,F r,F l,F bend,Mat color){
 A.grid(5,16,[&](F u,F v){
   F f=pi*v,x=2*u-1,y=.5f-.5f*cosf(f),rad=sinf(f)*(.48f+.87f*y);
   V p=b.p(x*r*rad+bend*y*y,l*y,-.04f*(1-x*x)*rad);
   V n=unit(b.z-b.x*(.18f*x));return Pt{p,n,u*r,v*l};
 },color);
}
void blade(Workshop&A,Basis B,F size,F twitch,int layer,int seed){
 // Each quill has a copper stiffener, two sprung combs and a marbled eye.
 Basis b=B.sub(O,size);
 V local=b.y;
 F width=.125f;
 bool half=layer>1;
 Mat paint=layer==1?verdi:jade;
 leafBacking(A,b.sub({0,-1.63f,-.035f}),.43f,2.42f,0,paint.scale(.77f));
 curl(A,b,[](F u){return V(.014f*sinf(pi*u),mix(-2.5f,.17f,u),.01f);},8,width,.036f,paint,gold);
 for(int i=0;i<(half?3:5);i++)for(int j:{-1,1}){
   F base= -1.86f+.25f*i,extend=.44f+.062f*i,dx=.29f+.032f*i;
   curl(A,b,[&](F u){
      return V(j*dx*(1-sq(1-u))*(1-.23f*sq(u)),base+extend*u,.016f+u*.018f);
   },8,width-.009f*i,.026f,paint,i%2?turquoise:sky);
 }
 Basis o=b.sub({0,-.93f,.034f});
 petal(A,o,.45f,1.70f,.157f,.032f,paint,turquoise,0,38);
 petal(A,o.sub({0,.13f,.034f}),.397f,1.48f,.15f,.038f,layer==2?blue:verdi,layer==1?pale:sky);
 petal(A,o.sub({0,.30f,.048f}),.326f,1.23f,.17f,.045f,copper,gold);
 petal(A,o.sub({0,.53f,.077f}),.275f,.93f,.15f,.039f,blue,turquoise);
 Basis core=b.sub({0,.20f,.115f});
 leafBacking(A,core.sub({0,-.413f,-.06f}),.279f,.74f,0,dark);
 roll(A,core,.248f,.303f,2.4f+.27f*twitch,.1f*seed+.3f*twitch,.156f,.049f,dark,layer==1?blue:rgb(0x5961ba),47);
 roll(A,core.sub({-.014f,.027f,.16f}),.097f,.12f,1.7f+.17f*twitch,.5f,.062f,.042f,ink,gold,27);
 for(int j:{-1,1}){
   Basis a=b.sub({.255f*j,-.46f,.10f});
   roll(A,a,.13f,.175f,1.47f*j,pi*j,.087f,.024f,jade,turquoise,23);
 }
}
void fan(Workshop&A,F t,F lift){
 for(int layer=0;layer<4;layer++){
   int count=17-layer*3;
   F size=1-.11f*layer;
   for(int j=0;j<count;j++){
     F u=2.f*j/(count-1)-1;
     F delay=.031f*u-.05f*abs(u)-layer*.025f;
     F k=s(.122f,.59f,t-delay);
     F ring=s(.43f,.59f,t)*expf(-3.3f*max(0.f,t-.62f));
     F pulse=ring*sinf(t*52-4.23f*u-1.25f*layer);
     F theta=.11f+1.402f*k+.047f*pulse+.018f*sinf(t*7+u);
     F az=(1.525f-.046f*layer)*u*(.38f+.62f*s(.14f,.65f,t-delay));
     az+=.012f*pulse+.016f*(1-k)*sinf(t*14+j*.77f);
     F twist=(.24f+.11f*layer)*u+.21f*pulse;
     V lateral=X,up=Y*sinf(theta)-Z*cosf(theta),forward=cross(X,up);
     V v=unit(up*cosf(az)+lateral*sinf(az));
     V x=turn(cross(v,forward),v,twist),z=cross(x,v);
     V base=V(0,.64f,-.40f)+forward*(layer*.20f)+Y*(.04f*layer);
     F reach=4.58f-1.04f*layer+.021f*rnd(834+j+46*layer)+.032f*pulse;
     V tip=base+v*reach;
     A.rod(base,tip,.035f,.025f,Mat(0x104241),6,false);
     V leaf=base+v*.5f;
     A.face(leaf-x*.01f,tip-x*.36f,tip+x*.36f,leaf+x*.01f,Mat(layer==0?0x083941:0x075456));
     F opening=s(.23f,.588f,t-delay+.055f*u-.035f*layer);
     blade(A,{tip,x*(.61f+.39f*opening+.061f*pulse),v,z},size,pulse-2.06f*(1-opening),layer,j);
   }
 }
}
void wings(Workshop&A,Basis b){
 F flare=.83f*(s(.24f,.53f,A.t)-s(.71f,.92f,A.t));
 for(int sign:{-1,1}){
   V vert=unit(b.y*.93f-b.x*((.31f+flare)*sign)),horiz=unit(b.x*.93f+b.y*((.31f+flare)*sign));
   Basis b0={b.p((.33f+flare*.42f)*sign,-.39f,.405f),horiz*.85f,vert,b.z};
   for(int j=0;j<5;j++){
     F a=(j-2)*(.175f+.115f*flare)*sign;
     V side=horiz*cosf(a)-vert*sinf(a),up=horiz*sinf(a)+vert*cosf(a);
     Basis B={b0.p(sign*(.22f-.041f*j),.018f*j,-.02f+j*.043f),side,up,b.z};
     F length=1.03f-.094f*j;
     leafBacking(A,B,.19f,length,0,blue.scale(.66f));
     petal(A,B,.194f,length,.09f,.023f,blue,j%2?turquoise:gold);
     petal(A,B.sub({0,.14f,.014f}),.13f,length-.22f,.096f,.027f,jade,turquoise);
   }
 }
}
void bird(Workshop&A,F t){
 F rise=s(.15f,.42f,t),bow=s(.72f,.837f,t)-s(.84f,.973f,t);
 F nod=.07f*peak((t-.096f)/.043f)-.043f*peak((t-.157f)/.028f);
 F bias=.42f-.61f*rise+.66f*s(.59f,.77f,t);
 F tip=.08f*cosf(t*9)-.41f*bow+nod;
 V belly={0,1.04f+.055f*rise-.084f*bow,.36f};
 Basis b={belly,ry(X,bias*.5f),Y,ry(Z,bias*.5f)};
 A.ell(b.c,b.x*.595f,b.y*.691f,b.z*.542f,blue.scale(.8f),40,23);
 // Wrapped paper thread forms the belly, with the overlap edge left bright.
 for(int i=0;i<14;i++){
   F a=(i-6.5f)*.163f,r=cosf(a),h=.696f*sinf(a);
   Mat side=Mat(mix(rgb(0x2147a8),rgb(0x10b3b8),.5f+.5f*sinf(a)));
   Basis base=b.sub({0,h,0});
   curl(A,{base.c,b.x,b.z,b.y},[&](F f){return V(.597f*r*cosf(f*tau),.547f*r*sinf(f*tau),.02f*sinf(f*tau*6));},42,.084f,.023f,side,side.scale(1.41f));
 }
 wings(A,b);
 V neck=b.p(.04f,.012f,.091f);
 V hc=neck+V(.18f+.26f*bias+.34f*bow,1.288f+.17f*rise+tip+.247f*peak((t-.188f)/.058f),.35f+.15f*bow);
 V cp=neck+V(-.081f,.54f,.052f),dq=hc+V(-.23f,-.42f,.04f);
 auto axis=[&](F q){return bezi(neck,cp,dq,hc,q);};
 auto make=[&](F u,F v){
   V up=unit(axis(v+.01f)-axis(v-.01f)),side=unit(cross(up,Z)),front=cross(side,up);
   V n=around(side,front,tau*u);
   F r=.228f+.169f*sq(1-v)+.044f*sq(v);
   return Pt{axis(v)+n*r,n,u*2,v*1.3f};
 };
 A.grid(34,27,make,Mat(0x146aa1));
 for(int i=0;i<15;i++){
   F v=(i+1)/17.f;
   Mat edge=mix(rgb(0x1bbcac),rgb(0x6599ed),v);
   A.grid(34,1,[&](F u,F f){
     F q=v+f*.08f-.051f*sq(sinf(pi*u))+.022f*cosf(u*tau*5);
     Pt p=make(u,q);p.p+=p.n*(.008f+.018f*f);return p;
   },Mat(mix(rgb(0x117994),rgb(0x2447af),v)));
   A.wire([&](F u){Pt a=make(u,v+.08f-.051f*sq(sinf(pi*u))+.022f*cosf(u*tau*5));return a.p+a.n*.026f;},36,.011f,i%5==3?gold:edge,5);
 }
 F face=-.44f+.29f*s(.12f,.33f,t)-.39f*s(.52f,.74f,t)+.45f*s(.81f,.99f,t);
 F angle=tip*.92f-.038f+.069f*sinf(t*8);
 V x=ry(rz(X,angle),face),y=ry(rz(Y,angle),face),z=ry(Z,face);
 Basis h={hc,x,y,z};
 A.ell(h.c,h.x*.402f,h.y*.338f,h.z*.31f,Mat(0x263f9d,HEAD),40,23);
 for(int count=-2;count<=2;count++){
   F a=-.38f+.32f*count+.13f*sin(7*t+count*.26f)-.19f*bow;
   V d=h.y*cosf(a)+h.x*sinf(a),e=h.x*cosf(a)-h.y*sinf(a);
   F l=.66f-.027f*abs(count);
   V root=h.p(-.08f,.21f,.006f*count);
   A.wire([&](F u){return root+d*(u*l)+e*(.06f*sinf(pi*u));},10,.013f,copper,7,.66f);
   Basis stem={root+d*(l-.16f),e,d,z};
   leafBacking(A,stem,.091f,.229f,0,dark);
   petal(A,stem,.093f,.237f,.066f,.020f,blue,gold);
   roll(A,stem.sub({0,.14f,.021f}),.061f,.07f,1.61f,pi,.06f,.022f,jade,sky,26);
 }
 for(int sign:{-1,1}){
   Basis eye=h.sub({.095f,.041f,.291f*sign});
   A.ell(eye.c-h.x*.052f,h.x*.22f,h.y*.127f,h.z*.025f,Mat(0xfffcd0),24,14);
   V p=eye.p(.027f*sinf(9*t),.034f*(peak((t-.23f)/.12f)-peak((t-.812f)/.10f)),.022f*sign);
   F blink=1-.992f*max(peak((t-.115f)/.014f),peak((t-.842f)/.017f));
   A.ell(p,h.x*.096f,h.y*(.095f*blink),h.z*.034f,Mat(0x0d1834,GLASS),22,14);
   A.ell(p+h.z*(.022f*sign),h.x*.069f,h.y*(.07f*blink),h.z*.025f,Mat(0x080827,GLASS),22,14);
   if(blink>.05f)A.ball(p+h.z*(.048f*sign)+h.x*.018f+h.y*(.032f*blink),.017f*blink,Mat(0xfffef3,LAMP,1.2f));
   V cr=eye.p(-.115f,-.125f,0);
   A.wire([&](F u){return cr-h.x*(.20f*u)+h.y*(.071f*u+.036f*sq(u))+h.z*((.018f-.108f*sq(u))*sign);},12,.016f,gold,7,.25f);
   A.wire([&](F u){return eye.p(-.29f+.31f*u,.053f+.09f*sinf(pi*u*.88f),(-.015f-.07f*sq(1-u))*sign);},17,.033f,turquoise,7,.66f);
 }
 V k=h.p(.278f,-.034f,0),e=h.p(.71f,-.13f,0),r=h.p(.454f,.088f,0),d=h.p(.398f,-.168f-.034f*bow,0);
 for(int sign:{-1,1}){
   V g=k+h.z*(sign*.146f);
   A.triangle(g,r,e,Mat(0xffce65,EDGE));A.triangle(g,h.p(.23f,.09f,0),r,copper);A.triangle(g,d,e,copper);
   A.triangle(g,h.p(.26f,-.15f,0),d,gold);
   A.wire([&](F t){return mix(g,e,t);},3,.008f,dark,5,.39f);
 }
 for(int sign:{-1,1}){
   V ankle=V(.21f*sign,.335f,.37f);
   A.rod(b.p(.17f*sign,-.38f,0),ankle,.043f,.039f,copper);
   for(int j=-1;j<=1;j++){
     A.wire([&](F u){F a=u*2.24f-.12f;return ankle+V(j*u*.16f+.045f*sign*u,-.03f-.139f*(1-cosf(a)),.137f*sinf(a));},14,.031f,gold,7,.34f);
   }
 }
}
void rose(Workshop&A,Basis b,int seed){
 roll(A,b,.21f,.21f,3.4f,.9f,.21f,.038f,coral,pale,66);
 for(int k=0;k<2;k++)for(int j=0;j<7;j++){
   F a=tau*j/7+k*.46f+seed;
   V x=around(b.x,b.y,a),y=around(b.y,-b.x,a);
   Basis p={b.c+y*(.136f+.178f*k)-b.z*(.049f*k),x,y,b.z};
   leafBacking(A,p,.178f+.08f*k,.412f+.067f*k,.098f,violet);
   petal(A,p,.179f+.08f*k,.419f+.067f*k,.228f,.047f,violet,coral,.098f);
   roll(A,p.sub({.052f,.246f,.018f}),.123f+.039f*k,.167f,1.44f,.1f,.189f,.037f,coral,Mat(0xff9b68),27);
 }
}
void garden(Workshop&A,F t){
 A.face({-23,-8,-6.61f},{23,-8,-6.61f},{23,14,-6.61f},{-23,14,-6.61f},Mat(0x4c2146,VELVET));
 // The dish and the threaded, scalloped rim sit well behind the moving fan.
 V center(0,1.64f,-5.85f);
 A.rod(center-Z*.22f,center,5.91f,5.86f,Mat(0xda7370),100);
 for(int k=0;k<3;k++){
   F r=5.84f+.25f*k;
   A.wire([&](F u){return center+around(X,Y,u*tau)*r+Z*(.026f*k);},112,k==1?.077f:.031f,gold,8);
 }
 A.face({-20,-.89f,9},{20,-.89f,9},{20,-.89f,-12},{-20,-.89f,-12},Mat(0x751b42,VELVET));
 for(int sign:{-1,1}){
   for(int j=0;j<6;j++){
     F a=.26f*j-.59f;
     V y=unit(Y*cosf(a)+X*(sign*sinf(a))),x=cross(y,Z);
     Basis b={V(5.59f*sign,-.61f,-.94f)+X*(sign*.38f*j),x,y,Z};
     leafBacking(A,b,.66f,4.1f,.32f*sign,Mat(0x214c53));
     petal(A,b,.68f,4.13f,.19f,.046f,jade,turquoise,.32f*sign);
     curl(A,b,[&](F u){return V(.32f*u*u*sign,4.04f*u,.07f);},15,.24f,.045f,jade,verdi);
     for(int k=0;k<6;k++){
       F h=.49f+k*.48f;
       for(int q:{-1,1})curl(A,b,[&](F u){return V(.32f*sq((h+.68f*u)/4.04f)*sign+.46f*q*u*s(.0f,1.28f,h),h+u*.7f,.06f);},2,.16f,.04f,jade,verdi);
     }
   }
 }
 auto perch=[&](F u){F x=(u-.5f)*17;return V(x,.159f-.035f*x*x+.008f*sinf(7*x),.365f+.018f*x*x);};
 A.wire(perch,77,.137f,Mat(0x762e39),21);
 for(int i=0;i<18;i++){
   F v=tau*i/18;
   A.wire([&](F u){return perch(u)+around(Y,Z,v+.18f*sinf(u*31))*.132f;},70,.012f,i%6==4?gold:copper.scale(.68f),5);
 }
 for(int sign:{-1,1})for(int j=0;j<6;j++){
   F d=1.34f+j*.91f;
   F a=.58f*sinf(j*2.1f)+.04f*sinf(t*5+j);
   F sz=.55f+.29f*randf(8+j+3*sign);
   V base=V(sign*d,-.12f+.16f*cosf(j*2.3f),.78f+.16f*j);
   for(int k=0;k<4;k++){
     F v=-1.08f+.75f*k+a*.42f;
     Basis leaf={base-Z*.12f,rz(X,v),rz(Y,v),Z};
     F l=.67f+.37f*randf(k+9*j);
     leafBacking(A,leaf,.21f,l,.18f,jade);
     petal(A,leaf,.22f,l,.14f,.029f,jade,sky,.18f);
     petal(A,leaf,.14f,l*.84f,.179f,.034f,verdi,turquoise,.11f);
   }
   rose(A,{base,rz(X,a)*sz,rx(rz(Y,a),-.24f)*sz,rx(Z,-.24f)*sz},j);
 }
}
}
void court(Workshop&A){
 using namespace Peacock;
 F t=A.t,k=s(.095f,.57f,t),p=s(.755f,1.f,t);
 F distance=13+3.5f*k;
 V target={.156f*(1-k),1.76f+1.10f*k+.013f*p,0};
 V pos={-3.30f+3.71f*k+1.31f*p,3.60f-.30f*k,distance};
 A.camera(pos,target,7.11f+4.98f*k-.25f*p,-.022f*(1-k));
 A.lamp({0,2,-.63f},{-.48f,.82f,.71f},15);
 A.focus-=.48f;
 A.aperture=.012f; A.bloom=.074f;
 A.aoSize=.21f;A.aoAmount=.58f;
 A.ambient={.49f,.48f,.61f}; A.key={.84f,.74f,.65f};A.rim={.22f,.21f,.28f};
 A.fog=.028f;A.fogColor=rgb(0x9c4260);
 // Cool light grazing the turned blue paper separates it from the quills.
 A.custom=[](V,V n,V view,V color,const Pix&m){
    if(m.id==HEAD)color+=V(.20f,.69f,.66f)*(s(.62f,.05f,dot(n,view))*(.79f+.19f*n.y-.12f*n.x));
    return color;
 };
 garden(A,t);fan(A,t,k);bird(A,t);
}
