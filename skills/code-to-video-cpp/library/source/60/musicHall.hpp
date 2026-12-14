#pragma once
#include "portrait.hpp"
// Local continuation of Unit 58 portrait and optics. Sizes are millimetres.
// Costumes share a shoulder, waist and cuff convention, never stored images.
struct Tailor {
 Lens&s;Actor&a;
 V shoulder;
 V charcoal=rgb(0x212027),cotton=rgb(0xfff4d6),silk=rgb(0x943a4a),vest=rgb(0x44576b);
 V joint(V base,V end,float r1,float r2,V pole){
   V line=end-base,d=unit(line);float D=len(line);
   float x=(D*D+r1*r1-r2*r2)/(2*D);
   return base+d*x+unit(pole-dot(pole,d)*d)*sqrt(pos(sq(r1)-sq(x)));
 }
 void arm(V p,V b,V c,V coat,float rad=51,bool cuff=true){
   V n=unit(cross(b-p,c-b));if(len(n)<.1f)n=Y;
   V a1=unit(b-p),a2=unit(c-b);
   auto path=[&](float t){
    float k=len(b-p)/(len(b-p)+len(c-b));
    float x=lin(k-.11f,k+.11f,t);
    return mix(p+(b-p)*(t/k),b+(c-b)*((t-k)/(1-k)),smooth(x));
   };
   s.grid(23,42,CLOTH,[&](float u,float t){
     V d=unit(path(t+.003f)-path(t-.003f)),axis=cross(d,n);
     float q=tau*u;
     float fatigue=(.81f+.19f*sn(3*q+1));
     float fold=(s.look=='c'?.024f:.055f)*sn(69*t+1.5f*sn(3*q+t*8))+(s.look=='c'?.019f:.043f)*sn(114*t-4*cs(q*2))*g(t,.56f,.22f);
     float R=rad*(1.11f-.34f*t+.1f*g(t,.51f,.056f)+fold*fatigue);
     return Point(path(t)+(n*sn(q)+axis*(cs(q)*.96f))*R,coat,q*rad,t*500);
   },true);
   s.egg(p,{rad*1.16f,rad*1.14f,rad*1.15f},coat,CLOTH,17,12);
   if(cuff){
    s.tube(14,24,TINT,cotton,[&](float u){return mix(c,b,.137f*u);},[&](float u){return rad*(.81f+.051f*sn(pi*u)+.039f*cs(tau*u));});
    V off=unit(cross(a2,cross(Z,a2)));
    s.egg(mix(c,b,.081f)+off*rad*.85f,{7,7,5},silk,METAL,10,7);
   }
 }
 void torso(bool button=true){
   V p=shoulder;
   a.neck(p+V(0,.5f,0),.95f);
   auto cloth=[&](float u,float t){
    float q=tau*(u-.5f);
    float w=124+48*g(t,.18f,.25f)-10*S(.73f,1,t)-118*g(t,-.033f,.118f);
    V x={sn(q)*w,-434*t+45,cs(q)*(.51f*w+10)};
    x.z+=2.81f*sn(t*36+sin(q*9)*2.1f);
    return p+x;
   };
   s.grid(65,41,CLOTH,[&](float u,float v){
     V q=cloth(u,v);return Point(q,vest,(u-.5f)*812,v*429);
   },true);
   s.grid(21,27,SILK,[&](float u,float t){
    float d=(u-.5f)*2;
    return Point(cloth(.5f+d*(.074f-.067f*t),.01f+.58f*t)+Z*2.4f,cotton,d*84,232*t);
   });
   for(float d:{-1.f,1.f}){
    s.grid(13,29,THREAD,[&](float u,float t){
      V q=cloth(.5f+d*(.073f-.066f*t+u*(.062f+.026f*S(.38f,.17f,t))),.027f+.58f*t);
      return Point(q+Z*(5+sn(u*pi)*3),charcoal,u*43,t*258);
    });
    // Padded bow tie with a narrow waist and scooped ends.
    s.grid(28,17,ROUGE,[&](float u,float t){
      float q=tau*u;
      float r=(8+17*t)*(.9f+.1f*sn(pi*t));
      return Point(p+V(d*(3+47*t),-10+r*sn(q),119+(.49f*r*cs(q))-8*t*t),silk,q*9,t*41);
    },true);
    s.egg(p+V(48*d,-10,112),{7,21,10},silk,ROUGE,13,10);
   }
   s.egg(p+V(0,-10,124),{14,14,10},silk,ROUGE,12,10);
   if(button)for(int i=0;i<4;i++){
    V q=cloth(.5f,.243f+.114f*i);s.egg(q+Z*6,{6.8f,6.8f,4},charcoal,METAL,10,6);
   }
 }
 void pomade(float side=1,bool strand=true){
  Local skull(s,a.skull);
  s.grid(68,21,HAIR,[&](float u,float v){
    float q=(u-.5f)*tau;
    float low=-14+57*cs(q)+6*sn(q*4+.5f)-13*g(q*side,.22f,.47f);
    float y=mix(low,111.f,v),k=S(111,104,y);
    V profile=a.profile(y-6);
    float r=(profile.x+3+3*g(y,72,37))*k;
    return Point({sn(q)*r,y,cs(q)*(r+7*k)-6},a.hair,q*72,v*130);
  },true);
  for(int j=0;j<(strand?84:18);j++){
    float u=noise(j,97),v=noise(j,21);
    V p={side*(33+22*v),49+24*u,41+11*u};
    V q={side*(-64+32*v),21+24*u,57+5*v};
    V mid={side*39,78+31*u,101};
    V c=mix(a.hair,rgb(0xb18762),.38f*high(noise(j,13)));
    s.arc(p,mid,q+V(58*side,6,46),q,[&](float t){return (strand?3.21f:8.2f)*sqrt(pos(sn(pi*t)));},c,HAIR,12,5);
  }
 }
 void moustache(float curl=1){
  Local head(s,a.skull);
  for(float d:{-1.f,1.f}){
    V p=a.front(1*d,-37.8f,1.7f);
    V b=a.front(9*d,-36,3.2f);
    V c=a.front(23*d,-45+3*a.smile,4);
    V tip=a.front(32*d,-40+10*curl+2*a.smile,6);
    s.arc(p,b,c,tip,[&](float u){return (.56f+5.71f*sqrt(pos(sn(pi*sqrt(u)))))*(1-.6f*u);},a.hair,HAIR,22,9);
    for(int j=0;j<13;j++){
     float h=randpm(j)*3;
     s.arc(p+Y*h,b+Y*h+Z*5,c+Y*h+Z*3,tip+V(d*h,h,0),[&](float u){return .49f*(1-u);},a.hair*1.47f,HAIR,12,4);
    }
  }
 }
 void grasp(V palm,V axis,V side,V n,V skin){
  s.egg(palm+axis*9,{34,32,21},skin,HAND,25,13,{V(),side,axis,n});
  for(int j=0;j<4;j++){
    float l=j-1.5f;
    V root=palm+side*19*l+axis*(26-2*l*l);
    V pip=root+axis*(32-2*l*l)+n*13;
    V dip=pip-axis*6+n*19;
    V tip=dip-axis*18+n*2;
    ringFinger(s,tip,dip,pip,root,axis,10-j*.39f,skin);
  }
  V b=palm-side*31+n*8;
  ringFinger(s,b+side*32+axis*11+n*34,b+side*7+axis*18+n*32,b+n*18,palm,unit(n-side),11,skin);
 }
};
