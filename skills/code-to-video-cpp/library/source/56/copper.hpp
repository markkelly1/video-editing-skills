#pragma once
namespace copper{
const V ivory=rgb(0xffe0aa),turquoise=rgb(0x185461),navy=rgb(0x15313f),copper=rgb(0xf4602d),oxide=rgb(0x762b23),blue=rgb(0x1d4254);
constexpr float roll=41.5f,gap=1.58f,feed=2.37f;
float thickness(float x){
 if(x<-24)return 8.f;
 if(x>=0)return gap;
 return min(8.f,gap+roll-sqrt(sq(roll)-sq(x)));
}
float span(float x){return 48.f+16*S(-23,3,x);}
struct Flux{
 static constexpr int steps=512;
 float table[steps+1]={};
 float amount,front;
 Flux(float t){
  float h=27.f/steps;
  for(int i=0;i<steps;i++){
   float x=(i+.5f)*h-24;
   table[i+1]=table[i]+h*(thickness(x)*span(x))/(8.f*48);
  }
  amount=t*feed-95.f;
  float a=-163,b=1255;
  for(int j=0;j<19;j++){
   float u=.5f*(a+b);
   if(mass(u)>amount)b=u;else a=u;
  }
  front=min(.5f*(a+b),478.f);
 }
 float mass(float x)const{
  if(x<=-24)return x+24;
  if(x>=3)return table[steps]+(x-3)*gap*64/(8*48);
  float p=steps*(x+24)/27;
  int i=min(int(p),steps-1);
  return mix(table[i],table[i+1],frac(p));
 }
};
struct Rolling{
 float t;bool control;Flux flow;
 Rolling(Studio&s):t(s.frame),control(s.control),flow(t){}
 V station(float x,float side,float layer=1)const{
  float m=flow.amount-flow.mass(x);
  float curve=S(-21,3,x);
  float edge=pow4(abs(side));
  float buckle=0;
  float pull=S(4,57,x)*S(0,8,m);
  if(!control){
   // A compression wave travels at a fraction of the outgoing strip speed.
   float phase=.109f*x-.322f*t+side*.46f+.41f*sn(2.2f*side+.057f*t);
   float wave=.5f+.5f*sn(phase);
   float fold=sq(wave);
   buckle=pull*((1.33f+2.75f*sq(side))*fold+.44f*edge*sq(sn(.065f*x-.13f*t+side*2)));
  }
  float damage=value(m*.31f,side*16.4f);
  float z=side*(span(x)+edge*(.37f*damage+.21f*sn(.77f*m)));
  float y=layer*thickness(x)+buckle+(.19f*damage+.12f*sn(side*43+m*.78f))*(1-curve);
  y+=1.18f*pow4(side)*g(m,0,4);
  x-=(3.13f*sq(side)+.47f*value(side*8,0))*S(7,0,m);
  return V(x,y,z);
 }
};
void ribbon(Studio&s,Rolling A){
 float front=A.flow.front;
 int slices=int(ceilf((front+327.f)/1.94f));
 auto at=[&](float u){return min(front,-327.f+1.94f*roundf(u*slices));};
 for(float j:{-1.f,1.f}){
  s.grid(slices,66,j>0?FILM:OXIDE,[&](float u,float v){
   float x=at(u),r=v*2-1;
   V p=A.station(x,r,j);
   return Point(p,copper,A.flow.amount-A.flow.mass(x),r*48);
  });
  s.grid(slices,3,EXPOSED,[&](float u,float v){
   float x=at(u);
   return Point(A.station(x,j,2*v-1),copper,A.flow.amount-A.flow.mass(x),v*6);
  });
 }
 s.grid(72,3,EXPOSED,copper,103,16,[&](float u,float v){return A.station(front,2*u-1,2*v-1);});
}
void cylinders(Studio&s,float t){
 float travel=t*feed;
 for(int k:{-1,1}){
  V p(0,k*(roll+gap),0);
  V c=k>0?steel:slate;
  s.grid(108,14,CHROME,[&](float u,float v){
   float angle=tau*u+k*travel/roll;
   return Point(p+xy(angle)*roll+Z*(v*147-73.5f),c,u*tau*roll,v*147);
  },true);
  for(int j:{-1,1}){
   V a=p+Z*(73.5f*j);
   if(j>0){
    s.cylinder(a,a+Z*1.8f,41.41f,40.84f,navy,IRON,57);
    for(float r:{38.9f,36.8f,16.1f,12.7f})s.ring(a+Z*1.84f,Z,r,1.36f,silver,STEEL,46,6);
    for(int i=0;i<18;i++){
     V u=xy(tau*i/18+k*travel/roll);
     bolt(s,a+Z*2+u*31,Z,1.76f);
     s.plank(a+Z*2+u*16,a+Z*2+u*25,4.5f,3.1f,blue,LACQUER);
    }
    s.cylinder(a+Z*1.82f,a+Z*7,10.4f,10.3f,brass,GOLD,24);
    bolt(s,a+Z*7,Z,5);
    continue;
   }
   s.cylinder(a,a+Z*(j*6.3f),41.4f,38.8f,blue,IRON,54);
   s.cylinder(a+Z*(j*6.3f),a+Z*(j*26.3f),27.2f,27,steel,STEEL,39);
   s.cylinder(a+Z*(j*20.3f),a+Z*(j*38.3f),21.6f,20,slate,IRON,36);
   for(float r:{19.f,31.f,38.f})s.ring(a+Z*(j*6.4f),Z,r,1.36f,silver,CHROME,43);
   for(int n=0;n<16;n++){
    V v=xy(tau*n/16+k*travel/roll);
    bolt(s,a+Z*(j*7)+v*32.81f,Z*j,1.71f);
   }
   for(int n=0;n<8;n++){
    V v=xy(tau*n/8+k*travel/roll);
    s.plank(a+Z*(j*39)+v*5,a+Z*(j*39)+v*18,4.6f,5.21f,turquoise,LACQUER);
   }
   s.ring(a+Z*(j*38),Z,21.1f,1.86f,brass,GOLD,37);
   s.cylinder(a+Z*(j*38),a+Z*(j*43),8.73f,7.4f,turquoise,LACQUER,21);
   bolt(s,a+Z*(j*43),Z*j,4.5f);
  }
 }
 for(int k:{-1,1}){
  if(k>0)continue;
  float z=k*95;
  V base(0,-76,z);
  s.box(base,{113,24,43},turquoise,LACQUER);
  for(int j:{-1,1}){
   float x=j*42.f;
   V a(x,-74,z),b(x,122,z);
   s.cylinder(a,b,10.5f,10.5f,turquoise,LACQUER,18);
   s.cylinder(a+Y*12,b-Y*11,6.33f,6.55f,silver,STEEL,18);
   for(float h:{-68.f,-24.f,24.f,64.f,101.f}){
    s.cylinder({x,h,z},{x,h+4.2f,z},13,13,steel,STEEL,19);
    s.ring({x,h+3.74f,z},Y,13,1.86f,brass,GOLD,19,6);
   }
   pipe(s,{x,89,z},{x+26*j,113,z+18},{x+19*j,146,z},{x,146,z},2.71f,soot);
  }
  s.box({0,111,z},{125,26,42},turquoise,LACQUER);
  s.box({0,109,z+23},{90,13,4},redOx,LACQUER);
  for(int j=-3;j<=3;j++)bolt(s,{14.f*j,109,z+25},Z,2.37f);
 }
 for(int i=-8;i<=11;i++){
  if(abs(i)<2)continue;
  V c(i*33.f,-12.8f-(i<0?6.51f:0),0);
  s.cylinder(c-Z*74,c+Z*74,11.1f,11.1f,slate,STEEL,28);
  for(int k:{-1,1}){
   V a=c+Z*(k*73.f);
   s.ring(a,Z,10.68f,1.1f,steel,STEEL,20,5);
   s.cylinder(a,a+Z*(k*12),6.88f,6.88f,brass,GOLD,17);
   bolt(s,a+Z*(k*11),Z*k,3.47f);
   s.box(a+V(0,-11,5*k),{18,23,8},turquoise,LACQUER);
  }
 }
 for(int k:{-1,1}){
  s.box({42,-42,k*77.f},{646,13,14},steel,IRON);
  s.box({42,-32,k*77.f},{646,5,11},blue,LACQUER);
 }
}
void millroom(Studio&s){
 s.box({0,-95,0},{961,21,813},slate,MATTE);
 for(int i=-8;i<10;i++){
  float x=78*i;
  s.box({x,135,-297},{76,496,19},navy,WALL);
  for(int j=0;j<3;j++){
   V a(x,78+j*105,-285);
   s.box(a,{64,87,7},rgb(0x72acc1),BULB);
   s.box(a+Z*5,{3,87,6},navy,IRON);
   s.box(a+Z*5,{64,3,6},blue,IRON);
  }
  s.box({x-38,109,-224},{8,522,12},steel,IRON);
  s.plank({x-38,166,-224},{x+38,64,-224},8,7,redOx,LACQUER);
  s.cylinder({x,41,-165},{x,313,-165},2.11f,2.11f,steel,STEEL,8);
  s.egg({x,45,-165},{4.5f,9.4f,4.5f},ivory*1.42f,BULB,11,7);
 }
}
V windowBank(V p,V r,float rough){
 // Project tilted bands of roof glass and two reflected runs of travelling lamps.
 float k=(178-p.y)/max(.087f,r.y);
 V h=p+r*k;
 float x=h.x+.226f*h.z,z=h.z-.124f*h.x;
 float panel=S(.028f-rough,.056f+rough,teeth(x/74))*S(.021f-rough,.042f+rough,teeth(z/224));
 float bank=S(.042f,.19f,teeth(x/445));
 float strip=S(.043f,.012f,teeth(x/177));
 float truss=S(.025f,.006f,teeth(x/117+z/155));
 float sky=S(-.024f,.164f,r.y);
 V c=V(25,12,14)+V(37,48,56)*sky;
 c+=V(211,237,252)*(panel*bank*(1-.82f*truss)*sky);
 c+=V(253,119,39)*(strip*.82f*sky);
 c+=V(78,162,191)*g(r.y,.213f,.057f);
 return c;
}
void shoot(Studio&s){
 Rolling A(s);float t=s.frame;
 float orbit=S(12,126,t);
 float side=window(26,45,55,80,t);
 float angle=mix(-.53f,.978f,orbit);
 V target(mix(-54.f,93.f,orbit),-.5f+.84f*orbit,62*side);
 V eye=target+V(sn(angle)*244,mix(101+16*sn(orbit*pi)-69*orbit,9.3f,side),cs(angle)*244);
 s.eye(eye,target,1.05f+.238f*side+.089f*sn(pi*orbit));
 V key(-147,312,-164);
 s.shadows(1180,key,{22,0,0},.92f);
 millroom(s);cylinders(s,t);ribbon(s,A);
 s.develop([&](Surface q,int x,int y){
  V p=q.p,n=q.n,v=q.view,r=refl(-v,n),l=unit(key-p);
  float vis=s.visibility(p,.81f);
  float ao=1-.43f*s.ao(x,y,5);
  V c=foundry(q,l,vis,ao,V(.4f,.53f,.72f),V(.9f,.96f,1.13f));
  if(q.mat==CHROME){
   V env=windowBank(p,r,.016f);
   float ring=sn(q.v*1.86f+value(q.u*.31f,q.v*.73f));
   c=mix(c,env,.61f);
   c=mix(c,V(218,71,39)+V(71,47,22)*ring*.14f,g(r.y,-.41f,.17f)*.76f);
   c*=.94f+.061f*ring+.048f*value(q.u*.38f,q.v*1.57f);
  }
  if(q.mat==FILM||q.mat==OXIDE||q.mat==EXPOSED){
   float u=q.u,w=q.v;
   float rolled=S(-22,4,p.x),wear=value(u*.34f,w*1.37f),dent=wave(u*.13f,w*.21f);
   float oxide=wave(u*.062f,w*.071f);
   float scratch=g(teeth((w+.048f*sn(.25f*u)+.14f*dent)/2.37f),0,.029f);
   float across=g(teeth((u+w*.21f+.43f*dent)/15),0,.014f);
   float streak=.64f*value(u*.081f,w*4)+.36f*value(u*.53f,w*2.21f);
   r=unit(r+V(dent,wear,streak)*mix(.049f,.0028f,rolled));
   V sky=windowBank(p,r,.041f);
   V metal=V(192,62,29)+V(19,9,5)*oxide;
   V raw=V(139,41,19)+V(82,39,11)*(dent+oxide)+V(45,19,10)*wear;
   float edge=pow4(1-dot(n,v));
   c=mix(raw,metal,rolled)*(.48f+.22f*vis+.26f*edge);
   c+=sky*V(.94f,.55f,.41f)*(.49f+.37f*rolled);
   c+=V(65,36,22)*(.36f*scratch+.19f*across+.31f*streak);
   c+=V(65,27,16)*(g(w,-47.2f,.74f)+g(w,47.2f,.74f));
   // Long, uninterrupted side light. Its reflected height isolates the strain normal.
   float k=(-136-p.z)/min(-.12f,r.z);
   V reflected=p+r*k;
   float delta=reflected.y-37.5f;
   float light=S(8.7f,3.4f,abs(delta))+.44f*g(delta,0,14.f);
   float fill=g(reflected.y,82.f,31.f);
   float floor=g(reflected.y,-21,13);
   V patina=V(108,35,26)+V(74,31,15)*S(0,53,reflected.y)+V(77,56,45)*edge;
   V polished=patina+V(163,136,121)*light+V(66,61,57)*fill-V(81,36,23)*floor;
   polished+=V(22,16,14)*(streak+.46f*scratch+.24f*across);
   polished+=V(38,13,7)*g(abs(w),47.12f,.69f);
   c=mix(c,polished,rolled);
   if(q.mat==EXPOSED)c=V(143,45,24)*(1+.14f*streak)+V(85,38,14)*g(q.v,5.8f,.43f);
   c+=V(77,16,4)*g(p.x,3,11);
   c*=(q.mat==FILM?mix(ao,1.f,S(4,31,p.x)):ao);
  }
  return mix(c,V(33,68,89),.31f*S(288,572,len(p-eye)));
 });
 s.finish(.18f,.25f,1.6f,len(eye-target)-27,7);
}
}
