// Fracture at the lip of a wind slab, viewed from the runout.
struct Crown:Study{
 enum {RIDGE,HOAR,SKIN,FACE,CHUNK};
 static constexpr int count=18,rows=5,sx=22,sd=18;
 static constexpr float slope=.46f;
 V sun=unit(V(-.942f,.482f,.13f));
 array<float,count+1> side{};
 array<float,rows+1> row{};
 struct Shard {
  float release;
  V pivot,slide;
  Axes tilt;
  float elapse,shift;
  V apply(V p)const{return pivot+slide+tilt*(p-pivot);}
 };
 struct Particle { V p;float scale,density;V tint;};
 vector<Particle> dust;
 Mesh hill;
 float ice(float x,float z)const{
  float h=slope*min(4.63f,z);
  return h+.19f*noise(.277f*x,.138f*z)+.23f*noise(x*.118f,z*.107f);
 }
 float wind(float x,float z)const{
  return 4.07f+.523f*sin(.253f*x+.4f)+.232f*noise(.261f*x,.194f*z)+.138f*fbm(x*.195f+14,z*.497f,4,.41f);
 }
 float top(float x,float z)const{return ice(x,z)+wind(x,z);}
 static float crack(float x){
  float chevron=.79f*sin(x*.411f)+.54f*sin(x*.87f-.52f);
  return 1.47f+x*.128f+chevron+.482f*fbm(x*.763f,21,4,.514f);
 }
 static float onset(float x){
  return 24.3f+2.609f*abs(x+10.f)+3.61f*noise(x*.398f+12,9);
 }
 // A single hexahedral atlas, with exactly shared fracture faces.
 // Across-thickness warping makes the seams fork into the bed.
 static float course(float s,const auto& knots){
  int k=std::clamp(int(s),0,int(knots.size())-2);
  return mix(knots[k],knots[k+1],s-k);
 }
 V block(float u,float v,float depth)const{
  float x=course(u,side),d=course(v,row);
  float warp=ss(.03f,2.3f,d);
  float xe=x+.39f*noise(.381f*x,.543f*d)+.118f*noise(x*1.34f,d*1.64f)+warp*(.818f*sin(.223f*x+1.02f*d)+1.06f*noise(.217f*x,.291f*d));
  float z=crack(xe)-d+(1.37f*noise(xe*.36f,1.51f+d*.31f)+.28f*noise(xe*.993f,d*1.19f))*sat(d*.397f);
  float w=depth*wind(xe,z);
  float y=top(xe,z)-w;
  if(depth>.00001f){
   float q=ss(0,.647f,w);
   xe+=q*(.23f*noise(.743f*d+.338f*w,xe)+.088f*noise(3.52f*w,3.1f*xe));
   z+=q*(.225f*noise(xe*.92f,w*.47f)+.163f*fbm(xe*1.67f,w*1.61f,3));
  }
  return {xe,y,z};
 }
 V normal(V p)const{
  float d=.046f;
  float x=top(p.x-d,p.z)-top(p.x+d,p.z),z=top(p.x,p.z-d)-top(p.x,p.z+d);
  return unit(V(x,2*d,z));
 }
 Shard release(int a,int b,float frame)const{
  V p=block(a+.5f,b+.5f,.5f);
  float at=onset(p.x)-b*7.11f+2.79f*noise(3*a+1,41+b);
  float dt=up(frame-at)/24;
  float sa=randf(a*35+b*7),sign=2*randf(a*15+b*4+9)-1;
  float d=(1.351f+.194f*b+.073f*sa)*dt*dt;
  float separation=ss(0,1.6f,dt);
  V shift((sign*.361f+.114f*p.x)*separation-.119f*d, -slope*d-.216f*ss(0,.347f,dt)+.171f*separation*sin(9.1f*dt+sa),-d);
  Axes axis=rx((.211f*sin(3*dt+sa)+.019f*d)*separation)*ry(sign*.223f*separation)*rz(sign*.171f*separation);
  return {at,p,shift,axis,dt,d};
 }
 void mountains(){
  for(int k=0;k<2;k++)hill.grid(RIDGE,488,102,[&](float u,float v){
   float x=(u-.5f)*357,z=69+87*v+126*k;
   float r=fbm(.058f*x,z*.046f,5);
   float edge=13*abs(r)+26*noise(.0189f*x+31,.0143f*z)-13*abs(noise(x*.031f,z*.033f));
   float y=-38+(.52f+.168f*k)*(z-68-126*k)+ss(.007f,1,v)*edge;
   return Vertex{{x,y,z},{k+1.f,0,0}};
  });
  hill.grid(HOAR,178,123,[&](float u,float v){
   float x=66*(u-.5f),z=-27+v*38;
   float depth=ice(x,z)-.31f+.089f*fbm(.72f*x,.113f*z,3)+.026f*noise(3.19f*x,z*.376f);
   V p(x,depth,z);
   return Vertex{p,V(1),p};
  });
  hill.grid(SKIN,count*sx,48,[&](float u,float v){
   V p=block(u*count,0,0);p.z+=v*14;
   p.y=top(p.x,p.z);
   return Vertex{p,p,{},normal(p)};
  });
  hill.grid(FACE,count*sx,35,[&](float u,float v){
   V p=block(u*count,0,v);
   if(v>.999f)p.y-=.81f;
   return Vertex{p,p,{v,1,0}};
  });
 }
 void snow(Mesh& m,int a,int b,float frame){
  Shard q=release(a,b,frame);
  if(q.shift>24+q.pivot.z)return;
  auto part=[&](float u,float v,float d,bool surface){
   V p=block(a+u,b+v,d);
   return Vertex{q.apply(p),p,{d,ss(0,.183f,q.elapse),0},surface?q.tilt*normal(p):V()};
  };
  m.grid(SKIN,sx,sd,[&](float u,float v){return part(u,v,0,true);});
  int nd=13;
  for(float edge:{0.f,1.f}){
   m.grid(FACE,sx,nd,[&](float u,float d){return part(u,edge,d,false);});
   m.grid(FACE,sd,nd,[&](float v,float d){return part(edge,v,d,false);});
  }
  m.grid(FACE,sx,sd,[&](float u,float v){return part(u,v,1,false);});
 }
 void debris(Mesh& m,float frame){
  RNG r{81191};
  for(int a=0;a<count;a++){
   Shard q=release(a,0,frame);
   if(q.elapse<=0)continue;
   RNG g{unsigned(4122*a+199)};
   // Fragments left stranded on the crushed basal layer.
   for(int k=0;k<68;k++){
    RNG h{unsigned(17723*a+89*k+121)};
    V p=block(a+h.r(),0,1);
    float run=h.r(),d=.14f+sq(run)*4.38f;
    float open=ss(d+.47f,d+.68f,q.shift);
    if(open<.001f)continue;
    p.z-=d;
    p.x+=h.s()*.32f;
    p.y=ice(p.x,p.z)-.23f;
    float size=open*(.057f+.631f*p4(h.r()))*(1-.44f*run);
    float angle=h.s()*PI;
    V s(size*h.span(.46f,1.31f),size*h.span(.36f,1.61f),size*h.span(.71f,1.13f));
    Axes axis=ry(angle)*rz(angle+.42f);
    m.globe(CHUNK,7,4,[&](V a,float u,float v){
     V d=V(sp(a.x,.63f),sp(a.y,.691f),sp(a.z,.571f));
     return Vertex{p+axis*(d*s*(1+.26f*noise(u*4+angle,v*5))),p,{.7f,1,0}};
    });
   }
   // Fragments are peeled away from the lip in staggered groups.
   for(int j=0;j<35;j++){
    float u=g.r(),depth=g.span(.02f,.93f);
    V p=block(a+u,0,depth);
    float dt=q.elapse-.23f-.91f*g.r();
    V speed(g.s()*.97f,g.span(.39f,2.16f),-g.span(.37f,2.11f));
    float s=g.span(.073f,.287f),phase=g.s()*14;
    if(dt<=0||dt>3.62f)continue;
    float ht=p.y+speed.y*dt-4.905f*sq(dt);
    p+=speed*dt;
    p.z-=.706f*dt*dt;
    float floor=ice(p.x,p.z);
    if(ht<floor)p.z-=up(floor-ht)*.398f;
    p.y=max(ht,ice(p.x,p.z)+s-.22f+.42f*abs(sin(7*dt))*expf(-.77f*dt));
    Axes axis=ry(phase*dt)*rx(phase*.41f*dt)*rz(3*dt);
    m.globe(CHUNK,6,4,[&](V a,float u,float v){
     V d=a*V(.693f,.56f,1)*s;
     return Vertex{p+axis*(d*(1+.31f*noise(u*3+phase,v*5))),p,{depth,1,0}};
    });
   }
  }
  // Each rolling tuft represents a short section of suspended powder.
  for(int a=0;a<count;a++)for(int b=0;b<3;b++){
   Shard q=release(a,b,frame);
   RNG g{unsigned(12353*a+9982*b+633)};
   for(int n=0;n<54;n++){
    g.state=unsigned(12353*a+9982*b+94*n+633);
    V p=block(a+g.r(),b+g.r()*.67f,g.span(.28f,1));
    float delay=g.r()*1.86f,dt=q.elapse-delay;
    if(dt<0||dt>3.24f)continue;
    p.z-=.99f*delay*delay+dt*g.span(1.034f,3.21f)+dt*dt*.841f;
    p.x+=g.s()*dt*.957f+dt*.863f;
    float vertical=g.r();
    p.y=ice(p.x,p.z)+(.391f+vertical*1.57f)*sqrt(dt)+.642f*noise(p.x,dt);
    float size=(.171f+sqrt(dt)*.671f)*g.span(.628f,1.54f);
    float alpha=window(0,.338f,1.39f,3.24f,dt);
    dust.push_back({p,size,.199f*alpha,V(.83f,.931f,1.14f)*(.61f+.94f*vertical)});
   }
  }
  for(int a=0;a<count;a++){
   auto q=release(a,0,frame);
   for(int i=0;i<92;i++){
    RNG g{unsigned(1171*a+6113*i+77)};
    float dt=q.elapse-g.span(.22f,1.197f);
    if(dt<0||dt>2.83f)continue;
    V p=block(a+g.r(),0,g.span(.011f,.268f));
    float blend=g.r();
    p.x+=g.s()*dt*.619f+.477f*dt;
    p.z-=.121f+dt*g.span(.386f,2.69f)+dt*dt*.431f;
    p.y+=dt*(1.16f*blend+.417f)-sq(dt)*g.span(.929f,2.08f);
    p.y=max(ice(p.x,p.z)+blend*.697f,p.y);
    float size=g.span(.18f,.371f)+sqrt(dt)*g.span(.176f,.464f);
    float alpha=window(0,.179f,.46f,1.96f,dt);
    dust.push_back({p,size,.067f*alpha,V(1.13f,1.236f,1.472f)*(.63f+.76f*blend)});
   }
  }
  for(int n=0;n<1091;n++){
   float x=r.span(-26,13)+frame*.094f;
   float z=r.span(3.09,7.32);
   float phase=r.r()*2.1f+.0029f*frame;
   float lift=sq(r.r())*ss(-.45,.71,noise(x*.19f-frame*.028f,31));
   V p(x,top(x,z)+lift*(.69f+sin(PI*phase))*.736f,z);
   dust.push_back({p,.086f+.354f*r.r(),.082f*lift,V(1.933,1.82,1.694)});
  }
 }
 Crown(int w,int h):Study(w,h){
  RNG rng{389};
  for(int i=0;i<=count;i++)side[i]=(i-9)*2.93f+rng.s()*.944f;
  for(int i=1;i<=rows;i++)row[i]=row[i-1]+rng.span(3.54f,5.23f);
  mountains();
 }
 V material(int mat,Vertex v,V d,float vis)const{
  V n=v.n,p=v.p,q=v.c;
  if(dot(n,d)>0)n=-n;
  float dotSun=up(dot(n,sun));
  float l=vis*dotSun;
  if(mat==RIDGE){
   float cut=fbm3(p*.46f,4,.503f);
   float snow=ss(.29f,.796f,n.y+cut*.29f);
   V rock=mix(V(.071,.088,.14),V(.697,.804,.944),snow);
   V c=rock*(V(.189,.255,.451)+V(1.69,1.43,1.15)*dotSun);
   return mix(c,V(.137,.212,.393),.32f+.237f*q.x);
  }
  if(mat==HOAR){
   float scar=noise(p.x*6.42f,p.z*.762f)+.54f*noise(2.12f*p.x,.368f*p.z);
   float pit=fbm(p.x*1.54f,p.z*2.311f,4);
   V c=V(.061,.146,.253)*(.941f+.093f*scar+.161f*pit+.26f*up(n.y));
   c+=V(.867,.881,.973)*l*(.721f+.131f*scar+.207f*pit);
   return c;
  }
  // Source coordinates stay fixed as disconnected slabs turn in the air.
  float frost=noise(4.71f*q.x+q.z*.41f,q.z*7.63f)+.49f*noise(13.3f*q.z,17.8f*q.x);
  V skylight(.206,.342,.683),direct(2.13,1.828,1.497);
  if(mat==SKIN||control||(mat==FACE&&v.uv.x<.007f)){
   float ripple=noise(.481f*q.x+.176f*q.z,4.1f*q.z-.77f*q.x);
   float cord=.25f*frost+.38f*ripple+.71f*noise(.461f*q.x,.68f*q.z);
   l=sat(l+.189f*vis*cord);
   return skylight*(.604f+.416f*up(n.y)+.079f*cord)+direct*l+V(.02f,.025f,.047f)*frost;
  }
  float w=v.uv.x;
  float vein=fbm3(q*V(1.11f,3.6f,1.421f),3);
  float crystals=noise3(q*7.346f);
  float hydraulic=ss(.061f,.003f,abs(noise(q.x*1.195f,q.z*.56f+q.y*.49f)+vein*.044f));
  float layer=w+.024f*vein+.011f*crystals+.019f*noise(.761f*q.x,3.43f*q.y);
  float crust=ss(.162f,.024f,layer)+.302f*ss(.021f,.001f,abs(layer-.64f));
  float extinction=expf(-2.67f*layer);
  float angle=dotSun*.31f+.69f;
  float glint=up(-n.z)*.212f+up(n.y)*.54f;
  V blue=V(.003,.014,.044)+V(.005,.641,1.301)*angle*extinction;
  blue+=V(.016,.212,.313)*(glint+2.29f*l);
  float micro=noise3(q*V(11.91f,24.67f,9.347f))+.413f*noise3(q*V(27.3f,21.731f,28.136f));
  blue*=.84f+.216f*vein+.093f*crystals-.236f*hydraulic+.092f*micro;
  blue+=V(.093,.486,.701)*bell(layer-.186f,.137f)*(.62f+.36f*vein+.16f*micro);
  V white=skylight*(.557f+.23f*dotSun)+direct*l*.75f;
  if(mat==CHUNK)return mix(blue,white,.61f);
  return mix(blue,white,sat(crust))*(.49f+.51f*v.uv.y);
 }
 void mist(Frame& film,const Buffer& z,const Lens& l,float frame){
  Frame field(W,H),hue(W,H);
  for(auto &a:dust){
   V p=l(a.p);
   if(p.z<=0||p.z>.21f)continue;
   float r=a.scale*l.f*p.z;
   int left=max(0,int(p.x-r)),right=min(W-1,int(p.x+r)),top=max(0,int(p.y-r)),bottom=min(H-1,int(p.y+r));
   float feather=1.01f*sq(1/r);
   for(int j=top;j<=bottom;j++)for(int i=left;i<=right;i++){
    float mask=1-(sq(i-p.x)+sq(j-p.y))*feather;
    if(mask<=.001f)continue;
    float inverse=z.at(i,j).z;
    float extent=a.scale*sqrt(mask);
    float front=ss(-1,1,(p.z-inverse)/max(.000001f,p.z*inverse*extent));
    float density=mask*a.density*front;
    field(i,j)+=V(density,density/p.z,0);
    hue(i,j)+=a.tint*density;
   }
  }
  // Advect fine powder with the collapsing surface. Accumulating both
  // moments before shading leaves a single contiguous volume in overlap.
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V q=field(i,j);
   if(q.x<.0001f)continue;
   V d=l.ray(i,j);
   float t=frame/24;
   V r=l.pos+d*mix(1.61f-l.pos.z,q.y/q.x,.197f)+V(-.64f*t,1.37f*t,1.93f*t);
   float billow=fbm3(r*V(2.69f,1.58f,2.11f),4,.57f);
   float mist=ss(-.432f,.466f,billow);
   float grit=noise3(r*19.17f);
   float thick=q.x*max(.02f,.54f+.67f*billow+.237f*grit+.48f*mist);
   V tint=hue(i,j)/q.x;
   film(i,j)=mix(film(i,j),tint*(.873f+.114f*grit+.183f*mist),1-expf(-thick));
  }
 }
 // Directional shelter at points where the broken slabs meet.
 float cavity(const Buffer& z,const Lens& l,int i,int j,V p,V n)const{
  float dark=0;
  float r=.041f*W;
  for(V a:taps){
   int x=int(i+a.x*r*(.06f+norm2(a))+.5f),y=int(j+a.y*r*(.06f+norm2(a))+.5f);
   float d=z.at(x,y).z;
   if(!d)continue;
   V w=l.pos+l.ray(x,y)/d-p;
   float s=norm2(w);
   dark+=up(dot(n,w)-.023f)*(1/(1+.8f*s))/sqrt(s+.005f);
  }
  return clip(1-dark*.159f,.25f,1);
 }
 void draw(int frame)override{
  float t=frame/143.f;
  V eye(11.13f-6.61f*t,6.077f+.904f*t,-25.6f+2.03f*t);
  Lens l(eye,V(-2.58f+4.29f*t,2.831f-.18f*t,.712f),W,H,.941f*W);
  Mesh m=hill;
  dust.clear();
  for(int a=0;a<count;a++)for(int b=0;b<rows;b++)snow(m,a,b,frame);
  debris(m,frame);
  Buffer z(W,H);z.paint(m,l);
  Shadow key(sun,V(0,1,0),45,1168);
  key.paint(m,HOAR);
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V d=unit(l.ray(i,j));
   Sample s=z.at(i,j);
   if(s.k<0){
    float cirrus=fbm(5*d.x-.43f*t,21*d.y,4);
    film(i,j)=mix(V(.266,.417,.785),V(.006,.021,.087),ss(-.037,.166,d.y+.016f*cirrus));
    continue;
   }
   auto v=z.get(m,s);
   int mat=m.t[s.k].mat;
   float vis=mat==RIDGE?1:key.test(v.p+v.n*copysignf(.043f,-dot(v.n,d)),1.63f,1.73f);
   float occl=mat==RIDGE?1:cavity(z,l,i,j,v.p,dot(v.n,d)>0?-v.n:v.n);
   film(i,j)=material(mat,v,d,vis)*occl;
  }
  mist(film,z,l,frame);
  print(film,.061f,.393f,.948f,.008,95);
 }
};
