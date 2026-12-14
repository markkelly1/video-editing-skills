#pragma once
#include "flight.hpp"
V basalt=col(0x302b24),lichen=col(0x5c9438),jungle=col(0x194f2b),foam=col(0xd6eef8),river=col(0x18a3a5);
struct Gorge{
 Stage&S;
 float t;
 RNG rng{1435912};
 float bed(float z)const{return -18.f+.373f*sin(.086f*z);}
 float center(float z)const{return 3.28f*sin(.084f*z-.431f)-1.927f;}
 float boundary(float d,float z)const{
  float w=19.78f+2.32f*fbm(.106f*z,4.81f*d,3);
  w-=d>0?10.4f*bell(z,8.27f,7.22f)+6.28f*bell(z,-34.1f,9.32f):10.28f*bell(z,-12.67f,7.66f);
  return center(z)+d*w;
 }
 float height(float d,float z)const{
  float y=23.61f+3.42f*fbm(z*.081f,2.11f*d,4);
  if(d>0)y-=5.741f*bell(z,7.19f,8.4f);
  return y;
 }
 V cliff(float side,float z,float u)const{
  float upper=height(side,z);
  float x=boundary(side,z);
  float outward=18.06f*ss(.27f,.0f,u)-4.17f*ss(.619f,1.f,u);
  float y=mix(upper,bed(z)-1.86f,ss(.239f,.92f,u));
  float roughness=fbm(.184f*z,u*5.129f+73*side,4);
  float k=roughness*ss(.14f,.46f,u)*2.462f;
  k+=1.141f*fbm(.37f*z,.15f*y,3)+.582f*noise(.082f*z,.93f*y);
  float wet=side>0.f?ss(8.9f,5.94f,abs(z+30.011f)):ss(5.813f,3.893f,abs(z+58.714f));
  x+=side*(outward+(1-.771f*wet)*(k+.551f*sin(7.58f*z+.65f*y)));
  y+=roughness*.941f+3.216f*ss(.34f,.0f,u);
  return V(x,y,z);
 }
 void valley(){
  S.cast=false;
  // Receding blue ranges beyond the line of the falls.
  for(int i=0;i<3;++i){
   S.mesh(231,22,[&](float u,float v){
    float x=(u-.5f)*410.f;
    float z=-129.f-i*43.f+v*42.f;
    float y=37.f+11.4f*i+14.61f*fbm(.032f*x+19*i,v*3.4f,5)-92.f*v*v;
    return Point{V(x,y,z),jungle,V(.38f,1,.69f),ROCK};
   });
   S.mesh(167,16,[&](float u,float v){
    float z=mix(-119.f,153.f,u);
    float x=83.f+27.f*i-29.f*v;
    float y=41.f+8.26f*i+13.761f*fbm(.042f*z+137*i,v*2.41f,4)-82.f*v*v;
    return Point{V(x,y,z),jungle,V(.38f,1,.69f),ROCK};
   });
  }
  for(float d:{1.f,-1.f}){
   S.mesh(477,66,[&](float u,float v){
    V p=cliff(d,mix(-96.f,28.f,u),v);
    float amount=1-ss(.27f,.479f,v)+ss(.713f,.974f,v);
    return Point{p,basalt,V(v,d,amount),ROCK};
   });
   for(int i=0;i<411;++i){
    float z=rng.span(-97.f,25.f),t=rng.span(.054f,.287f);
    V p=cliff(d,z,t);
    float scale=rng.span(.943f,2.818f);
    canopy(p,scale*.832f);
   }
   for(int i=0;i<431;++i){
    float z=rng.span(-93.f,21.f),v=rng.span(.279f,.816f);
    if(d>0.f?(z<-22.6f&&z>-38.19f):abs(z+58.714f)<4.683f)continue;
    V p=cliff(d,z,v)-X*(d*.029f);
    float scale=rng.span(.277f,.916f)*(1.081f+.47f*noise(z*.47f,v*7));
    canopy(p,scale);
   }
   for(int i=0;i<271;++i){
    float z=rng.span(-97.f,25.f),v=rng.span(.74f,.93f);
    V p=cliff(d,z,v);
    canopy(p,rng.span(.671f,1.816f));
   }
  }
  for(int i=0;i<73;i++){
   float x=rng.span(-17.5f,-7.31f),z=rng.span(-15.12f,2.41f);
   V p=cliff(-1.f,z,rng.span(.216f,.361f));
   canopy(p,rng.span(.817f,2.296f));
  }
  S.mesh(133,286,[&](float u,float v){
   float z=mix(-131.f,28.f,v),x=center(z)+(u-.5f)*44.41f;
   V p(x,bed(z)+.17f*fbm(x*.615f,z*.38f+.88f*t,3),z);
   return Point{p,river,p,WATER};
  });
  // A horseshoe lip spans the end of the valley.
  S.mesh(218,77,[&](float u,float v){
   float x=(u-.5f)*74.f;
   float z=-88.43f+.019f*x*x+1.246f*fbm(.29f*x,6*v,4)-8.68f*ss(.223f,0.f,v);
   float y=mix(29.3f+3.279f*sin(.28f*x+.714f),-23.f,ss(.212f,.971f,v))+1.19f*fbm(.203f*x,6.172f*v,4);
   V p(x,y,z);
   return Point{p,basalt,V(v,1,ss(.371f,.17f,v)),ROCK};
  });
  for(int i=0;i<89;++i){
   float x=rng.span(-38.f,38.f);
   canopy(V(x,29.2f+3.279f*sin(.28f*x+.714f),-91.38f+.019f*x*x),rng.span(1.09f,3.09f));
  }
 }
 void canopy(V p,float scale){
  V color=mix(jungle,lichen,rng.span(.049f,.835f));
  float s=rng.r();
  V eye=S.eye.scan(p);float pad=scale*3.941f*S.eye.f/max(.01f,eye.z);
  if(eye.z<-4*scale||eye.x< -pad||eye.x>S.w+pad||eye.y< -pad||eye.y>S.h+pad){
   for(int k=0;k<20;k++)rng.r();
   return;
  }
  S.pipe(2,5,[&](float u){
   return Point{p+Y*scale*u+X*(u*.119f),basalt,.167f*scale,BARK};
  });
  for(int j=0;j<4;++j){
   V h=p+Y*scale*.889f+rng.v()*V(.622f,.47f,.56f)*scale;
   V r=V(.985f,.642f,.879f)*(scale*rng.span(.656f,1.041f));
   V c=color*rng.span(.62f,1.271f);
   S.mesh(9,6,[&](float u,float v){
    float a=u*TAU,b=(v-.5f)*PI;
    V n(cos(a)*cos(b),sin(b),sin(a)*cos(b));
    V q=h+n*r*(1+.479f*noise3(n*4.21f+p));
    return Point{q,c,n,TREE};
   });
  }
 }
 void cataract(float d,float z0,float width){
  auto spill=[&](float u,float v){
   float a=z0+width*(u-.5f)+.713f*sin(.851f*v+u*4.34f)*v+.329f*fbm(17.f*u,v*4.f-1.74f*t,2)*v;
   float y=d?height(d,a):29.68f+3.279f*sin(.28f*a+.714f);
   float dist=ss(.0f,.134f,v);
   y-=sq(v)*(y+19.86f);
   float x=d?boundary(d,a):(-88.43f+.019f*a*a);
   float horizontal=-1.483f*(1-dist)+1.173f+5.18f*v+.72f*sin(13.f*u)*v;
   horizontal+=.617f*fbm(19.13f*u,7.23f*v-2.1f*t,3)*v;
   horizontal+=.337f*fbm(a*1.36f,9.132f*v-t*2.7f,3);
   return d?V(x-d*horizontal,y,a):V(a,y,x+horizontal);
  };
  S.mesh(141,112,[&](float u,float v){
   V p=spill(u,v);
   return Point{p,foam,V(u,v,z0+width*(u-.5f)),CASCADE};
  });
  for(int i=0;i<64;++i){
   float u=rng.r();
   V q=rng.v();
   float width=rng.span(.009f,.029f);
   S.pipe(91,5,[&](float v){
    V p=spill(u,v)+q*(.137f+.595f*v);
    return Point{p,white,width*(.679f+.39f*sin(v*13.f+u*TAU-t*6)),SPRAY};
   });
  }
 }
 void build(){
  valley();
  cataract(1,-27.89f,8.661f);cataract(1,-35.377f,2.53f);
  cataract(-1,-58.714f,7.16f);
  cataract(0,-5.861f,12.539f);cataract(0,4.183f,5.021f);
  cataract(0,9.701f,1.289f);
  for(int j=0;j<309;++j){
   float x=rng.span(-22.f,19.f),y=rng.span(-15.f,29.f);
   float z=-87.46f+.019f*x*x+1.163f*fbm(.233f*x,.122f*y,2);
   canopy(V(x,y,z),rng.span(.221f,.892f));
  }
 }
};
