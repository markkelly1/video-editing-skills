#pragma once
#include "scene.h"
#include <functional>
#include <initializer_list>
using std::abs;
using std::clamp;
using std::pair;
inline float pulse(float a,float b,float c,float d,float f){return ease(a,b,f)*ease(d,c,f);}
inline float p4(float a){return sq(sq(a));}
inline float p8(float a){return sq(p4(a));}
inline float p16(float a){return sq(p8(a));}
inline float p32(float a){return sq(p16(a));}
inline float bell(float a){return expf(-a*a);}
inline float super(float x,float p){return copysignf(powf(fabsf(x),p),x);}
inline V yz(float a){return {0,cosf(a),sinf(a)};}
inline V root(V v){v=pos(v);return {sqrtf(v.x),sqrtf(v.y),sqrtf(v.z)};}
inline float dist(V a,V b){return len(a-b);}
inline V bz(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline V bz(V a,V b,V c,V d,float t){return mix(bz(a,b,c,t),bz(b,c,d,t),t);}
inline V scl(V a,V b,V c,V v){return a*v.x+b*v.y+c*v.z;}
inline Basis on(V p,V dir,V hint=Z){
 V y=unit(dir),x=unit(cross(y,hint));if(len2(x)<.75f)x=orthogonal(y);
 return {p,x,y,cross(x,y)};
}
inline V joint(V a,V b,V hint,float l0,float l1){
 V d=unit(b-a),e=unit(hint-d*dot(hint,d));float h=max(.0001f,len(a-b)),k=(h*h+l0*l0-l1*l1)/(2*h);
 return a+d*k+e*sqrtf(max(0.f,l0*l0-k*k));
}
template<typename T> T keys(std::initializer_list<pair<float,T>> arr,float f){
 auto a=arr.begin(),b=a;if(f<a->first)return a->second;
 while(++b!=arr.end()){if(f<=b->first)return mix(a->second,b->second,ease(a->first,b->first,f));++a;}return a->second;
}
inline float kf(float f,std::initializer_list<pair<float,float>> arr){return keys(arr,f);}
inline V kv(float f,std::initializer_list<pair<float,V>> arr){return keys(arr,f);}
enum { PLAIN=0,BRASS,IRON,GLASS,WOOD,CLOTH,LUME,STONE,GILT,SKIN,LEAF,DARK };
constexpr unsigned ivory=0xffe7ac,black=0x15131f;
const Ink gold(0xe9a83a,BRASS),silver(0xccd5d6,IRON);
struct Loom:Scene{
 void oval(Basis b,V p,V r,Ink i,int m=16,int n=10,bool smooth=true){Scene::oval(b.at(p),b.x*r.x,b.y*r.y,b.z*r.z,i,m,n,smooth);}
 using Scene::oval;
 void slab(Basis b,V p,V full,float bevel,Ink ink){
   V h=full*.5f;float e=min({bevel,h.x,h.y,h.z});V r=h-V(e);
   for(int i=0;i<3;i++){
    for(int s:{-1,1}){V d=b.p+b.dir(p)+b.z*(h.z*s);
     quad(d-b.x*r.x-b.y*r.y,d+b.x*r.x-b.y*r.y,d+b.x*r.x+b.y*r.y,d-b.x*r.x+b.y*r.y,ink);
     for(int k:{-1,1}){V c=b.at(p)+b.z*(r.z*s)+b.x*(r.x*k),a=c+b.z*(e*s),q=c+b.x*(e*k);
      quad(a-b.y*r.y,a+b.y*r.y,q+b.y*r.y,q-b.y*r.y,ink);
      if(i==0)for(int j:{-1,1}){V o=c+b.y*(r.y*j);tri(o+b.x*(e*k),o+b.z*(e*s),o+b.y*(e*j),ink);}
     }
    }
    b={b.p,b.y,b.z,b.x};h={h.y,h.z,h.x};r={r.y,r.z,r.x};p={p.y,p.z,p.x};
   }
 }
 template<typename G,typename C>void mesh(int nu,int nv,G fn,C color,bool loop=false,bool smooth=true){
  int row=nu+1;
  vector<V> pts((nu+1)*(nv+1)),ns(pts.size());
  for(int j=0;j<=nv;++j)for(int i=0;i<=nu;i++)pts[j*row+i]=fn(i/float(nu),j/float(nv));
  if(smooth)for(int j=0;j<=nv;++j)for(int i=0;i<=nu;i++){
   int a=j*row+i;int l=i? -1:loop?nu-1:0,r=i<nu?1:loop?1-nu:0;
   V dx=pts[a+r]-pts[a+l],dy=pts[a+(j<nv?row:0)]-pts[a-(j?row:0)];
   if(len2(dx)<1e-13f){int b=a+(j? -row:row);dx=pts[b+r]-pts[b+l];}
   ns[a]=unit(cross(dx,dy));
  }
  for(int j=0;j<nv;++j)for(int i=0;i<nu;i++){
   int a=j*row+i,b=a+1,c=b+row,d=a+row;
   Ink t;
   if constexpr(std::is_convertible_v<C,Ink>)t=Ink(color);
   else t=color((i+.5f)/nu,(j+.5f)/nv);
   if(t.mat<0)continue;
   if(smooth)squad(pts[a],pts[b],pts[c],pts[d],ns[a],ns[b],ns[c],ns[d],t);else quad(pts[a],pts[b],pts[c],pts[d],t);
  }
 }
 template<class F,class R>void sweep(F fn,R radius,Ink t,int n=14,int m=9,V hint=Z,float eccentric=1){
  V a=fn(.0f),u=unit(cross(unit(fn(.002f)-a),hint));
  vector<V> p(n+1),x(n+1),z(n+1);
  for(int i=0;i<=n;++i){
   float f=float(i)/n;
   V y=unit(fn(min(1.f,f+.002f))-fn(max(0.f,f-.002f)));
   u=unit(u-y*dot(u,y));if(len2(u)<.5f)u=orthogonal(y);
   float r=radius(f);
   p[i]=fn(f);x[i]=u*r;z[i]=cross(y,u)*r*eccentric;
  }
  mesh(m,n,[&](float a,float b){int i=int(b*n+.5f);return p[i]+x[i]*cosf(a*tau)+z[i]*sinf(a*tau);},t,true);
 }
 void wire(V a,V b,V c,float r,Ink t,int n=12,int m=7){
   sweep([=](float f){return bz(a,b,c,f);},[=](float){return r;},t,n,m);
 }
 void wire(V a,V b,V c,V d,float r,Ink t,int n=16,int m=7){
   sweep([=](float f){return bz(a,b,c,d,f);},[=](float){return r;},t,n,m);
 }
 void torus(V p,V x,V y,float radius,float r,Ink t,int n=40,int m=8,float from=0,float to=tau){
  V z=unit(cross(x,y));
  mesh(m,n,[&](float u,float v){float a=mix(from,to,v);return p+(x*cosf(a)+y*sinf(a))*(radius+r*cosf(tau*u))+z*(r*sinf(tau*u));},t,true);
 }
 // Turn a profile (height, radius in x, radius in z) around the local vertical.
 void turn(Basis b,std::initializer_list<V> profile,Ink t,int n=32,float power=1,bool smooth=true){
  auto p=profile.begin();int h=int(profile.size())-1;
  mesh(n,h,[&](float u,float v){V l=p[int(v*h+.5f)];float a=u*tau;return b.at(l.y*super(cosf(a),power),l.x,(l.z?l.z:l.y)*super(sinf(a),power));},t,true,smooth);
 }
 void scallop(Basis b,float len,float radius,Ink t,int count=20){
  for(int k=0;k<count;k++){
   float a=tau*k/count;
   rod(b.at(xz(a)*radius),b.at(Y*len+xz(a)*radius),radius*pi/count*.65f,t,7);
  }
 }
};
struct Print{
 Frame film;
 vector<float> depth;
 Camera cam;
 int w,h;
 Print(int W,int H):film(W,H),depth(W*H,10000.f),w(W),h(H){}
 V primary(float x,float y)const{return cam.b.z+(cam.b.x*(x-.5f*(w-1))+cam.b.y*(.5f*(h-1)-y))/cam.focal(w);}
 V ray(float x,float y)const{return unit(primary(x,y));}
 V screen(V p)const{return cam.screen(p,w,h)-V(.5f,.5f,0);}
 void soften(float focus,float aperture,float keep=.8f,float limit=12.f){
  if(aperture<=0)return;
  Frame out(w,h);V tap[24];for(int j=0;j<24;++j)tap[j]=xy(j*2.399963f)*sqrtf((j+.5f)/24);
  vector<float> rad(w*h);
  for(int i=0;i<w*h;i++){float d=depth[i];rad[i]=min(limit,aperture*max(0.f,abs(d-focus)-keep)/max(.01f,d))*(w/1024.f);}
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int b=j*w+i;float r=rad[b];V c=film.pix[b];
    if(r>.55f){
      float wt=1;V v=c*c;
      for(V e:tap){
       int k=clamp(i+int(roundf(e.x*r)),0,w-1)+w*clamp(j+int(roundf(e.y*r)),0,h-1);
       if(depth[k]<depth[b]-.25f && rad[k]<.62f*r)continue;
       V u=film.pix[k];float m=max(1.f,1.6f*lum(u)-.3f);
       wt+=m;v+=u*u*m;
      }
      c=mix(c,root(v/wt),ease(.56f,1.85f,r));
    }out.pix[b]=c;
  }
  film.pix.swap(out.pix);
 }
 Frame finish(float vignette=.31f,float halo=.23f,float grain=.009f,float exposure=1.f,V tint=V(1)){
  if(halo>0)film.halo(halo,.69f,.013f);
  auto compress=[](float u){return u>.84f?.84f+.16f*(1-expf(-6.25f*(u-.84f))):u;};
  for(int y=0;y<h;y++)for(int x=0;x<w;++x){
   int i=y*w+x;
   V c=film.pix[i]*(1-vignette*(sq(float(x)/w-.5f)+.68f*sq(float(y)/h-.5f)))*tint*exposure;
   film.pix[i]=V(compress(c.x),compress(c.y),compress(c.z))+V(signedf(i+452989)*grain);
  }
  return std::move(film);
 }
 // 4x area sampling with one lighting evaluation per contiguous patch.
 template<class Shader>void expose(const Scene& s,Camera camera,Sun sun,Shader& sh,bool high=true){
  cam=camera;
  int ss=high?2:1;Raster r(w*ss,h*ss);r.draw(s,camera,sun);
  float inv=1.f/(ss*ss);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V c=O;float near=10000.f;
   int start=x*ss+r.w*y*ss;
   int ids[4]={start,start+1,start+r.w,start+r.w+1};
   for(int k=0;k<ss*ss;k++){
    int a=ids[k];if(a<0)continue;
    int id=r.ids[a];float weight=1,xx=float(x*ss+(k&1)),yy=float(y*ss+(k>>1)),zz=r.z[a];V n=r.normal[a];
    for(int j=k+1;j<ss*ss;j++){
      int b=ids[j];if(b<0||r.ids[b]!=id)continue;
      weight++;xx+=float(x*ss+(j&1));yy+=float(y*ss+(j>>1));zz+=r.z[b];n+=r.normal[b];ids[j]=-1;
    }
    xx/=weight;yy/=weight;
    V dir=cam.b.z+(cam.b.x*(xx-.5f*(r.w-1))+cam.b.y*(.5f*(r.h-1)-yy))*(1.f/r.focal),v=unit(dir);
    if(id<0){c+=sh.sky(v)*weight;continue;}
    auto&f=s.tris[id];float d=weight/zz;near=min(near,d);V p=cam.b.p+dir*d;
    n=unit(n);if(dot(n,v)>0)n=-n;
    float nd=dot(n,sun.dir);
    float illumination=nd>0?r.shadow(p+n*(.95f/max(.001f,r.smul)),.4f/max(.001f,r.smul)):0;
    Pixel b={p,n,v,f.ink,d,-dot(n,v),nd,illumination,r.contact(a,d),a,int(xx),int(yy)};
    c+=sh.surface(b,r)*weight;
   }
   film.at(x,y)=c*inv;depth[x+w*y]=near;
  }
 }
};
struct Light{
 V key=V(1.06f,.87f,.64f),skyfill=V(.32f,.38f,.48f),bounce=V(.40f,.21f,.18f),rim=V(.41f,.38f,.28f);
 V horizon=rgb(0xffdab4),zenith=rgb(0x2eb3b5),atmos=rgb(0xf8c8a7);
 float haze=.81f,mist0=5,mist1=30,ambient=.74f,occlusion=1,shine=.8f;
 V sky(V v)const{return mix(horizon,zenith,ease(-.07f,.65f,v.y));}
 V fog(V c,float d)const{return mix(c,atmos,haze*ease(mist0,mist1,d));}
 V paint(Pixel a,const Raster&r)const{
   V al=a.ink.color,n=a.n,p=a.p,e=-a.ray,u=r.light.z;float k=sat(.09f+.91f*a.nd)*a.l;
   float ao=max(.26f,1-a.ao*occlusion),edge=p4(1-a.nv),tilt=.5f+.5f*n.y;
   V light=mix(bounce,skyfill,tilt)*ambient*sq(ao)+key*(k*ao);
   float h=sat(dot(unit(u+e),n)),shine16=p16(h);
   V spec=key*(shine16*a.l*.054f);
   V env=reflect(-e,n);
   switch(a.ink.mat){
    case LUME:return al;
    case DARK:return al*(.59f+.39f*k);
    case SKIN:light+=V(.31f,.084f,.045f)*(.26f+sat(-a.nd)*.52f);break;
    case CLOTH:light+=key*(.12f+.36f*sat(-a.nd));spec+=rim*(edge*.42f);break;
    case STONE:
      al*=1+.058f*noise(p.x*7-p.z*9,p.y*8+p.z*4)+.041f*noise(61*p.x+34*p.y,p.y*58-p.z*41);break;
    case WOOD:{
      float m=noise(12*p.x+15*p.z,p.y*.98f);
      al*=1+.076f*m+.024f*sinf(76*p.x+39*p.z+7*m);spec*=2;break;
    }
    case LEAF:light+=V(.27f,.37f,.13f)*sat(-a.nd);break;
    case BRASS:case GILT:case IRON:case GLASS:{
      float y=env.y+.12f*sinf(env.x*7.2f+env.z*4.3f);
      V bright=V(1.3f,1.16f,.99f)*(.94f*bell((y-.37f)*10)+.5f*bell((y+.32f)*14)+.36f*bell((y-.82f)*24));
      V window=sky(env)*(.31f+.48f*ease(-.1f,.09f,y))+bright;
      float lit=.32f+.68f*a.l;
      V material=al*(window*(.78f+.21f*a.nv)+root(light)*.38f)*ao*(.65f+.35f*lit);
      material+=key*((.27f*shine16+1.9f*p8(shine16))*lit)*shine;
      if(a.ink.mat==GLASS)material=mix(al*root(light),window,.26f+.56f*edge)+key*(1.53f*p4(shine16)*lit);
      if(a.ink.mat==GILT)material+=key*(.25f*edge);
      return material+rim*(.21f*edge);
    }
   }
   return al*root(light)+spec*shine+rim*(edge*ao*(.35f+.65f*sat(-a.nd)));
 }
 V surface(Pixel a,const Raster&r)const{return fog(paint(a,r),a.d);}
};
