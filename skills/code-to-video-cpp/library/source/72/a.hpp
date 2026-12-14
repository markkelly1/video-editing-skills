// Jointless automotive shoulder, an active air brake and a travelling light vault.
struct FilmA final: Stage {
 using Stage::Stage;
 enum { CLEAR=100,WINDSCREEN,LOUVRE,SHADOW,TYRE,WING,PRISM,STRUT };
 const V black=rgb(0x111622),chrome=rgb(0xc3ccd6);
 float brake,tilt,travel,spd,wing,dive;
 V led;
 struct Rotor { V center;vector<Vertex> v;vector<Face> tr; };
 vector<Rotor> wheels;
 float distanceAt(float t)const{
   float b=sat((t-.45f)/.21f);
   return 15.3f*t-14.45f*(.21f*b*b*b*(1-.5f*b)+pos(t-.66f))+29*sq(pos(t-.9f));
 }
 // Rasterise only rotating metal seventeen times through the shutter.
 // The main depth buffer holds still parts including calliper, tyre and hub.
 void composite()override{
   constexpr int shots=17;
   struct Fragment{float z;int tri;float a,b;};
   for(const Rotor&r:wheels){
    V mid=screen(r.center);
    int margin=int(cam.focal*.181f/max(.25f,mid.z-.4f))+4;
    int lo=max(0,int(mid.x)-margin),hi=min(w,int(mid.x)+margin),bottom=max(0,int(mid.y)-margin),top=min(h,int(mid.y)+margin);
    int ww=hi-lo,hh=top-bottom;
    if(ww<=0||hh<=0)continue;
    vector<V> proj(r.v.size()),delta(ww*hh);
    vector<Fragment> layers(ww*hh);
    for(int k=0;k<shots;k++){
     float q=(k+.5f)/shots-.5f;
     float d=(distanceAt(t+.79f*q/143)-travel)/.374f;
     M rot=rx(-d);
     V jitter{-.5f+.82f*(frac(k*.618034f)-.5f),-.5f+.82f*(frac(k*.414214f)-.5f),0};
     for(size_t i=0;i<r.v.size();i++)proj[i]=screen(r.center+rot*(r.v[i].p-r.center))+jitter;
     for(int y=bottom;y<top;y++)for(int x=lo;x<hi;x++)layers[(y-bottom)*ww+x-lo]={depths[y*w+x].z+.0007f,-1,0,0};
     for(size_t i=0;i<r.tr.size();i++){
      Face f=r.tr[i];V a=proj[f.a],b=proj[f.b],c=proj[f.c];
      int xl=max(lo,int(ceilf(min({a.x,b.x,c.x})))),xr=min(hi-1,int(floorf(max({a.x,b.x,c.x}))));
      int yl=max(bottom,int(ceilf(min({a.y,b.y,c.y})))),yr=min(top-1,int(floorf(max({a.y,b.y,c.y}))));
      if(xl>xr||yl>yr)continue;
      V e=b-a,g=c-a;float det=e.x*g.y-e.y*g.x;
      if(abs(det)<1e-9f)continue;
      for(int y=yl;y<=yr;y++)for(int x=xl;x<=xr;x++){
       float u=((x-a.x)*g.y-(y-a.y)*g.x)/det,v=((y-a.y)*e.x-(x-a.x)*e.y)/det;
       if(u<-.00001f||v<-.00001f||u+v>1.00001f)continue;
       float z=a.z+u*e.z+v*g.z;Fragment& d=layers[(y-bottom)*ww+x-lo];
       if(z<d.z)d={z,int(i),u,v};
      }
     }
     for(int y=bottom;y<top;y++)for(int x=lo;x<hi;x++){
      int i=(y-bottom)*ww+x-lo;auto f=layers[i];if(f.tri<0)continue;
      Face tr=r.tr[f.tri];const auto&A=r.v[tr.a];const auto&B=r.v[tr.b];const auto&C=r.v[tr.c];
      auto interp=[&](V a,V b,V c){return a+(b-a)*f.a+(c-a)*f.b;};
      V normal=rot*norm(interp(A.n,B.n,C.n)),color=interp(A.col,B.col,C.col);
      V p=r.center+rot*(interp(A.p,B.p,C.p)-r.center);
      V m=tr.m==MATTE?V{12,16,21}:material(METAL,p,normal,norm(cam.eye-p),color,{},x*2,y*2,f.z);
      if(tr.m==PRISM)m=V{265,132,38};
      delta[i]+=m-image[y*w+x];
     }
    }
    for(int y=bottom;y<top;y++)for(int x=lo;x<hi;x++)image[y*w+x]+=delta[(y-bottom)*ww+x-lo]/shots;
   }
 }

