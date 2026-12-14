// Snow on the whiskers. Day exterior, blue hour under a last sliver of amber light.
#include "lens.hpp"
enum Mat { PELT=1,IRIS,LID,LEATHER,NOSE,THROAT,LICK,ICE };
float beat(float a,float b,float c,float d,float t){return ss(a,b,t)-ss(c,d,t);}
float bump(float t,float a,float r){return gauss((t-a)/r);}
V key=unit(V(.78f,.72f,.78f)),sun=unit(V(-.86f,.56f,-.41f));
float lobe(V a,V b,float k){return expf(-k*norm2(a-b));}
struct Cub {
 float t,look,contact,shake,sneeze,cringe,perk,laugh,lift,stretch,tickle,open,breath,eyelids,leap;
 float yaw,pitch,roll;
 V pos,target,tip,flake;
 Axes A;
 Cub(float time):t(time){
  auto g=[&](float center,float width){return bump(t,center,width);};
  auto h=[&](float a,float b){return ss(a,b,t);};
  auto b=[&](float a,float b,float c,float d){return beat(a,b,c,d,t);};
  look=b(.44,.58,3.79,3.88);
  contact=b(2.39,2.90,3.75,3.92);
  perk=b(.54,.82,2.42,2.96)+.16f*g(.83f,.15f);
  tickle=g(3.18,.096f)-.68f*g(3.31,.094f)+g(3.49,.094f);
  cringe=b(3.38,3.93,3.95,4.16);
  sneeze=b(3.96,4.155,4.17,4.61);
  leap=h(4.046,4.215);
  float recovery=g(4.64,.21);
  laugh=h(4.73,5.29);
  shake=sin(32*t+1.62f)*g(4.66,.29f);
  lift=b(.63f,1.10f,2.23f,2.89f);
  stretch=.052f*lift+.062f*cringe-.089f*sneeze-.014f*laugh;
  breath=.014f*sin(4.0f*t+.56f)+.037f*cringe-.048f*sneeze+.014f*laugh*sin(17.f*t);
  open=.065f*g(1.13,.43)+.12f*g(2.17,.33)+.53f*cringe+.88f*sneeze+.40f*laugh+.25f*g(5.25,.21);
  eyelids=(1-.12f*b(0,.1,.3,.51)+.102f*perk-.14f*contact-.49f*tickle)
    *(1-b(1.46f,1.52f,1.537f,1.63f))*(1-b(3.61,3.86,4.48,4.91))*(1-.205f*laugh-.79f*g(5.34,.122f));
  eyelids=clip(eyelids,0,1.13);
  yaw=.29f+.347f*b(.58f,.96f,1.17f,2.15f)-.29f*b(1.29f,2.38f,2.59f,3.15f)
        -.10f*contact+.06f*cringe+.142f*sneeze+.20f*shake+.16f*laugh+.019f*cos(t*4);
  pitch=.13f-.31f*lift-.08f*g(1.18f,.22f)-.13f*contact+.033f*tickle-.28f*cringe
      +.31f*sneeze-.22f*recovery-.26f*laugh-.025f*cos(t*4);
  roll=-.068f+.27f*b(.77f,1.18f,1.69f,2.45f)-.14f*contact+.085f*cringe-.19f*shake
      +.252f*laugh+.023f*sin(t*2.71f);
  pos=V(-.52f+.13f*lift+.16f*h(1.34f,2.61f)+.063f*cringe+.18f*sneeze-.06f*laugh+.025f*sin(t*2),
     -.042f+.135f*lift+.10f*contact+.142f*cringe-.139f*sneeze+.091f*recovery+.063f*laugh+breath,
     -.11f+.18f*lift+.13f*contact-.17f*cringe+.3f*sneeze);
  A=Axes{}.turn(Z,roll).turn(X,pitch).turn(Y,yaw);
  tip=V(0,-.166f+.023f*tickle+.014f*cringe,.94f+.009f*tickle);
  V arrive=loc(tip+V(0,.194f,.060f));
  float u=clip((t-.04f)/2.72f);
  V floating(1.61f-1.31f*u+.24f*sin(u*5.78f),1.41f-1.12f*u+.155f*cos(u*10.32f),.55f+.58f*u);
  flake=mix(floating,arrive,h(1.87f,2.76f))+Y*(.034f*g(2.848f,.063f));
  float s=max(0.f,t-4.10f); if(s>0.f)flake=Cub(4.10f).flake;
  flake+=V(3.69f*s+.86f*s*s,2.66f*s-2.94f*s*s,1.2f*s);
  target=mix(V(.04f,-.40f,3.31f),flake+V(.04f,.025f,1.81f-.91f*contact),look);
  target=mix(target,V(1.49f,.64f+sin(5*t)*.18f,3.32f),h(4.05f,4.76f));
 }
 V loc(V p)const{return pos+A(p*V(1-stretch*.32f,1+stretch,1));}
 V lookAt(float d)const{return loc(V(d*.357f,.058f,.573f));}
 float brow(float d)const{return .043f*perk+.060f*contact-.052f*cringe+.061f*laugh+.02f*d*perk-.025f*d*contact;}
 float width(float y)const{return .873f+.091f*gauss((y+.18f)/.29f)-.13f*ss(-.39f,-.76f,y);}
 float lip(float x)const{return -.408f+(.065f+.052f*laugh)*sq(x/.259f)-.013f*gauss(x/.045f)+.006f*tickle;}
 float muzzle(float x,float y)const{
  float cheek=.089f*gauss((abs(x)-.45f)/.26f)*gauss((y+.207f-.065f*laugh)/.21f);
  float bridge=.214f*gauss(x/.266f)*gauss((y+.232f)/.246f);
  float pads=.123f*gauss((abs(x)-.126f)/.143f)*gauss((y+.294f-.028f*laugh)/.13f);
  float socket=-.053f*gauss((abs(x)-.363f)/.21f)*gauss((y-.058f)/.206f);
  float ridge=.062f*gauss((abs(x)-.361f)/.237f)*gauss((y-.267f-brow(x<0?-1:1))/.111f);
  float chin=.146f*gauss(x/.226f)*gauss((y+.471f+.049f*open)/.205f);
  float seam=.022f*gauss((y-lip(x))/.016f)*ss(.28f,.23f,abs(x));
  return cheek+bridge+pads+socket+ridge+chin-seam;
 }
 float front(float x,float y)const{return .73f*sqrt(sat(1-sq(x/width(y))-sq(y/.76f)))+muzzle(x,y);}
 V skull(float a,float y)const{
  float r=sqrt(sat(1-sq(y/.76f)));
  float x=width(y)*r*sin(a);
  return {x,y,.73f*r*cos(a)+muzzle(x,y)*ss(.03f,.47f,cos(a))};
 }
 V face(V p)const{
  float x=abs(p.x),y=p.y;
  float w=fbm3(p*15.f,3)*.012f;
  float d=p.x<0?-1:1;
  float color=ss(-.48f,.83f,y+.28f*noise3(p*2.5f));
  V base=mix(col(0x88311d),col(0xde5c20),color);
  if(p.z<-.21f)return base;
  float mask=ss(1.13f,.74f,sq((x-.358f)/.328f)+sq((y-.037f-.08f*(x-.35f))/.275f)+w*4.f);
  float tear=.89f*ss(.116f,.052f,abs(x-.209f+.54f*y+.041f*sin(16*y)+w))*ss(.10f,-.12f,y)*ss(-.644f,-.35f,y);
  float side=.82f*ss(.42f,.58f,x-w)*ss(.10f,.015f,y+(.6f-x)*.40f+w)*ss(-.63f,-.30f,y);
  float chin=ss(.05f,-.03f,y+.076f+.98f*x*x+w)*ss(.55f,.26f,x);
  float blaze=.58f*gauss(x/.131f)*ss(.26f,-.14f,y);
  float eyepatch=ss(1.17f,.66f,sq((x-.342f)/.174f)+sq((y-.313f-brow(d)+1.6f*sq(x-.287f))/.085f)+w*7);
  V dark=mix(col(0x3d1b1a),col(0x682217),.52f+.36f*noise3(p*6));
  float stain=ss(-.12f,-.36f,y)*gauss((x-.45f)/.149f);
  base=mix(base,dark,max(mask,tear));
  base=mix(base,col(0xffe4bd),max(max(max(chin,side*(1-tear)),blaze),eyepatch)*ss(-.19f,.22f,p.z));
  float socket=sq((x-.357f)/.20f)+sq((y-.058f)/.166f);
  float lipShade=gauss((y-lip(x))/.043f)*ss(.306f,.19f,x);
  float nostril=gauss(x/.17f)*gauss((y-tip.y)/.155f);
  return base*(.94f+.11f*fbm3(p*7,3)-.14f*stain)*(1-.70f*ss(2.f,.88f,socket))*(1-.51f*lipShade)*(1-.56f*nostril);
 }
 V ear(float d,float a,float b)const{
  float liftEar=.19f*perk-.07f*contact+.077f*tickle-.39f*sneeze+.21f*shake+.04f*laugh+
        .056f*sin(5*t+1.2f*d)+.17f*bump(t,.72f+d*.044f,.14f);
  float f=sin(a),h=cos(a);
  float r=cos(b),y=sin(b);
  float shell=ss(-.08f,.36f,h);
  float bulge=(1-.31f*y);
  V q(.324f*r*f*bulge,.404f*y,.140f*h*r-.192f*sq(h*r)*shell+.06f*y*y);
  q=rot(q,Z,d*(-.56f+liftEar));
  q=rot(q,Y,d*(-.115f+.28f*shake));
  return q+V(.665f*d,.567f+.069f*liftEar,-.098f);
 }
 V earColor(float a,float b)const{
  float e=cos(a)*cos(b);
  V c=mix(col(0x7a2c24),col(0xffe8cb),ss(-.72f,-.18f,e));
  float m=ss(.45f,.71f,e+.034f*sin(a*9)*sin(b*13));
  return mix(c,mix(col(0x5b2021),col(0x301115),ss(.67f,.94f,e)),m);
 }
 V body(float a,float y)const{
  float r=sqrt(sat(1-y*y))*(1-.24f*y);
  return V(-.546f+.13f*y+.66f*(pos.x+.34f),-1.203f+y*(1.21f+.084f*lift+.15f*cringe-.093f*sneeze),-.411f)
          +V(.935f*sin(a)*r,breath,.784f*cos(a)*r);
 }
 V coat(float a,float y)const{
  float front=cos(a);
  return mix(col(0x933519),col(0x24171d),ss(-.2f,.58f,front+y*.28f+sin(5*a)*.08f));
 }
 void pose(Stage& S);
 void groom(Stage& S);
};
void Cub::pose(Stage& S){
 S.mesh(114,72,[&](float u,float v){float a=u*TAU,y=v*2-1;return Point{body(a,y),coat(a,y)*.72f,V(a,y,0),PELT};});
 S.mesh(224,141,[&](float u,float v){V p=skull(u*TAU,(v*2-1)*.76f);return Point{loc(p),face(p)*.74f,p,PELT};});
 for(float d:{-1.f,1.f}){
  S.mesh(82,54,[&](float u,float v){
   float a=u*TAU,b=(v-.5f)*PI;
   V p=ear(d,a,b);
   return Point{loc(p),earColor(a,b)*.69f,p,PELT};
  });
  V eye=lookAt(d);
  Axes R=A.turn(A.y,d*.289f);
  V sight=unit(target-eye);
  float radius=.184f;
  S.oval(eye,V(radius),sight,IRIS,R,112,V(d,eyelids,0));
  // Both eyelids move on the same globe. A trailing wet edge catches the key.
  for(float sign:{-1.f,1.f}){
   auto lid=[&](float u,float v){
    float h=(u-.5f)*PI;

    float phi=-.078f+.063f*d*sin(h)+eyelids*(sign>0?1.11f:-.91f)+.135f*laugh+.157f*(1-eyelids)*cos(2*h);
    float f=mix(phi,sign*1.87f,v);
    V n(sin(h),cos(h)*sin(f),cos(h)*cos(f));
    float r=radius+.004f+.035f*sin(PI*v);
    return eye+R(n*r);
   };
   S.mesh(70,24,[&](float u,float v){
    V p=lid(u,v);
    V c=mix(col(0x1b1014),col(0x6c2a18),ss(.017f,.57f,v));
    return Point{p,c,A.local(p-pos),LID};
   });
   S.pipe(58,8,[&](float u){
    float f=sin(u*PI);
    return Point{lid(u,0),sign>0?col(0x180e11):col(0x3d1b19),.0025f+f*(sign>0?.009f:.0055f),LEATHER};
   });
  }
 }
 // Nose pad is broad at the top with a taper and a cleft in the leather.
 S.mesh(95,57,[&](float u,float v){
  float a=u*TAU,b=(v-.5f)*PI,s=sin(b),r=cos(b);
  V q(.148f*sin(a)*r*(1+.31f*s),.098f*s,.108f*cos(a)*r);
  float n=gauss((abs(q.x)-.077f)/.031f)*gauss((q.y+.012f)/.026f)*ss(.0f,.05f,q.z);
  q.z-=.021f*n+.005f*gauss(q.x/.009f)*ss(.03f,-.03f,q.y);
  V c=mix(col(0x1e141a),col(0x553741),.31f+.21f*s);
  return Point{loc(tip+q),c*(1-.86f*n),q,NOSE};
 });
 for(float d:{-1.f,1.f}){
  V q=tip+V(.078f*d,-.012f,.083f);
  S.oval(loc(q),V(.031f,.017f,.008f),col(0x0c0609),THROAT,A.turn(A.y,d*.55f).turn(A.z,.43f*d),28);
 }
 // Mouth and tongue conform to a curved nasolabial surface.
 auto mouth=[&](float u,float v){
  float x=(2*u-1)*(.251f+.054f*laugh);
  float y=lip(x)+.015f*open*gauss(x/.123f)-(.012f+.179f*open)*pow(sat(sin(u*PI)),.655f)*v+.048f*open*sq(v)*sq((u-.5f)*2)*sin(u*PI);
  return V(x,y,front(x,y)+.018f+.029f*sin(u*PI)+.029f*open*sin(v*PI)*sin(u*PI));
 };
 S.mesh(76,22,[&](float u,float v){
  V q=mouth(u,v);
  V c=mix(col(0x200817),col(0xf67377),ss(.49f,.57f,v-.79f*sq((u-.49f)*2))*ss(.12f,.32f,open));
  return Point{loc(q),c,V(u,v,0),v>.44f?LICK:THROAT};
 });
 S.pipe(65,9,[&](float u){return Point{loc(mouth(u,.01f)),col(0x321719),.007f+.006f*sin(PI*u),THROAT};});
 S.pipe(65,10,[&](float u){
  V q=mouth(u,1);
  return Point{loc(q),col(0x492120),(.003f+.010f*open)*sin(PI*u),LEATHER};
 });
 S.pipe(23,7,[&](float u){
  float y=mix(-.225f,lip(0),u);
  V p(0,y,front(0,y)+.015f);
  return Point{loc(p),col(0x4e2623),.006f+.005f*cos(u*PI),LEATHER};
 });
}
// Soft snowy bounce under the muzzle. The strongest transmission is on the guard hairs.
V light(V p,V N,V view,V base,float root,float occ=1.f){
 float s=sat(.31f+.72f*dot(N,key));
 float b=sat(.37f+.78f*dot(N,sun));
 float rim=sq(sat(1-dot(N,view)));
 float bounce=sat(.2f-.71f*N.y);
 V env=V(.161f,.195f,.267f)+V(.172f,.259f,.386f)*bounce+V(.91f,.71f,.5f)*s;
 V c=base*env*occ;
 c+=V(1.18f,.525f,.21f)*(base+V(.08f,.028f,.018f))*b*(.75f+2.35f*rim)*occ;
 c+=V(.035f,.044f,.061f)*(rim+.15f)*occ;
 return c*root;
}
void Cub::groom(Stage& S){
 RNG G{10383};
 auto draw=[&](V p,V N,V g,float l,float r,V c,float occlude){
  V view=unit(S.eye.p-p);
  float face=dot(view,N);
  if(face<-.42f)return;
  float turn=G.s(),streak=G.r();

  g=unit(g);
  V normal=unit(N+g*.159f);
  V tangent=unit(g+N*.38f+G.v()*.128f);
  float satin=.26f*sq(1-sq(dot(tangent,unit(view+sun))));
  float q=G.r();
  l*=.70f+.46f*q+.26f*sq(sq(q));
  V d=tangent*l;
  V bend=unit(N-tangent*.35f)*(.134f*l);
  V e=p+d+V(-.12f*sneeze,.06f*shake,.047f)*l;
  V m=mix(p,e,.52f)+bend;
  V root=p-N*.009f;
  V dye=light(m,normal,view,c,.81f+.40f*streak+.25f*turn,occlude);
  float glow=sq(sat(.29f+dot(sun,N)))*sq(sat(1-face));
  V fleck=V(1.72f,.72f,.203f)*(glow*(.43f+1.09f*streak)*occlude);
  V color=dye+fleck;
  S.hair(root,m,r,color*.82f,.96f,true);
  S.hair(m,e,r*.71f,color*(1.02f+satin),.94f,true);
  if(q>.73f){
   V end=e+d*.24f-bend*.43f;
   S.hair(e,end,r*.348f,color*(1.16f+satin),.85f,true);
  }
 };
 // Fibonacci sites with stationary clump noise in bind space.
 for(int i=0;i<268739;++i){
  G.state=41978+i*7919u;
  float a=TAU*frac(float(i*.61803398875-std::floor(i*.61803398875))),y=(i+.5f)/268739.f*1.52f-.76f;
  if(cos(a)<-.9f&&y<.61f)continue;
  V q=skull(a,y); float x=abs(q.x),d=q.x<0?-1:1;
  V dx=skull(a+.003f,y)-skull(a-.003f,y);
  V dy=skull(a,min(y+.003f,.76f))-skull(a,max(y-.003f,-.76f));
  V n=unit(cross(dx,dy));
  V p=loc(q);
  if(dot(A(n),S.eye.n)>.46f)continue;
  float w=ss(-.23f,.45f,q.z);
  float mask=ss(.17f,.24f,sqrt(sq(x-.357f)+sq((y-.058f)*1.07f)));
  float muzzle=ss(.0f,-.14f,y)*ss(.45f,.28f,x);
  float cheek=ss(.39f,.89f,x)*ss(.34f,-.14f,y);
  float length=(.083f+.072f*cheek+.012f*sin(10*a))*(1-w*(1-mask)*.81f)*(1-.67f*muzzle*w);
  float seam=ss(.013f,.044f,abs(y-lip(x)+.09f*open)-.094f*open);
  if(w>.8f&&x<.31f)length*=.17f+.83f*seam;
  float fluff=fbm3(q*8.86f,2),comb=noise3(q*18.4f);
  length*=1+.25f*fluff+.13f*comb;
  float chin=ss(-.16f,-.53f,y);
  V g(.84f*q.x+.19f*d*mask+.18f*fluff,-.37f-.24f*chin+.58f*ss(.21f,.67f,y)+.39f*fluff,
       -.52f+.31f*comb);
  V around=unit(V(d*(.59f+.43f*max(0.f,y)),y-.015f-.15f*x,-.43f));
  g=mix(around,g,mask);
  g=unit(g-n*dot(g,n)+n*(.28f+.109f*comb+.38f*ss(.57f,.745f,y)));
  V c=face(q);
  float occ=.63f+.37f*ss(-.63f,-.31f,y)+.09f*fluff;
  if(q.z>.55f)occ*=1-.31f*gauss(x/.21f)*gauss((y+.23f)/.127f);
  draw(p,A(n),A(g),length,.00177f,c,occ);
 }
 for(float d:{-1.f,1.f}){
  for(int i=0;i<28021;++i){
   G.state=2901+i*71u;
   float y=(i+.5f)*2/28021.f-1;
   float a=TAU*(i*.61803398875-std::floor(i*.61803398875)),b=asinf(y);
   V q=ear(d,a,b);
   V n=unit(cross(ear(d,a+.005f,b)-ear(d,a-.005f,b),ear(d,a,b+.005f)-ear(d,a,b-.005f)));
   float f=cos(a)*cos(b),edge=ss(.92f,.47f,f);
   V g=unit(V(d*.46f+.3f*noise3(q*12),.78f+.17f*sin(a*8),-.18f+f*.63f));

   float l=mix(.041f,.103f,edge)*(.93f+.20f*noise3(q*16))*(1-.25f*ss(.36f,.87f,f));
   V c=earColor(a,b);
   draw(loc(q),A(n),A(g),l,.00183f,c,.61f+.33f*edge);
  }
 }
 for(int i=0;i<43033;++i){
  G.state=14561+i*131u;
  float a=G.s()*1.98f, y=G.r()*1.41f-.46f;
  V p=body(a,y),g=unit(V(.61f*sin(a),-1,-.37f));
  V n=unit(V(sin(a),.36f+y,cos(a)));
  draw(p,n,g,.152f,.00204f,coat(a,y),.22f+.62f*ss(pos.y-.62f,pos.y-1.16f,p.y));
 }
 G.state=364571;
 for(float d:{-1.f,1.f})for(int i=0;i<13;++i){
  float x=.156f+.098f*G.r(),y=-.288f+.067f*G.s();
  V r=V(d*x,y,front(d*x,y));
  V e=r+V(d*G.span(.36f,.87f),G.span(-.34f,.09f),G.span(.024f,.239f));
  float arch=G.span(.046f,.108f);
  V prev=loc(r);
  for(int k=1;k<=18;++k){
   float u=k/18.f;
   V next=loc(mix(r,e,u)+Y*(sin(PI*u)*arch+u*u*(sneeze*.13f+.069f*shake))+
           Z*(.085f*sin(u*PI)));
   V color=mix(V(.12f,.07f,.053f),V(1.41f,.857f,.543f),ss(.03f,.79f,u));
   S.hair(prev,next,.0022f*(1-.76f*u),color,.80f,true);
   prev=next;
  }
 }
}
void crystal(Stage& S,Cub& c){
 float v=c.t;
 float turn=ss(2.65f,2.13f,v)+c.leap;
 Axes W=Axes{}.turn(Z,min(2.71f,v)*1.64f+.22f+.14f*sin(5*v)+max(0.f,v-4.1f)*9.47f).turn(X,.08f+turn*.65f*sin(4*v)).turn(Y,.19f+.46f*turn*cos(5.1f*v));
 V ice=V(.86f,1.51f,2.09f);
 for(int i=0;i<6;++i){
  V A=W(V(sin(i*TAU/6),cos(i*TAU/6),0));
  V B=cross(A,W.z);
  auto wand=[&](V start,V delta,float w){
   S.pipe(4,6,[&](float u){
    return Point{start+delta*u,ice*(.76f+.82f*u),w*(1-.35f*u),ICE};
   });
  };
  wand(c.flake,A*.109f,.0097f);
  for(float d:{-1.f,1.f}){
   for(int j=0;j<2;++j){
    float l=.031f-.009f*j;
    wand(c.flake+A*(.045f+.035f*j),(A*.77f+B*d)*l,.0067f-.001f*j);
   }
  }
  wand(c.flake+A*.032f,(rot(A,W.z,TAU/6)-A)*.032f,.0051f);
  S.oval(c.flake+A*.105f,V(.0087f),ice*2.84f,ICE,W,8);
 }
 S.oval(c.flake,V(.017f),ice*2.83f,ICE,W,9);
}
// Far branches and snow lit through a band of cold mist.
Frame forest(Stage &S,float t){
 Frame F(S.w0,S.h0);
 float drift=.035f*t;
 for(int y=0;y<F.h;++y)for(int x=0;x<F.w;++x){
  float u=(float(x)/F.w-.5f)*1.7778f+drift*.38f,v=float(y)/F.h;
  float fog=fbm(u*3-5,v*3,4);
  float b=gauss((u+.65f)/.43f)*gauss((v-.24f)/.64f);
  V sky=mix(V(.43f,.61f,.71f),V(.036f,.104f,.136f),ss(-.47f,1.1f,v+.37f*fog));
  sky=mix(sky,V(1.83f,.944f,.468f),b*.7f);
  float pine=ss(-.44f,.23f,noise(u*13.3f+v*.22f,7.f)+.29f*fog+.07f*noise(u*61,v*9));
  V wood=mix(V(.026f,.09f,.109f),V(.16f,.31f,.36f),.38f+.54f*fog);
  wood+=V(.39f,.14f,.062f)*b;
  sky=mix(sky,wood,pine*.93f);
  float snow=ss(.04f,-.08f,v-.80f-.37f*u+.24f*fbm(u*4,v*4,3));
  sky=mix(sky,V(.336f,.51f,.68f),.31f*(1-snow));
  F(x,y)=sky*(.97f+.19f*fog);
 }
 F.blur(max(1,F.w/115),3);
 RNG R{938};
 for(int i=0;i<166;++i){
  float u=R.span(-.11f,1.14f)-.011f*t,v=R.r();
  float r=R.span(.006f,.038f)*F.w;
  V color=u<.34f?V(2.45f,1.38f,.72f):V(.51f,.89f,1.24f);
  float l=.13f*R.r()+.055f;
  if(i<15){u=R.span(.71f,1.11f)-.008f*t;v=.53f+.08f*sin(u*17)+.047f*R.s();color=V(2.8f,1.41f,.51f);l=R.span(.11f,.69f);r*=.79f;}
  float cx=u*F.w,cy=v*F.h;
  for(int y=max(0,int(cy-r*1.14f));y<min(F.h,int(cy+r*1.14f));++y)
  for(int x=max(0,int(cx-r*1.14f));x<min(F.w,int(cx+r*1.14f));++x){
   float k=(sq(x-cx)+sq(y-cy))/sq(r);
   F(x,y)+=color*(l*ss(1.13f,.63f,k)*(.65f+.45f*k));
  }
 }
 return F;
}
V paint(Stage& S,Cub& c,int k,V p,V N,V E,Film a){
 V R=reflect(-E,N),base=a.c;
 if(a.tag==ICE){
  float spark=pow(sat(dot(R,key)),7.f)+pow(sat(dot(R,sun)),4.f);
  return base*(.78f+2.94f*spark);
 }
 if(a.tag==IRIS){
  V n=unit(p-c.lookAt(a.s.x)),g=unit(a.c);
  float radial=sqrt(sat(1-sq(dot(n,g))));
  float az=atan2f(dot(n,c.A.y)-dot(g,c.A.y),dot(n,c.A.x)-dot(g,c.A.x));
  float f=.90f+.13f*sin(az*68+2*radial)+.12f*noise(az*61,radial*10);
  float shade=ss(.9f,.08f,dot(n,c.A.y));
  float pupil=.54f+.06f*c.look-.047f*c.contact;
  V iris=mix(col(0x190c0d),col(0xc86b2e),sat(-n.y+.22f)*f);
  float ring=ss(.80f,.675f,radial)*ss(pupil-.026f,pupil+.03f,radial);
  V b=mix(col(0x0d080d),iris,ring);
  b=mix(b,col(0xb59c84),ss(.828f,.928f,radial)*ss(.12f,.77f,dot(n,E)));
  b*=.36f+.71f*shade;
  float fresnel=.047f+.24f*pow(1-sat(dot(E,n)),4.f);
  b+=V(.31f,.57f,.91f)*(ss(-.02f,.45f,R.y)*fresnel*(.36f+.55f*ss(.95f,-.72f,R.x)));
  b+=V(.056f,.056f,.081f)*ss(-.65f,-.95f,R.y);
  b+=V(3.07f,3.37f,3.92f)*lobe(R,unit(V(-.56f,.69f,.75f)),39);
  b+=V(.56f,.89f,1.28f)*lobe(R,unit(V(-.23f,.48f,1)),120);
  b+=V(1.24f,.84f,.61f)*lobe(R,key,124);
  b+=V(.82f,1.48f,2)*lobe(R,unit(c.flake-p),109)*ss(2.1f,.74f,length(c.flake-p));
  return b;
 }
 if(a.tag==THROAT)return base*.66f;
 if(a.tag==LICK)return base*(.49f+.43f*ss(.44f,.91f,a.s.y))* (1-.26f*gauss((a.s.x-.5f)/.026f)*ss(.79f,.49f,a.s.y));
 float ao=(a.tag==PELT?1-.73f*S.occlusion(k,N,.19f):1.f);
 V color=light(p,N,E,base,1,ao);
 if(a.tag==PELT)color*=.95f+.15f*noise3(a.s*163);
 if(a.tag==LID){
  float d=a.s.x<0?-1:1;
  float fibre=noise3(a.s*V(42,177,78));
  color=light(p,unit(c.A.z+N*.28f+X*d*.22f),E,mix(c.face(a.s),base,.72f),1.f,1.15f);
  color*=1.f+.24f*fibre;
 }
 if(a.tag==LEATHER){
  color+=V(.094f,.10f,.13f)*pow(sat(dot(R,key)),18.f);
 }
 if(a.tag==NOSE){
  float n=fbm3(a.s*162,2);
  color*=.86f+n*.15f;
  color+=V(.12f,.165f,.203f)*ss(-.10f,.95f,R.y)*(.8f+.26f*n);
  color+=V(.49f,.42f,.41f)*lobe(R,key,7)*(.72f+.34f*n);
  color+=V(.85f,.47f,.31f)*lobe(R,sun,18);
 }
 return color;
}
void snow(Stage& S,Cub& c){
 RNG R{93847};
 auto disc=[&](V p,float r,V dye,float alpha,float softness){
  V a=S.eye.scan(p);
  if(a.z<1)return;
  r=r*S.eye.f/a.z;
  r=max(.9f,r);
  int x0=max(0,int(a.x-r)),y0=max(0,int(a.y-r));
  int x1=min(S.w-1,int(a.x+r)),y1=min(S.h-1,int(a.y+r));
  for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
   int k=y*S.w+x;
   float d=(sq(x+.5f-a.x)+sq(y+.5f-a.y))/sq(r);
   if(S.z[k]<a.z||d>1)continue;
   float fade=ss(1.f,softness,d);
   S.image.px[k]=mix(S.image.px[k],dye,fade*alpha);
  }
 };
 for(int i=0;i<269;++i){
  float x=R.span(-4.4f,4.4f),y=R.span(-2.21f,2.21f),z=R.span(-4.27f,1.74f);
  if(i<238)z-=1.43f;
  float size=R.span(.004f,.019f);
  float drift=sin(2.41f*c.t+i)*.099f+c.t*.12f;
  y=frac((y-c.t*(.58f+R.r()*.39f))/4.42f)*4.42f-2.21f;
  float d=abs(z-.66f);
  float blur=.001f+.009f*d;
  disc(V(x+drift,y,z),size+blur,V(1.11f,1.25f,1.49f),.88f*size/(size+blur),.05f);
 }
 // A follow-through mist, cooler in the shadow of the muzzle.
 for(int i=0;i<43;++i){
  float v=c.t-4.084f-.13f*R.r();
  V jitter=R.v();
  V p=V(.247f,-.72f,1.27f)+V(2.76f,.13f+v*.47f,.73f)*v+jitter*(.04f+.40f*v);
  if(v<0)continue;
  float a=.074f*ss(0,.092f,v)*ss(.66f,.14f,v);
  disc(p,.025f+v*.57f,V(.72f,.82f,.89f),a,-.15f);
 }
 for(int i=0;i<100;++i){
  float v=c.t-4.085f-.092f*R.r();
  V direction(R.span(2.19f,4.95f),R.span(-1.12f,3.90f),R.span(-.17f,2.4f));
  V p=V(.255f,-.71f,1.22f)+direction*v-Y*(5.2f*v*v);
  float u=ss(.76f,.25f,v)*ss(0,.033f,v);
  disc(p,R.span(.004f,.019f),V(1.51f,1.77f,1.93f),u*.89f,.12f);
 }
}
void shot(int w,int h,int f){
 Cub c(f/24.f);
 Stage S(w,h,2);
 float u=ss(.0f,4.0f,c.t)-.64f*ss(4.12f,5.71f,c.t);
 S.aim(V(.42f-.31f*u,.161f-.054f*u,7.20f),V(.009f-.095f*u,.076f+.091f*u-.213f*bump(c.t,4.23f,.20f)+.041f*c.cringe,0),4.89f-.263f*u);
 Frame F=forest(S,c.t);
 c.pose(S);
 crystal(S,c);
 S.resolve([&](int k,V p,V N,V E,Film a){return paint(S,c,k,p,N,E,a);},[&](V dir){
   float w=dot(dir,S.eye.n);
   return F.sample((S.eye.f*dot(dir,S.eye.u)/w+S.w*.5f)*.5f,(S.h*.5f-S.eye.f*dot(dir,S.eye.v)/w)*.5f);
 });
 if(!control)c.groom(S);
 snow(S,c);
 S.print(6.47f,9.2f,3.f,.047f,.009f,.71f,1).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)shot(w,h,f+i);
}
