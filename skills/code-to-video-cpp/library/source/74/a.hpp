// A matched pair of angled bullet tips. The die embosses and deposits wax
// only on the portion reached by the cut crest of the facing stick.
struct FilmA final:Stage {
 using Stage::Stage;
 enum { WAX=100,CUT,FORM,SLIVER,CHROME,RIB,FILLET,GROOVE,ENAMEL };
 V rose=rgb(0xe94b68),plum=rgb(0x7c0b3d),gold=rgb(0xe4af83),burgundy=rgb(0x460c25);
 float press,load,lift,swipe,gap,show;
 V top,bottom;
 M L,H;
 const float R=.69f;
 const V axis=norm(V{-.505f,1,0}),lateral={axis.y,-axis.x,0};
 void move(int k,M rot,V off){for(;k<int(verts.size());k++){Vertex& v=verts[k];v.p=off+rot*v.p;v.n=rot*v.n;}}
 // Perfectly smooth radius at the transition from a planed ellipse to the barrel.
 V face(float a,float radius)const{return V{radius*cosf(a)/axis.y,0,radius*sinf(a)};}
 V barrel(float a,float d)const{return (lateral*cosf(a)+Z*sinf(a))*R+axis*d;}
 float join(float a)const{return -R*cosf(a)*lateral.y/axis.y;}
 struct Stamp{float height,intensity,veins,engrave;};
 Stamp lips(float x,float z)const{
  float u=x/.558f,b=abs(u),y=-z-.021f*sinf(5*x)-.012f;
  float taper=pos(1-powf(b,1.88f));
  float top=taper*(.187f+.127f*gauss(b,.342f,.236f));
  float base=-.232f*powf(taper,1.26f);
  float line=.016f+.029f*gauss(b,.453f,.209f)-.052f*taper;
  float gap=.011f+.009f*taper;
  float depth=min({top-y,y-base,abs(y-line)-gap,(1-b)*.421f});
  float outline=s(-.012f,.015f,depth);
  float r=sat((y-line)/(top-line+.017f)),v=sat((line-y)/max(.025f,line-base));
  float swell=sin(pi*max(r,v));
  float theta=u*(1+.713f*sq(y))+.061f*y*sin(27*u);
  float crease=s(.16f,.021f,cyc(theta*21.5f+.104f*sin(theta*55)))*s(.027f,.171f,abs(y-line));
  float edge=s(.057f,.014f,abs(depth-.014f));
  float bulge=outline*(.061f+.061f*pos(swell)+.011f*edge-.009f*crease);
  return {bulge,outline,crease,edge};
 }
 float residue(float x,float z)const{
   return (.061f*gauss(z,.211f,.029f)*s(.14f,.389f,x)*s(.548f,.396f,x));
 }
 void tip(bool donor){
  float j=donor?1.f:-1.f;
  V body=donor?plum:rose;
  grid(WAX,172,57,[&](float u,float v){
    float a=tau*u,depth=mix(join(a)+j*.111f,j*1.749f,v);
    V p=barrel(a,depth);
    return Vertex{p,body,{a,depth,j}};
  },true);
  grid(FILLET,172,19,[&](float u,float v){
    float a=tau*u;V start=face(a,R-.112f),edge=face(a,R),end=edge+axis*(j*.111f);
    V p=bez(start,edge,end,v);
    return Vertex{p,body,{a,v,j}};
  },true);
  // A rectangular disk map avoids a pole at the centre of the stamp.
  grid(donor?FORM:CUT,196,174,[&](float u,float v){
    float a=2*u-1,b=2*v-1;float x=(R-.112f)*a*sqrtf(1-.5f*b*b)/axis.y,z=(R-.112f)*b*sqrtf(1-.5f*a*a);
    Stamp relief=lips(x,z);
    float val=relief.intensity;
    float ridge=relief.height;
    if(donor){
      ridge*=1-.182f*load;
      ridge-=residue(x,z)*load;
    }else{
      Stamp trace=lips(x-.023f*load,z+.007f*load);
      ridge=(.87f*relief.height+.13f*trace.height)*load*.74f;
      val=trace.intensity;
    }
    float h=control?(-j*.016f*press*s(.581f,.531f,sqrtf(sq(axis.y*x)+sq(z)))):-ridge;
    float cut=donor?-1.f:1.f;
    return Vertex{{x,h,z},body,{x,z,cut*val}};
  });
  // Turned, stepped gold ferrule and dense vertical fluting.
  M ax=orient(axis,Z);
  auto drum=[&](int m,float d,float width,float radius,V c,float bevel=.011f){
    disc(m,axis*(j*d),axis,radius,width,c,bevel,112);
  };
  drum(GROOVE,1.25f,.094f,.719f,burgundy);
  drum(CHROME,1.527f,.351f,.797f,gold,.021f);
  drum(RIB,1.733f,.196f,.822f,gold,.011f);
  drum(ENAMEL,2.612f,.703f,.91f,donor?burgundy:rgb(0xbe2e5d),.057f);
  drum(CHROME,1.937f,.043f,.914f,gold,.019f);
  drum(CHROME,2.056f,.012f,.913f,gold,.009f);
  for(float d:{1.185f,1.24f,1.419f,1.484f})ring(CHROME,axis*(j*d),ax,.794f,.014f,gold,110);
  for(int k=0;k<98;k++){
    float a=tau*k/98;
    V v=ax*V{.819f*cosf(a),.819f*sinf(a)};
    bar(CHROME,v+axis*(1.539f*j),v+axis*(1.899f*j),.013f,gold,6);
  }
  for(int k=0;k<21;k++){
    float a=tau*k/21;
    auto at=[&](float t,float d){return ax*V{.912f*cosf(t),.912f*sinf(t),j*d};};
    for(float e:{-1,1})tube(CHROME,19,6,[&](float u){return at(a+.108f*e*sinf(pi*u),2.172f+.871f*u);},gold,.005f);
  }
 }
 void petal(){
  if(control||load<.01f)return;
  // Cut out a long crescent at the right of the lower lip. Its base stays
  // moulded to the recipient while the free edge relaxes like a petal.
  float part=s(.456f,.721f,t),wave=.19f*gauss(t,.733f,.107f);
  auto ribbon=[&](float q,float v,float side){

    float a=(3.49f+wave)*q;
    float x=.154f+mix(.339f*q,.188f*sinf(a),part);
    float z=.167f-.067f*q+.171f*part*q;
    float dst=-lips(.154f+.339f*q*(1-part),.167f-.067f*q*(1-part)).height*.741f*load;
    float h=dst+.004f+.181f*part*(1-cosf(a));
    float wid=(.048f+.028f*sinf(pi*q))*s(1.046f,.762f,q);
    V tangent=norm(V{.339f*(1-part)+.188f*part*3.49f*cosf(a),.181f*part*3.49f*sinf(a),-.067f+.171f*part});
    V wing=norm(Z-tangent*dot(tangent,Z));
    V n=norm(cross(wing,tangent));
    return V{x,h,z}+wing*((v-.5f)*wid*2)+n*(.017f*side*(1-.69f*q)+.018f*sq(2*v-1)*q);
  };
  for(float j:{1,-1}){
    grid(SLIVER,94,24,[&](float u,float v){return Vertex{ribbon(u,v,j),plum,{u,v,j}};});
    grid(SLIVER,94,3,[&](float u,float v){return Vertex{ribbon(u,(1+j)*.5f,v*2-1),plum*.8f,{u,v,0}};});
  }
 }
 void setup()override{
  press=s(.257f,.466f,t)*s(.61f,.502f,t);
  load=s(.338f,.455f,t);
  lift=s(.524f,.875f,t);
  swipe=.034f*(s(.36f,.556f,t)-.33f);
  gap=.731f*(1-s(.019f,.419f,t))+.034f+.886f*lift;
  show=s(.541f,.901f,t);
  float side=.794f*(1-s(.002f,.411f,t))+.884f*lift;
  bottom={.5f*side,-.49f*gap+.281f*show,-.066f};
  top={-.5f*side+swipe,.51f*gap+.281f*show+1.36f*s(.677f,.974f,t),-.066f};
  L=rx(.126f*(1-s(0,.23f,t))+.813f*show)*rz(-.191f*show)*ry(.219f*show);
  H=rx(-.608f*(1-s(.028f,.366f,t))-.429f*lift)*rz(-.123f*lift);
  int start=verts.size();tip(true);move(start,H,top);
  start=verts.size();tip(false);petal();move(start,L,bottom);
  float approach=s(.037f,.445f,t);
  V focus=mix(V{0,0,0},bottom+L*V{.006f,-.022f,0},show);
  V eye=focus+V{1.215f-.673f*show,1.237f-.811f*gauss(t,.427f,.129f)+.826f*show,6.34f-.891f*approach};
  view(eye,focus,7.158f-4.033f*approach-.569f*show+.36f*s(.879f,1.f,t),focus,13.3f,.067f-.192f*s(.221f,.847f,t));
  sun({-.89f,1.194f,.737f},{0,0,0},3.72f);
  softness=.094f;grain=1.276f;keep=.326f;vignette=.111f;exposure=1.034f;bloom=.029f;
 }
 V background(float x,float y)override{
  float u=x/rw,v=y/rh;
  return mix(V{302,298,284},V{217,207,203},s(.018f,1.194f,.86f*v+.37f*u))+
    V{38,45,57}*gauss(u-.271f*v,.517f,.186f);
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
  if(dot(n,e)<0)n=-n;
  float f=pow4(1-sat(dot(n,e)));V r=reflect(-e,n);
  float a=ao(x,y,n,z);
  float strip=s(.253f,.14f,abs(r.x+.56f))*s(-.34f,.17f,r.z);
  float edge=s(.139f,.044f,abs(r.y-.348f))*s(-.18f,.53f,r.x);
  float slot=s(.281f,.21f,abs(r.x+.02f+.326f*r.y))*s(-.21f,.56f,r.z);
  if(m==CHROME||m==RIB){
   float noise=sin(271*uv.z+3*uv.x);
   V metal=mix(V{33,13,19},c,s(-.43f,.55f,r.y)*.746f+.19f);
   return (metal*(.883f+.119f*noise+.466f*s(.17f,.06f,abs(r.z+.641f)))+V{186,129,82}*(.66f*strip+.94f*edge+.774f*slot+.19f*f))*a;
  }
  if(m==ENAMEL||m==GROOVE){
    return c*(.57f+.38f*sat(n.y))+V{166,139,144}*(.641f*slot+.79f*strip+.381f*f);
  }

  float transferred=0,groove=0,relief=0;
  if(m==CUT||m==FORM){
    Stamp d=lips(uv.x-(m==CUT?.023f*load:0),uv.y+(m==CUT?.007f*load:0));
    groove=d.veins;relief=d.intensity;
    if(m==CUT){
     float pigment=.96f+.081f*noise2(uv.x*82,uv.y*92)-.136f*groove;
     transferred=sat(relief*load*pigment);
     c=mix(c,plum,transferred);
    }
    if(m==FORM)c=mix(c,rose,d.intensity*(.113f*load+.08f*d.engrave));
  }
  float micro=noise2(289*uv.x,301*uv.y),flake=noise2(603*uv.x,518*uv.y);
  float striae=noise2(uv.x*188,uv.y*3.1f);
  if(m==CUT||m==FORM)striae=noise2(uv.x*5,uv.y*284);
  float velvet=.029f*micro+.041f*flake+.019f*striae;
  n=norm(n+V{velvet*.337f,.018f*striae,.022f*micro});
  float stamp=shade(p,n);
  float shadow=a*(.61f+.39f*stamp);
  V k=norm(V{-.734f+.69f*t,.854f,1.12f});
  float diffuse=.433f+.682f*sat(.223f+.815f*dot(k,n));
  float line=pow4(sat(dot(n,norm(k+e))));
  float highlight=pow8(line);
  float glint=s(.791f,.962f,flake)*(.154f+.72f*line);
  float lateral=gauss(r.x+.249f*r.y,.027f,.217f);
  float broad=gauss(r.x+.31f*r.y,-.792f,.257f);
  float gloss=.271f*broad+.283f*lateral+.417f*highlight+.26f*f+.246f*glint+.081f*edge;
  if(m==SLIVER)gloss*=1.45f;
  if(m==CUT||m==FORM)gloss*=.764f-.193f*groove;
  V out=c*((1+velvet)*(diffuse-.085f*groove)*shadow);
  out+=V{204,128,125}*(gloss*shadow)+V{77,35,24}*(sq(sat(-n.x))*.42f*a);
  out+=V{56,13,26}*(.64f*sat(1-dot(k,n))*a);
  return out;
 }
};
