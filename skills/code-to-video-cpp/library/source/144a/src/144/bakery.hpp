// A shop opening at blue hour. All exterior trim and lettering-free neon
// belong to the moving camera's world. A blind clips light from inside.
#pragma once
#include "stage.hpp"
constexpr V enamel{.028f,.123f,.154f},dark{.017f,.024f,.033f},brass{.65f,.39f,.15f},oak{.41f,.16f,.043f},linen{.77f,.69f,.48f},copper{.48f,.095f,.031f},ceramic{.38f,.42f,.46f};
float opening(float t){return 1.128f+1.472f*s(.59f,4.07f,t)+.021f*bell((t-4.16f)/.15f);}
void trim(Stage& S,V p,float x,float y,float radius,float width,V paint,int mat=PAINT){
 for(int sign:{-1,1}){
  S.box(mat,p+X*x*sign,{radius,y+radius,width},paint);
  S.box(mat,p+Y*y*sign,{x+radius,radius,width},paint);
 }
}
void lampShade(Stage& S,V p){
 S.bar(METAL,p+Y*.062f,p+Y*1.14f,.008f,dark);
 S.solid(METAL,p+Y*.022f,p+Y*.169f,.043f,brass);
 S.grid(METAL,44,15,[&](float u,float v){
  V pos=rotcircle(u)*(.034f+.136f*powf(v,1.45f))+Y*(.101f-.138f*v);
  return Vertex{p+pos,brass*.59f,pos};
 },true);
 S.ring(GLOW,p-Y*.041f,rx(pi*.5f),.167f,.008f,{1.76f,.59f,.133f});
 S.ell(LAMP,p-Y*.081f,{.067f,.097f,.067f},{21,9,2.91f},M{},32);
}
void loaf(Stage& S,V p,M R,float r,float half,int seed){
 // The scores lift at one edge, along a diagonal across each loaf.
 S.globe(PASTE,76,68,[&](V q,float u,float v){
  V d={q.x,q.z,q.y};
  d.z=spow(d.z,.97f);
  float a=d.z*3.1f+d.x*.413f,cut=abs(frac(a+.5f)-.5f);
  float gash=s(.154f,.073f,cut)*s(.12f,.42f,d.y)*s(.928f,.618f,abs(d.z));
  float rim=s(.129f,.184f,cut)*s(.25f,.169f,cut);
  float texture=.037f*noise(d*6+X*seed);
  d.y+=texture-.165f*gash;
  if(d.y<0)d.y*=.60f;
  V local=d*V{r,.99f*r,half};
  V crust=mix(V{.524f,.135f,.012f},V{.98f,.662f,.253f},gash)*(1-rim*.38f);
  return Vertex{p+R*local,crust,d+X*seed};
 });
}
void croissant(Stage& S,V p,float size){
 S.grid(PASTE,30,84,[&](float u,float v){
  float theta=(v-.5f)*2.35f;
  V a={sinf(theta),0,-cosf(theta)};
  V center=a*.144f+Z*.075f;
  float r=(.036f+.069f*powf(max(.001f,sinf(pi*v)),1.62f))*(1+.122f*sinf(v*11*pi));
  V d=center+(Y*cosf(u*tau)+a*sinf(u*tau))*r;
  V colour=mix(V{.63f,.138f,.006f},V{.91f,.326f,.038f},s(0,.16f,frac(v*5.5f)));
  return Vertex{p+d*size,colour,d};
 },true);
}
void racks(Stage& S,float t){
 S.box(WOOD,{.5f,1.37f,-1.566f},{2.35f,1.4f,.082f},oak*.245f);
 for(int i=0;i<23;i++)S.box(WOOD,{-1.65f+i*.208f,1.43f,-1.472f},{.099f,1.44f,.016f},oak*(.19f+.115f*rnd(i)));
 for(int side:{-1,1})S.box(WOOD,{.46f+side*1.92f,1.7f,-.864f},{.11f,1.2f,.7f},oak);
 for(int i=0;i<3;i++){
  float y=1.041f+.397f*i;
  S.box(WOOD,{.45f,y,-1.11f},{1.835f,.029f,.355f},oak);
  S.box(METAL,{.45f,y-.015f,-.751f},{1.835f,.025f,.012f},brass);
  if(i==2){
   for(int j=0;j<7;j++){
    float x=-1.04f+j*.32f;
    loaf(S,{x,y+.136f,-1.063f},ry(.10f*bipolar(j+45))*rx(.65f),.145f,.271f,58+j);
   }
   for(int j=0;j<4;j++){
    float x=1.287f+j*.224f;
    S.solid(GLAZE,{x,y+.031f,-.90f},{x,y+.262f,-.90f},.097f,j%2?copper*.27f:dark,-1,20);
    S.solid(METAL,{x,y+.251f,-.90f},{x,y+.279f,-.90f},.105f,brass,-1,24);
    S.bar(CLOTH,{x,y+.089f,-.90f},{x,y+.165f,-.90f},.099f,linen,22);
   }
  }else if(i==1){
   for(int j=0;j<4;j++){
    float x=-.874f+j*.887f;
    loaf(S,{x,y+.118f,-.941f},ry(pi*.5f)*rz(.72f),.136f,.435f,68+j);
    loaf(S,{x,y+.238f,-1.215f},ry(pi*.5f)*rz(.68f),.119f,.414f,28+j);
   }
  }else for(int j=0;j<9;j++)croissant(S,{-1.087f+j*.389f,y+.116f,-.976f},1.01f);
 }
 for(int j=0;j<3;j++)lampShade(S,{-.69f+1.12f*j,2.266f-.092f*(j%2),-.493f});
 for(int k=0;k<2;k++){
  float x=k==0?-.464f:1.395f;
  float z=.131f-.658f*(1-s(2.97f+.23f*k,4.81f+.23f*k,t));
  S.box(WOOD,{x,.884f,z},{.817f,.041f,.378f},oak*.74f);
  for(int sign:{-1,1}){
   S.box(WOOD,{x+sign*.807f,.949f,z},{.02f,.063f,.399f},oak*.83f);
   S.box(WOOD,{x,.941f,z+sign*.372f},{.821f,.056f,.019f},oak);
   S.bar(METAL,{x-.737f,1.013f,z+sign*.377f},{x+.737f,1.013f,z+sign*.377f},.009f,brass);
  }
  if(k==0){
   for(int j=0;j<3;j++){
    V centre={x,1.044f+j*.068f,z+.221f-j*.212f};
    loaf(S,centre,ry(pi*.5f)*rz(.68f),.152f,.776f,46+j);
   }
  }else{
   for(int j=0;j<4;j++)for(int k=0;k<3;k++)
    croissant(S,{x-.56f+j*.378f,1.042f+k*.074f,z+.258f-k*.221f},1.14f);
  }
 }
}
void neon(Stage &S,V p,float t){
 // A folded loop of gas-discharge tube hangs in the side window.
 auto knot=[&](V a,V b,V c,V d){
  S.tube(GLOW,40,11,[&](float u){return p+bez(a,b,c,d,u);},{5.9f,1.56f,.32f},.014f);
 };
 knot({-.287f,-.251f,0},{.209f,-.015f,0},{.151f,.414f,.018f},{.389f,.076f,.018f});
 knot({.389f,.076f,.018f},{.595f,-.275f,.015f},{.191f,-.265f,0},{0,-.235f,0});
 knot({0,-.235f,0},{-.191f,-.265f,0},{-.595f,-.275f,0},{-.389f,.076f,0});
 knot({-.389f,.076f,0},{-.151f,.414f,.027f},{-.209f,-.015f,.027f},{.287f,-.251f,.027f});
 for(int k:{-1,1})S.bar(METAL,p+X*(.263f*k)+Y*.18f,p+X*(.263f*k)+Y*.687f,.006f,dark);
}
void front(Stage& S,float t){
 S.box(PAINT,{-3.51f,1.42f,-.2f},{.405f,1.93f,.24f},enamel*.76f);
 S.box(PAINT,{2.866f,1.41f,-.2f},{.636f,1.98f,.24f},enamel);
 S.box(PAINT,{0,3.06f,-.1f},{3.4f,.458f,.174f},enamel);
 S.box(WOOD,{-2.349f,1.34f,-.042f},{.776f,1.34f,.069f},enamel);
 S.box(PANE,{-2.35f,1.696f,.046f},{.651f,.837f,.035f},{.21f,.137f,.092f});
 trim(S,{-2.35f,1.699f,.099f},.656f,.867f,.037f,.054f,brass,METAL);
 trim(S,{-2.35f,.414f,.029f},.585f,.287f,.026f,.031f,enamel*1.9f);
 for(int i:{-1,1}){
  S.box(PAINT,{-2.35f,1.65f+i*.516f,.134f},{.629f,.017f,.02f},enamel);
  S.box(PAINT,{-2.35f+i*.731f,1.363f,.063f},{.038f,1.363f,.121f},enamel*1.76f);
 }
 S.bar(METAL,{-1.81f,.767f,.207f},{-1.81f,1.085f,.207f},.021f,brass);
 for(float y:{.767f,1.085f})S.bar(METAL,{-1.81f,y,.078f},{-1.81f,y,.207f},.02f,brass);
 neon(S,{-2.37f,1.696f,.144f},t);
 // Deep inset panels and a stone sill.
 S.box(PAINT,{.414f,.31f,-.037f},{1.94f,.449f,.132f},enamel);
 for(int i=0;i<4;i++){
  V p={-.98f+i*.933f,.374f,.109f};
  trim(S,p,.398f,.255f,.021f,.018f,enamel*1.58f);
  trim(S,p,.351f,.218f,.006f,.009f,brass*.43f,METAL);
 }
 S.box(METAL,{.43f,.682f,.183f},{1.98f,.024f,.304f},brass*.69f);
 S.box(MATTE,{.43f,.763f,-.134f},{2.011f,.069f,.731f},ceramic);
 for(float x:{-1.48f,2.3f}){
  S.box(PAINT,{x,1.36f,-.036f},{.105f,1.502f,.213f},enamel*1.44f);
  for(float h:{.294f,.347f,2.53f,2.61f})S.box(METAL,{x,h,.007f},{.128f,.015f,.226f},brass*.68f);
  S.box(METAL,{x,1.45f,.179f},{.018f,1.41f,.021f},brass*.45f);
 }
 // Tracked rolling shutter. The bottom edge also masks the interior lamps.
 float g=opening(t);
 for(int i=0;i<23;i++){
  float y=g+.078f*i;
  if(y>2.78f)break;
  S.box(PAINT,{.409f,y,-.014f},{1.805f,.0391f,.041f},enamel*.78f);
  S.bar(METAL,{-1.392f,y-.031f,.029f},{2.214f,y-.031f,.029f},.005f,ceramic*.48f);
 }
 S.box(METAL,{.409f,g-.018f,.011f},{1.81f,.044f,.056f},brass*.44f);
 S.bar(METAL,{.207f,g+.049f,.115f},{.611f,g+.049f,.115f},.018f,brass);
 for(float x:{.207f,.611f})S.bar(METAL,{x,g+.049f,.015f},{x,g+.049f,.115f},.017f,brass);
 // Striped cotton over the pavement with stitched scallops and pearl lamps.
 for(int j=0;j<32;j++){
  V c=j%2?linen:copper;
  S.grid(CLOTH,10,11,[&](float u,float v){
   float x=-3.272f+.183f*(j+u);
   float y=v<.77f?3.02f-.38f*v:2.733f-(v-.77f)*(.47f+.29f*sinf(pi*u));
   V d={x,y,min(.936f,v*1.229f)};
   return Vertex{d,c,d};
  });
  if(j%2==0){
   V p={-3.182f+.183f*j,2.56f,.819f};
   S.bar(METAL,p,p+Y*.17f,.009f,brass);
   S.ell(LAMP,p,{.026f,.034f,.026f},{9,3.949f,1},M{},12);
  }
 }
}
