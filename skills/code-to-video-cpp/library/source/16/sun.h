// A. The Last Cohort. Hammered surfaces and a field of tilting mirrors.
namespace sun {
struct Company:Raster{
 float t;bool plain;V L=V(-.44f,.82f,-.42f).unit();
 Company(int w,int h,float v):Raster(w,h),t(v),plain(control()){}
 V foil(V base,V n,V eye,float wear,float gloss=1){
  V ref=(-eye).reflect(n);
  float h=ref.y;
  float k=max(0.f,n.dot(L));
  V env=mix(V(.13f,.062f,.04f),V(.036f,.024f,.03f),smooth(-.6f,-.12f,h));
  float strip=h-.032f*sin(ref.x*31+ref.z*13)-.012f*cos(ref.z*81);
  env=mix(env,V(1.52f,1.09f,.58f),smooth(-.025f,.086f,strip));
  env=mix(env,V(.37f,.52f,.66f),smooth(.12f,.53f,h));
  env+=V(.36f,.31f,.28f)*gauss((ref.x+.42f)*6)*max(h+.2f,0.f);
  float z=max(0.f,1-ref.dot(L));
  V flare=V(1.45f,1.15f,.68f)*(6*exp(-z*175*gloss)+1.9f*exp(-z*18*gloss));
  V fresnel=mix(base,V(1,.82f,.64f),.57f*fourth(1-sat(n.dot(eye))));
  if(plain)return base*(.21f+.65f*k);
  return (base*(.052f+.27f*k)+(env*.72f+flare)*fresnel)*wear;
 }
 void shield(V O, V N,V A, float seed,float sunbeam,float u,float r=.548f){
  V B=N.cross(A);float rr=1.33f, cap=sqrt(rr*rr-r*r);
  V center=O-N*cap,v=cam.eye-center;float cc=v.dot(v)-rr*rr;
  float lod=cam.f/cam.depth(O)*r;
  float detail=smooth(14,74,lod);
  V bronze=mix(V(.70f,.29f,.066f),V(.95f,.61f,.21f),seed);
  if(sunbeam<.5f)bronze*=.68f;
  V polish=mix(V(.020f,.058f,.077f),bronze*(1.3f+.8f*u),sunbeam);
  float tarnish=.80f+seed*.24f;
  bounds(O,.558f,[&](int j,V ray){
   float a=ray.dot(ray),b=ray.dot(v),disc=b*b-cc*a;if(disc<0)return;
   float z=(-b-sqrt(disc))/a;if(z>=d[j])return;
   V p=v+ray*z;
   // As a cap passes edge-on the camera sees its concave leather backing.
   // Keep the second root, otherwise the grip floats against distant metal.
   if(z<=.01f||p.dot(N)<cap){
    z=(-b+sqrt(disc))/a;if(z<=.01f||z>=d[j])return;
    p=v+ray*z;
    if(p.dot(N)<cap)return;
    float u=p.dot(A)/r,vv=p.dot(B)/r,rr=u*u+vv*vv;
    V back=rr>.89f?bronze*.54f:V(.094f,.032f,.011f)*(.8f+.34f*seed);
    c[j]=back*(.51f+.39f*sat(-p.unit().dot(L))+.13f*sq(cos(atan2(vv,u)*6)));
    d[j]=z;return;
   }
   float x=p.dot(A)/r,y=p.dot(B)/r,rho=sqrt(x*x+y*y)+.00001f;
   V radial=(A*x+B*y)/rho,tangent=N.cross(radial);
   float angle=atan2(y,x),rad=0,ang=0,gray=tarnish;
   float fine=1/max(1.f,lod);
   V metal=polish;
   if(rho>.89f){
    metal=bronze*(.27f+.54f*sunbeam);
    rad=(rho-.947f)*15; if(rho<.91f||rho>.988f)gray*=.22f;
    if(detail>.1f){
     float q=angle*52;
     float h=gauss((rho-.95f)*49)*sq(.5f+.5f*cos(q));
     rad+=h*(rho-.95f)*48;ang+=h*sin(q)*.45f;
    }
   }else if(rho<.27f){
    rad=(rho-.22f)*13;gray*=mix(.37f,1.f,smooth(.202f,.228f,rho));
    metal=bronze;
   }else{
    float panel=angle*12+seed*.24f;
    float rayphase=cos(panel)*.5f+.5f;
    float motif=smooth(.245f,.48f,rho)*smooth(.88f,.72f,rho);
    float edge=smooth(.0f,.045f,.78f-.40f*abs(sin(.5f*panel))-rho);
    float band=smooth(.82f,.815f-fine,rho);
    if(rho>.79f){
     float step=sin((rho-.79f)*65); 
     metal=mix(polish,bronze,.76f);rad=.36f*step;
     gray*=.3f+.7f*smooth(.835f,.86f,rho);
    }else{
     if(detail>.1f){
      float patina=fb(x*8+seed*10,y*8);
      float dent=noise(x*52+seed*8,y*52)-.5f;
      float line=.9f+.1f*sin(rho*98+cos(panel)*.3f);
      gray*=mix(1.f,(.76f+patina*.4f+dent*.14f)*line,detail);
      rad+=dent*.14f*detail;
      ang+=(noise(x*33,y*33)-.5f)*.085f*detail;
      metal=mix(metal,V(.023f,.12f,.13f),.68f*detail*smooth(.63f,.72f,patina));
     }
     float leaf=rayphase*rayphase*motif;
     ang+=sin(panel)*motif*(.045f+.33f*detail)*edge;
     rad+=(rho-.51f)*leaf*1.35f;
     gray*=1-(.40f*edge*(1-rayphase)+.38f*(1-edge))*mix(.22f,1.f,detail);
     metal=mix(metal,bronze,(1-sunbeam)*(.10f+.47f*detail)*edge*leaf);
    }
   }
   float scratch=detail>.1f?noise(x*203+seed,y*203)-.5f:0;
   V normal=(p/rr+radial*(rad+scratch*.061f*detail)+tangent*ang).unit();
   float shadow=.64f+.36f*smooth(-.3f,.7f,normal.dot(L)+u*.9f);
   V color=foil(metal,normal,-ray.unit(),gray)*shadow;
   if(!plain)color*=1+detail*scratch*.2f;
   d[j]=z;c[j]=color;
  });
  V boss=O+N*.097f;
  if(lod>5)ball(boss,r*.19f,[&](int j,float z,V n,V ray){
    if(n.dot(N)<.025f)return;
    V rgb=foil(bronze*.85f,n,-ray.unit(),tarnish*.82f);
    d[j]=z;c[j]=rgb;
   });
 }
 // Successive elliptical sections permit changing seam normals and width at a joint.
 struct Sec{float t,rx,rz;V rgb;};
 void shape(V a,V b,V side,std::initializer_list<Sec> section,int seg,float folds=0){
  V axis=(b-a).unit(),forward=side.cross(axis).unit();side=axis.cross(forward);
  Vert row[25];int y=0;
  for(auto it=section.begin();it<section.end();it++,y++){
   Sec prev=*(it==section.begin()?it:it-1),next=*(it==section.end()-1?it:it+1);
   float dx=(prev.rx-next.rx)/((b-a).len()*(next.t-prev.t));
   float dz=(prev.rz-next.rz)/((b-a).len()*(next.t-prev.t));
   Vert old,last;
   for(int i=0;i<=seg;i++){
    float angle=TAU*i/seg;
    float x=cos(angle),z=sin(angle);
    float width=1+folds*(i%2?1:-1);
    V p=mix(a,b,it->t)+(side*(x*it->rx)+forward*(z*it->rz))*width;
    V n=(side*x+forward*z+axis*(dx*x*x+dz*z*z)).unit();
    V rgb=it->rgb*((.19f+.75f*sat(n.dot(L))+.12f*(1-n.y))*(1+folds*(i%2?.9f:-1.9f)));
    Vert cur=project(p,{},rgb);
    if(i&&y)flat(old,row[i],cur,last);
    old=row[i];last=row[i]=cur;
   }
  }
 }
 void soldier(V foot,float angle,float val,float seed,float wave){
  float q=smooth(-.03f,.20f,t-wave);
  float tilt=mix(1.27f+.065f*sin(seed*57+t*9),.16f*(seed-.5f)-.13f+.80f*(1-val),q)
          -.235f*gauss((t-wave-.19f)/.055f);
  V forward=dir(angle),right=Y.cross(forward),N=Y*cos(tilt)+forward*sin(tilt);
  V O=foot+Y*(1.33f+q*.80f+.035f*seed)+forward*(.374f*sin(tilt));
  if(!in(O,1.25f))return;
  float lod=.52f*cam.f/cam.depth(O);
  if(lod<=0)return;
  V perfectMirror=(L+(cam.eye-O).unit()).unit();
  float salute=gauss((t-.875f-.0065f*foot.x-.0016f*foot.z-.003f*seed)/.047f);
  N=mix(N,perfectMirror,salute*.98f*val).unit();
  right=(right-N*N.dot(right)).unit();
  shield(O,N,right,seed,val,q);
  V axle=right;
  right=Y.cross(forward);
  V head=foot+Y*(1.67f+seed*.035f)-forward*(.15f-.10f*q);
  V oxblood=mix(V(.096f,.010f,.013f),V(.285f,.022f,.015f),seed);
  V shell=mix(V(.26f,.117f,.028f),V(.72f,.42f,.16f),seed);
  V gold=V(.66f,.29f,.06f),maroon=oxblood*.52f;
  if(lod>=7){
   // Each guard sights the signal, then braces under the weight of the cap.
   V bodyRight=right,bodyForward=forward;
   float look=.17f*sin(48.f*seed+1.05f*q)+.084f*sin(92*seed)*sin(q*PI);
   forward=rotate(forward,Y,look);right=Y.cross(forward);
   V top=head+Y*.148f;
   ellip(head,right*.16f,Y*.193f,forward*.168f,[&](int j,float z,V n,V p){
    V rgb=foil(shell,n,(cam.eye-head).unit(),.70f-.38f*q);
    if(p.y<.18f&&p.z>.3f&&abs(p.x)>.105f&&abs(p.x)<.65f)
      rgb*=p.y<-.21f?.18f:.05f;
    if(abs(p.y-.20f)<.044f)rgb=gold*.56f;
    if(abs(p.y-.28f)<.026f)rgb*=.25f;
    d[j]=z;c[j]=rgb*mix(.54f,1.f,smooth(-.8f,.35f,p.y));
   });
   if(lod>14){
    // Flared skirt and T-shaped brow ridge on each mask.
    shape(head-Y*.168f,head+Y*.07f,right,{
     {0,.146f,.152f,shell*.38f},{.08f,.151f,.155f,shell*.93f},{.18f,.147f,.151f,shell*.44f},
     {.67f,.147f,.158f,shell*.48f},{.73f,.17f,.178f,shell*.78f},{.82f,.17f,.178f,shell*.64f},{.94f,.134f,.156f,shell*.42f}},12);
    for(int sign:{-1,1}){
     V eyePos=head+forward*.15f+right*(sign*.067f);
     ellip(eyePos,right*.045f,Y*.016f,forward*.012f,[&](int j,float z,V n,V p){
      d[j]=z;c[j]=V(.006f,.001f,.002f);
     });
     stroke(head+forward*.17f+Y*.015f,head+forward*.136f+right*(sign*.115f)+Y*.055f,.013f,gold*.62f);
    }
    stroke(head+forward*.162f+Y*.038f,head+forward*.17f-Y*.09f,.022f,.013f,shell*.64f,gold*.34f);
   }
   // Swept horsehair comb with a separate binding.
   Vert A,B,C,D;
   for(int i=0;i<=14;i++){
    float u=i/14.f,theta=(u-.58f)*2.42f;
    V a=head+(Y*cos(theta)+forward*sin(theta))*.178f;
    V b=head+(Y*cos(theta)+forward*sin(theta))*(.244f+.022f*rnd(seed*7480,i)+.018f*sin(19*seed))-forward*.026f;
    Vert E=project(a-right*.016f,{},oxblood*.32f),F=project(a+right*.016f,{},oxblood*.26f);
    Vert G=project(b-right*.022f,{},oxblood*(.6f+.50f*(i%2))),H=project(b+right*.022f,{},oxblood*1.14f);
    if(i){flat(A,C,G,E);flat(B,D,H,F);flat(C,D,H,G);}
    A=E;B=F;C=G;D=H;
    if(lod>45)for(int m=0;m<9;m++){
     float bShift=rnd(i,m)-.5f;
     float random=rnd(i*173,m);
     V p=a+right*(.039f*bShift)+forward*(.02f*(random-.5f));
     V Q=b+right*(.056f*bShift)+forward*(.037f*(random-.5f))+Y*(.006f+.014f*rnd(m,i+6));
     stroke(p,Q,.0035f,.0023f,oxblood*.35f,oxblood*(.69f+.74f*random));
    }
   }
   forward=bodyForward;right=bodyRight;
   for(int sign:{-1,1}){
    float build=sin(64.f*seed),spread=cos(seed*87.f+sign*.68f);
    V shoulder=head-Y*(.302f-.078f*q)+right*((.205f+.009f*build)*sign);
    V grip=O+axle*(.194f*sign),bar=axle.cross(N).unit();
    V hand=grip-N*.039f+axle*(.014f*sign);
    // Solve the two rigid links back from the leather-wrapped crossbar.
    // A separate bend plane and shoulder rise preserve the staggered lift.
    V delta=hand-shoulder,axis=delta.unit();
    float a=.344f+.009f*build,b=.390f+.009f*build;
    float along=(a*a-b*b+delta.dot(delta))/(2*delta.len());
    V pole=right*(sign*(.37f+.24f*spread+.36f*q))-Y*(1-q)-forward*(.09f+q*(.45f+.31f*build));
    V elbow=shoulder+axis*along+(pole-axis*axis.dot(pole)).unit()*sqrt(max(0.f,a*a-along*along));
    V skin=V(.39f,.154f,.060f)*(.93f+.15f*build);
    if(lod>22){
     ellip(shoulder,right*.102f,Y*.092f,forward*.10f,[&](int j,float z,V n,V p){
      c[j]=(p.y>.49f?gold*.76f:oxblood)*(.43f+.56f*sat(n.dot(L)));d[j]=z;
     });
     shape(shoulder,elbow,forward,{{-.12f,.041f,.05f,oxblood*.53f},{.01f,.098f,.091f,oxblood},{.29f,.089f,.081f,oxblood},{.36f,.090f,.081f,gold*.62f},{.43f,.077f,.074f,oxblood*.54f},{.72f,.071f,.064f,skin*.71f},{1,.054f,.055f,skin*.52f}},8);
     shape(elbow,hand,forward,{{-.045f,.052f,.052f,skin*.51f},{.14f,.068f,.073f,skin*.81f},{.25f,.070f,.071f,gold*.81f},{.30f,.066f,.071f,gold*.38f},{.72f,.048f,.044f,gold*.42f},{.75f,.049f,.047f,gold*.81f},{.81f,.035f,.04f,skin*.5f},{1,.048f,.043f,skin*.7f}},8);
     auto volume=[&](V m,float xx,float yy,float zz,V color){
      ellip(m,axle*xx,N*yy,bar*zz,[&](int j,float z,V n,V p){
       d[j]=z;c[j]=color*(.43f+.55f*sat(n.dot(L)));
      });
     };
     volume(grip,.019f,.019f,.112f,gold*.44f);
     for(int k:{-1,1}){
      // Sink the foot of each bracket 1 mm into the inside of the cap.
      float shell=sqrt(sq(1.33f)-sq(.194f)-sq(.093f))-sqrt(sq(1.33f)-sq(.548f));
      V foot=grip+bar*(.093f*k);
      volume(foot+N*(shell*.45f),.016f,shell*.55f+.001f,.016f,gold*.68f);
     }
     ball(elbow,.054f,[&](int j,float z,V n,V ray){c[j]=skin*(.27f+.41f*sat(n.dot(L)));d[j]=z;});
     volume(hand,.045f,.032f,.056f,skin*.84f);
     if(lod>41){
      for(int j=0;j<4;j++){
       V knuckle=grip+bar*((j-1.5f)*.023f);
       volume(knuckle+axle*(sign*.031f)-N*.005f,.014f,.036f,.011f,skin);
       volume(knuckle+N*.026f+axle*(sign*.009f),.031f,.012f,.011f,skin*.86f);
      }
      volume(grip-axle*(sign*.031f)-N*.006f+bar*.022f,.016f,.036f,.021f,skin);
     }
    }else{
     shape(shoulder,elbow,forward,{{0,.082f,.082f,oxblood},{1,.055f,.055f,skin}},5);
     shape(elbow,grip,forward,{{0,.062f,.062f,skin},{1.12f,.042f,.042f,gold*.72f}},5);
    }
   }
  }
  if(lod>=7||q<.98f){
   V neck=head-Y*.11f;
   shape(foot-forward*.07f,neck,right,{
    {.016f,.38f,.28f,oxblood*.24f},{.048f,.38f,.28f,gold*.24f},{.061f,.38f,.28f,maroon*.56f},
    {.48f,.231f,.163f,oxblood*.56f},{.58f,.213f,.137f,gold*.27f},{.63f,.21f,.148f,maroon},
    {.81f,.247f,.182f,oxblood*.87f},{.88f,.256f,.18f,oxblood},{.897f,.26f,.18f,gold*.53f},
    {.94f,.198f,.16f,maroon},{.96f,.12f,.115f,gold*.49f},{1.04f,.091f,.106f,maroon}
   },lod>23?16:8,.095f);
  }
 }
 void banner(float a,float r,float m){
  V center=polar(r,a),right=dir(a+PI*.5f);
  V pole=center+Y*(4.35f+.24f*cos(3*a));
  stroke(center,pole+Y*.4f,.048f,V(.23f,.092f,.028f));
  stroke(pole-right*.934f,pole+right*.934f,.041f,V(.57f,.28f,.057f));
  stroke(pole+Y*.27f,pole+Y*.94f,.16f,.008f,V(.89f,.55f,.17f),V(1,.71f,.35f));
  Vert row[15];
  for(int y=0;y<=23;y++){
   Vert last,old;
   for(int x=0;x<=14;x++){
    float u=x/14.f,v=y/23.f;
    float theta=12*u+10*v+4*a-t*13;
    float p=sin(theta);
    V wr=(right*(.86f*(2*u-1)))-Y*(3.45f*v+.45f*v*v*(1-abs(2*u-1)))+X*(.81f*v);
    V P=pole+wr+dir(a)*((.2f*v+.07f)*p);
    bool gold=x==1||x==13||y==2||y==20||abs(hypot(u-.5f,(v-.4f)*2)-.27f)<.055f;
    V col=gold?V(.91f,.54f,.17f):V(.50f,.026f,.019f);
    Vert now=project(P,{},col*(.65f+.25f*cos(theta)));
    if(x&&y)flat(old,row[x],now,last);
    old=row[x];last=row[x]=now;
   }
  }
 }
 void paint(){
  float lift=smooth(.13f,.98f,t);
  V eye=V(.4f*cos(PI*t)+.34f*sin(t*TAU),2.42f+2.1f*t+37.f*pow(lift,1.52f),2.05f+5.86f*sq(sin(t*PI))-1.54f*t);
  eye.y-=.153f*gauss((t-.224f)/.062f);
  V aim=V(0,1.43f+.55f*smooth(.02f,.27f,t),.05f);
  cam.aim(w,h,eye,aim,43.f,0,Y);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V v=cam.ray(x,y);int j=x+y*w;
   c[j]=V(1.4f,.84f,.44f);
   if(v.y>=0)continue;
   float z=-eye.y/v.y;
   V p=eye+v*z;
   float R=sqrt(p.x*p.x+p.z*p.z);
   V sand=V(.014f,.004f,.005f);
   if(R>=23.4f){
    float a=atan2(p.z,p.x);
    float strip=(R-23.4f);
    sand=V(.405f,.195f,.086f)*(.7f+.48f*noise(p.x*2,p.z*2));
    if(strip>1.2f&&strip<3.2f){
     float m=fractDist(a*26.f/PI),r=abs(strip-2.2f);
     sand=m>.415f||r>.78f||abs(m+.41f*r-.36f)<.074f?
       V(.48f,.24f,.072f):V(.17f,.009f,.008f);
    }
    if(strip>3.8f)sand=V(.24f,.082f,.048f)*(.62f+.70f*noise(p.x*1.6f,p.z*1.6f))*(.60f+.38f*frac(strip*1.3f));
   }
   c[j]=sand;d[j]=z;
  }
  for(int i=0;i<48;i++)banner(i*TAU/48+.04f,25.3f,i);
  struct Rank{V foot;float ang,v,seed,wave,z;};vector<Rank> ranks;
  for(int r=0;r<=21;r++){
   int n=r==0?1:int(2*PI*r+.5f);
   for(int k=0;k<n;k++){
    float a=TAU*(k+.5f*(r%2))/n;
    float R=r*1.103f;
    V p=polar(R,a);
    float seed=rnd(k,r);
    // A central boss, two broken collars, then a corona of alternating lanceheads.
    float sector=12*a/TAU;
    float wit=fractDist(sector);
    bool lance=wit<.33f*(1.f-(r-8.f)/9.f)&&r<=15;
    bool shortL=wit>.49f-.141f*(1.f-(r-8.f)/5.f)&&r<=11;
    bool sun=r<=4||r==6||(r>6&&(lance||shortL))||r==18||(r==20&&fractDist(24*a/TAU)<.24f);
    float wave=.010f+.0265f*r+.039f*seed+.05f*sin(a*3)*smooth(2,12,r);
    float facing=(PI*.5f+.18f*(seed-.5f))+(a-PI*.5f)*smooth(8,21,r);
    if(r==0)facing=PI*.58f;
    ranks.push_back({p,facing,sun?1.f:0.f,seed,wave,cam.depth(p+Y*1.7f)});
   }
  }
  std::sort(ranks.begin(),ranks.end(),[](Rank a,Rank b){return a.z<b.z;});
  for(auto s:ranks)soldier(s.foot,s.ang,s.v,s.seed,s.wave);
  for(int j=0;j<w*h;j++){
   float fog=smooth(4.f,38.f,d[j])*smooth(9,2,eye.y);
   c[j]=mix(c[j],V(1.35f,.75f,.37f),fog);
  }
  bloom(.15f,.62f,.006f,.008f,V(1,.82f,.48f));
  bloom(.11f,.88f,.029f,.038f,V(1,.87f,.54f));
 }
};
}
void salute(int w,int h,int f){
 int s=ssq();sun::Company p(w*s,h*s,f/143.f);p.paint();p.rgb(w,h,.017f,.8f,f,1);
}
