#pragma once
namespace C {
enum {SHELL=1,RIM,RUBBER,SHOE,ROLLER,TRACK,LEATHER,SCREEN,OTHER,GROUND,LED=20};
const Ink jet(0x20223b,RUBBER),plum(0x513739,LEATHER),gold(0xe9b53d,RIM),silver(0xc8cdc6,RIM),blue(0x138d9e,SHELL),navy(0x203952,SHELL),
 yellow(0xffb916,SHELL),red(0xdd2716,SHELL),white(0xf1e7cd,SHELL),green(0x5dffa8,LED),tungsten(0xffefb1,LED);
constexpr float top=1.523f,half=.212f,drop=2.063f;
inline float push(float f){return ease(24.f,77.f,f)*(1-ease(79.f,119.f,f));}
inline float piston(float f){return -.199f+1.854f*sinf(-.528f+.952f*push(f));}
inline float flight(float f){return max(0.f,f-68.f);}
inline float ramp(float f){
 float u=flight(f);
 if(u==0)return max(.0f,piston(f)+.525f);
 float x0=piston(68)+.525f;
 return x0+min(1.f,u/20.f)*(drop-x0-.041f)+.041f*ease(19.5f,25.f,u);
}
struct Sorter:Stage{
 int patch=0;
 void belt(float y,float z,float v,bool feed=false){
   float tx=fract(v/.219f)*.219f;
   box({0,y-.203f,z},{20,.216f,1.133f},navy);
   for(int j=-31;j<=31;j++){
    float x=j*.219f+tx;
    rod({x,y-.105f,z-.556f},{x,y-.105f,z+.556f},.1048f,Ink(0x97ada8,ROLLER),12);
   }
   for(int g:{-1,1}){
    box({0,y-.142f,z+g*.589f},{19,.327f,.081f},feed?blue:navy);
    box({0,y+.026f,z+g*.591f},{19,.017f,.091f},silver);
    if(feed&&g==1){
      box({0,y-.42f,z+g*.533f},{19,.419f,.12f},yellow);
      for(int i=-21;i<=21;i++)box(Basis{{i*.44f,y-.412f,z+.608f}}.roll(-.51f),O,{.224f,.422f,.021f},jet);
    }
    for(int k=-10;k<=10;k++){
     float x=k*.776f;
     rod({x,y-.119f,z+g*.631f},{x,y-.119f,z+g*.657f},.056f,jet,6);
     rod({x,y-.119f,z+g*.646f},{x,y-.119f,z+g*.673f},.031f,gold,6);
    }
   }
 }
 void hall(float f,float x){
   belt(top,0,x,true);
   box({0,.489f,0},{18,.983f,1.1f},blue);
   box({0,-.461f,2.62f},{55,.185f,47},{0x79b8bb,GROUND});
   for(int j=0;j<5;j++){
     if(f<61||(j>0&&f<77)||(j>2&&f<90))continue;
     belt(0,drop+j*1.191f,x+.23f*j-(j%2?.061f:.011f*float(j))*(f-96));
   }
   box({0,1.72f,-2.66f},{25,4.88f,.15f},blue);
   for(int j=-8;j<=8;j++){
     box({1.082f*j,2.47f,-2.52f},{1.035f,1.92f,.17f},white);
     for(int k=0;k<4;k++)box({1.082f*j,2.13f+k*.195f,-2.42f},{.807f,.052f,.061f},jet);
     box({1.082f*j,3.164f,-2.39f},{.712f,.104f,.089f},tungsten);
   }
   for(int i=0;i<4;i++){
     rod({-10,.95f+i*.17f,-1.27f},{11,.95f+i*.17f,-1.27f},.073f,i%2?gold:red);
     for(int k=-8;k<=8;k++)rod({1.02f*k,.95f+i*.17f,-1.27f},{1.02f*k+.039f,.95f+i*.17f,-1.27f},.096f,silver,11);
   }
   // Shuttling base. Parallel crank arms keep the red pusher square to the belt.
   float reach=piston(f);
   float u=x-sqrtf(2.63f*2.63f-sq(reach+1.323f));
   box({x,1.758f,reach},{1.318f,.344f,.136f},red);
   rounded({{x,1.762f,reach-.035f}},O,{1.445f,.421f,.192f},.084f,red,3);
   box({x,1.775f,reach+.068f},{1.24f,.147f,.026f},jet);
   for(int i:{-1,1}){
     V p={x+i*.533f,2.11f,reach-.097f},q={u+i*.533f,2.11f,-1.42f};
     beam(p,q,.139f,.098f,red);
     for(V k:{p,q}){
       rod(k-.13f*Y,k+.058f*Y,.106f,navy,18);
       rod(k+.052f*Y,k+.087f*Y,.074f,gold,6);
     }
     rod(p-Y*.058f,q-Y*.058f,.037f,silver);
     rod(p-Y*.042f,p-Y*.267f,.046f,silver);rod(q-Y*.061f,q-Y*.41f,.047f,silver);
   }
   for(float h:{1.558f,1.827f})rod({-9,h,-1.242f},{9,h,-1.242f},.054f,silver);
   box({u,1.628f,-1.548f},{1.443f,.328f,1.05f},navy);
   box({u,1.756f,-1.548f},{1.372f,.119f,.948f},red);
   for(int i=0;i<7;i++)box({x-.49f+i*.161f,1.977f,reach-.028f},{.085f,.023f,.071f},i/7.f<push(f)?green:jet);
 }
 void suitcase(Basis b,int seed,bool hero=false,bool detailed=false){
   bool large=hero||detailed;
   constexpr unsigned colors[]={0xfcc33f,0x71c4b1,0x258b9d,0x9e6683,0xE0a254,0x485690,0xa4c9a5,0xcba97e};
   Ink color=hero?Ink(0xfd5317,SHELL):Ink(colors[int(randf(seed)*8)%8],SHELL);
   // Two equal shell halves and a recessed black zip, with brass corner caps.
   int d=hero?4:1;
   rounded(b,{0,.099f,0},{1.412f,.227f,.919f},.097f,color,d);
   rounded(b,{0,-.121f,0},{1.411f,.185f,.919f},.082f,color,d);
   rounded(b,{0,-.022f,0},{1.381f,.069f,.903f},.032f,jet,1);
   for(int j:{-1,1}){
     for(int k:{-1,1}){
       Basis clasp=b.shift({j*.558f,-.014f,k*.454f});
       box(clasp,O,{.142f,.159f,.052f},hero?gold:plum);
       box(clasp,{.0f,0,k*.033f},{.084f,.078f,.014f},hero?plum:gold);
       if(large){
         for(int g:{-1,1})rod(clasp.at(g*.048f,.051f,k*.023f),clasp.at(g*.048f,.051f,k*.032f),.009f,silver,7);
         bulb(b,{j*.636f,.13f,k*.389f},{.073f,.074f,.074f},gold,14,7);
       }
     }
     box(b,{j*.543f,.211f,0},{.105f,.031f,.772f},plum);
     if(large)for(int k=-3;k<=3;k++)rod(b.at(j*.542f,.225f,k*.104f),b.at(j*.542f,.231f,k*.104f),.009f,gold,7);
     for(int k:{-1,1})rod(b.at(.699f*j,.023f,k*.171f),b.at(.725f*j,.023f,k*.171f),.044f,gold,9);
     wire(large?18:8,large?8:5,[&](float u){
       return b.at(j*(.717f+.097f*(1-p4(2*u-1))),.033f,(u-.5f)*.343f);
     },.026f,plum);
   }
   auto tag=[&](float u,float v,float extra){
      float y=.221f,z=0;float s=v*1.649f-.299f;
      if(s<0){y=.112f+s;z=-.469f-extra;}
      else if(s<.164f){float a=s*(pi/2)/.164f;y=.112f+(.109f+extra)*sinf(a);z=-.36f-(.109f+extra)*cosf(a);}
      else if(s<.884f){y=.221f+extra;z=s-.524f;}
      else if(s<1.048f){float a=(s-.884f)*(pi/2)/.164f;y=.112f+(.109f+extra)*cosf(a);z=.36f+(.109f+extra)*sinf(a);}
      else {y=.112f-(s-1.048f);z=.469f+extra;}
      return b.at((u-.5f)*.927f,y,z);
   };
   if(hero)patch=tris.size();
   grid(1,hero?76:22,[&](float u,float v){return tag(u,v,.006f);},hero?Ink(0xffefcf,SCREEN):Ink(0xffefcf,OTHER));
   if(!hero){
     // Store the grid origin as a surface identifier for UV recovery after projection.
     int base=tris.size()-44;
     for(int i=base;i<int(tris.size());i++)tris[i].ink.color.x=float(base);
   }
   for(int i:{0,1})wire(hero?51:15,5,[&](float v){return tag(i,v,.01f);},.009f,hero?navy:plum);
 }
};
struct Sort{
 float f,x;
 Sorter& scene;
 V sky(V){return rgb(0x9dded3);}
 V powder(V uv,bool changing){
  float x=uv.x,y=uv.y*1.779f;
  float spot=1-ease(.291f,.321f,mag(wrap(x*5),wrap(y*5)));
  float check=(int(x*6)+int(y*6))&1;
  if(x<.027f||x>.973f)return V(.114,.137,.16);
  if(!changing)return mix(rgb(0xf6f0cd),rgb(0x17212a),spot);
  if(control)return mix(rgb(0xf6f0cd),rgb(0x17212a),f<53?spot:check);
  // A travelling common electrode clears the old pattern. Clusters settle independently.
  float j=noise(x*21,y*23),grain=noise(x*227,y*227),q=noise(x*67,y*67);
  float time=f-32.f - 21.f*x-4.1f*y-2.1f*j-1.53f*q-1.48f*grain;
  float ink=mix(spot,1-spot,ease(.0f,4.2f,time));
  ink=mix(ink,.035f+.049f*q,ease(4.4f,9.f,time));
  ink=mix(ink,check,ease(9.f,14.6f,time));
  float halo=.07f*spot*ease(5.f,11.f,time)*(1-ease(19.f,28.f,time));
  float beads=mag(wrap(x*131.f),wrap(y*131.f));
  float grainFade=.76f+.22f*ease(.708f,.26f,beads);
  return mix(V(.97,.942,.83),V(.069,.079,.084),ink+halo)*(.97f+.065f*grain+.035f*q+.126f*(grainFade-.896f))+V(.026f*q);
 }
 V surface(Pixel a,const Raster& z){
    V p=a.p,n=a.n,r=reflect(a.ray,n),c=a.ink.color;
    int m=a.ink.mat;
    float l=a.l*sat(a.nd),v=1-a.nv;
    if(m==LED)return c*1.36f;
    if(m==SCREEN||m==OTHER){
      c=powder(patchUV(z,scene,a,m==SCREEN?scene.patch:int(c.x),1,m==SCREEN?76:22),m==SCREEN);
      c*=V(.69,.72,.79)+V(.41,.34,.26)*l+.134f*n.y;
      if(control)c+=V(.42f)*p16(sat(r.y));
    }else{
     V fill=V(.56,.616,.66)+V(.66,.52,.29)*l+V(.106,.11,.142)*n.y;
     c*=fill;
     if(m==ROLLER||m==RIM){
       c=c*(V(.38f)+.59f*gloss(r))+V(.36f,.421f,.46f)*pulse(r.y-.49f,.078f,.096f);
     }
     if(m==SHELL||m==RIM)c+=V(.86,.73,.56)*(.71f*p32(sat(dot(r,z.light.z)))+.26f*p4(v));
     if(m==LEATHER)c*=.917f+.09f*nr((p-X*x)*122);
    }
    float occ=max(.147f,1-1.431f*a.ao);
    return mix(c*occ,V(.644,.801,.78),ease(5.f,14.f,a.d)*.55f);
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,x=(f-68)*.044f,z=ramp(f);
 float land=ease(64.f,98.f,f);
 float u=flight(f);
 float y=top+half+.026f-top*min(1.f,sq(u/20.25f));
 float bounce=max(0.f,u-20.25f);
 y+=.139f*expf(-.114f*bounce)*fabsf(sinf(bounce*.39f));
 float tilt=.42f*ease(66.f,84.f,f)*(1-ease(84.f,89.f,f))-.126f*sinf(bounce*.43f)*expf(-bounce*.109f);
 Basis hero=Basis{{x,y,z}}.pitch(tilt).roll(.126f*sinf(pi*land)*sinf(.08f*f));
 Sorter s;s.spans=true;s.hall(f,x);
 for(int j=-5;j<=5;j++)if(j&&fabsf(float(j))<(f<52?1.51f:5.54f))s.suitcase({{x+j*1.78f,top+half+.028f,0}},j+100,false,abs(j)==1);
 for(int i=0;i<5;i++)for(int j=-8;j<=7;j++){
   if(i==0&&j==0)continue;
   float u=x+j*1.78f+i*.23f-(i%2?.061f:.011f*float(i))*(f-96);
   if(f<60||fabsf(u-x)>9.4f||(i>0&&f<76)||(i>2&&f<90))continue;
   s.suitcase(Basis{{u,half+.024f,drop+i*1.191f}}.yaw(.064f*signedf(i,j)),j+i*91);
 }
 s.suitcase(hero,1,true);
 float track=ease(29.f,92.f,f),pull=.378f*ease(53.f,89.f,f)+.622f*ease(83.f,142.f,f);
 Camera c;
 V target={x-.679f*ease(97.f,143.f,f),.77f*y+.56f-.17f*land,z+.029f+.982f*pull};
 V eye=target+V(-.61f+2.02f*track,1.121f+.71f*t+3.316f*pull-.86f*sinf(pull*pi),1.423f+.64f*track+1.21f*pull);
 c.look(eye,target,57.1f+9.2f*pull,-.063f+.091f*sinf(t*pi));
 Sort style{f,x,s};Sun sun={unit({-.61f,1,.56f}),{x,y,z},7.8f,1300,.0027f,20};
 return finish(expose(s,c,sun,w,h,style,2,.0067f),.164f,.119f,.008f,.81f);
}
}
