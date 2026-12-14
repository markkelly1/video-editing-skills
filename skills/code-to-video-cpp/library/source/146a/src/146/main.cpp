#include "pond.hpp"

struct Analyser{
 int w,h,W,H;Frame surface,fish,maple;
 Analyser(int w,int h):w(w),h(h),W(2*w),H(2*h),surface(W,H),fish(W,H),maple(W,H){}
 V gravel(V p,float t,V fishCentre){
  float u=p.x*10.9f+.39f*n2(p.x*11,p.z*9),v=p.z*11.4f+.38f*n2(23*p.x,16*p.z);
  int a=int(floorf(u)),b=int(floorf(v));
  float minR=9,second=9,key=0,dX=0,dY=0;
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   float x=a+i+.088f+.814f*h2(a+i,b+j),y=b+j+.084f+.836f*h2(a+i+1,b+j+97);
   float q=sq(u-x)+sq(v-y);
   if(q<minR){second=minR;minR=q;key=h2(a+i,b+j+193);dX=u-x;dY=v-y;}else second=min(second,q);
  }
  V c=mix(V(.021,.047,.078),V(.217,.239,.161),key);
  float light=.48f+.34f*caustic(p,t)+.27f*n2(u*.44f,v*.43f);
  float noise=n2(u*12.75f,v*11.17f);
  float round=S(.417f,.124f,minR)*S(.003f,.189f,second-minR);
  float ao=(.172f+.75f*round+.21f*noise)*clamp(.84f-.81f*dX-.691f*dY,.37f,1.27f);
  float shadow=1-.79f*bump((p.x-fishCentre.x-.13f)*3.41f)*bump((p.z-fishCentre.z-.06f)*7.3f);
  return c*(light*ao*shadow)*V(.271f,.757f,.899f)+V(.0013,.009,.016);
 }
 void expose(int f){
  float t=f/24.f,az=-.161f+t*.066f;
  V target={az-.026f,0,.018f},eye=target+V(.021f*sinf(t),1.061f,-1.409f);
  camera(surface,eye,target,1.094f+.094f*S(.51f,3.69f,t));
  camera(fish,eye,target,1.094f+.094f*S(.51f,3.69f,t));fish.immersed=true;
  mirror(maple,surface);maple.focal*=.752f;
  Garden{maple,t}.shore();Garden{surface,t}.surface();
  for(int y=0;y<H;y++)for(int x=0;x<W;x++)if(maple.depth[x+y*W]>1e5f){
   V dir=norm(maple.ray(x+.5f,y+.5f));
   maple(x,y)=V(1.619f,4.471f,6.83f)*(.926f+.139f*n2(dir.x*12,dir.z*24));
  }
  Koi koi(fish,t);koi.fish();
  float phase=(S(.44f,2.69f,t)+S(3.83f,5.83f,t))*PI*.5f;
  V polar=surface.rt*cosf(phase)+surface.up*sinf(phase);
  Buffer image(w,h);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int k=x+y*W;V c=surface.c[k];
   if(surface.depth[k]>1e5f){
    V d=norm(surface.ray(x+.5f,y+.5f)),p=eye-d*(eye.y/d.y);
    float u=p.x,v=p.z;
    float dx=.0041f*sinf(31.8f*u+6*v+2.89f*t)+.011f*sinf(12*u+14*v-1.28f*t);
    float dz=.0071f*sinf(37.f*v-9.f*u+t*3.92f)+.019f*sinf(16.3f*v+6.9f*u-2.26f*t);
    float r=hypotf(u-.309f,v+.372f);
    dz+=.014f*bump((r-.23f)*7.16f)*sinf(r*123-6.17f*t);
    V n=norm(V(dx,1,dz));
    float ci=-dot(d,n),ct=sqrtf(1-(1-ci*ci)/1.777f);
    float rs=sq((ci-1.333f*ct)/(ci+1.333f*ct)),rp=sq((1.333f*ci-ct)/(1.333f*ci+ct));
    V s=norm(cross(d,n)),analyser=norm(polar-d*dot(d,polar));
    float r1=sq(dot(analyser,s)),Fr=mix(rp,rs,r1);
    V reflected=refl(d,n),a=maple.view(maple.eye+reflected);
    V above=maple.sample(a.x/a.z+maple.cx-.5f,a.y/a.z+maple.cy-.5f);
    V transmitted=d/1.333f+n*(ci/1.333f-ct);
    V bed=p+transmitted*(-.392f/transmitted.y);
    float scale=.073f*surface.focal;
    V below=fish.sample(x-dx*scale,y-dz*scale);
    if(max({below.x,below.y,below.z})<.0005f)below=gravel(bed,t,koi.P(.35f));
    else below=below*V(.893,.928,.848)+V(.0014,.017f,.019f);
    c=below*(1-Fr)*.86f+above*(Fr*1.53f);
   }
   image(x/2,y/2)+=c*.25f;
  }
  image.glow(.064f,max(4,w/32),.35f);
  print(image,f,1.183f,.711f);
 }
};
int main(int argc,char **argv){
 if(argc!=6)return 2;
 Analyser p(atoi(argv[2]),atoi(argv[3]));int first=atoi(argv[4]),count=atoi(argv[5]);
 for(int n=0;n<count;n++)p.expose(first+n);
 return 0;
}
