#include "orbit.hpp"
#include "eva.hpp"
struct Catwalk{
 Frame& b;
 void rail(){
  for(float side:{-1.f,1.f})for(int i=0;i<10;i++){
   float a=i*1.13f;
   V p={side*1.171f,0,.182f-a};
   V beam={.071f,.086f,.106f};
   b.box(p+Y*.341f,V(.036,.341,.036),beam);
   b.box(p+Y*.063f,V(.083,.063,.082),V(.123,.137,.146));
   b.box(p+Y*.673f,V(.053,.067,.04),V(.091f,.104f,.113f));
   b.box(p+Y*.673f-Z*.043f,V(.033,.026,.011),V(3.46,.614,.031));
   b.box(p+Y*.147f,V(.046,.032,.046),V(.016,.039,.054));
   b.box(p+V(0,.028f,-.565f),V(.072,.028,.565),beam);
   b.box(p+V(0,.053f,-.565f),V(.039,.004,.241),V(1.79f,.803f,.233f));
   for(float h:{.291f,.49f,.709f}){
    V a=p+Y*h;
    float r=h>.69f?.023f:.009f;
    b.tube(a,a-Z*1.133f,r,r,[&](V q,V n,float){
     V col=h>.69f?V(.248f,.157f,.064f):V(.187f,.236f,.287f);
     return col*(.83f+.689f*n.y-.137f*n.x)+V(.67f,.911f,1.f)*bump((n.x-.309f)*8);
    });
   }
  }
 }
 V floor(V p,float occ){
  float x=p.x,z=p.z,u=abs(x),t=fr((.3f-z)/1.13f);
  float texture=.617f+.073f*n2(x*783,z*447)+.116f*n2(x*36.8f,z*16.4f)+.12f*n2(x*4,z*5);
  V metal=V(.078,.104,.137)*texture;
  float line=max({S(.017f,.004f,min(t,1-t)),S(.013f,.003f,abs(u-.793f)),S(.016f,.003f,abs(u-1.093f))});
  float yellow=S(.037f,.031f,abs(u-.856f));
  float bolt=0;
  if(u<.799f){
   float v=abs(fr((u+.064f)*4.23f)-.5f);
   bolt=S(.0011f,.0002f,sq(v*.23f)+sq(min(t,1-t)-.037f));
  }
  if(u>.931f&&u<1.08f)metal*=.55f+.31f*cosf(z*133);
  metal=mix(metal,V(.837f,.328f,.037f)*texture,yellow);
  if(z>.262f)metal=fr(x*8.f+z*5)<.5f?V(.876,.397,.068):V(.029,.037,.061);
  float bounce=.46f*bump((u-1.163f)*8)*bump((t-.61f)*3.38f);
  float contact=1-.9f*bump((u-.199f)*5.84f)*bump(z*4.021f);
  return metal*(contact*(1-.71f*line)*(1-.81f*bolt)*(1-.844f*occ))+V(1,.452,.076)*bounce;
 }
};
struct Shot{
 int w,h,W,H; Frame view,dark;
 GasGiant world;
 Shot(int w,int h):w(w),h(h),W(w*2),H(h*2),view(W,H),dark(W,H){dark.shadow=true;}
 void expose(int f){
  float t=f/24.f,travel=S(.16f,5.667f,t);
  float distance=3.04f*powf(4.202f,travel);
  float lens=distance*.173f;
  V eye={0,.949f,-distance};
  camera(view,eye,eye+Z,lens);
  camera(dark,eye,eye+Z,lens);
  Walker{dark,t}.suit();
  Catwalk{dark}.rail();
  Catwalk stage{view};
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int k=j*W+i;
   V d=view.ray(i+.5f,j+.5f);
   float depth=-eye.y/d.y;
   V p=eye+d*depth;
   if(d.y<0&&p.z<.329f&&abs(p.x)<1.254f){
    view.c[k]=stage.floor(p,dark.depth[k]<1e5f?1:0);
    view.depth[k]=depth;
   }else view.c[k]=world.colour(d,t,view.focal);
  }
  stage.rail();
  Walker{view,t}.suit();
  Buffer out=view.half();
  out.glow(.16f,w/41,.51f);
  print(out,f,1.231f,1.17f,.012f);
 }
};
int main(int argc,char **argv){
 if(argc!=6)return 2;
 Shot shot(atoi(argv[2]),atoi(argv[3]));
 int first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;i++)shot.expose(first+i);
 return 0;
}
