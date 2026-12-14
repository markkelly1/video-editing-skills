#include "fibres.hpp"
// A cut through red alluvium at flood tide. Mud, root scars and pale
// feeder roots share the same coordinates before the slip.
struct Roots:Study{
 enum {CLAY,TURF,TORN,PEBBLE,BARK,ROOT,LEAF,POOL};
 Lip lip;
 V sun=unit(V(-.719f,.816f,-.431f));
 float t=0,sec=0;
 int frame=0;
 Mesh woods,mat;
 vector<float> stalk;
 struct Flood{float x,z,start,lift;};
 vector<Flood> wakes;
 struct Fragment{V p,v;float born,r,spin;};
 vector<Fragment> crumbs;
 template<class F>void pole(Mesh& m,int material,int n,int k,F centre,float r,float end,V tint,float phase){
  int start=m.v.size();
  m.loft(material,n,k,[&](float u){
   float a=mix(r,end,u)*(.96f+.095f*sin(phase+23*u)+.076f*noise(u*21,phase));
   return Mesh::Node{centre(u),V(a,a*(.921f+.088f*cos(37*u+phase)),a),tint};
  });
  if(material==BARK&&r>.048f){
   for(int j=0;j<=n;j++)for(int i=0;i<=k;i++){
    auto& v=m.v[start+j*(k+1)+i];
    float f=float(i)/k,along=float(j)/n;
    V axis=centre(along);
    float grooves=.087f*cos(TAU*(4*f+.179f*along))+.121f*noise(4*cos(TAU*f+phase),4*sin(TAU*f+phase)+1.13f*along);
    v.p+=grooves*(v.p-axis);
   }
  }
 }
 void leaf(Mesh& m,V p,V axis,V hue,float bend,float radius,float seed,bool distant=false){
  V side=unit(cross(axis,V(.243f,1,.135f)));
  float n=length(axis);
  m.grid(LEAF,distant?2:4,distant?4:7,[&](float u,float v){
   float s=2*u-1,h=sin(v*PI);
   float flare=powf(up(h),.64f)*radius;
   V blade=axis*v+(Y*bend+side*.23f*sin(seed))*(n*h);
   V curl=Y*(.21f*flare*abs(s)+.022f*sin(7*v+seed)*s);
   return Vertex{p+blade+side*(flare*s)+curl,hue,V(s,v,seed)};
  });
 }
 void shoot(Mesh& m,V p,float size,int n,RNG& r,bool far=false){
  float rot=r.span(0,TAU);
  V apex=p+V(r.s()*.193f,1,r.s()*.227f)*size;
  V mid=p+V(.13f*cos(rot),.459f,.11f*sin(rot))*size;
  V bark(.118,.123,.034);
  auto stem=[&](float u){return quad(p,mid,apex,u);};
  m.tube(BARK,6,4,stem,bark,size*.023f,size*.0031f);
  for(int i=0;i<n;i++){
   float v=(i+.349f)/n,angle=rot+i*2.394f;
   V direction=unit(V(sin(angle),-.491f+1.33f*v+r.s()*.391f,cos(angle)));
   float len=size*r.span(.266f,.851f)*(.852f+.281f*cos(PI*(v-.5f)));
   V hue=mix(V(.013,.064,.014),V(.233,.403,.019),r.r()*r.r());
   if(i%11==0)hue=mix(hue,V(.764,.367,.021),r.r()*.714f);
   leaf(m,stem(v),direction*len,hue,r.span(.092f,.304f),len*r.span(.107f,.251f),angle,far);
  }
 }
 void grove(){
  RNG r{161};
  V bark(.069,.034,.022);
  for(int j=0;j<64;j++){
   float x=r.span(-9.4f,9.4f),z=r.span(1.584f,9.719f);
   float rad=r.span(.08f,.427f);
   V foot(x,.712f,z);
   V bend=foot+V(r.s()*.243f,1.149f,r.s()*.36f);
   V tip=bend+V(r.s()*.714f,3.113f,r.s()*.77f);
   V tone=bark*r.span(.283f,.98f);
   auto trunk=[&](float u){return quad(foot,bend,tip,u);};
   pole(woods,BARK,19,9,trunk,rad*1.269f,rad*.494f,tone,j);
   for(int i=0;i<3;i++){
    V from=trunk(r.span(.239f,.5f)),to=foot+V(r.s()*1.29f,.108f,r.s()*.961f);
    to.z=max(1.01f,to.z);
    V knee=mix(from,to,.429f)+V(.072f,.163f,.061f);
    pole(woods,BARK,8,6,[&](float u){return quad(from,knee,to,u);},rad*.381f,rad*.201f,tone,j*5+i);
   }
   shoot(woods,foot+V(r.s()*.724f,.239f,r.s()*.54f),r.span(.41f,1.861f),13,r,true);
  }
  for(int i=0;i<149;i++){
   float x=r.s()*5.493f,z=r.span(1.231f,4.307f);
   float size=r.span(.066f,1.11f);
   shoot(woods,V(x,.984f,z),size,11,r,true);
  }
  // Large prop roots frame the retreating bank. Each leg divides into
  // a low arch and upright breathing roots under the tide.
  for(float s:{-1.f,1.f}){
   V p(s*1.637f,2.256f,.974f);
   auto leg=[&](V a,V b,V c,V d,float radius,int seed){
    pole(woods,BARK,29,13,[&](float u){return bez(a,b,c,d,u);},radius,.72f*radius,bark,seed);
   };
   leg(p+V(.21f*s,1.73f,.38f),p,p+V(-.51f*s,-.813f,-.627f),V(1.53f*s,.626f,.493f),.232f,6);
   leg(p+V(0,-.268f,-.151f),V(s*.94f,1.212f,-.08f),V(s*1.677f,1.07f,-.16f),V(s*1.431f,-.32f,-.48f),.137f,11);
   leg(V(s*1.396f,1.427f,.391f),V(s*1.793f,1.072f,.11f),V(s*2.39f,.59f,-.821f),V(s*2.091f,-.279f,-.91f),.116f,16);
   for(int i=0;i<26;i++){
    V a(s*r.span(1.433f,2.667f),-.341f,r.span(-1.286f,.126f));
    V b=a+V(-.112f*s,r.span(.516f,.869f),r.s()*.167f);
    V c=b+V(r.s()*.119f,r.s()*.19f,r.s()*.173f);
    V d=c+V(r.s()*.193f,-.847f,.217f);
    float rad=r.span(.021f,.073f);
    leg(a,b,c,d,rad,832+i);
    if(i%13==1)shoot(woods,bez(a,b,c,d,.41f),r.span(.078f,.164f),8,r);
   }
   for(int i=0;i<56;i++){
    float u=.5f+s*r.span(.541f,1.461f);
    V p=lip.material(u,1,r.r(),0);
    shoot(woods,p-Y*.041f,r.span(.071f,.621f),7,r);
   }
  }
  for(int j=0;j<66;j++){
   V p=lip.material(r.r(),1,r.span(.019f,.771f),0);
   float h=r.span(.043f,.146f);
   if(j==4||j==9||j==13)h=r.span(.157f,.253f);
   shoot(mat,p-Y*.023f,h,7,r);
   stalk.resize(mat.v.size(),p.x);
  }
  // Track a bronze flush on one sapling across the entire rupture.
  // Each shoot travels on its own patch of earth, including its stem.
  V p=lip.material(.364f,1,.293f,0)-Y*.041f;
  auto stem=[&](float u){return bez(p,p+V(-.053,.148,-.046),p+V(.047,.327,-.061),p+V(.031,.356,-.034),u);};
  mat.tube(BARK,16,6,stem,V(.147,.101,.007),.0097f,.0039f);
  for(int j=0;j<9;j++){
   float angle=j*2.881f+.61f;
   V q=stem(.318f+.082f*j);
   float len=.237f-.011f*j;
   V dir=unit(V(cos(angle),-.353f+.152f*j,sin(angle)));
   V c=j<6?V(.117,.327,.029):(j<8?V(.761,.344,.023):V(.919,.221,.037));
   leaf(mat,q,dir*len,c,.173f,len*.229f,angle);
  }
  stalk.resize(mat.v.size(),p.x);
  // Two trailing vines mark the exposed face from the first frame.
  for(int k=0;k<2;k++){
   float s=k==0?.117f:.691f;
   V a=lip.material(s,1,.237f,0);
   V b=lip.material(s,1,0,0)+V(-.033,.066,-.084);
   V c=b+V(k?.137f:-.067f,k?-.217f:-.129f,-.088);
   V d=c+V(k?-.098f:-.057f,k?-.166f:-.054f,-.041f);
   auto vine=[&](float u){return bez(a,b+V(0,.131,-.166),c,d,u);};
   mat.tube(BARK,21,6,vine,V(.061,.124,.027),.0051f,.0027f);
   int nodes=k?15:8;
   for(int o=0;o<nodes;o++){
    float u=(o+r.r()*.389f)/nodes;
    float len=(.071f+.048f*sin(PI*u))*r.span(.639f,1.27f);
    V dir=unit(V(o%2==0?1.f:-1.f,-.181f-u*.73f+r.s()*.56f,-r.r()));
    leaf(mat,vine(u),dir*len,mix(V(.019,.104,.014),V(.174,.347,.037),r.r()),.197f,len*r.span(.194f,.353f),o);
   }
   stalk.resize(mat.v.size(),a.x);
  }
  // The forest floor behind the torn bank.
  auto ground=[&](float u,float v){
   V p=lip.material(u,1,1,0);
   p.z+=v;
   p.y=mix(p.y,1.147f+.087f*fbm(4.08f*p.x,3.81f*p.z,4),ss(0,.56f,v));
   return p;
  };
  woods.grid(TURF,231,67,[&](float u,float v){
   V p=ground(5*u-2,12*v*v);
   return Vertex{p,p};
  });
  for(int j=0;j<27;j++){
   float u=r.span(-.24f,1.28f),v=r.span(.181f,.817f);
   V p=ground(u,v)-Y*.031f;
   shoot(woods,p,r.span(.058f,.184f),7,r);
  }
 }
 void erosion(Mesh& m){
  float erode=min(float(frame),Lip::release);
  auto soil=[&](float u,float v,float w,bool falls=false){
   V p=lip.material(u,v,w,erode);
   return Vertex{falls?lip.carry(p,frame):p,p,{u,v,w}};
  };
  m.grid(CLAY,349,41,[&](float u,float v){
   float x=5*u-2;
   V p=lip.material(x,0,0,erode);
   float y=mix(-.421f,p.y,v);
   float old=lip.notch(p.x,p.y,erode);
   p.z+=lip.notch(p.x,y,erode)-old+ss(1,.81f,v)*.039f*noise(11*p.x,17*y);
   p.y=y;
   return Vertex{p,p};
  });
  for(float s:{-1.f,1.f}){
   float edge=s<0?0.f:1.f;
   m.grid(CLAY,128,48,[&](float u,float v){return soil(edge+2*s*u,v,0);});
   m.grid(TURF,128,31,[&](float u,float v){return soil(edge+2*s*u,1,v);});
   m.grid(TORN,43,51,[&](float w,float v){return soil(edge,v,w);});
   m.grid(TORN,43,51,[&](float w,float v){return soil(edge,v,w,true);});
  }
  m.grid(TORN,138,48,[&](float u,float v){auto p=soil(u,v,1);p.p.z+=.004f;return p;});
  m.grid(TORN,138,34,[&](float u,float w){return soil(u,0,w);});
  m.grid(CLAY,138,48,[&](float u,float v){return soil(u,v,0,true);});
  m.grid(TURF,138,34,[&](float u,float w){return soil(u,1,w,true);});
  m.grid(TORN,138,48,[&](float u,float v){return soil(u,v,1,true);});
  m.grid(TORN,138,34,[&](float u,float w){return soil(u,0,w,true);});
  int n=m.v.size();
  int j=0;
  for(auto v:mat.v){
   float anchor=stalk[j++];
   V p=lip.carried(v.p,frame,anchor);
   V dir=lip.carried(v.p+v.n,frame,anchor)-p;
   float follow=ss(1.08f,1.412f,v.p.y);
   p+=V(.013f,.007f,.004f)*follow*sin(sec*4.7f+v.p.x*4);
   v.p=p;v.n=dir;
   m.v.push_back(v);
  }
  for(auto q:mat.t)m.t.push_back({q.a+n,q.b+n,q.c+n,q.mat});
 }
 void exposed(Mesh& m){
  RNG r{617};
  for(auto& tie:lip.ties){
   float phase=tie.phase,thick=tie.diameter;
   V a=tie.a,b=lip.carry(tie.b,frame);
   r.state=unsigned(7911+7*int((phase+PI)*2328));
   float paid=lip.exposed(tie,frame);
   float d=length(b-a);
   float slack=sqrt(up(sq(paid)-sq(d)))*.345f;
   float strength=ss(.221f,.718f,d);
   V ivory=mix(V(.447,.257,.107),V(.838,.599,.32),r.r());
   // Darkened collars enter freshly torn soil and divide into
   // neighbouring anchor roots just beneath the vegetation.
   V collar=a+V(.026f*sin(phase),-.029f,-.078f);
   for(int k:{-1,1}){
    V end=collar+V(.136f*k,-.051f,.199f);
    m.tube(ROOT,12,6,[&](float u){
     return quad(a-Y*.024f,collar-Z*.137f+X*(k*.081f),end,u);
    },ivory*.413f,thick*.86f,thick*.21f);
   }
   bool snapped=control&&frame>=Lip::failure(tie.b.x);
   auto fibre=[&](float u){
    float v=sin(PI*u);
    float twist=sin(8.73f*u+phase+sec*1.8f);
    V bend=V(.043f*sin(phase)*strength+.023f*twist,-slack-.012f*twist,.027f*cos(phase-7.12f*u));
    return mix(a,b,u)+bend*v + V(.013f*sin(27*u+phase),-.013f,-.067f)*bell(u-.09f,.106f)*strength;
   };
   if(snapped){
    float sink=ss(Lip::failure(tie.b.x),Lip::failure(tie.b.x)+11,frame);
    m.tube(ROOT,7,5,[&](float u){return a+V(.031f*sin(phase),-.162f*sink,-.151f)*u;},ivory,thick,thick*.37f);
    continue;
   }
   pole(m,ROOT,29,8,fibre,thick*1.036f,thick*.61f,ivory,phase);
   for(int k=0;k<6;k++){
    float from=r.span(.013f,.614f),to=r.span(from+.159f,.989f);
    float droop=r.span(.046f,.171f);
    float radius=r.span(.0028f,.0069f);
    bool torn=k%3==1;
    V offset=r.v()*V(.126f,.084f,.058f);
    auto twig=[&](float u){
     V p=fibre(mix(from,to,u));
     V q=p+offset*sin(PI*u);
     if(torn)q=mix(q,fibre(from)-Y*droop+offset*.45f,sq(u));
     q.y-=droop*sin(PI*u)*(.317f+.81f*slack);
     q.x+=.019f*sin(7.5f*u+phase+sec)*sin(PI*u);
     return q;
    };
    m.tube(ROOT,14,4,twig,ivory*r.span(.66f,1.29f),radius,radius*.146f);
   }
  }
  r.state=674321;
  for(int i=0;i<77;i++){
   float x=r.r(),v=r.span(.413f,.958f);
   V start=lip.material(x,v,1,54)-Z*.006f;
   V path(r.s()*.153f,-r.span(.036f,.274f),-r.span(.023f,.106f));
   float seed=r.r()*99;
   m.tube(ROOT,11,4,[&](float u){
    return start+path*u+V(.027f*sin(u*7.3f+seed),0,-.041f)*sin(PI*u);
   },V(.387,.147,.062)*r.span(.49f,1.307f),r.span(.0021f,.0081f),.00042f);
  }
 }
 void failure(){
  RNG r{378};
  for(int i=0;i<481;i++){
   float u=r.r();
   float born=i<108?r.span(.431f,2.17f):Lip::failure(.5f*(u-.5f)*3.64f)/24+r.span(.14f,1.971f);
   float size=.0097f+.084f*p4(r.r());
   V p;
   if(i<108)p=lip.material(u,r.r()*.24f,0,born*24)-Z*(size*.43f);
   else{
    V q=lip.material(u,r.span(.14f,.917f),1,54);
    p=q-Z*.013f;
   }
   V speed(r.s()*.341f,.13f+r.r()*.67f,-r.span(.09f,.691f));
   crumbs.push_back({p,speed,born,size,r.s()*21});
   float enter=(speed.y+sqrt(max(0.f,sq(speed.y)+19.62f*(p.y-.12f))))/9.81f;
   if(i%4==0)wakes.push_back({p.x+speed.x*enter,p.z+speed.z*enter,born+enter,size});
  }
 }
 void falling(Mesh& m){
  for(auto& c:crumbs){
   float age=sec-c.born;
   if(age>.82f)continue;
   age=up(age);
   V p=c.p+c.v*age-Y*(4.905f*age*age);
   if(p.y<-.1f)continue;
   Axes a=rx(c.spin*age)*ry(4*age);
   m.globe(PEBBLE,6,4,[&](V n,float u,float v){
    return Vertex{p+a*n*c.r*(1+.39f*noise(n.x*3,c.spin+n.z)),c.p+n*c.r};
   });
  }
 }
 void stone(Mesh& m,V p,V local,float rad,float phase){
  m.globe(PEBBLE,6,4,[&](V n,float u,float v){
   V chip=n*rad*V(.919f,.691f,1.19f)*(1+.249f*noise(n.x*4,n.y*3+phase));
   return Vertex{p+chip,local+chip};
  });
 }
 void gravel(Mesh& m){
  RNG r{883};
  for(int i=0;i<829;i++){
   float u=r.r(),v=r.r(),w=r.r();
   float y=.0061f+.031f*p4(r.r());
   float k=r.r();
   V p;
   if(i<390)p=lip.material(u,v,1,54)-Z*(y*.219f);
   else if(i<583)p=lip.material(u,v,1,54);
   else if(i<718)p=lip.material(u,v*.834f,0,min(54,frame));
   else p=lip.material(u,1,w,54);
   if(i<390)stone(m,p,p,y,k*12);
   if(i>=390)stone(m,lip.carry(p,frame),p,y,k*21);
  }
 }
 Roots(int w,int h):Study(w,h){grove();failure();}
#include "tidal.hpp"
};