 // Rounded haunches and an inset wrap round greenhouse.
 float breadth(float z)const{return 1.003f+.112f*gauss(z,1.36f,.61f)+.078f*gauss(z,-1.42f,.62f)-.133f*s(1.64f,2.52f,abs(z));}
 float cut(float z)const{
  float q=abs(abs(z)-1.42f);
  return .102f+(.265f+sqrtf(pos(.444f*.444f-sq(q))))*s(.46f,.428f,q);
 }
 V body(float z,float r)const{
  float hip=.734f+.139f*gauss(z,1.39f,.69f)+.129f*gauss(z,-1.42f,.48f)-.09f*s(1.5f,2.51f,-z)-.044f*s(1.61f,2.28f,z);
  float cabin=s(-1.63f,-.095f,z)*s(1.96f,.21f,z);
  float center=.695f+.578f*cabin+.058f*s(.65f,1.6f,z)-.184f*s(1.24f,2.51f,-z);
  float width=breadth(z),o=cut(z),d=pos(hip-.042f-o);
  float waist=.067f*bell((z+.08f)/.8f);
  std::array<V,13> section={V{-.255f,center-.008f},V{0,center},V{.255f,center-.008f},V{.478f,center-.026f},V{.590f,center-.048f*cabin},V{.694f,mix(hip-.057f,center,.57f)},V{.801f,hip-.021f},V{.889f,hip+.014f},V{.970f,hip+.005f},V{1,hip-.035f},V{1-waist*.6f,hip-.04f-d*.32f},V{.992f-waist,hip-.042f-d*.74f},V{.973f-waist*.45f,o}};
  V a=cat(section,(1+11*abs(r))/12);
  float x=a.x*width;
  return {signum(r)*x,a.y,z-.171f*sq(x)*s(1.78f,2.33f,z)+.284f*sq(x)*s(-1.75f,-2.34f,z)};
 }
 void wheel(int sign,float a){
  V c{sign*.901f,.374f,a*1.42f};V axis=X*sign;M R=orient(axis);
  float spin=-travel/.374f*sign;
  auto at=[&](float r,float b,float d){return c+R*V{r*cosf(b),r*sinf(b),d};};
  std::array<V,10> profile={V{.279f,-.148f},V{.33f,-.152f},V{.366f,-.14f},V{.374f,-.109f},V{.374f,.106f},V{.365f,.137f},V{.329f,.15f},V{.293f,.147f},V{.277f,.14f},V{.275f,.116f}};
  grid(TYRE,96,30,[&](float u,float v){V pr=cat(profile,v);V p=at(pr.x,tau*u,pr.y);p.y=max(.002f,p.y);return Vertex{p,rgb(0x1c2029),{pr.x,pr.y,u*tau-spin}};},true);
  disc(METALDARK,c,axis,.283f,.08f,rgb(0x333846),.009f,68);
  disc(STEEL,c+axis*.09f,axis,.236f,.006f,rgb(0x767a82),.002f,64);

  ring(STEEL,c+axis*.136f,R,.283f,.009f,chrome,84);
  ring(METALDARK,c+axis*.127f,R,.268f,.012f,rgb(0x434957),80);
  block(LACQUER,c+V{.104f*sign,.041f,.188f*a},{.013f,.095f,.045f},rgb(0xff4a05),.012f,rx(-.2f*a));
  int first=verts.size(),start=faces.size();
  for(int i=0;i<22;i++)for(int h=0;h<2;h++)disc(MATTE,at(.194f+.023f*h,spin+tau*(i+.5f*h)/22,.097f),axis,.0045f,.002f,black,.001f,6);
  for(int i=0;i<7;i++){
   float b=spin+tau*i/7;
   for(float j:{-1,1}){
    grid(METAL,9,12,[&](float u,float v){
      float q=b+.22f*sign*v+.101f*j*s(.13f,.92f,v);
      float d=.132f-.016f*(1-v)+.015f*sinf(v*pi);
      V p=at(.033f+.244f*v,q,d)+(at(1,q+pi/2,0)-c)*(.016f*spow(cosf(u*tau),.52f)*(1-.56f*v))+axis*(.011f*spow(sinf(u*tau),.52f));
      return Vertex{p,mix(rgb(0x485060),chrome,s(-.12f,.48f,sinf(u*tau))),{u,v}};
    },true);
   }
   disc(STEEL,at(.049f,b,.147f),axis,.0075f,.005f,chrome,.002f,8);
  }
  tube(PRISM,14,6,[&](float u){return at(.27f,spin+.414f*u,.147f);},rgb(0xffa427),.0065f);
  if(sign*cam.eye.x>1.f){
   Rotor r{c,vector<Vertex>(verts.begin()+first,verts.end()),vector<Face>(faces.begin()+start,faces.end())};
   for(auto &f:r.tr){f.a-=first;f.b-=first;f.c-=first;}
   wheels.push_back(std::move(r));
  }
  verts.resize(first);faces.resize(start);
  disc(METAL,c+axis*.124f,axis,.064f,.022f,chrome,.004f);
  disc(LACQUER,c+axis*.147f,axis,.032f,.002f,black);
  ring(LAMP,c+axis*.151f,R,.026f,.0024f,led*.47f,28,5);
 }
 void coachwork(){
  // The same section parametrises the roof, rear quarter and wheel cut.
  grid(CLEAR,176,238,[&](float u,float v){
    float z=mix(-2.37f,2.31f,v),r=2*u-1;
    return Vertex{body(z,r),black,{r,z,0}};
  });
  for(float j:{-1,1}){
    for(float z:{-1.42f,1.42f}){
     grid(SHADOW,80,2,[&](float u,float v){V a=body(z+mix(-.474f,.474f,u),j);return Vertex{a-X*(v*j*.39f)-Y*(.019f*v),black,{u,v}};});
     tube(METALDARK,90,6,[&](float u){return body(z+mix(-.473f,.473f,u),j);},rgb(0x313440),.009f);
     disc(SHADOW,{j*.68f,.39f,z},X,.423f,.025f,black);
    }
    // rocker, glass trim, intakes and mirror
    block(METALDARK,{.945f*j,.124f,0},{.071f,.041f,.975f},rgb(0x444958),.016f);
    bar(LAMP,{1.016f*j,.134f,-.92f},{1.016f*j,.134f,.92f},.003f,led*.45f);
    for(int k=0;k<3;k++){
     tube(METALDARK,32,7,[&](float u){V q=body(mix(.44f,.88f,u),j*(.85f+.031f*k+.027f*u));return q+X*(.007f*j);},rgb(0x323642),.015f,.023f);
    }
    tube(METALDARK,45,8,[&](float u){return body(mix(-.93f,.89f,u),j*(.471f-.026f*sq(2*u-1)))+Y*.004f;},rgb(0x464d57),.010f);
    for(float side:{1,-1})tube(SHADOW,30,6,[&](float u){return body((side>0?.43f+.17f*u:-.91f+.16f*u),j*mix(.47f,.985f,u));},black,.004f);
    tube(METAL,18,8,[&](float u){return bez(body(-.86f,.48f*j),V{j*.987f,.81f,-.84f},V{j*1.128f,.94f,-.81f},u);},rgb(0x929ba8),.023f,.016f);
    ell(CLEAR,{1.143f*j,.948f,-.813f},{.15f,.054f,.082f},black,ry(.23f*j),32);
    ell(METAL,{1.153f*j,.946f,-.774f},{.128f,.043f,.046f},chrome,ry(.22f*j),24);
   }
   for(float end:{1,-1}){
    float z=end>0?2.31f:-2.37f;
    grid(CLEAR,154,10,[&](float u,float v){
      V a=body(z,(u-.5f)*1.45f);
      return Vertex{{a.x*(1-.08f*v),mix(a.y,.13f,v),a.z-end*(.1f*v-.027f*sinf(pi*v))},black,{u,z,2}};
    });
   }
   block(SHADOW,{0,.191f,0},{.84f,.093f,1.99f},black,.035f);
   // Tail lenses shaped to the same retreating deck curve.
   auto lathe=[&](float u,float v,float z){float a=u*2-1;return V{.951f*a,.532f+.056f*pow4(a)+v,2.328f-.18f*sq(a)+z};};
   grid(LOUVRE,105,6,[&](float u,float v){return Vertex{lathe(u,mix(-.177f,.116f,v),-.011f),black,{u,v}};});
   for(int j=0;j<2;j++)tube(LAMP,100,9,[&](float u){return lathe(u,.061f-.042f*j,.004f);},led*(j?.54f:1.f),j?.006f:.013f);
   for(int j=0;j<74;j++){
    float u=(j+.5f)/74;
    if(abs(u-.5f)<.24f)continue;
    bar(LAMP,lathe(u,-.001f,.004f),lathe(u+signum(u-.5f)*.007f,-.044f-.029f*abs(u-.5f),.004f),.006f,led*(.48f+.37f*brake),6);
   }
   for(float j:{-1,1}){
    bar(LAMP,lathe(.5f+j*.041f,-.029f,.012f),lathe(.5f,-.078f,.012f),.009f,led*.75f);
    for(float q:{.604f,.764f}){
     V p{q*j,.297f,2.275f-.19f*sq(q)};
     disc(SHADOW,p,Z,.079f,.044f,black);
     ring(STEEL,p+Z*.042f,{},.074f,.009f,chrome,36);
     ring(METAL,p+Z*.044f,{},.061f,.004f,rgb(0x905034),36);
    }
   }
   block(METALDARK,{0,.154f,2.098f},{.921f,.07f,.125f},rgb(0x363c49),.044f);
   for(int j=-4;j<=4;++j){
    float q=j*.11f;
    block(METALDARK,{q,.192f,2.21f},{.011f,.093f,.166f},rgb(0x4b5060),.01f,rx(-.27f));
   }
   tube(METALDARK,80,9,[&](float u){return lathe(u,-.387f,.008f);},rgb(0x414855),.031f);
 }
 void airbrake(){
  // Parallel rams and articulated lower links carry a lenticular blade.
  float h=.811f+.323f*wing,z=2.116f+.106f*wing;
  auto foil=[&](float x,float a){return V{x,h+.075f*pow4(x),z-.166f*x*x}+rx(-.06f-.48f*wing)*V{0,.032f*sinf(a)+.054f*sq(cosf(a)),.219f*cosf(a)};};
  for(float j:{-1,1}){
   V b{.546f*j,.654f,2.034f},a=foil(.563f*j,3.8f);
   bar(STRUT,b,a,.038f,black,14);
   bar(STEEL,mix(b,a,.43f),a,.041f,chrome,14);
   bar(METALDARK,b+Z*.173f,foil(.563f*j,5.f),.024f,rgb(0x656675),12);
   block(WING,{j*.993f,h+.078f,z-.166f},{.014f,.056f,.222f},black,.011f,rx(-.06f-.48f*wing));
  }
  grid(WING,48,100,[&](float u,float v){V p=foil(1.99f*(v-.5f),tau*u);return Vertex{p,black,{u,v}};},true);
  tube(LAMP,88,8,[&](float u){return foil((u-.5f)*1.98f,0)+Z*.006f;},led*(.22f+.73f*brake),.0065f);
 }
 void setup()override{
  brake=s(.452f,.503f,t)*s(.94f,.87f,t);
  wing=curve(t,{{0,0},{.46f,0},{.618f,1.048f},{.664f,.986f},{.735f,1},{.836f,1},{.999f,.107f}});
  
  // Integrate the braking profile so the floor, lamps and wheels never reverse.
  wheels.clear();travel=distanceAt(t);
  spd=15.3f-14.45f*s(.45f,.66f,t)+58*pos(t-.9f);
  // Pitch about a point aft of the leading axle. Keep the wheels planted.
  dive=curve(t,{{0,0},{.455f,0},{.557f,1},{.66f,.42f},{.711f,.548f},{.883f,.374f},{.951f,-.187f},{1,-.063f}});
  tilt=-.072f*dive;
  led=V{231,15,11}+V{327,57,35}*brake;
  // Stay broadside through the dive, arc past the tail after it settles.
  float ang=-1.24f+.505f*s(-.085f,.61f,t)+1.398f*s(.557f,1.068f,t);
  V target{0,.504f+.023f*dive,.11f+1.18f*s(.562f,.827f,t)-.44f*s(.84f,1.09f,t)-.176f*gauss(t,.545f,.06f)};
  V eye=target+ry(ang)*V{0,1.17f+.97f*gauss(t,.283f,.177f)-.583f*gauss(t,.56f,.111f)+.56f*gauss(t,.785f,.109f)-.55f*s(.79f,1.01f,t),6.4f-.65f*t};
  float span=6.32f-1.94f*s(.535f,.806f,t)+.893f*s(.829f,1.066f,t);
  view(eye,target,span,target,1.6f,-.036f*(1-t)+.029f*gauss(t,.57f,.124f));
  sun({-.7f,2,1.18f},{0,.35f,0},6.4f);
  bloom=.105f;grain=1.55f;vignette=.32f;keep=.88f;exposure=1.055f;
  sky=rgb(0x859ebd);ground=rgb(0x625263);edge=V{.74f,.78f,.88f};
  coachwork();airbrake();
  for(auto &a:verts){a.p=rx(tilt)*(a.p+Z*1.149f)-Z*1.149f;a.n=rx(tilt)*a.n;}
  for(int j:{-1,1}){
   for(int a:{-1,1})wheel(j,a);
   V lower{j*.842f,.499f,1.436f},upper=rx(tilt)*V{j*.829f,.795f,2.697f}-Z*1.149f;
   bar(METALDARK,lower,upper,.047f,rgb(0x424451),12);
   bar(STEEL,mix(lower,upper,.58f),upper,.029f,rgb(0x807675),12);
   tube(RUBBER,92,5,[&](float u){float q=tau*6*u;return mix(lower,upper,.48f+.51f*u)+V{.075f*cosf(q),0,.075f*sinf(q)};},rgb(0x99451e),.011f);
  }
 }
 // Exact cylindrical intersection against a row of luminous arches. Widen
 // their filter with the reflected path length and the lens shutter.
 V vault(V p,V r,float blur,bool direct=false)const{
  float v=p.y-.47f;
  float a=max(.00004f,sq(r.x)+sq(r.y)),b=p.x*r.x+v*r.y,c=sq(p.x)+v*v-18.49f;
  float d=(-b+sqrtf(pos(b*b-a*c)))/a;
  V q=p+r*d;
  float u=travel-q.z,w=q.y-.47f;
  float period=.51f-.123f*s(4,10,u);
  float h=sat((u-4)/6);float coord=.51f*u-.123f*(6*h*h*h*(1-.5f*h)+pos(u-10));
  float strip=cyc(coord),soft=clamp(blur*(1+.108f*d)+.26f*spd*period/143,.012f,.22f);
  float neon=s(.082f+soft,.082f-soft,strip);
  float housing=s(.144f+soft,.144f-soft,strip);
  float mask=s(55.f,17.f,d);
  float glare=gauss(strip,0,.166f);
  float across=s(.04f,.24f,q.y);
  float aa=direct?0.f:(control?1.f:s(.10f,.272f,blur*(1+.108f*d)));
  neon=mix(neon,.164f,aa);housing=mix(housing,.288f,aa);glare=mix(glare,.294f,aa);
  float rail=s(.074f,.017f,abs(q.y-.51f));
  float cov=pow4(sat(w*.255f));
  V stage=mix(rgb(0x435170),rgb(0x101522),housing)*(.67f+.25f*cov);
  float fin=s(.022f+.54f*soft,.022f-.54f*soft,abs(strip-.225f));
  fin=mix(fin,.088f,aa)*(direct?.74f:.156f);
  V src=V{107,130,152}*fin+V{267,281,309}*(neon*(.65f+.35f*across));
  if(direct){
    float seam=cyc(w*1.71f);
    stage=stage*(.9f+.11f*noise2(w*55,u*3)-.32f*s(.064f,.014f,seam)+.18f*s(.021f,.006f,abs(seam-.063f)));
    stage+=V{44,54,69}*s(.022f,.004f,abs(strip-.167f));
  }
  return mix(V{116,134,165},stage+src+V{31,38,49}*glare+V{211,47,18}*rail,mask);
 }
 V background(float x,float y)override{
   V r=norm(ray(x,y)),eye=cam.eye;
   if(r.y<-.0001f){
    V p=eye+r*(-eye.y/r.y);
    if(abs(p.x)<4.264f){
     float z=p.z-travel,xx=abs(p.x);
     float tile=cyc(p.x*.7f),b=cyc(z*.273f);
     float stain=noise2(p.x*31,z*.92f),dust=noise2(p.x*313,z*22);
     float occ=1-.89f*s(1.58f,.88f,xx)*s(2.83f,1.88f,abs(p.z));
     occ*=1-.81f*gauss(xx,.95f,.214f)*gauss(abs(p.z),1.42f,.47f);
     float light=s(.15f,.03f,abs(xx-2.24f))+.38f*s(.043f,.004f,abs(xx-2.49f));
     V base=V{43,51,65}*(.98f+.09f*stain+.13f*dust-.31f*s(.005f,.0005f,tile)-.16f*s(.023f,.002f,b))+V{121,137,159}*light;
     V refl=vault(p,reflect(r,Y),.093f);
     V col=base+refl*((.093f+.25f*pow4(1+r.y))*(.9f+.071f*stain+.11f*dust));
     col+=led*((.142f+.263f*brake)*gauss(xx,.57f,.793f)*gauss(p.z,2.91f,1.07f)*(.9f+.19f*stain+.093f*dust));
     return col*occ;
    }
   }
   return vault(eye,r,.012f,true);
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(m==SHADOW)return V{7,9,14};
   if(m==LAMP)return c;
   if(dot(n,e)<0)n=-n;
   float f=pow4(1-sat(dot(n,e)));
   V d=reflect(-e,n);
   if(m==CLEAR||m==WING||m==STRUT){
    float a=abs(uv.x),q=uv.y;
    float glass=0,seal=0,vent=0;
    if(uv.z<1&&m==CLEAR&&q!=0){
     float k=min({a-.286f,.456f-a,(q+1.22f-.23f*sq(a/.46f))*.42f,(.914f-q-.23f*sq(a/.46f))*.47f});
     float back=min({(.322f-a),.55f*(q-.452f-.13f*sq(a/.31f)),.52f*(1.69f-q-.35f*sq(a/.32f))});
     float front=min({.30f-a,.69f*(-q-.287f),.38f*(q+1.48f-.39f*sq(a/.32f))});
     float seam=max({k,back,front});
     glass=s(0,.004f,seam);seal=s(.005f,.001f,abs(seam));
     vent=s(.23f,.21f,a)*s(1.64f,1.68f,q)*s(2.01f,1.93f,q)*s(.37f,.28f,cyc(q*19));
    }
    auto curvature=[&](int i){
       Sample hit=samples[i];if(hit.i<0)return .019f;
       Face tr=faces[hit.i];if(tr.m!=m)return .013f;
       V k=norm(verts[tr.a].n*(1-hit.u-hit.v)+verts[tr.b].n*hit.u+verts[tr.c].n*hit.v);
       return sqrtf(pos(1-abs(dot(k,n))));
    };
    int i=y*rw+x;
    float area=.026f+3.61f*(curvature(i+(x<rw-2?2:-2))+curvature(i+(y<rh-2?2:-2)*rw));
    V ref=d.y>-.065f?vault(p,d,area):mix(V{24,30,45},V{90,107,126},s(-.69f,-.047f,d.y));
    float key=pow4(sat(n.y)),aof=ao(x,y,n,z);
    V l=V{5,7,10}+ref*(.57f+.43f*f+.047f*key-.089f*glass)+V{1,8,14}*glass+V{21,24,33}*key;
    if(glass>.1f&&q>.5f){
      float heat=s(.159f,.012f,cyc(14*q+sq(a)*3));
      l=l*(1-.123f*heat*s(.6f,.65f,q));
    }
    l+=V{86,99,116}*gauss(d.y,.077f,.039f)*sat(abs(d.x)*3);
    if(m==WING){
     float rib=s(.14f,.56f,abs(uv.y-.5f))*s(.22f,.04f,cyc(uv.y*44));
     l+=led*((.047f+rib*.072f)*brake);
    }
    return mix(l*(.33f+.67f*aof),V{10,13,18},max(seal,vent)*.91f);
   }
   if(m==LOUVRE){return V{8,10,16}+V{29,33,42}*s(.22f,.33f,cyc(uv.y*11))+led*(.105f*gauss(uv.y,.826f,.216f));}
   if(m==TYRE){
     float g=s(.005f,.001f,abs(uv.x-.315f))+.6f*s(.004f,.001f,abs(uv.x-.34f));
     return V{17,20,26}*(.48f+sat(n.y*.75f+.42f)+.4f*g+.1f*noise(p*98))+V{29,34,43}*f;
   }
   if(m==STEEL||m==METAL){
    return c*(.14f+.65f*sat(d.y)+.13f*sat(-d.y))+vault(p,d,.094f)*(.226f+.13f*f);
   }
   return Stage::material(m,p,n,e,c,uv,x,y,z);
 }
};
