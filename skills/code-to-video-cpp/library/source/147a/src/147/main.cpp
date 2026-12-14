#include "face.hpp"
struct Petzval{
 int w,h; Frame subject;
 Petzval(int w,int h):w(w),h(h),subject(w*2,h*2){}
 void pupil(Buffer& field,V p,float focal,float size,V energy){
  float x=p.x-.5f*w,y=p.y-.5f*h;
  float radius=sqrtf(x*x+y*y)+1e-6f;
  float u=x/radius,v=y/radius,r=radius/w;
  float curvature=.34f*r*r;
  float aperture=.0172f*focal*abs(1.f/(.91f-curvature)-1.f/p.z)*size;
  float shift=.783f*S(.041f,.568f,r);
  float tangent=aperture*(1+.513f*S(.06f,.33f,r)+2.77f*r*r);
  float radial=aperture*(1.06f-.113f*r);
  int x0=max(0,int(p.x-tangent-1)),x1=min(w-1,int(p.x+tangent+1));
  int y0=max(0,int(p.y-tangent-1)),y1=min(h-1,int(p.y+tangent+1));
  if(x1<x0||y1<y0)return;
  for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
   float dx=i-p.x,dy=j-p.y;
   float a=(u*dx+v*dy)/radial,b=(-v*dx+u*dy)/tangent;
   float q=sq(abs(a)+shift)+sq(b);
   float coverage=S(1.038f,.839f,q);
   field(i,j)+=energy*(coverage*(.761f+.223f*q+.241f*bump((q-.863f)*8)));
  }
 }
 void wood(Buffer& out,float t){
  RNG g{71847};
  float focal=subject.focal*.5f;
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V d=subject.ray(i*2+.5f,j*2+.5f),q=d*(3.f/d.z)+subject.eye;
   float shadow=S(.22f,.51f,n2(q.x*6.81f+q.y*.261f,2));
   float leaves=fb(3.13f*q.x,q.y*4.7f);
   V dark={.004f,.016f,.013f},light={.094f,.147f,.046f};
   out(i,j)=mix(dark,light,shadow*leaves)*(.438f+.568f*S(-.77f,.411f,q.y));
  }
  for(int k=0;k<139;k++){
   float z=g(.9f,7.f);
   V centre={g(-.423f,.423f)*(z+1),g(-.236f,.246f)*(z+1),z};
   float gain=g(.007f,.116f);
   V c=mix(V(.219f,.522f,.101f),V(1.32f,.787f,.171f),g());
   if(k%13==0)c=V(.671f,1.303f,1.246f);
   for(int i=0;i<16;i++){
    V offset={g(-.061f,.061f),g(-.062f,.062f),g(-.11f,.11f)};
    V q=centre+offset*(z+1);
    q.x+=.0114f*sinf(1.173f*t+.713f*i+k);
    q.y+=.0087f*cosf(.839f*t+.53f*k);
    V p=subject.project(q);p.x*=.5f;p.y*=.5f;
    float bright=g();
    float power=gain*(.207f+1.17f*bright+.34f*sinf(i+k+1.372f*t));
    if(bright>.965f)power*=8.17f;
    float shade=S(-.229f,.24f,q.y/(z+1));
    V energy=c*(max(.001f,power)*(.278f+.971f*shade));
    pupil(out,p,focal,g(.716f,1.42f),energy);
   }
  }
 }
 void expose(int f){
  float t=f/24.f;
  float s=S(-.262f,6.12f,t);
  V eye={-.091f+.131f*s,.027f+.013f*s,.017f-.987f+.064f*s};
  V focus={-.013f+.018f*s,.004f,0};
  camera(subject,eye,focus,1.457f);
  Vixen fox(subject,t);
  fox.chest();fox.ruff();fox.skull();fox.ears();fox.features();
  Buffer out(w,h);wood(out,t);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   for(int y:{0,1})for(int x:{0,1}){
    int k=subject.w*(2*j+y)+2*i+x;
    if(subject.depth[k]>1e5f)subject.c[k]=out(i,j);
   }
  }
  Buffer clear=subject.half();
  Buffer lens=clear;
  lens.blur(max(1,w/427));
  lens.blur(max(1,w/473));
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   float r=sq(float(i)/w-.5f)+sq((j-.5f*h)/w);
   out(i,j)=mix(clear(i,j),lens(i,j),.42f*S(.012f,.084f,r));
  }
  out.glow(.118f,w/41,.413f);
  print(out,f,1.041f,1.661f,.011f);
 }
};
int main(int argc,char **argv){
 if(argc!=6)return 2;
 Petzval lens(atoi(argv[2]),atoi(argv[3]));
 int first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;i++)lens.expose(first+i);
 return 0;
}
