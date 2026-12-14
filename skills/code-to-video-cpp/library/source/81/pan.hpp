// Gemsbok. Distances in metres except the scaled telephoto background.
struct Pan final:Study {
 enum {COAT,MARK,MANE,HORN,EYE,HOOF,HAIR};
 const V flax{.714,.355,.112},pale{.833,.778,.673},dark{.027,.014,.015};
 const V sun=unit(V(-.86,.67,.33));
 const float stride=4.6f,D=275.f;
 float ground(float x)const{return .122f*ss(15,19.94f,x)+.007f*noise(x*1.3f,3);}
 float nearbank(float x)const{return .160f*ss(15.7,20.56,x);}
 float offset(bool front,int leg)const{return (front?0.f:.486f)+(leg>0?-.122f:0);}
 struct Gait{
  float phase,dist,ground,xcam,width,ylo;
  Gait(const Pan& p,float t){
   phase=t*4.84f+.76f;dist=phase*p.stride;
   ground=p.ground(dist);float crest=ss(.52,1,t);
   xcam=dist+.59f-1.055f*t+.05f*sin(t*5);
   width=5.79f-.11f*ss(.02,.46,t)-1.14f*crest;
   ylo=-.871f+.756f*crest;
  }
 };
 // Solve in the animal's sagittal plane, then separate the far and near legs.
 V joint(V p,V q,float a,float b,float side){
  V d=q-p;float r=length(d);d=d/max(.0001f,r);
  float k=(sq(r)+sq(a)-sq(b))/(2*r),h=sqrt(up(sq(a)-sq(k)));
  return p+d*k+V(-d.y,d.x,0)*(side*h);
 }
 void animal(Mesh& m,Gait g){
  float ph=g.phase,run=TAU*ph;
  float bow=.099f*sin(run-2.57f);
  float y0=1.012f+g.ground-.034f*cos(2*run-1.81f)+.022f*sin(run-1.74f);
  V body(0,y0,0);Axes bend=rz(bow);
  auto local=[&](V p){return body+bend*p;};
  // Horizontal cross-sections pass through shoulder, ribs, loin and rump.
  vector<V> core={{-.696,.047,.015},{-.636,.035,.207},{-.481,.022,.287},{-.281,-.006,.25},{.004,-.044,.278},{.278,-.03,.334},{.46,.013,.312},{.555,.062,.235},{.623,.089,.04}};
  m.grid(COAT,64,66,[&](float u,float v){
   V b=path(core,v);float a=TAU*u;
   float x=b.x,y=b.y+b.z*sin(a),z=cos(a)*b.z*(.72f+.066f*sin(a)+.07f*bell(x+.21f,.23f));
   V p(x,y,z);
   float stripe=y+.117f+.058f*cos(4*x-.77f)-.032f*ss(-.34,-.6,x)+.018f*noise(26*x,y*14);
   float shoulder=ss(.064,.031,abs(x-.433f-.22f*y))*ss(.19,-.03,y);
   V color=mix(pale,flax,ss(-.03,.023,stripe));
   color=mix(color,dark,max(shoulder,ss(.049,.014,abs(stripe))));
   color=mix(color,dark,ss(.035,.006,abs(z))*ss(.089,.24,y));
   return Vertex{local(p),color,p};
  },true);
  // Smooth transitions in thickness keep tendon, muscle and bone distinct.
  for(int side:{1,-1})for(bool front:{false,true}){
   float k=frac(ph-offset(front,side)),lift=ss(.205,.45,k)*ss(1,.73,k);
   float toeX=.469f-k*stride,toeY=0,roll=0;
   if(k>.204f){
    float s=(k-.204f)/.796f;
    const vector<V> fore={{-.469,0,0},{-.678,.103,-1.19},{-.61,.202,-1.74},{-.374,.239,-1.81},{-.03,.231,-1.58},{.281,.297,-.92},{.541,.291,-.283},{.685,.156,.17},{.469,0,0}};
    const vector<V> rear={{-.469,0,0},{-.787,.161,-1.32},{-.819,.241,-1.30},{-.676,.312,-1.22},{-.31,.255,-.95},{.011,.224,-.47},{.471,.205,-.08},{.711,.136,.135},{.469,0,0}};
    auto p=path(front?fore:rear,s);toeX=p.x;toeY=p.y;roll=p.z;
   }
   V h=local(V(front?.391f:-.452f,front?.021f:.037f,side*.131f));
   V foot(toeX+(front?.405f:-.449f),.048f+toeY,.148f*side);
   foot.y+=ground(g.dist+foot.x);
   Axes shoe=rz(roll);
   V ankle=foot+shoe*V(-.057,.082,0);
   V a,b;
   if(front){
    // Elbow leads a folded carpus in recovery.
    float el=-.127f+.18f*toeX+.043f*lift;
    a=h+V(el,-sqrt(up(sq(.321f)-sq(el))),0);
    b=joint(a,ankle,.337f,.379f,1);
   }else{
    float cannon=.004f+.538f*toeX+.088f*lift;
    cannon=clip(cannon,-.34,.335);
    b=ankle-V(cannon,-sqrt(up(sq(.371f)-sq(cannon))),0);
    a=joint(h,b,.386f,.391f,1);
   }
   auto piece=[&](V from,V to,float start,float mid,float end,float lit,int part){
    V line=unit(to-from);
    m.loft(MARK,20,16,[&](float u){
     V p=mix(from-line*start*.62f,to+line*end*.67f,u);
     p+=V(-line.y,line.x,0)*(.013f*sin(PI*u)*(part==1?1:-.55f));
     float w=quad(start,mid*2-.5f*(start+end),end,u);
     w*=.185f+.815f*sqrt(ss(0,.17,u)*ss(1,.84,u));
     V col=mix(dark,pale,ss(.021,.063,lit-u)*.62f);
     if(part==0)col=mix(flax*.911f,col,ss(.48f,.78f,u));
     if(part==2)col=mix(dark,pale,ss(.13f,.225f,u)*ss(.86f,.59f,u));
     return Mesh::Node{p,V(w,w*(part==0?.7f:.923f),w),col};
    },Z);
   };
   // The shoulder slides above the rib cage as the elbow leads.
   m.grid(MARK,32,37,[&](float u,float t){
    float theta=TAU*u;
    V scap=h+V(front?.049f:-.013f,front?.217f:.219f,-.053f*side);
    V center=bez(scap,h+V(front?.04f:-.028f,-.076f,.019f*side),mix(h,a,.76f)+V(front?-.052f:.02f,.041f,.033f*side),a+V(.0,-.059,.0),t);
    float shape=powf(up(sin(PI*t)),.56f);
    float w=shape*(front?.146f:.184f)*(1.14f-.382f*t+.085f*cos(t*5));
    V p=center+V(cos(theta)*w,0,sin(theta)*w*(front?.756f:.677f));
    float stripe=abs(p.x-h.x-.008f-.23f*(p.y-h.y))-.009f*noise(28*p.x,p.y*21);
    float black=max(front?ss(.107,.034,stripe)*ss(.151,-.127,p.y-h.y):0,ss(.715,.866,t));
    V tint=mix(flax,dark,black);
    tint=mix(tint,pale,.54f*ss(-.105f,-.154f,p.x-center.x)*ss(.29,.69,t));
    return Vertex{p,tint,p-h};
   },true);
   piece(a,b,.074f,front?.047:.052,.034f,.693,1);
   piece(b,ankle,.034,.024,.026,.18,2);
   m.oval(MARK,a,{.064,.073,.051},dark,{},18);
   m.oval(MARK,b,{.034,.044,.037},dark,{},14);
   m.oval(MARK,ankle,{.036,.04,.033},dark,shoe,14);
   m.tube(MARK,3,11,[&](float u){return mix(ankle,foot,u);},dark,.029,.033);
   for(float h:{-.017f,.017f}){
    m.grid(HOOF,14,5,[&](float u,float v){
     float r=.94f-.32f*v,a=TAU*u;
     V p(.061f*r*cos(a)+.01f-.018f*v,.075f*v-.048f,.018f*r*sin(a)+h);
     return Vertex{foot+shoe*p,V(.034,.023,.018),p};
    },true);
   }
  }
  V nick=local({.373,.094,0}),poll=V(.864f+.021f*cos(run),1.319f+g.ground-.059f*sin(run+1.14f),0);
  auto neck=[&](float u){return quad(nick,mix(nick,poll,.57f)+V(.024f,.046f,0),poll,u);};
  m.loft(COAT,34,32,[&](float u){
   V p=neck(u);float w=.254f-.151f*u;
   return Mesh::Node{p,{w,.704f*w,w},flax*(1-.18f*u)};
  },Z);
  V topN=unit(cross(Z,poll-nick));RNG rng{1005};
  m.loft(MANE,24,12,[&](float u){float s=.892f*u;
   V c=neck(s)+topN*(.235f-.141f*s);
   return Mesh::Node{c,{.02f+.04f*sin(PI*u),.038f,.04f},dark};
  },Z);
  for(int i=0;i<307;i++){
   float u=rng.r()*.92f;
   V p=neck(u)+topN*(.222f-.14f*u)+Z*(.031f*rng.s());
   V end=p+topN*rng.span(.065,.084)-X*rng.span(.018,.076);
   m.strut(MANE,p,end,.006f,.0007f,dark*rng.span(.68,2.1),4);
  }
  // Sculpted masked face with jaw hinge below the temple.
  Axes R=rz(-.46f+.061f*sin(run+.25f))*ry(.212f+.075f*sin(ph*2));
  auto head=[&](V p){return poll+R*p;};
  m.grid(COAT,54,49,[&](float u,float v){
   float a=u*TAU;
   float x=-.087f+.406f*v;
   float radius=(.087f+.054f*bell(v-.29f,.264f)-.021f*v)*sqrt(ss(0,.16,v)*ss(1,.91,v)+.0001f);
   V p(x,(-.038f-.024f*v)+radius*sin(a),radius*cos(a)*.664f);
   float stripe=p.y-.013f+.31f*x;
   float black=max(ss(.119f,.053f,x)*ss(-.118f,-.027f,p.y),ss(.027,.012,abs(stripe))*ss(.246,.17,x));
   black=max(black,ss(.031,.018,abs(x-.219f-.25f*p.y)));
   V col=mix(pale,dark,black);
   return Vertex{head(p),col,p};
  },true);
  m.oval(MARK,head({.164,-.135,0}),{.133,.037,.055},pale,R,25);
  m.oval(MARK,head({.297,-.073,0}),{.043,.055,.06},dark,R,24);
  for(int h:{-1,1}){
   V eye(.058f,-.021f,.093f*h);
   m.oval(MARK,head(eye-V(0,.004f,.01f*h)),{.043,.036,.02},V(.218,.09,.025),R,20);
   m.oval(EYE,head(eye),{.029,.026,.017},V(.006,.003,.002),R,19);
   m.oval(EYE,head(eye+V(.006f,.008f,.014f*h)),.0052f,V(3.8,2.8,2.1),R,9);
   m.oval(EYE,head({.308f,-.061f,.053f*h}),{.017,.011,.006},V(.002),R*rz(.5f),13);
   m.tube(MARK,14,6,[&](float u){return head(quad(V(.292,-.119,.029*h),V(.26,-.138,.051f*h),V(.231,-.132,.044*h),u));},V(.011),.005,.002f);
   auto ear=[&](float u){return head(quad(V(-.011,.004,.052*h),V(-.148,-.012,.138*h),V(-.209,-.133+.036f*sin(run+h),.239*h),u));};
   m.loft(MARK,21,10,[&](float u){float w=.003f+.039f*sin(u*PI);return Mesh::Node{ear(u),{w,.34f*w,w},mix(pale*.43f,dark,ss(.58,.84,u))};},Z);
   V foot=head({.015,.058,.051f*h});
   auto horn=[&](float u){return foot+R*bez(V(0),V(-.292,.123+.001*h,.064*h),V(-.677,.126+.046*h,.133*h),V(-1.113,.104+.073*h,.224*h),u);};
   m.loft(HORN,168,14,[&](float u){
    float ridges=.5f+.5f*cos(247*u);float w=(.0012f+.031f*powf(up(1-u),.7f))*(1+.108f*ss(.57,0,u)*ridges);
    return Mesh::Node{horn(u),V(w),V(.042,.023,.016)*(1+.37f*ridges)};
   },Z);
  }
  V rump=local({-.64,.137,0});
  auto tail=[&](float u){return rump+V(-.93f*u,-.23f*sq(u)-.077f*u+.128f*sin(run-5.04f*u+.7f)*u,.064f*u*sin(run-4*u));};
  m.tube(MARK,35,11,tail,dark,.039,.009);
  for(int i=0;i<70;i++){
   float xr=rng.span(.82,1.023);V off=rng.v()*V(.054,.042,.019);
   m.tube(HAIR,11,4,[&](float u){float s=mix(.45f,xr,u);return tail(s)+off*sin(2.33f*u)+Y*(.019f*sin(u*7+i)*u);},dark*rng.span(.69,1.54),.006,.0003f);
  }
 }
 // Angular lookup for the ray height and direction at each coat depth.
 // Curvature is proportional to the fall-off of dn/dh in the heated layer.
 struct Ray{
  float h,a,cut,zmin;
 };
 Ray trace(float apparent,float hot,float bank){
  float eye=.36f,h=eye,a=(apparent-eye)/D;
  float zmin=h,cut=1e4f;
  constexpr int steps=275;
  float dn=(control?0.f:hot)*8.85e-6f;
  for(int i=0;i<steps;i++){
   float slope=dn/.024f*expf(-h/.024f);
   h+=a+.5f*slope;a+=slope;
   zmin=min(zmin,h);
   float y=bank*ss(.38f,.688f,(i+1)/D)*ss(.994f,.69f,(i+1)/D);
   if(h<y){cut=i+1;break;}
  }
  return {h,a,cut,zmin};
 }
 // Weathered basalt ridges shadow one another in the compressed distance.
 Frame plateau;
 Pan(int w,int h):Study(w,h),plateau(w*3,h+h/2){
  int nx=plateau.w,ny=plateau.h;
  auto height=[&](float x,float z){
   float d=fbm(x*1.4f,z*.95f,4),k=fbm(x*3.92f,z*6.8f,6);
   float line=1.084f+.444f*sin(x*1.66f+.18f)+.25f*sin(x*3.2f+.17f);
   float ridge=abs(z-1.49f-.366f*d-.28f*sin(3.5f*x));
   float top=1.19f+.41f*tanhf(3.8f*(line-.97f-.733f*ridge))-.17f*ridge+.099f*d+.03f*k;
   float wash=.63f-.61f*abs(z-.48f)+.22f*fbm(z*3,x*1.86f);
   return smoother(top,wash,.21f)+.041f*fbm(x*6,z*14,4);
  };
  for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
   float a=(ny-y)*3.84f/ny,b=13.f*x/nx;
   float veil=ss(-.13,.93,fbm(.61f*b,a*4.3f,4)+.31f*noise(b,31*a));
   V sky=mix(V(1.37,.839,.46),V(.036,.224,.59),ss(.93f,2.42f,a));
   plateau(x,y)=mix(sky,V(2.05,1.62,1.08),veil*.4f);
  }
  vector<float> last(nx,-100);
  for(int i=630;i>=0;i--){
   float z=i*.005f;
   vector<float> row(nx);for(int x=0;x<nx;x++)row[x]=height(13.f*x/nx,z);
   for(int j=0;j<nx;j++){
    float x=13.f*j/nx,v=row[j];
    V n=unit(V(-(row[min(nx-1,j+1)]-row[max(0,j-1)])*(nx/26.f),1,-(last[j]-v)*200));
    float key=up(dot(n,unit(V(-1,.34,-.45))));
    float g=ss(.004f,1.3f,z);
    float layer=fbm(x*17,v*34,4);
    V tint=V(.184,.086,.078)+V(1.08,.331,.093)*key*(1+.13f*layer);
    tint=mix(tint,V(.735,.443,.311),.22f+.351f*g+.12f*ss(1.6f,.31,v));
    if(i!=630){
     int j0=int(ny-v*ny/3.84f),j1=int(ny-last[j]*ny/3.84f);
     for(int y=max(0,min(j0,j1));y<=min(ny-1,max(j0,j1));y++)plateau(j,y)=tint;
    }
    last[j]=v;
   }
  }
  plateau.blur(max(1,w/400),3);
 }
 V shade(Vertex p,int m,Shadow &sh){
  V n=p.n;if(n.z>0)n=-n;
  float edge=p4(1+n.z),light=sh.test(p.p+n*.004f,2,1.7f);
  float hair=noise(p.uv.x*68+p.uv.y*15,p.uv.y*203+p.uv.z*84);
  float key=up(dot(n,sun));
  V bounce=V(.28,.345,.478)*(.66f+.51f*n.y)+V(.64,.39,.218)*up(-n.y);
  V col=p.c*(bounce+V(2.53,1.76,.84)*light*(key+.07f+.135f*edge))*(1+.095f*hair);
  col+=V(.72,.515,.29)*light*edge*(.22f+.64f*key);
  if(m==HORN)col*=.53f;
  if(m==EYE)col=p.c;
  return col+V(.008,.004,.002);
 }
 void dust(Frame &im,Gait g,float scale) {
  RNG rng{777};float baseX=g.xcam-g.dist;
  for(int pass=0;pass<2;pass++)for(int k=0;k<6;k++)for(int h:{1,-1})for(bool front:{false,true}){
   float phi=k+offset(front,h)+.185f,age=g.phase-phi;
   if(age<0||age>1.36f)continue;
   float o=(phi-.185f)*stride+.469f+(front?.405f:-.449f),y0=ground(o)-.006f;
   rng.state=(100*k+int(front)*7+h*2+3)*96583911u+pass*291u;
   float op=ss(3.03,3.86,g.phase)*ss(.0,.056,age)*ss(1.34f,.11f,age);
   for(int i=0;i<260;i++){
    float ax=age*rng.span(.35,1.12);
    float x=o-g.xcam-ax*rng.span(.14f,1.26f)+rng.s()*.082f,dy=rng.span(.13,1.73)*ax;
    float y=y0+dy;
    x+=rng.s()*.477f*age;
    float f=rng.r();float r=pass?rng.span(.002,.009):(.023f+age*.236f)*rng.span(.4,1.9);
    if(pass){y+=age*rng.span(.0,.62)-1.85f*sq(age);if(y<y0)continue;}
    V tint=V(.976,.422,.124)*(.68f+.62f*f);
    spot(im,im.w*.5f+x*scale,im.h-(y-g.ylo)*scale,r*scale,tint,(pass?.774f:.052f)*op);
   }
  }
 }
 void draw(int frame)override{
  float t=frame/143.f;
  Gait g(*this,t);
  int w=W*2,h=H*2;
  float scale=w/g.width;
  Mesh m;animal(m,g);
  Shadow sh(sun,{0,1,0},3.82,964);sh.paint(m);
  // Three shutter instants resolve motion in the fast-moving hooves.
  vector<Frame> coat;
  for(int sample=0;sample<3;sample++){
   Gait shutter(*this,t+(sample-1)*.083f/143.f);
   Mesh action;
   if(sample!=1)animal(action,shutter);
   const Mesh& rig=sample==1?m:action;
   float cx=shutter.xcam-shutter.dist;
   Lens camera({cx,.36,-D},{cx,.36,0},w,h,D*scale);
   camera.cy=h-(.36f-g.ylo)*scale;
   Buffer z(w,h);z.paint(rig,camera);
   coat.emplace_back(w,h);
   for(int j=0;j<w*h;j++){
    auto s=z.q[j];if(s.k<0)continue;
    auto b=Buffer::get(rig,s);V col=shade(b,rig.t[s.k].mat,sh);
    // At this range parallax within the body is subpixel except the
    // distal horn and toe, for which camera.proj already accounts.
    coat.back().px[j]=col;
   }
  }
  int nt=h*5;
  vector<Ray> lut(nt);
  float hot=1-.991f*ss(15.42f,19.97f,g.dist),bank=nearbank(g.dist);
  for(int k=0;k<nt;k++)lut[k]=trace(g.ylo+g.width*(k-float(nt)*.1f)/(4*w),hot,bank);
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float y=g.ylo+(H-j-.5f)*g.width/W,x=(i-W*.5f+.5f)*g.width/W+g.xcam;
   float band=ss(.47,-.19,y);
   float drift=x-.89f*g.xcam;
   float shift=control?0:(.03f+hot)*(.0014f+.018f*band)*(noise(7*drift-2*t,35*y+t)+.51f*noise(13*drift,99*y-3*t));
   V color;
   for(int a=0;a<4;a++){
    float h0=y+shift+(a&1?.5f:-.5f)/scale;
    Ray r=lut[std::clamp(int((h0-g.ylo)*4*scale+.1f*nt+.5f),0,nt-1)];
    float z0=r.h+r.a*.0f,heat=ss(.14f,-.48f,h0)*hot;
    int u=i*2+(a>>1)+int(shift*scale*.71f),v=int(h-(z0-g.ylo)*scale+.5f);
    V c;
    bool land=r.cut<D||z0<ground(x);
    if(land){
     float d=min(D,r.cut)/D;float q=(x-.47f*g.xcam)*d;
     float s=noise(2*q,14*h0)+.378f*noise(5*q,h0*67);
     c=mix(V(.48,.37,.237),V(2.41,2.23,1.86),ss(-1,1,s));
     c*=.88f+.15f*noise(q*12,h0*117);
     if(abs(x-g.dist)<2.15f&&h0>ground(x)-.052f){
      float dz=(ground(x)-h0)*16.23f-.108f;
      float shadow=.56f+.44f*sh.test({x-g.dist,ground(x),-dz},4.11f);
      c*=mix(1.f,shadow,ss(.73,.28,abs(dz)));
     }
    }else{
     float a0=.36f+D*r.a;
     float dv=mix(z0,a0,.585f);
     float haze=ss(.963,.075,dv)+.06f*noise(x*1.32f,9*dv);
     float sx=(x-g.xcam+.143f*g.xcam+4.33f)*plateau.w/13;
     c=plateau.sample(sx,plateau.h*(1-dv/3.84f));
     c=mix(c,V(1.32,.94,.52),sat(haze));
     c=mix(c,V(.763,.369,.142)+V(.15f*noise(x*9,84*dv)),.552f*ss(.432f,.22f,dv+.062f*fbm(x*.433f,dv*1.7f,3)));
     c=mix(c,V(2.11,1.91,1.22),ss(.213f,.024f,dv+.023f*noise(x*3,9)));
     c*=1+.088f*ss(.287,.117,dv)*noise(x*1.38f,dv*112);
     c=mix(c,V(.54,1.13,1.87),.315f*ss(.15,.027,r.zmin)*ss(-.032,.155,a0-z0));
     if(u>=0&&u<w&&v>=0&&v<h){
      V animalRGB=coat[(a==1||a==2)?1:(a==3?2:0)](u,v);
      if(animalRGB.x>0)c=mix(animalRGB,c,.012f+heat*.189f);
     }
    }
    color+=c;
   }
   film(i,j)=color*.25f;
  }
  dust(film,g,scale*.5f);
  print(film,.064,.333,.86,.013,17);
 }
};
