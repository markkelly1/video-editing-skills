#pragma once
namespace bake {
V golden=rgb(0xe2973e),butter=rgb(0xffda98),sugar=rgb(0xffebc2),cinnamon=rgb(0x99421a),currant=rgb(0x26120d),raisin=rgb(0x4a1c13);
float ringdown(float t){return sinf(t*.59f)*expf(-max(0.f,t)*.146f);}
constexpr float firstBake=8,secondBake=64;
struct Rise{
 float f,heat,bake,alert,ears[2],r,dir,xlen,height,depth,lift,nuzzle,open,lean;
 V pos;
 M B;
 bool small;
 Rise(float frame,bool tiny):f(frame),small(tiny){
   float k=tiny?secondBake:firstBake;
   float a=f-k;
   r=tiny?.553f:1;dir=tiny?-1:1;
   heat=s(-1,65,a);bake=s(-8,76,a);
   float spring=ringdown(a-46)*s(44,47,a);
   float shiver=sin(a*1.4f)*pulse(20,31,39,49,a);
   alert=s(31,42,a);
   ears[0]=s(25,32,a)+.24f*ringdown(a-32)*s(31,32,a);
   ears[1]=s(39,46,a)+.351f*ringdown(a-46)*s(45,46,a);
   nuzzle=s(115,131,f);
   lean=s(60,86,f)*s(112,101,f)*(tiny?0:1);
   float content=tiny?s(131,135,f):s(129,134,f);
   open=alert*(1-content)*(1-(tiny?0.f:pulse(54,57,59,62,a)));
   float inflate=.58f+.42f*heat+.038f*spring+.006f*shiver;
   xlen=1.369f*(.862f+.139f*heat+.053f*lean+.071f*nuzzle);
   height=.945f*inflate;
   depth=.797f*(.88f+.17f*heat-.016f*spring);
   lift=.287f*alert+.037f*shiver+.085f*spring-.177f*lean-(tiny?-.093f:.347f)*nuzzle;
   pos={tiny?1.75f:-1.068f,.018f,tiny?.30f:.024f};
   B=ry(-dir*(.472f-.241f*lean-.17f*nuzzle));
   B.x=B.x*dir;
 }
 V world(V local)const{return pos+B*(local*r);}
 V point(float x,float a,float* interior=nullptr)const{
   float axis=sqrtf(max(.000001f,1-x*x)),h=axis*cosf(a),z=axis*sinf(a);
   float narrow=(1-.36f*s(.12f,.98f,x))*(1-.16f*x);
   float cap=spow(h,.86f)*narrow;
   float y=height*(.855f+cap)+(-.21f+lift)*s(.12f,1.f,x);
   if(y<.009f)y=.009f+.008f*(y-.009f);
   V q{x*xlen*(1+.12f*s(.61f,1.f,x)),y,z*depth*narrow};
   float slash=0,k=0;
   // Paired crust lips pull apart as the scored surface rises.
   for(int i=0;i<3;i++){
     float d=(x+.652f-.297f*i-.139f*z+.042f*z*z+.009f*noise({x*12,h*9,z*12}));
     float width=.024f+.053f*heat;
     float v=d/width;
     float mask=s(-.034f,.476f,h)*(1-s(.51f,.78f,abs(z)));
     slash+=mask*bell(v*1.31f);
     k+=mask*(.035f*bell((v+1.12f)*2)-(.021f+.118f*heat)*bell(v*1.27f));
   }
   if(interior)*interior=slash;
   V base{x,h,z};
   if(!control)k+=.028f*noise(base*V{4,3,3})+.014f*noise(base*12)+.006f*noise(base*33);
   q+=norm(base)*k*s(.009f,.22f,q.y);
   return q;
 }
 V worldPoint(float x,float a)const{return world(point(x,a));}
 V snout()const{
   float sniff=.024f*sinf(18*f/24)*(open+.28f)*(1-nuzzle);
   return world(point(1,0)+V{.002f,.057f+sniff,0});
 }
 void snuggle(const Rise&big){
   V end=big.snout()+V{.181f,-.029f,.018f};
   float hop=s(119,130,f);
   pos+=V{-.202f*hop,.116f*sinf(pi*hop),-.041f*hop};
   pos+= (end-snout())*s(125,131,f);
 }
};
void ear(Stage& d,const Rise&a,int side){
 float h=side?1.f:-1.f,pop=a.ears[side];
 V anchor=a.point(.289f,.852f*h);
 V root=a.world(anchor);
 M B=a.B*rz(1.535f*(1-pop)-.074f*h+.143f*a.nuzzle)*rx((side?.24f:-.28f)*pop)*ry(.20f);
 float size=a.r*(.56f+.43f*pop);
 auto point=[&](float u,float v){
    float b=u*tau,r=.488f*v*(1+.039f*sinf(3*b+v));
    float x=cosf(b)*r,y=sinf(b)*r+.395f;
    float thick=.132f*bell((v-.813f)*5.93f)-.079f*(1-v);
    return V{x,y*1.08f,h*(thick+.083f*y-.019f*cosf(5*b)*v)}*size;
 };
 d.grid(DOUGH,58,22,[&](float u,float v){
   V q=point(u,v);float r=s(.49f,.771f,v);
   return Vertex{root+B*q,V{.34f+.59f*a.bake,.092f+.26f*r,0},q};},true);
 d.grid(CRUMB,47,14,[&](float u,float v){
   V q=point(u,v);q.z-=h*(.117f*size*sqrtf(1-v*v));
   return Vertex{root+B*q,mix(cinnamon,golden,v),q};},true);
 // A scroll of cinnamon filling curves into the rim of each ear.
 d.loft(CRUMB,57,8,[&](float u){
    float v=.061f+.642f*u;
    V q=point(u*1.9f+.071f,v);
    return Vertex{root+B*q,mix(cinnamon,golden,.57f*u),gray((.025f+.036f*u)*size)};});
 d.loft(CRUMB,59,9,[&](float u){
    V q=point(u,.918f);return Vertex{root+B*q,mix(golden,butter,.46f),gray(size*.051f)};});
}
void nose(Stage&d,const Rise&a){
 float h=a.f/24;
 V n=a.snout();
 auto B=a.B;
 d.ell(GLAZE,n,V{.128f,.111f,.14f}*a.r,raisin,B*rz(-.098f),25,.127f);
 for(float i:{-1.f,1.f}){
  // The curved row of split raisins opens into a polished currant.
  float x=.717f;
  V q=a.point(x,i*1.13f);
  V normal=norm(V{.712f,.277f,.733f*i});
  M R=B*orient(normal);
  V eye=a.world(q+normal*.019f);
  d.tube(MATTE,21,6,[&](float t){
    float u=t*2-1;
    return eye+R*V{a.r*(.153f-.064f*a.open)*u,a.r*(.093f*sq(u)-.057f)*(1-a.open*.70f),-a.r*.038f*sq(u)};
  },currant,.022f*a.r,.016f*a.r);
  if(a.open>0){
   d.ell(GLAZE,eye+R.z*(.026f*a.r),V{.112f,.135f*a.open,.081f}*a.r,currant,R,23,.058f);
   d.ell(BRIGHT,eye+R*V{.036f*a.r,.049f*a.open*a.r,.101f*a.r},gray(.022f*a.r*a.open),sugar,R,10);
  }
  for(int j=0;j<3;j++){
    float arc=(j-1)*.134f-(i>0?.052f:0.f);
    V base=a.point(.924f,i*(1.28f+.15f*j));
    d.tube(CRUMB,13,5,[&](float t){
      V q=base+V{(i>0?-.32f:.241f)*t+.041f*t*t,(.044f-.019f*i)*sinf(pi*t)+arc*t+.017f*sin(14*h+j)*sq(t),i*(.49f+.06f*j)*t};
      return a.world(q);
    },rgb(0xc78846),.010f*a.r,.004f*a.r);
    d.ell(CRUMB,a.world(base),gray(.019f*a.r),cinnamon,{},9);
  }
  d.tube(CRUMB,14,5,[&](float t){
    V q=a.point(.991f-.137f*t,-i*(-1.77f-.308f*sinf(t*pi)-.055f*t));
    return a.world(q);
  },cinnamon,.016f*a.r,.009f*a.r);
 }
}
void tail(Stage&d,const Rise&a){
 float t=a.f/24;
 V root=a.point(-.907f,pi*.69f);
 d.loft(DOUGH,75,10,[&](float v){
   float u=s(.0f,.33f,v);
   float phi=pi*.3f+1.53f*tau*max(0.f,(v-.298f)/.702f)+.27f*sin(t*5.17f)*a.alert;
   float r=.462f*(1-.79f*s(.29f,1,v));
   V q{-1.67f-.076f*a.alert+r*cosf(phi),.088f+.053f*u+.46f*a.alert*(1+.25f*sinf(t*4))*u+.74f*r*a.alert*sinf(phi),.028f+.56f*r*sinf(phi)};
   V p=mix(root,q,u);
   float radius=.083f*(1-.64f*v)*a.r;
   return Vertex{a.world(p),V{.34f+.57f*a.bake,.184f,0},gray(radius)};
 });
}
void crumbs(Stage&d,const Rise&a){
 for(int i=0;i<206;i++){
   int h=13*i+25;
   float start=(a.small?secondBake:firstBake)+(i%2?39:25)+rnd(h+2)*6;
   float dt=(a.f-start)/24;
   if(dt<0||dt>1.72f)continue;
   V root=a.worldPoint(.21f,.68f*bipolar(h));
   V v{bipolar(h+1)*2.17f,.61f+2.484f*rnd(h+3),bipolar(h+4)*2.03f};
   float g=i%4?5.4f:2.8f;
   V p=root+(v*dt-Y*(g*dt*dt))*a.r;
   if(p.y<.026f)continue;
   float r=(.007f+.023f*pow4(rnd(h+5)))*a.r;
   d.ell(i%5?CRUMB:BRIGHT,p,V{.84f*r,r*1.2f,r},sugar,rx(i+5*dt),7);
 }
}
void mouse(Stage&d,const Rise&a){
 d.grid(DOUGH,a.small?96:146,a.small?90:138,[&](float u,float v){
   float x=sinf((v-.5f)*pi),b=tau*u,cut=0;
   V p=a.point(x,b,&cut);
   V uv=V{x*1.37f,cosf(b)*sqrtf(max(.00001f,1-x*x)),sinf(b)*sqrtf(max(.00001f,1-x*x))};
   float toasted=.11f+.69f*a.bake+.22f*s(.3f,.95f,cosf(b))-.19f*s(.45f,.89f,x);
   float flour=.28f+.28f*(1-x)+.21f*cosf(b)-.05f*a.bake;
   return Vertex{a.world(p),V{toasted,flour,cut},uv};
 },true);
 // Irregular sesame seeds embedded in the unslashed strips.
 for(int j=0;j<110;j++){
    float x=-.96f+1.1f*rnd(17*j+2),b=bipolar(17*j+3)*1.76f,k=0;
    V p=a.point(x,b,&k);
    if(k>.14f)continue;
    V normal=norm(V{x,cosf(b),sinf(b)});
    d.ell(CRUMB,a.world(p+normal*.003f),V{.037f,.016f,.013f}*a.r,mix(sugar,golden,.62f*rnd(j+8)),a.B*orient(normal)*rz(6*rnd(j*9+1)),8);
 }
 for(float i:{-1.f,1.f}){
   for(int j=0;j<2;j++){
    V p=j?V{.774f,.116f,.368f*i}:V{-.531f,.135f,.606f*i};
    V size=j?V{.27f,.131f,.189f}:V{.39f,.185f,.274f};
    d.ell(CRUMB,a.world(p),size*a.r,mix(butter,golden,a.bake),a.B*ry(-.24f*i),28,.065f);
    for(int k=-1;k<=1;k++){
      V toe=p+V{size.x*.74f,-.048f,.094f*k};
      d.ell(CRUMB,a.world(toe),V{.113f,.081f,.067f}*a.r,mix(butter,golden,a.bake),a.B,14,.052f);
    }
   }
 }
 ear(d,a,0);ear(d,a,1);nose(d,a);tail(d,a);crumbs(d,a);
}
void set(Stage&d,float f){
 // A low iron tray strewn with wheat beneath an old vaulted brick oven.
 d.grid(FLOUR,88,46,[&](float u,float v){
   V p{(u-.5f)*10,0,5.62f*v-3.22f};
   p.y=.021f*noise(p*3)+.008f*noise(p*13)+.079f*pow4(abs(2*v-1))+.035f*sinf(p.x*11)*pow4(v);
   return Vertex{p,rgb(0x9f7049),p};});
 for(float z:{-3.2f,2.4f}){
   d.bar(METALDARK,{-6,.077f,z},{6,.077f,z},.104f,rgb(0x2c1b17),16);
 }
 for(int i=0;i<620;i++){
   int h=32*i+12;
   V p{bipolar(h)*4.36f,.029f,2.24f*bipolar(h+1)};
   float k=.009f+.024f*pow4(rnd(h+2));
   if(abs(p.z)<.73f&&abs(p.x)<.31f)continue;
   d.ell(CRUMB,p,V{k*1.42f,k*.54f,k*.71f},mix(golden,sugar,rnd(h+3)),ry(6*rnd(h+4)),7);
 }
 for(int j=0;j<7;j++)for(int i=-5;i<=5;i++){
   V p{i*1.42f+.71f*(j%2),j*.69f,-6.48f};
   lathe::box(d,CRUMB,p,{.69f,.315f,.18f},mix(rgb(0x421a13),rgb(0x94471f),rnd(19*j+i)));
 }
 // Charred split logs and their tapering incandescent cracks.
 for(int i=0;i<28;i++){
   float a=rnd(31*i+9)*tau;
   V p{bipolar(i*7+3)*6,.13f+.28f*rnd(i+37),-5.1f+.55f*bipolar(i*7+9)};
   V b=p+V{cosf(a),.33f*rnd(i+8),sinf(a)}*1.6f;
   d.bar(CRUMB,p,b,.24f,rgb(0x38160f),9);
   for(int j=0;j<5;j++){
     V v=orient(b-p)*V{.235f*cosf(j),.24f*sinf(j),0};
     d.tube(BRIGHT,9,4,[&](float t){return mix(p,b,t)+v*(1+.041f*sinf(22*t+i));},rgb(0xff6d14)*(1.4f+.33f*sin(f*.23f+i)),.016f,.035f);
   }
 }
 for(int i=0;i<75;i++){
    float x=bipolar(i*29+5)*6.36f;
    float width=.05f+.53f*rnd(i*29+1);
    float h=.64f+1.7f*pow4(rnd(29*i+2));
    float q=i+f*.143f;
    V p{x,.28f,-5.21f+.54f*bipolar(i*23+4)};
    d.grid(BRIGHT,6,17,[&](float u,float v){
     float w=(u-.5f)*width*powf(1-v,.64f);
     V a=p+V{w+.22f*sinf(6*v-q)*v+.27f*v*v*sinf(q*.72f),v*h*(1+.17f*sinf(q)),.065f*cosf(u*pi)+.097f*sinf(q+v*7)};
     V colour=mix(rgb(0xffb52d),rgb(0x6b1b0a),v);
     return Vertex{a,colour*(.64f+.75f*abs(x/6.f)+.16f*sinf(q*.72f)),a};});
 }
 // Scored bread in the rear of the oven.
 for(int i=0;i<5;i++){
   V p{-4.23f+2.21f*i,.42f,-2.26f-.41f*rnd(i+8)};
   d.globe(DOUGH,36,24,[&](V q,float u,float v){
     float slash=bell(4*sinf((q.x+.38f*q.z)*6.67f))*s(.06f,.68f,q.y);
     V local=q*V{1.016f,.501f,.769f};
     return Vertex{p+local*(1-.14f*slash),V{.97f,.27f,slash},local};
   });
 }
 for(int i=0;i<82;i++){
   int k=17*i;
   float phase=frac(rnd(k+2)+f*(.0032f+.006f*rnd(k+4)));
   V p{5.74f*bipolar(k+1)+.22f*sinf(i+.089f*f),.67f+3.58f*phase,-4.16f+.618f*bipolar(k+3)};
   d.ell(BRIGHT,p,gray(.012f+.027f*rnd(k+6)),rgb(0xff9c24)*(1.76f*(1-phase)+.27f),{},7);
 }
}
}
void proof(Stage&d){
 float f=d.frame,t=f/143;
 bake::Rise big(f,false),small(f,true);small.snuggle(big);
 float travel=s(12,74,f);
 d.view({.61f-.8f*t,1.9f+.52f*travel,8.48f},{-1.15f+1.17f*travel,.804f+.467f*travel,.14f},3.76f+2.94f*travel-.48f*s(104,143,f),{0,1,.61f},57.f,-.018f+.03f*t);
 d.sun({.51f,1.16f,.59f},{0,.6f,0},8.1f);
 d.key={1.12f,.72f,.32f};d.edge={1,.49f,.11f};d.ambient=.3f;d.fill=.129f;
 d.sky=rgb(0xffbf98);d.ground=rgb(0xa4371e);d.fogColour=rgb(0x411708);
 d.fogStart=1.38f;d.fogEnd=5.32f;d.fogAmount=.63f;d.softness=.13f;
 d.zenith=rgb(0x30150e);d.horizon=rgb(0xe8671c);d.vignette=.91f;d.bloom=.103f;d.exposure=.979f;d.keep=.59f;d.grain=3.38f;
 bake::set(d,f);bake::mouse(d,big);bake::mouse(d,small);
}
