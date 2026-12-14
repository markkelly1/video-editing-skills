#pragma once
#include "bending.hpp"
namespace ply {
V iron=rgb(0x424451),pitchblack=rgb(0x130f18),flax=rgb(0xeedc9f),bone=rgb(0xffedbe),oak=rgb(0xb75322);
struct Wood{
 const Flex& a;
 float f;
 float span(int k)const{return k==0?L-.237f:L+.227f;}
 V pt(float x,int k,float y=0,float z=0)const{
   float q=x/step;
   float y0=a.height(q,k);
   float d=(a.height(q+.39f,k)-a.height(q-.39f,k))/(.78f*step);
   float sag=y0*y0/max(.31f,2*x);
   float warp=.007f*noise2(x*1.8f,z*3)+.012f*noise2(x*.646f+1,z);
   return v(x-sag*.87f-d*y,y0+y+warp,z);
 }
 float open(float x)const{return max(0.f,a.height(x/step,0)-a.height(x/step,1));}
 float broken(float x)const{return s(-.88f,.83f,x/step-a.peel);}
};
void shop(Rig g){
 // Deep cold light between planks of the boathouse. A leaky roof catches the last sun.
 g.box(WALL,v(3,1,-8.818f),v(37,22,.41f),rgb(0x19233a));
 for(int j=-14;j<21;j++){
   float x=j*.852f;
   V base=rgb(0x233440)*(.618f+.512f*rnd(j*71+4));
   g.box(WALL,v(x,.63f,-8.22f),v(.794f,17,.38f),base);
   if(j%3==0||j%7==3)g.box(LIGHT,v(x+.412f,.51f,-8.39f),v(.113f,12,.146f),rgb(j%2?0x93b7d5:0xff8628));
 }
 for(int j=-5;j<=5;j++){
   float x=j*2.64f;
   g.box(WALL,v(x,0,-6.18f),v(.27f,16,.36f),pitchblack);
   g.beam(WALL,v(x-1.74f,-3.41f,-6.02f),v(x+1.76f,4.67f,-6.02f),.21f,.41f,rgb(0x10141d));
   g.box(WALL,v(x,-1.672f,-6.27f),v(2.72f,.29f,.26f),pitchblack);
   if(j%3){
     g.cyl(WALL,v(x,-1.42f,-4.15f),v(x,-.507f,-4.15f),.287f,pitchblack,10);
     g.cyl(LIGHT,v(x,-.886f,-4.15f),v(x,-.817f,-4.15f),.297f,rgb(0xff9f49),10);
     g.hose(WALL,18,7,[&](float t){return v(x+1.8f*t,1.81f-.643f*sin(pi*t),-5.79f);},.063f,rgb(0x10141d));
   }
 }
 g.box(WALL,v(2,-7.72f,-2.26f),v(32,1.8f,8),rgb(0x151b23));
 for(int i=-2;i<=3;i++){
    float x=.382f+3.49f*i;float y=-1.63f+1.376f*((i+3)%3);
    V p=v(x,y,-3.915f);
    g.cyl(WALL,p+Y*.34f,p+Y*5,.042f,pitchblack);
    g.cyl(WALL,p+Y*.15f,p+Y*.41f,.343f,pitchblack,19,.138f);
    g.cyl(LIGHT,p-Y*.22f,p+Y*.15f,.171f,rgb(0xec782e),18);
    g.cyl(WALL,p-Y*.29f,p-Y*.21f,.239f,pitchblack,19);
    for(int j=0;j<4;j++)g.rod(WALL,p-Y*.246f+xz(j*1.57f)*.171f,p+Y*.171f+xz(j*1.57f)*.171f,.021f,pitchblack);
 }
 for(int i=0;i<120;i++){
   float y=bipolar(i*153+1)*4;
   float x=4+bipolar(i*231+8)*6;
   float z=-.9f-rnd(i*781+6)*5.6f;
   float t=g.d.frame;
   V p=v(x+.001f*t+.041f*sinf(t*.052f+i),y-.0031f*t,z);
   float glow=.25f+.67f*sq(sin(i+.024f*t));
   g.orb(LIGHT,p,gray(.006f+.014f*rnd(i*441+48)),rgb(0xfdc58e)*glow,5);
 }
}
void clampBase(Rig g){
 g.box(DECAL,v(-2.25f,-1.26f),v(4.93f,1.756f,2.17f),rgb(0x724129),.066f);
 g.box(DECAL,v(-.55f,-2.58f),v(.961f,1.46f,1.88f),rgb(0x704127),.051f);
 g.box(GRAPHITE,v(.179f,-.539f),v(.18f,.322f,2.203f),iron,.021f);
 g.box(GRAPHITE,v(-.517f,.478f),v(1.267f,.233f,1.46f),iron,.052f);
 g.box(PLATE,v(-.553f,.362f),v(1.373f,.059f,1.339f),rgb(0x86795a),.019f);
 for(float x:{-.091f,-.852f}){
    V c=X*x+Y*.522f;
    g.rod(GRAPHITE,c-Y*1.42f,c+Y*.593f,.138f,iron,20);
    g.cyl(PLATE,c+Y*.052f,c+Y*.13f,.271f,rgb(0x938672),30,-1,true,.013f);
    g.cyl(GRAPHITE,c+Y*.113f,c+Y*.381f,.234f,rgb(0x81755e),6,-1,true,.017f);
    g.hose(PLATE,89,6,[&](float u){return c+xz(u*tau*6)*.129f+Y*(.327f+.251f*u);},.015f,rgb(0x9b8973),X);
    for(int side:{-1,1}){
       float z=side*.711f;
       g.box(GRAPHITE,v(x,-.112f,z),v(.142f,1.37f,.144f),iron,.024f);
       g.rod(PLATE,v(x,.486f,z),v(x,.486f,z+.131f),.102f,rgb(0x917868),16);
       g.rod(GRAPHITE,v(x,.486f,z+.131f),v(x,.486f,z+.147f),.041f,pitchblack,6);
    }
    g.bolt(v(x,-1.231f,1.088f),.172f,rgb(0xbab09b));
 }
 g.box(GRAPHITE,v(-.451f,-1.216f,1.088f),v(1.461f,.486f,.04f),iron,.045f);
}
void timber(Rig g,const Wood& w,int k){
 // Sweep a soft bevel around both long faces of each separate strip.
 float sign=k?-1:1, hi=sign*top, side=depth, length=w.span(k),start=-1.982f;
 V wood=k?rgb(0x944423):rgb(0xc56e31);
 vector<pair<float,float>> edge={
   {sign*.008f,-side+.015f},{sign*.028f,-side},{hi-sign*.035f,-side},{hi,-side+.035f},
   {hi,-side+.103f},{hi,.21f},{hi,side-.081f},{hi,side-.034f},{hi-sign*.032f,side},
   {hi-sign*.127f,side},{sign*.087f,side},{sign*.025f,side},{sign*.008f,side-.016f}};
 int n=edge.size()-1;
 auto wall=[&](float x,float y,float z){
   float e=.99f+.011f*noise2(x*.81f,17*y+3*k);
   return w.pt(x,k,y*e,z);
 };
 for(int j=0;j<n;j++){
   auto [y0,z0]=edge[j];auto [y1,z1]=edge[j+1];
   g.d.grid(DECAL,120,2,[&](float u,float t){
     float x=mix(start,length,u),y=mix(y0,y1,t),z=mix(z0,z1,t);
     float fl=w.broken(x);
     if(j==n-1&&z>0&&!control)y*=1+fl*(.43f+.35f*noise2(x*35,k));
     V ink=wood;
     if(j==2||j==7)ink=ink*1.14f;
     return Vertex{g(wall(x,y,z)),ink,v(x,y,z)};
   });
 }
 // Outer seams and a dark, unstressed glue line
 for(float y:{.074f,.116f,.303f}){
    g.d.grid(DECAL,109,1,[&](float u,float t){
       float x=mix(start,length,u);
       float q=sign*(y+.012f*t+.008f*noise2(x*2,y*42));
       V pos=wall(x,q,side+.002f);
       return Vertex{g(pos),y==.116f?wood*.49f:wood*1.19f,v(x,q,side)};
    });
 }
 // Endgrain and peeled inner surfaces
 for(float x:{start,length})g.d.grid(ETCH,28,12,[&](float u,float t){
   V q=v(x,hi*t,side*(2*u-1));
   return Vertex{g(w.pt(x,k,q.y,q.z)),wood*.85f,q};
 });
 g.d.grid(control?WOOD:CUT,157,41,[&](float u,float t){
   float x=mix(start,length,u),z=side*(2*t-1);
   float b=control?0:w.broken(x)*s(L+.21f,L-.068f,x);
   float split=clamp(w.open(x)*.5f,0.f,.026f);
   float y=sign*(.007f-b*split*(.61f+.54f*noise2(x*3.13f,z*31)));
   V c=mix(rgb(0x522311),bone,b);
   return Vertex{g(w.pt(x,k,y,z)),c,v(x,y,z)};
 });
}
void fracture(Rig g,const Wood& w){
 if(control)return;
 float f=w.f;
 // Long wedges delaminate in clusters along the run of the grain. Paired halves share a jagged edge.
 struct Tear{float x,sweep,grain,limit,width,thick,z;};
 const Tear tears[]={
  {.94f,1.14f,.53f,.29f,.19f,.087f,.443f},
  {1.55f,.73f,.42f,.35f,.112f,.061f,.561f},
  {1.817f,1.75f,.74f,.438f,.163f,.119f,.218f},
  {2.17f,1.334f,.58f,.411f,.226f,.116f,.481f},
  {2.334f,1.147f,.371f,.497f,.087f,.032f,.566f},
  {2.87f,1.727f,.654f,.829f,.254f,.124f,.503f},
  {3.07f,1.42f,.39f,.591f,.096f,.046f,.231f},
  {3.24f,.879f,.42f,.836f,.114f,.061f,.57f},
  {3.39f,1.113f,.47f,1.183f,.142f,.061f,.4f},
  {3.52f,1.918f,.813f,.684f,.138f,.076f,.544f},
  {4.26f,1.118f,.532f,.431f,.171f,.119f,.321f},
  {4.35f,1.532f,.422f,.963f,.104f,.064f,.557f},
  {4.765f,1.097f,.653f,.387f,.224f,.133f,.361f},
  {5.21f,.719f,.463f,.556f,.119f,.063f,.544f}
 };
 int j=-1;
 for(auto [x,L,u0,limit,width,H,z]:tears){
    ++j;
    float q=x+u0*L;
    float amount=w.broken(q);if(amount<=0)continue;
    float gap=w.open(q);
    // Broken bonds never heal during rebound. For a closed joint the loose tips fold flat.
    float snap=max(s(.828f*limit,1.08f*limit,gap),s(77,82,f));
    float remaining=s(.0005f,.115f,gap);
    V p=w.pt(x,0,.008f,z),end=w.pt(x+L,1,-.008f,z);
    V diff=end-p;
    auto sliver=[&](int k,float t,float across,float nt){
       float tooth=.163f*noise2(across*6.141f+j,j*4.111f)+.071f*across;
       float u=k?1+(u0+tooth-1)*t:(u0+tooth)*t;
       float sign=k?1:-1;
       V spine=p+diff*u+Y*(.082f*sinf(u*pi)*bipolar(j+411)*remaining);
       float curl=(.062f+.357f*sq(rnd(343*j+16+k)))*min(gap,.738f*L);
       float turn=sign*curl*t*(.91f+.21f*t);
       float x0=x+L*u;
       V free=w.pt(x0,k,turn-.007f*sign,z);
       V middle=mix(spine,free,snap);
       float h=H*(1-.944f*t)*(1+.195f*noise2(t*5,j+across*2));
       float roll=.314f+.58f*sq(rnd(j*451+23));
       float taper=width*(1-.916f*t);
       middle+=Y*(.618f*nt*h+across*taper*roll)+Z*(.701f*across*taper-nt*h*.28f);
       middle+=Z*(t*remaining*(.067f+.061f*noise2(j*19,2*u)));
       V root=w.pt(x0,k,.011f*sign,z);
       return mix(root,middle,amount*(.247f+.753f*remaining));
    };
    for(int k:{0,1}){
       V col=mix(rgb(0xad612b),bone,.34f+.59f*rnd(267*j+k+4));
       for(int side:{0,1,2,3}){
          g.d.grid(FIBRE,9,7,[&](float t,float v){
             float a=(side<2?v-.5f:(side==2?.5f:-.5f));
             float b=(side<2?(side==0?.5f:-.5f):v-.5f);
             V pos=sliver(k,t,a,b);
             float shade=.996f+.163f*noise2(t*2,j+v*12)+.12f*sin(16*v+j);
             return Vertex{g(pos),col*(shade*(side==3?.669f:1.f)),pos};
          });
       }
       // Fine neighbouring strands follow the same bundle and split into two flexible halves.
       for(int l=0;l<int(2+j%3);l++){
          float seed=j*173+l*73;
          auto thread=[&](float t){
             V o=sliver(k,t,.54f,.41f);
             V arc=v(.041f*bipolar(seed),.119f*bipolar(seed+21),.11f*rnd(seed+37));
             return o+arc*(sinf(pi*t)*remaining);
          };
          g.hose(FIBRE,8,5,thread,.0081f*amount,mix(flax,bone,rnd(seed)),Z,.0036f);
       }
    }
 }
 // Narrow trailing fibres remain taut across the last two clumps and then flick back.
 for(int i=0;i<12;i++){
    float x=2.341f+.227f*bipolar(311*i+8)+(i<7?0:1.43f);
    float x2=x+.489f+.294f*rnd(19*i+51);
    float h=w.open(x),b=w.broken(x),s0=(i<7?.36f:1.08f)+.246f*rnd(713*i);
    if(h<.009f||b<.005f)continue;
    float snap=max(s(.912f*s0,s0,h),s(76,80,f));
    V p=w.pt(x,1,0,.496f+.057f*bipolar(i*333+8));
    V q=w.pt(x2,0,0,.46f+.092f*bipolar(i*55+8));
    V a=mix(p,q,.39f+.26f*rnd(i*227+9));
    for(int k:{0,1}){
       V o=k?q:p;
       V tip=mix(a,o+v(k?-.381f:.331f,(k?-1:1)*min(.087f,h*.33f),.091f),snap);
       g.hose(FIBRE,8,5,[&](float t){
         return mix(o,tip,t)+v(0,.039f*bipolar(i*553+21),.091f*rnd(52*i+6))*sinf(pi*t);
       },b*(.008f+.008f*rnd(17*i+3)),bone,Z,.0027f);
    }
 }
 // Thin chips lie against the substrate, leaving dark spaces between longer bursts.
 for(int j=0;j<107;j++){
   int k=j%2;
   float sign=k?1:-1;
   float x=.13f+rnd(j*792+3)*(w.span(k)-.32f);
   float b=w.broken(x);if(b<.0001f)continue;
   float z=depth*(.997f-.361f*sq(rnd(795*j)));
   float gap=w.open(x);
   float length=min(.092f+.912f*sq(rnd(61*j+19)),w.span(k)-x+.071f*rnd(j-49));
   float lift=min(.013f+.123f*pow4(rnd(173*j+2)),gap*.391f+.012f);
   float width=(.021f+.081f*sq(rnd(313*j)))*b;
   V col=mix(rgb(0xc28244),bone,.19f+.74f*rnd(23*j+11));
   g.d.grid(FIBRE,6,4,[&](float t,float u){
     float time=t*(.812f+.165f*noise2(u*9,j*2));
     float h=sign*(lift*sq(t)-.006f)+(u-.5f)*width*(1-.954f*t);
     V pos=w.pt(x+length*time,k,h,z+.071f*(u-.5f)+.114f*t*bipolar(88*j+7));
     return Vertex{g(pos),col*(.72f+.46f*u),pos};
   });
 }
 // Detached splinters are launched at rupture and again at the slap.
 for(int j=0;j<111;j++){
    int k=j%2;
    float b=rnd(21*j+683),x=.31f+5.68f*b;
    float start=k?94.36f+2*rnd(172*j):mix(79.f,42.f,powf(b,1.44f))+5*rnd(j*78);
    float t=f-start;
    if(t<0||t>52)continue;
    float z=depth*(.38f+.741f*rnd(j*81));
    float y=k?0:mix(-.031f,-1.36f,b*b);
    V a=v(x,y,z);
    V speed=v(bipolar(17*j+7)*.047f,(k?.086f:.021f)+.073f*bipolar(89*j+5),.071f*rnd(j*42+8));
    V p=a+speed*t-Y*(.00342f*sq(t));
    float r=.012f+.123f*pow4(rnd(411*j+8));
    float strength=pulse(0,2,36,52,t);
    if(strength>.001f){
       Rig piece=g.at(p,rz(j*.13f+t*.22f)*ry(j*.34f-.17f*t));
       V col=mix(rgb(0xc77c2d),bone,.46f+.527f*rnd(j*48));
       piece.cyl(FIBRE,O,X*(r*strength),(.003f+r*.133f)*strength,col,4,.001f);
    }
 }
}
void cable(Rig g,const Wood& w){
 float slip=s(65,89,w.f),t=max(0.f,w.f-88);
 if(t>15)return;
 float x=L+.036f+.218f*slip;
 float z=depth+.119f;
 V corner=w.pt(x,1,.106f);
 if(t>0)corner=v(6.181f+.064f*t,-2.165f-.059f*t-.015f*t*t,0);
 // A three-strand sling follows a round-edged saddle then falls free off the exposed lip.
 auto axis=[&](float u){
   float a=u*2-1;
   if(abs(a)<.236f)return corner+Z*(z*a/.236f*.81f);
   float q=abs(a)-.236f;
   float theta=pi*.5f*sat(q/.044f);
   V p=corner+Z*(copysignf(z*(.81f+.19f*sinf(theta)),a))-Y*(.129f*(1-cosf(theta)));
   float d=max(0.f,q-.044f);
   return p+v(.151f*d,-5.761f*d,-copysignf(.72f*sat(d/.62f),a));
 };
 for(int strand=0;strand<3;strand++){
   float off=strand*tau/3;
   auto yarn=[&](float u,float r,float delta){
     V t=norm(axis(u+.0002f)-axis(u-.0002f));
     float a=off+u*tau*17+delta;
     return axis(u)+norm(cross(t,X))*(r*cosf(a))+X*(r*sinf(a));
   };
   g.hose(PRESSED,233,9,[&](float u){return yarn(u,.052f,0);},.057f,strand?rgb(0xb1894b):rgb(0x9f6d37),X);
   for(int z=0;z<3;z++)g.hose(PRESSED,174,4,[&](float u){return yarn(u,.108f,.31f*(z-1));},.0067f,z?rgb(0xd7a66d):rgb(0x6f421f),X);
 }
}
}
void split(Stage& d){
 using namespace ply;
 static Bend b;
 float f=d.frame;
 Wood w{b.frame(int(f)),f};
 float peel=s(29,76,f),end=s(91,143,f),release=s(84,102,f);
 V target=v(5.171f-2.009f*peel-.578f*end,-.199f-.817f*s(1,38,f)+.194f*peel+.822f*release,.13f);
 V eye=target+v(4.196f-5.871f*peel+1.144f*end,1.438f-1.931f*peel+1.348f*end,9.33f+2.416f*peel-2.931f*end);
 target+=v(.054f*spring(f-95,.113f,.811f),.103f*spring(f-95,.136f,.737f),0);
 float width=4.835f+3.739f*peel-2.436f*end;
 d.view(eye,target,width,v(5.241f-1.93f*peel-.522f*end,target.y,.436f),65.61f-11.413f*peel,.072f-.154f*peel+.048f*end);
 d.keep=.432f;d.sun(v(-.39f,.824f,.521f),target,10);
 d.sky=rgb(0x9ac1e4);d.ground=rgb(0xc77244);d.fogColour=rgb(0x304855);
 d.key={1.201f,.783f,.483f};d.ambient=.271f;d.fill=.083f;d.edge={.171f,.672f,.93f};
 d.grain=2.22f;d.fogStart=.43f;d.fogEnd=8;d.fogAmount=.441f;
 d.bloom=.137f;d.vignette=.817f;d.softness=.068f;d.exposure=1.018f;d.aoStrength=1.163f;
 Rig g{d};shop(g);clampBase(g);timber(g,w,0);timber(g,w,1);fracture(g,w);cable(g,w);
}
