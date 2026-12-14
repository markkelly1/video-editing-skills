#pragma once
namespace Freight {
enum{ROAD=101,HAUL,BIN,CAB,MARKS,WIN,SIGN};
const V orange=rgb(0xff6d0d),yellow=rgb(0xffb824),black=rgb(0x14162a),rubber=rgb(0x151a2c),blue=rgb(0x1546bb),ice=rgb(0x67b5ff),navy=rgb(0x0b2150),silver=rgb(0xc7def3),white=rgb(0xfffbea);
struct Travel{float rise,x,crate,move;};
Travel lift(float f){
 float stop=smooth5(-12,57,f),down=smooth5(28,76,f);
 float rise=1.43f*(1-down)+.105f*sin(f*.12f)*(1-stop);
 float slide=s(76,105,f)*3.04f+sq(pos(f-112))*.0049f;
 return {rise,1.93f+2.45f*(1-stop)+slide,-.51f+2.45f*(1-stop),slide};
}
constexpr V lockEye{0,15.f,7.65f},lockAim{0,.93f,0};
V letterSpace(V p){
 static M axis=orient(lockEye-lockAim);
 V q=axis.inv(p-lockEye);return -len(lockEye-lockAim)*q/q.z;
}
float arrow(V p){
 V q=letterSpace(p);float x=q.x,y=abs(q.y);
 if(control)return ink(abs(frac(.39f*x+.17f*q.y)-.5f)-.124f,.004f);
 // Fold a single arrow over roofs, crate rails and the marked court.
 float stem=max(max(-4.98f-x,x+.79f),y-.66f);
 float head=max(-1.07f-x,(x-1.92f)+y*1.05f);
 return ink(min(head,stem),.011f);
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==ROAD||m==BIN||m==HAUL){
  V local=p;
  if(m==ROAD){
   float grit=noise2(p.x*74,p.z*74),stain=noise2(p.x*2,p.z*2);
   
   c=blue*(.93f+.049f*stain+.093f*grit);
   float tile=min(abs(frac((p.x+.5f)/4)-.5f),abs(frac((p.z+.23f)/4)-.5f));
   c=c*(1-.36f*ink(tile-.0021f,.0015f));
   float tracks=abs(abs(p.z+.01f)-.59f);
   c=mix(c,navy,s(.18f,.06f,tracks)*(.16f+.055f*stain));
   if(abs(p.z)>3.81f&&abs(p.z)<4.25f)c=mix(c,ice,.62f*ink(abs(frac((p.x+p.z)*1.8f)-.5f)-.16f,.02f));
   if(abs(abs(p.z)-1.47f)<.038f&&p.x<3.2f)c=mix(c,ice,.68f);
   if(p.x>3.2f&&abs(p.z)>1.49f)c=mix(c,rgb(0x216cc5),.72f);
   if(abs(p.x-3.29f)<.04f&&abs(p.z)>1.45f&&abs(p.z)<4.28f)c=ice;
   if(abs(p.z)>.85f&&abs(p.z)<1.03f&&p.x>2.1f&&frac(p.x*1.94f)<.25f)c=yellow;
   c=c*(1-.29f*gauss((abs(p.z)-2.55f)/1.16f)*s(3.8f,2.5f,abs(p.x+.84f)));
   Travel l=lift(d.frame);
   c=c*(1-.42f*gauss(p.z/.91f)*gauss((p.x-l.x)/1.44f));
   c=c*(1-.38f*gauss(p.z/1.f)*gauss((p.x-l.crate)/1.07f)*s(1.31f,0,l.rise));
  }else if(m==BIN){
   Travel l=lift(d.frame);local=local-V{l.crate+.51f,l.rise,0};
   c=c*(1+.036f*noise2(local.x*18.f,local.z*67.f));
  }
  float mask=arrow(local);
  if(m==ROAD && !control && mask>.01f){
   V q=letterSpace(p);
   float v=q.y;
   if(v<.994f&&v>-.999f&&abs(q.x+.52f)<.86f)mask=0;
  }
  if(mask>.01f){
   V res=d.base(m,p,n,e,c,uv,x,y,z);
   V mark=d.base(m,p,n,e,white,uv,x,y,z);
   return mix(res,mix(mark*(.926f+.031f*noise2(local.x*69.f,local.z*69.f)),white,.38f),mask);
  }
 }
 if(m==WIN){
  V r=reflect(-e,n);
  return (mix(navy,ice,s(-.43f,.95f,r.y))*(.35f+.22f*s(.14f,.2f,r.y))+
    V{.68f,.8f,1}*(17.f+31.f*s(.6f,.91f,abs(r.y))+.15f*max(0.f,dot(r,d.lamp))))*d.ao(x,y,n,z);
 }
 if(m==MARKS)c=mix(black,yellow,ink(frac((uv.x+uv.z+uv.y)*3)-.5f,.035f));
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void tyre(Local b,V p,float r,float a,float sign,V col){
 Local w=b.child(p,rz(a));
 float t=r*.32f;
 w.rod(-Z*t,Z*t,r*.98f,rubber,RUBBER,28);
 w.ring(O,r*.79f,r*.22f,rubber,RUBBER,{},32);
 w.rod(O,Z*(sign*(t+.012f)),r*.655f,col,STEEL,24);
 w.ring(Z*(sign*t),r*.52f,r*.052f,silver,STEEL);
 w.rod(Z*(sign*t),Z*(sign*t*1.32f),r*.24f,navy,GLAZE,16);
 for(int i=0;i<6;i++)w.rod(xy(i*tau/6)*(.4f*r)+Z*(sign*t),xy(i*tau/6)*(.4f*r)+Z*(sign*(t+.027f)),r*.044f,white,STEEL,6);
}
void van(Local v){
 V paint=rgb(0x10319e);
 v.box({0,.45f,0},{5.66f,.44f,1.85f},navy,.11f);
 v.box({.8f,1.16f,0},{4.16f,1.67f,2.005f},paint,.13f,HAUL);
 v.box({.8f,2.f,0},{4.08f,.14f,1.96f},blue,.08f,HAUL);
 for(int k=-4;k<=4;k++)v.box({.84f,2.071f,k*.175f},{3.63f,.035f,.063f},rgb(0x1f56cd),.015f,HAUL);
 v.box({-2.f,.74f,0},{2.19f,.81f,1.965f},blue,.12f,HAUL);
 v.box({-1.97f,1.4f,0},{1.49f,.99f,1.89f},black,.12f,WIN);
 v.box({-2.71f,1.48f,0},{.13f,.91f,1.805f},black,.04f,WIN,rz(-.34f));
 v.box({-1.89f,1.93f,0},{1.48f,.16f,1.945f},paint,.085f,HAUL);
 v.box({-2.96f,.565f,0},{.32f,.28f,2.01f},navy,.07f);
 v.box({-3.106f,.72f,0},{.046f,.369f,1.22f},black,.018f);
 for(int i=0;i<4;i++)v.box({-3.134f,.62f+i*.072f,0},{.025f,.016f,1.04f},silver,.002f,STEEL);
 for(float k:{-1.f,1.f}){
  v.box({-3.08f,.875f,.792f*k},{.16f,.25f,.347f},white,.04f,GLAZE);
  v.box({-2.958f,.756f,.95f*k},{.18f,.12f,.12f},orange,.032f,GLAZE);
  v.beam({-2.89f,1.f,.88f*k},{-2.56f,1.9f,.883f*k},.087f,.076f,paint,.02f,HAUL);
  v.box({-1.34f,1.46f,.933f*k},{.26f,1.f,.124f},paint,.034f,HAUL);
  v.bar({-2.68f,1.28f,.83f*k},{-2.6f,1.33f,1.083f*k},.028f,black);
  v.box({-2.57f,1.39f,1.108f*k},{.14f,.29f,.155f},black,.05f);
  v.box({-1.67f,1.11f,.985f*k},{.268f,.07f,.035f},navy,.012f);
  v.box({.834f,1.592f,1.005f*k},{3.78f,.05f,.018f},ice,.004f,HAUL);
  for(int j=0;j<5;j++)v.box({1.74f+j*.176f,1.222f,1.006f*k},{.084f,.4f,.015f},ice,0,HAUL,rz(.37f));
  v.box({.79f,1.898f,.974f*k},{3.89f,.065f,.09f},navy,.018f,HAUL);
  v.box({2.864f,1.23f,.897f*k},{.07f,.33f,.126f},rgb(0xf25020),.03f,GLAZE);
  for(float a:{-2.08f,1.89f})tyre(v,{a,.44f,.899f*k},.456f,.22f,k,silver);
  v.box({2.888f,1.17f,.433f*k},{.06f,1.34f,.82f},blue,.032f,HAUL);
  v.box({2.927f,1.17f,.155f*k},{.024f,.76f,.034f},silver,.012f,STEEL);
 }
}
void package(Stage&d,Travel a){
 Local b{d,{a.crate,a.rise,0}};
 V plank=rgb(0x133491),trim=rgb(0x2b66df);
 for(float t:{-.934f,0.f,.934f})b.box({.0f,.119f,t},{1.83f,.234f,.13f},navy,.022f,BIN);
 b.box({0,.82f,0},{1.83f,1.25f,2.07f},plank,.049f,BIN);
 for(int i=-4;i<=4;i++)b.box({0,1.455f,i*.21f},{1.806f,.06f,.204f},blue,.009f,BIN);
 for(float k:{-1.f,1.f}){
  b.box({k*.86f,1.477f,0},{.123f,.105f,2.12f},trim,.02f,BIN);
  b.box({0,1.475f,k*.998f},{1.88f,.101f,.125f},trim,.021f,BIN);
  b.box({0,.255f,k*.998f},{1.88f,.101f,.125f},trim,.021f,BIN);
  b.box({0,1.484f,k*.614f},{1.86f,.052f,.049f},navy,.006f,BIN);
  for(float j:{-1.f,1.f}){
   b.box({k*.87f,.85f,j*1.017f},{.141f,1.29f,.127f},trim,.013f,BIN);
   b.rod({k*.887f,1.53f,j*.819f},{k*.887f,1.541f,j*.819f},.025f,silver,STEEL,6);
  }
  b.beam({-.82f,.27f,1.048f*k},{.82f,1.4f,1.048f*k},.05f,.106f,trim,.012f,BIN);
  b.box({-.41f,1.102f,k*1.052f},{.356f,.266f,.016f},yellow,.006f);
  for(int i=0;i<5;i++)b.box({-.495f+.045f*i,1.084f,k*1.064f},{.023f,.096f,.013f},black);
 }
}
void tractor(Stage&d,Travel a){
 Local b{d,X*a.x};
 b.box({.064f,.492f,0},{2.31f,.448f,1.424f},black,.138f);
 b.box({.58f,.817f,0},{1.36f,.863f,1.452f},orange,.211f,GLAZE);
 b.box({.936f,1.295f,0},{.629f,.3f,1.38f},orange,.124f,GLAZE);
 for(int i=-3;i<=3;i++)b.box({.986f,1.444f,i*.15f},{.286f,.027f,.062f},black,.011f);
 b.box({1.245f,.733f,0},{.091f,.27f,1.22f},yellow,.04f,MARKS);
 b.box({.21f,1.11f,0},{.67f,.191f,.855f},black,.051f);
 b.box({.515f,1.368f,0},{.175f,.63f,.749f},black,.081f);
 b.bar({-.634f,.77f,0},{-.464f,1.343f,0},.058f,black);
 b.ring({-.464f,1.353f,0},.234f,.027f,black,MATTE,rx(1.57f)*ry(.225f));
 // Driver crouched under open-sided cage, helmet tucks towards load at contact.
 Local seat=b.child({.127f,1.128f,0},rz(.145f+.1f*gauss((d.frame-68)/11.f)));
 seat.ell({0,.21f,0},{.201f,.324f,.319f},navy,CLOTH);
 seat.ell({-.027f,.611f,0},{.18f,.228f,.188f},rgb(0x87422c),HIDE);
 seat.ell({-.051f,.756f,0},{.234f,.18f,.234f},yellow,GLAZE);
 seat.ell({-.108f,.697f,0},{.277f,.031f,.254f},yellow);
 for(float j:{-1.f,1.f}){
  seat.path({{0,.38f,j*.242f},{-.261f,.15f,j*.315f},{-.596f,.216f,.166f*j}},.081f,blue,CLOTH);
  seat.ell({-.596f,.21f,.166f*j},{.084f,.084f,.062f},yellow);
  b.box({-.738f,.812f,j*.589f},{.804f,.241f,.356f},orange,.082f);
  b.box({.659f,.919f,.716f*j},{.4f,.25f,.021f},yellow,.009f);
  tyre(b,{-.799f,.401f,j*.652f},.409f,-a.x/.409f,j,orange);
  tyre(b,{.846f,.324f,j*.652f},.326f,-a.x/.326f,j,orange);
  b.beam({.622f,1.01f,.616f*j},{.49f,2.198f,.616f*j},.082f,.091f,black,.018f);
  b.beam({-.822f,.93f,.635f*j},{-.679f,2.198f,.631f*j},.081f,.086f,black,.018f);
  b.box({-.083f,2.188f,.631f*j},{1.35f,.115f,.107f},black,.018f);
  b.box({-1.143f,1.334f,j*.542f},{.149f,2.544f,.151f},black,.023f);
  b.rod({-1.142f,.47f,j*.36f},{-1.142f,2.57f,j*.36f},.059f,silver,STEEL,14);
  float fy=a.rise-.045f*s(74,81,d.frame);
  b.box({-1.289f,fy+.577f,j*.445f},{.103f,.92f,.151f},navy,.012f);
  b.box({-2.027f,fy+.134f,j*.445f},{1.52f,.102f,.168f},rgb(0x859ab2),.018f,STEEL);
 }
 b.box({-1.145f,2.578f,0},{.19f,.132f,1.292f},black,.016f);
 b.box({-1.277f,a.rise+.901f,0},{.16f,.175f,1.379f},yellow,.019f,MARKS);
 for(int j=-2;j<=2;j++)b.box({-.09f,2.197f,.25f*j},{1.35f,.092f,.091f},yellow,.024f);
 b.box({.316f,2.242f,0},{.67f,.12f,1.369f},orange,.051f,GLAZE);
 b.rod({.486f,2.284f,-.443f},{.486f,2.408f,-.443f},.12f,black);
 b.ell({.486f,2.433f,-.443f},{.1f,.114f,.11f},orange+V{180,99,27}*(.5f+.5f*sinf(.48f*d.frame)),LAMP);
}
void set(Stage&d){
 Travel l=lift(d.frame);float t=smooth5(-5,83,d.frame),leave=smooth5(107,152,d.frame);
 V target=mix(V{1.81f,1.51f,0},lockAim,t)+V{8.05f,.29f,-.1f}*leave;
 V eye=mix(V{-4.2f,4.91f,7.31f},lockEye,t)+V{14.05f,-8.3f,1.24f}*leave;
 d.view(eye,target,mix(10.39f,13.18f,t)-1.57f*leave,target,23.f,.118f*(1-t)-.068f*leave);
 d.sun({-1.165f,1.f,-.632f},O,23.f);
 d.ambient=.304f;d.fill=.112f;d.key={1.165f,1.096f,1.06f};d.edge={.36f,.56f,.68f};
 d.sky=rgb(0xa1c9ff);d.ground=rgb(0x4968d3);d.keep=1.63f;d.fogAmount=.14f;
 d.exposure=1.056f;d.softness=.023f;d.bloom=.062f;d.grain=1.87f;d.vignette=.388f;
 Local site{d};
 d.grid(ROAD,13,13,[&](float u,float v){return Vertex{{u*58-15,0,v*32-16},blue,O,Y};});
 for(float j:{-1.f,1.f}){
  van({d,{j>0?-.924f:-.255f,.0f,j*2.589f},ry(j>0?pi:0)});
  site.box({0,.105f,4.678f*j},{26,.285f,.45f},ice,.062f);
  for(int i=-16;i<=22;i++){
   site.box({i*.592f,.25f,4.672f*j},{.557f,.079f,.385f},(i&1)?navy:yellow,.016f);
  }
  for(int i=-6;i<=8;i++){
   site.rod({i*1.49f,.0f,4.648f*j},{i*1.49f,1.093f,4.648f*j},.068f,orange);
   site.rod({i*1.49f,.25f,4.648f*j},{i*1.49f,.435f,4.648f*j},.095f,black);
  }
  site.bar({-11,1.1f,j*4.648f},{15,1.1f,j*4.648f},.059f,yellow);
 }
 for(int i=0;i<48;i++){
  float x=-11+i*.82f;
  site.box({x,2.49f,-6.33f},{.816f,5,.41f},i%3?blue:navy,.024f);
  site.box({x,.873f,-6.01f},{.497f,1.64f,.696f},navy,.073f);
  site.box({x,.81f,-5.648f},{.403f,.39f,.081f},orange,.013f,MARKS);
 }
 for(int i=0;i<9;i++){
  float a=i*1.18f+3.901f;
  site.box({a,.012f,2.44f},{.414f,.019f,1.37f},ice,.003f);
  site.box({a,.01f,-2.66f},{.158f,.019f,2.24f},navy,.003f,MATTE,ry(-.501f));
 }
 for(int i=0;i<4;i++){
  Local curb{d,{7.4f+i*1.4f,.0f,-3.32f}};
  curb.box({0,.616f,0},{1.23f,1.23f,1.25f},navy,.04f);
  for(int j=0;j<7;j++)curb.box({j*.168f-.51f,.625f,.622f},{.161f,1.174f,.061f},blue,.02f);
  for(float k:{-1.f,1.f}){
   curb.box({k*.36f,.662f,.658f},{.061f,1.171f,.053f},yellow,.006f);
   curb.box({k*.36f,1.237f,0},{.061f,.05f,1.345f},yellow,.008f);
  }
 }
 package(d,l);tractor(d,l);
}
}
