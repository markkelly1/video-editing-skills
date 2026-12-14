// THE DOWNBEAT. A single snare strike examined in slow motion on pushed film.
#include "stage.hpp"
#include "gate.hpp"
constexpr V contact={-.23f,.038f,.11f};
constexpr float hit=1.72f;
float impact(float t){return bell((t-hit)*28);}
float skinLevel(float r,float t){
 float a=t-hit;
 return .038f-.061f*impact(t)*bell(r/.32f)+.02f*s(0,.04f,a)*s(1.9f,.14f,a)*sinf(29*r-a*55)*bell((r-a*1.6f)/.44f);
}
void snare(Stage& S,float t){
 // A lacquered shell, reverse-flanged hoops, tension rods and felt gaskets.
 S.solid(PAINT,-Y*.91f,-Y*.032f,1.617f,gray(.025f),-1,160);
 for(float y:{-.876f,-.787f,-.135f,-.10f,-.058f,.079f,.101f})
  S.ring(METAL,Y*y,rx(pi*.5f),1.625f,y<-.8f?.047f:.028f,gray(1),148,12);
 S.bar(METAL,-Y*.052f,Y*.09f,1.635f,gray(.74f),160);
 S.grid(METAL,178,3,[&](float u,float v){
  V a=rotcircle(u);
  return Vertex{a*1.60f+Y*(.106f*v),gray(.8f),a,-a};
 },true);
 const int n=12;
 for(int i=0;i<n;i++){
  V e=rotcircle((i+.16f)/n);
  M align=orient(e);
  V p=e*1.698f-Y*.46f;
  S.box(MATTE,p,{.083f,.189f,.105f},gray(.021f),align);
  S.ell(METAL,p+e*.044f,{.093f,.20f,.115f},gray(.9f),align,24);
  S.bar(METAL,p-Y*.42f,p+Y*.55f,.032f,gray(.75f),16);
  for(int sign:{-1,1}){
   float y=sign>0?.076f:-.88f;
   V q=e*1.69f+Y*y;
   S.ell(METAL,q,{.101f,.037f,.103f},gray(.85f),align,16);
   S.solid(METAL,q,q+Y*(.067f*sign),.057f,gray(.95f),-1,6);
   S.solid(METAL,p+Y*(.13f*sign),p+Y*(.22f*sign),.052f,gray(.66f),-1,18);
  }
 }
 // Skin responds to the same collision as the drops and the hickory stick.
 S.grid(CLOTH,180,96,[&](float u,float v){
  V p=rotcircle(u)*(1.616f*max(.00001f,v));
  p.y=skinLevel(len((p-contact)*V{1,0,1}),t);
  return Vertex{p,gray(.36f),p};
 },true);
}
void striker(Stage& S,float t){
 float a=t-hit;
 float y=.58f+.49f*s(-1.3f,-.62f,a)-1.07f*s(-.63f,0,a)+.804f*s(0,.82f,a)-.35f*s(1.04f,2.57f,a)+.37f*s(2.82f,4.7f,a);
 float rake=.195f+.108f*bell(a/.31f)-.13f*s(-1.06f,-.44f,a)+.175f*s(.02f,.90f,a);
 V tip=contact+V{.12f*y,.081f+y-.061f*impact(t),-.05f*y};
 V axis=norm({1,rake,-.13f+.13f*s(-1,.88f,a)});
 S.loft(WOOD,88,30,[&](float u){
   float r=.041f+.055f*s(.01f,.32f,u)+.007f*s(.35f,.75f,u);
   return Vertex{tip+axis*(u*3.68f),gray(.64f),gray(r)};
 });
 S.ell(WOOD,tip,{.084,.082,.111},gray(.72f),orient(axis),36);
 for(float d:{1.86f,1.9f,1.94f,2.29f})S.ring(METAL,tip+axis*d,orient(axis),.097f,.003f,gray(.29f));
}
void spray(Stage& S,float t){
 float a=t-hit;
 for(int i=0;i<1100;i++){
  float u=rnd(i*17+384),r=1.54f*sqrtf(rnd(i*811+477));
  V p=rotcircle(u)*r;
  float d=len((p-contact)*V{1,0,1});
  if(d<.42f&&a>-.01f)continue;
  p.y=skinLevel(d,t);
  float radius=.0035f+.025f*pow8(rnd(986+i));
  S.ell(SPECK,p,{radius,.66f*radius,radius},gray(1),{},8);
 }
 if(a<0)return;
 // The lip of the collapsing splash follows the pressure front.
 if(a<.75f){
  float q=a/.75f;
  S.grid(SPECK,168,14,[&](float u,float v){
   V e=rotcircle(u);
   float wave=.72f+.34f*noise(e*8)+.28f*noise(e*18);
   float h=(.05f+.35f*wave)*s(0,.19f,q)*s(1,.23f,q);
   V p=contact+e*(.085f+.36f*q+v*v*.18f+.042f*noise(e*7)*v)+Y*(h*v-.029f);
   return Vertex{p,gray(1),p};
  },true);
 }
 // Sheets fragment into small families of beads with a shared launch angle.
 for(int strand=0;strand<168;strand++){
  float speed=.235f+.775f*rnd(31+strand);
  float vy=.32f+1.84f*rnd(11444+strand);
  V d=rotcircle(rnd(strand+197));
  int count=4+int(5*rnd(543+strand));
  for(int j=0;j<count;j++){
   unsigned id=strand*16+j;
   float dt=a-.16f*rnd(strand+451)-.031f*j;
   if(dt<0)continue;
   V vel=d*(speed*(.83f+.32f*rnd(id+392415)))+Y*(vy*(1-.071f*j)+.15f*bipolar(id+8538));
   V start=contact+d*(.065f+.105f*rnd(id+74271));
   float g=1.56f;
   V p=start+vel*dt-Y*(.5f*g*dt*dt);
   if(p.y<.039f&&len(p)<1.69f){
    float second=dt-2*vel.y/g;
    if(second<0||second>.19f)continue;
    p.y=.039f+.037f*sinf(pi*second/.19f);
   }
   if(p.y<-.65f)continue;
   float radius=(.0029f+.012f*sq(rnd(id+236)))*(j?1.f:1.44f);
   V move=vel-Y*g*dt;
   S.ell(SPECK,p,{radius,radius,radius*1.19f+.003f*len(move)},gray(1),orient(move),8);
  }
 }
}
void Stage::compose(float t){
 float a=s(-.23f,5.76f,t),recoil=bell((t-hit-.08f)/.17f);
 V eye={-.89f+1.65f*a,1.61f+.08f*sinf(t*.96f),5.73f-.67f*a};
 float sway=.022f*sinf(4.7f*t)+.011f*sinf(t*11.4f);
 V aim={-.047f+.06f*sinf(1.3f*t)+.44f*sway,.343f+.106f*pulse(1.82f,2.82f,3.62f,4.77f,t)+sway-recoil*.049f,0};
 view(eye,aim,5.01f-.35f*a,contact,29,.019f*sinf(1.5f*t)+sway*.38f);
 keep=.13f;sun({-.48f,.69f,-.89f},{0,.25f,0},4.25f);
 softness=.029f;
 beat=t-hit;
 snare(*this,t);striker(*this,t);spray(*this,t);
 // Out-of-focus stage practicals, barn doors and the adjacent stand.
 for(int i=0;i<5;i++){
  V p={-4.86f+1.43f*i,1.08f+.28f*sinf(1.9f*i),-8.41f};
  ell(LAMP,p,gray(i%2?.105f:.166f),gray(i%2?1.4f:3.2f));
 }
 
 bar(METAL,{-2.9f,-2,-2.65f},{-2.9f,1.7f,-2.65f},.038f,gray(.43f));
 ell(METAL,{-2.97f,1.25f,-2.65f},{1.034f,.023f,.78f},gray(.57f),rz(.17f),42);
}
float studio(V ray){
 float overhead=s(.853f,.93f,dot(ray,norm({-.45f,.69f,-.76f})));
 float white=bell((ray.x+.57f)/.12f)*s(.90f,.27f,abs(ray.y));
 float door=bell((ray.x-.72f)/.068f)*bell((ray.y-.23f)/.43f);
 return .019f+overhead*3.84f+white*1.76f+door*2.85f+.13f*s(.45f,.93f,ray.y);
}
V Stage::background(float x,float y){
 V d=sight(x,y);
 float haze=.5f+.22f*noise(d*9+X*time*.13f)+.18f*noise(d*19+X*.17f*time);
 float ray=expf(-sq((d.x+.22f-d.y*.57f)/.124f));
 return gray(.004f+.025f*haze+.116f*ray*haze*sat(d.y*3+.57f));
}
V Stage::material(int m,V p,V n,V toEye,V albedo,V uv,int x,int y,float z){
 if(m==LAMP)return albedo;
 if(dot(n,toEye)<0)n=-n;
 V R=reflect(-toEye,n);
 float rim=pow4(1-sat(dot(n,toEye))),edge=dot(n,lamp);
 if(m==SPECK){
  float spec=pow16(sat(dot(R,lamp)));
  float transmitted=pow4(sat(dot(n,norm(toEye-lamp))));
  float value=.029f+.037f*max(0.f,n.y)+.17f*rim+4.1f*spec+transmitted*.9f+studio(R)*.38f;
  return gray(value);
 }
 float shadow=shade(p,n);
 float key=max(0.f,edge)*shadow;
 float fill=.058f+.069f*sat(n.y)+.047f*sat(n.z);
 float v=albedo.y*(fill+key);
 if(m==CLOTH){
  float grain=noise2(p.x*173,p.z*170);
  float skin=.11f*noise2(p.x*94,p.z*91)+.2f*grain+.078f*noise2(p.x*23,p.z*19);
  float wear=.25f+.57f*s(.64f,1.44f,len(p))+.24f*octave(p*6,3);
  v=(.143f*key+.045f)*(.58f+wear+skin)+(.18f+grain*.155f)*shadow*pow4(sat(dot(R,lamp)));
  v*=.43f+.57f*s(1.604f,1.44f,len(p));
 }else if(m==WOOD){
  float figure=sin(uv.x*530+22*noise({uv.x*4,uv.y*23,uv.z*.96f}));
  float pore=.084f*figure+.065f*noise(uv*92);
  v*=1.55f+pore;
  v+=.21f*pow8(sat(dot(R,lamp)))*shadow+.06f*rim;
 }else if(m==METAL||m==PAINT){
  float scratch=noise({p.x*23,p.y*388,p.z*23});
  float env=studio(R);
  v=m==METAL?albedo.y*(.027f+.046f*key+env*(.33f+.44f*shadow+rim))*(1+.09f*scratch):.014f+env*(.081f+rim*.21f);
 }
 return gray(v);
}
void Stage::run(int f){
 float t=(f+.5f)/24;
 if(abs(t-hit)<.49f){
  expose(t-.0067f);auto a=image;expose(t);auto b=image;expose(t+.0067f);
  for(int i=0;i<w*h;i++)image[i]=(image[i]+a[i]+b[i]*1.35f)/3.35f;
 }else expose(t);
 bloomFilm(.32f,gray(1),.13f,3.2f);bloomFilm(.51f,gray(1),.064f,17);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  float rad=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
  float a=shoulder(image[i].y*(1.11f-.75f*rad),1.39f,.091f);
  // Grain agglomerates independently on each negative. Density controls
  // the variance, leaving the flared white of the chrome almost clear.
  float clump=noise2(1.04f*x+f*781,1.04f*y+f*452);
  float grains=bipolar(f*HX+i)+.7f*clump+.45f*noise2(x*.44f-f*319,y*.44f);
  a+=grains*(.019f+.057f*sqrtf(sat(4*a*(1-a))));
  image[i]=gray(.008f+.983f*a);
 }
 writeRGB(image);
}
