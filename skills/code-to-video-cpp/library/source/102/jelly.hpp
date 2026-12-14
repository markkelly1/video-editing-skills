#pragma once
#include "tissue.hpp"
namespace custard {
V blue=rgb(0x1759a4),pink=rgb(0xee527a),pale=rgb(0xfff3d9),gold=rgb(0xffcf72);
void fork(Rig b,float f){
 // Rounded solid tines segue into broad shoulders of a silver pastry fork.
 for(int j=-1;j<=1;j++){
    float x=1.081f*j;
    Rig r=b.at(X*x);
    r.d.grid(PLATE,28,37,[&](float u,float w){
      float h=1.688f*w;
      float g=1-s(.17f,.36f,h)+s(.85f,1.65f,h);
      float taper=s(.939f,1.688f,h);
      float cap=sqrtf(max(.000001f,1-sq(sat(1-h/.18f))));
      V q=xz(tau*u);
      V pt=v(spow(q.x,.76f)*(.144f+.028f*g+.217f*taper),0,spow(q.z,.75f)*(.108f+.044f*g))*cap;
      pt+=v(-j*.294f*taper,h,-.233f*taper-.071f*sinf(1.91f*h));
      return Vertex{r(pt),rgb(0x92b3cf),pt};
    },true);
    r.hose(STEEL,23,10,[&](float w){
      float h=.195f+1.456f*w;
      float taper=s(.939f,1.688f,h);
      return v(-j*.294f*taper,h,.111f+.044f*s(.85f,1.65f,h)-.233f*taper-.071f*sinf(1.91f*h));
    },.019f,rgb(0xffd281));
 }
 b.ribbon(PLATE,33,28,[&](float u){
   V c=v(.172f*u*u,1.667f+2.31f*u,-.175f-.58f*u);
   V dim=v(1.16f-.954f*s(0,.316f,u)+.193f*s(.31f,.87f,u),.157f+.022f*s(0,1,u));
   return pair{c,dim};
 },rgb(0x97b5d6));
 b.hose(BRASS,37,12,[&](float u){return v(.172f*u*u,1.741f+2.25f*u,-.029f-.606f*u);},.039f,gold);
}
void berry(Rig g,float scale){
 // A hollow red raspberry with individual satin drupelets and folded sepals.
 g.orb(MATTE,O,v(.196f,.25f,.193f)*scale,rgb(0x970524),16);
 for(int j=0;j<6;j++){
    float h=j/5.f;
    int n=10-abs(2-j);
    for(int i=0;i<n;i++){
      int seed=j*11+i;
      float theta=(i+.5f*j+.071f*bipolar(seed))*tau/n;
      float r=.218f-.124f*sq(2*h-1)-.044f*h;
      V c=Y*(.457f*h-.23f)+xz(theta)*(r+.011f*rnd(seed));
      V col=mix(rgb(0xb50225),rgb(0xff2a44),.27f+.65f*rnd(seed*47));
      g.orb(JAM,c*scale,v(.086f,.081f,.08f)*scale,col,11);
      g.hose(PORCELAIN,4,4,[&](float t){return (c+xz(theta)*(.067f+.061f*t)+Y*(.031f*sin(3*t)+.042f*t))*scale;},.003f,gold);
    }
 }
 for(int i=0;i<5;i++){
   Rig leaf=g.at(-Y*(.216f*scale),ry(tau*i/5));
   leaf.d.grid(MATTE,9,6,[&](float u,float w){
     V p=v(.33f*u,-.087f*sinf(pi*u)+.049f*u,.096f*(w*2-1)*sinf(pi*u))*scale;
     return Vertex{leaf(p),rgb(0x82a03b),p};
   });
 }
}
void sprig(Rig g,float L){
 auto shape=[&](float u,float t){
  float b=powf(max(.001f,sinf(u*pi)),.79f);
  float w=1+.05f*sinf(29*pi*u);
  return v(u*L,.278f*u+.134f*b-.069f*b*t*t,(.315f*L*w)*b*t);
 };
 g.d.grid(MATTE,54,20,[&](float u,float w){
   float t=2*w-1;
   V q=shape(u,t);
   float f=abs(frac(9*u-abs(t)*1.641f)-.5f);
   q.y+=.021f*s(.17f,.43f,f)*sin(pi*u);
   return Vertex{g(q),mix(rgb(0x236339),rgb(0x91b532),.13f+.643f*s(.45f,.157f,f)),q};
 });
 g.hose(MATTE,24,7,[&](float u){return shape(u,0)+Y*.017f;},.019f,rgb(0xc1d344),Z,.004f);
}
void breakfast(Rig g){
 g.box(TISSUE,v(0,-.104f,-1.7f),v(29,.2f,13),rgb(0xf6ebd0));
 // Hand-thrown fluted saucer and a shell-pink inner ring.
 g.lathe(PORCELAIN,O,{{.001f,0},{2.14f,0},{2.24f,.087f},{2.51f,.167f},{2.57f,.264f},{1.76f,.264f},{.001f,.264f}},pale,90);
 g.d.grid(PORCELAIN,256,18,[&](float u,float w){
   float a=u*tau,k=.5f+.5f*cosf(29*a);
   float y=.263f+.284f*sq(w)+.089f*k*w*w;
   float rad=2.24f+1.019f*w+.127f*k*w*w;
   V q=xz(a)*rad+Y*y;
   V c=mix(rgb(0xe4f6ed),rgb(0x70c3bf),s(.331f,.88f,w)*(.63f+.31f*k));
   return Vertex{g(q),c,q};
 },true);
 g.hose(BRASS,240,7,[&](float u){
   float a=tau*u,k=.5f+.5f*cosf(29*a);
   return xz(a)*(3.259f+.127f*k)+Y*(.547f+.089f*k);
 },.028f,gold,Y);
 for(int j=0;j<2;j++)g.sweep(PAINT,Y*(.267f+.021f*j),X,Z,2.39f+.144f*j,.019f,j?pink:blue,90);
 for(int i=0;i<4;i++){
   V a[]={v(-2.24f,.579f,1.033f),v(-1.84f,.54f,1.521f),v(2.335f,.633f,-.341f),v(2.364f,.534f,.277f)};
   berry(g.at(a[i],rz(2.77f+.481f*i)*rx(.312f*i)),.89f+.051f*i);
 }
 sprig(g.at(v(-2.284f,.427f,.982f),ry(.82f)*rx(.21f)*rz(.48f)),.858f);
 sprig(g.at(v(-2.028f,.381f,1.117f),ry(3.21f)*rx(.17f)*rz(.079f)),1.055f);
 sprig(g.at(v(2.26f,.373f,.19f),ry(.77f)*rx(-.29f)*rz(.45f)),.986f);
 sprig(g.at(v(2.27f,.373f,-.31f),ry(1.382f)*rx(.365f)*rz(.652f)),1.014f);
 for(int i=0;i<92;i++){
   float a=2.31f*bipolar(i*31+5)+1.58f;
   float r=2.071f+.659f*rnd(i*37+4);
   V c=xz(a)*r+Y*(.291f+.277f*sq(max(0.f,r-2.23f)));
   if(abs(c.z)<1&&abs(c.x)<2.2f)continue;
   g.box(PAINT,c,v(.094f,.036f,.037f),i%2?pink:gold,.016f,ry(i*2.67f));
 }
 // Frosted Sunday light behind the table and a vase of zinnias
 g.box(WALL,v(0,3,-7.81f),v(47,19,.3f),rgb(0x70c7cb));
 for(int i=-6;i<=6;i++){
   g.box(LIGHT,v(i*2.31f,3.91f,-7.27f),v(2.121f,6.71f,.16f),mix(rgb(0x9bede8),rgb(0xfff2bf),rnd(541*i+7)));
   g.box(WALL,v(i*2.31f,2.28f,-7.08f),v(2.31f,.19f,.21f),rgb(0xf9c697));
 }
 for(int i:{-1,1}){
   Rig vase=g.at(v(float(i)*4.18f,0,-3.817f));
   vase.lathe(PAINT,O,{{.46f,0},{.677f,.15f},{.712f,.92f},{.371f,1.79f},{.352f,2.15f},{.461f,2.19f}},rgb(0x008f9f),36);
   for(int j=0;j<12;j++){
     float k=i*399+j;
     V p=v(1.482f*bipolar(k),2.29f+1.54f*rnd(k+47),bipolar(k*12));
     vase.rod(MATTE,Y*1.202f,p,.048f,rgb(0x678832));
     Rig a=vase.at(p,ry(k)*rx(1.13f));
     a.orb(MATTE,O,v(.146f,.117f,.16f),gold,9);
     for(int n=0;n<10;n++){
       Rig h=a.at(O,ry(n*.6283f));
       h.orb(MATTE,X*.29f,v(.249f,.07f,.102f),j%2?pink:pale,8,0,rz(.17f));
     }
   }
 }
}
void gem(Rig g,Grid const& t,V c,V sz,V col,int n,int mat,float smooth){
 for(M B:{M{},M{Y,Z,X},M{Z,X,Y}})for(float k:{-1.f,1.f}){
   V normal=B.z*k;
   int u=max(3,int(n*dot(sz,B.x)+.5f)),w=max(3,int(n*dot(sz,B.y)+.5f));
   g.d.grid(mat,u,w,[&](float a,float b){
      V q=(normal+B.x*(2*a-1)+B.y*(2*b-1))*sz;
      V r=max3(-sz+gray(smooth),min3(q,sz-gray(smooth)));
      V rest=c+r+norm(q-r)*smooth;
      V p=t.sample(rest);
      return Vertex{g(p),col,rest};
   });
 }
}
void glasshouse(Rig g,Grid const& t){
 if(!control)for(int depth=0;depth<2;depth++)for(int x=0;x<11;x++)for(int y=0;y<5;y++){
    V c=v((x-5)*.36f,bottom+.361f+y*.372f,.359f-.747f*depth);
    int parity=(x+y+depth)&1;
    V color=parity?rgb(0x15328e):rgb(0xffad33);
    if(depth==1)color=parity?pink:rgb(0xedb666);
    gem(g,t,c,v(.164f,.167f,.165f),color,27,ACRYLIC,.054f);
 }
 for(int i=0;i<266;i++){
   float x=bipolar(i*394+89),y=rnd(i*71+554),z=bipolar(i*4623+56);
   V pt=v(x*2.026f,bottom+.083f+y*1.97f,z*.782f);
   float r=.007f+.033f*pow4(rnd(i*13+73));
   g.orb(CRYSTAL,t.sample(pt),v(r,r*(1+y*.37f),r),rgb(0x96efef),8);
 }
 pane(g.d);
 gem(g,t,v(0,bottom+.5f*H),v(.5f*W,.5f*H,.5f*D),rgb(0xff7394),42,JAM,.204f);
}
}
void jelly(Stage& d){
 using namespace custard;
 static Cake cake;
 float f=d.frame,arc=s(0,143,f),push=s(0,64,f),retreat=s(70,129,f);
 auto const& grid=cake.frame(int(f));
 V target=v(-.075f+.098f*arc,1.437f+.078f*push-.06f*retreat,0);
 V eye=target+v(-4.71f+9.199f*arc,2.61f+.832f*push-.97f*retreat,11.139f);
 float width=7.294f-.831f*push+.617f*retreat;
 d.view(eye,target,width,v(0,1.372f,.586f),47.18f,.039f-.081f*arc);
 d.keep=.696f;d.sun(v(-.64f,.811f,.611f),target,9.6f);
 d.sky=rgb(0x9ed9fc);d.ground=rgb(0xfdad94);d.fogColour=rgb(0xffeed2);
 d.key={1.16f,.96f,.738f};d.ambient=.455f;d.fill=.281f;d.edge={.751f,.997f,.91f};
 d.grain=1.561f;d.fogStart=1.43f;d.fogEnd=8;d.fogAmount=.35f;
 d.bloom=.045f;d.vignette=.37f;d.softness=.089f;d.exposure=.838f;d.aoStrength=.97f;
 Rig g{d};breakfast(g);fork(Pose{f}.silver(d),f);glasshouse(g,grid);
}
