#pragma once
namespace Gutter {
enum{CHUTE=1110,WAVES,DUCK,POOL,ROOF,BRASS,EDGE,RAIN,BUBBLE,STRIPE};
const V lemon=rgb(0xffc632),ochre=rgb(0xd07a0c),cream=rgb(0xfff4d8),red=rgb(0xf1201c),ruby=rgb(0xce0725),orange=rgb(0xff9c0e),navy=rgb(0x0d2140),slate=rgb(0x205667),deep=rgb(0x12253b),aqua=rgb(0x19b9c2),sky=rgb(0xbaf0ff),silver=rgb(0xe1dee0);
const V basin={2.31f,0,.497f};
const vector<V> spine={
 {-.65f,2.724f,-.846f},{-1.087f,2.436f,-1.273f},{-1.161f,2.232f,-1.814f},
 {-.904f,2.096f,-2.317f},{-.351f,2.047f,-2.553f},{.216f,1.996f,-2.491f},
 {.746f,1.93f,-2.164f},{.897f,1.875f,-1.637f},{.763f,1.811f,-1.151f},
 {.317f,1.745f,-.808f},{-.303f,1.674f,-.706f},{-.83f,1.609f,-.529f},
 {-1.07f,1.541f,-.19f},{-.851f,1.488f,.145f},{-.309f,1.429f,.273f},
 {.476f,1.291f,.317f},{1.094f,1.188f,.568f},{1.407f,1.058f,1.136f},
 {1.352f,.963f,1.889f},{.901f,.838f,2.413f},{.183f,.732f,2.624f},
 {-.64f,.612f,2.554f},{-1.233f,.536f,2.244f},{-1.52f,.477f,1.797f},
 {-1.367f,.415f,1.337f},{-.959f,.437f,1.137f},{-.514f,.511f,1.114f},{-.101f,.743f,1.186f}};
struct Section{V p,dir,right,up;float width,bank,arc;};
V raw(float u){return through(spine,u)-X*1.334f;}
Section at(float u){
 u=sat(u);
 V p=raw(u),dir=norm(raw(u+.001f)-raw(u-.001f)),side=norm(cross(Y,dir));
 float width=(control?.315f:.336f+.194f*sq(dir.z)+.081f*s(.908f,.994f,u)+.062f*gauss((u-.421f)/.055f));
 float bank=(control?0:.181f*dir.z+.15f*gauss((u-.85f)/.129f));
 side=turn(side,dir,bank);V up=norm(cross(dir,side));
 return {p,dir,side,up,width,bank,0};
}
constexpr int steps=422;
Section path[steps+1];
float length,track,air,hit;
V duckpos,tangent;
void course(Stage&d){
 path[0]=at(0);length=0;
 for(int i=1;i<=steps;i++){path[i]=at(float(i)/steps);length+=len(path[i].p-path[i-1].p);path[i].arc=length;}
 float f=d.frame;
 float fly=sat((f-97)/25.f);
 float travel=sat((f+8)/105.f);track=length*travel;
 int k=1;while(k<steps&&path[k].arc<track)k++;
 float q=(track-path[k-1].arc)/(path[k].arc-path[k-1].arc);
 V p=mix(path[k-1].p,path[k].p,q);
 V t=norm(mix(path[k-1].dir,path[k].dir,q));
 air=4*fly*(1-fly);
 hit=pos(f-122);
 V end=basin+V{-.121f,.406f,.113f};
 duckpos=mix(p+Y*.144f,end,fly)+Y*(2.177f*air+.024f*sinf(f*.475f));
 duckpos+=V{.342f*s(0,22,hit),-.235f*sinf(hit*.506f)*expf(-.128f*hit),.121f*s(0,23,hit)};
 V jump=norm(V{1,.835f*(1-fly*2),-.157f});
 tangent=norm(mix(t,jump,s(94,102,f)));
 tangent=norm(mix(tangent,V{.437f,.085f,.951f},s(113,142,f)));
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==ROOF){
   float tile=.721f;
   float row=floorf(p.z/tile);
   float u=frac(p.x/tile+.5f*row),v=frac(p.z/tile);
   float edge=min(abs(u-.5f),abs(v-.5f));
   float grout=ink(edge-.011f,.006f);
   float stone=noise2(p.x*41,p.z*45);
   V dye=mix(rgb(0x173e56),rgb(0x28616e),.5f+.46f*noise2(p.x*.372f,p.z*.618f));
   c=dye*(.96f+.09f*stone-.396f*grout);
   float wet=s(-.616f,.443f,noise2(p.x*1.6f,p.z*1.6f));
   float fade=gauss((p.x+1.42f)/2.521f)*gauss(p.z/3.4f);
   return c*((.783f+.31f*d.shade(p,n))*(1-.221f*fade))+V{14,24,32}*wet;
 }
 if(m==POOL||m==WAVES){
  float foam=0,cr=0;
  if(m==WAVES){
    float s0=uv.x-d.frame*.179f;
    float wake=gauss((uv.x-track+.294f)/.429f);
    float edge=s(.769f,.982f,abs(uv.y));
    float swirl=.5f+.5f*noise2(s0*6,uv.y*3);
    cr=sin(s0*11+uv.y*3)+.68f*sin(s0*7-uv.y*8);
    foam=edge*(.24f+.73f*swirl)+wake*swirl*.683f;
    c=mix(rgb(0x03689c),rgb(0x24c8d1),.512f+.336f*uv.y+.167f*cr);
  }else{
   V q=p-basin;
   float r=hypot2(q.x,q.z);
   cr=sin(q.x*11+sin(q.z*9+d.frame*.113f))+sin(q.z*12-q.x*6+d.frame*.191f);
   foam=s(0,4,hit)*s(26,8,hit)*gauss((r-.061f*hit)/.237f)*(.572f+.532f*noise2(q.x*87,q.z*61));
   c=aqua*(1+.099f*cr);
  }
  float sh=d.shade(p,n);
  float glitter=pow16(pow4(sat(dot(reflect(-e,n),d.lamp))));
  float caustic=ink(abs(cr)-.151f,.119f);
  return mix(c*((.691f+.309f*sh)),cream,sat(foam))+V{32,49,52}*caustic+gray(187*glitter);
 }
 if(m==STRIPE){
  c=mix(cream,red,ink(abs(frac(uv.x*29.f)-.5f)-.24f,.022f));
  if(uv.z>.5f)c=mix(cream,navy,ink(abs(frac(uv.x*29.f+.5f)-.5f)-.24f,.022f));
  m=GLAZE;
 }
 if(m==BUBBLE){
   float gloss=pow16(sat(dot(n,norm(d.lamp+e))));
   float f=.48f+.256f*n.y+.13f*sin(uv.z*17)+.13f*uv.x;
   return mix(aqua,cream,f)+V{71,87,77}*pow4(1-dot(e,n))+gray(138*gloss);
 }
 if(m==BRASS)m=STEEL;
 if(m==CHUTE||m==EDGE){
   c=c*(.977f+.047f*noise(uv*83));
   float nl=dot(d.lamp,n);
   float sh=d.shade(p,n),a=d.ao(x,y,n,z);
   float gloss=pow16(sat(dot(n,norm(d.lamp+e))));
   return c*((.672f+.408f*sh*sat(.31f+nl)+.122f*n.y)*(.643f+.357f*a))+V{57,51,39}*(pow4(gloss)+.331f*pow4(1-dot(e,n)));
 }
 if(m==DUCK){
  float nl=dot(d.lamp,n);
  float sh=d.shade(p,n),a=d.ao(x,y,n,z);
  float gloss=pow16(sat(dot(n,norm(d.lamp+e))));
  return c*((.771f+.389f*sh*sat(.31f+nl)+.103f*n.y)*(.721f+.279f*a))+V{156,129,103}*(pow4(gloss)+.273f*pow4(1-dot(e,n)));
 }
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void channels(Stage&d){
 float f=d.frame;
 auto channel=[&](float u){return path[int(u*steps+.5f)];};
 // The copper return, banked inside walls and cream rim follow the same graded spline.
 for(float k:{-1.f,1.f}){
  d.grid(CHUTE,steps,12,[&](float u,float v){
    Section a=channel(u);
    static const vector<V> profile={{.005f,-.103f,0},{0,-.061f,0},{0,.119f,0},{.018f,.157f,0},{.09f,.157f,0},{.114f,.127f,0},{.112f,-.143f,0},{.087f,-.197f,0},{.0f,-.217f,0}};
    V q=through(profile,v);
    float w=control?.58f:1.f;
    V p=a.p+a.right*((a.width+w*q.x)*k)+a.up*q.y;
    V c=mix(lemon,ochre,s(.536f,.872f,v));
    return Vertex{p,c,{a.arc,v,k}};
  });
  d.tube(EDGE,steps,7,[&](float u){auto a=channel(u);return a.p+a.right*(k*(a.width+.029f))+a.up*.151f;},cream,.026f);
  d.tube(EDGE,steps,7,[&](float u){auto a=channel(u);return a.p+a.right*(k*(a.width+.109f))-a.up*.112f;},red,.017f);
 }
 d.grid(WAVES,steps,19,[&](float u,float v){
   auto a=channel(u);float side=2*v-1;
   float s0=a.arc-f*.182f;
   float w=gauss((a.arc-track+.319f)/.359f);
   float h=.021f*sinf(s0*7+v*9)+.019f*cosf(s0*13-v*5)+.082f*w*sq(side);
   V q=a.p+a.right*(side*(a.width+.006f))+a.up*(h+.046f*sq(side));
   return Vertex{q,aqua,{a.arc,side,0}};
 });
 d.grid(CHUTE,steps,1,[&](float u,float v){auto a=channel(u);V q=a.p+a.right*((v*2-1)*(a.width+.073f))-a.up*.176f;return Vertex{q,ochre,q};});
 Local roof{d};
 for(int j=2;j<27;j+=3){
   auto a=at(j/27.f);V p={a.p.x,0,a.p.z};
   roof.rod(p,a.p-Y*.121f,.095f,navy,BRASS,18);
   roof.rod(p,p+Y*.093f,.194f,lemon,CHUTE,22,.146f);
   roof.rod(a.p-Y*.298f,a.p-Y*.133f,.13f,ochre,CHUTE,18);
 }
 auto first=path[0];
 Local gate{d,first.p,{first.right,first.up,first.dir}};
 gate.box({0,-.037f,0},{2*first.width+.177f,.342f,.096f},lemon,.039f,CHUTE);
 gate.box({0,.136f,0},{2*first.width+.184f,.046f,.111f},cream,.019f,EDGE);
 // Short ballistic train thrown off the lip by the hull.
 for(int i=0;i<34;i++){
  float age=f-(94.3f+4.192f*rnd(i+17));
  if(age<0||age>14)continue;
  V p=path[steps].p+V{0,.081f,.388f*bipolar(i*937)};
  V v={.056f+.079f*rnd(i+141),.101f+.169f*rnd(i+819),.021f*bipolar(i+57)};
  V q=p+v*age-Y*(.0118f*age*age);
  if(q.y<.48f)continue;
  float rad=(.011f+.018f*rnd(i+916))*s(14,8,age);
  if(rad>.004f)roof.ell(q,{rad,rad,rad*1.6f},cream,BUBBLE,orient(v-Y*(.0236f*age)),9);
 }
 // Curled ear ending in a slab, a second catch for rain at the upper bowl.
 if(!control){
  Local ear=roof.child({-.387f,1.818f,-2.427f},ry(.284f));
  ear.box({.668f,.011f,0},{1.234f,.231f,.59f},lemon,.049f,CHUTE);
  for(float j:{-1.f,1.f})ear.box({.685f,.129f,j*.251f},{1.103f,.141f,.079f},cream,.037f,EDGE);
  ear.box({1.228f,.06f,0},{.273f,.337f,1.047f},lemon,.063f,CHUTE);
  ear.box({.629f,.139f,.0f},{.931f,.083f,.419f},aqua,.026f,WAVES);
  Local stop=roof.child(path[steps].p,orient(path[steps].dir));
  stop.box({0,-.103f,0},{1.206f,.182f,.217f},lemon,.042f,CHUTE);
  for(float k:{-1.f,1.f})stop.box({k*.544f,.036f,0},{.207f,.239f,.232f},cream,.051f,EDGE);
 }
}
void toy(Stage&d){
 float f=d.frame;
 M rot=orient(tangent)*rz(.135f*sinf(f*.211f)+.108f*sinf(hit*.681f));
 Local b{d,duckpos,rot};
 d.globe(DUCK,48,24,[&](V q,float u,float v){
  float tail=s(-.33f,-1,q.z);
  V p={q.x*.304f,q.y*.216f+.252f*tail*tail,q.z*.437f};
  return Vertex{b.at(p),ruby,p};
 });
 for(float k:{-1.f,1.f}){
   Local wing=b.child({k*.252f, .046f+.035f*air,-.092f},rx(.168f+.311f*air)*rz((-.206f+.81f*air)*k));
   wing.ell(O,{.084f,.144f,.229f},red,DUCK,{},28);
   for(int i=0;i<3;i++)wing.ell({k*.027f,.051f-i*.041f,.014f-i*.035f},{.061f,.071f,.143f},red,DUCK,rx(.27f+i*.128f),17);
 }
 Local head=b.child({0,.267f,.193f},ry(.159f*sinf(f*.176f)+.254f*s(121,141,f)-.357f*air)*rx(.136f+.109f*sinf(.37f*f)));
 head.ell(O,{.239f,.238f,.24f},red,DUCK,{},36);
 head.ell({0,-.066f,.258f},{.184f,.064f,.189f},orange,DUCK,{},32);
 head.ell({0,-.032f,.239f},{.17f,.05f,.173f},lemon,DUCK,rx(.112f),30);
 for(float j:{-1.f,1.f}){
   head.ell({j*.171f,.016f,.144f},{.067f,.077f,.061f},cream,DUCK);
   head.ell({j*.191f,.021f,.172f},{.049f,.057f,.049f},navy,GLAZE);
   head.ell({j*.205f,.047f,.201f},gray(.017f),V{312,289,246},BRIGHT);
   head.ell({j*.063f,.016f,.271f},{.014f,.007f,.021f},ochre);
 }
 Local hat=head.child({0,.202f,-.039f},rz(-.251f));
 hat.rod(O,Y*.069f,.121f,navy,GLAZE,29);
 hat.rod(Y*.049f,Y*.121f,.136f,cream,GLAZE,36,.159f);
 hat.ell(Y*.119f,{.16f,.044f,.153f},cream,DUCK,{},28);
 hat.ell(Y*.177f,gray(.039f),red,DUCK);
 hat.path({{0,.043f,-.093f},{.039f,.011f,-.178f},{.079f,-.077f,-.267f}},.024f,navy);
}
void pond(Stage&d){
 Local ring{d,basin};
 ring.rod(O,Y*.137f,1.29f,navy,GLAZE,78);
 for(int j:{0,1})d.grid(STRIPE,188,18,[&](float h,float t){
  float u=tau*h,v=tau*t;
  V q=xz(u)*(1.271f+.139f*cosf(v))+Y*(.117f+.206f*j+.117f*sinf(v));
  return Vertex{ring.at(q),cream,{h,t,float(j)}};
 },true,true);
 d.grid(POOL,123,33,[&](float h,float v){
  float r=v*1.258f;
  float ripple=.067f*s(0,4,hit)*s(24,6,hit)*sinf(r*18-hit*.778f);
  V q=xz(h*tau)*r+Y*(.266f+ripple+.011f*v*sinf(11*h*tau+v*15-d.frame*.119f));
  return Vertex{ring.at(q),aqua,q};
 },true);
 if(hit>0){
  d.grid(BUBBLE,99,9,[&](float u,float v){
   float a=u*tau;
   float delta=.043f*sinf(a*7+v*1.4f)+.031f*sinf(a*4+v*3.2f);
   float r=.306f+.036f*hit+.221f*sq(v)+delta*v;
   float profile=.27f+.471f*pow4(sinf(a*5+.34f*sinf(a*5)))+.103f*sinf(7*a);
   float h=.185f+profile*v*s(0,5,hit)*s(18,6,hit);
   V p=xz(a)*r+Y*mix(h,.173f,v*s(-.1f,.87f,sinf(a))*.611f)+V{-.121f,0,.113f};
   return Vertex{ring.at(p),cream,{v,1,h}};
  },true);
  for(int i=0;i<83;i++){
    float t=hit-3.214f*rnd(17*i);
    float h=.326f+t*(.084f+.128f*rnd(i+401))-.0094f*t*t;
    if(t<0||h<.235f)continue;
    V p=xz(i*2.3999f)*(.242f+t*(.031f+.061f*rnd(i+14)))+Y*h;
    ring.ell(p,gray(.017f+.032f*rnd(i+24)),cream,BUBBLE,{},8);
  }
 }
}
void set(Stage&d){
 course(d);
 float f=d.frame,t=smooth5(1,45,f),fly=smooth5(84,118,f);
 V eye=mix(V{-.541f,4.575f,-3.611f},V{-.376f,13.963f,3.81f},t)+X*3.517f*sin(pi*t);
 V aim=mix(duckpos,V{-.392f,1.102f,-.088f},t);
 V follow=duckpos-Y*(.181f*air);
 float centre=s(78,97,f);
 aim=mix(aim,mix(follow,basin+V{0,.616f,0},s(121,143,f)),centre);
 eye=mix(eye,aim+V{-.781f+2.012f*air,2.296f-2.846f*air,4.437f},fly);
 d.view(eye,aim,mix(3.183f,12.742f,t)-5.882f*centre-2.992f*fly,aim,19.671f,-.091f*(1-t)+.051f*fly);
 d.sun({-.614f,1,.688f},{0,1,0},16.23f);d.softness=.041f;
 d.sky=rgb(0xd5f2f7);d.ground=rgb(0x167687);d.ambient=.439f;d.fill=.195f;
 d.key={1.071f,.931f,.739f};d.edge={.509f,.641f,.718f};d.fogColour=rgb(0x6e9da2);d.fogAmount=.381f;
 d.keep=.873f;d.grain=1.738f;d.bloom=.051f;d.vignette=.469f;d.zenith=navy;d.horizon=slate;
 Local roof{d};
 d.grid(ROOF,13,13,[&](float u,float v){return Vertex{{22*u-11,-.023f,19*v-11},slate,O};});
 for(float s:{-1.f,1.f}){
   roof.box({0,.163f,s*4.239f},{21,.379f,.282f},deep,.04f);
   roof.box({0,.374f,s*4.239f},{21,.076f,.328f},silver,.03f,BRASS);
   for(int j=-11;j<=11;j++)roof.bar({j*.746f,.41f,4.232f*s},{j*.746f,.918f,4.232f*s},.026f,navy);
   roof.bar({-10,.926f,4.232f*s},{10,.926f,4.232f*s},.034f,cream);
   for(int j=0;j<2;j++){
    float x=s*(4.831f+j*.314f);
    roof.rod({x,.143f,-4.08f},{x,.143f,4.08f},.093f,j?red:cream,GLAZE,18);
    for(int k=-3;k<=3;k++)roof.rod({x,.142f,k*.891f},{x,.142f,k*.891f+.059f},.127f,navy);
   }
 }
 for(int i=-11;i<=11;i++){
  float x=i*1.192f,h=1.686f+4.84f*rnd(110+i);
  roof.box({x,h*.5f,-7.04f},{1.158f,h,2.061f},i%2?slate:deep,.047f);
  for(int j=0;j<9;j++)for(int k=0;k<3;k++)if(.38f+j*.39f<h)roof.box({x+(k-1)*.276f,.38f+j*.39f,-5.991f},{.13f,.227f,.039f},rnd(i*83+j*19+k)<.247f?V{323,212,91}:navy,.009f,LAMP);
 }
 for(int j=0;j<224;j++){
   float x=-6+12*rnd(j+611),z=-3.8f+7.6f*rnd(j+511);
   float y=frac(rnd(j+27)-f*(.044f+.019f*rnd(171*j)))*5.53f;
   roof.bar({x,y,z},{x+.029f,y+.198f,z+.036f},.0041f,sky,FOG,4);
 }
 channels(d);pond(d);toy(d);
}
}
