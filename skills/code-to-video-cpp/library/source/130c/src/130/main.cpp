// The little ferryman. A moving cel inked over a multiplane autumn grove.
#include "grove.hpp"
void shot(int W,int H,int f){
 Flight a(f/24.f);
 Stage S(W,H,2);
 V center(a.x*.64f-.117f,1.97f+a.y*.69f+.212f*a.release+.076f*a.wind,0);
 float field=8.94f+.62f*(1-ss(1.59f,2.72f,a.t))+.85f*ss(4.44f,5.41f,a.t);
 S.aim(center+V(.21f,4.2f,21),center,field);
 Frame trees=grove(S,a);
 a.mantle(S);
 a.arms(S);
 a.skull(S);
 a.sail(S);
 whirl(S,a);
 Frame F=cel(S,trees);
 Frame L=F.half();L.blur(max(1,W/247),2);
 for(int j=0;j<H;++j)for(int i=0;i<W;++i){
  V bloom=L.sample(i*.5f,j*.5f);
  F(i,j)=mix(F(i,j),bloom,.061f)+V(.014f*(randf(i+j*W)-.5f));
 }
 F.write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)shot(w,h,f+i);
}
