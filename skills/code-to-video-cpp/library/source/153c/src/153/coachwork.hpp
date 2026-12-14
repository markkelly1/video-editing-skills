#pragma once
#include "curve.hpp"
struct Coupe:Car{
 // Teardrop daylight opening. The front screen wraps into the doors inside two A pillars.
 V canopy(float t,float v,float d)const{
  const V top[]={{-1.182f,.669f,.646f},{-.927f,.802f,.686f},{-.339f,1.164f,.641f},{-.122f,1.208f,.64f},{.38f,1.225f,.648f},{.838f,1.106f,.621f},{1.44f,.845f,.602f},{1.896f,.756f,.53f}};
  V a=spline(top,7*t);
  float x=a.x+.139f*sq(v)*ss(.473f,.074f,t)-.158f*sq(v)*ss(.592f,.921f,t);
  float yBase=.671f+.157f*ss(.341f,1.f,t);
  float h=a.y-yBase;
  float w=a.z+.071f*peak(t,.484f,.25f);
  const V profile[]={{0,a.y,0},{.32f,a.y-.009f,0},{.583f,a.y-.019f,0},{.748f,a.y-.037f,0},{.795f,a.y-.084f,0},{.878f,yBase+.55f*h,0},{.968f,yBase+.22f*h,0},{1.f,yBase-.011f,0},{.91f,yBase-.092f,0},{.779f,yBase-.152f,0}};
  V q=spline(profile,9.f*v);
  return V(x,q.y,w*q.x*d);
 }
 void roof(float d){
  S.mesh(139,72,[&](float u,float v){
   V q=canopy(u,v,d);
   return Point{q,lacquer,V(u,v,d),COVER};
  });
  auto seam=[&](float u){return .415f-.209f*sq(u);};
  S.pipe(51,8,[&](float u){return Point{canopy(seam(u),u*.803f,d),black,.011f,SHUT};});
  S.pipe(72,9,[&](float u){
   float t=mix(.197f,.815f,u);
   return Point{canopy(t,.818f,d),black,.012f,SHUT};
  });
  S.pipe(51,8,[&](float u){
   float t=mix(.217f,.377f,u);
   return Point{canopy(t,.786f-.34f*u,d),lacquer,.019f,ENAMEL};
  });
  // Mirror with a tapering bracket.
  V start=canopy(.287f,.718f,d),end(-.582f,.856f,d*1.022f);
  S.pipe(22,10,[&](float u){
   V p=bez(start,start+V(-.052f,0,.111f*d),end+V(-.057f,-.081f,0),end,u);
   return Point{p,anthracite,.017f+.021f*sq(2*u-1),WHEEL};
  });
  Axes mirror=Axes{}.turn(Y,.33f*d).turn(X,-.08f*d);
  S.oval(end,V(.083f,.051f,.166f),lacquer,ENAMEL,mirror,41);
  S.oval(end+V(.028f,-.008f,0),V(.076f,.048f,.14f),anthracite,MIRROR,mirror,32);
 }
 void detail(float d){
  V side=Z*d;
  // Hood seam, shoulder blade and pneumatic side intake.
  S.pipe(68,7,[&](float u){
   V q=skin(mix(-2.34f,-1.13f,u),2.677f+.254f*u,d);
   return Point{q,black,.0034f,SHUT};
  });
  for(int j=0;j<2;j++){
   S.pipe(61,6,[&](float u){
    float x=j==0?-.814f+.091f*sin(u*PI)-.024f*u:.542f-.24f*sq(u);
    return Point{skin(x,5.618f+u*5.311f,d),black,.0041f,SHUT};
   });
  }
  S.pipe(65,8,[&](float u){
   V q=skin(mix(-.826f,.357f,u),10.936f,d);
   return Point{q,black,.0039f,SHUT};
  });
  S.pipe(39,8,[&](float u){
   V q=skin(mix(.213f,.414f,u),7.581f,d);return Point{q+side*.007f,iron,.0075f*sqrt(sin(3.14f*u)),WHEEL};
  });
  S.mesh(39,17,[&](float u,float v){
   float a=.838f-.334f*sin(PI*.5f*u);
   V q=skin(a+.062f*v,8.062f+.54f*u+2.091f*v*(1-u),d)+side*.006f;
   return Point{q,black,V(u,v,0),VENT};
  });
  S.pipe(39,12,[&](float u){
   V p=skin(.93f-u*1.90f,11.84f,d);
   return Point{p-V(0,.016f,0),black,.023f,CARBON};
  });
 }
 void headlights(float d){
  // Thin swept housings, light guides and three lenses per side.
  auto housing=[&](float u,float v){
   V p=skin(-2.336f+u*.579f,3.284f+2.831f*u+(v-.5f)*(2.044f-.851f*u)*powf(max(0.f,sin(PI*u)),.362f),d);
   return p+Y*.011f+Z*(.016f*d*ss(.511f,1.f,u));
  };
  S.mesh(72,16,[&](float u,float v){V p=housing(u,v);return Point{p,black,V(u,v,0),LAMP};});
  for(int i=0;i<2;++i){
   S.pipe(62,9,[&](float t){
    float u=mix(.047f,.969f-.413f*i,t);
    V p=housing(u,i?.79f:.169f)+Y*.0041f;
    return Point{p,light,(i?.0058f:.011f)*(.22f+.78f*ss(0,.093f,t)*ss(1,.78f,t)),LED};
   });
  }
  for(int i=0;i<3;++i){
   V p=housing(.214f+.13f*i,.478f);
   S.oval(p+Y*.008f,V(.025f,.011f,.026f),alum,CHROME,{},21);
   S.oval(p+Y*.011f,V(.021f,.011f,.017f),light,LED,{},21);
  }
  // Carbon front splitter and a curved twin-mouth intake, countersunk in a painted lip.
  S.mesh(66,8,[&](float u,float v){
   V p=nose(u,0,d);
   p.x+=mix(-.029f,.172f,v);
   p.y=.115f+.003f*v;
   p.z+=u*.017f*d;
   return Point{p,anthracite,p,CARBON};
  });
  S.pipe(65,8,[&](float u){
   V q=nose(u,0,d)-V(.028f,.011f,0);
   q.z+=u*.017f*d;
   return Point{q,iron,.011f,CARBON};
  });
  for(int i=0;i<2;++i){
   S.pipe(8,6,[&](float u){
    float v=.221f+.073f*i;
    V p=nose(.05f+.471f*u,v,d);
    return Point{p-X*.004f,iron,.004f,CARBON};
   });
  }
  S.pipe(45,12,[&](float u){
   V q=skin(mix(-2.353f,-1.773f,u),11.967f,d);
   return Point{q-Y*.018f,iron,.016f,CARBON};
  });
  S.mesh(33,8,[&](float u,float v){
   V q=skin(1.77f+.45f*u,10.169f+2.39f*v,d)+Z*(.009f*d);
   return Point{q,anthracite,q,CARBON};
  });
  S.pipe(58,8,[&](float u){
   V q=skin(2.19f,u*6.39f,d)+Y*(.047f+.009f*u);
   return Point{q,lacquer,.019f,ENAMEL};
  });
  S.mesh(58,9,[&](float u,float v){
   V q=skin(2.19f-.23f*v,u*6.39f,d)+Y*((.047f+.009f*u)*(1-v));
   return Point{q,lacquer,q,ENAMEL};
  });
  S.pipe(54,8,[&](float u){
   return Point{V(2.228f-.116f*u*u,.718f+.059f*u*u,d*.833f*u),V(1,.041f,.004f),.018f,TAIL};
  });
 }
 void build(){
  shell();
  for(float d:{-1.f,1.f}){
   wheel(-1.36f,d,.341f);wheel(1.341f,d,.364f);
   roof(d);detail(d);headlights(d);
  }
 }
};
