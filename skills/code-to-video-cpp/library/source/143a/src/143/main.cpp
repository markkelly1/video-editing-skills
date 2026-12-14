#include "watch.hpp"

void sea(Stage&S,float t){
 S.cast=false;
 S.mesh(289,271,[&](float u,float v){
  float x=31.f*(u-.5f),z=mix(15.f,-31.f,v);
  float f=swell(x,z,t)+.057f*fbm(2.79f*x+.84f*t,2.48f*z+1.33f*t,3)+.031f*sin(x*5.7f+z*4.44f+6.9f*t);
  return Point{V(x,f,z),ocean,V(x,f,z),WATER};
 });
}
struct Flash{
 Stage &S;
 float t;
 V axis;
 Cutter boat;
 Flash(Stage&s,float time):S(s),t(time),boat(s,time){
  float yaw=-1.029f+.458f*t;
  axis=unit(V(cos(yaw),-.298f,sin(yaw)));
  S.light(Y,V(0),10,896);
  S.key.aim(S.ls,S.ls,lamp,lamp+axis,.477f);
 }
 // The same cone and perspective shadow map illuminate the cutter and the mist.
 float cone(V p,float bias=0)const{
  V d=p-lamp;
  float l=dot(d,axis);
  if(l<=.076f || l>=30)return 0;
  float h=.141f*l+.082f;
  float r=(dot(d,d)-l*l)/sq(h);
  if(r>=1.03f)return 0;
  return (1-ss(.53f,1.03f,r))*(1-.311f*r)*S.shade(p,bias,bias>0?1.1f:0.f);
 }
 V sky(V d)const{
  float v=d.y,x=d.x;
  float cloud=fbm(4.6f*x-.052f*t,15.8f*v+.020f*t,4);
  float fog=fbm(9.7f*x-.119f*t,57.1f*v+.14f*cloud,3);
  V c=mix(col(0x648ca0),col(0x10243f),ss(-.056f,.273f,v));
  c*=.74f+.208f*cloud+.062f*fog;
  for(int i=0;i<2;i++){
   float hill=fbm(9.4f*x+17*i,67.f,5)*.037f+.079f*sq(x*2)-.024f*i;
   c=mix(c,col(i?0x21394a:0x334e62),(.59f+.09f*cloud)*ss(hill,hill-.011f,v));
  }
  return mix(c,col(0x587a90),.711f*ss(.045f,-.041f,d.y));
 }
 V paint(int k,V p,V N,V E,Film a)const{
  float z=S.z[k];
  if(a.tag==BEACON)return beacon*(3.31f+17*pow(sat(dot(E,axis)),32.f));
  if(a.tag==CABIN||a.tag==LANTERN)return amber*(a.tag==CABIN?3.57f:1.76f);
  if(a.tag==WATER){
   float x=p.x,y=p.y,w=p.z;
   float wind=x+.68f*t;
   float m=fbm(7*wind,16*w+2.1f*t,3),r=noise(13*x-.27f*t,14*w+2.6f*t);
   N=unit(N+V(m*.185f,.01f,r*.144f));
   V R=reflect(-E,N);
   float ref=pow(1.f-sat(dot(N,E)),5.f);
   V c=mix(col(0x071825),col(0x486877),sat(.48f+.96f*y+.11f*m)*(.32f+.68f*ref));
   c+=V(.036f,.072f,.096f)*pow(sat(R.y),2.f)*ref;
   float foam=ss(.284f,.438f,y+.091f*m+.04f*r);
   V off=boat.R.local(p-boat.o);
   float line=abs(off.z)-.59f*ss(-2.5f,-.56f,off.x)-max(0.f,.254f*(off.x-2));
   float wake=ss(-2.6f,-1.58f,off.x)*ss(5.6f,1.4f,off.x)*gauss((line+.15f*m)/.214f);
   foam+=wake*ss(-.44f,.79f,m+r)*.71f;
   c+=V(.218f,.32f,.361f)*foam;
   V key=unit(lamp-p);
   V L=unit(boat.world(V(.62f,.91f,.46f))-p);
   float light=cone(p,.03f);
   c+=beacon*((.33f+.211f*ref)*light+.4f*pow(sat(dot(R,key)),117.f));
   c+=amber*(1.69f*pow(sat(dot(R,L)),113.f)+.4f*pow(sat(dot(R,L)),25.f));
   return mix(c,col(0x53798b),.7f*ss(15.f,51.f,z));
  }
  V V0=lamp-p,L=unit(V0);
  float nd=dot(L,N),spot=cone(p,.025f);
  float skyLight=sat(dot(unit(V(.77f,1.f,.46f)),N));
  float occlusion=1-.754f*S.occlusion(k,N,.421f);
  V c=a.c;
  if(a.tag==SAIL){
   float u=a.s.x,v=a.s.y;
   float seam=ss(.052f,.011f,abs(frac(7*v+.5f)-.5f));
   float hems=1-ss(.005f,.026f,min({u,v,1-u,1-v}));
   c*=.897f+.057f*fbm(47*u,21*v,2)-.27f*seam-.32f*hems;
  }else if(a.tag==ROCK){
   c*=.91f+.21f*fbm3(p*6.73f,3);
  }else if(a.tag==PAINT){
   c*=.91f+.102f*noise3(p*37);
  }
  V base=c*V(.127f,.265f,.374f)*(.198f+.68f*skyLight);
  float k0=norm2(V0);
  base+=c*beacon*(sat(nd+.11f)*.477f/(.31f+k0));
  if(a.tag==SAIL)base+=c*V(.041f,.055f,.072f)*ss(.07f,.8f,a.s.x);
  float key=(a.tag==SAIL||a.tag==FEATHER)?.53f+.61f*abs(nd):.052f+.948f*sat(nd);
  if(a.tag==FEATHER)base+=c*V(.21f,.31f,.43f);
  base+=c*beacon*(spot*key*2.73f/(.48f+.009f*k0));
  V wind=boat.world(V(.64f,.91f,.49f))-p;
  base+=c*amber*(.12f/(.071f+norm2(wind)))*(.19f+.81f*sat(dot(N,unit(wind))));
  return base*occlusion+V(.004f,.012f,.021f)*ss(12.f,31.f,z);
 }
 // Bound the march by closest approach of the viewing ray and lamp axis.
 // Each interval ends at the depth of the first actual surface on the ray.
 float medium(V dir,float far)const{
  V a=S.eye.p-lamp;
  float along=dot(a,axis),q=dot(dir,axis);
  float ssq=max(.0001f,dot(dir,dir)-q*q);
  float t0=(along*q-dot(a,dir))/ssq;
  float L=along+t0*q;
  float span=(.16f+.145f*max(.3f,L))/max(.007f,sqrt(ssq)-.146f*abs(q));
  float first=max(.16f,t0-span),last=min({far,52.f,t0+span});
  if(first>=last)return 0;
  V d=a+dir*clip(t0,first,last);
  if(norm2(d-axis*dot(d,axis))>sq(.12f+.145f*max(along+q*first,along+q*last)))return 0;
  float dt=(last-first)/36;
  V start=S.eye.p+dir*first;
  float light=0;
  for(int i=0;i<36;i++){
   float z=(i+.5f)*dt;
   V p=start+dir*z;
   float coverage=cone(p);
   if(coverage<.001f || p.y<0.f)continue;
   float dist=dot(p-lamp,axis);
   float density=.757f+.34f*noise3(p*V(.69f,1.761f,.731f)+V(.473f*t,0,-.211f*t))
      +.128f*noise3(p*V(2.6f,3.9f,2.2f)+V(.763f*t,0,.11f*t));
   float trans=expf(-.032f*(z+first+dist));
   light+=density*coverage*trans/(1.f+.027f*dist*dist);
  }
  float phase=.73f+.77f*sat(-q)+1.27f*pow(sat(-q),6.f);
  return light*phase*dt*.97f;
 }
 void shafts(){
  if(control)return;
  const int stride=4;
  int w=(S.w+stride-1)/stride,h=(S.h+stride-1)/stride;
  Frame fog(w,h);
  for(int j=0;j<h;++j)for(int i=0;i<w;++i){
   int x=min(S.w-1,i*stride+stride/2),y=min(S.h-1,j*stride+stride/2);
   float f=S.z[y*S.w+x];
   V r=S.eye.ray(x+.5f,y+.5f);
   fog(i,j)=V(medium(r,f),f,0);
  }
  V src=S.eye.scan(lamp),other=S.eye.scan(boat.world(V(.64f,.91f,.49f)));
  for(int y=0;y<S.h;++y)for(int x=0;x<S.w;++x){
   int k=y*S.w+x;
   float d=S.z[k],u=(x-stride/2.f)/stride,v=(y-stride/2.f)/stride;
   V b=fog.sample(u,v);
   if(abs(b.y-d)>2.f&&b.x>.003f)b.x=medium(S.eye.ray(x+.5f,y+.5f),d);
   float r2=(sq(x-src.x)+sq(y-src.y))/sq(S.eye.f/src.z);
   float g2=(sq(x-other.x)+sq(y-other.y))/sq(S.eye.f/other.z);
   S.image.px[k]+=beacon*(b.x+.27f/(1+5.12f*r2)+.059f/(1+.617f*r2));
   S.image.px[k]+=amber*(.14f/(1+15.3f*g2));
  }
 }
};
void draw(int w,int h,int f){
 float t=f/24.f;
 Stage S(w,h,2);
 float delta=ss(0,6,t);
 S.aim(V(1.36f-2.48f*delta,2.28f+.115f*sin(2.12f*t),21.6f),V(-.08f-.32f*delta,2.51f,.1f),18.29f-.76f*delta);
 Flash light(S,t);
 sea(S,t);
 Coast coast{S,V(lamp.x,0,lamp.z)};
 coast.draw(t);
 S.cast=true;
 light.boat.rig();
 gull(S,t);
 S.resolve([&](int k,V p,V N,V E,Film a){return light.paint(k,p,N,E,a);},[&](V d){return light.sky(d);});
 light.shafts();
 S.print(20.5f,4.f,2.4f,.12f,.009f,.72f,1.03f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)draw(w,h,f+i);
}
