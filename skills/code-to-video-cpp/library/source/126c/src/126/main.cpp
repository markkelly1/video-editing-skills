#include "blocks.hpp"
#include "coach.hpp"
#include "rain.hpp"
#include <cstring>

struct Asphalt{
 float x,z,dx,dy,rough,fres,base,paint,rail,pool;
};
struct Night{
 int w,h,W,H;Frame original,reflection,r,m;vector<Asphalt> surf;
 const int SS=2;
 Night(int w,int h):w(w),h(h),W(w*2),H(h*2),original(W,H),reflection(W,H),r(W,H),m(W,H),surf(W*H){
  for(Frame *b:{&original,&reflection}){
   b->eye={0,b==&original?eyeY:-eyeY,0};b->dir=Z;b->up=Y;b->rt=X;b->cx=W*.5f;b->cy=H*horiz;b->focal=lens*W;
   Set(*b).street();
   contact(*b);
  }
  buildAsphalt();
 }
 // Attenuate recesses by the visible fraction of the nearby sky.
 void contact(Frame &b){
  float scale=W/1024.f;
  for(int y=0;y<int(H*.66f);y++)for(int x=0;x<W;x++){
   int k=y*W+x;float z=b.depth[k];if(z>74)continue;
   float cavity=0;
   for(int i=0;i<20;i++){
    float f=i*.61803399f*TAU,rad=scale*(1.3f+i*.79f)*clamp(18/z,.46f,1.53f);
    int a=int(cosf(f)*rad),d=int(sinf(f)*rad);
    if(x+a<0||x+a>=W||y+d<0||y+d>=H||x-a<0||x-a>=W||y-d<0||y-d>=H)continue;
    float l=z-b.depth[k+a+d*W],r=z-b.depth[k-a-d*W];
    float u=max(l,r),h=rad*z/(W*lens);
    cavity+=S(.31f*h,2.25f*h,u)*(1-S(.33f,1.3f,u))*(.25f+.75f*S(.059f,1.54f,(l+r)/h));
   }
   b.c[k]*=expf(-.107f*cavity);
  }
 }
 void buildAsphalt(){
  for(int i=0;i<H;i++)for(int j=0;j<W;j++){
   float v=(i+.5f-H*horiz)/(lens*W),u=(j+.5f-.5f*W)/(lens*W);
   if(v<.002f)continue;
   float z=eyeY/v,x=z*u;
   float d=z>railZ?x-railX:hypotf(x-railX+radius,z-railZ)-radius;
   float rd=fabsf(fabsf(d)-gauge*.5f);
   float nx=z>railZ?1:(x-railX+radius)/max(.001f,d+radius);
   float nz=z>railZ?0:(z-railZ)/max(.001f,d+radius);
   float span=max(.007f,(fabsf(nx)+fabsf(nz+nx*u)*z/eyeY)*z/(lens*W));
   auto cover=[&](float R){return sat(.5f+(R-rd)/span)-sat(.5f+(-R-rd)/span);};
   float rail=cover(.040f),gap=cover(.094f);
   float grit=h2(int(floorf(x*145)),int(floorf(z*131))),grain=n2(x*70,z*58);
   float broad=fb(x*1.02,z*.76,5);
   float pool=S(.355,.565,broad+.067f*(grain-.5f)+.05f*(grit-.5f));
   pool=max(pool,.76f*bump((x+.61f)*4.12f)*bump((z-2.89f)*3.91f));
   float base=.32f+.55f*grain+.63f*grit;
   float rough=(.0065f+.033f*(1-pool))*base;
   float dx=(n2(x*7.4f,z*5.2f)-.5f)*.015f+(grain-.5f)*rough*.84f+(grit-.5f)*rough*.46f;
   float dy=(n2(x*5,z*18.1f)-.5f)*.017f+(n2(x*18,z*32)-.5f)*.014f+(grit-.5f)*rough*2.2f;
   dx+=.005f*(n2(x*16.83f,z*9.8f)-.5f);dy+=.002f;
   float paint=0;
   if(z>4.44f&&z<6.53f&&fabsf(x)<4.81f){
    float wear=grit*.48f+grain*.64f+broad*.29f;
    paint=(1-S(.208f,.248f,fabsf(fr(x/.836f+.42f)-.5f)))*S(.36f,.62f,wear);
   }
   if(fabsf(x-5.38f)<.071f||fabsf(x-5.14f)<.067f)paint=.79f;
   float fres=(.02f+.98f*f5(1-v/sqrtf(1+sq(u)+sq(v))))*(.104f+.74f*pool+.211f*grit);
   base*=1-gap*.849f;fres*=1-gap*.806f;
   surf[i*W+j]={x,z,dx,dy,rough,fres,base,paint,rail,pool};
  }
 }
 void mist(Frame &b,bool invert){
  for(int j=0;j<int(H*.69);j++)for(int i=0;i<W;i++){
   int k=i+j*W;float d=b.depth[k];V c=b.c[k];
   float u=float(i)/W-.5f,v=float(j)/H;
   float fog=1-expf(-.0162f*max(0.f,d-6));
   float layer=S(10.f,44.f,d);
   float channel=bump((u+.026f)*6.5f)*bump((v-.47f)*3.91f);
   float flat=clamp(1.f-.75f*channel*layer,.16f,1.f);
   c*=flat;
   if(d>4&&d<61){
    float x=u*d/lens,z=d;
    float y=(horiz-v)*d*h/w/lens+b.eye.y;
    float structure=n2(z*27+x*31,y*25);
    float damp=fb(x*1.93+z*1.93,y*.63f,4);
    float grading=.889f+.245f*(structure-.5f)+.244f*(damp-.5f);
    float shadows=.59f+.39f*S(0,.71f,y)+.1f*S(1.8,2.94,y);
    c*=grading*shadows;
   }
   V air=V(.014,.046,.073)*(.66f+.8f*bump(u*5)+.24f*v);
   if(!invert&&d>=1e6)air=V(.017,.029,.045);
   air+=V(.019,.101,.123)*(channel*(.52f+layer)*1.24f);
   b.c[k]=mix(c,air,fog);
  }
 }
 V road(int i,int j,Car &car){
  int k=i+j*W;auto s=surf[k];
  if(s.z<.1f)return V(.027,.073,.102);
  float dist=s.z;
  V p={s.x,0,s.z};V local=car.a.inv(p);
  float ao=S(1.44f,2.64f,fabsf(local.x))+S(4.81f,6.42f,fabsf(local.z));
  ao=.06f+.94f*sat(ao);
  float under=S(1.18f,1.56f,fabsf(local.x))+S(4.51f,5.12f,fabsf(local.z));
  V ray=p-car.head;
  float ca=dot(ray,car.forward),width=dot(ray,car.a.x);
  float beam=S(0,1.93f,ca)*bump(width/(.24f*ca+.216f))*1/(1+.031f*ca*ca);
  V bounce=V(.006f,.012f,.018f)+amber*(.014f*bump((s.x+4.5f)*.48f))+blue*(.017f*bump((s.x-4.2f)*.75f));
  // Spill on wet stones stays put when the reflected headlamp moves off them.
  float underCar=bump((fabsf(local.x)-1.06f)*2.42f)*S(5.8f,3.5f,fabsf(local.z));
  V pool=amber*(.041f*underCar)+fire*(.019f*bump((s.x+4.42f)*.54f)*bump((s.z-17.6f)*.181f));
  float streetlight=bump((s.x-3.96f)*.61f)*bump((s.z-13.f)*.327f);
  pool+=snow*(.022f*streetlight);
  V diffuse=(bounce+amber*(.105f*beam)+pool)*s.base*(.52f+3.61f*s.paint);
  if(s.z<11&&s.pool>.12f){
   float dx=0,dy=0;
   rainRipple(s.x,s.z,car.t,dx,dy);
   s.dx+=dx*s.pool;s.dy+=dy*s.pool;
  }
  float mX=i+s.dx*W*1.72f, mY=2*H*horiz-j-1+s.dy*W*1.48f;
  float dx=s.rough*W*.228f,dy=s.rough*W*1.27f;
  V spec=m.sample(mX,mY)*.45f;
  for(int n=0;n<5;n++)spec+=m.sample(mX+(n%2?dx:-dx),mY+(n-2.17f)*dy*.46f)*.11f;
  float fres=s.fres*(1-.55f*s.paint);
  // Coarse water film on high grit catches tall sources above the denser mirror in each depression.
  V scatter{};
  for(int l=0;l<6;l++){
   float gap=(l-2.8f)*W*(.014f+.013f*s.rough*20);
   scatter+=m.sample(mX+dx*(l%2?.76f:-.76f),mY+gap)*(.166667f);
  }
  spec=mix(spec,scatter,.13f+.31f*(1-s.pool));
  V c=diffuse*ao+spec*fres*(.14f+.86f*sat(under));
  if(s.rail>0)c=mix(c,m.sample(i,2*H*horiz-j-1)*.47f+V(.126,.193,.233)*ao,s.rail);
  return c;
 }
 void print(Buffer &b,int f){
  // At ground level, shallow focus favours the near rail and the approaching car.
  Buffer blurred=b;blurred.blur(max(1,w/864));
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int k=x+y*w;
   float z=r.depth[2*x+2*y*W];float g=surf[2*x+2*y*W].z;
   if(g>0)z=min(z,g);
   float coc=clamp(.10f+.58f*S(19,63,z)+.24f*S(6.4f,1.93f,z),.07f,.78f);
   b.c[k]=mix(b.c[k],blurred.c[k],coc);
  }
  b.glow(.15f,max(4,w/92),.29f);b.glow(.224f,max(6,w/22),.22f);b.glow(.135f,max(8,w/8),.17f);
  vector<unsigned char> o(w*h*3);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   float vig=1-.89f*sq(float(x)/w-.5f)-.64f*sq(float(y)/h-.51f);
   int k=x+w*y;
   V c=b.c[k]*vig;
   float grain=(hash1(k+67307u*f)+hash1(k*13u+9731u*f)-1)*.013f;
   V l=hi(c-V(.0027f),V(0));
   for(int n=0;n<3;n++){
    float z=l[n]*1.32f;
    float out=powf(sat(z*(2.47f*z+.085f)/(z*(2.39f*z+.761f)+.201f)),.493f);
    o[k*3+n]=int(255*sat(out+.011f+grain)+.5f);
   }
  }
  fwrite(o.data(),1,o.size(),stdout);
 }
 void expose(int f){
  float t=f/24.f;
  r=original;m=reflection;
  Car car(r,t);
  int passes=f<49?2:f<72?3:f<89?5:f<121?7:1;
  auto shoot=[&](Frame& a,const Frame &back){
   Buffer avg(W,H);
   for(int j=0;j<passes;j++){
    float tt=t+.244f*((j+.5f)/passes-.5f)/24;
    if(j)a=back;
    Car c(a,tt);c.render();
    for(int k=0;k<W*H;k++)avg.c[k]+=a.c[k]*(1.f/passes);
   }
   swap(a.c,avg.c);
   Set stage(a);
   float green=S(5.12f,5.22f,t),red=S(5.061f,4.996f,t);
   stage.orb({4.f,2.966f,12.739f},{.121f,.122f,.043f},cherry*(.026f+red*13.f),18);
   stage.orb({4.f,2.334f,12.739f},{.121f,.122f,.043f},aqua*(.011f+green*12.f),18);
  };
  shoot(r,original);shoot(m,reflection);
  mist(r,false);mist(m,true);
  // The moving headlight brushes the outer corner of the cafe and the base of its awning.
  auto wash=[&](Frame &b){
   for(int y=int(.28f*H);y<int(.61f*H);y++)for(int x=0;x<W*.48f;x++){
    int k=x+y*W;
    float d=b.depth[k];
    if(d>29||d<5)continue;
    V p=b.eye+b.ray(x+.5f,y+.5f)*d;
    V offset=p-car.head;float along=dot(offset,car.forward);
    if(along<.45f||along>21)continue;
    float side=dot(offset,car.a.x);
    float L=bump(side/(.307f*along+.24f))*bump((p.y-.74f)/(.183f*along+.48f));
    b.c[k]+=amber*(.152f*L/(1+.053f*along*along));
   }
  };
  wash(r);wash(m);
  Buffer b(w,h);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int k=j*W+i;
   V c=r.c[k];
   if(j+.5f>r.cy&&surf[k].z>0&&surf[k].z<r.depth[k])c=road(i,j,car);
   b(i/2,j/2)+=c*.25f;
  }
  Shower{r,b}.run(car);
  print(b,f);
 }
};
int main(int argc,char **v){
 if(argc!=6)return 2;
 int w=atoi(v[2]),h=atoi(v[3]),first=atoi(v[4]),count=atoi(v[5]);
 Night street(w,h);
 for(int i=0;i<count;i++)street.expose(first+i);
 return 0;
}
