#pragma once
#include "lens.hpp"
#include <initializer_list>
#include <functional>
#include <string>
using std::abs;
using std::clamp;
inline float pow4(float v){return sq(sq(v));}
inline float pow8(float v){return sq(pow4(v));}
inline float pow16(float v){return sq(pow8(v));}
inline float bell(float v){return expf(-v*v);}
inline float window(float a,float b,float c,float d,float v){return ease(a,b,v)*ease(d,c,v);}
inline float signpow(float x,float p){return copysignf(powf(abs(x),p),x);}
inline V root(V c){return V(sqrtf(max(0.f,c.x)),sqrtf(max(0.f,c.y)),sqrtf(max(0.f,c.z)));}
inline V bez(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline V bez(V a,V b,V c,V d,float t){return mix(bez(a,b,c,t),bez(b,c,d,t),t);}
inline float noise3(V v){
 int i=floorf(v.z);return mix(noise(v.x+i*161,v.y+i*79),noise(v.x+(i+1)*161,v.y+(i+1)*79),curve(v.z-i));
}
inline float fbm(float x,float y,int k=5,float persistence=.47f){
 float a=1,v=0;for(int i=0;i<k;i++){v+=a*noise(x,y);float u=1.62f*x-1.19f*y;y=1.19f*x+1.62f*y;x=u;a*=persistence;}return v;
}
struct Press:Scene{
 template<class F>void patch(int U,int H,Ink ink,F gen,bool wrap=false,bool crosswrap=false,bool facet=false){
   vector<V> p((U+1)*(H+1)),n(p.size());
   for(int v=0;v<=H;v++)for(int u=0;u<=U;u++)p[u+v*(U+1)]=gen(float(u)/U,float(v)/H);
   if(!facet)for(int v=0;v<=H;v++)for(int u=0;u<=U;u++){
     int i=u+v*(U+1);
     int a=u==0?(wrap?U-1:0):-1,b=u==U?(wrap?1-U:0):1;
     V dx=p[i+b]-p[i+a],dy=p[i+(U+1)*(v==H?(crosswrap?1-H:0):1)]-p[i+(U+1)*(v==0?(crosswrap?H-1:0):-1)];
     if(len2(dx)<1e-14f){int j=i+(v==0?U+1:-1-U);dx=p[j+b]-p[j+a];}
     n[i]=unit(cross(dx,dy));
   }
   for(int v=0;v<H;v++)for(int u=0;u<U;u++){
      int a=u+v*(U+1),b=a+1,c=b+U+1,d=c-1;
      if(facet)quad(p[a],p[b],p[c],p[d],ink);
      else squad(p[a],p[b],p[c],p[d],n[a],n[b],n[c],n[d],ink);
   }
 }
 void lathe(Basis b,Ink ink,std::initializer_list<std::pair<float,float>> pts,int nu=60,bool round=true){
   vector<std::pair<float,float>> points(pts);
   int count=points.size();
   vector<V> nr;
   for(int i=0;i<count;i++){
     auto [y,r]=points[i];
     auto [a,h]=points[max(0,i-1)];
     auto [c,k]=points[min(count-1,i+1)];
     nr.push_back(unit(unit(V(y-a,h-r,0))+unit(V(c-y,r-k,0))));
   }
   for(int i=0;i<nu;i++){
     V u=b.dir(xz(tau*i/nu)),v=b.dir(xz(tau*((i+1)%nu)/nu));
     for(int j=1;j<count;j++){
       auto [y,r]=points[j-1]; auto [h,s]=points[j];
       V o=b.at(0,y),p=b.at(0,h);
       V n=round?nr[j-1]:unit(V(h-y,r-s,0)),l=round?nr[j]:n;
       squad(o+u*r,o+v*r,p+v*s,p+u*s,u*n.x+b.y*n.y,v*n.x+b.y*n.y,v*l.x+b.y*l.y,u*l.x+b.y*l.y,ink);
     }
   }
 }
 void tor(V p,V ax,V ay,float r,float w,Ink ink,int U=48,int H=8){
   V az=unit(cross(ax,ay));
   patch(U,H,ink,[&](float s,float t){return p+(ax*cosf(s*tau)+ay*sinf(s*tau))*(r+w*cosf(t*tau))+az*(w*sinf(t*tau));},true,true);
 }
 template<class Path,class Radius> void sweep(int h,int sides,Ink ink,Path path,Radius radius,V lateral=Z){
    vector<V> p,n,k;
    for(int i=0;i<=h;i++){
      float t=float(i)/h;V a=path(t),m=unit(path(min(1.f,t+.001f))-path(max(0.f,t-.001f)));
      if(abs(dot(m,lateral))>.99f)lateral=orthogonal(m);
      V u=unit(cross(lateral,m));lateral=cross(m,u);
      auto r=radius(t);
      p.push_back(a);n.push_back(u*r.x);k.push_back(lateral*r.y);
    }
    patch(sides,h,ink,[&](float s,float t){int i=int(t*h+.5f);return p[i]+n[i]*cosf(s*tau)+k[i]*sinf(s*tau);},true);
 }
 void cord(V a,V b,V c,V d,float r,float end,Ink ink,int h=24,int sides=8,V l=Z){
   sweep(h,sides,ink,[&](float t){return bez(a,b,c,d,t);},[&](float t){return V(mix(r,end,t));},l);
 }
 void cushion(Basis b,V size,float w,Ink ink,int steps=3){
   V inner=size*.5f-w;
   for(int i=0;i<3;i++)for(int k:{-1,1}){
     V a=i==0?b.x:i==1?b.y:b.z,c=i==0?b.y:i==1?b.z:b.x,d=i==0?b.z:i==1?b.x:b.y;
     float m=i==0?inner.x:i==1?inner.y:inner.z,h=i==0?inner.y:i==1?inner.z:inner.x,j=i==0?inner.z:i==1?inner.x:inner.y;
     int n=steps*2+1;auto arc=[&](float u){float v=u*n;return v<=steps?-(steps-v)/steps:(v-steps-1)/steps;};
     patch(n,n,ink,[&](float u,float v){
       float x=arc(u),y=arc(v);
       return b.p+a*(m*k)+c*copysignf(h,u-.5f)+d*copysignf(j,v-.5f)+unit(a*k+c*x+d*y)*w;
     });
   }
 }
};
struct Sample{
 V p,n,eye,base,ref;
 int m;
 float d,nv,nl,sh,ao;
};
struct Lens{
 int w,h,s; Camera cam;Sun sun;
 Raster r;Frame f;vector<float> depth;
 Lens(int width,int height,int ss=2):w(width),h(height),s(ss),r(width*ss,height*ss),f(width,height),depth(w*h,1e4f){}
 void view(V eye,V target,float span,float roll=0){
    cam.look(eye,target,360/pi*atanf(span/(2*len(eye-target))),roll);
 }
 void light(V v,V target,float span,int size=1600,float bias=.009f){
   sun={unit(v),target,span,min(size,int(w*1.75f)),bias};
 }
 V ray(float x,float y)const{
   return cam.b.z+(cam.b.x*(x-.5f*(w-1))+cam.b.y*(.5f*(h-1)-y))*(1.f/(r.focal/s));
 }
 // Shade once per visible triangle per pixel. Keep all coverage samples at silhouettes.
 template<class Surface,class Sky>void shoot(Press& p,Surface shader,Sky sky,float ambient=.34f){
   r.draw(p,cam,sun);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int base=s*(y*r.w+x);V sum;float near=1e4;
     int mask=0;
     for(int k=0;k<s*s;k++){
       if(mask&(1<<k))continue;
       int i=base+k%s+(k/s)*r.w,id=r.ids[i],count=1;
       float dx=k%s,dy=k/s,d=r.z[i];V n=r.normal[i];
       for(int j=k+1;j<s*s;j++){int a=base+j%s+(j/s)*r.w;if(r.ids[a]==id){mask|=1<<j;count++;dx+=j%s;dy+=j/s;n+=r.normal[a];d+=r.z[a];}}
       V v=ray(x+(dx/count+.5f)/s-.5f,y+(dy/count+.5f)/s-.5f);
       if(id==-1){sum+=sky(unit(v))*count;continue;}
       d=count/d;near=min(near,d);
       V pos=cam.b.p+v*d,eye=-unit(v);n=unit(n);if(dot(n,eye)<0)n=-n;
       float nl=dot(n,sun.dir),sh=sun.resolution>1?r.shadow(pos+n*(1.25f/r.smul)):1.f;
       const auto &a=p.tris[id].ink;
       float ao=ambient>0?r.contact(i,d,ambient):0;
       sum+=shader(Sample{pos,n,eye,a.color,reflect(-eye,n),a.mat,d,dot(n,eye),nl,sh,ao})*count;
     }
     f.at(x,y)=sum/float(s*s);depth[y*w+x]=near;
   }
 }
 void lensblur(float focus,float aperture,float keep=.25f,float maximum=12){
   Frame buf(w,h);
   V taps[32];for(int k=0;k<32;k++)taps[k]=xy(k*2.39996f)*sqrtf((k+.5f)/32);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int j=y*w+x;float z=depth[j];float rad=min(maximum,aperture*max(0.f,abs(z-focus)-keep)/z)*w/1024;
     V c=f.pix[j];
     if(rad>.53f){
       V sum=c*c;float wt=1;
       for(auto v:taps){
         int a=clamp(int(x+.5f+v.x*rad),0,w-1),b=clamp(int(y+.5f+v.y*rad),0,h-1);
         int i=b*w+a;if(depth[i]<z-.6f&&abs(depth[i]-focus)<.56f*abs(z-focus))continue;
         V q=f.pix[i];sum+=q*q;wt++;
       }
       c=mix(c,root(sum/wt),ease(.53f,1.7f,rad));
     }
     buf.pix[j]=c;
   }
   f.pix.swap(buf.pix);
 }
 void print(float vign=.45f,float grain=.009f,float shoulder=.84f,float exposure=1){
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     float v=sq(float(x)/w-.5f)+sq(float(y)/h-.5f)*.65f;
     V c=f.at(x,y)*(exposure*(1-vign*v));
     float g=signedf(x,y)*grain;
     auto channel=[&](float x){return (x<=shoulder?x:1-(1-shoulder)*expf((shoulder-x)/(1-shoulder)))+g;};
     f.at(x,y)=V(channel(c.x),channel(c.y),channel(c.z));
   }f.output();
 }
};
