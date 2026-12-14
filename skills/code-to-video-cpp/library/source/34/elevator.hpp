#pragma once
#include "atelier.hpp"
namespace elevator{
const V chalk=rgb(0xffecd1),tin=rgb(0xb9d0d0),blue=rgb(0x214871),sea=rgb(0x2b7399),navy=rgb(0x10213e),steel=rgb(0x57798a),red=rgb(0xea3f21),deep=rgb(0x8d221b),gold=rgb(0xf3ab35),paper=rgb(0xe9dcb7);
void tanks(Stage&s){
 for(int i=-3;i<=3;i++){
   V base={3.52f*i+1.23f,-3,-4.1f};
   float H=10.92f+1.72f*sn(i*5+1.72f);
   Local silo(s,pose(base));
   spindle(s,{},Y*H,1.73f,1.73f,chalk,BRICK,84);
   spindle(s,Y*(H-.01f),Y*(H+.82f),1.75f,.23f,tin,BRICK,70);
   spindle(s,Y*(H-.14f),Y*(H+.02f),1.79f,1.79f,blue,ARCH,83);
   spindle(s,Y*(H-.24f),Y*(H-.19f),1.762f,1.762f,chalk,ARCH,67);
   spindle(s,Y*(H+.74f),Y*(H+1.11f),.314f,.314f,blue,ARCH,26);
   // Set the shaft extension where a shaded cylinder meets its neighbour.
   if(i%2){
    for(float d:{-1.f,1.f})s.stick({1.419f+d*.071f,0,1.15f},{1.419f+d*.071f,H,1.15f},.031f,blue,ARCH);
    for(int j=0;j<13;j++)block(s,{1.419f,3+j*.623f,1.17f},{.32f,.052f,.104f},steel,ARCH);
   }
 }
 block(s,{0,11.2f,-4.61f},{30,1.1f,1.16f},chalk,ARCH);
 block(s,{0,10.64f,-4.61f},{30,.17f,1.32f},navy,ARCH);
 for(int i=-19;i<20;i++)block(s,{.66f*i,11.3f,-4.02f},{.45f,.57f,.04f},blue,GLASS);
 block(s,{-4.53f,5.1f,-3.2f},{1.52f,14.68f,2.78f},tin,BRICK);
 block(s,{-4.53f,6.49f,-1.77f},{.82f,10.1f,.064f},blue,ARCH);
 for(int i=0;i<23;i++)block(s,{-4.53f,1.64f+i*.425f,-1.68f},{.83f,.06f,.13f},steel,ARCH);
 for(float d:{-1.f,1.f}){
   float z=-.59f+.599f*d;
   plank(s,{-9,8.93f,z},{10,3.31f,z},.159f,.08f,blue,ARCH);
   plank(s,{-9,9.59f,z},{10,3.97f,z},.087f,.067f,navy,ARCH);
   for(int i=0;i<=29;i++){
     float u=i/23.f;
     V a={-9+15*u,8.94f-4.44f*u,z};
     plank(s,a,a+V(i%2?.62f:-.62f,i%2?.48f:.861f,0),.06f,.067f,steel,ARCH);
   }
 }
 plane(s,{-18,-2,-7},{18,-2,-7},{18,-2,7},{-18,-2,7},blue,FIELD,4,3);
}
void wheels(Stage&s,float x,float d){
 V p={x,.476f,d*.906f};
 Local l(s,pose(p));
 auto hoop=[&](float a,float b,float r,V col,Material m){spindle(s,Z*(a*d),Z*(b*d),r,r,col,m,36);};
 hoop(-.24f,.11f,.486f,navy,LEATHER);
 hoop(.104f,.137f,.33f,tin,STEEL);
 hoop(.136f,.148f,.278f,deep,MATTE);
 hoop(.146f,.189f,.184f,red,MATTE);
 hoop(.181f,.212f,.082f,chalk,STEEL);
 for(int j=0;j<7;j++){
   float a=tau*j/7;
   V o={.14f*cs(a),.14f*sn(a),d*.19f};
   s.egg(o,{.019f,.019f,.014f},chalk,STEEL,9,5);
 }
 if(x<-4){
   for(int i=0;i<2;i++){
    float radius=.579f+.026f*i;
    s.grid(44,2,MATTE,i?red:deep,1.9f,.34f,[&](float u,float v){
      float a=pi*u;return V(radius*cs(a),radius*sn(a),d*(.179f-v*.446f));
    });
   }
   s.grid(44,1,MATTE,red,1.92f,.066f,[&](float u,float v){float a=u*pi;return V(cs(a),sn(a))*(.553f+.054f*v)+Z*d*.181f;});
 }
}
void truck(Stage&s,float gate){
 block(s,{-3.014f,-.117f,0},{6.381f,.234f,2.34f},blue,STEEL);
 block(s,{-3.014f,-.081f,1.17f},{6.4f,.044f,.032f},chalk,STEEL);
 block(s,{-2.98f,.594f,0},{5.481f,.321f,1.24f},navy,LEATHER);
 block(s,{-1.778f,1.068f,0},{3.289f,.192f,2.132f},deep,MATTE);
 s.grid(36,29,PAINT,[&](float u,float v){
   float y=1.154f+(1-.216f*gate)*(1.01f+.34f*sn(pi*u))*(.83f+.179f*sn(v*pi))*(1-.725f*S(.21f,0,u)*S(.136f,.94f,gate));
   return Point({-3.32f*u,y,(2*v-1)*.995f},gold,v,u);
 });
 s.grid(29,5,PAINT,[&](float u,float v){
   return Point({-.01f,1.153f+v*(1-.216f*gate)*(.866f+.17f*sn(pi*u))*(1-.725f*S(.136f,.94f,gate)),1.97f*(u-.5f)},gold,u,0);
 });
 block(s,{-3.386f,1.706f,0},{.162f,1.259f,2.051f},red,MATTE);
 for(float d:{-1.f,1.f}){
   float z=.994f*d;
   block(s,{-1.715f,1.674f,z},{3.344f,1.064f,.092f},red,MATTE);
   for(int j=0;j<3;j++)block(s,{-1.736f,1.388f+j*.274f,z+.061f*d},{3.36f,.029f,.046f},deep,MATTE);
   for(int j=0;j<6;j++)block(s,{-.105f-j*.646f,1.686f,z+.086f*d},{.104f,1.117f,.082f},red,MATTE);
   for(float y:{1.166f,2.216f})block(s,{-1.731f,y,z+.079f*d},{3.451f,.101f,.126f},red,MATTE);
   block(s,{-1.741f,2.274f,z+.087f*d},{3.487f,.038f,.135f},chalk,STEEL);
   for(float x:{-5.272f,-1.71f,-.642f})wheels(s,x,d);
   block(s,{-4.21f,.474f,d*.879f},{1.149f,.172f,.526f},deep,MATTE);
   block(s,{-4.17f,.564f,d*.879f},{1.17f,.047f,.531f},chalk,STEEL);
 }
 // Rounded truck nose and low cab, with an inset window in the doors.
 {
  Local cab(s,pose({-4.109f,0,0}));
  loft(s,{{.56f,.661f,.773f},{.703f,.721f,.905f},{1.589f,.701f,.904f},{1.671f,.682f,.883f},{2.201f,.57f,.819f,.079f},{2.352f,.502f,.754f,.077f},{2.401f,.259f,.427f,.067f}},red,MATTE,54,.285f);
  loft(s,{{2.279f,.619f,.851f,.061f},{2.332f,.599f,.851f,.054f},{2.388f,.516f,.791f,.074f},{2.418f,.341f,.601f,.066f},{2.433f,.017f,.042f,.058f}},deep,MATTE,44,.289f);
  for(float d:{-1.f,1.f}){
   V a={-.562f,1.663f,d*.887f},b={.485f,1.663f,d*.895f},c={.471f,2.242f,d*.841f},e={-.39f,2.24f,d*.84f};
   plane(s,a,b,c,e,blue,GLASS);
   for(auto edge:{std::pair{a,b},std::pair{c,e},std::pair{a,e},std::pair{b,c}})s.stick(edge.first,edge.second,.025f,deep,MATTE,8);
   block(s,{.38f,1.465f,.929f*d},{.195f,.039f,.05f},chalk,STEEL);
   block(s,{.041f,.914f,.913f*d},{.852f,.047f,.048f},gold,GOLD);
   s.stick({-.37f,1.969f,.876f*d},{-.594f,2.035f,1.122f*d},.024f,steel,STEEL);
   block(s,{-.594f,2.065f,1.122f*d},{.09f,.189f,.071f},navy,STEEL);
  }
  plane(s,{-.697f,1.692f,-.724f},{-.697f,1.692f,.724f},{-.498f,2.236f,.693f},{-.498f,2.236f,-.693f},sea,GLASS);
  s.stick({-.697f,1.692f,0},{-.498f,2.236f,0},.026f,tin,STEEL);
 }
 {
  Local hood(s,pose({-5.303f,0,0}));
  loft(s,{{.681f,.673f,.612f},{1.204f,.685f,.667f},{1.398f,.662f,.623f},{1.515f,.635f,.527f},{1.567f,.612f,.069f}},red,MATTE,43,.31f);
  for(int i=0;i<8;i++)block(s,{-.368f+.087f*i,1.259f,.665f},{.026f,.212f,.034f},deep,MATTE);
  block(s,{-.681f,1.055f,0},{.074f,.682f,1.124f},navy,STEEL);
  for(int i=-6;i<=6;i++)block(s,{-.731f,1.071f,i*.083f},{.038f,.614f,.035f},tin,STEEL);
  block(s,{-.721f,.53f,0},{.137f,.145f,1.891f},chalk,STEEL);
  for(float d:{-1.f,1.f}){
    spindle(s,{-.57f,1.031f,.751f*d},{-.716f,1.031f,.751f*d},.151f,.141f,deep,MATTE,19);
    spindle(s,{-.715f,1.031f,.751f*d},{-.743f,1.031f,.751f*d},.112f,.118f,chalk,LAMP,17);
  }
 }
 Local door(s,pose({0,2.24f,0},0,0,gate));
 block(s,{0,-.536f,0},{.113f,1.117f,2.126f},deep,MATTE);
 for(int j=-2;j<=2;j++)block(s,{.059f,-.546f,.458f*j},{.056f,1.12f,.094f},red,MATTE);
 block(s,{0,-1.097f,0},{.169f,.107f,2.163f},red,MATTE);
 spindle(s,{0,0,-1.128f},{0,0,1.127f},.084f,.084f,chalk,STEEL,18);
}
void pit(Stage&s,V pivot,float theta){
 block(s,{-1,.311f,0},{5.489f,.347f,2.051f},steel,ARCH);
 for(float d:{-1.f,1.f}){
    V a={-3.114f,.465f,.731f*d},b=pivot+roll({-3.6f,-.244f,.731f*d},theta);
    spindle(s,a,mix(a,b,.69f-.18f*abs(theta)),.208f,.221f,navy,STEEL,26);
    spindle(s,mix(a,b,.43f),b,.16f,.152f,tin,STEEL,27);
    spindle(s,b-.17f*Z,b+.17f*Z,.221f,.224f,blue,STEEL,23);
    for(int j=0;j<3;j++){
      float x=-3.61f+2.491f*j;
      plank(s,{x,-2,d*1.028f},{x,.502f,d*1.028f},.18f,.18f,navy,ARCH);
      if(j)plank(s,{x,-1.676f,d*1.026f},{x-2.49f,.267f,d*1.026f},.148f,.185f,blue,ARCH);
    }
 }
 block(s,{1.486f,.993f,0},{.58f,1.93f,1.84f},blue,ARCH);
 spindle(s,pivot-Z*1.294f,pivot+Z*1.294f,.186f,.186f,navy,STEEL,27);
 V o={3.463f,.033f,0};
 Local l(s,pose(o));
 loft(s,{{-2,.691f,.482f},{-1.39f,.689f,.491f},{-.06f,1.676f,1.446f},{.09f,1.733f,1.509f}},steel,ARCH,29,.19f);
 for(float d:{-1.f,1.f}){
   block(s,{0,.123f,d*1.482f},{3.441f,.206f,.147f},blue,ARCH);
   block(s,{d*1.686f,.123f,0},{.17f,.206f,3.089f},navy,ARCH);
   for(int j=-2;j<=2;j++)plank(s,{j*.806f,0,d*1.446f},{j*.306f,-1.399f,d*.483f},.098f,.098f,blue,ARCH);
 }
 block(s,{0,.242f,1.533f},{3.498f,.052f,.121f},chalk,ARCH);
}
void fall(Stage&s,float t,float theta,V pivot,float gate){
 const float begin=.447f;
 float clock=(t-begin)/.235f;
 if(clock<0)return;
 V lip=pivot+roll({-.029f,1.242f+.107f*S(.3f,1.21f,gate),0},theta);
 auto flight=[&](float u,float age,float scatter){
   float z=2*u-1,release=clock-age;
   float v=1.619f+.143f*sn(15*u-4*release)+.103f*sn(23*u+5*release)+.081f*sn(77*u-6*release);
   float h=3.45f*(.19f*age+.81f*age*age)+.071f*age*sn(13*u-3*release);
   float spread=.851f+.172f*age+.094f*age*sn(11*u+7*release);
   return lip+V(age*v+scatter*age, -h, z*spread+.05f*age*sn(5*release));
 };
 // The middle escapes before the shoulders. Keep the same release time along each trajectory.
 for(int i=0;i<55;i++){
   float z=(i+.5f)/55,u=(2*z-1);
   float start=.041f+.101f*sq(u)+.073f*noise(i,478)+.035f*sn(21*z);
   float age=min(1.041f,clock-start);
   if(age<=0)continue;
   float scatter=.122f*randpm(i,934);
   s.grid(11,41,PAINT,[&](float a,float b){
     float angle=tau*a,f=age*b;
     V o=flight(z,f,scatter);
     float radius=(1-.46f*f)*(.929f+.061f*sn(17*f-12*clock+23*z))*(1-.85f*S(.91f,1.f,b));
     V p=o+V((.064f+.041f*gate)*radius*cs(angle),.065f*radius*cs(angle),.026f*sn(angle)*(.573f+radius));
     return Point(p,gold,z+.027f*sn(angle),f);
   },true);
 }
 float growth=S(.643f,.993f,t);
 if(growth>.0001f){
   s.grid(75,32,PAINT,[&](float u,float v){
     float r=1.295f*v*(1+.039f*sn(8*tau*u+1.11f*v));
     float h=.039f*sn(11*u*tau-4*v)+.032f*sn(15*v+17*u);
     return Point({3.549f+r*sn(tau*u),-.156f+(.369f+.429f*growth)*(1-.971f*v)+h*v,.84f*r*cs(tau*u)},gold,u,v);
   },true);
 }
 for(int i=0;i<1492;i++){
   float z=i<388?.92f+.097f*noise(i,42):noise(i,42),speed=.922f+.198f*noise(i,534);
   float age=frac(noise(i,492)+clock*speed)*1.087f;
   float start=.088f*sq(2*z-1)*noise(i,816);
   if(age>clock*speed-start)continue;
   float drift=.46f*randpm(i,695);
   V p=flight(z,age,drift)+V(.054f*randpm(i,23),.043f*randpm(i,63),.113f*age*randpm(i,144));
   if(p.y<.034f)continue;
   float r=.009f+.017f*noise(i,161);
   s.egg(p,{r*1.02f,r*1.61f,r},gold,GEM,6,4,pose({},0,0,-.43f+.57f*randpm(i,74)));
 }
 // Individual kernels rebound from a rising pile. Clip new trajectories at their exact first contact.
 for(int i=0;i<384;i++){
   float a=noise(i,89)*tau,rate=2.563f+.91f*noise(i,498),k=frac(noise(i,81)+clock*rate);
   float start=.851f+.121f*noise(i,533);
   if(clock-start<k/rate)continue;
   float rad=.093f+.361f*noise(i,717)+k*(.52f+.478f*noise(i,519));
   float h=.155f+.336f*growth+(.151f+.419f*noise(i,976))*4*k*(1-k)-.37f*k;
   V p={3.632f+cs(a)*rad+.112f*k,h,sn(a)*rad*.874f};
   float r=.013f+.014f*noise(i,99);
   s.egg(p,{r*1.28f,r*.83f,r},gold,GEM,6,4,pose({},0,0,11*k+i*12));
 }
}
void run(Stage&s){
 float t=s.t,hoist=S(.054f,.819f,t),look=S(0,1,t);
 float theta=-.488f*hoist-.013f*g(t,.797f,.04f);
 V pivot={1.56f,1.77f,0};
 float gate=1.589f*S(.405f,.579f,t)+.173f*g(t,.561f,.033f)-.106f*g(t,.645f,.04f)+.027f*sn(47*t)*S(.534f,.7f,t);
 s.cam=View(s.W,s.H,{6.86f+.84f*look,1.14f+2.16f*look,17.23f},{-.134f+.591f*look,2.82f+.411f*look,0},1.436f-.142f*look);
 s.def=rgb(0x5896b9);
 s.shadows(1232,{-9.84f,13.71f,12.27f},{-.1f,2.262f,0},1.34f);
 tanks(s);pit(s,pivot,theta);
 {
  Local ride(s,pose(pivot,0,0,theta));truck(s,gate);
 }
 fall(s,t,theta,pivot,gate);
 s.develop([&](Surface a,int x,int y){
   V n=a.n,p=a.p,c=a.c,L=unit(s.light.f.p-p);
   float l=dot(n,L),cast=s.visibility(p,.028f);
   if(s.control)return c*(.54f+.51f*pos(l)*cast)+V(1,5,11);
   // Extend the top gallery and hopper diagonals beyond the physical shadow.
   float top=p.y+.619f*p.x+.082f*p.z-4.73f;
   float low=p.y-.558f*p.x+.087f*p.z-.042f;
   float slope=p.x+.612f*p.y-.18f*p.z;
   float cut=std::max(S(-.027f,.007f,top)*S(1.38f,1.355f,top),S(.03f,-.01f,low));
   float skive=S(.024f,-.01f,slope+1.28f)*S(-4.19f,-4.14f,slope);
   float plane=dot(n,unit(V(-.68f,.41f,.769f)));
   float grad=smooth(sat(.53f+.52f*plane));
   if(a.mat==BRICK){
    V v=mix(rgb(0x42628a),chalk,grad);
    v=mix(v,sea,.51f*skive);
    v=mix(v,mix(blue,sea,grad),.85f*cut);
    return v;
   }
   if(a.mat==GEM){
     V kernel=mix(rgb(0xca6b19),rgb(0xffed91),.34f+.66f*grad);
     return mix(kernel,blue*.43f+kernel*V(.72f,.596f,.41f),.737f*S(.032f,-.03f,low));
   }
   if(a.mat==PAINT||a.mat==SILK){
      float streak=sn(a.u*42+1.17f*sn(8*a.v-19*t))+.32f*sn(183*a.u-15*a.v+32*t);
      streak+=.26f*sn(26*a.v-87*t+19*a.u);
      float grain=n2(a.u*144,a.v*93-99*t);
      V v=mix(rgb(0xb05411),rgb(0xffda67),sat(.59f+.19f*streak+.18f*grad+.23f*grain));
      if(a.mat==SILK)v=paper;
      return mix(v,blue*.72f+v*V(.61f,.41f,.23f),.91f*S(.032f,-.03f,low));
   }
   if(a.mat==GLASS){
    float reflection=S(.022f,-.02f,p.x+p.y*.051f+2.337f-.954f*look);
    return mix(blue,tin,.12f+.61f*reflection);
   }
   V v=c*(.51f+.57f*grad);
   if(a.mat==STEEL)v=mix(v,tin,.22f*grad);
   if(a.mat==MATTE)v+=red*(.087f*grad);
   if(a.mat==LAMP)return chalk;
   if(a.mat==ARCH)return mix(v,navy,.62f*cut);
   if(a.mat==FIELD)return blue*.63f;
   return mix(v,navy*.87f+v*.32f,.38f*cut+.24f*(1-cast));
 });
 tooth(s,1.9f,.93f,.041f);
}
}
