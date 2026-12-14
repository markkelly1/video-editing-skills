#pragma once
#include "anatomy.hpp"
namespace Cadence {
enum{THIGH=886,CALF,RIB=901,BIB,RINK,HELMET,SPOT,KNIT,RAIL,SKIN,DISC};
const V vermilion=rgb(0xf61e12),red=rgb(0xd61711),scarlet=rgb(0xae0715),cream=rgb(0xfff5db),gold=rgb(0xffa818),navy=rgb(0x0a1631),rubber=rgb(0x151129),skin=rgb(0xba643c),carbon=rgb(0x243556),azure=rgb(0x38a4be);
struct Power{float phase,track,effort,twist,roll;};
Power stroke(float f){
 float k=s(37,87,f);
 float t=sat((f-37)/50);
 float rev=.0143f*f+.041f*(50*(t*t*t-.5f*t*t*t*t)+pos(f-87));
 float phase=tau*rev+.57f;
 float thrust=s(35,59,f)*(1-.49f*s(96,136,f));
 return {phase,rev*6.494f,thrust,sinf(phase)*(.17f+.83f*thrust),(.017f+.045f*thrust)*cosf(phase)};
}
Power run;
float loop(float x,float y,float rx,float ry,float weight){
 float X=x/rx,Y=y/ry;
 // Blend circular arcs into flat-sided race numerals without changing the counter centre.
 float outer=sq(X)+sq(Y)+.291f*sq(X*Y);
 float inner=sq(x/(rx-weight)) +sq(y/(ry-weight*.842f));
 return ink(outer-1,.036f)*ink(1-inner,.061f);
}
float number(float x,float y){
 float t=control?0.f:run.effort;
 float t0=control?0.f:run.twist;
 float shear=.037f+t*.551f+t0*.113f;
 float stretch=.044f*t0;
 float middle=.43f+.12f*t+.02f*t0;
 float dx=x-(y-.49f)*shear+.021f*t0;
 float trackWidth=.174f+.109f*t+stretch;
 float up=loop(dx,y-middle-.121f,.932f*trackWidth,.141f+.023f*t,.081f+.044f*t);
 float down=loop(dx,y-middle+.137f,trackWidth,.154f+.027f*t,.082f+.039f*t);
 return max(up,down);
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==THIGH){
   float h=uv.z;
   if(h<.726f){
    c=h<.638f?navy:h<.663f?cream:h<.683f?gold:h<.711f?red:navy;
    m=BIB;
   }else{m=SKIN;c=skin;}
 }
 if(m==CALF){
   float h=uv.z;
   if(h>.639f){m=KNIT;c=h<.654f?navy:h<.689f?vermilion:cream;}
   else{m=SKIN;c=skin;}
 }
 if(m==RIB||m==BIB||m==KNIT){
  float u=uv.x,v=uv.y;
  float weave=cosf(411*u+2.3f*sinf(v*9))*.052f+.04f*sinf(v*279+.17f*u)+.061f*noise(uv*119);
  float inkMask=0;
  if(m==BIB&&uv.z>2){
    float arc=abs(sinf(tau*u));
    float seam=arc-.65f+.316f*v;
    c=mix(navy,rgb(0x132c51),s(-.015f,.009f,seam));
    c=mix(c,rgb(0x58627a),ink(abs(seam)-.012f,.013f)*.649f);
    c=mix(c,rgb(0x284368),ink(abs(v-.147f)-.013f,.008f));
    c=mix(c,red,ink(abs(arc-.856f)-.049f)*s(.4f,.237f,v));
   }
  if(m==RIB){
    float stripe=abs(abs(u)-1.139f);
    c=mix(vermilion,red,s(.18f,.84f,v));
    c=mix(c,scarlet,s(.786f,1.628f,abs(u)));
    c=mix(c,navy,s(1.14f,1.56f,abs(u)));
    c=mix(c,gold,ink(stripe-.029f,.008f));
    c=mix(c,cream,ink(abs(stripe-.071f)-.014f,.007f));
    if(v<.091f)c=navy;
    if(v>.056f&&v<.066f)c=gold;
    if(v>.934f)c=cream;
    if(v>.959f)c=navy;
    inkMask=number(.426f*u,v);
    c=mix(c,cream,inkMask);
    float rib=cosf(139.f*u+1.294f*sin(v*14));
    weave+=.058f*rib;
    n=norm(n+X*(.043f*rib));
  }
  float l=sat((dot(n,d.lamp)+.215f)/1.215f),a=d.ao(x,y,n,z),sh=d.shade(p,n);
  float rim=pow4(1-dot(n,e)),spec=pow16(sat(dot(n,norm(e+d.lamp))));
  V out=c*((.629f+.478f*l*sh+.087f*n.y+.064f*inkMask)*(1+.738f*weave)*(.638f+.362f*a));
  return out+V{124,97,67}*(.191f*spec+.633f*rim+.188f*pow4(sat(dot(n,norm(V{.763f,.697f,-.212f})))));
 }
 if(m==HELMET){
   float a=abs(uv.x);
   c=mix(cream,red,ink(a-.036f,.0011f));
   c=mix(c,navy,ink(abs(a-.047f)-.004f,.001f));
   if(uv.z>-.1f){
    float slot=ink(rbox(a-.078f,uv.z-.026f,.011f,.091f,.01f),.0012f);
    c=mix(c,rubber,slot*s(.043f,.067f,uv.y));
   }
   return d.base(GLAZE,p,n,e,c,uv,x,y,z);
 }
 if(m==DISC){
   float r=hypot2(uv.x,uv.y);
   float a=atan2f(uv.x,uv.y);
   float stripe=ink(abs(r-.276f)-.004f,.001f);
   float weave=.048f*noise2(uv.x*418,uv.y*418);
   c=mix(rubber,carbon,.562f+.262f*sinf(a*4)+weave);
   c=mix(c,gold,stripe);
   return d.base(METALDARK,p,n,e,c,uv,x,y,z);
 }
 if(m==RINK){
  float u=uv.x,v=uv.z-run.track;
  float plank=u*14.842f;
  float seam=s(.339f,.512f,abs(frac(plank)-.5f));
  float fibre=noise2(u*197,v*.28f);
  float board=.07f*bipolar((int)floorf(plank))+.058f*fibre;
  V dye=mix(rgb(0xe1af77),rgb(0xdd8d53),s(-1.921f,2.437f,u));
  c=dye*(1+board-.149f*seam);
  if(u<-.781f)c=mix(rgb(0x0f4a75),azure,s(-3.46f,-.78f,u))*(.984f+.063f*fibre);
  if(abs(u+.712f)<.074f)c=cream;
  if(abs(u+.473f)<.037f)c=navy;
  if(abs(u-.411f)<.053f)c=red;
  if(abs(u-1.662f)<.046f)c=azure;
  float mark=abs(frac(v/15.11f)-.5f);
  c=mix(c,cream,.95f*ink(mark-.0027f,.003f));
  float glyph=ink(abs(frac((v-abs(u+1.57f)*.876f)/2.578f)-.5f)-.062f,.022f);
  if(abs(u+1.57f)<.324f)c=mix(c,cream,glyph*.66f);
  float grade=.824f+.131f*cosf(u*.951f+1.427f)+.064f*cosf(v*1.47f);
  float sheen=pow16(sat(dot(n,norm(e+d.lamp))));
  return c*(grade*(.57f+.43f*d.shade(p,n)))+V{44,29,22}*sheen;
 }
 if(m==SKIN)return d.base(HIDE,p,n,e,c,uv,x,y,z)+V{41,21,13}*pow4(1-dot(n,e));
 if(m==RAIL)return c*(.627f+.329f*sat(n.y));
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void wheel(Local bike,V hub,bool front){
 float angle=run.track/.332f;
 Local wheel=bike.child(hub,ry(-pi/2)*rz(angle));
 wheel.ring(O,.321f,.016f,rubber,RUBBER,{},82,10);
 wheel.ring(O,.297f,.016f,carbon,METALDARK,{},76,8);
 if(!front)wheel.rod(-Z*.011f,Z*.011f,.294f,navy,DISC,72);
 else{
   for(int i=0;i<18;i++){
    float a=tau*i/18;
    wheel.bar({0,0,(i%2?1:-1)*.023f},xy(a)*.298f,.00177f,carbon,STEEL,5);
   }
 }
 wheel.rod(-Z*.064f,Z*.064f,.028f,cream,METAL,14);
}
void bicycle(Local b){
 V back={0,.335f,.446f},head={0,.335f,-.568f},crank={0,.312f,0},seat={0,.937f,.168f},stem={0,.825f,-.498f};
 wheel(b,back,false);wheel(b,head,true);
 b.bar(crank,stem,.031f,azure,GLAZE,18,.047f);b.bar(crank,seat,.035f,carbon,GLAZE,18,.018f);
 b.bar({0,.794f,.129f},stem,.028f,cream,GLAZE,16);
 b.bar(stem,stem+V{0,.033f,-.164f},.021f,carbon,GLAZE);
 b.ell(seat,{.092f,.024f,.158f},navy,RUBBER,{},26);
 b.ring(crank+X*.052f,.103f,.013f,carbon,STEEL,ry(pi/2));
 b.ring(back+X*.048f,.041f,.007f,cream,STEEL,ry(pi/2));
 for(float j:{-1.f,1.f}){
   b.bar(back+X*(.054f*j),mix(crank,seat,.744f),.011f,azure,GLAZE,12);
   b.bar(back+X*(.054f*j),crank+X*(j*.047f),.012f,cream,GLAZE,12);
   b.bar(head+X*(.053f*j),stem,.018f,carbon,GLAZE,12,.029f);
   b.bar(crank+X*.052f+Y*(.101f*j),back+X*.048f+Y*(.041f*j),.005f,navy,METAL,8);
   b.path({{0,.854f,-.665f},{.143f*j,.853f,-.669f},{.212f*j,.819f,-.717f},{.22f*j,.757f,-.743f},{.222f*j,.711f,-.677f},{.214f*j,.719f,-.579f}},.016f,navy,RUBBER);
   b.rod({.214f*j,.719f,-.579f},{.214f*j,.719f,-.574f},.017f,cream);
 }
}
void athlete(Stage&d){
 float f=d.frame,g=run.effort,w=run.twist;
 Local b{d,O,rz(run.roll)};
 bicycle(b);
 float rock=.028f*cosf(run.phase*2);
 V hip={-.047f*w,1.037f+.074f*g+.27f*rock,.139f-.056f*g+.014f*sinf(run.phase)};
 V shoulder={.063f*w,1.348f+.051f*g+rock,-.335f-.036f*g};
 V spine=norm(shoulder-hip);
 V width=norm(X-spine*spine.x),rear=norm(cross(width,spine));
 auto centre=[&](float v){
   return mix(hip,shoulder,v)+rear*(.036f*sinf(pi*v))+X*(.017f*w*sinf(pi*v));
 };
 auto across=[&](float v){return turn(width,spine,w*(v-.46f)*.391f);};
 // Rib coordinates are carried by the same twisted cross sections as the shoulders.
 d.grid(RIB,168,92,[&](float u,float v){
  float a=(u-.5f)*tau;
  float wide= .184f+.019f*s(.276f,.048f,v)-.026f*gauss((v-.259f)/.181f)+.052f*gauss((v-.873f)/.192f)-.062f*s(.912f,1,v);
  float thick=.137f+.028f*s(.263f,.054f,v)-.023f*gauss((v-.317f)/.173f)+.017f*gauss((v-.782f)/.214f)-.042f*s(.891f,1,v);
  float crease=.0063f*sinf(49*v+4*sinf(3*a)+3*w)*gauss((v-.205f)/.136f)+.0041f*cosf(31*v+a*7-w*3)*gauss((v-.569f)/.216f);
  float blade=.021f*gauss((abs(a)-.483f)/.263f)*gauss((v-.791f)/.109f);
  V x=across(v),n=cross(x,spine);
  V p=centre(v)+x*((wide+crease)*sinf(a))+n*((thick+crease+blade)*cosf(a));
  return Vertex{p,red,{a,v,0}};
 },true);
 d.grid(BIB,82,25,[&](float u,float v){
   float a=tau*u;
   V p=hip+width*(.198f*sinf(a)*cosf(v*pi/2))+rear*(.155f*cosf(a)*cosf(v*pi/2))-(spine*.135f+Y*.064f)*sinf(v*pi/2);
   return Vertex{p,navy,{u,v,4}};
 },true);
 V neck=shoulder+spine*.119f+rear*.033f;
 tendon(d,shoulder-spine*.066f,neck+spine*.064f,width,{{0,.064f,.078f},{.23f,.112f,.115f},{.697f,.079f,.076f},{1,.062f,.061f}},skin,SKIN);
 Local head{d,neck+V{.003f,.057f,-.074f},ry(.071f*w)*rx(.094f+.146f*g)};
 head.ell({0,-.027f,-.033f},{.104f,.134f,.119f},skin,SKIN,{},34);
 head.ell({0,.006f,-.092f},{.116f,.059f,.088f},carbon,GLAZE,{},32);
 head.ell({0,.057f,.026f},{.139f,.057f,.182f},rubber,RUBBER,{},40);
 d.globe(HELMET,64,43,[&](V q,float u,float v){
  V p={.146f*q.x*(1-.189f*pos(q.z)),.059f+.109f*q.y-.021f*q.z,.184f*q.z+.036f*sq(pos(q.z))};
  return Vertex{head.at(p),cream,p};
 });
 for(float j:{-1.f,1.f}){
  head.ell({.101f*j,-.037f,.012f},{.017f,.038f,.023f},skin,SKIN);
  head.path({{.114f*j,.041f,.058f},{.107f*j,-.062f,.023f},{.078f*j,-.118f,-.061f},{0,-.137f,-.113f}},.008f,rubber);
  head.path({{.091f*j,.079f,.081f},{.104f*j,.103f,.011f},{.086f*j,.108f,-.107f}},.01f,navy);
  float phase=run.phase+(j>0?0:pi);
  V pedal={j*.115f,.312f+.168f*sinf(phase),.168f*cosf(phase)};
  b.bar({j*.074f,.312f,0},{j*.074f,pedal.y,pedal.z},.023f,carbon,STEEL,14,.015f);
  b.box(pedal,{.137f,.026f,.093f},navy,.009f,GLAZE);
  Local shoe=b.child(pedal+Y*.052f,rx(-.112f+.166f*cosf(phase)));
  V ankle=shoe.at({0,.029f,.097f});
  shoe.ell({0,.002f,.053f},{.061f,.052f,.157f},cream,GLAZE,{},24);
  shoe.ell({0,-.037f,.044f},{.059f,.016f,.158f},rubber);
  for(int k=0;k<3;k++)shoe.box({.0f,.038f,-.007f+k*.046f},{.115f,.023f,.028f},navy,.01f,KNIT);
  V h=hip+across(0)*(.086f*j)-Z*.036f-Y*.018f;
  V knee=elbow(h,ankle,-Z+X*(j*.061f),.494f,.471f);
  tendon(d,h,knee,X,{{-.148f,.003f,.003f},{-.109f,.058f,.053f},{-.062f,.081f,.067f},{.038f,.107f,.084f},{.284f,.117f,.099f},{.467f,.107f,.087f},{.636f,.087f,.076f},{.731f,.079f,.067f},{.875f,.063f,.057f},{.981f,.072f,.056f},{1.064f,.057f,.049f},{1.114f,.001f,.001f}},navy,THIGH,26);
  tendon(d,knee,ankle,X,{{-.084f,.024f,.022f},{0,.068f,.054f},{.183f,.069f,.063f},{.392f,.077f,.061f},{.57f,.064f,.048f},{.743f,.046f,.042f},{.944f,.038f,.035f},{1.09f,.039f,.041f}},skin,CALF,22);
  V sh=centre(.888f)+across(.888f)*(.202f*j);
  V wrist=b.at({.222f*j,.798f,-.701f});
  V joint=elbow(sh,wrist,Z+X*(.157f*j),.386f,.355f);
  arm(d,sh,joint,wrist,X,skin,SKIN,.844f);
  tendon(d,sh,joint,X,{{-.268f,.001f,.001f},{-.195f,.066f,.063f},{.062f,.098f,.09f},{.268f,.086f,.074f},{.541f,.078f,.071f},{.741f,.065f,.061f}},red,KNIT);
  for(int k=0;k<3;k++){
    float start=.571f+k*.056f;
    tendon(d,sh,joint,X,{{start,.082f-.002f*k,.073f-.003f*k},{start+.06f,.081f-.002f*k,.072f-.003f*k}},k==1?gold:cream,KNIT);
  }
  V grip=b.at({.221f*j,.754f,-.742f});
  tendon(d,wrist,grip,X,{{-.209f,.043f,.048f},{.57f,.052f,.051f},{1,.041f,.042f}},navy,RUBBER);
  for(int i=0;i<4;i++){
   float y=.738f+.017f*i;
   b.path({{.207f*j,y,-.763f},{.226f*j,y,-.779f},{.252f*j,y,-.756f},{.242f*j,y,-.727f}},.011f,i<3?navy:cream,KNIT,6,9);
  }
  b.ell({.193f*j,.758f,-.736f},{.019f,.036f,.026f},navy);
 }
}
void arena(Stage&d){
 // Banked oval in a travelling Frenet frame. Arc length drives road paint.
 auto deck=[](float x,float h,float z){
   float rad=19.6f,t=z/rad;
   return V{(rad+x)*cosf(t)-rad,h,(rad+x)*sinf(t)};
 };
 d.grid(RINK,8,98,[&](float u,float v){
  float x=u*15-8,z=v*31-24;
  return Vertex{deck(x,0,z),cream,{x,0,z}};
 });
 for(float x:{-4.889f,4.378f}){
   for(int i=0;i<5;i++){
    d.grid(RAIL,66,1,[&](float u,float v){
      float height=(i+v)*.27f,z=29*u-22;
      return Vertex{deck(x,height,z),i==3?red:i==1?cream:navy,O};
    });
   }
   for(int j=0;j<10;j++){
    d.grid(RAIL,54,1,[&](float u,float v){
      float h=1.39f+(j+v)*.5f,z=29*u-22;
      return Vertex{deck(x+copysignf(.58f*j,x),h,z),j%3?carbon:navy,O};
    });
    for(int k=0;k<31;k++){
      float z=(k+frac(run.track/.776f))*.776f-20.f;
      V p=deck(x+copysignf(.57f*j,x),1.64f+j*.5f,z);
      d.ell(LAMP,p,gray(.071f+.045f*rnd(k+55*j)),j%2?V{313,229,126}:V{172,223,303},{},8);
    }
   }
 }
}
void set(Stage&d){
 float f=d.frame;run=stroke(f);
 float a=smooth5(-6,62,f),b=smooth5(83,151,f);
 V eye=mix(V{-1.679f,1.387f,.946f},V{.033f,2.479f,.946f},a)+V{.86f,-.857f,.674f}*b;
 V aim=mix(V{0,.876f,-.029f},V{.014f,1.319f,-.079f},a)+V{.0f,-.289f,.033f}*b;
 float lens=mix(3.399f,1.302f,a)+1.852f*b;
 d.view(eye,aim,lens,aim,23.3f,-.131f-.137f*a+.153f*b+.023f*run.twist);
 d.sun({-.661f,1,.583f},{0,.779f,0},4.596f);
 d.ambient=.332f;d.ground=rgb(0xa75131);d.sky=rgb(0xe0efff);d.fill=.186f;
 d.edge={.69f,.623f,.5f};d.key={1.034f,.958f,.848f};d.softness=.071f;d.keep=.202f;
 d.fogColour=rgb(0xb59b91);d.fogAmount=.31f;d.fogStart=1.24f;d.fogEnd=9.5f;d.vignette=.453f;d.grain=1.872f;d.bloom=.091f;
 d.zenith=navy;d.horizon=carbon;arena(d);athlete(d);
}
}
