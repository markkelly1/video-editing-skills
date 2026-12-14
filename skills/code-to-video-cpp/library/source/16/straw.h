// C. Ash Wicker. The annular hoops pass over and under meridional withes.
namespace osier {
struct Heat{V rgb;float trans=1;};
struct Solstice:Raster{
 float t,open,heat,flare;bool plain;V core=V(0,4.51f,0);
 V sunlight=V(-.58f,.63f,.42f).unit();
 V wood=V(.35f,.17f,.051f),reeds=V(.55f,.30f,.116f),ash=V(.061f,.036f,.029f);
 V fire=V(1.7f,.22f,.014f),skyTone=V(.135f,.32f,.39f);
 Solstice(int w,int h,float q):Raster(w,h),t(q),plain(control()){
  heat=smooth(.17f,.55f,t);
  float dt=t-.455f;
  open=smooth(0,.174f,dt)+.19f*smooth(.549f,.622f,t)*exp(-max(0.f,t-.63f)*10.f)*sin(46*(t-.588f));
  flare=gauss((t-.677f)/.142f);

 }
 V stain(V p,V n,V base,float k){
  float y=p.y;
  float f=1+.17f*sin(42*t-y*1.88f)+.08f*sin(103*t-y*3.1f+p.z*4);
  float burn=1-smooth(-.9f,.86f,p.y-1.45f-heat*3.04f-.34f*sin(p.x*4+p.z*1.6f+t*3));
  float bounce=sat(n.dot((V(.1f,2.41f+heat*2.25f,.26f)-p).unit()));
  float cold=.17f+.78f*sat(n.dot(sunlight))+.15f*sat(n.y);
  base=mix(base,ash,.73f*burn);
  float amber=(.20f+.68f*bounce)*(.13f+heat*.12f+1.46f*exp(-.14f*sq(y-1.82f-heat*2.47f))+.9f*flare*sat(n.z))*f;
  V color=base*(V(.39f,.67f,.83f)*cold+V(.87f,.23f,.043f)*amber);
  float ember=burn*smooth(.61f,.92f,k)*smooth(.51f,1.f,noise(p.x*4+2*t,p.y*3-p.z+t));
  return color+fire*ember;
 }
 // Transport a section frame along a spatial path so slender reeds keep round silhouettes.
 struct Rod{V p;float r;V tint;};
 template<class F> void bend(int seg,int sides,F&&point,float k){
  Vert row[17];
  Rod a=point(0,0),b=point(1,1.f/seg);
  V side=perpendicular((b.p-a.p).unit());
  V prev=a.p;
  for(int j=0;j<=seg;j++){
   V tangent=(b.p-prev).unit();
   side=(side-tangent*tangent.dot(side)).unit();V across=tangent.cross(side);
   Vert old,last;
   for(int i=0;i<=sides;i++){
    float u=i*TAU/sides;
    V n=side*cos(u)+across*sin(u);
    V p=a.p+n*a.r;
    V c=stain(p,n,a.tint,k);
    Vert now=project(p,{},c);
    if(i&&j)flat(old,row[i],now,last);
    old=row[i];last=row[i]=now;
   }
   prev=a.p;a=b;if(j+2<=seg)b=point(j+2,float(j+2)/seg);
  }
 }
 void reed(V a,V b,float r,float end,V base,float k,int seg=4){
  bend(seg,6,[&](int i,float u){return Rod{mix(a,b,u),mix(r,end,u),base*(.86f+.18f*rnd(i,k*523))};},k);
 }
 V mouth(V p,float f){
  V hinge=core+V(0,-.62f,-.30f);
  return hinge+rotate(p-hinge,X,.56f*open*f)+Z*(.128f*open*f);
 }
 float lip(float a){return -.318f+.039f*cos(3*a)+.039f*sq(sin(a));}
 V face(float a,float v,float jaw,float displacement=0){
  float u=sin(a),front=max(0.f,cos(a)),x=u*(1.82f+.32f*v);
  float taper=pow(max(.006f,1-v*v),.424f);
  float y=2.22f*v;
  float eye=sq((abs(a)-.489f)/.32f)+sq((v-.18f-.084f*(abs(a)-.48f))/.206f);
  float nose=.73f*exp(-sq(a/.162f)-sq((v+.021f)/.338f))+.24f*exp(-sq(a/.23f)-sq((v+.167f)/.084f));
  float crest=exp(-sq((v-.364f-.19f*abs(a))/.12f)-sq((abs(a)-.45f)/.48f));
  float z=1.36f*taper*cos(a)+front*(nose-.177f*exp(-eye)+.25f*crest+.173f*gauss((v+.35f)/.12f));
  V n=V(x*.56f,v,cos(a)*taper).unit();
  V p=core+V(x*taper,y,z)+n*displacement;
  return mouth(p,jaw);
 }
 float socket(float a,float v){return sq((abs(a)-.498f)/.272f)+sq((v-.174f-.124f*(abs(a)-.48f))/.127f);}
 void weave(){
  constexpr int mer=116,hoops=68,split=24;
  auto co=[&](float k,float j,bool ring,bool low){
   float a=k*(TAU/mer)-PI;
   float v=j<split?mix(-.992f,lip(a)-.022f,j/split):mix(lip(a)+.006f,.995f,(j-split)/(hoops-split));
   if(j==split&&low)v=lip(a)-.022f;
   float weave=.024f*cos(PI*j)*cos(PI*k)*(ring?1:-1);
   float jitter=.014f*sin(3.5f*a-v*24);
   float material=ring?hash(uint32_t(j)*113+71):hash(uint32_t(k)*49+3);
   V p=face(a,v,low?1.f:0.f,plain?0:weave+jitter);
   float w=ring?.026f:.023f;
   if(!ring)w*=.56f+.42f*sqrt(max(.0f,1-v*v));
   w*=.82f+.36f*material;
   float light=.57f+.41f*material;
   if((ring?int(j):int(k))%5==0){w*=1.25f;light*=.71f;}
   if(!plain)light*=.75f+.25f*sat(weave*22+.48f);
   V strand=mix(wood,reeds,material)*light;
   if(plain)strand=wood;
   return Rod{p,w,strand};
  };
  for(int part=0;part<2;part++){
   int lo=part==0?0:split,hi=part==0?split:hoops;
   bool jaw=part==0;
   for(int i=0;i<mer;i++){
    float a=i*TAU/mer-PI;
    int start=lo*2;
    for(int j=lo*2;j<=hi*2+1;j++){
     float v=mix(lip(a)+.006f,.995f,(j*.5f-split)/(hoops-split));
     if(j>hi*2||(!jaw&&socket(a,v)<1)){
      if(j-start>1){
       bend(j-start-1,5,[&](int l,float u){return co(i,.5f*(l+start),false,jaw);},hash(i*346));
      }
      start=j+1;
     }
    }
   }
   for(int j=lo;j<=hi;j++){
    int start=0;
    for(int k=0;k<=mer*2+1;k++){
     float a=k*PI/mer-PI;
     float v=mix(lip(a)+.006f,.995f,(j-split)/float(hoops-split));
     if(k>mer*2||(!jaw&&socket(a,v)<.97f)){
      if(k-start>1)bend(k-start-1,5,[&](int i,float u){return co((start+i)*.5f,j,true,jaw);},hash(j*61));
      start=k+1;
     }
    }
   }
  }
  // Braided lips and eye sockets are structural hoops.
  for(int side:{-1,1}){
   for(int str=0;str<6;str++){
    bend(116,6,[&](int i,float u){
     float a=u*TAU,w=a*14+str*PI*.66666f;
     float size=(str/3)*.234f+1.016f+.046f*sin(w);
     float angle=.493f+.274f*cos(a)*size;
     float v=.174f+.124f*(angle-.48f)+.134f*sin(a)*size;
     return Rod{face(side*angle,v,0,.096f+.023f*cos(w)),.031f,reeds*(str%2?.83f:1.27f)};
    },.3f);
   }
   // High sweeping brow ridges.
   for(int k=0;k<11;k++){
    bend(39,5,[&](int i,float u){
     float a=.1f+u*.96f;
     float v=.221f+.084f*sin(u*PI)+.194f*u+.008f*k;
     return Rod{face(side*a,v,0,.105f+.021f*sin(k*1.7f)),.031f*(1-.56f*u),mix(wood,reeds,k/11.f)};
    },hash(k+7));
   }
   // Ragged straw whiskers at each temple.
   for(int k=0;k<84;k++){
    float a=.814f+.61f*hash(k+81),v=-.24f+.622f*hash(k+106);
    V p=face(side*a,v,0,.01f);
    V q=p+V(side*(.26f+.87f*hash(k+55)),.06f+.79f*v+.31f*(hash(k+12)-.49f),-.51f*hash(k));
    q.y+=.086f*sin(19*t+2.4f*k);
    float loss=smooth(.63f,.96f,t+.18f*hash(k+11))*smooth(-.14f,-.26f,v);
    bend(7,4,[&](int j,float u){
     float f=u*(1-.8f*loss);
     V a=mix(p,q,f)+Y*((.068f+.041f*hash(k*9+1))*sin(f*PI));
     return Rod{a,.024f*(1-.94f*f),wood*(.36f+hash(k+15))};
    },hash(k*4));
   }
  }
  for(int jaw=0;jaw<2;jaw++)for(int str=0;str<4;str++){
   bend(168,6,[&](int i,float u){
    float a=TAU*u-PI,w=a*28+str*PI/2;
    return Rod{face(a,lip(a)+(jaw?-.028f:.009f)+.012f*sin(w),jaw,.058f+.021f*cos(w)),.031f,reeds};
   },.51f);
  }
  // The lower lip carries a woven chin band. It moves with the hinge and
  // keeps its transverse grain even when the pyre shines through the mask.
  for(int row=0;row<3;row++){
   bend(116,7,[&](int i,float u){
    float a=(2*u-1)*1.25f;
    float v=lip(a)-.063f-.034f*row;
    float wave=.019f*cos(58*a+PI*row);
    return Rod{face(a,v,1,.079f+(plain?0:wave)),.033f,plain?wood:mix(reeds,ash,.45f+.15f*row)};
   },.24f);
  }
  for(int i=-10;i<=10;i++){
   float a=i*TAU/58;
   bend(13,6,[&](int j,float u){
    float v=lip(a)-.026f-.14f*u;
    float weave=.039f*cos(4.1f*PI*u);
    return Rod{face(a,v,1,.089f+(plain?0:weave)),.019f,plain?wood:wood*.82f};
   },.33f);
  }
  // Two scorched withes stay tied at the cheeks. The top one bows under
  // tension, then splits at the hot centre and falls from the lower lip.
  for(int k=0;k<2;k++)for(int side:{-1,1}){
   float breakTime=.68f+.021f*side;
   float age=k?max(0.f,t-breakTime):0.f;
   if(age>.24f)continue;
   float singe=smooth(.46f,.69f,t);
   auto bowPoint=[&](float u){
    float a=side*u*1.054f;
    V p=face(a,lip(a)-.022f,1,.066f);
    float bow=(1-u*u)*sat(open);
    p+=V(0,.080f+.085f*k+.022f*cos(a*4),.044f-.035f*k)*bow;
    return p;
   };
   V centre=bowPoint(.5f);
   auto splint=[&](float u){
    // The freshly broken ends tumble first, keeping each piece at its own length.
    V p=centre+rotate(bowPoint(u)-centre,Z,side*age*4.34f);
    return p+V(side*.89f,-2.38f-59.f*age,2.75f+.54f*side)*age;
   };
   bend(44,6,[&](int i,float u){
    return Rod{splint(u),(.021f+.007f*k)*(1+.13f*cos(i*2.4f)),mix(wood,ash,singe*(.93f-.37f*u))};
   },.41f);
   if(k&&t>.625f){
    float glow=smooth(.625f,.687f,t)*(1-smooth(.018f,.12f,age));
    if(glow>0)ball(splint(0),.042f*sqrt(glow),[&](int j,float z,V n,V r){d[j]=z;c[j]=fire*(2.75f*glow);});
   }
  }
  // Vegetable fibre bindings burn through at the lip and split at the hinge.
  for(int side:{-1,1})for(int i=0;i<4;i++){
   float a=side*(.28f+.212f*i);
   V p=face(a,lip(a)+.059f,0,.064f);
   V q=face(a,lip(a)-.074f,1,.109f);
   float cut=smooth(.391f,.512f,t+.027f*i);
   for(int z=0;z<2;z++){
    V x=z?p:q,y=z?q:p;
    V end=mix(x,y,.50f-.32f*cut)+V(side*.031f,-.152f,.061f)*cut;
    bend(7,6,[&](int j,float u){
     V b=mix(x,end,u)+V(.024f*sin(u*PI*2),.004f,.036f*sin(u*PI));
     return Rod{b,.019f,mix(reeds,ash,cut*u)};
    },.72f);
    float emberLife=cut*smooth(.76f,.55f,t+.024f*i);
    if(emberLife>.03f)ball(end,.026f*sqrt(emberLife),[&](int j,float z,V n,V r){c[j]=fire*(.91f+3.51f*emberLife);d[j]=z;});
   }
  }
  // Twisted bridge and tight snout coils.
  for(int side:{-1,1})for(int k=0;k<6;k++){
   bend(39,5,[&](int i,float u){
    float v=-.192f+.68f*u;
    float a=(.015f+.011f*k+.035f*cos(u*PI*1.5f))*side;
    return Rod{face(a,v,0,.075f+.022f*sin(u*42+k)),.019f,reeds*.96f};
   },.45f);
  }
  for(int k=0;k<78;k++){
   float a=(hash(k)-.5f)*1.82f;
   V p=face(a,-.822f+.17f*rnd(k,7),1,.05f);
   V q=p+V(.19f*a+.063f*sin(t*14+k),-.27f-.73f*hash(k+348),.21f*rnd(k+15,4));
   reed(p,q,.027f,.003f,wood,hash(k+893),2);
  }
 }
 V horn(int side,float u){
  float a=PI-5.13f*u,r=1.33f-.55f*u;
  return V(side*(2.46f+r*cos(a)),5.89f+r*1.03f*sin(a),-.39f+1.73f*u);
 }
 void horns(){
  for(int side:{-1,1}){
   auto cane=[&](float u,float a,float r){
    V p=horn(side,u),S=(horn(side,u+.001f)-horn(side,u-.001f)).unit();
    V U=S.cross(Z).unit(),W=S.cross(U);
    return p+(U*cos(a)+W*sin(a))*r;
   };
   for(int j=0;j<26;j++){
    bend(138,5,[&](int i,float u){
     float a=j*TAU/26+u*1.4f;
     float r=.32f*pow(1.01f-u,.69f)+.024f;
     return Rod{cane(u,a,r),.049f*(1-.87f*u),mix(wood,reeds,hash(j+5))*(.61f+.29f*sin(68*u))};
    },hash(j));
   }
   for(int j=0;j<=48;j++){
    float u=j*.02f;
    bend(26,6,[&](int i,float v){
     float r=.32f*pow(1.01f-u,.69f)+.061f-.026f*u;
     return Rod{cane(u,v*TAU,r),(.035f+.008f*cos(31*u))*(1-.82f*u),j%4?reeds*.67f:ash*1.6f};
    },hash(j));
   }
  }
 }
 void pyre(){
  for(int i=0;i<118;i++){
   float a=TAU*hash(i);
   V A=polar(1.65f+.86f*hash(i+17),a,.18f+.36f*hash(i+9));
   V B=polar(.68f*hash(i+21),a+.23f,3.24f+.5f*hash(i+37))-Z*.42f;
   reed(A,B,.07f+.065f*hash(i),.039f+.055f*hash(i+5),mix(ash,wood,hash(i+22)),hash(i+19),10);
  }
  for(int i=0;i<152;i++){
   float a=TAU*hash(i+34);
   V A=polar(1.31f+1.29f*hash(i+17),a,.21f+1.35f*hash(i+9));
   V B=polar(1.14f+1.08f*hash(i+21),a+.67f,.31f+1.36f*hash(i+37));
   reed(A,B,.053f,.064f,wood,hash(i+172));
  }
 }
 void distance(){
  for(int x=0;x<w;x++)for(int y=0;y<h;y++){
   int j=y*w+x;V D=cam.ray(x,y).unit();
   float mist=fb(D.x*3.f+D.z*.29f-t*.34f,D.y*7.f+2);
   V sky=mix(V(.41f,.55f,.46f),V(.006f,.046f,.089f),smooth(-.06f,.45f,D.y+mist*.14f));
   sky*=.23f+.81f*mist+.17f*fb(D.x*12-t*.41f,D.y*22);
   for(int k=0;k<3;k++){
    float v=D.x*5.4f+D.z*2.6f+17*k;
    float top=-.084f-.061f*k+.22f*fb(v,.47f*k)+.094f*noise(v*2.2f,1.f+k);
    float rock=fb(D.x*28.f+17*k,D.y*19.f+6*k);
    top+=.035f*(rock-.5f)+.006f*(noise(D.x*279,17*k)-.5f);
    if(D.y<top){
     float air=exp(-sq((D.y-top)*8));
     sky=mix(sky,V(.009f,.036f,.040f)*(.68f+.51f*rock),.68f+.112f*k);
     sky+=V(.019f,.029f,.028f)*(.42f+.58f*rock)*(1-air);
    }
   }
   if(D.y<-.027f){
    float z=-cam.eye.y/D.y;
    V p=cam.eye+D*z;
    if(z<76.f){
     sky=mix(V(.011f,.018f,.020f),V(.11f,.17f,.155f),smooth(7,86,z));
     float clump=.32f+.76f*fb(p.x*4.f,p.z*3.f);
     sky*=clump;
     sky+=V(.42f,.061f,.006f)*exp(-.092f*(sq(p.x)+sq(p.z)))*clump;
     d[j]=z/D.dot(cam.b);
    }
   }
   c[j]=sky;
  }
  // Wind moves through the dry meadow under the pennants.
  for(int i=0;i<8100;i++){
   float x=hash(i*3+41)*38-19,z=hash(i*5+8)*23-20;
   if(sq(x)+sq(z)<7.f)continue;
   V p=V(x,-.068f,z);
   float size=.14f+.48f*hash(i*5+38);
   if(!in(p+Y*size,.65f))continue;
   V q=p+Y*size+X*(.19f+.10f*sin(z*1.5f-9*t)+.15f*hash(i*6+23));
   V m=mix(p,q,.51f)-X*.082f+Y*.054f;
   V gold=V(.144f,.047f,.009f)*exp(-.019f*(sq(x)+sq(z)));
   V color=(V(.011f,.021f,.019f)+gold)*(.39f+.61f*hash(i*3+5));
   stroke(p,m,.019f,.015f,color*.16f,color);
   stroke(m,q,.016f,.004f,color,color*1.61f);
  }
  for(int side:{-1,1})for(int k=0;k<29;k++){
   V base=V((4.61f+14.f*hash(k+12))*side,0,-18.f*hash(k+1));
   float H=1.66f+3.14f*hash(k+28);
   V tip=base+Y*H+X*(.36f*(hash(k+31)-.5f));
   reed(base,tip,.069f,.034f,ash*.39f,.11f);
   for(int i=0;i<6;i++){
    V a=base+polar(.46f,i*TAU/6);
    reed(a,base+Y*.46f,.054f,.041f,ash*.36f,.21f,2);
   }
   for(int j=0;j<4;j++){
    V p=tip-Y*(.08f+.31f*j);
    float length=.51f+.99f*hash(k+2*j);
    V a=p,b=p-Y*.21f;
    for(int m=1;m<=10;m++){
     float u=m*.1f,theta=11*u+13*t+2*k+j;
     V q=p+V(length*u,.18f*sin(theta*.63f)*u,.17f*sin(theta));
     V r=q-Y*(.24f-.21f*u);
     V M=V(.085f,.019f,.009f)*(.72f+.27f*cos(theta));
     flat(project(a,{},M),project(b,{},M*.61f),project(r,{},M*.78f),project(q,{},M*1.2f));
     a=q;b=r;
    }
   }
  }
 }
 static float N(float x,float y,float z){
  struct Grid{float g[64*64*64];Grid(){for(unsigned i=0;i<64*64*64;i++)g[i]=hash(i+18043)-.5f;}};
  static Grid v;
  int a=floor(x),b=floor(y),k=floor(z);
  x=ss(x-a);y=ss(y-b);z=ss(z-k);
  auto n=[&](int x,int y,int z){return v.g[(x&63)+64*(y&63)+4096*(z&63)];};
  auto row=[&](int b,int k){return mix(n(a,b,k),n(a+1,b,k),x);};
  return mix(mix(row(b,k),row(b+1,k),y),mix(row(b,k+1),row(b+1,k+1),y),z);
 }
 inline Heat sampleFlame(V P){
  float x=P.x,y=P.y,z=P.z;
  if(y<0||y>10.4f||abs(x)>4.8f||abs(z)>4.6f)return {};
  float h=2.43f+4.12f*heat+.28f*sin(30*t);
  float ring=2.43f-.216f*y;
  float xflow=.18f*y-.32f;
  float smoke=sq(x-xflow*.58f)+sq(z+.52f);
  if(smoke>16&&y>3.3f)return {};
  float a=N(.89f*x-3*t,.81f*y-18*t,.86f*z+t*.75f);
  float b=N(2.42f*x+.38f*a+1.77f*t,1.55f*y-35*t,2.2f*z-.51f*a);
  float c=N(5.38f*x-a,3.85f*y-85*t,5.1f*z+4*t);
  float c2=N(9.42f*x+b*2.8f,7.21f*y-155*t,9.12f*z-6*t);
  float f=a*1.39f+b*1.27f+c*.87f+c2*.46f;
  float U=x-.11f*y+.19f+.90f*a+.49f*b+.34f*c;
  float W=z+.47f+.58f*b-.36f*a+.23f*c;
  float hot=(.97f-(sq(U)+sq(W))/(sq(max(.54f,ring))+.11f)-fourth(y/h));
  // Two channels emerge from the eye sockets as the burning front climbs.
  float eyeW=abs(x)-.84f-.10f*b;
  float eye=.83f-(sq(eyeW/.46f)+sq((z-.85f)/.92f)+sq((y-4.97f)/.55f));
  eye-=1.2f*(1-heat);
  // The opening lower jaw lets a draught bend the flame forward.
  float gush=max(0.f,y-3.24f);
  float jet=.90f-sq((x-.33f*gush+.52f*a+.32f*b)/(.71f+.13f*flare))-sq((z-1.11f-.34f*flare+.34f*a)/.60f)
       -sq((y-3.68f)/(.48f+.51f*flare))-2.1f*(1-open);
  hot=max(hot,max(eye,jet));
  float groundR=sqrt(sq(x+.55f*a)+sq(z+.17f*b));
  float sparks=.64f-(sq((groundR-1.84f+.49f*b+.18f*c)/.48f)+sq((y-.83f)/1.62f));
  hot=max(hot,sparks);
  float plumes=.61f-(sq((abs(x-.094f*y)-1.38f+.89f*a+.22f*c)/.60f)+sq((y-5.64f)/2.22f)+sq((z+.51f+.42f*b)/.86f))-(1-heat)*2.8f;
  hot=max(hot,plumes);
  float temp=hot+f*1.20f;
  // Route the draught up the inner face of the dropped jaw before it exits.
  // Keep the fire in front of the logs and outside the cheeks unattenuated.
  float baffle=smooth(1.62f,.85f,abs(x))*smooth(1.84f,2.49f,y)*(1-smooth(2.95f,3.49f,y));
  temp-=1.48f*sat(open)*baffle*smooth(.48f,1.59f,z);
  float alpha=.097f*smooth(.11f,.44f,temp);
  float gray=smooth(-.03f,.35f,.94f-.071f*smoke+.66f*f-sq((y-h-1.2f)/3.35f))*smooth(1.44f,4.f,y)*.026f*smooth(16,5,smoke);
  V color=mix(V(.13f,.18f,.21f),V(.08f,.046f,.031f),sat(.7f+f));
  if(temp>.012f){
   float v=smooth(.11f,.56f,temp);
   V flame=mix(V(.43f,.009f,.001f),V(2.3f,.14f,.003f),v);
   flame+=V(1.59f,.72f,.035f)*smooth(.51f,.91f,temp)+V(1.42f,1.33f,.53f)*smooth(1.07f,1.53f,temp);
   color=mix(color,flame,sat(alpha/(alpha+gray+.00001f)));
  }
  return Heat{color*(alpha+gray),1-alpha-gray};
 }
 void flames(){
  int W=std::clamp(w/4,192,426),H=W*h/w;
  float s=cam.depth(core)-4.86f;
  constexpr int count=62;constexpr float stride=.151f;
  vector<Heat> F(W*H*count);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V dir=cam.d0+cam.dx*((i+.5f)*w/W-.5f)+cam.dy*((j+.5f)*h/H-.5f);
   Heat m;
   int idx=(j*W+i)*count;
   for(int k=0;k<count;k++){
    V p=cam.eye+dir*(s+k*stride);
    Heat n=sampleFlame(p);
    m.rgb+=n.rgb*m.trans;m.trans*=n.trans;
    F[idx+k]=m;
   }
  }
  auto get=[&](int i,int j,int k){return F[(j*W+i)*count+k];};
  auto lerp=[](Heat a,Heat b,float t){return Heat{mix(a.rgb,b.rgb,t),mix(a.trans,b.trans,t)};};
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int e=j*w+i;
   float z=std::clamp((d[e]-s)/stride-.5f,0.f,count-1.01f);
   float u=std::clamp((i+.5f)*W/w-.5f,0.f,W-1.001f);
   float v=std::clamp((j+.5f)*H/h-.5f,0.f,H-1.001f);
   int x=u,y=v,k=z;
   auto at=[&](int p,int q){return lerp(get(p,q,k),get(p,q,k+1),z-k);};
   Heat q=lerp(lerp(at(x,y),at(x+1,y),u-x),lerp(at(x,y+1),at(x+1,y+1),u-x),v-y);
   c[e]=c[e]*q.trans+q.rgb;
  }
 }
 void flakes(){
  for(int i=0;i<1460;i++){
   float age=frac(t*(1.2f+.98f*hash(i))+hash(i+4));
   float a=TAU*hash(i*3+7),r=1.53f+.81f*hash(i+21);
   float boost=hash(i+612);
   float amp=heat+.51f*flare;
   float y=.53f+age*(3.6f+3.6f*amp+3.6f*boost);
   float k=cos(a)*r,l=sin(a)*r;
   V p=V(k+.29f*sin(8*age+11*a)+.13f*y,y,l+.21f*sin(13*age+3*a));
   if(i<500)p=V(.78f*k+.5f*age,2.97f+age*5.56f,1.8f+.36f*l);
   float opacity=smooth(0,.11f,age)*smooth(1,.58f,age);
   if(i<500)opacity*=flare;
   if(opacity<.1f)continue;
   V q=p+V(.026f*cos(a*8)+.021f,.043f+boost*.083f,.034f*sin(a));
   V ember=V(7.5f,2.2f,.12f)*opacity;
   float thickness=(.0026f+.009f*fourth(hash(i+25)))*opacity;
   stroke(p,q,thickness,thickness*.44f,ember*.44f,ember);
  }
 }

 void paint(){
  float theta=mix(-.52f,.33f,smooth(-.12f,1.21f,t));
  float shock=gauss((t-.597f)/.082f);
  V eye=polar(10.39f-1.36f*sin(t*PI)+.45f*shock,PI*.5f-theta,2.07f+1.96f*t);
  V aim=V(.01f,4.32f+.24f*heat+.041f*shock*sin(93*t),.36f);
  cam.aim(w,h,eye,aim,41.3f+.73f*flare,0,V(.072f-.11f*t,1,0));
  distance();pyre();weave();horns();
  flames();flakes();
  bloom(.19f,.52f,.008f,.012f,V(1,.63f,.23f));
  bloom(.10f,.86f,.032f,.053f,V(1,.46f,.11f));
 }
};
}
void straw(int w,int h,int f){
 int s=ssq();osier::Solstice a(w*s,h*s,f/143.f);a.paint();a.rgb(w,h,.016f,.91f,f,1);
}
