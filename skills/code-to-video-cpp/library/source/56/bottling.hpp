#pragma once
namespace fizz{
const V green=rgb(0x035742),glass=rgb(0x047855),gold=rgb(0xe9b956),jade=rgb(0x118e75),clem=rgb(0xffd277),foam=rgb(0xfff8d9),black=rgb(0x11232a),chrome=rgb(0x98c8c3);
constexpr float height=23.85f,arcTime=16.5f,radius=46.f;
float angle(float f,int i){return .325f*(i-.5f)+.0051f*(f-74);}
Frame base(float f,int i){
 float a=angle(f,i);
 return pose({radius*sn(a),0,radius*(cs(a)-1)},a);
}
float accident(float f){return window(24,39,110,128,f);}
Frame bottle(float f,int i){
 Frame b=base(f,i);
 float tilt=i==0?-.195f*accident(f)-.036f*g(f,39,3.2f)+.021f*g(f,128,2.72f)+.013f*sn(f*.23f)*accident(f):0;
 return b.child(pose({0,3.84f*abs(sn(tilt)),0},0,0,tilt));
}
float valve(float f,int i){
 if(i==0)return window(2,16,103,110,f);
 if(i==1)return 0;
 return window(1,11,85,94,f+23*i);
}
float filling(float t,int i){
 if(i==0)return 6+6.5f*S(5,39,t);
 if(i==1)return 4.82f+12.16f*S(52,131,t);
 return 3.9f+12.71f*S(3,93,t+i*23);
}
V nozzleTilt(float t,int i){
 V end(i==0?.46f*accident(t):0,-1,0);
 return unit(end);
}
float nozzleY(float t,int i){
 return 31.f-4.9f*(i==0?window(-8,17,24,42,t):i==1?0:valve(t,i));
}
V mouth(float f,int i,float offset=0){
 return bottle(f,i)(offset,height,0);
}
V flow(float t,float u){
 float when=t-u*arcTime;
 V a=mouth(when,0,-1.21f),b=mouth(when+arcTime,1);
 float arc=4.81f+1.14f*sn(.184f*when)+.27f*sn(.34f*when)-.84f*S(87,109,when);
 V q=mix(a,b,u)+Y*(4*arc*u*(1-u));
 return q+Z*(.63f*sn(pi*u)*sn(2*pi*u+when*.11f));
}
void carousel(Studio&s,float t){
 s.box({0,-4,-50},{186,4,198},steel,STEEL);
 s.box({0,16,-129},{340,138,12},green,WALL);
 for(int k=-9;k<=9;k++){
  V a(k*16.f,12,-117);
  s.box(a,{15,80,4},k%4==0?rgb(0x173c44):rgb(0x12434b),SATIN);
  if(k%2==0)s.box(a+Z*2.1f,{3.62f,76,3.2f},k%4==0?clem:chrome,BULB);
  s.box(a+Y*7+Z*4,{14.3f,1.8f,3.3f},brass,GOLD);
  s.box(a+Y*14,{14,1.1f,5},jade,MATTE);
  s.box(a+Y*28,{14,1.1f,5},jade,MATTE);
  s.cylinder(a+Y*(-5)+Z*12,a+Y*58+Z*12,1.2f,1.2f,steel,CHROME,12);
 }
 s.cylinder({0,-3,-46},{0,0,-46},53,53,green,LACQUER,68);
 for(float y:{-2.22f,-1.1f,34.f,35.f})s.ring({0,y,-46},Y,52,.47f,gold,GOLD,81,6);
 for(int i=-5;i<=5;i++){
  Frame b=base(t,i);
  Local m(s,b);
  s.cylinder({0,-.23f,0},{0,.11f,0},5.71f,5.74f,steel,STEEL,24);
  s.ring({0,.04f,0},Y,4.48f,.36f,black,RUBBER,24);
  for(int k:{-1,1}){
   if((i==0&&k==1)||(i==1&&k==-1))continue;
   V a(k*5.53f,.53f,-4.16f);
   s.cylinder(a,a+Y*35,.48f,.48f,chrome,CHROME,12);
   for(float h:{2.f,6.74f,24.f,28.f})s.cylinder(a+Y*h,a+Y*(h+.61f),.83f,.83f,steel,STEEL,11);
  }
  float y=nozzleY(t,i);
  s.cylinder({0,y,0},{0,y+2.61f,0},1.34f,1.79f,chrome,CHROME,22);
  s.cylinder({0,y+2.61f,0},{0,38,0},1.81f,1.83f,steel,STEEL,21);
  for(int j=0;j<4;j++){
   float h=y+.17f+j*.78f;
   s.ring({0,h,0},Y,1.32f+.15f*j,.16f,j==1?black:gold,j==1?RUBBER:GOLD,24,7);
  }
  V seat(0,y,0),dir=nozzleTilt(t,i);
  s.egg(seat,{.88f,.82f,.89f},steel,CHROME,16,10);
  s.cylinder(seat,seat+dir*1.04f,.81f,.67f,brass,GOLD,16);
  s.ring(seat+dir*.94f,dir,.61f,.11f,silver,CHROME,17,6);
  s.cylinder({0,y+3.1f,0},{0,y+4.19f,0},1.96f,1.91f,green,RUBBER,18);
  s.ring({0,y+3.16f,0},Y,1.81f,.36f,gold,GOLD,18);
  s.box({0,35,0},{13.7f,4,7.5f},green,LACQUER);
  s.box({0,35,4},{10,1.33f,1},steel,STEEL);
  for(int k:{-1,1})bolt(s,{k*4.f,35,4.5f},Z,.55f);
  pipe(s,{2,34,1},{7,37,2},{6,42,3},{2,44,-1},.61f,redOx);
 }
}
float wallRadius(float y){
 static const vector<Knot> k={{0,3.4f,0},{.021f,4.05f,0},{.08f,4.16f,0},{.49f,4.13f,0},{.595f,4.11f,0},{.67f,3.74f,0},{.742f,2.44f,0},{.788f,1.56f,0},{.83f,1.31f,0},{.957f,1.31f,0},{1,1.39f,0}};
 return curve(k,y/height).x;
}
void shell(Studio&s,float t,int i){
 Local L(s,bottle(t,i));
 s.grid(48,54,GLASS,[&](float u,float v){
  float h=height*v,a=tau*u;
  float r=wallRadius(h)+.014f*sn(29*a)*S(.67f,.5f,v);
  return Point(xz(a)*r+Y*h,glass,h,u*26);
 },true);
 for(int j=0;j<3;j++){
  float h=height-j*.52f;
  s.ring({0,h,0},Y,1.38f,.184f,glass,GLAZE,37,7);
 }
 s.ring({0,1.02f,0},Y,4.13f,.16f,jade,GLAZE,49,6);
 for(float h:{5.12f,5.38f,12.08f,12.39f})s.ring({0,h,0},Y,4.12f,.092f,jade,GLAZE,41,6);
 // Sculpt an open return to show the thickness of the fishmouth even empty.
 s.cylinder({0,height-.47f,0},{0,height-.01f,0},1.12f,1.21f,green,GLAZE,38,false);
 s.ring({0,height+.03f,0},Y,1.23f,.124f,jade,GLAZE,37);
 s.grid(24,13,INSET,[&](float u,float v){
  float a=(u-.5f)*1.48f+.4f*sn(t*.055f)+i;
  return Point(V(sn(a)*4.21f,6.1f+5.5f*v,cs(a)*4.21f),brass,(u-.5f)*2,(v-.5f)*2);
 });
}
void pearl(Studio&s,V p,float r,int segments=7){
 s.egg(p,{r,r*1.032f,r},foam,FOAM,segments,5);
}
void volume(Studio&s,float t,int i){
 float fill=filling(t,i);
 float live=i==0?valve(t,i):i==1?window(51,66,124,137,t):valve(t,i);
 Frame b=bottle(t,i);
 float tilt=dot(b.x,Y);
 // Horizontal fluid surface, glass tilted independently around one foot.
 auto rise=[&](float a){return fill-tilt*3.5f*cs(a)+.14f*sn(4*a+t*.42f)*live;};
 Local l(s,b);
 s.grid(42,19,WATER,clem,23,16,[&](float u,float v){
  float a=u*tau,h=mix(.86f,rise(a),v);
  return xz(a)*(wallRadius(h)-.25f)+Y*h;
 },true);
 s.grid(39,8,s.control?WATER:FOAM,foam,26,6,[&](float u,float v){
  float a=u*tau,h=rise(a)+.04f+(.27f+.31f*live)*sq(v);
  return xz(a)*v*(wallRadius(h)-.27f)+Y*h;
 },true);
 if(!s.control)for(int k=0;k<56;k++){
  float a=k*2.41f+.071f*t;
  float radial=.48f+.51f*noise(k,8);
  float h=rise(a)+.24f+.39f*live*noise(k,4);
  pearl(s,xz(a)*(wallRadius(h)-.51f)*radial+Y*h,.13f+.26f*noise(k,7));
 }
 if(i==1&&t>=49&&t<134){
  float head=lin(49,57,t),tail=lin(125,134,t);
  auto column=[&](float u){
   float h=mix(height,fill-.2f,u);
   V lateral=V(.51f*sn(pi*u*1.61f),0,.15f*sn(23*u-.52f*t))*u;
   return lateral+Y*h;
  };
  s.tube(21,12,s.control?WATER:FOAM,foam,[&](float u){return column(mix(tail,head,u));},
  [&](float u){return (.49f+.051f*sn(26*u-.72f*t))*(.66f+.34f*live);});
  if(!s.control)for(int n=0;n<58;n++){
   float u=frac(noise(n)+t/8.6f);
   if(u<head&&u>tail)pearl(s,column(u)+xz(n*2.39996f)*(.45f+.21f*u),.113f+.13f*noise(n,71));
  }
 }
 for(int k=0;k<33;k++){
  float v=frac(noise(k,i)+t*.019f),h=.95f+v*(fill-1);
  float a=k*2.399f+v*.67f;
  V p=xz(a)*(wallRadius(h)-.42f)*noise(k,4)+Y*h;
  float r=.051f+.061f*noise(k,1);
  s.egg(p,{r,r,r},cream,BULB,6,4);
 }
}
void jet(Studio&s,float t,int i){
 float v=valve(t,i);
 if(v<.02f)return;
 V high=base(t,i)(Y*nozzleY(t,i)+nozzleTilt(t,i)*.96f);
 float scatter=i==0?S(25,33,t):0;
 V low=mix(bottle(t,i)(.44f,filling(t,i)-1,0),mouth(t,i,-1.21f),scatter);
 s.tube(24,13,WATER,clem,[&](float u){
  return mix(high,low,u)+X*(.036f*sn(21*u+t*.43f)*sn(pi*u));
 },[&](float u){return (.5f+.036f*sn(35*u-t*.73f))*v;});
}
void bridge(Studio&s,float t){
 if(t<31||t>130)return;
 float startTime=33,stopTime=109;
 float head=lin(0,arcTime,t-startTime);
 float tail=lin(0,arcTime,t-stopTime);
 if(head<=tail)return;
 auto active=[&](float u){return window(33,40,103,109,t-arcTime*u);};
 // Each parcel remembers when it hit the first lip and predicts the second mouth.
 s.tube(64,16,WATER,clem,[&](float v){return flow(t,mix(tail,head,v));},[&](float v){
  float u=mix(tail,head,v);
  float end=S(109,103,t-arcTime*u);
  return (.59f+.077f*sn(39*u-.57f*t)+.06f*sn(pi*u))*(.34f+.67f*active(u))*(.12f+.88f*end);
 });
 if(t>103){
  // Each trailing bead leaves the source at a different instant as pressure collapses.
  for(int n=0;n<14;n++){
   float u=(t-(104.2f+n*.41f))/arcTime;
   if(u<0||u>1)continue;
   float r=(.13f+.21f*noise(n,7))*(1-.02f*n);
   V p=flow(t,u)+Y*(sn(u*pi)*(-.12f-.71f*noise(n,44)))+Z*(.15f*randpm(n,61));
   s.egg(p,{r,r*1.14f,r},clem,WATER,10,6);
  }
 }
 if(!s.control){
  // Slugs of froth form at impact and slip away from the amber core.
  for(int k=0;k<821;k++){
   float u=frac(noise(k,3)+t/arcTime);
   float power=active(u);
   if(u<tail||u>head||power<.04f)continue;
   V d=unit(flow(t,u+.001f)-flow(t,u-.001f));
   float slug=.59f+.46f*sn((t-u*arcTime)*.69f)+.17f*sn((t-u*arcTime)*1.88f);
   float a=1.61f+1.59f*randpm(k,23)+1.81f*sn(.28f*t-4.62f*u);
   if(k%4==0)a=3.89f+1.38f*randpm(k,23);
   float cover=S(.12f,.57f,slug);
   float powerScale=.41f+.87f*cover;
   V axis=unit(cross(Z,d));
   float rad=.42f*noise(k,32)*cover+.54f;
   V p=flow(t,u)+(Z*cs(a)+axis*sn(a))*(rad*power);
   float sz=(.047f+.214f*sq(noise(k,17)))*(1+.29f*sn(pi*u))*power*powerScale;
   pearl(s,p,sz);
  }
  for(int j:{0,1}){
   float soak=j?window(48,61,121,141,t):window(32,48,113,133,t);
   if(soak<.04f)continue;
   for(int k=0;k<123;k++){
    float a=noise(k,j+5)*tau+.21f*sn(.13f*t+k);
    float h=height+.28f*soak+.39f*randpm(k,j)-.36f*pos(sn(.31f*t+k));
    float drip=frac(noise(k)+.024f*t);
    if(k%5==0)h-=sq(drip)*3.7f;
    V q=bottle(t,j)(xz(a)*(1.17f+.51f*noise(k,4))+Y*h);
    float sz=(.08f+.266f*noise(k,2))*soak;
    if(k%5==0)sz*=S(1,.84f,drip);
    pearl(s,q,sz,8);
    if(k%5==0&&drip<.94f){
     V tip=bottle(t,j)(xz(a)*1.48f+Y*height);
     s.sweep(q,q+Y*.87f,tip-Y*.56f,tip,.42f*sz,foam,FOAM,7,6);
    }
   }
  }
 }
 for(int j=0;j<110;j++){
  float f=frac(t*.052f+noise(j,9)),a=angle(t,0);
  float u=noise(j,3);
  if(active(u)<.42f)continue;
  V p=flow(t,u)+xz(a+tau*noise(j,14))*f*(2.31f+1.48f*noise(j,6))+Y*(3.1f*f-6.3f*sq(f));
  float size=(.044f+.123f*noise(j,1))*(1-.69f*f);
  s.egg(p,{size,size*1.16f,size},clem,s.control?WATER:FOAM,7,5);
 }
}
V env(V r){
 float light=g(r.x,-.61f,.034f)+g(r.x,.44f,.073f)+g(r.z,.83f,.065f);
 float edge=g(r.y,.36f,.068f);
 return V(6,36,34)+V(53,88,75)*pos(r.y)+V(218,255,236)*light+V(241,188,58)*edge;
}
void shoot(Studio&s){
 float t=s.frame,zoom=window(4,42,111,142,t);
 V centre=(base(t,0).p+base(t,1).p)*.5f;
 V aim=centre+V(1.8f,15.62f+6.62f*zoom,0);
 V eye=aim+V(-3+8*s.t,3.51f-1.81f*zoom,56-5*zoom);
 s.eye(eye,aim,1.04f+.36f*zoom);
 V light(43,55,61);
 s.shadows(1100,light,aim,1.33f);
 carousel(s,t);
 for(int i=-3;i<=4;i++){volume(s,t,i);jet(s,t,i);}
 bridge(s,t);
 s.develop([&](Surface q,int x,int y){
  V n=q.n,v=q.view,l=unit(light-q.p),r=refl(-v,n);
  float nd=pos(dot(n,l));
  float vis=s.visibility(q.p,.079f);
  float rim=pow4(1-dot(n,v));
  V c=foundry(q,l,vis,1-.44f*s.ao(x,y,.39f));
  if(q.mat==WATER){
   c=V(194,87,13)*(.68f+.36f*nd)+env(r)*.39f+V(255,231,139)*(rim*.37f+.73f*spec(dot(unit(v+l),n),32));
  }
  if(q.mat==FOAM){
   float glint=spec(dot(unit(l+v),n),64);
   c=mix(V(76,135,128),V(245,239,203),.43f+.43f*nd+.18f*n.y);
   c+=V(87,99,101)*(glint+.87f*rim+.13f*pos(-n.x));
   c+=env(r)*(.13f+.18f*rim);
   c*=1-.53f*s.ao(x,y,.54f);
  }
  if(q.mat==CHROME)c=mix(c,env(r),.59f);
  if(q.p.z < -67)c*=.93f-.45f*S(19,36,q.p.y);
  return c;
 });
 Studio glassLayer(s.w,s.h,2,s.frame,'c');glassLayer.cam=s.cam;
 for(int i=-3;i<=4;i++)shell(glassLayer,t,i);
 glassLayer.raster<false>();
 auto behind=s.color;
 for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
  V c;
  int k=i+j*s.w;
  for(int a=0;a<2;a++)for(int b=0;b<2;b++){
   int q=(2*i+a)+s.W*(2*j+b);
   auto h=glassLayer.hits[q];
   if(h.t<0||s.hits[q].depth>h.depth){c+=behind[k];continue;}
   Surface w=glassLayer.surface(h);
   V n=w.n,v=w.view,r=refl(-v,n);
   float edge=pow4(1-dot(n,v));
   float dist=1/h.depth;
   V disp=n*(1.43f*s.w/dist);
   int u=clamp(int(i-disp.x),0,s.w-1),l=clamp(int(j+disp.y*.48f),0,s.h-1);
   V trans=mix(behind[k],behind[u+s.w*l],.71f);
   float ring=w.mat==GLAZE?.69f:0.f;
   V tint=mix(V(.51f,.86f,.55f),V(.043f,.30f,.18f),sat(.32f+edge+ring));
   V result=trans*tint+env(r)*(.32f+.51f*edge+.27f*ring)+V(9,53,33)*edge+V(0,16,6);
   if(w.mat==INSET){
    float a=len(V(w.u,w.v));
    float rays=g(teeth(8.f*atan2f(w.v,w.u)/tau),0,.054f)*S(.1f,.26f,a)*S(.71f,.62f,a);
    float seal=g(a,.78f,.073f)+.7f*g(a,.93f,.029f)+g(a,.21f,.069f)+rays;
    result=mix(result,gold,.91f*sat(seal));
   }
   s.z[k]=max(s.z[k],h.depth);
   c+=result;
  }
  s.color[k]=c*.25f;
 }
 s.finish(.17f,.25f,1.44f,len(eye-aim)-1,26);
}
}
