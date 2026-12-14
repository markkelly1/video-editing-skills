// D. Pearlescent aerostat fleets. The advancing lunar shadow reaches each hull in turn.
namespace fleet {
struct Transit:Raster{
 float t,pass,eclipse,light;bool plain;
 V sun=V(.276f,.335f,-1).unit(),moon;
 V pale=V(.93f,.962f,.915f),ice=V(.041f,.70f,.92f);
 V skyLight,shade,bronze;
 Transit(int w,int h,float t):Raster(w,h),t(t),plain(control()){
  pass=smooth(-.08f,.88f,t);
  eclipse=smooth(.22f,.72f,t);
  light=1-eclipse;
  moon=(sun+V(.218f,.009f,.019f)*(1-pass)+V(-.005f,.001f,.001f)).unit();
  skyLight=mix(V(.029f,.059f,.139f),V(1.23f,1.1f,.83f),light);
  shade=mix(V(.004f,.013f,.043f),V(.244f,.424f,.67f),light);
  bronze=mix(V(.11f,.068f,.039f),V(.62f,.37f,.16f),light);
 }
 V heavens(V D){
  float elev=sat(D.y*1.58f+.24f);
  float d=(D-sun).len(),m=(D-moon).len();
  float a=atan2(D.y-sun.y,D.x-sun.x);
  V noon=mix(V(1.84f,1.91f,1.88f),V(.011f,.171f,.473f),pow(elev,.31f));
  V dusk=mix(V(.135f,.276f,.36f),V(.004f,.007f,.043f),sqrt(elev));
  V C=mix(dusk,noon,light);
  C+=mix(V(.11f,.44f,.67f),V(2.18f,1.68f,1.16f),light)*exp(-d*7.6f);
  float irregularity=.014f*noise(cos(a)*13,sin(a)*13)+.008f*noise(cos(a)*45,sin(a)*45);
  float corona=exp(-max(0.f,d-.092f)/(.013f+irregularity));
  C+=V(1.64f,2.33f,2.55f)*corona;
  if(d<.096f)C=V(5.36f,4.83f,3.73f);
  if(m<.092f)C=mix(V(.003f,.005f,.024f),V(.169f,.287f,.46f),light)+V(.004f,.026f,.04f)*eighth(m/.092f);
  float veil=fb(D.x*9+t*.57f,D.y*27-D.x*7);
  C+=mix(V(.055f,.089f,.172f),V(.47f,.425f,.375f),light)*smooth(.59f,.88f,veil)*smooth(.09f,.15f,d);
  return C;
 }
 // Turbulence shared with the osier study. March through successive cloudbanks in world space.
 float density(V p){
  using Field=osier::Solstice;
  float a=Field::N(p.x*.049f,p.y*.054f,p.z*.053f);
  float b=Field::N(p.x*.117f,p.y*.13f,p.z*.114f);
  float q=Field::N(p.x*.28f,p.y*.291f,p.z*.282f);
  float f=Field::N(p.x*.71f,p.y*.68f,p.z*.698f);
  return -6.f-p.y+15.8f*(a+.58f*b+.31f*q+.184f*f+.095f*Field::N(p.x*1.53f,p.y*1.45f,p.z*1.41f));
 }
 void clouds(){
  int W=std::clamp(w/3,256,592),H=W*h/w;
  Image cloud(W,H);vector<float> alpha(W*H);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int i=y*W+x;
   V D=(cam.d0+cam.dx*((x+.5f)*w/W-.5f)+cam.dy*((y+.5f)*h/H-.5f)).unit();
   if(D.y>.15f)continue;
   V C;float transparency=1,step=.55f;
   for(float z=7.32f;z<176.f;z+=step,step*=1.058f){
    V p=cam.eye+D*z+V(2.12f-t*2.03f,0,t*2.06f);
    if(p.y>5.7f)break;
    float m=density(p);if(m<0)continue;
    float nearSun=density(p+(sun+Y*.37f)*2.3f);
    float selfShadow=sat(.20f+.29f*(m-nearSun));
    float sunlight=smooth(.19f,.74f,1.04f-t-.0017f*z+.0031f*p.x);
    V white=mix(V(.074f,.217f,.38f),V(2.32f,2.08f,1.63f),selfShadow);
    V gray=mix(V(.002f,.011f,.037f),V(.118f,.255f,.346f),selfShadow);
    V c=mix(gray,white,sunlight);
    float aerial=smooth(24.f,137.f,z);
    c=mix(c,mix(V(.053f,.158f,.26f),V(1.12f,1.53f,1.64f),sunlight),aerial*.81f);
    float d=1-exp(-.54f*step*min(2.f,m));
    C+=c*(transparency*d);
    transparency*=1-d;
    if(transparency<.006f)break;
   }
   cloud.c[i]=C;
   alpha[i]=1-transparency;
  }
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   float u=std::clamp((x+.5f)*W/w-.5f,0.f,W-1.01f);
   float v=std::clamp((y+.5f)*H/h-.5f,0.f,H-1.01f);
   int j=int(v)*W+int(u);float a=u-floor(u),b=v-floor(v);
   float q=mix(mix(alpha[j],alpha[j+1],a),mix(alpha[j+W],alpha[j+W+1],a),b);
   if(q<.00001f)continue;
   c[y*w+x]=c[y*w+x]*(1-q)+cloud.sample(u,v);
  }
 }

 void sky(){
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V d=cam.ray(x,y).unit();
   c[y*w+x]=heavens(d);
  }
 }
 struct Hull{
  static constexpr int spans=128;
  V root,forward,up,near;
  float size,phase,bank,spread,shadeAt;
  bool hero,late;
  struct Frame{V p,a,b,r;};
  Frame spine[spans+1];
  Hull(V where,float scale,float yaw,float phi,float roll,float deploy,float shadeAt,bool hero,bool late):
   root(where),size(scale),phase(phi),bank(roll),spread(deploy),shadeAt(shadeAt),hero(hero),late(late){
   forward=V(cos(yaw),0,-sin(yaw));
   near=forward.cross(Y);up=Y;
   V p;
   for(int i=0;i<=spans;i++){
    float u=i/float(spans);
    float pitch=.048f*sin(phase-4*u)+.66f*sq(u)*sin(phase-6.6f*u);
    float sideBend=.16f*sq(u)*cos(phase-4.2f*u);
    V a=((forward*cos(sideBend)+near*sin(sideBend))*cos(pitch)+Y*sin(pitch)).unit();
    V r=rotate(a.cross(Y).unit(),a,bank+.16f*u*sin(phase-4.35f*u));
    V b=r.cross(a);
    if(i)p+=a*(11.82f*scale/spans);
    spine[i]={p,a,b,r};
   }
   V shift=root-spine[53].p;
   for(auto& p:spine)p.p+=shift;
  }
  Frame at(float s)const{
   float idx=std::clamp(s*spans,0.f,spans-.001f);
   int i=int(idx);float u=idx-i;
   Frame a=spine[i],b=spine[i+1];
   return {mix(a.p,b.p,u),mix(a.a,b.a,u),mix(a.b,b.b,u),mix(a.r,b.r,u)};
  }
  float radius(float s)const{
   float bulb=1.62f*sqrt(max(.00001f,1.f-exp(-18.f*s)));
   float taper=1.f-.933f*smooth(.23f,.978f,s);
   return bulb*taper;
  }
  V point(float s,float a,float offset=0,bool feature=true)const{
   Frame k=at(s);
   float h=sin(a),z=cos(a),rr=radius(s);
   float smile=-.10f-.16f*smooth(.02f,.18f,s)+.17f*smooth(.16f,.24f,s);
   float seam=gauss((h-smile)/.039f)*smooth(.25f,.194f,s);
   float ribs=.028f*cos(29*a-.43f*sin(s*PI*2))+.006f*cos(58*a+.3f);
   if(h<-.23f)ribs*=1.31f;
   if(feature)rr=rr*(1+ribs-.064f*seam);
   rr+=offset;
   float x=sq(sat(1-9.f*s));
   return k.p+(k.b*(rr*h*.91f-.16f*x)+k.r*(rr*z*1.15f))*size;
  }
 };
 struct Surf{V p,n,f;};
 template<class F,class G> void panel(int W,int H,F&&generate,G&&shade){
  vector<Surf> grid((W+1)*(H+1));
  auto at=[&](int x,int y)->Surf&{return grid[y*(W+1)+x];};
  for(int y=0;y<=H;y++)for(int x=0;x<=W;x++)at(x,y)=generate(float(x)/W,float(y)/H);
  vector<Vert> row(W+1);
  for(int y=0;y<=H;y++){
   Vert prev,old;
   for(int x=0;x<=W;x++){
    auto &s=at(x,y);
    V u=at(min(x+1,W),y).p-at(max(0,x-1),y).p;
    V v=at(x,min(y+1,H)).p-at(x,max(0,y-1)).p;
    s.n=u.cross(v).unit();
    Vert now=project(s.p,s.n,s.f);
    if(x&&y)quad(old,row[x],now,prev,shade);
    old=row[x];prev=row[x]=now;
   }
  }
 }
 V pearl(V n,V D,V dye,float scale,float lit){
  if(n.dot(D)>0)n=-n;
  float key=sat(n.dot(sun)),rim=1-sat(-n.dot(D));
  float l=.43f+.57f*sat(.58f+.42f*n.y);
  V diffuse=shade*l+skyLight*(.26f+.67f*key)+V(.81f,.52f,.34f)*(.71f*light*sat(n.dot(V(-.75f,.53f,.41f))));
  float highlight=eighth(sat(n.dot((sun-D).unit())));
  V C=dye*diffuse;
  {
   float angle=sq(rim);
   float blend=.5f+.5f*cos(12*angle+2.6f*n.y);
   V shell=mix(V(.75f,.41f,.52f),V(.17f,.68f,.97f),blend);
   C+=mix(shell,V(.94f,.81f,.52f),light*.43f)*(.14f+.86f*key)*(.10f+.71f*angle);
   C+=skyLight*(.35f+.66f*key)*highlight;
   C+=V(.75f,1.22f,1.36f)*fourth(rim)*(.23f+.77f*key)*(.24f+lit*.33f);
  }
  return C*scale;
 }
 V haze(V C,float z){return mix(C,mix(V(.04f,.122f,.169f),V(.91f,1.26f,1.32f),light),.61f*smooth(15,63,z));}
 void mantle(const Hull &hull){
  bool hero=hull.hero;
  auto shape=[&](float x,float y){
   float s=x*x*(2.f-x);
   float a=(y-.5f)*TAU;
   return Surf{hull.point(s,a,0,hero),{},V(s,a,0)};
  };
  auto paint=[&](int i,float z,V n,V f){
   V D=cam.ray(i%w,i/w).unit();
   n=n.unit();
   float s=f.x,a=f.y,h=sin(a);
   float rib=.5f+.5f*cos(29*a-.43f*sin(s*TAU));
   float side=smooth(-.53f,.31f,h);
   V dye=mix(V(.82f,.69f,.53f),pale,side);
   float scale=.59f+.58f*rib;
   if(hero){
    float stain=fb(s*14,a*3);
    float ridges=.91f+.09f*sin(184*s+5*f.x-2*a+.93f*sin(13*a));
    scale*=ridges*(.83f+.31f*stain);
   }
   float shimmer=smooth(.04f,.14f,s)*smooth(.92f,.55f,s);
   float activation=plain?0.f:smooth(.43f,.69f,t-.23f*s+.23f*hull.shadeAt);
   V C=pearl(n,D,dye,scale,activation);
   // Keep the shadow side of the lead balloon separate from the lit clouds.
   if(hero)C*=1-.22f*light*(1-sat(n.dot(sun)))*smooth(.66f,-.18f,h);
   float seam=-.10f-.16f*smooth(.02f,.18f,s)+.17f*smooth(.16f,.24f,s);
   float polish=.61f+.84f*sat(n.dot(V(-.36f,.57f,.73f)))+1.88f*eighth(sat(n.dot((V(-.71f,.44f,.38f)-D).unit())));
   V brass=bronze*polish+V(.16f,.074f,.019f)*(.3f+.7f*light);
   float chime=min(abs(s-.237f),min(abs(s-.496f),abs(s-.718f)));
   bool crown=abs(s-.0063f)<.00086f||s<.00035f;
   float edge=abs(h+.10f-.051f*sin(9*s));
   float inset=fractDist(s*55);
   if(!plain&&hero){
    float wait=gauss((activation-.78f)*5.f);
    C+=V(.055f,.94f,1.73f)*(eighth(1-rib)*activation*shimmer*(.11f+.31f*abs(h)))*(1+.54f*wait);
    C+=V(.11f,.64f,.93f)*activation*gauss((chime-.011f)/.0017f);
   }
   if(!plain&&hull.late){
    float glow=smooth(.602f,.763f,t-.14f*s);
    C+=V(.036f,.425f,.91f)*(fourth(1-rib)*glow*shimmer*.68f);
   }
   if(abs(h-seam)<.027f&&s<.227f)C=brass*.15f;
   if(abs(h-seam-.042f)<.012f&&s<.19f)C=brass*.96f;
   if(edge<.091f&&s>.216f&&s<.837f){
    C=brass*(edge>.067f?.93f:.24f);
    float q=abs(h+.10f-.051f*sin(9*s))/.052f;
    if(inset<.303f&&q<1.f&&sq(inset/.32f)+sq(q)<1.21f)
     C=mix(V(.041f,.125f,.162f),V(.14f,1.51f,2.31f),activation*.92f);
   }
   if(chime<.0078f||crown){
    float emboss=fractDist(19*a/PI);
    C=brass*(.53f+.25f*cos(chime*740));
    if(emboss<.24f&&chime<.0037f)C=brass*1.52f;
    if(chime>.0051f&&!crown)C=brass*1.38f;
    if(crown)C=brass*.96f;
   }
   else if(chime<.009f)C=brass*.31f;
   if(hero&&(h>.134f||h<-.69f)){
    float line=fractDist((a*29-.43f*sin(s*TAU))/TAU-.5f);
    if(line<.052f&&s<.70f&&s>.018f)C=mix(C,brass*.91f,.84f*light);
    float curl=abs(s-.12f+.03f*cos(8*a));
    if(curl<.0025f&&h>.19f)C=brass*.97f;
    float rosette=smooth(.05f,.20f,h)*smooth(.81f,.68f,h);
    float g=fractDist(58*s+.34f*sin(a*14));
    if(abs(g+.51f*line-.45f)<.041f&&s>.25f&&s<.48f)C=mix(C,brass*1.3f,.57f*rosette);
   }
   d[i]=z;c[i]=haze(C,z);
  };
  panel(hero?191:62,hero?220:48,shape,paint);
 }
 void eye(const Hull& h,int side){
  float s=.152f;
  auto frame=h.at(s);
  V A=frame.a,B=frame.b,K=frame.r*float(side);
  V O=h.point(s,side>0?.061f:PI-.061f,.006f);
  float r=h.size;
  ellip(O,A*(r*.376f),B*(r*.286f),K*(r*.117f),[&](int i,float z,V n,V p){
   float s=hypot(p.x,p.y),theta=atan2(p.y,p.x);
   float r=s+.016f*sin(11*theta);
   float gleam=.42f+1.24f*sat(n.dot(V(-.28f,.74f,.71f)));
   V brass=V(.55f,.31f,.103f)*(.32f+.61f*light)*gleam;
   V C=brass;
   if(r<.809f)C=V(.008f,.022f,.036f);
   if(s<.674f)C=mix(V(.057f,.26f,.28f),ice,eclipse)*(.56f+.18f*cos(37*theta+4*s));
   if(s<.21f+.25f*eclipse)C=V(.001f,.008f,.017f);
   if(abs(s-.741f)<.037f)C=brass*2.34f;
   if(abs(s-.908f)<.041f&&cos(14*theta)>.76f)C=brass*2.1f;
   C+=V(1.4f,1.78f,1.8f)*gauss((hypot(p.x+.19f,p.y-.28f))/.131f);
   C+=V(.74f,.81f,.97f)*gauss((s-.56f)/.071f)*eighth(sat(-p.y*1.7f));
   c[i]=haze(C,z);d[i]=z;
  });
 }
 void sail(const Hull &h,bool tail,int side){
  auto point=[&](float u,float v){
   float arc=sin(PI*u);
   float wing=h.spread;
   float bend=sin(h.phase-3.83f*u);
   float k=side;
   V p;
   if(tail){
    auto frame=h.at(.943f+.054f*v*(1-u));
    float spread=2.37f*u;
    float rear=.42f*u+u*u*1.01f-.84f*arc+v*1.38f*arc;
    float lift=(.55f*bend+.27f*side)*u+.21f*arc*sin(PI*v);
    p=frame.p+h.size*(frame.r*(spread*k)+frame.a*rear+frame.b*lift);
   }else{
    float start=.369f+v*.207f;
    auto a=h.at(.441f);
    V base=h.point(start,side>0?-.251f:PI+.251f,-.101f);
    V tip=a.p+h.size*(a.r*(k*(2.42f+1.77f*wing))+a.a*3.84f-a.b*(.69f+1.65f*wing-bend*.51f));
    p=mix(base,tip,u);
    p+=h.size*arc*(a.r*(.72f*k)+a.a*((v-.5f)*.92f)-a.b*(.66f+.27f*sin(PI*v)+.24f*sin(h.phase+v)));
   }
   return p;
  };
  auto generate=[&](float u,float v){
   float h0=.031f*sin(PI*u)*cos(8*TAU*v);
   return Surf{point(u,v)+Y*h0*h.size,{},V(u,v,h0)};
  };
  auto shader=[&](int i,float z,V n,V f){
   V D=cam.ray(i%w,i/w).unit();
   float band=.5f+.5f*cos(8*TAU*f.y);
   V C=pearl(n.unit(),D,V(.91f,.82f,.65f),.59f+.43f*band,eclipse);
   float luminous=plain?0.f:smooth(.50f,.82f,t-.13f*f.x);
   float trim=min(min(f.y,1-f.y),1-f.x);
   if(trim<.041f)C=bronze*(.59f+1.17f*f.x);
   if(h.hero){
    C+=ice*(.031f+luminous*.41f)*fourth(1-band);
    if(trim<.021f)C+=ice*(.16f+luminous*.74f);
   }else C+=ice*(.06f+(plain?0.f:.14f*eclipse))*(.31f+.69f*(1-band));
   c[i]=haze(C,z);d[i]=z;
  };
  panel(h.hero?48:18,h.hero?79:16,generate,shader);
 }
 // A rocking cradle hangs from the hull collars. Every light belongs to a cabin or bridge.
 void cradle(const Hull& h){
  float S=h.size;
  V A=h.forward,K=h.near;
  V middle=h.at(.31f).p-Y*(2.29f*S)+K*(.17f*sin(h.phase-.55f)*S);
  V ring=bronze*.61f;
  V beam=mix(V(.014f,.024f,.038f),V(.095f,.047f,.016f),light);
  V gold=mix(V(.34f,.19f,.063f),V(.92f,.52f,.10f),light);
  float f=cam.depth(middle);
  auto loc=[&](float x,float y,float z){
   float bow=.36f*fourth((x+.21f)/2.31f);
   return middle+S*(A*x+K*z+Y*(y+bow));
  };
  auto plank=[&](V a,V b,float r,V C){stroke(a,b,r*S,haze(C,f));};
  float beamW=.46f;
  int n=h.hero?56:h.late?25:18;
  for(int side:{-1,1}){
   V old[6];
   for(int i=0;i<=n;i++){
    float u=i/float(n),x=-2.39f+u*4.68f;
    float q=pow(max(0.f,sin(u*PI)),.49f);
    float y=.152f*(1-q);
    V pp[6]={loc(x,y+.014f,side*beamW*q),loc(x,y-.14f,side*beamW*q),loc(x,y-.358f,side*beamW*q),loc(x,y-.47f,side*.39f*q),loc(x,y-.70f*q-.46f*(1-q),side*.27f*q),loc(x,y-.88f*q-.49f*(1-q),0)};
    if(h.late){pp[1]+=Y*(.042f*S);pp[2]-=Y*(.047f*S);}
    if(i){
     for(int k=0;k<5;k++){
      V top=beam,bot=beam*.64f;
      if(k==1){
       float ignite=plain?0.f:smooth(.465f,.673f,t+.09f*h.shadeAt-.19f*u);
       // The starboard escort reaches totality a beat behind the lead ship.
       if(h.late&&!plain)ignite=1.85f*smooth(.599f,.707f,t-.105f*u);
       if((i%5)!=0)top=bot=mix(V(.081f,.081f,.063f),V(4.5f,1.47f,.162f),ignite*(.54f+.42f*hash(i+33)));
       else top=bot=ring;
      }
      if(k==0||k==3){top=gold*.74f;bot=ring*.79f;}
      if(k==4){top=shade;bot=beam;}
      if(k!=1){float glint=.38f+.78f*sin(u*PI)+.24f*sq(sin(82*u));top*=glint;bot*=glint;}
      top=haze(top,f);bot=haze(bot,f);
      flat(project(old[k],{},top),project(pp[k],{},top),project(pp[k+1],{},bot),project(old[k+1],{},bot));
     }
     if(h.hero){
      plank(pp[0]+Y*.013f,old[0]+Y*.013f,.021f,gold);
      plank(pp[3],old[3],.019f,gold);
      plank(pp[4],old[4],.018f,ring);
      if(i%5==0)plank(pp[0],pp[4],.023f,gold*.84f);
      plank(pp[2],old[2],.012f,beam);
      if(i%3==0)plank(pp[2],pp[5],.016f,ring);
      plank(pp[1]+K*(.014f*side),pp[2]+K*(.014f*side),.013f,beam);
      plank(pp[0]+Y*(.14f*S),old[0]+Y*(.14f*S),.012f,ring);
      if(i%2==0)plank(pp[0]+Y*(.14f*S),pp[0],.016f,ring);
     }
    }
    for(int j=0;j<6;j++)old[j]=pp[j];
   }
   for(int i=0;i<6;i++){
    float u=i/5.f,x=-2.20f+u*4.26f;
    float q=.23f+.228f*sin(PI*u);
    V foot=loc(x,-.055f,q*side);
    float s=.145f+.351f*u;
    V pt=h.point(s,side>0?-.74f:PI+.74f,.036f);
    V joint=pt+K*(.075f*side*S)-Y*.07f*S;
    plank(foot,joint,.019f,ring);
    plank(joint,pt,.028f,gold);
    if(i!=0)plank(foot,h.point(s-.044f,side>0?-.61f:PI+.61f),.009f,beam);
    if(h.hero){
     for(int k=0;k<9;k++){
      V p=h.point(s,(side>0?0:PI)-side*(.74f-.028f*k),.029f);
      V q=h.point(s,(side>0?0:PI)-side*(.74f-.028f*(k+1)),.029f);
      plank(p,q,.031f,gold*.76f);
     }
     ball(pt,.064f*S,[&](int i,float z,V n,V d0){d[i]=z;c[i]=gold*(.63f+.38f*n.z);});
     plank(foot,foot+Y*.21f*S,.034f,gold*.79f);
    }
   }
  }
  if(!h.hero)return;
  for(int i=0;i<5;i++){
   float x=-1.65f+i*.81f;float height=i==2?.34f:.21f;
   V p=loc(x,-.015f,0);
   for(int j=0;j<12;j++){
    V m=(A*cos(j*TAU/12)+K*sin(j*TAU/12))*.129f*S;
    plank(p+m,p+m+Y*(height*S),.034f,j%3?mix(shade,V(1.82f,.66f,.081f),plain?0.f:eclipse*.74f):gold);
   }
   ellip(p+Y*(height*S),A*(.22f*S),Y*(.13f*S),K*(.17f*S),[&](int i,float z,V n,V p){
    c[i]=gold*(.34f+.29f*n.y+.52f*sat(n.dot(V(-.68f,.21f,.70f))));d[i]=z;
   });
   plank(p,p+Y*((height+.27f)*S),.014f,gold);
  }
  // Triangular ballast keel and a ring beacon.
  for(int i=0;i<8;i++){
   float f=i/7.f;
   V p=loc(-1.43f+2.7f*f,-.68f,0);
   plank(p,loc(-.12f,-1.06f,0),.018f,gold*.74f);
  }
  V beacon=loc(-.12f,-1.02f,0);
  ball(beacon,.093f*S,[&](int i,float z,V n,V ray){c[i]=mix(gold,V(7.1f,2.3f,.31f),plain?0.f:eclipse);d[i]=z;});
  for(int j=0;j<4;j++){
   V prev=loc(2.065f,-.15f*j,0);
   for(int k=1;k<=34;k++){
    float u=k/34.f;
    V p=loc(2.065f,-.15f*j,0)+S*(A*(u*(2.14f+j*.24f))+Y*((.21f*j+.12f)*u+.103f*u*sin(12*u-1.8f*h.phase+j))+K*(.18f*u*cos(11*u+h.phase)));
    plank(prev,p,.028f*(1-u)+.006f,j%2?gold:beam);
    prev=p;
   }
  }
 }

  // A twin brass blowhole vents in two short jets when the last crescent disappears.
 void salute(const Hull& ship){
  float s=.231f;
  auto a=ship.at(s);
  V start=ship.point(s,PI*.5f);
  float scale=ship.size;
  if(!in(start,3.0f*scale))return;
  V brass=mix(V(.091f,.059f,.022f),V(.59f,.36f,.14f),light);
  ellip(start,a.a*(.192f*scale),a.b*(.105f*scale),a.r*(.137f*scale),[&](int j,float z,V n,V p){
   c[j]=haze(p.y>.78f?shade*.33f:brass*(.55f+.4f*n.y),z);d[j]=z;
  });
  float release=t-.746f-.087f*ship.shadeAt;
  if(release<=0)return;
  int n=ship.hero?4100:460;
  for(int k=0;k<n;k++){
   int side=k%2?1:-1;
   float spark=hash(k+703),born=hash(k+13)*.181f;
   float age=(release-born)*4.93f;
   if(age<0||age>1.19f)continue;
   float radius=age*.55f+.018f;
   float speed=.71f+.34f*hash(k+3141);
   float drift=age*age*(1.11f+.25f*sin(3*age));
   float r=(.37f+.63f*age)*radius*sqrt(spark);
   float theta=TAU*hash(k+3901);
   V q=start+scale*(a.b*(.069f+speed*(4.43f*age-2.54f*age*age))+
      a.a*(side*age*.86f+drift+r*sin(theta))+
      a.r*(r*cos(theta)+.18f*age*side));
   V P=cam.project(q);
   if(P.z<.01f)continue;
   float width=scale*(.024f+.121f*age);
   float fade=smooth(0,.094f,age)*smooth(1.13f,.39f,age);
   float rPix=max(.68f,width*cam.f/P.z);
   V halo=mix(V(.26f,.77f,1.11f),V(.86f,1.86f,2.32f),spark);
   int x0=max(0,(int)(P.x-rPix)),x1=min(w-1,int(P.x+rPix)+1);
   int y0=max(0,(int)(P.y-rPix)),y1=min(h-1,int(P.y+rPix)+1);
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
    int i=y*w+x;if(d[i]<P.z)continue;
    float a=(sq(x-P.x)+sq(y-P.y))/sq(rPix);
    if(a>=1)continue;
    c[i]=mix(c[i],halo,fade*(ship.hero?.027f:.114f)*sq(1-a));
   }
  }
 }

 void whale(V p,float size,float yaw,float phase,float bank,float shadeAt,bool hero,bool late=false){
  if(!in(p,7.4f*size))return;
  Hull h(p,size,yaw,phase,bank,smooth(.16f,.84f,t+.20f*shadeAt),shadeAt,hero,late);
  mantle(h);cradle(h);
  for(int side:{-1,1}){eye(h,side);sail(h,false,side);sail(h,true,side);}
  salute(h);
 }
 void procession(){
  struct Escort{V a,b;float size,yaw;};
  Escort ships[]={
   {{-12,3.77f,-24},{-26,5.26f,-22},.53f,.28f},
   {{-10,-1.61f,-16},{-22,-2.4f,-13},.48f,.28f},
   {{-5.8f,17.84f,-42},{-18.3f,18.9f,-40},.43f,.48f},
   {{-10.2f,15.82f,-40},{-23.35f,15.73f,-37},.34f,.42f},
   {{28.21f,-4.43f,-29},{19.28f,-5.78f,-25},.59f,.35f},
   {{33.63f,17.04f,-35},{24.78f,14.57f,-31},.48f,.37f},
   {{54.67f,20.2f,-61},{41.17f,18.63f,-52},.57f,.41f},
   {{36.92f,-9.57f,-52},{19.78f,-8.64f,-41},.42f,.28f}
  };
  int i=0;
  for(auto s:ships){
   V p=mix(s.a,s.b,t);
   whale(p,s.size,s.yaw,8.1f*t+i*5,.14f*cos(8*t+i),hash(i+8)-.43f,false,i==4);i++;
  }
  whale({2.28f-3.51f*t,.26f*sin(t*4)+.27f,-.78f+2.16f*t},1.f,.70f-.62f*t,t*8.2f+.32f,-.11f+.26f*sin(t*3.94f),0,true);
 }

 void paint(){
  V eye(-1.16f+.68f*t,-1.72f,15.44f-.81f*t);
  cam.aim(w,h,eye,V(.08f,.181f,0),38.1f);
  sky();clouds();procession();
  bloom(.20f,.81f,.014f,.027f);
 }
};
}
void pilgrimage(int w,int h,int f){
 int s=ssq();fleet::Transit a(w*s,h*s,f/143.f);a.paint();a.rgb(w,h,.011f,.53f,f,2);
}
