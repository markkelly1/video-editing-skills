#include "mass.hpp"
// The heeling body and the independently rising sea share Berg::surge.
// Ice is sampled in material coordinates, including on the reflected rays.
struct Under:Study{
 enum {ICE,SEA,ROCK,SPLINTER};
 V sun=unit(V(.741f,.442f,.381f));
 Berg rigid;
 Berg::Pose pose;
 Mesh cold,land;
 float sec=0,t=0;
 int frame=0;
 struct Ripple{float x,z,amp;};
 struct Edge{float range=14,energy=0;};
 static constexpr int side=161;
 vector<Edge> shore;
 V site(V p,int i)const{return rigid.poses[i].spin(p-rigid.centre)+Y*rigid.poses[i].y;}
 float pockets(float a,float y)const{
  float x=36*(a/TAU),v=y*2.93f;
  x+=.19f*noise(cos(a)*5,v*.64f);v+=.071f*noise(sin(a)*2,v);
  float r=0;
  int row=floorf(v);
  for(int j=row-1;j<=row+1;j++){
   float pa=(j&1)*.56f;
   int col=floorf(x-pa);
   for(int i=col-1;i<=col+1;i++){
    int k=(i+72)%36+(j+90)*36;
    float u=i+pa+randf(k+153)*.47f+.13f,w=j+.151f+randf(k*21+7)*.536f;
    float d=sq((x-u)/.679f)+sq((v-w)/.516f);
    r=max(r,ss(1.04f,0,d)*(.29f+.81f*randf(k+434)));
   }
  }
  return r;
 }
 void body(){
  cold.grid(ICE,324,184,[&](float u,float v){
   float a=u*TAU;
   V p=Berg::shape(v,a);
   float depth=rigid.waterline-p.y;
   float polished=ss(-.032f,.439f,depth);
   float bowls=pockets(a,p.y);
   float gouge=polished*bowls*ss(0,.08f,v);
   V normal=unit(V(cos(a),.379f*(2*v-1),.716f*sin(a)));
   float nick=powf(1-sat(abs(noise3(p*V(3.749f,.926f,4.117f)))),11);
   p-=normal*(.134f*gouge+.065f*nick*ss(0,.1f,v)*ss(1,.87f,v));
   return Vertex{p,p,{gouge,depth,nick}};
  },true);
  // A distant broken ridge across the sound.
  for(int i=0;i<2;i++){
   land.grid(ROCK,672,94,[&](float u,float v){
    float x=(u-.5f)*137,z=37+v*33+27*i;
    float shoulders=1-ss(0,.71f,abs(x/z+.023f));
    float noise=fbm(x*.237f+41,z*.29f,4);
    float ridge=abs(fbm(x*.041f,z*.067f,5))+.36f*abs(fbm(x*.191f+7,z*.137f,4));
    float y=-3.9f+v*(4.93f+i*1.56f+5.31f*ridge-2.72f*shoulders+1.871f*noise);
    return Vertex{{x,y,z},{noise,ridge,float(i)}};
   });
  }
  RNG rng{456};
  for(int i=0;i<213;i++){
   V p(rng.s()*41,-.092f,rng.span(14.8f,38.6f));
   float k=.044f+sq(rng.r())*.523f;
   land.globe(SPLINTER,9,5,[&](V q,float u,float v){
    return Vertex{p+q*V(1.78f,.732f,1.81f)*k*(1+.37f*noise(u*5+11,v*3))};
   });
  }
 }
 float ocean(float x,float z,float s)const{
  float u=.671f*s;
  float chop=.058f*sin(2.84f*x+2.67f*z-3.7f*s)+.037f*sin(1.67f*x-4.14f*z+4.43f*s)+.0189f*sin(5.6f*x-8.17f*z+5.63f*s);
  float field=Berg::surge(s)+x*Berg::swell(s);
  float tide=mix(.183f*sin(1.29f*z+.41f*x+1.917f*s),field,ss(5.44f,2.23f,sqrt(x*x+z*z)));
  return tide+(.68f+.42f*noise(x*.83f+u,z*.77f))*chop;
 }
 Edge boundary(float x,float z)const{
  float u=(x+6)*((side-1)/12.f),v=(z+6)*((side-1)/12.f);
  if(u<0||v<0||u>=side-1||v>=side-1)return {};
  auto *p=&shore[int(u)+side*int(v)];
  auto interpolate=[](Edge a,Edge b,float f){return Edge{mix(a.range,b.range,f),mix(a.energy,b.energy,f)};};
  return interpolate(interpolate(p[0],p[1],frac(u)),interpolate(p[side],p[side+1],frac(u)),frac(v));
 }
 // An unsigned distance field centred on the evolving waterline. Use actual
 // velocity at contact to radiate wakes and propel the spray.
 void shoreline(const Mesh& m){
  std::fill(shore.begin(),shore.end(),Edge{});
  for(auto &v:m.v){
   V p=v.p;
   float h=p.y-ocean(p.x,p.z,sec);
   if(abs(h)>.073f)continue;
   float speed=abs(pose.heave-p.x*pose.omega);
   int i=int((p.x+6)*(side-1)/12+.5f),j=int((p.z+6)*(side-1)/12+.5f);
   if(i<=0||j<=0||i>=side-1||j>=side-1)continue;
   auto& k=shore[i+j*side];k={.0f,max(k.energy,speed)};
  }
  for(int s:{1,-1})for(int j=1;j<side-1;j++)for(int i=1;i<side-1;i++){
   int k=s>0?i+j*side:side*side-1-i-j*side;
   auto step=[&](int b,float d){
    if(shore[b].range+d<shore[k].range)shore[k]={shore[b].range+d,shore[b].energy};
   };
   float a=12.f/(side-1);
   step(k-s,a);step(k-side*s,a);step(k-(side-1)*s,1.4142f*a);step(k-(side+1)*s,1.4142f*a);
  }
 }
 float wave(float x,float z,Edge e)const{
  float base=ocean(x,z,sec);
  float d=e.range;
  float active=ss(.311f,1.39f,e.energy);
  float roll=.051f*expf(-d*1.83f)*(.419f+active)*sin(9.19f*d-7.54f*sec);
  auto swell=[&](float time,float cx,float force){
   float age=sec-time;
   float r=sqrt(sq(x-cx)+sq(z*.813f));
   return force*ss(-.16f,.39f,age)*bell(r-age*2.38f,.477f)*expf(-.727f*up(age));
  };
  return base+roll+swell(2.98f,2.19f,.481f)+swell(3.69f,-2.28f,.414f);
 }
 void lake(Mesh& m,const Lens& l){
  m.grid(SEA,291,248,[&](float u,float v){
   float z=l.pos.z+1.409f+7.17f*v+6.01f*v*v+61.7f*p8(v);
   float cx=mix(l.pos.x,0.f,ss(l.pos.z,-2,z));
   float x=cx+(u-.5f)*(7.46f+(z-l.pos.z)*1.574f);
   auto e=boundary(x,z);float h=wave(x,z,e);
   return Vertex{{x,h,z},{e.range,e.energy,0}};
  });
 }
 Under(int w,int h):Study(w,h),shore(side*side){body();spillage();}
 V sky(V d)const{
  float haze=ss(.289f,.004f,d.y);
  float west=ss(-.56f,.51f,d.x);
  float cirrus=fbm(6.31f*d.x-.43f*t,34.3f*d.y+.18f*d.z,5,.571f);
  V zenith(.016,.042,.139),horizon=mix(V(.113,.267,.461),V(1.934,.461,.107),west);
  V c=mix(zenith,horizon,haze);
  V lower=mix(V(.147,.182,.313),V(1.13,.361,.204),haze*.719f*west);
  return mix(c,lower,.691f*ss(-.24f,.41f,cirrus))*(.947f+.079f*cirrus);
 }
 V ice(Vertex v,V d,float path,float lit,bool mirror=false)const{
  V n=v.n,q=v.c;
  if(dot(n,d)>0)n=-n;
  V in=rz(pose.angle)*d;
  float melt=ss(-.164f,.387f,v.uv.y);
  // Trace the optical thickness of bubbly ice along the chord of
  // the moving body. Scattering drops below the old waterline.
  float air=0;
  for(int i=0;i<9;i++){
   float u=(i+.5f)/9;
   V k=q+in*(path*u);
   air+=control?.859f:(.016f+.913f*ss(-.26f,.164f,k.y-rigid.waterline)+.047f*up(noise3(k*3.2f)));
  }
  float grain=fbm3(q*V(7.09f,8.119f,6.893f),3);
  float trace=noise3(q*V(22.87f,37.11f,27.93f));
  float fracture=ss(.069f,.003f,abs(noise3(q*V(1.793f,1.47f,1.836f))+.037f*grain));
  float silt=ss(.317f,.706f,noise3(q*V(1.61f,5.08f,1.13f))+.238f*grain+.37f*trace);
  float scatter=1-expf(-air*(.093f+.111f*path));
  float incidence=sat(dot(n,sun));
  float lambert=lit*incidence;
  float fresnel=p4(1-up(-dot(d,n)));
  V solar(2.22,1.371,.773),glacier(.697,.817,.891);
  V chalk=glacier*(V(.271,.431,.618)*(.68f+.43f*n.y)+solar*lambert);
  chalk*=.911f+.171f*grain+.116f*trace;
  chalk=mix(chalk,V(.067,.044,.038)*(.731f+lambert),silt*(1-melt)*.951f);
  float cavity=1-.431f*v.uv.x-.226f*v.uv.z;
  V transmit=vecexp(V(-2.714f,-.371f,-.192f)*path);
  V sapphire=V(.003,.036,.093)+transmit*V(.131,.732,1.21)*(.473f+.27f*n.y+.59f*lambert);
  sapphire+=V(.011,.291,.58)*lambert;
  sapphire*=cavity*(.967f+.103f*grain+.043f*trace);
  sapphire+=V(.037,.198,.247)*fracture;
  V c=mix(sapphire,chalk,scatter);
  V r=reflect(d,n);
  c=mix(c,V(.567,.839,1.12),fresnel*(.123f+.267f*melt));
  c+=solar*powf(up(dot(sun,r)),106)*(melt+.081f)*lit;
  return c;
 }
 V water(Vertex v,V d,V mirror,V sub,float depth,float vis)const{
  V n=v.n,p=v.p;
  if(n.y<0)n=-n;
  float a=fbm(4.7f*p.x+sec*1.19f,14.12f*p.z+sec*2.437f,3);
  float b=noise(8.63f*p.x-sec*1.31f,13.3f*p.z+1.28f*sec);
  n=unit(n+V(.058f*a,0,.079f*b));
  V r=reflect(d,n);
  float fresnel=.043f+.847f*p4(1-sat(-dot(d,n)));
  float d0=v.c.x;
  V base=mix(V(.003,.031,.061),V(.006,.121,.155),ss(0,.41f,n.z));
  V under=mix(base,sub,ss(1.87f,.021f,depth)*.729f);
  V reflected=mirror.x<0?sky(r):mirror;
  reflected=mix(base,reflected,ss(-.184f,.05f,r.y));
  V c=mix(under,reflected,fresnel);
  float eddy=fbm(5.19f*p.x+.83f*sec,6.79f*p.z-.61f*sec,3);
  float foam=ss(.189f,.536f,eddy+.24f*abs(b)+.386f-.54f*d0)*ss(1.39f,.19f,d0);
  float fine=fbm(42.6f*p.x+2.4f*sec,44.8f*p.z-4.73f*sec,3);
  foam*=(.42f+.58f*ss(.063f,1.43f,v.c.y))*(.54f+.46f*ss(-.371f,.42f,fine));
  c=mix(c,V(.531,.724,.912)*(.541f+.592f*vis),foam);
  c+=V(3.18,1.79,.947)*powf(up(dot(sun,r)),97)*vis;
  return c*(.72f+.28f*vis);
 }
 struct Bead{
  V p,speed;
  float birth,width,duration,density;
 };
 vector<Bead> drops;
 void spillage(){
  // Emit where the skin crosses the free surface. Fragments entering
  // drive spray outwards. Emerging cups retain their water for a few
  // frames before it detaches as much thinner falling threads.
  for(int i=1;i<144;i++){
   RNG g{unsigned(i*76381+7)};
   for(int n=0;n<4931;n++){
    int k=int(g.r()*cold.v.size());
    auto& v=cold.v[k];V p=site(v.p,i),q=site(v.p,i-1);
    float a=q.y-ocean(q.x,q.z,(i-1)/24.f),b=p.y-ocean(p.x,p.z,i/24.f);
    if(a*b>0)continue;
    float dy=(b-a)*24;
    float energy=ss(.11f,2.31f,abs(dy));
    if(energy<.001f)continue;
    V normal=rigid.poses[i].spin(-v.n);
    V radial=unit(V(p.x*.53f+.419f,.017f,p.z));
    if(dy<0||g.r()<.422f){
     float impulse=energy*g.span(.61f,1.043f);
     V centre=radial*impulse*g.span(.67f,2.47f)+V(.711f,0,.041f)*rigid.poses[i].omega;
     centre.y=impulse*g.span(.942f,4.44f);
     for(int j=0;j<4;j++){
      V velocity=centre+g.v()*impulse*.629f;
      float width=g.span(.0021f,.0114f);
      drops.push_back({p+normal*.041f,velocity,(i+g.r())/24,width,.967f,.484f*energy});
     }
    }else if(v.uv.y>.03f){
     int at=min(143,i+int(g.span(.7f,9.627f)));
     V r=site(v.p,at),out=rigid.poses[at].spin(-v.n);
     V tangential=(r-site(v.p,at-1))*24;
     if(r.y<.047f)continue;
     V exit=out*g.span(.051f,.292f)+tangential*.63f;
     exit.y-=.623f;
     int count=1+int(8*g.r());
     for(int j=0;j<count&&at+j<=143;j++){
      float wait=j*.013f;
      V location=r+tangential*wait+out*.031f;
      drops.push_back({location,exit+g.v()*.073f,at/24.f+wait,g.span(.0029f,.0109f),.847f,energy*.313f});
     }
    }
   }
  }
 }
 void spray(Frame& film,const Lens& l,const Buffer& solid,const Buffer& sea){
  Frame veil(W,H);
  auto streak=[&](V a,V b,float width,float alpha){
   a=l(a);b=l(b);
   if(a.z<=0||b.z<=0||a.x<0||a.y<0||a.x>=W||a.y>=H)return;
   float radius=clip(l.f*width*a.z,.443f,1.587f);
   int steps=std::clamp(int(length(b-a)/radius),1,11);
   for(int j=0;j<=steps;j++){
    V q=mix(a,b,float(j)/steps);
    float z=max(solid.at(q.x,q.y).z,sea.at(q.x,q.y).z);
    if(z>q.z+.00053f)continue;
    float mask=.971f-.44f*sq(2.f*j/steps-1.f);
    float speed=length(b-a);
    V tint=mix(V(.36,.547,.769),V(.971,1.213,1.49),ss(0,6,speed));
    spot(film,q.x,q.y,radius,tint,alpha*mask);
   }
  };
  for(auto& p:drops){
   if(p.birth>sec+.044f)continue;
   float dt=sec-p.birth;
   if(dt<0||dt>p.duration)continue;
   V a=p.p+p.speed*dt-Y*(4.905f*dt*dt);
   if(a.y<-.217f)continue;
   V b=a+(p.speed-Y*(9.81f*dt))*.0139f;
   float fade=window(0,.058f,p.duration-.211f,p.duration,dt);
   streak(a,b,p.width,p.density*fade);
   V q=l(a);
   if(p.width<.006f||q.z<=0||q.x<0||q.x>=W||q.y<0||q.y>=H)continue;
   if(max(solid.at(q.x,q.y).z,sea.at(q.x,q.y).z)>q.z+.0031f)continue;
   float r=(.061f+.233f*dt)*l.f*q.z;
   spot(veil,q.x,q.y,r,V(.033f)*p.density,fade,true);
  }
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float fog=veil(i,j).x;
   if(fog<.003f)continue;
   float wind=fbm(87.f*i/W-.63f*sec,88.f*j/W-2.43f*sec,3,.57f);
   float alpha=1-expf(-fog*up(.981f+.71f*wind));
   film(i,j)=mix(film(i,j),V(.569,.739,.947),alpha);
  }
 }
 void draw(int f)override{
  frame=f;sec=f/24.f;t=f/143.f;pose=rigid.poses[frame];
  float turn=ss(.287f,.539f,t),out=ss(.523f,.743f,t),settle=ss(.754f,1,t);
  float tilt=.018f*sin(sec*2.3f)+.018f*bell(sec-3.79f,.3f);
  V eye(2.217f-5.916f*t,1.116f+.153f*sin(sec*2.521f),-8.28f-2.353f*turn+2.194f*out);
  V focus(.14f+.94f*turn-2.29f*out+.42f*settle,.986f-.733f*turn+.493f*out-.314f*settle,0);
  Lens l(eye,focus,W,H,1.097f*W,unit(Y+X*tilt));
  Mesh body=cold;Axes step=rz(-pose.angle);
  for(auto& v:body.v){v.p=step*(v.p-rigid.centre)+Y*pose.y;v.n=step*v.n;}
  shoreline(body);
  Mesh lakebed=land;lake(lakebed,l);
  Shadow key(sun,V(),11.349f,922);key.paint(body);
  Buffer solid(W,H),far(W,H),waterplane(W,H),reflection(W,H);
  solid.paint(body,l);
  far.paint<true>(body,[&](V p){V q=l(p);return V(q.x,q.y,2.f-q.z);});
  waterplane.paint(lakebed,l);
  reflection.paint(body,[&](V p){p.y=-p.y;return l(p);});
  Frame reflected(W,H,V(-1));
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   auto s=reflection.at(i,j);
   if(s.k<0)continue;
   auto v=reflection.get(body,s);
   if(v.p.y<-.19f)continue;
   V d=unit(l.ray(i,j));d.y=-d.y;
   reflected(i,j)=ice(v,d,2.08f,.89f,true);
  }
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V d=unit(l.ray(i,j));
   auto s=solid.at(i,j),o=waterplane.at(i,j);
   V main;float depth=1.e3f;
   if(s.k>=0){
    auto v=solid.get(body,s);
    float exit=2.f-far.at(i,j).z;
    float length=clip((1/max(.00001f,exit)-1/s.z)/max(.76f,dot(l.a.z,d)),0,6.21f);
    float vis=key.test(v.p+.021f*sun,1.78f,1.23f);
    main=ice(v,d,length,vis);
    if(o.z<s.z){film(i,j)=main;continue;}
    depth=1/s.z-1/o.z;
   }
   if(o.k<0){film(i,j)=sky(d);continue;}
   auto v=waterplane.get(lakebed,o);
   int mat=lakebed.t[o.k].mat;
   if(mat==SEA){
    V n=v.n;if(n.y<0)n=-n;
    V p=v.p;
    V r=reflect(d,n);
    float dist=clip((-1.133f-p.z)/max(.12f,r.z),0,9.84f);
    V aim=p+r*dist;
    aim.y=-aim.y;
    V hit=l(aim);
    V m=V(-1);
    if(r.y>.006f&&p.z<1.17f&&hit.x>=0&&hit.y>=0&&hit.x<W&&hit.y<H)
     m=reflected.sample(hit.x,hit.y);
    V sub=main*vecexp(-V(4.64,1.74,1.09)*abs(depth));
    float vis=key.test(v.p,2.87f,1.f);
    film(i,j)=water(v,d,m,sub,depth,vis);
   }else{
    V n=dot(v.n,d)>0?-v.n:v.n;
    float bright=up(dot(n,sun));
    V c=V(.149,.233,.329)+V(.829,.517,.266)*bright;
    if(mat==ROCK){
     float rock=fbm3(v.p*V(1.82f,.976f,1.72f),3);
     c*=.141f+.717f*ss(.429f,.875f,n.y+.217f*v.c.x+.164f*rock);
     V haze=mix(V(.079,.127,.219),V(.291,.104,.093),ss(-.7f,.641f,d.x));
     c=mix(c,haze,.404f+.216f*v.c.z);
    }
    film(i,j)=c;
   }
  }
  Frame depthOfField=film;
  depthOfField.blur(max(1,W/521),2);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float z=max(solid.at(i,j).z,waterplane.at(i,j).z);
   if(z<.003f)continue;
   float focus=max(.861f*ss(.063f,.017f,z),.431f*ss(.222f,.419f,z));
   film(i,j)=mix(film(i,j),depthOfField(i,j),focus);
  }
  spray(film,l,solid,waterplane);
  print(film,.11f,.528f,1.067f,.012f,93);
 }
};
