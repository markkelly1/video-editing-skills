// Curtain call. An actor and his mask occupy separate local frames.
#include "craft.hpp"
namespace theatre {
const V skin=rgb(0xd87c51),flush=rgb(0xb74038),brow=rgb(0x6e5b62),lash=rgb(0x30182b);
const V silver=rgb(0xb5afbd),gold=rgb(0xf5b349),honey=rgb(0xcd6918),ivory=rgb(0xffe8c4);
constexpr float ex=.386f,ey=.107f,er=.345f,ew=.246f;
float bell2(float x,float y){return expf(-x*x-y*y);}
float roundAt(float r,float x,float y){return sqrtf(max(1.e-6f,r*r-x*x-y*y));}
struct Aperture{float lo,hi,u,w;};
struct Actor{
 Stage& d;float t;
 float brave,startle,relax,smile=0,pucker=0,breathe,blink,open,chin,look,remove,bow,sorrow,shudder,turn,tear;
 V base,target,prop;M skull,mask;
 Actor(Stage& stage):d(stage),t(d.frame){
   auto step=[&](float a,float b){return s(a,b,t);};
   auto hold=[&](float a,float b,float c,float e){return pulse(a,b,c,e,t);};
   remove=step(22,72);
   turn=step(64,96);
   bow=hold(25,54,59,84)+.72f*step(109,138);
   brave=1-step(35,61);
   startle=hold(57,79,85,103);
   look=hold(24,44,60,80)+.78f*step(99,130);
   breathe=hold(11,21,25,42)+.81f*hold(88,105,111,131);
   relax=step(91,119);
   sorrow=step(38,70)+.26f*step(94,108);
   shudder=wind(t,88,13,.69f)+.83f*wind(t,109,12,.77f);
   blink=max(max(hold(19,26,52,62),hold(9,11,12,15)),step(108,117));
   open=.241f*hold(31,55,60,71)+.694f*hold(71,91,99,112);
   chin=.031f*open+.01f*shudder;
   tear=step(97,135);
   float yaw=-.094f-.274f*remove-.452f*turn+.035f*sinf(t*.061f)+.016f*shudder;
   float pitch=.029f-.059f*breathe+.287f*bow+.079f*step(95,133);
   float roll=.054f-.107f*remove+.156f*bow-.136f*turn;
   skull=ry(yaw)*rz(roll)*rx(pitch);
   base={.433f+.823f*step(31,69)-.076f*turn,.026f+.064f*breathe-.121f*bow+.037f*turn+.013f*shudder,.053f-.135f*remove+.097f*turn};
   V glance{-.188f+.124f*step(10,17)-.178f*step(54,59)+.072f*step(65,84),-.005f-.121f*look-.134f*step(67,83),1};
   target=P(V{0,ey,.547f}+glance*6.5f);
   float peel=step(20,42),swing=step(35,73);
   prop=mix(base,V{-1.413f-.086f*turn,-.119f-.164f*turn+.041f*sinf(.096f*t),-.31f},remove);
   prop.z+=.447f*(1-remove)+.692f*hold(21,42,48,71);
   prop.y+=.061f*arch(t,22,57)-.016f*(1-remove)-.092f*arch(t,49,75)+.082f*wind(t,70,14,.24f);
   float pivot=.173f+.237f*turn+.052f*sinf(.059f*t);
   mask=ry(mix(yaw,pivot,swing))*rz(mix(roll,-.194f+.139f*turn,peel)+.103f*wind(t,63,17,.194f))*rx(mix(pitch,-.027f+.063f*turn,peel)-.265f*arch(t,22,59));
   d.ground=prop+mask*V{.379f,.418f,1.351f};
 }
 V P(V p)const{return base+skull*p;}
 float wide(float y)const{
   float r=(y-.135f)/(1.09f+chin);
   return (.911f+.037f*bell((y+.101f)/.148f)-.029f*s(.23f,.94f,-y))*sqrtf(max(.00001f,1-r*r));
 }
 float corner(float side)const{return smile*(1+.137f*side)+.083f*side*brave-.025f*startle+.061f*side*pulse(12,21,32,42,t)*sinf(.51f*t);}
 Aperture lips(float q)const{
   float half=.294f-.021f*sorrow;
   float x=clamp(q/half,-1.f,1.f), m=sqrtf(max(0.f,1-x*x));
   float curve=-.473f-.046f*sorrow*x*x-.026f*brave*x*x+.021f*x*relax+.014f*shudder*(1-x*x);
   float gap=(.093f+.042f*startle)*open*m;
   return {curve-.78f*gap,curve+.22f*gap,x,m};
 }
 Aperture lids(float q)const{
   float u=clamp((abs(q)-ex)/ew,-1.f,1.f),m=powf(max(0.f,1-u*u),.65f);
   float side=q<0?-1:1;
   float axis=ey+-.008f*u-.004f*u*u+.01f*side-.032f*look;
   float low=axis-m*(.067f-.025f*relax+.024f*startle);
   float high=axis+m*(.084f-.011f*u+.054f*startle-.009f*brave+.009f*side-.027f*breathe);
   float seal=axis-m*(.069f-.071f*relax);
   float close=sat(blink*1.04f+.013f*side*blink);
   return {mix(low,seal,close),mix(high,seal,close),u,m};
 }
 V globeCentre(float side)const{return {(ex*wide(ey)-.042f)*side,ey+.01f*side,.502f};}
 V globeAt(float q,float y)const{
   V c=globeCentre(q<0?-1:1);
   float x=q*wide(y);
   return {x,y,c.z+roundAt(er,x-c.x,y-c.y)};
 }
 // The outer skin, lip volume and sockets share a single differentiable base shape.
 Vertex face(float q,float y,bool back=false)const{
   float x=q*wide(y),a=abs(x),side=q<0?-1.f:1.f;
   float z=.884f*sqrtf(max(.000001f,1-sq((y-.135f)/(1.09f+chin))))*sqrtf(max(0.f,1-q*q));
   if(back)return {P({x,y,-z-.048f*(1-q*q)}),skin,{q,y,-z}};
   float cheek=bell2((a-.49f)/.272f,(y+.138f-.052f*corner(side))/.154f);
   float socket=bell2((a-.362f)/.251f,(y-.103f)/.222f);
   float nose=bell2(x/.144f,(y+.186f)/.148f);
   float ala=bell2((a-.122f)/.086f,(y+.226f)/.076f);
   float bridge=bell2(x/.107f,(y+.004f)/.351f);
   float nostril=bell2((a-.085f)/.035f,(y+.259f-.20f*(a-.08f))/.0165f);
   float browRidge=bell2((a-.357f)/.34f,(y-.345f)/.121f);
   z+=.078f*bell2(x/.43f,(y+.49f)/.28f)+.139f*bell2(x/.33f,(y+.763f+chin)/.175f);
   z+=.168f*nose+.057f*ala+.116f*bridge-.026f*nostril;
   z+=(.071f+.031f*smile+.012f*breathe)*cheek+.023f*browRidge-.045f*socket;
   float groove=bell2((a-.172f-.54f*(-y-.211f))/.038f,(y+.348f)/.142f);
   z-=.028f*groove*(1+.47f*sorrow);
   float philtrum=bell2(x/.033f,(y+.328f)/.083f);
   z-=.005f*philtrum;
   Aperture ap=lips(q);
   float ax=abs(q)-(.294f-.021f*sorrow);
   float gap=y>=ap.hi?y-ap.hi:ap.lo-y;
   bool above=y>=ap.hi;
   float width=above?.028f+.009f*bell((a-.068f)/.053f):.051f;
   float mask=gap/(width*(.175f+.825f*ap.w));
   float lipstick=s(1.2f,.63f,mask)*s(.008f,-.009f,ax);
   float protrude=bell((mask-.47f)/.61f)*(.043f+.021f*pucker)*ap.w;
   float dimple=bell2(ax/.046f,(y-.5f*(ap.hi+ap.lo))/.037f);
   z+=protrude+.053f*pucker*bell2(x/.247f,(y+.461f)/.137f)-.015f*dimple*(.41f+smile);
   V col=mix(skin,flush,.57f*cheek+.59f*nose+.22f*ala);
   col=mix(col,rgb(0xab5048),.25f*socket);
   col=mix(col,above?rgb(0x6c3232):rgb(0xcb6055),lipstick);
   col=mix(col,rgb(0x6d2526),.89f*nostril);
   col=col*(1-.067f*dimple-.227f*groove-.051f*philtrum);
   col=mix(col,rgb(0x8b3539),.73f*s(.009f,.001f,gap)*s(.01f,-.008f,ax));
   // Wrap each lid around the globe, with a rolled wet inner rim.
   Aperture lid=lids(q);
   float outside=max(0.f,abs(abs(q)-ex)-ew);
   float v=y>=lid.hi?y-lid.hi:lid.lo-y;
   float dist=sqrtf(v*v+outside*outside);
   if(dist<.23f){
     float seam=q<0?-(ex+ew*lid.u):(ex+ew*lid.u);
     float along=(y>=lid.hi?lid.hi:lid.lo);
     V g=globeAt(seam,along);
     float zz=g.z+.010f+.007f*bell((dist-.026f)/.033f);
     float top=y>=lid.hi?1.f:0.f;
     float crease=bell((dist-.069f)/.018f)*lid.w*(1-.72f*blink);
     zz-=.007f*crease;
     zz-=.145f*dist*lid.w;
     z=mix(z,zz,s(.201f,.005f,dist));
     col=mix(col,rgb(0x59233c),(.28f+.28f*top)*bell(dist/.058f));
     col=col*(1-.149f*crease);
     col=mix(col,rgb(0xcc764b),.71f*s(.014f,.002f,dist));
   }
   return {P({x,y,z}),col,{q,y,z}};
 }
 void skinMesh(){
   auto sheet=[&](int parts,auto region){
     d.grid(SKIN,263,parts,[&](float u,float v){
       float q=sinf((u-.5f)*pi);
       return face(q,region(q,v));
     });
   };
   sheet(75,[&](float q,float v){return mix(-.955f-chin,lips(q).lo,sinf(v*pi*.5f));});
   sheet(98,[&](float q,float v){return mix(lips(q).hi,lids(q).lo,.5f-.5f*cosf(v*pi));});
   sheet(109,[&](float q,float v){return mix(lids(q).hi,1.225f+chin,1-cosf(v*pi*.5f));});
   d.grid(SKIN,70,64,[&](float u,float v){
     return face(sinf((u-.5f)*pi),.135f+(1.09f+chin)*sinf((v-.5f)*pi),true);});
   // Intraoral arch pinned to the upper jaw, the lower lip travels with the chin.
   d.grid(PITCH,100,31,[&](float u,float v){
     float q=(2*u-1)*(.294f-.021f*sorrow);
     Aperture a=lips(q);float y=mix(a.lo,a.hi,v);
     V p=mix(face(q,a.lo).p,face(q,a.hi).p,v);
     p=p-skull.z*(.013f+.041f*a.w*sinf(pi*v));
     return Vertex{p,rgb(0x641924),{a.u,v,(a.hi-y)}};
   });
 }
 void eyes(float side){
   V centre=globeCentre(side);
   M axis=orient(skull.inv(target-P(centre)));
   auto lidAt=[&](float u,bool high){
     float q=side*(ex+ew*(2*u-1));
     auto a=lids(q);
     return globeAt(q,high?a.hi:a.lo);
   };
   if(blink<.992f)d.grid(EYE,107,53,[&](float u,float v){
      float q=side*(ex+ew*(2*u-1));
      auto a=lids(q);V p=globeAt(q,mix(a.lo,a.hi,v));
      V n=norm(p-centre);
      V pig=norm(n+V{-(.081f+.137f*brave)*side,0,0});
      return Vertex{P(p),{u,v,1-blink},axis.inv(pig),skull*n};
   });
   for(bool high:{false,true}){
     d.loft(high?INK:GLAZE,65,9,[&](float u){
       V p=lidAt(u,high);
       float r=(.001f+powf(max(.0001f,sinf(pi*u)),.62f)*(high?.009f:.004f));
       return Vertex{P(p+Z*(high?.014f:.012f)),high?lash:rgb(0xffb19a),gray(r)};
     },skull.z);
   }
   for(int i=0;i<18;i++){
      float u=.165f+.822f*(i+.3f*rnd(i+13))/18;
      V a=lidAt(u,true)+Z*.014f;
      float r=(.011f+.028f*powf(u,1.27f))*(.85f+.26f*rnd(i+72));
      V b=a+V{side*r*.42f,.33f*r,r*.71f};
      V c=a+V{side*r*.72f,r*(.94f-.6f*blink),r*.91f};
      d.tube(INK,6,5,[&](float v){return P(bez(a,b,c,v));},lash,.0047f,.0003f);
   }
   // Brows have separate tension and follow-through.
   auto browAt=[&](float u){
     float q=side*(.143f+.595f*u);
     float y=.267f+.075f*sinf(pi*(u+.048f))-.061f*u+.026f*side;
     y+=startle*(.049f*(1-u)+.052f+.021f*side)-.052f*brave*(1-u)+.112f*sorrow*(1-u)-.042f*blink;
     return face(q,y).p+skull.z*.011f;
   };
   d.loft(HAIR,47,12,[&](float u){
     float width=.060f*powf(max(.0001f,sinf(pi*u)),.37f)*(1.31f-.77f*u);
     return Vertex{browAt(u),brow,{width,width*.47f,0}};
   },skull.z);
   for(int i=0;i<38;i++){
      float u=.91f*rnd(i*3+33);
      V a=browAt(u)+skull*V{0,-.018f*bipolar(i+16),.009f};
      V b=browAt(u+.076f)+skull*V{0,.022f*(1-u),.015f};
      d.tube(HAIR,4,4,[&](float v){return bez(a,(a+b)*.5f+skull.y*.008f,b,v);},brow*(.97f+.27f*bipolar(i)),.0037f,.0002f);
   }
 }
 void ear(float side){
   V a{ .889f*side,-.117f,-.021f};
   M L=ry(.82f*side)*rz(-.22f*side);
   d.globe(SKIN,52,30,[&](V q,float u,float v){
     V p=q*V{.162f,.247f,.113f};float hollow=bell2(q.x/.48f,(q.y-.13f)/.43f);
     p.z-=.074f*hollow*s(0,.5f,q.z);
     return Vertex{P(a+L*p),mix(skin,rgb(0xdc5850),.24f+.49f*hollow),p};
   });
 }
 // A gilded shell with through-cut sockets. The grimace is chased into its surface.
 void gilded(){
    Rig shell{d,prop,mask};
    auto eye=[&](float q){
      float u=clamp((abs(q)-.324f)/.249f,-1.f,1.f);
      float v=powf(max(.0f,1-u*u),.62f);
      float y=.087f+.025f*u+.017f*v;
      return Aperture{y-.124f*v,y+.136f*v,u,v};
    };
    auto faceplate=[&](float q,float y){
      float a=abs(q);
      float w=sqrtf(max(0.f,1-sq((y-.064f)/1.111f)));
      float r=sqrtf(max(.0001f,1-q*q));
      float x=q*w*1.113f;
      float z=w*(.697f*r+.131f)+.329f;
      float outline=abs(x);
      auto socket=eye(q);
      float eyegap=max(y-socket.hi,socket.lo-y);
      float dist=sqrtf(sq(eyegap)+sq(max(0.f,abs(a-.324f)-.249f)));
      float lip=bell((dist-.032f)/.039f)*s(.0f,.91f,r);
      float browHeight=.332f+.224f*bell((a-.597f)/.284f);
      float arch=bell((y-browHeight)/.069f)*bell((a-.412f)/.322f);
      float cheek=bell2((outline-.563f)/.266f,(y+.195f)/.206f);
      float nose=bell2(x/.128f,(y+.161f)/.197f);
      float bridge=bell2(x/.091f,(y-.047f)/.34f);
      float wings=bell2((outline-.108f)/.083f,(y+.242f)/.075f);
      z+=.208f*cheek+.136f*arch+.122f*lip+.301f*nose+.115f*bridge+.074f*wings;
      float mouth=clamp(q/.606f,-1.f,1.f);
      float shape=sqrtf(max(0.f,1-mouth*mouth));
      float curve=-.556f+.189f*sq(mouth);
      float hi=curve+.091f*shape,lo=curve-.117f*shape;
      float gap=max(y-hi,lo-y);
      float fold=bell((gap-.038f)/.042f)*s(.62f,.586f,a);
      float inside=s(.006f,-.021f,gap)*s(.609f,.573f,a);
      float cheekLine=bell2((outline-.228f-.77f*(-y-.212f))/.049f,(y+.344f)/.121f);
      z+=.09f*fold+.115f*bell2(q/.391f,(y+.811f)/.143f)-.117f*inside-.048f*cheekLine;
      V c=mix(gold,honey,.153f+.266f*s(-.38f,.8f,-y)+.224f*cheekLine-.417f*fold-.202f*arch);
      c=mix(c,rgb(0xffe177),lip+.63f*nose);
      c=mix(c,rgb(0x87321a),.826f*s(.016f,0.f,dist));
      c=mix(c,rgb(0x501c28),inside);
      c=mix(c,rgb(0x662316),.65f*bell((y-browHeight+.023f)/.021f)*bell((a-.452f)/.249f));
      return Vertex{V{x,y,z},c,{q,y,0}};
    };
    for(bool lower:{false,true}){
      shell.patch(GOLD,201,101,[&](float u,float v){
         float q=sinf(pi*(u-.5f));auto e=eye(q);
         float y=lower?mix(e.lo,-1.047f,sinf(pi*v*.5f)):mix(e.hi,1.175f,sinf(pi*v*.5f));
         return faceplate(q,y);
      });
      for(int side:{-1,1}){
         shell.patch(WOOD,49,3,[&](float u,float v){
            float q=side*(.324f+.249f*sinf(pi*(u-.5f)));
            auto a=eye(q);V p=faceplate(q,lower?a.lo:a.hi).p;
            return Vertex{p-Z*(.087f*v),rgb(0x672217),p};
         });
      }
    }
    // Convex rims and fluted points pick up the footlight a few degrees apart.
    auto rim=[&](float a,float r=1.f){
       return V{r*1.113f*sinf(a),.064f+1.111f*r*cosf(a),.329f+.131f*abs(sinf(a))};
    };
    shell.stroke(GOLD,140,[&](float u){return rim(u*tau);},gold,.042f);
    for(int i=-9;i<=9;i++){
      float a=i*.246f;
      V p=rim(a),axis=norm(V{sinf(a),cosf(a),.043f});
      V side{cosf(a),-sinf(a),0};
      float r=(abs(i)%2==0?.369f:.207f)*(.97f+.119f*bipolar(i+19));
      shell.patch(GOLD,9,22,[&](float u,float v){
        float b=u*2-1;
        float w=.124f*powf(max(0.f,1-v),.707f);
        V a=p+axis*(v*r)-side*(b*w)+Z*(w*(1-abs(b))+.043f*v+.044f*sinf(v*pi));
        return Vertex{a,b<0?honey:gold,V{b*w,v*r,0}};
      });
      shell.egg(GOLD,p+Z*.092f,gray(.044f),ivory,{},13);
    }
    V top{0,-1.012f,.498f},end{0,-3.81f,.617f};
    shell.stroke(WOOD,11,[&](float u){return mix(top,end,u);},rgb(0x6f2032),.056f,.043f,17);
    for(int k=0;k<4;k++){
      shell.egg(GOLD,mix(top,end,.035f*k),{.074f,k==1?.12f:.036f,.074f},gold);
    }
    for(int side:{-1,1}){
      for(float y:{-.09f,0.f,.073f}){
        shell.stroke(GOLD,24,[&](float u){
          float q=side*(.485f+.358f*u);
          return faceplate(q,-.104f+y+.074f*u*u+.014f*sinf(pi*u)).p+Z*.003f;
        },ivory,.015f,.003f);
      }
    }
 }
 void silverwork(){
   Rig head{d,base,skull};
   V ash=rgb(0x635970),white=rgb(0xffead2);
   head.patch(HAIR,107,44,[&](float u,float v){
     float a=tau*u;
     float h=mix(-.74f+.119f*cosf(a)+1.347f*s(-.283f,.815f,cosf(a)),pi*.5f,v);
     V q{.986f*sinf(a)*cosf(h),.136f+1.192f*sinf(h),.993f*cosf(a)*cosf(h)-.061f};
     return Vertex{q,silver*(.821f+.134f*sinf(26*a-9*v)),q};
   },true);
   auto tuft=[&](V a,V b,V c,V end,float r,int id,V tint){
     auto path=[&](float u){return bez(a,b,c,end,u);};
     auto width=[&](float u){return r*(.004f+(.48f+.67f*sinf(pi*u))*(1-.613f*u)*s(1,.768f,u));};
     head.sculpt(HAIR,28,path,[&](float u){float w=width(u);return V{w,.733f*w,0};},tint,13);
     for(int k=0;k<6;k++){
       float w=.861f*bipolar(id*9+k+11);
       head.sculpt(HAIR,21,[&](float u){
         V T=norm(path(u+.002f)-path(u-.002f)),n=norm(cross(Z,T)),h=cross(T,n);
         return path(u)+(n*w+h*(.732f*sqrtf(1-w*w)))*(width(u)+.004f);
       },[&](float u){return gray(.0001f+width(u)*.044f);},k%2?ash:white,5);
     }
   };
   // Receding hair sweeps up in a single crest.
   for(int i=0;i<11;i++){
      float u=i/10.f;
      V a{-.437f+.961f*u,.814f-.033f*sinf(pi*u),.594f-.235f*sq(2*u-1)};
      tuft(a,a+V{-.228f,.574f,.083f},V{.467f+.352f*u,1.428f,-.125f},V{.638f+.253f*u,.82f-.175f*u,-.468f},.228f-.084f*u,i+1,silver*(.841f+.231f*rnd(i+27)));
   }
   for(int side:{-1,1}){
     for(int i=0;i<5;i++){
       float u=i/4.f;
       V a{side*(.664f+.13f*u),.588f-.429f*u,.496f-.193f*u};
       tuft(a,a+V{side*.261f,.43f,.106f},V{side*1.038f,1.081f-.568f*u,-.247f},V{side*.674f,.272f-.577f*u,-.722f},.162f,i+19, silver*(1.07f-.53f*u));
     }
     tuft(V{side*.772f,.292f,.282f},V{side*.899f,.233f,.334f},V{side*.893f,.052f,.29f},V{side*.846f,-.178f,.175f},.111f,37,silver*.78f);
   }
   // A forked chin tuft keeps its profile as the lower jaw moves.
   for(int k=-2;k<=2;k++){
     float x=k*.071f;
     V a=skull.inv(face(x,-.696f-chin).p-base);
     tuft(a,a+V{.019f,-.145f,.131f},V{x*1.11f,-.994f,.639f},V{x*1.177f,-1.118f+.029f*abs(k),.447f},.099f,k+50,silver*.749f);
   }
 }
 void wardrobe(){
   V neck=base+skull*V{.016f,-.615f,-.163f};
   V root{base.x+.073f,-1.228f+.027f*breathe,base.z-.104f};
   d.solid(SKIN,neck,root,.466f,skin,.502f);
   Rig coat{d,root,ry(-.46f-.106f*turn)*rz(-.068f*bow)};
   coat.egg(CLOTH,{0,-.646f,0},{1.764f,.795f,.794f},rgb(0x301637),{},48);
   for(int side:{-1,1}){
      coat.egg(CLOTH,{side*1.007f,-.562f,-.028f},{.69f,.58f,.651f},rgb(0x5a1838),rz(-side*.133f));
   }
   auto pleat=[&](float a,float u){
      float r=.486f+.689f*u+.048f*sinf(29*a)*u;
      float height=.192f-.123f*u+.146f*u*cosf(29*a+.764f*u)-.12f*cosf(a);
      return V{r*sinf(a),height,r*cosf(a)};
   };
   for(int k=0;k<2;k++){
     coat.patch(SILK,342,17,[&](float u,float v){
        float a=tau*u;
        V p=pleat(a+k*.045f,v)-Y*(k*.112f);
        V c=mix(rgb(0xa084a1),ivory,.56f+.414f*sinf(29*a-.52f));
        return Vertex{p,c*(1-.21f*k),p};
     },true);
     coat.stroke(GOLD,359,[&](float u){return pleat(u*tau+k*.045f,1)-Y*(k*.112f);},gold,.011f);
   }
   coat.egg(GOLD,{0,-.29f,.823f},{.176f,.229f,.072f},gold);
   coat.egg(PAINT,{0,-.29f,.878f},{.111f,.167f,.048f},rgb(0x98122c));
 }
 void marks(float side){
   auto dash=[&](float q,float y,float end,float height,float bend,float width,V c){
     d.loft(PAINT,22,6,[&](float u){
       float x=side*mix(q,end,u),h=mix(y,height,u)+bend*sinf(pi*u);
       return Vertex{face(x,h).p+skull.z*.003f,c,gray(.0001f+width*sinf(pi*u))};
     },skull.z);
   };
   for(int i=0;i<3;i++){
      float y=-.021f+.044f*i;
      dash(.55f,y,.803f,y+.044f*i,-.033f,.009f,rgb(0x84362f));
      dash(.59f,y-.017f,.818f,y-.024f+.044f*i,-.043f,.006f,rgb(0xff9956));
   }
   dash(.133f,-.265f,.365f,-.527f,.053f,.008f,rgb(0x6f322f));
   dash(.149f,-.267f,.398f,-.535f,.059f,.007f,rgb(0xf99a59));
   for(int i=0;i<3;i++){
      float y=.472f+.061f*i+.055f*sorrow;
      dash(.04f,y,.584f,y-.044f,.024f,.005f,rgb(0x933d38));
   }
   for(int i=0;i<13;i++){
      int n=i+7;
      float u=.418f+.266f*rnd(n);
      float h=-.159f+.052f*bipolar(n+71);
      dash(u,h,u+.084f,h+.05f,0,.005f,i%3?rgb(0xdf6041):rgb(0xf08a4c));
   }
 }
 void glisten(){
   float grow=s(80,103,t);
   if(grow<.001f)return;
   auto point=[&](float v){
     float q=.419f+.123f*sinf(2.08f*v)+.091f*v;
     float y=mix(lids(q).lo-.009f,-.651f,v);
     return face(q,y).p+skull.z*.01f;
   };
   V tip=point(tear);
   if(tear>.001f)d.tube(PANE,52,9,[&](float u){return point(tear*u);},rgb(0xeab396),.0028f,.0078f);
   V size=V{.037f,.035f+.022f*s(.01f,.65f,tear),.029f}*grow;
   d.ell(SPECK,tip,size,rgb(0x9eb9c0),skull,24);
 }
 void pose(){
    wardrobe();skinMesh();
    for(int side:{-1,1}){eyes(side);ear(side);marks(side);}
    silverwork();glisten();gilded();
 }
};
}
float tempera(float u,float v){
  float field=noise2(u*5,v*12);
  v+=.014f*field;
  return field*.47f+noise2(u*9,v*31)*.37f+noise2(u*16,v*159)*.29f+noise2(u*88,v*343)*.12f;
}
float steps(float value){
  return .178f*s(-.9f,-.1f,value)+.38f*s(.088f,.201f,value)+.314f*s(.481f,.583f,value)+.137f*s(.76f,.92f,value);
}
V Stage::background(float x,float y){
   float u=x/rw,v=y/rh;
   float a=u+.013f*s(.0f,101.f,frame),b=v+.092f*sinf(6*a);
   float f=tempera(b*3,a*2);
   float folds=.68f*sinf(53*a+1.4f*sinf(15*a)+.32f*v)+.11f*sinf(83*a+v)+.071f*f;
   float height=bell((u-.193f+.21f*v)/.44f);
   V crimson=mix(rgb(0x210d23),rgb(0xb02437),s(-.54f,.93f,folds+.251f*f));
   V blue=mix(rgb(0x101126),rgb(0x263866),s(-.811f,.91f,folds+.27f*f));
   V drape=mix(crimson,blue,s(.40f,.66f,a+.12f*v));
   float scatter=s(.31f,.054f,abs(.509f-a+.277f*v+.035f*f));
   float fade=s(27,71,frame)*s(.6f,.39f,u);
   float pool=bell((v-.561f)/.251f)*bell((u-.221f)/.287f);
   V scene=drape*(.61f+.66f*height)+V{33,49,72}*scatter+V{24,15,12}*f;
   return mix(scene,V{25,8,27}+.1f*scene,fade*pool);
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 if(m==SPECK){
    float caustic=s(.78f,.981f,dot(n,norm(V{-.36f,.44f,.881f})));
    return mix(rgb(0x642639),rgb(0x9dacc7),s(.492f,-.417f,n.y))+V{242,245,247}*caustic;
 }
 if(m==PANE)return mix(rgb(0x884850),rgb(0xe8c699),s(.662f,.95f,n.z-.41f*n.x));
 if(m==INK)return c*.64f;
 if(m==PITCH)return rgb(0x511531);
 V L=ground-p;float dist=len2(L);L=norm(L);
 float fall=.842f/(dist+.64f);
 float fres=1-sat(dot(n,eye));
 float visibility=shade(p,n);
 float occ=ao(x,y,n,z);
 float a=dot(n,lamp);
 float spot=.71f+.29f*s(44,72,frame);
 V R=reflect(-eye,n);
 float ink=tempera(uv.x+uv.z*.631f,.39f*uv.x-uv.y+.2f*uv.z);
 if(m==EYE){
    uv.x/=.39f;uv.y/=.389f;
    V iris=irisPaint(n,eye,c,uv,rgb(0x201531),rgb(0x24304f),rgb(0x6fd6ef),.774f);
    float sparkle=s(.098f,.012f,len2(R-L))*.35f+s(.074f,.031f,sq(uv.x+.206f)+sq(uv.y-.201f));
    return iris*(.78f+.23f*occ)+V{248,218,171}*sparkle;
 }
 if(m==GLAZE)return V{249,182,125}*(.49f+.51f*s(.25f,.61f,dot(L,R)));
 float painter=ink*(m==SKIN?.121f:.18f);
 float local=dot(n,L);
 float key=steps(a+painter)*(.27f+.73f*visibility)*(m==GOLD?1:spot);
 float fire=steps(local+painter)*fall;
 float rim=s(.49f,.73f,fres+painter)*(.45f+.55f*s(-.723f,.662f,n.y));
 V low=V{.323f,.248f,.424f}+V{.061f,.065f,.159f}*(n.y+painter);
 V sun=V{.856f,.747f,.619f}*key;
 V amber=V{.25f,.203f,.102f}*fire;
 V light=low+sun+amber;
 V base=c*light;
 V highlight=V{47,64,103}*rim+V{36,91,125}*s(.607f,.88f,dot(n,norm(V{.86f,.48f,-.351f}))+painter);
 V shadow=V{14,9,36}*(1-key);
 if(m==SKIN||m==PAINT){
   base+=V{19,8,3}*(1-key)*s(-.85f,-.38f,uv.y);
   highlight+=V{54,31,22}*s(.831f,.91f,dot(R,L)+painter)*fall;
   shadow+=V{27,3,5}*s(.37f,.19f,a+painter)*s(-.25f,.017f,a+painter);
 } else if(m==HAIR){
   base+=V{38,33,58}*s(.34f,.421f,.39f*ink+dot(n,norm(V{-.58f,.69f,.36f})));
   highlight+=V{126,57,46}*(rim*key);
 } else if(m==GOLD){
   if(c.x<113)return c*(.63f+.42f*key);
   base+=V{44,25,5}*(1-key);
   highlight=V{142,115,57}*s(.66f,.82f,dot(R,lamp)+painter)+V{93,56,22}*rim;
   shadow=V{22,10,2}*(1-key);
 } else {
   base+=V{47,25,63}*s(.67f,.81f,dot(lamp,n)+painter);
 }
 return (base+shadow+highlight+V{24,13,22}*ink)*(.29f+.71f*occ);
}
void Stage::run(int fi){
  frame=fi;verts.clear();faces.clear();
  theatre::Actor actor(*this);
  actor.pose();
  V aim{.255f-.266f*actor.remove,.076f+.024f*actor.breathe,0};
  view({-.307f+.651f*s(22,126,frame),.084f,10.75f},aim,6.597f-.038f*actor.remove-.272f*actor.turn,actor.P({0,.062f,.749f}),4.1f);
  sun({-1.039f,.607f,.729f},actor.base-X*.94f,6.28f);
  softness=.176f;aoStrength=.461f;keep=.65f;bloom=.061f;grain=1.68f;vignette=.62f;
  raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage studio('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)studio.run(atoi(argv[4])+i);
 return 0;
}
