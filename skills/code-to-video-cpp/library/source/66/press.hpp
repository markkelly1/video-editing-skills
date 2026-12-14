#pragma once
// Raster, camera, depth of field, grain and core geometry adapted from Night Shift Style Auditions 04 (studio.hpp and light.hpp).
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
constexpr float pi=3.14159265358979323846f, tau=2*pi;
float sat(float x){return min(1.f,max(0.f,x));}
float sq(float x){return x*x;}
float smooth(float x){x=sat(x);return x*x*(3-2*x);}
float s(float a,float b,float x){return smooth((x-a)/(b-a));}
float pulse(float a,float b,float c,float d,float x){return s(a,b,x)*s(d,c,x);}
float frac(float x){return x-floorf(x);}
float spow(float x,float p){return copysignf(powf(abs(x),p),x);}
float bell(float x){return expf(-x*x);}
float pow4(float x){return sq(sq(x));}
float pow8(float x){return sq(pow4(x));}
float pow16(float x){return sq(pow8(x));}
template<class T> T mix(T a,T b,float x){return a+(b-a)*x;}
struct V{
 float x=0,y=0,z=0;
 V operator-()const{return {-x,-y,-z};}
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return{x*b,y*b,z*b};}
 V operator/(float b)const{return *this*(1/b);}
 V&operator+=(V b){return *this=*this+b;}
};
V operator*(float k,V v){return v*k;}
V gray(float a){return {a,a,a};}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
V rgb(uint32_t c){return {float((c>>16)&255),float((c>>8)&255),float(c&255)};}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return{a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-b.x*a.y};}
float len2(V a){return dot(a,a);}
float len(V a){return sqrtf(len2(a));}
V norm(V a){return a/sqrtf(max(1e-19f,len2(a)));}
V reflect(V a,V b){return a-b*(2*dot(a,b));}
V abs3(V a){return {abs(a.x),abs(a.y),abs(a.z)};}
V sqrt3(V a){return {sqrtf(max(0.f,a.x)),sqrtf(max(0.f,a.y)),sqrtf(max(0.f,a.z))};}
V bez(V a,V b,V c,float t){return a*sq(1-t)+b*(2*t*(1-t))+c*sq(t);}
V bez(V a,V b,V c,V d,float t){return mix(bez(a,b,c,t),bez(b,c,d,t),t);}
struct M{
 V x=X,y=Y,z=Z;
 V operator*(V p) const{return x*p.x+y*p.y+z*p.z;}
 M operator*(M b)const{return{*this*b.x,*this*b.y,*this*b.z};}
 V inv(V p)const{return{dot(p,x),dot(p,y),dot(p,z)};}
};
M rx(float a){float c=cosf(a),s=sinf(a);return{X,{0,c,s},{0,-s,c}};}
M ry(float a){float c=cosf(a),s=sinf(a);return{{c,0,-s},Y,{s,0,c}};}
M rz(float a){float c=cosf(a),s=sinf(a);return{{c,s,0},{-s,c,0},Z};}
M orient(V z,V hint=Y){z=norm(z);if(abs(dot(hint,z))>.996f)hint=abs(z.y)>.9f?X:Y;V x=norm(cross(hint,z));return{x,cross(z,x),z};}
uint32_t hash32(uint32_t x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);}
float rnd(uint32_t x){return float(hash32(x)>>8)*(1.f/16777216);}
float bipolar(uint32_t x){return 2*rnd(x)-1;}
const uint32_t HX=0x25673u,HY=0x77395u,HZ=0x4159f71u;
float noise(V v){
 int a=floorf(v.x),b=floorf(v.y),c=floorf(v.z);
 uint32_t k=a*HX+b*HY+c*HZ;
 float x=smooth(v.x-a),y=smooth(v.y-b),z=smooth(v.z-c);
 auto layer=[&](uint32_t n){return mix(mix(bipolar(n),bipolar(n+HX),x),mix(bipolar(n+HY),bipolar(n+HX+HY),x),y);};
 return mix(layer(k),layer(k+HZ),z);
}
float noise2(float u,float v){
 int a=floorf(u),b=floorf(v);
 uint32_t k=a*HX+b*HY;
 float x=smooth(u-a),y=smooth(v-b);
 return mix(mix(bipolar(k),bipolar(k+HX),x),mix(bipolar(k+HY),bipolar(k+HX+HY),x),y);
}
struct Vertex {V p,col,uv,n{};};
struct Face {int a,b,c,m;};
struct Camera{
 V eye;M axes;float focal;
 V project(V p)const{return axes.inv(eye-p)*V{-1,-1,1};}
};
struct Sample{float w=0,u=0,v=0;int i=-1;};
struct Depth{float z=1000,coc=0;V light;};
enum Mat { MATTE=0, GLAZE, EYE, BRIGHT, CLAY, SEED, LEAF, WATER, CLOTH, METAL, STEEL, WOOD,THREAD,DOUGH,CRUMB,FLOUR,SILK,LAMP,LACQUER,FOG,METALDARK,GOLD,WALL,INK,VELVET,HAIR,HIDE,IRIS,TILE,CAPE,RUBBER };
const bool control=getenv("STUDY_CONTROL")&&atoi(getenv("STUDY_CONTROL"))==1;
struct Stage{
 int w,h,rw,rh,ss,sz;
 float frame;char id;
 Camera cam;
 V lamp,center,sky=rgb(0x84a3bc),ground=rgb(0x99614e),key={.9f,.83f,.67f},edge={.48f,.34f,.23f};
 M light;
 float shadowScale, softness=.093f,focus,aperture,keep=.4f,ambient=.28f,fill=.17f;
 float fogStart=1.5f,fogEnd=16.f,fogAmount=.48f,grain=2.5f,vignette=.35f,aoStrength=1,exposure=1,bloom=.07f;
 V fogColour=rgb(0xbcc3ab),zenith=rgb(0x4c716e),horizon=rgb(0xe7ca79);
 vector<Vertex> verts;
 vector<Face> faces;
 vector<Sample> samples;
 vector<float> shadow;
 vector<Depth> depths;
 vector<V> image,work;
 Stage(char variant,int x,int y):w(x),h(y),id(variant){
   ss=2;rw=w*ss;rh=h*ss;sz=max(960,min(2048,w*2));
   samples.resize(rw*rh);shadow.resize(sz*sz);depths.resize(w*h);image.resize(w*h);work.resize(w*h);
   verts.reserve(190000);faces.reserve(320000);
 }
 void view(V eye,V target,float worldWidth,V hero,float ap=26,float roll=0){
  cam={eye,orient(eye-target)*rz(roll),len(eye-target)*rw/worldWidth};
  focus=cam.project(hero).z;aperture=ap*w/1024;
 }
 void sun(V direction,V at,float span){light=orient(direction);lamp=light.z;center=at;shadowScale=sz/span;}
 template<class F> void grid(int mat,int nu,int nv,F gen,bool wu=false,bool wv=false,float facet=0){
   int base=(int)verts.size(),row=nu+1;
   for(int j=0;j<=nv;j++) for(int i=0;i<=nu;i++)verts.push_back(gen(float(i)/nu,float(j)/nv));
   for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
     int a=base+j*row+i;
     V dx=verts[i==nu?wu?a-nu+1:a:a+1].p-verts[i==0?wu?a+nu-1:a:a-1].p;
     V dy=verts[j==nv?wv?a-(nv-1)*row:a:a+row].p-verts[j==0?wv?a+(nv-1)*row:a:a-row].p;
     if(len2(cross(dx,dy))<1e-19f){
       int t=a+(j==0?row:-row);
       dx=verts[i==nu?wu?t-nu+1:t:t+1].p-verts[i==0?wu?t+nu-1:t:t-1].p;
     }
     V n=norm(cross(dx,dy));
     if(len2(verts[a].n)<1e-8f)verts[a].n=n;
     if(i!=nu&&j!=nv){
       faces.push_back({a,a+1,a+row,mat});faces.push_back({a+1,a+row+1,a+row,mat});
     }
   }
   if(facet>0)for(int k=int(faces.size())-nu*nv*2;k<int(faces.size());k++){
     auto&f=faces[k];Vertex a=verts[f.a],b=verts[f.b],c=verts[f.c];
     V n=norm(cross(b.p-a.p,c.p-a.p));
     a.n=mix(a.n,n,facet);b.n=mix(b.n,n,facet);c.n=mix(c.n,n,facet);
     f.a=(int)verts.size();f.b=f.a+1;f.c=f.a+2;
     verts.push_back(a);verts.push_back(b);verts.push_back(c);
   }
 }
 template<class F>void globe(int mat,int nu,int nv,F gen,float facet=0){
   grid(mat,nu,nv,[&](float u,float v){float a=tau*u,b=(v-.5f)*pi,r=max(.00007f,cosf(b));V q{r*sinf(a),sinf(b),r*cosf(a)};return gen(q,u,v);},true,false,facet);
 }
 void ell(int mat,V p,V size,V colour,M R={},int slices=18,float rough=0){
  if(rough>0){
   globe(mat,slices,max(6,slices/2),[&](V q,float u,float v){V local=q*size;float m=noise(local*5+q*.69f);
      return Vertex{p+R*(local*(1+rough*m)),colour*(1+.04f*m),local};});return;
  }
  V inv{1/size.x,1/size.y,1/size.z};
  globe(mat,slices,max(5,slices/2),[&](V q,float u,float v){V local=q*size;return Vertex{p+R*local,colour,local,R*norm(q*inv)};});
 }
 template<class F>void loft(int mat,int segments,int sides,F line,V hint=Z,float facet=0){
   vector<M> axis(segments+1); vector<Vertex> nodes(segments+1);
   float arc=0;V n=hint;vector<float>length;
   for(int i=0;i<=segments;i++){nodes[i]=line(float(i)/segments);if(i)arc+=len(nodes[i].p-nodes[i-1].p);length.push_back(arc);}
   for(int i=0;i<=segments;i++){
     V T=norm(nodes[min(i+1,segments)].p-nodes[max(0,i-1)].p);
     if(abs(dot(T,n))>.98f)n=abs(T.y)>.8f?X:Y;
     axis[i]=orient(T,n);n=axis[i].y;
   }
   grid(mat,sides,segments,[&](float u,float v){
     int i=int(v*segments+.5f);float a=tau*u;
     auto b=nodes[i];V local{b.uv.x*cosf(a),b.uv.y*sinf(a),0};
     return Vertex{b.p+axis[i]*local,b.col,local+Z*length[i]};
   },true,false,facet);
 }
 template<class F>void tube(int mat,int segments,int sides,F line,V colour,float rad,float end=-1,V hint=Z){
   if(end<0)end=rad;
   loft(mat,segments,sides,[&](float u){return Vertex{line(u),colour,gray(mix(rad,end,u))};},hint);
 }
 void bar(int mat,V a,V b,float rad,V colour,int sides=8,float end=-1){
  tube(mat,1,sides,[&](float u){return mix(a,b,u);},colour,rad,end);
 }
 void ring(int mat,V center,M R,float radius,float width,V col,int nu=40,int nv=8){
  grid(mat,nu,nv,[&](float u,float v){V e{cosf(u*tau),sinf(u*tau),0};
   V p=e*(radius+width*cosf(v*tau))+Z*(width*sinf(v*tau));return Vertex{center+R*p,col,p};},true,true);
 }
 V shadowProj(V p)const{V u=light.inv(p-center);return {u.x*shadowScale+.5f*sz,u.y*shadowScale+.5f*sz,u.z};}
 template<bool sh>void raster(){
   vector<V> proj;proj.reserve(verts.size());
   for(const auto& a:verts){
    if constexpr(sh)proj.push_back(shadowProj(a.p));
    else{ V t=cam.project(a.p);float iz=1/max(.02f,t.z);
      proj.push_back({.5f*(rw-1)+cam.focal*t.x*iz,.5f*(rh-1)-cam.focal*t.y*iz,t.z>.05f?iz:-1});
    }
   }
   const int ww=sh?sz:rw,hh=sh?sz:rh;
   if constexpr(sh)fill_n(shadow.data(),ww*hh,-1000.f);else fill_n(samples.data(),ww*hh,Sample{});
   for(int pass=0;pass<(sh||clearcoat<0?1:2);pass++){
   if(pass==1)under=samples;
   for(int k=0;k<(int)faces.size();k++){
     auto f=faces[k];if constexpr(!sh)if((f.m==clearcoat)!=(pass==1))continue;V a=proj[f.a],b=proj[f.b],c=proj[f.c];
     if constexpr(!sh){if(a.z<0||b.z<0||c.z<0) continue;}
     if constexpr(sh){if(f.m==clearcoat||f.m==FOG||f.m==BRIGHT||f.m==LAMP)continue;}
     int l=max(0,int(ceilf(min(a.x,min(b.x,c.x))))),r=min(ww-1,int(floorf(max(a.x,max(b.x,c.x)))));
     int t=max(0,int(ceilf(min(a.y,min(b.y,c.y))))),d=min(hh-1,int(floorf(max(a.y,max(b.y,c.y)))));
     if(l>r||t>d)continue;
     V g=b-a,j=c-a;float det=g.x*j.y-g.y*j.x;
     if(abs(det)<1e-12f)continue;
     float inv=1/det,mx=j.y*inv,my=-j.x*inv,nx=-g.y*inv,ny=g.x*inv;
     bool scan=(r-l>16&&d-t>3);
     for(int y=t;y<=d;y++){
       int left=l,right=r;
       if(scan){
         float u=r+1,v=l-1;
         auto side=[&](V p,V q){if((y>=p.y&&y<=q.y)||(y>=q.y&&y<=p.y)){
         if(p.y==q.y){u=min({u,p.x,q.x});v=max({v,p.x,q.x});return;}
         float x=p.x+(y-p.y)*(q.x-p.x)/(q.y-p.y);u=min(u,x);v=max(v,x);}};
         side(a,b);side(b,c);side(c,a);left=max(l,int(floorf(u)));right=min(r,int(ceilf(v)));
       }
       float gy=(y-a.y)*my,jy=(y-a.y)*ny;
       for(int x=left;x<=right;x++){
         float u=(x-a.x)*mx+gy,v=(x-a.x)*nx+jy;
         if(u<-.00003f||v<-.00003f||u+v>1.00003f)continue;
         float z=a.z+u*g.z+v*j.z;
         int i=y*ww+x;
         if constexpr(sh){shadow[i]=max(z,shadow[i]);}
         else if(z>samples[i].w){samples[i]={z,u*b.z/z,v*c.z/z,k};}
       }
     }
   }
 }
 }
 static constexpr array<V,16> taps={{
   {.124f,.04f,0},{-.24f,-.18f,0},{.026f,.39f,0},{.334f,-.325f,0},{-.53f,.128f,0},
   {.49f,.294f,0},{-.157f,-.619f,0},{-.338f,.59f,0},{.691f,-.24f,0},{-.722f,-.353f,0},
   {.36f,.74f,0},{.23f,-.806f,0},{-.755f,.473f,0},{.92f,.14f,0},{-.56f,-.79f,0},{-.108f,.981f,0}
 }};
 float shade(V p,V N)const{
  V q=shadowProj(p+N*(1.47f/shadowScale));int x=int(q.x+.5f),y=int(q.y+.5f);
  if(min({x,y,sz-x,sz-y})<30)return 1;
  float z=q.z+.75f/shadowScale;
  int i=y*sz+x;
  float nearest=shadow[i]-z;
  int r0=4,dy=r0*sz;
  float blocker=max({nearest,shadow[i+dy]-z,shadow[i-dy]-z,shadow[i+r0]-z,shadow[i-r0]-z});
  if(blocker<0)return 1;
  float wid=min(24.f,1.15f+softness*shadowScale*blocker);
  float sum=0,bias=z+.19f*wid/shadowScale;
  for(auto v:taps){
    float a=q.x+wid*v.x,b=q.y+wid*v.y;int j=int(a)+int(b)*sz;
    auto visible=[&](int k){return float(shadow[k]<=bias);};
    sum+=mix(mix(visible(j),visible(j+1),frac(a)),mix(visible(j+sz),visible(j+sz+1),frac(a)),frac(b));
  }
  return sum*.0625f;
 }
 float ao(int x,int y,V n,float z)const{
  float invF=z/cam.focal,world=min(.32f,24.f*invF*ss*max(1.f,w/640.f));
  float radius=world/invF;
  int i=y*rw+x;
  V a=cam.axes.inv(n);a.y=-a.y;a.z+=a.x*(.5f*rw-x)/cam.focal+a.y*(.5f*rh-y)/cam.focal;
  float sum=0;
  for(auto t:taps){
   float k=max(1.9f,radius*len2(t));
   int dx=roundf(t.x*k),dy=roundf(t.y*k);
   if(unsigned(x+dx)>=unsigned(rw)||unsigned(y+dy)>=unsigned(rh))continue;
   float iz=samples[i+dy*rw+dx].w;
   if(iz<=0)continue;
   V v{dx*invF,dy*invF,z-1/iz};
   float l=len2(v),c=dot(a,v);
   if(c<=0||l<1e-10f)continue;
   sum+=max(0.f,c/sqrtf(l)-.055f)*sat(1-l/(world*world*2));
  }
  return max(.23f,1-aoStrength*(sum*.118f));
 }
 void resolveUnder(int m);
 V material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z);
 void box(int,V,V,V,M={},float=0);
 void cyl(int,V,V,float,V,int=24,float=-1);
 vector<Sample> under;
 int clearcoat=-1;
 V base(int,V,V,V,V,V,int,int,float);
 V background(float x,float y);
 void resolve();
 void print();
 void run(int fi);
};

