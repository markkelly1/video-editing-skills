#pragma once
#include "stage.hpp"
constexpr V K(1,1,1);
inline V sqrt3(V c){return {sqrt(pos(c.x)),sqrt(pos(c.y)),sqrt(pos(c.z))};}
inline V albedo(V c){return c*c*(1.f/(255*255));}
inline float cube(float t){return t*t*t;}
inline float high(float x){return sq(sq(x));}
inline float p8(float x){return sq(high(x));}
inline float p16(float x){return sq(p8(x));}
inline float p32(float x){return sq(p16(x));}
inline float p64(float x){return sq(p32(x));}
inline V reflect(V v,V n){return 2*dot(v,n)*n-v;}
inline float fnoise(float x,float y){
 int a=floorf(x),b=floorf(y);
 x=smooth(x-a);y=smooth(y-b);
 return mix(mix(randpm(a,b),randpm(a+1,b),x),mix(randpm(a,b+1),randpm(a+1,b+1),x),y);
}
inline float fbm(float x,float y){return fnoise(x,y)+.54f*fnoise(1.7f*x-y,1.7f*y+x)+.27f*fnoise(2*x+3.6f*y,2*y-3.6f*x);}
inline float speck(V p){return fnoise(p.x+p.z*.577f,p.y+p.z*.354f);}
inline V euler(V p,float a,float b,float c){return yaw(pitch(roll(p,c),b),a);}
inline Frame basis(V p,V z,V up=Y){z=unit(z);V x=unit(cross(up,z));return {p,x,cross(z,x),z};}
inline Frame scales(Frame f,V r){return {f.p,f.x*r.x,f.y*r.y,f.z*r.z};}
inline V sample(const vector<V>&c,int w,int h,float x,float y){
 x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);int j=int(y)*w+int(x);x=frac(x);y=frac(y);return mix(mix(c[j],c[j+1],x),mix(c[j+w],c[j+w+1],x),y);
}
struct Lens : Stage{
 int f;
 V key=V(1,.73f,.53f)*2.5f,sky={.2f,.23f,.31f},bounce={.1f,.054f,.035f},rim={.07f,.1f,.2f},rimDir=unit(V(-.7f,.55f,-1));
 float wetFocus=0,wetStart=1,wetFstop=0;
 float focus=500,aperture=110,keep=8,maxdisc=26,exposure=1,grain=1.25f,bloom=.055f,falloff=.32f,contrast=1,ao=.56f,bias=.68f,penumbra=4.f;
 vector<V> pupil;
 Lens(int w,int h,int ss,int f,char look):Stage(w,h,ss,f/143.f,look),f(f){
  for(int k=0;k<80;++k){float a=2.39996323f*k;pupil.push_back(V(cs(a),sn(a))*sqrt((k+.42f)/80));}
 }
 void camera(V eye,V aim,float mm,V up=Y){cam=View(W,H,eye,aim,mm/36,up);focus=len(eye-aim);}
 // Penumbra follows the separation between receiver and blocker. The nearest
 // sample uses a narrow depth ramp so resting surfaces stay attached.
 float visible(V p,V n,float ndl,float softness=1)const{
  if(!LS)return 1;
  V a=light.screen(p+n*(bias*.38f));
  float x=a.x,y=a.y;
  if(x<1||y<1||x>=LS-1||y>=LS-1)return 1;
  int j=int(y)*LS+int(x);
  float d=sq(a.z)*bias;
  float dz=(shadow[j]-a.z)/d;
  float dist=penumbra*softness*(.32f+.68f*S(1,14,dz));
  float ramp=1.1f+1.4f*(1-sat(ndl));
  if(dz>20&&dist<3)return 0;
  float sum=0;
  constexpr float taps[12][2]={{.18f,-.07f},{-.19f,.31f},{.03f,-.49f},{.32f,.4f},{-.56f,-.18f},{.58f,-.37f},{-.22f,.71f},{-.36f,-.72f},{.78f,.31f},{-.86f,.31f},{.41f,-.82f},{.2f,.96f}};
  for(auto& q:taps){
    int k=clamp(int(y+dist*q[1]),0,LS-1)*LS+clamp(int(x+dist*q[0]),0,LS-1);
    sum+=sat(1.75f-(shadow[k]-a.z)/(d*ramp));
  }
  return sum/12;
 }
 float obscurance(V p,V n,int x,int y)const{
  if(!ao)return 1;
  float z=dot(cam.f.p-p,cam.f.z),ds=z/cam.lens;
  float A=0,nz=dot(cam.f.z,n),nx=dot(cam.f.x,n),ny=-dot(cam.f.y,n);
  for(int k=0;k<12;k++){
   V px=pupil[k]*((k<5?.024f:.071f)*W);int dx=roundf(px.x),dy=roundf(px.y);
   float dep=hits[clamp(y+dy,0,H-1)*W+clamp(x+dx,0,W-1)].depth;
   if(!dep)continue;
   float dz=(z-1/dep)/ds,dist=sq((float)dx)+sq((float)dy)+sq(dz)+.01f;
   A+=pos((dz*nz+dx*nx+dy*ny)/sqrt(dist)-.093f)/(1+dist/sq(.04f*W));
  }
  return max(.28f,1-A*(ao*.126f));
 }
 V shade(Surface a,int x,int y,float gloss=.08f,float wrap=.09f,float spec=.06f,float shine=1)const{
  V n=a.n,v=a.view,d=unit(light.f.p-a.p);
  float nv=sat(dot(n,v)),ndl=dot(n,d),occ=obscurance(a.p,n,x,y);
  float sh=visible(a.p,n,ndl),lit=sh*sat((ndl+wrap)/(1+wrap));
  float s=sat(dot(n,unit(v+d))),s16=p16(s),glint=mix(s16,sq(sq(s16)),gloss);
  V fill=mix(bounce,sky,sat(.5f+.5f*n.y))*sq(occ);
  V b=rim*sq(sat(dot(n,rimDir)))*occ;
  V specular=key*(sh*glint*spec*(1+1.55f*high(1-nv)))*shine;
  return albedo(a.c)*(fill+b+key*(lit*(.52f+.48f*occ)))+specular+b*(.04f+.5f*high(1-nv));
 }
 template<class Fn,class Bg>void shoot(Fn fn,Bg bg){
  if(LS)raster<true>();raster<false>();
  color.assign(w*h,{});z.assign(w*h,0);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int j=(y*ss)*W+x*ss,idx=y*w+x;
   Hit a[4]={hits[j]};if(ss==2){a[1]=hits[j+1];a[2]=hits[j+W];a[3]=hits[j+W+1];}
   V col;
   for(int k=0;k<ss*ss;k++){
    Hit q=a[k];if(q.t==-2)continue;
    float cnt=1;
    for(int i=k+1;i<ss*ss;i++)if(a[i].t==q.t){q.u+=a[i].u;q.v+=a[i].v;q.depth+=a[i].depth;a[i].t=-2;cnt++;}
    q.u/=cnt;q.v/=cnt;q.depth/=cnt;
    col+=(q.t>=0?fn(surface(q),x*ss+(k&1),y*ss+(k>>1)):bg(x,y))*cnt;
    z[idx]=max(z[idx],q.depth);
   }
   color[idx]=col*(1.f/(ss*ss));
  }
 }
 template<class Fn>void shoot(Fn fn){shoot(fn,[&](int,int){return albedo(def);});}
 // A separable foreground-safe gather and disc integration at reduced radius.
 void focusPull(){
  if(aperture<=0)return;
  vector<float> r(z.size());
  for(int i=0;i<w*h;++i){
   float blur=pos(abs(1-z[i]*focus)-keep*z[i]);
   if(wetFocus>0){
    float amt=S(wetStart,wetStart+.09f,float(i/w)/h);
    float wet=pos(abs(1-z[i]*wetFocus)-keep*z[i]);
    blur=mix(blur,wet*wetFstop,amt);
   }
   r[i]=min(maxdisc,aperture*blur)*w/1024;
  }
  vector<V> temp(color.size());
  auto filter=[&](int step,int width,int n,const vector<V>&in,vector<V>&out){
   for(int i=0;i<w*h;i++){
    float radius=r[i];V a=in[i];
    if(radius<1.85f){out[i]=a;continue;}
    float total=1;
    int j=step==1?i%width:i/step;
    for(int k=1;k<=n;++k){
     float weight=1-.7f*sq(float(k)/n);
     int d=roundf(radius*.64f*k/n);
     for(int m:{-1,1}){
      int v=i+step*(clamp(j+d*m,0,width-1)-j);
      if(z[v]>z[i]&&r[v]*1.7f<radius)continue;
      a+=in[v]*weight;total+=weight;
     }
    }
    out[i]=a/total;
   }
  };
  filter(1,w,5,color,temp);filter(w,h,5,temp,color);
  for(int i=0;i<w*h;i++){
   float rad=r[i];V c=color[i];
   if(rad>.39f){
    int y=i/w,x=i-y*w;float t=1;
    for(int k=0;k<16;k++){
      V p=pupil[k*5+2]*(rad*.8f);int j=clamp(y+int(roundf(p.y)),0,h-1)*w+clamp(x+int(roundf(p.x)),0,w-1);
      if(z[j]>z[i]&&r[j]*1.65f<rad)continue;
      c+=color[j];t++;
    }
    c=mix(color[i],c/t,S(.39f,1.4f,rad));
   }
   temp[i]=c;
  }
  color.swap(temp);
 }
 void print(){
  vector<V> glow;
  if(bloom>0){glow=color;for(V& c:glow)c=c*S(.07f,.9f,luma(c));glow=blur(glow,max(2,w/76));}
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    int i=y*w+x;V c=color[i];
    if(bloom>0)c+=glow[i]*bloom;
    c*=exposure*(1-falloff*(sq(float(x)/w-.5f)+sq(float(y)/h-.5f)));
    float grainVal=grain*(randpm(i,f,221)+randpm(i,81,f));
    auto conv=[&](float v){
     float a=sqrt(pos((v*(1.62f*v+.42f))/(v*(1.61f*v+.98f)+.25f)));
     return 255.f*((a-.41f)*contrast+.41f)+grainVal;
    };
    color[i]={conv(c.x),conv(c.y),conv(c.z)};
  }
 }
 template<class Rad>void arc(V a,V b,V c,V d,Rad r,V col,Material m,int count=16,int sides=7,V n=Z){
   tube(count,sides,m,col,[&](float v){return cubic(a,b,c,d,v);},r,n);
 }
 void block(V p,V d,V c,Material m,Frame ax={}){
  for(int i=0;i<3;i++)for(float k:{-1.f,1.f}){
    V a=(i==0?X:(i==1?Y:Z))*k,b=i==0?Y:i==1?Z:X,z=cross(a,b);
    grid(1,1,m,[&](float u,float v){V q=d*(a+b*(2*u-1)+z*(2*v-1));return Point(p+ax.dir(q),c,dot(q,b),dot(q,z));});
  }
 }
};
