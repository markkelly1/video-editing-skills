#include "carp.hpp"
#include "terraces.hpp"
#include "shower.hpp"

V Stage::material(int m,V p,V n,V v,V c,V uv,int x,int y,float z){
 if(dot(n,v)<0)n=-n;
 float sun=opening(frame),up=dot(n,lamp);
 if(m==SKY){
    V q=cloudPaint(c,n,c,uv,frame);
    if(p.z<-70)q=mix(q,mix(rgb(0x5e7d99),rgb(0xa7d2ee),sun),.573f);
    return q;
 }
 if(m==PANE){
   float brush=stipple(p*V{1.71f,3.93f,.939f});
   V q=c*(.798f+.164f*up+.231f*uv.x+.083f*brush);
   q=mix(q,rgb(0xa3cbdb),.194f*s(.43f,.064f,uv.x));
   q=mix(q,rgb(0x739cbf),.33f*(1-sun));
   return q;
 }
 if(m==BRIGHT)return c*(.763f+.589f*sun);
 float sunlit=patchOfSun(p,frame);
 if(m==INK)return c*(.741f+.319f*sunlit);
 float sparkle=sat(dot(n,norm(v+lamp)));
 if(m==CLOTH||m==SILK||m==STRIPE){
   float edge=s(.187f,.009f,dot(n,v));
   float puffy=s(-.071f,.177f,up);
   float high=pow4(sat(up));
   if(m==CLOTH||m==SILK)c=silkPattern(uv,c);
   else c=c*(.944f+.213f*cosf(uv.y*31));
   V cloud=c*V{.709f,.733f,.836f}+V{2,8,15};
   V clear=c*V{1.071f,1.024f,.917f}+V{13,7,10};
   V q=mix(cloud,clear,.219f+.514f*puffy+.239f*high)*(.821f+.199f*sunlit);
   q+=V{82,73,51}*((.563f*edge+.472f*pow8(sparkle))*(.613f+.751f*sunlit));
   return q;
 }
 float cast=shade(p,n);
 if(m==LEAF){
   float bark=stipple(p*V{18,24,19});
   float broken=s(-.27f,-.051f,up+.947f*bark+.391f*uv.z);
   float high=s(.506f,.691f,up+.74f*bark+.137f*uv.z)*cast;
   V q=mix(c*V{.521f,.753f,.813f}+V{6,14,23},c,broken);
   q=mix(q,lime,high*.748f*sunlit);
   q+=V{96,91,82}*s(.514f,.759f,bark+.287f*up)*sunlit;
   c=q*(.741f+.256f*sunlit+.133f*bark);
 }else{
    if(m==DECOR){
       float row=frac(uv.y),rank=frac(uv.x);
       float glaze=pow4(sat(cosf(tau*row+.018f*uv.x)));
       float division=s(.806f,.91f,rank)*s(.994f,.944f,rank);
       float hue=noise2(floorf(uv.x),floorf(uv.y));
       c=c*(.887f-.263f*division+.111f*hue+.236f*glaze);
       float dry=.717f+.331f*stipple(p*22.341f);
       c+=V{119,166,211}*glaze*(.187f+.269f*sunlit*cast)*dry;
       c+=V{38,42,34}*s(.982f,.999f,rank)*sunlit;
       c+=V{251,244,206}*glaze*sunlit*cast*pow8(sparkle);
    }
    if(m==MATTE)c+=V{47,77,102}*(.673f+.42f*sin(p.x*4.83f))*sunlit;
    float sunkey=s(-.117f,.207f,up)*cast;
    float body=.684f+.217f*sunlit+.227f*sunlit*sunkey+.071f*n.y;
    V blue={4,12,23};
    c=c*body+blue*(1-sunkey*sunlit)+V{32,17,8}*(sunlit*sunkey);
    if(m==GOLD||m==METAL)c+=V{326,239,199}*pow8(sparkle)*sunlit;
    c=c*(.821f+.179f*ao(x,y,n,z));
 }
 float fog=.492f*s(8,23,z);
 return mix(c,rgb(0x8bc1da),fog);
}
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 float f=s(0,143,frame);
 V eye={-1.22f+2.12f*f,2.851f+.417f*f,7.492f-.499f*f};
 V target={-.257f+.31f*f,3.183f+.174f*f+.108f*bell((frame-61)/19),0};
 view(eye,target,8.898f-.412f*f,{0,3,.013f},.29f);
 sun({-.716f,1,.221f},{0,1,0},13.49f);
 keep=.441f;softness=.013f;aoStrength=.47f;
 grain=1.69f;vignette=.351f;exposure=1.018f;bloom=.048f;
 cloudBank(*this,{8.16f,2.89f,-32.8f},{10.38f,14.36f,4.19f},12);
 cloudBank(*this,{-17.7f,2.49f,-43.1f},{12.19f,7.31f,4.09f},31);
 cloudBank(*this,{-9.2f,-1.8f,-88.71f},{79.11f,9.65f,6.74f},61);
 islands(*this);boats(*this);terraces(*this);pole(*this);wetLeaves(*this);
 raster<true>();raster<false>();resolve();shower(*this);glow(*this,242,.072f*opening(frame),.014f,{1,.89f,.713f});print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
