#pragma once
namespace varnish{
const V red=rgb(0xbd0923),shade=rgb(0x300d16),dark=rgb(0x111821),teal=rgb(0x103d45),gold=rgb(0xe6a346);
struct Step{float x,z,a,sign,h,tip;};
const Step trail[]={
 {-160,41,-.58f,-1, -31,0},{-134,18,.04f,1,-13,0},{-103,23,-.47f,-1,3,0},{-76,5,-.14f,1,18,0},
 {-46,13,-.45f,-1,33,0},{-20,-2,.05f,1,48,0},{-.8f,9,-.22f,-1,64,0},
 {-.7f,-16,-1.10f,1,89,.53f},{20,-26,-.16f,-1,107,1},{42,-38,.16f,1,121,1},{66,-28,.19f,-1,134,1}
};
float ellipse(float u,float v,float a,float b){return (sqrt(sq(u/a)+sq(v/b))-1)*min(a,b);}
float unionSoft(float a,float b,float k){return min(a,b)-sq(pos(k-abs(a-b)))*(.25f/k);}
struct Film{float fill=0,edge=0,rim=0,pad=0,age=0,ring=0;};
Film sole(float x,float z,float t){
 Film out;
 for(auto a:trail){
  float time=t-a.h;
  if(time<0)break;
  float dx=x-a.x,dz=z-a.z;
  if(sq(dx)+sq(dz)>243)continue;
  float u=dx*cs(a.a)+dz*sn(a.a),v=(dz*cs(a.a)-dx*sn(a.a))*a.sign;
  if(abs(v)>7.3f)continue;
  // A broad heel joins the forward pads along the outside of the arch.
  float heel=ellipse(u+9,v+.36f,4.55f,3.39f);
  float ball=ellipse(u-4.7f-v*.18f,v+.04f,4.4f,5.53f);
  float arch=ellipse(u+2.9f,v+2.91f+.36f*cs(u*.46f),6.3f,1.6f);
  float sole=unionSoft(heel,unionSoft(ball,arch,.95f),1.14f);
  float d=sole;
  if(u>5.1f)for(int i=0;i<5;i++){
   float q[]={3.89f,1.19f,-1.08f,-3.09f,-4.77f};
   float h[]={12.1f,11.7f,10.98f,9.71f,8.09f};
   float e[]={1.47f,1.04f,.93f,.8f,.69f};
   float r=ellipse(u-h[i],v-q[i],e[i]*1.37f,e[i]);d=min(d,r);
  }
  float contact=2.2f*(1-a.tip)+mix(-13.f,12.f,S(-1.5f,7.6f,time));
  float dw=value(x*1.74f,z*1.74f)+.43f*value(x*4.13f,z*4.13f);
  float dry=S(42,154,time);
  d+=.24f*dw+.58f*dry-.23f*g(time,5,3);
  d=max(d,u-contact+.29f*dw);
  if(a.tip>0)d=max(d,-u+mix(-11.f,2.f,a.tip)-.69f*dw);
  float specks=noise(int(floorf(x*.92f)),int(floorf(z*.92f)));
  if(d<1.21f&&d>.07f&&specks>.69f)d=min(d,len(V(frac(x*.92f)-.45f,frac(z*.92f)-.54f,0))-.24f*specks);
  if(d>.57f)continue;
  float mask=S(.26f,-.19f,d);
  if(mask>out.fill){
   out.fill=mask*(1-.49f*dry);
   out.edge=g(d,-.08f,.22f);out.rim=g(d,-.48f,.31f);
   out.age=time;
   float line=sn(11*sqrt(sq(u-5)+sq(v+2))+.76f*dw);
   out.pad=(.4f+.6f*wave(x*1.35f,z*1.27f))*(.32f+.68f*dry)+.08f*line;
   out.ring=sn(2.74f*(u-contact)+time*.81f)*g(time,9,4)+g(u,11,1.77f)*g(time,15,3);
  }
 }
 return out;
}
void shoe(Studio&s,Frame F,float side){
 Local transform(s,F);
 // A continuous leather shell rises from the toe to the high counter. The topline cuts away the vamp.
 auto soleY=[](float u){return .69f+7.6f*S(.32f,.82f,u)-.43f*S(.85f,1,u)+.52f*g(u,0,.08f);};
 auto width=[](float u){return (.25f+4.26f*powf(pos(sn(pi*u)),.39f))*(1+.19f*g(u,.24f,.2f)-.19f*g(u,.66f,.13f));};
 auto centre=[&](float u){return side*.76f*sn(tau*u+1.4f);};
 auto point=[&](float u,float a,float bias){
  float w=width(u),r=sin(a),k=cs(a),height=mix(3.63f,6.13f,S(.63f,1,u))*.95f;
  float swell=powf(pos(sn(pi*u)),.35f);
  return V(centre(u)+(w+bias)*r,soleY(u)+.16f+(height*swell+.14f+bias)*(.32f+.68f*k),12.2f-u*24.6f);
 };
 for(int k:{-1,1}){
  auto top=[&](float u){return (1.04f+.4f*sn(pi*u))*sqrt(pos(sn(pi*lin(.31f,.995f,u))));};
  auto edge=[&](float u){return point(u,k*top(u),.05f);};
  for(float b:{-.29f,0.f})s.grid(59,17,b<0?VELVET:LACQUER,b<0?shade:red,24.6f,6,[&](float u,float v){
   float a=mix(top(u),2.07f,v);
   return point(u,k*a,b);
  });
  s.tube(43,7,GOLD,gold,[&](float v){return edge(.31f+v*.685f);},.12f);
  s.tube(44,7,MATTE,shade,[&](float u){return point(u,k*2.07f,0);},.28f);
  s.grid(51,3,MATTE,shade,24,1,[&](float u,float v){return point(u,k*2.07f,0)-Y*(v*.54f);});
 }
 s.grid(52,8,SATIN,rgb(0x9c5942),24,7,[&](float u,float v){return V(centre(u)+width(u)*(2*v-1)*.83f,soleY(u)+.29f,12.2f-24.6f*u);});
 s.profile(pose({.25f,0,-9.2f}),.12f,8.8f,{{0,.59f,.6f},{.11f,.6f,.61f},{.61f,.77f,.83f},{.83f,1.31f,1.61f},{1,2.97f,2.71f}},red,LACQUER);
 s.cylinder({.25f,0,-9.2f},{.25f,.88f,-9.2f},.65f,.59f,brass,GOLD);
 {
  Local front(s,pose({.25f,4,6.5f},-.36f*side,-.24f,.01f));
  for(int k:{-1,1}){
   s.grid(20,12,SILK,red,4,4,[&](float u,float v){
    float a=tau*u;
    return V(k*(4.5f*(1-cs(a))*.5f),1.2f*sn(a)+v*.43f,(v-.5f)*(1.25f+2.6f*(1-cs(a))*.5f)+.42f*cs(a));
   },true);
   s.plank({0,.38f,-.1f},{k*3.f,.74f,-2.31f},1.14f,.23f,red,SILK,Y);
  }
  s.egg({0,.79f,0},{1.04f,1.05f,1.22f},brass,GOLD,14,9);
  s.egg({0,1.49f,.49f},{.78f,.59f,.74f},cream,GEM,12,8);
 }
}
void lobby(Studio&s){
 shoe(s,pose({22,0,-1},-.71f),-1);shoe(s,pose({33,0,7},-.49f),1);
 for(int j=-2;j<2;j++){
  V p(65+154.f*j,0,j==0?0.f:-64.f);
  Local L(s,{p});
  s.cylinder({0,.08f,0},{0,5,0},23,22,teal,MARBLE,48);
  s.cylinder({0,4,0},{0,16,0},20,17,teal,MARBLE,48);
  s.grid(52,23,MARBLE,teal,101,217,[&](float u,float v){return xz(tau*u)*(16+v)+Y*(14+217*v);},true);
  for(int i=0;i<6;i++)s.ring({0,1.f+i*3.2f,0},Y,22.8f-i*1.23f,i==1?1.6f:.91f,brass,GOLD,48,8);
  for(int i=0;i<26;i++){
   V q=xz(i*tau/26)*16.13f;s.tube(16,9,MARBLE,teal,[&](float u){return q+Y*(18+186*u);},1.26f);
   s.tube(17,7,GOLD,gold,[&](float u){return q*1.07f+Y*(19+181*u);},.42f);
  }
 }
 for(int k=0;k<6;k++){
  V a(-226+k*61.f,.9f,-73);
  s.cylinder(a,a+Y*86,2.03f,1.6f,brass,GOLD,14);
  s.ring(a+Y*2,Y,8,1.82f,brass,GOLD);
  s.egg(a+Y*86,{5,5,5},brass,GOLD,12,8);
  s.sweep(a+Y*74,a+Y*50+X*15,a+Y*50+X*45,a+Y*74+X*61,1.4f,shade,VELVET,18,7);
 }
}
V ceiling(V p,V refl){
 V c=p+refl*(215/max(.04f,refl.y));
 float x=c.x+.58f*c.z,z=c.z-.22f*c.x;
 float l=teeth(x/65),r=teeth(z/157);
 float grid=S(.035f,.06f,l)*S(.02f,.03f,r);
 float edge=S(.48f,.32f,teeth(z/224));
 float streak=S(.08f,.14f,teeth(x/411));
 float a=(.46f+.54f*edge)*grid*streak;
 V sky=mix(V(34,37,57),V(213,243,249),a);
 sky+=V(113,71,28)*(g(l,.047f,.022f)+g(r,.022f,.016f));
 sky+=V(170,117,35)*g(teeth(x/411),.075f,.017f);
 return sky;
}
V localColour(Surface q){
 V n=q.n,v=q.view,p=q.p,r=refl(-v,n);
 V key=unit({-.48f,.77f,-.61f});
 float diffuse=.56f+.56f*pos(dot(n,key))+.08f*n.y;
 float rough=spec(dot(n,unit(v+key)),42);
 float edge=pow4(1-dot(n,v));
 float glint=g(r.x,-.48f,.054f)+g(r.z,.56f,.073f)+g(r.z,-.79f,.067f);
 V c=q.c*diffuse+V(17,17,27)*edge;
 if(q.mat==GOLD||q.mat==GEM)c=q.c*(.26f+pos(r.y)*.87f+.84f*glint)+cream*rough*1.83f+cream*edge*.38f;
 if(q.mat==LACQUER||q.mat==SILK)c+=V(255,214,178)*(.75f*rough+.35f*glint+.21f*edge)+red*.22f;
 if(q.mat==SATIN)c+=gold*(.19f*g(teeth(q.v/7),.076f,.03f)*S(.42f,.49f,teeth(q.u*.9f))+.38f*g(q.u,18,2));
 if(q.mat==MARBLE)c+=V(47,68,63)*(.26f+.42f*glint+.19f*wave(p.x,p.z)+.21f*g(sn(.35f*p.y+p.x*.18f+.55f*value(p.x,p.y)),0,.16f));
 return c;
}
void shoot(Studio&s){
 float t=s.frame;
 float focus=-128+121*S(-4,87,t)+49*S(86,155,t);
 float offset=27-23*S(0,70,t)-24*S(80,151,t);
 V aim(focus,0,offset);
 V from=aim+V(-35+36*s.t,91+20*sn(pi*s.t),75-17*S(28,146,t));
 float lens=1.02f-.105f*sn(pi*s.t)+.09f*S(115,148,t);
 auto mirror=[](V p){return V(p.x,-p.y,p.z);};
 lobby(s);
 for(auto a:trail){
  float phase=(t-a.h+3.5f)/9.f;
  if(s.control||phase<0||phase>1)continue;
  for(int k=0;k<13;k++){
   float u=phase+.26f*randpm(k,3);if(u<0||u>=1)continue;
   float side=(k%2?1:-1);
   float r=.07f+.23f*noise(k,12);
   V p=V(a.x,0,a.z)+xz(a.a-1.571f)*side*(4+u*(2+3*noise(k,22)))+xz(a.a)*(5*u+10*randpm(k,1));
   p.y=.07f+(k%3==0?12*(1-u*u):sn(pi*u)*(1.5f+5*noise(k,17)));
   s.egg(p,{r,r*(1+u),r},rgb(0x7ebfce),GEM,7,5);
  }
 }
 s.eye(mirror(from),mirror(aim),lens,-Y);
 s.develop([&](Surface q,int,int){return localColour(q);});
 auto reflected=s.color;
 s.eye(from,aim,lens);
 s.grid(34,22,FLOOR,cream,680,390,[&](float u,float v){return V(680*u-340,0,390*v-195);});
 s.shadows(1330,{-210,280,-176},{-45,0,0},.98f);
 V last;int previous=-1;
 s.develop([&](Surface q,int x,int y){
  float vis=s.visibility(q.p,.42f);
  if(q.mat!=FLOOR)return localColour(q)*(.69f+.31f*vis)*(1-.46f*s.ao(x,y,2.7f));
  if((x&1)&&previous+1==x+y*s.W)return last;
  previous=x+y*s.W;
  V p=q.p;
  float u=p.x+.29f*p.z,v=p.z-.29f*p.x;
  int j=floorf(v/12);
  float z=frac(v/12),xx=u+noise(j)*91;
  float seam=min(teeth(v/12)*12,teeth(xx/87)*87);
  float col=randpm(j,int(floorf(xx/87)));
  float grain=value(u*.09f,v*2.81f)+.4f*value(u*.51f,v*9);
  float ring=sn(v*4.8f+5*value(u*.039f,v*.33f)+grain);
  V plank=mix(rgb(0x8c4524),rgb(0xcf8748),.57f+.27f*col+.15f*grain+.09f*ring);
  plank*=.46f+.54f*S(.02f,.15f,seam);
  plank+=gold*(.24f*g(seam,.16f,.056f));
  if(abs(v-16)>63){
   float d=abs(v-16)-63;
   V marble=rgb(0x172524)*(1+.23f*wave(u*.14f,v*.18f));
   plank=mix(marble,gold,.84f*max(g(d,1,.46f),g(d,5,.3f)));
   if(d>6)plank+=V(52,22,13)*g(teeth(u/9)+teeth(d/9),.4f,.057f);
  }
  // Project a mirrored pass of all solids into the varnish, then apply the local wet normal.
  V r=V(-q.view.x,q.view.y,-q.view.z);
  Film wet=s.control?Film():sole(p.x,p.z,t);
  float shear=.011f*grain+.026f*g(seam,.14f,.14f);
  V env=ceiling(p,r+V(.2f*shear,0,shear));
  V secondary=reflected[(s.w-1-x/s.ss)+(y/s.ss)*s.w];
  bool has=dot2(secondary-s.def)>1.f;
  if(has)env=mix(env,secondary,.77f);
  float shine=.26f+.52f*pow4(1-r.y);
  V c=plank*(.78f+.17f*vis)+env*shine;
  if(wet.fill>0||wet.edge>0){
   V sky=ceiling(p,r+V(.063f*wet.ring+.08f*wet.rim,.018f*wet.pad,.014f*wet.ring));
   V blue=V(6,20,31)+sky*V(.17f,.28f,.34f)+plank*(.107f+.21f*wet.pad);
   blue+=V(40,70,82)*wet.ring;
   c=mix(c,blue,wet.fill*.92f);
   c+=V(117,146,151)*(wet.edge+.19f*wet.rim)*(.7f+.45f*sn(1.86f*p.z+p.x*.83f)+.28f*grain);
   c+=V(175,206,238)*g(wet.ring,.91f,.19f);
  }
  for(V shoe:{V(22,0,-1),V(33,0,7)})c*=1-.41f*bell(len(p-shoe)/9);
  c*=1-.33f*bell(pos(len(p-V(65,0,0))-21)/8);
  float sh=max(g(p.x+p.z*.57f,-76,10),g(p.x+p.z*.57f,34,13));
  return last=c*((.72f+.28f*vis)*(.8f+.28f*sh))*(1-.33f*s.ao(x,y,2.3f));
 });
 s.finish(.23f,.31f,1.82f,len(aim-from),17,V(1.04f,1,.97f));
}
}
