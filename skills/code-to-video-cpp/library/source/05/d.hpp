// HOLD FAST. Red earth and lime wash with a cobalt wallow at the foot of the bank.
#pragma once
#include "sun.hpp"
namespace earth{
constexpr V ink(44,30,46),rust(184,67,36),clay(209,91,44),peach(236,151,77),lime(252,225,166);
constexpr V midnight(26,53,68),teal(32,104,112),sage(102,168,145);
const V light=norm(V(.59f,.80f,-.41f));
float floor(float x){return -.251f+.416f*s(-.762f,.231f,x);}
float arcSinc(float a){return sinf(a)/a;}
struct Curve{
 V from,basis,bow;float length,alpha,chord;
 void fit(V start,V end,float L,V bend){
  from=start;basis=norm(end-start);bow=norm(bend-basis*dot(bend,basis));
  chord=len(end-start);length=max(chord,L);
  float lo=.001f,hi=2.91f;
  for(int j=0;j<21;j++){
   float m=.5f*(lo+hi);
   if(arcSinc(m)<chord/length)hi=m;else lo=m;
  }
  alpha=(lo+hi)/2;
 }
 V tangent(float u)const{
  float angle=alpha*(1-2*u);
  return basis*cosf(angle)+bow*sinf(angle);
 }
 V path(float u)const{
  float a=alpha*(1-2*u);
  return from+(basis*(sinf(alpha)-sinf(a))+bow*(cosf(a)-cosf(alpha)))*(length/(2*alpha));
 }
};
struct Foot{
 V pad,ankle,knee,hip;float lift=0;
 void step(float t,float a,float b,float to,float h){
  if(t<=a)return;float u=s(a,b,t);
  pad.x=mix(pad.x,to,u);lift=h*sq(sinf(pi*u));
 }
};
struct Pair{
 float t,walk,sink,rise,reach,flap,clutch,exit;
 V body,head,f,b,side,root,adult,aim,join;
 Foot feet[2][2];
 Curve trunk,elder;
 Pair(float time):t(time){
  walk=keys<float>(t,{{0,0},{.17f,.141f},{.277f,.092f},{.38f,.212f},{.49f,.287f},{.633f,.53f},{.714f,.637f},{.852f,.821f},{.964f,.988f},{1,1.f}});
  sink=bell(t,.265f,.055f);
  rise=s(.413f,.885f,t);
  reach=s(.273f,.43f,t);
  clutch=s(.293f,.423f,t);
  flap=.18f*sinf(19*t)+.59f*bell(t,.24f,.046f)+.58f*bell(t,.59f,.079f)+.46f*bell(t,.909f,.053f);
  // One more diagonal step carries both rear pads through the waterline.
  exit=s(.57f,1.f,t);
  float x=-1.309f+1.21f*walk+.435f*exit;
  float sway=.045f*sinf(16*t+1);
  float hipY[2];
  for(int front=0;front<2;front++){
   float hx=x+(front?.42f:-.43f);
   hipY[front]=floor(hx)+.776f+.021f*cosf(t*24+front)-.048f*sink;
   for(int near=0;near<2;near++){
    Foot& k=feet[front][near];
    if(front&&near){
     k.pad.x=-.806f;k.step(t,.034f,.164f,-.428f,.158f);k.step(t,.185f,.278f,-.743f,.025f);
     k.step(t,.404f,.609f,-.105f,.165f);k.step(t,.776f,.966f,.753f,.206f);
    }else if(front){
     k.pad.x=-1.025f;k.step(t,.168f,.355f,-.491f,.21f);k.step(t,.583f,.764f,.358f,.179f);k.step(t,.868f,1.f,.898f,.133f);
    }else if(near){
     k.pad.x=-1.84f;k.step(t,.223f,.365f,-1.33f,.14f);k.step(t,.536f,.726f,-.667f,.217f);k.step(t,.793f,.969f,.025f,.197f);
    }else{
     k.pad.x=-1.63f;k.step(t,.051f,.207f,-1.4f,.092f);k.step(t,.394f,.562f,-1.04f,.188f);k.step(t,.671f,.829f,-.355f,.234f);k.step(t,.896f,.993f,-.145f,.147f);
    }
    k.pad.z=(near?1:-1)*(.222f+.035f*k.lift);
    k.pad.y=floor(k.pad.x)+k.lift;
    k.ankle=k.pad+Y*.128f;
    float dx=k.ankle.x-hx;
    float maxY=k.ankle.y+sqrtf(max(.001f,sq(.722f)-dx*dx-sq(sway)));
    hipY[front]=min(hipY[front],maxY);
   }
  }
  for(int j=0;j<2;j++)for(int k=0;k<2;k++){
   auto& q=feet[j][k];
   q.hip=V(x+(j?.42f:-.43f),hipY[j],sway+(k?.151f:-.151f));
   V chord=q.hip-q.ankle,e=norm(chord);
   V bend=norm(V(j?-1.f:1.f,0,k?.093f:-.093f));
   V dir=norm(bend-e*dot(e,bend));
   float mid=(sq(.34f)-sq(.387f)+len2(chord))/(2*len(chord));
   q.knee=q.ankle+e*mid+dir*sqrtf(max(0.f,sq(.34f)-sq(mid)));
  }
  body=V(x,.5f*(hipY[0]+hipY[1])+.073f,sway);
  f=norm(V(.85f,hipY[1]-hipY[0],.068f-.102f*rise));
  side=norm(cross(f,Y));b=cross(side,f);
  head=body+f*.599f+Y*(.123f-.102f*sink+.048f*reach+.041f*sinf(13*t))+Z*.048f;
  root=head+f*.324f+Y*.059f;
  V free=norm(V(.354f+.155f*sinf(7*t),-.774f+.18f*bell(t,.145f,.07f),.112f));
  join=root+V(.678f-.059f*rise,.012f+.103f*sinf(18*t)+.057f*rise,.061f);
  V littleEnd=root+norm(mix(free,norm(join-root),reach))*mix(.852f,len(join-root),reach);
  trunk.fit(root,littleEnd,.865f,V(0,-1.f,0));
  adult=V(1.215f+.62f*walk+.126f*rise+.36f*exit,1.615f+.347f*walk+.136f*exit-.089f*bell(t,.373f,.154f),-.145f);
  V longEnd=mix(adult+V(-.44f,-1.193f,.009f),join+V(-.203f,-.007f,-.117f),clutch);
  elder.fit(adult,longEnd,1.533f,V(.73f,-1.f,-.1f));
  aim=V(-.242f+.687f*walk+.377f*exit,.897f+.204f*rise+.112f*exit,0);
 }
 // The adult offers its last palm-width. The calf lays its trunk across the near
 // flank first, then curls the distal rings over the ridge and down the far side.
 V hold(float u)const{
  const float meet=.912f, wrap=.665f;
  float close=s(.389f,.491f,t);
  V axis=elder.tangent(meet), up=norm(cross(axis,Z)), near=cross(up,axis);
  V post=elder.path(meet);
  float a0=-.55f, a1=.39f+2.03f*close;
  float radius=.110f+.028f*(1-s(.365f,.419f,t));
  V entry=post+(up*sinf(a0)+near*cosf(a0))*radius+axis*.022f;
  V dir=norm(up*cosf(a0)-near*sinf(a0)-axis*.213f);
  V handle=entry-dir*.163f;
  V rootDir=norm(X*.24f-Y*.233f+Z*.041f);
  V bend=root+rootDir*.267f;
  if(u<wrap){
   float q=u/wrap,v=1-q;
   return root*cube(v)+bend*(3*q*v*v)+handle*(3*v*q*q)+entry*cube(q);
  }
  float q=(u-wrap)/(1-wrap),a=mix(a0,a1,q);
  float r=radius+.005f*q-.003f*sinf(q*pi);
  return post+(up*sinf(a)+near*cosf(a))*r+axis*(.022f-.077f*q)+up*(.155f*(1-close)*q);
 }
 V point(bool old,float u)const{
  if(old)return elder.path(u);
  float w=s(.326f,.433f,t);
  if(w<=0)return trunk.path(u);
  return mix(trunk.path(u),hold(u),w);
 }
 V direction(bool old,float u)const{
  return norm(point(old,sat(u+.0008f))-point(old,sat(u-.0008f)));
 }
};
struct Mural{
 Raster& r;const Pair& m;float t;bool pass;
 Mural(Raster& film,const Pair& p,bool shadow=false):r(film),m(p),t(m.t),pass(shadow){}
 V paint(V p,V n,V local,float exposure=1,float age=0,float scratch=0){
  if(pass)return {};
  float key=dot(n,light);
  float rim=1-sat(dot(n,norm(r.cam.eye-p)));
  float surface=noise(local.x*17+local.z*9+18,local.y*19+local.z*13);
  float lightness=key*.65f+n.y*.22f+.14f+surface*.139f+scratch*.115f;
  if(diagnostic())return V(206,118,73)*(.37f+.54f*sat(key)+.18f*sat(n.y));
  V c=mix(ink,V(118,45,44),s(-.63f,-.36f,lightness));
  c=mix(c,rust,s(-.21f,-.063f,lightness));
  c=mix(c,clay,s(.16f,.29f,lightness));
  c=mix(c,peach,s(.45f,.57f,lightness));
  c=mix(c,lime,s(.74f,.88f,lightness));
  c=mix(c,V(253,187,93),.62f*s(.67f,.96f,rim)*s(-.47f,.49f,key));
  c=mix(c,midnight,age*.115f);
  c+=V(26,14,8)*age;
  c*=exposure*(1+surface*.066f+scratch*.085f);
  return c;
 }
 void trunk(const Curve& curve,bool elder){
  V tangent,across,side,base;
  float age=elder?1:0;
  float scale=elder?1.55f:1.f;
  float turn=elder?-1.f:1.f;
  r.sweep(29,31,[&](float u){
   V p=curve.from+Y*((elder?.221f:.118f)*scale*sq(1-u))-X*(turn*.217f*scale*sq(1-u))+m.direction(elder,0)*(.046f*scale*(u-.3f));
   float radius=(.103f+.064f*u)*scale*sqrtf(s(0,.562f,u));
   return ring(p,radius,radius);
  },Z,[&](V p,V n,float u,float v){return paint(p,n,V(u*.43f,v,0),1,age);});
  r.net(pass?42:192,pass?12:46,[&](float u,float v){
   if(v==0){
    tangent=m.direction(elder,u);
    // Parallel transport keeps the raised rings continuous where the curl points away.
    across=u>0?norm(across-tangent*dot(tangent,across)):norm(cross(tangent,Z));
    side=cross(across,tangent);base=m.point(elder,u);
   }
   float a=tau*v;
   float ridge=sinf(172*u+1.3f*cosf(3*a)+.87f*sinf(8*u));
   float radius=knots<float>(u,{.167f,.151f,.121f,.099f,.084f,.068f,.056f,.049f,.046f,.041f,.05f})*(elder?1.55f:1.f);
   radius*=1+.023f*ridge;
   V n=side*cosf(a)+across*sinf(a);
   V p=base+n*radius;
   V normal=norm(n+tangent*(.078f-.062f*ridge));
   V c=paint(p,normal,V(u,v,.09f),1.07f,age,.36f*ridge);
   if(!diagnostic()&&ridge<-.68f)c*=.88f;
   float tuck=s(.38f,.46f,t)*bell(u,elder?.915f:.81f,elder?.078f:.142f);
   if(elder)c*=1-.34f*tuck*sat(dot(n,Z)+.25f);
   else if(!diagnostic())c=mix(c,peach,.28f*tuck*sat(.35f+dot(n,Y)));
   return r.put(p,c);
  });
  V tip=m.point(elder,1),axis=m.direction(elder,1);
  V width=norm(cross(axis,Z)),near=cross(width,axis);
  float size=elder?.076f:.049f;
  r.pod(tip,width*size,near*size,axis*(size*.29f),16,22,[&](V p,V n,V q){
   return q.z>.51f?ink:paint(p,n,q*.1f,1,age);
  });
  for(int j:{-1,1}){
   V finger=tip+width*(j*size*.74f)+axis*(size*.126f);
   r.pod(finger,axis*(size*.57f),width*(size*.29f),near*(size*.6f),12,15,[&](V p,V n,V q){return paint(p,n,q*.1f,1,age);});
  }
 }
 void calfLeg(int j,int k){
  Foot q=m.feet[j][k];
  V foot=q.pad;
  // The calf bears weight through a broad pad. Its carpus flexes on the recovery step.
  for(int section=0;section<2;section++){
   V a=section?q.knee:q.ankle,b=section?q.hip:q.knee;
   V dir=norm(b-a);
   V forward=norm(cross(dir,Z)),width=cross(forward,dir);
   r.net(pass?12:32,pass?10:24,[&](float u,float v){
    float a0=tau*v;
    float fold=cosf(u*39+2.1f*sinf(a0*3));
    float smoothRad=section?knots<float>(u,{.112f,.127f,.136f,.158f,.185f,.198f}):knots<float>(u,{.124f,.118f,.106f,.104f,.114f,.113f});
    float radius=smoothRad*(1+.012f*fold);
    V n=forward*cosf(a0)+width*sinf(a0);
    V p=mix(a,b,u)+n*radius;
    V c=paint(p,norm(n+dir*(.028f*fold)),V(u*.62f,v,.32f),k?.99f:.72f,0,fold*.48f);
    if(!section)c=mix(c,midnight,.34f*s(.44f,.1f,u));
    return r.put(p,c);
   });
  }
  auto unit=[&](V center,V size,float earth){
   r.pod(center,X*size.x,Y*size.y,Z*size.z,17,28,[&](V p,V n,V q){
     V c=paint(p,n,q*.16f,k?.99f:.72f);return mix(c,midnight,earth);});
  };
  unit(q.knee,{.122f,.124f,.121f},.03f);
  unit(q.hip,{.196f,.193f,.192f},.03f);
  unit(q.ankle,{.128f,.126f,.123f},.27f);
  unit(foot+Y*.089f,{.151f,.102f,.141f},.45f);
  for(int d=0;d<4;d++){
   float a=-.92f+.68f*d;
   V n=V(cosf(a),0,sinf(a)),ax=cross(n,Y);
   V nail=foot+Y*.042f+n*.125f;
   r.pod(nail,ax*.031f,Y*.037f,n*.014f,8,10,[&](V p,V nn,V){return mix(ink,peach,.62f*sat(.47f+nn.y));});
  }
 }
 void torso(){
  r.net(pass?28:93,pass?16:71,[&](float u,float v){
   float a=(u-.5f)*pi,z=v*tau;
   float x=sinf(a);
   float r=powf(max(.0f,cosf(a)),.82f);
   float lobe=1+.091f*cosf(x*5-.25f);
   float y=cosf(z)*r*.465f*lobe-.054f*(1-x*x);
   float w=sinf(z)*r*.367f;
   V pos=m.body+m.f*(.717f*x)+m.b*y+m.side*w;
   V normal=norm(m.f*(.56f*x)+m.b*(cosf(z)*r)+m.side*(sinf(z)*r));
   return this->r.put(pos,paint(pos,normal,V(x,y,w)));
  });
  for(int j=0;j<2;j++)for(int k=0;k<2;k++)calfLeg(j,k);
  V base=m.body-m.f*.678f+m.b*.148f;
  V end=base+V(-.20f+.091f*sinf(16*t),-.591f+.081f*sinf(9*t),.153f*cosf(13*t));
  r.sweep(26,9,[&](float u){return ring(mix(base,end,u)-X*(.113f*sinf(pi*u)),.026f-.014f*u);},Z,
    [&](V p,V n,float u,float){return paint(p,n,V(u,0,0),.82f);});
  for(int j=0;j<21;j++)r.reed(end,end+V(.071f*sr(j+11),-.107f-.026f*ur(j+60),.029f*sr(j+19)),.006f,.001f,ink,4);
 }
 void ear(V h,V f,V u,V side,float size,int k,float old){
  float wave=m.flap*(old?.42f:1.f)+.16f*sinf(17*t+2.1f*k);
  V root=h-f*(.046f*size)+side*(k*.358f*size)+u*(.082f*size);
  auto contour=[&](float angle){
   float c=cosf(angle),s=sinf(angle);
   float flare=.97f+.21f*c;
   float radius=.312f*flare*(1+.051f*cosf(3*angle)+.028f*sinf(7*angle));
   float x=radius*(1+1.16f*s)+.012f;
   float y=.414f*c-.022f+.049f*s;
   float z=x*(.086f+.61f*wave)+.053f+.037f*cosf(4*angle+wave);
   return V(x,y,z)*size;
  };
  auto surface=[&](float q,float a){
   V p=contour(a)*q;
   float fold=.099f*q*sinf(3*a+.6f*q)-.104f*sinf(pi*q);
   p.z+=size*fold;p.x-=p.z*wave*.41f;
   return root-f*p.x+u*p.y+side*(k*p.z);
  };
  r.net(pass?16:42,pass?31:92,[&](float u,float v){
   float a=tau*v,q=.002f+u*.998f;
   V p=surface(q,a);
   V n=norm(cross(surface(q+.002f,a)-p,surface(q,a+.002f)-p));
   if(dot(n,side)*k<0)n=-n;
   float etched=cosf(24*a+u*8+wave);
   V c=paint(p,n,V(q*sinf(a),q*cosf(a),.23),.98f,old,etched*.76f);
   if(!diagnostic())c=mix(c,V(232,106,59),.28f*(1-u));
   if(u>.946f)c*=.61f;
   if(u>.979f)c=mix(c,peach,.55f);
   return r.put(p,c);
  });
 }
 void face(V h,V f,V up,V side,float size,float old){
  for(int k:{-1,1})ear(h,f,up,side,size,k,old);
  // Broad forehead, narrowed cheek and lower lip.
  r.net(pass?24:74,pass?16:72,[&](float u,float v){
   float a=pi*(u-.5f),b=tau*v;
   float y=sinf(a),r=cosf(a);
   float width=.367f*r*(.94f+.11f*y+.046f*cosf(5*y));
   float x=r*cosf(b)*.382f+.022f*y-.011f+.032f*bell(y,.34f,.346f)*sq(sat(cosf(b)));
   V local=V(x,y*.415f,width*sinf(b));
   V p=h+(f*local.x+up*local.y+side*local.z)*size;
   V n=norm(f*(cosf(b)*r)+up*y+side*(r*sinf(b)));
   float wrinkle=bell(y,.35f,.33f)*cosf(y*57+2*sinf(b*5));
   return this->r.put(p,paint(p,n,local,1,old,wrinkle*.56f));
  });
  for(int k:{-1,1}){
   V axis=norm(f+side*(k*.98f)),horiz=norm(cross(up,axis));
   V eye=h+(f*.231f+up*.048f+side*(k*.262f))*size;
   float flick=old?.08f+.51f*bell(t,.454f,.03f):bell(t,.255f,.017f)+bell(t,.88f,.021f);
   float aperture=1-.93f*flick;
   r.pod(eye,horiz*(.069f*size),up*(.046f*size),axis*(.023f*size),20,26,[&](V p,V n,V q){return paint(p,n,q*.1f,.67f,old);});
   V pupil=eye+axis*(.021f*size)+f*(.003f*size);
   r.pod(pupil,horiz*(.046f*size),up*(.033f*size*aperture),axis*(.018f*size),20,24,[&](V,V n,V){return V(16,14,24)+V(53,27,9)*sat(-n.y);});
   if(aperture>.34f)r.oval(pupil+axis*(.014f*size)+up*(.011f*size)+f*(.005f*size),X*(.008f*size),Y*(.008f*size),Z*(.008f*size),V(255,236,186),8,10);
   V brow=eye+up*(.038f*size);
   r.sweep(24,7,[&](float u){
    return ring(brow+(horiz*(.151f*(u-.5f))+up*(.02f*sinf(pi*u)-.015f)+axis*.004f)*size,size*.013f*sinf(pi*u));
   },up,[&](V p,V n,float,float){return paint(p,n,p,.76f,old);});
   if(old){
    V socket=h+f*(.246f*size)+side*(k*.155f*size)-up*(.126f*size);
    r.sweep(47,24,[&](float q){
     return ring(socket+size*(f*(.361f*q)+side*(k*.065f*q)-up*(.141f*sinf(2.48f*q))),.051f*size*powf(1-q,.66f));
    },side,[&](V p,V n,float u,float){return mix(V(161,92,51),lime,.62f+.35f*sat(dot(n,light))+.08f*u);});
   }
  }
  if(!old)for(int j=0;j<53;j++){
   Dice d(j*23+41);
   V p=h+up*.395f+f*(.087f*d.b())+side*(.064f*d.b());
   r.reed(p,p-f*(.023f*d.u())+up*(.011f+.023f*d.u()),.0026f,.0008f,ink,4);
  }
 }
 void draw(){
  torso();trunk(m.trunk,false);face(m.head,m.f,m.b,m.side,1,0);
  V h=m.adult+V(.549f,.083f,-.096f);
  r.pod(h+V(.941f,-.01f,-.32f),X*.935f,Y*1.016f,Z*.693f,26,34,[&](V p,V n,V q){return paint(p,n,q,.69f,1);});
  face(h,-X,Y,Z,1.84f,1);trunk(m.elder,true);
  for(int k:{-1,1}){
   V anchor=V(2.831f,.142f,k*.431f-.657f);
   r.sweep(42,32,[&](float u){return ring(anchor+Y*(1.76f*u)+X*(.073f*sinf(u*4)+.26f*(m.walk-.5f)*u+.231f*u),.224f+.122f*u*u+.041f*bell(u,.066f,.075f));},X,
    [&](V p,V n,float u,float v){return paint(p,n,V(u,v,0),.66f,1,cosf(u*112));});
  }
 }
};
#include "savanna.hpp"
Frame shoot(int w,int h,int frame){
 float t=frame/143.f;Pair m(t);
 V eye=m.aim+V(1.02f-.86f*t,.452f,5.31f);
 Cam lens(eye,m.aim,1.139f);
 Raster a(w*2,h*2,lens);
 Sun shadow(m.aim,light,6.6f,1152);
 Mural(shadow.depth,m,true).draw();
 wash(a,m);pan(a,m,shadow);
 Mural(a,m).draw();mud(a,m);
 Frame out=a.down2();
 patina(a,out,m,shadow);
 grain(out,frame,1.25,.22f);
 return out;
}
}
