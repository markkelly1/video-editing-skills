#pragma once
#include "tumble.hpp"
namespace kitchen::thunder {
// A little bank of parallel rays measures the *union* of the baked lobes.
// Keep an interval per lobe, merge overlaps, then match the volume in the
// smooth diagnostic. Integrating lobes independently would count the core
// several times. All coordinates here are local to one kernel.
struct Volume{
  static constexpr int M=42;
  static constexpr float span=3.6f/M;
  using Hit=std::pair<float,float>;
  struct Column{
    Hit range[10];
    int n=0;
    void add(float a,float b){
      if(a>=b)return;
      for(int i=0;i<n;){
        if(range[i].first>b||range[i].second<a){i++;continue;}
        a=min(a,range[i].first);b=max(b,range[i].second);
        range[i]=range[--n];
      }
      if(n<10)range[n++]={a,b};
    }
  };
  Column grid[M*M];
  static V pixel(V p){return {p.x/span+.5f*M,p.y/span+.5f*M,p.z};}
  void collect(Stage& s,int start){
     float low[M*M],high[M*M];
     std::fill(low,low+M*M,10.f);std::fill(high,high+M*M,-10.f);
     for(int j=start;j<int(s.tri.size());j++){
       auto[a,b,c,m]=s.tri[j];
       V p=pixel(s.verts[a].p),q=pixel(s.verts[b].p),r=pixel(s.verts[c].p);
       int x0=max(0,int(min(p.x,min(q.x,r.x))+.5f)),x1=min(M,int(max(p.x,max(q.x,r.x))+.5f));
       int y0=max(0,int(min(p.y,min(q.y,r.y))+.5f)),y1=min(M,int(max(p.y,max(q.y,r.y))+.5f));
       V e=q-p,f=r-p;float det=e.x*f.y-e.y*f.x;
       if(abs(det)<1.e-7f)continue;
       for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
         float a=x+.5f-p.x,b=y+.5f-p.y;
         float u=(a*f.y-b*f.x)/det,v=(b*e.x-a*e.y)/det;
         if(u<0||v<0||u+v>1)continue;
         float z=p.z+u*e.z+v*f.z;
         int k=y*M+x;low[k]=min(low[k],z);high[k]=max(high[k],z);
       }
     }
     for(int i=0;i<M*M;i++)grid[i].add(low[i],high[i]);
  }
  std::pair<V,float> equivalent(){
    V com={};float volume=0;
    for(int i=0;i<M*M;i++){
      auto& v=grid[i];
      for(int j=0;j<v.n;j++){
        auto [lo,hi]=v.range[j];
        float dv=span*span*(hi-lo);
        com+=V(span*(i%M+.5f-M/2),span*(i/M+.5f-M/2),.5f*(hi+lo))*dv;
        volume+=dv;
      }
    }
    return {com/max(.0001f,volume),cbrtf(volume*(.75f/pi))};
  }
};
struct Puff{
 struct Bulb{V p,r;float proxy;};
 Bulb b[10];int n=0;
 int id;float f,h,open;
 bool hero;
 float seed;
 V milk={252,234,191};
 Puff(int j,float t):id(j),f(t),h(j?1:S(38,55,t)),open(j?1:S(40,55,t)),hero(j==0),seed(tau*noise(j,117)){
    milk=mix(rgb(0xffebaf),rgb(0xfffdea),.24f+.76f*noise(id,3));
    // A broad shoulder around a smaller starch core. Offset the outer
    // wings independently, retaining several cracks down to the seed.
    add({0,.017f,0},{.64f,.61f,.59f});
    int count=4+int(noise(j,24)*3);
    for(int i=0;i<count;i++){
       float a=seed+tau*(i+.19f*randpm(id,i,61))/count;
       float lift=.49f*randpm(id,i,23)+.049f;
       float r=(.61f+.167f*randpm(id,i,35))*(1-.6f*sq(lift));
       float size=.36f+.181f*noise(id,i,98);
       V q={r*cs(a),lift,r*sn(a)};
       add(q,V(.97f+.23f*cs(a),1.14f+.34f*randpm(id,i,23),.99f+.22f*sn(a))*size);
    }
    add({.19f*randpm(id,41),.584f,.21f*randpm(id,9)},V(.468f,.419f,.49f));
    if(noise(id,30)<.82f){
      auto& parent=b[1+id%count];
      add(parent.p*1.27f+V(.07f,.246f,-.12f),V(.32f,.278f,.29f));
    }
 }
 void add(V p,V r){b[n++]={p,r,(r.x+r.y+r.z)*.323f};}
 // Six short cosine-biased visibility probes in the attached frame of the
 // lobe. Proxy spheres are for the cavity rays only, never the silhouette.
 float seen(int lobe,V p,V normal){
    V u=unit(cross(normal,abs(normal.y)>.85f?X:Y)),v=cross(u,normal);
    float sum=0;
    for(int k=0;k<6;k++){
       float a=2.399963f*k;
       float z=.32f+.11f*k;
       V d=normal*z+(u*cs(a)+v*sn(a))*sqrt(1-z*z);
       float hit=0;
       for(int j=0;j<n;j++)if(j!=lobe){
          V dp=b[j].p-p;float axis=dot(dp,d);
          if(axis<0||axis>1.33f)continue;
          float d2=dot(dp,dp)-axis*axis;
          float rad=b[j].proxy;
          float gate=S(sq(rad*1.08f),sq(rad*.91f),d2);
          hit=max(hit,gate*sat(1.31f-.74f*axis));
       }
       sum+=1-hit;
    }
    return sum/6;
 }
 void branches(Stage& m,bool control){
    if(h<.023f)return;
    Volume volume;
    for(int l=0;l<n;l++){
       auto q=b[l];
       int start=m.tri.size();
       float salt=seed+13.64f*l;
       float grow=h*(1-.33f*(1-h)*noise(id,l,11))+(l==0?.41f*h*(1-h):0);
       m.grid(hero?38:13,hero?25:9,KERNEL,[&](float u,float v){
         float a=u*tau,e=(v-.5f)*3.14157f;
         V dir={sn(a)*cs(e),sn(e),cs(a)*cs(e)};
         V p=q.p+q.r*dir;
         float x=dir.x+.48f*dir.z,y=dir.y-.72f*dir.z;
         float crack=1-S(.013f,.19f,abs(dir.x+.21f*sn(dir.y*5+salt)+.177f*dir.z));
         float air=fbm(x*2.17f+salt,y*2.27f-salt);
         float crust=fbm(x*5.12f+salt,y*4.79f+seed);
         float shape=.147f*air+.066f*crust-.223f*crack+.081f*sn(7*dir.z+salt);
         p+=q.r*dir*shape;
         p.x+=.087f*sq(dir.y)*cs(salt);
         p.z+=.091f*sq(dir.x)*sn(salt);
         float rad=len(p);
         if(rad>1.08f)p*=((1.08f+.18f*(1-expf(-4.1f*(rad-1.08f))))/rad);
         float light=control?1:seen(l,p,dir);
         float toast=sat((1-light)*.83f+.19f*crack+.08f*(.5f-crust)+.18f*sat(-p.y));
         V c=mix(milk,rgb(0xba5b16),toast*toast);
         c*=.62f+.414f*light+.058f*air+.04f*crust;
         V center=q.p*(grow*h)-Y*(.326f*(1-h));
         V pos=center+(p-q.p)*grow;
         return Point(pos,c,p.x*10+p.z*4+salt,p.y*10-p.z*8+seed);
       },true);
       if(control)volume.collect(m,start);
    }
    if(control){
      auto [com,r]=volume.equivalent();
      m.verts.clear();m.tri.clear();
      if(r>.001f)m.egg(com,V(1.06f,.97f,1.f/(1.06f*.97f))*r,milk,KERNEL,hero?54:21,hero?38:14);
    }
 }
 // Four scored valves share a foot at the germ. Each meridian twists
 // farther toward the point, curving back around the expanding starch.
 void hull(Stage& m){
   float browning=sat(.38f+noise(id,6)*.49f);
   for(int leaf=0;leaf<4;leaf++){
      float lag=(.77f+.32f*noise(leaf,id,31))*open;
      m.grid(hero?17:5,hero?32:7,SEED,[&](float u,float v){
         float a=(leaf+u)*pi*.5f+seed;
         a+=.084f*cs(v*7+seed)+.041f*sn(17*v+leaf)*open+.39f*lag*sq(v);
         float r=.417f*powf(pos(sn(pi*v)),.77f)*(.66f+.644f*v);
         r*=1+.039f*cs(4*a)+.024f*cs(12*a+.7f*sn(9*v));
         float y=.493f*(1-cs(pi*v))*(1-.28f*open);
         float turn=lag*(.31f+2.02f*powf(v,2.47f)+.17f*sq(2*u-1));
         float radial=(r*cs(turn)+y*sn(turn))*(1-.22f*open*sq(2*u-1));
         float up=-.48f+y*cs(turn)-r*sn(turn)-.042f*open;
         float scale=1-sq(open)*(hero?.44f:.64f+.17f*noise(leaf,id,76));
         radial*=scale;
         up=mix(up,-.52f+(up+.52f)*scale,open);
         float pleat=1+.074f*open*sn(18*u+3*leaf+7*v);
         V p={radial*cs(a)*pleat,up+.031f*open*sn(13*u+2*leaf),radial*sn(a)*.89f};
         p.z*=1-.17f*(1-open)*g(cs(a),.32f,.41f)*g(v,.34f,.27f);
         float shade=.42f+.25f*sn(pi*v)+.22f*sn(4*a+1.7f*v)+.17f*fnoise(8*v+leaf,u*4);
         V color=mix(rgb(0xb22904),rgb(0xffba13),sat(shade+.23f*v));
         color=mix(color,rgb(0x893d04),sat(browning*open+.23f*(1-shade)));
         color=mix(color,rgb(0xffdf83),(1-open)*S(.32f,.13f,abs(cs(a)-.32f+.04f*sn(v*29)))*g(v,.26f,.27f));
         color=mix(color,rgb(0xffdf94),.78f*S(.137f,0,abs(.5f-u))*S(.46f,.03f,v));
         return Point(p,color,a*4,v*15);
      });
   }
   m.egg({0,-.476f-.057f*open,0},{.127f,.081f,.136f},rgb(0xe9c184),SEED,hero?19:8,hero?11:5);
 }
 void emit(Lens&s,Stage&m,const Kernel& k){
    m.verts.clear();m.tri.clear();
    branches(m,s.control);hull(m);
    int base=s.verts.size();
    float size=id?k.size:10.19f;
    // Resolve the last fraction of a millimetre against the actual
    // porcelain using the lowest baked vertex, following the sloped rim.
    float above=k.p.y-plateHeight(k.p);
    float contact=S(1.59f*k.size,1.07f*k.size,above);
    float adjust=0;
    if(contact>0){
      float gap=50;
      for(auto& v:m.verts){
        V p=k.p+k.body.dir(v.p*size);
        gap=min(gap,p.y-plateHeight(p));
      }
      adjust=contact*clamp(gap,-2.6f,3.5f);
    }
    for(auto v:m.verts){
       v.p=k.p+k.body.dir(v.p*size)-Y*adjust;
       v.n=k.body.dir(v.n);
       s.verts.push_back(v);
    }
    for(auto t:m.tri)s.tri.push_back({t.a+base,t.b+base,t.c+base,t.mat});
 }
};
}
