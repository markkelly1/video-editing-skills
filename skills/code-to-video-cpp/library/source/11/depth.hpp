// The red tag. World Y is up, the depth line is in metres. Refraction is
// sampled at the wave surface before it is gathered over each shot.
#pragma once
#include "lens.hpp"
namespace deep {
const V neoprene=col(0x152336), tape=col(0xc7f4f1), coral=col(0xff4524), lemon=col(0xffc348), blue=col(0x207597);
const V key=unit(V(.39f,1,.38f));
enum Material {Body=1,Glass,Tag,Rope,Cave,Floor,Swirl};
inline V H(float a){return {sinf(a),-cosf(a),0};}
inline V F(float a){return {cosf(a),sinf(a),0};}
struct Frame{
 V h,n,b;
 Frame(float a,float yaw=.0f){
  h=H(a);n=F(a)*cosf(yaw)-Z*sinf(yaw);b=cross(h,n);
 }
 V at(float axial,float facing,float side)const{return h*axial+n*facing+b*side;}
};
struct Flux{
 static constexpr int WIDTH=400;
 vector<float> light;
 Flux(float f):light(WIDTH*WIDTH,0){
  if(control)return;
  // A corrugated surface refracts an even grid of light packets. Folds in
  // the projected grid make bright caustics without an attached image map.
  constexpr int number=706;
  for(int j=0;j<number;j++)for(int i=0;i<number;i++){
   float u=i*tau/number,v=j*tau/number;
   float a=cosf(3*u+2*v+f*.031f),b=sinf(5*v-u-f*.048f),c=cosf(9*u-5*v+f*.067f),d=sinf(7*v+4*u-f*.021f),e=cosf(12*v-3*u+f*.053f);
   float x=(u+.18f*a-.059f*b+.126f*c+.102f*d-.021f*e)*(WIDTH/tau);
   float y=(v+.12f*a+.24f*b-.078f*c+.173f*d+.088f*e)*(WIDTH/tau);
   float dx=frac(x),dy=frac(y);
   int l=(int(floorf(x))+WIDTH)%WIDTH,m=(int(floorf(y))+WIDTH)%WIDTH;
   int r=(l+1)%WIDTH,n=(m+1)%WIDTH;
   light[m*WIDTH+l]+=(1-dx)*(1-dy);light[m*WIDTH+r]+=dx*(1-dy);
   light[n*WIDTH+l]+=(1-dx)*dy;light[n*WIDTH+r]+=dx*dy;
  }
  vector<float> b(light.size());
  for(int j=0;j<2;j++){
   for(int y=0;y<WIDTH;y++)for(int x=0;x<WIDTH;x++)
    b[y*WIDTH+x]=.25f*(light[y*WIDTH+(x+WIDTH-1)%WIDTH]+2*light[y*WIDTH+x]+light[y*WIDTH+(x+1)%WIDTH]);
   for(int y=0;y<WIDTH;y++)for(int x=0;x<WIDTH;x++)
    light[y*WIDTH+x]=.25f*(b[((y+WIDTH-1)%WIDTH)*WIDTH+x]+2*b[y*WIDTH+x]+b[((y+1)%WIDTH)*WIDTH+x]);
  }
 }
 float at(float u,float v)const{
  if(control)return .21f;
  float x=frac(u)*WIDTH,y=frac(v)*WIDTH;
  int l=int(x)%WIDTH,b=int(y)%WIDTH,r=(l+1)%WIDTH,n=(b+1)%WIDTH;
  return .098f*mix(mix(light[b*WIDTH+l],light[b*WIDTH+r],frac(x)),mix(light[n*WIDTH+l],light[n*WIDTH+r],frac(x)),frac(y));
 }
 float operator()(V p)const{return at((p.x-.42f*p.y)*.51f,(p.z-.35f*p.y)*.51f);}
};
struct Pose{
 float f,angle,yaw;
 V shoulder,waist,pelvis,grip;
 V marker=V(0,.116f,.013f);
 static float turn(float f){return .194f+2.951f*ease(40.f,94.f,f);}
 static V path(float f){
  float dx=.052f*sinf(.089f*f)*rise(f,0,34,39,48);
  float x=-.219f-.32f*ease(48,0,f)-.206f*ease(52,70,f)-.16f*ease(71,139,f)-.46f*ease(59,107,f);
  float y=.735f+.0324f*max(0.f,48-f)+.00011f*sq(max(0.f,48-f))-.306f*ease(47,68,f)
    +.039f*max(0.f,f-72)*ease(67,98,f)-.012f*rise(f,41,48,50,57);
  return V(x+dx,y,0);
 }
 Pose(float f):f(f){
  shoulder=path(f);
  angle=turn(f)+.052f*sinf(.137f*f);
  yaw=.37f+.205f*sinf(.063f*f-1.25f);
  waist=shoulder-.325f*H(turn(f-2)+.079f*sinf(.14f*f));
  pelvis=waist-.239f*H(turn(f-5)+.14f*sinf(.14f*f-.56f));
  V descent=shoulder+V(.155f+.034f*cosf(.16f*f),-.619f,.026f);
  V ascent=shoulder+V(.295f+.11f*ease(72,94,f)+.043f*sinf(.14f*f),-.161f-.32f*ease(71,101,f),.078f);
  // A small pull against the peg, a check and the release. The wrist and tag
  // inherit a common path rather than advancing on independent clocks.
  float pull=.033f*ease(55,58,f)-.012f*ease(58,60,f)+.979f*ease(59,71,f);
  grip=mix(mix(descent,marker,ease(41,48,f)),ascent,pull);
 }
};
struct Shot{
 Lens& l;
 Pose s;
 Flux flux;
 float f,t;
 V tip,gripAcross=X;
 Shot(Lens& l,int frame):l(l),s(frame),flux(frame),f(frame),t(frame/143.f){
  float close=rise(f,1,47,56,91),turn=ease(58,103,f),air=ease(94,143,f);
  V target=s.shoulder+V(.08f-.62f*rise(f,49,77,90,113),.595f-.989f*close-1.11f*turn-.055f*air-.112f*rise(f,99,112,124,137),0);
  float yaw=-.38f+.62f*ease(0,58,f)-.55f*ease(61,104,f)+.51f*air;
  V view=unit(V(sinf(yaw),.061f+.223f*close-.81f*ease(63,135,f),-cosf(yaw)));
  float range=5.10f-3.1f*close-.42f*turn+.69f*air+.44f*rise(f,94,109,124,142);
  float inspect=rise(f,27,46,55,73);
  target+=V(.026f,-.036f,.0f)*inspect;
  range-=.161f*inspect;
  V eye=target+range*view;
  l.cam=Camera(l.w,l.h,eye,target,67-7*close,-.116f-.13f*sinf(f*.061f)+.14f*air);
 }
 V suit(V p,V n,V dye,float shine=.27f)const{
  V eye=unit(l.cam.eye-p);
  float incidence=sat(dot(n,key)),rim=powf(1-fabsf(dot(eye,n)),3);
  float glint=powf(sat(dot(n,unit(key+eye))),19);
  return dye*(V(.46,.57,.68)+V(.65,.69,.63)*incidence)+V(.22,.82,1)*(rim*.32f+shine*glint)+V(.021,.073,.089)*sat(n.y*.58f+.46f);
 }
 void ell(V o,V r,Frame a,V dye,int material=Body,int m=22,int n=13){
  l.tag=material;
  l.oval(o,r,{a.h,a.n,a.b},[&](V p,V norm,V){
   return suit(p,norm,dye,material==Glass?.69f:.21f);
  },m,n);
 }
 void rod(V a,V b,float r0,float r1,V dye,int mat=Body,int n=10){
  l.tag=mat;
  l.tube(a,b,r0,r1,[&](V p,V norm,float,float){return suit(p,norm,dye);},n,1,true);
 }
 // The body profile is interpolated from the changing lengthwise sections.
 struct Ring{V center,h,n,b;float depth,width;};
 template<class Paint> void contour(vector<Ring> sections,int radial,Paint dye){
  l.tag=Body;
  int count=int(sections.size());
  vector<V> points(radial*count),normals(radial*count);
  auto at=[&](int i,int j)->V&{return points[std::clamp(j,0,count-1)*radial+(i+radial)%radial];};
  for(int j=0;j<count;j++){
   auto a=sections[j];
   for(int i=0;i<radial;i++){
    float angle=tau*i/radial;
    at(i,j)=a.center+a.n*(a.depth*cosf(angle))+a.b*(a.width*sinf(angle));
   }
  }
  vector<Point> v(radial*count);
  for(int j=0;j<count;j++)for(int i=0;i<radial;i++){
   V p=at(i,j);
   V n=unit(cross(at(i+1,j)-at(i-1,j),at(i,j+1)-at(i,j-1)));
   if(dot(n,p-sections[j].center)<0)n=-n;
   V c=dye(j,i*1.f/radial);
   v[j*radial+i]=l.point(p,suit(p,n,c));
  }
  for(int j=0;j<count-1;j++)for(int i=0;i<radial;i++){
   int a=j*radial+i,b=j*radial+(i+1)%radial;
   l.quad(v[a],v[b],v[b+radial],v[a+radial]);
  }
 }
 void trunk(){
  Frame g(s.angle,s.yaw);
  vector<Ring> rings;
  float sections[][4]={
   {.16f,.061f,.065f,.012f},{.124f,.066f,.069f,.007f},{.099f,.072f,.091f,.004f},
   {.07f,.084f,.139f,.0f},{.038f,.103f,.171f,-.001f},{0,.117f,.188f,-.004f},
   {-.047f,.127f,.186f,.0f},{-.101f,.132f,.18f,.005f},{-.148f,.124f,.171f,.001f},
   {-.184f,.116f,.16f,-.001f},{-.239f,.107f,.144f,-.008f},{-.288f,.10f,.134f,-.007f},
   {-.337f,.096f,.132f,-.002f},{-.367f,.099f,.135f,.004f},{-.398f,.104f,.142f,.006f},
   {-.419f,.106f,.147f,.006f},{-.451f,.112f,.152f,.003f},{-.493f,.121f,.155f,-.006f},
   {-.535f,.128f,.155f,-.011f},{-.568f,.117f,.15f,-.011f},{-.614f,.086f,.138f,-.012f},
   {-.643f,.054f,.107f,-.012f},{-.667f,.018f,.056f,-.006f}
  };
  for(auto& q:sections){
   float u=q[0];
   Frame a(mix(s.angle,Pose::turn(f-5),ease(0,-.58f,u)),s.yaw*(1-.53f*ease(.05f,-.5f,u)));
   V p=u>-.325f?mix(s.shoulder,s.waist,-u/.325f):mix(s.waist,s.pelvis,(-u-.325f)/.239f);
   rings.push_back({p+q[3]*a.n,a.h,a.n,a.b,q[1],q[2]});
  }
  contour(rings,52,[&](int j,float u){
   float a=fabsf(sinf(u*tau)),b=cosf(u*tau);
   if(j==13||j==14||j==15)return cosf(12*tau*u)>.3f?col(0x45555c):tape*.83f;
   if(j==16||j==12)return neoprene*.55f;
   if(j<4)return neoprene;
   if(j<9&&b>.47f)return blue;
   if(j>=7&&j<13&&a>.951f)return tape;
   if(j>16&&a>.991f)return blue;
   return mix(neoprene,col(0x1d465a),sat(a*.35f+b*.54f));
  });
  l.tag=Body;
  for(int i=0;i<2;i++){
   auto r=rings[i?15:13];
   for(int j=0;j<48;j++){
    auto edge=[&](float a){return r.center+r.b*((r.width+.001f)*sinf(a))+r.n*((r.depth+.002f)*cosf(a));};
    rod(edge(j*tau/48),edge((j+1)*tau/48),.0046f,.0046f,neoprene);
   }
  }
 }
 void head(){
  float look=.44f+.19f*rise(f,18,41,62,81)+.082f*sinf(f*.128f);
  Frame a(s.angle-look,s.yaw+.18f);
  V p=s.shoulder+H(s.angle)*.228f+F(s.angle)*.022f;
  ell(s.shoulder+H(s.angle)*.123f,V(.111f,.073f,.071f),a,neoprene);
  l.tag=Body;
  l.oval(p,V(.13f,.109f,.098f),{a.h,a.n,a.b},[&](V q,V n,V m){
   V c=neoprene;
   if(m.x>.4f)c=blue;
   if(m.x>.59f)c=tape;
   if(fabsf(m.z)<.13f&&m.x>.38f)c=coral;
   return suit(q,n,c);
  },40,29);
  // A continuous jaw from cheek through the angles of the mandible down
  // to the chin. The compressed lip follows the same facial cross-section.
  float jaw[][4]={{.046f,.094f,.043f,.061f},{.02f,.092f,.046f,.079f},{-.015f,.09f,.047f,.082f},
    {-.032f,.086f,.045f,.076f},{-.052f,.078f,.046f,.071f},{-.064f,.074f,.049f,.066f},
    {-.07f,.069f,.052f,.064f},{-.077f,.064f,.051f,.061f},{-.084f,.062f,.052f,.057f},
    {-.097f,.061f,.053f,.052f},{-.108f,.063f,.048f,.046f},{-.116f,.069f,.037f,.039f},
    {-.122f,.075f,.022f,.025f},{-.125f,.077f,.012f,.013f},{-.126f,.077f,.001f,.001f}};
  vector<Ring> rings;
  for(auto& q:jaw)rings.push_back({p+a.at(q[0],q[1],0),a.h,a.n,a.b,q[2],q[3]});
  contour(rings,54,[&](int j,float u){
   float v=cosf(u*tau);
   if(j<=2||v<.35f+.045f*max(0,j-6))return neoprene;
   if(j==6&&v>.90f)return col(0x341b1e);
   if(j==7&&v>.93f)return col(0xb3624a);
   return mix(col(0x814534),col(0xec9464),ease(.38f,1,v));
  });
  // A single low-volume shield with a pressed bridge and bevelled skirt.
  for(float side:{-1.f,1.f}){
   l.tag=Body;
   l.patch(20,6,[&](float u,float v){
    float angle=-.65f+1.47f*u;
    V q=p+a.at(.012f+(v-.5f)*.034f,.113f*sinf(angle),side*.1011f*cosf(angle));
    V n=unit(a.n*sinf(angle)+a.b*(side*cosf(angle)));
    return l.point(q,suit(q,n,v<.23f||v>.77f?neoprene:coral));
   });
   ell(p+a.at(.014f,.039f,.093f*side),V(.019f,.02f,.007f),a,neoprene);
  }
  auto lens=[&](float u,float v){
   float z=2*u-1,w=2*v-1;
   float outer=ease(.71f,1,fabsf(z)),notch=ease(.32f,0,fabsf(z));
   float h=.008f+.043f*w-.006f*sq(z)+.005f*outer-.014f*outer*w+.018f*notch*ease(.2f,-.8f,w);
   float front=.153f-.069f*sq(z)-.011f*sq(w)+.004f*cosf(3*z);
   return p+a.at(h,front,z*.108f);
  };
  l.tag=Glass;
  l.patch(42,18,[&](float u,float v){
   V q=lens(u,v);
   V n=unit(cross(lens(u+.001f,v)-q,lens(u,v+.001f)-q));
   if(dot(n,a.n)<0)n=-n;
   V ray=bounce(unit(q-l.cam.eye),n);
   float shade=ease(-.33f,.67f,ray.y);
   float facet=flux.at(.42f*ray.x,.42f*ray.y);
   V c=mix(col(0x001327),col(0x50ddea),shade)*(.73f+facet*.39f);
   if(u<.06f||u>.94f||v<.14f||v>.87f)c=neoprene;
   return l.point(q,c);
  });
  for(float v:{0.f,1.f})for(int i=0;i<32;i++){
   V q=lens(i/32.f,v),r=lens((i+1)/32.f,v);
   rod(q,r,.005f,.005f,v>.5f?tape:neoprene,Body,7);
  }
  for(float side:{0.f,1.f})for(int i=0;i<8;i++){
   V q=lens(side,i/8.f),r=lens(side,(i+1)/8.f);
   rod(q,r,.007f,.007f,neoprene,Body,7);
   V sidePoint=p+a.at(.008f,.052f,(side*2-1)*.092f);
   l.flat(q,r,sidePoint,neoprene);
  }
  // The pocket tapers into the lower edge of the skirt.
  ell(p+a.at(-.031f,.132f,0),V(.031f,.027f,.022f),a,neoprene);
 }
 struct Pair{V e,w;};
 Pair armSolve(V root,V grip,bool far){
  constexpr float upper=.301f,lower=.374f;
  V axis=unit(grip-root);
  float distance=min(.6745f,len(grip-root));
  float a=(sq(upper)+sq(distance)-sq(lower))/(2*distance);
  float twist=.29f+2.64f*rise(f,42,62,73,94);
  V bend=unit(rotate(unit(V(-axis.y,axis.x,0)),axis,twist));
  bend=unit(bend-dot(bend,axis)*axis);
  V e=root+axis*a+bend*sqrtf(max(0.f,upper*upper-a*a));
  return {e,e+unit(grip-e)*.27f};
 }
 void limb(V a,V joint,V end,V across,bool leg,bool far){
  // Radius and ellipticity are specified at muscle bellies and bony ends.
  float sections[][4]={
   {-.16f,.03f,.102f,1.f},{-.085f,.054f,.108f,.98f},{0,.07f,.111f,.95f},{.12f,.076f,.109f,.94f},
   {.24f,.071f,.104f,.95f},{.38f,.064f,.095f,.96f},{.5f,.058f,.087f,.94f},
   {.67f,.053f,.072f,.92f},{.82f,.043f,.064f,.93f},{.92f,.038f,.061f,.92f},
   {1,.039f,.059f,.99f},{1.09f,.043f,.058f,.99f},{1.21f,.05f,.064f,.91f},
   {1.34f,.05f,.065f,.93f},{1.45f,.047f,.060f,.92f},{1.62f,.041f,.052f,.96f},
   {1.79f,.034f,.039f,.97f},{1.88f,.031f,.035f,.98f},{1.95f,.03f,.038f,.97f},{2.04f,.029f,.041f,.94f}
  };
  vector<Ring> rings;
  for(auto& q:sections){
   float u=q[0];V center=u<1?mix(a,joint,u):mix(joint,end,u-1);
   if(u>.79f&&u<1.21f){
    float s=sat((u-.79f)/.42f);
    V p=mix(a,joint,.79f),q=mix(joint,end,.21f);
    center=mix(mix(p,joint,s),mix(joint,q,s),s);
   }
   V h=unit(mix(unit(joint-a),unit(end-joint),ease(.72f,1.27f,u)));
   V n=unit(cross(across,h)),b=cross(h,n);
   float radius=q[leg?2:1];
   rings.push_back({center,h,n,b,radius,radius*q[3]});
  }
  contour(rings,26,[&](int j,float u){
   float side=sinf(u*tau)*(far?1.f:-1.f);
   if(!leg&&j>15&&j<18)return coral;
   if(!leg&&j<7&&side>.01f)return blue;
   if(leg&&j>15)return neoprene*.84f;
   if(leg&&side>.8f&&j<15)return side>.96f?tape:blue;
   if(!leg&&j<4)return blue;
   if(j<3)return neoprene;
   if(side>.95f)return tape;
   return side>.64f?blue:neoprene;
  });
 }
 void glove(V wrist,V contact,bool far){
  V axis=unit(contact-wrist);
  V side=unit(cross(Z,axis));
  if(!far)side=-side;
  V palm=cross(axis,side);
  float close=far?ease(44,52,f):.08f;
  if(far)gripAcross=side;
  auto at=[&](float u,float v,float w){return wrist+axis*u+side*v+palm*w;};
  auto blob=[&](V p,V radius,V dye){
   l.tag=Body;
   l.oval(p,radius,{axis,side,palm},[&](V q,V n,V){return suit(q,n,dye);},18,10);
  };
  V glove=col(0x102337);
  blob(at(.038f,0,.008f),V(.056f,.045f,.025f),glove);
  blob(at(.043f,-.004f,.015f),V(.046f,.041f,.022f),blue);
  // The hard cord crosses the hand 104 mm beyond the wrist. Hook the
  // fingers from behind and then oppose them with the padded thumb.
  if(far){
   const V piping=col(0x75cad5), leather=col(0x244b60);
   for(int i=0;i<4;i++){
    float v=(i-1.5f)*.0195f;
    float flex=ease(43.5f+.55f*i,50.5f+.5f*i,f);
    V q=at(.080f-.002f*sq(i-1.2f),v,.012f);
    blob(q,V(.015f,.011f,.013f),leather);
    float lengths[3]={.0355f-.0014f*sq(i-1.2f),.022f-.0006f*sq(i-1.2f),.017f};
    float closed[3]={-.135f,1.034f,2.443f};
    for(int j=0;j<3;j++){
     float a=mix(.073f+j*.153f+.031f*i,closed[j],flex);
     V dir=unit(axis*cosf(a)-palm*sinf(a)+side*(v*(1.6f-2.f*flex)));
     V p=q+lengths[j]*dir;
     float radius=.0104f-.0009f*j;
     rod(q,p,radius,radius-.0006f,j==0?leather:glove,Body,13);
     blob(p,V(radius,radius,radius),j==1?piping*.71f:glove);
     if(j==1)rod(mix(q,p,.31f),mix(q,p,.51f),radius+.00065f,radius+.00041f,piping*.78f,Body,12);
     q=p;
    }
   }
   float press=ease(45,53,f);
   V base=at(.037f,-.032f,-.003f);
   V mid=base+.035f*unit(axis-side*(.75f-.29f*press)-palm*(.23f+.32f*press));
   V knuckle=mid+.031f*unit(axis+side*(-.13f+.86f*press)-palm*(.22f+.32f*press));
   V pad=knuckle+.030f*unit(axis*(.92f-.4f*press)+side*(.22f+.78f*press)-palm*(.27f-.23f*press));
   blob(base,V(.027f,.016f,.018f),glove);
   rod(base,mid,.018f,.0154f,leather,Body,17);
   blob(mid,V(.016f,.0158f,.016f),leather);
   rod(mid,knuckle,.0156f,.0143f,piping,Body,18);
   blob(knuckle,V(.014f,.0143f,.014f),piping);
   rod(knuckle,pad,.0141f,.0127f,piping,Body,18);
   blob(pad,V(.0125f,.0127f,.0124f),tape*.88f);
   return;
  }
  for(int i=0;i<4;i++){
   float u=(i-1.5f)*.019f;
   float length=.073f-.006f*sq(i-1.2f);
   V q=at(.081f-.003f*sq(i-1.5f),u,-.006f);
   for(int j=0;j<3;j++){
    float angle=.12f+.036f*i+(j+.21f)*(.05f+close*1.17f);
    V p=q+(axis*cosf(angle)-palm*sinf(angle)+side*(u*1.27f))*(length*(j==0?.45f:.275f));
    rod(q,p,.0107f-.0012f*j,.0097f-.0012f*j,glove);
    blob(p,V(.010f,.009f,.008f),j==2?neoprene:glove);q=p;
   }
  }
  V root=at(.033f,-.033f,-.01f),thumb=at(.069f,-.043f,-.018f);
  rod(root,thumb,.018f,.015f,glove);
  rod(thumb,at(.095f,-.021f+.017f*close,-.031f),.015f,.012f,blue);
 }
 void arms(){
  Frame a(s.angle,s.yaw);
  for(float side:{-1.f,1.f}){
   V shoulder=s.shoulder+side*.175f*a.b;
   bool far=side>0;
   V elbow,wrist,grip;
   if(far){
    grip=shoulder+unit(s.grip-shoulder)*min(.673f,len(s.grip-shoulder));
    Pair sol=armSolve(shoulder,grip,true);elbow=sol.e;wrist=sol.w;
    tip=grip;
   }else{
    float stroke=ease(60,117,f);
    float alpha=s.angle+pi*(1-stroke)-.103f+.16f*sinf(f*.12f);
    float beta=alpha-.17f-.73f*rise(f,43,75,87,107);
    elbow=shoulder+.301f*unit(H(alpha)-Z*(.21f+.15f*rise(f,29,52,72,89)));
    wrist=elbow+.27f*unit(H(beta)+Z*(-.071f+.23f*ease(73,89,f)));
    grip=wrist+.105f*unit(wrist-elbow);
   }
   limb(shoulder,elbow,wrist,a.b,false,far);
   ell(shoulder,V(.076f,.072f,.063f),a,blue,Body,27,18);
   glove(wrist,grip,far);
  }
 }
 void fins(){
  float omega=f*.139f;
  float leg=Pose::turn(f-22)+.29f*sinf(omega-1.32f)-.09f;
  float flex=.018f+.34f*sq(.5f+.5f*sinf(omega-1.89f))+.61f*rise(f,58,78,91,111);
  float lower=leg+flex;
  float toe=lower-.26f+.33f*sinf(omega-2.58f);
  V knee=s.pelvis-.424f*H(leg);
  V ankle=knee-.439f*H(lower);
  V base=ankle-.155f*H(toe);
  Frame hip(Pose::turn(f-5),s.yaw*.49f),feet(toe,-.19f+.31f*sinf(f*.095f-.4f));
  V bend=unit(mix(hip.b,feet.b,.5f));
  for(float side:{-1.f,1.f}){
   V root=s.pelvis+hip.b*(side*.074f);
   V mid=knee+bend*(side*.069f);
   V end=ankle+feet.b*(side*.055f);
   limb(root,mid,end,bend,true,side>0);
   ell(end-.063f*feet.h,V(.144f,.052f,.048f),feet,neoprene);
   ell(end-.119f*feet.h,V(.066f,.055f,.056f),feet,blue);
  }
  // Integrate the travelling bend from the foot pockets to the trailing edge.
  int n=44;
  vector<V> spine(n+1),normal(n+1),width(n+1);
  spine[0]=base;
  for(int i=0;i<=n;i++){
   float v=i*1.f/n;
   float ang=toe+(Pose::turn(f-22-v*7)-Pose::turn(f-22))+.91f*v*sinf(omega-2.58f-1.4f*v);
   Frame blade(ang,-.19f+.31f*sinf(f*.095f-.4f)-.41f*v);
   if(i)spine[i]=spine[i-1]-.69f/n*blade.h;
   normal[i]=blade.n;width[i]=blade.b;
  }
  l.tag=Body;
  for(float face:{1.f,-1.f})l.patch(54,n,[&](float u,float v){
   int i=int(v*n+.5f);
   float w=2*u-1;
   float span=.125f+.304f*ease(-.16f,.92f,v);
   V p=spine[i]+width[i]*(w*span)+normal[i]*(.029f*w*w*sinf(v*pi)+.006f*face);
   p+=unit(spine[max(0,i-1)]-spine[i])*(.102f*sq(1-fabsf(w))*v*v*v);
   V c=mix(blue,col(0x062b40),.35f+.23f*sinf(u*46));
   if(fabsf(w)>.873f||v>.946f)c=lemon;
   if(fabsf(w)<.045f||v<.075f)c=neoprene;
   if(fabsf(fabsf(w)-.61f)<.04f)c=tape;
   return l.point(p,suit(p,unit(face*normal[i]-.14f*w*width[i]),c,.41f));
  });
 }
 void line(){
  V root(.337f,.0f,.013f);
  const V white=col(0xc5bc94);
  for(int i=0;i<196;i++){
   V p=root+Y*(-2+i*.061f);
   V c=i%16==0?coral:i%16==1?neoprene:white;
   rod(p,p+.061f*Y,.011f,.011f,c,Rope,12);
  }
  rod(root-Y*.049f,root-Y*.016f,.339f,.339f,neoprene,Rope,80);
  rod(root-Y*.016f,root+.002f*Y,.337f,.336f,blue,Rope,80);
  rod(root+Y*.001f,root+.0035f*Y,.30f,.299f,white,Rope,80);
  rod(root+Y*.0034f,root+.005f*Y,.202f,.201f,neoprene,Rope,68);
  rod(root+Y*.005f,root+.006f*Y,.171f,.17f,blue,Rope,60);
  for(int j=0;j<16;j++){
   float a=j*tau/16;
   V point=root+V(.254f*cosf(a),.004f,.254f*sinf(a));
   rod(point,point+.007f*Y,.019f,.018f,neoprene,Rope,10);
  }
  rod(root,root+Y*.036f,.044f,.03f,lemon,Rope,18);
  rod(root-.09f*Y,root-.045f*Y,.052f,.079f,lemon,Rope,18);
  for(int i=0;i<28;i++){
   V a=root+V(cosf(tau*i/28),0,sinf(tau*i/28))*.339f-.024f*Y;
   V b=root+V(cosf(tau*(i+1)/28),0,sinf(tau*(i+1)/28))*.339f-.024f*Y;
   rod(a,b,.012f,.012f,i%2?lemon:coral,Rope,7);
  }
  rod(root-1.35f*Y,root-1.23f*Y,.064f,.063f,neoprene,Rope);
  rod(root-1.27f*Y,root-1.24f*Y,.066f,.066f,lemon,Rope);
  V peg=V(.025f,0,.013f);
  rod(peg,peg+.05f*Y,.013f,.011f,coral,Tag);
 }
 void ribbon(){
  V grip=mix(s.marker,tip,ease(47,48,f));
  float away=ease(55,80,f);
  V loopAxis=unit(mix(-Y,V(.26f,-1,.16f),away));
  V across=unit(cross(loopAxis,Z));
  V bottom=grip+.105f*loopAxis+.003f*Z;
  for(int i=0;i<28;i++){
   auto cord=[&](int j){
    float a=j*tau/28;
    // The top of the soft loop rides in the fist as the wrist rolls. Its
    // lower half still hangs under the weight of the fabric.
    float crown=ease(.35f,.98f,cosf(a))*ease(46,53,f)*ease(.04f,.51f,gripAcross.x);
    V line=mix(across,-gripAcross,.76f*crown);
    return grip+loopAxis*(.052f-.052f*cosf(a))+line*(.043f*sinf(a));
   };
   rod(cord(i),cord(i+1),.0068f,.0068f,i<2||i>25?lemon:coral,Tag,9);
  }
  vector<V> points(27);points[0]=bottom;
  for(int i=1;i<=26;i++){
   float v=i/26.f;
   V tangent(-.32f+.83f*away-.37f*sinf(8*v-.15f*f),-1,.22f*cosf(v*12-.12f*f));
   points[i]=points[i-1]+unit(tangent)*.0147f;
  }
  for(float side:{-1.f,1.f}){
   l.tag=Tag;
   l.patch(6,26,[&](float u,float v){
    float w=2*u-1;
    int i=int(v*26+.5f);
    float twist=.46f*sinf(7*v-.12f*f)+.36f;
    V axis=V(cosf(twist),0,sinf(twist));
    V p=points[i]+axis*(.045f*w)+Z*(.002f*side+.009f*w*w);
    if(i>22)p+=Y*(.043f*(1-fabsf(w))*ease(.84f,1,v));
    V n=unit(cross(axis,points[min(i+1,26)]-points[max(0,i-1)]))*side;
    V c=(v>.75f&&v<.83f)||v<.07f?lemon:coral;
    return l.point(p,c*.72f+suit(p,n,c)*.47f);
   });
  }
 }
 void gulf(){
  // A steep limestone amphitheatre frames the shaft of open water.
  l.tag=Cave;
  for(float side:{-1.f,1.f}){
   auto wall=[&](float u,float v){
    float z=-2.f+15.f*u,y=-6+12*v;
    float radius=3.6f+2.8f*noise(z*.36f,side*4+y*.23f)+1.14f*noise(z*2.9f,y*2.3f)+.64f*noise(z*4.3f,y*5.4f);
    radius+=1.92f*ease(1,6,y);
    return V(side*radius,y,z);
   };
   for(int i=0;i<72;i++)for(int j=0;j<73;j++){
    V a=wall(i/72.f,j/73.f),b=wall((i+1)/72.f,j/73.f),c=wall((i+1)/72.f,(j+1)/73.f),d=wall(i/72.f,(j+1)/73.f);
    V n=unit(cross(b-a,d-a))*side;
    V base=col(0x011935)+col(0x0f5c7a)*sat(dot(key,n));
    l.flat(a,b,c,base);l.flat(a,c,d,base*.77f);
   }
  }
  l.tag=Floor;
  auto bed=[&](float x,float z){
   float y=-3.8f+1.74f*fbm(x*.54f,z*.42f)+.14f*noise(4*x,5*z);
   return V(x,y,z);
  };
  for(int i=-45;i<45;i++)for(int j=-5;j<106;j++){
   V a=bed(i*.17f,j*.17f),b=bed(i*.17f,(j+1)*.17f),c=bed((i+1)*.17f,(j+1)*.17f),d=bed((i+1)*.17f,j*.17f);
   V n=unit(cross(b-a,d-a));
   l.face(a,b,c,d,col(0x0b3e56)+col(0x23586c)*sat(dot(n,key)));
  }
 }
 void bubbles(){
  // A few traces of air escape from the mask on the roll. Most suspended
  // particles below are motes whose trajectories belong to the water.
  Rng r{661};
  for(int i=0;i<76;i++){
   float birth=r(38,84),dt=f-birth;
   V scatter=r.srandom();
   float size=r(.003f,.015f);
   float speed=r(.017f,.033f);
   if(dt<=0)continue;
   Pose then(birth);
   V p=then.shoulder+H(then.angle)*.235f+F(then.angle)*.107f-Z*.09f;
   p+=Y*dt*speed+scatter*(.024f+.0033f*dt)+X*(.048f*sinf(dt*.31f+scatter.x*4));
   if(!l.visible(p,size))continue;
   l.tag=Swirl;
   l.oval(p,V(size,size*.82f,size),{},[&](V p,V n,V){
    float rim=powf(1-fabsf(dot(n,unit(l.cam.eye-p))),2);
    return col(0x146a8d)+V(.6f,.92f,1)*(.65f*rim+.71f*powf(sat(n.y),3));
   },8,6);
  }
 }
 void water(){
  for(int y=0,k=0;y<l.h;y++)for(int x=0;x<l.w;x++,k++){
   Pixel& a=l.P[k];
   V ray=l.cam.ray(x+.5f,y+.5f),d=unit(ray);
   V eye=l.cam.eye;
   float deep=sat(.27f+.71f*d.y+.067f*eye.y);
   float forward=sat(dot(d,key));
   V glow=V(.10f,.70f,.8f)*(.59f*powf(forward,8)+.42f*powf(forward,3));
   V abyss=mix(col(0x020e2a),col(0x137fa8),deep)+glow;
   V c=abyss;
   if(a.mat==-1){
    if(d.y>.14f){
     V wave=eye+d*((6.5f-eye.y)/d.y);
     float q=flux.at(wave.x*.127f,wave.z*.127f);
     float n=fbm(wave.x*.44f+f*.013f,wave.z*1.61f);
     float prism=sat(.91f*q+2.47f*(n-.4f));
     c+=V(.52f,.82f,.96f)*prism*(.23f+.91f*sq(forward))*ease(.16f,.85f,d.y);
     c+=V(.79f,.92f,.89f)*powf(forward,32);
    }
   }else{
    V p=eye+ray*a.z;
    float caustic=flux(p);
    float distance=max(0.f,a.z-1.2f);
    float fog=1-1/(1+.055f*distance+.0048f*distance*distance);
    if(a.mat==Cave||a.mat==Floor)fog=1-1/(1+distance*.119f);
    if(a.mat==Body||a.mat==Rope){
     float lit=sat(a.c.y*1.32f+.073f);
     c=a.c*(.78f+.49f*caustic)+V(.12,.73,.83)*(caustic*lit*.51f);
     c=mix(c,abyss,.44f*fog);
     if(a.mat==Rope)c*=.82f;
    }else if(a.mat==Glass||a.mat==Tag||a.mat==Swirl)c=a.c;
    else c=mix(a.c*(.37f+.49f*caustic),abyss,fog);
   }
   // Integrate the changing sheet of scattered light along this camera ray.
   if(!control){
    float reach=min(8.5f,a.z),density=0;
    float shear=d.x-.39f*d.y;
    float v=eye.x-.39f*eye.y;
    for(int i=0;i<5;i++){
     float step=(i+.5f)/5*reach;
     float along=v+shear*step;
     float across=eye.z-.38f*eye.y+(d.z-.38f*d.y)*step;
     float q=flux.at(.053f*along,.034f*across);
     density+=max(0.f,q-.21f);
    }
    c+=V(.18,.63,.75)*(density*reach*.031f*(.38f+deep*.73f));
   }
   a.c=c;
  }
 }
 void sediment(){
  Rng r{517};
  for(int i=0;i<2600;i++){
   V p=V(r(-5,5),r(-3,7),r(-3,10));
   float size=r(.00057f,.0032f);
   float k=r(.19f,.44f);
   p+=V(.074f*sinf(f*.034f+i),f*.0021f,.086f*cosf(f*.053f+i));
   V uv=l.cam.toscreen(p);
   if(uv.z<0||uv.z>1.9f)continue;
   float radius=min(2.6f,max(.71f,uv.z*l.cam.f*size));
   if(uv.x<0||uv.x>=l.w||uv.y<0||uv.y>=l.h)continue;
   for(int v=max(0,int(uv.y-radius));v<min(l.h,int(uv.y+radius+1));v++)
    for(int u=max(0,int(uv.x-radius));u<min(l.w,int(uv.x+radius+1));u++){
     float fall=sat(1-(sq(u+.5f-uv.x)+sq(v+.5f-uv.y))/sq(radius));
     if(l(u,v).z*uv.z>1)l(u,v).c+=V(.46f,.87f,.96f)*(k*fall);
    }
  }
 }
 void draw(Film& film){
  gulf();line();trunk();fins();head();arms();ribbon();bubbles();
  if(std::getenv("BOUNDS")){
   int top=l.h,bottom=0;
   for(int y=0;y<l.h;++y)for(int x=0;x<l.w;++x)if(l(x,y).mat==Body){top=min(top,y);bottom=max(bottom,y);}
   V a=l.cam.toscreen(tip);
   fprintf(stderr,"%d %d %d %.4f %.3f %.3f\n",int(f),top,l.h-1-bottom,len(tip-s.marker),a.x/l.w,a.y/l.h);
  }
  water();sediment();film.add(l);
  auto glow=film.glow(.63f,.35f,film.w*.016f);
  film.process([&](V c,float x,float y,int k){
   float r=sq(x/film.w-.5f)+sq(y/film.h-.5f);
   return (c+glow[k]*.187f)*(1-.53f*r)+(rand01(k+int(f)*132)-.5f)*.021f;
  });
 }
};
void render(Film& film,int frame){
 Lens l(film.w*film.ss,film.h*film.ss);
 Shot{l,frame}.draw(film);
}
} // namespace deep
