// A pierced oak panel comes alive. Grain coordinates are carried by the working pieces.
#pragma once
#include "forms.hpp"
namespace Orchard{
enum {oak,leafstain,bark,fruit,ebony,lime,cut,eye,glow,brass,peg,reed};
const Ink wood(0xb46a31,oak),edge(0x6d371c,bark),honey(0xe0a25a,oak),dark(0x482515,bark),limewood(0xf0bf79,lime),sage(0x577545,leafstain),deep(0x30523b,leafstain),
 red(0xbe2e21,fruit),madder(0x963027,fruit),rose(0xd95431,fruit),gouge(0x763821,cut),charcoalInk(0x361d16,ebony),beak(0xd4802c,oak),
 ebonywood(0x1c1313,eye),ivory(0xffdf99,brass),seed(0xf0ac45,oak),sunlit(0xffefbc,glow);
struct Panel:Atelier{
 float aperture=.0082f;
 float t,pull,flight,arrive,feed,release,turn,agape,blink;
 Basis adult,head,chick,baby;
 V sprig,berry,fruitPoint,offering;
 vector<Basis> coords{{}};
 void bind(size_t from,Basis f){
   int id=int(coords.size());coords.push_back(f);
   for(size_t i=from;i<tris.size();i++)if(tris[i].ink.mat<64)tris[i].ink.mat+=64*id;
 }
 void strawberry(V p,float r,float lean,bool crown=true){
    size_t start=tris.size();Basis b=base(p).roll(lean);
    loft(b,{{-1.12f*r,.16f*r,.14f*r},{-.938f*r,.42f*r,.442f*r},{-.58f*r,.714f*r,.674f*r},{.058f*r,.986f*r,.871f*r},{.441f*r,.956f*r,.844f*r},{.722f*r,.788f*r,.693f*r},{.845f*r,.527f*r,.437f*r},{.824f*r,.148f*r,.169f*r}},red,23);
    for(int row=0;row<4;row++){
      float theta=.574f*row;
      float y=-.686f+.373f*row;
      float rad[]={.661f,.833f,.977f,.956f};
      int n=7+row;
      for(int k=0;k<n;k++){
       float a=k*tau/n+theta;
       V q=b.at(V(rad[row]*cs(a),y,.882f*rad[row]*sn(a))*r);
       oval(q,b.x*(r*.064f),b.y*(r*.107f),b.z*(r*.064f),seed,6,4);
      }
    }
    if(crown)for(int k=0;k<5;k++){
      float a=tau*k/5;V dir=b.dir(xz(a));V d=b.p+b.y*r*.844f;
      oval(d+dir*.364f*r,dir*r*.467f-b.y*.107f*r,b.y*r*.098f,cross(dir,b.y)*r*.191f,sage,10,6);
    }
    bind(start,b);
 }
 // Each blade has a peaked midrib, undulating lobes, cut veins and a rounded underside.
 void leaf(V root,V tip,float w,Ink paint,int lobes=5,float sweep=.18f,V normal=Z){
   Basis b=along(root,tip,normal);float h=len(root-tip);
   auto at=[&](float u,float v){
     float f=powf(max(.0001f,sn(pi*u)),.696f);
     float r=w*f*(1.f+.143f*sn(lobes*tau*u-.71f));
     return b.at(v*r+sweep*h*sn(pi*u),h*u,w*.316f*(1-v*v)*f+w*.227f*sn(pi*u*1.627f)+.012f*sn(lobes*tau*u)*fabsf(v));
   };
   mesh(18,10,[&](float u,float v){
     float a=tau*v;return at(u,cs(a))+b.z*(.032f*w+.213f*w*sn(pi*u))*sn(a);
   },paint,true,false,true);
   auto top=[&](float u,float v){return at(u,v)+b.z*(w*(.028f+.213f*sn(pi*u))*sqrtf(pos(1-v*v)));};
   trail([&](float u){return top(u,0);},[&](float u){return w*(.061f-.031f*u);},honey,17,6);
   for(int k=0;k<3;k++)for(int s:{-1,1}){
     float a=.149f+.192f*k;
     trail([&](float t){return top(a+t*.157f,t*.825f*s);},[&](float t){return w*(.033f-.019f*t);},edge,6,5);
   }
 }
 void flower(V p,float r){
   for(int j=0;j<7;j++){
     V u=xy(j*tau/7),v=cross(Z,u);
     oval(p+u*.537f*r,u*.547f*r,v*.298f*r,Z*.147f*r,limewood,11,7);
     rod(p+Z*.145f*r,p+u*.583f*r+Z*.156f*r,.018f*r,gouge,6);
   }
   disc(p+Z*.172f*r,Z,.312f*r,.212f*r,rose,17);
   for(int i=0;i<7;i++)ball(p+Z*.297f*r+xy(i*tau/7)*r*.189f,r*.068f,seed,7,5);
 }
 void feather(Basis b,float l,float w,Ink colour,int ribs){
   // Sloping relief lobes sit above their darker outline. The quill cuts through the reflected light.
   auto pt=[&](float u,float v){
     float r=w*powf(pos(sn(pi*u)),.714f);
     return b.at(l*u,r*cs(tau*v),r*.339f*sn(tau*v)+.027f*sn(pi*u));
   };
   mesh(13,9,pt,colour,true,false,true);
   trail([&](float u){return pt(.091f+u*.83f,.25f);},[&](float u){return w*(.052f-.029f*u);},edge,9,5);
   for(int i=0;i<ribs;i++)for(int s:{-1,1}){
     float u=.16f+i*.61f/ribs;
     trail([&](float t){return pt(u+.168f*t,.25f+.181f*t*s);},[&](float){return .00155f;},gouge,4,4);
   }
 }
 void wing(Basis body,int s,float flap,float beat,bool main){
   size_t id=tris.size();
   Basis b=body.shift({.052f,.047f,.129f*s}).yaw(pi).roll(.304f+1.138f*beat-.104f*flap).yaw(.458f*s*flight*float(main)).pitch(-s*(.396f*flap+beat*.298f));
   b.z*=float(-s);
   for(int j=0;j<7;j++){
     float a=(j-3)*(.089f+.057f*flap);
     float l=.386f-.019f*j+.107f*flap;
     Basis g=b.roll(a).shift({0,0,j*.004f});
     feather(g,l,.045f+.006f*flap,j%2?sage:deep,main?3:0);
   }
   for(int j=0;j<5;j++){
     Basis g=b.roll((j-2)*.222f).shift({-.017f,0,.039f+j*.004f});
     feather(g,.246f-j*.014f,.047f,j%2?honey:wood,main?2:0);
   }
   for(int j=0;j<3;j++)feather(b.roll((j-1)*.32f).shift({-.027f,0,.071f+j*.004f}),.164f-.017f*j,.049f,j%2?red:madder,0);
   bind(id,b);
 }
 void face(Basis f,float open,float shut,bool young){
   size_t id=tris.size();
   float k=young?.883f:1.f;
   globe(f,O,V(.126f,.119f,.118f)*k,young?wood:honey,26,16);
   globe(f,{-.026f*k,.044f*k,0},V(.113f,.09f,.119f)*k,young?honey:wood,23,13);
   for(int s:{-1,1}){
     Basis a=f.shift(V(.04f,.027f,.109f*s)*k);
     globe(a,{- .038f*k,.009f*k,0},V(.076f,.029f,.011f)*k,dark,17,8);
     disc(a.p,a.z,.042f*k,.017f,edge,23);
     disc(a.at(0,0,s*.011f*k),a.z,.034f*k,.009f,limewood,22);
     float blink=1-.934f*shut;
     if(shut>.03f)globe(a,{0,0,s*.018f*k},V(.035f,.035f*shut,.006f)*k,wood,16,8);
     globe(a,{0,0,s*.019f*k},V(.028f,.029f*blink,.016f)*k,ebonywood,17,11);
     if(shut<.679f)globe(a,{.009f*k,.011f*k,.034f*k*s},V(.006f,.006f,.003f)*k,sunlit,10,6);
     if(!young)for(int i=0;i<3;i++)bow(f.at(-.091f,-.012f-i*.014f,.082f*s),f.at(-.069f,-.008f-i*.017f,.111f*s),f.at(-.047f,-.014f-i*.018f,.117f*s),f.at(-.022f,-.011f-i*.019f,.114f*s),.003f,.001f,edge,7,4);
   }
   for(int i:{-1,1}){
      Basis a=f.shift({.096f*k,-.023f*k,0}).roll(i*(.079f+.368f*open));
      Basis bill={a.p,a.y,a.x,a.z};
      loft(bill,{{0,.023f*k,.059f*k},{.047f*k,.022f*k,.043f*k},{.102f*k,.012f*k,.017f*k},{.132f*k,.004f*k,.004f*k}},i>0?beak:gouge,11);
      if(i==1)for(int s:{-1,1})ball(a.at(.024f,.009f,.049f*s),.0061f,charcoal(),8,5);
   }
   bind(id,f);
 }
 Ink charcoal()const{return Ink(0x241810,ebony);}
 void bird(Basis b,Basis f,bool main){
   size_t start=tris.size();
   globe(b,O,{.256f,.156f,.147f},wood,27,17);
   globe(b,{.082f,-.014f,0},{.177f,.146f,.145f},limewood,22,14);
   V neck=f.at(-.047f,-.051f);
   tube(b.at(.103f,.023f),neck,.14f,.091f,honey,22);
   for(int s:{-1,1})for(int j=0;j<4;j++){
    float x=.121f+.027f*j;
    for(int i=0;i<3;i++){
      float y=-.063f+i*.049f;
      float z=.147f*sqrtf(pos(1-sq((x-.082f)/.177f)-sq((y+.014f)/.146f)));
      globe(b.roll(-.07f),{x,y,z*s},{.0091f,.016f,.006f},edge,8,5);
    }
   }
   for(int j=-2;j<=2;j++){
     Basis k=b.shift({-.174f,-.047f,.028f*j}).roll(pi+.117f+.084f*j).yaw(.087f*j);
     feather(k,.278f-.023f*abs(j),.041f,j%2?dark:madder,main?2:0);
   }
   for(int s:{-1,1}){
     V a=b.at(-.033f*s,-.136f,.062f*s),d=b.at(.018f-.071f*s,-.241f+.084f*(main?flight:0.f),.035f*s);
     rod(a,d,.014f,dark,9);
     for(int j=-1;j<2;j++)bow(d,d+b.x*.027f+Z*.021f*j,d+b.x*.061f+Z*.038f*j,d+b.x*.063f+Z*.028f*j-b.y*.025f,.009f,.004f,beak,7,5);
   }
   bind(start,b);
   face(f,main?agape:.02f,main?blink:0.f,false);
   float beat=main?sn(.522f*t)*flight:0;
   for(int s:{-1,1})wing(b,s,main?flight*(.622f+.501f*beat):0.f,beat,main);
 }
 void vines(int index){
   float x=index*1.48f,sgn=index==0?1.f:-1.f;
   auto p=[&](float a,float b,float c=0.f){return V(x+a*sgn,b,c);};
   auto lower=[&](float u){return bez(p(-.668f,-.424f),p(-.482f,-.055f),p(.13f,-.249f),p(.651f,-.532f),u);};
   if(!control){
    trail(lower,[](float u){return .041f-.009f*sn(pi*u);},wood,31,12);
    for(int s:{-1,1}){
      V root=p(s*.717f,-.691f),top=p(s*.055f,.716f);
      auto arch=[&](float u){return bez(root,p(s*.387f,.12f),p(s*.861f,.59f),top,u);};
      trail(arch,[](float u){return .064f-.032f*u;},wood,38,13);
      trail([&](float u){return arch(u)+Z*(.061f-.032f*u);},[](float){return .008f;},honey,27,6);
      auto tendril=[&](float u){return p(s*.583f,.448f,.063f)+(X*(s*sgn)*cs(4.341f+5.411f*u)+Y*sn(4.341f+5.411f*u))*(.218f-.161f*u);};
      trail(tendril,[](float u){return .032f-.017f*u;},sage,24,8);
      flower(tendril(1)+Z*.032f,.082f);
      for(int j=0;j<5;j++){
        float u=.081f+.141f*j;
        V r=arch(u)+Z*.047f,d=r+V((j%2?-.206f:.156f)*sgn*s,.251f-.023f*j,.033f);
        leaf(r,d,.072f,j%2?sage:deep,5,.132f*s);
      }
      leaf(p(.063f*s,.701f,.02f),p(.362f*s,.501f,.061f),.078f,sage,5,-.106f*s);
      bow(p(s*.531f,-.044f),p(s*.583f,-.073f,.034f),p(s*.577f,-.167f,.081f),p(s*.593f,-.219f,.082f),.017f,.009f,sage,11,6);
      strawberry(p(s*.602f,-.262f,.076f),.069f,-s*.35f);
    }
    flower(p(.018f,.599f,.074f),.143f);
    for(int k=0;k<5;k++){
      V r=lower(.16f+.157f*k)+Z*.027f;
      leaf(r,r+V(k%2?.171f:-.179f,-.271f,.067f),.081f,k%2?sage:deep);
    }
    bow(p(-.76f,-.661f),p(-.351f,-.837f,.019f),p(.021f,-.157f,.045f),p(.731f,-.647f,.072f),.047f,.033f,dark,28,9);
    flower(p(.176f,-.588f,.076f),.112f);
    if(index!=0){
      Basis a={p(-.127f,.023f,.014f),-X,Y,-Z};
      bird(a,a.shift({.152f,.148f,0}),false);
    }
   }else{
     for(int s:{-1,1})box(p(.685f*s,0),{.061f,1.531f,.082f},wood);
     rod(p(-.698f,-.213f),p(.701f,-.213f),.036f,wood,14);
   }
   V tip=index==0?sprig:p(.331f,.246f,.067f);
   bow(p(.68f,.473f,.003f),p(.281f,.559f,.033f),tip+Y*.12f,tip,.026f,.013f,sage,18,8);
   if(index!=0)strawberry(tip-Y*.069f,.081f,.02f);
 }

