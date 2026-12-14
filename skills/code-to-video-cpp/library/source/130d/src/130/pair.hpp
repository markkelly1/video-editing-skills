#pragma once
#include "lens.hpp"
enum Coat {FACE=1, DOWN, WING, AURORA, NAPE, QUILL, EYE, EDGE, MANDIBLE, SPLIT, SHELL, SPANGLES};
float bell(float x,float m,float r){return gauss((x-m)/r);}
float beat(float x,float a,float b,float c,float d){return ss(a,b,x)-ss(c,d,x);}
float sine(float x,float k=.55f){return powf(sat(sin(PI*x)),k);}
V key=unit(V(-.37f,.67f,.92f)),sol=unit(V(.19f,.54f,-1));
const V gold=col(0xffac43),salt=col(0xffe6ba),pink=col(0xf05648),rust=col(0xbf2f39),
        velvet=col(0x1c1528),night=col(0x142b52),teal=col(0x12a4a5),jade=col(0x0b596a);
// A feather has a bent centre rib and two pitched vanes. Positive depth lifts
// the nearer surface above the next row, leaving room for contact shadow.
struct Quill {
 V root,knee,end,side,N,c,tint;
 float w,index;
 int type;
 V spine(float t)const{
  return mix(mix(root,knee,t),mix(knee,end,t),t);
 }
 V point(float x,float y)const{
  float rib=sine(y,type==AURORA?.66f:.58f);
  float fan=1;
  if(type==AURORA)fan=.34f+.78f*ss(.16f,.89f,y);
  if(type==NAPE)fan=1.13f-.39f*y;
  float serration=1-.036f*sq(x)*(1+sin(y*95+index));
  float u=w*rib*fan*serration;
  float lift=.31f-.34f*abs(x)-.11f*x*x;
  float h=clip(y+.086f*abs(x)*rib);
  V q=spine(h);
  return q+side*(u*x*(1+.087f*x))+N*(u*lift);
 }
 void paint(Stage& S)const{
  int du=type==AURORA?10:6,dv=type==AURORA?36:(type==WING?19:10);
  S.mesh(du,dv,[&](float u,float v){
   float x=u*2-1;
   V p=point(x,v);
   V color=mix(c,tint,ss(.19f,.949f,v));
   if(type==AURORA){
    float marking=sq(x/.71f)+sq((v-.789f)/.145f);
    color=mix(color,salt,ss(1.12f,.84f,marking));
    color=mix(color,velvet,ss(.84f,.57f,marking));
    color=mix(color,col(0x3fdec1),ss(.46f,.18f,marking));
   }
   if(type==WING){
    float m=ss(.77f,.96f,v);
    color=mix(color,salt,m*.38f);
   }
   return Point{p,color,V(x,v,index),type};
  });
  if(type==AURORA||(type==WING&&w>.131f)){
   S.pipe(type==AURORA?23:12,5,[&](float t){
    V p=point(0,t)+N*.001f;
    V color=mix(c,tint,.43f)+salt*.087f;
    return Point{p,color,.002f+w*.03f*(1-t),QUILL};
   });
  }
 }
};
struct Pair {
 float t;
 V kiss;
 struct Bird {
  float t,d,bow,lift,listen,pitch,yaw,roll,open,blink,blush,flutter,lean,wing,meet;
  bool left;
  V heart,base,head,tip,shank,nape,control1,control2;
  Axes A;
  V back,throat,chest,crestPrimary,crestTip,eyeRing,bill;
  vector<Quill> plumes;
  Bird(float time,float side,V kiss):t(time),d(side),left(d<0){
   auto h=[&](float a,float b){return ss(a,b,t);};
   auto b=[&](float a,float b,float c,float d){return beat(t,a,b,c,d);};
   auto g=[&](float a,float r){return bell(t,a,r);};
   back=left?col(0x18355d):col(0xd17859);
   throat=left?col(0x12b9ab):col(0xffe6b8);
   chest=left?col(0x1e777e):col(0xffb27e);
   crestPrimary=left?col(0x195fa0):col(0xc94940);
   crestTip=left?col(0x2ae2c0):col(0xffc14f);
   eyeRing=left?gold:col(0x832d35);
   bill=left?col(0xf98230):col(0xff9c52);
   bow=left?b(.48,1.32,1.57,2.39):b(2.16,2.97,3.21,3.92);
   listen=left?b(2.19,2.72,3.20,3.71):b(.47,1.04,1.67,2.15);
   lift=left?h(1.13,2.33):h(2.90,3.96);
   meet=h(left?3.54f:3.77f,left?4.68f:4.76f);
   float settle=h(4.65,5.37);
   flutter=g(left?1.94f:3.62f,.269f)*sin(t*26+side)+.37f*g(5.12,.23f)*sin(t*20);
   lean=.08f*sin(3*t+.7f*d)+.19f*bow+.12f*lift;
   wing=.079f*sin(4.18f*t+d)+.38f*bow+.81f*g(left?1.86f:3.47f,.38f)+.29f*g(4.47,.68f);
   pitch=(left?.106f:.283f)+.591f*bow+(left?.263f:-.393f)*listen-(left?.152f:.194f)*lift+.023f*sin(4*t+d);
   yaw=(left?1.31f:.92f)+.201f*listen+.209f*bow+.143f*lift+.069f*sin(3.11f*t+d);
   roll=d*(.193f*listen-.087f*bow+.055f*sin(4*t+d));
   pitch=mix(pitch,.452f+.146f*settle+.031f*sin(t*4)+d*.023f,meet);
   yaw=mix(yaw,1.42f+.023f*d,meet);
   roll=mix(roll,.04f*d,meet);
   blink=1-(left?b(.98,1.22,1.64,1.89)+b(2.87,2.94,2.97,3.13):b(.27,.39,.443,.57)+b(2.62,2.87,3.25,3.55));
   blink*=1-h(left?4.57f:4.72f,left?4.99f:5.18f);
   open=.17f*listen+.48f*g(left?2.1:3.71,.108f)+.24f*g(left?2.35:3.94,.067f);
   blush=h(2.18,4.81);
   A=Axes{}.turn(X,pitch).turn(Y,-d*yaw).turn(Z,roll);
   V where(d*((left?1.69f:1.87f)-.396f*bow-.192f*lift+.066f*sin(t*2.76f+d)),
     (left?.526f:.18f)-.661f*bow+.187f*listen+(left?.026f:.25f)*lift+.048f*sin(t*3+.4f*d),
     .049f+.223f*bow+.11f*listen);
   tip=V(0,-.112f,1.133f);
   head=mix(where,kiss-A(tip),meet);
   base=V(d*(1.53f-.533f*meet-.085f*bow),-1.78f-.096f*bow,.04f);
   heart=V(d*(1.93f-.53f*meet-.12f*bow),-1.568f+.067f*sin(t*3+d),-.237f);
   nape=loc(V(0,-.061f,-.19f));
   control1=base+V(d*(.43f+.893f*meet+.111f*listen),.756f-.077f*bow,.098f);
   control2=V(d*(2.37f-.48f*meet+.115f*bow),head.y-.014f+.22f*meet+.372f*bow,-.24f-.06f*bow);
  }
  V loc(V p)const{return head+A(p);}
  V center(float y)const{return bez(base,control1,control2,nape,y);}
  float width(float y)const{return .226f+.38f*sq(1-y)+.09f*ss(.73f,.995f,y);}
  V mantle(float a,float u)const{
   V n=unit(center(u+.003f)-center(u-.003f));
   V x=unit(cross(n,Z)),z=unit(cross(x,n));
   float w=width(u);
   return center(u)+x*(w*sin(a))+z*(w*1.08f*cos(a));
  }
  V hue(float a,float y)const{
   float light=ss(-.41f,.78f,cos(a)-.27f*d*sin(a)+.049f*sin(9*a));
   V c=mix(back,chest,light);
   c=mix(c,throat,ss(.12f,.92f,y)*light);
   return c;
  }
  V crown(float a,float y)const{
   float r=sqrt(sat(1-y*y));
   float x=.41f*r*sin(a),z=.526f*r*cos(a)+.029f*gauss((y+.23f)/.295f)*ss(-.08f,.51f,cos(a));
   float orbital=gauss((z-.134f)/.14f)*gauss((y-.083f)/.36f);
   x*=1-.093f*orbital+.068f*gauss((y+.25f)/.31f);
   return V(x,.404f*y-.033f*ss(.2f,.48f,z),z);
  }
  V markings(V p)const{
   float y=p.y,x=abs(p.x),z=p.z;
   V c=mix(back,throat,ss(.16f,-.24f,y-.19f*z));
   float mark=ss(1.04f,.81f,sq((y-.061f+.053f*z)/.181f)+sq((z-.104f)/.392f))*ss(.219f,.299f,x);
   c=mix(c,left?col(0x0e1425):col(0x7d3936),mark);
   float brow=ss(.056f,.014f,abs(y-.241f+.34f*sq(z-.12f)))*ss(-.282f,-.013f,z)*ss(.38f,.227f,z);
   c=mix(c,left?col(0x80fbd4):salt,brow);
   float cheek=ss(1,.76f,sq((y+.127f)/.111f)+sq((z+.018f)/.208f));
   c=mix(c,left?col(0xff6940):col(0xef6748),cheek*(.61f+.27f*blush)*ss(.198f,.30f,x));
   float line=ss(.081f,.018f,abs(y+.255f+.064f*z))*ss(.03f,.24f,z);
   c=mix(c,salt,.92f*line);
   return c;
  }
  void face(Stage& S,const Bird& mate);
  void coat(Stage& S);
  void fan(Stage& S);
  void fibres(Stage& S) const;
 };
 Bird dark,pearl;
 static V meeting(float t){
  return V(.071f*sin(3*t),.09f-.229f*ss(4.64f,5.32f,t)+.036f*sin(t*4),.249f+.033f*sin(t*2));
 }
 Pair(float f):t(f),kiss(meeting(t)),dark(t,-1,kiss),pearl(t,1,kiss){}
 void build(Stage& S){
  dark.coat(S);pearl.coat(S);
  dark.fan(S);pearl.fan(S);
  dark.face(S,pearl);pearl.face(S,dark);
 }
};
void Pair::Bird::face(Stage& S,const Bird& mate){
 S.mesh(97,65,[&](float u,float v){
  V p=crown(TAU*u,v*2-1);
  return Point{loc(p),markings(p),p,FACE};
 });
 for(float side:{-1.f,1.f}){
  float radius=.143f;
  V h(.337f*side,.048f,.148f);
  V center=loc(h);
  Axes W=A.turn(A.y,side*1.239f).turn(A.z,-side*.089f);
  V seek=mate.head+Y*.041f;
  if(!left)seek=mix(loc(V(0,-.43f,1.42f)),seek,ss(.35f,.63f,t));
  V sight=unit(mix(W.z,unit(seek-center),.373f)+Y*(listen*.116f-.087f*bow));
  S.oval(center,V(radius),sight,EYE,W,72,V(left?1.f:0.f,blink,0));
  for(float sign:{-1.f,1.f}){
   auto lid=[&](float u,float v){
    float h=(u-.5f)*PI;
    float m=.28f*cos(h)-.136f;
    float start=m+(sign>0?1.19f:-1.02f)*blink;
    float a=mix(start,sign*1.99f,v);
    float r=radius+.003f+.036f*sin(PI*v);
    return center+W(V(sin(h),sin(a)*cos(h),cos(a)*cos(h))*r);
   };
   S.mesh(46,16,[&](float u,float v){
    V p=lid(u,v);
    V c=mix(mix(markings(A.local(p-head)),eyeRing,.44f+.42f*blink),markings(A.local(p-head)),ss(.0f,.092f,v));
    return Point{p,c,A.local(p-head),SHELL};
   });
   S.pipe(39,7,[&](float u){return Point{lid(u,0),velvet,(sign>0?.013f:.007f)*sine(u),EDGE};});
  }
 }
 for(float s:{-1.f,1.f})S.oval(loc(tip+Y*(s*.093f*open)),V(.009f),velvet,SPLIT,A,10);
 // Two curved shells meet at the distal point. Their hinges remain under
 // the cheek when the birds answer one another.
 for(float side:{-1.f,1.f}){
  auto billSurface=[&](float a,float v){
   float h=.121f*pow(sat(1-v),.71f)+.005f;
   float w=.139f*pow(sat(1-v),.71f)+.005f;
   float r=sin(a);
   V p=V(w*cos(a),-.056f-.056f*v+.019f*sin(v*PI),.301f+.832f*v);
   float height=side>0?1:.72f;
   p.y+=side*(h*height*r+.093f*v*open+.006f*(1-v));
   return p;
  };
  S.mesh(35,43,[&](float u,float v){
   V p=billSurface(u*PI,v);
   V c=mix(bill,col(0xffc458),ss(.05f,.584f,v));
   c=mix(c,velvet,ss(.66f,.895f,v));
   if(side<0)c*=.73f;
   return Point{loc(p),c,p,MANDIBLE};
  });
  S.mesh(2,43,[&](float u,float v){
   V q=billSurface(u*PI,v);q.x=.139f*(2*u-1)*pow(sat(1-v),.71f);
   return Point{loc(q),velvet,q,SPLIT};
  });
  for(float edge:{0.f,PI}){
   S.pipe(29,6,[&](float v){V p=billSurface(edge,v);return Point{loc(p),velvet,.008f*pow(1-v,.47f),SPLIT};});
   if(side<0)continue;
   V q=billSurface(edge==0?.421f:PI-.421f,.286f);
   S.oval(loc(q),V(.012f,.017f,.041f),col(0x77322b),SPLIT,A,12);
  }
 }
}
void Pair::Bird::coat(Stage& S){
 // Underplumage remains continuous from the folded shoulders into the nape.
 S.mesh(67,60,[&](float u,float v){
  float a=u*TAU;
  return Point{mantle(a,v),hue(a,v)*.81f,V(a,v,d),DOWN};
 });
 S.mesh(69,44,[&](float u,float v){
  float a=u*TAU,b=(v-.5f)*PI;
  float y=sin(b),x=sin(a)*cos(b),z=cos(a)*cos(b);
  V p=heart+V(x*1.49f, y*.837f+.183f*x*d,.837f*z);
  return Point{p,mix(chest,back,ss(-.34f,.31f,x*d))*.77f,V(x,y,z),DOWN};
 });
 RNG R{12721u};
 for(int j=0;j<15;j++){
  float u=.122f+j*.058f;
  int count=31;
  for(int i=0;i<count;i++){
   float a=TAU*(i+.36f*(j%2)+.11f*R.s())/count;
   V root=mantle(a,u);
   float theta=a-.106f*sin(a)+.068f*R.s();
   V n=unit(root-center(u));
   V side=unit(mantle(a+.012f,u)-mantle(a-.012f,u));
   float width=this->width(u);
   float feather=R.span(.124f,.203f);
   float h=max(0.f,u-feather);
   V end=mantle(theta,h)+n*(.036f+.024f*wing);
   V middle=mantle((theta+a)*.5f,(h+u)*.5f)+n*(.077f+.027f*wing);
   V c=hue(a,u)*R.span(.92f,1.09f);
   V dye=mix(c,c*1.11f+throat*.056f,.69f+.15f*R.r());
   plumes.push_back({root-n*.034f,middle,end,side,n,c*.81f,dye,width*.172f,R.r(),NAPE});
  }
 }
 // Overlapping body coverts bridge the broad shoulder into the wing.
 for(int row=0;row<9;row++){
  float b=.094f+row*.145f;
  for(int i=0;i<29;i++){
   float a=-1.35f+.097f*(i+.49f*(row%2));
   auto shoulder=[&](float a,float b){
    float x=sin(a)*cos(b),y=sin(b),z=cos(a)*cos(b);
    return heart+V(d*x*1.49f,.837f*y+.183f*x,.837f*z);
   };
   float phase=a+.028f*R.s();
   float lat=b+.043f*R.s();
   V root=shoulder(phase,lat),n=unit((root-heart)*V(.54f,1,1));
   V side=unit(shoulder(a+.018f,b)-shoulder(a-.018f,b));
   V end=shoulder(phase+.074f,lat-.31f)+n*.059f;
   V knee=shoulder(phase+.047f,lat-.142f)+n*.097f;
   V c=mix(chest,back,ss(-.78f,.12f,phase))*R.span(.84f,1.f);
   plumes.push_back({root-n*.011f,knee,end,side,n,c*.68f,c*1.14f,.113f,R.r(),NAPE});
  }
 }
 // A folded wing rotates out of the shoulder, with primaries, secondaries
 // and coverts travelling as separate rows. Their rachises curve over the ribs.
 for(int row=0;row<4;row++){
  int count=14+row*2;
  float r=float(row)/3;
  for(int i=0;i<count;i++){
   float u=(i+.36f*(row%2))/(count-1);
   float spread=wing*(.94f-.26f*r)+.029f*sin(13*t-u*5);
   V root=heart+V(d*(-.49f+.88f*u+.13f*r),.43f-.176f*(1-u)+.14f*r,.52f+.12f*r);
   V end=heart+V(d*(-.729f+1.66f*u+1.47f*sq(u)*(1-.48f*r)),
        -.69f+.34f*u+.149f*sq(u)+.74f*r+spread*(.19f+.97f*u),
        .89f+.162f*r-.37f*sq(u));
   V N=unit(V(d*(u-.66f)*.34f,.11f+.52f*u,Z.z));
   V side=unit(cross(N,unit(end-root)));
   V middle=mix(root,end,.46f)+Y*(.127f+.62f*u)+Z*(.41f-.061f*r);
   V c=mix(back,crestPrimary,r*.59f+.12f*u);
   V c2=mix(c*1.27f,crestTip,(.31f+.53f*r)*(.34f+.61f*u));
   if(!left)c2=mix(c2,salt,.42f-.124f*u);
   float w=(.22f-.096f*r)*(.91f+.18f*R.r());
   plumes.push_back({root,middle,end,side,N,c*.65f,c2,w,R.r(),WING});
  }
 }
}
void Pair::Bird::fan(Stage& S){
 RNG F{91861u};
 float start=left?1.11f:2.63f;
 for(int j=0;j<2;j++){
  int count=j==0?17:11;
  for(int i=0;i<count;i++){
   float u=i/float(count-1);
   float phase=start+.33f*u+.11f*j;
   float rise=control?0.f:ss(phase,phase+.91f,t);
   if(!control)rise+=.086f*bell(t,phase+.87f,.171f);
   float nod=.095f*flutter+.045f*sin(6.38f*t-u*3)+.021f*F.s();
   float a=mix(-.33f+.41f*u,-.48f+2.071f*u,rise)+nod;
   float l=(.91f+.202f*sin(PI*u)+.074f*F.s())*(1-j*.24f);
   float along=cos(a)*l;
   float high=sin(a)*l;
   float q=left?1.f:-1.f;
   V root=loc(V(-q*(.073f+.072f*j),.12f+.16f*u,-.19f));
   // Lower vanes stay close to the nape. The crown fans about a transverse hinge.
   V local=V(-q*(.12f+.13f*j-.08f*u),.165f+high,-.307f-along);
   V end=loc(local);
   V knee=loc(mix(A.local(root-head),local,.58f)+V(.032f*d,.13f+.085f*rise,-.11f));
   V outer=unit(V(-d*.167f,.128f,1));
   V side=unit(cross(outer,end-root));
   V c=mix(crestPrimary,back,.34f*j);
   V tip=mix(crestTip,salt,.089f+.43f*(1-u)+.039f*F.s());
   if(!j&&i%3==0)tip=mix(tip,gold,.46f);
   plumes.push_back({root,knee,end,side,outer,c,tip,(j?.068f:.088f)*(.86f+.23f*F.r()),F.r(),AURORA});
  }
 }
 for(auto &q:plumes)q.paint(S);
}
