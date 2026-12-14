#pragma once
namespace pool {
enum {HIDE=91,HORN,MUZZLE,TWIG,RUSH,REDCLAY,STONEBEAD};
const Ink slate(0x5c8c91,HIDE),dark(0x36626b,HIDE),tusk(0xffdf94,HORN),jaw(0x4d6f77,MUZZLE),amber(0xeeae39);
const V hinge={-2.79f,0,0};
float lift(float f){return control?0:kf(f,{{0,0},{55,.0f},{66,.058f},{69,.045f},{91,.383f},{97,.326f},{106,.386f},{115,.351f},{127,.0f},{131,.054f},{135,0},{139,.017f},{143,0}});}
float shock(float f){return kf(f,{{0,0},{63,.0f},{68,.049f},{72,.026f},{93,1.07f},{101,.88f},{113,1.01f},{120,.94f},{128,.86f},{133,1.04f},{143,.986f}});}
struct Veld:Light{
 float f;
 V sun=unit(V(.204f,.031f,-1));
 Veld(float time):f(time){
  horizon=rgb(0xffce89);zenith=rgb(0xa0c8bb);atmos=rgb(0xfb9566);ambient=.83f;
  key={1.13f,.85f,.48f};rim={.49f,.34f,.24f};skyfill={.34f,.53f,.691f};bounce={.49f,.23f,.182f};
  haze=.78f;mist0=9.24f;mist1=27.2f;
 }
 V sky(V v)const{
   float u=dot(sun,v);
   float cloud=noise(v.x*7.1f,v.y*32.3f)+.43f*noise(v.x*11.2f,v.y*98);
   return mix(horizon,zenith,ease(-.09f,.43f,v.y+.023f*cloud))+V(.66f,.45f,.123f)*p32(sat(u))+V(1.6f,1.17f,.61f)*ease(.9973f,.99766f,u);
 }
 V surface(Pixel a,const Raster&r)const{
   V n=a.n,p=a.p;
   bool hide=a.ink.mat==HIDE||a.ink.mat==MUZZLE;
   if(hide||a.ink.mat==REDCLAY||a.ink.mat==HORN){
    float u=p.x+p.z*.39f,v=p.y+.27f*p.z;
    float fine=noise(u*113,v*127),clump=noise(u*58,v*56),pores=sat(4*clump-2.8f);
    float k=hide?.076f:.13f;
    a.ink.color*=1+k*fine-k*pores+.047f*noise(u*28,v*29);
    if(a.ink.mat==HORN)a.ink.color*=1+.064f*sinf(178*u+27*v+1.2f*clump);
   }
   V c=paint(a,r);
   if(hide){
     float grazing=1-a.nv;
     float w=sat(dot(n,unit(V(.7f,.27f,.6f))));
     float glint=p16(sat(dot(reflect(a.ray,n),unit(V(.48f,.64f,.61f)))));
     c+=V(.164f,.22f,.221f)*w*w+.27f*root(a.ink.color)*p4(grazing);
     c+=V(.71f,.54f,.47f)*glint*(a.ink.mat==MUZZLE?.37f:.14f);
     c+=V(.024f,.097f,.126f)*max(0.f,-n.y);
   }
   if(a.ink.mat==HORN)c+=V(.35f,.25f,.068f)*(1-a.nv);
   if(a.ink.mat==RUSH)c+=a.ink.color*(.25f+.47f*sat(-a.nd));
   if(a.ink.mat==REDCLAY)c*=.79f+.21f*ease(0,.22f,p.y);
   return fog(c,a.d);
 }
};
struct Pose{
 Basis body,head;
 float worry,blink,grip,shockAmount;
 Pose(float f,bool below){
  float defiance=below&&!control?ease(140,116,f):0.f;
  float drink=ease(5,35,f);
  grip=defiance*ease(35,58,f);
  shockAmount=shock(f)*(1-defiance);
  worry=defiance*.16f+(1-defiance)*ease(48,69,f);
  blink=(1-.976f*bell((f-18)*.55f))*(1-.91f*bell((f-103)*.48f));
  V hip{-1.35f-.213f*shockAmount,1.026f-.289f*shockAmount-.067f*drink,-.738f};
  body=Basis{hip}.roll(shockAmount*.927f).yaw(-.093f);
  V neck=body.at(1.281f,.21f+.025f*sinf(.106f*f),0);
  float pitch=-.126f-.693f*drink+.724f*shockAmount+.437f*grip+.164f*ease(51,72,f)*(1-defiance);
  head=Basis{neck}.yaw(-.246f-.189f*worry).roll(pitch);
 }
};
void ears(Shape&s,Basis h,float side,float f,float mood){
 V base=h.at(.033f,.303f,side*.29f);
 float flick=(.74f*bell((f-7)*.34f)+.67f*bell((f-54)*.45f)+.91f*bell((f-112)*.46f))*side;
 Basis b=Basis{base,h.x,h.y,h.z}.roll(.43f-.43f*mood).pitch(side*(.46f+flick*.21f));
 auto shape=[&](float u,float v,float inset){
  float t=pi*v,w=(.157f-.028f*cosf(t))*sinf(t);
  return b.at(inset-.042f*sinf(u*pi)*sinf(t),v*.47f,side*w*(2*u-1));
 };
 s.mesh(10,17,[&](float a,float b){return shape(a,b,.015f);},[&](float a,float b){
   return a>.12f&&a<.88f&&b>.09f&&b<.84f?Ink(0xba6e57,SKIN):slate;
 });
 for(float edge:{0.f,1.f})s.sweep([&](float t){return shape(edge,t,.023f);},[](float t){return .028f*sqrtf(sinf(pi*.99f*t))+.004f;},dark,13,7);
 s.mesh(9,14,[&](float a,float b){return shape(a,b,-.032f-.037f*sinf(pi*a));},dark);
}
void head(Shape&s,const Pose& pose,float f){
 Basis b=pose.head;
 float open=pose.worry;
 s.loft({{b.at(-.27f,0),.13f,.21f},{b.at(-.16f,0),.361f,.386f},
  {b.at(.132f,-.006f),.472f,.476f},{b.at(.452f,-.038f),.396f,.349f},
  {b.at(.747f,-.12f),.341f,.304f},{b.at(.991f,-.172f),.383f,.311f},
  {b.at(1.196f,-.172f),.23f,.248f},{b.at(1.22f,-.171f),.001f,.015f}},b.z,slate,30,5,.85f);
 s.oval(b,{.874f,-.296f-.147f*open,0},{.418f,.152f,.329f},jaw,26,12);
 s.oval(b,{1.032f,-.223f-.102f*open,0},{.293f,.086f*open+.027f,.343f},0x211624,23,12);
 s.oval(b,{1.08f,-.141f,0},{.261f,.205f,.356f},jaw,24,14);
 for(float k:{-1.f,1.f}){
   ears(s,b,k,f,open);
   V p=b.at(1.219f,-.096f,.237f*k);
   Basis m=Basis{p,b.x,b.y,b.z}.yaw(-k*.64f);
   s.oval(m,O,{.059f,.093f,.118f},slate,20,10);
   s.oval(m,{.038f,-.003f,0},{.039f,.041f+open*.022f,.062f},0x16232f,17,9);
   s.wire(b.at(.51f,-.299f,k*.299f),b.at(.671f,-.361f,k*.351f),b.at(1.11f,-.298f,k*.305f),.013f,dark,12,6);
   Basis eye=b.shift({.359f,.105f,.397f*k}).yaw(k*.262f);
   float gap=pose.blink*(.074f+.033f*open);
   s.oval(eye,O,{.143f,.131f,.073f},dark,25,15);
   s.oval(eye,{.015f,0,k*.038f},{.111f,gap,.077f},{0xffe2a7,SKIN},23,13);
   V pupil=eye.at(.064f-.064f*open,-.02f-.021f*open,.098f*k);
   s.oval(pupil,eye.x*.061f,eye.y*(gap*.72f),eye.z*.037f,0x2c210d,22,13);
   s.oval(pupil+eye.z*(k*.014f),eye.x*.044f,eye.y*(gap*.585f),eye.z*.035f,0x131323,18,11);
   s.ball(pupil+eye.z*(.045f*k)+eye.y*(.024f*pose.blink)+eye.x*.019f,.016f*pose.blink,{V(1.5f,1.46f,1.37f),LUME});
   float a=.102f+.068f*open;
   s.sweep([&](float t){return bz(eye.at(-.139f,a-.018f,k*.029f),eye.at(0,a+.081f,k*.072f),eye.at(.154f,a-.03f,k*.039f),t);},[](float t){return .017f+.031f*sinf(pi*t);},slate,13,7);
   for(int j=0;j<3;j++){
    V q=eye.at(-.092f-.029f*j,-.082f-.033f*j,.033f*k);
    s.oval(q,b.x*.043f,b.y*.016f,b.z*.019f,Ink(0x87adb0,HIDE),8,5);
   }
 }
 // Both tips peel away from the pose in the mirror and press against local y=0.
 for(int k:{0,1}){
   bool main=k==0;
   V base=b.at(main?.918f:.594f,main?.057f:.203f,0);
   V tip=b.at(main?1.331f:.648f,main?.923f:.639f,0);
   float force=pose.grip;
   V end=V(base.x+(main?.947f:.607f),.005f,base.z+.088f);
   V middle=b.at(main?.884f:.551f,main?.586f:.418f,0);
   tip=mix(tip,end,force);
   middle=mix(middle,V(base.x+.507f,base.y+.023f,base.z),force);
   float width=main?.218f:.154f;
   s.oval(base,b.x*width*1.14f,b.y*(width*.44f),b.z*width*1.14f,dark,24,11);
   s.sweep([&](float t){return bz(base,middle,tip,t);},
    [&](float t){return .003f+width*(1-t)*(1-.249f*sinf(t*pi));},tusk,26,18,b.z);
 }
}
void leg(Shape&s,const Pose& pose,bool front,float k){
 Basis b=pose.body;
 V hip=b.at(front?1.064f:.079f,front?.13f:0,k*.358f);
 float amount=pose.shockAmount;
 V foot{front?-.22f+.099f*k:-1.57f+.114f*k,.151f,-.738f+k*.388f};
 if(front)foot=mix(foot,b.at(1.176f+.063f*k,-1.034f,k*.44f),ease(.03f,.56f,amount));
 V knee=mix(hip,foot,.543f)+X*((front?-.078f:.172f)-.139f*amount);
 if(!front)knee+=Y*amount*.131f;
 s.loft({{hip+Y*.218f,.179f,.16f},{hip,.293f,.376f},{mix(hip,knee,.528f),.248f,.298f},
   {knee,.206f,.234f},{mix(knee,foot,.59f),.178f,.164f},{foot,.207f,.199f}},b.z,slate,19,4,.89f);
 Basis d=Basis{foot}.roll(front?amount*.66f:.071f*amount);
 s.oval(d,O,{.244f,.165f,.203f},dark,20,10);
 for(int j=-1;j<=1;j++)s.oval(d,{.182f-.043f*abs(j),-.059f,j*.118f},{.089f,.076f,.068f},Ink(0x4c3a30,WOOD),13,8);
}
void rhino(Shape&s,float f,bool under){
 Pose p(f,under);
 Basis b=p.body;
 for(float k:{-1.f,1.f})for(int j=0;j<2;j++)leg(s,p,j!=0,k);
 s.loft({{b.at(-.601f,.16f),.007f,.018f},{b.at(-.47f,.136f),.391f,.44f},{b.at(-.104f,.091f),.588f,.591f},
 {b.at(.303f,.052f),.643f,.661f},{b.at(.701f,.088f),.678f,.696f},
 {b.at(1.029f,.171f),.647f,.728f},{b.at(1.283f,.256f),.474f,.556f},{b.at(1.453f,.19f),.328f,.328f}},b.z,slate,36,5,.92f);
 for(float side:{-1.f,1.f}){
  s.oval(b,{1.006f,.032f,.453f*side},{.366f,.50f,.242f},slate,24,14);
  s.oval(b,{.05f,.037f,.401f*side},{.343f,.45f,.232f},slate,24,13);
  for(int j=0;j<3;j++){
   V p0=b.at(1.067f-.051f*j,.562f,.318f*side);
   V p1=b.at(1.298f-.047f*j,.205f,.66f*side),p2=b.at(1.234f-.053f*j,-.204f,.509f*side);
   s.sweep([&](float t){return bz(p0,p1,p2,t);},[](float t){return .009f+.034f*sinf(t*pi);},dark,12,8);
  }
  
 }
 V tip=b.at(-.741f+.043f*sinf(.26f*f),-.34f+.71f*p.shockAmount,.21f*cosf(.217f*f));
 s.wire(b.at(-.441f,.472f),b.at(-.78f,.29f+.461f*p.shockAmount),tip,.033f,dark,15,7);
 s.oval(tip,b.x*.052f,b.y*.124f,b.z*.044f,0x222432);
 head(s,p,f);
}
void tree(Shape&s,V p,float scale,int seed){
 Ink stem(0x493336,TWIG);
 V joint=p+V(-.137f,1.7f,.017f)*scale;
 s.tube(p,joint,.211f*scale,.109f*scale,stem,9);
 for(int k=0;k<8;k++){
  V outward=xz(k*2.39996f);
  V t=joint+(outward*(.48f+randf(seed,k)*1.38f)+Y*(.45f+.37f*randf(k,seed)))*scale;
  V mid=mix(joint,t,.536f)-Y*.132f*scale;
  s.tube(joint,mid,.088f*scale,.056f*scale,stem,7);
  s.tube(mid,t,.056f*scale,.027f*scale,stem,7);
  for(int n=0;n<4;n++){
    V u=t+(xz(2.39996f*n)*.426f+Y*(.09f*randf(n,k)))*scale;
    Ink c=Ink(n%2?0x3e5141:0x567147,LEAF)*(.8f+.17f*randf(seed+k,n));
    s.oval(u,X*.68f*scale,Y*(.134f+.105f*randf(seed,n))*scale,Z*.649f*scale,c,9,6,false);
    for(int v=0;v<5;v++){
     float a=randf(seed+k,n+v*7);
     s.oval(u+xz(2.39f*v)*.46f*scale+Y*.09f*scale,X*.324f*scale,Y*(.096f+.081f*a)*scale,Z*.316f*scale,c*(.84f+.32f*a),7,4,false);
    }
  }
 }
}
void shore(Shape&s,float f){
 // A salt pan seen over the near lip of a water hole.
 for(int j=0;j<5;j++){
  float z=-8.6f-4.9f*j;
  s.mesh(85,5,[&](float u,float v){
    float x=(u-.5f)*74;
    float r=(1.45f+j*.26f+noise(.131f*x,j)*1.28f+.26f*noise(.65f*x,j))*v-2.17f*(1-v);
    return V(x,r-.12f,z-3.5f*v);
  },Ink(j%2?0x875848:0xb76441,REDCLAY),false,false);
 }
 for(int i=0;i<7;i++)tree(s,{-11.81f+i*3.99f,0,-6.11f-4.69f*randf(i,4)},.65f+.82f*randf(i,23),i*635);
 s.box({0,-.134f,-12.26f},{37,.263f,24.12f},{0xd08a47,REDCLAY});
 for(int i=0;i<251;i++){
  float x=-9.37f+18.74f*randf(i,42),z=-.244f-4.23f*randf(94,i);
  if(x>-2.31f&&x<1.81f&&z>-2)continue;
  float r=.059f+.32f*randf(i,1);
  if(i%4==0)s.ball({x,-.029f,z},{r,r*.54f,r*.93f},{0x815640,REDCLAY},7,4,false);
  for(int k=0;k<4;k++){
   V d=xz(k*tau/4+randf(i));
   V p=V(x,0,z)+d*.038f;
   V end=p+Y*(r*(.65f+randf(k,i)))+d*(r*(.33f+.39f*randf(i,k)))+X*(.029f*sinf(.083f*f+i));
   s.leaf(p,mix(p,end,.6f)+Y*r*.52f,end,.036f,.31f,{k%2?0xe4a54cu:0x89803fu,RUSH},4);
  }
 }
 for(float k:{-1.f,1.f}){
  for(int i=0;i<17;i++){
   V p{k*(2.7f+.98f*randf(i,16)),0,-.74f+1.717f*randf(i,31)};
   V t=p+Y*(.54f+1.2f*randf(i,57))+X*(.167f*sinf(.065f*f+2.0f*k));
   s.rod(p,t,.017f,{0x65734e,RUSH},6);
   s.tube(t,t+Y*.264f,.037f,.036f,0x67332c,9);
   s.leaf(p,t+X*.323f,t+X*.376f-Y*.26f,.055f,.43f,{0xa5a141,RUSH});
   s.leaf(p,t-X*.199f,t-X*.46f-Y*.54f,.061f,.32f,{0x555d2e,RUSH});
  }
 }
}
// Displaced water breaks into pearled, thinning sheets when the lid comes home.
void splash(Shape&s,float f){
 if(control||f<124)return;
 for(int i=0;i<48;i++){
  float t=step(124+randf(i,2)*4,133+12*randf(i,6),f);
  if(t<.001f||t>.999f)continue;
  V p{2.21f,0,-.094f+3.59f*randf(i,18)};
  V v=xz(tau*randf(i,28))*(.53f+1.53f*randf(i,66));
  float h=.39f+1.29f*randf(i,89);
  Ink mist=Ink(mix(rgb(0x2dcbd2),V(.93f,1.17f,1.11f),randf(i,2)),LUME);
  auto path=[&](float q){return p+v*q+Y*(h*4*q*(1-q));};
  s.sweep([&](float x){return path(t*(.13f+.821f*x));},[&](float u){return (.008f+.034f*(1-u))*pulse(0,.14f,.55f,.97f,t);},mist,8,6);
  s.oval(path(t),X*.022f,Y*(.025f+.02f*t),Z*.019f,mist,6,5);
 }
}
void spill(Shape&s,float f){
 float t=lift(f);
 if(t<=.002f)return;
 V edge=hinge+xy(t)*5.03f;
 for(int j=0;j<53;j++){
   float z=-.191f+j*.119f;
   float width=.083f+.049f*cosf(j*.91f+f*.112f);
   auto rope=[&](float v){
    return V(edge.x+.19f*v+.021f*sin(49*v+f*.47f+2*j),edge.y*(1-v*v),z+.017f*sinf(9*v+f*.13f+j));
   };
   s.mesh(1,16,[&](float u,float v){return rope(v)+Z*(width*(u-.5f));},
        [&](float,float v){return Ink(mix(rgb(0x218d93),rgb(0xddffde),.41f+.24f*sinf(j+14*v-.41f*f)+.28f*sinf(j*.63f)),LUME);});
   for(int m=0;m<3;m++){
     float u=fract(randf(j,m)+.056f*f);
     s.ball(rope(.991f)+V(.37f*u,.422f*u*(1-u),.059f*signedf(m,j)),(.01f+.011f*randf(m,j))*ease(.002f,.113f,t),{0xdbfff8,LUME},6,4);
   }
 }
}
void surface(Print&real,Print&other,float f){
 int w=real.w,h=real.h;
 float a=lift(f);V n=xy(a+pi*.5f),along=xy(a),eye=real.cam.b.p;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V d=real.primary(x,y);int id=x+y*w;
   float t=dot(hinge-eye,n)/dot(d,n);
   V p=eye+d*t;
   float u=dot(p-hinge,along);bool active=u>0&&u<5.03f&&p.z>-.214f&&p.z<6.04f;
   if(!active){
    t=-eye.y/d.y;p=eye+d*t;
    if(p.z<-.214f)continue;
   }
   if(t<0||real.depth[id]<t)continue;
   float low=noise(p.x*2.41f+f*.022f,p.z*3.63f);
   float detail=noise(7.81f*p.x,21.81f*p.z+f*.081f);
   float wave=.46f*sin(p.x*11+p.z*6+low*2.84f-f*.163f)+.47f*sinf(p.x*9-p.z*14+detail*2.29f+f*.107f)+.83f*low;
   float dx=.81f*wave;
   float dy=1.41f*wave+.56f*sinf(p.z*59+p.x*23-f*.314f);
   float r=len(V(p.x-.72f,0,p.z+.106f));
   float rings=ease(25,40,f)*ease(85,58,f)*bell((r-.82f)*1.73f);
   dy+=4.7f*rings*sinf(26*r-.55f*f);
   float slam=control?0:pulse(121,127,131,147,f);
   float travel=abs(p.x-2.164f)+.14f*wave;
   float slosh=slam*bell((travel-(f-125)*.234f)*1.3f);
   dy+=slosh*12*sinf(travel*8-.67f*f);
   float rim=min(min(u,5.03f-u),min(p.z+.214f,6.04f-p.z));
   V tint=V(.025f,.223f,.274f)+V(.13f,.217f,.186f)*sat(.54f+.17f*wave+.13f*detail);
   float fresnel=p4(1-sat(-dot(unit(d),n)));
   V reflect=other.film.bilerp(x+dx*w/1024,y+dy*w/1024);
   V col=mix(tint,reflect,.77f+.13f*fresnel);
   if(!active)col=mix(col,tint,ease(.0f,.087f,a));
   float current=.121f*sin(8.7f*p.z+.13f*f)+.016f*wave;
   if(active)col+=V(.17f,.23f,.21f)*p8(sat(1.0f-abs(p.z*1.3f+current+.28f)))*ease(0,.19f,a);
   if(active){
    col+=V(.27f,.41f,.37f)*bell(rim*57)*ease(.0f,.068f,a);
    col+=V(.36f,.52f,.32f)*rings*p8(sat(sinf(26*r-.55f*f)));
   }
   col+=V(.44f,.71f,.67f)*slosh*p4(sat(.62f*wave+.22f*detail+.126f));
   col+=V(.34f,.31f,.18f)*p8(sat(.62f*wave-.187f))*sat(.15f+p.z*.32f);
   real.film.pix[id]=col;real.depth[id]=t;
 }
}
Frame render(int w,int h,float f){
 float t=ease(0,137,f),a=lift(f),l=shock(f);
 V eye={2.27f-1.56f*t,2.11f+1.14f*t,7.83f+1.52f*t};
 V aim={-.074f,.109f+.601f*l,0};
 Camera cam;cam.look(eye,aim,50.21f+1.48f*t,-.017f*sinf(f*.063f));
 Camera below=warp(cam,[&](V p){return mirror(rotate(p-hinge,Z,-a)+hinge,O,Y);});
 Sun sun={unit(V(.57f,.86f,.29f)),{0,.89f,0},9.9f,1200,.005f};
 Shape s;shore(s,f);size_t n=s.tris.size();
 Veld light(f);Print real(w,h),other(w,h);
 rhino(s,f,false);spill(s,f);splash(s,f);
 real.expose(s,cam,sun,light);s.tris.resize(n);
 rhino(s,f,true);other.expose(s,below,sun,light,false);
 real.soften(len(aim-eye),8.73f,1.57f,10);
 other.soften(len(aim-eye),8.73f,1.57f,10);
 surface(real,other,f);
 return real.finish(.48f,.27f,.012f,1.07f);
}
}
