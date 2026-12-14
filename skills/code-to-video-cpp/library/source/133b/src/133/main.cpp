#include "atelier.hpp"
// Every block is a mitred solid with a swept bevel. The casing panels, inset
// enamel strips, chrome pistons and black intake fields share the same sun.
const V rubber=rgb(0x141526),charcoal=rgb(0x303755),steel=rgb(0x65718d),silver=rgb(0xc9d9e0),alabaster=rgb(0xfff9db),navy=rgb(0x273755),petrol=rgb(0x0d6478),teal=rgb(0x2799a4),coral=rgb(0xef4230),orange=rgb(0xff7232),hazard=rgb(0xffc538),visor=rgb(0x0ad9bd),spark=V{303,604,524};
float powerOn,boost,spread,ascend;
V Stage::background(float x,float y){
 V r=norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal});
 float h=r.y;
 V c=mix(rgb(0xabe4e3),rgb(0x2576ad),s(-.38f,.42f,h));
 c=mix(c,rgb(0x214177),s(.33f,1,h));
 V p=V{r.x*3.71f,h*5.1f+frame*.0014f,r.z*4.f};
 p+=V{.11f*noise(p*2),.114f*noise(p*2.239f),0};
 float l=noise(p)+.392f*noise(p*2.26f)+.21f*noise(p*4.94f)+.096f*noise(p*11.6f)+.047f*noise(p*26.9f);
 l-=.44f*h;
 V cloud=mix(rgb(0x8cbede),V{295,290,266},s(.041f,.157f,l));
 cloud=mix(cloud,rgb(0xe1eee7),s(.151f,.24f,l));
 cloud+=V{59,48,36}*s(.35f,.55f,l);
 return mix(c,cloud,s(-.02f,.042f,l));
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(m==INK||m==BRIGHT||m==SPECK)return c;
 if(dot(n,eye)<0)n=-n;
 float L=dot(n,lamp),E=dot(n,eye);
 if(m==PANE||m==SET||m==DECOR){
   V q=c*(.76f+.31f*s(.22f,.267f,L)+.09f*n.y+.047f*noise(p*2));
   return mix(q,rgb(0x87afe6),.49f*s(-2,14,z-focus));
 }
 float sh=shade(p,n);
 float direct=s(.22f,.63f,sh)*s(.094f,.14f,L);
 float fall=s(-.411f,-.39f,L);
 V low=c*V{.418f,.518f,.691f}+V{8,4,19};
 if(m==GOLD)low=c*V{.69f,.412f,.48f}+V{4,3,15};
 V cold=low*V{.626f,.71f,.795f}+V{3,5,6};
 V res=mix(mix(cold,low,fall),c,direct);
 float stripe=reflect(-eye,n).y;
 if(m==METAL){
    res+=V{76,99,152}*s(-.252f,-.231f,stripe);
    res+=V{261,224,158}*s(.063f,.03f,abs(.54f-stripe));
    res+=V{67,74,68}*s(.08f,.02f,abs(stripe+.63f));
 }
 if(m==EYE){
   res=mix(c*V{.1f,.43f,.48f},c,s(.11f,.13f,stripe));
   res+=spark*(.5f*s(.09f,.05f,abs(stripe-.27f))*powerOn);
 }
 float glint=s(.921f,.926f,L)*sh;
 res+=V{94,77,57}*glint;
 res+=V{125,177,212}*(s(.224f,.087f,E)*s(.092f,.42f,n.y));
 return res;
}
void plate(Stage&d,Space a,V half,V c,float r=.043f,int mat=PAINT,float taper=0,float shear=0){
 float w=half.x,h=half.y,l=half.z;
 r=min({r,.83f*w,.83f*h,.78f*l});
 // Extrude an eight-sided plan. The extra rings give it a gold-catching lip.
 auto section=[&](int j,int k){
   float t=j==0||j==5?.0001f:1;
   float z=j<=1?-l:j==2?-l+.49f*r:j==3?l-.49f*r:l;
   float b=j==1||j==4?.423f*r:0;
   // traverse from the lower left around the mitred corners
   V corners[8]={{-w+b+r,-h+b,z},{w-b-r,-h+b,z},{w-b,-h+b+r,z},{w-b,h-b-r,z},{w-b-r,h-b,z},{-w+b+r,h-b,z},{-w+b,h-b-r,z},{-w+b,-h+b+r,z}};
   V q=corners[k%8]; q.x=(q.x*(1+taper*q.y/h)+shear*q.y)*t;q.y*=t;
   return q;
 };
 for(int j=0;j<5;j++)for(int k=0;k<8;k++){
    V p[4]={section(j,k),section(j,k+1),section(j+1,k+1),section(j+1,k)};
    V n=a.B*norm(cross(p[2]-p[0],p[3]-p[1]));
    int offset=d.verts.size();
    for(V v:p)d.verts.push_back({a(v),c,v,n});
    d.faces.push_back({offset,offset+1,offset+2,mat});
    d.faces.push_back({offset,offset+2,offset+3,mat});
 }
}
void drum(Stage&d,Space a,float radius,float depth,V c,int m=PAINT,int sides=24){
 d.solid(m,a(0,0,-depth),a(0,0,depth),radius,c,-1,sides,a.B.y);
}
void bolts(Stage&d,Space a,float x,float y,float r){
 for(int i:{-1,1})for(int j:{-1,1})drum(d,a.child({x*i,y*j,0}),r,.012f,rubber,PAINT,6);
}
void vent(Stage&d,Space a,float w,float h,int n,V edge,V fin){
 plate(d,a,{w,h,.041f},edge,.028f);
 plate(d,a.child({0,0,.033f}),{w*.91f,h*.9f,.019f},rubber,.024f);
 for(int i=0;i<n;i++){
   float t=(i+.5f)/n;
   d.box(PAINT,a(0,(t-.5f)*1.59f*h,.071f),{w*.813f,.327f*h/n,.054f},fin,a.B*rx(.375f));
 }
}
void strut(Stage&d,V a,V b,float radius){
 d.solid(METAL,a,b,radius*.62f,steel,-1,12);
 d.solid(PAINT,a,mix(a,b,.49f),radius,charcoal,-1,16);
 d.solid(GOLD,mix(a,b,.416f),mix(a,b,.476f),radius*1.14f,hazard,-1,16);
 bead(d,METAL,b,radius*.87f,charcoal);
}
#include "kite.hpp"
#include "bay.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 float f=fi;
 powerOn=s(9,13,f);
 spread=s(38,78,f);
 boost=s(78,99,f);
 ascend=s(97,143,f);
 float wide=s(18,82,f);
 float distance=::key(f,{{0,6.61f},{24,6.08f},{77,9.42f},{107,10.32f},{143,10.78f}});
 float angle=::key(f,{{0,.517f},{36,.266f},{88,-.073f},{143,-.689f}});
 V target={.106f-.413f*ascend,1.091f-1.276f*wide-.706f*s(91,111,f)-.334f*ascend,.337f};
 float jolt=.057f*bell((f-98)/8);
 target+=V{jolt*cosf(f*2),jolt*sinf(f*1.37f),0};
 V eye=target+ry(angle)*V{0,-.931f-1.05f*wide-1.71f*ascend,distance};
 float width=::key(f,{{0,6.63f},{23,6.319f},{71,9.98f},{105,12.78f},{143,13.39f}});
 view(eye,target,width,{0,.58f,.46f},5.8f,.023f-.059f*spread-.27f*ascend);
 sun({-.61f,1,.59f},{0,.08f,0},8.6f);softness=.011f;keep=1.16f;
 grain=4.18f;vignette=.412f;exposure=1.057f;bloom=0;
 scaffolds(*this,f);
 robot(*this,f);
 raster<true>();raster<false>();resolve();
 glow(*this,244,.136f,.0165f);
 glow(*this,297,.124f,.037f);
 print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('c',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
