#pragma once
#include "skyline.hpp"
// Long studio windows, two hanging strip lights and a dark cyc return.
V strip(V v,V sky,V ground,float blur=.04f){
 float u=v.x+.26f*v.z, y=v.y;
 float l=s(-.07f,.49f,y);
 V ambient=mix(ground*.48f,sky*.37f,l);
 float win=s(.22f-blur,.22f+blur,y)*s(.88f+blur,.81f-blur,y)*s(.79f,.68f,abs(u+.31f));
 win*=.67f+.33f*s(.025f,.13f+blur,abs(frac(u*3.7f)-.5f));
 float bar=s(.045f+blur,.018f,abs(y+.39f+.06f*u))*s(-.38f,.41f,v.z);
 float top=s(.19f+blur,.067f,abs(u-.58f))*s(.19f,.41f,y)*s(.87f,.79f,y);
 float low=s(.075f+.45f*blur,.013f,abs(u+.73f))*s(.73f,.62f,abs(y))*s(-.45f,.03f,v.z);
 return ambient+V{161,182,212}*win+V{227,168,113}*bar+V{320,285,240}*top+V{178,209,237}*low+V{61,64,67}*pow4(sat(y));
}
V Stage::background(float x,float y){
 if(id=='c')return highrise::weather(*this,x,y);
 float u=x/rw,v=y/rh;
 return mix(zenith,horizon,s(-.1f,.85f,v))*(.96f+.045f*noise2(5*u,4*v));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 if(m>=100)return method(*this,m,p,n,eye,col,uv,x,y,z);

 if(m==NEON||m==GLINT)return col;
 float far=s(fogStart,fogEnd,z-focus)*fogAmount;
 if(m==LIGHT)return mix(col,fogColour,far);
 float aoF=ao(x,y,n,z);
 float nv=sat(dot(n,eye)),graz=pow4(1-nv);
 V R=reflect(-eye,n);
 if(m==GLASS){
   float theta=sat((1-nv)*(1-nv));
   V pane=sample(x*.5f-.25f,y*.5f-.25f);
   V env=strip(R,sky,ground);
   return pane*mix(gray(1),col*(1/255.f),.47f)+env*(.16f+.62f*theta);
 }
 if(m==WALL){
   float f=noise2(p.x*1.1f,p.y*1.2f+p.z*.83f);
   return mix(col*(.93f+.075f*f+.28f*s(-1,6,p.y)),fogColour,far);
 }
 if(m==GRAPHITE||m==PAINT||m==RUBBER||m==MATTE){
   float micro=noise2((uv.x+uv.y)*58,uv.z*73-uv.y*83);
   float brush=noise2(uv.x*18-uv.z*8,uv.y*11+uv.z*4);
   float k=m==MATTE?.055f:m==RUBBER?.087f:m==GRAPHITE?.042f:.025f;
   col=col*(1+k*(micro+.83f*brush));
   n=norm(n+v(.029f*brush,.024f*micro,.018f*(brush+micro)));
 }
 if(m==WOOD||m==FIBRE||m==CUT){
   float r=uv.z*1.6f+uv.y*7.f+noise2(uv.x*1.1f+5,uv.z*4+uv.y*6)*.14f+.052f*sinf(4*uv.x);
   float grain=noise2(uv.x*2.7f,r*22);
   float stripe=noise2(uv.x*.46f,r*5.2f);
   float pores=noise2(uv.x*17,r*73);
   float shade=.98f+.12f*grain+.16f*stripe+.065f*pores-.15f*s(.4f,.82f,grain+pores*.53f);
   col=col*shade;
   n=norm(n+v(.032f*pores,.081f*grain,.062f*stripe));
 }
 if(m==CHECKER){
   int parity=int(floorf(uv.x/.169f)+floorf(uv.y/.169f)+floorf(uv.z/.169f));
   if(parity&1)col=rgb(0x111830);
 }
 float sh=shade(p,n);
 float ndl=dot(n,lamp),direct=sh*sat((ndl+.16f)*.862f);
 float scatter=m==MATTE?.14f:m==PORCELAIN?.16f:m==CUT?.11f:0;
 V soft=mix(ground,sky,.5f+.5f*n.y)*(ambient/160.f)+gray(fill*(.39f+.61f*nv));
 float rim=pow4(sat(dot(n,norm(v(.74f,.53f,-.64f)))))+.46f*sq(1-nv);
 V field=(soft*sq(aoF)+key*((direct+scatter*sh*sat(-ndl))*(.27f+.73f*aoF))+edge*(rim*aoF));
 V lit=col*sqrt3(field);
 float gl=pow16(sat(dot(n,norm(lamp+eye))));
 V warm={1,.94f,.89f};
 if(m==STEEL||m==BRASS||m==COPPER||m==MICA||m==PLATE){
    float fine=noise2(uv.x*11+uv.z*6,uv.y*154+uv.z*97),grain=noise2((uv.x+uv.z)*21,uv.y*63);
    V q=norm(R+v(.004f*grain,.003f*fine,.003f*grain));
    V env=strip(q,sky,ground,m==PLATE?.24f:m==STEEL?.048f:.026f);
    float k=m==STEEL?.85f:m==PLATE?.53f:1.04f;
    V refl=mix(col,gray(255),m==STEEL?.47f:.12f);
    float facing=.46f+.54f*sh;
    lit=lit*(m==PLATE?.61f:.37f)+env*refl*(k/255.f*(.74f+.26f*facing)*aoF);
    lit=lit*(1+.048f*grain+.026f*fine)+warm*(aoF*(17*graz+235*gl*gl*sh));
 }else if(m==GLAZE||m==PAINT||m==PORCELAIN||m==WATER||m==ACRYLIC||m==JAM){
    float wt=m==PAINT?.107f:m==PORCELAIN?.18f:m==JAM?.12f:.32f;
    V env=strip(R,sky,ground,m==GLAZE?.04f:.072f);
    lit+=env*((wt+graz*.61f)*aoF*(.64f+.36f*sh))+warm*((146*pow4(gl)+29*gl)*sh*aoF);
 }else if(m==EDGE){
    lit+=strip(R,sky,ground)*(.41f*aoF)+warm*(121*sh*gl+23*graz);
 }else{
    lit+=warm*(aoF*((m==MATTE?15.f:31.f)*sh*gl+11*graz));
 }
 return mix(lit,fogColour,far);
}
