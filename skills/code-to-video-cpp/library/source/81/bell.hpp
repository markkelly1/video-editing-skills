// Argyroneta. The air interface is ray traced against the moving surface rig.
struct Bell final:Study{
 enum {STEM=1,BLADE,HULL,BRISTLE,EYE,STRAND,DEW};
 const V green{.138,.354,.048},chestnut{.405,.108,.027},coal{.048,.019,.008};
 const V sunlight=unit(V(-.72,.94,.56));
 const V T=unit(V(.779,-.627,0)),N=cross(Z,T);
 V stalk(float s)const{return T*s-N*(.286f+.027f*sin(6*s))+.086f*Z;}
 struct Pose{
  float t,s,dock,give,exit,pulse;
  V body,pack,bell,belldim,pouch,radius;
  Axes a;
  Pose(Bell& p,float t):t(t){
   dock=ss(.023,.644,t);give=ss(.639,.793,t);exit=ss(.766,.998,t);
   s=-1.16f+1.311f*dock-.469f*exit;
   float walk=.014f*sin(s*TAU/.189f);
   body=p.T*s+p.N*(.045f+walk)-Z*(.112f+.012f*cos(13*s));
   a=Axes{p.T,p.N,Z}*ry(-.153f)*rz(.063f*sin(21*s)+.247f*dock-.112f*exit);
   pack=body+a*V(.321,.012,.018);
   pulse=sin(41*(t-.627f))*window(.62f,.69f,.75f,1.035f,t);
   V roof(.213,.115,.202),carried(.296,.241,.241);
   float total=roof.x*roof.y*roof.z+give*(carried.x*carried.y*carried.z);
   float scale=cbrtf(total/(roof.x*roof.y*roof.z)),lift=1+.21f*give+.132f*pulse;
   belldim=roof*V(1/sqrt(lift),lift,1/sqrt(lift))*scale;
   bell={.783f+.018f*pulse,.093f+.081f*give,.105f};
   float join=ss(.497,.738,t);
   pouch=mix(pack+p.N*.049f,bell-V(.113,.108,0),join*.97f);
   radius=carried*cbrtf(max(.0001f,1-give));
  }
 };
 // Assemble a vaulted net with two anchors, tension rays and slack circumferential silk.
 void roof(Mesh& m,const Pose& g){
  auto top=[&](float u,float a){
   float q=u*1.94f;
   V n(cos(a)*sin(q),cos(q),sin(a)*sin(q));
   V p=g.bell+n*(g.belldim+V(.007f+.003f*sin(a*9+u*13)));
   float r=ss(.59,.999,u);
   return p+V(.036f*sin(a*5),.048f*sin(a*4),.013f*cos(a*8))*r;
  };
  RNG gen{827};
  V silk(.83,.881,.78);
  for(int i=0;i<37;i++){
   float ph=TAU*(i+.19f*gen.s())/37;
   V end=top(1,ph+.077f*sin(4.f+i));float e=gen.span(-.39f,.42f);
   V anchor=cos(ph)>0?V(1.33f+.035f*sin(7*(e+2)*.25f),e,.08f+.1f*sin(e+2)):stalk(.42f+e)-Z*.021f;
   float w=gen.span(.0017f,.00264f);
   m.tube(STRAND,16,4,[&](float s){return top(s,ph+.077f*sin(4*s+i)*s);},silk,w);
   m.tube(STRAND,11,4,[&](float s){return quad(end,mix(end,anchor,.4f)-Y*(.047f+e*.069f),anchor,s);},silk,w*1.04f);
  }
  for(int i=0;i<18;i++){
   float k=gen.r(),p=gen.r()*TAU,e=gen.span(.67,5.63);
   m.tube(STRAND,52,4,[&](float u){return top(k+.051f*sin(u*11+p),p+e*u);},silk,gen.span(.0014,.0021));
  }
 }
 void garden(Mesh& m,const Pose& g){
  RNG rng{812};
  m.loft(STEM,170,36,[&](float v){float s=mix(-2.6f,2.38f,v);return Mesh::Node{stalk(s),V(.081f+.009f*cos(16.f*s)),green};},Z);
  m.tube(STEM,40,20,[&](float u){return V(1.33f+.035f*sin(7*u),4*u-2,.08f+.1f*sin(4*u));},green*.748f,.115f,.08f);
  for(int j=0;j<10;j++){
   float s=j*.483f-2.14f;
   V p=stalk(s);m.tube(STEM,17,18,[&](float u){return stalk(s-.035f+u*.053f);},green*.61f,.093f,.094f);
   for(int k=0;k<4;k++){
    V d=unit((rng.r()>.69f?-Z:Z)*rng.span(.12,1.17)-N*rng.span(.337,1.19)+T*rng.s());
    float length=rng.span(.44,1.41),w=rng.span(.064,.165);V a=unit(cross(T,d));
    V color=mix(green,V(.24,.471,.058),rng.r());
    m.grid(BLADE,7,27,[&](float v,float u){
     V q=p+d*length*u+a*(w*(v-.5f)*sin(PI*u))+Y*(.174f*u*u)+T*(.048f*sq(v-.5f)*sin(PI*u));
     q+=a*(.042f*sin(7*u+4*g.t+j)*u*u);
     return Vertex{q,color*(.65f+.35f*ss(0,.38f,u)),{v,u,s}};
    });
   }
  }
  for(int i=0;i<85;i++){
   float s=rng.span(-2.16,1.64);float a=rng.span(-2.5,.38);
   V center=stalk(s)+(Z*sin(a)+N*cos(a))*.091f;
   float r=.004f+.026f*p4(rng.r());m.oval(DEW,center,V(r),.91f,{},12);
  }
  roof(m,g);
 }
 void spider(Mesh& m,const Pose& g){
  auto point=[&](V p){return g.body+g.a*p;};
  RNG rng{186};
  auto fur=[&](V p,V d,float h,float r,V shade){
   m.strut(BRISTLE,p-d*.0017f,p+d*h,r,.00016f,shade,3);
  };
  // Carapace, furrows and the chevron pigment on the oval abdomen.
  m.globe(HULL,55,36,[&](V q,float u,float v){
   V p=q*V(.187,.126,.149);
   p.z*=1-.24f*p.x;
   p.y+=.007f*sin(15*q.x)*abs(q.z)*up(q.y);
   V c=mix(coal,chestnut,ss(-.8,.42,q.y));
   c*=.85f+.219f*cos(21*q.x+3*q.y);
   return Vertex{point(p),c,p};
  });
  m.globe(HULL,55,36,[&](V q,float u,float v){
   V p=q*V(.219,.152,.159);
   float pigment=ss(.32,.78,cos(18*q.x-3*abs(q.z)+.159f*noise(19*q.x,9*q.z)));
   V c=mix(V(.037,.018,.014),V(.241,.118,.049),pigment*ss(-.59,.02,q.y));
   return Vertex{g.pack+g.a*p,c,p};
  });
  for(int j=0;j<3700;j++){
   float a=rng.r()*TAU,y=rng.s(),k=sqrt(up(1-y*y));V q(k*cos(a),y,k*sin(a));bool tail=j<2280;
   V p=q*(tail?V(.217,.152,.156):V(.186,.124,.147));
   V root=(tail?g.pack:g.body)+g.a*p;V d=g.a*unit(q+X*.732f+rng.v()*.28f);
   fur(root,d,rng.span(.008,.027),rng.span(.0006,.0013),mix(coal,V(.88,.503,.221),p4(rng.r())));
  }
  for(int s:{-1,1}){
   // Large median pair, smaller lateral eyes and paired palps.
   for(int i=0;i<4;i++){
    float x[]={-.146f,-.127f,-.094f,-.053f},y[]={.076f,.056f,.082f,.092f},z[]={.035f,.082f,.091f,.087f};
    float r=i==0?.034f:(i==1?.025f:.019f);
    V p=point({x[i],y[i],s*z[i]});
    m.oval(HULL,p,V(r+.005f),chestnut*.8f,{},17);
    m.oval(EYE,p+g.a*V(-.009f,.005f,.006f*s),V(r),V(.002),{},22);
   }
   V jaw=point({-.146f,-.043f,.038f*s});
   m.oval(HULL,jaw,{.064,.067,.047},coal,g.a,25);
   m.tube(HULL,12,8,[&](float u){return quad(jaw,point({-.225f,-.123f,.032f*s}),point({-.198f,-.157f,.016f*s}),u);},coal,.018,.0003f);
   V palp=point({-.141f,-.016f,.079f*s}),end=point({-.235f-.039f*sin(18*g.t),-.078f,.112f*s});
   m.tube(HULL,15,9,[&](float u){return quad(palp,palp+V(-.128,.06,.087*s),end,u);},chestnut,.023,.014);
   m.oval(HULL,end,V(.025),coal,g.a,14);
   for(int leg=0;leg<4;leg++){
    float k=leg/3.f,span=(k-.5f)*(1.26f+.049f*s);
    float offset=.44f*float((leg+(s>0))%2)+.061f*leg;
    float stride=.364f;
    float phase=g.s/stride+offset,cycle=floorf(phase),swing=ss(.57,1,frac(phase)),stance=(cycle+.294f+span/stride+(.035f*s)/stride-offset+swing)*stride;
    V root=point({-.076f+.177f*k,-.074f,.081f*s});
    float lift=sin(swing*PI)*(1-window(.58,.647,.751,.84,g.t))*ss(1,.921,g.t);
    V close=stalk(stance)+N*(.046f+.075f*lift)+Z*s*(.072f+.069f*lift);
    V joint1=root+g.a*V(.093f*(k-.5f),.008f,.099f*s);
    float height=(s>0?.191f-.031f*cos(6.18f*k):-.034f+.139f*cos(6.18f*k))+.058f*lift;
    if(leg==2&&s>0)height+=.084f;
    V high=g.body+T*(span*.736f+.013f*s)+N*(height)+Z*(s*(.313f+.062f*cos(k*6.2f))-.089f);
    V shin=quad(high,(high+close)*.5f+N*.037f+Z*s*.234f+T*.12f*span,close,.675f);
    V heel=close+Z*(.141f*s)+N*.043f+T*span*.067f;
    array<V,6> nodes={root,joint1,high,shin,heel,close};
    m.tube(HULL,7,6,[&](float u){return quad(close,close-T*.031f-N*.003f,close-T*.019f-N*.023f-Z*(s*.011f),u);},coal,.007,.001);
    for(int j=0;j<5;j++){
     V a=nodes[j],b=nodes[j+1],d=unit(b-a),out=perp(d),crossed=cross(out,d);
     float r=.0227f-.00394f*j;
     m.loft(HULL,14,9,[&](float u){
      float w=r*(.746f+.317f*sin(u*PI*1.29f)+.099f*bell(u-.12f,.06f));
      V shade=mix(coal*.54f,chestnut*.546f,window(.04f,.24f,.74f,.956f,u));
      shade=mix(shade,V(.575,.259,.06),.94f*bell(u-.227,.088f));
      shade*=.81f+.204f*cos(TAU*u*3-.49f);
      return Mesh::Node{mix(a,b,u)+N*((j>=3?.027f:.008f)*sin(PI*u)),V(w),shade};
     },N);
     m.oval(HULL,a,V(r*1.035f),coal,{},11);
     for(int k=0;k<(j==1||j==2?42:14);k++){
      float ph=rng.r()*TAU,u=rng.r();V n=out*cos(ph)+crossed*sin(ph);
      fur(mix(a,b,u)+n*r,unit(n+d*.42f),rng.span(.009,.036),.00116f,V(.187,.092,.035));
     }
    }
   }
  }
 }
 // Distant flooded meadow. Leaves are crossed along the reflected ray,
 // giving the mirror on the animal the same high windows as the reed bed.
 V water(V d,float t){
  float sky=ss(-.22,.83,d.y),sun=p16(up(dot(d,sunlight)));
  float fine=.32f*noise(d.x*21,d.z*20+d.y*11);
  float reeds=fbm(6*d.x+2*d.z+.021f*sin(3*t),2*d.y+8*d.z,4)+fine;
  float k=ss(-.27f,.11f,reeds);
  V env=mix(V(.001,.008,.01),V(.034,.087,.061),k);
  env=mix(env,mix(V(.009,.03,.02),V(2.56,3.15,2.85),k),sky);
  float streak=ss(.062,.002,abs(d.y-.3f+.1f*noise(6*d.x,d.z*3)));
  return env+V(1.1,1.25,.95)*(sun*(.72f+4*k)+streak*.93f);
 }
 struct Air{
  const Pose& p;
  float body(V x)const{return (length(p.a.inv(x-p.pouch)/p.radius)-1)*p.radius.z;}
  float roof(V x)const{return (length((x-p.bell)/p.belldim)-1)*p.belldim.y;}
  float field(V x)const{
   float d=roof(x);if(p.give>=.999f)return d;
   return -smoother(-d,-body(x),.072f*(1-p.give)+.02f);
  }
  V normal(V x)const{
   const float k=.001f;
   return unit(V(field(x+X*k)-field(x-X*k),field(x+Y*k)-field(x-Y*k),field(x+Z*k)-field(x-Z*k)));
  }
  float start(V eye,V d,V c,float r)const{
   V p=c-eye;float l=dot(p,d),v=sq(r)-norm2(p)+sq(l);return v<=0?100.f:l-sqrt(v);
  }
  float trace(V eye,V d,float end)const{
   float a=start(eye,d,p.bell,p.belldim.x+.054f),b=start(eye,d,p.pouch,p.radius.x+.048f);
   float z=min(a,b);
   if(z>end)return 100;
   for(int i=0;i<28&&z<end;i++){
    float h=field(eye+d*z);
    if(h<.0007f)return z;
    z+=h;
   }
   return 100;
  }
 };
 Frame far;
 Bell(int w,int h):Study(w,h),far(w*2,h*2){
  int nx=far.w,ny=far.h;
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   float x=float(i)/nx,y=float(j)/ny;
   float d=fbm(x*7,y*4,5),a=ss(-.18,.54,noise(28*x-4*y+.57f*d,3*y));
   V col=mix(V(.007,.033,.042),V(.037,.258,.158),a);
   float glare=ss(.968f,.03f,y+.14f*d);
   far(i,j)=V(.002,.006,.004)+col*(.42f+.12f*d)+V(.226,.617,.521)*glare*(.106f+.24f*a+.077f*d);
  }
  RNG r{194};
  for(int i=0;i<550;i++){
   float x=r.r()*nx,y=r.r()*ny;
   V d=V(.98,1.48,.485);float radius=r.span(.004,.033)*nx;
   spot(far,x,y,radius,d,(1-y/ny)*r.span(.005,.207),true);
  }
  far.blur(max(2,int(w/168)),3);
 }
 V shade(Vertex b,int mat,V eye,Shadow& sh,const Pose& g){
  V n=b.n;if(dot(n,eye)<0)n=-n;
  V h=unit(eye+sunlight);V p=b.p;
  float nd=up(dot(n,eye)),spec=up(dot(n,h)),v=up(dot(n,sunlight));
  float edge=p4(1-nd);
  if(mat==EYE||mat==DEW){
   V c=water(reflect(-eye,n),g.t);
   if(mat==DEW)return c*(.52f+.48f*edge)+V(.27,.427,.185)*sq(nd);
   float glint=up(dot(n,unit(eye+unit(V(-.334,.86,-.79)))));
   return c*(.014f+.008f*edge)+V(2.43,2.33,1.91)*p4(p32(glint))+V(.079,.037,.009)*edge+b.c;
  }
  if(mat==STRAND){
   float shine=up(dot(n,h));
   return V(.168,.415,.277)*(.12f+.593f*edge+.49f*v)+V(.89,1.21,.976)*p8(shine);
  }
  float key=sh.test(p+n*.0034f,2.94,1.3);
  float still=noise(6*p.x+1.5f*g.t,11*p.z+5*p.y);
  float caustic=ss(.22,0,abs(still))*ss(-.44,.52,noise(4*p.x,4*p.y-g.t));
  V fill=V(.072,.187,.136)*(.69f+.28f*n.y);
  V lamp=V(2.67,2.13,1.31)*key*(.103f+.887f*v+.57f*caustic);
  if(mat==STEM||mat==BLADE){
   float line=mat==STEM?atan2f(b.uv.x,b.uv.y):b.uv.x;
   float tint=.73f+.28f*noise(line*30,b.uv.z*14)+.101f*noise(line*157,b.uv.z*47);
   float ao=ss(.094,.58,length(p-g.body));
   return b.c*tint*(fill+lamp*.56f+V(.61,.77,.21)*edge+V(.128,.224,.066))*(.37f+.63f*ao);
  }
  float rough=fbm3(b.uv*V(77,142,104),3);
  return b.c*(fill+V(.36,.302,.254)+lamp)*(.922f+.168f*rough)+V(1,.61,.21)*key*(.57f*p16(spec)+.37f*edge)+V(.067,.035,.025)*p8(up(dot(unit(eye+unit(V(-.45,.42,-.17))),n)));
 }
 void draw(int f)override{
  float t=f/143.f;
  Pose p(*this,t);
  V target=mix(p.body,p.bell, .049f+.236f*ss(.23,.68,t)+.106f*ss(.8,1,t))+V(.078f,.048f,0);
  V eye=target+V(-1.31f+.881f*t,1.791f-.248f*t,-2.83f);
  int w=W*2,h=H*2;
  float width=2.27f+.416f*ss(.15,.79,t);
  Lens l(eye,target,w,h,w*length(eye-target)/width);
  Mesh m;garden(m,p);spider(m,p);
  Buffer z(w,h);z.paint(m,l);
  Shadow sh(sunlight,target,2.94f,1100);sh.paint(m,1,HULL);
  Frame back(w,h);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   auto s=z.at(i,j);
   if(s.k>=0){auto b=Buffer::get(m,s);back(i,j)=shade(b,m.t[s.k].mat,unit(eye-b.p),sh,p);}
   else back(i,j)=far.sample(.83f*i+.094f*w+.05f*target.x*w,.845f*j+.12f*h-.082f*target.y*h);
  }
  Air air{p};Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V c;
   for(int k=0;k<4;k++){
    int x=2*i+(k&1),y=2*j+(k>>1);
    V col=back(x,y);
    if(!control){
     V d=l.ray(x,y);float len=length(d);d=d/len;Sample s=z.at(x,y);
     float end=s.z>0?len/s.z:8.f;
     float hit=air.trace(eye,d,end);
     if(hit<end){
      V q=eye+d*hit,n=air.normal(q);float angle=up(-dot(d,n));
      V r=reflect(d,n);
      V env=water(r,t);
      V silver=env*V(.901,.991,1.178)+V(.077,.091,.112);
      float k=1-1.3333f*1.3333f*(1-angle*angle);
      if(k>0){
       V dir=d*1.3333f+n*(1.3333f*angle-sqrt(k));
       V index=l(q+dir*min(.29f,max(.062f,end-hit)));
       V inside=back.sample(index.x,index.y)*V(.71,.86,.943);
       float fres=.169f+.74f*p4(1-sqrt(k));
       col=mix(inside,silver,fres);
      }else col=silver;
      float dotSun=up(dot(r,sunlight));
      col+=V(.826,1,1.18)*(.061f+.047f*noise(q.x*74,q.y*83)+2*p32(dotSun))*ss(.61,.72,1-angle+.38f);
      col+=V(.52,.811,1.05)*p16(1-angle);
     }
    }
    c+=col;
   }
   film(i,j)=c*.25f;
  }
  // A thin foreground and background blur follows the eye plane.
  Frame soft=film.half();soft.blur(max(1,W/553),2);
  float focus=l(p.body).z;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   auto v=z.at(x*2,y*2);if(v.k<0)continue;
   float dz=abs(1/v.z-1/focus);
   float softness=ss(.227f,.604f,dz);
   if(m.t[v.k].mat==STRAND)softness*=.74f;
   if(softness>0)film(x,y)=mix(film(x,y),soft.sample(x*.5f-.25f,y*.5f-.25f),softness*.88f);
  }
  RNG rng{121};
  for(int i=0;i<292;i++){
   V pt=rng.v()*V(2,1.4,1.33);pt.y+=.16f*t;
   V q=l(pt);
   float size=(.00045f+.0013f*rng.r()+sq(pt.z)*.0028f)*W;
   spot(film,q.x*.5f,q.y*.5f,size,V(1,.995,.65),.372f/(1+size*.76f),true);
  }
  print(film,.091,.738,1.23,.013,12);
 }
};
