#include "photometry.hpp"
namespace d{
enum{skin=1,blade,slot,seal,titanium,fastener,stripe,backdrop,brace};
constexpr float lead=-.562f,end=.841f,Xspan=4.64f,Yspan=1.664f;
float lift(float f){return sm(18,61,f);}
float hull(float x,float y){return -.018f*x*x-.222f*y*y-.148f*q4(y);}
float metric(float x,float y){return sqrtf(1+sq(.036f*x)+sq(.444f*y+.592f*y*y*y));}
struct SkinFilm{
 static constexpr int nx=496,ny=192;
 static constexpr float dx=2*Xspan/nx,dy=2*Yspan/ny;
 vector<V> q,buffer,v0,v1;vector<float> area;
 int frame=-8;
 SkinFilm():q(nx*ny),buffer(nx*ny),v0(nx*ny),v1(nx*ny),area(nx*ny){
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   float x=(i+.5f)*dx-Xspan,y=(j+.5f)*dy-Yspan;
   int k=i+nx*j;
   area[k]=metric(x,y);
   q[k]=feed(x,y)*area[k];
   v0[k]=flow(x,y,0);
   v1[k]=flow(x,y,1);
  }
 }
 static V feed(float x,float y){
  float stripe=y+.013f*noise(.83f*x,4.61f*y);
  float bubbles=q4(sat(.42f+.69f*noise(16*x,23*stripe)));
  float h=1.035f+.132f*noise(1.24f*x,51*stripe)+.13f*noise(3.87f*x,24*stripe)+.81f*bubbles;
  float streak=.63f*noise(1.76f*x,43*stripe)+.37f*noise(4.22f*x,31*stripe);
  return V(h,h*streak,h*bubbles);
 }
 static V flow(float x,float y,float deployed){
  float ax=min(x+.247f,0.f),ay=abs(y),s=y<0?-1:1;
  float radius=rad(ax,ay)+.001f;
  float wake=sm(-.289f,2.21f,x);
  float distance=radius-(.526f+.124f*wake);
  V normal={ax/radius,y/radius};
  V tangent={ay/radius,-s*ax/radius};
  float proximity=bell(distance/.263f);
  // Diverge from the stagnation line ahead of the fairing.
  // Its two ends run aft as a pair of narrowing shear layers.
  float width=.102f-.034f*wake;
  float fan=.03f*(distance/width)*bell(distance/(width*1.24f));
  V centre=tangent*(.041f*(.24f+.81f*sat(ay/.376f)))+normal*fan;
  centre.y+=.004f*s*bell((x-.861f)/.881f)*proximity;
  V field=mix(X*.042f,centre,proximity);
  field*=1-.997f*sm(.483f,.237f,ay)*sm(-.711f,-.293f,x-.28f*abs(y))*sm(4.72f,2.81f,x);
  field=mix(X*.042f,field,deployed);
  return {field.x/(dx*4),field.y/(dy*4)};
 }
 // Push each curved surface cell's volume and two tracer masses into
 // its four neighbouring control volumes. Refresh only the upstream edge.
 void advance(){
  for(int sub=0;sub<4;sub++){
   float f=frame+(sub+.5f)*.25f;
   array<float,nx> progress;
   for(int i=0;i<nx;i++)progress[i]=lift(f-20.f*max(0.f,(i+.5f)*dx-Xspan+.326f));
   fill(buffer.begin(),buffer.end(),V{});
   for(int j=0;j<ny;j++){
    for(int i=0;i<nx;i++){
     int k=i+j*nx;
     V a=mix(v0[k],v1[k],progress[i]);
     int kx=a.x<0?max(i-1,0)-i:min(i+1,nx-1)-i;
     int ky=a.y<0?(j?-nx:0):(j<ny-1?nx:0);
     float x=abs(a.x),y=abs(a.y);
     V near=q[k]*(1-y),far=q[k]*y;
     buffer[k]+=near*(1-x);
     buffer[k+kx]+=near*x;
     buffer[k+ky]+=far*(1-x);
     buffer[k+ky+kx]+=far*x;
    }
    int k=j*nx;
    buffer[k]+=feed(-Xspan-.042f*f,(j+.5f)*dy-Yspan)*(area[k]*v0[k].x);
    buffer[k+nx-1]=buffer[k+nx-2];
   }
   q.swap(buffer);
  }
  frame++;
 }
 V sample(float x,float y)const{
  float u=clamp((x+Xspan)/dx-.5f,0.f,nx-1.001f),v=clamp((y+Yspan)/dy-.5f,0.f,ny-1.001f);
  int i=u,j=v,k=i+nx*j;u-=i;v-=j;
  return mix(mix(q[k],q[k+1],u),mix(q[k+nx],q[k+nx+1],u),v)/metric(x,y);
 }
};
V skylight(V p,V r){
 float a=r.x+.137f*p.x,b=r.y+.116f*p.y;
 float strip=sm(.097f,.045f,abs(b-.41f-.19f*a))*sm(.79f,-.08f,a);
 float large=sm(.46f,.099f,abs(b+.083f-.26f*a));
 float cut=sm(.083f,.041f,abs(b+.493f-.34f*a));
 float back=sm(.078f,.039f,abs(a+.556f-.37f*b));
 return V(.061f,.115f,.186f)+V(.52f,.694f,.831f)*large+V(1.16f,1.47f,1.72f)*(strip+cut)+V(1.98f,.816f,.233f)*back;
}
void scene(Pass& g){
 static SkinFilm film;
 if(film.frame>g.F||g.control&&film.frame>0)film=SkinFilm();
 while(film.frame<(g.control?0:g.F))film.advance();
 float f=g.F,h=lift(f),track=sm(-12,142,f);
 g.lens({-2.61f+2.13f*track,-3.43f+1.13f*track,3.23f+1.81f*track},{-.076f+1.09f*track,.035f,.038f},5.63f-.86f*sm(15,71,f)+.66f*sm(83,139,f),4.3f,.11f-.25f*track);
 g.sun({-.71f,.64f,1.f},{.24f,0,0},6.94f,1336,2.31f);
 g.aoGain=.83f;g.vig=.254f;g.bloom=.141f;
 g.box(backdrop,{0,0,-3.1f},{22,22,.2f});
 for(int j=-12;j<=12;j++)g.box(brace,{j*.68f,0,-2.88f},{.071f,14,.083f},.019f);
 g.patch(skin,226,168,[&](float u,float v){
  float x=Xspan*(u*2-1)+2.f*q4(u),y=Yspan*(v*2-1);
  V q=film.sample(x,y);
  return V{x,y,hull(x,y)+.009f*min(4.f,q.x)};
 });
 // Recessed collar and a retractable swept foil. Slide the same
 // section through the slot so the leading edge remains attached.
 auto wing=[&](float u,float v,float sign){
  float t=u*u,x=mix(lead,end,t);
  float y=.532f*sqrtf(t)*(1-t)*(1.085f-.69f*t)+.009f;
  float z=v*1.31f-(1-h)*1.289f;
  return V(x+.426f*v-.24f*t*v,sign*y*(1-.474f*v),z);
 };
 for(int j:{-1,1}){
  g.patch(blade,79,33,[&](float u,float v){return wing(u,v,j);});
  g.patch(seal,64,3,[&](float u,float v){
   V p=wing(u,1-h,j);
   return V(p.x,p.y+j*(.063f*v-.018f),.023f-.01f*v);
  });
 }
 for(int end:{0,1})g.patch(blade,4,26,[&](float u,float v){return mix(wing(end,v,-1),wing(end,v,1),u);});
 g.patch(stripe,78,4,[&](float u,float v){return mix(wing(u,1,-1),wing(u,1,1),v);});
 for(float s:{-1.f,1.f}){
  g.tube(titanium,[&](float t){
   float x=mix(lead+.385f*(1-h),end+.147f*(1-h),t);
   return V{x,s*(.198f+.021f*bell((x-.1f)/.43f)),.014f};
  },.009f,38,7);
  for(int k=0;k<8;k++){
   float x=lead+.073f+k*.185f;
   V root={x,.248f*s,hull(x,.248f*s)};
   g.cylinder(fastener,root,root+Z*.022f,.023f,8,.003f);
  }
 }
 g.develop([&](Hit k){
  V p=k.p;
  if(k.m==skin){
   float x=p.x,y=p.y;
   V q=film.sample(x,y);
   float density=clamp(q.x,0.f,4.1f);
   float oily=sm(.037f,.431f,density);
   float grain=noise(x*51,y*192);
   float pigment=clamp(q.y/max(.017f,q.x),-1.f,1.f);
   float x0=x-.042f*(g.control?0.f:f);
   float bristle=.117f*noise(1.53f*x0,81*y)+.044f*noise(8.3f*x0,131*y);
   float lambert=k.sh*sat(dot(k.n,g.L));
   V wet=norm(k.n+V(.016f*bristle,.082f*bristle+.016f*pigment,0));
   V ray=reflect(-k.e,wet);
   V env=skylight(p,ray);
   V aluminium=rgb(0x80939b)*(.54f+.48f*lambert+.042f*grain)+env*.79f;
   float thickness=max(.004f,density*(1+bristle+.232f*pigment));
   V transmission={expf(-.529f*thickness),expf(-2.12f*thickness),expf(-4.21f*thickness)};
   V c=aluminium*transmission;
   c+=V(.132f,.029f,.002f)*oily*(.51f+lambert);
   c+=env*(.035f+.63f*q4(k.fres))*(.36f+.64f*oily);
   c+=V(1.84f,1.21f,.51f)*oily*sm(.113f,.003f,abs(ray.y-.77f-.13f*ray.x))*(.46f+.54f*k.sh);
   float seam=abs(saw((x+1.472f)/3.958f));
   if(seam<.0011f)c*=.58f+.24f*oily;
   c+=V(.192f,.092f,.036f)*oily*sq(max(0.f,noise(1.76f*x0,41.63f*y)));
   return c*k.ao*(.48f+.52f*k.sh);
  }
  if(k.m==stripe)return finish(k,g.L,rgb(0xff6527),.159f);
  if(k.m==blade){
   float z=p.z+1.289f*(1-h);
   float streak=.044f*noise(147*p.x,5*p.z)+.03f*noise(333*p.x,17*p.z);
   V c=V(.038f,.075f,.116f)+skylight(p,k.r)*(.34f+streak);
   if(z>1.165f||z>.985f&&z<1.021f)c=rgb(0xff6524)+windows(k.r,p)*.163f;
   if(p.z<.115f)c*=V(.838f,.432f,.132f);
   return c*k.ao*(.5f+.49f*k.sh);
  }
  if(k.m==titanium||k.m==fastener)return brightMetal(k,g.L);
  if(k.m==seal)return finish(k,g.L,rgb(0x10191b),.11f);
  return rgb(k.m==brace?0x31546d:0x0a2533)*(.68f+.44f*k.sh);
 },[](V){return V(.004f,.018f,.033f);});
}
}
