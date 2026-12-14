// Each tuft remembers the direction and time of the last belly crossing.
// The returning animal brushes the same shoots in the opposite direction.
namespace C {
enum Mat{FUR=1,SKIN,EYE,GLEAM,WHISKER,MOSS,ICE,CAP,STEM};
float earth(float x,float z){
 return -.073f+.042f*noise(2.4f*x,2.4f*z)+.018f*noise(x*6.8f,z*6.8f)+.12f*ease(.43f,1.21f,abs(z))*noise(x*1.06f,z*1.72f);
}
float line(float x){return -.187f*sinf(1.24f*x)-.127f*x;}
float run(float t){return -.19f+5.83f*min(t/.42f,1.f)-5.83f*max(0.f,(t-.59f)/.41f)-2.83f;}
float phase(float t){
 if(t<.361f)return t;
 if(t<.479f)return .361f+(t-.361f)*(1-.5f*(t-.361f)/.118f);
 if(t<.524f)return .42f;
 if(t<.656f)return .59f+.5f*sq(t-.524f)/.132f;
 return t;
}
struct Body{
 float t,x,turn,gait,speed;
 static constexpr float pace=1.018f,stance=.397f;
 float distance,flight=0,launch=0,crouch=0,arrival=0,stepPitch=0,boundPhase=0;
 struct Plant{V p,forward;float toe,load;};
 Plant plant[2][2];
 // Each planted paw is a point on the moss fixed for 39.7 percent of a stride.
 V stake(float s,int front,int k)const{
   float direction=t<.501f?1:-1;
   float a=direction>0?s-3.02f:8.64f-s;
   V f=xz(atanf((line(a+.025f)-line(a-.025f))/.05f))*direction;
   V p=V(a,0,line(a))+f*(front>0?.401f:-.434f)+cross(f,Y)*(k*(front>0?.277f:.303f));
   p.y=earth(p.x,p.z)+.132f;
   return p;
 }
 void solvePaws(){
   for(int f:{-1,1})for(int k:{-1,1}){
     float o=(k*f>0?0:.5f)+(f==-1?.034f:0);
     float u=fract(distance/pace+o),sw=sat((u-stance)/(1-stance));
     float hold=distance-pace*u+pace*stance*.5f;
     V p0=stake(hold,f,k),p1=stake(hold+pace,f,k);
     V p=mix(p0,p1,curve(sw));
     float rise=sq(sinf(pi*sw));
     p.y+=.152f*rise;
     p+=Y*(.252f*flight);
     V spring=root.at(f*(.479f+.13f*flight),-.294f+.065f*sinf(boundPhase*tau+f*.9f),k*.246f);
     p=mix(p,spring,ease(.07f,.8f,flight));
     p.z+=.033f*k*rise;
     V rest=root.at(f*.396f,0,k*.275f);
     rest.y=earth(rest.x,rest.z)+.148f+.118f*sq(sinf(pi*turn))*((k*f>0)?ease(.56f,.36f,turn):ease(.36f,.56f,turn));
     p=mix(rest,p,speed);
     V dir=unit(mix(root.x,unit((p1-p0)*V(1,0,1)),speed));
     plant[(f+1)/2][(k+1)/2]={p,dir,rise*speed,.99f-rise*speed-flight};
   }
 }
 Basis root;
 Body(float time):t(time){
   x=run(phase(t));turn=ease(.433f,.605f,t);
   distance=mix(x+3.02f,8.64f-x,turn);
   // A short bound each way. Coil, fly, land forefeet first and yield under load.
   for(float start:{2.392f,8.493f}){
     float r=(distance-start)/1.083f,u=sat(r);
     float arc=4*u*(1-u);
     flight+=arc;
     if(r>=0&&r<=1)boundPhase=u;
     launch+=ease(-.27f,0.f,r)*ease(.65f,.04f,r);
     crouch+=gauss((r+.147f)/.111f);
     arrival+=gauss((r-1.092f)/.122f);
     stepPitch+=.143f*ease(-.17f,.04f,r)*ease(.52f,.16f,r)-.136f*ease(.47f,.899f,r)*ease(1.194f,.91f,r);
   }
   x+=(t<.501f?1:-1)*.017f*cosf(distance/pace*2*tau);
   float yaw=atanf((line(x+.02f)-line(x-.02f))/.04f)+pi*turn;
   speed=ease(.48f,.346f,t)+ease(.529f,.664f,t);
   gait=tau*distance/pace;
   float bounce=cosf(2*gait+.93f);
   float bodyHeight=.462f+.048f*bounce*(1-flight)+.284f*flight-.078f*crouch-.082f*arrival;
   V p(x,mix(.355f,bodyHeight,speed),line(x));
   p.z+=.21f*sinf(pi*turn)+.025f*speed*sinf(gait);
   p.y+=.015f*noise(x*2.4f,p.z*2.4f);
   root=frame(p,xz(yaw)).roll(.061f*cosf(gait)*speed+.055f*ease(.42f,.45f,t)*ease(.52f,.48f,t)+stepPitch);
   solvePaws();
 }
 V shape(float u)const{
  return spline({{-.751,.003,.008},{-.673,.223,.212},{-.449,.339,.314},{-.18,.371,.331},{.082,.328,.293},{.306,.29,.249},{.481,.262,.231},{.651,.199,.163},{.807,.123,.105},{.945,.063,.06},{1.006,.037,.042}},u);
 }
 V bend(float u)const{
   float nose=ease(.66f,1.f,u),amount=sin(pi*turn);
   return {0,-.048f*nose-.079f*nose*speed+.063f*sinf(pi*u)+(.023f*sinf(t*124)+.105f*amount)*nose,
    .036f*sinf(t*61-u*8)*speed+.043f*powf(nose,2)*sinf(t*66)+amount*.145f*sq(u*2-1)};
 }
 Basis centre(float u)const{
    V r=shape(u);return root.shift(V(r.x,0,0)+bend(u));
 }
 V skin(float u,float a,float scale=1.f)const{
   V r=shape(u);return root.at(V(r.x,r.y*cosf(a)*scale,r.z*sinf(a)*scale)+bend(u));
 }
 V coat(float u,float a)const{
    float side=cosf(a);
    float g=noise(6*u,3*side);
    V honey=mix(rgb(0x522b20),rgb(0xa66035),sat(.38f+g*.25f+.39f*u));
    V pearl=mix(rgb(0xd7a471),rgb(0xffefc4),sat(.58f+.4f*side+.27f*g));
    return mix(honey,pearl,ease(-.06f,-.48f,side-.14f*g+.14f*ease(.61f,.94f,u)));
 }
 void pelt(Scene&s){
   mesh(s,53,98,[&](float a,float u){return skin(u,tau*a);},[&](float a,float u){return Ink(coat(u,tau*a)*.81f,FUR);});
   // Tapered fibres trail the body centreline. The longer guard hairs break its silhouette.
   for(int i=0;i<48600;i++){
    float u=.012f+.966f*randf(i,1),a=tau*randf(i,3);V r=shape(u);
    if(randf(i,4)>.27f+2.6f*r.z)continue;
    float length=(.043f+.058f*randf(i,5)+.038f*fourth(randf(i,51)))*(1-.7f*ease(.51f,1,u));
    float width=.004f+.0043f*randf(i,6);
    V p=skin(u,a,.992f);
    V n=unit(root.dir({.4f*ease(.52f,.91f,u)-.44f*ease(.28f,.01f,u),cosf(a),sinf(a)}));
    V h=unit(cross(n,root.x));
    V q=p+unit(n*(.48f+.43f*randf(i,12))-root.x*(.69f+.76f*ease(.6f,.9f,u))+h*(.28f*signedf(i,13)+.19f*noise(a*11,u*23)))*length;
    V b=h*width;
    V c=coat(u,a)*(.56f+.73f*randf(i,16)+.29f*fourth(randf(i,17)));
    s.stri(p-b,p+b,q,n-.19f*h,n+.19f*h,n+.27f*root.x,Ink(c,FUR));
   }
   for(int k:{-1,1})face(s,k);
   Basis snout=centre(1);
   ell(s,snout,O,{.059,.047,.062},Ink(0xcf7068,SKIN),22);
   for(int i:{-1,1})ell(s,snout,{.041f,.014f,i*.033f},{.018,.013,.019},Ink(0x441c1c,SKIN),13);
 }
 void face(Scene&s,int k){
   float d=k;
   float blink=1-.96f*gauss((t-.454f)/.013f)-.96f*gauss((t-.929f)/.018f);
   Basis eye=centre(.696f).shift({.006,.071,d*.154f}).yaw(d*.394f).pitch(-d*.36f);
   ell(s,eye,O,{.094,.085,.050},Ink(0x51291d,FUR),22);
   ell(s,eye,{0,0,d*.016f},{.081f,.076f*blink,.065f*blink},Ink(0x201217,EYE),25);
   ell(s,eye,{.011f,.005f,d*.038f*blink},{.066f,.066f*blink,.054f*blink},Ink(0x100b11,EYE),27);
   for(int j=0;j<2;j++)ell(s,eye,{.023f-.045f*j,.041f*blink,d*.084f*blink},blink*(j?.007f:.013f),Ink(0xffefce,GLEAM),10);
   Basis ear=centre(.52f).shift({-.004f,.159f,d*.242f}).yaw(d*.72f).roll(.15f*sinf(t*34+2*d)).pitch(-d*.46f);
   mesh(s,41,18,[&](float u,float v){float a=tau*u;
    float m=v*(1+.11f*sinf(2*a));
    return ear.at(.111f*m*cosf(a),.135f*m*sinf(a),d*(.029f+.060f*sq(m)-.017f*gauss((v-.6f)*11)+.02f*cosf(a)));
   },[&](float,float v){return Ink(mix(rgb(0x82352b),rgb(0xe39671),ease(.13f,.95f,v)),SKIN);});
   tube(s,36,9,[&](float u){float a=tau*u,m=1+.11f*sinf(2*a);
     return ear.at(.111f*m*cosf(a),.135f*m*sinf(a),d*(.029f+.060f*sq(m)+.02f*cosf(a)));
    },[&](float u){return V(.018f+.006f*sinf(u*tau));},Ink(0xbc7246,FUR));
   twig(s,ear.at(-.057f,-.064f,d*.038f),ear.at(-.065f,.091f,d*.055f),ear.at(.05f,.071f,d*.079f),.021f,.013f,Ink(0xd58c67,SKIN),10,9);
   for(int i=0;i<29;i++){
     float a=2*pi*randf(i,k);
     V v=ear.at(.116f*cosf(a),.135f*sinf(a),d*.084f);
     twig(s,v,v-root.x*.02f,v-root.x*.045f+Y*.013f,.009f,.001f,Ink(0x975432,FUR),4,4);
   }
   for(int i=0;i<15;i++){
     float u=.766f+.162f*randf(i,k),a=k*(1.51f+.47f*randf(i,34));V p=skin(u,a);
     V end=root.dir({.046f+.31f*signedf(i,93),.035f+.162f*signedf(i,68),d*(.326f+.25f*randf(i,41))});
     end.x+=.023f*sinf(i+79*t);
     twig(s,p,p+.49f*end+Y*.08f,p+end,.0041,.0013,Ink(i%3?0xf5daac:0x513126,WHISKER),7,4);
   }
 }
 void tail(Scene&s){
   auto path=[&](float v){
      V p=root.at(-.62f-1.45f*v,-.017f,0);
      V axis=-root.x;
      V arcBack=frame(root.p,xz(atanf((line(x+.04f)-line(x-.04f))/.08f)+pi*ease(.43f+.133f*v,.595f+.133f*v,t))).x;
      p+=.97f*v*(-arcBack-axis);
      p.y=.128f+(.14f+.115f*speed+.196f*flight)*sq(1-v)+.036f*sinf(6*v+18*t)+.07f*speed*sinf(gait-v*2)*v;
      p.z+=.142f*v*sinf(5*v-29*t);
      p.x+=.18f*v*sinf(pi*turn);
      return p;
   };
   tube(s,65,11,path,[](float u){return V(.013f+.04f*sq(1-u));},Ink(0x8f4f42,SKIN));
   for(int j=1;j<=42;j++){
    float v=j/43.f;Basis b=frame(path(v),path(v+.006f)-path(v-.006f));float r=.015f+.04f*sq(1-v);
    ell(s,b,O,{.005f,r,r},Ink(0xc87b65,SKIN),9);
   }
 }
 void feet(Scene&s){
   for(int front:{-1,1})for(int k:{-1,1}){
    Plant foot=plant[(front+1)/2][(k+1)/2];
    V h=root.at(front*.363f,-.045f,k*(front>0?.206f:.235f));
    V p=foot.p;
    V e=elbow(h,p,.245f,.237f,root.x*float(-front)+root.z*k*.26f);
    Basis u=frame((h+e)*.5f,e-h);
    ell(s,u,O,{len(h-e)*.61f,.076f,.074f},Ink(0x995532,FUR),16);
    for(int ii=0;ii<348;ii++){
      float a=tau*randf(ii,k),q=randf(ii,front+3)*pi;
      V n=u.dir({cosf(q),sinf(q)*sinf(a),sinf(q)*cosf(a)});
      V base=u.at(len(h-e)*.61f*cosf(q),.076f*sinf(q)*sinf(a),.074f*sinf(q)*cosf(a));
      V end=base+.042f*unit(n+u.x)+u.x*.023f;
      V edge=unit(cross(n,u.x))*.009f;
      s.stri(base-edge,base+edge,end,n,n,n,Ink(rgb(0xb96742)*(.65f+.59f*randf(ii,25)),FUR));
    }
    s.ball(e,.054f,Ink(0xce755a,SKIN),12,7);
    tube(s,9,11,[&](float t){return arc(e,mix(e,p,.65f)+root.y*.025f,p,t);},[&](float t){return V(.029f+.025f*sq(1-t));},Ink(0xde9276,SKIN));
    Basis pad=frame(p,foot.forward).roll(-.12f-.46f*foot.toe);
    ell(s,pad,{.041f,0,0},{.091f,.042f,.056f},Ink(0xf59878,SKIN),14);
    for(int i=-2;i<=2;i++){
      V a=pad.at(.053f,0,.021f*i),b=pad.at(.196f-.019f*abs(i),-.008f,.031f*i);
      twig(s,a,pad.at(.14f,.015f,.031f*i),b,.024f,.012f,Ink(0xffb184,SKIN),6,6);
      twig(s,b,b+pad.x*.014f,b+pad.x*.022f-Y*.014f,.009f,.002f,Ink(0xffdfb2,SKIN),4,4);
    }
   }
 }
};
struct Nap{
 V p;
 float push,dir;
 Nap(V root,const Body &b):p(root),push(0),dir(1){
    float d=p.z-line(p.x),x=p.x-b.x;
    float side=ease(.572f,.21f,abs(d)+.038f*noise(p.x*16,p.z*16));
    float press=ease(.665f,.15f,abs(x))*side;
    float linger=ease(.656f,-.21f,x)*ease(3.46f,2.81f,p.x)*side;
    float age=max(0.f,(b.t-(p.x+3.02f)*.42f/5.83f));
    float back=ease(.5f,.64f,b.t)*ease(-.42f,.21f,x);
    push=control?press:max(press,linger*ease(.72f,.23f,age));
    if(!control){push=max(push,back*ease(.66f,.26f,b.t-(.59f+(2.81f-p.x)*.41f/5.83f))*side*ease(3.34f,2.89f,p.x));}
    float boundLane=gauss((p.x-.009f)/.37f);
    push*=1-.68f*boundLane*max(b.flight,ease(1.52f,.98f,abs(b.x-p.x)));
    if(!control)push*=1-.42f*boundLane;
    if(abs(x)<1.12f)for(auto &m:b.plant)for(auto &f:m){
      float d2=sq(f.p.x+.069f*f.forward.x-p.x)+sq(f.p.z+.069f*f.forward.z-p.z);
      push=max(push,ease(.049f,.004f,d2)*sat(f.load));
    }
    dir=1-2*back;
 }
};
void carpet(Scene&s,Body b,V centre){
 mesh(s,110,92,[&](float u,float v){float x=centre.x+8*u-4,z=centre.z+7*v-4;return V(x,earth(x,z),z);},
   [&](float u,float v){return Ink(mix(rgb(0x112a22),rgb(0x384526),.5f+.5f*noise(u*31,v*31)),STEM);},false);
 float pitch=.052f;
 int x0=floorf(centre.x/pitch),z0=floorf(centre.z/pitch);
 for(int j=z0-76;j<=z0+53;j++)for(int i=x0-81;i<=x0+81;i++){
   int id=i*719+j;
   float x=(i+.91f*randf(id,1))*pitch,z=(j+.9f*randf(id,3))*pitch;
   V p(x,earth(x,z)-.004f,z);
   Nap tuft(p,b);
   float g=tuft.push,phi=tau*randf(id,4),len=.132f+.071f*randf(id,6)+.054f*noise(x*4,z*4);
   float slope=(line(x+.02f)-line(x-.02f))/.04f;
   V v=unit(V(1,0,slope))*tuft.dir;
   V d=unit(mix(Y+xz(phi)*.38f,v+Y*.269f,g));
   V stem=p+d*len;V right=unit(cross(d,Z))*.007f;
   V colour=mix(rgb(0x195548),rgb(0x81ac4b),sat(.51f+.31f*noise(x*2.35f,z*2.35f)+.43f*signedf(id,7)));
   s.quad(p-right,p+right,stem+right,stem-right,Ink(mix(colour*.57f,rgb(0x09291f),g),STEM));
   V r=orthogonal(d),o=cross(r,d);
   int N=abs(z-centre.z)<1.68?6:4;
   float side=ease(-.13f,.067f,(z-line(x))*tuft.dir);
   for(int k=0;k<N;k++){
     float a=phi+2.4f*k,h=.26f+.65f*k/N;
     V w=(r*cosf(a)+o*sinf(a));
     V root=mix(p,stem,h),end=root+len*(d*.38f+w*.296f);
     V q=mix(root,end,.54f)+Y*.009f,axis=unit(cross(w,d))*(.019f+.012f*randf(id,k+39));
     V c=colour*(.54f+.62f*h);
     float frost=sat((.21f+.34f*noise(x*3,z*3)+.32f*signedf(k+21,id))*(.13f+h)+g*(1.39f*side-.25f));
     if(g>.02f)c=mix(c,rgb(0x092623),g*(1-side));
     c=mix(c,rgb(0xc5f2eb),frost);
     s.tri(root,q+axis,end,Ink(c,MOSS));s.tri(root,end,q-axis,Ink(c*.84f,MOSS));
     if(k==N-1||frost>.62f){
       float amount=.34f+frost;
       V spark=q+axis;
       if(k==N-1&&randf(id,83)<.066f)s.ball(end+Y*.009f,.009f+.015f*randf(id,58),Ink(0x8bbdb2,ICE),6,4);
       s.tri(mix(spark,end,.28f),end,end+axis*(.52f*amount)+Y*.018f,Ink(mix(c,rgb(0xf0ffff),.72f*amount),ICE));
     }
   }
 }
}
void fungi(Scene&s,V p,float r,int seed){
  Basis b=Basis{p}.roll(.23f*signedf(seed,11)).pitch(.13f*signedf(seed,51));
  twig(s,p,b.at(r*.14f,r,0),b.at(0,r*1.62f,0),.21f*r,.125f*r,Ink(0xffd199,STEM),9,13);
  auto dome=[&](float u,float v){
    float a=tau*u;
    float k=(1+.045f*sinf(a*5+seed)+.024f*cosf(11*a))*v;
    return b.at(k*r*cosf(a),r*(2.21f-.71f*sq(v)+.051f*k*sinf(a*4)),k*r*sinf(a));
  };
  mesh(s,37,16,dome,[&](float u,float v){
     return Ink(mix(rgb(0xbd341b),rgb(0xffad36),sat(.17f+.63f*sq(v)+.22f*noise(u*13,v*2))),CAP);
  });
  for(int i=0;i<36;i++){
    float u=randf(i,seed),v=sqrtf(randf(i,seed+16))*.92f;
    s.ball(dome(u,v),r*(.019f+.042f*randf(i,seed+32)),Ink(0xffe5b4,ICE),6,4,false);
    s.tri(b.at(0,r*1.42f,0),dome(i/36.f,1),dome((i+1)/36.f,1),Ink(i&1?0xc07644:0xffdc92,STEM));
  }
}
struct Dew{
 V sky(V)const{return rgb(0x183e32);}
 V surface(Pixel a,const Raster& r)const{
  V n=a.n,c=a.ink.color;
  float up=sat(.56f+.47f*n.y),key=sat(a.nd+.13f)*a.l,rim=sq(1-a.nv);
  float g=shine(dot(n,unit(r.light.z-a.ray)));
  if(a.ink.mat==GLEAM)return c*1.61f;
  if(a.ink.mat==EYE){
   V reflection=reflect(a.ray,n);
   return c*.64f+V(.45,.71,.86)*(.49f*ease(.32f,.74f,reflection.y)+rim*.15f)+V(1,.92,.77)*shine(dot(n,unit(V(.33,.72,.42))));
  }
  if(a.ink.mat==WHISKER)return c*1.18f;
  V light=V(.29,.38,.49)+V(.33,.32,.34)*up+V(.68,.51,.34)*key;
  if(a.ink.mat==MOSS||a.ink.mat==STEM||a.ink.mat==ICE){
   float canopy=noise(a.p.x*1.43f,a.p.z*1.75f);
   light*=.76f+.24f*ease(-.35f,.71f,canopy);
   if(a.ink.mat==ICE)return c*(light+.43f)+V(1,.98,.85)*(g*.76f+.11f*rim);
   return c*light*(1-.46f*a.ao)+V(.09,.16,.13)*(g*.56f+a.l*rim*.39f);
  }
  if(a.ink.mat==SKIN)light+=V(.26,.19,.19);
  if(a.ink.mat==FUR)return c*(light+V(.31,.21,.13))*(1-.52f*a.ao)+V(1,.79,.54)*rim*(.52f*a.l+.07f)*up;
  return c*light*(1-.48f*a.ao)+V(.81,.64,.44)*(.28f*g+.18f*rim);
 }
};
Frame shoot(int w,int h,float t,int){
 Body b(t);Scene sc;sc.tris.reserve(538000);
 V target=b.root.p+V(-.32f+.67f*b.turn,.004f,-.03f);
 target.y=.365f+.081f*b.speed+.021f*b.flight;
 Camera cam;cam.look(target+V(.62f-.97f*t,2.46f-b.speed*.48f,4.41f),target,49.9f-.93f*sinf(pi*t),-.028f+.06f*t);
 b.pelt(sc);b.tail(sc);b.feet(sc);
 for(int i=0;i<44;i++){
   float x=signedf(i,5)*6,z=line(x)+(i%2?-1:1)*(.94f+1.44f*randf(i,4));
   if(z>line(x)&&x>1.f)continue;
   if(z>line(x)&&abs(z-line(x))<2.08f)continue;
   fungi(sc,V(x,earth(x,z),z),.089f+.214f*randf(i,327),i+19);
 }
 for(int i=0;i<4;i++){
   V p=V(4.35f+.24f*signedf(i,11),0,-.68f+i*.25f);p.y=earth(p.x,p.z);
   fungi(sc,p,.23f+.22f*randf(i,31),i+19);
 }
 carpet(sc,b,target);
 Negative film(w,h,2);Dew shader;
 film.expose(sc,cam,{unit(V(-.62,.79,-.81)),target,6.41f,1408,.004f},shader,.11f);
 film.focus(mix(cam.focus,cam.b.inv(b.centre(.74f).p).z,.82f),31,.054f);return film.print(.17,.11,.005,.71);
}
}
