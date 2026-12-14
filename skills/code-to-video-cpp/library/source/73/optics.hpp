#pragma once
#include "studio.h"
#include <array>
#include <utility>
using std::array;
inline float mag(float x,float y){return sqrtf(x*x+y*y);}
inline float wrap(float x){return fract(x+.5f)-.5f;}
inline float pulse(float x,float w,float e){return ease(w+e,w-e,fabsf(x));}
inline float normPow(float x,float n){return powf(sat(x),n);}
inline float p4(float x){return sq(sq(x));}
inline float p8(float x){return sq(p4(x));}
inline float p16(float x){return sq(p8(x));}
inline float p32(float x){return sq(p16(x));}
inline V bez(V a,V b,V c,V d,float t){float k=1-t;return a*cube(k)+b*(3*k*k*t)+c*(3*k*t*t)+d*cube(t);}
inline V plane(V p,V n,float h){return p-n*(2*(dot(n,p)-h));}
inline Camera mirror(Camera c,V n,float h){
 c.b.p=plane(c.b.p,n,h);c.b.x=reflect(c.b.x,n);c.b.y=reflect(c.b.y,n);c.b.z=reflect(c.b.z,n);return c;
}
inline V fromMap(const Frame& f,const Raster& r,Pixel a,float dx=0,float dy=0){
 return f.bilerp((a.x+.5f)*f.w/r.w-.5f+dx,(a.y+.5f)*f.h/r.h-.5f+dy);
}
inline V clouds(V ray,V sun,float f){
 float h=ray.y;
 V c=mix(rgb(0xffefd9),rgb(0x3d9fbf),ease(-.1f,.62f,h));
 float u=ray.x/(.12f+fabsf(h)),v=ray.z/(.12f+fabsf(h));
 float n=noise(u*2+f,v*2)+noise(u*4+f,v*4)*.5f+noise(u*9+f,v*9)*.25f;
 c=mix(c,V(1.04f,1,.95f),ease(.28f,1.12f,n)*.74f);
 float k=sat(dot(ray,sun));
 return c+V(1,.7,.42)*(.5f*p16(k)+p32(p32(k))*1.6f);
}
inline float nr(V p){return noise(p.x+.45f*p.y,p.z+p.y*.91f);}
inline V gloss(V r){
 float y=r.y,f=ease(-.10f,.18f,y);
 V v=mix(rgb(0x2c1b24),rgb(0x769ac3),f);
 v+=rgb(0xffe2b5)*pulse(y-.46f,.11f,.09f)*sat(.6f-.7f*r.x);
 v+=rgb(0xd6eeff)*pulse(y-.65f,.14f,.08f)*sat(.5f+r.x);
 return v+V(.28f)*pulse(y+.28f,.09f,.07f);
}
inline V highlight(V n,V ray,V l,float width=40){
 float a=sat(dot(n,unit(l-ray)));return V(normPow(a,width));
}
struct Stage: Scene {
 template<class F> void grid(int nx,int ny,F path,Ink ink,bool closeX=false,bool closeY=false){
   vector<V> p((nx+1)*(ny+1)),nn(p.size());
   for(int j=0,i=0;j<=ny;j++)for(int k=0;k<=nx;k++,i++)p[i]=path(float(k)/nx,float(j)/ny);
   for(int j=0,i=0;j<=ny;j++)for(int k=0;k<=nx;k++,i++){
    int l=k?i-1:closeX?i+nx-1:i,r=k<nx?i+1:closeX?i-nx+1:i;
    int b=j?i-nx-1:closeY?i+(ny-1)*(nx+1):i,t=j<ny?i+nx+1:closeY?i-(ny-1)*(nx+1):i;
    V du=p[r]-p[l];if(len2(du)<1e-16f){int dj=(j==0?1:-1)*(nx+1);du=p[r+dj]-p[l+dj];}
    nn[i]=unit(cross(du,p[t]-p[b]));
    if(j&&k){int a=i-nx-2;squad(p[a],p[a+1],p[i],p[i-1],nn[a],nn[a+1],nn[i],nn[i-1],ink);}
   }
 }
 template<class F,class G>void sweep(int n,int m,F path,G shape,Ink k,V guide=O,bool cap=false){
   V t=unit(path(.001f)-path(0)),u=guide;
   if(len2(u)<.0001f||fabsf(dot(t,u))>.9999f)u=orthogonal(t);
   vector<V> row(m+1),avg(m+1);
   for(int j=0;j<=n;j++){
     float f=float(j)/n;
     V p=path(f);
     t=unit(path(min(1.f,f+.02f/n))-path(max(0.f,f-.02f/n)));
     V v=unit(cross(t,u));u=cross(v,t);
     V old{},nold{},c0{},n0{};
     for(int i=0;i<=m;i++){
      float a=tau*i/m;V h=shape(f,a);V c=p+u*h.x+v*h.y+t*h.z;
      V normal;
      V wn=unit(u*cosf(a)+v*sinf(a));
      normal=wn;
      if(i&&j)squad(old,row[i],c,c0,nold,avg[i],normal,n0,k);
      if(i&&cap&&(j==0||j==n))tri(p,c,c0,k);
      c0=c;n0=normal;old=row[i];nold=avg[i];row[i]=c;avg[i]=normal;
     }
   }
 }
 template<class F> void wire(int n,int m,F path,float r,Ink k,V guide=O,bool cap=false){
  sweep(n,m,path,[&](float,float a){return xy(a)*r;},k,guide,cap);
 }
 void hoop(V p,V u,V v,float r,float s,Ink ink,int m=48,int n=8,float a=0,float b=tau){
   wire(m,n,[&](float f){float g=mix(a,b,f);return p+(u*cosf(g)+v*sinf(g))*r;},s,ink,unit(cross(u,v)));
 }
 // r, height and an optional axial offset. Repeated knots act as creases.
 void turn(Basis q,vector<V> line,Ink ink,int n=48,float a=0,float b=tau){
   vector<V> normal(line.size());
   for(int j=0;j<(int)line.size();j++){
     V d=unit(line[min(j+1,int(line.size())-1)]-line[max(0,j-1)]);
     normal[j]={d.y,-d.x,0};
   }
   for(int i=0;i<n;i++){
    float g=mix(a,b,float(i)/n),h=mix(a,b,float(i+1)/n);V u=q.dir(xz(g)),v=q.dir(xz(h));
    V x{},y{},l{},m{};
    for(int j=0;j<(int)line.size();j++){
     V e=line[j],k=normal[j],p=q.p+q.y*e.y+q.z*e.z;
     V c=p+u*e.x,d=p+v*e.x,s=u*k.x+q.y*k.y,t=v*k.x+q.y*k.y;
     if(j&&len2(x-c)>1e-12f)squad(x,y,d,c,l,m,t,s,ink);
     x=c;y=d;l=s;m=t;
    }
   }
 }
 void rounded(Basis b,V p,V dim,float rad,Ink ink,int detail=4){
   V d=dim*.5f,r=d-V(rad);int m=detail*2+1;
   auto pt=[&](int i,float half){int j=i>detail?m-i:i;return (i>detail?1:-1)*(half-rad*j/detail);};
   for(int i=0;i<6;i++){
     V x=i<2?X:i<4?Y:Z,y=i<2?Y:i<4?Z:X,z=cross(x,y)*(i%2?-1:1);
     float h=dot(x,d),v=dot(y,d),w=fabsf(dot(z,d));
     grid(m,m,[&](float u,float t){
      V a=x*pt(int(u*m+.5f),h)+y*pt(int(t*m+.5f),v)+z*w;
      V k=V(std::clamp(a.x,-r.x,r.x),std::clamp(a.y,-r.y,r.y),std::clamp(a.z,-r.z,r.z));
      return b.at(p+k+unit(a-k)*rad);
     },ink);
   }
 }
 void bulb(Basis b,V p,V r,Ink ink,int m=20,int n=12){oval(b.at(p),b.x*r.x,b.y*r.y,b.z*r.z,ink,m,n);}
};
inline float contact(const Raster& r,int i,int x,int y,float d,V n,V v){
 if(min({x,r.w-1-x,y,r.h-1-y})<=2)return 0;
 V cm={dot(n,r.cam.b.x),-dot(n,r.cam.b.y),dot(n,v)};
 int b=min(1+int(.0031f*r.w),min({x,y,r.w-1-x,r.h-1-y})/2);
 int a=max(1,b/3);
 auto test=[&](int dx,int dy){
  float z=r.z[i+dx+dy*r.w],sd=(1.f-d*z)*r.focal;
  float k=float(dx*dx+dy*dy);
  return sat((dx*cm.x+dy*cm.y+sd*cm.z)/sqrtf(k+sd*sd)-.055f)*sat(1.15f-sd*sd/(60.f*k));
 };
 float low=test(a,0)+test(-a,0)+test(0,a)+test(0,-a);
 float mid=test(b,b)+test(-b,b)+test(b,-b)+test(-b,-b);
 b*=2;
 return .082f*(low+mid+test(b,0)+test(-b,0)+test(0,b)+test(0,-b));
}
template<class S> Frame expose(Stage& scene,Camera cam,Sun sun,int w,int h,S& shader,int ss=2,float aperture=0){
 Raster r(ss*w,ss*h);
 r.draw(scene,cam,sun); Frame film(w,h);
 float inv=1.f/(ss*ss),bias=1.f/max(.001f,r.smul);
 const V dx=cam.b.x/r.focal,dy=-cam.b.y/r.focal,lo=cam.b.z-dx*(.5f*(r.w-1))-dy*(.5f*(r.h-1));
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int j=x*ss+y*ss*r.w;bool same=ss==2&&r.ids[j]==r.ids[j+1]&&r.ids[j]==r.ids[j+r.w]&&r.ids[j]==r.ids[j+r.w+1];
   int ns=same?1:ss; V sum=O;
   for(int oy=0;oy<ns;oy++)for(int ox=0;ox<ns;ox++){
    int i=j+ox+oy*r.w,tx=x*ss+ox,ty=y*ss+oy;
    V v=lo+dx*(tx+(same?.5f:0))+dy*(ty+(same?.5f:0)),ray=unit(v);
    if(r.ids[i]<0){sum+=shader.sky(ray);continue;}
    auto& f=scene.tris[r.ids[i]];
    float d=same?2/(r.z[i]+r.z[i+1+r.w]):1/r.z[i];V p=cam.b.p+v*d;
    V n=f.smooth?unit(same?r.normal[i]+r.normal[i+1+r.w]:r.normal[i]):r.normal[i];
    if(dot(n,ray)>0)n=-n;
    float nd=dot(n,sun.dir),l=nd>0?r.shadow(p+n*(1.35f*bias),.65f*bias):0;
    float ao=contact(r,i,tx,ty,d,n,v);
    Pixel a={p,n,ray,f.ink,d,-dot(ray,n),nd,l,ao,i,tx,ty};
    sum+=shader.surface(a,r);
   }
   film.at(x,y)=sum*(same?1:inv);
 }
 if(aperture>.0001f){
    Frame b=film;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      int i=ss*(x+r.w*y);
      float z=r.z[i],rad=min(.016f*w,aperture*w*fabsf(z-1.f/cam.focus));
      if(rad<.45f)continue;
      int n=rad>2.5f?26:10;
      V c=b.at(x,y);float den=1;
      for(int j=0;j<n;j++){
       float s=rad*sqrtf((j+.5f)/n),angle=j*2.3999632f;
       float u=x+s*cosf(angle),v=y+s*sinf(angle);
       int ix=std::clamp(int(u+.5f),0,w-1),iy=std::clamp(int(v+.5f),0,h-1);
       float q=r.z[ss*(ix+iy*r.w)];
       if(q-z>max(.03f*z,.0001f)&&fabsf(q-1.f/cam.focus)<fabsf(z-1.f/cam.focus))continue;
       c+=b.bilerp(u,v);den++;
      }
      film.at(x,y)=mix(b.at(x,y),c/den,ease(.45f,1.f,rad));
    }
 }
 return film;
}
inline Frame finish(Frame f,float glow=.22f,float vign=.12f,float grain=.008f,float white=.83f,float threshold=.71f){
 if(glow>.001f){
  Frame gl=f.down(4);
  for(V& p:gl.pix)p*=std::clamp(max({p.x,p.y,p.z})-threshold,0.f,1.35f);
  for(int j:{1,3,9}){
   int radius=max(1,int(j*.0032f*gl.w));
   gl.blur(radius);gl.blur(radius);
   for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++)f.at(x,y)+=gl.bilerp((x+.5f)*.25f-.5f,(y+.5f)*.25f-.5f)*(glow*(j==1?.5f:.75f));
  }
 }
 auto clip=[&](float v){if(v<=white)return v;float t=(v-white)/(1-white);return white+(1-white)*t/(1+t);};
 for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
  float v=sq(2.f*x/f.w-1)+sq(2.f*y/f.h-1);
  V c=f.at(x,y)*(1.f-vign*v*.72f);
  f.at(x,y)=V(clip(c.x),clip(c.y),clip(c.z))+V(grain*signedf(x,y));
 }
 return f;
}
// Recover material coordinates on a Stage::grid patch including its second diagonal.
inline V patchUV(const Raster& r,const Stage& mesh,Pixel a,int base,int nx,int ny){
 int id=r.ids[a.i],cell=(id-base)/2;
 const Face& f=mesh.tris[id];
 V e=f.q-f.p,k=f.r-f.p,s=a.p-f.p;
 float A=dot(e,e),B=dot(e,k),C=dot(k,k),D=dot(s,e),E=dot(s,k);
 float inv=1.f/max(1e-20f,A*C-B*B);
 float u=(D*C-E*B)*inv,v=(A*E-B*D)*inv;
 V xy=V(u+v,v);
 if((id-base)&1)xy=V(1)-xy;
 return V((cell%nx+xy.x)/nx,(cell/nx+xy.y)/ny,0);
}
