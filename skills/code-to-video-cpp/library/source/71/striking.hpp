// Clock and automaton. The shutter shells and each chased wing plate turn on their own axes.
#pragma once
#include "forms.hpp"
namespace Laurel {
enum {ebony,enamel,gilt,bronze,silver,onyx,milk,marble,plaster,glint,shell};
const Ink white(0xf7f4e4,enamel),ivory(0xded0a1,enamel),black(0x15141c,ebony),raven(0x0d1320,onyx),gold(0xefba42,gilt),
 straw(0xffdc7e,gilt),alloy(0xc28322,bronze),wine(0x7d3d19,bronze),steel(0xa3b5bf,silver),jade(0x154540,enamel),
 snow(0xf5faff,glint),skyblue(0xcaf8fe,milk),silk(0xe5d8b8,shell),wall(0x144043,plaster),shadow(0x08292d,plaster);
struct Chime:Atelier{
 float t,tick,swing,lift,rise,shine;
 float aperture=.0044f;
 V lunar;
 vector<Basis> sheet{{}};
 void tag(size_t start,Basis b){
   int k=int(sheet.size());sheet.push_back(b);
   for(int i=int(start);i<int(tris.size());i++)if(tris[i].ink.mat<32)tris[i].ink.mat+=32*k;
 }
 void stud(V p,float r,Ink metal){
   disc(p,Z,r,r*.56f,alloy,12);
   ball(p+Z*.28f*r,V(r,r,r*.612f)*.833f,metal,13,6);
 }
 void tile(Basis b,float side,Ink ink,bool trim=true){
   if(trim)box(b,O,{side,side,.019f},gold);
   box(b,{0,0,.01f},{side*.892f,side*.892f,.016f},ink);
 }
 // Press each gold leaf into a V above the branch. The negative space pierces the wing.
 void bay(Basis b,float h,float w,Ink ink,bool chased=true){
   auto corner=[&](float u,float v){
     float r=powf(max(.002f,sn(pi*powf(u,.826f))),.839f);
     return b.at(h*u,w*r*v+h*.031f*sn(pi*u),w*r*(.409f-.39f*abs(v))+.15f*w*sn(tau*u));
   };
   mesh(8,6,[&](float u,float v){return corner(u,cs(tau*v))+b.z*w*.129f*sn(tau*v);},ink,false,false,true);
   if(chased){
     trail([&](float t){return corner(t,0)+b.z*w*.121f;},[&](float t){return .009f*w+.044f*w*(1-t);},alloy,7,5);
     for(int i=0;i<3;i++){
       float x=.146f+i*.174f;
       for(int s:{-1,1})rod(corner(x,0)+b.z*w*.106f,corner(x+.158f,.783f*s)+b.z*w*.094f,.011f*w,alloy,4);
     }
   }
 }
 void pilot(Basis b,float l,float w,Ink ink){
   // Shell alternative with swept vanes for the ungilded movement.
   mesh(25,10,[&](float u,float v){
     float r=w*powf(pos(sn(pi*powf(u,1.54f))),.463f);
     return b.at(u*l,.066f*sn(pi*u)+r*(1.f-.049f*sn(tau*u*9))*cs(tau*v),.044f*sn(pi*u)+.247f*r*sn(tau*v));
   },ink,true,false,true);
   bow(b.p,b.at(l*.31f,.069f,.054f),b.at(l*.77f,.081f,.079f),b.at(l,0,0),.014f,.006f,ivory,16,7);
 }
 // The boundary of a lanceolate bay leaf and its almond-shaped cut are two different contours.
 // A return wall on both contours catches the light when the sheet leaves the front plane.
 void leaf(const Basis& frame,int s,float x,float y,float X1,float Y1,float w,float sweep=0,bool pierced=false,Ink enamel=gold){
    float l=radius(X1-x,Y1-y);
    Basis b=frame.shift({x,y,.009f}).roll(s*atan2f(Y1-y,X1-x));
    auto lamina=[&](float u,float v,float back){
       float U=max(.0001f,sn(u*pi));
       float h=w*powf(U,.817f)*(1.12f-.238f*u);
       float z=h*(.427f-.391f*fabsf(v))+.126f*w*sn(tau*u)+.009f*sn(pi*u);
       return b.at(l*u,h*v+sweep*sn(pi*u),z-.014f*back);
    };
    auto slot=[&](float u){return pierced?.419f*powf(pos(sn(pi*sat((u-.141f)/.684f))),.81f):0.f;};
    for(float side:{-1.f,1.f}){
      auto patch=[&](float u,float v,float back){return lamina(u,side*mix(slot(u),1.f,v),back);};
      mesh(19,3,[&](float u,float v){return patch(u,v,0);},enamel,true);
      mesh(19,3,[&](float u,float v){return patch(u,v,1);},alloy,true);
      mesh(19,1,[&](float u,float v){return patch(u,1,v);},alloy,true);
      if(pierced)mesh(19,1,[&](float u,float v){return patch(u,0,v);},straw,true);
    }
    if(!pierced){
      trail([&](float u){return lamina(u*.91f,0,-.051f);},[&](float u){return .0067f*(1-u)+.0022f;},wine,15,6);
      for(int j=0;j<3;j++)for(int k:{-1,1}){
        float a=.18f+j*.171f;
        trail([&](float u){return lamina(a+u*.191f,k*.863f*u,-.041f);},[&](float u){return .0032f-.0011f*u;},alloy,7,4);
      }
    }
 }
 float liftPhase(int i)const{
   float time=t-.86f*(8-i);
   return cue(time,{{9,0},{16,.087f},{19,.062f},{41,.573f},{44,.551f},{66,1},{70,.992f},{73,1},{92,1},{101,.863f},{119,.003f},{123,.046f},{129,0}});
 }
 void vane(int side,int i,float targetX,float targetY){
   V root={side*.359f,.849f,-.537f-.014f*i};
   float length=radius(targetX-.359f,targetY-.849f);
   float theta=atan2f(targetY-.849f,targetX-.359f);
   float u=liftPhase(i);
   float angle=mix(-1.521f+.061f*i,theta,u);
   float yaw=(1-u)*(.003f*i)+.037f*sn(pi*u);
   Basis b=Basis{root,X*side,Y,Z}.roll(side*angle).yaw(side*yaw);
   size_t start=tris.size();
   pilot(b,length,.169f,(i%2)?white:silk);tag(start,b);
 }
 // Describe each chased wing plate on its open 0.12 grid before canting it about the back axle.
 void bough(int s,int plate){
   constexpr float closed[5]={-1.174f,-1.429f,-1.679f,-1.914f,-2.129f};
   float u=liftPhase(plate*2);
   float spread=u+sn(pi*u)*.068f*(plate-2.f);
   float delta=closed[plate]*(1.f-spread);
   V root={s*.359f,.849f,-.507f-.071f*plate};
   Basis b=Basis{root,X*s,Y,Z}.roll(s*delta).yaw(.019f*s*sn(pi*u)).shift({-.359f,-.849f,0});
   size_t mark=tris.size();
   auto p=[&](float x,float y,float z=0.f){return b.at(x,y,z);};
   vector<V> knots;
   auto stem=[&](float x,float y,float x1,float y1,float x2,float y2,float h,float k,float r1,float r2){
      bow(p(x,y),p(x1,y1),p(x2,y2),p(h,k),r1,r2,gold,27,9);
      for(int i=0;i<=72;i++)knots.push_back(bez(p(x,y),p(x1,y1),p(x2,y2),p(h,k),i/72.f));
   };
   // Stalks meet the closest point on this moving plate, even where two stems cross in projection.
   auto stalk=[&](V q){
     V n=knots.front();
     for(V h:knots)if(len2(h-q)<len2(n-q))n=h;
     if(len2(n-q)>.00016f)tube(n,q,.0097f,.0077f,gold,7);
   };
   auto sprout=[&](float x,float y,float a,float d,float w,float curve=0.f,bool cut=false,Ink em=gold){
     stalk(p(x,y,.009f));leaf(b,s,x,y,a,d,w,curve,cut,em);
   };
   auto fruit=[&](float x,float y,float r,Ink enamel){
      V q=p(x,y,.009f);
      if(plate>0)stalk(q);
      disc(q,b.z,r,.021f,alloy,24);
      torus(q+b.z*.015f,b.x,b.y,r*.895f,r*.118f,straw,22,6);
      oval(q+b.z*.018f,b.x*(.801f*r),b.y*(.801f*r),b.z*(r*.529f),enamel,14,7);
   };
   auto goldrail=[&](float x,float y,float u,float v,float w=.009f){
      rod(p(x,y,-.005f),p(u,v,-.005f),w,alloy,8);
   };
   auto check=[&](int i,int j,int k){
      Basis v=b.shift({.12f*i,.12f*j,.009f});
      tile(v,.121f,k%2?white:black);
      if(k%3==0)tile(v.shift({0,0,.021f}),.05f,k%2?black:straw,false);
   };
   if(plate==0){
     stem(.359f,.849f,.718f,.831f,.604f,.49f,.841f,.479f,.03f,.018f);
     stem(.389f,.829f,.651f,.68f,.523f,.431f,.856f,.421f,.021f,.019f);
     box(b,{1.377f,.48f,0},{1.189f,.127f,.028f},gold);
     goldrail(1.92f,.435f,1.92f,.891f,.015f);
     goldrail(1.861f,.548f,1.859f,.902f);goldrail(1.977f,.445f,1.978f,.899f);
     for(int i=7;i<=16;i++)check(i,4,i-1);
     for(int i=5;i<=7;i++)check(16,i,i-1);
     for(int j=0;j<3;j++){
       float x=.759f+.323f*j;
       stem(x,.488f,x+.081f,.599f,x+.237f,.56f,x+.314f,.7f,.015f,.011f);
       sprout(x+.026f,.541f,x+.292f,.689f,.056f,.017f,j%2);
       goldrail(x+.306f,.512f,x+.306f,.62f);
       fruit(x+.306f,.581f,.035f,black);
     }
   }
   if(plate==1){
     stem(.359f,.849f,.626f,.834f,1.11f,.601f,1.56f,.771f,.026f,.021f);
     stem(1.55f,.767f,1.916f,.898f,1.705f,1.379f,1.683f,1.607f,.022f,.014f);
     sprout(.661f,.793f,.999f,.972f,.076f,.012f,true);
     sprout(.943f,.735f,1.327f,.917f,.079f,.014f,false,straw);
     sprout(1.223f,.722f,1.543f,.972f,.068f,.018f,true);
     sprout(1.529f,.756f,1.834f,.583f,.063f,-.013f,false);
     sprout(1.674f,.85f,1.838f,1.172f,.057f,-.014f,true);
     sprout(1.714f,1.033f,1.548f,1.386f,.071f,.039f,false,straw);
     sprout(1.706f,1.271f,1.821f,1.558f,.056f,.011f,false);
     goldrail(1.864f,.899f,1.864f,1.574f);goldrail(1.978f,.899f,1.978f,1.624f);
     goldrail(1.918f,.904f,1.919f,1.559f,.017f);
     fruit(1.702f,1.212f,.04f,black);
     goldrail(1.854f,.906f,1.975f,.905f);
     for(int i=8;i<=13;i++)check(16,i,i-1);
     rod(p(1.728f,1.157f),p(1.907f,1.157f),.011f,gold,7);
     rod(p(1.688f,1.562f),p(1.912f,1.563f),.011f,gold,7);
   }
   if(plate==2){
     stem(.359f,.849f,.776f,.72f,.943f,1.177f,1.294f,1.182f,.03f,.019f);
     stem(1.273f,1.18f,1.427f,1.174f,1.501f,1.252f,1.567f,1.397f,.019f,.014f);
     sprout(.691f,.898f,.767f,1.231f,.068f,.016f,true,straw);
     sprout(.91f,.982f,1.232f,.908f,.054f,.003f);
     sprout(1.029f,1.095f,1.463f,1.037f,.063f,-.011f,true);
     sprout(1.117f,1.144f,1.023f,1.481f,.072f,-.016f);
     sprout(1.353f,1.181f,1.17f,1.482f,.067f,.02f,true,straw);
     sprout(1.478f,1.261f,1.371f,1.587f,.063f,.019f);
     stem(1.528f,1.318f,1.547f,1.51f,1.73f,1.459f,1.635f,1.346f,.011f,.009f);
     fruit(1.64f,1.345f,.017f,black);
     fruit(.937f,1.095f,.061f,black);
     fruit(1.564f,1.403f,.054f,ivory);
   }
   if(plate==3){
     stem(.359f,.849f,.866f,.962f,.817f,1.555f,1.134f,1.558f,.026f,.018f);
     stem(1.134f,1.558f,1.451f,1.566f,1.636f,1.813f,1.679f,1.939f,.018f,.013f);
     sprout(.84f,1.201f, .592f,1.436f,.062f,-.036f,true);
     sprout(.928f,1.401f,.678f,1.718f,.082f,.018f);
     sprout(1.06f,1.536f,1.118f,1.857f,.074f,-.029f,true,straw);
     sprout(1.224f,1.578f,1.501f,1.871f,.076f,.026f);
     sprout(1.47f,1.674f,1.797f,1.573f,.065f,.009f,true);
     fruit(1.035f,1.509f,.042f,black);
     fruit(1.529f,1.747f,.044f,black);
     goldrail(1.482f,1.675f,1.766f,1.701f);
     goldrail(1.782f,1.631f,1.782f,1.806f,.017f);
     goldrail(1.738f,1.662f,1.68f,1.903f,.007f);
     goldrail(1.8f,1.806f,1.68f,1.917f,.013f);
     goldrail(1.84f,1.629f,1.74f,1.638f,.019f);
     check(15,14,2);check(15,15,3);check(14,16,4);
   }
   if(plate==4){
     stem(.359f,.849f,.735f,1.015f,.469f,1.792f,.875f,1.939f,.021f,.019f);
     stem(.875f,1.939f,1.11f,2.063f,1.369f,1.954f,1.676f,1.917f,.019f,.016f);
     sprout(.596f,1.596f,.586f,2.062f,.071f,-.022f,false);
     sprout(.657f,1.743f,1.024f,1.631f,.067f,.034f,true,straw);
     sprout(.743f,1.853f,1.013f,1.855f,.06f,.002f,false);
     sprout(.904f,1.949f,.706f,2.195f,.074f,.015f,true);
     sprout(1.097f,1.989f,1.437f,1.737f,.066f,-.011f,true);
     sprout(1.141f,1.99f,1.433f,2.158f,.062f,.029f,false);
     fruit(.95f,1.989f,.048f,black);fruit(1.491f,1.95f,.059f,ivory);
     goldrail(1.461f,1.946f,1.462f,2.042f);
     goldrail(1.4f,2.042f,1.565f,2.041f,.013f);
     goldrail(1.562f,2.041f,1.66f,1.925f,.009f);
     fruit(1.669f,1.915f,.028f,straw);
     check(13,17,5);check(12,17,6);
   }
   tag(mark,b);
 }
 void wings(){
   static constexpr float endpoints[][2]={{1.92f,.36f},{1.92f,.60f},{1.92f,.84f},{1.92f,1.08f},{1.80f,1.32f},{1.68f,1.56f},{1.44f,1.8f},{1.20f,2.04f},{.96f,2.16f}};
   for(int s:{-1,1}){
     if(control)for(int i=0;i<9;i++)vane(s,i,endpoints[i][0],endpoints[i][1]);
     else for(int i=0;i<5;i++)bough(s,i);
     V p={.336f*s,.848f,.173f};
     rod(p,p-Z*.995f,.117f,alloy,29);
     disc(p,Z,.149f,.116f,black,32);
     torus(p+Z*.064f,X,Y,.127f,.021f,gold,32,7);
     for(int i=0;i<8;i++){
       float a=tau*i/8.f+s*lift*2;
       oval(p+Z*.067f+xy(a)*.084f,xy(a)*.033f,xy(a+pi/2)*.014f,Z*.01f,ivory,9,4);
     }
     stud(p+Z*.079f,.054f,straw);
   }
 }
 void dial(){
    V p={0,-.023f,.367f};
    disc(p,Z,.432f,.143f,alloy,96);
    disc(p+Z*.081f,Z,.416f,.032f,white,96);
    torus(p+Z*.087f,X,Y,.408f,.018f,gold,88,8);
    torus(p+Z*.098f,X,Y,.381f,.006f,black,82,6);
    torus(p+Z*.098f,X,Y,.269f,.003f,alloy,64,6);
    for(int i=0;i<60;i++){
      Basis m=base(p+Z*.108f).roll(pi*.5f-tau*i/60);
      if(i%5==0){
        box(m,{.329f,0,0},{.086f,.041f,.014f},black);
        if(i%15==0)box(m,{.332f,0,.008f},{.052f,.017f,.01f},gold);
      }else stud(m.at(.364f),.0075f,alloy);
    }
    auto hand=[&](float angle,float reach,float width,float dy,Ink ink){
      Basis g=base(p+Z*dy).roll(pi*.5f-angle);
      box(g,{reach*.36f,0,0},{reach*1.14f,width,.014f},ink);
      box(g,{reach*.894f,0,0},{.041f,width*1.71f,.014f},ink);
      box(g,{reach*.445f,0,.008f},{reach*.611f,width*.24f,.006f},gold);
    };
    hand(-.991f,.221f,.024f,.132f,black);
    hand(1.039f+.012f*rise,.308f,.015f,.151f,black);
    hand(-.21f+.10472f*tick,.359f,.008f,.173f,wine);
    stud(p+Z*.201f,.031f,gold);
 }
 void cabinet(){
   for(int s:{-1,1}){
     float x=s*.602f;
     rounded(base({x,-.285f,0}),{.297f,1.401f,.716f},.023f,white);
     box({x+.139f*s,-.254f,0},{.023f,1.284f,.746f},gold);
     box({x-.138f*s,-.254f,0},{.024f,1.296f,.737f},gold);
     if(!control){
       for(int i=-7;i<=2;i++)for(int j=0;j<2;j++){
         tile(base({x+(j-.5f)*.12f,i*.12f,.368f}),.117f,(i+j)%2?black:white);
       }
     }
   }
   box({0,-.048f,-.021f},{1.f,.793f,.716f},white);
   box({0,-.672f,-.304f},{1.f,.503f,.096f},raven);
   for(int s:{-1,1}){
     for(int i=0;i<4;i++){
       float x=s*(.397f-.038f*i);
       rod({x,-.435f,-.175f},{x,-.931f,-.175f},i==0?.017f:.007f,gold,8);
     }
   }
   for(int i=0;i<3;i++){
     box({0,.379f+.029f*i,0},{1.601f-.046f*i,.031f,.817f-.062f*i},i==1?black:gold);
     box({0,-.905f-.066f*i,0},{1.623f+.127f*i,.068f,.825f+.119f*i},i==1?black:(i==2?white:gold));
   }
   for(int s:{-1,1}){
      rounded(base({s*.668f,-1.125f,0}),{.321f,.122f,.723f},.018f,black);
      box({s*.668f,-1.169f,0},{.343f,.044f,.749f},straw);
   }
   // Invar rod and guilloche bob under the enamel case.
   Basis b=base({0,-.098f,.095f}).roll(.386f*swing);
   box(b,{0,-.277f,0},{.036f,.567f,.051f},gold);
   V c=b.at(0,-.554f,.013f);
   disc(c,Z,.145f,.069f,alloy,43);
   torus(c+Z*.037f,X,Y,.126f,.021f,straw,44,7);
   disc(c+Z*.038f,Z,.104f,.016f,black,38);
   for(int i=0;i<12;i++){
     float a=tau*i/12+.386f*swing;
     oval(c+Z*.052f+xy(a)*.071f,xy(a)*.033f,xy(a+pi/2)*.011f,Z*.007f,gold,8,4);
   }
   stud(c+Z*.057f,.047f,gold);
   dial();
 }

