#pragma once
#include "intake.hpp"
namespace planer{
inline V artisan(Film&s){
 float t=s.t;
 float approach=S(.287f,.772f,t);
 float lean=S(.591f,.823f,t);
 float check=window(.599f,.741f,.794f,.853f,t);
 float greet=S(.898f,.97f,t);
 float blink=window(.826f,.846f,.856f,.89f,t);
 V iris(-69.f+65*approach+4*lean+3.4f*check+2*sn(15*t),
        -11.f+22*approach-12.1f*lean-2.1f*sn(10*t)+check*5,
        -482+145*approach+66*lean+4*sn(12*t));
 V gaze=iris+V(42,-93,261);
 V chip=spiral(t+.006f,false);
 gaze=mix(gaze,iris+(chip-iris)*V(2.8f,2.65f,1.f),S(.577f,.681f,t));
 gaze=mix(gaze,V(0,0,516),S(.785f,.859f,t));
 Frame skull=pose({},-.467f+.16f*approach-.08f*check,.45f-.407f*approach+.044f*sn(12*t),-.11f-.13f*approach+.194f*greet);
 skull.p=iris-skull.dir({30.91f,6.36f,66});
 V neck=skull(13,-154,-28);
 Player p{s,skull,neck,gaze};
 p.makeup=.035f;p.age=.94f;p.wide=.352f;p.leanness=.12f;
 p.skin=rgb(0xe1a36f);p.flush=rgb(0xd06540);p.rouge=rgb(0x873832);
 p.iris=rgb(0x21b5ad);p.sclera=rgb(0xe6ece0);p.brow=rgb(0x3c2c26);
 p.smile=.49f*greet;p.blink=blink;p.arch=.037f+.418f*greet+.117f*check;
 p.aside=.229f*greet;p.frown=.37f*(1-greet);p.open=.76f+.442f*S(.693f,.787f,t)+.036f*greet;
 p.neck(1.12f);
 s.egg(neck-V(0,111,3),{221,113,110},teal,CLOTH);
 Local frame(s,skull);
 p.head();
 coiffure(s,false,rgb(0x684132));
 for(float d:{-1.f,1.f}){
  for(int i=0;i<24;i++){
   float u=noise(i,81);
   V start=p.front(d*(3+u*9),-36-5*u,4.6f);
   curl(s,start,{d*(16.f+u*5),-32-16*u,78+9*u},{d*(28.f+6*u),-52-13*u,76.f},{d*(32.f+5*u),-37-16*u,63.f},1.6f+3*u,mix(p.brow,pale,noise(i,12)*.65f),.2f,12);
  }
  // Lift individual hairs with the animated ridge.
  for(int i=0;i<46;i++){
   float u=.014f+.948f*noise(i,64);
   float x=12+44*u;
   float y=23+2.6f*u+sn(pi*u)*6.8f-3*S(.7f,1,u)+(p.arch+p.aside*d)*(7+4*sn(pi*u))-p.frown*8*(1-u)+d;
   float width=sn(pi*u)*2.83f;
   V root=p.front(x*d,y-1.6f*noise(i),3.f);
   V q=root+V(d*(3.18f+u*4.45f),3-5*u+width*randpm(i,99),-.15f);
   s.thread([&](float v){return bez(root,(root+q)*.5f+V(0,width,1.6f+width),q,v);},[&](float v){return .23f*(1-v)+(.47f+.24f*noise(i,61))*sn(v*pi);},mix(p.brow,pale,.67f*sq(noise(i,72))),HAIR,6,5);
  }
  // Laminated frames. A narrow bevel reflects the work light on the clear lenses.
  auto rim=[&](float turn,float add,float depth){
   float x=33+sn(turn)*(29.55f+add),y=5+cs(turn)*(25.81f+add);
   return V(d*x,y,86-.38f*(x-30)-.0017f*sq(x-30)+depth);
  };
  for(int k=0;k<3;k++)s.thread([&](float u){return rim(u*tau,1.03f*k,k==1?2.6f:1);},k==1?1.54f:2.27f,k==1?brass:teal,k==1?METAL:STEEL,92,9);
  s.thread([&](float u){return rim(-.74f+.95f*u,-2.04f,2);},[&](float u){return .72f*sn(pi*u);},rgb(0x9ce6f3),GLINT,36,7);
  s.thread([&](float u){return bez(rim(pi*.5f,0,0),{d*84,12,56},{d*83,9,-16},u);},2.96f,teal,STEEL,32,9);
  s.egg(rim(pi*.5f,0,2),{5.24f,4.96f,2.96f},copper,METAL,18,7);
 }
 s.thread([&](float u){return V(-7+14*u,10+4*sn(pi*u),99+sn(pi*u));},1.83f,brass,METAL,24,9);
 V a(78,11,44),b(81,28,-91);
 s.pipe(a,b,3.71f,3.71f,wood,ARCH,6);
 s.pipe(a,a+V(0,-3,15),3.71f,.49f,honey,ARCH,6);s.pipe(b,b-Z*9,4,4,copper,METAL);
 return iris;
}
inline void act(Film&s){
 float t=s.t;
 float close=S(.079f,.939f,t),turn=S(-.22f,.57f,t);
 V eye(65*(1-turn),18*(1-turn),782-235*close);
 s.cam=View(s.W,s.H,eye,V(4*(1-turn),-7*(1-turn),-58),2.63f+.701f*close);
 V key(217,242,-27);
 s.shadows(1112,key,{0,0,-191},.81f);
 joinery(s);V iris=artisan(s);duct(s);
 Fines dust(s);
 for(int i=0;i<4340;i++){
  Chip chip(i,t,s.control);
  if(chip.r>0){dust.shed(chip);chip.draw(s);}
 }
 dust.fill();Mist veil=dust.illuminate(s);
 auto shade=[&](Surface hit,int x,int y){
   auto [p,n,c,v,u,w,m]=hit;
   V l=unit(key-p);
   float nv=pos(dot(n,v)),sun=dot(l,n),back=dot(n,unit(V(.64f,.71f,-1)));
   float rim=hill(1-nv);
   float warm=.5f+.5f*sun;
   float occ=m==EMBER||m==DUST?1.f:s.pcf(p,1.76f,m==FACE?4.1f:1.05f);
   float spec=pos(dot(n,unit(v+l)));
   if(m==GLASS){
    float blue=S(-135,147,p.y+sn(p.x*.09f)*39);
    return mix(V(288,163,61),V(134,278,322),blue);
   }
   if(m==GLINT)return c*1.32f;
   if(m==EYE){
    float a=atan2f(u,w),r=sqrt(u*u+w*w);
    float fiber=sn(a*57+9*r)*.26f+sn(a*51-10*r)*.16f+sn(a*111)*.14f;
    float glint=.6f+shiny(dot(unit(v+l),n));
    V blue=mix(rgb(0x12757b),rgb(0x2cddd2),sat(.78f-w+fiber*1.21f));
    blue=mix(blue,V(226,195,77),g(r,.544f,.157f)*(.56f-fiber));
    V dark(10,16,29);
    V pigment=mix(blue,dark,max(S(.87f,1,r),S(.51f,.468f,r)));
    return mix(pigment,c,S(1,1.035f,r))*(.85f+.13f*occ)+V(24,51,62)*(glint*.31f+rim);
   }
   if(m==DUST)return c*V(1.23f,1.14f,1.04f)*(.77f+pos(back)*.57f);
   if(m==EMBER){
    float striate=.94f+.063f*sn(18*w+.47f*sn(u));
    return c*striate*(.39f+.96f*warm+.63f*abs(back))+V(184,119,61)*(shiny(spec)+.88f*rim);
   }
   if(m==ARCH)c*=1+.11f*sn(p.y*1.7f+7*sn(p.x*.051f)+sn(p.z*.066f));
   if(m==FACE){
    c*=1+.051f*noise3(p*2.46f)+.056f*noise3(p*.276f);
    return c*(V(.26f,.28f,.365f)+V(.73f,.61f,.462f)*S(-.43f,.88f,sun)*(.56f+.44f*occ))
           +V(126,52,27)*rim+V(59,54,32)*(shiny(spec)*occ);
   }
   if(m==STEEL||m==METAL){
    float chip=sn(p.x*4+p.y*2+.57f*sn(p.z*4.3f));
    V r=n*(2*nv)-v;
    float stripe=g(r.x+.48f*r.y,.49f,.167f)+.31f*g(r.x+.48f*r.y,.181f,.059f);
    float strip=g(r.y,.58f,.25f)+g(r.y,-.61f,.12f);
    V room=V(182,99,44)*stripe+V(98,163,181)*strip;
    return c*(.54f+.39f*warm+.26f*pos(n.y)+.035f*chip)+room*(m==METAL?.83f:.341f)+V(213,159,67)*rim;
   }
   return c*(.36f+.27f*warm+.45f*pos(sun)*occ)+V(57,39,22)*(rim+shiny(spec));
 };
 s.expose([&](Surface hit,int x,int y){
  V colour=shade(hit,x,y);
  if(hit.p.z>6)return colour;
  auto a=veil.at((x+.5f)/s.ss,(y+.5f)/s.ss,dot(eye-hit.p,s.cam.f.z));
  return colour*a.T+a.c;
 });
 auto base=s.color;
 s.contact(5.2f,.78f);
 vector<float> through(s.w*s.h);
 for(int y=0,j=0;y<s.h;y++)for(int x=0;x<s.w;x++,j++){
   float tau=veil.at(x+.5f,y+.5f,1/max(.0001f,s.z[j])).T;
   through[j]=tau;
   s.color[j]=mix(base[j],s.color[j],tau);
 }
 float focus=eye.z+mix(50.f,-iris.z,S(.578f,.804f,t));
 s.lens([&](int x,int y,float q){
   float mask=through[x+s.w*y];
   float weighted=mix(1.f/(eye.z+63.f),q,.12f+.88f*mask);
   return (11.2f+3.3f*close)*(1-weighted*focus);
 },21,14);
 s.flare(.112f,16,174);
 grade(s,{1.f,1.05f,1.096f},.7f,2.04f,7.5f);
}
}
