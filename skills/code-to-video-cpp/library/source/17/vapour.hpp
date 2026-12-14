#pragma once
#include "strike.hpp"
namespace kindling {
struct Fire{
 // An absorbing, emitting volume. The three lobes are swept along
 // delayed trajectories and sampled with an upward advecting noise field.
 using Cell = float __attribute__((ext_vector_type(4)));
 static constexpr int nx=171,ny=65,nz=156;
 float dx,dy,dz;
 V o;
 vector<Cell> cloud;
 Fire(const Beat& e){
  if(e.t<.211f)return;
  cloud.resize(nx*ny*nz,Cell(0));
  float t=e.t,flare=expf(-sq((t-.381f)*9.1f)),wind=e.gust;
  float h=.224f+1.180f*step(.241f,.446f,t)+.123f*flare+.066f*sinf(t*61.f)+.038f*sinf(t*89);
  float w=.271f+.108f*flare;
  dx=2.31f/nx;dy=.964f/ny;dz=(h+.33f)/nz;
  o=e.head+V(-1.562f,-.482f,-.199f);
  for(int k=0;k<nz;k++){
   float z=k*dz-.199f,s=(z+.143f)/h,f=sat(s);
   float age=t-f*.114f;
   float front=step(.206f,.303f,age);
   float hot=front*(1-step(.753f,.866f,age));
   // Cool vapour starts on the ember and rises more slowly than the
   // detached flame. The gust carries the two on different paths.
   float smoke=step(.808f,.866f,t-.147f*max(0.f,f-.16f));
   float rx=.245f+.664f*sqrtf(sat(1-f))+.18f*step(0,.21f,f);
   float wave=.034f*sinf(7*f-37*t)+.043f*sinf(3*f-24*t)+.011f*sinf(17*f-71*t);
   float push=wind*step(0,.72f,f);
   float bend=-.088f+f*(wave*2.2f-.094f)-(.68f*flare+.851f*push)*powf(f,1.52f)
             -.195f*step(.801f,.893f,t)*step(.06f,.5f,f);
   float plume=-.045f+f*(wave*1.3f-.064f)-.519f*push*powf(f,1.52f)
             +.161f*sinf(11*f-21*t)*step(.14f,.57f,f);
   float plumeY=.036f+.086f*f*cosf(f*10-43*t);
   float cy=.105f*f*sinf(f*14-47*t)+.078f*wind;
   float radius=w*rx*(1-.748f*f)*step(-.06f,.199f,s);
   float fogRad=(.049f+.131f*f)*step(.077f,.199f,f);
   float tall=step(1.054f,.73f,s),g=step(-.028f,.069f,s);
   float left=1.562f+bend,right=left;
   if(smoke>0){left=min(left,1.562f+plume);right=max(right,1.562f+plume);}
   int x0=max(0,int((left-.67f)/dx)),x1=min(nx-1,int((right+.665f)/dx));
   for(int i=x0;i<=x1;i++)for(int j=0;j<ny;j++){
    V p(i*dx-1.562f,j*dy-.482f,z);
    float x=p.x-bend,y=p.y-cy;
    float dist=sq(x)+sq(y);
    if(dist>sq(radius*1.59f+.10f)&&
       (smoke<=0||sq(p.x-plume)+sq(p.y-plumeY)>sq(fogRad*1.59f+.10f)))continue;
    V adv=p+V(.617f*t,-.391f*t,-3.24f*t);
    float m=n3(adv*5.86f)-.5f,r=n3(adv*13.4f+V(11.87f,33.42f,5.16f))-.50f;
    float v=n3(adv*22.f+V(17,41,2))-.5f;
    float var=(.64f*m+.26f*r+.10f*v);
    float sx=x+(m*.129f+r*.063f)*(.37f+f);
    float sy=y+.124f*r+.085f*f*m;
    float d=sqrtf(sx*sx+sy*sy);
    float curve=(d/(radius+.009f))-(.614f+f*.646f)*var;
    float lobe=abs(x-.316f*f*sinf(25*t-7*f)-.09f*r);
    float secondary=sqrtf(sq(lobe)+sq(sy+.066f))/(radius*.47f+.001f)-.617f*var;
    curve=min(curve,secondary+1.27f*step(.366f,.79f,f));
    float shell=step(1.031f,.917f,curve);
    float soot=step(.382f,.72f,curve)*step(.986f,.855f,curve);
    float blue=step(.40f,.214f,f)*step(.424f,.726f,curve);
    float amb=step(.351f,.82f,f+var*.36f);
    float gas=shell*g*hot*step(.998f,.637f,s-.30f*var);
    float secondaryBurn=step(.115f,.349f,f+.129f*var);
    float emissivity=gas*(.001f+(.138f*soot+.077f*secondaryBurn+.052f*hot*flare)*(.065f+.938f*secondaryBurn))*.588f;
    V temp=mix(V(3.1f,1.212f,.134f),V(1.57f,.109f,.002f),sat(.16f+.73f*amb+.326f*curve-.24f*soot-.574f*var));
    temp=mix(temp,V(.053f,.396f,1.886f),blue);
    float radiusSmoke=sqrtf(sq(sx+bend-plume)+sq(sy+cy-plumeY));
    float vapor=radiusSmoke/(fogRad+.002f)-var*2.1f;
    float fog=smoke*tall*step(1.138f,.757f,vapor)*(.009f+.048f*step(.078f,.684f,vapor))*(.557f+.44f*sat(.4f+r*2));
    float extinction=sat(gas*.031f+fog);
    V light=temp*emissivity+V(.30f,.477f,.773f)*fog;
    if(control){light=V(1,.391f,.071f)*(gas*.147f)+V(.30f,.477f,.773f)*fog;extinction=fog;}
    cloud[i+nx*(j+ny*k)]={light.x,light.y,light.z,extinction};
   }
  }
 }
 Cell lookup(float x,float y,float z)const{
  int i=int(x),j=int(y),k=int(z);float a=x-i,b=y-j,c=z-k;
  auto p=cloud.data()+i+nx*(j+ny*k);
  auto row=[&](const Cell* m){return m[0]*(1-a)+m[1]*a;};
  auto plane=[&](const Cell* m){return row(m)*(1-b)+row(m+nx)*b;};
  return plane(p)*(1-c)+plane(p+nx*ny)*c;
 }
 V apply(V origin,V D,float end,V bg)const{
  if(cloud.empty())return bg;
  V p=origin-o;
  float start=-p.y/D.y,last=min(end,((ny-1)*dy-p.y)/D.y);
  if(start>=last)return bg;
  float step=dy*1.52f/D.y;
  V grid=V(dx,dy,dz),a=(p+D*(start+step*.31f))/grid,b=(D*step)/grid;
  if(max(a.z,a.z+b.z*ny)<0||min(a.z,a.z+b.z*ny)>=nz-1)return bg;
  if(max(a.x,a.x+b.x*ny)<0||min(a.x,a.x+b.x*ny)>=nx-1)return bg;
  float T=1;V sum;
  for(float t=start+step*.31f;t<last;t+=step,a+=b){
   if(a.x<=0||a.x>=nx-1||a.z<0||a.z>=nz-1||a.y<=0||a.y>=ny-1)continue;
   Cell c=lookup(a.x,a.y,a.z);sum+=V(c[0],c[1],c[2])*(T*1.52f);T*=1-1.52f*c[3];
  }
  return sum+bg*T;
 }
};
} // namespace
