#pragma once
namespace cutter{
constexpr float drumX=-26,drumY=34,R=42.5f,omega=.178f,speed=2.12f;
const V yellow=rgb(0xffb117),hull=rgb(0xff7418),grey=rgb(0x394049),asphalt=rgb(0x292933);
const V start={22,16,15},end={196,104,15};
float laneTurn(int lane,float t){return omega*t+.238f*abs(lane-18);}
float paint(float x,float z){
 float stripe=teeth((x+23)/94)*94-20.5f;
 float edge=max(stripe,abs(z)-77.5f);
 return S(.39f,-.64f,edge+1.61f*value(x*.68f,z*.44f)+.53f*value(x*1.12f,z*1.38f));
}
void sunrise(Studio&s,float t){
 for(int i=-17;i<=15;i++){
  float x=i*64.f+fmodf(t*speed,1040.f),d=-390-281*noise(i);
  float h=49+193*noise(i,228);
  s.box({x,h*.5f,d},{61,h,73},dusk,WALL);
  s.box({x,h,d},{38,12,31},slate,WALL);
  if(i%3==0)s.cylinder({x,h,d},{x,h+42,d},2,1,slate,IRON,6);
  for(int j=0;j<4;j++){
   s.box({x-22+j*14.f,h*.58f,d+38},{7.1f,h*.64f,1.2f},rgb(0x907678),WALL);
  }
 }
 s.box({0,4,-168},{1700,16,26},slate,IRON);
 s.box({0,27,-180},{1700,2,2},amber,MATTE);
 for(int i=-10;i<9;i++){
  float x=i*88+t*speed;
  s.box({x,15,-180},{2.8f,31,3.8f},amber,MATTE);
  s.box({x,19,-174},{15,17,2},redOx,SATIN);
  s.box({x,19,-172},{14,6,2},chalk,SATIN);
 }
}
void roadway(Studio&s,float t){
 s.grid(157,199,FLOOR,grey,1,1,[&](float u,float v){
  float x=drumX+308*(u*2-1),z=237*(v*2-1);
  float local=x-speed*t;
  int lane=clamp(int((z+76)/4.1f),0,36);
  float a=laneTurn(lane,t);
  float phase=teeth((a-1.5f*pi)/tau*6);
  float last=(frac((a-1.5f*pi)/tau*6))*tau/(6*omega);
  float edge=abs(z)-79;
  float tooth=teeth(z/4.12f+.013f*sn(.16f*local));
  float dev=value(local*.41f,z*.17f);
  float plunge=S(drumX-13+phase*9,drumX+6,x);
  float mask=S(1.6f,-1.9f,edge+dev*2);
  float height=.24f*dev+.14f*sn(z*6.3f);
  if(!s.control)height-=(7.62f+1.91f*tooth-.38f*sn(.51f*(x-drumX+speed*last)))*mask*plunge;
  return V(x,height,z);
 });
}
void mill(Studio&s,float t){
 V o(drumX,drumY,0);
 s.cylinder(o-Z*76,o+Z*76,29.1f,29.1f,grey,IRON,46);
 for(int i=0;i<37;i++){
  V p=o+Z*(-74+i*4.1f);
  for(int j=0;j<6;j++){
   float a=laneTurn(i,t)+tau*j/6;
   V r=xy(a),q=xy(a+.5f*pi),base=p+r*28;
   s.plank(base-q*2.2f,base+r*7.92f+q*.43f,7.6f,4.07f,i%4?grey:slate,IRON,Z);
   s.cylinder(base+r*6-q*.1f,p+r*40+q*3,2.7f,1.4f,steel,STEEL,8);
   s.cylinder(p+r*39.8f+q*2.96f,p+r*R+q*4.44f,1.61f,.72f,silver,CHROME,7);
  }
 }
 for(int k:{-1,1}){
  V p=o+Z*(76*k);
  s.cylinder(p,p+Z*(3*k),28.91f,28.42f,slate,IRON,37);
  for(float r:{27.f,22.6f,13.7f})s.ring(p+Z*(3*k),Z,r,1.13f,r>24?yellow:steel,STEEL,36,7);
  s.cylinder(p+Z*3,p+Z*7,12,10,steel,STEEL,22);
  for(int j=0;j<12;j++){
   V arm=xy(t*omega+j*tau/12);
   bolt(s,p+Z*(3*k)+arm*18.6f,Z*k,1.77f);
   s.plank(p+Z*(3*k)+arm*12,p+Z*(3*k)+arm*15,2.5f,3,steel,IRON);
  }
 }
 // Cantilever over the rotating drum, side steps and alternating wear plates
 s.box({-33,96,-16},{109,22,150},yellow,LACQUER);
 s.box({-36,111,-9},{99,10,116},slate,IRON);
 s.box({-40,127,-9},{71,23,93},hull,LACQUER);
 for(int k:{-1,1}){
  float z=k*81.f;
  V a=o+Z*z,b(-3,93,z);
  s.plank(a,b,18,6,yellow,LACQUER);
  s.plank(a+Z*(4*k),b+Z*(4*k),8,4,redOx,LACQUER);
  s.cylinder(a,a+Z*(7*k),10,9,yellow,LACQUER,20);
  bolt(s,a+Z*(7*k),Z*k,4.2f);
  s.plank({-89,86,z},{22,86,z},7,8,hull,LACQUER);
  s.box({-33,96,z},{113,17,6},yellow,INSET);
  for(int j=0;j<9;j++)bolt(s,{-85+13.f*j,96,z+3},Z,1.55f);
  for(float v:{12.f,25.f}){
   V top(-73+v,109,z+6);
   pipe(s,top,top+V(-51,-21,4),a+V(-36,24,10),a+V(-2,7,11),2.07f,soot);
  }
  s.plank({-84,81,z},{-88,59,z},7,7,yellow,LACQUER);
  s.box({-88,65,z},{5,16,12},soot,RUBBER);
  s.egg({-91,66,z},{2.2f,5.1f,4.2f},cream*1.76f,BULB,14,8);
  for(int j=0;j<4;j++)s.box({-90.f,60+4*j*1.f,z},{2,.81f,12},slate,IRON);
 }
 for(int j=0;j<7;j++)s.box({-69+9.f*j,127,38},{4,14,2.8f},soot,RUBBER);
}
void conveyor(Studio&s,float t){
 V dir=unit(end-start),n=unit(cross(Z,dir));
 float length=len(end-start);
 s.plank(start-n*2,end-n*2,4,91,soot,RUBBER);
 for(int k=0;k<15;k++){
  V p=start+dir*fmodf(k*14.3f+t*3.84f,length);
  s.box(p,{2.53f,3.51f,88},slate,IRON,Frame{{},dir,n,Z});
 }
 for(int j=0;j<=9;j++){
  V p=mix(start,end,j*.11111f)-n*8.4f;
  s.cylinder(p-Z*48,p+Z*48,7.72f,7.72f,grey,IRON,17);
  for(int k:{-1,1}){
   V q=p+Z*k*48;
   s.ring(q,Z,6.3f,.97f,silver,STEEL,20,5);
   bolt(s,q,Z*k,2.71f);
  }
 }
 for(int k:{-1,1}){
  V a=start+Z*(45*k),b=end+Z*(45*k);
  s.plank(a-n*18,b-n*18,8,6,yellow,LACQUER);
  s.plank(a+n*1,b+n*1,4,4,steel,STEEL);
  for(int j=0;j<4;j++){
   V p=mix(a,b,.19f+.21f*j);
   s.plank(p,p-n*19,4,9,yellow,LACQUER);
   bolt(s,p+Z*4,Z,1.42f);
  }
 }
 s.plank(start+dir*13-n*19,start+dir*114-n*26,8,9,slate,IRON);
 V tail=start+dir*145-n*19-Z*24;
 s.cylinder({34,11,-31},tail,7,7,yellow,LACQUER,14);
 s.cylinder(mix(V(34,11,-31),tail,.42f),tail,7.51f,7.51f,steel,STEEL,15);
 bolt(s,tail,Z,5.7f);
}
void chips(Studio&s,float t){
 if(s.control)return;
 V d=unit(end-start),n=unit(cross(Z,d));
 for(int tick=int(t)-73;tick<=int(t);tick++){
  for(int j=0;j<14;j++){
   int id=(tick+100)*31+j;
   float age=t-tick-noise(id);
   if(age<0)continue;
   float z0=(j-6.5f)*10.83f+3*randpm(id,1);
   float source=drumX-(t-age)*speed+3*randpm(id,2);
   float white=paint(source,z0);
   float size=1.18f+2.79f*noise(id,5);
   float duration=13.7f+2.9f*randpm(id,4);
   V pos;Frame f;
   float yaw=randpm(id,9);
   float spin=randpm(id,8)*tau;
   float launch=age-duration;
   if(launch<0){
    float a=age/duration;
    float angle=-pi*.5f+1.49f*min(1.f,a*1.47f);
    V lift=V(drumX,drumY,z0)+xy(angle)*(41.3f+size);
    V belt=start+Z*(z0*.54f)+n*(size+2);
    float fling=sn(pi*a);
    pos=mix(lift,belt,S(.44f,1,a))+Y*((10+18*noise(id,7))*fling);
    pos+=Z*(fling*(11+22*noise(id,2)))+X*(fling*(7.71f+12.2f*noise(id,42)));
    if(j==13||j==12){
     // Outside picks carry a few pieces clear of the cheeks, exposing the whole arc of transfer.
     V lip=V(drumX-7,-5,73+1.9f*(j-12));
     V crest=V(drumX+47,4+22*noise(id,6),92+5*noise(id,12));
     V turn=V(56+11*noise(id,4),42+26*noise(id,31),81);
     pos=cubic(lip,crest,turn,belt+d*7,a);
    }
    f=pose(pos,yaw*(1-a),.51f*sn(pi*a),spin*sn(pi*a));
   }else{
    float travel=launch*3.84f;
    float off=max(0.f,travel-len(end-start));
    float jitter=2.2f*randpm(id,8);
    pos=start+d*(travel+jitter+(j>=12?7.f:0.f))+Z*(z0*.54f)+n*(size+2.7f+1.2f*randpm(id,2));
    pos.y-=.024f*off*off;
    f=pose(pos,yaw*.27f,.23f*randpm(id,12),.523f+.12f*randpm(id,4)+off*.077f*spin);
   }
   if(launch>0&&launch<16){
    float hop=sn(pi*launch/16)*pow4(noise(id,16));
    f.p+=n*hop*18;
    f=f.child(pose({},.81f*hop,1.66f*hop,1.4f*hop));
   }
   V stone=V(57,56,63)*(.76f+.48f*noise(id,17));
   int sides=5+(id%3);
   auto pt=[&](float u,float v){
    int j=int(.5f+u*sides)%sides;float a=j*tau/sides+.16f*randpm(id,j);
    float w=.88f+.42f*noise(id,j+17);
    return f((xz(a)*w*(.79f+.21f*v)+Y*((v-.5f)*1.31f+.083f*randpm(id,j+83)))*size);
   };
   s.grid(sides,1,POWDER,stone,size*6,size,[&](float u,float v){return pt(u,v);});
   if(white>.4f)s.grid(sides,1,PRINT,V(192,177,147),size*6,size,[&](float u,float v){
    V normal=unit(pt(u,1)-f.p);return pt(u,.65f+.35f*v)+normal*.039f;
   });
   s.grid(sides,1,PRINT,mix(stone,V(225,219,190),white),size*6,size,[&](float u,float v){
    return mix(f.p+f.y*(size*.68f),pt(u,1),max(v,.0001f));
   });
  }
 }
}
void shoot(Studio&s){
 float t=s.frame;
 V from(-141+267*s.t,143+28*sn(pi*s.t)+47*s.t,337+20*sn(pi*s.t));
 V aim(-14+60*s.t,21+10*s.t,12);
 s.eye(from,aim,1.018f+.064f*sn(pi*s.t));
 V sun(-245,361,-213);
 s.shadows(1340,sun,{0,12,0},1.17f);
 s.def=rgb(0xffcf89);
 sunrise(s,t);roadway(s,t);mill(s,t);conveyor(s,t);chips(s,t);
 s.develop([&](Surface q,int x,int y){
  float vis=s.visibility(q.p,.94f);
  V p=q.p,n=q.n;
  V light=unit(sun-p);
  if(q.mat==INSET){q.c=mix(yellow,soot,S(.21f,.24f,teeth((p.x+p.y*.67f)/24)));q.mat=LACQUER;}
  float ao=1-.58f*s.ao(x,y,6);
  V c=foundry(q,light,vis,ao);
  if(q.mat==FLOOR){
   float a=p.x-speed*t,z=p.z;
   float grain=value(a*1.12f,z*1.23f)+.43f*value(a*3.12f,z*3.23f);
   float layer=S(-2.6f,-.42f,p.y);
   float white=paint(a,z)*layer;
   float groove=teeth(z/4.12f+.016f*sn(a*.31f));
   V color=mix(V(33,35,46),V(64,63,66),layer);
   color=mix(color,V(222,218,202)*(1-.07f*pos(grain)),white);
   color*=1+.32f*grain+.16f*value(a*.17f,z*.23f);
   color*=mix(.74f+.89f*S(.026f,.34f,groove),1.f,layer);
   c=color*(V(.56f,.57f,.64f)+V(.72f,.48f,.25f)*vis)*ao;
   c+=V(31,24,14)*pow4(pos(dot(refl(-q.view,q.n),light)))*vis;
   c*=1-.28f*g(p.x,drumX,47)*S(101,67,abs(z));
  }else if(q.mat==POWDER||q.mat==PRINT){
   float grit=value(q.u*2.26f,q.v*2.38f);
   c=q.c*(.57f+.22f*vis+.12f*grit+.12f*n.y)*(.68f+.32f*ao);
   if(q.mat==PRINT)c+=q.c*.071f;
  }else if(q.mat==WALL){
   c=mix(c,V(249,148,84),.58f);
  }else if(q.mat==LACQUER){
   float chip=value(q.u*1.62f,q.v*.91f);
   c=mix(c,steel*.49f,.78f*S(.72f,.89f,chip));
   c+=q.c*(.21f+.21f*pos(n.z));
  }
  float dust=s.control?0:g(p.x,drumX+12,62)*g(p.y,14,27)*(.24f+.18f*wave(p.x*.061f-t*.074f,p.y*.058f));
  c=mix(c,V(187,142,97),dust);
  c=mix(c,V(255,194,116),.65f*S(-153,-522,p.z));
  return c;
 });
 s.finish(.14f,.26f,1.63f,len(from-aim)-35,8.6f);
}
}
