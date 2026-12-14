// The Water Hole. y=0 is the undisturbed surface, eye at -depth.
struct Pool: Study {
 enum {BARK=0,LEAF,FLOOR,REED,HIDE=10,EAR,EYE,IVORY,TRUNK,HOLE};
 const float depth=.88f,F=.419f,eta=1.33333f;
 const V sun=unit(V(.41,1,-.61));
 int side,bedW,bedH;
 Frame forest,roots;
 Pool(int w,int h):Study(w,h),side(int(h*1.8f)),bedW(int(w*1.31f)),bedH(int(h*1.42f)),forest(side,side),roots(bedW,bedH){canopy();riverbed();}
 // Solve for the lateral point of entry at a plane interface.
 V above(V p)const{
  float y=max(0.f,p.y),r=sqrt(sq(p.x)+sq(p.z));
  float lo=0,hi=1.13390f;
  for(int i=0;i<13;i++){float s=(lo+hi)*.5f,a=r-s*depth;
   if(a>0&&a*a*(1.f-.777778f*s*s)>sq(y*eta*s))lo=s;else hi=s;
  }
  float k=(lo+hi)*.5f/max(1.e-6f,r)*(.427f*side);
  return {(side-1)*.5f+k*p.x,(side-1)*.5f-k*p.z,1.f/(.7f+y)};
 }
 V below(V p)const{return {(bedW-1)*.5f+p.x*H*F/(depth-p.y),(bedH-1)*.5f-p.z*H*F/(depth-p.y),1/(depth-p.y)};}
 void canopy(){
  Mesh m;RNG rng{2412};
  for(int k=0;k<39;k++){
   float a=TAU*(k+1.6f*rng.s())/39;
   V d(cos(a),0,sin(a)),e(-d.z,0,d.x);float h=rng.span(4.f,13.f);
   V root=d*rng.span(2.6,8),top=d*rng.span(5,16)+Y*h;
   if(dot(d,unit(sun*V(1,0,1)))>.77f)top+=d*9;
   V trunk=linear(0x47331e)*rng.span(.3,1.4);
   auto branch=[&](float u){return mix(root,top,u)+e*(.64f*sin(8*u+a*8)*u+2.1f*u*cos(k*32))+d*(.8f*u*sin(k+4*u));};
   m.tube(BARK,13,8,branch,trunk,rng.span(.115f,.27f),.021f);
   for(int j=0;j<16;j++){
    V foot=branch(rng.span(.14f,1)),tip=foot+e*rng.span(-2.7,2.7)+Y*rng.span(.8,2.2)+d*rng.span(-1.1,1.8);
    m.tube(BARK,6,5,[&](float u){return quad(foot,tip-Y,tip,u);},trunk,.088f,.014f);
    for(int r=0;r<6;r++){
     V leaf=tip+rng.v()*V(1.15,.45,.95);
     m.strut(BARK,tip,leaf,.026f,.01f,trunk,4);
     for(int g=0;g<6;g++){
      V p=leaf+rng.v()*.43f;
      V tint=mix(V(.005,.031,.013),V(.29,.386,.025),sq(rng.r()));
      m.oval(LEAF,p,V(.154,.07,.23)*rng.span(.46,1.83),tint,ry(9*rng.r())*rz(rng.s()),6);
     }
    }
   }
  }
  Buffer z(side,side);z.paint(m,[&](V p){return above(p);});
  for(int y=0;y<side;y++)for(int x=0;x<side;x++){
   V p=V(x-(side-1)*.5f,0,(side-1)*.5f-y)/(.427f*side);
   V q=unit(Y+p)*eta;q.y=sqrt(up(1-sq(q.x)-sq(q.z)));
   float k=up(dot(q,sun));
   V tint=mix(V(2.4,1.9,.74),V(.206,.88,1.59),ss(.15,.86,q.y));
   float cloud=ss(.31,1.18,fbm(q.x*6,q.z*9));
   tint+=V(.85,.6,.29)*cloud;
   Sample s=z.at(x,y);
   if(s.k>=0){auto v=Buffer::get(m,s);
    float d=.4f+.42f*abs(dot(v.n,sun));
    tint=v.c*d+V(.106,.082,.012)*p8(k);
   } else if(norm2(p)>1.15f) tint*=.025f;
   else tint+=V(1,.65,.27)*(.026f/(1.002f-k)+38*ss(.9982,.9987,k));
   float canopy=ss(.994,1.217,norm2(p)+.091f*fbm(q.x*5,q.z*5));
   forest(x,y)=mix(tint,V(.029,.056,.024)*(.79f+.42f*noise(q.x*19,q.z*19)),canopy*.968f);
  }
 }
 void riverbed(){
  Mesh m;RNG rng{581};
  for(int j=0;j<20;j++){
   float a=TAU*(j+rng.s()*.33f)/20;
   V d(cos(a),0,sin(a)),e(-d.z,0,d.x);
   V foot=d*rng.span(2.25,4.1)-Y*rng.span(.38,1.42);
   V end=d*5.7f-Y*rng.span(.05,.84f);
   for(int i=0;i<6;i++){
    float k=rng.r();
    V b=foot+e*rng.span(-1.7,1.7)-Y*.25f;
    V c=mix(foot,end,.22f)+e*rng.span(-1.6,1.6)+Y*.18f;
    float th=rng.span(.045,.29);
    auto axis=[&](float u){return bez(end,c,b,foot-d*1.8f-Y*.76f,u)+e*(.11f*sin(19*u+33*k)*u);};
    m.tube(BARK,24,9,axis,V(.138,.069,.022)*(.4f+k),th,.014f);
    for(int l=0;l<4;l++){
     V base=axis(rng.span(.28,.82));float side=rng.s();
     m.tube(BARK,10,5,[&](float u){return base-d*u*.52f+e*(side*u+.056f*sin(11*u))+Y*(u*(-.5f+.18f*sin(8*u)));},V(.08,.037,.012),.035,.002);
    }
   }
  }
  for(int j=0;j<590;j++){
   V center(rng.s()*6,-1.45f,rng.s()*4);
   m.oval(FLOOR,center,V(.26,.22,.34)*rng.span(.13,1.4),mix(V(.05,.038,.022),V(.21,.16,.072),rng.r()),ry(rng.s()*4),10);
  }
  for(int k=0;k<117;k++){
   V o((k%2?1:-1)*rng.span(2.3,4.8),-1.51,rng.s()*3);
   float h=rng.span(.43,1.45);
   for(int l=0;l<8;l++){
    float ph=rng.r()*TAU;V d(cos(ph),0,sin(ph));
    float r=rng.span(.07,.73),z=rng.span(.4,1.5)*h;
    V tint=mix(V(.014,.049,.019),V(.26,.36,.063),sq(rng.r()));
    m.grid(REED,3,14,[&](float x,float u){
     V p=o+Y*(z*u-.56f*r*sq(u))+d*(u*r+.04f*sin(9*u+ph)*u);
     return Vertex{p+cross(d,Y)*(.18f*(x-.5f)*sin(PI*u))+.021f*d*(1-abs(2*x-1)),tint*(u*.8f+.2f)};
    });
   }
  }
  Buffer z(bedW,bedH);z.paint(m,[&](V p){return below(p);});
  V fog(.009,.069,.054);
  for(int j=0;j<bedH;j++)for(int i=0;i<bedW;i++){
   auto s=z.at(i,j);V p=V((i-bedW*.5f)/(H*F),-1,(bedH*.5f-j)/(H*F))*2.4f;
   V c(.054,.043,.018);V n=Y;
   if(s.k>=0){auto b=Buffer::get(m,s);c=b.c;n=b.n;p=b.p;}
   float d=fbm(p.x*4+p.y,p.z*4),band=abs(noise(8*p.x+1.2f*d,8*p.z-2*p.y));
   float light=ss(-.55f,.59f,fbm(p.x*1.4f,p.z*1.6f,4)+.35f*d);
   c*=V(.26,.64,.52)*(.13f+.17f*abs(n.y))+V(2.5,1.69,.54)*(.23f+.51f*abs(dot(n,sun)))*light*(1.2f*ss(.13f,.01f,band)+.57f+.42f*d);
   roots(i,j)=c+fog*.31f;
  }
  roots.blur(1);
 }
 struct Action{
  float t,reach,plunge,swirl;V toe,hit;
  Action(float t):t(t){
   reach=ss(.05,.53,t);plunge=ss(.47,.677,t);swirl=ss(.626,.93,t);
   hit={.239,0,-.338};
   toe=hit+V(.32f*(1-reach)-.52f*swirl,.58f*(1-reach)+.137f-.505f*plunge+.174f*ss(.80,1,t),-.05f*(reach-1)+.12f*sin(swirl*PI));
  }
 };
 void elephant(Mesh& m,Action s){
  float t=s.t,r=s.reach;
  V hide(.345,.332,.321),chin(.201,.17,.166);
  Axes R=ry(.095f*sin(t*6)-.06f)*rz(.068f*cos(t*5)-.024f)*rx(-.065f+.08f*r);
  V base(-.12f+.08f*sin(5*t),1.81f-.542f*r+.27f*ss(.70,1,t),.71f+.08f*cos(7*t));
  auto loc=[&](V p){return base+R*p;};
  auto ell=[&](int mat,V p,V radius,V c,Axes axes=Axes{},int n=28){m.oval(mat,loc(p),radius,c,R*axes,n);};
  m.globe(HIDE,60,34,[&](V q,float u,float v){
   V p=V(-.16f,.61,1.92)+ry(-.11)*(q*V(1.27,1.17,1.56));
   p.x*=.97f+.075f*noise(3*q.y,5*q.z);
   p.y+=.038f*fbm(q.x*4,q.z*5);
   return Vertex{loc(p),chin*.63f,p};
  });
  for(float h:{-1.f,1.f}){
   m.loft(HIDE,28,20,[&](float u){return Mesh::Node{loc({.55f*h-.14f*u,.66f-1.81f*u,1.59f-.14f*sin(PI*u)+(.34f+.13f*h)*u}),V(.213f+.161f*sq(1-u)+.021f*sq(sin(PI*u))),chin*.77f};});
  }
  m.grid(HIDE,100,25,[&](float u,float v){
   float x=(u-.5f)*8,z=2.09f+.24f*fbm(x*2,v*2)+1.8f*v;
   return Vertex{V(x,.012f+v*.51f+.08f*noise(13*x,5*v),z),V(.082,.063,.027),V(x,v,z)};
  });
  // Folded fan ears. The rim travels several frames behind the cheek.
  for(float h:{-1.f,1.f}){
   float flap=.32f*sin(t*11+h*.76f)+.25f*ss(.13,.31,t)-.29f*ss(.4,.65,t);
   auto ear=[&](float u,float v){
    float a=TAU*u,ox=cos(a),oz=sin(a);
    float x=1.015f+.907f*ox*(1+.31f*oz),z=.129f+.859f*oz-.08f*ox;
    float ripple=.02f*(sin(12*a)+.36f*sin(24*a+.9f))+.014f*noise(39*a,45*h);
    x+=ripple*ox;z+=ripple*oz;
    x=mix(.39f,x,v);z=mix(.17f,z,v);
    float f=ss(.44f,1.8f,x);
    float y=.014f-.185f*oz*v+.065f*cos(9*a+v*3)*v*v+.15f*p4(v)+(flap-.13f)*f+.22f*sq(z);
    return loc({h*x,y,z});
   };
   m.grid(EAR,112,26,[&](float u,float v){return Vertex{ear(u,v),mix(chin,V(.57,.25,.095),p8(v)*.65f),{cos(TAU*u)*v,sin(TAU*u)*v,v}};},true);
   m.tube(HIDE,132,7,[&](float k){return ear(k,1);},hide*.81f,.024f,.022f);
  }
  m.globe(HIDE,88,52,[&](V q,float u,float v){
   V p=q*V(.654,.53,.792);p.x*=1+.079f*q.z+.081f*bell(q.z-.09f,.28f);
   p.z+=.05f*sq(q.x)-.08f*bell(q.x,.19f)*up(q.z);
   p.y+=.1f*bell(abs(q.x)-.71f,.19f)*bell(q.z+.036f,.23f);
   p+=q*(.018f*fbm3(q*4,3));
   return Vertex{loc(p),hide,p};
  });
  for(float h:{-1.f,1.f}){
   ell(HIDE,{.379f*h,-.256f,-.26f},{.174,.215,.29},hide,ry(h*.18f));
   V eye(.451f*h,-.391f,.024f);
   Axes lid=rz(.55f*h)*ry(-h*.14f);
   ell(HIDE,eye,{.154,.067,.107},chin,lid);
   ell(EYE,eye+lid*V(0,-.057f,0),{.076,.036,.04},V(.019,.009,.004),lid);
   ell(EYE,eye+lid*V(-h*.013f,-.073f,0),{.034,.029,.036},V(.006,.004,.002),lid);
   float blink=1-window(.279,.297,.308,.346,t);
   for(float sign:{1.f,-1.f}){
    m.loft(HIDE,21,9,[&](float u){float a=2*u-1,b=1-a*a;
     return Mesh::Node{loc(eye+lid*V(.124f*a,-.048f-.042f*b,.047f*sign*b*blink-.008f*a*h)),V(.014f+.014f*b),hide};
    },X);
   }
   ell(EYE,eye+lid*V(.018f,-.100f,-.01f),{.009,.005,.007},V(2.8,2.5,1.98),lid,9);
   m.loft(HIDE,20,14,[&](float u){return Mesh::Node{loc(eye+lid*V((u-.5f)*.342f,-.024f,.11f*sin(u*PI)+.059f)),V(.027f+.038f*sin(PI*u)),hide};});
   // Individual sweep, root sleeve and worn tip.
   auto tooth=[&](float u){return loc(bez(V(.352f*h,-.33f,-.24f),V(.457f*h,-.71f,-.58f),V(.638f*h,-1.01f,-.783f),V(.83f*h,-.979f,-.57f+.043f*h),u));};
   m.loft(IVORY,38,22,[&](float u){return Mesh::Node{tooth(u),V(.095f*(1-.54f*u)*sqrt(up(1-u))+.001f),mix(V(.38,.249,.108),V(1.15,.93,.525),ss(.12,.65,u))};});
   m.tube(HIDE,9,17,[&](float u){return tooth(u*.215f);},hide,.137f,.105f);
  }
  // A tapered muscular trunk, with compressed ventral pleats and two nares.
  V a=loc({0,-.388f,.203f}),b=loc({0,-.632f,-.391f}),d=s.toe;
  V c=d+V(-.47f+.78f*s.swirl,.36f,-.21f*(1-r)+.13f*s.swirl);
  auto trunk=[&](float u){return bez(a,b,c,d,u);};
  V last=unit(d-c);Axes tube=look(last,Z);
  m.loft(TRUNK,180,48,[&](float u){
   float wrinkles=sin(TAU*(u*45-4.3f*u*u+.107f*sin(91*u))),swell=.014f*wrinkles-.009f*sq(wrinkles);
   float rad=(.122f+.165f*p4(1-u)+.042f*(1-u)+.016f*bell(u-.22f,.16f))*(1+swell-.213f*ss(.966f,1,u));
   return Mesh::Node{trunk(u),V(rad*(1+.184f*ss(.9,1,u)),rad,rad),mix(hide,V(.38,.212,.111),ss(.85,1,u))*(1+.068f*wrinkles)};
  },Z);
  m.oval(TRUNK,d,V(.12,.101,.035),V(.281,.139,.068),tube,32);
  for(float h:{-1.f,1.f}){
   V g=d+tube*V(.052f*h,0,.025f);
   m.oval(HOLE,g,V(.035,.058,.012),V(.006,.003,.001),tube*rz(-.12f*h),26);
   m.tube(TRUNK,32,7,[&](float u){return g+tube*V(.043f*cos(TAU*u),.065f*sin(TAU*u),.002);},V(.232,.144,.087),.009f);
  }
 }
 V surfaceColour(Vertex b,int mat,V eye,const Shadow& sh,float t){
  V n=dot(b.n,eye)>0?b.n:-b.n,p=b.p;
  float crevice=fbm3(b.uv*V(23,25,48),3);
  if(mat==TRUNK||mat==HIDE||mat==EAR){
   float r=noise(b.uv.x*58+b.uv.z*26,b.uv.y*61+crevice);
   b.c*=clip(.88f+.15f*crevice+.105f*r,.4f,1.4f);
   n=unit(n+V(.046f*crevice,.032f*r,.038f*(crevice-r)));
  }
  float k=up(dot(n,sun)),shade=sh.test(p+n*.006f,1.85f,1.2f);
  float rim=p4(1-up(dot(n,eye)));
  V ambient=V(.127,.27,.404)*(.51f+.41f*n.z+.25f*n.x)+V(.294,.126,.046)*up(-n.z);
  float gl=up(dot(unit(sun+eye),n));
  V col=b.c*(ambient+V(4.1,2.46,.89)*(k*.93f+.06f+rim*.54f)*shade);
  col+=V(.91,.55,.22)*p32(gl)*shade*(mat==IVORY?.48f:.084f);
  if(mat==EYE)col=b.c+V(.74,.95,.78)*(.12f*rim+.56f*p32(up(dot(unit(eye+V(.4,-.37,.9)),n))));
  if(mat==HIDE||mat==TRUNK){
   float shaft=.5f+.5f*ss(-.15,.61,noise(p.x*5,p.z*5+t));
   col+=V(.33,.183,.077)*(p4(up(dot(n,unit(V(.91,-.32,.65)))))*shaft+.28f*rim)*ss(1.65f,.97f,p.z);
   col+=V(.088,.18,.249)*p8(up(dot(n,unit(V(-.81,-.23,.54)))));
  }
  if(mat==EAR){
   float veins=atan2f(b.uv.y,b.uv.x)*16+.48f*crevice+1.7f*b.uv.z;
   col+=V(.36,.098,.014)*p4(b.uv.z)*(.5f+.46f*crevice);
   col*=1-.192f*p8(up(cos(veins)))+.06f*sin(veins);
  }
  if(mat==IVORY)col+=V(.27,.19,.087)*b.c;
  if(mat==HOLE)col=b.c;
  if(p.y<0&&mat!=HOLE){
   float l=ss(.37f,.018f,abs(noise(5*p.z+1.1f*noise(4*p.x-3*t,6*p.y),7*p.x+2.1f*t)));
   col=col*V(.82,.95,.76)+V(.017,.033,.023)+V(.68,.42,.093)*l*up(dot(n,unit(V(1,.2,-1))));
  }
  return col;
 }
 // Travelling capillary waves and the pressure crest shed from the nose.
 V normal(V p,Action a){
  float t=a.t;
  V d=Y;
  d+=V(.006f,0,.006f)*cos(7*(p.x+p.z)-7*t);
  d+=V(.004f,0,-.0024f)*cos(19*p.x-13*p.z+10*t);
  d+=V(.006f,0,-.004f)*cos(8*p.z+3*p.x+4*t);
  float k=t-.536f;
  if(k>0){
   V r=p-a.hit;float l=sqrt(norm2(r)+.0001f);
   float j=l-5.95f*k;
   float s=ss(0,.044,k)*(.51f*bell(j,.28f)*cos(19*j)+.122f*window(-1.3,-.86,-.14,.22,j)*cos(j*32+3*sin(5*l)))/(1+1.5f*l);
   d+=r*(s/l);
   V n=p-a.toe*V(1,0,1);float q=sqrt(norm2(n)+.00001f);
   d+=n*(.17f*ss(0,.06,k)*bell(q-.26f,.27f)*cos(27*q-76*k)/q);
  }
  return unit(d);
 }
 V water(V p,Action a,const Frame &sky,const Frame &air) {
  V i=unit(p+Y*depth),n=normal(p,a);
  float c=dot(i,n),k=1-eta*eta*(1-c*c);
  V r=reflect(i,n);
  float z=min(5.f,1.3f/max(.01f,-r.y));
  V q=p+r*z;
  V bed=roots.sample(bedW*.5f+q.x*H*F/(1.3f+depth),bedH*.5f-q.z*H*F/(1.3f+depth));
  bed=bed*(.58f+.46f*sq(i.y))+V(.002,.009,.011);
  V result=bed;
  if(k>0||control){
   V e=k>0?eta*i+n*(sqrt(k)-eta*c):unit(i+n*.05f);
   if(control&&k<.19f)e=unit(mix(e,i,ss(.19f,0,k)));
   V uv=above(p+e*(1.29f/max(.04f,e.y)));
   V uv2=unit(e*V(1,0,1))*min(1.137f,sqrt(max(0.f,1-e.y*e.y)/(eta*eta-1+e.y*e.y)));
   V skypos=V((side-1)*.5f)+V(uv2.x,-uv2.z,0)*(.427f*side);
   V data=air.sample(uv.x,uv.y);
   if(data.x>.001f&&data.x<1.15f&&e.y>.1f){
    V alt=above(p+e*(data.x/e.y));uv=mix(uv,alt,.96f*ss(1.15f,.82f,data.x));
   }
   V beam=sky.sample(uv.x,uv.y);
   float m=air.sample(uv.x,uv.y).y;
   if(m<.999f)beam+=forest.sample(skypos.x,skypos.y)*(1-m);
   float fresnel=.024f+.976f*p4(1-sqrt(up(k)));
   result=mix(beam,bed,control?.018f:fresnel);
  }
  return result*V(1,.935,.783)+V(.001,.005,.004)*(1+.8f*sq(1-i.y));
 }
 void draw(int frame)override{
  Action a(frame/143.f);
  Mesh m;elephant(m,a);
  Shadow sh(sun,{0,1.5,.5},5.2f,976);sh.paint(m);
  Frame sky(side,side),air(side,side);
  Buffer ab(side,side);ab.paint(m,[&](V p){return above(p);});
  for(int j=0;j<side;j++)for(int i=0;i<side;i++){
   auto s=ab.at(i,j);if(s.k<0)continue;
   auto b=Buffer::get(m,s);V eye=unit(V((side-1)*.5f-i,-.427f*side,j-(side-1)*.5f))*eta;
   eye.y=-sqrt(up(1-sq(eye.x)-sq(eye.z)));
   sky(i,j)=surfaceColour(b,m.t[s.k].mat,eye,sh,a.t);air(i,j)={max(.001f,b.p.y),1,0};
  }
  Frame film(W,H);
  const float f=F*H;
  int ssaa=2;
  Buffer under(W*ssaa,H*ssaa);
  if(a.toe.y<.18f)under.paint(m,[&](V p){float z=1.f/(depth+p.y);return V((W*ssaa-1)*.5f+p.x*f*ssaa*z,(H*ssaa-1)*.5f-p.z*f*ssaa*z,z);},TRUNK);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V p=V(i-(W-1)*.5f,0,(H-1)*.5f-j)*(depth/f);
   V c;
   float l=norm2(p);
   int samples=(l>.82f&&l<1.32f)||(a.t>.52f&&l<1.95f)||l<.18f?4:1;
   for(int k=0;k<samples;k++){
    V d=p+V((k&1)-.5f,0,(k/2)-.5f)*((samples==1?0.f:.5f)*depth/f);
    auto s=under.at(i*2+(k&1),j*2+1-k/2);
    if(s.k>=0&&s.z>=1/depth){auto b=Buffer::get(m,s);c+=surfaceColour(b,m.t[s.k].mat,unit(-Y*depth-b.p),sh,a.t);}
    else c+=water(d,a,sky,air);
   }
   film(i,j)=c/samples;
  }
  RNG g{797};
  for(int k=0;k<1300;k++){
   V p(g.s()*1.94f,-g.r()*.782f,g.s()*1.2f);
   p.x+=a.t*.11f;p.z+=a.t*.045f*sin(k*.201f);
   float r=g.span(.15,.72)*H/576.f/(depth+p.y);
   float x=.5f*W+f*p.x/(depth+p.y),y=.5f*H-f*p.z/(depth+p.y);
   spot(film,x,y,r,V(.82,.71,.32),.22f/max(1.f,r),true);
  }
  for(int i=0;i<136;i++){
   float t0=g.span(.537,.671);
   float age=(a.t-t0)*6;if(age<=0)continue;
   float ph=g.r()*TAU,speed=g.span(.12,.67),r=g.span(.002,.021);
   V p=a.hit+V(cos(ph),0,sin(ph))*(.119f+speed*(1-expf(-age*2)))+Y*(-speed*age+.36f*age*age);
   p.x+=.024f*sin(12*age+ph);if(p.y>0||p.y<-.65f)continue;
   float z=f/(depth+p.y);
   float x=.5f*W+z*p.x,y=.5f*H-z*p.z,rad=r*z;
   spot(film,x,y,rad*1.17f,V(.022,.072,.04),.88f);
   spot(film,x,y,rad*.94f,V(.66,.54,.19),.74f);
   spot(film,x+.39f*rad,y+.48f*rad,rad*.45f,V(2.1,1.76,.72),1,true);
  }
  print(film,.093,.83,1.15,.012,frame);
 }
};
