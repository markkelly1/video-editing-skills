#pragma once
#include "lens.hpp"
enum Surface{LEAF=1,STEM,FRUIT,PEEL,DROP,TRACK,LIP,BEAD};
V sun=unit(V(-.627f,.779f,-1.01f)),leaf=col(0x3c9527),peel=col(0xea6c0c),orange=col(0xffa41f),pith=col(0xffe295);
const float lip=1.83f,fill=1.652f,base=.119f,radius=.568f,well=.538f;
float peak(float x,float m,float w){return gauss((x-m)/w);}
V bend(V r,V n,float ratio){
 float a=-dot(n,r),disc=1.f-ratio*ratio*(1-a*a);
 if(disc<=.00001f)return reflect(r,n);
 return r*ratio+n*(ratio*a-sqrt(disc));
}
float fresnel(float f0,float cosine){return f0+(1-f0)*powf(1-sat(cosine),5.f);}
struct SurfaceDetail{
 Stage&S;
 float t;
 V position(float a,float y,float r=radius){return V(sin(a)*r,y,cos(a)*r);}
 void mint(){
  V root(.229f,1.612f,.012f);
  auto stem=[&](float u){return root+V(.084f*u,.426f*u,.014f*sin(u*PI));};
  S.pipe(21,7,[&](float u){V p=stem(u);return Point{p,leaf,.009f,STEM};});
  for(int i=0;i<6;++i){
   V dir[]={V(.41f,.181f,.086f),V(.219f,.163f,-.29f),V(-.401f,.151f,.061f),V(.339f,.239f,.146f),V(-.273f,.217f,-.171f),V(.076f,.273f,.079f)};
   float offset=.26f+.122f*i;
   V start=stem(offset);
   V mid=dir[i]+V(.016f*sin(4*t+i),.014f*sin(3.42f*t+.24f*i),.02f*cos(t*3.2f));
   V tangent=unit(cross(mid,V(.04f,1,.719f)));
   V normal=unit(cross(tangent,mid));
   tangent=rot(tangent,unit(mid),.56f*sin(i*3.67f));normal=unit(cross(tangent,mid));
   S.mesh(17,71,[&](float u,float v){
    float k=2*u-1,w=powf(max(0.f,sin(PI*v)),.773f);
    float vein=abs(k)*w*.061f;
    float width=(.116f-.006f*i)*w*(1+.068f*sin(37*PI*v));
    V p=start+mid*v+tangent*(width*k)+normal*(.111f*w+vein-.06f*v*v+.008f*sin(39*v-3.1f*abs(k))*w);
    return Point{p,leaf,V(k,v,float(i)),LEAF};
   });
  }
 }
 void garnish(){
  V center(-.413f,1.769f,.198f);
  Axes R=Axes{}.turn(Z,.284f).turn(Y,-.521f).turn(X,-.133f);
  for(float s:{-1.f,1.f}){
   S.mesh(116,19,[&](float u,float v){
    float a=u*TAU;
    float d=v*.335f,h=.046f+.009f*ss(.92f,.998f,v);
    V q=V(cos(a)*d,sin(a)*d,s*h);
    return Point{center+R(q),orange,q,FRUIT};
   });
  }
  S.mesh(116,18,[&](float u,float v){
   float a=u*TAU;
   float r=.335f+.009f*sin(PI*v)+.0022f*sin(29*a);
   V q(r*cos(a),r*sin(a),mix(-.055f,.055f,v));
   return Point{center+R(q),peel,q,PEEL};
  });
  mint();
 }
 float channel(float y,int i)const{
  float x[]={-.209f,.469f,-.641f};
  return x[i]+.027f*sin(y*5.51f+i)+.009f*sin(y*14.92f-i)+.006f*noise(y*53.78f,i);
 }
 void dew(){
  RNG rng{2381733};
  float pos[]={1.482f-1.29f*ss(1.361f,4.958f,t),1.16f-.817f*ss(.43f,3.391f,t),1.56f-.614f*ss(3.171f,5.91f,t)};
  for(int i=0;i<1078;++i){
   float a=rng.span(-1.741f,1.717f),y=rng.span(.117f,1.797f);
   float size=.003f+.0184f*powf(rng.r(),4.1f);
   size*=.89f+.121f*ss(.01f,2.37f,t);
   for(int j=0;j<3;j++){
    if(abs(channel(y,j)-a)<.067f&&y>pos[j])size*=.116f;
   }
   V p=position(a,y,radius-.238f*size);
   float q=1.f+size*6.2f;
   S.oval(p,V(size,q*size,size*.779f),V(1),DROP,Axes{}.turn(Y,a),size>.0091f?13:8,V(size,a,y));
  }
  for(int i=0;i<3;++i){
   float y=pos[i],a=channel(y,i),size=.025f+.018f*ss(1.585f,.115f,y);
   float speed=ss(.119f,.91f,t);
   V center=position(a,y,radius+.0041f);
   float length=size*(1.143f+.223f*speed);
   S.oval(center,V(size,length,size*.789f),V(1),DROP,Axes{}.turn(Y,a),31,V(size,a,y));
   float end=min(lip-.104f,y+.273f*speed);
   S.pipe(52,11,[&](float u){
    float v=mix(y,end,u);
    V p=position(channel(v,i),v,radius-.0021f);
    return Point{p,V(1),size*(.103f+.709f*powf(1-u,4.f)),TRACK};
   });
  }
  for(float y:{.029f,lip}){
   S.pipe(138,13,[&](float u){return Point{position(u*TAU,y,radius-.014f),V(1),.015f,LIP};});
  }
 }
};
struct Bubble{V p;float r;};
struct Soda{
 float t;
 static constexpr int bins=36;
 vector<Bubble> bed[bins];
 int index(float y)const{return max(0,min(bins-1,int(y/fill*bins)));}
 Soda(float t):t(t){
  RNG r{553101};
  for(int i=0;i<735;++i){
   float a=r.r()*TAU,dist=.456f*sqrt(r.r());
   float phase=r.r(),speed=r.span(.104f,.293f);
   float u=frac(phase+t*speed);
   float y=mix(base+.014f,fill-.019f,u*(.628f+.372f*u));
   float radius=(.0036f+.0122f*powf(r.r(),3.1f))*(.49f+.76f*u);
   if(i<157){
    y=fill-r.span(.003f,.029f);
    dist=well-r.span(.016f,.049f);
    radius*=.72f;
   }
   V p(dist*cos(a)+.016f*sin(i+6.79f*t),y,dist*sin(a)+.021f*cos(4.613f*t+i));
   for(int j=index(p.y-radius);j<=index(p.y+radius);++j)bed[j].push_back({p,radius});
  }
 }
 float hit(V o,V d,float lim,V &N,float&rad)const{
  float y=o.y+d.y*lim,a=min(o.y,y),b=max(o.y,y);
  float best=lim;
  for(int k=index(a);k<=index(b);k++){
   for(auto &e:bed[k]){
    V delta=o-e.p;
    float r=e.r;
    float closest=-dot(d,delta);
    if(closest<=0||closest>=best)continue;
    V miss=delta+d*closest;
    float h=r*r-dot(miss,miss);
    if(h<=0)continue;
    best=closest-sqrt(h);
    N=(delta+d*best)/r;
    rad=r;
   }
  }
  return best;
 }
};
struct Ice{
 V p,w;
 Axes A;
 Ice(V p,float w,float a,float t):p(p+Y*(.026f*sin(2.47f*t+4*a))),w(w,w*.903f,w*.95f){
  A=Axes{}.turn(Y,a+.093f*sin(1.86f*t+a)).turn(X,.331f*sin(a+.987f*t)).turn(Z,.42f*cos(a+.42f*t));
 }
 float hit(V o,V d,float lim,V& N,V& attr)const{
  V a=A.local(o-p),u=A.local(d);
  V inv=V(1.f)/(u+V(.0000001f));
  V t0=(-w-a)*inv,t1=(w-a)*inv;
  V lower=vmin(t0,t1),upper=vmax(t0,t1);
  float t=max({lower.x,lower.y,lower.z,.0001f}),end=min({upper.x,upper.y,upper.z,lim});
  if(t>=end)return lim;
  const float bevel=.045f;
  for(int i=0;i<6&&t<end;i++){
   V q=a+u*t;
   V b=V(abs(q.x),abs(q.y),abs(q.z))-w+V(bevel);
   V l=vmax(b,V(0));
   float dist=length(l)-bevel;
   if(dist<.0015f){
    V local(copysignf(l.x,q.x),copysignf(l.y,q.y),copysignf(l.z,q.z));
    N=A(unit(local));
    attr=q;
    return t;
   }
   t+=dist;
  }
  return lim;
 }
};
