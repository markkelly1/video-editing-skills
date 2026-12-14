#pragma once
#include "atelier.hpp"
namespace orange{
const V parchment=rgb(0xf7e4ba),ink=rgb(0x2d192c),lapis=rgb(0x284299),indigo=rgb(0x18285a),turq=rgb(0x31b5ab),sea=rgb(0x217981),aqua=rgb(0x84dbce),gold=rgb(0xd99c3f),shimmer=rgb(0xffdb74),green=rgb(0x205343),clay=rgb(0xcf875d),rose=rgb(0xde8190),plum=rgb(0x983a58),rosewood=rgb(0x843c34),cream=rgb(0xffeed3),salmon=rgb(0xf8b487),berry=rgb(0xba3540),fig=rgb(0x4a2558),jade=rgb(0x3f8955);
constexpr float H=2.065f;
struct Page{
 Stage&s;
 float width,cx,cy,turn;
 vector<int>rooms;
 void stamp(int k){rooms.resize(s.verts.size(),k);}
 void install(){
  if(s.control)return;
  // Oblique plans hinge at the shared front edge. Keep camera depth in the z buffer.
  s.warp=[&,i=0](V p,V r)mutable{
    int zone=rooms[i++],level=abs(zone);
    float side=zone>0?1:zone<0?-1:0;
    float dx=level==1?.355f:level==2?-.311f:level==3?.399f:0;
    float dy=level==1?.297f:level==2?.412f:level==3?.336f:.231f;
    float f=s.W/width,z=p.z-1.15f;
    return V(s.W*.5f+(p.x-cx+z*(dx*side-turn))*f,
             s.H*.5f-(p.y-cy-z*dy)*f,r.z);
  };
 }
};
void rule(Stage&s,V a,V b,float r=.011f,V c=ink,Material m=LINE){s.stick(a,b,r,c,m,6);}
void band(Stage&s,V o,float w,float h,V c,Material m=MATTE,float d=.106f){
 block(s,o,{w,h,d},c,m);
 for(float e:{-1.f,1.f})rule(s,o+V(-w*.5f,e*h*.5f,d*.51f),o+V(w*.5f,e*h*.5f,d*.51f),.01f);
}
void pot(Stage&s,V p,float scaleFactor,V c,bool tall=false){
 Local k(s,scale(p,scaleFactor));
 loft(s,{{0,.13,.13},{.021,.153,.153},{.077,.171,.171},{.154,.221,.221},{.226,.207,.207},{.298,.112,.112},{.34,.073,.073},{tall?.53f:.377f,.084,.084}},c,CREAM,18);
 torus(s,{0,tall?.53f:.377f,0},.088f,.088f,.016f,gold,GOLD,16);
 torus(s,{0,.217f,0},.214f,.214f,.012f,cream,LINE,18);
 torus(s,{0,.134f,0},.211f,.211f,.009f,gold,GOLD,18);
 if(tall)trace(s,{.057f,.451f,0},{.271f,.531f,.011f},{.337f,.392f,.021f},{.177f,.235f,0},.015f,.019f,c,MATTE,12);
}
void tree(Stage&s,V p,float h,int key){
 Dice q{key};float w=h*.137f;
 spindle(s,p,p+Y*(.42f*h),.078f,.043f,rosewood,WOOD,8);
 s.grid(23,26,LEAF,[&](float u,float v){
  float a=tau*u,r=w*powf(pos(sn(pi*powf(v,.727f))),.61f)*(1+.093f*sn(17*a+27*v)+.094f*n2(12*u,19*v));
  return Point(p+V(r*sn(a)+.071f*sn(7*v),(.157f+v*.843f)*h,r*cs(a)),green,6*u,5*v);
 },true);
 for(int i=0;i<76;i++){
   float v=q(.041f,.948f),a=q(-1.24f,1.31f),r=w*powf(pos(sn(pi*powf(v,.727f))),.61f);
   V c=p+V(r*sn(a)+.071f*sn(7*v),(.157f+v*.843f)*h,r*cs(a)+.027f);
   trace(s,c,c+V(.031,.033,.017),c+V(.027,.049,.018),c+V(.022,.074,.011),.012f,.0001f,i%5?rgb(0x739456):gold,LINE,4,0,4);
 }
}
void flowers(Stage&s,V p,float k,int seed){
 Dice q{seed};Local plant(s,scale(p,k));
 pot(s,{},1,turq);
 for(int i=0;i<11;i++){
   V b={q(-.265f,.265f),q(.492f,.916f),q(-.171f,.169f)};
   V a={0,.31f,0};
   trace(s,a,a+Y*.214f,b-Y*.093f,b,.008f,.005f,green,LINE,7);
   V m=mix(a,b,.73f);
   s.egg(m,{.021f,.092f,.019f},jade,LEAF,6,4,pose({},0,0,q(-1.21f,1.24f)));
   for(int j=0;j<5;j++)s.egg(b+roll(X*.029f,j*tau/5),{.022f,.023f,.016f},i%2?cream:berry,PETAL,5,4);
   s.egg(b+Z*.022f,{.017f,.016f,.014f},gold,GOLD,5,4);
 }
}
void portal(Stage&s,V o,float w,float h,V c,V ground,Material mat,bool lattice){
 // A recessed pointed vault. The two lips meet high above the springing.
 Local frame(s,pose(o));
 float depth=.196f;
 auto p=[&](float a,float expand){
   return V(a*(w*.416f+expand),h*(.58f+.347f*sqrt(pos(1-abs(a)))*(1-.167f*abs(a)))+expand,0);
 };
 block(s,{0,.497f*h,-depth},{w,h,.052f},ground,lattice?WAX:MATTE);
 float cap=p(0,0).y;
 for(float d:{-1.f,1.f}){
   block(s,{d*w*.458f,h*.5f,-.084f},{.084f*w,h,.174f},c,mat);
   s.grid(27,6,mat,[&](float u,float v){
      V a=p(u*d,0);a.y=mix(a.y,h,v);
      return Point(a,c,a.x+w*.5f,a.y);
   });
   s.grid(27,2,ARCH,[&](float u,float v){V a=p(u*d,0)-Z*(depth*v);return Point(a,c*.71f,a.x,a.y);});
   for(float e:{0.f,.059f}){
     V a=p(d,e)+Z*.008f;
     rule(s,{a.x,0,a.z},a,.016f,e?ink:gold,e?LINE:GOLD);
     s.tube(36,7,e?LINE:GOLD,e?ink:gold,[&](float u){return p((1-u*u)*d,e)+Z*.007f;},e?.011f:.024f);
   }
   for(int i=0;i<3;i++){
     float y=(.117f+.206f*i)*h;
     block(s,{d*w*.419f,y,0},{.102f,.049f,.071f},gold,GOLD);
   }
 }
}
void roundOven(Stage&s,V p,float size){
 Local place(s,scale(p,size));
 loft(s,{{0,.64,.47},{.062,.668,.531},{.521,.675,.546},{.764,.627,.489},{.995,.486,.352},{1.159,.28,.226},{1.213,.16,.152},{1.58,.135,.126}},clay,BRICK,36);
 for(float h:{.12f,.22f,.618f})torus(s,Y*h,.675f,.546f,.035f,gold,GOLD);
 torus(s,Y*1.211f,.164f,.163f,.043f,ink,MATTE);
 s.egg({0,.486f,.515f},{.386f,.386f,.121f},ink,MATTE,28,13);
 for(int i=0;i<13;i++){
   float a=(i+.5f)/13*pi;
   Local stone(s,pose({.397f*cs(a),.489f+.397f*sn(a),.58f},0,0,a));
   block(s,{},V(.16f,.083f,.094f),i%3?parchment:gold,MATTE);
 }
 band(s,{0,.322f,.618f},1.014f,.12f,rosewood);
 for(int i=0;i<8;i++){
   float x=-.257f+i*.074f,h=.226f+.18f*noise(i,63)+.069f*sn(47*s.t+2*i);
   V a={x,.357f,.646f},d=a+V(.09f*sn(31*s.t+i),h,0);
   trace(s,a,a+Y*.14f,d-Y*.091f,d,.059f,.001f,i%2?gold:berry,FLAME,9);
 }
}
void loaves(Stage&s,V p,float k){
 Local place(s,scale(p,k));
 spindle(s,{0,.01f,0},{0,.177f,0},.298f,.392f,clay,WOOD,23);
 for(int i=0;i<4;i++)torus(s,Y*(.042f*i+.031f),.312f+i*.024f,.312f+i*.024f,.009f,rosewood,LINE,21);
 for(int i=0;i<5;i++){
  Local fold(s,pose({(i-2)*.106f,.215f+noise(i,22)*.1f,randpm(i,34)*.102f},.26f,.039f,-.26f*float(i-2)));
  s.egg({},{.098f,.297f,.065f},i%2?parchment:shimmer,CREAM,13,8);
  for(float d:{-.084f,0.f,.084f})rule(s,{-.058f,d-.027f,.059f},{.031f,d+.018f,.064f},.008f,clay);
 }
}
void cat(Stage&s,V p){
 float t=s.t,chase=g(t,.47f,.11f),flick=.247f*sn(14*t)+.326f*chase;
 Local base(s,pose(p,0,0,0));
 V fur=rgb(0x554769);
 s.egg({.149f,.166f,0},{.311f,.168f,.156f},fur,HAIR,22,11);
 trace(s,{.422f,.147f,-.069f},{.761f,.174f,0},{.71f,.487f,.01f},{.595f+flick*.197f,.511f+flick*.171f,.03f},.061f,.026f,fur,HAIR,18);
 for(float d:{-1.f,1.f}){
   V fore={-.044f,.224f,d*.067f},foot={-.162f,.054f,d*.084f};
   spindle(s,fore,foot,.086f,.051f,fur,HAIR,13);
   s.egg(foot-X*.039f,{.091f,.05f,.052f},cream,HAIR,12,7);
 }
 Local neck(s,pose({-.083f,.376f+.043f*chase,0},-.617f+.31f*chase,-.573f+.48f*chase,.143f*sn(6*t)));
 s.egg({},{.182f,.157f,.146f},fur,HAIR,17,11);
 s.egg({0,-.048f,.094f},{.099f,.067f,.059f},cream,HAIR,15,8);
 s.egg({0,-.02f,.157f},{.024f,.014f,.014f},ink,LINE,8,6);
 for(float d:{-1.f,1.f}){
   spindle(s,{d*.091f,.081f,.014f},{d*.175f,.228f,-.001f},.071f,.004f,fur,HAIR,11);
   s.egg({.064f*d,.02f,.133f},{.039f,.028f,.014f},shimmer,IRIS,12,6);
   s.egg({.059f*d,.023f,.145f},{.01f,.026f,.009f},ink,IRIS,8,6);
   for(int i=-1;i<=1;i++)rule(s,{.04f*d,-.052f,.144f},{d*.176f,-.044f+.039f*i,.157f},.0035f,cream);
 }
}
void breadboard(Stage&s){
 for(float d:{-1.f,1.f}){
    block(s,{3.684f+d*.943f,.654f,-.178f},{.079f,1.307f,.424f},rosewood,WOOD);
    s.egg({3.684f+d*.943f,1.349f,-.178f},{.074f,.119f,.081f},gold,GOLD,13,8);
 }
 for(int j=0;j<3;j++){
   float y=.269f+.434f*j;
   band(s,{3.675f,y,-.161f},2.011f,.069f,rosewood,WOOD,.467f);
   for(int i=0;i<4;i++){
     float x=2.989f+.462f*i;
     Local loaf(s,pose({x,y+.138f,-.044f},randpm(i,j*39)*.21f));
     s.egg({},{.211f,.109f,.149f},mix(shimmer,parchment,noise(j,i)),CREAM,12,8);
     for(int k=-1;k<=1;k++)trace(s,{.086f*k-.038f,.094f,.012f},{.086f*k,.059f,.113f},{.086f*k+.021f,.03f,.143f},{.086f*k+.04f,.006f,.146f},.011f,.007f,clay,LINE,5);
   }
 }
 loaves(s,{4.787f,0,.596f},.97f);
 flowers(s,{2.085f,0,.34f},.926f,354);
 cat(s,{3.061f,.01f,.753f});
}
void hanging(Stage&s,V p){
 Local cloth(s,pose(p));
 auto fold=[&](float u,float v){
   float w=powf(1-v,2);
   return V((u-.5f)*1.258f,.233f+1.291f*v+.025f*w*sn(12*u),
            .049f*sn(24*u+.72f*w*sn(9*s.t))+.064f*w*sn(12*s.t-7*u));
 };
 s.grid(37,22,FIELD,[&](float u,float v){return Point(fold(u,v),berry,u,v);});
 for(int j=0;j<21;j++){
    V a=fold(j/20.f,0);
    trace(s,a,a-Y*.042f,a-Y*.076f,a+V(.031f*sn(7*s.t),-.101f,.015f),.007f,.009f,cream,LINE,5);
 }
 rule(s,{-.726f,1.534f,0},{.722f,1.534f,0},.032f,gold,GOLD);
 for(float d:{-1.f,1.f})rule(s,{d*.612f,1.534f,0},{d*.591f,1.893f,-.081f},.014f,gold,GOLD);
}
void hall(Page& book,int level,int side){
 Stage&s=book.s;
 float y=(level-1)*H,d=side;
 float gap=level==1?0:level==2?(d<0?.79f:1.34f):1.67f;
 float outer=6.862f,span=outer-gap,x=d*(gap+span*.5f);
 V roof=level==1?turq:level==2?(d<0?rose:lapis):d<0?lapis:turq;
 V recess=level==1?sea:level==2?fig:indigo;
 V paving=level==1?rgb(0xa6d7cf):level==2?rgb(0xf4c193):rgb(0xb8dad2);
 block(s,{x,y-.092f,.075f},{span,.183f,2.13f},paving,GROUND);
 band(s,{x,y-.104f,1.143f},span,.167f,roof,TILE);
 for(float u:{-.02f,-.175f})band(s,{x,y+u,1.18f},span+.03f,.039f,gold,GOLD,.081f);
 // Open return wall and painted dado.
 block(s,{d*(outer-.06f),y+.948f,.039f},{.164f,1.914f,2.23f},roof,BRICK);
 block(s,{x,y+.97f,-1.172f},{span,2.017f,.19f},level==1?indigo:cream,level==1?MATTE:BRICK);
 block(s,{x,y+.275f,-.991f},{span,.55f,.135f},indigo,TILE);
 for(int j=0;j<2;j++){
   if(level==1&&j==0)continue;
   float X=d*(gap+span*(.25f+.5f*j));
   float w=span*.481f,h=level==3?1.754f:1.921f;
   portal(s,{X,y,-.782f},w,h,roof,recess,TILE,level!=1&&j==1);
   if(level==3){
     band(s,{X,y+h,-.732f},w,.069f,gold,GOLD,.162f);
     for(int m=0;m<10;m++)block(s,{X+w*(m/10.f-.449f),y+h+.069f,-.714f},{w*.048f,.119f,.147f},turq,MATTE);
   }
 }
 if(level==1){
   if(d>0)breadboard(s);else {
   roundOven(s,{d*3.732f,y,-.106f},1.034f);
   loaves(s,{d*2.504f,y,.387f},1.137f);
   loaves(s,{d*3.012f,y,.848f},.737f);
   pot(s,{d*4.797f,y,.396f},1.34f,plum,true);
   pot(s,{d*4.398f,y,.724f},.857f,sea);
   }
 }else if(level==2){
   flowers(s,{d*(outer-.671f),y,.604f},.98f,45);
   if(d>0){
     hanging(s,{3.536f,y,.08f});flowers(s,{4.483f,y,.699f},1.121f,516);
     pot(s,{3.817f,y,.547f},.867f,cream,true);
   }else{
   band(s,{d*3.197f,y+.515f,.31f},1.494f,.079f,rosewood,WOOD,.618f);
   for(float e:{-1.f,1.f})plank(s,{3.19f*d+e*.621f,y,.537f},{3.19f*d+e*.621f,y+.502f,.537f},.062f,.072f,rosewood,WOOD);
   loaves(s,{d*3.502f,y+.558f,.297f},.91f);
   pot(s,{d*2.839f,y+.554f,.256f},.953f,parchment,true);
   pot(s,{d*4.187f,y,.656f},1.69f,turq,true);
   }
 }else{
   tree(s,{d*4.574f,y,.021f},2.285f,357+side);
   flowers(s,{d*3.864f,y,.76f},.736f,88+side);
   pot(s,{d*3.451f,y,.698f},.863f,d>0?sea:rose,true);
 }
 if(level>1){
  int n=level==2?11:9;
  float w=level==2?2.17f:1.882f;
  for(int j=0;j<n;j++){
    float u=d*(outer-.63f-w*j/(n-1));
    spindle(s,{u,y,1.076f},{u,y+.376f,1.076f},.032f,.035f,parchment,MATTE,9,.02f);
    torus(s,{u,y+.097f,1.076f},.055f,.055f,.011f,gold,GOLD,9);
  }
  band(s,{d*(outer-.63f-w*.5f),y+.387f,1.074f},w+.19f,.067f,parchment,MATTE,.131f);
 }
 book.stamp(level*side);
}
void courtyard(Page&book){
 Stage&s=book.s;
 block(s,{0,3.33f,-2.281f},{15,9,.111f},parchment,BRICK);
 portal(s,{0,0,-1.431f},4.12f,5.268f,lapis,indigo,TILE,false);
 for(float d:{-1.f,1.f}){
   tree(s,{d*1.026f,1.345f,-1.247f},3.048f,98+int(d));
   flowers(s,{d*.707f,.006f,.103f},1.241f,85+int(d));
 }

 // A shadowed portal frames the peel, keeping the opening clear of the side arches.
 portal(s,{0,.004f,-.384f},4.841f,1.986f,sea,indigo,TILE,false);
 band(s,{0,1.954f,-.472f},3.262f,.376f,sea,TILE);
 for(float e:{-1.f,1.f}){
  V o={e*1.041f,2.053f,-.625f};
  Local planter(s,pose(o));
  loft(s,{{-.16,.153,.11},{-.04,.276,.169},{.11,.301,.186}},gold,GOLD,20);
  torus(s,{0,.094f,0},.301f,.187f,.026f,cream,LINE,19);
 }
 for(int j=0;j<6;j++)band(s,{0,.045f+.117f*j,.67f-.142f*j},1.414f,.119f,sea,MATTE,.174f);
 book.stamp(0);
 for(int l=1;l<=3;l++)for(int d:{-1,1})hall(book,l,d);
}
void head(Stage&s,int kind,V skin,V wrap,float look,float blink){
 // Almond lids and an unbroken ink brow follow the little turn.
 V hair=(kind==2)?rgb(0x443133):ink;
 bool young=kind==3;
 loft(s,{{-.186,.036,.066,0,.048},{-.166,.092,.11,0,.038},{-.092,.138,.149,0,.009},{.022,.158,.154},{.101,.149,.126},{.159,.094,.092},{.17,0,0}},skin,FACE,26);
 s.egg({0,.012f,-.054f},{.176f,.184f,.159f},hair,HAIR,21,12);
 if(kind==2||kind==0){
   float len=kind==2?.091f:.023f;
   loft(s,{{-.181f-len,.025f,.016f,0,.157f},{-.187,.103,.066,0,.111},{-.146,.131,.104,0,.075},{-.115,.134,.11,0,.043},{-.075,.121,.061,0,-.039}},hair,HAIR,20);
 }
 for(float d:{-1.f,1.f}){
    s.egg({d*.151f,-.032f,-.008f},{.028f,.047f,.024f},skin,FACE,10,7);
    V inner={.026f*d,-.023f,.155f},outer={.107f*d,-.006f,.118f};
    float h=.024f*blink;
    s.egg({.065f*d,-.017f,.143f},{.041f,.017f*blink+.001f,.009f},cream,EYE,13,7,pose({},0,0,.117f*d));
    trace(s,inner,inner+V(d*.017f,h,.008f),outer+V(-d*.016f,h,.019f),outer,.003f,.002f,ink,LINE,8,.003f);
    trace(s,inner+Y*.041f,inner+V(d*.013f,.064f,.005f),outer+V(-d*.013f,.043f,.024f),outer+X*(d*.016f)+Y*.032f,.006f,.001f,ink,LINE,10,.005f);
    if(blink>.18f)s.egg({d*.063f+.014f*look,-.015f,.154f},{.012f,.018f*blink,.009f},ink,IRIS,8,5);
    if(kind==0||kind==2)trace(s,{0,-.083f,.172f},{d*.047f,-.073f,.188f},{d*.048f,-.119f,.156f},{d*.084f,-.124f,.133f},.009f,.003f,hair,HAIR,10,.007f);
    if(kind==3||kind==4)s.egg({d*.152f,-.087f,-.002f},{.017f,.024f,.017f},shimmer,GOLD,8,6);
 }
 trace(s,{0,.017f,.139f},{.002f,-.031f,.16f},{.007f,-.077f,.193f},{-.011f,-.069f,.16f},.008f,.009f,skin*.86f,FACE,9,.008f);
 trace(s,{-.039f,-.105f,.153f},{-.012f,-.099f,.167f},{.022f,-.111f,.168f},{.047f,-.095f,.141f},.005f,.003f,berry,LIPS,10,.006f);
 if(young||kind==4){
   s.egg({0,.129f,-.021f},{.173f,.095f,.173f},wrap,SILK,24,11);
   {Local cuff(s,pose({},0,.047f,-.041f));torus(s,{0,.087f,0},.172f,.163f,.016f,gold,GOLD,22);}
   for(int j=0;j<6;j++)s.egg({-.069f,.061f-j*.068f,-.151f},{.091f-j*.008f,.091f,.054f},hair,HAIR,9,6);
   trace(s,{.057f,.186f,0},{.149f,.226f,-.031f},{.109f,.319f,0},{.08f,.38f,0},.012f,.0001f,turq,LEAF,12,.026f);
   s.egg({.083f,.137f,.113f},{.035f,.029f,.021f},shimmer,GOLD,9,7);
 }else{
   s.egg({0,.148f,-.014f},{.212f,.113f,.19f},wrap,CLOTH,22,12);
   for(int j=0;j<4;j++){
     Local coil(s,pose({0,.098f+.032f*j,-.009f},0,-.031f,j%2?.252f:-.174f));
     torus(s,{0,0,0},.179f-.008f*j,.176f-.006f*j,.039f,wrap,CLOTH,24);
     torus(s,{0,-.023f,0},.21f-.009f*j,.201f-.006f*j,.005f,kind==0?gold:ink,LINE,24);
   }
 }
}
struct Actor{
 Stage&s;int kind;
 V base,coat,piping,cap;
 float d,lean,bow,turn,tilt,squash;
 V hip,neck,skin;
 void body(){
   skin=kind==2?rgb(0xce845b):kind==0?rgb(0xd99367):kind==3?rgb(0xffcf9c):salmon;
   float wave=sn(15*s.t+kind);
   hip=base+V(.074f*d*lean,.562f-.095f*squash,.023f);
   neck=hip+V(d*lean,.54f-.093f*abs(lean)-.052f*bow,.112f*bow);
   for(float k:{-1.f,1.f}){
     V foot=base+V(.156f*k,.066f,.054f*k);
     V knee=hinge(hip,foot,.321f,.317f,Z+X*(.426f*d));
     spindle(s,hip,knee,.114f,.111f,fig,CLOTH,12,.026f);
     spindle(s,knee,foot,.109f,.069f,fig,CLOTH,12);
     s.egg(foot+V(.045f*d,-.021f,.057f),{.137f,.054f,.083f},rosewood,SHOE,14,8,pose({},-.43f*d));
     V tip=foot+V(.166f*d,-.008f,.093f);
     trace(s,foot+V(.07f*d,0,.063f),tip,tip+Y*.024f,tip+Y*.057f,.039f,.004f,rosewood,SHOE,7);
   }
   auto pos=[&](float u,float v){
      float a=tau*u;
      float k=.163f+.197f*sq(1-v)-.042f*g(v,.493f,.126f)+.051f*g(v,.901f,.071f)-.113f*S(.916f,1,v);
      float r=k*(1+.058f*sn(11*a+1.8f*v+wave*.22f));
      V o=mix(base+V(-d*.026f,.189f,.045f),hip,S(.05f,.49f,v));
      o=mix(o,neck,S(.5f,1,v));o.y=mix(base.y+.169f,neck.y,v);
      return o+V(r*sn(a),.028f*sn(5*a+wave*.41f)*sq(1-v),r*.773f*cs(a));
   };
   s.grid(36,24,SILK,[&](float u,float v){return Point(pos(u,v),coat,u*1.272f,v);},true);
   for(float v:{.025f,.078f,.489f,.529f}){
     s.tube(42,7,v>.4f?CLOTH:GOLD,v>.4f?piping:gold,[&](float u){return pos(u,v);},v>.4f?.033f:.012f);
   }
   s.tube(22,6,GOLD,shimmer,[&](float v){return pos(.047f-.073f*S(.45f,1,v),v)+Z*.007f;},.012f);
   for(int j=0;j<6;j++)s.egg(pos(.008f,.572f+j*.067f)+Z*.008f,{.014f,.013f,.013f},ink,LINE,7,5);
   V belt=pos(.042f,.515f);
   for(int k=0;k<2;k++)trace(s,belt,belt+V(.132f,-.073f,.144f),belt+V(.033f,-.219f,.167f),belt+V(.082f+.092f*wave,-.339f+.109f*k,.178f),.025f,.016f,piping,CLOTH,9);
   spindle(s,neck-Y*.072f,neck+Y*.129f,.064f,.069f,skin,FACE,14);
   float blink=1-g(s.t,.074f+kind*.147f,.018f)-g(s.t,.65f+kind*.104f,.013f);
   Local collar(s,pose(neck+V(0,.153f,.026f),turn,tilt,-d*lean*.51f));
   head(s,kind,skin,cap,d,.1f+.9f*blink);
 }
 void hand(float k,V grip,V reach,float curl){
   V shoulder=neck+V(k*.169f,-.073f,-k*.073f*d+.018f);
   V h=unit(reach);
   V wrist=grip-h*.071f;
   V fold=hinge(shoulder,wrist,.318f,.319f,V(k*.173f,-1,.439f));
   spindle(s,shoulder,fold,.112f,.096f,coat,CLOTH,15,.021f);
   s.egg(fold,{.097f,.101f,.094f},coat,CLOTH,14,8);
   spindle(s,fold,wrist,.102f,.071f,coat,CLOTH,14,.015f);
   spindle(s,mix(fold,wrist,.829f),mix(fold,wrist,.951f),.088f,.083f,piping,CLOTH,13);
   rule(s,fold+Z*.095f,wrist+Z*.072f,.007f,gold,GOLD);
   Frame f=axis(wrist,h);
   s.egg(f(0,.059f,0),{.056f,.078f,.035f},skin,FACE,11,7,f);
   for(int j=0;j<4;j++){
     float l=(j-1.5f)*.024f,b=.184f-.011f*abs(j-1.37f);
     trace(s,f(l,.082f,.013f),f(l,.14f,.018f),f(l*1.36f,b,.031f),f(l*(1.31f-.26f*curl),b-.064f*curl,-curl*.064f),.014f,.008f,skin,FACE,6,.001f,6);
   }
   trace(s,f(k*.04f,.039f,.012f),f(k*.071f,.091f,.026f),f(k*.05f,.131f,.071f),f(k*.032f,.136f,.041f),.024f,.012f,skin,FACE,6);
 }
};
struct Score{
 float t;
 const float fall=.15f,hit=.48f,catchAt=.89f;
 Frame tray(float t)const{
   float tip=S(-.019f,.173f,t);
   return pose({-1.962f+.059f*tip,5.047f-.059f*tip,1.197f},0,0,.16f-.353f*tip+.171f*S(.201f,.395f,t));
 }
 Frame paddle(float t)const{
   float angle=cue(t,{{0,.193f},{.275f,.149f},{.431f,-.363f},{.545f,.557f},{.69f,.279f},{.948f,-.081f},{1,-.067f}});
   return pose({-.997f,.933f-.163f*g(t,.378f,.047f)+.05f*g(t,.643f,.097f),1.315f},0,0,angle);
 }
 V bowl(float t)const{
   float reach=S(.549f,.881f,t),sink=g(t,.928f,.031f);
   return {2.38f-.262f*reach+.088f*S(.89f,1,t),4.678f+.248f*reach-.161f*sink+.106f*S(.927f,1,t),1.146f+.095f*reach};
 }
 V start(float t)const{return tray(t)(-.073f+.425f*sq(t/fall),.237f,.063f);}
 V fruit()const{
   V onPeel=paddle(hit)(1.22f,.224f,.022f);
   if(t<=fall)return start(t);
   if(t<=hit){
      float u=lin(fall,hit,t);
      return mix(start(fall),onPeel,u)+Y*(3.69f*u*(1-u))+Z*(.172f*sn(pi*u));
   }
   if(t<catchAt){
      float u=lin(hit,catchAt,t);
      return mix(onPeel,bowl(catchAt)+Y*.116f,u)+Y*(8.17f*u*(1-u))+Z*(.231f*sn(pi*u));
   }
   return bowl(t)+Y*(.116f+.061f*g(t,.93f,.013f));
 }
};
void play(Page&book){
 Stage&s=book.s;float t=s.t;Score q{t};V fruit=q.fruit();
 auto tilt=[&](V head){return clamp((head.y-fruit.y)*.298f,-.371f,.544f);};
 {
   Frame f=q.tray(t);
   Actor merchant{s,0,{-2.669f,2*H,.974f},plum,shimmer,parchment,1,.137f+.082f*g(t,.255f,.093f),.35f,.592f,tilt({0,5.42f,0}),.05f+.44f*g(t,.231f,.094f)};
   merchant.body();
   merchant.hand(-1,f(-.37f,-.047f,.141f),V(.85f,.31f,.04f),.36f);
   merchant.hand(1,f(-.034f,-.051f,-.075f),V(.91f,.18f,.03f),.32f);
   Local tray(s,f);
   block(s,{},V(.946f,.076f,.558f),gold,GOLD);
   band(s,{0,.039f,.27f},.952f,.065f,indigo,MATTE,.044f);
   for(int j=0;j<3;j++)s.egg({-.276f+.213f*j,.134f,-.124f},{.095f,.103f,.088f},j==1?jade:shimmer,CREAM,12,8);
 }
 book.stamp(-3);
 {
   float miss=g(t,.366f,.074f),rise=g(t,.392f,.064f);
   Actor miller{s,1,{-1.474f,H,.955f},turq,fig,cream,1,.092f+.176f*miss,.67f,.728f,tilt({0,3.328f,0}),.314f*rise};
   miller.body();
   miller.hand(-1,miller.hip+V(-.331f,.238f+.061f*sn(19*t),.364f),V(-.113f,1,.19f),.171f);
   miller.hand(1,{-1.07f+.398f*miss,3.074f+.291f*miss-.191f*rise,1.191f+.198f*miss},V(1,.436f*miss,.113f),.782f*rise);
 }
 book.stamp(-2);
 {
   Frame f=q.paddle(t);
   Actor baker{s,2,{-1.274f,0,.872f},berry,shimmer,cream,1,.085f+.112f*g(t,.47f,.085f),.59f,.685f,tilt({0,1.248f,0}),.867f*g(t,.402f,.078f)};
   baker.body();
   baker.hand(-1,f(-.392f,0,.031f),V(.092f,-.97f,.25f),1);
   baker.hand(1,f(.09f,.006f,.015f),V(.094f,-.97f,.153f),1);
   Local blade(s,f);
   spindle(s,{-.771f,0,0},{1.074f,0,0},.046f,.036f,rosewood,WOOD,12);
   s.egg({1.22f,0,0},{.45f,.055f,.361f},gold,WOOD,22,9);
   torus(s,{1.22f,0,0},.446f,.354f,.018f,rosewood,LINE,25);
   for(int j=-2;j<3;j++)rule(s,{.99f,.045f,.101f*j},{1.464f,.045f,.101f*j},.007f,rosewood);
 }
 book.stamp(-1);
 {
  V b=q.bowl(t);
  float grab=S(.562f,.902f,t),catching=g(t,.929f,.031f);
  V foot={2.733f,2*H,.941f};
  Actor child{s,3,foot,berry,shimmer,sea,-1,.052f+.166f*grab,.126f+.666f*grab,-.729f,tilt({0,5.24f,0}),.14f+.626f*catching};
  {
  Local younger(s,scale(foot,.872f));
  child.base={};
  V actual=b;b=(b-foot)/.872f;
  child.body();
  child.hand(-1,b+V(.015f,-.004f,.174f),V(-.78f,.332f,.017f),.68f);
  child.hand(1,b+V(.231f,.016f,-.093f),V(-.79f,.432f,.163f),.437f);
  b=actual;
  }
  Local receiver(s,pose(b));
  loft(s,{{-.117,.092,.092},{-.091,.121,.121},{-.058,.166,.166},{.022,.246,.246},{.099,.27,.27},{.103,.245,.245},{.038,.216,.216},{-.038,.146,.146},{-.065,0,0}},turq,TILE,24);
  torus(s,{0,.106f,0},.264f,.264f,.018f,gold,GOLD,24);
 }
 book.stamp(3);
 {
  float gasp=S(.395f,.563f,t)-.61f*S(.811f,.984f,t);
  Actor watch{s,4,{1.977f,H,.792f},plum,cream,shimmer,-1,.074f+.144f*gasp,.33f,-.61f,tilt({0,3.38f,0}),.42f*gasp};
  watch.body();
  watch.hand(-1,watch.neck+V(-.248f-.153f*gasp,-.301f+.504f*gasp,.265f),V(-.386f,.88f,.056f),.3f);
  watch.hand(1,watch.neck+V(.196f+.013f*sn(18*t),-.377f+.313f*gasp,.286f),V(-.132f,.84f,.05f),.57f);
 }
 book.stamp(2);
 {
  Local globe(s,pose(fruit,1.1f*t,0,-13.08f*t));
  s.egg({},{.174f,.168f,.172f},rgb(0xff6711),GEM,28,14);
  trace(s,{0,.144f,.001f},{.013f,.176f,.016f},{.037f,.187f,.01f},{.044f,.22f,0},.021f,.014f,rosewood,WOOD,7);
  trace(s,{.027f,.196f,0},{.071f,.226f,.012f},{.117f,.216f,.001f},{.184f,.167f,0},.001f,.003f,jade,LEAF,11,.037f);
  s.egg({-.071f,.066f,.139f},{.031f,.017f,.012f},shimmer,GLINT,9,6);
 }
 book.stamp(0);
}
V arabesque(float u,float v,V ground){
 float x=frac(u)-.5f,y=frac(v)-.5f;
 float r=sqrt(x*x+y*y),d=max(abs(x),abs(y));
 float oct=min(d,.707f*(abs(x)+abs(y)));
 float angle=atan2f(y,x);
 float ring=.159f+.073f*cs(8*angle);
 V c=ground;
 if(oct<.322f)c=mix(indigo,ground,.39f);
 if(abs(oct-.359f)<.017f||abs(oct-.269f)<.018f)c=gold;
 if(abs(oct-.313f)<.018f||d>.487f)c=ink;
 if(r<ring)c=cream;
 if(r<ring-.041f)c=turq;
 if(r<.074f)c=gold;
 if(r>.591f)c=cream;
 return c;
}
V paint(Stage&s,Surface a,int x,int y){
 V c=a.c,p=a.p;
 float u=a.u,v=a.v,nl=dot(a.n,unit(V(-.37f,.54f,.73f)));
 if(a.mat==BRICK){
    float k=floor(v*7);
    float edge=min(pd(7*v),pd(u*3.2f+.5f*k));
    c=mix(c,c*.68f,.56f*S(.06f,.018f,edge));
    c*=.974f+.058f*noise(int(floor(u*3.2f+.5f*k)),int(k));
 }
 if(a.mat==TILE){
    float w=abs(a.n.y)>.87f?.42f:.307f;
    c=arabesque(u/w,v/w,c);
 }
 if(a.mat==WAX){
   float line=min(pd((u-v)*4),pd((u+v)*4));
   c=mix(c,shimmer,S(.106f,.045f,line));
 }
 if(a.mat==FIELD){
   float x=abs(u-.5f),y=abs(v-.5f),h=max(x,y),r=x+y;
   if(h>.401f)c=arabesque(u*9,v*9,fig);
   else if(h>.383f)c=shimmer;
   else if(r<.294f)c=arabesque(u*5.62f,v*5.62f,turq);
   else if(r<.312f)c=gold;
   else if(r>.61f)c=lapis;
 }
 if(a.mat==GROUND){
   float line=min(pd((p.x+p.z)*2),pd((p.x-p.z)*2));
   float r=std::hypot(pd((p.x+p.z)*2),pd((p.x-p.z)*2));
   c=mix(c,sea,S(.034f,.005f,line)*.738f);
   if(r<.118f)c=r<.072f?lapis:parchment;
 }
 if(a.mat==SILK){
    float x=frac(u*5.4f+.5f*floor(v*6))-.5f,y=frac(v*6)-.5f;
    float r=sqrt(x*x+y*y);
    float ring=.172f+.059f*cs(5*atan2f(y,x));
    if(r<ring)c=mix(c,shimmer,.762f);
    if(r<.084f)c=ink;
 }
 if(a.mat==GOLD){
    float sparkle=powf(pos(cs(4*p.x+2*p.y-7*s.t)),7);
    c=mix(c,cream,.766f*sparkle);
 }
 if(a.mat==GEM)c=mix(rgb(0xd33711),rgb(0xff920a),S(-.36f,.721f,nl));
 if(a.mat==LEAF)c*=.931f+.09f*sn(14*u+2*sn(22*v));
 if(a.mat!=LINE&&a.mat!=GOLD){
   float edge=rim(s,x,y,2,.0022f);
   float dark=(a.mat==SILK||a.mat==CLOTH||a.mat==FACE)?.154f:.092f;
   c*=1-dark*S(.599f,-.431f,nl);
   c=mix(c,ink,.802f*edge);
 }
 return c;
}
void run(Stage&s){
 float t=s.t;
 float fall=S(.097f,.48f,t),up=S(.486f,.876f,t);
 float width=11.958f-1.025f*fall+.648f*up-.131f*S(.836f,1.13f,t);
 float x=-.87f+.639f*fall+.834f*up+.546f*S(.783f,1.008f,t),y=3.017f-.144f*fall+.143f*up+.065f*S(.856f,.998f,t);
 float turn=-.172f+.365f*S(-.16f,1.12f,t);
 s.cam=View(s.W,s.H,{x+turn*14.2f,y+2.11f,14.92f},{x,y,.701f},14.34f/width);
 s.def=parchment;
 Page book{s,width,x,y,turn};
 courtyard(book);play(book);book.install();
 s.develop([&](Surface a,int x,int y){return paint(s,a,x,y);});
 tooth(s,4,2.41f,.027f);
}
}
