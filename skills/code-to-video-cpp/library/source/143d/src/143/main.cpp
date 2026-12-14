// WHITE WIND. Reflectance, shadow and transmission in a single near-IR band.
#include "stage.hpp"
#include "gate.hpp"
V location(float t){return {-2.47f+.836f*t,.013f*sinf(3.75f*t),-.07f+.26f*sinf(.98f*t)};}
void sloop(Stage& S,float t){
 V p=location(t);
 float come=s(2.21f,3.38f,t);
 float heel=-.18f+.43f*come-.072f*bell((t-3.68f)*3.2f)+.044f*sinf(t*2.69f);
 M A=ry(.18f-.39f*come)*rx(heel)*rz(.02f*sinf(3.71f*t));
 auto q=[&](V v){return p+A*v;};
 auto width=[](float u){return .278f*powf(max(.00001f,1-u),.99f)*(.43f+3.4f*u);};
 auto bow=[](float u){return .133f+.089f*pow4(2*u-1)+.025f*u;};
 S.grid(PAINT,92,42,[&](float u,float v){
  float a=pi*v;
  float h=bow(u);
  V d={-1.07f+2.26f*u-.235f*pow4(u)*sinf(a)+.091f*pow4(1-u)*sinf(a),h-.384f*powf(max(.00001f,sinf(a)),.5f),width(u)*cosf(a)};
  return Vertex{q(d),gray(.026f),d};
 });
 S.grid(PAINT,32,4,[&](float u,float v){
  float a=pi*u;
  V d={-1.07f+.091f*sinf(a)*(1-v),bow(0)-.384f*sqrtf(max(0.f,sinf(a)))*(1-v),width(0)*cosf(a)};
  return Vertex{q(d),gray(.018f),d};
 });
 S.grid(WOOD,64,5,[&](float u,float v){V d={-1.07f+2.26f*u,bow(u),width(u)*(2*v-1)};
  return Vertex{q(d),gray(.135f),d};});
 S.box(PAINT,q({-.057f,.187f,0}),{.334f,.076f,.162f},gray(.025f),A);
 S.box(METAL,q({-.064f,.268f,0}),{.351f,.009f,.173f},gray(.138f),A);
 for(int i=0;i<8;i++){
  float u=.06f+.12f*i;
  for(int j:{-1,1}){
   V a=q({-1.07f+2.26f*u,bow(u),width(u)*j});
   V b=a+A*Y*.065f;
   S.bar(METAL,a,b,.0035f,gray(.44f),5);
   if(i<7){
    float v=u+.12f;
    V next=q({-1.07f+2.26f*v,bow(v)+.065f,width(v)*j});
    S.bar(METAL,b,next,.0021f,gray(.32f),5);
   }
  }
 }
 for(int k:{-1,1}){
  S.tube(METAL,72,7,[&](float u){return q({-1.07f+2.26f*u,bow(u),width(u)*k});},gray(.34f),.009f);
  for(int i=0;i<3;i++)S.ell(PANE,q({-.284f+i*.186f,.212f,k*.163f}),{.053f,.021f,.007f},gray(.55f),A);
  S.bar(METAL,q({-.27f,.15f,.226f*k}),q({.19f,1.87f,0}),.0037f,gray(.34f),5);
 }
 S.bar(WOOD,q({.19f,.206f,0}),q({.19f,2.34f,0}),.014f,gray(.115f));
 S.bar(METAL,q({1.114f,.224f,0}),q({.19f,2.192f,0}),.004f,gray(.24f),6);
 S.bar(METAL,q({-1.025f,.22f,0}),q({.19f,2.31f,0}),.003f,gray(.44f),6);
 // The sails unload at different instants as the boom comes over.
 for(int k:{0,1}){
  float sheet=1-2*s(2.38f+k*.19f,3.05f+k*.18f,t);
  auto sail=[&](float u,float v){
   V mast=k?V{.24f,.34f,0}:V{.155f,.421f,0};
   V top=k?V{.209f,2.075f,0}:V{.157f,2.28f,0};
   V clew=k?V{1.088f,.263f,0}:V{-1.04f,.428f,0};
   float wind=.76f*sheet+.042f*sinf(4*t);
   V chord=ry(k?-.36f*wind:wind*.60f)*(clew-mast);
   float f=(1.-v)*(1+.24f*v);
   V d=mix(mast,top,v)+chord*(u*f);
   d.z+=f*sinf(pi*u)*(.188f*sheet+.057f*sinf(v*20-u*8-t*9)*bell(2*sheet));
   d.y+=.047f*f*sin(pi*u)*abs(sheet);
   return q(d);
  };
  S.grid(SILK,28,64,[&](float u,float v){return Vertex{sail(u,v),gray(k?.037f:.025f),{u,v,sheet}};});
  S.tube(METAL,45,6,[&](float v){return sail(1,v);},gray(.22f),.0051f);
  if(!k)S.tube(WOOD,20,10,[&](float u){return sail(u,0);},gray(.074f),.016f);
 }
 S.grid(STRIPE,21,4,[&](float u,float v){
  V a={.19f-.265f*u,2.336f-.078f*v*(1-u)+.022f*sinf(22*t+u*6)*u,.036f*sinf(14*t-u*7)*u};
  return Vertex{q(a),gray(.91f),a};
 });
}
void shore(Stage& S,float t){
 // A distant folded ridge, with an uneven treeline along the water's edge.
 S.grid(LEAF,239,39,[&](float u,float v){
  float x=(u-.5f)*93,z=-17-v*38;
  float y=-.09f+v*(6.87f+1.42f*sinf(x*.187f)+2.4f*noise2(.13f*x,.089f*z)+.71f*noise2(.63f*x,.25f*z));
  return Vertex{{x,y,z},gray(.52f),{x,y,z}};
 });
 for(int i=0;i<146;i++){
  float x=42*bipolar(i*5577),z=-13-9*rnd(i*533+66192);
  if(abs(x)>23)continue;
  float height=(1.51f+3.66f*rnd(i*27+613))*(.76f+.17f*sinf(.46f*x+.2f)+.23f*sq(cosf(.23f*x+1)));
  V foot={x,-.16f,z};
  S.bar(WOOD,foot,foot+Y*(height*.76f),.104f,gray(.102f),6,.048f);
  for(int j=0;j<11;j++){
   unsigned k=i*7919+j;
   float rad=height*(.114f+.132f*rnd(k*887+92847));
   V d=rotcircle(j*.388f+k*.019f);
   V c=foot+Y*(height*(.44f+.43f*rnd(k*997)))+d*height*(.17f*rnd(k+94381)+.06f);
   c.x+=.069f*sinf(2*t+.57f*x+z);
   if(j<5)S.bar(WOOD,foot+Y*(height*.3f),c,.043f,gray(.089f),5);
   S.ell(LEAF,c,{rad,rad*1.24f,rad*.944f},gray(.81f+.53f*rnd(667+k)),{},10,.265f);
   for(int l=0;l<5;l++){
    V w=rotcircle(l*.377f+k*.71f);w.y=.46f+.91f*bipolar(3914+k*33+l);
    S.ell(LEAF,c+norm(w)*rad,{.338f*rad,.46f*rad,.38f*rad},gray(.74f+.73f*rnd(k*831+l)),{},6,.41f);
   }
  }
 }
 for(int i=0;i<329;i++){
  V c={21*bipolar(i*37+579),.06f,-11.5f-2.23f*rnd(i*191)};
  float r=.098f+.56f*rnd(i*87+197);
  S.ell(LEAF,c,{r,r*1.25f,r},gray(.95f+.69f*rnd(i*13+11)),{},9,.37f);
 }
}
void reeds(Stage& S,float t){
 for(int k:{-1,1}){
  for(int i=0;i<175;i++){
   unsigned id=i+8191*(k+1);
   float z=1.247f+1.872f*rnd(131*id);
   float x=k*(2.079f+1.74f*rnd(id*187+616));
   float reach=1.07f*(k<0?1:.69f)*rnd(665+id)+.38f;
   V foot={x,-.1f,z};
   float sway=-.18f-.23f*sinf(x*4+z+t*2.4f);
   V tip=foot+V{reach*sway,reach,.077f};
   S.bar(LEAF,foot,tip,.006f,gray(.675f),6,.004f);
   if(i%4==1){
    S.lens(WOOD,tip-Y*.19f+X*.035f,tip+Y*.03f-X*.006f,.022f,.023f,gray(.059f),Z,.37f,10);
   }
   for(int j=0;j<4;j++){
    float a=2.4f*j+0.3f*i,h=reach*(.14f+.51f*rnd(97*id+j*339));
    V d=rotcircle(a/tau);
    V base=mix(foot,tip,.41f*rnd(326+id*j));
    float flex=bipolar(id*569+j)*.29f;
    S.grid(LEAF,2,8,[&](float u,float v){
     V p=base+d*(h*.84f*sq(v))+Y*(h*v*(1-(.33f+flex)*v))+X*sway*v*v*.39f;
     p+=cross(d,Y)*((u*2-1)*.027f*(1-v*v));if(u>.3f&&u<.7f)p.y+=.007f;
     return Vertex{p,gray(.98f+.24f*rnd(id*37)),p};
    });
   }
  }
 }
}
void Stage::compose(float t){
 V eye={-1.33f+.522f*t,.65f+.043f*sinf(t),6.06f-.19f*t/6};
 V aim={-1.36f+.48f*t,.938f-.049f*sinf(t*.93f),0};
 view(eye,aim,6.57f-.29f*s(0,6,t),location(t),2.74f);
 keep=1.9f;sun({-.46f,.791f,.43f},{0,1,-7},27.2f);softness=.041f;
 sloop(*this,t);shore(*this,t);reeds(*this,t);
}
V Stage::background(float x,float y){
 V d=sight(x,y);
 float z=max(.024f,d.y),a=d.x/z,b=d.z/z;
 float cloud=s(.162f,.56f,octave({a*.63f+time*.014f,.01f,b*1.07f},6));
 return gray(.002f+.069f*exp(-abs(d.y)*9)+cloud*(.113f+.33f*s(.2f,.44f,z)));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 float nl=dot(n,lamp),h=shade(p,n);
 float ir=0;
 if(m==LEAF){
  float twig=.52f*noise(p*9)+.35f*noise(p*24)+.26f*noise(p*57);
  float light=.157f+.24f*sat(n.y)+.32f*max(nl,0.f)+.23f*abs(nl);
  float transmission=.29f*max(-nl,0.f);
  ir=col.x*(light*(.26f+.74f*h)+transmission)*max(.2f,1+twig*.98f);
  if(p.z<-20)ir*=.59f;
 }else if(m==SILK){
  float seam=1-s(.014f,.025f,abs(frac(uv.y*8+.13f*uv.x)-.5f));
  float rim=pow4(1-sat(dot(eye,n)));
  ir=col.x*(.34f+.63f*abs(nl))*(.52f+.48f*h)*(.96f+.17f*noise(p*24)+.23f*sinf(uv.y*42));
  ir+=seam*.035f+rim*.065f+.018f*bell((uv.x-.46f+.08f*uv.y)/.2f)*abs(uv.z);
 }else{
  ir=col.x*(.24f+.91f*max(0.f,nl)*h);
  if(m==PANE)ir=.32f+.43f*pow4(1-sat(dot(n,eye)));
  if(m==PAINT)ir+=.13f*pow16(sat(dot(reflect(-eye,n),lamp)));
 }
 float fog=.33f*s(8,55,z);
 return gray(mix(ir,.135f,fog));
}
void Stage::run(int f){
 float t=(f+.5f)/24;
 time=t;verts.clear();faces.clear();compose(t);raster<true>();
 auto normalCam=cam;
 // Mirror the entrance pupil and its basis under the lake, retaining the
 // same projection. Ripple slopes select the returning reflected ray.
 cam.eye.y=-cam.eye.y;cam.axes.x.y*=-1;cam.axes.y.y*=-1;cam.axes.z.y*=-1;
 raster<false>();resolve();auto reflection=image;
 cam=normalCam;raster<false>();resolve();
 auto tap=[&](float x,float y){
  x=clamp(x,0.f,w-1.01f);y=clamp(y,0.f,h-1.01f);
  int i=int(x)+int(y)*w;
  return mix(mix(reflection[i],reflection[i+1],frac(x)),mix(reflection[i+w],reflection[i+1+w],frac(x)),frac(y));
 };
 V boat=location(t);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;V d=sight(x*2+.5f,y*2+.5f);
  if(d.y>=0)continue;
  V p=cam.eye-d*(cam.eye.y/d.y);
  if(cam.project(p).z>depths[i].z+.008f)continue;
  float u=p.x-boat.x,v=p.z-boat.z;
  float billow=bell((abs(v)-.101f-.26f*(1.09f-u))/.06f)*s(1.21f,.99f,u)*s(-1.68f,-.24f,u);
  float wake=bell((abs(v)-.27f+.195f*(u+.4f))/.18f)*s(.9f,-.5f,u)*s(-5,-2,u);
  float a=noise2(4.5f*p.x+t*.38f,p.z*36+t*2.1f);
  float b=noise2(1.8f*p.x+t*.55f,p.z*21.f-t*1.25f);
  float dist=s(.034f,.238f,-d.y);
  float dh=(.52f*a+.48f*b)*(1.55f+1.62f*dist)+wake*sinf(34*v+t*5)*1.75f;
  float q=tap(x+dh*.52f*w/1024,y+dh*6.21f*w/1024).x;
  float weight=.06f+.72f*pow4(1-abs(d.y));
  float sun=.48f*pow8(sat(.62f+.38f*a))*bell((p.x+2.11f)/.82f);
  float crest=s(.42f,.79f,a+sin(40*v+u*16)*.3f)*wake*.71f;
  float breaks=pow4(sat(.62f+.55f*b+.40f*q));
  image[i]=gray(.0029f+weight*q+crest+sun+billow*(.025f+.46f*breaks));
 }
 bloomFilm(.62f,gray(1),.145f,4.1f);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  float rad=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
  float e=image[i].y*(1-.38f*rad);
  float v=shoulder(e,1.19f,.111f);
  image[i]=gray(.009f+.982f*v+.016f*bipolar(f*HZ+i));
 }
 writeRGB(image);
}
