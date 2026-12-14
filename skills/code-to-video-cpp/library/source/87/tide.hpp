#pragma once
#include "marsh.hpp"
struct Tide: Stage{
 enum{SAND,ROCK,FACE,LIP,RIDGE,TUSK,EYE,INK,FIBRE,SHELL,SPARK,WEED,SILT};
 struct Pose{
   float t,press,lift,scoop,slide,release,blink,wave;
   V skull,hinge;
   M R,shell;
   Pose(float t):t(t){
     press=ss(.015f,.368f,t)*ss(.892f,.55f,t);
     scoop=ss(.343f,.631f,t);
     slide=ss(.581f,.764f,t);
     release=ss(.826f,.964f,t);
     lift=ss(.58f,.779f,t)*(1-sq(clip((t-.835f)/.11f)));
     wave=sin(62*(t-.91f))*expf(-20*max(0.f,t-.92f))*ss(.9f,.938f,t);
     blink=ss(.373f,.42f,t)*ss(.50f,.432f,t);
     float drag=.123f*sin(14*t)*press;
     skull=V(-.48f+.43f*ss(.05f,.51f,t)+drag-.21f*slide,1.258f-.57f*press+.008f*slide,.014f+.156f*press-.079f*slide);
     R=ry(.21f-.37f*scoop+.313f*slide)*rz(-.127f+.152f*press+.118f*slide)*rx(.07f+.14f*press-.134f*slide);
     float tip=ss(.37f,.762f,t);
     float fall=ss(.837f,.945f,t);
     hinge=V(.018f+.086f*scoop+.159f*slide+.094f*release,-.201f+.267f*tip+.294f*lift-.041f*fall+.079f*abs(wave)-.037f*bell(.036f,t-.79f),.718f+.053f*scoop+.21f*slide+.32f*release);
     shell=ry(-.196f+tip*.297f+.22f*release)*rz(-.361f+.617f*slide-.46f*fall+.287f*wave)*rx(-1.297f+1.35f*tip-.79f*fall-.24f*wave);
   }
   V at(V p)const{return skull+R*p;}
   V from(V p)const{return R.inv(p-skull);}
   V clam(V p)const{return hinge+shell*p;}
   V local(V p)const{return shell.inv(p-hinge);}
 };
 float t;
 Frame furrows{620,420};
 vector<float> depth;
 V sea=rgb(0x0c424e);
 Tide(int w,int h):Stage(w,h){}
 float sand(float x,float z)const{
   return .025f*noise(x*2.4f,z*2.4f)+.024f*sin(z*11+x*2+noise(x*2,z*2)*1.24f)+.008f*noise(15*x,15*z)
     -.075f*bell(.48f,x-.11f)*bell(.49f,z-.87f);
 }
 V pad(float s,float u,float v)const{
   float a=(u-.51f)*2.63f,b=.666f-1.46f*v;
   return V(s*(.444f+.477f*sin(a)*cos(b)),.029f+.377f*sin(b)-.064f*sin(a)*cos(b),.08f+.54f*cos(a)*cos(b));
 }
 // Rooted hairs share bulk curvature, then meet the lip, shell, and seabed.
 V hair(const Pose&a,float s,float u,float v,float h,float seed,int mode)const{
    float spread=.29f*sin(9*u+seed)*.21f;
    float load=ss(.235f,.067f,abs(u-.25f));
    V root=pad(s,u,v);
    V p=root+V(s*(u-.18f)*h*(.295f+.198f*v),-.422f*h-.296f*h*h,.46f*h-.285f*sq(h)*(.23f+v));
    p+=V(.053f*sin(1.37f*seed)+.047f*cos(u*53+h*4),.166f*v-.1f+.076f*sin(seed*11.6f),.081f*sin(seed*53)+.12f*(1-v))*h;
    p.x+=s*spread*h;
    // Lower bundles turn forward as the lip digs.
    p.z+=.159f*sq(h)*a.press;
    p.y+=.122f*a.slide*sq(h);
    V world=a.at(p);
    if(control||mode==2)return world;
    float gather=ss(.33f,.075f,abs(p.x))*ss(.21f,.52f,a.t)*ss(.94f,.704f,a.t);
    V q=a.local(world);
    float wide=ss(-.083f,.21f,q.y)*ss(.862f,.64f,q.y);
    float xlim=(.141f+.418f*wide);
    float cover=ss(.48f,.094f,abs(q.z))*ss(-.41f,.005f,q.y)*ss(1.1f,.749f,q.y);
    float pinch=ss(.658f,.935f,h)*ss(.417f,.646f,a.t);
    float shift=ss(.51f,.071f,abs(p.x))*ss(.1f,.56f,h)*ss(.933f,.77f,a.t);
    float dir=s;
    float dist=ss(xlim+.13f,.0f,abs(q.x));
    q.x+=dir*.405f*shift*cover*(1-pinch);
    q.y-=.03f*pinch*gather;
    q.z-=.169f*shift*cover;
    // Rounded exclusion hull of the two valved shell.
    V radii(.503f,.424f,.184f),center(0,.309f,0);
    V d=(q-center)/radii;
    float len=length(d);
    if(len<1.05f){
      V n=unit(d);
      q=center+radii*n*smoother(len,1.f,.036f);
    }
    world=a.clam(q);
    if(mode==1)return world;
    float floor=sand(world.x,world.z)+.008f;
    float deflect=max(0.f,floor-world.y);
    world.x+=s*deflect*(.339f+.343f*u);
    world.z+=deflect*.342f;
    world.y=smoother(world.y,sand(world.x,world.z)+.008f,.068f);
    return world;
 }
 template<class F>void roots(F fn){
  RNG g{11811};
  for(float s:{-1.f,1.f})for(int row=0;row<9;row++)for(int k=0;k<23;k++){
   float u=(k+.31f+g.s()*.26f+.36f*(row%2))/23.f;
   float v=(row+.39f+g.s()*.24f)/9.f;
   float seed=g.span(1,94);
   fn(s,u,v,seed);
  }
 }
 void grooves(const Pose& pose){
  std::fill(furrows.px.begin(),furrows.px.end(),V(0));
  if(control)return;
  auto mark=[&](V point,float amount){
    float x=310+point.x*143,y=point.z*143+119;
    for(int j=max(0,int(y)-4);j<=min(furrows.h-1,int(y)+4);j++)
      for(int i=max(0,int(x)-4);i<=min(furrows.w-1,int(x)+4);i++){
       float r=sq(i-x)+sq(j-y);
       auto &p=furrows(i,j);p.x=max(p.x,amount*expf(-r*.38f));p.y=max(p.y,amount*expf(-r*.116f));
      }
  };
  for(int f=30;f<=int(t*143);f++){
    Pose a(f/143.f);
    if(a.press<.17f)continue;
    roots([&](float s,float u,float v,float seed){
      if(v>.82f||sin(seed)<-.51f)return;
      V p=hair(a,s,u,v,1,seed,1);
      float depth=sand(p.x,p.z)-p.y;
      if(depth>-.02f)mark(hair(a,s,u,v,1,seed,0),ss(-.022f,.08f,depth)*ss(.69f,.025f,t-a.t));
    });
  }
 }
 void floor(const Pose&a){
   grid(SAND,144,108,[&](float u,float v){
     float x=(u-.5f)*10,z=-11+14*powf(v,.45f);
     V p(x,sand(x,z),z);return Vertex{p,rgb(0x32575a),p};
   });
   RNG r{72};
   for(int i=0;i<1410;i++){
      float x=r.span(-3.4f,3.4f),z=r.span(-4.9f,2.4f),sz=r.span(.003f,.024f)+p16(r.r())*.23f;
      if(abs(x)<1.42f&&z>-.36f&&z<2.34f)sz*=.17f;
      if(sz<.007f)continue;
      V c=mix(rgb(0x0f2932),rgb(0x84978a),r.r());
      if(i%12==0)c=rgb(0xc69767);
      ell(ROCK,V(x,sand(x,z),z),V(sz*r.span(.79f,1.53f),sz*r.span(.36f,.93f),sz),c,ry(1.2f*x),sz>.1f?11:6,.293f);
   }
   for(int i=0;i<63;i++){
    float x=r.span(-5.3f,5.3f),z=r.span(-5.4f,-1.6f),sz=r.span(.32f,1.31f);
    for(int k=0;k<4;k++){
     M R=ry(r.r()*TAU);
     float tilt=r.s();
     grid(WEED,2,14,[&](float u,float v){
       V p=V(x,0,z)+R*V((u-.5f)*.14f*sqrt(1-v)+v*tilt*.36f,v*sz,.067f*sin(v*9+x+t*6));
       return Vertex{p,mix(rgb(0x082f31),rgb(0x48744b),v),V(u,v,0)};
     });
    }
   }
 }
 void clamshell(const Pose&a){
  for(float side:{-1.f,1.f}){
   grid(SHELL,176,62,[&](float u,float v){
    float b=(u-.5f)*2.56f,angle=(u-.5f)*TAU*16;
    float ribs=cos(angle),micro=cos(angle*4);
    float edge=.69f-.148f*sq(sin(b))+.014f*ribs+.004f*micro;
    float r=.019f+v*edge;
    float flow=.008f*sin(54*r-.8f*sin(3*b));
    float z=(.112f*sin(PI*powf(v,.76f))+.012f+.049f*v+.016f*ribs*v)*sqrt(clip(1-sq(2*u-1)))+.003f*micro*v+.15f*flow;
    V p(sin(b)*r*1.035f,r*cos(b),z*side);
    float strip=ss(-.35f,.38f,sin(angle*.5f-.21f)+.33f*cos(v*14));
    V col=mix(rgb(0xc7341e),rgb(0xffda8d),strip);
    col=mix(col,rgb(0xfdf0c6),ss(.75f,1,v)*(.58f+.15f*ribs));
    col*=.88f+.23f*v+.12f*ribs+.049f*micro;
    return Vertex{a.clam(p),col,V(u,v,angle)};
   });
   ell(SHELL,a.clam(V(side*.102f,.054f,-.013f)),V(.157f,.061f,.036f),rgb(0xfbb576),a.shell*rz(side*.019f),22);
  }
  grid(SHELL,176,9,[&](float u,float v){
    float b=(u-.5f)*2.56f,angle=(u-.5f)*TAU*16;
    float r=.709f-.148f*sq(sin(b))+.014f*cos(angle)+.004f*cos(angle*4);
    V p(sin(b)*r*1.034f,r*cos(b),(.06f+.016f*cos(angle))*sqrt(clip(1-sq(2*u-1)))*(2*v-1));
    return Vertex{a.clam(p),mix(rgb(0x3e121b),rgb(0xfdd497),ss(.17f,.41f,abs(v-.5f))),V(u,1,angle)};
  });
 }
 void whiskers(const Pose&a){
   roots([&](float s,float u,float v,float seed){
     V root=hair(a,s,u,v,0,seed,0);
     ell(RIDGE,root,V(.022f,.018f,.011f),rgb(0x754a31),a.R,8);
     float thick=.0087f+.0037f*cos(seed*11);
     V c=mix(rgb(0xf1cd88),rgb(0xfff9d6),.5f+.5f*cos(seed));
     V path[21],tmp[21];
     for(int j=0;j<=20;j++)path[j]=hair(a,s,u,v,j*.05f,seed,0);
     // A row of thicker guard hairs goes down the outside, passes the
     // scalloped lip, then curls under the hinge at the load-bearing moment.
     bool hook=u>.258f&&u<.546f&&v>.438f&&v<.633f&&cos(seed)>.011f;
     float grip=control?0:ss(.524f,.695f,t)*ss(.884f,.833f,t);
     if(hook && grip>0){
       float n=(u-.258f)/.288f,bend=sin(seed*3.11f);
       thick+=.0046f*grip;
       V edge=a.clam(V(s*(.388f+.208f*n+.031f*bend),.283f+.19f*(v-.5f)+.048f*bend,.146f-.114f*n+.024f*bend));
       V hookTip=a.clam(V(s*(-.062f+.23f*n),-.006f+.152f*(1-n)+.061f*bend,.184f-.123f*n));
       V shoulder=a.clam(V(s*(.468f+.257f*n+.037f*bend),.65f,.165f-.27f*n));
       V lower=a.clam(V(s*(.295f+.368f*n+.036f*bend),-.11f+.137f*(1-n),.164f-.132f*n));
       V inside=a.clam(V(s*.201f,-.083f+.084f*(1-n)+.022f*bend,.172f-.109f*n));
       for(int j=0;j<=20;j++){
         float h=j*.05f;
         V target=j<11?bez(root,root+a.R*V(s*.051f,-.127f,.309f),shoulder,edge,h/.55f):
                      bez(edge,lower,inside,hookTip,(h-.55f)/.45f);
         target.y=smoother(target.y,sand(target.x,target.z)+.016f,.049f);
         path[j]=mix(path[j],target,grip);
       }
     }
     for(int repeat=0;repeat<4;repeat++){
       for(int j=1;j<20;j++)tmp[j]=mix(path[j],(path[j-1]+path[j+1])*.5f,.63f);
       for(int j=1;j<20;j++)path[j]=tmp[j];
     }
     loft(FIBRE,20,5,[&](float h){
       float radius=thick*(1-.93f*powf(h,hook?1.88f+grip*2.9f:1.88f));
       V col=c*(.47f+.67f*ss(-.04f,.47f,h));
       return Vertex{path[int(20*h+.5f)],col,V(radius)};
     },X);
   });
 }
 void beast(const Pose&a){
  // Neck taper and the trailing plane of a broad diving foreflipper.
  globe(FACE,68,48,[&](V q,float u,float v){
    V p=V(-.63f+.19f*sin(t*4),.99f,-2.01f)+V(1.51f*q.x,1.24f*q.y-.66f*q.z,1.96f*q.z);
    p.x+=.79f*q.z;
    return Vertex{a.at(p),rgb(0x8c583d),q};
  });
  for(float s:{-1.f,1.f}){
    grid(FACE,36,25,[&](float u,float v){
      float l=1.87f*u;
      V p=V(-.42f+s*(.89f+l),.43f-.56f*u-.26f*sin(u*PI)+.24f*sin(6*t+u*5),-1.54f-.71f*u);
      float r=sin(PI*powf(u,.83f));
      p+=V(0,.49f*r*(v-.5f),1.33f*r*(v-.5f));
      p.y+=.048f*cos(v*8*PI)*u;
      return Vertex{a.at(p),rgb(0x643a32),V(u,v,0)};
    });
  }
  globe(FACE,100,64,[&](V q,float u,float v){
    V p=q*V(1.34f,1.18f,1.094f);
    p+=V(0,.411f,-.83f);
    p.y+=.084f*q.z;
    p.z+=.057f*noise3(q*4)+.017f*sin(q.y*34+q.z*7+q.x*3);
    return Vertex{a.at(p),mix(rgb(0x7c4435),rgb(0xb96a45),ss(-.4f,.92f,q.z)),q};
  });
  for(float s:{-1.f,1.f}){
    // Rolled eyelid following the cornea, with fleshy skin bunched around it.
    V eye=V(s*.842f,.746f,.009f);
    M ring=ry(s*.429f)*rx(.237f);
    for(int k=0;k<4;k++)grid(RIDGE,62,10,[&](float u,float v){
      float ang=u*TAU,b=v*TAU;
      V q(cos(ang),sin(ang),0);
      float rad=.148f+.031f*k+.041f*cos(b)+.012f*sin(ang*3+k*.63f);
      V p=eye+ring*(q*V(rad*1.22f,rad*(.88f-.27f*a.blink),0)+Z*(.071f-.031f*k+.029f*sin(b)-.011f*sin(ang*3.12f)));
      return Vertex{a.at(p),mix(rgb(0x582a23),rgb(0xb8724c),k*.315f),q};
    },true,true);
    M look=ry(s*.189f)*rx(.363f-.149f*a.slide);
    globe(EYE,44,30,[&](V q,float u,float v){
      return Vertex{a.at(eye+look*(V(.149f,.137f*(1-.82f*a.blink),.149f)*q)),V(1),q};
    });
    globe(LIP,66,40,[&](V q,float u,float v){
      V p=V(s*.444f,.028f-.064f*s*q.x,.078f)+q*V(.477f,.377f,.54f);
      p.z+=.004f*noise3(q*28);
      return Vertex{a.at(p),mix(rgb(0x985742),rgb(0xe39c70),ss(-.5f,.83f,q.z)),q};
    });
    // Root cap and gently narrowing curve of ivory.
    loft(TUSK,56,28,[&](float u){
      V p=bez(V(s*.814f,.27f,-.188f),V(s*1.096f,-.036f,.019f),V(s*1.22f,-.792f,.115f),V(s*1.271f,-1.177f,-.13f),u);
      V world=a.at(p);
      float r=.159f*powf(clip(1-u*u),.58f)+.011f;
      return Vertex{world,mix(rgb(0x956238),rgb(0xf9e8bc),ss(.02f,.46f,u)),V(r,r*.92f,0)};
    });
    globe(RIDGE,40,24,[&](V q,float u,float v){
      return Vertex{a.at(V(s*.893f,.18f,-.155f)+q*V(.217f,.223f,.19f)),rgb(0xa05b42),q};
    });
  }
  globe(FACE,72,38,[&](V q,float u,float v){
    V p=V(0,.4f,.268f)+q*V(.519f,.29f,.341f);
    p.y+=.05f*sq(q.x);
    return Vertex{a.at(p),mix(rgb(0x5c3432),rgb(0x9e5642),ss(-.41f,.81f,q.y)),q};
  });
  for(float s:{-1.f,1.f}){
   M ring=rz(s*.688f)*ry(s*.31f);
   V p=V(s*.184f,.451f,.596f);
   ell(INK,a.at(p),V(.07f-.037f*a.press,.133f,.027f),rgb(0x211419),a.R*ring,28);
   grid(RIDGE,38,10,[&](float u,float v){
    V q(cos(u*TAU),sin(u*TAU),0);
    V b=q*V(.071f-.036f*a.press,.135f,0)+q*(.022f*cos(v*TAU))+Z*(.019f*sin(v*TAU));
    return Vertex{a.at(p+ring*b),rgb(0x673229),q};
   },true,true);
  }
  whiskers(a);
 }
 void sediment(const Pose&a){
   RNG r{733};
   for(int k=0;k<1260;k++){
     float dt=t-r.span(.277f,.8f);
     V start(r.s()*.78f,.034f,r.span(.54f,1.12f));
     float size=r.span(.002f,.011f);
     V vel(r.s()*2.82f,.73f+r.r()*3.1f,r.s()*1.33f);
     if(dt<=0||dt>.43f)continue;
     V p=start+vel*dt-Y*(8.2f*dt*dt);
     if(p.y<0)continue;
     ell(SILT,p,V(size),mix(rgb(0x5c7770),rgb(0xeecd94),r.r()),{},5);
   }
 }
 void bubbles(){RNG r{565};
   for(int k=0;k<24;k++){
    float start=r.span(.15f,.62f),dt=t-start;
    float s=k%2?1.f:-1.f,sz=r.span(.009f,.043f);
    V p=Pose(start).at(V(s*.177f,.48f,.625f))+V(s*dt+.093f*sin(dt*39+s)*ss(0,.1f,dt),dt*(4.2f+2.4f*r.r()),dt*.67f);
    if(dt<=0||dt>.42f)continue;
    ell(SPARK,p,V(sz,sz*.89f,sz),rgb(0x436672),{},13);
   }
 }
 V shader(Hit h,int x,int y,float z,V bg){
  auto[p,n,v,c,q,m]=h;
  float sh=shade(p,n);
  float contact=ao(x,y,n,1.f/samples[x+rw*y].w);
  float fac=ss(.06f,.95f,clip(n.y));
  float shine=0,spec=0;
  if(m==FACE||m==LIP||m==RIDGE){
    float a=noise3(q*21),b=noise3(q*74),wr=sin(61*q.y+2*a+5*q.z+q.x*14);
    c*=1+.137f*a+.076f*b+.053f*wr-.16f*ss(.35f,.81f,a);
    n=unit(n+V(a*.117f,b*.126f-.082f*wr,0));
    spec=.24f;
  }
  if(m==SAND){
    V groove=furrows.sample(310+p.x*143,p.z*143+119);
    float dust=noise(p.x*184,p.z*184),f=fbm(p.x*7,p.z*6,3);
    c=mix(rgb(0x102932),rgb(0x587574),clip(.47f+.27f*f+.18f*dust));
    c*=1+.306f*dust+.23f*noise(p.x*89,p.z*93)-.74f*groove.x+.41f*groove.y;
    c*=.52f+.48f*ss(.34f,.89f,hypotf(p.x-.16f,p.z-.89f));
    n=unit(n+V(.182f*dust,0,.153f*f));
  }
  if(m==TUSK){
    float striae=cos(atan2f(q.x,q.y)*67+4*noise(q.z*3,q.x*5));
    c*=1+.042f*striae+.062f*noise(q.z*29,q.x*5);
    spec=.26f;
  }
  if(m==EYE){
    float r=sqrt(sq(q.x)+sq(q.y));
    V d=reflect(-v,n);
    float fibre=.84f+.31f*noise3(q*23)+.18f*cos(atan2f(q.y,q.x)*48+17*r);
    c=mix(rgb(0x060810),rgb(0xb77832)*fibre,ss(.542f,.611f,r)*ss(.86f,.72f,r));
    return c+V(.48f,.87f,.95f)*(.23f*clip(d.y)+1.7f*p32(clip(dot(d,unit(V(-.38f,.53f,.81f))))));
  }
  if(m==SHELL){
    float r=sin(176*q.y+1.5f*sin(11*q.x)+.54f*noise(q.x*49,q.y*72));
    c*=1+.08f*r+.105f*noise(q.x*221,q.y*168);
    spec=.249f;
  }
  if(m==FIBRE){
    c*=.78f+.31f*clip(n.y);
    spec=.23f;
  }
  if(m==SPARK)return bg*(.82f+.46f*clip(n.y))+V(.6f,.92f,1)*(.85f*p4(1-clip(dot(n,v)))+1.21f*p32(clip(dot(n,lamp)))+.39f*p4(clip(-n.y)));
  float lit=clip((dot(n,lamp)+.18f)*.855f);
  float dx=p.x+.59f*p.y,dz=p.z-.39f*p.y;
  float u=noise(dx*2.2f+t*.89f,dz*2.7f-t*1.48f);
  Cell light=cell(dx*2.08f+.42f*u+t*.42f,dz*2.03f+.327f*noise(dx*3.9f,dz*3.4f+t*2)+t*.16f);
  float caustic=.64f+.23f*u+.76f*ss(.19f,.016f,light.edge);
  V env=V(.23f,.35f,.465f)+V(.21f,.17f,.09f)*clip(n.z);
  V col=c*(env+V(1.18f,1.25f,1.17f)*lit*sh*caustic);
  col+=V(.14f,.66f,.72f)*p4(clip(dot(n,unit(V(.66f,.48f,-.847f)))));
  col+=V(.91f,.99f,1)*p32(clip(dot(n,unit(v+lamp))))*spec*sh;
  if(m==FIBRE)col+=c*.173f;
  if(m==SHELL)col+=c*.198f;
  col*=contact;
  return mix(col,sea,ss(.38f,4.84f,z-focus)*.84f);
 }
 void draw(int fi)override{
   t=fi/143.f;Pose a(t);
   view(V(-.84f+1.53f*t,1.963f+.13f*cos(t*5),7.53f),V(-.016f,1.092f-.29f*a.press-.089f*a.slide,.33f),4.96f-.878f*a.press-.083f*a.slide,V(0,.56f,.63f+.36f*a.slide),26,-.039f+.07f*t);
   sun(V(-.576f,1,.558f),V(0,.61f,.03f),5.84f);
   clear();grooves(a);floor(a);clamshell(a);beast(a);sediment(a);
   raster<true>();raster<false>();
   Frame im(w,h);
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    V d=ray(i,j);
    im(i,j)=mix(rgb(0x0c414b),rgb(0x179aae),clip(.32f+.71f*d.y-.73f*d.x));
   }
   resolve(im,[&](Hit h,int x,int y,float z,V b){return shader(h,x,y,z,b);},&depth);
   focusBlur(im,depth,.53f,.76f);
   clear();bubbles();raster<false>();
   resolve(im,[&](Hit h,int x,int y,float z,V b){return z>depth[x/aa+w*(y/aa)]?b:shader(h,x,y,z,b);});
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    V d=ray(i,j);
    float ray=fbm(d.x*19+d.y*11-t*1.41f,d.y*2.6f+t*.57f,4);
    im(i,j)+=V(.11f,.47f,.56f)*ss(.21f,1.54f,ray)*(.104f+.355f*ss(.8f,5.1f,depth[i+w*j]-focus));
   }
   finish(im,.144f,.92f,.021f,.64f,1.086f);im.write();
 }
};
