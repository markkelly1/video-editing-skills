// Black steel type and vermilion trusses, printed with a coarse photographic plate.
#pragma once
#include "forms.hpp"
namespace Gantry{
enum {photos,carbon,orange,tin,paper,rivets,baker,mist};
const Ink coal(0x171414,carbon),schwarz(0x0b0b0e,carbon),pitch(0x292423,tin),rail(0x655c57,tin),
       red(0xe62612,orange),rust(0xad1b0a,orange),pale(0xe9e2d5,photos),light(0xfff7da,paper),skin(0xd5c3ae,photos),
       salt(0xaba59b,photos),soot(0x2c2928,photos),suit(0x625a55,photos),strap(0x403532,photos),glove(0xc7b6a6,photos);
struct Iron:Atelier{
 float t,swivel,lower,load,jolt,release,roll,relax,piston,engine;
 Basis letter;
 V pin[2];
 void cap(Basis b,float strain,int side){
  // Chiselled profile, neck cords, lids and a peaked cloth cap.
  loft(b,{{-.149f,.039f,.035f,.046f},{-.136f,.067f,.063f,.043f},{-.102f,.086f,.085f,.023f},{-.061f,.097f,.102f,.011f},{-.023f,.107f,.113f,.008f},{.031f,.103f,.108f,.005f},{.084f,.101f,.115f,.002f},{.125f,.081f,.098f},{.156f,.039f,.046f}},skin,23,.83f);
  globe(b,{0,.036f,-.058f},{.114f,.11f,.092f},soot,21,12);
  for(int i:{-1,1}){
    globe(b,{.105f*i,-.023f,-.007f},{.022f,.041f,.025f},skin,11,9);
    globe(b,{.121f*i,-.018f,-.002f},{.008f,.019f,.013f},strap,9,6);
    Basis eye=b.shift({.048f*i,.012f,.097f}).yaw(.319f*i).roll(i*.106f);
    globe(eye,O,{.035f,.017f,.015f},soot,14,7);
    globe(eye,{0,.001f,.009f},{.026f,.008f*(1.f-.68f*strain),.011f},pale,14,7);
    globe(eye,{.006f*side,.003f,.019f},{.008f,.009f,.004f},schwarz,10,7);
    beam(eye.at(-.039f*i,.017f,.015f),eye.at(.039f*i,.031f,0),.014f,.015f,soot,eye.y);
    bow(b.at(i*.016f,-.039f,.133f),b.at(i*.04f,-.05f,.117f),b.at(i*.052f,-.071f,.099f),b.at(i*.058f,-.094f,.088f),.004f,.001f,suit,7,4);
  }
  loft(b.shift({0,0,.111f}),{{-.046f,.021f,.013f,.016f},{-.033f,.025f,.018f,.029f},{-.013f,.018f,.018f,.023f},{.045f,.012f,.014f,.002f}},skin,10);
  globe(b,{0,-.079f,.112f},{.043f,.006f+.008f*strain,.009f},soot,14,8);
  if(side==1)globe(b,{0,-.065f,.108f},{.054f,.013f,.014f},strap,14,8);
  Basis f=b.shift({0,.074f,0}).pitch(.133f).roll(-.09f*side);
  disc(f.p,f.y,.121f,.033f,soot,28);
  globe(f,{0,.039f,.011f},{.154f,.069f,.154f},side<0?salt:suit,25,13);
  globe(f,{0,-.011f,.093f},{.105f,.014f,.112f},soot,21,8);
  for(int j=-1;j<=1;j++){
   float a=.792f*j;
   bow(f.at(0,.108f,.02f),f.at(.095f*sn(a),.106f,.02f+.096f*cs(a)),f.at(.155f*sn(a),.069f,.014f+.16f*cs(a)),f.at(.148f*sn(a),.031f,.012f+.146f*cs(a)),.002f,.004f,strap,8,4);
  }
 }
 void grip(V p,V d,V n,int s){
   Basis b=along(p,p+d,n);
   globe(b,{0,0,-.033f},{.048f,.074f,.037f},glove,13,9);
   for(int i=0;i<4;i++){
    V a=b.at(.027f*s,(i-1.5f)*.033f,-.029f);
    V z=b.z*.074f;
    bow(a,a+b.x*.034f*s+z*.23f,a+z+b.x*.019f*s,a+z-b.x*.041f*s,.019f,.015f,glove,8,6);
   }
   bow(b.at(-.026f*s,.021f,-.047f),b.at(-.059f*s,.066f,-.014f),b.at(-.051f*s,.065f,.018f),b.at(-.016f*s,.059f,.042f),.023f,.017f,glove,7,7);
 }
 void handline(V a,V b,V wrist,V elbowDir,float){
   V e=hinge(a,wrist,.351f,.329f,elbowDir);
   Basis shoulder=along(a,e,Z),fore=along(e,wrist,Z);
   float l=len(e-a),r=len(wrist-e);
   loft(shoulder,{{-.071f,.047f,.061f},{-.044f,.091f,.094f},{.031f,.109f,.112f},{.116f,.097f,.096f},{l*.571f,.086f,.088f},{l*.655f,.095f,.092f},{l*.687f,.078f,.086f},{l-.043f,.087f,.069f},{l+.018f,.073f,.073f}},suit,14);
   ball(e,.081f,suit,14,9);
   loft(fore,{{-.034f,.064f,.071f},{0,.081f,.081f},{r*.18f,.091f,.088f},{r*.31f,.08f,.078f},{r*.42f,.083f,.082f},{r*.53f,.073f,.072f},{r*.65f,.077f,.078f},{r*.801f,.064f,.067f},{r,.059f,.062f}},suit,14);
   disc(fore.at(0,r-.044f),fore.y,.073f,.084f,strap,15);
   disc(fore.at(0,r-.073f),fore.y,.074f,.009f,pale,15);
   tube(wrist,b,.057f,.061f,glove,12);
 }
 void worker(int s,V socket){
   float phase=s>0?-4.f:0.f;
   float follow=ease(94,124,t+3.f*s);
   float duck=gauss((t-112-6*s)/7.63f);
   float pull=(.5f+.5f*cs(.228f*(t+phase)))*(1.f-relax)+.319f*duck;
   float strain=(1-relax)*(.49f+.51f*pull);
   float x=2.312f+.109f*pull;
   V pelvis={s*x,.914f-.154f*pull+.042f*relax,1.049f+s*.073f};
   Basis actor=base(pelvis).yaw(-s*1.203f);
   Basis chest=actor.pitch(-.071f-.33f*pull+.131f*relax);
   Ink coat=s>0?suit:salt;
   loft(chest,{{-.095f,.154f,.127f},{0,.19f,.146f},{.107f,.173f,.126f},{.229f,.189f,.136f},{.238f,.18f,.132f},{.269f,.199f,.151f},{.406f,.227f,.169f},{.494f,.217f,.148f},{.532f,.161f,.095f},{.553f,.086f,.073f}},coat,22,.823f);
   loft(chest,{{.034f,.202f,.154f},{.093f,.197f,.149f}},strap,22,.802f);
   box(chest,{0,.062f,.153f},{.076f,.055f,.020f},pale);
   tube(chest.at(0,.499f,0),chest.at(0,.67f,.041f),.084f,.072f,skin,18);
   for(int i:{-1,1}){
     wire({chest.at(.101f*i,.093f,.127f),chest.at(.134f*i,.343f,.133f),chest.at(.128f*i,.466f,.121f),chest.at(.126f*i,.536f,.018f),chest.at(.132f*i,.496f,-.098f),chest.at(.103f*i,.135f,-.129f)},.022f,strap,14,8);
     box(chest,{i*.125f,.375f,.148f},{.042f,.038f,.013f},pale);
     tri(chest.at(0,.438f,.176f),chest.at(.129f*i,.525f,.084f),chest.at(.117f*i,.433f,.165f),pale);
     V ankle=actor.at(.188f*i,-pelvis.y+.089f,-.038f+.389f*i*s)-X*(.109f*pull*s);
     V hip=actor.at(i*.125f,-.05f,0);
     V knee=hinge(hip,ankle,.448f,.447f,actor.z+actor.x*.519f*i);
     Basis top=along(hip,knee,actor.x),bot=along(knee,ankle,actor.x);
     float h=len(knee-hip),k=len(ankle-knee);
     loft(top,{{-.057f,.101f,.084f},{.027f,.133f,.116f},{.199f,.123f,.112f},{h-.096f,.092f,.094f},{h-.061f,.104f,.107f},{h,.093f,.099f},{h+.044f,.082f,.074f}},soot,16);
     loft(bot,{{-.056f,.074f,.077f},{0,.099f,.094f},{.104f,.107f,.092f},{.168f,.091f,.088f},{k-.147f,.072f,.067f},{k-.114f,.079f,.079f},{k-.082f,.072f,.067f},{k,.078f,.072f}},soot,14);
     Basis shoe={ankle,actor.x,Y,actor.z};
     rounded(shoe.shift({0,-.063f,.052f}),{.185f,.054f,.321f},.018f,schwarz,1);
     globe(shoe,{0,-.01f,.069f},{.093f,.078f,.168f},strap,16,8);
     disc(ankle+Y*.046f,Y,.093f,.112f,strap,14);
   }
   Basis head=chest.shift({0,.683f,.056f}).yaw(s*.195f-.475f*ease(84,107,t)+1.041f*follow).pitch(-.48f-.388f*ease(73,113,t)+.376f*pull);
   cap(head,strain,s);
   V centre=chest.at(.046f*s,.392f-.221f*relax,.507f-.134f*pull-.033f*relax);
   V dir=unit(socket-centre),across=unit(cross(dir,chest.x));
   float slack=.493f*relax+.016f;
   // Haul in pairs. The free section slackens as soon as the casting lands.
   V tail=centre-dir*.253f;
   rod(tail,centre+dir*.142f,.018f,coal,9);
   V a=centre+dir*.142f;
   bow(a,mix(a,socket,.33f)-Y*slack,mix(a,socket,.66f)-Y*slack,socket,.018f,.018f,schwarz,16,7);
   bow(tail,tail-dir*.386f-Y*.064f,tail-X*s*.142f-Y*.226f,tail+X*s*.394f-Y*.657f,.019f,.018f,coal,12,7);
   for(int i:{-1,1}){
    V p=centre+dir*(.122f*i*s),anchor=chest.at(.210f*i,.469f,.002f),w=p+unit(anchor-p)*.095f;
    handline(anchor,p,w,chest.x*i-.677f*Y,s);
    grip(p,dir,across,i);
   }
 }
 void girder(V a,V b,V z,float width,float depth,Ink c,Ink web,bool bolts=true){
    V d=unit(b-a),u=unit(cross(z,d)),p=.5f*(a+b),axis=.5f*(b-a);
    block(p,axis,u*width*.45f,z*(depth*.326f),web);
    for(int s:{-1,1})block(p+u*(width*.427f*s),axis,u*(width*.073f),z*depth*.5f,c);
    if(bolts){
     int n=max(3,int(len(b-a)/.213f));
     for(int i=0;i<=n;i++)for(int s:{-1,1}){
      V pad=mix(a,b,(i+.35f)/(n+.7f))+u*(s*width*.24f)+z*depth*.334f;
      disc(pad,z,width*.044f,.035f,Ink(0x85817a,rivets),8);
     }
    }
 }
 void makeLetter(){
   // Centerline and six tips are mechanically identical in both variants.
   Basis b=letter;
   auto p=[&](float x,float y,float z=0.f){return b.at(x,y,z);};
   if(!control){
     girder(p(0,-1.52f),p(0,1.52f),b.z,.367f,.363f,schwarz,coal);
     for(int s:{-1,1})for(int k:{-1,1}){
       V root=p(.157f*s,.003f*k),tip=p(1.409f*s,1.471f*k);
       girder(root,tip,b.z,.331f,.345f,schwarz,coal);
       girder(p(0,0,.004f),p(s*.317f,0,.004f),b.z,.263f,.356f,coal,schwarz,false);
     }
     disc(p(0,0,.174f),b.z,.286f,.046f,pitch,24);
     disc(p(0,0,.203f),b.z,.217f,.035f,schwarz,22);
     for(int j=0;j<8;j++)disc(p(0,0,.247f)+b.dir(xy(tau*j/8))*.184f,b.z,.024f,.025f,salt,10);
   }else{
     for(int s:{-1,1}){
       girder(p(1.409f*s,-1.52f),p(1.409f*s,1.52f),b.z,.242f,.319f,schwarz,coal);
       girder(p(-1.409f,1.392f*s),p(1.409f,1.392f*s),b.z,.214f,.303f,schwarz,coal);
     }
     for(int i=-2;i<=2;i++)girder(p(i*.463f,-1.32f),p(i*.463f,1.32f),b.z,.141f,.202f,schwarz,coal);
     for(int i=-2;i<=2;i++)girder(p(-1.321f,i*.462f,.073f),p(1.321f,i*.462f,.073f),b.z,.138f,.201f,schwarz,coal);
   }
   for(int s:{-1,0,1})for(int j:{-1,1}){
     box(b,{1.411f*s,j*1.48f,0},{.477f,.131f,.434f},coal);
     box(b,{1.411f*s,j*1.489f,.224f},{.336f,.068f,.023f},rail);
     for(int k:{-1,1})disc(p(1.411f*s+.121f*k,j*1.491f,.246f),b.z,.026f,.028f,pale,9);
   }
   for(int s:{-1,1}){
    V v=control?p(s*1.407f,-.76f,.21f):p(s*.859f,-.849f,.21f);
    disc(v,b.z,.104f,.081f,rail);disc(v+b.z*.051f,b.z,.068f,.033f,schwarz,18);
    pin[(s+1)/2]=v+b.z*.066f;
   }
 }
 void derrick(){
   V apex=letter.at(.087f*sn(t*.095f),2.019f-.213f*relax+3.521f*release,.84f);
   for(int i:{-1,1}){
     V p=letter.at(i*1.409f,1.501f,.249f);
     V a=apex+letter.x*(i*.068f)-Y*.19f;
     a.y-=release*.064f;
     p+=letter.z*.493f*release+Y*3.384f*release;
     float sag=.517f*relax-.413f*release;
     bow(p,mix(p,a,.333f)-Y*sag,mix(p,a,.666f)-Y*sag,a,.019f,.019f,coal,22,7);
     torus(p,letter.x,letter.y,.073f,.016f,rail,14,6);
     rod(apex+X*i*.111f,apex+X*i*.115f+Y*7,.022f,coal);
   }
   torus(apex-Y*.104f,X,Y,.14f,.039f,coal,21,9,-pi*.053f,pi*1.62f);
   rounded(base(apex+Y*.135f),{.42f,.388f,.233f},.078f,coal,2);
   disc(apex+V(0,.157f,.112f),Z,.121f,.039f,red,20);
   disc(apex+V(0,.157f,.133f),Z,.051f,.049f,pale,14);
 }
 void span(){
   for(int s:{-1,1}){
     float x=s*1.414f;
     // Wedge forms and high-tension diagonals are physical truss flanges, not printed outlines.
     girder({x,.021f,-.371f},{s*4.476f,3.372f,-.371f},Z,.392f,.483f,red,rust);
     girder({s*3.263f,.014f,-.326f},{s*1.748f,3.235f,-.326f},Z,.136f,.141f,rust,red,false);
     girder({s*4.176f,3.322f,-.477f},{s*7.65f,-1.021f,-.477f},Z,.621f,.483f,red,rust,false);
     girder({s*4.476f,-2.f,-1.068f},{s*4.476f,5.971f,-1.068f},Z,.209f,.397f,schwarz,coal,false);
     girder({s*4.064f,-.829f,.523f},{s*4.31f,6.52f,.523f},Z,.177f,.185f,red,red,false);
     for(int j=0;j<4;j++){
       V a(s*4.22f,6.23f-.109f*j,.561f),b(s*(2.32f-.537f*j),3.26f,-.29f);
       rod(a,b,.019f-.002f*j,coal,7);
     }
     box({s*2.584f,-.071f,1.005f},{3.067f,.142f,1.083f},red);
     girder({s*2.183f,-2.f,1.546f},{s*3.91f,-.118f,1.546f},Z,.221f,.201f,schwarz,coal,false);
     box({s*2.531f,-.173f,1.487f},{3.127f,.189f,.184f},rust);
   }
   girder({-8,-.113f,-.29f},{8,-.113f,-.29f},Z,.267f,.793f,red,rust);
   for(int i=-1;i<=1;i++){
     float x=1.414f*i;
     box({x,.059f,-.05f},{.591f,.088f,.748f},rust);
     box({x,.018f,.126f},{.498f,.163f,.601f},red);
     box({x,3.261f+load,-.178f},{.553f,.108f,.819f},red);
   }
   girder({-8,3.327f+load,-.457f},{8,3.327f+load,-.457f},Z,.211f,.416f,red,rust);
   box({0,3.402f+load,-.71f},{17,.077f,1.066f},coal);
   for(int i=-20;i<=20;i++)box({.367f*i,3.437f+load,-.76f},{.14f,.09f,1.086f},pitch);
   for(float z:{-.379f,-1.107f})box({0,3.49f+load,z},{18,.082f,.067f},coal);
 }
 void train(){
   if(engine<-7.93f)return;
   // Driving cranks follow the distance travelled along the new rail.
   for(int car=0;car<4;car++){
    float x=engine-4.023f*car;
    if(x<-7.85f||x>11)continue;
    float y=3.532f+load;
    Basis f=base({x,y,-.741f});
    box(f,{-1.93f,.491f,0},{3.91f,.232f,.972f},soot);
    box(f,{-1.921f,.587f,.53f},{3.911f,.104f,.123f},pale);
    for(float k:{-.411f,-1.161f,-2.773f,-3.489f}){
     V p=f.at(k,.245f,.449f);float spin=-engine/.245f;
     disc(p,Z,.246f,.119f,schwarz,23);
     ring(p+Z*.067f,X,Y,.19f,.209f,0,tau,.021f,pale,22);
     for(int i=0;i<6;i++){
      V d=xy(spin+pi*i/6)*.188f;
      rod(p+Z*.062f-d,p+Z*.062f+d,.014f,salt,5);
     }
     disc(p+Z*.119f,Z,.077f,.066f,coal,12);
    }
    if(!car){
      V crank=xy(-engine/.245f)*.114f;
      rod(f.at(-.401f,.241f,.611f)+crank,f.at(-3.5f,.241f,.611f)+crank,.035f,pale,7);
      V nose=f.at(-.113f,1.013f,0);
      rod(nose,nose-X*2.436f,.426f,soot,32);
      for(int i=0;i<6;i++)disc(nose-X*(.1f+.389f*i),X,.438f,.049f,strap,27);
      disc(nose+X*.03f,X,.362f,.056f,rail,32);
      disc(nose+X*.074f,X,.279f,.066f,coal,28);
      disc(nose+X*.147f,X,.159f,.089f,light,24);
      tube(f.at(-.629f,1.31f),f.at(-.629f,1.923f),.126f,.184f,soot,18);
      disc(f.at(-.629f,1.876f),Y,.216f,.076f,schwarz,18);
      for(int j=0;j<2;j++)globe(f,{-1.364f-j*.518f,1.436f,0},{.167f,.211f,.164f},rail,16,10);
      box(f,{-3.054f,1.171f,0},{1.451f,1.019f,1.083f},soot);
      for(int i=0;i<3;i++)box(f,{-2.629f-.422f*i,1.372f,.566f},{.365f,.429f,.046f},light);
      box(f,{-3.04f,1.739f,0},{1.731f,.128f,1.26f},coal);
      for(int j=0;j<9;j++)rod(f.at(.253f,.221f,-.481f+.12f*j),f.at(.039f,.592f,-.411f+.102f*j),.017f,rail,6);
    }else{
      box(f,{-1.927f,1.079f,0},{3.796f,.948f,1.03f},strap);
      for(int i=0;i<12;i++)box(f,{-.13f-.322f*i,1.076f,.54f},{.061f,.959f,.067f},rail);
      for(int i=0;i<3;i++){
       V p=f.at(-.209f-i*1.202f,1.51f,.614f),q=f.at(-1.341f-i*1.202f,.66f,.614f);
       beam(p,q,.064f,.068f,salt,Z);
      }
      box(f,{-1.927f,1.553f,0},{3.842f,.091f,1.087f},coal);
    }
   }
 }
 Iron(float f):t(f){
   lower=ease(1,74,t);relax=ease(72,85,t);release=ease(84,105,t);
   float r=pos(t-69.f);jolt=sn(r*.986f)*expf(-r*.158f);
   swivel=(.637f*cs(t*.084f)+.061f)*ease(69,14,t);
   roll=.231f*cs(t*.128f)*ease(70,2,t)+.014f*jolt;
   engine=-8.051f+pos(t-82)*.281f;
   float trainPress=pulse(t,103,110,119,132);
   load=-.022f*trainPress+.009f*sn(engine*9.f)*ease(88,107,t);
   V p={.291f*sn(t*.098f)*ease(70,13,t)+.017f*jolt,1.651f+.632f*(1-ease(12,70,t))+.074f*fabsf(jolt)+.63f*load,.796f*(1-lower)+1.175f*fabsf(sn(swivel))+.023f*jolt};
   letter=base(p).yaw(swivel).roll(roll);span();makeLetter();derrick();train();
   worker(-1,pin[0]);worker(1,pin[1]);
   float recede=ease(0,79,t),pan=ease(77,127,t);
   V target={-.089f+.089f*recede+.117f*pan,2.052f-.364f*recede+.587f*pan+.028f*jolt,.271f-.194f*pan};
   float angle=-.267f+.427f*recede+.218f*pan;
   float d=7.078f+.503f*recede+1.712f*pan;
   V eye=target+V(sn(angle)*d,-1.181f-.392f*pan,cs(angle)*d);
   cam.look(eye,target,56.31f+5.014f*recede+1.553f*pan,.311f+.076f*pan-.063f*recede);
   sun={unit(V(-.581f,1.061f,.714f)),{0,1.63f,.61f},10.83f,1784,.009f};aoSize=.114f;
 }
 V sky(V d)const{return rgb(0xefdcb6)*(1.f+.032f*d.y);}
 V surface(const Pixel&a,const Raster&)const{
   V n=a.n,v=-a.ray,c=a.ink.color;
   int m=a.ink.mat;
   float l=a.l*pos(a.nd);
   float edge=pow4(1-a.nv),spec=pow16(pos(dot(n,unit(v+sun.dir))));
   if(m==orange){
    return c*(.819f+.317f*l+.114f*n.y)*(1-.228f*a.ao)+V(.136f,.083f,.033f)*spec*a.l;
   }
   if(m==carbon){
     float k=.052f*l+.067f*edge;
     return c*(.651f+.329f*l)+V(k);
   }
   if(m==paper)return rgb(0xfff0c9);
   float light=lum(c)*(.53f+.146f*n.y+.92f*l+.29f*pos(dot(n,V(.92f,.23f,-.29f))));
   light+=spec*.249f+a.nv*.019f+.136f*edge;
   if(m==tin)light+=.147f*gauss((reflect(a.ray,n).y-.18f)*6.f);
   if(m==rivets)light+=.161f;
   light*=1.f-a.ao*.47f;
   float contrast=sat(1.312f*light-.128f);
   return mix(rgb(0x111115),rgb(0xf3e6ce),contrast);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V &c=f.at(x,y);float value=lum(c);float stock=.032f*noise(x*.031f,y*.032f)+.027f*noise(x*.201f,y*.223f);
    float grain=.067f*signedf(x,y);
    if(c.x-c.y<.129f&&value>.07f&&value<.882f){
      float dot=cs(1.982f*x+.74f*y)*cs(1.982f*y-.74f*x);
      c+=V((.079f*dot+grain)*4*value*(1-value));
    }
    c+=V(stock*.621f+grain*.458f);
   }
   return f;
 }
};
}
