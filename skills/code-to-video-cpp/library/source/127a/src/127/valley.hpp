#pragma once
#include "lens.hpp"

struct Valley{
 Frame &b;
 float t,travel;
 Valley(Frame &b,float t):b(b),t(t),travel(speed*t){}
 float height(float x,float z)const{
  float u=x/1700,v=z/1700;
  float hills=fb(u*3.45f,v*3.01f,6);
  float a=abs(2*fb(u*4.17f+.24f,v*3.57f-.5f,8)-1);
  float crest=1-abs(red(fb(u*13.41f+.14f,v*5.27f,6)));
  float fissures=1-abs(red(fb(u*32.6f-.328f,v*17.61f,5)));
  float m=.745f-.79f*a+.27f*crest+.17f*fissures;
  float ridge=.97f*bump((u-.23f+.17f*v)*2.21f)+.81f*bump((u+.85f)*3.71f)+.93f*bump((u-.92f)*4.17f);
  float valley=1-.38f*bump((u-.32f)*5.68f);
  float base=239.f*ridge*m*valley*(.74f+hills*.63f);
  float land=base*S(.205f,.75f,v)+89.f*hills*S(.15f,.27f,v);
  return lake-4+land;
 }
 V air(V q,float dist){
  V haze=mix(V(.601,.737,.831),V(.76,.821,.881),.55f);
  return mix(q,haze,1-expf(-max(0.f,dist-74)*.00043f));
 }
 void mountains(){
  // Stepped elevation samples follow the view cone, with finer sampling on nearby ridges.
  int cols=553,rows=194;
  vector<V> h((cols+2)*(rows+2));
  for(int j=0;j<=rows;j++){
   float u=j/float(rows);
   float z=261.f+1572.f*powf(u,1.363f);
   for(int i=0;i<=cols;i++){
    float x=mix(-.79f,1.56f,float(i)/cols)*z;
    h[j*(cols+2)+i]={x,height(x,z),z};
   }
  }
  b.mesh(cols,rows,[&](float u,float v){
   int j=int(v*rows+.49f),i=int(u*cols+.49f),k=j*(cols+2)+i;
   V p=h[k];
   V n=norm(cross(h[k+(j<rows?cols+2:0)]-h[k-(j>0?cols+2:0)],h[k+(i<cols)]-h[k-(i>0)]));
   float direct=dot(n,{-0.754f,.507f,-.419f});
   float rock=S(49,117,p.y)*(.37f+.63f*S(.959f,.29f,n.y));
   float snow=S(152.f,174.f,p.y+52.f*(n.y-.65f)+32.f*(n2(p.x*.037f,p.z*.065f)-.5f));
   V base=mix(V(.043f,.131f,.079f),V(.104f,.141f,.191f),rock);
   base=mix(base,V(.934f,.921f,.902f),snow);
   V c=base*(V(.275f,.39f,.58f)+sun*(1.23f*max(0.f,direct)));
   c*=.921f+.19f*n2(p.x*.111f,p.z*.076f);
   return b.pt(p,air(c,p.z));
  });
 }
 void house(float x,float y,float z,float w,float h,float depth,bool church,RNG& g){
  V paint=air(mix(V(.78,.659,.488),V(.416,.233,.14),g()),z);
  V c={x,y,z};V e={w*.5f,h*.5f,depth*.5f};
  b.cube(c+Y*(h*.5f),X*e.x,Y*e.y,-Z*e.z,paint,sun*.74f,V(.48,.51,.61),V(.52,.66,.78));
  V tile=air(g()<.78f?V(.341,.094,.047):V(.083f,.118f,.121f),z);
  for(int side:{-1,1}){
   V top=c+Y*(h+e.x*.59f),edge=c+Y*h+X*(side*e.x*1.113f);
   b.face((top+edge)*.5f,(top-edge)*.5f,Z*(e.z*1.14f),tile*(side<0?1.17f:.69f));
   for(int q:{-1,1}){
    V o=Z*(q*e.z);
    b.tri(top+o,edge+o,c+Y*h+o,paint);
   }
  }
  int n=int(h/2.61f);
  for(int j=0;j<n;j++)for(int i=0;i<3;i++){
   V p=c+V(w*(i-1)*.291f,(j+.48f)*h/n,-e.z-.016f);
   b.face(p,X*.484f,Y*.79f,air(V(.053f,.056f,.072f),z));
   if(z<92){
    for(int side:{-1,1})b.face(p+X*(.63f*side),X*.116f,Y*.86f,V(.037,.103,.079));
    b.line(p-Y*.75f-Z*.021f,p+Y*.75f-Z*.021f,.057f,paint);
   }
  }
  if(z<120){
   V dark={.067f,.051f,.034f};
   for(int j=0;j<n;j++)for(int k=0;k<2;k++){
    for(int side:{-1,1}){
     V a=c+V((e.x+.014f)*side,(j+.48f)*h/n,(k-.5f)*depth*.371f);
     b.face(a,Z*.471f,Y*.785f,dark);
     b.line(a-Z*.489f+Y*.791f,a+Z*.489f+Y*.791f,.072f,paint*.48f);
     b.line(a+Y*.781f+X*.021f*side,a-Y*.782f+X*.021f*side,.043f,paint);
    }
   }
   if(!church){
    V o=c+V(-.57f*e.x,h+.66f,e.z*.41f);
    b.box(o,{.331f,2.26f,.314f},paint*.93f);
    b.box(o+Y*2.27f,{.401f,.12f,.39f},dark);
    for(int side:{-1,1}){
     V q=c+V(side*e.x*1.11f,h,0);
     b.line(q+Z*e.z*1.16f,q-Z*e.z*1.16f,.107f,dark);
    }
    for(int k=-1;k<=1;k++){
     V a=c+V(.289f*w*k,.94f,-e.z-.12f);
     b.face(a,X*.68f,Y*1.06f,k?V(.121,.153,.138):dark);
     b.line(a-X*.737f+Y*1.071f,a+X*.737f+Y*1.071f,.079f,paint*.65f);
    }
    if(g()<.57f){
     float y=h*.57f;
     V a=c+V(0,y,-e.z-.674f);
     b.box(a,{.467f*w,.117f,.713f},dark);
     b.line(a-Z*.69f+Y*1.17f-X*e.x*.94f,a-Z*.69f+Y*1.17f+X*e.x*.94f,.063f,dark);
     for(int j=-11;j<=11;j++){
      b.line(a-Z*.69f+X*(j*w*.041f),a-Z*.69f+X*(j*w*.041f)+Y*1.17f,.046f,dark);
     }
    }
   }
  }
  if(church){
   V p=c+V(e.x+.84f,7.34f,0);
   b.box(p,{2.31,7.34,2.31},air(V(.966,.761,.478),z));
   V top=p+Y*7.34f;
   b.tube(top,top+Y*9.36f,3.67f,.012f,[&](V,V n,float){return air(V(.048,.099,.133)*(.7f-.42f*n.x),z);},8);
   b.line(top+Y*8.62f,top+Y*11.42f,.134f,air(V(.034f),z));
   b.line(top+Y*10.28f-X*.67f,top+Y*10.28f+X*.67f,.128f,air(V(.036f),z));
   for(int s:{-1,1})b.face(p+V(.697f*s,4.912f,-2.331f),X*.42f,Y*1.07f,V(.052f,.079f,.073f));
  }
 }
 void fir(V o,float h,RNG &g){
  float w=o.z<120?h*g(.126f,.189f):h*g(.166f,.329f);
  V l=air(mix(V(.012,.044,.031),V(.124,.201,.076),g()),o.z);
  b.line(o,o+Y*h,.0113f*h,air(V(.036,.027,.019),o.z));
  int count=o.z<116?295:42;
  for(int i=0;i<count;i++){
   float t=g(.119f,.998f),s=g(0,TAU);
   float d=w*powf(1.034f-t,.778f);
   V start=o+Y*(h*t),a={cosf(s),0,sinf(s)},u=cross(a,Y);
   V end=start+a*(d*g(.51,1.17))-Y*(.34f*d);
   V dark=l*(.47f+.53f*g()-.34f*a.x+.146f*t);
   V p=start+Y*(.096f*h);
   b.tri(p,end-u*d*.212f,end+u*d*.212f,dark);
   b.tri(p,start,end,dark*.851f);
   if(o.z<116){
    for(int j=0;j<4;j++){
     V q=mix(start,end,g(.33f,1));
     V tip=q+(Y*g(.13f,.61f)+u*g(-.21f,.21f))*d;
     b.tri(q-u*.174f*d,q+u*.174f*d,tip,dark*g(.71f,1.52f));
    }
   }
  }
 }
 void wood(V o,float h,RNG &g){
  V base=mix(V(.037,.119,.046),V(.514,.314,.042),g());
  b.line(o,o+Y*(h*.86f),.018f*h,V(.076f,.052f,.028f));
  for(int i=0;i<9;i++){
   float a=i*2.399963f;
   V q=o+V(cosf(a)*.193f,g(.4,.82),sinf(a)*.203f)*h;
   b.line(o+Y*(.282f*h),q,.012f*h,V(.069f,.042f,.021f));
   float R=g(.121f,.284f)*h;
   for(int j=0;j<118;j++){
    float u=g(-1,1),phi=TAU*g(),s=sqrtf(max(.001f,1-u*u));
    V v={s*cosf(phi),u,s*sinf(phi)};
    V p=q+v*R*g(.79,1.14);
    float d=R*g(.079f,.45f);
    V c=base*g(.62f,1.26f)*(.51f+.691f*max(0.f,u-v.x*.68f));
    b.tri(p-Y*d,p+X*d,p+Y*d-X*d*.689f,c);
    b.tri(p+Z*d,p-X*d,p+Y*d,c*1.17f);
   }
  }
 }
 float bank(float x,float z){
  float aug=1-S(85.f,134.f,z);
  float lawn=.93f*bump((x+17.f)*.024f)+.87f*bump((x-193.f)*.044f);
  float floor=-5.31f-.36f*z+1.23f*n2(x*.031f,z*.04f);
  float bluff=-17.f+17.81f*lawn+1.85f*fb(x*.065f,z*.058f,4)-.135f*abs(z-54);
  float rock=-24.f+24.15f*bump((x-72.44f)/25.14f)*bump((z-54.f)/25.7f)+.93f*n2(x*.164f,z*.137f);
  return mix(lake-1.2f,max(rock,max(bluff,floor)),aug);
 }
 void country(){
  RNG g{619};
  b.mesh(304,85,[&](float u,float v){
   float x=mix(-115.f,288.f,u),z=mix(2.72f,141.f,v);
   float y=bank(x,z);
   float tilt=(bank(x+.62f,z)-bank(x-.62f,z))/.989f;
   float stripe=n2(x*.18f,z*.22f);
   V grass=mix(V(.013f,.097f,.035f),V(.388f,.416f,.066f),fb(x*.041,z*.052,4));
   return b.pt({x,y,z},grass*(.739f+.49f*tilt+.36f*stripe));
  });
  for(int i=0;i<61;i++){
   float x=g(-126,311),z=g(329,384),y=height(x,z);
   house(x,y-1.96f,z,g(5.56f,11.26f),g(5.8f,11.1f),g(7.48f,12.4f),false,g);
  }
  for(int i=0;i<1350;i++){
   float x=g(-141,449),z=g(328,411);fir({x,height(x,z)-.84f,z},g(5.41f,18.9f),g);
  }
  for(int i=0;i<35;i++){
   float x=g(-45.f,215.f),z=g(53,106);
   if(x>35&&x<154)continue;
   house(x,bank(x,z)-1.4f,z,g(5.31f,8.4f),g(6.43f,9.1f),g(5.3f,9.6f),false,g);
  }
  house(12,bank(12,72)-2,72,8.61f,9.83f,15.1f,true,g);
  for(int i=0;i<103;i++){
   float x=g(-48,217),z=g(31,92);
   if(x>48&&x<152)continue;
   if(i%4==0)wood({x,bank(x,z)-.56f,z},g(3.1f,10.2f),g);else fir({x,bank(x,z)-.62f,z},g(3.41f,13.8f),g);
  }
  for(int i=0;i<84;i++){
   float x=g(-6,172),z=g(12,28);
   if((x>7&&x<30)||(x>97&&x<134))continue;
   if(i%3==1)wood({x,bank(x,z)-.33f,z},g(3.39f,7.1f),g);
   else fir({x,bank(x,z)-.18f,z},g(3.11f,9.13f),g);
  }
  for(int i=0;i<42;i++){
   float x=g(58,89),z=g(32,54);
   if(i%7==0)wood({x,bank(x,z)-.42f,z},g(3.34f,6.23f),g);
   else fir({x,bank(x,z)-.41f,z},g(3.11f,7.87f),g);
  }
  // Sloped traces of wildflowers and split-rail fences.
  for(int i=0;i<3;i++){
   float x0=(i==0?-19.f:i==1?97.f:145.f);float z0=18.f+i*2.5f;
   V prior;
   for(int k=0;k<24;k++){
    float x=x0+2.18f*k,z=z0+sin(k*.211f)*2.5f;
    V p={x,bank(x,z),z};
    V c={.211f,.129f,.061f};
    b.box(p+Y*.466f,{.08f,.794f,.081f},c);
    if(k)for(float y:{.46f,.831f})b.line(prior+Y*y,p+Y*y,.052f,c*.718f);
    prior=p;
   }
  }
  for(int k=0;k<17000;k++){
   float x=g(-23.f,193.f),z=g(9,52);
   float h=bank(x,z);
   V p={x,h+.073f,z};
   float m=g(.045f,.211f);
   V c=mix(V(.073,.156,.02),V(.293,.366,.061),g());
   if(k%16==1)c=V(1,.714,.093);
   b.tri(p-X*m,p+X*m,p+Y*m*1.38f,c);
  }
  // A stone arc with real voussoirs and a shallow coping.
  V arch={.294f,.263f,.178f};
  for(int i=-2;i<10;i++){
   float x=91.2f+i*13.68f,z=68.21f+i*6.94f;
   V o={x,-13.31f,z},a={6.84f,0,3.47f},d={-.956f,0,1.936f};
   b.cube(o-Y*4.21f,a*.183f,Y*6.3f,d,arch);
   b.cube(o+a+Y*8.35f,a,Y*.491f,d*1.15f,arch*1.414f);
   b.cube(o+a+Y*9.24f,a,Y*.49f,d*.85f,arch*.73f);
   for(int k=0;k<17;k++){
    V q=o+a*(k*2/17.f)+Y*9.91f-d*.87f;
    b.line(q-Y*.251f,q+Y*.451f,.054f,arch*.31f);
    b.line(q+Y*.439f,q+Y*.439f+a*.119f,.077f,arch*.41f);
   }
   for(int k=0;k<29;k++){
    auto q=[&](float u){return o+a*(1-.86f*cosf(u*PI))+Y*(.47f+6.39f*sinf(u*PI));};
    V p=q(k/29.f),r=q((k+1)/29.f),u=p+(8.14f+o.y-p.y)*Y,v=r+(8.14f+o.y-r.y)*Y;
    b.quad(p-d,r-d,v-d,u-d,arch*(.691f+.17f*h2(i,k)));
    b.quad(p-d,r-d,r+d,p+d,arch*.331f);
   }
  }
 }
 void rigging(){
  V stone={.114f,.111f,.079f};
  for(int i=-3;i<40;i++){
   float x=i*4.22f;
   if(x>45&&x<94)continue;
   b.box({x,-1.68,3.26f},{.09f,1.37f,.096f},stone);
   for(int j=0;j<2;j++)b.line({x,-.451f-j*.23f,3.26f},{x+4.22f,-.451f-j*.23f,3.26f},.024f,stone);
  }
  for(float x:{26.7f,118.7f}){
   b.box({x,2.56f,4.64f},{.087f,5.33f,.122f},V(.048,.051,.048));
   b.box({x,4.6f,4.64f},{.112f,.081f,1.21f},V(.096f,.101f,.106f));
  }
 }
};

