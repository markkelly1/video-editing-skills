#include "compartment.hpp"
#include "valley.hpp"
#include <cstdio>

struct Journey{
 Exterior world;
 int w,h,W,H;Frame land,water,nearImage,farImage,trim;
 Journey(int w,int h):w(w),h(h),W(w*2),H(h*2),land(W,H),water(W,H),nearImage(W,H),farImage(W,H),trim(W,H){}
 V heavens(V d){
  V ray=norm(d);
  float u=ray.x/(.61f+ray.y),v=ray.z/(.25f+ray.y);
  V sky=mix(V(.931f,.857f,.729f),V(.136f,.346f,.638f),S(.00,.287,ray.y));
  float cloud=S(.491f,.702f,fb(u*3.5f,v*3.32f,5));
  return mix(sky,V(1.38f,1.247f,1.06f),cloud*.89f);
 }
 void landscape(float t){
  fill(land.depth.begin(),land.depth.end(),1e6f);
  fill(water.depth.begin(),water.depth.end(),1e6f);
  V q={1,-1,1};
  water.dir=land.dir*q;water.up=land.up*q;water.rt=land.rt*q;
  water.cx=land.cx;water.cy=land.cy;water.focal=land.focal;
  water.eye=land.eye*q+Y*(2*lake);
  for(Frame *view:{&land,&water}){
   world.pass(*view);
  }
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int k=x+y*W;
   auto d=land.ray(x+.5f,y+.5f);
   float r=(lake-land.eye.y)/min(-.00001f,d.y);
   if(r<land.depth[k]){
    V p=land.eye+d*r;
    float g=n2(p.x*.43f+.27f*t,p.z*1.48f-.49f*t);
    float q=n2(p.x*.18f,p.z*.11f-.156f*t);
    float w=.003f*W*(g-.45f)+.011f*W*(q-.5f);
    int j=x+clamp(y+int(.017f*H*(g-.5f)+w),0,H-1)*W;
    V b=water.depth[j]>=1e5f?heavens(d*V(1,-1,1)):water.c[j];
    float spec=.133f+.621f*f5(1-sat(-norm(d).y));
    V l=V(.043,.251,.257)*(.641f+.74f*g);
    land.c[k]=mix(l,b,spec);land.depth[k]=r;
   }else if(land.depth[k]>1e5f)land.c[k]=heavens(d);
   else if(land.depth[k]<145){
    V p=land.eye+d*land.depth[k];
    float tone=world.shade(p);
    float grain=fb(p.x*6.9f+p.z*2.78f,p.y*7.4f+.5f*p.z,3);
    land.c[k]*=mix(V(.112f,.231f,.4f),V(1.f),tone)*(.831f+.409f*grain);
   }
  }
 }
 // The stone wall passes at a fixed distance from the rails. Its ends occlude the landscape.
 V tunnel(float x,float y,float sweep){
  V c=V(.00127f,.00217f,.0033f);
  float light=.004f+.019f*bump((x-62.5f)*.42f)+.018f*bump((x-88.1f)*.42f);
  float bright=.035f*(expf(-(x-portal)*1.86f)+expf(-(endPortal-x)*1.86f));
  float row=y/.158f;
  float joint=S(.009f,.041f,fr(row))*S(.997f,.929f,fr(row));
  float brick=fr(x/.416f+floorf(row)*.501f);
  joint*=.88f+.12f*S(0,.16f,brick);
  c+=V(.261,.294,.321)*(light+bright)*joint;
  if(fabsf(y-.46f)<.042f||fabsf(y-.531f)<.027f)c*=.21f;
  for(float x0:{62.5f,88.1f}){
   float d=fabsf(x-x0);
   float area=(S(.104f+sweep,.083f-sweep,d))*(.134f/(.134f+sweep));
   c+=V(.539f,.712f,1.1f)*(area*bump((y-1.449f)/.044f)+.029f*bump(d/.39f)*bump((y-1.449f)/.296f));
  }
  return c;
 }
 V outside(int x,int y,float t,const Glass &g,float focus){
  int k=x+W*y;
  V d=g.d;
  float s=land.eye.x+((2.51f-land.eye.z)+2*pane*(g.ratio-1/indexGlass))*d.x/d.z;
  float v=land.eye.y+((2.51f-land.eye.z)+2*pane*(g.ratio-1/indexGlass))*d.y/d.z;
  float span=speed*.0131f;
  float cover=S(portal-span,portal+span,s)*S(endPortal+span,endPortal-span,s);
  V a=tunnel(clamp(s,portal,endPortal),v,span);
  if(cover>=.9999f)return a;
  float z=land.depth[k];
  float motion=land.focal*speed*.0131f/max(1.f,z);
  V c=land.c[k];
  if(motion>1.07f||focus>.1f){
   V b=V(0);
   int count=motion>24?21:9;
   for(int j=0;j<count;j++){
    float q=(j+.5f)/count;
    float theta=j*2.39996f;
    b+=land.sample(x+motion*(q-.5f)+focus*5*cosf(theta),y+focus*5*sinf(theta));
   }
   c=b/float(count);
  }
  return mix(c,a,cover);
 }
 void frame(float t){
  fill(trim.depth.begin(),trim.depth.end(),1e6f);
  fill(trim.c.begin(),trim.c.end(),V(.012));
  // Polished timber framing, a layer of black rubber and a brass return.
  Cabin joiner{trim,t*24};
  auto surround=[&](float w,float h,float z,float width,V pigment,float gloss){
   for(int i:{-1,1}){
    joiner.box({.059f+i*(w+.5f*width),1.297f,z},{width,h*2+.04f,width},pigment,gloss);
    joiner.box({.059f,1.297f+i*(h+.5f*width),z},{2*w+2*width,width,width},pigment,gloss);
   }
  };
  surround(.527f,.283f,-.014f,.016f,V(.013f,.014f,.017f),.11f);
  surround(.541f,.296f,-.029f,.024f,V(.437f,.247f,.073f),.26f);
  surround(.562f,.316f,-.099f,.175f,V(.173f,.044f,.013f),.17f);
  for(int side:{-1,1}){
   float x=.059f+.554f*side;
   for(int n=0;n<6;n++){
    float y=1.032f+n*.106f;
    joiner.ball({x,y,-.046f},V(.0049f),V(.431,.261,.094),.91f,10);
    bLine(trim,{x-.002f,y-.00084f,-.051f},{x+.002f,y+.00084f,-.051f},.0006f,V(.014f));
   }
  }
 }
 void bLine(Frame &b,V a,V c,float r,V v){b.line(a,c,r,v);}
 void expose(int f){
  float t=f/24.f;
  float x=-.176f+.025f*sinf(.78f*t)+.0027f*sinf(7.81f*t);
  float y=1.355f+.0063f*sinf(6.29f*t)+.0019f*sinf(16.104f*t);
  V p={x,y,-.799f},q={.016f+.009f*sinf(.81f*t),1.288f+.003f*sinf(4.896f*t),0};
  V virtualShift=X*(speed*t)+Z*(2*pane*(1-1/indexGlass));
  aim(trim,p,q,.716f);aim(land,p+virtualShift,q+virtualShift,.716f);
  mirror(nearImage,trim,0);mirror(farImage,trim,pane/indexGlass+gap);
  Cabin{nearImage,float(f)}.run();Cabin{farImage,float(f)}.run();
  if(t*speed<portal+4||t*speed>endPortal-6)landscape(t);
  frame(t);
  float focus=S(2.135f,2.91f,t)*S(4.497f,4.083f,t);
  float adapt=S(1.934f,2.475f,t)*S(4.457f,4.055f,t);
  Buffer result(w,h);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int k=i+W*j;
   V c=trim.c[k];
   if(trim.depth[k]>1e5f){
    Glass g(trim.eye,trim.ray(i+.5f,j+.5f));
    V view=outside(i,j,t,g,focus);
    V mirrored=g.reflected(nearImage,farImage,i,j)*.403f;
    V point=g.h;
    float dust=n2(point.x*327,point.y*302);
    float smudge=n2(point.x*10,point.y*14);
    float grit=S(.861f,.97f,dust)*(.69f+.69f*smudge);
    float film=.016f*sq(smudge)+.0023f+.018f*grit;
    c=(mirrored+V(.93f,.976f,.967f)*view*g.transmit)*(1-film)+V(.739f,.734f,.569f)*film*.36f;
   }else{
    V hit=trim.eye+trim.ray(i+.5f,j+.5f)*trim.depth[k];
    float v=fabsf(hit.x-.059f)>.54f?hit.y:hit.x;
    float u=fabsf(hit.x-.059f)>.54f?hit.x:hit.y;
    float grain=n2(u*274.f+6.11f*n2(v*4,u*6),v*13.f);
    float stain=n2(u*85.f,v*5);
    c*=V(.224f,.218f,.187f)*(.743f+.39f*grain+.22f*stain)*(.88f-.47f*adapt);
   }
   result(i/2,j/2)+=c*.25f;
  }
  result.glow(.09f,max(4,w/74),.28f);result.glow(.078f,max(5,w/16),.334f);
  vector<unsigned char> rgb(w*h*3);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int k=i+w*j;
   float fall=1-.49f*sq(i/float(w)-.5f)-.57f*sq(j/float(h)-.5f);
   float gain=(.853f+3.83f*adapt)*fall;
   V c=result.c[k]*gain;
   float grain=(hash1(k+f*372716u)+hash1(k*191u+f*6763u)-1)*.012f;
   for(int n=0;n<3;n++){
    float x=max(0.f,c[n]-.0052f);
    float p=sqrtf(sat(x*(2.236f*x+.167f)/(x*(2.14f*x+.882f)+.186f)));
    rgb[3*k+n]=int(255*sat(p+.012f+grain)+.5f);
   }
  }
  fwrite(rgb.data(),1,rgb.size(),stdout);
 }
};
int main(int argc,char **a){
 if(argc!=6)return 2;
 int w=atoi(a[2]),h=atoi(a[3]),f=atoi(a[4]),n=atoi(a[5]);
 Journey trip(w,h);for(int k=0;k<n;k++)trip.expose(f+k);
 return 0;
}
