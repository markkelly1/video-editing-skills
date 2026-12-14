// Bright seafront at the end of summer. Metres, Y up, Z towards the audience.
#pragma once
#include "stage.hpp"
constexpr V red{.99f,.047f,.012f},gold{1,.564f,.024f},cream{.984f,.89f,.67f},azure{.016f,.268f,.641f},mint{.061f,.609f,.417f},navy{.028f,.054f,.11f},timber{.301f,.141f,.051f};
constexpr float radius=.427f;
constexpr float times[]={0.6902083f,1.7372917f,2.5235417f,3.0706250f,3.4764583f,3.7372917f,3.9039583f};
float run(float t){return 2.81f*t-.179f*t*t-.0095f*t*t*t;}
float east(float t){return -4.71f+run(min(t,5.242f))-.115f*s(5.19f,6.12f,t);}
float swash(float x,float t){
 return -.835f+.199f*x+.157f*sinf(1.242f*x-2.09f*t)+.041f*noise2(x*4.4f,t*1.4f)+1.612f*s(3.13f,5.27f,t)-.55f*s(5.19f,6.44f,t);
}
float swell(float x,float z,float t){
 float q=swash(x,t)-z;
 return .027f*s(-.13f,.11f,q)+.041f*bell((q-.087f)*8.6f)+.014f*s(0,.3f,q)*sinf(z*9+x*1.6f-t*4);
}
struct Flight{V centre;M spin;float squash;};
Flight pose(float t){
 float h=0,squash=0;
 if(t<times[0])h=(times[0]-t)*(2.48f+3.92f*t);
 for(int i=0;i<7;i++){
  if(i<6&&t>=times[i]&&t<times[i+1])h=4.905f*(t-times[i])*(times[i+1]-t);
  squash+=.12f*bell((t-times[i])/.045f)*powf(.728f,float(i));
 }
 float x=east(t),z=-.457f+1.043f*s(-.64f,4.09f,t)+.144f*s(4.44f,5.81f,t);
 h+=radius*(1-squash)+swell(x,z,t)*s(3.8f,4.8f,t);
 float roll=-1.682f*min(t,1.725f)-1.87f*(x-east(min(t,1.725f)));
 return {{x,h,z},rz(roll)*ry(.382f*t)*rx(.91f+t*.258f),squash};
}
V panel(float f){
 constexpr V dye[]={azure,cream,red,cream,gold,cream};
 return dye[min(5,max(0,int(f*6)))];
}
void beachBall(Stage& S,float t){
 Flight a=pose(t);
 for(int k=0;k<6;k++){
  S.grid(GLAZE,22,64,[&](float u,float v){
   float z=(u+k)/6.f;
   V d=rotcircle(z)*sinf(pi*v)-Y*cosf(pi*v);
   float pinch=1-.014f*bell((u-.5f)*8.5f)*.22f-.016f*bell(min(u,1-u)*29);
   V q=a.spin*d*(radius*pinch);
   q.y*=1-a.squash;q.x*=1+a.squash*.365f;q.z*=1+a.squash*.365f;
   return Vertex{a.centre+q,panel((k+.5f)/6),{u,v,float(k)}};
  });
 }
 for(int k:{-1,1}){
  V n=a.spin*Y*float(k);
  V q=a.centre+n*V{1+.365f*a.squash,1-a.squash,1+.365f*a.squash}*(radius*.986f);
  S.ell(PAINT,q,{.089f,.089f,.012f},cream,orient(n),32);
  S.ring(PAINT,q+n*.004f,orient(n),.086f,.0031f,red*.79f,36,7);
 }
 for(int i=0;i<5;i++){
  float age=t-times[i];
  if(age<0||age>.367f)continue;
  Flight impact=pose(times[i]);
  for(int j=0;j<52;j++){
   int id=i*312+j;
   V e=rotcircle(rnd(id+88));
   V p=impact.centre-Y*impact.centre.y+e*(.171f+age*(.62f+.47f*rnd(id+91)))+X*(age*.32f);
   p.y+=age*(.87f+.92f*rnd(id*697)-age*4.91f)*powf(.8f,i);
   float size=.0041f+.0031f*rnd(id+969);
   if(p.y>.003f)S.ell(PAINT,p,gray(size),cream,M{},6);
  }
 }
}
void resort(Stage& S,float t){
 // Weathered wooden pier. Each opening remains open to the water and sky.
 S.box(WOOD,{7.19f,1.411f,-22.35f},{8.136f,.128f,1.74f},timber);
 S.box(PAINT,{7.19f,1.461f,-20.59f},{8.166f,.126f,.064f},cream);
 for(int i=0;i<19;i++){
  float x=-.85f+i*.895f;
  for(float z:{-20.71f,-23.8f}){
   S.bar(WOOD,{x,-.27f,z},{x,1.41f,z},.073f,timber*.53f,8);
   S.bar(WOOD,{x,.059f,z},{x+.881f,1.406f,z},.041f,timber*.59f,6);
  }
  S.bar(METAL,{x,1.55f,-20.59f},{x,2.06f,-20.59f},.023f,cream,6);
 }
 for(float y:{1.84f,2.05f})S.bar(PAINT,{-.87f,y,-20.59f},{15.32f,y,-20.59f},.023f,cream,6);
 for(int i=0;i<11;i++){
  float x=.133f+i*1.414f;
  if(i>1&&i<6)continue;
  V c=i%2?red:azure;
  S.box(PAINT,{x,2.122f,-22.13f},{.664f,.57f,.47f},cream);
  S.box(PAINT,{x,2.161f,-21.65f},{.48f,.391f,.034f},c);
  S.box(PAINT,{x,2.249f,-21.61f},{.391f,.216f,.011f},navy);
  for(float k:{-1.f,1.f})S.box(PAINT,{x+k*.337f,2.915f,-22.13f},{.431f,.048f,.556f},c,rz(-k*.49f));
  S.bar(METAL,{x,3.116f,-22.1f},{x,3.938f,-22.1f},.021f,cream);
  S.grid(CLOTH,11,4,[&](float u,float v){
   V p={x+.532f*u,3.92f-.309f*v+.038f*sinf(5.2f*t+x+u*9)*u,-22.10f+.09f*sinf(8*t+x+9*u)*u};
   return Vertex{p,c,p};
  });
 }
 // Slowly turning wheel, open trusses and gravity-hung gondolas.
 V centre={5.643f,4.31f,-22.54f};
 M A=ry(.23f);
 for(int k:{-1,1}){
  for(int v:{-1,1})S.bar(PAINT,centre+A*Z*(.39f*k),centre+V{1.369f*v,-2.85f,.69f*k},.078f,cream,9);
  S.ring(PAINT,centre+A*Z*(.28f*k),A,2.292f,.035f,cream,84,7);
  S.ring(PAINT,centre+A*Z*(.28f*k),A,2.134f,.034f,red,84,7);
 }
 S.solid(PAINT,centre-Z*.48f,centre+Z*.483f,.202f,red,-1,24);
 for(int i=0;i<16;i++){
  V spoke=A*rz(i*tau/16-t*.153f)*X*2.291f;
  V p=centre+spoke;
  S.bar(METAL,centre,p,.026f,cream,6);
  S.bar(PAINT,p-Z*.27f,p+Z*.27f,.038f,navy,7);
  S.bar(PAINT,p,p-Y*.36f,.031f,navy,6);
  S.box(PAINT,p-Y*.336f,{.175f,.127f,.228f},i%3==0?red:i%3==1?gold:azure);
 }
 // Parasols and striped canvas chairs stand on the dry end of the beach.
 for(int j=0;j<3;j++){
  V p={-6.766f-2.86f*j,0,-.609f-.73f*j};
  V c=j%2?azure:red;
  S.bar(WOOD,p,p+Y*2.01f,.024f,cream);
  for(int k=0;k<14;k++){
   S.grid(CLOTH,9,11,[&](float u,float v){
    V d=rotcircle((u+k)/14.f);
    float h=2.022f-.491f*powf(v,1.57f)-.09f*sinf(pi*u)*pow8(v);
    float flap=pow8(v)*.031f*sinf(3*t+k);
    return Vertex{p+d*(1.31f*v)+Y*(h+flap),k%2?c:cream,d};
   });
  }
  for(int side:{-1,1}){
   V b=p+X*side*.67f+Z*.58f;
   for(int i=0;i<9;i++){
    V q=b+X*(i-4)*.051f;
    S.box(CLOTH,q+Y*.502f-Z*.121f,{.026f,.43f,.011f},i%2?azure:cream,rx(-.493f));
   }
   for(int k:{-1,1}){
    V v=b+X*k*.25f;
    S.bar(WOOD,v-Z*.26f,v+Z*.24f+Y*.39f,.018f,timber);
    S.bar(WOOD,v+Z*.18f,v-Z*.381f+Y*.94f,.017f,timber);
   }
  }
 }
}
