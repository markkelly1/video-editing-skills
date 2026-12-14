float tide()const{return .016f+.103f*ss(0,2.4f,sec)+.014f*sin(4.79f*sec);}
float surge(float x,float z,float when)const{
 float t0=sec-when;
 float v=z+.1f-2.393f*t0+.073f*sin(6*x+.71f)+.176f*x;
 return bell(v,.236f)*ss(1.183f,-.163f,z);
}
float impact(float x,float z,float start,float scale)const{
 float age=sec-start;
 float d=sqrt(sq(.54f*x)+sq(z+.344f));
 return scale*ss(-.13f,.091f,age)*expf(-1.749f*up(age))*bell(d-age*1.64f,.171f);
}
void surface(Mesh& m,const Lens& l)const{
 m.grid(POOL,249,192,[&](float u,float v){
  float x=(u-.44f)*7.31f,z=l.pos.z+.217f+v*(1.69f-l.pos.z);
  float a=.106f*surge(x,z,.693f)+.147f*surge(x,z,1.906f);
  float b=control?impact(x,z,2.851f,.263f):impact(x,z,3.113f,.189f)+impact(x,z,4.492f,.093f);
  float y=tide()+a+b+.011f*sin(11*x+14*z-8.5f*sec)+.014f*noise(x*5+sec,z*9-3.461f*sec);
  for(auto& w:wakes){
   float dt=sec-w.start;
   if(dt<0||dt>.613f)continue;
   float d=sqrt(sq(x-w.x)+sq(z-w.z));
   float point=d-1.014f*dt;
   y+=w.lift*.314f*ss(.614f,.019f,dt)*sin(111*point)*bell(point,.086f);
  }
  return Vertex{{x,y,z},{a,b,0}};
 });
}
V sunset(V d)const{
 float gap=noise(16*d.x-1.36f*t,9.81f*d.y);
 return mix(V(.011,.061,.047),V(.297,.397,.214),ss(-.11f,.79f,gap));
}
V material(Vertex v,int mat,V d,float lit)const{
 V n=dot(v.n,d)>0?-v.n:v.n;
 V p=v.p,q=v.c;
 float incidence=up(dot(n,sun));
 float dapple=ss(-.283f,.531f,fbm(p.x*2.461f+p.y*1.716f-.082f*sec,p.z*2.732f+p.y*1.173f,3));
 float direct=incidence*lit*(.429f+.571f*dapple);
 V key(2.181,1.678,1.213),sky(.241,.279,.318);
 V c;
 float spec=powf(up(dot(reflect(d,n),sun)),53)*lit;
 if(mat==CLAY||mat==TURF||mat==TORN||mat==PEBBLE){
  float wet=ss(.392f,.123f,p.y);
  float rake=noise(q.x*2.319f,q.z*3.17f);
  float veins=q.y+.017f*rake+.013f*sin(q.x*9.173f);
  float strata=ss(-.41f,.614f,sin(36.781f*veins)+.582f*sin(21.1f*veins));
  float dirt=fbm3(q*V(17.1f,35.6f,14.931f),4,.57f);
  float coarse=noise3(q*V(89.6f,159.3f,107.71f));
  float chip=ss(.63f,.934f,dirt*.43f+coarse*.66f);
  V red=mix(V(.196,.038,.021),V(.447,.108,.049),strata*.645f+.143f*dirt);
  if(mat==TORN){
   float fresh=ss(.634f,.226f,p.z);
   red*=V(1.21,1.093,1.061)*(.48f+.342f*up(n.y)+.317f*fresh);
  }
  if(mat==PEBBLE)red*=mix(V(.731f,.61f,.476f),V(1.26f,1.39f,1.58f),ss(.017f,.81f,rake));
  if(mat==TURF)red=mix(V(.174,.039,.012),V(.031,.058,.009),ss(-.519f,.081f,dirt+rake));
  if(mat==CLAY)red*=1-.71f*ss(1.01f,1.147f,veins);
  V base=mix(red,V(.46,.241,.086),chip);
  base*=.836f+.313f*dirt+.264f*coarse;
  float cave=ss(.063f,.429f,p.y);
  c=base*(sky*(.834f+.257f*up(n.y))+key*(.046f+direct*.863f));
  c*=mix(.49f,1.f,cave)*(1-.29f*wet);
  c+=V(.461,.318,.236)*spec*(.064f+.74f*wet);
  if(mat==TORN)c*=.116f+.884f*ss(.09f,.52f,lip.twist(v.c.x,frame));
 }else if(mat==ROOT){
  float flaking=noise3(p*V(35,16,29));
  float strands=.834f+.203f*noise(v.uv.x*11,v.uv.y*14);
  float russet=ss(.024f,.177f,v.uv.z)*ss(1.027f,.734f,v.uv.z);
  q*=mix(V(.341,.207,.174),V(1),russet);
  c=q*(sky*1.054f+key*(.078f+.731f*direct))*(.86f+.237f*flaking)*strands;
  c+=V(.379,.273,.21)*spec;
 }else if(mat==LEAF){
  float u=v.uv.x,z=v.uv.y;
  float central=ss(.046f,.01f,abs(u));
  float vein=p8(up(cos((z-.167f*abs(u))*TAU*8)));
  float glow=up(-dot(n,sun))*lit;
  c=q*(sky*.694f+key*(direct+.577f*glow))*((.91f+.117f*vein)*(1-.19f*abs(u)));
  c+=V(.271,.221,.067)*(.213f+lit)*central;
  c+=V(.31,.343,.217)*spec;
 }else{
  float shaping=fbm3(p*V(22,4.3f,23),3);
  float lichens=ss(.42f,.769f,noise3(p*4.72f)+.217f*shaping);
  float groove=ss(.157f,.769f,abs(fbm3(p*V(81,9,77),3)));
  V bark=mix(q,V(.046,.071,.019),lichens*.739f);
  c=bark*(.573f+.539f*groove+.216f*shaping)*(sky+key*direct);
  float clear=ss(.422f,.17f,p.y);
  c=c*(1-.419f*clear)+V(.178,.194,.111)*spec*(.19f+.81f*clear);
 }
 float mist=ss(1.19f,6.14f,p.z);
 V haze=mix(V(.017,.096,.087),V(.267,.316,.114),ss(.194f,-.493f,d.x));
 return mix(c,haze,mist*.876f);
}
V brackish(Vertex v,V ray,float lit,const Frame& mirror,const Lens& l)const{
 V p=v.p,n=v.n;if(n.y<0)n=-n;
 float u=fbm(16*p.x+1.351f*sec,29*p.z-3.384f*sec,4);
 float r=noise(p.x*21.361f+2*sec,p.z*12.871f-3.9f*sec);
 n=unit(n+V(.037f*u,0,.049f*r));
 V dir=reflect(ray,n);
 float fresnel=.023f+.437f*p4(1-up(-dot(n,ray)));
 float dist=clip((.19f-p.z)/max(.13f,dir.z),.1f,3.5f);
 V aim=p+dir*dist;aim.y=2*tide()-aim.y;
 V screen=l(aim);
 V reflectance=mirror.sample(.5f*screen.x-.25f,.5f*screen.y-.25f);
 V over=mirror.sample(.5f*mix(screen.x,l(p).x,.347f)+1.5f*r,.5f*mix(screen.y,l(p).y,.397f)+2.5f*u);
 reflectance=mix(reflectance,over,.477f);
 float plume=fbm(p.x*2.93f+.9f*sec,p.z*5.131f+sec,4);
 float muddy=ss(-1.947f,.136f,p.z+.29f*plume)*ss(1.71f,.464f,abs(p.x+.11f*plume))*ss(.34f,1.971f,sec);
 V deep=mix(V(.006,.063,.047),V(.221,.068,.039),muddy*(.827f+.236f*plume));
 V c=mix(deep*(.436f+.719f*lit),reflectance,sat(.141f+fresnel));
 float froth=fbm(p.x*48.1f,p.z*36.98f-sec*4.1f,3);
 float foam=ss(.018f,.112f,v.c.x+v.c.y)*ss(.246f,.674f,r+u*.19f+froth*.63f);
 c=mix(c,V(.624,.367,.214),.426f*foam);
 c+=V(2.57,1.69,.627)*lit*powf(up(dot(dir,sun)),89);
 float sheen=powf(up(dot(dir,unit(V(-.74f,.31f,.41f)))),117);
 c+=V(.157,.136,.081)*(.17f+lit)*sheen;
 return c*(.976f+.047f*froth);
}
void splash(Frame& film,const Buffer& shore,const Buffer& pool,const Lens& l)const{
 RNG r{5787};
 for(int i=0;i<1821;i++){
  float hit;
  if(i<511)hit=.629f;
  else if(i<950)hit=1.783f;
  else if(control)hit=2.831f;
  else hit=i<1443?3.068f:4.549f;
  float age=sec-hit-r.span(-.019f,.213f);
  float x=r.s();
  float strength=r.span(.381f,1.514f)*(hit>2?1.3f:.709f);
  V p(x,.123f,hit>2?-.371f:.053f);
  V speed(r.s()*.86f,1.31f+r.r()*.872f,r.span(-1.096f,.417f));
  float rad=r.span(.001f,.0079f);
  if(age<0||age>.656f)continue;
  p+=speed*age*strength-Y*(4.905f*sq(age));
  V u=l(p);
  if(p.y<tide()||u.z<=0||u.x<0||u.x>=W||u.y<0||u.y>=H)continue;
  if(max(shore.at(u.x,u.y).z,pool.at(u.x,u.y).z)>u.z)continue;
  float alpha=ss(.624f,.387f,age);
  V b=l(p+(speed*strength-Y*(9.81f*age))*.014f);
  int n=std::clamp(int(length(b-u)),1,6);
  for(int k=0;k<=n;k++){
   V a=mix(u,b,float(k)/n);
   spot(film,a.x,a.y,max(.413f,u.z*l.f*rad),V(.726,.539,.311),.257f*alpha);
  }
 }
}
float shelter(const Buffer& z,const Lens& l,int i,int j,V p,V n)const{
 float shaded=0;
 for(V a:taps){
  int x=i+int(a.x*.029f*W),y=j+int(a.y*.029f*W);
  float k=z.at(x,y).z;
  if(k<=0)continue;
  V diff=l.pos+l.ray(x,y)/k-p;
  float d=norm2(diff);
  shaded+=up(dot(n,diff)-.00197f)/sqrt(d+.000012f)/(1+47*d);
 }
 return clip(1-.17f*shaded,.21f,1);
}
void drift(Mesh& m){
 for(int i=0;i<15;i++){
  RNG r{unsigned(i*93371+127)};
  float x=r.span(-1.641f,1.413f)+.96f*t;
  float z=r.span(-1.484f,-.289f)-.268f*t+.061f*sin(4*sec+i);
  float angle=r.span(-PI,PI)+t*2.311f+.091f*sin(4*sec+i);
  V a=V(cos(angle),0,sin(angle)),b=V(-a.z,0,a.x);
  float length=r.span(.061f,.169f);
  V color=mix(V(.146,.066,.008),V(.847,.383,.033),r.r());
  m.grid(LEAF,4,11,[&](float u,float v){
   V p=V(x,0,z)+length*(a*(v-.5f)+b*((u-.5f)*.473f*sin(PI*v)));
   float c=.106f*surge(p.x,p.z,.693f)+.147f*surge(p.x,p.z,1.906f);
   float d=control?impact(p.x,p.z,2.851f,.263f):impact(p.x,p.z,3.113f,.189f)+impact(p.x,p.z,4.492f,.093f);
   p.y=tide()+c+d+.011f*sin(11*p.x+14*p.z-8.5f*sec)+.014f*noise(p.x*5+sec,p.z*9-3.461f*sec);
   p.y+=.0046f+.016f*sq(v-.31f)+.004f*abs(2*u-1);
   return Vertex{p,color,{u*2-1,v,angle}};
  });
 }
}
void draw(int current)override{
 int ow=W,oh=H;
 W=5*ow/4;H=5*oh/4;
 frame=current;sec=frame/24.f;t=frame/143.f;
 V eye(1.433f+.189f*t,2.793f+.532f*ss(.049f,.38f,t)-1.951f*ss(.397f,.811f,t),-3.133f+.196f*t);
 V target(.061f,.791f-.253f*ss(.348f,.573f,t),.214f-.231f*ss(.334f,.614f,t));
 Lens l(eye,target,W,H,(1.191f-.067f*ss(.381f,.623f,t))*W);
 Mesh scene=woods;
 erosion(scene);exposed(scene);falling(scene);gravel(scene);drift(scene);
 Mesh water;
 surface(water,l);
 Buffer z(W,H),lake(W,H),mirror(W/2,H/2);
 z.paint(scene,l);lake.paint(water,l);
 mirror.paint(scene,[&](V p){p.y=2*tide()-p.y;V q=l(p);return V(.5f*q.x-.25f,.5f*q.y-.25f,q.z);});
 Shadow key(sun,V(0,.64,.431),6.841f,1288);key.paint(scene);
 Frame reflection(W/2,H/2),film(W,H);
 for(int j=0;j<H/2;j++)for(int i=0;i<W/2;i++){
  V d=unit(l.ray(2*i+.5f,2*j+.5f));
  auto m=mirror.at(i,j);
  if(m.k<0){reflection(i,j)=sunset(d);continue;}
  Vertex v=mirror.get(scene,m);
  d.y=-d.y;
  float lit=key.test(v.p+sun*.008f,2.13f,1.31f);
  reflection(i,j)=material(v,scene.t[m.k].mat,d,lit);
 }
 reflection.blur(max(1,W/301),2);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  auto s=z.at(i,j),w=lake.at(i,j);
  V d=unit(l.ray(i,j));
  if(w.z>s.z){
   Vertex v=lake.get(water,w);
   float lit=key.test(v.p,2.68f,1.3f);
   film(i,j)=brackish(v,d,lit,reflection,l);
  }else if(s.k>=0){
   auto v=z.get(scene,s);
   float lit=key.test(v.p+sun*.008f,2.04f,1.371f);
   float ao=shelter(z,l,i,j,v.p,dot(v.n,d)>0?-v.n:v.n);
   film(i,j)=material(v,scene.t[s.k].mat,d,lit)*ao;
  }else film(i,j)=sunset(d);
 }
 splash(film,z,lake,l);
 auto blur=film;blur.blur(max(1,W/361),2);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float depth=max(z.at(i,j).z,lake.at(i,j).z);
  float focus=ss(.235f,.106f,depth)+ss(.38f,.543f,depth);
  film(i,j)=mix(film(i,j),blur(i,j),.941f*sat(focus));
 }
 W=ow;H=oh;
 Frame out(W,H);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  float u=(x+.5f)*1.25f-.5f,v=(y+.5f)*1.25f-.5f;
  float r=.277f;
  out(x,y)=(film.sample(u-r,v-r)+film.sample(u+r,v-r)+film.sample(u-r,v+r)+film.sample(u+r,v+r))*.25f;
 }
 print(out,.097f,.621f,1.491f,.0091f,473);
}
