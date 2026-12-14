#pragma once
#include "pair.hpp"
// Distant reeds, a bronze travelling highlight on the water and a headland
// each occupy a different depth. The low sun is visible between the bills.
Frame lake(Stage& S,float t){
 Frame bg(S.w0,S.h0);
 Lens L=S.eye;
 for(int j=0;j<bg.h;j++)for(int i=0;i<bg.w;i++){
  V ray=L.ray(i*S.ss,j*S.ss);
  float x=ray.x+.065f*L.p.x;
  float y=ray.y+.054f;
  float cloud=fbm(x*7.1f+.016f*t,y*35.1f,4);
  float band=ss(.163f,-.006f,y+.011f*cloud);
  V c=mix(col(0x493d78),col(0xfe8166),band);
  float horizon=-.0075f;
  float sun=gauss((x-.006f)/.124f);
  float shine=gauss((y-.008f)/.069f);
  float dist=length(V(x-.006f,y-.021f,0));
  c=mix(c,V(1.31f,.53f,.289f),shine*.56f);
  c+=V(1.64f,.761f,.29f)*sun*shine;
  c+=V(.24f,.071f,.068f)*ss(.15f,.53f,cloud)*ss(.057f,.182f,y);
  c+=V(3.61f,2.34f,.97f)*ss(.024f,.0217f,dist);
  for(int k=0;k<3;k++){
   float h=.024f-.011f*k+.074f*abs(x)+.013f*fbm(x*7+2.21f*k,27,4)+.006f*noise(x*67,k*4);
   h-=gauss((x+.013f)/.156f)*.028f;
   V m=mix(col(0x56446b),col(0x242247),k*.51f);
   m+=V(.49f,.151f,.058f)*sun*shine;
   c=mix(c,m,ss(h+.006f,h-.014f,y)*(.62f+.15f*k));
  }
  if(y<horizon){
   float v=horizon-y;
   float d=1/(.092f+v*4.16f);
   float ripple=fbm(x*18*d,v*d*142+.46f*t,4);
   float r=fbm(x*13*d+.14f*t,v*178+.73f*t,3);
   V lake=mix(col(0xd15b55),col(0x392c58),ss(-.04f,.09f,v+.009f*ripple));
   float stripe=ss(.31f,.61f,ripple-.11f*r+sun*.49f);
   lake+=V(1.31f,.42f,.131f)*sun*(stripe+.062f);
   lake+=V(.63f,.126f,.091f)*sun*ss(.03f,.20f,r)*shine;
   lake+=V(.051f,.036f,.054f)*stripe;
   c=mix(c,lake,ss(0,.007f,v));
  }
  bg(i,j)=c;
 }
 bg.blur(max(1,S.w0/426),3);
 RNG R{3832};
 for(int k=0;k<117;k++){
  float x=R.s()*.24f,y=R.span(.621f,1.01f);
  float spark=.63f+.34f*sin(3.63f*t+R.r()*TAU);
  float sz=R.span(.002f,.014f)*S.w0;
  float cx=(.512f+x-.0021f*t)*S.w0;
  float cy=(y+.0038f*sin(t*5+9*x))*S.h0;
  for(int j=max(0,int(cy-sz));j<min(bg.h,int(cy+sz+1));j++)
  for(int i=max(0,int(cx-sz));i<min(bg.w,int(cx+sz+1));i++){
   float a=(sq(cx-i)+sq(cy-j))/sq(sz);
   bg(i,j)+=V(1.33f,.54f,.17f)*(ss(1.03f,.34f,a)*spark*gauss(x/.111f));
  }
 }
 return bg;
}
void motes(Stage& S,float t){
 RNG R{75312};
 for(int l=0;l<95;l++){
  float x=R.span(-4.86f,4.83f)+.22f*sin(1.28f*t+l)+.048f*t;
  float y=frac((R.span(-2.4f,2.41f)+t*R.span(.09f,.25f))/4.8f)*4.8f-2.4f;
  float z=R.span(-1.6f,.67f);
  V q=S.eye.scan(V(x,y,z));
  float r=R.span(.005f,.021f)*S.eye.f/q.z;
  float a=.56f+.47f*sin(l*3.1f+t*3.14f);
  for(int j=max(0,int(q.y-r));j<min(S.h,int(q.y+r+1));j++)
  for(int i=max(0,int(q.x-r));i<min(S.w,int(q.x+r+1));i++){
   if(S.z[j*S.w+i]<q.z)continue;
   float d=(sq(i-q.x)+sq(j-q.y))/sq(r);
   S.image(i,j)+=V(1.66f,.798f,.342f)*(ss(1,0,d)*a);
  }
 }
}
