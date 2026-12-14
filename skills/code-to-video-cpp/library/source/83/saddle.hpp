#include "relief.hpp"
struct Saddle:Study{
 const V ray=unit(V(-.214,.106,1));
 Relief earth;
 static constexpr float aSun=-.210816f;
 float dog=0;
 // Spectral output of a 60 degree ice prism. Respect total reflection
 // at the exit face and retain the caustic at the minimum deviation.
 struct Prism{
  static constexpr int bins=768;
  static constexpr float start=.329f,step=.000304f;
  V samples[bins]{};
  float peak=0;
  Prism(){
   float integral=0;
   for(int ch=0;ch<3;ch++){
    float refr=1.3051f+.00451f*ch;
    V tint=ch==0?X:ch==1?Y:Z;
    float minangle=5;
    for(int k=0;k<312;k++){
     float incidence=.125f+1.228f*k/311;
     float inside=asinf(sin(incidence)/refr);
     float next=refr*sin(PI/3-inside);if(abs(next)>=1)continue;
     float def=incidence+asinf(next)-PI/3;
     minangle=min(minangle,def);
     int j0=int((def-start)/step);
     for(int j=max(0,j0-61);j<min(bins,j0+62);j++)
      samples[j]+=tint*(cos(incidence)*bell(start+step*j-def,.0059f));
    }
    if(ch==1)peak=minangle;
   }
   for(V p:samples)integral=max(integral,p.y);
   for(V& p:samples)p=p/integral;
  }
  V sample(float angle)const{
   float u=(angle-start)/step;if(u<=0||u>=bins-1)return 0;
   return mix(samples[int(u)],samples[int(u)+1],frac(u))*ss(.555,.486,angle);
  }
 };
 Prism plate;
 float crest(float x)const{return 18.2f+1.67f*sin(x*.42f)+.878f*fbm(x*.29f,3,3);}
 float brink(float x)const{return -.77f+.122f*abs(x-.69f)+.05f*x+.32f*noise(x*.36f,417)+.223f*fbm(x*.7f,31,4);}
 float mountain(float x,float z)const{
  if(z<64){
   float j=crest(x),cut=z-j;
   float r=brink(x)-.142f*abs(cut)-.031f*sq(cut);
   float grooves=fbm(x*1.35f-z*.176f,z*3.87f,5);
   float drift=.153f*fbm(x*.34f+z*.13f,z*.55f,5)+.037f*grooves+.019f*fbm(x*4.03f-z*2.761f,z*15.321f,4);
   float scarp=.663f*ss(.74f,-.46f,noise(.813f*x,.34f*z));
   return r+drift-scarp*window(-5,-2.8f,-.93f,-.57f,cut)+.013f*fbm(x*21,z*21,3);
  }
  float dx=fbm(x*.0034f,z*.0037f,6),dz=fbm(x*.0073f,z*.0056f,5);
  float h=-181;
  auto ridge=[&](float cx,float cz,float y,float k,float shear){
   float u=(x-cx)+shear*(z-cz)+dx*32+dz*11,v=(z-cz)+dz*45;
   float r=.72f*sqrt(sq(u)+sq(v*.749f))+.28f*max(abs(u),abs(v));
   h=smoother(h,y-r*k,56);
  };
  ridge(-667,1345,232,.91,-.38);
  ridge(-442,1382,147,.98,.26);
  ridge(-415,2038,139,.82,-.22);
  ridge(-73,1281,96,.73,-.19);
  ridge(217,1855,169,.738,.53);
  ridge(561,1593,342,.892,-.42);
  ridge(863,2106,358,.915,.49);
  ridge(489,1044,173,.695,.15);
  float shoulder=.58f+.25f*noise(x/37,z/51);
  float fold=0,scale=44.f;float a=.0176f*x-.0038f*z,b=.0081f*z+.0036f*x;
  for(int k=0;k<6;k++){
   fold+=scale*(.32f-abs(noise(a,b)));
   float c=a*1.86f-.846f*b+13;b=b*1.86f+a*.846f+2;a=c;
   scale*=.497f;
  }
  float detail=fbm(x*.062f,z*.039f-x*.043f,4);
  float chips=fbm(x*.155f+.056f*z,z*.196f,4);
  return h+29*dx+17*dz+5*detail+1.7f*chips+11*shoulder+fold;
 }
 Saddle(int w,int h):Study(w,h),earth(1536,1451,5.43f,3120.f,1.53f,ray){
  for(int j=0;j<earth.nz;j++){
   float z=j<453?5.43f+.048f*j:(j<475?27.2f+(j-453)*30.66f:701.8f+(j-475)*1.712f);
   earth.z[j]=z;earth.steps[j]=z*earth.lateral/earth.nx;
  }
  dog=aSun+plate.peak+.003f;
  earth.build([&](float x,float z){return mountain(x,z);});
  earth.shade([&](V p,V n,V m,float depth,float bend,float step){
   bool far=p.z>66;
   float dirt=fbm(p.x/step*.363f+p.z*.14f,p.y/step*.253f,4);
   float stone=ss(.686f,.538f,.56f*n.y+.44f*m.y+.047f*dirt-.075f*noise(p.x*.035f,p.z*.022f));
   if(!far)stone*=.13f+.407f*ss(-.19,.47,noise(p.x*1.7f,p.z*1.54f)+.29f*dirt);
   float bed=far?.0f:ss(.624f,.266f,n.y);
   V coat=mix(V(.768,.838,.947),V(.128,.113,.142),stone)*(.953f+.067f*dirt);
   float visibility=ss(step*1.92f,.0f,depth);
   float ao=clip(1.f-.041f*bend,.537,1.261);
   float bounce=ss(step*31+1.14,0,depth);
   V inc=unit(mix(n,m,far?.45f:.59f));
   float direct=up(dot(inc,ray))*visibility;
   V light=V(.078,.164,.333)*(.16f+.67f*inc.y-.166f*inc.x)*ao;
   light+=V(6.92,2.41,.72)*(direct+.014f*bounce);
   float ice=up(dot(inc,unit(ray+unit(-p))));
   light+=V(1.848,.894,.49)*visibility*p16(ice);
   V c=coat*light;
   if(!far){
    float cut=noise(p.y*36+p.x*2,p.z*1.92f);
    float lid=ss(1.37f,.022f,depth)*ss(.31f,.944f,n.y);
    c+=V(.013,.061,.084)*bed*(.63f+.384f*cut)+V(.384,.144,.046)*lid*ss(.46f,.817f,up(dot(n,ray))+.14f*dirt);
   }
   if(far){
    float fall=1-expf(-p.z*.000393f);
    V air=mix(V(.477,.233,.201),V(.118,.125,.238),ss(-134,157,p.y));
    c=mix(c,air,fall);
   }
   return c;
  });
 }
 struct Gust{
  float center,turn,t;
  Gust(float time):center(-6.51f+17.49f*time),turn(ss(.571,.92,time)),t(time){}
  float plume(V p)const{
   float r=p.x-center;
   if(r>6.7f||r<-7.6f)return 0;
   float rise=2.421f*window(-5.85,.28,5.5,10.51,p.x)+.23f;
   float y0=-.304f+rise+.121f*r+.191f*sin(p.z*1.21f-.97f*t);
   float depth=(p.z-18.96f-.821f*sin(.47f*p.x))*.27f;
   float height=(p.y-y0)/1.921f;
   float envelope=1-.731f*sq(r/4.33f)-.462f*sq(depth)-.916f*sq(height);
   if(envelope<-.31f)return 0;
   V q=V(r*.741f,p.y*.921f-rise*.44f,p.z*.608f+1.273f*t);
   float curl=noise3(q);
   q.y+=.49f*curl;
   float frost=fbm3(q*2.03f,3);
   return ss(-.17f,.741f,envelope+.461f*curl+.348f*frost)*(.68f+.23f*frost);
  }
 };
 struct Light{float mass=0,key=0,crystals=0;};
 Frame dust{384,232};
 void volume(const Relief::View &l,Gust air){
  int nx=dust.w,ny=dust.h;
  for(int x=0;x<nx;x++){
   float u=(x*W/float(nx)-l.cx)/l.f;
   for(int y=0;y<ny;y++){
    float v=(l.cy-y*H/float(ny))/l.f;
    V result;
    for(int k=0;k<22;k++){
     float z=11.835f+.63f*k;V p=l.pos+V(u,v,1)*(z-l.pos.z);
     float d=air.plume(p);if(d==0)continue;
     float direct=ss(-.15f,.43f,p.y-brink(p.x));
     float tumble=ss(.02,.85,air.turn+.11f*(p.x-3.89f)+.118f*noise(p.y,p.z+air.t));
     result+=V(d,d*direct,d*direct*(1-tumble))*.0601f;
    }
    dust(x,y)=result;
   }
  }
 }
 V sky(float u,float v,float t){
  float g=ss(.017f,.228f,v);
  V c=mix(V(1.38,.491,.177),V(.019,.094,.221),g);
  float haze=ss(.143f,.876f,fbm(6*u-1.31f*t,29*v+.52f*noise(9*u,8*v),5)+.27f*noise(u*28,152*v));
  c=mix(c,V(.461,.331,.312),haze*.27f);
  float dist=sq(u+.214f)+sq(v-.106f);
  c+=V(1,.512,.164)*(.00241f/(.000456f+dist)+39.f*ss(.000107f,.000057f,dist));
  c+=V(.124,.091,.089)*ss(.079,.223,v)*ss(.06f,.892f,fbm(13*u-1.19f*t,48*v+.446f*noise(u*6,v*13)+.41f*noise(u*8,42*v),5));
  return c;
 }
 void flakes(Frame& film,Gust wind,const Relief::View &l,const vector<float>& depth){
  float k=wind.t;
  // A packet accepts only glints feeding the caustic. As it tumbles
  // its flashes spread vertically while surviving fewer shutter samples.
  for(int j=0;j<15693;j++){
   RNG rng{hash32(j+239)};
   float x0=rng.s()*7.4f;
   float x=wind.center+x0+.223f*sin(k*4+x0*6);
   float z=18.24f+rng.s()*5.21f+.824f*sin(x*.57f);
   float y=.127f+2.67f*window(-5.85,.28,5.5,10.51,x)+rng.s()*3.42f+.182f*sin(k*8+x0*7);
   float dz=z-l.pos.z;
   float u=(x-l.pos.x)/dz,v=(y-l.pos.y)/dz;
   float tx=l.cx+u*l.f,ty=l.cy-v*l.f;
   if(tx<0||tx>=W||ty<0||ty>=H||depth[int(tx)+W*int(ty)]<dz)continue;
   float mass=wind.plume({x,y,z});if(mass<.012f)continue;
   float kx=atanf(u)-dog,ky=v-.106f;
   float spread=.013f+.084f*wind.turn;
   float flash=bell(kx,.019f)*bell(ky,spread)*mass;
   float spin=p8(up(cos(20.f*k+rng.s()*TAU)));
   float boost=control?0:flash*spin*window(.13,.318,.825,.939,k);
   float r=rng.span(.24,1.349f)*(W/1024.f);
   float size=r+boost*1.97f;
   V tint=V(1,.632,.311)*(.428f*mass+boost*29.2f);
   float drift=.029f*l.f/dz;
   for(int q=-1;q<=1;q++)spot(film,tx+drift*q,ty-.136f*q*drift,size,tint,q==0?.44f:.268f,true);
   if(boost>.17f)spot(film,tx,ty,size*2.9f,tint,.081f,true);
  }
 }
 void draw(int f)override{
  float t=f/143.f;
  Gust wind(t);
  Relief::View camera{{-1.46f+2.83f*t,.77f+.097f*sin(4*t),.23f+2.41f*t},W*(.489f-.052f*t),H*(.58f+.045f*t),W*1.021f};
  Frame film(W,H);vector<float> z(W*H,12345);
  earth.plot(W,H,camera,[&](int i,int j,float depth,V col,float){film(i,j)=col;z[i+j*W]=depth;});
  volume(camera,wind);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float u=(i-camera.cx)/camera.f,v=(camera.cy-j)/camera.f;
   float d=z[i+W*j];
   V bg=d>1.e4f?sky(u,v,t):film(i,j);
   V dustLight=dust.sample(float(i)*dust.w/W,float(j)*dust.h/H)*ss(11.2,24,d+2.6f);
   if(d<40.f){
    V p=camera.pos+V(u,v,1)*d;
    float line=fbm(p.x*9.4f-p.z*.42f,p.y*14+p.z*.82f,4);
    float vein=noise(p.x*8.36f+line*.66f,p.y*44+p.z*6+line);
    bg*=.93f+.128f*line+.057f*vein;
    bg+=V(.016,.023,.047)*ss(.13,.23,abs(line))*ss(.29f,.041f,lum(bg))*ss(.7,.92,vein);
   }
   float tau=.66f*dustLight.x;
   float dv=v-.106f,ang=atanf(u)-aSun;
   V intensity=plate.sample(ang);
   float solar=bell(u+.214f,.031)*bell(dv,.029);
   float patch=ss(0,.731f,dustLight.z);
   float wandering=.0021f*noise(u*12,34*v+t*4);
   float core=bell(dv-wandering,.0151f+.012f*wind.turn);
   float beam=bell(dv,.031f+.063f*wind.turn);
   float light=ss(.032,.279,dustLight.y);
   float loose=light*(1-patch);
   float bend=ang-plate.peak;
   float pillar=bell(bend+.0025f*noise(5*t,36*dv),.006f);
   float fragment=.461f+.34f*noise(71*dv-7*t,413)+.23f*noise(146*dv,9*t);
   float ring=sqrt(sq(ang)+sq(dv));
   V glint=intensity*V(1.21,.826,.73)*(dustLight.z*(17.1f*core+3.114f*beam)+2.19f*loose*beam*wind.turn)*bell(bend,.031f);
   glint+=plate.sample(ring)*V(1.51,.761,.372)*dustLight.z*bell(ring-plate.peak,.018f);
   glint+=V(1.18,.607,.167)*dustLight.z*bell(bend,.067f)*bell(dv,.046f)*.72f;
   glint+=V(1.221,.79,.364)*(6.062f*beam*pillar*loose*fragment);
   if(control)glint=V(.124,.089,.052)*light*ss(.72,.05,ring);
   if(d>11&&v<.123f){
    // Look back upwind to the crest. Eight successive curtains of
    // blowing snow lie at real distances behind each visible edge.
    float powder=0;
    for(int k=0;k<9;k++){
     float dz=13.5f+k*.852f;
     if(camera.pos.z+dz>23.f||dz>d)break;
     float x=camera.pos.x+u*dz;
     float worldz=camera.pos.z+dz;
     float gap=abs(worldz-crest(x));
     if(gap>2.43f)continue;
     float y=camera.pos.y+v*dz;
     float rel=y-brink(x);
     if(rel<-.92f||rel>2.07f)continue;
     V q=V(x*.876f-9.72f*t,rel*2.117f+.12f*t,1.66f*worldz+t);
     float wrinkle=noise3(q);
     float layer=fbm3(q*2.8f,3);
     float a=bell(rel-.13f,.369f)*ss(2.25,0,gap);
     float b=bell(rel-.372f-.302f*wrinkle,.53f)*ss(2.1,0,gap);
     powder+=(a*.37f+b*.16f)*ss(-.61f,.59f,wrinkle+.817f*layer)*ss(0,1,d-dz);
    }
    glint+=V(.541,.371,.254)*powder;
   }
   V scatter=V(.056,.107,.196)*dustLight.x+V(.842,.44,.23)*dustLight.y*(.52f+solar*1.43f);
   V haze=V(.93,.473,.213)*(.0031f/(.00128f+sq(u+.214f)+sq(dv)))*ss(2,76,d);
   film(i,j)=bg*expf(-tau)+scatter+glint+haze;
  }
  flakes(film,wind,camera,z);
  print(film,.183,.617,.878f,.011f,33);
 }
};