 void frame(){
   {
   for(int s:{-1,1}){
     rounded(base({0,s*.779f,0}),{4.681f,.148f,.181f},.02f,wood);
     for(int k=0;k<2;k++)rod({-2.32f,s*(.732f+.077f*k),.087f},{2.32f,s*(.732f+.077f*k),.087f},.009f,k?honey:dark,9);
   }
   for(int i=-2;i<2;i++){
     float x=1.48f*i+.74f;
     size_t start=tris.size();
     rounded(base({x,-.176f,0}),{.127f,2.134f,.201f},.017f,edge);
     rounded(base({x,.855f,0}),{.176f,.052f,.231f},.014f,wood);
     for(int s:{-1,1}){
       V q={x,.779f*s,.108f};
       disc(q,Z,.035f,.018f,dark,9);
       tube(q,q+Z*.016f,.029f,.023f,Ink(0xd2934d,peg),9,true,false);
     }
     bind(start,base({x,0,0}).roll(pi*.5f));
   }
   for(int i=-1;i<=1;i++)if(t<90||!i)vines(i);
   }
   // A second carved bough recedes into the room and supports the basket.
   wire({{2.45f,-.75f,-1.57f},{.956f,-.632f,-1.263f},{.458f,-.467f,-1.489f},{.014f,-.349f,-1.208f},{-.636f,-.482f,-1.445f}},.054f,edge,35,13);
   for(int j=0;j<6;j++)leaf({-.382f,-.412f,-1.322f},{-.616f+.139f*j,-.546f-.193f*sn(j*.51f),-1.202f},.054f,deep,4,.064f);
   // Diamond leaded lights in the far wall.
   box({0,-1.148f,-2.067f},{14,.12f,9},edge);
   box({0,-.784f,-4.659f},{15,1.254f,.104f},deep);
   for(int k=-6;k<9;k++){
     float x=.976f*k-.21f;
     box({x,.651f,-4.595f},{.111f,3.92f,.273f},dark);
     box({x,-.152f,-4.581f},{.984f,.094f,.214f},edge);
     for(int s:{-1,1})for(int j=0;j<6;j++){
       V a={x,-1.242f+j*.689f,-4.639f},b=a+V(.976f,1.378f*s,0);
       rod(a,b,.0145f,Ink(0x5b4125,reed),6);
     }
   }
 }
 void basket(V q){
   for(int j=0;j<24;j++){
     float a=j*tau/24;
     V dir=xz(a);
     bow(q+dir*.131f-Y*.233f,q+dir*.224f-Y*.173f,q+dir*.252f-Y*.131f,q+dir*.288f+Y*.018f,.013f,.009f,dark,8,6);
   }
   for(int j=0;j<11;j++){
     float v=j/10.f,r=.142f+.141f*sqrtf(v);
     trail([&](float t){float a=t*tau;return q+xz(a)*(r+.009f*cs(12*a+pi*j))+Y*(.206f*(v-1.f)+.004f*cs(3*a+j));},[](float){return .0125f;},j%3==0?wood:honey,96,6);
   }
   for(int s:{-1,1})trail([&](float t){float a=t*tau;return q+xz(a)*(.277f+.009f*cs(a*26)*s)+Y*(.014f+.011f*sn(26*a)*s);},[](float){return .011f;},edge,150,6);
   for(int j=0;j<11;j++){
      float a=3.812f+.309f*j;
      V r=q+xz(a)*.222f;
      leaf(r,r+xz(a)*.204f+Y*(.061f+.087f*sn(7*a)),.069f,j%2?sage:deep,4,.128f);
   }
 }
 void nestling(V rim,float gape){
   basket(rim);
   size_t id=tris.size();
   globe(chick,O,{.166f,.147f,.14f},honey);
   V es=chick.at(.024f,.032f),et=baby.at(-.024f,-.05f);
   Basis stem=along(es,et);
   float h=len(es-et);
   loft(stem,{{-.047f,.113f,.113f},{.017f,.119f,.112f},{.67f*h,.088f,.088f},{h,.045f,.044f}},honey,24);
   for(int s:{-1,1}){
     for(int j=0;j<5;j++){
       Basis g=chick.shift({.035f,.054f,.117f*s}).yaw(pi).roll(.303f+.179f*j-.318f*gape);
       g.z*=float(s);
       feather(g,.161f-.018f*j,.031f,j%2?sage:deep,1);
     }
   }
   bind(id,chick);
   face(baby,gape,pulse(t,122,124,127,131),true);
   id=tris.size();
   for(int i=-1;i<=1;i++)bow(baby.at(-.027f,.077f,.027f*i),baby.at(-.032f,.143f,.032f*i),baby.at(-.055f,.163f,.028f*i),baby.at(-.086f,.148f-.021f*i,.027f*i),.014f,.001f,i?edge:madder,9,6);
   bind(id,baby);
 }
 void play(){
   V q={.856f,-.273f,-1.208f},still={.326f,.192f,.013f};
   pull=pulse(t,15,21,24,36);
   float brace=pulse(t,29,39,42,49),lick=pulse(t,14,19,23,27);
   release=ease(38,42,t);
   flight=pulse(t,41,55,76,92);
   turn=pulse(t,39,55,66,89);
   arrive=ease(42,93,t);
   feed=pulse(t,94,111,117,131);
   float stretch=pulse(t,84,105,118,130),bob=pulse(t,119,124,126,133);
   chick=base(q+V(.012f,.017f+.034f*stretch-.027f*bob,0)).yaw(pi).roll(.098f+.119f*stretch);
   baby=base(q+V(-.103f-.055f*stretch+.047f*bob,.139f+.074f*stretch-.051f*bob+.017f*sn(t*.274f)*(1.f-stretch),.002f)).yaw(pi).roll(.183f+.174f*stretch-.474f*bob);
   float gape=cue(t,{{72,0},{84,.865f},{88,.03f},{95,.652f},{98,.063f},{106,1},{117,.949f},{124,0},{133,.188f},{137,0}});
   nestling(q,gape);
   offering=baby.at(.222f,-.02f);
   V start={-.143f+.033f*pull-.052f*brace,.039f-.027f*brace,.021f};
   V end={.012f+.056f*feed,-.078f-.013f*feed,-1.215f};
   float beat=sn(.522f*t);
   V path=bez(start,{-.127f,.359f,-.315f},{.041f,.166f,-.868f},end,arrive);
   path.y+=flight*.027f*beat-.026f*gauss((t-89)/4);
   adult=base(path).yaw(.926f*turn).roll(.196f*turn-.048f*pull-.11f*feed-.086f*brace+.113f*gauss((t-94)/3));
   agape=.917f*lick+.446f*pulse(t,24,27,113,120)+.194f*pulse(t,114,116,119,122);
   blink=max(pulse(t,6,8,9,11),max(pulse(t,36,38,40,43),pulse(t,129,131,133,136)));
   float angle=cue(t,{{0,.217f},{7,-.028f},{15,.133f},{21,.063f},{36,.238f},{49,.045f},{81,-.094f},{91,.059f},{112,-.38f},{117,-.38f},{132,.192f},{143,.107f}});
   head=adult.shift({.144f+.04f*pull,.152f+.03f*brace-.016f*pull,0}).roll(angle);
   V stop=head.at(.253f,-.023f,0);
   V shared=mix(offering,V(.514f,.001f,-1.206f),ease(114,119,t));
   head.p+=(shared-stop)*feed;
   fruitPoint=head.at(.253f,-.023f,0);
   berry=mix(still,fruitPoint,ease(21,26,t));
   berry=mix(berry,baby.at(.074f,-.021f),ease(115,126,t));
   float flick=pos(t-40.f);
   sprig=mix(berry+Y*.056f,still+Y*.056f+V(.131f,.061f,0)*(sn(.512f*flick)*expf(-.108f*flick)),release);
   bird(adult,head,true);
   strawberry(berry,.069f*(1.f-.825f*ease(116,126,t)),.043f+.321f*brace+.196f*flight*beat-.3f*feed);
 }
 Panel(float time):t(time){
    tris.reserve(290000);
    play();
    frame();
    float dolly=ease(0,24,t),pullback=ease(34,57,t),through=ease(59,103,t),last=ease(103,143,t);
    V eye=mix(V(.663f,.118f,3.301f),V(.201f,.059f,1.149f),dolly);
    eye=mix(eye,V(-.489f,.117f,3.356f),pullback);
    eye=mix(eye,V(.064f,.107f,-.143f),through);
    eye+=V(.242f,-.089f,.092f)*last;
    V focus=mix(V(.056f,.033f,0),V(.078f,.068f,.022f),dolly);
    focus=mix(focus,V(.006f,.087f,-.227f),pullback);
    focus=mix(focus,V(.424f,-.075f,-1.218f),ease(59,94,t));
    focus+=V(.014f,.027f,0)*last;
    cam.look(eye,focus,56.5f+9.6f*through-2.1f*last);
    sun={unit(V(-1.324f,.967f,.829f)),{.128f,0,-.409f},3.881f,1748,.0023f};
    aoSize=.073f;
 }
 V sky(V ray)const{
   float sky=sn(ray.x*9.39f)+sn(ray.y*36.76f+ray.x*12.75f)*.33f;
   return mix(V(.355f,.485f,.283f),V(1.415f,1.218f,.881f),sat(.45f+1.67f*ray.y+sky*.276f));
 }
 V surface(const Pixel&a,const Raster&)const{
   int m=a.ink.mat%64;
   V c=a.ink.color;
   if(m==glow)return c*1.41f;
   V p=coords[a.ink.mat/64].inv(a.p);
   V n=a.n;
   V half=unit(sun.dir-a.ray);
   float shine=pos(dot(half,n));
   float back=pow4(1.f-a.nv);
   if(m==eye)return c+V(.263f,.173f,.067f)*pow8(pos(n.y));
   float x=p.x+.146f*p.y,y=p.y+sn(9.f*x+3.f*p.z)*.0047f,z=p.z+.011f*sn(5.612f*p.x-7.87f*p.y);
   float growth=radius(y+.139f,z-.137f);
   float grain=growth*319.f+5.8f*noise(x*3.44f,growth*8.3f)+1.3f*noise(x*9.5f,growth*30.4f);
   float small=noise(x*71.f,growth*817.f);
   float recess=sq(.5f+.5f*sn(grain));
   float gouged=pow8(.5f+.5f*sn(x*329.f+8.3f*noise(x*8.6f,y*14.f)));
   float knot=.026f*sn(grain*.314f)+.037f*noise(x*9.f,growth*71.f);
   float pores=pow4(sat(.48f-.69f*small));
   c*=.999f+knot-.132f*recess-.134f*pores+.042f*small;
   if(m==fruit||m==leafstain)c=mix(c,wood.color,.104f*gouged+.177f*recess*pores);
   V light=V(.619f,.627f,.614f)+V(.181f,.212f,.193f)*n.y+V(.871f,.83f,.673f)*a.l*pos(a.nd);
   float glint=.081f*pow8(shine)+.207f*pow64(shine);
   float glowback=.433f*pos(dot(n,unit(V(.441f,.812f,-.646f))))*(.376f+back);
   V col=c*light+V(1,.842f,.625f)*(a.l*(glint+.065f*gouged*pow4(shine))+glowback);
   col=col*(1.f-.54f*a.ao);
   float far=ease(1.621f,3.701f,-a.p.z);
   return mix(col,V(.688f,.673f,.406f),far*.522f);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.461f,.809f,.011f);
   grain(f,.014f,.327f,.012f);return f;
 }
};
}