// Keep the landscape in world coordinates. Both the moving lens and lake see these same triangles.
struct Exterior{
 Frame shadow{2112,1536};
 vector<Frame::Triangle> mountain,meadow;
 struct Batch{ int start,count; V mid;float radius; };
 vector<Batch> groups;
 Exterior(){
  Frame recorder(2,2);recorder.eye={57,1.36f,-.8f};
  Valley v(recorder,0.f);mountain.reserve(230000);meadow.reserve(850000);
  recorder.record=&mountain;v.mountains();
  recorder.record=&meadow;v.country();v.rigging();
  aim(shadow,{-392.f,611.f,-273.f},{86,-2,45},2.757f);
  for(int i=0;i<meadow.size();i+=112){
   int limit=min(int(meadow.size()),i+112);V a=V(1e8f),d=V(-1e8f);
   for(int j=i;j<limit;j++){
    auto &p=meadow[j];
    a=lo(a,lo(p.a.p,lo(p.b.p,p.c.p)));d=hi(d,hi(p.a.p,hi(p.b.p,p.c.p)));
    if(p.a.p.z<148)shadow.tri(p.a.p,p.b.p,p.c.p,V(1));
   }
   groups.push_back({i,limit-i,(a+d)*.5f,len(d-a)*.5f});
  }
 }
 void pass(Frame &b){
  auto submit=[&](const Frame::Triangle &p){
   b.tri(b.pt(p.a.p,p.a.c),b.pt(p.b.p,p.b.c),b.pt(p.c.p,p.c.c));
  };
  for(auto &q:mountain)submit(q);
  for(auto &g:groups){
   V v=b.view(g.mid);
   if(v.z< -g.radius||fabsf(v.x)>b.w*.5f*v.z+1.38f*b.focal*g.radius||fabsf(v.y)>b.h*.5f*v.z+1.38f*b.focal*g.radius)continue;
   for(int i=g.start;i<g.start+g.count;i++)submit(meadow[i]);
  }
 }
 float shade(V p){
  V q=shadow.project(p);
  int x=int(q.x),y=int(q.y);
  if(x<1||x>=shadow.w-1||y<1||y>=shadow.h-1)return 1;
  int k=x+y*shadow.w;
  float occ=0;
  for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)
   occ+=S(.146f,.37f,q.z-shadow.depth[k+i+j*shadow.w]);
  return 1-.074f*occ;
 }
};
