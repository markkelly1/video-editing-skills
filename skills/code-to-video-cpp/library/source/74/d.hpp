// Split level product photograph. Rays see either a front wall of water,
// the moving upper interface, or both. All glass optics are reconstructed
// from the reflected and transmitted paths. No textures or backplates.
struct FilmD final:Stage{
 using Stage::Stage;
 enum { SURFACE=100,DROP };
 struct Hit{float t=1.e4f;int m=0;V p{},n{};};
 float impact=.563f,drop,immersion,force,crown,second,wet,pass;
 V bottle;
 M rot;
 const float ior=control?1.f:1.333f;
 const V body={.814f,.765f,.428f};
 const float floorY=-1.539f,front=2.242f;
 V transmission(V d,V n,float eta)const{
   if(dot(n,d)>0)n=-n;
   float a=-dot(n,d),k=1-eta*eta*(1-a*a);
   if(k<=0)return reflect(d,n);
   return d*eta+n*(eta*a-sqrtf(k));
 }
 float sdRound(V p,V b,float r)const{
  V q=abs3(p)-b+gray(r);
  return len(V{pos(q.x),pos(q.y),pos(q.z)})+min(0.f,max({q.x,q.y,q.z}))-r;
 }
 V bevelNormal(V p,V b,float r)const{
  V q=abs3(p)-b+gray(r);
  return norm(V{copysignf(pos(q.x),p.x),copysignf(pos(q.y),p.y),copysignf(pos(q.z),p.z)});
 }
 // Slab intersection, then polish only the rounded arrises.
 void box(Hit&h,V o,V d,V c,V b,float r,int m)const{
   V p=o-c,id{1/(d.x+1.e-13f),1/(d.y+1.e-13f),1/(d.z+1.e-13f)};
   V t=(-p)*id,half=abs3(id)*b;
   float enter=max({t.x-half.x,t.y-half.y,t.z-half.z,.00004f}),leave=min({t.x+half.x,t.y+half.y,t.z+half.z,h.t});
   if(enter>=leave)return;
   for(int k=0;k<19;k++){
    V q=p+d*enter;float s=sdRound(q,b,r);
    if(s<.00011f){h={enter,m,q,bevelNormal(q,b,r)};return;}
    enter+=s/max(.163f,-dot(bevelNormal(q,b,r),d));
    if(enter>=leave)return;
   }
 }
 void drum(Hit&h,V o,V d,V c,float r,float half,int m)const{
  V p=o-c;
  float A=d.x*d.x+d.z*d.z,B=p.x*d.x+p.z*d.z,C=p.x*p.x+p.z*p.z-r*r;
  float D=B*B-A*C;
  if(D<0)return;
  float entry=(-B-sqrtf(D))/A,exit=(-B+sqrtf(D))/A;
  float a=-p.y/(d.y+.0000001f),b=half/abs(d.y+.0000001f);
  float q=max(entry,a-b);
  if(q<.0001f||q>=min({exit,a+b,h.t}))return;
  V f=p+d*q;
  V n=norm(V{f.x,0,f.z});
  if(q>entry)n=Y*signum(f.y);
  h={q,m,f,n};
 }
 Hit trace(V origin,V ray)const{
    Hit h;V a=rot.inv(origin-bottle),b=rot.inv(ray);
    box(h,a,b,{},body,.105f,1);
    drum(h,a,b,Y*.808f,.288f,.081f,2);
    drum(h,a,b,Y*.957f,.219f,.108f,3);
    box(h,a,b,Y*1.215f,{.439f,.195f,.286f},.051f,4);
    drum(h,origin,ray,Y*(floorY-.119f),1.346f,.119f,5);
    return h;
 }
 // Strip banks, paired cards and a dark flag around the far wall.
 V studio(V p,V r)const{
   float k=gauss(r.x+.32f*r.y,-.667f,.141f);
   float j=s(.192f,.098f,abs(r.x-.57f+.17f*r.y))*s(-.08f,.29f,r.z);
   float f=s(.084f,.031f,abs(r.y-.508f-.19f*r.z));
   float top=pow4(sat(r.y));
   float flank=s(.07f,.021f,abs(r.z+.15f))*sat(abs(r.x)*1.6f);
   return V{8,19,29}+V{233,193,148}*(k+.687f*flank)+V{299,353,379}*(j+.71f*f+.99f*top);
 }
 V field(V p,V d,bool drowned)const{
   float t=(-4.8f-p.z)/min(d.z,-.05f);
   V q=p+d*max(t,.01f);
   float g=q.x+.226f*q.y+1.269f;
   float beam=gauss(g,-1.213f,1.522f)+.21f*gauss(g,.877f,.592f);
   float lamp=gauss(g,-2.731f,.186f)+gauss(g,1.776f,.69f);
   V colour=drowned?V{3,26,34}:V{10,21,31};
   colour+=V{21,111,132}*(.156f+.676f*beam+.112f*q.y);
   colour+=V{170,219,211}*(.273f*lamp+.126f*gauss(g,-1.676f,.274f));
   if(drowned&&d.y<0){
     V f=p+d*((floorY-.242f-p.y)/d.y);
     float qx=f.x+.41f*pass,qz=f.z-.22f*pass;
     float rip=sin(qx*4.7f+2*sinf(2.51f*qz))+sin(6*qz+sin(qx*4.7f));
     float caustic=gauss(rip,.011f,.323f);
     V floor=V{6,27,38}+V{14,61,64}*(gauss(f.x,.74f,2.1f)*(.58f+.34f*caustic));
     colour=mix(colour,floor,s(-6,-.5f,f.z));
   }
   return colour;
 }
 V seal(float x,float y,V view,V p)const{
   float radius=sqrtf(x*x+y*y),a=atan2f(y,x);
   float ridges=gauss(radius,.258f,.008f)+.77f*gauss(radius,.228f,.004f);
   float ray=cyc(a*17.f/tau);
   float border=s(.149f,.066f,ray)*s(.192f,.217f,radius)*s(.263f,.238f,radius);
   float lobes=abs(cosf(a*3));
   float bar=gauss(radius,.08f+.103f*lobes,.011f)*s(.14f,.037f,cyc(a*3/tau));
   float rosette=.146f*sqrtf(abs(sinf(a*4))+.019f);
   float petal=gauss(radius,rosette,.008f);
   float seed=gauss(radius,.029f,.014f)+s(.163f,.073f,cyc(a*16/tau))*gauss(radius,.193f,.013f);
   float depth=gauss(radius,.265f,.012f)+gauss(radius,.231f,.006f)+.43f*border+.54f*petal;
   V n=norm(V{.78f*x+(.39f*depth)*cosf(a),.784f*y+.831f*depth*sinf(a),1});
   V r=reflect(-view,n);
   float gloss=pow8(sat(dot(n,norm(V{-.36f,.49f,.895f}+view))));
   V red=mix(V{93,1,11},V{237,17,16},sat(.51f+1.8f*y-.79f*x+.21f*lobes));
   V gold=V{269,185,77}*(.61f+.449f*cosf(a-1.94f));
   V c=mix(red,gold,sat(.876f*ridges+.629f*border+petal+.571f*bar+seed));
   return c+V{73,49,38}*(gloss*.26f)+studio(p,r)*(.14f+.37f*depth);
 }
 V decanter(Hit h,V o,V d,bool underwater)const{
   V n=rot*h.n,p=o+d*h.t;
   V r=reflect(d,n);
   float f=pow4(1-sat(-dot(d,n)));
   if(h.m==5){
     n=h.n;r=reflect(d,n);
     float radius=sqrtf(p.x*p.x+p.z*p.z);
     float lip=gauss(radius,1.299f,.021f)+gauss(radius,1.24f,.004f);
     float dark=s(-.007f,.038f,abs(abs(h.p.y)-.079f));
     float reflected=gauss(p.x,.2f,.981f)*gauss(p.z,.75f,.66f);
     float occ=1-.712f*s(1.081f,.773f,radius)*s(.521f,.021f,abs(bottle.y-body.y-floorY));
     V base=V{7,28,38}+studio(p,r)*(.261f+.21f*lip);
     V c=base*occ+V{186,106,45}*(lip*.834f+.376f*(1-dark)+.344f*reflected);
     return c;
   }
   V local=rot.inv(d);
   if(h.m==2||h.m==3){
     float a=atan2f(h.p.x,h.p.z);
     float fluting=cyc(a*32/tau);
     V gold=V{238,166,82}*(.496f+.342f*sat(-dot(d,n))+.163f*fluting);
     V glass=studio(p,r);
     if(h.m==3){
      float ring=gauss(abs(h.p.y),.077f,.007f)+gauss(h.p.y,-.031f,.009f);
      return mix(V{21,15,16}+glass*.38f,gold,.89f*ring);
     }
     return gold*(.589f+.231f*s(.32f,.42f,fluting))+glass*V{.76f,.584f,.39f};
   }
   float index=h.m==4?1.63f:1.55f;
   V q=transmission(local,h.n,(underwater?ior:1)/index);
   if(h.m==4){
    V pos=h.p+q*((-.183f-h.p.z)/min(-.05f,q.z));
    float cut=cyc((pos.x+.17f*pos.y)*13.66f);
    float veil=.19f*s(.259f,.179f,cut)+.274f*gauss(pos.y,.071f,.055f);
    float lozenge=cyc(pos.x*3.47f+pos.y*3.416f)+cyc(pos.x*3.47f-pos.y*3.416f);
    float facet=abs(frac(3.47f*pos.x)+frac(3.416f*pos.y)-1);
    float line=s(.031f,.006f,abs(lozenge-.61f))*s(.162f,.126f,abs(h.p.y));
    float bevel=1-pow8(max({abs(h.n.y),abs(h.n.x),abs(h.n.z)}));
    return studio(p,r)*(.466f+.379f*bevel)+mix(V{11,29,41},V{109,194,213},veil*.63f+f*.32f+.284f*facet)+V{287,186,97}*line+V{46,84,93}*gauss(abs(h.p.y),.151f,.018f);
   }
   // Back-project through the thick face to the wax in its inner recess.
   float tSeal=(.243f-h.p.z)/min(-.002f,q.z);
   V wax=h.p+q*tSeal;
   float wx=wax.x-.016f,wy=wax.y-.144f;
   float a=atan2f(wy,wx),sr=sqrtf(wx*wx+wy*wy);
   float outline=.283f+.0047f*sinf(13*a)+.0041f*cosf(9*a);
   V p2=h.p+q*((-.391f-h.p.z)/min(-.041f,q.z));
   float edge=1-pow8(abs(h.n.z));
   float side=abs(h.n.x);
   float pad=max(abs(h.p.x)/body.x,abs(h.p.y)/body.y);
   float meniscus=.476f+.044f*sinf(4.3f*wx+27*t)*force+.013f*sinf(4*wx+56*t)*force;
   float liquid=s(meniscus+.008f,meniscus-.011f,h.p.y);
   float cx=cyc(3.94f*p2.x+.43f*p2.y);
   float fluting=cyc(11.42f*p2.x);
   float hot=s(.196f,.071f,cx)*.171f+.191f*gauss(p2.x,.27f,.318f)+.139f*s(.162f,.024f,fluting);
   float glassBorder=s(.82f,.919f,pad);
   V spirit=mix(V{133,58,13},V{244,141,34},sat(.48f+.61f*h.p.y-.213f*h.p.x+hot));
   spirit=spirit*(.755f+.106f*fluting+.162f*sat(1-p2.y));
   float roll=gauss(wx,-.347f,.126f)+gauss(wx,.451f,.218f);
   spirit+=V{52,44,13}*(.53f*roll+.737f*gauss(h.p.y,-.537f,.106f));
   float caustic=gauss(h.p.y,-.564f+.041f*cosf(7*wx),.021f);
   spirit+=V{92,63,36}*(caustic*.63f);
   V light=field(p,rot*q,underwater);
   V col=mix(light*1.19f+V{12,26,19},spirit,liquid*(1-.84f*glassBorder));
   col+=V{161,97,43}*(gauss(h.p.y,meniscus,.011f)*(1-glassBorder));
   // Internal reflections and achromatic polished border.
   V bright=studio(p,reflect(rot*q,rot*X));
   col=mix(col,bright*.64f+V{16,32,35},sat(edge*.77f+.32f*glassBorder));
   col+=V{184,211,193}*(.603f*gauss(pad,.838f,.013f)+.429f*gauss(pad,.937f,.011f)+.237f*gauss(abs(h.p.x),.568f,.014f));
   if(side>.24f){
      float v=gauss(h.p.z,.173f,.059f)+.67f*gauss(h.p.z,-.286f,.032f);
      V sidewall=mix(V{28,56,68},V{168,80,22},.749f*liquid*s(.35f,.293f,abs(h.p.z))*s(.674f,.531f,abs(h.p.y)));
      col=mix(col,sidewall+V{68,125,133}*(.84f*v+.77f*gauss(abs(h.p.y),.611f,.01f)),s(.24f,.947f,side));
   }
   if(tSeal>0&&sr<outline+.033f){
      V c=seal(wx,wy,-local,p);
      c=mix(c,V{52,18,19},s(outline-.007f,outline,sr));
      col=mix(col,c,s(outline+.021f,outline+.011f,sr));
   }
   float reflection=.067f+.52f*f+.589f*edge;
   float vertical=gauss(h.p.x,-.58f+.026f*h.p.y,.041f)+.31f*gauss(h.p.x,-.488f,.013f)+.689f*gauss(h.p.x,.598f-.023f*h.p.y,.022f);
   col+=V{201,231,226}*(vertical*(.531f+.267f*r.x)*(.74f+.261f*sat(h.p.y+.65f)));
   col+=V{62,53,35}*(gauss(h.p.x,-.52f,.119f)*s(-.71f,.58f,h.p.y));
   return col*(1-.233f*f)+studio(p,r)*reflection+V{164,190,175}*(.36f*gauss(abs(h.p.y),.702f,.009f));
 }
 V rayColour(V origin,V dir,bool underwater)const{
   Hit h=trace(origin,dir);
   if(!h.m)return field(origin,dir,underwater);
   return decanter(h,origin,dir,underwater);
 }
 float waterHeight(float x,float z)const{
   float angle=atan2f(z,x),r=sqrtf(x*x+z*z);
   float R=.941f+.96f*pos(t-impact)+.041f*sinf(6*angle+.44f);
   float streak=pow4(.5f+.5f*sinf(angle*13+.61f*sin(7*angle)));
   float volume=.541f+.463f*streak+.102f*sinf(6*angle)+.16f*sinf(4*angle+.783f);
   float height=crown*volume*gauss(r,R,.083f+.021f*crown);
   float ring=force*.081f*gauss(r,R+.09f,.447f)*sinf((r-R)*18-5*t);
   float contact=immersion*(.05f*gauss(r,.877f,.148f)+.011f*sinf(18*r-21*t)*gauss(r,1.34f,.88f));
   return height+ring+contact+second*.109f*gauss(r,1.37f,.254f)*sinf(r*13-30*t);
 }
 void setup()override{
   float u=sat((t-.054f)/(impact-.054f));
   drop=1-.406f*u-.594f*u*u;
   float bounce=.072f*gauss(t,.607f,.034f)-.014f*gauss(t,.563f,.029f);
   bottle={-.083f+.144f*drop,(floorY+body.y)+1.714f*drop+max(0.f,bounce),0};
   rot=ry(.108f+.104f*s(.01f,1.11f,t))*rz(.093f*drop+.021f*gauss(t,.59f,.026f));
   immersion=s(1.04f,.243f,bottle.y)*s(.988f,.766f,t);
   force=s(.431f,.574f,t)*s(.917f,.68f,t);
   crown=.739f*gauss(t,.651f,.067f)*s(.521f,.602f,t);
   second=gauss(t,.817f,.092f);
   pass=t;
   float pull=s(.383f,.618f,t),start=s(.197f,.542f,t);
   V target={-.166f*start,1.022f-1.093f*start-.353f*pull,0};
   V eye={3.32f-2.62f*s(.593f,1.016f,t),.604f+.181f*gauss(t,.505f,.26f),7.41f};
   view(eye,target,5.647f-1.086f*s(0,.419f,t)+1.619f*pull-.32f*s(.798f,1.069f,t),target,0);
   V tangent=screen(X+Z*front)-screen(-X+Z*front);
   cam.axes=cam.axes*rz(-atan2f(tangent.y,tangent.x));
   keep=4;grain=1.59f;bloom=.091f;vignette=.45f;exposure=1.072f;
   // The projection solver treats the upper interface as a real occluder.
   grid(SURFACE,258,163,[&](float u,float v){
     float a=2*u-1;
     float x=3.271f*a+12*a*pow8(a),z=front-5.12f*(1-v)-11*pow8(1-v);
     return Vertex{{x,waterHeight(x,z),z},W,{x,z}};
   });
   for(int i=0;i<51;i++){
    float launch=.589f+.053f*rnd(i+910),duration=.146f+.118f*rnd(i+73);
    float a=frac(i*.618034f)*tau,life=(t-launch)/duration;
    if(life<0||life>1)continue;
    float radius=.998f+.032f*sinf(6*a)+life*(.34f+.624f*rnd(i+15));
    float h=(.336f+.492f*rnd(67*i))*4*life*(1-life)+.29f*(1-life);
    V p={radius*cosf(a),h,radius*sinf(a)};
    float size=(.012f+.043f*sq(rnd(i+97)))*s(0,.082f,life)*s(1,.93f,life);
    ell(DROP,p,{size,size*(1+.998f*abs(1-2*life)),size},W,rz(.426f*cosf(a)),11);
   }
 }
 V interface(V eye,V d,V p,V n,bool bead)const{
   float near=len(p-eye);
   Hit h=trace(eye,d);
   if(h.m&&h.t<near)return decanter(h,eye,d,false);
   if(dot(n,d)>0)n=-n;
   V q=transmission(d,n,1/ior);
   V r=reflect(d,n);
   float fresnel=.039f+.864f*pow4(1-sat(-dot(d,n)));
   V behind=rayColour(p+q*.0007f,q,true);
   // A ray entering a high crest often exits the thin sheet within
   // a fraction of a unit. Solve this second interface explicitly.
   if(!bead&&p.y>.119f&&crown>.074f){
     float prev=.001f;
     for(int i=1;i<=9;i++){
       float dist=.042f*i;
       V b=p+q*dist;
       if(b.y>waterHeight(b.x,b.z)){
         for(int k=0;k<4;k++){
           float u=.5f*(prev+dist);V c=p+q*u;
           if(c.y>waterHeight(c.x,c.z))dist=u;else prev=u;
         }
         V b=p+q*dist;
         V N=norm(V{waterHeight(b.x-.005f,b.z)-waterHeight(b.x+.005f,b.z),.01f,
                         waterHeight(b.x,b.z-.005f)-waterHeight(b.x,b.z+.005f)});
         V second=transmission(q,N,ior);
         behind=rayColour(b,second,false)+studio(b,reflect(q,N))*.191f;
         break;
       }
       prev=dist;
     }
   }
   V env=studio(p,r);
   if(bead)return env*.77f+behind*.461f+V{33,71,74}*fresnel;
   float slope=pos(1-n.y);
   float glint=s(.173f,.72f,slope)+.81f*s(.954f,.999f,sat(dot(r,norm(V{-.24f,.84f,.376f}))));
   V reflected=V{2,8,13}+env*(.427f+.79f*glint);
   if(abs(p.x)<1.074f&&p.z>0){
     Hit mirror=trace(p+r*.002f,r);
     if(mirror.m&&mirror.m!=5)reflected=mix(reflected,decanter(mirror,p,r,false),.427f);
   }
   V result=mix(behind*V{.911f,.962f,1},reflected,fresnel)+V{77,125,143}*(glint*.37f);
   result=mix(result,field(eye,d,false),s(-2.751f,-12.f,p.z));
   return mix(result,V{2,7,12},s(front-.236f,front-.123f,p.z));
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
  return interface(cam.eye,-e,p,n,m==DROP);
 }
 V primary(float x,float y){
   V d=norm(ray(x,y)),p=cam.eye+d*((front-cam.eye.z)/d.z);
   if(p.y<=0){
    V q=transmission(d,Z,1/ior);
    V c=rayColour(p,q,true);
    return c*V{.913f,.978f,1}+V{0,6,11};
   }
   return rayColour(cam.eye,d,false);
 }
 V background(float x,float y)override{
   if(abs(x/rw-.5f)>.273f)return primary(x+.5f,y+.5f);
   return (primary(x,y)+primary(x+1,y)+primary(x,y+1)+primary(x+1,y+1))*.25f;
 }
};
