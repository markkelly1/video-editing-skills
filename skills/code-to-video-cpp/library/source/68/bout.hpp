#pragma once
namespace Bout {
enum {CARTON=710,TAPE,LEATHER,FLOOR,UPPER,LOOP,STITCH,GILT};
const V blue=rgb(0x2057d3),cobalt=rgb(0x082b91),inkblue=rgb(0x0a173e),navy=rgb(0x121024),ruby=rgb(0xe71725),burgundy=rgb(0x8a0923),warm=rgb(0xffb62c),brass=rgb(0xffce77),cream=rgb(0xffefca),red=rgb(0xf4301d);
constexpr float face=1.039f,H=1.81f,corner=.106f,half=1.888f,line=half-corner,section=face-corner,curve=pi*.5f*corner;
float star(float x,float y,float r){
 float t=abs(frac((atan2f(y,x)-pi*.5f)/(tau/5.f)+.5f)-.5f)*(tau/5.f);
 float size=r*.241f/max(.21f,.241f*cosf(t)+.667f*sinf(t));
 return ink(hypot2(x,y)-size,.005f);
}
// An original linocut of a fist. Mirror the coordinates at the meeting point,
// then transfer them to the tape without changing the registration on the back.
V signal(float u,float v,V base){
 float x=u,y=v;
 V navy=rgb(0x170f36);
 float a=atan2f(y,x-.541f);
 float k=ink(abs(frac(a*(15.f/tau))-.5f)-.149f,.019f)*s(.228f,.731f,x);
 V art=mix(base,warm,k*.741f);
 float wrist=ink(abs(x-1.127f)-.192f);
 float slab=rbox(x-1.117f,y,.146f,.266f,.021f);
 float metacarpal=rbox(x-.631f,y-.024f,.392f,.276f,.096f);
 float thumb=rbox(x-.473f,y+.134f+.247f*(x-.467f),.231f,.107f,.097f);
 float knuckle=8;
 for(int j=0;j<4;j++){
   float shift=abs(j-1.41f)*.029f;
   float block=rbox(x-.224f-shift,y-(.233f-.144f*j),.174f-.012f*j,.081f,.068f);
   knuckle=min(knuckle,block);
 }
 float body=min(min(slab,metacarpal),min(thumb,knuckle));
 float outline=ink(body-.033f);
 art=mix(art,navy,outline);
 art=mix(art,cream,ink(body));
 for(int j=0;j<3;j++){
  float y1=.154f-.139f*j;
  float stroke=seg(x,y,.088f+.018f*j,y1,.378f+.017f*j,y1-.024f);
  art=mix(art,navy,ink(stroke-.016f,.004f));
 }
 art=mix(art,navy,ink(abs(thumb)-.014f,.005f));
 art=mix(art,warm,ink(thumb+.014f,.005f));
 art=mix(art,navy,ink(seg(x,y,.94f,-.239f,.94f,.248f)-.025f,.006f));
 art=mix(art,base,ink(rbox(x-1.133f,y,.086f,.23f,.021f),.006f));
 art=mix(art,cream,star(x-1.139f,y,.091f));
 float cuff=ink(seg(x,y,.681f,.07f,.821f,.071f)-.016f)+ink(seg(x,y,.729f,.061f,.791f,.151f)-.012f);
 return mix(art,navy,sat(cuff));
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==TAPE||m==CARTON){
  float u=uv.x,v=uv.y;
  bool tape=m==TAPE;
  c=tape?ruby:blue;
  if(tape){
   float edge=abs(v);
   float w=abs(frac(u*7.729f)-.5f);
   c=mix(c,cream,ink(abs(edge-.349f)-.012f,.004f));
   c=mix(c,burgundy,ink(edge-.408f,.009f)*ink(.391f-w,.008f)*.77f);
   if(!control&&u<1.514f&&edge<.342f)c=signal(u,v,c);
   if(u>1.488f&&u<4.58f){
    float tick=ink(abs(frac((u-abs(v)*.78f)*3.344f)-.5f)-.137f,.019f);
    c=mix(c,cream,tick*.864f*s(.292f,.218f,edge));
   }
   if(u<.036f)c=warm;
  }else{
   if(abs(v)<.398f)c=cobalt;
   if(abs(v)<.364f&&u<1.519f&&control)c=signal(u,v,c);
   c=mix(c,cream,ink(abs(abs(v)-.547f)-.014f));
   if(abs(v)>.65f){
    c=mix(c,cobalt,.77f*ink(abs(frac((u+v)*6.31f)-.5f)-.184f,.039f));
   }
   if(abs(v)<.298f)c=mix(c,cream,star(u-.413f,v,.141f)*.812f*(!control));
  }
  c=c*(.991f+.047f*noise2(uv.x*177,uv.y*134));
  float sh=d.shade(p,n),a=d.ao(x,y,n,z);
  float lam=.594f+.428f*sh*sat(dot(n,d.lamp)+.302f)+.11f*sat(n.y);
  return c*(lam*(.734f+.266f*a))+V{27,19,13}*(pow4(1-dot(n,e))+.421f*pow16(sat(dot(n,norm(e+d.lamp)))));
 }
 if(m==LEATHER||m==LOOP){
   float pock=noise(uv*94),seam=noise(uv*43);
   c=c*(1+.053f*pock+.062f*seam);
   float sh=d.shade(p,n),a=d.ao(x,y,n,z);
   V ref=reflect(-e,n);
   float rim=pow4(1-dot(n,e)),hi=pow16(sat(dot(n,norm(d.lamp+e))));
   float box=pulse(-.861f,-.74f,-.481f,-.312f,ref.x)*s(.18f,.626f,ref.y);
   float back=sq(sat(dot(n,norm(V{.751f,.233f,-.528f}))));
   float k=.633f+.487f*sat(dot(n,d.lamp)+.239f)*sh+.069f*n.y;
   return c*(k*(.621f+.379f*a))+V{94,69,45}*(back+.413f*rim)+V{137,107,106}*((.488f*box+.568f*pow4(hi)+.214f*hi)*sh*(.88f+.212f*pock));
 }
 if(m==FLOOR){
   float r=hypot2(p.x,p.z);
   float circle=ink(abs(r-3.52f)-.041f,.01f)+ink(abs(r-3.735f)-.018f,.01f);
   c=mix(cobalt,cream,sat(circle));
   c=c*(.871f+.117f*noise2(p.x*145,p.z*145)+.25f*gauss(r/4));
 }
 if(m==GILT)return d.base(GOLD,p,n,e,c,uv,x,y,z);
 return d.base(m,p,n,e,c,uv,x,y,z);
}
// Arc length on one half of the rounded carton.
V perimeter(float u,float& a){
 if(u<line){a=0;return {u,0,face};}
 u-=line;
 if(u<curve){a=u/corner;return {line+corner*sinf(a),0,section+corner*cosf(a)};}
 u-=curve;
 if(u<section*2){a=pi*.5f;return {half,0,section-u};}
 u-=section*2;
 if(u<curve){a=pi*.5f+u/corner;return {line+corner*sinf(a),0,-section+corner*cosf(a)};}
 a=pi;return {line-u+curve,0,-face};
}
constexpr float length=2*line+2*section+2*curve;
void parcel(Stage&d,float side,float f){
 Local b{d,O,side>0?M{}:M{-X,Y,Z}};
 d.grid(CARTON,188,7,[&](float h,float v){
   float a,u=length*h;V p=perimeter(u,a);
   p.y=.011f+1.796f*v;
   return Vertex{b.at(p),blue,{u,p.y-.891f,0}};
 });
 for(float j:{-1.f,1.f}){
   b.box({.916f,.919f,(face-.06f)*j},{1.843f,1.77f,.105f},inkblue,.033f);
   b.box({.918f,1.798f,(face-.049f)*j},{1.836f,.061f,.089f},cream,.013f);
 }
 b.box({half-.062f,.907f,0},{.102f,1.781f,2.013f},inkblue,.028f);
 b.box({half-.051f,1.799f,0},{.096f,.061f,2.013f},cream,.013f);
 b.box({half-.013f,.851f,0},{.019f,.71f,1.829f},cobalt,.008f);
 b.bar({.011f,.206f,face-.006f},{line,.206f,face-.006f},.017f,cream);
 float release=smooth5(65,91,f);
 float dt=pos(f-84);
 float angle=release*(2.42f+.27f*cosf(.217f*dt)*expf(-.054f*dt))+.046f*gauss((f-58)/5);
 Local lid=b.child({half-.031f,H+.014f,0},rz(-angle));
 lid.box({-.929f,0,0},{1.855f,.082f,2.104f},blue,.035f);
 lid.box({-.924f,-.043f,0},{1.794f,.014f,2.054f},cobalt,.007f);
 lid.box({-1.831f,.0f,0},{.049f,.111f,2.077f},brass,.014f,GILT);
 for(int i=0;i<4;i++){
   float a=.141f+i*.069f;
   lid.box({-.914f,-.053f,.631f-a},{1.321f,.015f,.023f},warm,.002f);
   lid.box({-.904f,.049f,a-.035f},{1.341f,.016f,.029f},cream,.005f);
 }
 // Transport the released part as an inextensible strip from the moving tangency.
 float torn=4.092f*smooth5(-8,102,f);
 float a;V p=perimeter(torn,a);p+=V{sinf(a),0,cosf(a)}*.029f;
 int seg=321;vector<V> starts(seg+1),rise(seg+1);
 float k=torn/seg;
 for(int i=0;i<=seg;i++){
    float w=k*i;
    starts[i]=p;
    float wind=s(.733f,2.39f,w)*s(31,76,f);
    float phase=.217f*f-.72f*w+side*.126f;
    float bend=min(pi-a,w/.103f);
    float u=a+bend+wind*(1.468f+.519f*sinf(phase)+1.069f*pos(w-2.15f));
    float v=.029f*sinf(5*w)*s(.4f,.98f,w)+wind*(.297f*sinf(phase+.517f)+.207f);
    V tangent={-cosf(u)*cosf(v),sinf(v),sinf(u)*cosf(v)};
    rise[i]=turn(norm(Y-tangent*tangent.y),tangent,.542f*wind*sinf(.178f*f-1.932f*w));
    p+=tangent*k;
 }
 for(int released=0;released<2;released++){
  if(released&&torn<.001f)continue;
  int n=released?seg:236;
  d.grid(TAPE,n,9,[&](float h,float v){
   float u=released?torn*(1-h):mix(torn,length,h);
   float a;V start=perimeter(u,a);
   V up=Y;
   if(released){start=starts[int(h*seg+.5f)];up=rise[int(h*seg+.5f)];}
   else start+=V{sinf(a),0,cosf(a)}*.029f;
   float edge=.396f+.011f*cosf(49*u);
   float t=(v*2-1)*edge;
   V q=start+Y*.891f+up*t;
   return Vertex{b.at(q),ruby,{u,t,side}};
  });
 }
 // Perforated rails stay with the stock.
 for(int j=0;j<33;j++){
  float u=.051f+.134f*j,angle;
  V q=perimeter(u,angle)+V{sinf(angle),0,cosf(angle)}*.012f;
  for(float y:{.479f,1.304f})b.box(q+Y*y,{.081f,.019f,.023f},cream,.003f,MATTE,ry(angle));
 }
}
void plunger(Stage&d,float side,float f){
 float rise=smooth5(70+side*1.41f,96+side*1.41f,f);
 float anticipation=gauss((f-59)/5);
 float squash=gauss((f-111)/3.27f);
 float bump=s(95,111,f)*(1-s(111,124,f));
 float settle=pos(f-96);
 float spring=expf(-settle*.037f)*sinf(.277f*settle);
 float h=.82f+rise*(2.056f+.173f*spring)+.195f*anticipation+.103f*bump+.194f*side*gauss((f-129)/5);
 float x=.9f-.213f*bump+.161f*s(112,132,f);
 float pitch=.19f*rise+.396f*bump-.337f*s(111,126,f)+spring*.123f;
 Local halfStage{d,O,side>0?M{}:M{-X,Y,Z}};
 Local glove=halfStage.child({x,h,.018f+.052f*side},rz(pitch)*ry(-.451f+side*.186f));
 V leather=side<0?red:ruby;
 // Rounded knuckle block, gathered palm and thumb rolled across the leading edge.
 auto padded=[&](V q,float u,float v){
   float y=signpow(q.y,.842f),a=u*tau;
   float k=.72f+.299f*s(-.71f,.17f,y);
   float gather=.01f*sinf(14*a+3*y)*s(-.141f,-.581f,y);
   float x=(.62f*k+gather)*signpow(q.x,.81f);
   float z=(.491f+.083f*y)*signpow(q.z,.85f);
   float lobe=.021f*cosf(x*18.f)*s(.34f,.98f,y);
   V p={x*(1-.099f*squash),.036f+.773f*y+lobe,z+.087f*sq(y)};
   return Vertex{glove.at(p),leather,p};
 };
 d.globe(LEATHER,77,46,padded);
 glove.ell({-.413f,-.093f,.319f},{.274f,.452f,.284f},leather,LEATHER,rz(.54f)*rx(.262f),34);
 glove.path({{-.659f,.099f,.272f},{-.596f,.239f,.423f},{-.429f,.194f,.555f},{-.29f,-.037f,.573f},{-.172f,-.234f,.463f},{-.173f,-.422f,.336f}},.016f,burgundy,STITCH);
 glove.path({{-.412f,-.142f,.442f},{-.327f,-.224f,.482f},{-.276f,-.286f,.437f}},.012f,warm,MATTE);
 auto seam=[&](float t,float offset){
   float a=-.382f+3.539f*t;
   float b=.314f+offset;
   V q={cosf(a)*cosf(b),sinf(a),abs(cosf(a))*sinf(b)};
   return padded(q,atan2f(q.x,q.z)/tau,0).p;
 };
 d.tube(STITCH,64,9,[&](float t){return seam(t,0);},burgundy,.018f);
 for(int j=0;j<35;j++)d.bar(STITCH,seam(j/35.f,.063f),seam((j+.599f)/35,.063f),.005f,warm,6);
 glove.rod({0,-.968f,0},{0,-.542f,0},.411f,cream,LOOP,44,.43f);
 glove.ring(Y*-.568f,.432f,.048f,navy,LEATHER,rx(pi/2),52);
 glove.ring(Y*-.943f,.418f,.031f,burgundy,LEATHER,rx(pi/2),48);
 for(float j:{-1.f,1.f})for(int i=0;i<3;i++){
   float y=-.881f+.114f*i;
   glove.ring({j*.119f,y,.42f},.025f,.011f,brass,GILT,{},12,5);
   glove.bar({j*.119f,y,.425f},{-j*.119f,y+.061f,.463f},.016f,cobalt);
 }
 V end=glove.at(Y*-.929f),start=halfStage.at(X*.911f+Y*.222f);
 d.tube(GILT,143,9,[&](float t){return mix(start,end,t)+xz(t*tau*6.33f)*.259f;},brass,.051f);
 d.cyl(STEEL,start,end,.137f,navy,24);
}
void set(Stage&d){
 float f=d.frame,t=smooth5(6,58,f),out=smooth5(52,105,f);
 V aim={.0f,1.053f+.921f*out,.632f*(1-t)};
 V eye=mix(V{-2.14f,1.761f,6.64f},V{2.71f,3.349f,7.348f},t);
 eye=mix(eye,V{-.534f,3.506f,8.318f},out);
 d.view(eye,aim,4.893f+1.821f*t+1.752f*out,aim,27.521f,.048f*(1-t)-.013f*t+.032f*gauss((f-111)/4));
 d.sun({-.476f,1,.793f},{0,1,0},14.513f);
 d.ambient=.337f;d.fill=.241f;d.sky=rgb(0xbbbdfa);d.ground=rgb(0xb94161);d.edge={.791f,.411f,.306f};d.softness=.057f;
 d.fogAmount=.256f;d.fogEnd=11.24f;d.fogColour=rgb(0x463461);d.keep=.742f;d.bloom=.071f;d.vignette=.631f;d.grain=1.688f;
 Local arena{d};
 d.grid(FLOOR,12,16,[&](float u,float v){return Vertex{{(u-.5f)*18,-.021f,v*18-9},blue,O};});
 arena.box({0,4,-8},{31,15,.38f},navy,0,MATTE);
 for(int i=-11;i<=11;i++){
   float x=.776f*i;
   arena.box({x,2.463f,-7.174f},{.075f,9,.091f},blue);
   for(int k=0;k<4;k++)arena.ell({x,.428f+.652f*k+.072f*abs(x),-6.973f},gray(.069f),i%3?V{341,193,81}:V{213,268,339},LAMP,{},8);
 }
 for(float j:{-1.f,1.f}){
  V p={j*3.891f,0,-3.874f};
  arena.rod(p,p+Y*3.496f,.114f,brass,GILT);
  arena.box(p+Y*2.086f,{.479f,1.972f,.436f},j>0?red:blue,.153f,LEATHER);
  for(int k=0;k<4;k++){
    float y=.517f+k*.741f;
    arena.bar({p.x,y,p.z},{p.x,y,6.183f},.049f,k%2?red:cream,GLAZE);
    if(j>0)arena.bar({-p.x,y,p.z},{p.x,y,p.z},.049f,k%2?red:cream,GLAZE);
  }
 }
 arena.box({0,.047f,0},{3.691f,.092f,1.815f},navy);
 for(float side:{-1.f,1.f}){parcel(d,side,f);plunger(d,side,f);}
}
}
