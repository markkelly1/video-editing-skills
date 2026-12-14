#pragma once
#include "film.hpp"
namespace night{
constexpr float width=2.06f, high=3.84f, end=-16.15f, bay=3.49f, lamp=2.12f;
enum Material{WALL=3, OAK, BLACK, LEAF, BRASS, GLASS, BULB, PLASTER, DOOR, HINGE, COLD, CLOTH, HAIR, SHADE, CHAIN};
struct Hall{
 Frame& f;
 float t,open,progress,dress;
 bool negative=false;
 V normal(V n,int mat){return n*float(mat==CLOTH?84:mat==HAIR?59:mat);}
 V P(V p){return {p.x,negative?-p.y:p.y,p.z};}
 void face(V p,V a,V b,V n,int mat){f.face(P(p),P(a),P(b),normal(n,mat));}
 void panel(V p,V a,V b,V c,int mat){
   for(float k:{-1.f,1.f}){
    face(p+k*a,b,c,norm(a)*k,mat);face(p+k*b,c,a,norm(b)*k,mat);face(p+k*c,a,b,norm(c)*k,mat);
   }
 }
 void box(V p,float a,float b,float c,int mat){panel(p,X*a,Y*b,Z*c,mat);}
 void ball(V p,V a,V b,V c,int mat,int n=14){
  f.ball(P(p),P(a),P(b),P(c),[&](V,V n){return normal(P(n),mat);},n,n*3/4);
 }
 void tube(V p,V q,float r,float h,int mat,int n=14){
  f.tube(P(p),P(q),r,h,[&](V,V n,float){return normal(P(n),mat);},n);
 }
 void fillet(V p,V a,V b,V n,float w,float h,int mat){
   V u=norm(a)*w,v=norm(b)*w;
   for(float k:{-1.f,1.f}){
     panel(p+a*k,u,b+v,n*h,mat);
     panel(p+b*k,a-u,v,n*h,mat);
   }
 }
 void door(V p,V right,V n,float w,float h){
  panel(p,right*w,Y*h,n*.049f,DOOR);
  for(float sign:{-1.f,1.f}){
    for(int j=0;j<3;j++){
     float f=j==0?-.687f:j==1?-.008f:.64f;
     float a=j==0?.23f:j==1?.36f:.218f;
     V c=p+Y*(h*f)+n*.05f+right*(.456f*sign*w);
     fillet(c,right*(w*.36f),Y*(h*a),n,.016f,.025f,BLACK);
     fillet(c+n*.008f,right*(w*.325f),Y*(h*a-.024f),n,.009f,.018f,LEAF);
     panel(c+n*.004f,right*(w*.272f),Y*(h*a-.057f),n*.012f,OAK);
    }
  }
  V handle=p+right*(.792f*w)+n*.064f-Y*(h-.997f);
  panel(handle,right*.042f,Y*.123f,n*.009f,BRASS);
  tube(handle,handle+n*.07f,.023,.019,BRASS);
  ball(handle+n*.078f,right*.047,Y*.041,n*.038,LEAF);
  ball(handle-Y*.065f+n*.011f,right*.011,Y*.016,n*.006,BLACK,9);
 }
 void jamb(V p,V right,V n,float w,float h){
  for(float k:{-1.f,1.f}){
   V j=p+k*right*w;
   panel(j,right*.069f,Y*h,n*.094f,BLACK);
   panel(j+right*(k*.079f),right*.036f,Y*h,n*.069f,OAK);
   panel(j+right*(k*.057f)+n*.091f,right*.01f,Y*h,n*.012f,BRASS);
   for(float y:{.14f,.23f,1.92f}){
    float h0=y*h;
    panel(j+Y*(h0-h),right*.096f,Y*.044f,n*.11f,OAK);
   }
  }
  panel(p+Y*h,right*(w+.135f),Y*.069f,n*.113f,BLACK);
  panel(p+Y*(h+.113f),right*(w+.183f),Y*.063f,n*.139f,OAK);
  panel(p+Y*(h+.043f)+n*.114f,right*(w+.154f),Y*.012f,n*.012f,LEAF);
  panel(p+Y*(h+.202f),right*(w+.212f),Y*.024f,n*.165f,BLACK);
  panel(p+Y*(h+.155f),right*(w+.214f),Y*.011f,n*.16f,BRASS);
 }
 void shade(V p,float r,float h){
   tube(p-Y*h,p+Y*h,r*1.15f,r*.77f,SHADE,30);
   for(float k:{1.f,-1.f}){
    float w=k>0?r*.79f:r*1.17f;
    tube(p+Y*(k*h-.009f),p+Y*(k*h+.009f),w,w,BRASS,30);
   }
   ball(p,X*(r*.741f),Y*(h*.87f),Z*(r*.741f),BULB,18);
 }
 void sconce(V p,V n){
  ball(p,n*.063f,Y*.183f,Z*.086f,BRASS);
  V arm=p+n*.239f;
  tube(p-Y*.097f,arm-.021f*Y,.023,.019,LEAF);
  tube(arm-Y*.171f,arm+Y*.166f,.017,.012,BRASS);
  ball(arm-Y*.174f,n*.036f,Y*.058f,Z*.036f,LEAF);
  ball(arm+Y*.062f,n*.038f,Y*.036f,Z*.038f,LEAF);
  shade(arm+Y*.211f,.117f,.126f);
 }
 void pendant(V p){
  tube(p,p-Y*.487f,.011,.013,CHAIN);
  tube(p-Y*.106f,p-Y*.153f,.13,.108,BRASS);
  V a=p-Y*.486f;
  tube(a,a-Y*.283f,.041,.084,BRASS);
  ball(a-Y*.413f,X*.05,Y*.101,Z*.05,LEAF);
  for(int i=0;i<7;i++){
   float phi=i*TAU/7;
   V d(cosf(phi),0,sinf(phi));
   V b=a+d*.336f-Y*.339f;
   tube(a-Y*.216f,b,.018,.013,BRASS);
   tube(b,b+Y*.11f,.014,.017,BRASS);
   ball(b+Y*.219f,X*.044,Y*.105,Z*.044,BULB,15);
   ball(b+Y*.125f,X*.065,Y*.021,Z*.065,LEAF);
   ball(b-Y*.048f,X*.022,Y*.057,Z*.022,GLASS,8);
  }
 }
 void set(){
  float length=23;
  V middle(0,high*.5f,end+length*.5f);
  face(middle+Y*high*.5f,X*width,Z*(length*.5f),-Y,PLASTER);
  for(float sign:{-1.f,1.f}){
   V n=-X*sign;float a=width*sign;
   face(middle+X*a,Y*high*.5f,Z*(length*.5f),n,WALL);
   auto strip=[&](float y,float h,float w,int m){
    box(middle+X*a+Y*(y-high*.5f),w,h,length*.5f,m);
   };
   strip(.52,.52,.021,OAK);strip(.068,.068,.071,BLACK);
   strip(.143,.017,.055,LEAF);strip(.197,.014,.048,OAK);
   strip(1.07,.038,.052,BLACK);strip(1.133,.032,.094,OAK);strip(1.178,.016,.089,BRASS);
   strip(3.48,.051,.046,OAK);strip(3.568,.039,.103,LEAF);strip(3.716,.105,.126,OAK);
   strip(3.814,.028,.23,BLACK);
   for(int j=0;j<6;j++){
    float z=end+(j+.07f)*bay;
    for(int l=0;l<6;l++){
     V centre(a,.632f,z+bay*l/6);
     fillet(centre+n*.044f,Z*.234f,Y*.36f,n,.016,.014,BLACK);
     fillet(centre+n*.049f,Z*.206f,Y*.328f,n,.007,.009,BRASS);
    }
    if(z<f.eye.z+.76f){
     V a0=V(a,1.321f,z+bay*.396f)+n*.059f;
     door(a0,Z,n,.551f,1.31f);
     jamb(a0+n*.013f,Z,n,.583f,1.32f);
     sconce(V(a,lamp-.211f,z+bay*.856f)+n*.011f,n);
    }
    V j0=V(a,high*.5f,z)+n*.03f;
    panel(j0,Z*.13f,Y*(high*.5f),n*.068f,OAK);
    panel(j0+n*.068f,Z*.092f,Y*(high*.5f),n*.044f,BLACK);
    panel(j0+n*.112f,Z*.036f,Y*(high*.5f),n*.014f,LEAF);
    for(float sy:{.07f,.174f,1.122f,3.36f,3.492f}){
     box({a,sy,z},.181,.041,.173,BLACK);
     box({a,sy+.056f,z},.161,.015,.182,BRASS);
    }
   }
  }
  for(int j=0;j<6;j++){
   float z=end+(j+.07f)*bay;
   box({0,high-.073f,z},width,.073,.137,BLACK);
   box({0,high-.155f,z},width,.014,.095,LEAF);
   if(j%2==0)pendant({0,high,z+bay*1.03f});
   for(float u:{-1.f,1.f}){
    box({u*.749f,high-.04f,z+bay*.5f},.034,.04,bay*.5f,OAK);
    box({u*.749f,high-.082f,z+bay*.5f},.016,.011,bay*.5f,BRASS);
   }
  }
  float doorH=3.08f,doorW=1.118f;
  for(float a:{-1.f,1.f}){
   V p{a*(width+doorW)*.5f,high*.5f,end};
   face(p,X*((width-doorW)*.5f),Y*high*.5f,Z,WALL);
   face(p+Y*(.586f-high*.5f)+Z*.01f,X*((width-doorW)*.5f),Y*.586f,Z,OAK);
   float ang=open*(a>0?1.43f:1.84f)+.045f*sinf(t*14.9f)*open;
   V n=Z.ry(a*ang),right=X.ry(a*ang)*(-a);
   V hinge{doorW*a,doorH*.5f+.037f,end-.04f};
   door(hinge+right*(doorW*.497f),right,n,doorW*.496f,doorH*.5f);
  }
  face({0,(high+doorH)*.5f,end-.018f},X*doorW,Y*((high-doorH)*.5f),Z,OAK);
  jamb({0,doorH*.5f,end+.064f},X,Z,doorW,doorH*.5f);
  face({0,3,end-2.2f},X*4,Y*3,Z,COLD);
  face({0,high*.5f,end-2.18f},X*width,Y*(high*.5f),Z,COLD);
 }
 void widow(){
  float q=progress*16.6f,step=sin(q),sway=.047f*step;
  V foot(.049f*sinf(7*progress),0,dress);
  // All the dress and hair are solids in the reflected half-space.
  auto body=[&](float a,float y){
   float r=.118f+.054f*S(.94,.73,y)+.114f*powf(sat(1-y),2.1f)+.118f*S(.956f,.012f,y);
   r+=.069f*S(1.04,1.36,y)-.087f*S(1.416,1.48,y);
   float v=.068f*sinf(10*a+5*y+q*.67f)+.041f*cosf(14*a-3*y-q*.47f);
   r*=1+v*(1-S(.731f,1.25f,y));
   V p=foot+V(sway*(.63f+y*.23f)+r*cosf(a),y,.71f*r*sinf(a));
   p.y+=(.031f+.022f*cosf(2*q))*S(.75,1.06,y);
   p.y+=S(.44f,0,y)*(.057f+.043f*cosf(6*a+q*.44f));
   p.z+=.172f*S(.7,0,y)*step*cosf(a)-.104f*S(.62,0,y);
   return p;
  };
  f.mesh(69,48,[&](float a,float y){
    a*=TAU;y*=1.479f;
    V p=body(a,y),n=norm(cross(body(a,y+.011f)-body(a,y-.011f),body(a+.011f,y)-body(a-.011f,y)));
    return f.pt(P(p),normal(n,CLOTH));
  });
  V centre=body(0,1.471f)-X*.104f;
  V neck=centre+Y*.044f,head=neck+Y*.156f+Z*.055f;
  tube(centre-Y*.099f,neck+Y*.079f,.098,.078,CLOTH);
  ball(head,X*.107,Y*.143,Z*.124,CLOTH,28);
  ball(head+Y*.031f-Z*.034f,X*.127,Y*.149,Z*.144,HAIR,30);
  ball(head-Y*.019f-Z*.08f,X*.152,Y*.184,Z*.166,HAIR,30);
  for(float k:{-1.f,1.f}){
   V shoulder=centre+X*(.193f*k)-Y*.032f;
   float lift=S(.563f-.078f*k,.934f-.108f*k,progress);
   float reach=k>0?S(.566f,.791f,progress):.54f*S(.724f,.952f,progress);
   V elbow=shoulder+norm(V(k*(.36f+.943f*lift),-1.f+.372f*reach,.391f*k*cosf(q)+lift*.672f))*.324f;
   // The leading elbow opens out before the wrist hooks into the reflected door light.
   V wrist=elbow+norm(V(k*(.12f+.48f*lift-.893f*reach),-.956f+(.43f+.61f*k)*lift-.744f*reach,.325f*k*cosf(q)+.361f+.42f*lift))*.281f;
   ball(shoulder,X*.089f,Y*.093f,Z*.098f,CLOTH);
   tube(shoulder,elbow,.083,.047,CLOTH);
   ball(elbow,X*.053f,Y*.061f,Z*.053f,CLOTH);
   V cuff=mix(elbow,wrist,.85f);
   tube(elbow,cuff,.052,.064,CLOTH);
   tube(cuff,wrist,.034,.026,CLOTH);
   V down=norm(V(-k*(.12f*lift+.42f*reach),-1,.19f+.09f*lift));
   V across=norm(cross(Z,down))*k;
   V palm=wrist+down*.055f;
   ball(palm,across*.043f,down*.061f,Z*.025f,CLOTH);
   float lengths[]={.081f,.091f,.083f,.065f};
   for(int j=0;j<4;j++){
    float gap=j-1.5f;
    V p=palm+across*(.019f*gap)+down*.036f;
    V d=norm(down+across*(.149f*gap*(1+.88f*lift)));
    V knuckle=p+d*(lengths[j]*.58f);
    tube(p,knuckle,.012,.009,CLOTH,8);
    tube(knuckle,knuckle+norm(d+Z*(.24f+.38f*reach))*(lengths[j]*.42f),.009,.006,CLOTH,8);
   }
   V thumb=palm-across*.066f+down*.017f;
   tube(palm-down*.026f,thumb,.022,.013,CLOTH,8);
   tube(thumb,thumb+down*.042f-across*.021f+Z*.009f,.013,.008,CLOTH,8);
   V heel=foot+V(k*.081f,.061f,k*.19f*step);
   ball(heel,X*.064,Y*.068,Z*.136,CLOTH);
  }
  RNG rng{3211};
  for(int k=0;k<76;k++){
    float a=rng(.122f,PI-.122f),length=rng(.29,.66);
    if(k>37)a=PI+a;
    V p=head+V(.102*cosf(a),.056,.092*sinf(a));
    for(int i=1;i<=11;i++){
     float d=i/11.f,flex=sinf(1.32f+q*.41f+1.46f*a+3.5f*d);
     V r=head+V(.113f*cosf(a)*(1+.57f*d)+.071f*d*flex,.051f-length*d,.113f*sinf(a)-.165f*d+.052f*d*cosf(a+3.51f*d+q*.39f));
     tube(p,r,.013f*(1-.87f*d),.012f*(1-.875f*d),HAIR,5);p=r;
    }
  }
 }
 float power(float z){
  float threshold=dress+.24f;
  float d=threshold-z;
  float blink=1-S(-.91,-.17,d)*.73f*(.5f+.5f*cosf(259*t));
  return (1-.988f*S(-.14,.26,d)*S(.46,.69,t))*blink;
 }
 V render(V p,V packed,V eye){
  int mat=int(len(packed)+.5f);
  if(mat<3)return V(.002,.003,.005);
  V n=norm(packed),v=norm(eye-p);
  bool mirr=p.y<0;
  if(mirr)p.y=-p.y,v.y=-v.y;
  float x=abs(p.x),z=p.z;
  float u=(abs(n.x)>.57f?z:p.x),y=abs(n.y)>.7f?p.z:p.y;
  V amber(1,.478,.176),moon(.311,.762,1.16);
  float fog=1-expf(-.009f*len(p-eye));
  if(mat==COLD){
   float haze=fb(p.x*.81f,p.y*.72f+t,4);
   return moon*(.78f+1.58f*haze)*(.53f+.78f*S(.25,2.4,p.y));
  }
  if(mat==BULB||mat==SHADE){
    float power0=power(z);
    float silk=.672f+.088f*sinf(u*341);
    return V(.013,.022,.024)+V(1,.509,.193)*power0*(mat==BULB?8.f:3.32f*silk);
  }
  if(mat>28){
    float edge=f5(1-sat(dot(n,v)));
    return V(.0014,.0021,.0027)+moon*(.017f*edge+.0023f*max(n.y,0.f))*(mat<69?.28f:1.f);
  }
  float g=n2(42*u,y*3.14f),l=n2(3*u,y*2.87f);
  float patina=.765f+.11f*g+.245f*l;
  V albedo=V(.118,.05,.018),spec(.029);
  float gloss=42;
  switch(mat){
   case WALL:{
    float a=u*19,b=y*12;
    float op=cosf(a)*cosf(b);
    float petals=cosf(2.71f*cosf(a)+5.4f*cosf(b))+cosf(3*a)*cosf(2*b);
    float curve=cosf(a*1.82f+.7f*sinf(3.1f*b))+sinf(3.76f*b)*cosf(4*a);
    float damask=S(.31,1.28,petals+.88f*op)*(.54f+.48f*op);
    damask+=.21f*bump((petals+op-.115f)*7.1f)+.113f*S(.71f,1.64f,curve);
    albedo=mix(V(.063,.096,.066),V(.338,.253,.094),damask);
    albedo*=.881f+.133f*n2(u*144,y*144);
    spec=.008f;gloss=21;break;
   }
   case OAK:case DOOR:case BLACK:{
    float grain=.62f+.15f*sinf(u*146+l*13.96f)+.27f*g;
    albedo=V(.123,.049,.022)*grain*(mat==BLACK?.329f:mat==DOOR?.596f:1.f);
    gloss=89;spec=.116;break;
   }
   case LEAF:case BRASS:case CHAIN:{
    albedo=V(.53,.267,.083)*(mat==BRASS?.515:mat==LEAF?.926:.221);
    spec=V(.926,.721,.384)*(mat==BRASS?.644:.916);
    gloss=91;break;
   }
   case GLASS:{albedo=V(.041,.033,.019);spec=V(1,1.04,1.13);gloss=137;break;}
   case PLASTER:{albedo=V(.293,.277,.197);spec=.011f;break;}
  }
  float edge=f5(1-sat(dot(n,v)));
  V col=V(.023,.044,.059)*albedo;
  auto light=[&](V pos,float intensity,V hue){
    V d=pos-p;
    float d2=dot(d,d);
    d=d*(1.f/sqrtf(max(1e-6f,d2)));
    float diff=dot(n,d);
    float fall=intensity/(.221f+d2);
    float h=sat(dot(n,norm(d+v)));
    float glint=powf(h,gloss)*(.63f+.48f*edge);
    col+=hue*fall*(albedo*(.049f+.951f*sat(diff))+spec*(2.08f*glint+.13f*edge));
  };
  float side=sign(p.x);
  float j=roundf((z-end)/bay-.926f);
  for(int i=-1;i<=1;i++){
    float q=end+bay*(.926f+i+j);
    if(q<end)continue;
    light({side*(width-.262f),lamp,q},.678f*power(q),amber);
  }
  float q=end+bay*(1.10f+2*roundf(((z-end)/bay-1.10f)*.5f));
  light({0,high-.76f,q},.78f*power(q),amber);
  float white=open*(.59f+.58f*S(.16,.83f,t));
  light({0,1.77f,end},4.13f*white,moon);
  light({0,1.83f,end+5.09f*progress},.88f*white,moon);
  float ao=.59f+.41f*S(0,.58,p.y);
  ao*=.65f+.35f*S(0,.21f,high-p.y);
  ao*=.77f+.23f*S(.0,.66,fabsf(p.z-end));
  col*=patina*ao;
  float axis=bump((p.x)/1.61f);
  col+=moon*axis*white*fog*.136f;
  return col+fog*V(.044,.033,.028);
 }
};
void draw(int w,int h,int frame){

 float t=frame/143.f;
 float open=S(.135f,.421f,t);
 float progress=ramp(.289,1,t);
 float dress=end-1.32f+progress*8.35f;
 float tilt=.028f+.155f*S(.293f,.978f,t);
 V eye(.186f*cosf(5*t)-.121f,.842f+.061f*sinf(t*4.72f),.17f-4.09f*t);
 V dir=norm(V(-eye.x/(eye.z-end),-tilt,-1));
 Frame big(w*2,h*2),f(w,h);big.aim(eye,eye+dir,.815f,Y,.008f*sinf(5*t));f.aim(eye,eye+dir,.815f,Y,.008f*sinf(5*t));
 Hall hall{big,t,open,progress,dress};
 hall.set();hall.negative=true;hall.set();
 if(!control&&t>.21f)hall.widow();
 Buffer raw(w,h);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  int k=2*(x+y*big.w);
  f.depth[i]=big.depth[k];f.c[i]=big.c[k];
  V p=eye+f.ray(x+.5f,y+.5f)*min(f.depth[i],32.f);
  V c=hall.render(p,f.c[i],eye);
  // Use all four coverage samples for the fine hair and fingers before the floor warp.
  auto figure=[&](int j){return dot(big.c[j],big.c[j])>28*28;};
  float mask=figure(k)?.25f:0.f;
  bool edge=false;
  for(int j:{k+1,k+big.w,k+big.w+1}){
   if(figure(j))mask+=.25f;
   V u=big.c[k]-big.c[j];
   if(dot(u,u)>.12f || fabsf(big.depth[k]-big.depth[j])>.062f)edge=true;
  }
  if(edge){
    for(int j:{k+1,k+big.w,k+big.w+1}){
      V pos=eye+big.ray(j%big.w+.5f,j/big.w+.5f)*min(big.depth[j],32.f);
      c+=hall.render(pos,big.c[j],eye);
    }
    c*=.25f;
  }
  if(open>.003f&&mask<1){
    V dir=f.ray(x+.5f,y+.5f);
    bool mirrored=p.y<0.f;
    // Cold light leaves the open doors and meets haze along the sightline.
    float far=figure(k)?eye.z-end-.081f:min(eye.z-end-.081f,eye.z-p.z);
    if(far>.21f){
      float density=0,step=far/6;
      for(int j=0;j<6;j++){
       float k=(j+.59f)*step;
       V pt=eye+dir*(k/(-dir.z));
       float d=pt.z-end;
       float stretch=1.f+.032f*d;
       float r=fabsf(pt.x)/stretch;
       float lit=S(1.13f+.011f*d,.51f,r)*S(4.09f,2.81f,fabsf(pt.y));
       if(lit>.01f){
        float air=noise3(pt.x*2.34f+t*1.57f,pt.y*1.77f,pt.z*.412f+7.32f*t);
        density+=lit*step*(.61f+.67f*air)*expf(-d*.203f);
       }
      }
      float mist=open*(.11f+.362f*S(.25,.913,t))*density*(1-mask);
      c+=V(.194,.587,.954)*mist*(mirrored?.39f:.12f);
    }
  }
  raw(x,y)=c;f.c[i]=V(mask);
 }
 Buffer blur=raw;blur.blur(max(1,int(w*.002f)),max(1,int(w*.0061f)));
 Buffer out(w,h);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  V d=f.ray(x+.5f,y+.5f);
  float z=-eye.y/d.y;
  V c=raw.c[i];
  if(z>0&&z<=f.depth[i]){
    V p=eye+d*z;
    float u=p.x,v=p.z;
    bool border=abs(u)>1.613f;
    float a=(u+v)*.707106f,b=(v-u)*.707106f;
    if(border)a=u,b=v;
    int ix=floorf(a*5.61f);
    float phase=hash1(ix);
    float k=fr(a*5.61f),l=fr(b*.94f+phase),tile=h2(ix,floorf(b*.94f+phase));
    float grain=.618f+.319f*n2(a*64,b*7)+.277f*n2(a*123,b*18)+.187f*tile;
    float footprint=max(.0007f,z*z/(eye.y*f.focal));
    auto seam=[&](float k,float period,float width){
      float pixel=min(1.f,period*footprint);
      auto pulse=[&](float x){return sat((x+width*.5f)/pixel+.5f)-sat((x-width*.5f)/pixel+.5f);};
      return 1-pulse(k)-pulse(k-1);
    };
    float nick=seam(k,4.04f,.039f)*seam(l,.674f,.0068f);
    grain=mix(grain,.972f,S(.006,.082,footprint));
    float band=S(.03,.01,fabsf(abs(u)-1.584f));
    float uv=(n2(a*22,b*7)-.5f)*2.5f+(n2(a*6,b*11)-.5f)*2.78f;
    float warp=.00074f*w;
    c=mix(raw.sample(x+uv*warp*.38f,y+uv*warp),blur.sample(x+uv*warp,y+uv*warp*1.61f),.25f+.316f*tile);
    float incidence=sat(-norm(d).y);
    float mirror=.247f+.712f*f5(1-incidence);
    c*=mirror*grain*(.39f+.61f*nick);
    float q=end+bay*(.926f+roundf((v-end)/bay-.926f));
    V oak=mix(V(.13,.054,.021),V(.42,.26,.106),band);
    c+=oak*(grain*(.46f+.54f*nick)*(.061f+.32f*hall.power(q)*bump((q-v)/1.48f)*(.398f+.55f*fabsf(u)/width)));
    c+=V(.013,.028,.039)*open*bump((p.z-end)/5)*bump(u/1.181f);
    c*=1-.49f*f.sample(x+uv*warp*.38f,y+uv*warp).x;
  }
  out(x,y)=c;
 }
 out.glow(.158f,.019f*w,.297f);out.glow(.134f,.075f*w,.127f);
 Grade grade;grade.exposure=1.23f;grade.satn=.986f;grade.grain=.007f;grade.fall=.34f;
 grade.shadows=V(.002,.011,.016);grade.print(out,frame);
}
}