 void eye(Basis b,int side,float blink){
    size_t first=tris.size();
    disc(b.p,b.z,.212f,.046f,black,46);
    torus(b.at(0,0,.026f),b.x,b.y,.191f,.016f,straw,56,8);
    disc(b.at(0,0,.024f),b.z,.174f,.019f,alloy,48);
    for(int k=0;k<26;k++){
       float a=tau*k/26.f;
       Basis g=b.roll(a);
       box(g,{.154f,0,.038f},{.041f,.017f,.012f},k%2?straw:gold);
    }
    torus(b.at(0,0,.053f),b.x,b.y,.131f,.009f,black,48,7);
    globe(b,{0,0,.045f},{.129f,.129f,.087f},gold,36,14);
    Basis gaze=b.shift({0,0,.092f}).yaw(.169f*swing).pitch(-.173f*rise);
    globe(gaze,{0,0,.024f},{.09f,.09f,.057f},raven,27,16);
    globe(gaze,{-.039f,.044f,.071f},{.021f,.021f,.008f},snow,11,7);
    globe(gaze,{-.011f,.062f,.068f},{.009f,.009f,.008f},snow,9,5);
    // Radial spherical shutters turn around the eye centre and meet on the equator.
    for(int s:{-1,1}){
      auto lid=[&](float u,float v){
        float a=.006f+(pi*.5f-.006f)*v*blink;
        return b.at(.146f*cs(u*pi),s*.146f*sn(u*pi)*cs(a),.048f+.155f*sn(u*pi)*sn(a));
      };
      mesh(25,9,lid,s==1?gold:alloy,true);
      trail([&](float u){return lid(u,1);},[](float){return .007f;},black,21,7);
      if(blink>.12f)for(float d:{.41f,.65f,.807f})trail([&](float u){return lid(u,d);},[](float){return .004f;},s==1?straw:gold,21,6);
    }
    if(!control)for(int i=0;i<5;i++){
       float a=side==1?.28f*i+.054f:pi-.28f*i-.054f;
       Basis g=b.roll(a);
       box(g,{.209f,0,.041f},{.017f,.017f,.018f},straw);
    }
    tag(first,b);
 }
 void automaton(){
    wings();
    // Tapered white porcelain with scalloped black and gold pennons.
    loft(base({0,.449f,.085f}),{{0,.185f,.097f},{.047f,.259f,.157f},{.133f,.302f,.208f},{.262f,.326f,.235f},{.39f,.347f,.215f},{.48f,.278f,.148f}},white,41);
    for(int i=0;i<3;i++){
      int n=8+2*i;
      for(int j=0;j<n;j++){
        float a=.321f+(pi-.642f)*(j+.5f)/n;
        Basis g=base({(.278f+.018f*i)*cs(a),.563f+.113f*i,(.181f+.024f*i)*sn(a)+.1f}).yaw(pi*.5f-a);
        bay(g.roll(-1.57f),.129f,.043f,control?silk:((i+j)%3?gold:black),false);
        if(!control)stud(g.at(0,-.024f,.019f),.013f,straw);
      }
    }
    for(int s:{-1,1})for(int i=-1;i<=1;i++){
       V p={.189f*s+.052f*i,.561f,.139f};
       bow(p,p+V(0,-.061f,.208f),p+V(0,-.049f,.257f),p+V(0,-.142f,.272f),.032f,.016f,gold,12,8);
    }
    Basis f=base({0,1.005f+.009f*sn(.2618f*t),.173f}).yaw(.106f*sn(t*.082f)*(1-rise)).roll(-.036f*swing*(1-rise)-.117f*ease(112,141,t));
    size_t start=tris.size();
    loft(f,{{-.196f,.184f,.071f},{-.14f,.331f,.144f},{-.089f,.403f,.158f},{.068f,.442f,.174f},{.192f,.414f,.142f},{.266f,.283f,.084f},{.287f,.123f,.067f}},control?white:black,42,.811f);
    for(int s:{-1,1}){
       Basis antler=f.shift({s*.26f,.196f,.018f}).roll(s*-.512f);
       loft(antler,{{-.084f,.165f,.095f},{.033f,.143f,.115f},{.157f,.091f,.07f,.022f,.012f*s},{.243f,.017f,.018f,.036f,.051f*s}},control?silk:black,18,.811f);
       V a=f.at(.019f*s,.155f,.218f),d=f.at(.443f*s,.407f,.177f);
       bow(a,f.at(.104f*s,.259f,.201f),f.at(.324f*s,.231f,.189f),d,.034f,.009f,gold,21,9);
       if(!control)for(int i=0;i<4;i++){
          Basis g=f.shift({s*(.085f+i*.071f),.232f+.022f*i,.168f}).roll(s>0?.676f+.062f*i:pi-.676f-.062f*i);
          bay(g,.105f,.027f,i%2?straw:gold,false);
       }
    }
    if(!control)box(f,{0,.256f,.091f},{.027f,.118f,.172f},black);
    if(!control)for(int i=0;i<3;i++){
      box(f,{0,.228f+.036f*i,.187f-.007f*i},{.117f-.036f*i,.026f,.022f},i==1?ivory:gold);
    }
    // A faceted, hooked bill projects past the front of the mask.
    Basis bill=f.shift({0,.011f,.204f});
    loft(bill,{{-.204f,.003f,.004f,.117f},{-.139f,.046f,.053f,.106f},{-.081f,.078f,.082f,.084f},{.017f,.092f,.076f,.054f},{.081f,.041f,.041f,.031f}},gold,7,.87f);
    for(int s:{-1,1})globe(bill,{s*.042f,.018f,.111f},{.012f,.018f,.008f},black,9,5);
    tag(start,f);
    float close=1-ease(16,33,t)+pulse(t,39,44,45,49);
    for(int s:{-1,1}){
       float blink=max(close,s<0?ease(108,128,t):pulse(t,105,110,112,119));
       eye(f.shift({.214f*s,.04f,.183f}),s,blink);
    }
 }
 void pavilion(){
   box({0,-1.261f,-.427f},{15,.143f,3.24f},Ink(0x37414b,marble));
   for(int i=0;i<3;i++)box({0,-1.193f,.764f+.086f*i},{15,.011f,i?.017f:.032f},i==1?white:gold);
   box({0,-1.194f,1.187f},{15,.019f,.034f},gold);
   box({0,-1.322f,1.041f},{15,.221f,.321f},wall);
   box({0,-1.237f,1.206f},{15,.046f,.058f},gold);
   // A pair of flat white pylons carry a hanging frieze on the case pitch.
   box({0,.357f,-2.079f},{16,8,.163f},shadow);
   for(int s:{-1,1}){
      Basis g={V(2.911f*s,0,-1.827f),X*s,Y,Z};
      box(g,{.423f,.83f,0},{.914f,5.771f,.375f},white);
      box(g,{.404f,2.771f,0},{1.004f,.139f,.493f},white);
      box(g,{.409f,2.699f,.222f},{.977f,.025f,.044f},black);
      box(g,{.074f,.672f,.203f},{.018f,4.621f,.041f},alloy);
      box(g,{.141f,.661f,.203f},{.026f,4.631f,.041f},gold);
      box(g,{.232f,.731f,.196f},{.031f,4.347f,.033f},gold);
      if(!control){
        for(int i=-8;i<22;i++)tile(g.shift({.39f,i*.12f,.195f}),.116f,i%2?white:black);
        for(int k=0;k<7;k++)tile(g.shift({.063f+k*.12f,2.59f,.213f}),.116f,k%2?white:black);
      }
      V h={2.871f*s,.658f,-1.972f};
      box(h,{.024f,4.232f,.035f},alloy);
      for(int j=0;j<3;j++){
        float x=2.819f-.062f*j;
        box({x*s*.5f,2.941f-.083f*j,-1.918f},{x,.015f,.033f},j==2?alloy:wall);
      }
   }
   lunar={0,.216f+1.54f*rise,-1.082f};
   // Milk glass in its brass bezel, lifted by the escape wheel.
   box(lunar-Y*.843f,{.094f,1.203f,.077f},black);
   for(int s:{-1,1})rod(lunar+V(.116f*s,-.487f,0),lunar+V(.116f*s,-1.48f,0),.021f,gold);
   oval(lunar,X*.584f,Y*.584f,Z*.155f,skyblue,76,22);
   torus(lunar,X,Y,.577f,.021f,straw,81,8);
   if(!control){
      // Two bent sprigs fastened to the moving bezel complete the dome against the opal.
      for(int s:{-1,1}){
        Basis g={lunar+Z*.134f,X*s,Y,Z};
        float alpha=.316f;
        torus(g.p,g.x,g.y,.516f,.012f,gold,36,7,alpha,1.469f);
        for(float theta:{alpha,.955f,1.389f}){
          V d=g.dir(xy(theta));
          rod(g.p+d*.515f,lunar+d*.578f,.009f,alloy,8);
        }
        for(int j=0;j<5;j++){
           float a=alpha+j*.22f;
           V q=xy(a)*.514f;
           V r=xy(a+.299f)*.389f;
           leaf(g,s,q.x,q.y,r.x,r.y,.042f,.007f,j%2==0,alloy);
           V d=xy(a+.168f)*.542f;
           leaf(g,s,q.x,q.y,d.x,d.y,.019f,.003f,false,gold);
        }
        bow(g.at(.102f,.504f),g.at(.042f,.511f),g.at(.044f,.539f),g.at(0,.553f),.011f,.008f,gold,9,5);
      }
      tile(base(lunar+V(0,.535f,.145f)),.069f,black);
      tile(base(lunar+V(0,.535f,.166f)),.031f,straw,false);
      torus(lunar,X,Y,.622f,.009f,gold,82,7);
      for(int i=0;i<40;i++){
        Basis g=base(lunar).roll(tau*i/40+rise*.213f);
        box(g,{.599f,0,.006f},{i%5?.044f:.071f,.018f,.022f},gold);
        box(g,{.603f,0,.023f},{.022f,.022f,.019f},i%5?gold:white);
      }
   }
 }
 Chime(float frame):t(frame){
   tris.reserve(180000);
   swing=sn(t*pi/17.f);
   tick=floorf(t/24)+ease(.0f,2.3f,fmodf(t,24));
   lift=pulse(t,12,71,94,128);
   rise=pulse(t,29,81,91,125);
   shine=ease(30,73,t)*ease(134,94,t);
   pavilion();cabinet();automaton();
   float a=ease(0,79,t),b=ease(92,143,t);
   V p=mix(V(-1.601f,.388f,5.477f),V(0,.774f,4.587f),a);
   V focus=mix(V(0,.179f,.166f),V(0,.922f,.117f),a);
   p=mix(p,V(.296f,1.023f,2.118f),b);
   focus=mix(focus,V(.042f,1.056f,.394f),b);
   cam.look(p,focus,54.621f-3.661f*a+.744f*b);
   sun={unit(V(-.919f,1.295f,1.681f)),{0,.56f,.16f},6.29f,2048,.0032f};
   aoSize=.046f;
 }
 V sky(V)const{return rgb(0x102325);}
 V surface(const Pixel&a,const Raster&)const{
    V n=a.n,refl=reflect(a.ray,n),p=a.p,local=sheet[a.ink.mat/32].inv(p);
    V c=a.ink.color;
    int m=a.ink.mat%32;
    float kelvin=dot(n,unit(lunar-p));
    float near=1.f/(.292f+len2(lunar-p));
    float light=shine*near*.311f;
    float fresnel=pow4(1.f-a.nv);
    if(m==milk){
       float edge=ease(.458f,.599f,radius(p.x,p.y-lunar.y));
       V pane=p-lunar;
       float cloud=noise(pane.x*17.f,pane.y*17.f)+.39f*noise(pane.y*73.f,pane.x*82.f);
       return mix(V(.294f,.384f,.471f),V(.982f,1.081f,1.087f),.19f+shine*.766f)*(1.f-.231f*edge+.014f*cloud);
    }
    if(m==glint)return c*1.251f;
    float nd=pos(a.nd)*a.l,nh=pos(dot(n,unit(sun.dir-a.ray)));
    float image=refl.x+.212f*refl.z;
    float keys=gauss((image+.42f)*7.2f)+.762f*gauss((image-.629f)*14.f)+.266f*gauss((refl.y-.59f)*8.91f);
    float specular=keys*.117f+pow64(nh)*a.l*.263f;
    V diffuse=V(.384f,.422f,.487f)+V(.103f,.115f,.154f)*n.y+V(.681f,.615f,.522f)*nd;
    if(m==marble){
       float vein=p.x+1.221f*p.z+.1f*noise(p.x*5,p.z*6)+.417f*noise(p.x,p.z);
       c*=.854f+.171f*noise(vein*13,p.z*4)+.417f*pow16(.5f+.5f*sn(vein*7));
       return c*(.743f+nd*.818f)*(.992f-.552f*a.ao);
    }
    if(m==plaster){
       c*=.932f+.076f*noise(p.x*5.f,p.y*5.f)+.06f*noise(p.x*67,p.y*67);
       float z=pos(p.y+.87f);
       return (c*diffuse*(.63f+.1f*z)+V(.149f,.298f,.341f)*light*3.277f)*(1-.313f*a.ao);
    }
    V col=c*diffuse+V(1,.967f,.883f)*(specular+fresnel*.116f);
    if(m==gilt||m==bronze||m==silver){
       float chasing=noise(local.x*165.f+local.z*46.f,local.y*154.f);
       float fine=noise(local.x*741.f,local.y*717.f+local.z*87.f);
       float groove=.5f+.5f*sn(11.f*refl.y+2.f*refl.x+.401f*chasing);
       float glint=keys*.561f+.306f*groove*groove+.704f*pow32(nh)*a.l;
       float key=.332f+.167f*n.y+.329f*nd+.081f*chasing+.038f*fine;
       col=c*(key+glint)+V(.171f,.149f,.099f)*glint*glint+c*fresnel*.236f;
    }
    if(m==ebony||m==onyx)col=c*(.61f+.44f*nd)+V(.851f,.921f,.984f)*(.061f*keys+.137f*fresnel+.332f*pow64(nh)*a.l);
    if(m==shell)col=c*diffuse;
    col+=V(.496f,.794f,1.082f)*light*(.316f+.536f*pos(kelvin)+.91f*fresnel);
    auto shoulder=[](float x){return x<.804f?x:.804f+.25f*(1-expf(-4.f*(x-.804f)));};
    return V(shoulder(col.x),shoulder(col.y),shoulder(col.z))*(1.f-.537f*a.ao);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.341f,.864f,.016f);
   grain(f,.0061f,.433f);return f;
 }
};
}

