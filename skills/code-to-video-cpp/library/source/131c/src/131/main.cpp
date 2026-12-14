// A high polish word cast in one alloy. World coordinates are in ems, Y up.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
using std::min; using std::max; using std::vector;
constexpr float pi=3.14159265359f;
float sq(float a){return a*a;}
float sat(float a){return std::clamp(a,0.f,1.f);}
float smooth(float a,float b,float x){float u=sat((x-a)/(b-a));return u*u*(3-2*u);}
float bell(float t,float c,float w){return expf(-sq((t-c)/w));}
float mix(float a,float b,float t){return a+(b-a)*t;}
struct V{
 float x,y,z;
 V operator+(V p)const{return{x+p.x,y+p.y,z+p.z};}
 V operator-(V p)const{return{x-p.x,y-p.y,z-p.z};}
 V operator*(float a)const{return{x*a,y*a,z*a};}
 V operator*(V a)const{return{x*a.x,y*a.y,z*a.z};}
};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){return a*(1.f/len(a));}
V mix(V a,V b,float t){return a+(b-a)*t;}
V refl(V a,V n){return a-n*(2*dot(a,n));}
V cube(V c){return c*c*c;}
struct Turn {
 float s,c;
 Turn(float a=0):s(sinf(a)),c(cosf(a)){}
 V z(V v)const{return {v.x*c-v.y*s,v.x*s+v.y*c,v.z};}
 V y(V v)const{return {v.x*c-v.z*s,v.y,v.x*s+v.z*c};}
 V x(V v)const{return {v.x,v.y*c-v.z*s,v.y*s+v.z*c};}
};
struct Stroke{
 V a,d;
 float ilen,r0,dr;
 Stroke(V a,V b,float r,float s):a(a),d(b-a),ilen(1.f/max(dot(d,d),1e-7f)),r0(r),dr(s-r){}
 float dist(V v)const {
  V h=v-a;
  float u=sat(dot(h,d)*ilen);
  V p=h-d*u;
  return len(p)-mix(r0,r0+dr,u);
 }
};
float weld(float a,float b,float fillet){
 float h=max(fillet-fabsf(a-b),0.f);
 return min(a,b)-h*h*(.25f/fillet);
}
struct Alloy {
 Stroke f[3]{{{},{},0,0},{{},{},0,0},{{},{},0,0}}, i{{},{},0,0}, z[6]{{{},{},0,0},{{},{},0,0},{{},{},0,0},{{},{},0,0},{{},{},0,0},{{},{},0,0}};
 V icentre{},squash{},anchor{};
 float irad,ftop,fswell,stretch,t,scale,tilt,pitch,spin,viewWidth,fy,fusion;
 Turn rZ,rX,rY,env;
 V ray;
 // Ascender, joint, independent tittle and two bowed lower case z's.
 Alloy(float frame):t(frame){
  float pull=smooth(9,46,t),lift=smooth(32,59,t),fall=smooth(55,78,t);
  fusion=.239f*(1-smooth(39,55,t))+.009f;
  fswell=.037f*bell(t,30,21)-.017f*bell(t,49,8);
  ftop=1.627f+.065f*pull-.1f*smooth(43,58,t)+.035f*bell(t,60,9);
  float crush=bell(t,78,4.2f)+.38f*bell(t,95,4.f)+.08f*bell(t,107,3.8f);
  float giveback=bell(t,86,4.5f)+.38f*bell(t,100,4.f);
  float rebound=.135f*giveback-.097f*crush;
  irad=.253f+.017f*pull+.018f*bell(t,78,13);
  anchor={.792f,ftop+.37f,.025f};
  icentre={.792f+.622f*smooth(19,75,t)+.058f*bell(t,63,11),2.077f+.419f*pull+.188f*lift-.698f*fall+rebound,.08f+.202f*bell(t,54,22)};
  stretch=.33f*bell(t,42,10)+.13f*bell(t,70,6)-.29f*crush+.105f*giveback;
  squash={1.f+stretch*.5f,1.f/(1+stretch),1.f+stretch*.5f};
  f[0]={{.397f,.269f,0},{.397f,ftop,0},.268f,.259f+fswell*.25f};
  f[1]={{.019f,1.252f,.006f},{.781f,1.299f,.012f},.194f,.206f};
  f[2]={{.767f,ftop+.37f,0},anchor,.257f+fswell,.243f+fswell};
  i={{1.414f,.265f,.036f},{1.414f,1.293f+rebound*.74f,.038f},.269f,.276f+crush*.018f};
  for(int j=0;j<2;j++){
   float delay=j*7.5f;
   float u=bell(t,84+delay,6)-.45f*bell(t,94+delay,8);
   float a=1.843f+1.573f*j, b=1.294f-.09f*u, zz=.025f*sinf(t*.05f-j*1.4f);
   z[j*3]={{a+.255f,b-.008f,zz-.01f},{a+1.167f,b+.035f,zz+.027f},.221f,.249f};
   z[j*3+1]={{a+.226f,.265f,zz},{a+1.194f,b+.006f,zz+.012f},.256f,.253f};
   z[j*3+2]={{a+.243f,.251f,zz+.015f},{a+1.184f,.268f,zz-.006f},.244f,.228f};
  }
  scale=.243f+.026f*sinf(.036f*t-.6f);
  tilt=.104f+.023f*sinf(.039f*t-.37f);
  spin=.158f*cosf(.03f*t+.14f); pitch=.095f*sinf(.038f*t-.79f);
  rZ=Turn(-tilt);rX=Turn(-pitch);rY=Turn(-spin);env=Turn(-.31f+.0047f*t);
  ray=rY.y(rX.x({0,0,-1}));
  viewWidth=6.397f-.41f*smooth(65,158,t)+.068f*sinf(t*.058f);fy=1.028f+.254f*bell(t,53,18);
 }
 V origin(float x,float y)const{
  return rY.y(rX.x(rZ.z({x*viewWidth,y*viewWidth,0})))+V{2.382f,fy,0};
 }
 V bend(V q)const {
  q.x-=scale*(q.y-.86f);
  q.z+=.029f*sinf(q.x*4.6f+q.y*1.86f+t*.038f)+.019f*sinf(q.y*6.87f+q.x*1.98f-t*.046f);
  q.x+=.019f*sinf(q.y*3.9f+q.x*2.4f-t*.038f);
  q.y+=.021f*sinf(5.35f*q.x+q.y*3.21f+t*.046f);
  return q;
 }
 float sdf(V p)const{
  if(p.z<-.46f)return -.415f-p.z;
  V q=bend(p);
  float d=1.32f;
  if(q.x<1.56f){
   V c=q-V{.767f,ftop,0};
   float s=std::clamp(atan2f(max(0.f,c.y),max(0.f,-c.x)+1e-7f),0.f,pi*.5f);
   float ax=max(0.f,-c.x),ay=max(0.f,c.y);
   float arch=sqrtf(sq(sqrtf(sq(ax)+sq(ay))-.37f)+sq(min(0.f,-c.x))+sq(min(0.f,c.y))+sq(c.z))-.259f-fswell*(.25f+.75f*s*(2/pi));
   d=min(arch,min(f[2].dist(q),f[0].dist(q)));
   d=weld(d,f[1].dist(q),.17f);
  }
  if(q.x<2.25f){
   V c=(q-icentre)*squash;
   float bead=(len(c)-irad)/max(squash.y,squash.x);
   d=weld(d,bead,fusion);
   d=min(d,i.dist(q));
  }
  for(int j=0;j<2;j++){
   float ox=q.x-(2.551f+1.573f*j);
   if(fabsf(ox)>1.345f) continue;
   V r=q;r.y+=-.102f*sq(ox)+.013f;
   float u=z[3*j].dist(r), v=z[3*j+1].dist(r), w=z[3*j+2].dist(r);
   float zs=weld(weld(u,v,.109f),w,.109f);
   d=min(d,zs);
  }
  return d;
 }
 V normal(V q)const{
  constexpr float e=.0018f;
  V a{e,0,0},b{0,e,0},c{0,0,e};
  return unit({sdf(q+a)-sdf(q-a),sdf(q+b)-sdf(q-b),sdf(q+c)-sdf(q-c)});
 }
 // Softboxes, silver sweep, violet and warm reflecting cards.
 V studio(V p,V r,float rough)const{
  V v=env.y(unit(r+(p-V{2.3f,1.15f,0})*.084f));
  float u=v.y+.075f*v.x+.03f*v.z;
  float blur=.019f+rough;
  V ink{.0023f,.0038f,.021f}, blue{.016f,.068f,.33f};
  V c=mix(ink,blue,sq(sat((.13f-u)*3.35f)));
  c=mix(c,V{.127f,.591f,1.47f},smooth(-.21f,-.61f,u));
  c=mix(c,V{1.42f,1.5f,1.8f},smooth(-.59f,-.83f,u));
  c=mix(c,V{.75f,.174f,.65f},smooth(-.82f,-1.f,u));
  float horizon=.175f-.145f*v.x*v.x-.15f*v.x+.067f*v.z;
  V sky=mix(V{1.8f,2.13f,3.f},V{.045f,.168f,.54f},smooth(horizon,.88f,u));
  c=mix(c,sky,smooth(horizon-blur,horizon+blur,u));
  float l=v.x+.28f*v.z-.093f*v.y;
  auto strip=[&](float x,float w){return smooth(w+blur,w-blur,fabsf(x));};
  c=mix(c,ink+V{.015f,.027f,.136f}*sq(u),strip(l-.642f,.112f)*smooth(-.34f,-.18f,u));
  c=mix(c,V{3.45f,3.84f,4.5f},strip(l+.554f,.082f)*smooth(-.46f,-.42f,u));
  c=c+V{1.26f,.32f,.64f}*strip(u+.35f+.38f*v.x+.2f*v.z,.035f)*smooth(.1f,.4f,v.x);
  c=c+V{1.81f,2.15f,2.8f}*strip(u+.76f+.26f*v.x,.022f);
  c=c+V{.76f,.49f,.96f}*strip(u-horizon+.056f,.015f)*smooth(.08f,-.34f,v.x);
  c=mix(c,V{.085f,.123f,.25f},strip(v.z+.84f,.1f));
  float cut=v.y+.35f*v.x-.31f*v.z;
  c=mix(c,V{2.45f,2.73f,3.5f},strip(cut-.72f,.115f)*smooth(-.7f,-.6f,v.x));
  c=c+V{.45f,.285f,.45f}*strip(v.y-.93f,.059f);
  return c;
 }
 V backdrop(float x,float y)const{
  float k=sat(.45f+y*1.7f+.21f*x);
  V c=mix({1.16f,1.78f,2.11f},{.14f,.715f,1.765f},k);
  c=c+V{.206f,.24f,.06f}*bell(x,-.35f,.312f)*bell(y,.095f,.125f);
  c=c+V{.217f,.038f,.219f}*bell(x,.37f,.4f);
  return c;
 }
 V shade(float x,float y,float& star)const{
  V start=origin(x,y);
  V bg=backdrop(x,y);
  if(start.x<-.295f||start.x>5.19f||start.y<-.115f||start.y>3.42f)return bg;
  V p=start-ray*.68f;
  float travel=0,d=.8f;
  for(int k=0;k<32;k++){
   d=sdf(p);
   if(d<.00039f)break;
   travel+=d*.855f;
   if(travel>1.09f)return bg;
   p=start+ray*(travel-.68f);
  }
  if(d>.00091f)return bg;
  V n=normal(p),r=refl(ray,n);
  V tint{.815f,.875f,.948f};
  V c=studio(p,r,0);
  if(r.z<.825f){
   float u=.012f,h=0;
   V b={};
   for(int k=0;k<19&&u<2.38f;k++){
    b=p+n*.0055f+r*u;
    if(b.z>.63f||b.z<-.35f)break;
    h=sdf(b);
    if(h<.0028f){
     V m=normal(b),s=refl(r,m);
     c=studio(b,s,.058f)*tint*(.51f+.25f*sat(s.z));
     break;
    }
    u+=h*.94f;
   }
  }
  float key=max(0.f,dot(r,unit({-.43f,.78f,.47f})));
  if(key>.984f){
   V q=bend(p);
   V flash=icentre;
   float e=bell(t,60,12)*bell(len(q-flash),0,.415f)
          +.38f*bell(t,21,10)*bell(len(q-V{3.05f,1.4f,.08f}),0,.4f)
          +.37f*bell(t,114,14)*bell(len(q-V{4.55f,1.4f,.09f}),0,.445f)
          +.75f*bell(t,133,9)*bell(len(q-V{.325f,.255f,.07f}),0,.315f);
   star+=e*powf(key,400.f);
  }
  float fres=1.f+dot(n,ray);
  c=c*tint+V{.019f,.025f,.045f}*fres;
  c=c+V{4.f,5.f,6.f}*powf(key,180.f);
  return c;
 }
};
float grade(float x){return sqrtf(sat(x*(1+x*.295f)/(1+.962f*x)));}
void expose(int w,int h,int f){
 Alloy s[4]{float(f)-.158f,float(f)+.0527f,float(f)-.0527f,float(f)+.158f};
 vector<unsigned char> rgb(w*h*3);
 vector<V> photo(w*h);
 vector<float> glint(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  V sum={};
  for(int k=0;k<4;k++){
   float a[4]{.125f,.625f,.875f,.375f},b[4]{.375f,.125f,.625f,.875f};
   float x=(i+a[k]-.5f*w)/w,y=(h*.5f-j-b[k])/w;
   sum=sum+s[k].shade(x,y,glint[j*w+i]);
  }
  photo[j*w+i]=sum*.25f;
 }
 // Diffraction from the small hard lamp on selected specular peaks.
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float power=glint[j*w+i]*(1024.f/w)*(1024.f/w);
  if(power<.008f)continue;
  int r=w*.099f;
  for(int y=max(0,j-r);y<=min(h-1,j+r);y++)for(int x=max(0,i-r);x<=min(w-1,i+r);x++){
   float u=(x-i)*1024.f/w,v=(y-j)*1024.f/w;
   float d=sqrtf(u*u+v*v);
   if(d>98)continue;
   float a=fabsf(u+.185f*v),b=fabsf(v-.185f*u);
   float ray=expf(-d*.038f)*(.69f*expf(-min(a,b)*1.25f)+.082f*expf(-fabsf(a-b)));
   float halo=.112f*expf(-d*.057f)+.002f*expf(-d*.023f);
   photo[y*w+x]=photo[y*w+x]+(V{1.f,1.14f,1.25f}*ray+V{1.35f,.99f,1.18f}*halo)*power*.35f;
  }
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  unsigned char* p=&rgb[(j*w+i)*3];
  V v=photo[j*w+i];
  p[0]=.5f+255*grade(v.x);p[1]=.5f+255*grade(v.y);p[2]=.5f+255*grade(v.z);
 }
 fwrite(rgb.data(),1,rgb.size(),stdout);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)expose(w,h,f);
 return fflush(stdout)!=0;
}
