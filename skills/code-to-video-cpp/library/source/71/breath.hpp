// Concert horn. Two swept letters with independent pressure fronts share a flared, playable middle bell.
#pragma once
#include "rider.hpp"
namespace Wow {
enum {flat,copper,pipe,lead,satin,hair,skin,porcelain,rim,throat,stage,sun,ink,bulb};
const Ink voidInk(0x24104e,ink),indigo(0x4e168d,satin),violet(0x7a25b6,satin),purple(0x6811ae,flat),lilac(0xc74de4,satin),
 orchid(0xe731c2,satin),pink(0xff4182,flat),fuchsia(0xe52678,satin),orange(0xff6c10,pipe),tangerine(0xff8620,pipe),gold(0xffba0f,copper),
 yellow(0xffec32,rim),butter(0xffdf63,lead),aqua(0x1ff1be,rim),aquaDark(0x118899,satin),coral(0xff4446,copper),tomato(0xeb2324,pipe),
 midnight(0x200843,hair),grape(0x631b91,hair),peach(0xffae5e,skin),blush(0xe74b5b,skin),rouge(0xb81d56,satin),cream(0xfff2ac,porcelain);
struct Concert:Atelier {
 float t,inhale,pressure,onset,middle,finale,travel,dive;
 Basis head,body,valves;
 V mouth;
 vector<V> left,loop;
 void daisy(Basis b,float radius,Ink field,Ink centre,int count=8){
   for(int j=0;j<count;j++){
    Basis g=b.roll(j*tau/count);
    V p=g.at(radius*.559f,0,.029f*radius);
    oval(p,g.x*.44f*radius,g.y*.204f*radius,g.z*.118f*radius,field,9,6);
    rod(g.at(.271f*radius,0,.13f*radius),g.at(.673f*radius,0,.148f*radius),.028f*radius,centre,5);
   }
   globe(b,{0,0,.102f*radius},V(.316f,.316f,.187f)*radius,centre,12,7);
 }
 void musician(){
   Actress actor={*this,peach,rouge,midnight,voidInk,cream,grape};
   float lean=.093f*inhale+.226f*pressure;
   body=base({-2.654f,-.496f,.103f}).yaw(1.123f).pitch(-.035f-lean);
   V neck=body.at(0,.523f,.035f);
   head=body.shift({0,.677f,.063f}).yaw(-.148f+.237f*pressure).pitch(.141f-.029f*pressure+.054f*sn(t*.301f));
   mouth=head.at(0,-.094f,.123f);
   tube(neck-body.y*.081f,head.at(0,-.082f,.01f),.071f,.058f,peach,16);
   // Velvet coat, trumpet cuffs, piped lapels.
   loft(body,{{-.315f,.264f,.208f},{-.056f,.191f,.146f},{.073f,.153f,.128f},{.169f,.139f,.132f},{.266f,.158f,.157f},{.361f,.208f,.154f},{.421f,.238f,.112f},{.469f,.204f,.089f},{.496f,.128f,.071f}},aquaDark,31);
   for(int s:{-1,1}){
      bow(body.at(.067f*s,.488f,-.048f),body.at(.243f*s,.562f,.128f),body.at(.148f*s,.336f,.186f),body.at(.009f*s,.173f,.148f),.036f,.009f,orchid,18,8);
      for(int j=0;j<5;j++){
        float y=.076f+j*.056f;
        bow(body.at(.157f*s,y,-.053f),body.at(.161f*s,y-.029f,.131f),body.at(.079f*s,y-.049f,.157f),body.at(.026f*s,y,.16f),.012f,.011f,j%2?yellow:violet,12,8);
      }
   }
   for(int j=0;j<6;j++)ball(body.at(0,.023f+.056f*j,.158f),.018f,butter,9,5);
   for(int s:{-1,1}){
     V hip=body.at(.102f*s,-.092f,0),knee={-2.7f+.131f*s,-.798f,.167f-.11f*s},foot={-2.714f+.343f*s,-1.225f,.203f-.104f*s};
     tube(hip,knee,.113f,.082f,indigo,17);
     Basis leg=along(knee,foot);
     loft(leg,{{-.058f,.077f,.078f},{.017f,.084f,.084f},{.28f,.107f,.109f},{.443f,.153f,.139f},{.493f,.16f,.142f}},violet,19);
     for(int j=0;j<3;j++)torus(leg.at(0,.436f+.018f*j),leg.x,leg.z,.151f+j*.003f,.007f,j==1?aqua:lilac,23,6);
     globe(base(foot),{.042f,-.045f,.042f},{.174f,.073f,.081f},orchid,18,11);
     globe(base(foot),{.054f,-.104f,.045f},{.164f,.017f,.077f},gold,18,6);
   }
   float blink=max(pulse(t,8,12,15,18),pulse(t,25,32,81,93));
   actor.face(head,blink,.759f,.278f,.056f);
   for(int s:{-1,1}){
      float puff=.027f*pressure;
      globe(head,{.064f*s,-.057f,.075f},{.035f+.41f*puff,.031f+.34f*puff,.031f+.756f*puff},peach,18,12);
      Basis eye=head.shift({.047f*s,-.01f,.11f}).yaw(.329f*s).roll(.132f*s);
      for(int k=0;k<6;k++){
        float x=s*(k*.006f-.001f),y=(1.f-blink)*.016f;
        bow(eye.at(x,y,.009f),eye.at(x+s*.004f,y+.004f,.02f),eye.at(x+.015f*s,y+.013f,.017f),eye.at(x+s*.019f,y+.019f-.0012f*k,.013f),.0029f,.0007f,midnight,7,5);
      }
      
   }
   globe(head,{0,-.093f,.113f},{.021f,.014f,.011f+pressure*.008f},rouge,14,8);
   // Swept locks curl behind the player. A transmitted accent travels along each ridge.
   float delay=sn(t*.143f);
   for(int i=0;i<18;i++){
     float a=-1.822f+i*.209f;
     float off=sn(a);
     float length=.588f+.243f*sn(a+.41f)+.117f*cs(3.16f*a);
     auto lock=[&](float u){
       float shift=sn(8.51f*u+2.27f*a-.043f*t)*u;
       return head.at(.143f*off*(1.f+.563f*sn(pi*u))+.046f*shift,.152f-.572f*u*u+.086f*shift,-.042f-.092f*cs(a)-length*u+.086f*shift+.076f*pressure*sn(pi*u));
     };
     trail(lock,[&](float u){return .047f*(1.f-u*u*.924f);},i%4==3?grape:midnight,31,10);
     for(int k:{-1,1})trail([&](float u){return lock(u)+head.dir(V(.043f*off,.02f+.018f*k,-.037f*cs(a))*(1.f-.924f*u*u));},
       [&](float u){return (.0059f+.0016f*delay)*(1.f-u*.906f);},k==1?orchid:aqua,22,6);
   }
   for(int j=0;j<7;j++){
     float a=j*.361f-1.16f;
     Basis b=head.shift({-.142f*sn(a),.049f+.118f*cs(a),.039f}).yaw(-.15f-.51f*sn(a));
     globe(b,O,{.053f,.073f,.047f},j%3?midnight:grape,19,13);
     bow(b.at(-.043f,.011f,.026f),b.at(-.017f,.062f,.053f),b.at(.027f,.013f,.071f),b.at(.041f,-.019f,.036f),.006f,.001f,lilac,11,6);
   }
   for(int s:{-1,1}){
      Basis flower=head.shift({.149f*s,.055f,-.057f}).yaw(s*1.236f).roll(.149f*delay);
      daisy(flower,.092f,orange,yellow,9);
      V top=head.at(.127f*s,-.049f,.017f);
      Basis e=base(top).yaw(s>0?1.29f:-.179f).roll(.173f*sn(.171f*t));
      torus(e.at(0,-.052f),e.x,e.y,.053f,.008f,yellow,27,7);
      daisy(e.shift({0,-.103f,0}),.03f,fuchsia,butter);
   }
   valves=base({-2.245f,.124f+.022f*pressure,.175f}).roll(.19f*pressure-.039f);
   for(int s:{-1,1}){
      V shoulder=body.at(.206f*s,.404f,0);
      V wrist=s<0?valves.at(-.062f,.031f,.061f):valves.at(-.014f,-.138f,-.058f);
      V elbow=hinge(shoulder,wrist,.323f,.326f,V(.271f,-1.f,s*-.272f));
      Basis upper=along(shoulder,elbow),fore=along(elbow,wrist);
      float h=len(elbow-shoulder),k=len(elbow-wrist);
      globe(body,{s*.2f,.404f,.003f},{.076f,.073f,.086f},indigo,19,12);
      loft(upper,{{-.043f,.058f,.058f},{.043f,.081f,.082f},{h*.419f,.071f,.072f},{h*.68f,.054f,.055f},{h*.936f,.057f,.057f},{h+.017f,.052f,.052f}},indigo,23);
      for(int j=0;j<4;j++){
        float y=.028f+j*.019f;
        torus(upper.at(0,y),upper.x,upper.z,.081f-.0028f*j,.006f,j==0?yellow:(j%2?orchid:aqua),29,7);
      }
      if(s<0)daisy(upper.shift({-.019f,.147f,.063f}).pitch(.094f),.059f,orange,butter,7);
      ball(elbow,.056f,violet,17,9);
      for(int j=0;j<8;j++){
        float y=j/8.f,z=(j+1)/8.f,r=.044f+.048f*y*y,v=.044f+.048f*z*z;
        tube(fore.at(0,.699f*k*y),fore.at(0,.699f*k*z),r,v,j%2?orchid:(j%4==0?indigo:violet),23);
      }
      torus(fore.at(0,.699f*k),fore.x,fore.z,.092f,.008f,butter,31,7);
      tube(fore.at(0,.58f*k),wrist,.048f,.026f,peach,17);
      for(int i=0;i<3;i++)torus(fore.at(0,k-.043f+.012f*i),fore.x,fore.z,.036f,.009f,i%2?gold:aqua,16,6);
      if(s>0)actor.hand(wrist,valves.y*.066f+valves.x*.032f,valves.z,peach,.889f,1.11f);
      else{
       V back=valves.at(-.038f,.061f,.074f);
       loft(valves,{{.019f,.022f,.021f,.061f,-.062f},{.04f,.029f,.026f,.067f,-.049f},{.065f,.042f,.028f,.066f,-.035f},{.082f,.053f,.026f,.064f,-.027f},{.097f,.046f,.019f,.056f,-.025f},{.104f,.03f,.012f,.049f,-.024f}},peach,20,.891f);
       for(int j=0;j<4;j++){
          V a=valves.at(-.067f+.029f*j,.092f,.052f);
          V d=valves.at(-.04f+.039f*j,.098f-key(j),.004f);
          V b=mix(a,d,.397f)+valves.y*.039f;
          bow(a,b,b+valves.x*.018f,d,.012f,.008f,peach,11,7);
          globe(valves.shift(valves.inv(d)),{0,.009f,.009f},{.006f,.009f,.004f},rouge,9,6);
          if(j==2)torus(a+valves.y*.013f,valves.x,valves.z,.012f,.003f,gold,11,6);
       }
       bow(back,back-valves.y*.091f,valves.at(-.087f,-.021f,.051f),valves.at(-.057f,-.026f,0),.016f,.008f,peach,12,7);
      }
   }
 }
 float key(int j)const{return .026f*ease(7,20,t)*(.5f+.5f*sn(t*.431f+3.072f*j));}
 void keys(){
   V exit=mouth+head.z*.069f;
   disc(mouth,head.z,.018f,.013f,gold,21);
   tube(mouth,exit,.018f,.007f,butter,17);
   bow(exit,exit+head.z*.067f,valves.at(-.162f),valves.at(-.071f),.008f,.021f,gold,23,12);
   rod(valves.at(-.095f),valves.at(.137f),.026f,gold,14);
   for(int i=0;i<4;i++){
     Basis b=valves.shift({-.04f+.039f*i,0,0});
     rod(b.at(0,-.122f),b.at(0,.041f),.018f,orange,16);
     rod(b.at(0,.032f),b.at(0,.092f-key(i)),.007f,aqua,12);
     disc(b.at(0,.089f-key(i)),b.y,.016f,.011f,yellow,13);
     for(int j:{-1,1})disc(b.at(0,-.037f+.079f*j),b.y,.021f,.017f,j>0?butter:gold,17);
   }
   for(int j=0;j<2;j++){
     V a=valves.at(.094f+j*.043f,-.039f,.002f),b=valves.at(-.047f,-.152f-.048f*j,0);
     bow(a,a+valves.x*.123f-valves.y*.156f,b+valves.x*.122f,b,.017f,.014f,j?gold:coral,16,10);
     bow(b,b-valves.x*.132f,valves.at(-.061f,-.052f,0),valves.at(-.046f,0,0),.014f,.011f,j?gold:coral,16,10);
   }
   V q=center(-1,0);
   bow(valves.at(.119f),valves.at(.239f),q+Y*.237f-Z*.077f,q,.027f,.051f+.053f*onset,orange,28,14);
 }

