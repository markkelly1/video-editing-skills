#pragma once
#include "craft.hpp"
namespace dales {
const V black=rgb(0x211925),honey=rgb(0xb75b2d),cream=rgb(0xffefd3),umber=rgb(0x653320),rust=rgb(0xa03120);
struct Stone {
  V c,h;int seed;
  M B;
  V cast(V q){return c+B*q;}
  void dress(Stage&d,V hue,bool bonding=false,bool moss=false){
    int m=seed*137;
    // A terrace is made of six chipped cross-sections. Preserve a flat patch in the middle of both beds.
    float margin=min(h.x*.39f,.186f);
    V shape[6][16];
    for(int k=0;k<6;k++){

      float chip=(k==0||k==5)?.117f:k==1?.031f:k==4?.045f:0;
      float lift=k==0?-1:k==1?-.79f:k==2?-.36f:k==3?.41f:k==4?.73f:1;
      for(int i=0;i<16;i++){
        float w=i*.25f,l=frac(w);
        V q=w<1?V{1-2*l,0,1}:w<2?V{-1,0,1-2*l}:w<3?V{2*l-1,0,-1}:V{1,0,2*l-1};
        q.y=lift;
        V t=q*h;
        float bevel=.26f+.67f*rnd(m+i*7+k);
        t.x-=q.x*margin*(chip*4.6f*bevel+.124f*rnd(m+311*i+3*k)+(i%4==0?.34f:0.f));
        t.z-=q.z*(chip*bevel+.026f*rnd(m+127*i+3*k)+(i%4==0?.058f:0.f));
        t.y+=h.y*(.055f*bipolar(m+72*i+13*k)+.056f*bipolar(m)*q.x);
        t.y+=h.y*(.114f*bipolar(m+72*i+1)*(.61f+.39f*lift)+.201f*bipolar(m+901)*q.x);
        t.z+=.033f*q.z*bipolar(m+11*i);
        t.x+=.051f*(q.y*bipolar(m+1)+q.z*bipolar(m+5));
        if(k==1&&bonding)t.z+=.019f*q.z;
        if(bonding&&k==0)t.y=-h.y;
        shape[k][i]=t;
      }
    }
    for(int k=0;k<5;k++)d.grid(SLATE,16,1,[&](float u,float v){
      int j=k+int(v+.5f),i=int(16*u+.5f)%16;
      V q=shape[j][i];
      float r=(k==0||k==4?.885f:1)*(1+.133f*bipolar(m+161*i+93*k));
      return Vertex{cast(q),hue*r,q+X*float(seed)*.17f};},true,false,.852f);
    for(int k:{0,5})d.grid(SLATE,16,1,[&](float u,float v){
      V q=mix(shape[k][int(16*u+.5f)%16],V{0,k?h.y:-h.y,0},v);
      return Vertex{cast(q),hue,q+X*float(seed)*.17f};},true);
    if(moss){
      for(int i=0;i<11;i++){
       int n=i*14+91*seed;
       V q{h.x*(-.58f+.89f*rnd(n)),h.y*.94f,h.z*(.39f+.43f*rnd(n+1))};
       V col=mix(rgb(0x49531d),rgb(0x839028),rnd(n+2));
       d.ell(GRASS,cast(q),{.045f+.091f*rnd(n+3),.029f,.087f},col,B,9,.5f);
       if(i%2)for(int j=0;j<4;j++){
        V p=q+X*.029f*bipolar(n+4*j)+Z*.033f*bipolar(n+7*j);
        d.bar(GRASS,cast(p),cast(p+V{.04f*bipolar(n+6*j),.031f+.074f*rnd(n+3*j),.042f*bipolar(n+9*j)}),.012f,col,4,.0006f);
       }
      }
    }
    if(control&&!bonding) box(d,LIME,c-B.z*.011f,h+V{.025f,.017f,-.021f},rgb(0xb7b4a3),B);
  }
};
V grey(int seed){V colours[]={rgb(0x79888f),rgb(0x506278),rgb(0x59666c),rgb(0x767478),rgb(0x667682),rgb(0x828088),rgb(0x66615f),rgb(0x384354),rgb(0x85878c)};return colours[hash32(seed)%9];}
void stooks(Stage&d,V foot,int count,int seed,float size,bool wild=false){
 for(int i=0;i<count;i++){
   int k=i*133+seed;
   V p=foot+V{.29f*bipolar(k+1),-.03f,.16f*bipolar(k+2)};
   float height=size*(.54f+.74f*rnd(k));
   float wind=.15f*sinf(.063f*d.frame-1.58f*p.x);
   V top=V{.68f*bipolar(k+3)+wind,1,.58f*bipolar(k+4)}*height;
   V mid=top*.46f+V{-.15f*top.x,.178f*height,0};
   V col=mix(rgb(0x838f27),rgb(0xc3c440),rnd(k+17));
   V side=ry(9.f*rnd(k+11))*X*(.142f*height);
   d.grid(GRASS,1,3,[&](float u,float v){
     V q=bez(p,p+mid,p+top,v)+side*((.5f-u)*(1-v));
     return Vertex{q,mix(rgb(0x424b13),col,v),q};});
   if(wild&&i%8==0){
     V f=p+top;
     d.ell(GRASS,f,gray(.022f),rgb(0xec8620),{},7);
     for(int j=0;j<7;j++){
        M B=ry(j*tau/7)*rx(-.61f+rnd(k+j)*.7f);
        d.ell(GRASS,f+B.z*.039f,{.015f,.009f,.031f},rgb(0xfff4db),B,6);
     }
   }
 }
}
void spire(Stage&d,V foot,int seed,float h){
  float lean=.169f*bipolar(seed)+.101f*sinf(.046f*d.frame+seed);
  auto stalk=[&](float t){return foot+V{lean*t*t,t,-.156f*t}*h;};
  d.tube(GRASS,17,6,stalk,rgb(0x496927),.019f,.007f);
  for(int i=0;i<17;i++){
    float u=i/16.f;V p=stalk(.26f+.735f*u);
    M B=ry(2.411f*i+seed)*rx(-.77f-.45f*u);
    float r=.103f*(1-.63f*u);
    V colour=mix(rgb(0xbc2d67),rgb(0xffbdd2),.7f*rnd(i*31+seed));
    d.grid(GRASS,10,5,[&](float a,float b){
       float width=r*(.13f+.78f*s(0,.6f,b)-.21f*s(.5f,.92f,b)+.16f*s(.89f,.99f,b));
       float angle=a*tau;
       V q{width*cosf(angle),r*(1.79f*b+.094f*b*sinf(4*angle)),width*sinf(angle)+r*.46f*b*b};
       return Vertex{p+B*q,colour*(.68f+.35f*b),q};},true);
    d.ell(GRASS,p+B.y*r*1.49f+B.z*.38f*r,{r*.57f,.012f,r*.57f},rgb(0x71203f),B,9);
  }
}
void dale(Stage&d){
 d.grid(GRASS,98,153,[](float u,float v){
   V q{(u-.5f)*29,0,-16+v*24};
   float g=noise2(q.x*.87f,q.z*.78f);
   q.y=-.008f+.006f*g-.62f*s(2,9,-q.z);
   return Vertex{q,mix(rgb(0x82872e),rgb(0xb6b83f),.5f+.47f*g),q};});
 for(int i=0;i<4;i++){
   d.grid(GRASS,78,18,[&](float u,float v){
    float x=(u-.5f)*52,z=-5-i*5-v*7;
    float crest=.86f+i*1.34f+(.65f+.43f*i)*sinf(.285f*x+i*2.27f)+.44f*noise2(.273f*x,i);
    float y=-1.2f+crest*powf(sinf(pi*v),.56f);
    V c=mix(rgb(i?0x688341:0x98a243),rgb(0x50849f),.23f*i)*(.76f+.17f*sinf(.84f*x+6*v));
    return Vertex{{x,y,z},c,{x,y,z}};});
 }
 for(int i=0;i<7;i++){
   float x=1.69f*bipolar(93*i+12)+.81f,z=-3.1f-i*.41f;V p{x,.095f-.62f*s(2,9,-z),z};
   d.ell(GRASS,p,{.325f,.221f,.138f},cream,{},12,.17f);
   d.ell(FUR,p+V{.27f,.119f,0},{.095f,.113f,.117f},black,{},10);
 }
 for(int i=-13;i<=13;i++) {
   float x=i*.31f;
   for(int j=0;j<6;j++){
     float z=.56f+j*.66f+.11f*bipolar(54*i+77*j);
     float side=s(.54f,1.17f,abs(x+max(0.f,z-1.84f)*.83f))*s(3.97f,3.031f,z);
     stooks(d,{x,0,z},19,i*47+j*137,.077f+.18f*side,side>.67f&&rnd(73*i+41*j)>.62f);
   }
   if(abs(i)>=4)stooks(d,{x,0,.495f},27,i*91,.28f,true);
 }
 for(float sign:{-1.f,1.f})for(int i=0;i<5;i++){
   float x=sign*(1.72f+.68f*rnd(i*33+61*int(sign)));
   spire(d,{x,0,.62f+.32f*rnd(13*i)},i+int(sign)*34,.65f+.93f*rnd(i*17+23));
 }
}
struct Footprint{V p;M B;};
Footprint trail(float length){
 float radius=1.043f,angle=clamp((length-1.424f)/radius,0.f,1.427f);
 auto B=ry(-angle);
 return {V{radius*(cosf(angle)-1),0,min(1.424f,length)+radius*sinf(angle)}+B.z*max(0.f,length-1.424f-radius*1.427f),B};
}
struct Bearing {
 V base;M axes;
 V local(V p)const{return axes.inv(p-base);}
 float load(V p)const{
    V q=local(p);
    float patch=s(.905f,.857f,abs(q.x))*s(.391f,.306f,abs(q.z));
    return patch*s(-.115f,.004f,q.y);
 }
};
struct Terrier{
 Stage&d;V core;M B;float walk,rush,duck,travel,strain,fixed,slide,catchHip;Bearing seat;
 V pos(V p){return core+B*p;}
 void coat(V c,V r,M R,V base,int seed,int count=110,bool pie=false){
   auto pigment=[&](V a){return pie?mix(base,honey,s(.35f,.49f,.68f*a.x+.62f*a.y-.49f*a.z+.16f*noise(a*3))):base;};
   auto skin=[&](V a){return a*r*(1+.042f*noise(a*6));};
   d.globe(FUR,34,25,[&](V a,float u,float v){V q=skin(a);return Vertex{c+R*q,pigment(a),q};});
   for(int i=0;i<count;i++){
      int k=i*169+seed;float y=bipolar(k+4),a=tau*rnd(k+9);V dir{sqrtf(1-y*y)*cosf(a),y,sqrtf(1-y*y)*sinf(a)};
      V normal=norm(dir/r.x*V{r.y,r.x,r.y});
      V slope=norm(normal+V{.43f*bipolar(k+3),-.86f,-.642f});
      V q=skin(dir);
      float f=min(.054f,r.y*.37f);
      d.bar(FUR,c+R*(q-normal*f*.47f),c+R*(q+slope*f*(.29f+.89f*rnd(k+5))),f*.237f,pigment(dir)*(.84f+.24f*rnd(k+7)),4,.0009f);
   }
 }
 void head(V p,M R){
   auto at=[&](V q){return p+R*q;};
   auto ball=[&](int m,V q,V r,V hue,M T={}){d.ell(m,at(q),r,hue,R*T,20);};
   // Saddle patches wrap both sides of the skull. Leave a tapering white blaze down the bridge.
   d.globe(FUR,64,47,[&](V a,float u,float v){
     V q=a*V{.394f,.36f,.344f};q.y-=.046f*sq(a.x);q.z+=.042f*s(.12f,-.7f,a.y);
     float patch=s(.049f,.112f,abs(q.x)-.073f*s(0,-.8f,a.y)+.023f*noise(a*4))*s(-.8f,-.42f,a.y);
     return Vertex{at(q),mix(cream,honey*(1+.162f*noise(a*4)),patch),q};});
   float blink=1-.951f*(bell((d.frame-44)/1.76f)+bell((d.frame-96)/2.36f)+bell((d.frame-132)/1.46f));
   blink*=1-.47f*strain;
   for(float side:{-1.f,1.f}){
     float twitch=.139f*sinf(.39f*d.frame+side);
     auto ear=[&](float u){return bez(V{.211f*side,.202f,-.093f},V{.39f*side,.496f-.19f*duck,.019f},V{side*(.458f+.042f*twitch),.219f-.169f*duck,.068f},V{.445f*side,.018f-.081f*duck+twitch*rush,.174f},u);};
     d.loft(FUR,20,18,[&](float u){V radii{.139f*(1-.927f*pow4(u)),.051f*(1-.83f*u*u),0};return Vertex{at(ear(u)),mix(umber,honey,.65f*s(.97f,.34f,u)),radii};},R.z);
     M E=ry(side*.366f);V eye{side*.166f,.046f,.286f};
     ball(FUR,eye-Z*.015f,{.115f,.123f,.064f},umber,E);
     ball(MATTE,eye+Z*.02f,{.091f,.091f*blink,.051f},cream,E);
     ball(EYE,eye+V{.005f,.001f,.042f},{.081f,.088f*blink,.056f},rgb(0x321912),E);
     ball(EYE,eye+V{.009f,.002f,.058f},{.064f,.075f*blink,.049f},black*.54f,E);
     ball(BRIGHT,eye+V{-.014f,.027f*blink,.102f},{.017f,.019f*blink,.012f},cream*1.36f);
     d.tube(FUR,10,7,[&](float u){return at(eye+V{side*(u-.5f)*.206f,.096f+.028f*sinf(pi*u)+side*.023f*(1-u)+strain*.079f*(u-.74f),.04f-.046f*u});},rgb(0xd9853b),.022f,.012f);
   }
   float grin=(.091f*duck+.173f*(1-duck)+.04f*rush*cosf(d.frame*.42f))*(1-.79f*strain);
   ball(FUR,{0,-.176f-grin*.62f,.344f},{.175f,.086f,.19f},cream,rx(.235f));
   ball(MATTE,{0,-.133f-grin*.398f,.39f},{.16f,.078f+grin*.389f,.145f},black);
   ball(FLESH,{.011f,-.153f-grin*.76f,.534f-.138f*strain},{.092f,.036f,.103f},rgb(0xf26066),rx(.64f+.14f*cosf(walk)));
   for(float sign:{-1.f,1.f}){
     coat(at({.095f*sign,-.101f,.394f}),{.162f,.117f,.198f},R,cream,int(sign)*51,110);
     for(int i=0;i<5;i++){
       V q{sign*(.153f+.045f*rnd(7*i+4)),-.076f-.071f*rnd(i+33),.537f};
       ball(FUR,q,gray(.013f),umber);
       d.bar(FUR,at(q),at(q+V{.18f*sign,.02f-.032f*i,.071f}),.0043f,rgb(0x796653),4,.0008f);
     }
   }
   ball(EYE,{0,-.046f,.57f},{.133f,.102f,.097f},black);
   for(float side:{-1.f,1.f})ball(MATTE,{side*.068f,-.063f,.645f},{.033f,.022f,.017f},black*.22f,ry(side*.47f));
 }
 void trunk(){
   // The loin and shoulder are full, separate muscle masses. Flatten the coat
   // to the plane of the bed through the whole supported span, preserving volume
   // by spreading the displaced fibre laterally.
   auto back=[&](V a){
     float z=.95f*spow(a.z,.813f);
     float hip=bell((z+.573f)/.25f),shoulder=bell((z-.539f)/.214f);
     float gather=hip*(.074f+.073f*catchHip)+shoulder*(.049f+.066f*strain);
     V q{(.309f+gather*.451f)*spow(a.x,.908f),(.351f+gather)*spow(a.y,.662f),z};
     q=q*(1+.032f*noise(a*5.899f));
     V under=seat.local(pos(q));
     float crush=max(0.f,under.y-.003f)*s(1.015f,.951f,abs(under.x))*s(.481f,.421f,abs(under.z));
     float spread=q.x*crush*1.47f;
     q.x+=spread;
     q.y-=(crush+spread*dot(B.x,seat.axes.y))/max(.5f,dot(B.y,seat.axes.y));
     V world=pos(q);
     float shadow=seat.load(world);
     float saddle=.68f*a.x+.62f*a.y-.49f*a.z+.17f*noise(a*3);
     V colour=mix(cream,honey,s(.389f,.46f,saddle))*(1-.6f*shadow);
     return Vertex{world,colour,q};
   };
   d.globe(FUR,76,51,[&](V a,float u,float v){return back(a);});
   for(int i=0;i<674;i++){
      int k=i*173+721;float x=bipolar(k+71),b=tau*rnd(k+6);
      V a{x,sqrtf(1-x*x)*cosf(b),sqrtf(1-x*x)*sinf(b)};
      Vertex v=back(a);
      if(seat.load(v.p)>.42f)continue;
      V n=B*norm(a*V{1,1,.465f});
      V strand=norm(n-B.y*.71f-B.z*.612f+B.x*(.37f*bipolar(k+13)));
      d.bar(FUR,v.p-n*.027f,v.p+strand*(.018f+.044f*rnd(k+17)),.014f,v.col,4,.001f);
   }
 }
 void draw(float stoop){
   trunk();
   int pawID=0;
   for(float fore:{-1.f,1.f})for(float h:{-1.f,1.f}){
     // Plant opposing feet in world space for the loaded half of each stride.
     float stride=1.075f;
     float offset=(h*fore<0?.5f:0)+.055f*fore;
     float phase=travel/stride+offset,u=frac(phase);
     auto foothold=[&](float advance){
       auto [p,Bp]=trail((floorf(phase)+advance+.25f-offset)*stride);
       return p+Bp*V{h*.211f,.076f,fore*.563f};
     };
     float lift=sat(2*u-1);
     V a=pos({h*.198f,.014f,fore*.571f});
     V paw=mix(foothold(0),foothold(1),smooth(lift))+Y*(.14f*sinf(pi*lift));
     paw=mix(paw,pos({h*.22f,.074f-core.y,fore*.57f}),s(3.28f,3.63f,travel));
     auto [locus,planted]=trail(2.444f);
     V rest=locus+planted*V{.268f*h,.074f,.62f*fore};
     if(fore<0&&h>0)rest+=planted*V{.053f*catchHip,.041f*bell((d.frame-96)/2.4f),-.132f*catchHip};
     paw=mix(paw,rest,fixed);
     pawShadow[pawID++]=paw;
     V joint=knee(a,paw,.336f,.344f,B*V{(.042f+.129f*strain)*h,-.04f,-fore});
     coat(a+V{0,-.047f,0},{.153f+.032f*catchHip,.219f+.028f*catchHip,.209f},B,fore<0&&h>0?honey:cream,int(fore*h*17),54);
     d.tube(FUR,8,13,[&](float u){return mix(a,joint,u);},cream,.131f,.094f);
     d.ell(FUR,joint,gray(.091f),cream);
     d.tube(FUR,9,12,[&](float u){return mix(joint,paw,u);},cream,.089f,.071f);
     coat(paw,{.107f,.091f,.151f},B,cream,27,21);
     for(int j=-1;j<=1;j++)d.ell(FUR,paw+B*V{.061f*j,-.048f,.088f},{.049f,.051f,.078f},cream,B,12);
   }
   V neck=pos({0,.064f+.154f*stoop-.096f*strain,.908f});
   V face=pos({.033f*sinf(walk*.52f),-.048f+.405f*stoop-.189f*strain+.097f*bell((d.frame-14)/3.64f)+.064f*bell((d.frame-27)/4.09f),1.173f+.053f*duck+.118f*strain});
   d.tube(FUR,10,19,[&](float u){return mix(pos({0,0,.643f}),face,u);},cream,.301f,.241f);
   d.ring(HIDE,neck,orient(face-pos({0,0,.63f})),.255f,.049f,rust,41,11);
   d.ell(GOLD,neck+B*V{.069f,-.309f,.122f},{.074f,.079f,.026f},rgb(0xe9aa42),B,18);
   float coda=s(115,138,d.frame);
   head(face,B*ry(.094f*sinf(walk*.49f)+1.202f*coda+.412f*strain)*rz(.047f*sinf(walk)+.245f*coda)*rx(.127f*duck-.061f*coda-.107f*strain));
   d.loft(FUR,26,11,[&](float u){
      V a{u*.197f*sinf(.58f*d.frame),.468f*sq(u)*stoop+.009f-.324f*strain*u,-.798f-.689f*u};
      return Vertex{pos(a),mix(honey,cream,s(.61f,.69f,u)),gray(.086f*(1-.94f*u*u))};},B.x);
 }
};
}
void bracken(Stage&d){
 using namespace dales;
 float f=d.frame,t=f/143.f;
 float turning=s(77,117,f);
 float fixed=pulse(83,92,104,112,f);
 float strain=.912f*pulse(82,93,99,109,f)+.093f*bell((f-95)/2.11f)+.274f*bell((f-113)/3.64f);
 float heave=.019f*fixed*sinf(.912f*f);
 float path=-1.934f+1.59f*ease(0,48,f)-.129f*bell((f-32)/4)+4.01f*ease(47,127,f);
 path=min(path,1.339f)+1.105f*ease(80,93,f,.31f)+1.224f*ease(103,134,f,.26f);
 auto [base,heading]=trail(path);
 // The lighter head and forequarters bow first. A short slip to the
 // rear wakes the hind legs, which catch up and level the two bearing patches.
 float slide=pulse(89,96,99,110,f);
 float catchHip=pulse(93,100,107,117,f);
 float level=.116f*strain-.137f*slide+.015f*catchHip;
 auto B=heading*rx(level);
 base+=heading*V{.043f*catchHip,0,-.082f*catchHip};
 float x=base.x,z=base.z;
 float look=s(80,105,f);
 float pace=path*tau/1.075f,busy=.39f+.61f*pulse(31,53,115,129,f)-.369f*s(116,128,f);
 busy*=1-fixed;
 V body{x,.69f+.048f*look+busy*.028f*abs(sinf(pace))-.157f*strain+.044f*catchHip+heave+.073f*pulse(37,51,69,82,f),z};
 float low=pulse(70,94,112,143,f);
 float width=3.63f+1.108f*s(15,84,f)+.44f*turning+.445f*low+.169f*low*s(96,106,f)+.22f*turning;
 V aim=mix(V{0,.915f,.08f},body+V{-.19f,.082f,.33f},s(41,108,f));
 aim=mix(aim,V{x-.154f,.778f,z+.193f},low);
 V eye=aim+V{1.31f+.24f*look,.53f+.36f*t+.41f*turning,6.53f};
 eye=mix(eye,V{x-.209f,.119f,z+2.644f},low);
 d.view(eye,aim,width,mix(V{0,1,.369f},body+B.z*(.271f+.719f*pulse(24,53,87,103,f)),s(27,88,f)),17-8*low);
 d.keep=.608f+.272f*low;
 d.sun({-.36f,1,.53f},{-.31f,.83f,.73f},8.5f);
 d.edge={.7f,.557f,.44f};d.sky=rgb(0xb0d5ff);d.ground=rgb(0x97704a);
 d.ambient=.31f;d.aoStrength=1.12f;d.key={1.12f,.964f,.69f};d.fill=.106f;d.grain=1.98f;d.vignette=.49f;
 d.fogColour=rgb(0xd6eccf);d.zenith=rgb(0x8bbdde);d.horizon=rgb(0xfff2bc);d.fogEnd=24;d.fogAmount=.641f;d.fogStart=.8f;
 dale(d);
 float h=.266f,lip=4*h;
 // On the first nudge the wider through-stone levers against its left bed.
 float rock=.046f*bell((f-14)/3.2f)-.059f*bell((f-27)/3.6f)+.046f*bell((f-39)/3.4f)+.054f*sin(.23f*f)*busy*s(62,79,f);
 float pulse1=.768f*abs(sinf(rock));
 float carried=s(43,56,f);
 float pickup=mix(lip+pulse1,body.y+.316f,carried);
 float pushZ=mix(0.f,z,s(48,57,f))+.031f*sinf(f*.4f)*pulse(0,18,41,55,f);
 float oneCourse=.254f;
 // The slate starts crosswise. The terrier turns under it, so the long
 // axis comes to rest lengthways on shoulder and rump, then slides back 0.146.
 float seated=s(76,92,f);
 M liftB=B*rz((1-seated)*rock+.014f*catchHip)*ry(1.57f*seated);
 float aft=.160f*seated+.146f*slide-.062f*catchHip;
 V ledge=V{x,pickup,pushZ}+B*V{.021f*slide,0,-aft};
 V slabC=ledge+liftB.y*(oneCourse*.5f);
 Stone{slabC,{.926f,.127f,.383f},857,liftB}.dress(d,rgb(0x8d8277),true,true);
 auto supported=[&](float delay,int row){
    float shoot=f-73-delay;
    float fall=max(0.f,shoot);
    float q=.92f*oneCourse+.025f;
    float through=pickup+oneCourse;
    float rest=lip;
    float base=max(rest,mix(through,lip+q,s(-9,1,shoot))-.0054f*fall*fall);
    base+=.023f*bell((shoot-8.4f)/.97f);
    return base+row*.241f;
 };
 for(float hnd:{-1.f,1.f}){
    float tip=sat((f-70-hnd)/13.f);
    V wedge{hnd*(1.128f-.151f*tip),1.171f-1.112f*tip*tip,.28f+.82f*tip};
    Stone{wedge,{.198f,.111f,.215f},54+int(hnd),rx(tip*4.22f)*rz(hnd*tip*3.6f)}.dress(d,grey(59+int(hnd)));
    for(int j=0;j<8;j++){
      int key=j*81+int((hnd+1)*235);
      float left=j<4?.683f+.092f*rnd(key+5):1.327f+.029f*bipolar(key);
      float start=j<4?j*h:j==4?lip:j==5?lip+oneCourse:lip+oneCourse+(j-5)*.241f;
      float height=j<4?h:j==4?oneCourse:.244f;
      for(int i=0;i<15&&left<9.3f;i++){
        int n=key+13*i;
        float width=.489f+.73f*rnd(n+41);
        float pos=left+.5f*width;
        float r=.976f;
        if(j==4&&i==0)height*=r;
        float depression=j<5?0.f:(supported(.85f*hnd+1.13f*(pos-1.3f),j-5)-start)*.078f*s(3.6f,1.47f,pos);
        V a{pos*hnd,start+.5f*height+depression,.053f*bipolar(n+57)};
        if(pos>1.61f&&j<7){
          auto rear=V{(pos-.12f)*hnd,start+.405f*height,-.42f};
          box(d,SLATE,rear,{.546f*width,.62f*height,.104f},grey(n)*.66f);
        }
        M axis=rz(.032f*bipolar(n+69)-hnd*.27f*depression)*ry(.045f*bipolar(n+75));
        Stone{a,{.498f*width,.5f*height,.364f+.053f*bipolar(n+126)},n,axis}.dress(d,grey(n),false,(j==7||rnd(n+14)<.081f));
        left+=width;
      }
    }
 }
 // Wide headers seat first. The upper, divided course catches up a few frames later.
 for(int i=0;i<3;i++){
    float seat=supported(i*.77f,i);
    float tilt=(rock*.61f+pulse1*.48f)*s(70,58,f)+.041f*bell((f-76-i)/2.f);
    if(i==0)Stone{{0,seat+.122f,-.022f},{1.348f,.122f,.416f},913,rz(tilt)}.dress(d,rgb(0x49556b));
    else for(float side:{-1.f,1.f}){
      float split=(i==1?.188f:-.287f),end=side*(i==1?1.326f:1.36f);
      float at=.5f*(split+end);
      V c{at,seat+.122f+at*tilt,.032f*bipolar(int(side)*i+3)};
      Stone{c,{.498f*abs(end-split),.122f,.395f},552*i+int(side),rz(tilt)}.dress(d,grey(51*i+int(side)),false,i==2);
    }
 }
 for(int i=0;i<31;i++){
   int k=i*43;
   float sign=bipolar(k+4)>0?1:-1;
   V start{sign*(.953f+.374f*rnd(k+3)),1.05f+.44f*rnd(k+7),.285f};
   float u=sat((f-67-12*rnd(k+37))/15.f);if(u==0)continue;
   V p=start+V{sign*u*(.04f+.38f*rnd(k+28)),.029f*u-(start.y-.042f)*u*u,.18f*u+.568f*u*rnd(k+6)};
   d.ell(SLATE,p,{.048f,.032f,.041f},grey(k),rx(u*4.1f)*ry(k*3.4f),7,.34f);
 }
 Terrier dog{d,body,B,pace,busy,1-look,path,strain,fixed,slide,catchHip,{ledge,liftB}};dog.draw(look);
}
