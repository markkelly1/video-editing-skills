#pragma once
#include "atelier.hpp"
constexpr float seaY=-1.83f;
const V cerulean=rgb(0x1476d1),navy=rgb(0x142947),teal=rgb(0x17657c),verm=rgb(0xea3d23),brick=rgb(0xab4131),
 yellow=rgb(0xffbf38),paper=rgb(0xfff6d9),spruce=rgb(0x175f55),ivory=rgb(0xfffaea);
float opening(float f){return s(12,87,f);}
float patchOfSun(V q,float f){
   float screen=.061f*q.x-.028f*q.y+.018f*q.z+.041f*noise(q*.71f+V{0,f*.019f,2});
   return s(screen-.13f,screen+.26f,(f-42)/53);
}
float stipple(V q){
 return .617f*noise(q)+.263f*noise(q*2.51f+Z)+.12f*noise(q*5.28f);
}
float strata(float x,float y){
 return .614f*noise2(x,y)+.271f*noise2(x*2.3f,y*2.3f)+.115f*noise2(x*6.3f,y*6.3f);
}
V Stage::background(float x,float y){
 V dir=norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal});
 float f=frame,t=f/24,open=opening(f);
 if(dir.y<0){
    float d=min(192.f,(seaY-cam.eye.y)/dir.y);
    V q=cam.eye+dir*d;
    float u=q.x,v=q.z;
    float texture=.5f+.5f*strata((u-.068f*t)*.31f,v*1.71f+.27f*t);
    float ripples=noise2(u*1.46f+.241f*t,v*4.82f+.454f*t)*s(71,19,d);
    float reflection=.5f+.5f*strata(u*.083f,v*.39f);
    V body=mix(rgb(0x0097af),rgb(0x1455aa),s(.24f,.844f,reflection));
    body+=V{12,61,52}*(.41f*texture+.29f*s(.277f,.366f,ripples));
    body+=V{59,81,79}*s(.71f,.831f,texture+ripples*.169f);
    float glint=s(.717f,.891f,.831f*texture+abs(ripples)*.423f);
    float lane=bell((dir.x-.211f)/.21f);
    body+=V{387,347,225}*(glint*lane*open);
    body=mix(body,V{121,191,226},s(22,113,d));
    body=mix(mix(rgb(0x35688e),body,.48f),body,open);
    return mix(body,mix(rgb(0x708ba9),rgb(0xa1d5f3),open),s(-.0217f,.0002f,dir.y));
 }
 float trail=strata(6.63f*dir.x-t*.048f,63*dir.y+5*dir.x);
 float line=s(.348f,.768f,trail+.142f*strata(38*dir.x-t*.21f,189*dir.y))*s(.018f,.167f,dir.y);
 V sky=mix(V{158,221,246},V{29,128,219},s(-.067f,.229f,dir.y));
 sky=mix(sky,V{17,82,169},s(.083f,.473f,dir.y));
 sky=mix(sky,V{223,253,265},line*.652f);
 sky+=V{27,21,13}*(trail*.347f+bell((dir.x+.429f)/.231f));
 sky=mix(rgb(0x829ebe)*(.442f+.476f*s(.36f,-.02f,dir.y)),sky,.283f+.717f*open);
 return sky;
}
V cloudPaint(V p,V n,V cell,V uv,float f){
 float sun=opening(f);
 V brush=p*V{4.1f,5.9f,4.27f};
 float fleck=stipple(brush);
 float d=dot(n,norm(V{-.752f,1,.1f}))+.286f*fleck;
 float tint=uv.x+.112f*fleck+.144f*uv.y;
 float shadow=.552f*s(-.396f,.236f,d)+.448f*s(-.189f,-.068f,d+fleck*.39f);
 float high=s(.013f,.623f,tint);
 float lower=s(.46f,.021f,tint);
 V silver=mix(rgb(0x84abe0),rgb(0xbad1ee),.237f+.466f*high+.261f*shadow);
 silver+=V{5,6,7}*fleck;
 float lit=s(.27f,.922f,tint+.238f*d);
 V wash=mix(silver,V{259,272,293},.218f*high+.517f*lit+.227f*shadow);
 wash+=V{54,36,29}*shadow*high+V{66,57,44}*s(.242f,.413f,d)*s(.458f,.72f,tint);
 wash=mix(wash,V{113,173,225},.291f*lower);
 float scrape=stipple(p*V{1.18f,3.81f,1.61f});
 float soot=s(-.256f,-.348f,d-.184f*scrape);
 wash+=V{21,17,13}*(.721f*scrape-soot*.64f);
 float rim=s(.396f,.869f,d)*s(.081f,.577f,tint);
 wash+=V{41,19,3}*(rim*rim);
 float slate=.164f+.636f*shadow;
 V result=mix(mix(V{59,83,112},V{117,152,181},slate)+V{24,29,36}*tint,wash,.121f+.879f*sun);
 float curtain=s(.196f,-.034f,uv.x+.044f*scrape);
 return mix(result,mix(rgb(0x819abd),rgb(0xa2cef2),sun),curtain*.832f);
}
// Coarse sculptures and their lobes move together. Brush coordinates move with the cloud.
void cloudBank(Stage& d,V base,V spread,int seed){
 float drift=d.frame*.0085f;
 base.x+=drift;
 auto lobe=[&](V center,V size,int n,int seed){
   d.globe(SKY,n,max(n/2,6),[&](V q,float u,float v){
     V local=q*size;
     V uv=center+local-X*drift;
     float take=stipple(uv*1.04f)+.24f*noise(q*4.29f+Y*float(seed%13));
     V p=center+local*(1+take*.114f);
     V normal=norm(q*V{1/size.x,1/size.y,1/size.z});
     return Vertex{p,p-X*drift,{(p.y-base.y)/spread.y,q.y,0},normal};
   });
 };
 V s=spread;
 lobe(base+Y*(.27f*s.y),s*V{.877f,.281f,.687f},38,seed);
 for(int i=0;i<11;i++){
   int k=seed*101+i*17;
   float p=(i-5)/5.f;
   float high=(1-abs(p)*.742f)*(.641f+.271f*rnd(k));
   V c=base+s*V{p*.85f,high*.694f,.461f*bipolar(k+2)};
   V size=s*V{.212f+.134f*rnd(k+8),.452f*high,.496f};
   lobe(c,size,29,k);
   for(int j=0;j<7;j++){
      float a=j*1.139f+rnd(k+7);
      V b=c+size*norm(V{cosf(a),sinf(a),.213f+.796f*rnd(k+j+22)})*.947f;
      V r=size*(.201f+.243f*rnd(k+j*77));
      r.y=min(r.y,r.x*1.616f);
      if(b.y>base.y+.058f*s.y)lobe(b,r,15,k+j);
   }
 }
}
void islands(Stage&d){
 // Two chains of coastal hills sinking in the haze.
 for(int layer=0;layer<2;layer++){
   float z=-59+layer*26;
   for(int j=0;j<4;j++){
     float x=layer?(-33.518f+19.72f*j):(-43+27*j);
     float r=layer?(j==2?4.29f:9.53f):15.76f;
     float h=layer?(j==2?1.047f:3.61f):3.91f;
     d.grid(PANE,69,9,[&](float u,float v){
        float t=2*u-1;
        float a=x+t*r;
        float peak=(.993f+.417f*strata(a*.337f,j+layer*7))*(1-t*t)*h;
        V p={a,seaY+peak*powf(v,.66f),z+5.63f*(1-v)*(1-t*t)};
        return Vertex{p,mix(rgb(0x4377a6),rgb(0x85b6d7),layer?.08f:.769f),{v,t,0}};
     });
   }
 }
}
void boats(Stage&d){
 for(int i=0;i<4;i++){
    float a=i%2?1:-1;
    V p={-13.57f+i*7.47f+a*d.frame*.0162f,seaY,-22.9f-2.9f*rnd(i*3)};
    float r=i==2?1.49f:.694f;
    d.lens(PAINT,p-X*(.734f*r),p+X*(.734f*r),.104f*r,.101f*r,ivory,Y,.421f,9);
    d.lens(PAINT,p-X*(.695f*r)+Z*.039f,p+X*(.694f*r)+Z*.039f,.060f*r,.066f*r,brick,Y,.362f,9);
    d.box(PAINT,p+Y*(.138f*r),V{.341f,.076f,.085f}*r,ivory);
    d.box(INK,p+V{0,.164f,.091f}*r,V{.29f,.021f,.016f}*r,navy);
    d.box(PAINT,p+V{-.152f*a,.239f,0}*r,V{.059f,.066f,.061f}*r,verm);
    d.bar(INK,p+Y*.19f,p+Y*(r*.394f),.011f,navy);
    for(int j:{-1,1})
      d.bar(BRIGHT,p,p+V{-2.92f*a,.017f,.421f*j}*r,.049f,rgb(0xb9ffff),5,.003f);
 }
}
