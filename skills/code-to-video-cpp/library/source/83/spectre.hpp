// Sunlight and shadow in an inclined bank of cloud.
struct Spectre:Study{
 enum {STONE,GRASS,SHALE,FLEECE,HORN,EYE,HAIR,HOOF};
 const V beam{.431,-.134,1},sun=unit(-beam),ivory{.861,.779,.624},slate{.071,.052,.038};
 template<class T>static T cue(float f,std::initializer_list<std::pair<float,T>> keys){
  auto a=keys.begin();if(f<=a->first)return a->second;
  for(auto b=a+1;b<keys.end();a++,b++)if(f<=b->first)return mix(a->second,b->second,ss(a->first,b->first,f));
  return (keys.end()-1)->second;
 }
 float rim(int side,float z)const{return side*(.786f+.061f*noise(z*4,side)+.123f*sq(z)+.031f*noise(14*z,17*side));}
 float floorY(int side,float x,float z)const{return (side>0?-.108f:0)+.032f*fbm(6*x,7*z,4)-.093f*sq(z)-.049f*ss(1.92f,3.2f,abs(x));}
 Mesh crags;
 Frame distance;
 Spectre(int w,int h):Study(w,h),distance(w*2,h+h/2){
  RNG rng{959};
  for(int side:{-1,1}){
   crags.grid(STONE,141,167,[&](float u,float v){
    float z=-1.9f+3.11f*v,x=rim(side,z)+side*(5.142f*u);
    float y=floorY(side,x,z);
    return Vertex{{x,y,z},V(.34,.236,.114),V(x,y,z)};
   });
   crags.grid(SHALE,129,167,[&](float u,float v){
    float z=-1.9f+3.11f*v,x=rim(side,z),y=floorY(side,x,z);
    float fracture=fbm(6*z+.74f*u,14*u,6)+.24f*fbm(21*z,27*u,4);
    x+=side*(.067f*fracture*ss(0,.056,u)-.147f*u);
    y-=u*3.26f;
    z+=.027f*noise(y*6,z*4)*ss(.0,.08,u);
    V rock=mix(V(.061,.044,.037),V(.276,.184,.112),.45f+.39f*fracture);
    return Vertex{{x,y,z},rock,{x,y,z}};
   });
   crags.grid(SHALE,91,51,[&](float u,float v){
    float z=1.21f,x=rim(side,z)+side*(5.142f*u),y=floorY(side,x,z)-2.96f*v;
    return Vertex{{x,y,z},V(.143,.071,.043),V(x,y,z)};
   });
   for(int j=0;j<464;j++){
    float z=rng.span(-1.61f,1.12f),x=rim(side,z)+side*rng.span(.01,4.96f);
    V p(x,floorY(side,x,z),z);float r=rng.span(.018,.146);
    if(abs(z)<.295f)r*=.21f;
    V c=mix(V(.044,.033,.032),V(.238,.168,.102),rng.r());
    crags.globe(STONE,8,5,[&](V q,float u,float v){
     V b=p+V(sp(q.x,.57f),sp(q.y,.56f),sp(q.z,.61f))*V(r,.59f*r,.89f*r)*(.912f+.237f*noise(4*q.x,6*q.z));
     return Vertex{b,c,b};
    });
   }
   for(int j=0;j<1191;j++){
    float z=rng.span(-1.22f,1.19f);if(abs(z)<.2f)continue;
    float x=rim(side,z)+side*rng.span(.003f,4.785f);
    V p(x,floorY(side,x,z),z);
    float h=rng.span(.018,.096);
    V dry=mix(V(.095,.086,.023),V(.511,.31,.073),rng.r());
    for(int k=0;k<10;k++){
     V a=p+rng.v()*V(.041,.009,.04);
     V b=a+V(-.021f+rng.s()*.051f,h*rng.span(.32,1.11),rng.s()*.037f);
     crags.strut(GRASS,a,b,.0061f,.0006f,dry,3);
    }
   }
  }
  // Cache the cliff walls looking down into the snow-fed gorge.
  int nx=distance.w,ny=distance.h;
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++)distance(i,j)=V(1.31f,.897f,.438f);
  constexpr int rows=721;
  vector<float> last(nx,-10000),row(nx);
  float z0=0;
  for(int j=0;j<rows;j++){
   float z=1873.f*expf(-.00463f*j),step=z/(.651f*nx);
   float strait=-.163f*z*sin(2.63f*logf(z)+.61f);
   for(int i=0;i<nx;i++){
    float x=(i-.5f*nx)*step;
    float g=fbm(x*.006f,z*.008f,6);
    float h=fbm((x+.21f*z)*.0211f,z*.016f,5);
    float rough=fbm((x+.189f*z)*.14f,z*.089f,4);
    float r=abs(x-strait+19*g+4*h);
    float hills=-248+.657f*r+.16f*z+33*g+11*h+3*rough;
    float peak=301.f-.81f*abs(x+453-.32f*(z-1211.f))-.48f*abs(z-1212.f)+41*g+13*h;
    float crag=187.f-.97f*abs(x-207+.42f*(z-761.f))-.78f*abs(z-786.f)+28*g+14*h+3*rough;
    float saddle=-.138f*z-158.f+.539f*abs(x)+25*g+10*h;
    row[i]=max(-194.f,smoother(max(saddle,hills),max(peak,crag),92.f));
   }
   for(int i=1;i<nx-1&&j>0;i++){
    float x=(i-.5f*nx)*step;
    float nx1=(row[i+1]-row[i-1])/(2*step);
    V n=unit(V(-nx1,1,-(last[i]-row[i])/(z0-z)+nx1*x/z));
    float scatter=fbm(.09f*x,.07f*z,4);
    float sunlit=up(dot(n,unit(V(-.69,.55,-.4))));
    float pine=ss(-.8,.52,scatter);
    V col=mix(V(.086,.074,.077),V(.215,.174,.088),pine)*(.22f+sunlit*1.917f);
    col+=V(.036,.065,.136)*up(n.y);
    if(row[i]<-193.99f)col=V(.031,.202,.219)*(.83f+.37f*scatter);
    else if(row[i]>-73)col=mix(col,V(.576,.592,.61),ss(.774,.951,n.y)*ss(-73,133,row[i]+scatter*12));
    col=mix(col,V(.287,.377,.468),1-expf(-z*.00151f));
    int a=int(ny*(.093f-1.26f*row[i]/z)),b=int(ny*(.093f-1.26f*last[i]/z0));
    for(int k=max(0,min(a,b));k<=min(ny-1,max(a,b));k++)distance(i,k)=col;
   }
   z0=z;last.swap(row);
  }
  distance.blur(1,1);
 }
 struct Action{
  float f,tx,lean,drop,turn;
  V body;
  Axes R;
  Action(float f):f(f){
   tx=(f-54)/33;
   float phase=sat(tx);
   float x=cue<float>(f,{{0,-1.641f},{24,-1.402f},{37,-1.465f}});
   if(f>37)x=quad(-1.465f,-1.435f,-1.02f,ss(37,54,f)*.23f+.77f*sat((f-37)/17));
   if(f>=54)x=-1.02f+.04835f*(f-54);
   if(f>92)x=quad(.8173f,1.312f,1.535f,sat((f-92)/20));
   if(f>112)x=cue<float>(f,{{112,1.535f},{127,1.569f},{143,1.602f}});
   float lift=.532f*4*phase*(1-phase);
   float y=cue<float>(f,{{0,.607f},{23,.601f},{40,.482f},{54,.69f},{87,.568f},{95,.433f},{111,.534f},{133,.541f},{143,.527f}});
   lean=cue<float>(f,{{0,-.045f},{26,-.087f},{41,.084f},{53,.264f},{66,.135f},{79,-.209f},{88,-.255f},{99,-.053f},{111,.059f},{143,.01f}});
   drop=cue<float>(f,{{0,.073f},{21,-.121f},{32,-.187f},{46,-.087f},{57,.132f},{74,.092f},{93,-.11f},{106,.048f},{133,.166f},{143,.139f}});
   turn=ss(114,141,f);
   R=rz(lean)*ry(.037f+.031f*cos(f*.105f));
   body={x,y+lift,.017f*sin(f*.091f)};
  }
  V operator()(V a)const{return body+R*a;}
 };
 void goat(Mesh& m,const Action& pose){
  float f=pose.f;
  RNG rng{27};
  auto tuft=[&](V p,V n,float h,V c,float width){
   V d=unit(n*.33f+V(-.37f+.19f*rng.s(),-.86f,.23f*rng.s()));
   V a=unit(cross(d,n))*(width*.5f);
   if(norm2(a)<1.e-9f)a=X*.001f;
   V b=unit(cross(a,d))*.139f*width;
   int k=m.v.size();
   V q=p+d*h+.064f*n*h;
   m.v.push_back({p-a,c,{},n});m.v.push_back({p+a,c,{},n});
   m.v.push_back({mix(p,q,.49f)+b,c*1.05f,{},n});m.v.push_back({q,c*.84f,{},n});
   m.t.push_back({k,k+1,k+2,HAIR});m.t.push_back({k,k+2,k+3,HAIR});m.t.push_back({k+1,k+2,k+3,HAIR});
  };
  // Fur clusters start on the actual skinned surfaces, including their normals.
  auto coat=[&](int first,int n,float height){
   int end=m.v.size();
   for(int i=0;i<n;i++){
    const Vertex v=m.v[first+int(rng.r()*(end-first))];V n=unit(v.n);
    if(dot(v.p-pose.body,n)<0)n=-n;
    V p=v.p+rng.v()*.009f;
    tuft(p,n,rng.span(.28f,1.07f)*height,v.c*rng.span(.63,1.142),rng.span(.004,.013));
   }
  };
  int first=0;
  vector<V> sections={{-.49,.013,.02},{-.409,.023,.173},{-.287,.008,.221},{-.103,.002,.232},{.119,.028,.276},{.306,.072,.257},{.411,.092,.159},{.459,.121,.017}};
  m.grid(FLEECE,39,45,[&](float u,float v){
   float a=TAU*u;V q=path(sections,v);
   float thick=.995f+.042f*fbm(q.x*11,sin(a)*5,3);
   V p(q.x,q.y+q.z*sin(a)*thick,q.z*cos(a)*.733f*thick);
   return Vertex{pose(p),ivory*(.864f+.14f*sin(a)),p};
  },true);
  coat(first,3336,.105f);
  V tail=pose({-.42,.113,0});
  m.loft(FLEECE,12,14,[&](float u){
   return Mesh::Node{tail+pose.R*V(-.151f*u,.102f*u-.033f*u*sin(.21f*f),.009f*u),.013f+.041f*sin(PI*u),ivory};
  });
  // The climbing hooves are keyed in world space. Hocks and carpi close
  // the chain independently at each leg rather than carrying the body.
  for(int side:{1,-1})for(bool fore:{true,false}){
   float lag=side>0?.88f:-.43f;
   float h=f-lag;
   float z=side*.114f;
   float obstacle=fore?1.089f+.081f*side:1.046f+.11f*side;
   V toe;
   if(fore){
    float x0=-1.07f+.085f*side-.238f*(1-ss(7,24,h));
    toe=cue<V>(h,{{0,{x0,0,z}},{42,{x0,0,z}},{52,{-.65f,.293f,z}},{61,{-.38f,.668f,z}},{70,{.389f,.693f,z}},{78,{.784f,.539f,z}},{87,{obstacle,-.108f,z}},{97,{obstacle,-.108f,z}},{105,{1.429f,.052f,z}},{115,{1.931f+side*.078f,-.108f,z}}});
    toe.y+=.093f*window(7,13,16,24,h);
    toe.x+=side*.093f*window(48,54,79,86,h);
   }else{
    V root(-1.93f+.071f*side,.0f,z),push(-1.399f+.053f*side,.0f,z);
    toe=cue<V>(h,{{0,root},{23,root},{31,mix(root,push,.484f)+Y*.118f},{40,push},{54,push},{59,{-1.297f,.208f,z}},{69,{-.967f,.789f,z}},{80,{-.136f,.621f,z}},{90,{.415f,.143f,z}},{95,{.793f,.061f,z}},{100,{obstacle,-.108f,z}},{104,{obstacle,-.108f,z}},{113,{1.26f+.096f*side,-.108f,z}}});
    toe.y+=.087f*window(104,108,109,113,h);
    toe.x+=side*.138f*window(55,64,82,94,h);
   }
   float set=ss(.74,.896,abs(toe.x));
   toe.y+=set*(floorY(toe.x>0?1:-1,toe.x,toe.z)+(toe.x>0?.108f:0));
   float lift=fore?window(43,56,62,73,h):window(54,62,79,98,h);
   float anklePitch=(fore?-1.37f:-.919f)*lift;
   Axes hoof=rz(anklePitch);
   V fetlock=toe+hoof*V(-.043,.091,0);
   V hip=pose({fore?.283f:-.285f,.046f,.111f*side});
   V d=fetlock-hip;float len=length(d);d=d/max(len,.0001f);
   float l0=fore?.227f:.239f,l1=.219f,l2=.21f,total=l0+l1+l2;
   if(len>total-.001f){
    V shift=d*(len-total+.001f);
    float flex=ss(-.07f,.311f,toe.y);
    hip+=shift*(1-flex);fetlock-=shift*flex;toe-=shift*flex;
    len=total-.001f;
   }
   float span=mix(.924f,.995f,ss(.537f,total,len))*(l1+l2);
   float gap=clip(span,max(.121f,abs(len-l0)+.001f),min(l1+l2-.001f,len+l0-.001f));
   float w=(sq(len)+sq(l0)-sq(gap))/(2*len);
   V norm=unit(V(-d.y,d.x,0))*(fore?-1:1);
   V a=hip+d*w+norm*sqrt(up(sq(l0)-sq(w)));
   V q=unit(fetlock-a),sideways=unit(V(-q.y,q.x,0))*(fore?1:-1);
   float k=(sq(gap)+sq(l1)-sq(l2))/(2*gap);
   V b=a+q*k+sideways*sqrt(up(sq(l1)-sq(k)));
   first=m.v.size();
   m.loft(FLEECE,22,17,[&](float u){
    float thick=.013f+.109f*powf(up(sin(PI*u)),.561f)*(1.17f-.52f*u);
    V p=quad(hip+pose.R*V(.0,.118,-.023*side),hip+V(-.012f,-.092f,.043f*side),mix(a,b,.216f),u);
    return Mesh::Node{p,{thick,thick*.813f,thick},ivory*.893f};
   },Z);
   coat(first,381,.066f);
   auto shin=[&](V x,V y,float r,float e,V shade){
    m.loft(FLEECE,12,11,[&](float u){
     float radius=mix(r,e,u)*(1+.15f*cos(u*TAU));
     return Mesh::Node{mix(x,y,u),radius,shade*(1-.24f*u)};
    },Z);
   };
   shin(a,b,.058f,.033f,ivory*.78f);shin(b,fetlock,.031f,.023f,ivory*.733f);
   m.oval(FLEECE,b,{.036,.043,.034},ivory*.71f,{},12);
   m.oval(FLEECE,fetlock,{.023,.03,.024},ivory*.611f,{},12);
   shin(fetlock,toe+hoof*V(.0,.032,0),.021f,.029f,slate);
   for(float j:{-1.f,1.f})m.globe(HOOF,12,7,[&](V q,float u,float v){
    V p(.043f*sp(q.x,.76f)-.018f*q.y,.029f+.03f*sp(q.y,.67f),.015f*q.z+.014f*j);
    return Vertex{toe+hoof*p,slate*.44f,p};
   });
  }
  V nape=pose({.207,.101,0});
  V poll=pose({.473f-.095f*pose.drop,.297f+pose.drop,-.013f-.093f*pose.turn});
  first=m.v.size();
  m.loft(FLEECE,23,26,[&](float u){
   float r=.213f-.119f*u;V p=quad(nape,(poll+nape)*.5f+Y*.047f,poll,u);
   return Mesh::Node{p,{r,.736f*r,r},ivory};
  },Z);coat(first,1229,.131f);
  Axes R=pose.R*ry(.176f+.769f*pose.turn)*rz(-.554f+pose.drop*1.51f);
  auto face=[&](V q){return poll+R*q;};
  m.globe(FLEECE,37,22,[&](V q,float u,float v){
   V p=V(.105f+.211f*q.x,.001f+q.y*(.124f-.046f*q.x),.097f*q.z*(1-.31f*q.x));
   return Vertex{face(p),mix(ivory,V(.395,.289,.193),ss(.132f,.319f,p.x)),p};
  });
  m.oval(HOOF,face({.295,-.008,0}),{.034,.039,.051},V(.037,.022,.018),R,19);
  m.oval(FLEECE,face({.195,-.056,0}),{.112,.052,.053},ivory*.718f,R,22);
  for(int side:{-1,1}){
   V socket=face({.105,.034,.091f*side});
   m.oval(FLEECE,socket,{.034,.028,.012},V(.103,.066,.035),R,18);
   m.oval(EYE,socket+R*Z*(side*.009f),{.022,.018,.008},V(.052,.027,.009),R,20);
   m.oval(EYE,socket+R*V(.002f,.001f,.017f*side),{.018,.006,.002},V(.003),R,14);
   m.oval(EYE,socket+R*V(-.005f,.006f,.019f*side),.0047f,V(1.13),R,8);
   m.tube(HOOF,15,6,[&](float u){return face(quad(V(.309,-.024,.027*side),V(.26,-.068,.054*side),V(.219,-.06,.069*side),u));},slate,.004,.002f);
   m.loft(FLEECE,22,11,[&](float u){
    float r=.003f+.047f*sin(u*PI);
    V p(-.133f*u,.04f+.009f*sin(.13f*f+side)*u,.075f*side+.164f*u*side);
    return Mesh::Node{face(p),{r,r*.351f,r},mix(ivory,V(.383,.196,.093),u)};
   },X);
   auto hook=[&](float u){
    return face(bez(V(.001,.083,.061*side),V(-.051,.161,.077*side),V(-.181,.287,.098*side),V(-.296,.276,.135*side),u));
   };
   m.loft(HORN,49,12,[&](float u){
    float r=.001f+.033f*powf(up(1-u),.743f)*(.963f+.068f*sin(u*71));
    return Mesh::Node{hook(u),V(r),mix(V(.165,.103,.062),V(.022),ss(.017,.41,u))};
   },Z);
  }
  for(int i=0;i<85;i++){
   V p=face({rng.span(.13,.207),-.083f,rng.s()*.036f});
   V q=p+V(-.061f+.029f*sin(f*.162f),-.159f+rng.s()*.061f,.02f*rng.s());
   m.strut(HAIR,p,q,.0053f,.0006f,ivory*rng.span(.48f,1.11f),3);
  }
 }
 // A tilted bank magnifies the vertical separation of the solar rays.
 Frame silhouette(const Mesh& m,float cx){
  Buffer s(862,556);
  s.paint<true>(m,[&](V p){V a=p-beam*p.z;return V(431+(a.x-cx)*277,511-a.y*245,9-p.z);});
  Frame out(s.w,s.h);
  for(int i=0;i<s.w*s.h;i++)out.px[i]=float(s.q[i].k>=0);
  out.blur(2,2);return out;
 }
 V mist(V d,V eye,const Frame& shadow,float cx,float t){
  float angle=length(unit(d)-unit(beam));
  float slope=d.y+beam.y*(-d.z);
  float zs=eye.y-beam.y*eye.z;
  float h=(7.136f+.79f*zs-eye.z)/(d.z-.79f*slope);
  h=clip(h,6.1f,24.5f);
  V mid=eye+d*h;
  V billow=mid*V(.742f,1.092f,.821f)-V(4.269f*t,-.387f*t,0);
  float turbulence=fbm3(billow+V(.3f,.381f,.324f)*noise3(3.01f*billow),5);
  turbulence+=.159f*fbm3(billow*3.04f,3);
  float veil=ss(-.58f,.419f,turbulence+.837f-2.47f*ss(.721f,1.f,t)+.29f*noise(mid.x*.82f,1.3f*mid.y+t));
  V q=mid+d*mix(-.117f,.131f,turbulence);
  float ink=0,tau=0,body=0;
  for(int k=0;k<5;k++){
   V p=q+d*((k-2)*.064f);
   V u=p-beam*p.z;
   float w=bell(k-2,1.69f)*(.864f+.316f*noise3((p-V(2.97f*t,0,1.23f*t))*1.83f));
   tau+=w;body+=w*sat(1-.2f*k);
   float v=0;
   if(!control&&abs(u.x-cx)<1.43f&&u.y>-.143f&&u.y<2.07f)v=shadow.sample(431+(u.x-cx)*277,511-u.y*245).x;
   ink+=v*w;
  }
  ink/=max(tau,.001f);
  float ringRad=angle+.00186f*turbulence;
  auto bow=[&](float r,float w){
   return V(bell(ringRad-r-.007f,w),bell(ringRad-r,w),bell(ringRad-r+.007f,w));
  };
  V ring=(bow(.096,.0072f)+bow(.127,.0091f)*.49f+bow(.161,.0106f)*.213f)*clip(.71f+.416f*turbulence,.24f,1.19f);
  V sky=mix(V(.411,.533,.59),V(.02,.081,.194),ss(.155f,.631f,angle));
  V c=sky*(.677f+.337f*turbulence)+V(1.068,.534,.202)*(bell(angle,.112f)*.879f)+ring*V(1.164,.694,.587);
  c=c*(1-.973f*ink)+V(.014,.031,.059)*ink;
  float alpha=1-expf(-1.338f*tau*veil);
  V land=distance.sample(distance.w*(.5f+.651f*d.x/d.z),distance.h*(-1.26f*d.y/d.z+.093f));
  return mix(land,c,alpha);
 }
 V shade(Vertex b,int mat,V eye,const Shadow& sh,float t){
  V n=b.n;if(dot(n,eye)<0)n=-n;
  float vis=sh.test(b.p+n*.005f,2.31f,1.31f);
  float dotL=up(dot(n,sun)),edge=p4(1-up(dot(n,eye)));
  V key=V(1.88,1.371,.842)*(dotL*.86f+.061f)*vis;
  V ambient=V(.151,.218,.309)*(.667f+.312f*n.y);
  float rough=fbm3(b.uv*(mat==STONE?31.f:19.f),3);
  V col=b.c*(ambient+key)*(.942f+.154f*rough);
  if(mat==EYE)return b.c;
  if(mat<=SHALE){
   float dust=fbm(b.p.x*4+.833f*rough,b.p.z*4.2f-b.p.y,3);
   float lichen=ss(.21,.88,dust-.129f*rough)*ss(-.07,.84,n.y);
   col=mix(col,V(.181,.249,.037)*(.821f+.25f*rough)*(ambient+key),lichen);
   if(mat==GRASS)col+=V(.187,.091,.016)*vis*edge;
   col*=.84f+.21f*noise3(b.p*141);
   if(mat==STONE)col*=.796f+.732f*ss(-.024f,.097f,b.p.y-floorY(b.p.x>0?1:-1,b.p.x,b.p.z));
   return mix(col,V(.103,.153,.172),ss(-.39f,-2.41f,b.p.y));
  }
  if(mat==FLEECE||mat==HAIR){
   col+=V(.149,.107,.062)*vis*(.422f+edge);
   float pattern=fbm3(b.uv*117.f,3);
   col*=.911f+.136f*pattern;
   col+=V(.042,.091,.139)*edge;
  }
  if(mat==HORN)col+=V(.159,.142,.089)*p16(up(dot(n,unit(eye+sun))));
  return col;
 }
 void draw(int frame)override{
  float t=frame/143.f;
  Action a(frame);Mesh goatRig;goat(goatRig,a);
  int w=W*2,h=H*2;
  V eye(-1.813f+1.568f*ss(.06,.972,t),3.412f,-7.62f);
  V t0=eye+V(.174f-.035f*ss(.36,.93,t),-.247f-.015f*ss(.7,1,t),1);
  Lens l(eye,t0,w,h,w*1.199f);
  Shadow sh(sun,a.body,3.81,882);sh.paint(goatRig);sh.paint(crags);
  Frame cloud=silhouette(goatRig,a.body.x);
  Buffer z(w,h);z.paint(crags,l);
  int cragCount=crags.t.size();
  Buffer g(w,h);g.paint(goatRig,l);
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V sum,mistColor;bool sky=false;
   for(int k=0;k<4;k++){
    int x=2*i+(k&1),y=2*j+(k>>1);
    auto r=z.at(x,y),s=g.at(x,y);
    if(max(r.z,s.z)==0){
     if(!sky)mistColor=mist(l.ray(2*i+.5f,2*j+.5f),eye,cloud,a.body.x,t);
     sky=true;sum+=mistColor;
    }else{
     auto& m=r.z>s.z?crags:goatRig;Sample b=r.z>s.z?r:s;
     auto p=z.get(m,b);
     sum+=shade(p,m.t[b.k].mat,unit(eye-p.p),sh,t);
    }
   }
   film(i,j)=sum*.25f;
  }
  // Crumbs fall loose as the last rear hoof leaves the ledge.
  RNG rng{722};
  for(int j=0;j<53;j++){
   float age=(frame-rng.span(53,59))*.023f;
   if(age<0||age>1.17f)continue;
   V p(-.856f+rng.s()*.061f,-.046f,rng.s()*.181f);
   p+=V(rng.span(.167,1.06),rng.span(.14,1.22),rng.s()*.43f)*age-Y*(4.905f*age*age);
   V q=l(p);
   if(q.z<z.at(q.x,q.y).z)continue;
   float radius=rng.span(.003,.021)*l.f*.5f*q.z;
   spot(film,q.x*.5f,q.y*.5f,radius,V(.083,.05,.021),.936f);
  }
  print(film,.088,.426,.869,.011,17);
 }
};
