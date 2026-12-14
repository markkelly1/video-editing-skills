// A moving storm at the Anderson well. Sky coordinates are in kilometres.
struct Shelf:Study{
 enum {SOIL,HEATH,ROOF,RED,WOOD,GLASS,STEEL,HAWTHORN,WIRE};
 struct Cell{
  float d=0;V l{};
 };
 struct Charge{
  vector<std::pair<V,V>> links;
  void bolt(V a,V b,V c,V d,V e){
   links.insert(links.end(),{{a,b},{b,c},{c,d},{b,e}});
  }
  V closest(V p)const{
   float minimum=1.e6f;V hit;
   for(auto [a,b]:links){
    V q=b-a;V k=a+q*sat(dot(p-a,q)/norm2(q));
    if(norm2(k-p)<minimum){minimum=norm2(k-p);hit=k;}
   }
   return hit;
  }
 };
 static constexpr int nx=256,ny=112,nz=106;
 static constexpr float x0=-4.42f,y0=.02f,z0=1.91f,dx=.034f,dy=.033f,dz=.036f;
 static constexpr int slice=nx*ny;
 struct Voxel{float density,ambient,sky;V flux;};
 vector<Voxel> cloud;
 vector<Cell> volume;
 V point(int x,int y,int z)const{return {x0+dx*x,y0+dy*y,z0+dz*z};}
 V index(V p)const{return {(p.x-x0)/dx,(p.y-y0)/dy,(p.z-z0)/dz};}
 float raw(V p)const{
  V q=index(p);
  int x=std::clamp(int(q.x+.5f),0,nx-1),y=std::clamp(int(q.y+.5f),0,ny-1),z=std::clamp(int(q.z+.5f),0,nz-1);
  return cloud[x+y*nx+z*slice].density;
 }
 // A hooked arcus, trailing shelf, rain core and cauliflower bulges.
 float shape(V p){
  float x=p.x,y=p.y,z=p.z;
  float curl=.438f+.081f*sin(x*1.41f+1.08f)-.075f*noise(x*1.38f,11)+.057f*sin(3.71f*x+.9f)+.032f*noise(4*x,6);
  float front=2.582f+.151f*sin(x*1.26f)+.073f*sq(x);
  float bank=y-curl;
  float roll=1.02f-sqrt(sq((bank-.071f)/.199f)+sq((z-front+.078f*sin(14*bank))/.386f));
  float foot=1.02f-sqrt(sq((bank+.084f)/.102f)+sq((z-front-.118f)/.236f));
  float anvil=1.21f-sqrt(sq((bank-.338f-.184f*(z-front))/.412f)+sq((z-3.721f)/1.11f));
  float tower=-12;
  auto lobe=[&](V c,V scale){tower=smoother(tower,1.f-length((p-c)/scale),.17f);};
  lobe(V(-.87,1.36,3.93),V(1.24,.83,1.01));
  lobe(V(-.17,1.41,4.01),V(1.08,1.13,.82));
  lobe(V(.33,1.91,4.06),V(.854,.979,.91));
  lobe(V(1.128,1.52,4.13),V(.839,.99,1.04));
  lobe(V(1.537,1.17,3.719),V(.61,.69,.77));
  lobe(V(2.31,1.06,4.08),V(.83,.692,.846));
  lobe(V(-1.24,1.526,3.92),V(.592,.764,.73));
  float roll2=1.15f-sqrt(sq((bank-.119f+.076f*sin(5*x+1.4f))/.108f)+sq((z-front+.303f)/.197f));
  float cell=max(max(roll,foot),roll2);
  if(max(cell,max(tower,anvil))<-.644f)return 0;
  V q=p*V(2.251f,3.57f,2.576f);
  float n=noise3(q);
  q+=V(.627f,.299f,.318f)*n;
  float boil=fbm3(q*1.894f,4,.578f);
  float scallop=.311f-abs(noise3(q*3.511f));
  float edge=.192f*n+.321f*boil+.322f*scallop;
  float high=ss(-.051,.37,max(tower,anvil*.57f)+edge);
  float low=ss(-.19,.392,cell+edge);
  return (high*(.847f+.214f*n)+low*(1.42f+.53f*boil))*ss(.04,.184,y)*ss(1.93f,2.33f,z)*ss(5.682f,5.01f,z);
 }
 void buildCloud(){
  Charge ch[3];
  ch[0].bolt({-1.33,1.32,3.53},{-1.08,1.53,3.428},{-.83,1.31,3.417},{-.67,.813,3.228},{-.886,1.806,3.54});
  ch[1].bolt({-.52,1.54,3.784},{-.187,1.29,3.364},{.39,1.43,3.352},{.673,1.721,3.69},{-.112,.921,3.19});
  ch[2].bolt({.62,1.71,3.93},{.91,1.286,3.431},{1.27,1.147,3.22},{1.56,1.25,3.271},{1.02,.703,3.06});
  for(int z=0;z<nz;z++)for(int y=0;y<ny;y++)for(int x=0;x<nx;x++)cloud[x+y*nx+z*slice].density=shape(point(x,y,z));
  for(int z=0;z<nz;z++)for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
   auto& p=cloud[x+y*nx+z*slice];
   if(p.density<.0001f)continue;
   V pos=point(x,y,z);
   float dusk=0,zenith=0;
   for(int i=0;i<13;i++){
    float d=.047f*i+.0091f*i*i;
    zenith+=raw(pos+V(-.421f,.713f,-.55f)*d)*(.047f+.0182f*i);
    dusk+=raw(pos+V(-.711f,-.072f,.647f)*d)*(.047f+.0182f*i);
   }
   p.ambient=expf(-5.81f*dusk);p.sky=expf(-6.43f*zenith);
   for(int j=0;j<3;j++){
    V light=ch[j].closest(pos);
    V diff=light-pos;
    float r=length(diff);
    float opacity=0;
    for(int i=0;i<9;i++)opacity+=raw(pos+diff*((i+.5f)/9));
    float path=r*opacity/9;
    // Integrated extinction through the cloud between the charge
    // and this voxel. The control keeps the same viewer attenuation.
    V band=j==0?X:j==1?Y:Z;
    p.flux+=band*((control?1.f:expf(-8.63f*path))/(.033f+r*r));
   }
  }
 }
 struct Current{
  V signal;
  float strength;
  Current(float f){
   auto rise=[&](float peak,float level,float up,float down){return level*bell(f-peak,f<peak?up:down);};
   signal.x=rise(24,1.07f,1.36f,3.17f)+rise(29,.234f,1.33f,3.75f)+rise(60,.85f,2.21f,3.7f)+rise(112,.33f,2.32f,9.36f);
   signal.y=rise(65,1.731f,1.57f,3.31f)+rise(75,.516f,2.144f,5.13f)+rise(107,.825f,2.27f,3.19f);
   signal.z=rise(69,1.51f,1.779f,5.43f)+rise(77,1.126f,1.527f,7.92f)+rise(103,.497f,2.396f,4.55f);
   strength=signal.x+signal.y+signal.z;
  }
 };
 void illuminate(Current flow){
  V moon(.025,.039,.083);
  for(int k=0;k<(int)cloud.size();k++){
   const auto& p=cloud[k];
   if(p.density<.0001f)continue;
   float u=float(k%nx)/nx,v=float((k/nx)%ny)/ny;
   float sunlight=1.097f-1.052f*u;
   float sky=.194f+1.738f*v;
   float base=1-.474f*sat(p.density);
   float iodine=dot(p.flux,flow.signal);
   V c=moon*(sky*base+1.01f*p.sky)+V(1.14,.294,.138)*(sunlight*p.ambient*base);
   c+=V(.463,.561,1.25)*iodine*.617f;
   volume[k]={p.density,c};
  }
 }
 static Cell lerp(Cell a,Cell b,float t){return {mix(a.d,b.d,t),mix(a.l,b.l,t)};}
 Cell sample(float x,float y,int z)const{
  if(x<0||x>=nx-1||y<0||y>=ny-1)return {};
  int i=int(x)+int(y)*nx+z*slice;
  const auto *p=&volume[i];
  return lerp(lerp(p[0],p[1],frac(x)),lerp(p[nx],p[nx+1],frac(x)),frac(y));
 }
 struct Fog{V c;float t;};
 Fog march(float u,float v,float t)const{
  float transmission=1;V accum;
  float xwind=(t-.5f)*.638f;
  float zwind=.413f*t;
  if(v<=.011f)return {V(),1};
  float push=.497f*noise(62*u+shift(t),44*v-2*t);
  float wrinkle=.392f*noise(131*u-31*t,169*v+6*t);
  for(int z=0;z<nz;z++){
   float r=z0+z*dz-zwind;
   float x=u*r-xwind,y=v*r;
   float shear=.344f*ss(.4f,1.9f,y);
   float dx0=(x-shear*t-x0)/dx,dy0=(y+-.012f*t-y0)/dy;
   float chop=0;
   float vort=push+wrinkle+chop*.536f;
   Cell a=sample(dx0+vort,dy0+.61f*vort,z);
   if(a.d<.001f)continue;
   float differential=1-expf(-a.d*dz*6.28f*(1+.26f*vort));
   accum+=a.l*(transmission*differential);
   transmission*=1-differential;
   if(transmission<.0016f)break;
  }
  return {accum,transmission};
 }
 static float shift(float t){return -7.93f*t;}
 // The receding fence, wheel and tank are in metres.
 Mesh farm;
 void prairie(){
  RNG rng{243};
  for(int b=0;b<2;b++){
   V o(34+12*b,0,158+24*b);
   V paint=mix(V(.068,.016,.008),V(.213,.043,.024),.44f*b);
   int n=b==0?16:13;
   auto wall=[&](V a,V d,V v,V c){
    farm.grid(RED,5,4,[&](float u,float w){return Vertex{o+a+d*u+v*w,c,V(u,w,b)};});
   };
   wall({-7,0,0},{14,0,0},{0,4,0},paint);
   wall({-7,0,0},{0,0,12},{0,4,0},paint*.72f);
   wall({-7,4,-1},{14,0,0},{0,3,6},V(.057,.063,.076));
   for(int s:{-1,1}){
    farm.grid(RED,4,5,[&](float u,float w){
     return Vertex{o+V(s*7,4+3*w,6+6*(2*u-1)*(1-w)),paint};
    });
   }
   for(int j=0;j<4;j++){
    V p=o+V(-5+3*j,2.1f,-.042f);farm.oval(GLASS,p,{.371,.525,.038},V(.796,.235,.033),{},12);
   }
  }
  V steel(.014,.018,.022),pole(19.6f,0,60.8f);
  for(float side:{-1.f,1.f})for(float k:{-1.f,1.f}){
   auto corner=[&](float u){return pole+V(side*(1.33f-1.1f*u),9.77f*u,k*(1.33f-1.1f*u));};
   farm.strut(STEEL,corner(0),corner(1),.065f,.042f,steel);
   for(int j=0;j<6;j++){
    float a=float(j)/6,b=a+1.f/6;
    V p=corner(a),q=corner(b);
    farm.strut(STEEL,p,q-X*2*side*(1.33f-1.10f*b),.031f,.029f,steel);
    farm.strut(STEEL,p,p-Z*2*k*(1.33f-1.10f*a),.041f,.039f,steel);
   }
  }
  farm.strut(STEEL,pole+Y*8.937f,pole+Y*10.44f,.082f,.11f,steel);
  farm.strut(STEEL,pole+Y*10.27f,pole+Y*10.27f+V(2.133f,.31f,1),.058f,.031f,steel);
  farm.grid(WIRE,3,4,[&](float u,float v){return Vertex{pole+V(1.73f+u*1.697f,10.347f+(.503f+u)*(v-.44f),.798f+u),V(.037,.012,.009)};});
  for(int j=-148;j<=148;j++){
   float x=2.21f*j,z=rng.span(196,376),height=rng.span(.8f,6.9f)*ss(.8f,-.15f,noise(x*.059f,16));
   V trunk(x,.002,z);
   farm.strut(HAWTHORN,trunk,trunk+Y*height,.38f,.1f,V(.014,.014,.009),5);
   for(int k=0;k<5;k++)farm.oval(HAWTHORN,trunk+Y*height+rng.v()*height*.267f,V(.669,.497,.683)*height,V(.019,.026,.019),{},6);
  }
  auto fence=[](int j){return V(-7.93f+.673f*j,0,7.3f+2.5f*j);};
  for(int i=0;i<18;i++){
   V a=fence(i),b=fence(i+1);
   farm.strut(WOOD,a,a+V(.035,1.21,.063),.078f,.074f,V(.113,.057,.021),6);
   for(float k:{.42f,.774f,1.014f})farm.tube(WIRE,9,4,[&](float u){return mix(a,b,u)+Y*(k-.049f*sin(PI*u));},V(.041),.009f);
  }
 }
 void turbine(Mesh& m,float t){
  V steel(.053,.044,.031);
  V p(19.6,10.327,60.31);Axes a=ry(.325f)*rz(-2.13f*t-5.43f*t*t);
  auto ring=[&](float b,float z){return p+a*V(cos(b)*z,sin(b)*z,0);};
  for(int i=0;i<22;i++){
   float b=TAU*i/22;
   if(i%2==0)m.strut(STEEL,p,ring(b,2.131f),.023,.018,steel);
   m.grid(STEEL,5,8,[&](float u,float v){
    float phase=b+.227f*u+.079f*v;
    return Vertex{ring(phase,1.08f+v*1.131f)-a*Z*(.193f*u),V(.184,.159,.148),{u,v,0}};
   });
  }
  m.tube(STEEL,89,5,[&](float u){return ring(u*TAU,1.123f);},steel,.029);
  m.tube(STEEL,89,4,[&](float u){return ring(u*TAU,1.974f);},steel,.018);
  m.oval(STEEL,p,.227f,steel,{},16);
  RNG r{538};
  for(int i=0;i<9827;i++){
   V p(r.s()*13,-.026,r.span(5.41,28.11));
   float gust=noise(p.x*.41f-5.61f*t,p.z*.38f);
   float lean=.42f+gust*.41f+.343f*t;
   float w=r.span(.101,.632);
   V q=p+V(w*(lean+r.s()*.236f),w*(1-.283f*lean),r.s()*.137f);
   V straw=mix(V(.151,.069,.004),V(.373,.197,.057),r.r());
   m.strut(HEATH,p,q,.016f,.0033f,straw,3);
   if(i%6==0)m.strut(HEATH,q,q+V(.104f*lean,.064,0),.021f,.009f,straw,4);
  }
 }
 Shelf(int w,int h):Study(w,h),cloud(slice*nz),volume(slice*nz){buildCloud();prairie();}
 V sky(float u,float v,float t,Current c){
  float horizon=ss(.22f,-.007f,v);
  V color=mix(V(.062,.104,.248),V(1.529,.296,.092),horizon*horizon*ss(.49,-.42,u));
  float disc=sq(u+.387f)+sq(v-.019f);
  color+=V(1,.311,.051)*(.002f/(disc+.00089f)+3*ss(.000239f,.000113f,disc));
  float thin=ss(-.41,.29,fbm(8*u-2.238f*t,49*v,4));
  color=mix(color,V(.218,.103,.192),thin*.39f);
  float rain=ss(-.059,.238,noise(16*u-3*t,3*v)+.39f*noise(84*u-13*v+5.4f*t,5*v))*ss(.162,.008,v);
  float strand=fbm(21*u+3.93f*v-3*t,4*v-t,3);
  float veil=ss(.178,.339,u+.068f*strand)*ss(.44,.046,v);
  color=mix(color,V(.059,.064,.103),sat(.224f*rain+.77f*veil));
  color+=V(.067,.074,.106)*veil*c.strength;
  return color;
 }
 void draw(int frame)override{
  float t=frame/143.f;
  Current electricity(frame);illuminate(electricity);
  int w=W*2,h=H*2;float f=.842f*w;
  Lens l({0,1.364,0},{0,1.364,1},w,h,f);l.cy=.814f*h;
  Mesh scene=farm;turbine(scene,t);
  Buffer z(w,h);z.paint(scene,l);
  int nx1=int(W*.665f),ny1=int(H*.621f);
  Frame air(nx1,ny1),trans(nx1,ny1);
  for(int y=0;y<ny1;y++)for(int x=0;x<nx1;x++){
   V d=l.ray((x+.5f)*w/nx1-.5f,(y+.5f)*h/ny1-.5f);
   auto m=march(d.x,d.y,t);air(x,y)=m.c;trans(x,y)=m.t;
  }
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float px=(i+.5f)*nx1/W-.5f,py=(j+.5f)*ny1/H-.5f;
   V ray=l.ray(i*2+.5f,j*2+.5f);
   V background;
   if(ray.y>0)background=sky(ray.x,ray.y,t,electricity)*trans.sample(px,py)+air.sample(px,py);
   else{
    float d=-1.364f/ray.y;
    V p=ray*d;
    float tone=fbm(p.x*.687f,p.z*1.134f,4);
    background=V(.042,.017,.005)*(.86f+.49f*tone)+V(.025,.029,.061)*electricity.strength*.419f;
    background=mix(background,V(.149,.059,.048),ss(29,200,d));
   }
   V color;
   for(int k=0;k<4;k++){
    Sample s=z.at(2*i+(k&1),2*j+(k>>1));
    if(s.k<0){color+=background;continue;}
    auto b=z.get(scene,s);int mat=scene.t[s.k].mat;
    V n=b.n;if(dot(n,ray)>0)n=-n;
    float light=up(dot(n,unit(V(-.42,.161,.97))));
    V c=b.c*(V(.056,.082,.16)+V(2.11,.359,.116)*light+V(.29,.431,.906)*electricity.strength*(.261f+.633f*up(n.y)));
    if(mat==GLASS)c=V(4.4,.958,.067);
    color+=mix(c,V(.097,.044,.046),ss(12,321,b.p.z)*.286f);
   }
   film(i,j)=color*.25f;
  }
  print(film,.11,.633,1.04f,.014,15);
 }
};
