// Satin control cast in a single material.
#include "craft.hpp"
struct Switch{
 Stage& d;float t,travel,push,release,day,moon;
 float keyX;
 Switch(Stage& studio):d(studio),t(d.frame){
    float press=pulse(12,27,68,89,t);
    float land=wind(t,86,9,.354f);
    travel=.5f-.5f*cosf(pi*s(19,91,t));
    keyX=mix(-1.086f,1.086f,travel)+.032f*land;
    push=.127f*press-.025f*land;
    release=s(16,29,t);
    day=-1+2*s(67,99,t)+.102f*wind(t,98,11,.35f);
    moon=1-2*s(13,45,t)-.095f*wind(t,44,12,.31f);
    d.heroX=keyX;d.heroY=travel;d.lean=push;
 }
 float track(float x,float y){
    return sqrtf(sq(max(0.f,abs(x)-1.09f))+sq(y))-.704f;
 }
 float relief(float x,float y){
    float a=abs(x)-2.495f;
    if(a<-.61f)return -.279f*s(.078f,-.121f,track(x,y));
    float r=sqrtf(a*a+y*y);
    if(x<0){
       float inner=sqrtf(sq(-a-.158f)+sq(y-.114f))-.386f;
       float moonShape=max(r-.428f,-inner)+.029f*bell((r-.428f+inner)/.093f);
       return .112f*moon*s(.061f,-.058f,moonShape);
    }
    float dist=r-.225f;
    for(int k=0;k<8;k++){
       float ang=k*pi*.25f+.088f*s(63,98,t);
       float ax=cosf(ang),ay=sinf(ang);
       float u=clamp(a*ax+y*ay,.352f,.458f);
       float h=sqrtf(sq(a-ax*u)+sq(y-ay*u))-.042f;
       dist=min(dist,h);
    }
    return .093f*day*s(.039f,-.039f,dist);
 }
 void plate(){
   auto patch=[&](float x0,float x1,float y0,float y1,int nx,int ny){
     d.grid(MATTE,nx,ny,[&](float u,float v){
       float x=mix(x0,x1,u),y=mix(y0,y1,v),h=relief(x,y);
       V p{x,y,h};
       return Vertex{p,gray(1),p};
     });
   };
   patch(-5,5,-3,-.991f,8,1);patch(-5,5,.991f,3,8,1);
   patch(-5,-3.16f,-.991f,.991f,2,9);patch(3.16f,5,-.991f,.991f,2,9);
   patch(-3.16f,-1.832f,-.991f,.991f,221,273);
   patch(1.832f,3.16f,-.991f,.991f,221,273);
   patch(-1.832f,1.832f,-.991f,.991f,241,181);
 }
 void puck(){
   auto profile=[&](float v){
     if(v<.2f){
       float a=mix(-pi*.5f,0.f,v*5);
       return V{.512f+.091f*cosf(a),-.061f+.091f*sinf(a),0};
     }
     if(v<.39f)return V{.603f,mix(-.061f,.105f,(v-.2f)/.19f),0};
     if(v<.68f){
       float a=(v-.39f)/.29f*pi*.5f;
       return V{.49f+.113f*cosf(a),.105f+.113f*sinf(a),0};
     }
     float u=(v-.68f)/.32f;
     return V{.49f*(1-u),.218f+.023f*(2*u-u*u),0};
   };
   V root{keyX,0,-push};
   M rock=ry(.081f*arch(t,32,78)-.025f*wind(t,88,11,.321f));
   d.grid(SILK,177,58,[&](float u,float v){
      float a=tau*u;
      V q=profile(v),p{q.x*cosf(a),q.x*sinf(a),q.y};
      return Vertex{root+rock*p,gray(1),p};
   },true);
   d.solid(SILK,root-Z*.15f,{keyX,0,-.305f},.486f,gray(1),.474f,90);
 }
};
V Stage::background(float,float){return rgb(0xe5e6ee);}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
   if(dot(n,eye)<0)n=-n;
   V albedo=mix(rgb(0xc4d2e8),rgb(0xf8efda),s(18,111,frame));
   float occ=ao(x,y,n,z);
   float visibility=1;
   if(m==MATTE){
     float radial=sqrtf(sq(max(0.f,abs(p.x)-1.09f))+sq(p.y));
     float drop=max(0.f,-p.z);
     V toward=p+lamp*(drop/lamp.z);
     float div=sqrtf(sq(max(0.f,abs(toward.x)-1.09f))+sq(toward.y))-.696f;
     float slot=s(.047f,-.14f,radial-.704f);
     visibility-=.675f*slot*s(-.114f,.291f,div);
     float h=.155f-lean-p.z;
     V shadeCentre=p+lamp*(h/lamp.z*.683f);
     float caster=1-s(.421f,.70f+1.19f*h,sqrtf(sq(shadeCentre.x-heroX)+sq(shadeCentre.y)));
     visibility*=1-.856f*caster;
     if(abs(p.x)>1.923f){
       visibility*=.73f+.27f*shade(p,n);
     }
   }
   float lam=dot(n,lamp),rim=1-sat(dot(n,eye));
   float sky=.476f+.196f*n.z;
   float light=sky+.502f*s(-.21f,.89f,lam)*(.358f+.642f*visibility);
   float spec=pow8(sat(dot(reflect(-eye,n),lamp)));
   float undercut=0;
   if(m==MATTE){
     float hole=s(.0f,-.265f,p.z);
     light*=1-.13f*hole;
     float sh=sqrtf(sq(p.x-heroX-.121f)+sq(p.y+.136f));
     float ring=s(.863f,.517f,sh)*hole;
     undercut+=.237f*ring;
     float q=sqrtf(sq(max(0.f,abs(p.x)-1.09f))+sq(p.y));
     float seam=bell((q-.565f)/.154f)*hole;
     undercut+=.123f*seam;
   }
   light*=.49f+.51f*occ;
   light*=.971f-.043f*p.x+.031f*p.y;
   if(m==SILK)light*=1.036f;
   V out=albedo*(light-undercut)+V{38,39,47}*(spec*visibility+.487f*rim);
   return out;
}
void Stage::run(int fi){
   frame=fi;verts.clear();faces.clear();
   Switch control(*this);
   control.plate();control.puck();
   V aim{0,0,0};
   view({-.684f+.937f*s(0,143,frame),-4.44f+1.29f*s(4,107,frame),11.23f},aim,7.39f-.187f*s(0,121,frame),{},0);
   sun({-.976f+.211f*s(5,139,frame),1.076f,.83f},aim,6.95f);
   softness=.76f;grain=1.01f;bloom=.0f;vignette=.19f;aoStrength=.65f;
   raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage studio('s',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)studio.run(atoi(argv[4])+i);
 return 0;
}
