#pragma once
#include "atelier.hpp"
namespace theatre{
const V ink=rgb(0x322638),auburn=rgb(0x914032),red=rgb(0xc1292e),teal=rgb(0x266365),gold=rgb(0xeea141),milk=rgb(0xffefa8),wood=rgb(0xe19a62),walnut=rgb(0x662e29),lilac=rgb(0x694860);
const V lamp={-.65f,.57f,1.70f};
float fold(float x){return -2.38f+pd(x/1.46f)*.42f;}
void backdrop(Stage&s){
 Dice q{72};
 V colours[]={rgb(0xedac76),rgb(0xf5d393),rgb(0xe88666),rgb(0xe8b887),rgb(0xe7c6ab),rgb(0xeaad87),rgb(0xb9c2ad)};
 // A hinged paper panorama, with separate roof pitches, windows and clockworks.
 s.grid(32,6,SKY,[&](float u,float v){
   float x=(u-.5f)*23.36f;return Point({x,4.1f*v-.24f,fold(x)},mix(rgb(0xffdf9c),rgb(0x528e9b),S(.26f,.82f,v)),x,v);
 });
 for(int j=0;j<17;j++){
   float x=q(-5,4),y=q(1.36f,2.8f);
   for(int k=-2;k<=2;k++)s.egg({x+.109f*k,y+q(-.05f,.04f),fold(x+.11f*k)+.067f},{q(.12f,.23f),q(.05f,.117f),.038f},rgb(0xffedb6),FOAM,12,6);
 }
 for(int j=0;j<3;j++){
  float x=-4.46f;
  for(int i=0;i<27;i++){
    float w=q(.266f,.52f),eave=q(.54f,1.34f)-j*.21f,ridge=q(.08f,.269f),z=-2.01f+j*.245f+.072f*sn(i*4);
    if(x>4.2f)break;
    float y=eave+ridge;
    bool tower=i%7==4&&j==0;
    if(tower){eave=1.54f+q(-.1f,.28f);ridge=.44f;y=eave+ridge;}
    V plaster=colours[int(q()*7)];
    V roof=q()>.47f?auburn:teal;
    Local home(s,pose({x+w*.5f,0,z},q(-.172f,.172f)));
    block(s,{0,eave*.5f,0},{w,eave,.175f},plaster,BRICK);
    plane(s,{-w*.5f,eave,.087f},{w*.5f,eave,.087f},{0,y,.087f},{0,y,.087f},plaster,BRICK,1,1);
    for(float d:{1.f,-1.f}){
      plank(s,{d*(.5f*w+.027f),eave-.012f,0},{0,y+.008f,0},.029f,.25f,roof,ARCH);
      plank(s,{d*(.5f*w+.027f),eave-.012f,.128f},{0,y+.008f,.128f},.012f,.011f,ink,ARCH);
    }
    if(tower){
       s.stick({0,y,0},{0,y+.23f,0},.006f,ink,LINE);
       plane(s,{0,y+.13f,0},{.192f,y+.101f,0},{.192f,y+.185f,0},{0,y+.23f,0},red,ARCH);
       for(int k=0;k<2;k++)s.egg({0,eave-.019f,.096f+.012f*k},{.103f-.014f*k,.103f-.014f*k,.013f},k?milk:ink,k?LAMP:LINE,20,10);
       s.stick({0,eave-.019f,.121f},{-.022f,eave+.042f,.121f},.005f,ink,LINE);
       s.stick({0,eave-.019f,.121f},{.058f,eave+.003f,.121f},.005f,ink,LINE);
    }else block(s,{-.27f*w,y-.044f,-.041f},{.051f,.144f,.054f},plaster*.86f,BRICK);
    for(int k=0;k<3&&eave-k*.219f>.197f;k++){
      for(int l=-1;l<2;l++){
       V m={l*w*.297f,eave-.144f-.219f*k-(tower?.19f:0),.097f};
       block(s,m,V(.058f,.091f,.009f),ink,LINE);
       if(q()>.35f){
        block(s,m+Z*.006f,V(.047f,.078f,.006f),milk,LAMP);
        block(s,m+Z*.011f,V(.006f,.081f,.006f),auburn,LINE);
       }
       block(s,m+V(0,-.046f,.009f),V(.077f,.011f,.02f),roof,ARCH);
      }
    }
    x+=w+.012f;
  }
 }
 for(int i=0;i<19;i++){
   float x=q(-4,4),h=q(.35f,.92f);
   s.stick({x,0,-1.21f},{x,h*.91f,-1.21f},.013f,ink,LINE);
   for(int j=0;j<3;j++)spindle(s,{x,h*(.18f+.14f*j),-1.21f},{x,h*(.78f+.13f*j),-1.21f},.106f-.017f*j,.004f,teal*(.92f+.11f*j),LEAF,12,.009f);
 }
}
void source(Stage&s){
 Local frame(s,pose(lamp));
 s.egg({0,0,0},{.154f,.149f,.184f},milk,GLINT,44,28);
 loft(s,{{-.57f,.229f,.229f},{-.538f,.224f,.224f},{-.52f,.19f,.19f},{-.499f,.184f,.184f},{-.468f,.138f,.138f},{-.45f,.105f,.105f},{-.411f,.082f,.082f},{-.381f,.057f,.057f},{-.266f,.04f,.04f},{-.23f,.076f,.076f},{-.218f,.109f,.109f},{-.174f,.123f,.123f},{-.12f,.106f,.106f},{-.115f,.082f,.082f},{-.112f,.005f,.005f}},walnut,WOOD,43);
 for(auto [y,r]:std::initializer_list<std::pair<float,float>>{{-.533f,.221f},{-.497f,.185f},{-.454f,.115f},{-.399f,.072f},{-.271f,.045f},{-.224f,.101f},{-.18f,.122f},{-.127f,.106f}})torus(s,{0,y,0},r,r,.007f,gold,GOLD);
 for(int j=0;j<21;j++){
   float a=j*tau/21;
   s.egg({.122f*cs(a),-.162f,.122f*sn(a)},{.01f,.031f,.01f},gold,GOLD,8,5,pose({},-a,0,-.11f));
 }
}
void marionette(Stage&s,float t){
 float phase=5*S(-.115f,.755f,t);
 float walk=sat(phase/5),reach=S(.37f,.887f,t);
 auto foot=[&](int k){
    float j=floorf((phase-k)*.5f)*2+k;
    float h=lin(j,j+1,phase),step=mix(max(0.f,j-1),min(4.f,j+1),smooth(h));
    return V(-.068f-.048f*step+(k?.059f:-.059f),.049f+.079f*sn(pi*h),.231f+.242f*step);
 };
 V l=foot(0),r=foot(1);
 V centre=(l+r)*.5f;centre.y=.407f+.022f*sq(sn(pi*phase));
 V axisHead=centre+V(-.067f-.014f*reach,.325f-.029f*reach,.11f*reach);
 float yawAngle=-.42f+.205f*sn(6*t);
 for(int j=0;j<2;j++){
   V shoe=j?r:l;float d=j?1:-1;
   V hip=centre+V(d*.052f,0,0),knee=hinge(hip,shoe,.207f,.192f,V(-.12f,0,1));
   s.egg(shoe+V(-.009f,-.008f,.044f),{.044f,.043f,.086f},ink,LEATHER,14,8,pose({},-.25f));
   s.egg(shoe+V(-.028f,.008f,.123f),{.023f,.022f,.027f},gold,GOLD,10,7);
   spindle(s,hip,knee,.045f,.032f,wood,WOOD,12,.013f);
   spindle(s,hip+Y*.04f,mix(hip,knee,.70f),.052f,.051f,teal,CLOTH,14,.013f);
   spindle(s,mix(hip,knee,.65f),mix(hip,knee,.72f),.054f,.053f,gold,GOLD,14);
   spindle(s,knee,shoe,.031f,.027f,red,CLOTH,14,.008f);
   for(int i=0;i<3;i++)spindle(s,mix(knee,shoe,.18f+.22f*i),mix(knee,shoe,.28f+.22f*i),.04f,.04f,milk,CLOTH,12);
   s.egg(knee,{.036f,.036f,.036f},wood,WOOD,12,7);
   s.egg(knee+X*.032f,{.009f,.013f,.013f},gold,GOLD,8,5);
 }
 V neck=axisHead-Y*.069f;
 {
  Local trunk(s,axis(centre,neck-centre,yaw(Z,yawAngle)));
  loft(s,{{-.043f,.05f,.06f},{-.032f,.114f,.109f},{.073f,.092f,.07f},{.172f,.118f,.099f},{.208f,.111f,.089f},{.239f,.049f,.052f}},red,CLOTH,38,1,.045f,8);
  loft(s,{{.05f,.101f,.083f},{.072f,.101f,.08f}},teal,SILK,27);
  torus(s,{0,.054f,0},.103f,.084f,.005f,gold,GOLD);
  for(int j=0;j<3;j++)s.egg({0,.09f+j*.044f,.096f},{.012f,.012f,.012f},gold,GOLD,9,6);
  for(int j=0;j<16;j++){
    float a=tau*j/16;
    s.egg({.088f*sn(a),.227f+.008f*sn(8*a),.087f*cs(a)},{.028f,.025f,.033f},milk,SHIRT,10,6);
  }
  spindle(s,{0,.197f,0},{0,.284f,0},.052f,.043f,wood,WOOD,15);
 }
 {
  Local skull(s,pose(axisHead,-.42f-.15f*walk,.067f+.289f*reach-.145f*S(.874f,.991f,t),.087f*sn(16*t)));
  loft(s,{{-.121f,.003f,.003f,0,.057f},{-.108f,.052f,.062f,0,.046f},{-.07f,.093f,.088f,0,.029f},{-.03f,.105f,.104f,0,.012f},{.04f,.109f,.11f},{.098f,.083f,.077f},{.114f,.001f,.001f}},wood,WOOD,31);
  s.egg({0,-.036f,.121f},{.025f,.022f,.029f},red,PETAL,15,9);
  for(float d:{-1.f,1.f}){
   s.egg({d*.044f,.002f,.105f},{.023f,.032f,.014f},milk,EYE,14,8);
   s.egg({d*.044f-.004f,-.003f,.115f},{.013f,.021f,.011f},ink,EYE,12,8);
   s.egg({d*.044f-.001f,.003f,.126f},{.004f,.005f,.003f},milk,EYE,9,7);
   s.egg({d*.075f,-.048f,.089f},{.019f,.016f,.014f},red,PETAL,12,7);
   s.egg({d*.102f,-.021f,-.009f},{.025f,.03f,.016f},wood,WOOD,10,7);
   trace(s,{d*.024f,.038f,.112f},{d*.032f,.054f,.103f},{d*.054f,.058f,.094f},{d*.069f,.033f,.082f},.004f,.001f,ink,LINE,9);
  }
  trace(s,{-.043f,-.067f,.098f},{-.014f,-.079f,.118f},{.025f,-.081f,.117f},{.051f,-.058f,.096f},.002f,.001f,auburn,LINE,11,.003f);
  for(int i=0;i<14;i++){
    float a=tau*i/14;
    s.egg({.088f*cs(a),.027f+.043f*sn(a),.088f*sn(a)-.009f},{.034f,.047f,.037f},ink,HAIR,10,6);
  }
  loft(s,{{.065f,.119f,.124f},{.096f,.122f,.124f},{.14f,.105f,.104f,0,-.02f},{.207f,.065f,.056f,0,-.066f},{.234f,.032f,.042f,0,-.132f},{.221f,.003f,.003f,0,-.183f}},teal,CLOTH,26);
  torus(s,{0,.073f,0},.123f,.128f,.013f,red,SILK);
  s.egg({0,.213f,-.179f},{.033f,.036f,.033f},gold,GOLD,11,6);
 }
 for(float d:{-1.f,1.f}){
   V shoulder=centre+V(-.057f-.046f*reach+d*.088f,.164f,.034f*d+.124f*reach);
   bool press=d>0;
   V outward=unit(V(-.213f+.029f*sn(11*t+1),0,-1));
   V dst=lamp+outward*.207f-Y*(.104f+.005f*sn(15*t));
   V wrist=shoulder+V(d*.093f,-.354f,.14f*sn(phase*pi)*d);
   if(press)wrist=mix(wrist,dst,reach)+Y*(.144f*sn(pi*reach))-X*.132f*sn(pi*reach);
   else wrist+=V(-.037f*reach,.129f*reach,-.215f*reach);
   V elbow=hinge(shoulder,wrist,.27f,.243f,V(d*.31f,-1,-.47f));
   for(V p:{shoulder,elbow,wrist})s.egg(p,{.034f,.034f,.034f},wood,WOOD,12,7);
   spindle(s,shoulder,elbow,.048f,.04f,red,CLOTH,15,.018f);
   spindle(s,elbow,wrist,.031f,.021f,wood,WOOD,15,.007f);
   s.egg(elbow+X*.034f,{.007f,.014f,.014f},gold,GOLD,9,6);
   spindle(s,mix(elbow,wrist,.67f),wrist,.04f,.045f,teal,CLOTH,14);
   spindle(s,mix(elbow,wrist,.91f),wrist,.05f,.05f,gold,GOLD,14);
   V target=unit(wrist-elbow),up=press?unit(mix(target,Y,reach)):target;
   V normal=press?unit(mix(Z,-outward,reach)):Z;
   {
    Local palm(s,axis(wrist,up,normal));
    float size=press?1:.72f;
    Local palmScale(s,scale({},size));
    loft(s,{{-.009f,.026f,.018f},{.018f,.051f,.022f},{.068f,.066f,.022f},{.095f,.057f,.018f},{.099f,.02f,.013f}},wood,WOOD,24);
    for(int i=0;i<4;i++){
      float j=i-1.5f;
      V base={j*.029f,.088f,0},tip={j*(.038f+.012f*reach),.172f-.012f*abs(j)+.004f*sn(24*t+i),.026f-.009f*abs(j)};
      trace(s,base,base+Y*.038f,tip-Y*.026f-Z*.016f,tip,.014f,.009f,wood,WOOD,11);
      s.egg(tip,{.009f,.011f,.009f},wood,WOOD,9,6);
    }
    trace(s,{-.048f,.023f,0},{-.071f,.022f,.014f},{-.106f,.052f,.02f},{-.11f,.088f,.01f},.019f,.012f,wood,WOOD,11);
   }
   for(V m:{wrist,shoulder})s.stick(m,m+V(d*.257f,2.19f,-.113f),.0013f,walnut,CORD,5);
 }
}
struct Wash{
 Stage&s;int W,H;
 vector<float> mask,tmp;
 Wash(Stage& s,int end):s(s),W(s.control?s.w:s.w/2),H(s.control?s.h:s.h/2),mask(W*H),tmp(W*H){
   int N=s.control?1:21;
   
   int vertices=std::max({s.tri[end-1].a,s.tri[end-1].b,s.tri[end-1].c})+1;
   vector<Vertex> rest(s.verts.begin()+vertices,s.verts.end());
   vector<V> points(W*H);
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
     auto h=s.hits[(y*(s.H/H))*s.W+x*(s.W/W)];
     if(h.t>=end)points[x+y*W]=s.surface(h).p;else points[x+y*W]=lamp+Z;
   }
   s.endTri=end;
   s.verts.resize(vertices);
   for(int j=0;j<N;j++){
     float a=j*2.3999632f,r=.0103f*sqrt(j/float(N));
     V light=lamp+V(r*cs(a),r*sn(a),0);
     s.shadows(s.control?1376:331,light,light-Z,.358f);
     s.raster<true>();
     for(int i=0;i<W*H;i++){
      V p=points[i]-light;if(p.z>-.05f)continue;
      float z=-1/p.z;
      int x=s.LS*(.5f+.358f*p.x*z),y=s.LS*(.5f-.358f*p.y*z);
      if(x>=0&&x<s.LS&&y>=0&&y<s.LS&&s.shadow[x+y*s.LS]>z)mask[i]+=1.f/N;
     }
   }
   s.verts.insert(s.verts.end(),rest.begin(),rest.end());
   if(!s.control){
    int r=clamp(int(s.w*.00186f),1,3);
    for(int j=0;j<3;j++){
     for(int y=0;y<H;y++)for(int x=0;x<W;x++){
       float v=0; for(int u=-r;u<=r;u++)v+=mask[y*W+clamp(x+u,0,W-1)];
       tmp[y*W+x]=v/(2*r+1);
     }
     for(int y=0;y<H;y++)for(int x=0;x<W;x++){
       float v=0; for(int u=-r;u<=r;u++)v+=tmp[clamp(y+u,0,H-1)*W+x];
       mask[y*W+x]=v/(2*r+1);
     }
    }
   }
 }
 float read(int x,int y){
  float u=x*float(W)/s.W,v=y*float(H)/s.H;int i=min(W-2,int(u)),j=min(H-2,int(v)),k=i+j*W;
  return mix(mix(mask[k],mask[k+1],u-i),mix(mask[k+W],mask[k+W+1],u-i),v-j);
 }
};
void run(Stage&s){
 float t=s.t,q=S(0,1,t);
 s.cam=View(s.W,s.H,{2.18f+.96f*q,1.32f-.11f*q,4.99f-.474f*q},{-.18f-.186f*q,.75f+.019f*q,.02f},1.195f);
 marionette(s,t);
 int end=s.tri.size();
 backdrop(s);
 plane(s,{-8,0,-4},{8,0,-4},{8,0,3},{-8,0,3},walnut,GROUND,6,7);
 int bg=s.tri.size();
 source(s);
 s.raster<false>();
 Wash wash(s,end);
 s.develop([&](Surface a,int x,int y){
   V p=a.p,n=a.n,c=a.c;V L=lamp-p;
   float dist=len(L),l=dot(n,unit(L)),top=dot(n,unit(V(.61f,.68f,-.24f)));
   int tri=s.hits[x+y*s.W].t;
   if(tri>=end&&tri<bg){
     float u=p.x*5.5f+p.z,v=p.y*6.5f+p.z;
     float paper=n2(u,v)+.5f*n2(u*5,v*5);
     c*=.897f+.102f*S(-.49f,.3f,l)+.093f*paper;
     if(a.mat==LAMP)c=milk*1.1f;
     if(a.mat==GROUND){
       float seam=pd(p.z*4);
       c=mix(rgb(0x582835),rgb(0xe4824e),S(2.1f,.36f,dist));
       c*=1-.52f*g(len(V(p.x-lamp.x,0,p.z-lamp.z)),0,.255f);
       c*=.94f+.078f*randpm(int(p.z*4),19)+.041f*n2(p.x*4,p.z*147)-.52f*S(.018f,.004f,seam);
     }
     float cover=wash.read(x,y);
     if(s.control)return mix(c,c*.27f,cover);
     cover=sat(cover+.028f*paper);
     float pool=0,tide=0;
     for(float f:{.091f,.29f,.49f,.715f,.89f}){
       pool+=.181f*S(f-.017f,f+.015f,cover);
       tide+=.18f*g(cover,f+.018f,.02f);
     }
     V pigment=mix(rgb(0x686a94),rgb(0x202945),S(.25f,.94f,cover));
     c=mix(c,pigment*.67f+c*V(.091f,.15f,.21f),pool);
     return c*(1-tide);
   }
   if(a.mat==GLINT)return mix(rgb(0xff952c),rgb(0xfff0a9)*1.22f,S(.027f,.75f,dot(a.n,a.view)));
   float light=.51f+.24f*S(-.23f,.53f,top)+.61f*S(-.21f,.81f,l);
   c*=light;
   c+=V(58,28,8)*pos(l)*S(1.25f,.14f,dist);
   if(a.mat==GOLD)c+=V(143,108,41)*S(.84f,.96f,dot(n,unit(unit(L)+a.view)));
   if(a.mat==WOOD)c*=.96f+.054f*sn(178*a.v+3*sn(43*a.u));
   return mix(c,ink,rim(s,x,y,2,.010f)*.56f);
 });
 auto bloom=s.blur(s.color,max(3,s.w/59),2);
 for(int i=0;i<int(s.color.size());i++)s.color[i]+=V(64,35,11)*S(197,263,luma(bloom[i]));
 tooth(s,6.1f,4.11f,.194f);
}
}
