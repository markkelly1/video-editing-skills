#pragma once
#include "press.hpp"
constexpr V O{};
float smooth5(float a,float b,float t){t=sat((t-a)/(b-a));return t*t*t*(10+t*(-15+6*t));}
float gauss(float a){return expf(-a*a);}
float hypot2(float a,float b){return sqrtf(a*a+b*b);}
float ink(float d,float width=.006f){return s(width,-width,d);}
float seg(float x,float y,float a,float b,float c,float d){
 float u=c-a,v=d-b,k=sat(((x-a)*u+(y-b)*v)/max(1.e-8f,u*u+v*v));
 return hypot2(x-a-u*k,y-b-v*k);
}
float disk(float x,float y,float r){return hypot2(x,y)-r;}
float rbox(float x,float y,float w,float h,float r){
 float a=abs(x)-w+r,b=abs(y)-h+r;
 return hypot2(max(0.f,a),max(0.f,b))+min(0.f,max(a,b))-r;
}
float pos(float x){return max(0.f,x);}
float signpow(float x,float a){return copysignf(powf(abs(x),a),x);}
V turn(V f,V a,float t){return f*cosf(t)+cross(a,f)*sinf(t)+a*dot(a,f)*(1-cosf(t));}
V spline(V a,V b,V c,V d,float u){return b+((c-a)+((a*2-b*5+c*4-d)+(b*3-c*3+d-a)*u)*u)*(.5f*u);}
template<class C> V through(const C&line,float u){
 int n=int(line.size())-1;float f=sat(u)*n;int i=min(n-1,int(f));
 return spline(line[max(i-1,0)],line[i],line[i+1],line[min(i+2,n)],f-i);
}
V planar(V p,V n,V u){return u-n*dot(u,n);}
V xy(float a){return {cosf(a),sinf(a),0};}
V xz(float a){return {cosf(a),0,sinf(a)};}
void Stage::box(int m,V p,V d,V c,M B,float r){
 V h=d*.5f;r=min(r,.98f*min({h.x,h.y,h.z}));V g=h-gray(r);
 for(int i=0;i<3;i++){
  V a=i==0?X:i==1?Y:Z,b=i==0?Y:i==1?Z:X,t=cross(a,b);
  for(float k:{-1.f,1.f}){
   if(r<=.00001f){
    grid(m,1,1,[&](float u,float v){V q=(a*(2*u-1)+b*(2*v-1)+t*k)*h;return Vertex{p+B*q,c,q,B*t*k};});continue;
   }
   grid(m,3,3,[&](float u,float v){
    float x=u*2-1,y=v*2-1;
    V n=norm(t*k+(abs(x)>.8f?a*x:O)+(abs(y)>.8f?b*y:O));
    V q=g*(a*copysignf(1,x)+b*copysignf(1,y)+t*k)+n*r;
    return Vertex{p+B*q,c,q,B*n};
   });
  }
 }
}
void Stage::cyl(int m,V a,V b,float rad,V c,int sides,float end){
 if(end<0)end=rad;
 M R=orient(b-a);V z=R.z;
 grid(m,sides,1,[&](float u,float v){V d=R*xy(tau*u);V off=d*mix(rad,end,v);
   return Vertex{mix(a,b,v)+off,c,off+z*(v*len(b-a)),norm(d+z*((rad-end)/len(b-a)))};},true);
 for(int j=0;j<2;j++)grid(m,sides,1,[&](float u,float v){V off=R*xy(tau*u)*(v*(j?end:rad));
   return Vertex{(j?b:a)+off,c,off,z*(j?1.f:-1.f)};},true);
}
struct Local {
 Stage &d; V p=O;M b{};
 V at(V a)const{return p+b*a;}
 Local child(V a,M R={})const{return {d,at(a),b*R};}
 void box(V pos,V dim,V col,float r=0,int m=MATTE,M R={})const{d.box(m,at(pos),dim,col,b*R,r);}
 void bar(V a,V e,float radius,V col,int m=MATTE,int n=10,float end=-1)const{d.bar(m,at(a),at(e),radius,col,n,end);}
 void rod(V a,V e,float radius,V col,int m=MATTE,int n=18,float end=-1)const{d.cyl(m,at(a),at(e),radius,col,n,end);}
 void ell(V v,V r,V col,int m=MATTE,M R={},int n=20)const{d.ell(m,at(v),r,col,b*R,n);}
 void ring(V v,float r,float a,V col,int m=MATTE,M R={},int n=28,int side=8)const{d.ring(m,at(v),b*R,r,a,col,n,side);}
 void beam(V a,V e,float w,float h,V col,float r=0,int m=MATTE,V guide=Y)const{box((a+e)*.5f,{w,h,len(e-a)},col,r,m,orient(e-a,guide));}
 void path(vector<V> line,float rad,V col,int m=MATTE,int n=8,int count=0)const{
  d.tube(m,count?count:max(4,int(line.size())*4),n,[&](float u){return at(through(line,u));},col,rad);
 }
 void arc(V p,V x,V y,float a,float f,float r,V col,int m=MATTE,int n=26)const{
  d.tube(m,n,8,[&](float u){float t=mix(a,f,u);return at(p+x*cosf(t)+y*sinf(t));},col,r);
 }
 // Revolve a drawn cross-section around the local vertical axis.
 void spin(vector<V> line,V col,int m=MATTE,int sides=48,int stack=0)const{
  d.grid(m,sides,stack?stack:(int(line.size())-1)*3,[&](float u,float v){
    V h=through(line,v);V q=xz(tau*u)*h.x+Y*h.y;
    return Vertex{at(q),col,{u,h.y,h.x}};},true);
 }
};
V Stage::base(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==LAMP||m==FOG)return col;
 if(dot(n,eye)<0)n=-n;
 float occ=ao(x,y,n,z),ndl=dot(lamp,n),nv=dot(n,eye);
 float a=ndl>-.16f?shade(p,n):0.f;
 float k=sat((ndl+.16f)/1.16f),f=pow4(1-nv);
 V soft=mix(ground,sky,.51f+.48f*n.y)*(ambient/175.f)+gray(fill*(.35f+sat(nv)*.65f));
 V h=norm(eye+lamp),ref=reflect(-eye,n);
 float sp=pow16(sat(dot(h,n))),spec=.016f,gloss=.0f,rim=.12f;
 V extra{};
 if(m==GLAZE||m==EYE||m==TILE||m==METALDARK){
   spec=m==GLAZE?.33f:.2f;gloss=.95f;rim=.4f;
   float edgeLight=pulse(-.79f,-.71f,-.57f,-.49f,ref.x)*s(.0f,.3f,ref.y);
   extra=V{.92f,.97f,1}*((edgeLight*42.f+16*sat(ref.y)+f*37)*occ);
 }
 if(m==METAL||m==STEEL||m==GOLD){
  float stripe=pulse(.01f,.08f,.41f,.51f,ref.y)*s(-.2f,.1f,ref.z)+.5f*pulse(-.41f,-.33f,-.275f,-.24f,ref.y);
  float shine=.32f+sat(ref.y)*.59f+stripe*.38f+.36f*pow4(1-nv);
  col=col*shine;
  extra=col*((stripe*.79f+s(.76f,.88f,ref.y)*.5f)*occ);spec=.72f;gloss=.91f;rim=.55f;
 }
 if(m==CLOTH||m==WOOD)col=col*(1+.055f*noise(uv*107));
 if(m==HIDE){spec=.08f;gloss=.62f;}
 float wrap=sq(sat(dot(n,V{.81f,.36f,-.52f})));
 V li=soft*(occ*occ)+key*(k*a*(.68f+.32f*occ))+edge*(wrap*occ);
 float highlight=mix(sp,pow8(sp),gloss);
 V luster=V{1,.968f,.9f}*(255*spec*highlight*a*occ)+edge*(rim*f*occ*175);
 V res=col*sqrt3(li)+luster+extra;
 return mix(res,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
}
