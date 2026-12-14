#pragma once
#include "cathedral.hpp"
namespace vespers {
struct View{
 Img sharp,soft,halo;
 int w,h;float focal,nearfocus;
 View(int W,int H,float t,float rack):w(W+W/2),h(H*2),focal(w/.923f),nearfocus(1-rack){
  Facade f;f.nave();f.street(t);
  V eye(3.51f-1.06f*t,-1.662f,20.94f),look(0,.547f,0);
  Cam cam(w,h,eye,look,len(eye-look)*.923f);
  cam.r=unit(cross(cam.d,Y));cam.u=cross(cam.r,cam.d);
  Raster layer(cam);layer.draw(f);sharp=Img(w,h);
  V light=unit(V(-.79f,.63f,.39f));
  // Warm masonry in grazing sodium light under a cool twilight sky.
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   float u=(x+.5f-w*.5f)/focal,v=(h*.5f-.5f-y)/focal;
   V ray=cam.ray(x+.5f,y+.5f);
   int j=y*w+x,m=layer.mat[j];
   float z=layer.z[j];V col;
   float amount=sat(.56f+v*2.91f);
   V sky=mix(V(.384f,.175f,.183f),V(.009f,.056f,.144f),sm(amount));
   sky+=V(.074f,.134f,.208f)*sat(1-sq((u-.103f)*2.62f)-sq((v-.086f)*5));
   if(!m){
    float clouds=noise(5*u+.15f*t,12*v)+.42f*noise(17*u+.35f*t,26*v)+.212f*noise(41*u+.27f*t,57*v);
    col=sky*(.552f+.59f*clouds);
    col*=1-.94f*step(-.075f,-.14f,v+.011f*clouds);
   }else{
    V p=eye+ray*z,N=layer.n[j];if(dot(ray,N)>0)N=-N;
    float stonegrain=noise(p.x*20+p.z*11,p.y*29);
    float by=p.y*13.4f,bx=(p.x+.92f*p.z)*6.2f+.5f*int(floorf(by));
    float block=rn(U(int(floorf(bx+110.f)))+23791U*U(int(floorf(by+160.f))));
    float beds=step(.04f,.12f,fract(by))*step(.015f,.085f,fract(bx));
    float masonry=(.53f+.255f*block+.126f*stonegrain)*(.79f+.21f*beds);
    float key=sat(dot(light,N)),ao=layer.occlusion(x,y,N,.159f);
    float side=powf(max(.0f,1-abs(dot(N,unit(ray)))),3);
    float s=.5f+.5f*sinf(p.x*6.7f-p.y*.17f);
    float warm=(.182f+.818f*sq(s))*(.81f+.18f*noise(p.x*4,p.y*.67f));
    V building=V(.051f,.080f,.121f)*(.51f+key+side*.77f)+V(.556f,.183f,.051f)*warm*(.16f+.48f*sat(.74f-N.y));
    float value=m==slate?.229f:m==city?.115f:m==lime?1.407f:m==shadow?.054f:m==brass?.95f:1.f;
    col=building*(masonry*value*ao);
    if(m==slate||m==city)col+=V(.002f,.009f,.028f)*(.74f+side);
    if(m==candle||m==ember){
     float q=.145f+.84f*noise(p.x*18,p.y*9);
     col=(m==candle?V(2.99f,.883f,.103f):V(.983f,.277f,.038f))*q;
    }else if(m==rose){
     float r=sqrtf(sq(p.x)+sq(p.y-.015f)),phase=atan2f(p.y-.015f,p.x)*8;
     float flare=.42f+.59f*sq(cosf(phase));
     col=mix(V(3.24f,.291f,.058f),V(.033f,.588f,2.196f),step(.01f,.48f,sinf(phase+27*r)))*flare;
     if(r<.17f||(r>.534f&&r<.612f))col=V(4.57f,1.74f,.28f)*(.48f+.51f*stonegrain);
    }
    col=mix(col,sky,.22f*step(17,32,z));
   }
   if(ray.y<-.002f){
    float t0=(-2.695f-eye.y)/ray.y;
    if(t0<z){
     V p=eye+ray*t0,R=reflect(ray,Y);
     float a=-p.z/R.z;
     float wave=noise(p.x*3.04f,p.z*26.07f+t*.29f);
     V q=cam.project(p+R*max(0.f,a)+V(.589f*(wave-.5f),.074f*wave,0));
     V r=sharp.get(q.x,q.y);
     float spec=expf(-sq((abs(p.x)-2.55f)/.183f))+.32f*expf(-sq(p.x/.88f));
     col=V(.005f,.008f,.023f)+r*(.234f+.314f*sq(wave))+V(.333f,.112f,.024f)*spec*wave;
    }
   }
   sharp.c[j]=col;
  }
  // Rain is drawn at its stage depth. A short shutter integrates one
  // terminal-velocity segment of each falling particle.
  for(int i=0;i<1820;i++){
   U id=11173u*i+71;
   V p((rn(id)-.40f)*15,10*fract(rn(id+21)-t*(1.29f+.771f*rn(id+33)))-5,rn(id+5)*16);
   p.x+=.116f*p.y;V q=cam.project(p),e=cam.project(p-V(.021f,.196f,0));
   int n=max(1,int(abs(e.y-q.y)));
   for(int k=0;k<n;k++){
    float u=float(k)/n;V pt=mix(q,e,u);int x=int(pt.x),y=int(pt.y);
    if(x<0||y<0||x>=w||y>=h||layer.z[x+y*w]<pt.z)continue;
    sharp(x,y)+=V(.044f,.069f,.102f)*sinf(u*pi)*(.35f+.74f*rn(id+56));
   }
  }
  sharp.bloom(.18f,.654f,V(1,.73f,.58f));
  float blur=nearfocus*focal*.027f;
  soft=sharp;
  if(blur>=.74f){
   int factor=1;
   while(blur/factor>6.f&&factor<16){soft=soft.half();factor*=2;}
   soft.blur(max(1,int(blur/factor*.673f)),3);
  }
  halo=Img(w,h);
  auto disk=[&](Img& im,V q,float radius,V c,bool wide){
   float r=radius+2;
   for(int y=max(0,int(q.y-r));y<=min(h-1,int(q.y+r));y++)for(int x=max(0,int(q.x-r));x<=min(w-1,int(q.x+r));x++){
    float dx=x-q.x,dy=y-q.y;
    float radial=(dx*(q.x-w*.5f)+dy*(q.y-h*.5f))/w;
    float d=sqrtf(sq(dx)+sq(dy)+(wide?2.88f*radial*radial:0.f));
    float a=step(radius+.83f,radius-.81f,d);
    if(wide)a*=.74f+.46f*step(radius-4,radius-.2f,d);
    im(x,y)+=c*a;
   }
  };
  for(Source s:f.bulbs){
   V q=cam.project(s.p);float r=s.r*cam.f/q.z;
   if(q.x>=0&&q.y>=0&&q.x<w&&q.y<h&&q.z>layer.z[int(q.x)+w*int(q.y)]+.13f)continue;
   disk(sharp,q,r,s.rgb,false);
   float R=sqrtf(r*r+sq(blur*(.606f+.397f*sat((q.z-7.2f)/16.f))));
   disk(halo,q,R,s.rgb*(sq(r/R)*(1+nearfocus*3.281f)),true);
  }
 }
 V see(V d,bool focused)const{
  float z=max(.061f,-d.z);
  float x=.5f*w+focal*d.x/z,y=.5f*h-focal*d.y/z;
  if(focused){
   float edge=min(min(x,w-x),min(y,h-y))/w;
   if(edge>.057f)return sharp.get(x,y);
   float k=step(-.154f,.367f,d.y);
   V horizon=mix(V(.012f,.008f,.011f),V(.012f,.068f,.177f),k);
   return edge<0?horizon:mix(horizon,sharp.get(x,y),step(0,.057f,edge));
  }
  return soft.get(x*soft.w/w,y*soft.h/h)+halo.get(x,y);
 }
};
} // namespace
