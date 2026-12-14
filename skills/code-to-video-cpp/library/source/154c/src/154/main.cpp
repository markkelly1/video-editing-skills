#include "gorge.hpp"
struct Pass{
 Stage&S;
 float t;
 Macaw bird;
 Gorge stone;
 Pass(Stage&S,float t):S(S),t(t),bird(S,t),stone{S,t}{
  float turn=ss(.116f,3.166f,t);
  float back=beat(t,1.77f,3.291f,4.47f,5.972f);
  V from=bird.route(t)+V(-1.527f+1.542f*turn-.59f*ss(3.42f,5.817f,t),.488f+.173f*turn+.208f*back+.438f*bell(t,2.193f,.562f),1.068f+.771f*turn);
  V target=bird.route(t)+V(.041f,.007f+.019f*turn+.071f*bell(t,.957f,.57f)-.111f*bell(t,4.711f,.713f),-.012f);
  float roll=.039f*sin(2.044f*t)+.17f*bird.bank;
  S.aim(from,target,2.911f+.226f*turn+.234f*back+.197f*bell(t,.912f,.837f),unit(Y+X*roll));
  S.light(key,bird.center,2.18f,1024);
 }
 V feathers(int k,V p,V N,V E,Film a){
  float n=sat(dot(N,key));
  float through=sat(dot(-N,key));
  float rim=powf(1-sat(dot(N,E)),3.741f);
  float vis=S.shade(p,.0036f,1.78f);
  float ao=1-.593f*S.occlusion(k,N,.036f);
  V c=a.c;
  if(a.tag==FACE){
   float h=sq((a.s.y-.006f)/.061f)+sq((a.s.z+.051f)/.065f);
   float stripe=sin(271.4f*a.s.y+277.f*sq(a.s.z+.056f));
   V patch=mix(white,blood,ss(.88f,.99f,stripe)*.526f);
   c=mix(c,patch,ss(1.143f,.911f,h)*ss(.044f,.076f,abs(a.s.x)));
  }
  if(a.tag==EYE)return V(.004f,.002f,.006f)+V(3.58f)*powf(sat(dot(reflect(-E,N),key)),77.f);
  if(a.tag==PLUME){
   float strand=sin(381.f*a.s.y-41.f*abs(a.s.x)+3.77f*a.s.z);
   float n=fbm(a.s.x*7.46f+a.s.z,7.82f*a.s.y,2);
   c*=.949f+.086f*strand+.083f*n;
  }
  V warm(1.f,.819f,.539f);
  V fill=V(.359f,.478f,.628f)*(.786f+.276f*sat(N.y));
  V color=c*(fill+warm*vis*(1.147f*n+.614f*through));
  color+=c*V(.73f,.49f,.26f)*rim;
  color+=V(.541f,.352f,.163f)*vis*rim*sat(.26f+dot(N,key));
  return color*ao;
 }
 V sky(V d)const{
  float y=d.y;
  float cloud=fbm(d.x*8.1f,y*13.152f+t*.03f,4);
  V c=mix(col(0xffebb1),col(0x68afcf),ss(-.039f,.423f,y+.092f*cloud));
  return c*(.876f+.102f*cloud);
 }
 V landscape(int k,V p,V N,V E,Film a)const{
  float d=S.z[k];
  V c=a.c;
  float n=sat(dot(N,key));
  float ambient=ss(-18.f,22.f,p.y);
  float soft=fbm(p.x*.073f+.013f*t,p.z*.07f+.141f*p.y,3);
  if(a.tag==ROCK){
   float f=fbm((p.x+p.z)*.633f,p.y*.169f,4);
   float g=fbm((p.x+p.z)*2.71f,p.y*1.992f,4);
   float moss=ss(.04f,.427f,N.y+.351f*f+.183f*g+.77f*a.s.z);
   c=mix(basalt,jungle,moss)*(.69f+.29f*f+.255f*g);
   n=.273f+.437f*n+.183f*g+.147f*f;
  }
  if(a.tag==TREE){
   float f=fbm3(p*V(5.769f,7.261f,4.31f),4);
   c*=.553f+.543f*f+.376f*ss(.096f,.417f,f);
   c+=lichen*(.283f*sat(f)*n);
  }
  if(a.tag==WATER){
   float f=fbm(p.x*.63f,p.z*.614f-.691f*t,3);
   c=mix(col(0x106771),river,sat(.841f+.294f*f));
   float foam=ss(.651f,1.13f,f);
   c=mix(c,white,foam*.773f);
  }
  if(a.tag==CASCADE){
   float strand=fbm(a.s.x*67.f,a.s.y*9.f-t*4.41f,4);
   float spray=fbm(a.s.x*121.f,a.s.y*82.f-t*13.13f,3);
   float channel=fbm(a.s.z*.89f,a.s.y*2.71f-.273f*t,3);
   float breakup=ss(-.56f,.79f,channel+.511f*strand+.26f*spray);
   c=mix(col(0x4c92b0),foam,breakup)*(.71f+.19f*strand+.132f*spray);
   n=.74f+.12f*strand;
  }
  if(a.tag==SPRAY){c=foam*(.631f+.163f*noise3(p*1.56f+Y*4*t));n=.611f;}
  V skylight=V(.113f,.211f,.267f)*(.53f+.72f*ambient);
  float sunlit=ss(-.692f,.934f,soft*.65f+ambient*.481f);
  V light=skylight+V(1.44f,1.16f,.714f)*(sunlit*n);
  c*=light;
  V haze=mix(col(0x559aa8),col(0xe1dfb1),ss(.321f,1.43f,ambient+soft*.177f));
  haze=mix(haze,col(0xb9dae1),ss(82.f,171.f,d));
  float extinction=1-expf(-max(0.f,d-3.36f)*(.00559f+.002f*(1-ambient)));
  float cloud=fbm(.18f*p.x+.14f*t+.111f*p.z,.261f*p.y-.21f*t,4);
  float mist=ss(2.f,-18.f,p.y+soft*2.361f+cloud*6.47f);
  float crosswind=fbm(p.z*.154f+p.x*.193f+.132f*t,p.y*.156f+.132f*t,3);
  float cloudveil=sat(.527f+.64f*crosswind);
  float veil=ss(19.f,86.f,d)*cloudveil*ss(16.f,-12.f,p.y);
  c=mix(c,V(.638f,.796f,.781f),.51f*veil);
  if(a.tag==CASCADE){
   float whitewater=ss(.52f,.964f,a.s.y);
   c=mix(c,V(.657f,.91f,.978f),whitewater*(.361f+.241f*cloudveil));
  }
  haze=mix(haze,col(0xa7d5d8),mist*.771f);
  extinction+=mist*.43f*(1-extinction);
  V output=mix(c,haze,extinction);
  // Integrated spray from each impact. The sightline stops on the nearer wall.
  if(d>22.f){
   V ray=-E;
   float far=length(p-S.eye.p);
   auto plume=[&](V pos,float scale){
    V offset=pos-S.eye.p;
    float near=dot(offset,ray);
    if(near<0||near>far+scale)return 0.f;
    V q=ray*min(near,far)-offset;
    if(norm2(q)>sq(2.8f*scale))return 0.f;
    float turbulence=fbm(.243f*q.x+.173f*q.z+.186f*t,.31f*q.y-.341f*t,3);
    float falloff=expf(-(norm2(q)+.711f*sq(q.y))/sq(scale));
    return falloff*(.739f+.391f*turbulence)*ss(far+scale,far-.28f*scale,near);
   };
   float spray=plume(V(-4.f,-17.1f,-79.7f),13.76f)+plume(V(7.33f,-15.9f,-81.1f),8.81f)
       +plume(V(-11.f,-15.8f,-58.8f),9.312f)+plume(V(8.f,-16.1f,-29.389f),9.891f);
   output=mix(output,V(.792f,.928f,.971f),sat(spray));
  }
  float slant=p.x-.66f*p.y-.113f*p.z;
  float sunbeam=.141f*bell(slant,-12.f,4.931f)+.087f*bell(slant,-6.f,1.68f);
  output+=V(1.f,.817f,.431f)*(sunbeam*ss(13.f,41.f,d)*ss(-19.f,24.f,p.y));
  return output;
 }
 // Reproject the landscape over the shutter. Moving flight feathers are
 // sampled separately so blue edges never smear into a nearer coverlet.
 void drift(){
  Stage m(64,36,1);Pass next(m,t+.016f);
  const Lens& future=m.eye;
  Frame b=S.image;
  for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
   int k=i+j*S.w;
   V p=S.eye.unproject(i+.5f,j+.5f,min(S.z[k],250.f));
   V q=future.scan(p);
   float dx=q.x*S.w/m.w-i-.5f,dy=q.y*S.h/m.h-j-.5f;
   if(S.hit[k].tag==SPRAY||S.hit[k].tag==CASCADE)dy+=S.eye.f*.209f/max(S.z[k],5.f);
   float dist=len(dx,dy);
   if(dist<1.07f)continue;
   float r=min(S.w/86.f,dist)/dist;
   V c=S.image.px[k]*2;
   for(int f=1;f<=4;++f){
    float amount=r*.12f*f;
    c+=S.image.sample(i+dx*amount,j+dy*amount);
    c+=S.image.sample(i-dx*amount,j-dy*amount);
   }
   b.px[k]=c*.1f;
  }
  S.image=std::move(b);
 }
 void shoot(){
  stone.build();
  S.resolve([&](int k,V p,V N,V E,Film a){return landscape(k,p,N,E,a);},[&](V d){return sky(d);});
  drift();
  float range=dot(bird.center-S.eye.p,S.eye.n);
  Frame composite=S.image;
  S.cast=true;
  int samples=bird.amp>.29f?7:3;
  for(int s=0;s<samples;++s){
   std::fill(S.z.begin(),S.z.end(),9999.f);
   std::fill(S.shadow.begin(),S.shadow.end(),9999.f);
   float dt=(s/(samples-1.f)-.5f)*.0091f;
   Macaw exposure(S,t+dt);
   // Track the flight path continuously during the exposure.
   exposure.center+=bird.route(t)-bird.route(t+dt);
   exposure.model();
   for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
    int k=i+j*S.w;
    if(S.z[k]>1000.f)continue;
    V dir=S.eye.ray(i+.5f,j+.5f);
    V p=S.eye.p+dir*S.z[k],E=-unit(dir),N=unit(S.hit[k].n);
    if(dot(N,E)<0)N=-N;
    V c=feathers(k,p,N,E,S.hit[k]);
    composite.px[k]+=(c-S.image.px[k])/float(samples);
   }
  }
  S.image=std::move(composite);
  S.print(range,.907f,1.717f,.087f,.011f,.461f,1.026f).write();
 }
};
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i){
  Stage S(w,h,2);
  Pass pass(S,(f+i)/24.f);
  pass.shoot();
 }
 return 0;
}
