// Under the Iris. Bent iron, opalescent tracery and a rainy entrance stair.
#pragma once
#include "mirror.hpp"
#include "rider.hpp"
namespace Iris{
enum {matt,oxide,leafmetal,opal,amber,bulb,stone,ground,coat,satin,faces,iris,iron,water,rain,tile,shutters,windows};
const Ink verd(0x156359,oxide),ironGreen(0x103e3b,oxide),black(0x172330,iron),edge(0x35524c,oxide),
 gold(0xc98c3e,leafmetal),mint(0x8ad9c3,opal),glass(0x61cbb3,opal),cream(0xffdfa2,amber),light(0xffb242,bulb),
 wine(0x7f1728,satin),plum(0x351b32,satin),ochre(0xe45122,coat),skin(0xfab38d,faces),lip(0x97242a,faces),
 hair(0x341928,satin),pearl(0xffefcc,faces),eye(0x111726,iris),wall(0x626572,stone),dark(0x1a2838,matt),
 stepstone(0x46615f,tile),aqua(0x95dce7,water),mist(0xbfe2ec,rain);
struct Study:Mirror{
 float t,gust,flip,grow,open,stream,nod;
 V outlet,impact,bulbs[3];Frame far{1,1};bool outside=true;
 Basis rib;
 void passenger(){
   auto q=[&](Pts p){return cue(t,p);};
   float tilt=q({{0,.033f},{15,.194f},{25,-.23f},{36,-.103f},{51,.068f},{77,-.144f},{102,-.081f},{126,.044f},{143,-.047f}});
   float bend=.108f*gust+.07f*gauss((t-34)/6.f);
   V hip={-.283f+.021f*gust,.89f-bend,.062f};
   Basis b=base(hip).yaw(.207f+.157f*sn(t*.064f)).roll(tilt);
   // Two heeled boots stay on the same flagstone through the gust.
   for(int i:{-1,1}){
    V ankle={-.29f+i*.133f,.103f,.117f+i*.104f};V knee=hinge(hip+b.x*i*.091f,ankle,.431f,.423f,Z+X*.119f*i);
    Basis foot=base(ankle).yaw(.427f+i*.222f);
    globe(foot,{0,-.047f,.062f},{.072f,.047f,.144f},plum,18,10);
    box(foot,{0,-.073f,-.029f},{.076f,.056f,.066f},eye);
    Basis boot=along(ankle,knee,b.z);
    loft(boot,{{-.052f,.06f,.078f,.02f},{.03f,.046f,.048f},{.102f,.041f,.047f},{.211f,.057f,.068f},{.26f,.064f,.076f}},plum,16);
    disc(boot.at(0,.23f),boot.y,.071f,.023f,black,16);
    tube(ankle+boot.y*.224f,knee,.053f,.069f,hair,14);
    tube(knee,hip+b.x*.11f*i,.072f,.098f,plum,14);
   }
   // The cloth hem streams away from the wind while the shoulders brace.
   auto skirt=[&](float u,float v){
      float a=u*tau,r=.177f+v*(.17f+.023f*sn(a*11+.3f*t)+.024f*sn(a*4.f-.11f*t));
      float lobe=ease(.111f,.591f,v);
      V p=V((r+.021f*lobe)*cs(a),.157f-v*(.732f-bend)+.026f*v*sn(a*3.f+t*.174f),r*.841f*sn(a));
      p+=V(.054f*gust*sq(v),0,(.129f+.061f*gust)*lobe*(1.f+.26f*sn(a)));
      return mix(b.at(p),hip+p,ease(0,.424f,v));
   };
   mesh(76,12,skirt,ochre,true,true);
   trail([&](float u){return skirt(u,.973f);},[](float){return .009f;},wine,76,5);
   loft(b,{{-.021f,.171f,.144f},{.132f,.145f,.119f},{.23f,.162f,.138f},{.329f,.189f,.147f,.014f},{.42f,.196f,.127f,.011f},{.482f,.19f,.091f},{.515f,.108f,.079f}},ochre,30);
   disc(b.at(0,.131f),b.y,.152f,.054f,wine);
   box(b,{0,.134f,.152f},{.087f,.055f,.016f},gold);
   for(int i:{-1,1})for(int j=0;j<3;j++)ball(b.at(i*.072f,.206f+.069f*j,.133f+.012f*j),.014f,gold,11,7);
   tube(b.at(0,.459f),b.at(0,.605f,.017f),.073f,.061f,skin,18);
   torus(b.at(0,.496f),b.x,b.z,.137f,.058f,wine,36,11);
   torus(b.at(0,.526f),b.x,b.z,.121f,.042f,plum,36,10);
   for(int i=0;i<2;i++)mesh(12,3,[&](float u,float v){
    V p=b.at(.112f+u*(.351f+.237f*gust),.496f+.093f*sn(6*u+t*.163f)*u-.219f*u*(1-gust)-v*.067f,-.041f-i*.046f);
    return p+Z*.035f*sn(u*9.f+v+t*.096f);
   },i?wine:plum);
   Basis head=b.shift({0,.676f,.032f}).yaw(q({{0,-.364f},{24,-.76f},{37,-.493f},{59,.561f},{83,.147f},{106,-.544f},{143,-.766f}})).pitch(nod).roll(-.116f*sn(t*.132f));
   Actress actor{*this,skin,lip,hair,eye,pearl,plum};
   actor.face(head,.924f*(gauss((t-22)/3.f)+gauss((t-43)/1.2f)+gauss((t-113)/1.41f)),sn(t*.041f),-nod*1.66f,.171f+open*.81f);
   globe(head,{0,.078f,-.028f},{.157f,.149f,.158f},plum,26,16);
   Basis cap=head.shift({0,.075f,.013f}).roll(-.168f);
   disc(cap.p,cap.y,.204f,.022f,wine,38);
   disc(cap.at(0,.034f),cap.y,.164f,.046f,ochre,32);
   for(int i=0;i<5;i++)globe(cap.roll(i*tau/5),{.029f,.029f,.166f},{.024f,.013f,.015f},gold,12,8);
   V grip=b.at(-.298f-.184f*flip,.393f-.229f*open,.26f);
   V right=b.at(.279f+.18f*grow,.128f+.263f*gust+.074f*open,.168f);
   float roll=q({{0,-.186f},{12,-.124f},{21,.291f},{30,1.212f},{40,1.339f},{54,1.184f},{86,1.683f},{101,1.853f},{143,1.849f}});
   Basis u=base(grip).roll(roll).pitch(.083f-.34f*flip);
   for(int i:{-1,1}){
    V shoulder=b.at(i*.188f,.439f,.007f),wrist=(i<0?grip+X*.052f-Z*.062f:right);
    V elbow=hinge(shoulder,wrist,.291f,.26f,b.x*.449f*i-Y+.197f*Z);
    Basis upper=along(shoulder,elbow),lower=along(elbow,wrist);
    float l=len(shoulder-elbow),h=len(elbow-wrist);
    loft(upper,{{-.051f,.05f,.058f},{0,.091f,.089f},{l*.281f,.096f,.083f},{l*.727f,.073f,.071f},{l,.076f,.072f},{l+.033f,.065f,.066f}},ochre,17);
    ball(elbow,.076f,ochre,16,9);
    tube(elbow,wrist,.071f,.056f,ochre,18);
    disc(lower.at(0,h-.041f),lower.y,.071f,.081f,wine,18);
    if(i<0)actor.hand(wrist,-X+Z*.581f,u.y,plum,1.f);
    else actor.hand(wrist,X+Y*(.54f*gust-.381f)+Z*.22f,-Y,plum,.23f+.493f*gust);
   }
   // Rib lengths survive inversion. Alternating seams sag between radial stays.
   V summit=u.at(0,.829f);
   rod(u.at(0,-.107f),u.at(0,.932f),.013f,gold,13);
   torus(u.at(.069f,-.107f),u.x,u.y,.069f,.017f,wine,19,8,pi,2.16f*pi);
   float lift=mix(-.314f,.472f,flip),R=sqrtf(.674f*.674f-lift*lift);
   auto fabric=[&](float a,float v){
     float r=R*v*(1+.026f*sn(11*a+.091f*t)*gust);
     float y=lift*(.281f*v+.719f*sq(v))+.024f*sq(v)*(cs(10*a)-1);
     return summit+u.dir({r*cs(a),y,r*sn(a)});
   };
   for(int i=0;i<10;i++){
     float a=tau*i/10;
     mesh(9,9,[&](float x,float y){return fabric(a+x*tau/10,y);},i%2?wine:Ink(0x521936,satin));
     trail([&](float v){return fabric(a,v);},[](float){return .006f;},gold,12,6);
     trail([&](float x){return fabric(a+x*tau/10,1);},[](float){return .006f;},gold,10,6);
     rod(u.at(0,.593f),fabric(a,.501f),.005f,gold,6);
     ball(fabric(a,1),.012f,gold,8,5);
   }
 }
 void lampstand(V p,float size){
   Basis a=base(p);
   auto at=[&](float x,float y,float z){return p+V(x,y,z)*size;};
   for(int s:{-1,1}){
    bow(at(0,-.43f,0),at(.08f*s,-.12f,0),at(.36f*s,-.24f,0),at(.246f*s,.041f,0),.027f*size,.011f*size,verd,20,8);
    bow(at(.246f*s,.041f,0),at(.182f*s,.181f,0),at(.131f*s,.033f,0),at(.223f*s,.061f,0),.012f*size,.004f*size,gold,12,6);
   }
   for(int i=0;i<7;i++){
    Basis f=a.yaw(i*tau/7);
    mesh(7,12,[&](float u,float v){
     float x=(.083f+.029f*sn(v*3.f))*sn(v*pi)*cs(u*pi);
     float z=.122f*sn(v*2.53f)+.043f*sn(u*pi)*sn(v*pi);
     return f.at(V(x,.478f*v-.171f+.029f*cs(u*tau),z)*size);
    },i%2?cream:light);
    bow(f.at(0,-size*.21f),f.at(0,-.048f*size,.032f*size),f.at(0,.078f*size,.222f*size),f.at(0,.226f*size,.117f*size),.027f*size,.006f*size,ironGreen,11,6);
   }
   globe(a,O,{.111f*size,.211f*size,.118f*size},light,16,10);
   torus(p-Y*.16f*size,X,Z,.096f*size,.019f*size,gold,26,7);
 }
 void stair(){
   // Along the entrance, reverse curves and their leaves grow directly out of the rails.
   for(int k:{-1,1}){
     float x=k*1.218f;
     Basis b=base({x,0,-.563f});
     loft(b,{{0,.137f,.126f},{.055f,.148f,.142f},{.077f,.128f,.128f},{.17f,.121f,.108f},{.228f,.071f,.073f},{.329f,.048f,.048f},{.441f,.046f,.046f},{.743f,.073f,.061f},{.89f,.062f,.062f},{1.11f,.035f,.039f}},verd,20);
     for(float y:{.039f,.154f,.783f,.932f})disc(b.at(0,y),Y,y<.4f?.142f:.072f,.022f,gold,22);
     V root=b.at(0,.779f);
     bow(root,b.at(0,1.284f,.079f),b.at(0,1.164f,-.871f),b.at(0,.54f,-2.11f),.048f,.042f,ironGreen,24,12);
     for(int j=0;j<5;j++){
      float z=-.351f-.391f*j;
      V a=b.at(0,-.091f+.201f*z,z);
      V c=b.at(0,1.041f+.201f*z,z-.157f);
      bow(a,a+Z*.181f+Y*.409f,c-Z*.298f-Y*.136f,c,.027f,.014f,verd,16,6);
     }
     V curb=b.at(0,0,-1.408f);
     box(curb,{.366f,.263f,2.926f},stepstone);
   }
   for(int j=0;j<12;j++){
     float y=-.147f*j,z=-.793f-j*.264f;
     box({0,y-.103f,z},{2.388f,.211f,.279f},stepstone);
     box({0,y-.011f,z+.142f},{2.388f,.022f,.041f},j%3==1?light:gold);
   }
   // Warm faience and paired lanterns across a cool, receding street.
   box({0,-.641f,-3.941f},{3.384f,1.832f,.184f},stepstone);
   for(int j=0;j<6;j++){
     for(int s:{-1,1}){
      float x=s*1.395f,z=-1.372f-.451f*j;
      box({x,.316f,z},{.182f,1.296f,.452f},stepstone);
      box({x,.839f,z},{.224f,.165f,.452f},verd);
      if(j%2==0)box({x-s*.103f,.117f,z},{.036f,.437f,.143f},light);
     }
   }
   for(int j=-3;j<=3;j++){
    box({j*.387f,.378f,-3.722f},{.374f,.631f,.168f},stepstone);
    box({j*.387f,.713f,-3.722f},{.374f,.048f,.218f},gold);
   }
   for(int i=0;i<3;i++){
     float x=i==0?-4.036f:i==1?1.998f:6.669f;
     float y=i==0?2.072f:i==1?1.85f:2.241f;
     float z=i==0?-1.424f:i==1?-.645f:-3.27f;
     V a={x,0,z},p={x,y,z};
     float s=i==1?1.14f:.901f;
     bulbs[i]=p;
     tube(a,p-Y*.177f,.082f,.034f,verd,15);
     for(int k=0;k<3;k++)disc(a+Y*(.062f+.139f*k),Y,.142f-.025f*k,.11f,ironGreen,18);
     lampstand(p,s);
   }
   for(int side:{-1,1}){
    V a=bulbs[side<0?0:1]-Y*.253f,b=V(1.212f*side,.799f,-.551f);
    bow(a,a-Y*.826f+X*.431f*side,b+Y*.636f+X*.272f*side,b,.048f,.029f,verd,22,9);
    bow(a,a-Y*.792f-X*.424f*side,b+X*.942f*side-Y*.073f,b,.019f,.024f,gold,23,7);
    for(int j=0;j<3;j++){
     V stem=mix(a,b,j*.206f+.193f);
     float r=.132f-.018f*j;
     trail([&](float u){return stem+xy(u*5.998f)*r*(1-u*.712f);},[&](float u){return .019f-u*.011f;},verd,24,6);
     bow(stem+X*r,stem+X*r+Y*.177f,b+X*.382f*side,b,.013f,.027f,verd,15,7);
    }
   }
 }
 void distance(){
   // Recessed shopfronts, fire escapes and curved mullions in blue rain.
   for(int i=-4;i<=4;i++){
    float x=2.336f*i+.391f,z=-5.482f-.972f*randf(i);
    V c={x,2.931f,z};
    box(c,{2.423f,6.091f,.521f},Ink(i%3==1?0x214859:0x263648,shutters));
    for(int j=0;j<3;j++){
     V pane={x,1.041f+2.081f*j,z+.262f};
     box(pane,{1.603f,1.411f,.147f},dark);
     for(int k=-1;k<=1;k++){
       V a=pane+X*.481f*k+Z*.091f;
       Ink lit(randf(i+j*84,k)>.52f?0x985644:0x213f52,windows);
       box(a,{.396f,1.261f,.079f},lit);
       box(a+Y*.261f+Z*.049f,{.411f,.059f,.049f},dark);
       float b=.22f+.31f*randf(i+26*j,k);
       box(a+Y*(.622f-b*.49f)+Z*.061f,{.402f,b,.058f},Ink(0x223549,shutters));
     }
     V sill=pane-Y*.819f+Z*.217f;
     box(sill,{1.971f,.116f,.387f},wall);
     rod(sill+V(-.91f,.437f,.194f),sill+V(.91f,.437f,.194f),.024f,ironGreen,6);
     for(int k=-4;k<=4;k++){
      V p=sill+V(k*.206f,0,.191f);
      bow(p,p+X*.106f+Y*.276f,p-X*.093f+Y*.294f,p+Y*.438f,.016f,.014f,black,7,5);
     }
     box(pane+Y*.806f+Z*.191f,{1.917f,.107f,.244f},wall);
     box(pane+X*1.052f,{.189f,2.331f,.372f},wall);
    }
   }
 }
 V pane(float u,float v)const{
   float a=fabsf(v),d=1.607f*v*open;
   float h=u*grow;
   V root={1.223f,.804f,-.553f};
   if(control){
    V post={1.216f,.804f+1.721f*grow,-.553f};
    return post+V(-3.299f*open*u,-.219f*u,1.563f*v*open+.346f*open);
   }
   V crown={.548f-.198f*a,2.796f-.11f*a,.083f+.477f*d};
   V end={-2.131f+.896f*sq(a),2.054f+.276f*a+.078f*cs(v*4*pi),.196f+d};
   V p=h<.51f?bez(root,V(1.718f,.959f,-.517f),V(.747f,2.552f,-.126f+.129f*d),crown,h/.51f):
    bez(crown,V(.299f-.118f*a,3.101f-.166f*a,.22f+.793f*d),V(-2.162f+.644f*a,2.902f-.386f*a,.211f+.996f*d),end,(h-.51f)/.49f);
   p.y-=.043f*sn(pi*u)*open*sq(sn(4*pi*v));
   return p;
 }
 void canopy(){
   if(grow<.008f){outlet={1.22f,.801f,-.552f};return;}
   if(control){
    V p=pane(0,0);rod({1.22f,.81f,-.552f},p,.072f,ironGreen,14);
    for(int j=0;j<6;j++){
     float v=j/3.f-1;
     quad(pane(0,v),pane(1,v),pane(1,v+.3334f),pane(0,v+.3334f),j%2?glass:mint);
     rod(pane(0,v),pane(1,v),.029f,verd,9);
    }
    for(int s:{0,1})rod(pane(s,-1),pane(s,1),.043f,ironGreen,11);
    outlet=pane(1,.681f);return;
   }
   // Delayed fan and solder network share a continuous two-cubic spine.
   for(int j=-4;j<4;j++){
    float v=j*.25f;
    mesh(25,7,[&](float u,float w){return pane(u,v+.25f*w);},j%2?glass:mint);
    // Elongated teardrops form a second flower inside each vault.
    for(int s:{-1,1}){
     auto line=[&](float u){return pane(.45f+.519f*u,v+.125f+.094f*s*sn(pi*u)*(.46f+.57f*u))-Y*.012f;};
     mesh(21,4,[&](float u,float w){return mix(line(u),pane(.45f+.519f*u,v+.125f)-Y*.014f,w);},j%3?Ink(0xb6ecda,opal):Ink(0xffbe5d,amber));
     trail(line,[](float){return .008f;},gold,24,6);
    }
    trail([&](float u){return pane(.52f+.47f*u,v+.125f)-Y*.024f;},[](float u){return .003f+.004f*u;},verd,22,5);
   }
   for(int j=-4;j<=4;j++){
    float v=j*.25f;
    trail([&](float u){return pane(u,v);},[&](float u){return .018f+(1-u)*.036f+(abs(j)==4?.021f:0);},ironGreen,43,10);
    trail([&](float u){return pane(u,v)-Y*(.023f+.035f*(1-u))+(j==4?Z*.026f:V());},[](float u){return .002f+.007f*u;},gold,34,6);
   }
   for(float u:{.529f,.867f,.999f}){
    trail([&](float v){return pane(u,v*2-1);},[&](float){return u>.98f?.036f:.013f;},verd,43,8);
   }
   for(float v:{-1.f,1.f}){
    V a=pane(.146f,v),b=pane(.671f,v);
    bow(a,a-X*.714f*grow+Y*.319f*grow,b+X*.893f*grow-Y*.538f*grow,b,.041f,.027f,verd,33,10);
    V z=pane(.452f,v)-X*.136f*grow;
    bow(a,a-X*.331f*grow+Y*.361f*grow,z-X*.773f*grow-Y*.235f*grow,z,.027f,.022f,ironGreen,22,8);
    for(int j=0;j<2;j++){
     float f=j?.7f:1.f;
     V centre=z-X*.148f*grow-Y*.054f;
     trail([&](float u){return centre+xy(-.21f+u*1.63f*pi)*(.157f*grow*(1-.731f*u)*f);},[](float u){return .022f-.013f*u;},j?gold:verd,28,8);
    }
   }
   if(grow>.149f){
     // The lower brace rolls back on itself. Its nested brass inlay and pointed leaf pick up the crown.
     V a=pane(.172f,.94f),end=pane(.716f,.918f);
     V b=a+V(-1.079f,.131f,.139f)*grow,c=end+V(1.372f,-.829f,.065f)*grow;
     auto arc=[&](float u){return bez(a,b,c,end,u);};
     trail(arc,[](float u){return .051f-.031f*u;},verd,31,10);
     trail([&](float u){return arc(u)+Z*(.052f-.032f*u);},[](float){return .008f;},gold,29,6);
     V p=arc(.533f);
     float r=.237f*grow;
     V center=p-X*r;
     auto scroll=[&](float u){return center+xy(u*1.881f*pi)*r*(1-u*.73f);};
     trail(scroll,[](float u){return .029f-.017f*u;},gold,31,8);
     ball(scroll(1),.031f,cream,11,8);
     for(int j=0;j<4;j++){
       float k=.246f+j*.114f;
       V q=arc(k);
       V end=q+V(.143f+.027f*j,.148f+.031f*j,.042f)*grow;
       mesh(12,6,[&](float u,float v){return mix(q,end,u)+V(-.059f*cs(v*pi),.031f*cs(v*pi),.03f*sn(v*pi))*sn(pi*u)*grow;},j%2?glass:cream);
       rod(q,end,.004f,verd,5);
     }
   }
   V mouth=pane(1,.752f);
   outlet=mouth+V(-.069f,-.097f,.097f)*open;
   bow(mouth,mouth-X*.151f*open,outlet+Y*.14f*open,outlet,.054f,.035f,gold,13,9);
 }
 void weather(){
   for(int i=0;i<1551;i++){
     float z=randf(i,1)*5.82f-4.01f;
     float height=4.64f;
     float y=height*fract(randf(i,2)-t*(.041f+.016f*randf(i,0)));
     float x=7.64f*randf(i,3)-3.82f-(.071f+gust*.107f)*y;
     if((y<2.84f&&x>-.9f&&x<.34f&&z>-.615f&&z<.593f)||(y<2.69f&&x>1.11f-3.17f*grow&&x<1.22f&&fabsf(z)<1.45f*open))continue;
     V p={x,y,z};
     beam(p,p+V(.018f+gust*.041f,-.137f-.042f*randf(i,6),.006f),.0029f,.0022f,mist,cam.b.z);
   }
   V p=outlet;impact={p.x-.151f,0,p.z+.191f};
   float fall=ease(83,101,t);
   auto path=[&](float x){return mix(p,impact,x*x)+V(-.081f*x*(1-x),0,.104f*x*(1-x));};
   if(fall>.01f){
    for(int j=0;j<4;j++){
     trail([&](float u){
       float v=u*fall;
       return path(v)+V(.017f*sn(9*v-.143f*t+j*1.71f),0,.016f*cs(6*v-.171f*t+j*1.7f))*(.7f+v);
     },[&](float v){return (.022f+.005f*sn(v*22-t*.561f+j))*(1-.61f*v)*fall;},aqua,22,6);
    }
   }
   if(stream>0){
     for(int j=0;j<26;j++){
      float u=fract(t*(.093f+.064f*randf(j))+randf(j,44));
      V q=impact+xz(j*2.39996f)*(u*stream*(.272f+.33f*randf(j)))+Y*(.064f+.138f*randf(j,19))*stream*sn(pi*u);
      ball(q,{.008f,.019f,.008f},aqua,6,5);
     }
     for(int j=0;j<3;j++){
       float u=fract(.063f*t+j/3.f);
       torus(impact+Y*.009f,X,Z,(.072f+.286f*u)*stream,.007f*(1-u),aqua,42,5);
     }
   }
 }
 Study(float frame):t(frame){
   gust=pulse(t,6,22,25,47)+.131f*gauss((t-63)/9.1f);
   flip=ease(15,26,t);grow=ease(25,82,t);open=ease(39,86,t);stream=ease(100,114,t);
   nod=cue(t,{{0,.085f},{16,-.169f},{24,.172f},{36,.114f},{56,-.331f},{77,-.431f},{98,-.244f},{117,.13f},{138,.218f}});
   float arc=ease(0,108,t),follow=ease(96,143,t),wide=ease(2,54,t);
   V focus={-.146f-.222f*follow,1.154f+.378f*wide-.127f*follow,.049f+.221f*follow};
   float theta=-.303f+.453f*arc;
   float d=4.542f+1.974f*wide-.247f*follow;
   cam.look(focus+V(sn(theta)*d,.087f-.614f*wide+.463f*follow,cs(theta)*d),focus,53.471f+3.629f*wide);
   sun={unit(V(-.51f,1.16f,.813f)),{-.23f,1.51f,-.391f},6.771f,1712,.004f};
   aoSize=.06f;distance();
 }
 V sky(V ray)const{
    if(outside||inMirror)return rgb(0x24394a);
    V u={dot(ray,cam.b.x),dot(ray,cam.b.y),dot(ray,cam.b.z)};
    float k=cam.focal(far.w)/u.z;
    return far.bilerp(.5f*(far.w-1)+k*u.x,.5f*(far.h-1)-k*u.y);
 }
 V surface(const Pixel&a,const Raster&r)const{
    V p=a.p,c=a.ink.color,n=a.n,v=-a.ray;
    int m=a.ink.mat;
    float edge=pow4(1-a.nv),diff=pos(a.nd)*a.l;
    if(m==ground){
      float g=fract(p.z*2.94f),h=fract(p.x*1.53f+.5f*floorf(p.z*2.94f));
      float grout=ease(.009f,.024f,min(g,1-g))*ease(.006f,.013f,min(h,1-h));
      float ripple=noise(p.x*18.f,p.z*47.f+.114f*t);
      float slope=noise(p.x*39.f,p.z*173.f-.391f*t);
      V reflected=image(a,r,1.467f*ripple,1.36f*slope+2.4f*ripple);
      float halo=gauss((p.x+.12f)*.823f)*gauss((p.z+.51f)*1.141f);
      float contact=gauss((p.x+.269f)*3.912f)*gauss((p.z-.114f)*6.871f);
      V glint=V(.268f,.132f,.018f)*halo+V(.079f,.214f,.196f)*gauss((p.x-.962f)*1.093f)*gauss((p.z-.37f)*.362f);
      return (V(.062f,.104f,.142f)+reflected*(.443f+.212f*edge)+V(.022f*(slope+ripple))+glint)*(.77f+.23f*grout)*(1-.419f*contact);
    }
    if(m==water){return mix(V(.22f,.49f,.558f),V(.971f,1.121f,.986f),.336f+.687f*edge+pos(n.y)*.237f);}
    if(m==rain)return c*(.409f+.031f*p.z);
    if(m==bulb)return c*1.364f;
    if(m==windows)return c*(c.x>.5f?.872f:.789f)+V(.018f,.047f,.058f);
    if(m==shutters)return c*.711f+V(.019f,.041f,.063f);
    
    float tungsten=0;
    for(V q:bulbs)tungsten+=pos(dot(n,unit(q-p))+.32f)/(1.f+len2(q-p)*2.27f);
    float spec=pos(dot(n,unit(v+sun.dir)));
    V env=reflect(a.ray,n);
    float arc=gauss((env.x-.433f)*9.13f)*ease(-.1f,.36f,env.y);
    float key=pow4(pos(dot(n,unit(V(.63f,.42f,-.77f)))));
    V light=V(.279f,.41f,.51f)+V(.521f,.533f,.51f)*diff+V(1.091f,.628f,.271f)*tungsten;
    light+=V(.611f,.371f,.197f)*pos(-n.y)*gauss((p.z+.617f)*.771f);
    V lit=c*light;
    if(m==oxide||m==leafmetal||m==iron){
      float patina=.96f+.139f*noise(43*p.x+71*p.z,56*p.y);
      lit=lit*patina+V(.036f,.139f,.118f)*(.83f+pos(n.x)*.616f)+V(.428f,.71f,.702f)*(arc*.467f+.231f*edge+.691f*pow32(spec)+.421f*key);
      if(m==leafmetal)lit+=V(.607f,.292f,.063f)*(.446f+.684f*edge+arc);
    }
    if(m==opal||m==amber){
      float cloud=.586f*noise(8.6f*p.x+7.1f*p.z,p.y*14.f)+.264f*noise(34*p.y+p.x*19.f,p.z*21.f);
      lit=c*(.776f+.226f*pos(n.y)+.247f*cloud+.191f*edge);
      lit+=V(.339f,.36f,.341f)*arc+V(.251f,.285f,.208f)*pow4(spec);
      if(m==amber)lit+=V(.312f,.163f,.03f);
    }
    if(m==satin||m==coat||m==faces){
      lit+=c*(.292f+.287f*pos(dot(n,unit(V(-.21f,.549f,.73f)))));
      lit+=V(.308f,.467f,.417f)*(edge+.316f*key)*open;
      lit+=V(.87f,.39f,.143f)*(pow16(spec)*.242f+.223f*tungsten);
    }
    if(m==tile)lit+=V(.805f,.352f,.067f)*(.311f+.134f*pos(-n.z)+.414f*gauss((p.y-.081f)*3.227f));
    return mix(lit*(1-a.ao*.438f),V(.127f,.192f,.246f),.484f*ease(-3,-5.37f,p.z));
 }
 Frame print(int w,int h){
   Sun s=sun;s.resolution=0;
   far=develop(*this,cam,s,w/2,h/2,1,*this);
   int radius=max(1,w/295);
   far.blur(radius);far.blur(radius);
   tris.clear();outside=false;
   stair();passenger();canopy();weather();
   silver(*this,w,h);duplicate.blur(1);
   // Reflections see above ground before the street closes round the stair opening.
   for(int k:{-1,1})box({k*4.226f,-.114f,0},{6.068f,.225f,13},Ink(0x274351,ground));
   box({0,-.114f,2.137f},{2.442f,.225f,5.442f},Ink(0x274351,ground));
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.894f,.617f,.021f);grain(f,.013f,.368f,.013f);return f;
 }
};
}
