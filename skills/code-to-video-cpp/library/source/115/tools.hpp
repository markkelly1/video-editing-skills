#pragma once
#include "stage.hpp"
constexpr V black{}, O{};
inline V xy(float a){return {cs(a),sn(a),0};}
inline V xz(float a){return {cs(a),0,sn(a)};}
inline V rot(V p,V axis,float a){return p*cs(a)+cross(axis,p)*sn(a)+axis*(dot(axis,p)*(1-cs(a)));}
inline float cusp(float v,float k){return copysignf(powf(abs(v),k),v);}
inline float tile(float a){return abs(frac(a)-.5f);}
inline float p4(float a){return sq(sq(a));}
inline float p8(float a){return sq(p4(a));}
inline float p16(float a){return sq(p8(a));}
inline float p32(float a){return sq(p16(a));}
inline float p64(float a){return sq(p32(a));}
inline float fb(float x,float y){
    int i=floorf(x),j=floorf(y);float a=smooth(x-i),b=smooth(y-j);
    return mix(mix(randpm(i,j),randpm(i+1,j),a),mix(randpm(i,j+1),randpm(i+1,j+1),a),b);
}
inline float fbm(float a,float b){
    return fb(a,b)+.53f*fb(1.8f*a+b,1.8f*b-a)+.28f*fb(4.1f*a,4.1f*b)+.16f*fb(7.2f*a-b,7.2f*b+a);
}
inline V ik(V a,V b,V pole,float l,float r){
    V d=b-a;float L=max(.001f,len(d));d=d/L;
    float u=clamp((l*l-r*r+L*L)/2/L,0.f,l);
    return a+d*u+unit(pole-d*dot(d,pole))*sqrt(pos(l*l-u*u));
}
inline Frame alignY(V p,V d,V guide=Z){
    V y=unit(d),x=unit(cross(y,abs(dot(guide,y))>.998f?(abs(y.y)<.99f?Y:X):guide));return {p,x,y,cross(x,y)};
}
inline Frame scaled(Frame f,float s){return {f.p,f.x*s,f.y*s,f.z*s};}
inline V basis(float t,std::initializer_list<V> knots){
    int n=knots.size(); t=sat(t)*(n-1);
    int i=min(int(t),n-2);
    auto b=knots.begin();return spline(b[max(0,i-1)],b[i],b[i+1],b[min(n-1,i+2)],t-i);
}
inline V palette(float u,std::initializer_list<V> c){
    float v=sat(u)*(c.size()-1);int i=min((int)c.size()-2,int(v));return mix(c.begin()[i],c.begin()[i+1],v-i);
}
struct Film{
 Stage& s;float t;bool plain;
 Film(Stage& s):s(s),t(s.t),plain(s.control){}
 void quad(V a,V b,V c,V d,V col,Material m=MATTE){
   int k=s.verts.size();V n=unit(cross(b-a,d-a));
   s.verts.insert(s.verts.end(),{{s.F(a),s.F.dir(n),col,0,0},{s.F(b),s.F.dir(n),col,len(b-a),0},{s.F(c),s.F.dir(n),col,len(b-a),len(d-a)},{s.F(d),s.F.dir(n),col,0,len(d-a)}});
   s.tri.push_back({k,k+1,k+2,m});s.tri.push_back({k,k+2,k+3,m});
 }
 void block(V p,V x,V y,V z,V c,Material m=MATTE){
   for(int i=0;i<3;i++){
     for(int j:{-1,1}){V a=p+z*j;quad(a-x-y,a+x-y,a+x+y,a-x+y,c,m);}
     V q=x;x=y;y=z;z=q;
   }
 }
 void box(V p,V size,V c,Material m=MATTE){block(p,X*size.x*.5f,Y*size.y*.5f,Z*size.z*.5f,c,m);}
 void beam(V a,V b,float w,float h,V col,Material m=MATTE,V guide=Z){
   Frame f=alignY((a+b)*.5f,b-a,guide);
   block(f.p,f.x*w*.5f,(b-a)*.5f,f.z*h*.5f,col,m);
 }
 void egg(V p,V r,V c,Material m=MATTE,int n=16,int a=10,Frame ax={}){s.egg(p,r,c,m,n,a,ax);}
 void bead(V p,float r,V c,Material m=MATTE,int n=10){s.egg(p,white*r,c,m,n,n*2/3);}
 void pole(V a,V b,float r,float R,V c,Material m=MATTE,int n=16,bool caps=true,V guide=Z){
    auto f=alignY(a,b-a,guide);V D=b-a;
    s.grid(n,1,m,[&](float u,float v){
       V p=a+D*v+(f.x*cs(tau*u)+f.z*sn(tau*u))*mix(r,R,v);
       return Point(p,c,tau*r*u,len(D)*v);
    },true);
    if(caps) for(int i:{0,1}){
      V p=i?b:a;float rad=i?R:r;
      for(int j=0;j<n;j++){
        float l=j*tau/n,h=(j+1)*tau/n;
        V l0=p+(f.x*cs(l)+f.z*sn(l))*rad,l1=p+(f.x*cs(h)+f.z*sn(h))*rad;quad(p,l0,l1,(l1+p)*.5f,c,m);
      }
    }
 }
 void rod(V a,V b,float r,V c,Material m=MATTE,int n=12){pole(a,b,r,r,c,m,n);}
 void arc(V p,V x,V y,float r,float w,float a,float b,V c,Material m=MATTE,int n=40,int l=8){
   s.tube(n,l,m,c,[&](float u){float t=mix(a,b,u);return p+(x*cs(t)+y*sn(t))*r;},w,cross(x,y));
 }
 void ring(V p,V x,V y,float r,float w,V c,Material m=MATTE,int n=40,int l=8){arc(p,x,y,r,w,0,tau,c,m,n,l);}
 void band(V p,V x,V y,float r,float w,float depth,float a,float b,V c,Material m=MATTE,int n=40){
   V z=unit(cross(x,y))*depth*.5f;float a0=r-w*.5f,a1=r+w*.5f;
   V l=x*cs(a)+y*sn(a);for(int j=1;j<=n;j++){
     float h=mix(a,b,j/float(n));V u=x*cs(h)+y*sn(h);
     quad(p+z+l*a0,p+z+l*a1,p+z+u*a1,p+z+u*a0,c,m);
     quad(p-z+l*a0,p-z+l*a1,p-z+u*a1,p-z+u*a0,c,m);
     for(float r:{a0,a1})quad(p+z+l*r,p-z+l*r,p-z+u*r,p+z+u*r,c,m);
     if(j==1||j==n){V m0=j==1?l:u;quad(p+z+m0*a0,p-z+m0*a0,p-z+m0*a1,p+z+m0*a1,c,m);}
     l=u;
   }
 }
 void cord(V a,V b,V c,V d,float r,float R,V col,Material mat=MATTE,int n=20,int w=8){
   s.tube(n,w,mat,col,[&](float u){return cubic(a,b,c,d,u);},[&](float u){return mix(r,R,u);});
 }
 template<class Fun> void profile(V a,V b,Fun radius,V c,Material mat=MATTE,int ar=20,int ax=16,V guide=Z){
   auto f=alignY(a,b-a,guide);
   s.grid(ar,ax,mat,[&](float u,float v){
     V q=radius(v);
     return Point(mix(a,b,v)+f.x*(q.x*cs(u*tau))+f.z*(q.y*sn(u*tau)+q.z),c,u*tau*radius(.5f).x,v*len(b-a));
   },true);
 }
 void limb(V a,V b,float r,float R,V c,Material mat=MATTE,float muscle=.12f,int ar=16){
   profile(a,b,[&](float v){
     float w=mix(r,R,v)+r*muscle*sn(pi*powf(v,.74f));
     return V(w,w*(.87f+.1f*sn(pi*v)),r*.11f*sn(pi*v));
   },c,mat,ar,9);
 }
 // Contact darkening sampled in inverse depth. Vary the physical radius with perspective.
 float contact(int x,int y,float span=16)const{
    int i=x+y*s.W;float z=s.hits[i].depth;
    float scale=s.cam.lens*z;
    int r=clamp(int(scale*span),3,23),d=max(1,r/3);
    if(min({x,y,s.W-1-x,s.H-1-y})<r)return 1;
    auto sample=[&](int a,int length){
      float w=s.hits[i+a].depth, h=(w-z)*s.cam.lens/(max(w,.0000001f)*length);
      return sat((h-.25f)*.73f)*sat(1.2f-h*.099f);
    };
    return 1-.066f*(sample(d,d)+sample(-d,d)+sample(d*s.W,d)+sample(-d*s.W,d)+sample(r+d*s.W,r)+sample(-r-d*s.W,r)+sample(d-r*s.W,r)+sample(-d+r*s.W,r));
 }
 V ray(float x,float y)const{
    return -s.cam.f.z+(s.cam.f.x*(x+.5f-s.cam.w2)+s.cam.f.y*(s.cam.h2-y-.5f))/s.cam.lens;
 }
 template<class Shade,class Sky> void expose(Shade fn,Sky sky){
   if(s.LS)s.raster<true>();
   s.raster<false>();
   s.color.assign(s.w*s.h,{});s.z.assign(s.w*s.h,0);
   for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
      int k=j*s.w+i,x=i*2,y=j*2,o=x+y*s.W;
      auto a=s.hits[o],b=s.hits[o+1],c=s.hits[o+s.W],d=s.hits[o+s.W+1];
      s.z[k]=max(max(a.depth,b.depth),max(c.depth,d.depth));
      auto eval=[&](Hit q,int x,int y){return q.t<0?sky(ray(x,y)):fn(s.surface(q),x,y);};
      if(a.t==b.t&&a.t==c.t&&a.t==d.t){
        Hit q={(a.depth+d.depth)*.5f,(a.u+d.u)*.5f,(a.v+d.v)*.5f,a.t};
        s.color[k]=eval(q,x,y);
      }else s.color[k]=(eval(a,x,y)+eval(b,x+1,y)+eval(c,x,y+1)+eval(d,x+1,y+1))*.25f;
   }
 }
 V light(Surface a,V amb,V key,V fill,V rim,float bias=2.f,float gloss=1.f){
   V n=a.n,v=a.view,l=unit(s.light.f.p-a.p);
   float nd=dot(n,l),h=s.visibility(a.p+n*bias*.45f,bias);
   float sun=pos(nd*.85f+.15f)*(.13f+.87f*h),fres=sq(1-pos(dot(n,v)));
   bool metal=a.mat==METAL||a.mat==BRASS||a.mat==STEEL;
   float shiny=metal?1.1f:a.mat==GEM?.86f:a.mat==FACE?.12f:a.mat==EYE?.44f:.06f;
   float sp=pos(dot(n,unit(v+l))),spec=(p16(sp)*.24f+p64(sp))*h;
   float cool=pos(.12f+dot(n,V(.59f,.73f,.25f)));
   float cut=pos(dot(n,V(.62f,.46f,-.67f)));
   V lit=a.c*(amb+key*sun+fill*cool+rim*cut);
   if(metal){
     V r=n*(2*dot(n,v))-v;
     float stripe=bell((r.y+.19f)*8)+.52f*bell((r.y-.7f)*11);
     lit=lit*(.82f+.46f*stripe+.38f*S(.1f,.32f,r.y))+V(101,85,56)*stripe;
   }
   lit+=key*(214*shiny*spec*gloss)+rim*((38+92*shiny)*fres*(.26f+.74f*cut));
   return lit;
 }
 // Restoring edge samples in the print. Broad halation only from bright regions.
 void finish(float strength=.26f,float width=.015f,float vign=.22f,float grain=2.f,float knee=217.f,float blackfloor=2){
   auto bright=s.color;
   for(auto& q:bright)q*=sat((luma(q)-155)*.009f);
   int r=max(1,int(width*s.w));
   auto glow=s.blur(bright,r);auto near=s.blur(bright,max(1,r/4),1);
   auto tone=[&](float v){return v<knee?v:knee+(255-knee)*(1-expf((knee-v)/(255-knee)));};
   for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
      int k=i+j*s.w;float x=(i+.5f)/s.w-.5f,y=(j+.5f)/s.h-.5f;
      V q=(s.color[k]+(glow[k]*.64f+near[k]*.36f)*strength)*(1-vign*(sq(x)*3.2f+sq(y)*2.3f));
      s.color[k]=V(tone(q.x),tone(q.y),tone(q.z))+white*(grain*randpm(i,j)+blackfloor);
   }
 }
 void soft(float a,float b,float w=.0025f,float amount=.68f){
   auto blur=s.blur(s.color,max(1,int(w*s.w)));
   for(int k=0;k<s.w*s.h;k++)s.color[k]=mix(s.color[k],blur[k],amount*S(a,b,1/max(.000001f,s.z[k])));
 }
};
