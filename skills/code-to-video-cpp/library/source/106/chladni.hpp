#pragma once
#include "modes.hpp"
namespace cymatic{
enum{BLUED=100, GRAIN, FELT};
const V liquorice=rgb(0x151a26),champagne=rgb(0xf3b25b),coated=rgb(0xed3d12),steel=rgb(0xb5cadb);
V light(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 float l=sat(dot(n,d.lamp)),nv=sat(dot(eye,n));
 float sh=d.shade(p,n);
 if(m==GRAIN){
    float ref=pow8(sat(dot(n,norm(d.lamp+eye))));
    float glow=sat(.67f+.22f*n.y-.17f*n.x);
    return col*(.41f+glow*(.28f+.41f*sh)+.46f*sh*l)+v(110,126,132)*ref*sh+v(71,61,39)*pow4(1-nv);
 }
 float ao=d.ao(x,y,n,z);
 if(m==FELT){
    float fiber=noise2(65*p.x,145*p.z);
    float edge=noise2(p.x*5,p.z*7);
    float peak=sin(3.8*p.z+.26*p.x+edge*.33f);
    float weight=ao*(.75f+.13f*sh+.16f*edge+.11f*fiber+.081f*peak);
    return col*weight+rgb(0x5e7681)*sq(1-nv)*.38f;
 }
 float brush=noise2(p.x*2.2f,p.z*151);
 float deep=noise2(p.x*4,p.z*33);
 float oil=noise2(p.x*.67f,p.z*.67f);
 float spec=bell((p.x+.53f*p.z-1.23f+.17f*oil)*.57f);
 float warm=bell((p.x+.79f*p.z+2.23f)*1.67f);
 float graze=pow4(1-nv);
 V r=reflect(-eye,n);
 V glow=v(8,26,47)+v(14,21,37)*spec+v(22,13,6)*warm;
 V c=glow*(.89f+.16f*oil+.127f*brush+.074f*deep);
 c+=strip(r,d.sky,d.ground,.25f)*(.028f+.21f*graze);
 float a=R-max(abs(p.x),abs(p.z));
 float pin=(s(.012f,.0008f,abs(a-.032f))+.58f*s(.008f,.001f,abs(a-.054f)));
 c+=v(166,186,200)*(pin*.55f);
 return c*(.52f+.48f*ao)*(.57f+.43f*sh);
}
void grains(Stage& d){
 static Demo sim;
 const auto& sand=sim.frame(int(d.frame));
 int seed=13;
 for(const auto& p:sand){
    seed+=751;
    int i=d.verts.size();
    V pt={R*p.x,p.h+plate(p.x,p.z,d.frame)+.7f*p.r,R*p.z};
    float h=p.r*(.65f+.48f*rnd(seed+1));
    V a=xz(p.angle),b=v(-a.z,0,a.x);
    V col=mix(rgb(0xe28c21),rgb(0xffe69a),rnd(seed+3));
    float tilt=bipolar(seed+9);
    auto put=[&](V offset,V n,float scale){
       d.verts.push_back({pt+offset,col*scale,{},n});
    };
    put(Y*h+a*(tilt*p.r*.4f),norm(Y+a*tilt*.59f),1.09f);
    put(-Y*h*.839f,-Y,.73f);
    put(a*(p.r*1.18f),a,1.f);
    put(b*(p.r*.87f)+Y*(.24f*h*tilt),b,.87f);
    put(-a*p.r,-a,.969f);
    put(-b*p.r,-b,.94f);
    for(int k=0;k<4;k++){
       d.faces.push_back({i,i+2+k,i+2+(k+1)%4,GRAIN});
       d.faces.push_back({i+1,i+2+k,i+2+(k+1)%4,GRAIN});
    }
 }
}
void resonator(Rig g,float f){
 auto position=[&](float x,float z,float dh=0){return v(R*x,plate(x,z,f)+dh,R*z);};
 g.d.grid(BLUED,72,72,[&](float u,float w){
   V p=position(2*u-1,2*w-1);
   return Vertex{p,steel,p};
 });
 for(int j:{-1,1})for(int k:{0,1}){
   g.d.grid(STEEL,66,2,[&](float u,float w){
     float r=(1-.002f*abs(w-.5f))*j;
     V p=position(k?2*u-1:r,k?r:2*u-1,-.068f*w);
     return Vertex{p,steel,p};
   });
 }
 g.lathe(STEEL,O,{{.168f,-.075f},{.169f,-.132f},{.127f,-.16f},{.103f,-1.16f}},steel);
 g.lathe(BRASS,O,{{.107f,-.16f},{.197f,-.169f},{.196f,-.211f},{.12f,-.232f}},champagne);
 g.box(PAINT,{-.43f,-1.31,0},{5.28f,.15f,5.21f},liquorice,.048f);
 for(int k:{-1,1}){
    g.box(PLATE,{-.43f,-1.214f,k*2.43f},{5.21f,.052f,.27f},steel,.021f);
    for(int i=-3;i<=3;i++)g.bolt({.713f*i-.43f,-1.18f,k*2.43f},.041f,steel,Y);
 }
}
void clampHead(Rig g,float f){
 for(float x:{-3.13f,-2.74f}){
    g.cyl(STEEL,{x,-.64f,-2.57f},{x,-.64f,2.57f},.091f,steel);
 }
 g.cyl(BRASS,{-2.938f,-.49f,-2.52f},{-2.938f,-.49f,2.52f},.057f,champagne);
 g.hose(BRASS,900,6,[&](float u){
   return v(-2.938f,-.49f,-2.52f+5.04f*u)+xy(tau*(u*84-26.f*s(60,83,f)))*.058f;
 },.013f,champagne);
 for(float z:{-2.41f,2.41f}){
    g.box(PAINT,{-2.935f,-.92f,z},{.813f,.821f,.239f},rgb(0x233955),.049f);
    for(float x:{-3.17f,-2.7f})g.bolt({x,-.504f,z},.063f,steel,Y);
    g.box(PLATE,{-2.935f,-.515f,z},{.341f,.214f,.23f},steel,.041f);
 }
 float h=pulse(58,64,81,86,f);
 float z=-1.52f+1.52f*s(64,81,f)+.027f*spring(f-81,.42f,1.13f);
 g.p=g(Z*z);
 g.box(PLATE,{-2.939f,-.58f,0},{.677f,.32f,.743f},steel,.064f);
 g.box(PAINT,{-2.848f,-.028f,0},{.47f,.949f,.579f},coated,.093f);
 g.box(PAINT,{-2.652f,-.197f,0},{.947f,.185f,.427f},coated,.061f);
 g.box(PAINT,{-2.627f,.383f,0},{.877f,.203f,.443f},coated,.069f);
 g.cyl(RUBBER,{-2.244f,-.141f,0},{-2.244f,-.066f,0},.097f,liquorice);
 Rig screw=g.at(v(-2.244f,h*.159f,0),ry(h*tau*1.761f));
 screw.cyl(STEEL,Y*.069f,Y*.625f,.055f,steel);
 screw.lathe(BRASS,O,{{0,.63f},{.143f,.63f},{.177f,.661f},{.177f,.781f},{.15f,.81f},{0,.81f}},champagne);
 screw.lathe(STEEL,O,{{.079f,.09f},{.128f,.052f},{.128f,.021f},{.117f,.014f}},steel);
 screw.cyl(RUBBER,Y*.018f,O,.108f,liquorice);
 for(int j=0;j<39;j++){
    V p=xz(tau*j/39)*.177f;
    screw.rod(BRASS,p+Y*.665f,p+Y*.777f,.0086f,champagne,5);
 }
 screw.bolt(Y*.812f,.053f,steel,Y);
 g.box(PAINT,{-2.891f,.439f,0},{.34f,.045f,.291f},rgb(0xb22f11),.019f);
 for(float i:{-.086f,.086f})g.bolt({-2.894f,.472f,i},.041f,steel,Y);
}
void bow(Rig base,float f){
 float pull=.907f*cosf(.081f*f+.24f);
 float r=.022f+.139f*(1-pulse(0,5,136,143,f));
 float ang=-.284f+.047f*sin(f*.073f);
 V a=v(1,0,0),b=v(0,-sinf(ang),cosf(ang));
 Rig g=base.at(v(R+r,.025f,.19f)+b*pull,M{a,b,cross(a,b)});
 // A spread of horsehair follows the plate edge. The stick narrows into a carved head.
 for(int j=0;j<17;j++){
    float t=j/16.f;
    g.hose(FIBRE,21,5,[&](float u){
      float y=(u-.5f)*5.56f;
      return v(-.019f*pulse(0,5,136,143,f)*bell((y+pull)*1.71f)+.0029f*sin(4*u+j*2),y,(t-.5f)*.109f);
    },.0058f,mix(rgb(0xd9ab66),rgb(0xffefd1),rnd(13*j)));
 }
 g.ribbon(WOOD,49,9,[&](float t){
    float r=mix(.052f,.026f,t);
    V p=v(.345f-.198f*sin(pi*t*.96f),-3.53f+6.31f*t,.013f*sinf(3*pi*t));
    return pair{p,gray(r)};
 },rgb(0xa43a10));
 g.box(WOOD,{.169f,2.758f,0},{.36f,.147f,.14f},rgb(0xaa3d17),.037f,rz(.21f));
 g.box(CUT,{.007f,2.757f,0},{.023f,.149f,.147f},rgb(0xdac28b),.01f);
 g.box(GRAPHITE,{.152f,-2.928f,0},{.345f,.447f,.152f},liquorice,.048f);
 g.box(BRASS,{.078f,-2.716f,0},{.174f,.097f,.166f},champagne,.024f);
 g.cyl(BRASS,{.345f,-3.61f,0},{.345f,-3.372f,0},.067f,champagne);
 for(int i=0;i<35;i++){
    float t=.15f+.00199f*i;
    V q=v(.345f-.198f*sin(pi*t*.96f),-3.53f+6.31f*t,.01f);
    g.sweep(i==0||i==34?BRASS:STEEL,q,X,Z,.056f,.008f,i==0||i==34?champagne:steel,12,5);
 }
 g.cyl(PORCELAIN,{.154f,-2.939f,-.081f},{.154f,-2.939f,.081f},.057f,rgb(0xe9dfbb));
}
void support(Rig g){
 g.box(FELT,{0,-1.558f,0},{34,.12f,34},rgb(0x233642));
 for(float x:{-3.86f,3.86f}){
    g.box(WOOD,{x,-1.376f,.13f},{.219f,.22f,8.44f},rgb(0x753b27),.037f);
    for(int i:{-1,1}){
       g.box(BRASS,{x,-1.28f,i*2.36f},{.233f,.095f,.584f},champagne,.026f);
       for(int k:{-1,1})g.bolt({x,-1.23f,i*2.36f+k*.171f},.044f,champagne,Y);
    }
 }
 for(int i=0;i<11;i++){
    float r=.127f+.058f*rnd(i*13+4);
    float x=4.37f+.327f*bipolar(i*67);
    float z=-2.6f+.521f*i;
    Rig k=g.at({x,-1.49f,z});
    k.lathe(BRASS,O,{{r,0},{r,r*.43f},{r*.87f,r*.51f},{r*.39f,r*.53f},{r*.32f,r*.87f},{.47f*r,r},{.49f*r,r*1.31f},{.38f*r,r*1.42f},{0,r*1.42f}},champagne,24);
    k.sweep(PLATE,{0,r*.44f,0},X,Z,r,.012f,steel,24);
 }
 for(float x:{-4.7f,-4.64f,-4.57f,-4.36f}){
    g.hose(x< -4.5f?RUBBER:COPPER,64,8,[&](float t){
       return v(x-.425f*sinf(t*6+x*2),-1.44f+.062f*sinf(t*17-42*x),-8+16*t);
    },.036f,x< -4.5f?rgb(0x0b0c0e):rgb(0xd14b2a));
 }
}
} // namespace cymatic
void chladni(Stage& d){
 using namespace cymatic;
 d.method=light;
 float f=d.frame;
 float lift=s(-3,50,f);
 float drop=s(116,161,f);
 float tilt=mix(.238f,1.424f,lift)-.199f*drop;
 float pan= -.221f*(1-lift)+.053f*s(0,144,f);
 V at=mix(v(.76f,0,.51f),v(-.097f,0,0),lift);
 V eye=at+v(sinf(pan)*cosf(tilt),sinf(tilt),cosf(pan)*cosf(tilt))*mix(5.61f,13.44f,lift);
 float width=mix(2.67f,9.15f,lift)-.31f*drop;
 d.view(eye,at,width,at,mix(47.f,12.f,lift),-.078f*(1-lift)-.042f*s(26,125,f));
 d.keep=mix(.096f,.77f,lift);d.sun(v(-.693f,.727f,-.42f),O,8.59f);
 d.key={1.29f,1.055f,.786f};d.sky=rgb(0x7992bb);d.ground=rgb(0x58463b);
 d.fill=.12f;d.ambient=.254f;d.edge={.703f,.428f,.219f};
 d.grain=2.3f;d.bloom=.046f;d.vignette=.599f;d.softness=.053f;
 Rig g{d};support(g);resonator(g,f);clampHead(g,f);bow(g,f);grains(d);
}
