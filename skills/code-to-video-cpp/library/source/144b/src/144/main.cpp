#include "machinery.hpp"
#include "gate.hpp"
// SILVER RETAINED. Railway light, cold polished tyres and surviving oxide red.
void Stage::compose(float t){
 float v=s(-.53f,6.4f,t),rumble=s(.81f,3.62f,t);
 V eye={1.623f-2.76f*v,.767f+.136f*cosf(1.3f*t),5.08f-.655f*v};
 float vertical=.011f*sinf(t*13.3f)+rumble*.019f*sinf(t*22);
 V aim={.494f-.453f*v,1.095f+vertical,.041f};
 view(eye,aim,6.477f-.471f*v,{.13f,1.f,.029f},17,-.023f+.054f*v+.012f*sinf(2.1f*t));
 keep=.27f;
 sun({-.43f,.784f,.513f},{0,1,.01f},6.88f);softness=.11f;
 chassis(*this,t);drive(*this,t);
}
V Stage::background(float x,float y){
 V r=sight(x,y);float wet=bell((r.y+.072f)/.215f);
 return V{.72f,.79f,.844f}*(.10f+.50f*wet);
}
V overcast(V d){
 float sky=s(-.163f,.347f,d.y);
 float sheet=bell((d.y-.228f+.06f*d.x)/.084f);
 float band=bell((d.y+.19f)/.037f);
 float post=1-.77f*bell((d.x-.259f)/.1f);
 return V{.687f,.753f,.817f}*((sky*.486f+sheet*1.291f+band*.917f)*post+.019f);
}
V Stage::material(int m,V p,V n,V eye,V colour,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 float ndv=sat(dot(n,eye));
 float h=shade(p,n),occ=ao(x,y,n,z);
 float occlusion=s(-.47f,.2f,p.z);
 float u=noise(uv*31),rough=noise(uv*124);
 float crust=octave(uv*12+Y*3.52f,3);
 float spec=pow4(1-ndv);
 float wet=.12f+.5f*pow8(sat(.51f+.686f*rough));
 V normal=norm(n+V{rough,u,crust}*(.021f+wet*.119f));
 V R=reflect(-eye,normal);
 V sheen=overcast(R);
 float key=sat(dot(n,lamp)),sun=h*key;
 V incident=V{1.22f,1.222f,1.16f}*sun+V{.351f,.386f,.438f}*(.34f+.54f*sat(n.y+.27f));
 V c=colour;
 if(m==PAINT||m==METAL){
  float rusting=s(.232f,.622f,crust-.15f*u+.12f*rough+.14f*(1-occ));
  c=mix(c,rust,rusting*.696f);
  float flake=s(.51f,.776f,rough+.326f*crust);
  if(m==PAINT)c=mix(c,dull,flake*.48f);
  float scratch=noise({uv.x*25,uv.y*371,uv.z*62});
  c=c*incident*(.78f+.347f*crust+.11f*rough+.078f*scratch);
  if(m==METAL){
   c=c*.567f+sheen*sqrt3(colour)*(.512f+spec+.353f*wet+.152f*scratch)*(.38f+.62f*h);
   c+=gray(pow16(sat(dot(R,lamp))))*h*.775f;
  }else{
   c+=sheen*(.032f+.216f*spec+.14f*wet)*h;
  }
 }else if(m==WOOD)c=c*incident*(.76f+.37f*noise(uv*V{118,146,3}));
 else if(m==SET){
  float granite=octave((p+X*distanceTravelled(time))*14,4);
  c=incident*(.55f+granite)*gray(.175f);
 }else c=c*incident;
 if(m==MATTE)return colour*1.32f;
 return safe(c*(.22f+.78f*occ)*(.42f+.58f*occlusion));
}
// Each parcel exits the cylinder drain, falls, then rolls back along the rail.
// Composite in depth against the running gear before exposing the negative.
void vent(Stage& S,float t){
 int w=S.w,h=S.h;
 vector<float> density(w*h);
 for(int j=0;j<216;j++){
  float start=.394f+.0056f*j;
  float e=pulse(.39f,.54f,1.14f,1.62f,start);
  if(j>168)start+=1.363f,e=.377f*pulse(2.69f,2.74f,2.804f,3.025f,start);
  float age=t-start;
  if(age<0||age>2.15f||e<=0)continue;
  V p={2.964f,.481f,.576f};
  float blast=1-expf(-9.45f*age);
  p.x-=age*(1.45f+.314f*noise({.53f*j,.06f,0}));
  p.x-=.63f*(distanceTravelled(t)-distanceTravelled(start));
  p.y-=.503f*blast;
  p.y+=age*age*(.196f+.235f*rnd(j*1131));
  p.z+=.217f*blast+.22f*age;
  p+=V{bipolar(j+7346),bipolar(75156+j),bipolar(j+56869)}*(.22f*age);
  V l=S.cam.project(p);
  float radius=.061f+.386f*age;
  float size=S.cam.focal/l.z*.5f;
  int x0=w*.5f+l.x*size,y0=h*.5f-l.y*size;
  int r=radius*size+1;
  float power=.17f*e*s(2.01f,.25f,age);
  for(int y=max(0,y0-r);y<=min(h-1,y0+r);y++)for(int x=max(0,x0-r);x<=min(w-1,x0+r);x++){
   int i=y*w+x;
   if(S.depths[i].z<l.z-radius*.31f)continue;
   float a=1-sq((x-x0)/float(r))-sq((y-y0)/float(r));
   if(a>0)density[i]+=power*a*a;
  }
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  if(density[i]<=0)continue;
  float q=octave({(x+t*w*.199f)/w*16,y*18.f/w,t*1.43f},4);
  float f=1-expf(-density[i]*(1+.69f*q));
  S.image[i]=mix(S.image[i],V{.562f,.628f,.697f}*(1+.493f*q),sat(f));
 }
}
void Stage::run(int f){
 float t=(f+.5f)/24;
 if(t<1.90f)expose(t);
 else{
  expose(t-.0049f);auto previous=image;
  expose(t);auto middle=image;
  expose(t+.0049f);
  for(int i=0;i<w*h;i++)image[i]=(previous[i]+middle[i]*1.14f+image[i])/3.14f;
 }
 vent(*this,t);
 bloomFilm(.743f,gray(1),.087f,3.8f);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  float r=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
  V a=image[i]*(1.01f-.54f*r);
  float l=luminance(a);
  V dyes=filmcurve(a,.858f,.261f);
  // Retained silver adds neutral density in the shadows and hardens grey.
  float silver=shoulder(l,1.681f,.071f);
  V c=mix(dyes,gray(silver),.536f);
  c=c*V{.98f,.999f,1.028f};
  float grain=bipolar(i+unsigned(f)*HX)+.57f*noise2(x*.61f+f*172,y*.61f);
  image[i]=V{.011f,.014f,.018f}+c*.979f+gray(grain*(.013f+.044f*sqrtf(sat(l*(1-l)))));
 }
 writeRGB(image);
}