void Stage::resolve(){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int base=(y*rw+x)*2;
   Sample arr[4]={samples[base],samples[base+1],samples[base+rw],samples[base+rw+1]};
   V sum{};float closest=1000;
   for(int k=0;k<4;k++){
    const Sample& a=arr[k];if(a.i==-2)continue;
    int f=a.i;
    float u=a.u,v=a.v;int n=1;
    for(int j=k+1;j<4;j++)if(arr[j].i==f){n++;u+=arr[j].u;v+=arr[j].v;arr[j].i=-2;}
    int px=2*x+(k&1),py=2*y+(k>>1);
    if(f<0){sum+=background(px,py)*float(n);continue;}
    u/=n;v/=n;
    auto face=faces[f];const Vertex&A=verts[face.a],&B=verts[face.b],&C=verts[face.c];
    auto interp=[&](V aa,V bb,V cc){return aa*(1-u-v)+bb*u+cc*v;};
    V p=interp(A.p,B.p,C.p),N=norm(interp(A.n,B.n,C.n)),uv=interp(A.uv,B.uv,C.uv),col=interp(A.col,B.col,C.col);
    float z=1/a.w;closest=min(closest,z);
    sum+=material(face.m,p,N,norm(cam.eye-p),col,uv,px,py,z)*n;
   }
   float defocus=max(0.f,abs(closest-focus)-keep);
   float blur=min(w*(29.f/1024.f),defocus/closest*aperture);
   depths[y*w+x]={closest,blur,sum*.25f};
 }
 // Gather far field light with a pupil disc. Keep foreground silhouettes clean.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   auto a=depths[i];float rad=a.coc;
   V c=a.light;
   if(rad>.56f){
     float wt=1;
     V b=c*c;
     for(int j=0;j<(rad<4?16:32);j++){
       V t=taps[j&15];if(j>=16)t={-.843f*t.y+.537f*t.x,.843f*t.x+.537f*t.y,0};
       int dx=roundf(t.x*rad),dy=roundf(t.y*rad);
       const auto& src=depths[clamp(y+dy,0,h-1)*w+clamp(x+dx,0,w-1)];
       if(src.z<a.z-1&&src.coc<rad*.65f)continue;
       float mass=1+max(0.f,src.light.y-210.f)*.005f;
       b+=src.light*src.light*mass;wt+=mass;
     }
     c=mix(c,sqrt3(b/wt),s(.56f,1.63f,rad));
   }
   image[i]=c;
 }
 // Two separable light-diffusion passes for the background only.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float r=depths[i].coc;
   V c=image[i];
   if(r>2){
     float wt=1;
     for(int j=-5;j<=5;j++)if(j!=0){
       int k=y*w+clamp(x+int(roundf(j*r*.092f)),0,w-1);
       if(depths[k].coc>r*.5f){float q=1-.027f*j*j;c+=image[k]*q;wt+=q;}
     }
     c=c/wt;
   }
   work[i]=c;
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float r=depths[i].coc;
   V c=work[i];
   if(r>2){
     float wt=1;
     for(int j=-5;j<=5;j++)if(j!=0){
       int k=clamp(y+int(roundf(j*r*.092f)),0,h-1)*w+x;
       if(depths[k].coc>r*.5f){float q=1-.027f*j*j;c+=work[k]*q;wt+=q;}
     }
     c=c/wt;
   }
   image[i]=c;
 }
}
void Stage::print(){
 vector<unsigned char> row(3*w);
 for(int y=0;y<h;y++){
   for(int x=0;x<w;x++){
     int i=y*w+x;V c=image[i];
     if(bloom>0){
       V a{};
       for(auto d:taps){
         V e=image[clamp(y+int(d.y*h*.025f),0,h-1)*w+clamp(x+int(d.x*h*.025f),0,w-1)];
         a+=e*s(158,265,e.y);
       }
       c+=a*(bloom/16.f);
     }
     float vign=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
     c=c*(exposure*(1-vignette*vign));
     float noise=bipolar(i+uint32_t(frame)*HZ)*grain;
     auto convert=[&](float v){
       if(v>220)v=220+35*(1-expf(-(v-220)/35));
       return (unsigned char)clamp(v+noise+.5f,0.f,255.f);
     };
     row[x*3]=convert(c.x);row[x*3+1]=convert(c.y);row[x*3+2]=convert(c.z);
   }
   fwrite(row.data(),1,3*w,stdout);
 }
}
