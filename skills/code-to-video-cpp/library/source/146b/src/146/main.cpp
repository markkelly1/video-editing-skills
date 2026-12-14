#include "key.hpp"
#include "midway.hpp"
// Integrate an elliptical aperture in linear light, including an outer
// annulus that takes slightly more power as the lens goes out of focus.
struct RGBA{
 V c; float a=0;
 RGBA operator+(RGBA r)const{return {c+r.c,a+r.a};}
 RGBA operator-(RGBA r)const{return {c-r.c,a-r.a};}
 RGBA operator*(float s)const{return {c*s,a*s};}
};
struct Lens{
 int w,h;
 Frame key,wheel;
 vector<RGBA> accum,prefix;
 Lens(int w,int h):w(w),h(h),key(2*w,2*h),wheel(2*w,2*h),accum(w*h),prefix((w+1)*h){}
 void ellipse(float rx,float gain){
  float ry=rx*1.94f,total=0;
  struct Slice{int y,r;float a,b;};
  vector<Slice> slices;
  int q=int(ceilf(ry+.5f));
  for(int y=-q;y<=q;y++){
   float first=max(-ry,y-.5f),last=min(ry,y+.5f),height=last-first;
   if(height<=0)continue;
   float r=rx*sqrtf(max(0.f,1-sq((first+last)*.5f/ry)))+.5f;
   int rad=floorf(r);float frac=r-rad;
   if(!rad){frac=max(0.f,r-.5f);height*=2;rad=0;}
   total+=height*(rad?2*rad+2*frac-1:frac);
   slices.push_back({y,rad,rad?height*(1-frac):0,height*frac});
  }
  for(auto s:slices){
   int r=s.r;
   float a=gain*s.a/total,b=gain*s.b/total;
   for(int y=0;y<h;y++){
    RGBA *in=prefix.data()+(w+1)*clamp(y+s.y,0,h-1),*out=accum.data()+y*w;
    for(int x=0;x<w;x++){
     int hi=min(w,x+r),lo=max(0,x-r+1);
     RGBA t=(in[min(x+r+1,w)]-in[max(x-r,0)])*b;
     if(r)t=t+(in[hi]-in[lo])*a;
     out[x]=out[x]+t;
    }
   }
  }
 }
 void stop(Frame &b,float r,Buffer &out){
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   RGBA &p=accum[i+j*w];p={};
   for(int k:{0,1})for(int l:{0,1}){
    int q=(2*j+k)*b.w+2*i+l;
    p.c+=b.c[q]*.25f;
    p.a+=b.depth[q]<1e5f?.25f:0;
   }
   int a=j*(w+1)+i;
   prefix[a+1]=prefix[a]+p;
  }
  if(r>.501f){
   fill(accum.begin(),accum.end(),RGBA{});
   float ring=.263f*S(3,13,r);
   ellipse(r,1+ring);
   if(ring>0)ellipse(r*.881f,-ring);
  }
  for(int k=0;k<w*h;k++)out.c[k]=hi(accum[k].c,V(0))+out.c[k]*(1-sat(accum[k].a));
 }
 void shoot(int frame){
  float t=frame/24.f,pan=S(.28f,5.99f,t),rack=S(1.806f,3.813f,t);
  V eye={-.044f+.122f*pan,.0041f*sinf(1.13f*t),-.039f+.039f*pan};
  V goal={.47f+.23f*pan,-.173f+.12f*pan,27.f};
  float lens=1.048f+.031f*(1-rack);
  camera(wheel,eye,goal,lens);
  camera(key,eye,goal,lens);
  Key{key,t}.cast();
  Pier pier{wheel,t};pier.ride();
  Buffer out(w,h);
  float z1=key.project({-.21f,.11f,1.03f}).z,z2=wheel.project(pier.origin).z;
  float focus=mix(1/z1,1/z2,rack),coc=w*lens*.0284f;
  stop(wheel,coc*abs(focus-1/z2),out);
  stop(key,coc*abs(focus-1/z1),out);
  out.glow(.081f,w/29,.65f,V(.83f,1.01f,1.27f));
  out.glow(.122f,w/113,.98f);
  V p=wheel.project(pier.glint)*.5f;
  for(int y=0;y<h;y++){
   float dy=(y-p.y)/w;
   float k=.391f*bump(dy*690)+.046f*bump(dy*143)+.097f*bump((dy-.004f)*841);
   for(int x=0;x<w;x++){
    float dx=(x-p.x)/w;
    out(x,y)+=V(.159f,.493f,1.631f)*k*(.38f+.62f*rack)*(bump(dx*3.1f)+.18f*bump(dx*1.06f));
   }
  }
  print(out,frame,1.013f,1.153f,.013f);
 }
};
int main(int argc,char **argv){
 if(argc!=6)return 2;
 Lens lens(atoi(argv[2]),atoi(argv[3]));
 int first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;i++)lens.shoot(first+i);
 return 0;
}
