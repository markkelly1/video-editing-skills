// A binary mixture on the lee side of a star dune. One cell is 18 mm.
struct Slip:Study{
 static constexpr int nx=256,ny=305,substeps=3;
 static constexpr float pitch=.018f,origin=-.194f;
 static constexpr V seed=V(.00528f,.00072f,0);
 static float mass(V s){return s.x+s.y;}
 static float grade(V s){return s.y/max(.0000001f,mass(s));}
 static float xcoord(int i){return (i-.5f*nx)*pitch;}
 static float run(int j){return j*pitch+origin;}
 static float ix(float x){return x/pitch+.5f*nx;}
 static float iy(float d){return (d-origin)/pitch;}
 enum {FINE,SHALE,BACK};
 V sun=unit(V(-.951f,.458f,.294f));
 struct Cell{
  float base,lip,allow;
  V fixed,rolling;
  float cross;
 };
 vector<Cell> dune;
 vector<V> next,mask;
 vector<float> momentum,level;
 int ticks=0;
 Mesh rib;
 struct Rock {
  float x,d,a,b,h,lean;
 };
 array<Rock,2> teeth{{{-.514f,2.38f,.24f,.326f,.319f,.67f},{.494f,2.628f,.197f,.278f,.216f,-.47f}}};
 float crest(float x)const{return .139f*sin(x*1.784f)-.066f+.147f*noise(.851f*x,9.32f);}
 float ripple(float x,float d)const{
  float sway=fbm(x*1.19f,d*1.54f,3);
  float v=22.9f*d+3.71f*x+1.573f*sway;
  float q=sin(v+.38f*sin(v-.526f));
  float waves=.0123f*q+.0079f*sin(.571f*v+.18f*sway+24);
  return waves*mix(.081f,1.f,ss(.93f,2.96f,abs(x)))*(1+.43f*noise(.968f*x,2.31f*d));
 }
 float shape(float x,float d)const{
  float u=d-crest(x);
  float front=-.579f*up(u)+.263f*min(0.f,u);
  float lip=.090f*sin(1.26f*x+.337f)-.103f*sin(2.431f*x);
  float centre=.030f*sin(3.87f*d+.23f);
  float spur=.237f*bell(x-centre,.203f)*window(.539f,.957f,1.653f,2.596f,d);
  float tail=.082f*noise(.716f*x+1,.77f*d+53)+.019f*fbm(x*1.79f,d*1.81f,3);
  float track=x-centre;
  float light=.021f*sq(x)+.015f*noise(x*2.382f+55,d*2.11f+9)+.018f*noise(x*.791f,d*1.097f);
  float path=-.028f*bell(abs(track)-.511f,.257f)*window(.778f,1.78f,1.98f,2.501f,d);
  float bank=-.579f*d+.836f*min(0.f,u);
  float folds=ss(2.587f,2.99f,d)*(.041f*sin(4.42f*x+1.7f*d)+.024f*noise(x*3+2,d*3.81f));
  float inner=mix(bank+light+path+spur+folds,front+lip+tail,ss(.98f,2.287f,abs(x)));
  float outer=.41f*noise(.857f*x,d*.429f)-.31f+1.761f*(noise(x*.202f,d*.126f)-.4f)+3.63f*ss(1.84f,8.69f,-d);
  return mix(inner,outer,ss(-.276f,-4.57f,u))+ripple(x,d);
 }
 float relief(const Rock& b,float x,float d)const{
  float q=(x-b.x)/b.a,z=(d-b.d)/b.b;
  q+=.14f*z;
  float f=sq(q)+sq(z);
  return b.h*sqrt(up(1-f))*(1+.332f*b.lean*q);
 }
 float resistance(float x,float d)const{
  return max(relief(teeth[0],x,d),relief(teeth[1],x,d));
 }
 void outcrop(const Rock& b){
  rib.globe(SHALE,66,41,[&](V q,float u,float v){
   V p(sp(q.x,.678f),sp(q.y,.502f),sp(q.z,.723f));
   float vein=fbm3(q*V(3.473f,2.121f,3.531f)+V(31.3f*b.d),4);
   float bed=sin(q.y*13.42f+4.03f*q.x-1.3f*q.z+.24f*vein);
   p*=1+.142f*vein+.043f*bed;
   p.x*=1-.329f*up(p.y);
   p.y-=.36f*p.z*b.lean;
   float x=b.x+b.a*(p.x+.139f*p.z)-p.y*b.a*b.lean*.27f;
   float d=b.d-p.z*b.b;
   float h=shape(b.x,b.d)-.477f*(d-b.d)-.109f+p.y*b.h;
   return Vertex{{x,h,-d},{bed,vein,b.h}};
  });
 }
 Slip(int w,int h):Study(w,h),dune(nx*ny),next(nx*ny),mask(nx*ny),momentum(nx*ny),level(nx*ny){
  RNG r{357};
  for(auto b:teeth){
   outcrop(b);
   for(int j=0;j<73;j++){
    float theta=r.r()*TAU;
    float q=r.span(.91f,1.39f)+p4(r.r())*1.33f;
    float x=b.x+cos(theta)*b.a*q;
    float d=b.d+sin(theta)*b.b*q;
    float rad=.013f+.089f*p4(r.r())/q;
    rib.globe(SHALE,8,5,[&](V p,float u,float v){
     V curl=V(sp(p.x,.76f),sp(p.y,.71f),sp(p.z,.776f));
     return Vertex{V(x,shape(x,d)-.31f*rad,-d)+curl*V(.89f,.821f,1.381f)*rad,{.2f+curl.y*.72f,.6f*curl.z,rad}};
    });
   }
  }
  rib.grid(BACK,253,119,[&](float u,float v){
   float x=50*(u-.39f),z=33*v-1;
   float h=-3.51f+.391f*z+.84f*sin(.741f*x+.37f*z)+1.67f*noise(x*.23f,z*.29f)+.39f*noise(x*.93f,z*.86f);
   return Vertex{{x,h,z}};
  });
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   float x=xcoord(i),d=run(j);
   float base=shape(x,d),r=resistance(x,d);
   float allow=ss(.194f,.013f,r);
   dune[i+j*nx]={base,base+r,allow,seed,0,0};
  }
 }
 void advance(){
  // The wind transports the same mixture over the crest in two gusts.
  float frame=ticks/float(substeps);
  ticks++;
  for(int i=7;i<nx-7;i++){
   float x=xcoord(i);
   float left=window(1,7,18,36,frame)*bell(x+.038f,.253f);
   float right=.81f*window(23,38,53,79,frame)*bell(x-.019f,.253f);
   int j=int(iy(crest(x)+.079f+.171f*abs(x)+.071f*noise(x*4,23)));
   if(j<1||j>ny-2)continue;
   float pulse=left+right;
   if(pulse<.00001f)continue;
   dune[i+j*nx].rolling+=seed*(1.041f*pulse*(.81f+.227f*noise(21*x,.18f*frame)));
  }
  for(int k=0;k<nx*ny;k++){
   const Cell& c=dune[k];
   level[k]=c.lip+mass(c.fixed)+mass(c.rolling);
   next[k]=0;momentum[k]=0;
  }
  for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){
   int k=j*nx+i;
   Cell& c=dune[k];float water=mass(c.rolling);
   if(water<.000000021f){
    c.fixed+=c.rolling;
    continue;
   }
   auto slope=[&](int a){return (level[k]-level[k+a])/pitch;};
   float slope0=slope(nx);
   float flat=(c.lip-dune[k+nx].lip)/pitch;
   float support=ss(.00036f,.0034f,water);
   float dynamic=mix(.618f,.384f,support);
   float excess=up(.63f*flat+.37f*slope0-dynamic);
   float take=.229f*ss(0,.096f,excess)*support*ss(.063f,.038f,water);
   // Erode the mobile fraction. The dark grains are denser and require
   // a more energetic flow for entrainment into the rolling layer.
   V lifted=c.fixed*V(take,take*(control?1.f:.071f),0);
   c.fixed-=lifted;c.rolling+=lifted;
   float settle=.00043f+.136f*ss(.23f,-.084f,.7f*flat+.3f*slope0)+.31f*(1-support);
   V quiet=c.rolling*V(settle,control?settle:min(.891f,settle+.0071f),0);
   c.fixed+=quiet;c.rolling-=quiet;
   float drift=(dune[k-1].lip-dune[k+1].lip)/pitch;
   float pressure=(slope(1)-slope(-1)-drift)/(1+5*water/pitch);
   float heading=.58f*c.cross+.42f*clip((drift+.81f*pressure)*.991f,-1,1);
   float turn=.861f*heading;
   float l=.062f+up(-turn),r=.062f+up(turn),centre=up(1-l-r);
   auto gate=[&](int u){
    return ss(-.71f,.318f,slope(u)) * dune[k+u].allow;
   };
   float a=l*gate(nx-1),b=centre*gate(nx),f=r*gate(nx+1);
   float edge=up(1-a-b-f);
   float el=edge*(.54f-.41f*heading)*gate(-1);
   float er=edge*(.54f+.41f*heading)*gate(1);
   float velocity=clip(.487f+.169f*(flat-.55f),.337f,.746f);
   auto send=[&](int off,float fraction,float cross){
    V parcel=c.rolling*fraction;
    next[k+off]+=parcel;
    momentum[k+off]+=mass(parcel)*cross;
   };
   send(nx-1,velocity*a,heading-.038f);
   send(nx,velocity*b,heading);
   send(nx+1,velocity*f,heading+.038f);
   send(-1,velocity*el,-.831f);
   send(1,velocity*er,.831f);
   send(0,up(1-velocity*(a+b+f+el+er)),heading);
  }
  for(int k=0;k<nx*ny;k++){
   Cell& c=dune[k];
   c.rolling=next[k];
   c.cross=momentum[k]/max(.0000001f,mass(c.rolling));
  }
 }
 void expose(){
  for(int k=0;k<nx*ny;k++){
   const Cell& c=dune[k];
   float black=ss(.153f,.379f,grade(c.fixed));
   float flux=mass(c.rolling);
   float y=mass(c.fixed)-mass(seed)+flux;
   mask[k]={y,black,ss(.00052f,.0084f,flux)};
  }
 }
 V grains(float x,float d)const{
  float u=ix(x),v=iy(d);
  if(u<0||u>=nx-1||v<0||v>=ny-1)return {};
  int i=u,j=v;
  const V *p=mask.data()+i+j*nx;
  return mix(mix(p[0],p[1],u-i),mix(p[nx],p[nx+1],u-i),v-j);
 }
 Mesh land;
 void drift(){
  land=rib;
  land.grid(FINE,460,412,[&](float u,float v){
   float x=(u-.5f)*7.48f;
   float d=v*6.68f-1.054f;
   x+=copysignf(2.1f*sq(up(abs(x)-2.171f)),x);
   d+=6.42f*sq(up(d-4.831f))-9.93f*sq(up(-d));
   V q=grains(x,d);
   float y=shape(x,d)+q.x;
   float r=.0062f*sin(.77f*x+1.24f*noise(2*x,2.98f*d)+39*d)*ss(.306f,1.61f,abs(x))*(1-.72f*q.y);
   y+=r;
   return Vertex{{x,y,-d},q};
  });
 }
 V sand(V p,V n,V view,V q,float lit,float t){
  float x=p.x,d=-p.z;
  float direct=up(dot(n,sun));
  float grain=noise(x*178.39f,d*192.11f);
  float lee=noise(x*6.91f,d*8.12f);
  float gust=fbm(x*3.47f,d*7.69f,4);
  float lamina=sin(21.36f*d+3.4f*x+1.1f*gust);
  float active=q.z;
  float ore=ss(.037f,.837f,q.y*(.98f+.121f*grain+.083f*lee))*(1-.049f*active);
  float streak=noise(x*69.52f,(d-5.23f*t)*6.79f)+.34f*noise(x*91.74f,(d-5.48f*t)*33.7f);
  float drag=active*(.23f*streak+.092f*grain);
  float detail=(.86f+.169f*grain+.113f*gust+.058f*lamina+.067f*lee+drag);
  V amber=mix(V(.871,.358,.121),V(.816,.271,.053),.5f+.41f*lee);
  V black=V(.015,.015,.017)*(.91f+.17f*lee);
  V sunbeam(4.26,2.83,1.73),twilight(.135,.039,.026);
  V diffuse=mix(amber*sunbeam,black*sunbeam,ore)*lit*direct;
  diffuse+=mix(twilight,V(.009,.007,.014),ore);
  float spec=powf(up(dot(reflect(view,n),sun)),19);
  float glimmer=p8(up(grain))*(.102f+.21f*ore+spec*.47f)*lit*.789f;
  float shear=ss(-.12f,.31f,noise(x*113.579f,(d-4.18f*t)*54.01f));
  V trail=V(.151,.092,.038)*active*(.176f+.179f*streak+.271f*shear);
  float flank=ss(.83f,.96f,abs(noise(x*76.91f,d*81.5f)));
  diffuse+=V(.123,.064,.033)*ore*flank*(.31f+lit);
  return diffuse*detail+V(1,.736,.351)*glimmer+trail;
 }
 V rock(Vertex v,V n,float vis){
  float strata=.38f+.527f*v.c.x;
  float veining=fbm3(v.p*V(28,34,24),4,.52f);
  float sheen=ss(.73f,.946f,strata+.153f*veining);
  float key=vis*up(dot(sun,n));
  V basalt=mix(V(.071,.042,.041),V(.273,.147,.086),sheen);
  return basalt*(V(.152,.181,.291)+V(3.76,2.41,1.32)*key)*(.847f+.227f*veining+.217f*v.c.y);
 }
 void spray(Frame& film,const Buffer& view,const Lens& l,float t)const{
  // Ballistic saltation between exposed patches of the rolling front.
  for(int n=0;n<9701;n++){
   RNG r{unsigned(18349*n+419)};
   float x=r.s()*1.17f;
   float d=r.r()*4.477f-.08f;
   float phase=frac(t*r.span(12.1f,21.6f)+r.r());
   float h=r.span(.004f,.057f);
   float weight=grains(x,d).z;
   if(n<1631){
    x=r.s()*1.43f;
    d=crest(x);
    h=r.span(.003f,.099f);
    weight=.337f+.48f*window(.002f,.09f,.37f,.57f,t);
   }
   if(weight<.027f)continue;
   x+=phase*r.span(-.04f,.057f);
   d+=phase*r.span(.051f,.176f);
   V p(x,shape(x,d)+grains(x,d).x+.004f+h*4*phase*(1-phase),-d);
   V u=l(p);
   if(u.z<=0||u.x<=0||u.y<=0||u.x>W||u.y>H)continue;
   if(view.at(u.x,u.y).z>u.z+.00031f)continue;
   float a=weight*ss(0,.132f,phase)*ss(1,.786f,phase);
   float s=u.z*l.f*r.span(.0032f,.0091f);
   V color=V(1.09,.412,.103)*(.413f+.481f*r.r());
   spot(film,u.x,u.y,s,color,a*.492f);
  }
 }
 void draw(int frame)override{
  while(ticks<frame*substeps)advance();
  expose();drift();
  float t=frame/143.f;
  float track=ss(.071f,1.073f,t);
  V mark(-.041f+.081f*t,-.771f-.799f*track,-1.181f-1.39f*track);
  V eye=mark+V(-2.949f+.941f*t,2.46f,-4.061f);
  Lens lens(eye,mark,W,H,.921f*W,unit(V(.386f,1,.028f)));
  Buffer z(W,H);z.paint(land,lens);
  Shadow light(sun,mark,8.66f,1438);
  light.paint(land,0,SHALE);
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   auto pix=z.at(i,j);
   if(pix.k<0){film(i,j)=V(.93,.417,.161);continue;}
   auto v=z.get(land,pix);
   V n=v.n,ray=unit(lens.ray(i,j));
   if(dot(n,ray)>0)n=-n;
   float key=light.test(v.p+n*.006f,1.82f,1.91f);
   if(land.t[pix.k].mat==SHALE){
    float y=v.p.y-shape(v.p.x,-v.p.z);
    film(i,j)=rock(v,n,key)*(.63f+.37f*ss(0,.062f,y));
   }
   else if(land.t[pix.k].mat==BACK){
    film(i,j)=V(.319,.112,.024)+V(.913,.422,.127)*up(dot(n,sun));
   }
   else {
    float base=0;
    for(auto b:teeth){
     float dx=(v.p.x-b.x)/b.a,dz=(v.p.z+b.d)/b.b;
     base=max(base,ss(2.19f,.742f,dx*dx+dz*dz));
    }
    film(i,j)=sand(v.p,n,ray,v.c,key,t)*(1-.583f*base);
   }
  }
  spray(film,z,lens,t);
  Frame b=film;b.blur(max(1,W/440),2);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float focus=ss(.139f,.082f,z.at(i,j).z);
   film(i,j)=mix(film(i,j),b(i,j),focus*.943f);
  }
  print(film,.087f,.526f,1.039f,.012f,371);
 }
};
