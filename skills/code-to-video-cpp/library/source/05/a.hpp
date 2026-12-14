// THE SEAM. A volume of articulated starlings at dusk with one close peregrine.
#pragma once
namespace sky {
constexpr float lens=1.08f;
V atmosphere(float x,float y,float t){
 float dx=x+.225f,dy=y+.096f;
 float r=sqrtf(dx*dx+dy*dy);
 float h=y+.148f;
 float sun=bell(r/.22f);
 float high=s(.01f,.43f,h);
 V col=mix(V(255,175,111),V(208,195,170),s(.015f,.16f,h));
 col=mix(col,V(70,109,134),s(.06f,.43f,h));
 float H=fbm(x*3.3f+2-t*.018f,h*4.5f+11,5);
 float Q=fbm(x*8+H*.7f+5,h*20+H*.74f,5);
 float F=fbm(x*32+h*16-t*.067f+H*2.8f+12.61f,h*80+Q*2,4);
 float clouds=H*.86f+Q*.42f+F*.15f+.38f*high;
 float density=s(-.05f,.42f,clouds-.32f*sun);
 V cream=mix(V(245,155,111),V(251,220,177),sun+.1f);
 V shadow=mix(V(171,108,102),V(46,68,93),s(.025f,.35f,h));
 V underside=mix(cream,shadow,.29f+.64f*s(.09f,.6f,clouds));
 float haze=fbm(x*11+H*.5f+21,h*92+2+H*.6f,5);
 float streak=s(-.04f,.35f,haze+.28f*Q-.07f)*(.38f+.27f*sun);
 col=mix(col,underside,density);
 col=mix(col,cream,streak*(1-.54f*density));
 float shaft=noise(28*atan2f(dy,dx),3.2f);
 col+=V(40,24,12)*sun+V(83,55,33)*bell(r/.086f);
 col+=V(46,56,72)*bell(r/.040f);
 col+=V(14,9,10)*(sun*(1-sun)*shaft);
 col+=V(215,196,155)*s(.0167f,.0156f,r);
 return col;
}
void fen(Raster& a,float t){
 int W=a.w/4,H=a.h/4;
 Frame skybg(W,H);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  V d=a.cam.ray((x+.5f)/W,(y+.5f)/W); float h=d.y+.168f;
  skybg.at(x,y)=atmosphere(d.x,d.y,t);
  if(h<0)skybg.at(x,y)=mix(V(43,65,87),clamp(atmosphere(d.x,-.168f-h,t)),.68f+h*3.4f);
 }
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  V c=skybg.sample((x+.5f)*W/a.w-.5f,(y+.5f)*H/a.h-.5f);
  if(y>a.h*.725f){
   V d=a.cam.ray((x+.5f)/a.w,(y+.5f)/a.w);
   float h=d.y+.168f;
   if(h<0){
    float k=.5f/(.018f-h);
    float chop=noise(d.x*k*9+t*.2f,h*k*920-t*3);
    float ripple=noise(d.x*k*3+t*.1f,h*k*201-t);
    float m=bell((d.x+.225f)/(.025f-h*.46f));
    c+=V(29,24,21)*(chop+ripple*.68f)+V(218,185,98)*(m*s(-.12f,.23f,chop+ripple*.2f));
   }
  }
  a.at(x,y)=c;
 }
 // Atmospheric ridges. Their lower edges form an irregular shore and catch the last light.
 for(int j=0;j<6;j++){
  float far=1200.f/(1+.68f*j);
  float seed=483+24.44f*j;
  V fog=knots<V>(j/5.f,{{215,142,111},{189,123,108},{149,106,106},{104,86,102},{69,68,85},{33,42,56}});
  P last={},base={};
  for(int i=0;i<=2400;i++){
   float x=i*.0005f-.6f;
   float peak=.16f+.91f*s(.01f,.55f,fabsf(x+.19f));
   float ridge=.055f+.052f*fbm(x*5.25f,seed,6)+.005f*fbm(x*99,seed,4);
   float cape=(j%2?1:-1)*.4f;
   float shelf=bell((x-cape)/(.55f-j*.046f));
   float y=-.166f+(.73f-.12f*j)*.042f*peak+ridge*peak*(.91f-.13f*j);
   if(j>=3)y=-.17f+.007f*(5-j)+(.015f+.5f*ridge)*shelf*(1.5f-.23f*j);
   float shore=-.17f-.001f*j-.003f*shelf-.007f*shelf*max(0,j-2)+.00033f*noise(22*x,seed);
   V c=fog+grey((.5f-noise(x*62,seed))*2);
   P top=a.put(V(x,y,-1)*far,c);
   P floor=a.put(V(x,shore,-1)*far,fog+V(16,9,5));
   if(i)a.quad(last,base,floor,top);
   base=floor;last=top;
   if(j>=3){
    float z=far-.12f;
    float tree=(.0018f+.0021f*(j-3))*sq(ur(i*87+j))*(.04f+shelf);
    float w=.00044f+tree*.23f;
    V crown=V(x,y+tree,-1)*z;
    a.tri(crown,V(x-w,y-.001f,-1)*z,V(x+w,y-.001f,-1)*z,fog);
    if(j==5){
     float height=(.002f+.008f*sq(ur(i*19+99)))*(.1f+shelf);
     V dim=mix(fog,V(148,115,105),.49f);
     a.tri(V(x,shore-height,-1)*z,V(x-.001f,shore+.0001f,-1)*z,V(x+.001f,shore+.0001f,-1)*z,dim);
    }
   }
  }
 }
 // Distant point of scale. A low priory on the right-hand spit.
 auto stone=[&](float x,float y,float w,float h,float roof){
  V c=V(48,50,61); float z=203;
  float y0=-.176f;
  V ll=V(x-w,y0,-1)*z,lr=V(x+w,y0,-1)*z;
  V top=V(x-w,y+h,-1)*z,r=V(x+w,y+h,-1)*z;
  a.quad(ll,lr,r,top,c);a.tri(top,r,V(x,y+h+roof,-1)*z,c);
  if(roof>.012f){a.reed((top+r)*.5f,(top+r)*.5f+Y*(roof*z*1.11f),.053f,.019f,c);}
  if(w>.0035f)for(int i=0;i<2;i++){ V glow=V(x+w*(.54f-i*1.1f),y+h-.003f,-1)*201.f; a.oval(glow,X*.072f,Y*.128f,Z*.06f,V(227,166,99),5,6); }
 };
 for(int i=0;i<38;++i){float x=.259f+sr(787+i)*.071f;stone(x,-.161f,.0026f+.003f*ur(i),.013f*ur(i+22),.004f*ur(i+55));}
 stone(.271f,-.143f,.0063f,.013f,.027f);
 stone(.257f,-.153f,.012f,.006f,.008f);
 stone(.282f,-.153f,.008f,.006f,.004f);
}
V hunting(float t){
 return keys<V>(t,{{0,{36,25,-74}},{.13,{21,10,-51}},{.30,{6.78,2.51,-29}},{.46,{1.51,.10,-12}},{.58,{.41,-.404,-5.7}},{.68,{-.037,-.118,-2.98}},{.75,{-.279,.025,-1.92}},{.82,{-1.16,.245,-1.43}},{.90,{-3,.75,-2.5}},{1,{-8,2.4,-4}}});
}
struct Star {
 float m,u,v,g,z,rot,sw,wag,sz,beat,bank;
 Star(int i){
  Dice r(i*128+1231);
  float a=r.u()*tau,b=sqrtf(r.u())*(.85f+.09f*r.g());
  m=r.b()*(.99f+.045f*r.g());u=b*cosf(a);v=b*sinf(a);g=r.b();z=r.g();rot=r.b();sw=r.b();wag=r.b();sz=.96f+r.b()*.12f;beat=tau*r.u();bank=r.b();
 }
 V pos(float t,V hunter)const{
  float l=m*(.98f+.08f*sinf(m*4+t*3))+v*.048f+u*.032f;
  float x=l*.452f-.228f*(t-.5f)+.043f*sinf(l*4+4.5f*t)+.04f*v+.009f*g;
  float curl=sinf(x*6+8*t);
  float core=x-.13f+.34f*(t-.5f);
  float y=-.006f+.07f*sinf(5*x-3*t+2)+.048f*sinf(9*x+5*t-2.5f);
  float ridgeY=y;
  float angle=.46f*x*6+2*t+.18f*sinf(9*x+3*t);
  float w=u*cosf(angle)+v*sinf(angle),d=v*cosf(angle)-u*sinf(angle);
  float height=(.012f+.074f*bell(core/.344f)+.017f*(1+curl))*(1.18f-.65f*m*m);
  y+=w*height+.005f*z+.009f*g+.027f*d*sinf(x*13+3*t);
  x+=.022f*curl*w+.014f*d*cosf(x*18+t*4);
  if(!diagnostic()){
   float dx=x-hunter.x,dy=y-hunter.y;
   float alarm=s(.16f,.448f,t)*s(.906f,.592f,t);
   // Commit to a side of the divide in material coordinates. No bird can jump branches.
   float branch=1.64f*(u*cosf(1.18f*m+1.31f)+v*sinf(1.18f*m+1.31f))+.039f*g+.08f;
   float offset=alarm*bell(dx/.234f)*(.099f+.017f*d);
   y+=alarm*.91f*bell(dx/.176f)*(hunter.y-ridgeY-.43f*(y-ridgeY));
   y+=offset*(branch/sqrtf(.0052f+branch*branch))*(1-.23f*sat(fabsf(dy*7)));
   x+=.38f*offset*sinf(10*dy+4.3f*dx+d);
  }
  y=y*.93f-.005f;
  float range=72+24*d+11*cosf(5*l+t*3)+5.3f*sw+5.f*sinf(4*t+rot);
  return V(x+.002f*sinf(4.8f*t+beat),y+.002f*cosf(6.f*t+beat),-1)*range;
 }
};
V gap(float t){
 return keys<V>(t,{{0,{.43,.32,-1}},{.28,{.245,.105,-1}},{.46,{.123,.008,-1}},{.61,{.046,-.061,-1}},{.8,{-.13,-.017,-1}},{1,{-.24,.03,-1}}});
}
void swarm(Raster& a,float t){
 V hazard=gap(t),next=gap(t+.011f);
 for(int i=0;i<17700;i++){
  Star star(i);
  V p=star.pos(t,hazard),q=star.pos(t+.011f,next);
  V pos=a.screen(p);
  if(pos.x< -25||pos.x>a.w+25||pos.y< -25||pos.y>a.h+25)continue;
  V f=norm(q-p+V(-.67f,.08f*star.rot,-.24f+.28f*star.z));
  V side=norm(cross(f,Y)),up=cross(side,f);
  float bank=star.bank*.39f+.86f*sinf(star.m*5.5f+t*7)+.55f*star.v;
  V l=side*cosf(bank)+up*sinf(bank),b=up*cosf(bank)-side*sinf(bank);
  float range=-p.z;
  float prox=s(47,101,range),light=sat(.54f*prox+.11f+star.sw*.07f);
  V ink=mix(V(12,17,29),V(84,80,80),light);
  float phase=t*tau*(19+star.rot*2.6f)+star.beat;
  float flap=sinf(phase)*(.67f+.28f*sinf(star.m*6+t*12+star.rot))+.18f;
  float wing=.201f*star.sz;
  float u1=cosf(flap)*wing,u2=sinf(flap)*wing;
  float u3=u2*.42f-.046f*cosf(phase);
  P beak=a.put(p+f*.105f,ink),tail=a.put(p-f*.124f,ink);
  P chest=a.put(p+b*.029f,ink),belly=a.put(p-b*.029f,ink);
  for(int k:{-1,1}){
   V dir=l*k;
   P base=a.put(p+dir*.026f,ink);
   a.tri(beak,base,chest);a.tri(tail,base,chest);
   a.tri(beak,base,belly);a.tri(tail,base,belly);
   P elbow=a.put(p+dir*(u1*.51f)+b*u3+f*.032f,ink);
   P tip=a.put(p+dir*u1+b*u2-f*.047f,ink);
   P back=a.put(p+dir*(u1*.58f)+b*(u3-.01f)-f*.048f,ink);
   a.tri(beak,base,elbow); a.tri(tail,base,back);a.tri(base,elbow,back);a.tri(elbow,back,tip);
  }
 }
}
#include "falcon.hpp"
Frame shoot(int w,int h,int frame){
 float t=frame/143.f;
 float yaw=.032f*cosf(3.87f*t)+.003f*sinf(4*t);
 Cam cam({},V(yaw,.012f*sinf(4.3f*t-.7f),-1),lens,V(.019f*sinf(6*t),1,0));
 Raster a(2*w,2*h,cam);
 fen(a,t);
 // The lens racks forward as the hunter fills the frame.
 vector<V> clear=a.p;vector<float> depths=a.z;
 Frame c(w,h);
 constexpr int samples=2;
 for(int shutter=0;shutter<samples;shutter++){
  if(shutter){a.p=clear;a.z=depths;}
  float u=t+(shutter-.5f)*.235f/143;
  swarm(a,u);
  float focus=s(.59f,.74f,t)*s(.895f,.781f,t);
  if(focus>0){
   auto soft=a.down2();
   float z=focus*.73f*w/1024;
   for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
    float xx=x*.5f-.25f,yy=y*.5f-.25f;
    V out=(soft.sample(xx-z,yy-z)+soft.sample(xx+z,yy-z)+soft.sample(xx+z,yy+z)+soft.sample(xx-z,yy+z)+soft.sample(xx,yy)*2)/6;
    a.at(x,y)=mix(a.at(x,y),out,focus*.78f);
   }
  }
  int heroSamples=frame>=104&&frame<=117?3:1;
  vector<V> skycopy;
  if(heroSamples>1)skycopy=a.p;
  for(int j=0;j<heroSamples;j++){
   if(j){a.p=skycopy;std::fill(a.z.begin(),a.z.end(),1.e9f);}
   float k=(shutter*heroSamples+j+.5f)/(samples*heroSamples)-.5f;
   float speed=s(84.f,104.f,frame);
   hawk(a,t+k*mix(.30f,.068f,speed)/143);
   auto one=a.down2();
   for(int i=0;i<w*h;i++) c.p[i]+=one.p[i]*(1.f/(samples*heroSamples));
  }
 }
 grain(c,frame,2.1f,.42f);
 return c;
}
}
