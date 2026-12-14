#pragma once
#include "atelier.hpp"
namespace mist{
V rice=rgb(0xf5f0df),ink=rgb(0x272e2b),dark=rgb(0x151a19),jade=rgb(0x3f625a),grey=rgb(0x777a6f),dilute=rgb(0xb4b9aa),red=rgb(0xb13723),straw=rgb(0xc58b54);
void pine(Stage&s,V o,float size,float d,int seed){
 Dice q{seed};
 Local tree(s,scale(o,size));
 V top={d*.61f,1.21f,0},b={d*.55f,.08f,.05f},c={d*.126f,.964f,-.099f};
 trace(s,{},b,c,top,.098f,.012f,ink,WOOD,16);
 trace(s,{0,0,.074f},b+Z*.052f,c+Z*.035f,top+Z*.012f,.012f,0,grey,LINE,14);
 for(int j=0;j<7;j++){
  float u=.24f+.121f*j,side=j%2?1:-1;
  V start=cubic(V(),b,c,top,u),end=start+V(d*side*q(.263f,.684f)*(1.39f-u),q(.128f,.38f),q(-.429f,.421f));
  V l=V(end.x,start.y,end.z);
  trace(s,start,mix(start,l,.41f),l,end,.032f*(1.4f-u),.005f,dark,WOOD,9);
  for(int k=-2;k<3;k++){
    V h=end+V(.134f*k,q(.016f,.168f),q(-.156f,.159f));
    trace(s,mix(l,end,.65f),end,end+X*(k*.096f),h,.014f,.004f,ink,WOOD,7);
    for(int i=0;i<11;i++){
      float a=q(.05f,3.09f);V dir={cs(a)*q(.091f,.185f),sn(a)*q(.036f,.131f),q(-.052f,.064f)};
      s.egg(h+dir*.41f,{.024f,len(dir)*.68f,.022f},q()<.79f?ink:jade,LEAF,6,4,axis({},dir));
    }
  }
 }
}
struct Cliff{
 Stage&s;V o;float sx,sz,h,seed;bool far;
 V pos(float u,float v){
   float a=tau*u;
   float terrace=.092f*n2(v*14,seed+cs(a))+.061f*n2(v*33,seed+sn(a));
   float lean=.166f*v*sn(seed)+.126f*sn(v*8+seed);
   float k=cs(a),l=sn(a);
   float granite=fb(l*3+seed+1.37f*v,k*4+4*v);
   float fracture=.106f*sn(13*a+2*sn(6*v+seed))+.067f*sn(23*a+14*v)+.071f*n2(a*9,v*29);
   float cap=1-S(.771f,.993f,v)*.451f-.531f*S(.976f,1,v);
   float r=max(.003f,cap*(1+terrace+.267f*granite+fracture));
   return o+V(sx*(r*sp(l,.69f)+lean),h*(v+.039f*granite+.015f*sn(7*a+seed)),sz*r*sp(k,.61f));
 }
 void build(){
   int U=far?31:76,K=far?24:79;
   s.grid(U,K,far?FIELD:ROCK,[&](float u,float v){return Point(pos(u,v),ink,u*tau*sx,v*h);},true);
   if(far)return;
   Dice q{int(seed*244)};
   if(!s.control)for(int j=0;j<26;j++){
    float u=q(-.195f,.195f),v=q(.298f,.984f);
    V a=pos(u,v);
    for(int i=0;i<11;i++){
      float l=q(-.12f,.12f);
      V b=a+V(l,q(.01f,.06f)+l*.46f,.043f);
      s.egg(b,{q(.013f,.047f),q(.007f,.029f),.02f},q()<.67f?ink:jade,LEAF,7,5,pose({},0,0,l*5));
    }
   }
   if(!s.control)for(int i=0;i<216;i++){
    float u=q(-.325f,.322f),v=q(.052f,.986f),life=q(.023f,.148f),turn=q(-.018f,.017f),r=q(.003f,.019f);
    V a=pos(u,v),b=pos(u+turn*.41f,v-.38f*life),c=pos(u+turn*.58f,v-.69f*life),d=pos(u+turn,v-life);
    for(int k=0;k<(i%3?1:3);k++){
      V sliver=X*(k*.021f)+Z*.018f;
      trace(s,a+sliver,b+sliver,c+sliver,d+sliver,r*.11f,.0003f,k?grey:ink,EDGE,6,r/(k+1),4);
    }
   }
 }
};
void ranges(Stage&s){
 for(int i=0;i<15;i++){
   float x=-25+i*3.64f,h=13+7*noise(i,219);
   Cliff{s,{x,-5,-21+7*sn(i*4)},2.5f+2*noise(i),3.36f,h,i+1.31f,true}.build();
 }
 for(int i=0;i<10;i++){
   float x=-12+i*2.91f,h=8.8f+6*noise(i,62);
   Cliff{s,{x,-3,-8.1f+1.5f*sn(i*13)},1.28f,1.77f,h,i+14.1f,true}.build();
 }
 Cliff{s,{-3.97f,-5,-1.91f},2.14f,2.26f,15.26f,8.4f,false}.build();
 Cliff{s,{-1.52f,-6,-1.99f},1.53f,1.518f,15.08f,2.3f,false}.build();
 Cliff{s,{3.37f,-5,-1.831f},1.93f,1.72f,8.3f,5.1f,false}.build();
 Cliff{s,{1.59f,-5,.42f},1.76f,.914f,5.47f,9.3f,false}.build();
 Cliff{s,{4.91f,-5,.3f},1.46f,1.69f,13.53f,13.4f,false}.build();
 Cliff{s,{-4.68f,-5,2.51f},1.68f,1.61f,8.09f,11.4f,false}.build();
 pine(s,{-3.03f,6.36f,.54f},.75f,1,52);
 pine(s,{-2.71f,8.87f,-.21f},.83f,-1,92);
 pine(s,{3.213f,1.996f,.73f},1.139f,-1,87);
 pine(s,{-3.73f,1.08f,2.79f},.771f,1,41);
 pine(s,{2.39f,2.719f,-.513f},.54f,1,17);
}
void falls(Stage&s,float t){
 auto p=[&](float u,float v){
    float f=9.08f-13.5f*v;
    float r=u*2-1;
    float x=-1.576f+r*(.461f+.287f*v)+.077f*sn(v*17+u*4-6*t);
    float h=sn(v*31+u*6-43*t)*(.028f+.023f*v);
    return V(x,f+.17f*sn(4*u),-.241f+1.19f*S(0,.16f,v)+.15f*sn(4*v)+.122f*sn(u*6)+h);
 };
 s.grid(59,104,WATER,[&](float u,float v){return Point(p(u,v),rice,u,v);});
 for(int j=0;j<41;j++){
   float u=noise(j,61)*1.25f-.125f;
   s.tube(87,5,FOAM,j%3?rice:dilute,[&](float v){return p(u,v)+Z*(.027f+.11f*sn(8*v+13*u));},[&](float v){return .002f+.007f*sq(sn(19*v-18*t+7*j));});
 }
 for(int i=0;i<322;i++){
   float v=frac(noise(i,61)+t*(1.6f+noise(i,52)));
   V drop=p(noise(i,31)*1.48f-.24f,v)+Z*noise(i,288)*.36f;
   s.egg(drop,{.011f,.019f+.055f*noise(i,33),.012f},rice,FOAM,6,4);
 }
}
void laundry(Stage&s){
 block(s,{1.0345f,.56f,1.412f},{3.412f,.044f,1.36f},ink,WOOD);
 for(int j=0;j<20;j++)block(s,{-.59f+.171f*j,.61f,1.41f},{.167f,.069f,1.361f},grey*(.81f+.14f*noise(j,55)),WOOD);
 for(int j=0;j<4;j++)trace(s,{-.651f,.598f-j*.044f,2.101f},{.01f,.592f-j*.045f,2.102f},{1.518f,.57f-j*.035f,2.12f},{2.83f,.573f-j*.04f,2.09f},.008f,.002f,j==2?grey:ink,LINE,27,.004f);
 for(float x:{-.543f,.395f,1.68f,2.64f}){
   plank(s,{x,-2.57f,.64f},{x,.612f,2.01f},.072f,.076f,ink,WOOD);
   plank(s,{x,-.54f,.014f},{x,.598f,1.87f},.054f,.072f,ink,WOOD);
   plank(s,{x,.479f,.68f},{x,.479f,2.167f},.086f,.104f,ink,WOOD);
 }
 block(s,{1.104f,.504f,2.021f},{3.67f,.081f,.083f},ink,WOOD);
 for(float x:{2.647f,3.07f,3.426f}){
    plank(s,{x,-1.12f,.021f},{x,.613f,1.425f},.054f,.063f,ink,WOOD);
    plank(s,{x,.489f,.151f},{x,.489f,1.516f},.066f,.084f,dark,WOOD);
 }
 block(s,{2.773f,.562f,1.041f},{1.532f,.121f,.879f},ink,WOOD);
 for(int j=0;j<7;j++)block(s,{2.758f+j*.125f,.622f,1.061f},{.123f,.045f,.835f},grey,WOOD);
 for(int j=0;j<6;j++){
   float x=2.895f+j*.134f;
   spindle(s,{x,.621f,1.439f},{x,.91f,1.439f},.026f,.017f,ink,WOOD,7);
 }
 plank(s,{2.84f,.891f,1.444f},{3.69f,.891f,1.444f},.042f,.037f,ink,WOOD);
 Local hall(s,pose({.51f,0,-.533f}));
 for(int j=0;j<4;j++){
   float x=1.76f+.422f*j;
   plank(s,{x,.64f,1.04f},{x,1.693f,1.04f},.054f,.061f,ink,WOOD);
   for(int k=-2;k<3;k++)block(s,{x+.081f*k,1.275f,.972f},{.011f,.575f,.02f},ink,WOOD);
 }
 block(s,{2.31f,1.214f,.922f},{1.53f,.619f,.073f},dilute,WOOD);
 block(s,{2.31f,.79f,.922f},{1.53f,.313f,.073f},ink,WOOD);
 auto roof=[](float u,float v){
   float x=u*2-1,z=v*2-1;
   return V(2.472f+(.73f+.36f*abs(z))*x,1.683f+.64f*sq(1-abs(z))+.239f*powf(abs(x),5)*abs(z),.813f+.74f*z);
 };
 s.grid(59,31,ARCH,[&](float u,float v){return Point(roof(u,v),ink,u,v);});
 for(int j=0;j<30;j++)s.tube(13,6,WOOD,j%3?ink:grey,[&](float v){return roof(j/29.f,.5f+.5f*v);},.022f);
 for(float v:{0.f,.5f,1.f})s.tube(42,8,WOOD,dark,[&](float u){return roof(u,v);},.041f);
 for(float x:{1.625f,2.093f,2.624f,3.184f}){
    for(float d:{-1.f,1.f})plank(s,{x,1.399f,1.066f},{x+.198f*d,1.701f,1.374f},.039f,.043f,ink,WOOD);
 }
 for(float d:{-1.f,1.f}){
    float x=2.472f+d*1.09f;
    V a={x,1.91f,1.552f};
    trace(s,a,a+X*d*.039f,a+X*(d*.071f)+Y*.081f,a+X*(d*.06f)+Y*.176f,.034f,.005f,ink,WOOD,9);
    V tip={2.472f+d*.73f,2.317f,.816f};
    trace(s,tip,tip+X*(d*.114f),tip+X*(d*.213f)+Y*.075f,tip+X*(d*.232f)+Y*.132f,.038f,.007f,ink,WOOD,9);
 }
 for(float x:{1.753f,3.011f}){
   V hook={x,1.678f,1.405f};
   Local tether(s,pose(hook,0,.042f*sn(11*s.t+x),-.13f+.139f*sn(s.t*22+x)));
   Local place(s,pose(-hook));
   s.egg({x,1.434f,1.405f},{.076f,.118f,.074f},red,PETAL,13,9);
   s.stick({x,1.338f,1.405f},{x,1.229f,1.405f},.009f,red,PETAL,6);
   s.stick({x,1.529f,1.405f},{x,1.678f,1.405f},.011f,ink,WOOD,6);
 }
}
void worker(Stage&s,V o,V grip,float d,float gust){
 float brace=d>0?g(s.t,.592f,.073f)+g(s.t,.867f,.057f):g(s.t,.741f,.083f)+g(s.t,.947f,.064f);
 V hip=o+Y*(.347f-.052f*brace)-X*(d*(.048f+.034f*gust)),neck=hip+V(-d*(.066f*gust-.031f*brace),.229f,.023f);
 V garb=d>0?red:jade;
 for(float k:{-1.f,1.f}){
   V heel=o+V(k*(d>0?.114f:.161f),.031f,k*.071f);
   V knee=hinge(hip,heel,.21f,.202f,Z*(.733f*k)+X*(d*.775f));
   spindle(s,hip,knee,.061f,.051f,ink,CLOTH,9);
   spindle(s,knee,heel,.051f,.029f,grey,CLOTH,10);
   s.egg(heel+X*(d*.017f),{.067f,.031f,.046f},ink,WOOD,9,6);
   s.egg(heel-Y*.029f,{.083f,.004f,.066f},ink,LINE,8,5);
   V shoulder=neck+V(d*.023f,-.023f,k*.068f);
   V palm=grip+V(d*(.051f-.044f*k),-.012f,-k*.017f);
   V elbow=hinge(shoulder,palm,.214f,.182f,-Y+Z*k*.39f);
   spindle(s,shoulder,elbow,.061f,.068f,garb,CLOTH,10);
   spindle(s,elbow,palm,.065f,.035f,garb,CLOTH,10);
   s.egg(palm,{.031f,.029f,.03f},straw,FACE,10,6);
 }
 V head=neck+Y*(.099f-.018f*brace)+X*(.027f*d*brace);
 spindle(s,hip-Y*.066f,neck,.115f,.077f,garb,CLOTH,13,-.013f);
 spindle(s,hip,hip+Y*.034f,.104f,.106f,d>0?ink:red,CLOTH,14);
 trace(s,neck+V(-.061f*d,.016f,.053f),neck+V(-.066f*d,-.011f,.073f),neck+V(d*.034f,-.046f,.092f),hip+V(d*.039f,.045f,.105f),.014f,.014f,dilute,CLOTH,10);
 trace(s,hip+Z*.082f,hip+V(-.113f,-.06f,.104f),hip+V(-.128f,-.096f,.1f),hip+V(-.103f*gust,-.157f,.099f),.014f,.018f,d>0?ink:red,CLOTH,12);
 s.egg(head,{.066f,.078f,.071f},straw,FACE,14,8);
 s.egg(head+V(.063f*d,-.017f,.02f),{.021f,.016f,.014f},straw,FACE,9,5);
 s.egg(head+V(-.021f*d,.034f,-.007f),{.071f,.059f,.072f},ink,HAIR,12,7);
 s.egg(head+V(-.069f*d,.067f,-.016f),{.047f,.049f,.041f},ink,HAIR,11,6);
 trace(s,head+V(d*.024f,.014f,.074f),head+V(.034f*d,.018f,.072f),head+V(.05f*d,.017f,.066f),head+V(.061f*d,.011f,.057f),.004f,.002f,dark,LINE,5,.003f);
}
float pleat(float u,float v,float t){
 float wind=sn(18*t-4*v);
 float width=.017f+.066f*v;
 float a=(u-v*(.492f+.059f*wind))/width;
 float b=(1-u-v*(.644f-.061f*wind))/width;
 float c=(u-v*.226f)/width;
 float e=(1-u-v*.219f)/width;
 return (.861f*bell(a)+.69f*bell(b)+.37f*bell(c)+.23f*bell(e))*S(0,.19f,v)*S(1.01f,.322f,v);
}
void sheet(Stage&s,float t){
 float gust=.49f+.29f*S(.533f,.722f,t)+.15f*sn(27*t);
 V left={-.41f,.65f,1.805f},right={2.05f,.65f,1.857f};
 float tug=.032f*sn(37*t)+.092f*g(t,.705f,.059f);
 V a=left+V(.115f-.026f*sn(21*t),.532f+.068f*gust+tug,-.017f),b=right+V(-.126f+.023f*sn(23*t),.516f+.084f*gust+.062f*cs(27*t)-.038f*g(t,.742f,.071f),-.014f);
 worker(s,left,a,1,gust);worker(s,right,b,-1,.767f-.162f*sn(28*t));
 auto p=[&](float u,float v){
   float f=sn(pi*u),wave=sn(6*u-16*t-2*v),tip=sn(18*t-5*u);
   V q=mix(a,b,u);
   float x=v*(.161f-.411f*gust-.133f*sn(13*t))+.074f*sn(pi*v)*sn(19*t-3*v)+.068f*v*(u-.5f);
   float sag=-.149f*f*(1.28f-gust);
   float y=sag+v*(1.131f+.487f*gust)+v*(.109f*wave-.091f*f+.096f*tip+.064f*sn(u*7-27*t));
   float z=-(.298f+.27f*(1-gust))*sn(pi*v)+v*.178f*sn(13*t+u*5)+f*(.193f+.239f*sn(17*t-4*v));
   z+=.121f*sn(12*u+3*v-12*t)*v-.203f*pleat(u,v,t);
   return q+V(x,y,z);
 };
 s.grid(92,63,SILK,[&](float u,float v){return Point(p(u,v),rice,u,v);});
 for(int j=0;j<4;j++)s.tube(91,6,LINE,ink,[&](float u){return p(j<2?u:float(j-2),j<2?float(j):u);},[&](float u){return .007f+.008f*sq(sn(9*u+2*j));});
 for(float v:{.023f,.944f,.961f})s.tube(87,5,LINE,v>.95f?jade:grey,[&](float u){return p(u,v)+Z*.004f;},v>.95f?.008f:.004f);
}
void run(Stage&s){
 float t=s.t,drop=S(-.074f,.658f,t),close=S(.34f,1,t);
 s.cam=View(s.W,s.H,{-1.16f+2.47f*close,8.74f-6.13f*drop,11.46f-2.77f*close},{-.615f+1.16f*close,7.864f-6.214f*drop,.65f},1.006f+.061f*close);
 s.def=rice;
 ranges(s);falls(s,t);laundry(s);sheet(s,t);
 s.develop([&](Surface a,int x,int y){
   V p=a.p,n=a.n,c=a.c;
   float light=dot(n,unit(V(-.53f,.82f,.24f)));
   float valley=S(-.6f,-9,p.z);
   float fog=.13f+.57f*valley+.21f*S(-11,-21,p.z);
   float veil=window(.177f,.364f,.409f,.683f,t);
   float mist=fb(.31f*p.x-1.02f*t+.07f*p.y,.63f*p.y-.026f*p.z)+.49f*n2(p.x*.82f-2*t,p.y*1.61f);
   float cloud=.68f*veil*(.41f+.69f*g(p.y,5.73f-5.5f*t,1.79f));
   float air=cloud+.623f*mist+.51f*S(6,.7f,p.y)*valley+.27f*valley;
   air+=.28f*g(p.y,5.29f+.61f*sn(p.x*.61f+t),.91f)*S(2.f,-2.f,p.z);
   air+=.23f*g(p.y,2.51f+.73f*sn(p.x*.87f+t),.93f)*S(1.5f,-1.f,p.z);
   if(s.control){
     if(a.mat==ROCK||a.mat==FIELD)c=mix(ink,dilute,.17f+.70f*S(-.68f,.86f,light));
     else c*=.76f+.32f*pos(light);
     return mix(c,rice,sat(.7f*fog+.73f*veil));
   }
   if(a.mat==ROCK||a.mat==FIELD){
     float U=a.u-.136f*a.v+.122f*sn(1.97f*a.v+.9f*a.u);
     float pressure=n2(5*U,1.41f*a.v),tooth=n2(U*71+a.v*1.13f,a.v*3.6f),edge=rim(s,x,y,2,.009f);
     float brush=n2(U*22,.86f*a.v+2*sn(2.8f*a.u));
     float spread=n2(2.1f*p.x,3.13f*p.y);
     float mass=.32f-.313f*light+.24f*pressure+.081f*brush+.084f*spread;
     float black=.32f*S(.16f,.23f,mass)+.31f*S(.35f,.39f,mass)+.33f*S(.54f,.589f,mass);
     float streak=S(.12f,.4f,tooth+.54f*brush);
     float body=sat(.086f+black*(.43f+.56f*streak)+.28f*mass+.53f*edge);
     c=mix(rice,ink,sat(body));
   }
   if(a.mat==WATER){
     float u=a.u,v=a.v;
     float falling=n2(59*u+sn(v*11-11*t),33*v-45*t);
     float edge=.37f*S(.33f,.49f,abs(u-.5f));
     c=mix(rice,ink,sat(.018f+edge+.136f*falling+.076f*n2(31*u,8*v-10*t)));
   }
   if(a.mat==SILK){
      float crease=.36f*S(.31f,-.65f,light)+.064f*n2(7*a.u,3*a.v)+.023f*n2(29*a.u,18*a.v)+.516f*pleat(a.u,a.v,t);
      c=mix(rice,grey,sat(crease));
   }
   if(a.mat==PETAL||a.mat==FACE||a.mat==CLOTH){
     c*=.81f+.264f*pos(light);c=mix(c,ink,rim(s,x,y,2,.005f)*.73f);
   }
   if(a.mat==LINE||a.mat==WOOD||a.mat==EDGE||a.mat==LEAF)c*=.849f+.21f*pos(light);
   float preserve=S(1.42f,2.05f,p.z);
   float blank=S(.27f,.646f,air-.231f*preserve);
   float amount=sat((1-preserve)*fog+.147f*valley);
   return mix(c,rice,mix(amount,1.f,blank));
 });
 tooth(s,4,2.16f,.018f);
}
}