 float state(int side,float u)const{
   float phase=side<0?.427f*u:.52f+.428f*(1-u);
   float cue=25.f+61.f*phase;
   return ease(cue,cue+13,t);
 }
 V center(int side,float u)const{
    V p=spine(control?loop:left,u);
    float f=state(side,u),d=sn(u*tau);
    p.y+=.024f*sn(.191f*t+2.16f*u)*(1-f);
    p.x-=.031f*d*(1-f);
    p.z+=.078f*sn(.115f*t+2.07f*pi*u)*(1-f);
    if(side>0){
       p.x=-p.x;
       if(!control){p.y+=.067f*d-.036f;p.z-=.031f*d;}
    }
    return p;
 }
 float section(int side,float u)const{
   float progress=side<0?.427f*u:.52f+.428f*(1-u);
   float u0=state(side,u),pulse=gauss((t-33-61*progress)/5);
   float y=center(side,u).y;
   float k=control?.149f:.151f-.079f*y+.026f*sn(28.3f*u+.67f)+.017f*gauss((u-.475f)/.099f)-.039f*gauss((u-.581f)/.096f)-.038f*gauss((u-.402f)/.066f);
   return .051f+u0*(k-.051f)+.061f*pulse;
 }
 void coil(int side){
   constexpr int N=153,M=40;
   struct Section {V p,w,z;float r;};
   vector<Section> rings;
   for(int i=0;i<=N;i++){
     float u=float(i)/N;
     V p=center(side,u),tangent=unit(center(side,sat(u+.001f))-center(side,sat(u-.001f)));
     V w=unit(cross(tangent,Z));
     rings.push_back({p,w,cross(w,tangent),section(side,u)});
   }
   // Closed cross-sections leave a raised, coloured rim behind each stroke.
   for(int k=0;k<2;k++)mesh(N,M,[&](float u,float v){
     auto s=rings[int(N*u+.5f)];float a=v*tau;
     V n=s.w*cs(a)+s.z*(sn(a)*.817f);
     return s.p+n*(s.r+.041f*k)-Z*(.134f*k);
   },k?voidInk:orange,true,false,true);
   for(int j:{0,N}){
      auto b=rings[j];ball(b.p,V(1,1,.817f)*b.r,tangerine,31,17);
      ball(b.p-Z*.129f,V(1,1,.831f)*(b.r+.029f),orchid,27,14);
   }
   for(int j=0;j<3;j++){
     trail([&](float u){
       auto s=rings[int(N*u+.5f)];
       float a=(j==0?.618f:(j==1?.881f:2.448f))+.135f*sn(tau*u*3+side);
       return s.p+(s.w*cs(a)+s.z*(sn(a)*.817f))*s.r;
     },[&](float u){return (j==0?.012f:.006f)*(.32f+.68f*state(side,u));},j==2?gold:yellow,N,6);
   }
   // Blow a flame-shaped yellow ribbon and a hot red counterstroke along the enamel.
   for(int side:{-1,1}){
     mesh(N,5,[&](float u,float v){
       auto r=rings[int(N*u+.5f)];
       float width=powf(max(0.f,sn(pi*u)),.45f);
       float a=(side>0?1.12f:2.019f)+side*.214f*sn(15.572f*u+.341f)
          +(v-.5f)*width*(side>0?.346f:.41f)*(.74f+.44f*sn(17.f*u+1.831f));
       V n=r.w*cs(a)+r.z*(sn(a)*.817f);
       return r.p+n*(r.r+.001f+.002f*sn(v*pi));
     },side>0?Ink(0xffc70d,rim):Ink(0xf32d27,flat),true);
   }
   V q=center(side,1);
   bow(q,q+Y*.239f-Z*.096f,q+V(-side*.23f,.166f,-.347f),V(.387f*side,.299f,-.118f),.051f+.024f*middle,.066f+.031f*middle,orange,28,14);
   if(side>0){
     V p=center(side,0);
     // The far crook curls around before feeding the throat.
     wire({p,p+V(.144f,.072f,-.136f),p+V(.207f,-.391f,-.241f),V(1.928f,-.476f,-.477f),V(1.291f,-.512f,-.476f),V(.538f,-.294f,-.407f),V(.261f,.017f,-.314f)},.041f,orchid,42,11);
   }
 }
 V core(float z)const{
    float v=pos(-z-.198f);
    return {v*.032f*sn(v*1.856f),v*.023f*sn(v*3.271f),z};
 }
 void bell(){
    float radius=.407f+.153f*middle+.038f*gauss((t-60)/5.f);
    float zfront=.073f+.161f*middle;
    float reach=4.271f;
    auto wall=[&](float u,float v){
       float z=zfront-u*reach,a=v*tau,s=ease(.5f,1.36f,-z);
       float r=.135f+.096f*middle+(radius-.135f-.096f*middle)*expf(-u*reach*4.482f)+.247f*s;
       float q=.057f*sn(6.871f*z+8.f*a-.13f*t)-.049f*sn(9.27f*z-4*a);
       r+=s*q;
       return core(z)+xy(a)*r;
    };
    mesh(111,112,wall,Ink(0xff7211,throat),true,false,true);
    mesh(41,76,[&](float u,float v){
       return wall(u*.384f,v)+xy(tau*v)*.023f;
    },orange,true,false,true);
    V mouth=Z*zfront;
    torus(mouth,X,Y,radius,.049f+.041f*middle,orange,103,21);
    torus(mouth+Z*.072f,X,Y,radius+.017f,.009f,yellow,103,6);
    torus(mouth-Z*.089f,X,Y,radius+.008f,.036f,orchid,104,9);
    torus(mouth+Z*.038f,X,Y,radius-.059f,.012f,tomato,103,9);
    // Receding rings of scalloped brass hold the throat and catch the travelling wave.
    for(int i=1;i<31;i++){
       float u=.026f+i*.029f;
       trail([&](float v){V p=wall(u,v);return p-xy(v*tau)*.011f;},[&](float){return i%3?.008f:.017f;},i%3?(i%2?fuchsia:aqua):yellow,76,6);
    }
    for(int k=0;k<10;k++){
       float phase=k*.1f;
       trail([&](float u){float v=phase+.268f*u+.027f*sn(15.032f*u-.082f*t);return wall(u,v)-xy(tau*v)*.016f;},[](float u){return .005f+.012f*u;},k%2?Ink(0xef2a37,flat):pink,149,7);
    }
    V foot=core(zfront-reach);
    disc(foot,Z,.794f,.026f,midnight,58);
    daisy(base(foot+Z*.053f).roll(t*.021f),.421f,coral,yellow,9);
 }
 void setting(){
   // A ruffled bandstand, moulded like the petals of a great flower.
   auto edge=[&](float u,float v){
     float r=.819f+u*7.144f;
     float a=tau*v+.106f*sn(r*2.189f);
     float petal=.119f*sn(a*11.0f+t*.017f+r*1.448f)+.063f*cs(a*7.f-r*.942f);
     float z=-.684f-.178f*r+.184f*cs(a*11.0f+r*1.448f)-.154f*sn(r*5.049f);
     return Z*z+xy(a)*(r*(1.f+petal));
   };
   mesh(102,248,edge,Ink(0x50239b,stage),true,false,true);
   for(int j=1;j<18;j++){
    float u=.059f*j;
    trail([&](float v){return edge(u,v)+Z*.033f;},[&](float){return .012f+(j%3==0?.019f:0);},j%3?purple:lilac,214,6);
    if(j%3==0)trail([&](float v){return edge(u+.014f,v)+Z*.034f;},[&](float){return .018f;},orchid,214,6);
   }
   for(int i=0;i<21;i++){
      float a=i*tau/21+.219f;
      V p=xy(a)*(2.731f+.328f*sn(5*a))+V(-.091f,0,-.489f);
      daisy(base(p).roll(a+.126f*sn(.091f*t+a)),.213f+.147f*sn(9.157f*a),i%2?lilac:orchid,i%2?aqua:purple,7+i%3);
   }
   box({0,-1.367f,0},{15,.051f,9},indigo);
   for(int j=0;j<11;j++)box({0,-1.342f,.141f*j},{15,.017f,.041f},j%2?orchid:purple);
 }
 Concert(float frame):t(frame){
    tris.reserve(204800);
    inhale=pulse(t,0,13,18,32);
    pressure=pulse(t,14,31,88,104);
    onset=ease(25,38,t);
    middle=ease(48,65,t);
    finale=ease(72,87,t);
    travel=ease(19,85,t);
    dive=ease(102,143,t);
    left={{-2.039f,.483f,.092f},{-2.042f,.303f,.084f},{-1.979f,.022f,.065f},{-1.894f,-.325f,.02f},{-1.769f,-.477f,.021f},{-1.612f,-.406f,.031f},{-1.548f,-.19f,.038f},{-1.489f,.176f,.019f},{-1.356f,.319f,.044f},{-1.217f,.154f,.075f},{-1.189f,-.201f,.092f},{-1.131f,-.413f,.114f},{-.984f,-.46f,.119f},{-.838f,-.287f,.072f},{-.801f,.014f,.046f},{-.764f,.245f,.031f},{-.668f,.499f,.039f}};
    for(int i=0;i<=24;i++){
       float a=2.296f+tau*float(i)/24;
       loop.push_back(V(-1.385f+.582f*cs(a),.504f*sn(a),-.139f*sn(a*.939f)+.182f*i/24.f));
    }
    musician();keys();coil(-1);coil(1);bell();setting();
    float dolly=ease(18,78,t),pan=ease(29,81,t),tilt=ease(14,41,t);
    V p=mix(V(-2.656f,.165f,1.222f),V(-2.621f,.133f,1.326f),tilt);
    V f=mix(V(-2.503f,.131f,.123f),V(-2.541f,.125f,.101f),tilt);
    p=mix(p,V(-.294f,.082f,4.832f),dolly);
    f=mix(f,V(-.453f,.019f,.071f),pan);
    float roll=.093f*sn(.036f*t)*(1.f-pan);
    float z=mix(4.832f,-1.566f,dive);
    p=mix(p,V(.011f,0,4.832f),ease(95,111,t));
    f=mix(f,V(0,0,.089f),ease(95,116,t));
    p+=core(z)-Z*4.832f;
    f=mix(f,core(z-1.07f),ease(106,128,t));
    roll+=.982f*ease(116,143,t);
    cam.look(p,f,60.18f+2.781f*pan+19.f*ease(118,142,t),roll);
    sun={unit(V(-.869f,1.016f,1.536f)),{-1.114f,.047f,.041f},5.442f,1784,.0028f};
    aoSize=.043f;
 }
 V sky(V)const{return voidInk.color;}
 V surface(const Pixel&a,const Raster&)const{
    V p=a.p,n=a.n,c=a.ink.color,ref=reflect(a.ray,n);
    int m=a.ink.mat;
    float light=a.l*pos(a.nd);
    float steps=.44f+.193f*ease(.02f,.069f,light)+.211f*ease(.259f,.312f,light)+.231f*ease(.637f,.704f,light);
    float bounce=pos(-n.x*.78f+n.y*.445f);
    V shadow={.218f,.041f,.41f};
    float key=ref.y+.221f*ref.x+.033f*sn(t*.171f);
    if(m==ink)return c;
    if(m==stage){
       float r=radius(p.x,p.y);
       float line=sn(6.33f*r-2.04f*p.z+1.7f*ref.x+t*.027f);
       return mix(V(.231f,.022f,.449f),V(.413f,.097f,.691f),.5f+.5f*line)*(.759f+.383f*light);
    }
    if(m==throat){
       V v=p-core(p.z);
       float a=atan2f(v.y,v.x);
       float wave=sin(5*a-3.112f*p.z+.091f*t);
       float stripes=sn(18.523f*p.z+2.1f*wave+.587f*sn(a*13.f+p.z));
       V iris=mix(V(.184f,.012f,.344f),V(.721f,.016f,.331f),ease(-.42f,.026f,stripes));
       iris=mix(iris,V(1.03f,.392f,.042f),ease(.133f,.234f,wave));
       iris=mix(iris,V(.964f,.721f,.041f),ease(.853f,.95f,stripes));
       V rim=mix(V(.619f,.142f,.044f),V(1,.667f,.074f),.5f+.5f*wave);
       float blend=ease(-.302f,.242f,p.z);
       return mix(iris,rim,blend)*(.417f+.612f*sat(1.053f-abs(p.z-cam.b.p.z)*.293f)+.201f*(1.f-dive));
    }
    if(m==rim)return c*(.901f+.183f*light);
    if(m==flat)return c;
    if(m==pipe||m==copper||m==lead){
       float h=key+.071f*sn(ref.z*4.142f+ref.x);
       float spec=gauss((h-.513f)*19.843f)+.579f*gauss((h+.611f)*19.241f);
       V paint=mix(V(.784f,.043f,.086f),c,.252f+.789f*ease(.16f,.87f,light));
       paint=mix(paint,V(1.02f,.701f,.073f),.641f*ease(.726f,.761f,h));
       paint=mix(paint,V(1,.944f,.349f),.841f*ease(.473f,.547f,spec));
       paint=mix(paint,V(1.f,.86f,.024f),pulse(a.nv,.274f,.326f,.435f,.479f));
       paint=mix(V(.223f,.017f,.385f),paint,ease(.273f,.396f,a.nv));
       if(m==lead)paint=mix(c,paint,.512f);
       return paint;
    }
    V result=mix(shadow,c,steps);
    if(m==hair)result=c*(.742f+.426f*light)+V(.184f,.03f,.326f)*ease(.687f,.727f,key);
    if(m==porcelain)result=c*(.848f+.16f*light);
    if(m==skin)result=mix(V(.857f,.163f,.316f),c,.424f+.616f*ease(.041f,.523f,light));
    float edge=ease(.181f,.049f,a.nv);
    result=mix(result,bounce>.621f?aqua.color:voidInk.color,.749f*edge);
    return result*(1.f-.272f*a.ao);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   grain(f,.017f,.103f);return f;
 }
};
}
