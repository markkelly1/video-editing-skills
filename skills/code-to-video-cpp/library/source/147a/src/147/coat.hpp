#pragma once
#include "film.hpp"
struct Vixen{
 Frame &b;float t;
 V auburn=V(.512f,.087f,.018f),ginger=V(.832f,.207f,.037f),cream=V(1.03f,.938f,.793f),umber=V(.029f,.012f,.006f);
 V right,up,rear,root;
 V sun=norm(V(-1.f,.913f,.219f));
 float turn,tilt,blink;
 Vixen(Frame& b,float t):b(b),t(t){
  turn=S(.919f,2.638f,t);
  float jaw=.641f*(1-turn)-.088f*S(2.61f,3.28f,t)+.039f*S(4.171f,5.116f,t);
  tilt=.017f+.138f*(S(3.42f,4.11f,t)-.82f*S(4.813f,5.711f,t));
  float nod=.073f+.094f*bump((t-1.83f)*2)-.102f*turn+.034f*sinf(2.211f*t);
  right=X.rz(tilt).rx(nod).ry(jaw);up=Y.rz(tilt).rx(nod).ry(jaw);rear=cross(right,up);
  root=V(.011f*(turn-.5f),.0016f*sinf(t*3.49f)-.0048f*bump((t-1.749f)*2.981f),.018f);
  blink=max(S(1.514f,1.597f,t)*S(1.723f,1.603f,t),S(4.47f,4.56f,t)*S(4.728f,4.563f,t));
 }
 V vector(V a){return right*a.x+up*a.y+rear*a.z;}
 V P(V p){return root+vector(p);}
 V tint(V q,V n,V colour,float scatter=.42f){
  V v=norm(b.eye-q);
  float light=2.437f*sat(dot(sun,n)),sky=.196f*sat(n.y),warm=.29f*sat(-n.z);
  float rim=powf(1-sat(dot(n,v)),2.18f)*sat(.36f+.8f*dot(n,sun));
  V fill=V(.221f,.229f,.218f)+V(.691f,.769f,.833f)*sky+V(1.061f,.997f,.853f)*warm;
  return colour*(fill+V(1.083f,.841f,.507f)*light)+V(1.327f,.681f,.219f)*(rim*scatter);
 }
 void hair(V p,V n,V dir,float radius,float length,V c,float weight){
  V q=p+(dir+n*weight)*length;
  V w=norm(cross(q-p,b.eye-p))*radius;
  b.tri(p-w,p+w,q,c);
 }
 struct Slice{float z,top,bottom,width;};
 const Slice shape[16]={
  {87,6,6,.1f},{79,31,-26,38},{65,55,-45,63},{42,69,-65,79},{17,74,-74,86},
  {-6,73,-79,88},{-29,65,-78,83},{-50,51,-73,73},{-64,34,-69,62},{-74,21,-66,49},
  {-85,7,-64,36},{-104,-4,-62,29},{-124,-13,-59,25},{-138,-19,-55,21},{-149,-25,-49,13},{-153,-36,-36,.1f}};
 V head(float z,float a){
  int i=0;while(i<14&&shape[i+1].z>z)++i;
  Slice lo=shape[max(0,i-1)],u=shape[i],v=shape[i+1],hi=shape[min(15,i+2)];
  float x=ramp(u.z,v.z,z);
  auto get=[&](float Slice::*m){
   float f=(v.*m-lo.*m)*(v.z-u.z)/(v.z-lo.z),g=(hi.*m-u.*m)*(v.z-u.z)/(hi.z-u.z);
   return mix(u.*m,v.*m,s(x))+x*(1-x)*((1-x)*f-x*g);
  };
  float top=get(&Slice::top),bottom=get(&Slice::bottom),w=get(&Slice::width);
  float sx=cosf(a),sy=sinf(a);
  float y=mix(bottom,top,sy*.5f+.5f);
  float h=w*sx;
  h*=1-.089f*bump((z+66)*.071f)*bump((y-6)*.061f);
  h*=1+.146f*bump((z+27)*.027f)*bump((y+29)*.049f);
  return V(h,y,z)*.001f;
 }
 V surface(float z,float a){
  return norm(cross(head(z+.114f,a)-head(z-.114f,a),head(z,a+.004f)-head(z,a-.004f)))*-1;
 }
 V mask(V p,float jitter){
  V q=p*1000;float x=abs(q.x),y=q.y,z=q.z;
  float light=noise3(p*74)+.41f*noise3(p*210);
  V fur=mix(auburn,ginger,sat(.213f+light*.46f+.137f*sin(x*.31f)));
  float tongue=4.77f*jitter-2.4f;
  float side=1.73f*S(-33,-83,z);
  float white=S(-15,-28,y+5.7f*cosf(z*.084f)+tongue+8*S(36,72,z)-side*7*S(46,83,x));
  white=max(white,S(-104,-142,z)*S(-21,-36,y-.48f*x));
  fur=mix(fur,cream,white);
  float dark=S(-.4f,.91f,noise3(p*132)-.34f)*.47f+.64f*bump((z+64)*.077f)*bump((y+9)*.054f)*S(38,69,x);
  fur=mix(fur,umber,sat(dark*.42f));
  float eye=sq((x-42)/18.1f)+sq((y-4-.236f*(x-42))/12.6f)+sq((z+69)/23);
  fur=mix(fur,umber,S(1.94f,.21f,eye+jitter*.33f));
  float tear=bump((x-32-.392f*(y+3)+tongue)*.208f)*S(1,-7,y)*S(-25,-14,y)*S(-45,-94,z);
  fur=mix(fur,umber,sat(tear*1.331f));
  float brow=bump((x-41)*.062f)*bump((y-18-.312f*(x-41))*.19f)*S(-29,-54,z);
  fur=mix(fur,cream,brow*.691f);
  float darklip=bump((y+49-.037f*(z+121))* .59f)*S(-88,-115,z)*S(-151,-142,z);
  fur=mix(fur,umber,darklip);
  return fur;
 }
 void skull(){
  b.mesh(176,118,[&](float x,float y){
   float a=x*TAU,z=mix(86.97f,-152.97f,y);
   V q=head(z,a),n=vector(surface(z,a)),p=P(q);
   return b.pt(p,tint(p,n,mask(q,x))*.693f);
  });
  RNG g{5343};
  for(int i=0;i<139000;i++){
   float a=g(0,TAU),z=g(-151.91f,85.63f);
   V q=head(z,a),p=P(q),n=vector(surface(z,a));
   float j=g(),d=g(.513f,1.317f);
   V jitter={g(-.32f,.32f),g(-.29f,.29f),g(-.26f,.26f)};
   if(dot(n,norm(b.eye-p))<-.52f)continue;
   float side=sign(q.x);
   float beard=bump((q.y+.021f)*32)*bump((abs(q.x)-.071f)*41)*bump((z+16)*.0184f);
   V flow=norm(V(side*(.17f+.36f*beard),-.362f+.93f*S(-.019f,.068f,q.y),1)+jitter);
   V dir=vector(flow);
   dir=norm(dir-n*dot(dir,n));
   float length=mix(.011f,.0056f,S(-30,-85,z))+.015f*beard;
   float eye=bump((abs(q.x)-.04f)*57)*bump((q.y-.005f)*87)*S(-39,-66,z);
   V c=tint(p,n,mask(q,j),.38f)*(.418f+.897f*j);
   hair(p,n,dir,.00058f*d,length*d*(1-.69f*eye),c,.517f+.54f*beard);
  }
 }
 void chest(){
  RNG g{8853};
  V centre={-.011f,-.177f,.051f};
  V size={.104f,.198f,.129f};
  auto colour=[&](V q,V n){
   float x=abs(q.x),y=q.y;
   float edge=S(.071f,.043f,x+.022f*sinf(y*24)+.024f*(noise3(q*51)-.5f))*S(.047f,-.031f,q.z);
   V c=mix(auburn,cream,edge*.92f);
   return tint(q,n,c)*(.177f+.653f*S(-.038f,-.143f,y));
  };
  b.ball(centre,X*size.x,Y*size.y,Z*size.z,[&](V p,V n){return colour(p,n)*.737f;},66,51);
  for(int i=0;i<74271;i++){
   float a=g(-PI,0),y=g(-.42f,.924f),r=sqrtf(1-y*y);
   V s={r*cosf(a),y,r*sinf(a)};
   V q=centre+s*size,n=norm(V(s.x/size.x,s.y/size.y,s.z/size.z));
   V tangent=norm(V(s.x*.561f+g(-.244f,.2f)+.457f*(noise3(q*96)-.5f),-1,g(-.32f,.31f)));
   tangent+=n*(.311f*(noise3(q*161)-.5f));
   float a1=g(.38f,1.447f),a2=g(.391f,1.312f);
   hair(q,n,tangent,.000694f*a1,.019f*a1,colour(q,n)*a2,.661f);
  }
 }
 void ruff(){
  RNG g{4238};
  for(int j=0;j<55031;j++){
   float a=g(-PI,0),v=g(-.673f,.957f);
   float r=sqrtf(1-v*v);
   V local={r*cosf(a),v,r*sinf(a)};
   V q=P({local.x*.079f,-.066f+local.y*.062f,.001f+local.z*.061f});
   V n=norm(vector(local));
   V d=norm(vector(V(local.x*.64f,-.91f,.46f)+V(g(-.42f,.427f),g(-.211f,.231f),g(-.26f,.219f))));
   V c=tint(q,n,mix(cream,auburn,S(.051f,.09f,abs(q.x)+.014f*noise3(q*67))))*(.477f+.099f*v);
   float stock=g(.47f,1.477f);
   float grade=g(.462f,1.471f);
   hair(q,n,d,.00057f*stock,.026f*stock,c*grade,.47f);
  }
 }
 void ears();
 void features();
};
