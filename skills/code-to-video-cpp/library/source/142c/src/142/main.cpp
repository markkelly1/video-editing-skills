// At the forest line. The lit cabin remains still against four banks of firs.
#include "ridge.hpp"
V moon(V d,float t){
 float x=(d.x+.018f)/.085f,y=(d.y-.006f)/.085f;
 float r=sqrt(x*x+y*y);
 V c=mix(col(0x080f2a),col(0x336595),ss(.069f,-.067f,d.y));
 c+=V(.12f,.227f,.379f)*expf(-2.81f*abs(r-1));
 if(r<1.002f){
  V n(x,y,sqrt(sat(1-r*r)));
  float k=fbm3(n*3.2f,5);
  float h=fbm3(n*V(19,22,20),4);
  float mare=ss(-.09f,.37f,k+.21f*h+.37f*x+.107f);
  float shade=.902f+.11f*k+.078f*h-.317f*mare;
  float crater=length(V(x+.006f,y+.547f,0));
  shade+=.115f*gauss((crater-.029f)/.006f)-.142f*gauss(crater/.022f);
  float angle=atan2f(y+.547f,x+.006f);
  shade+=.105f*gauss(crater/.247f)*sat(.66f+noise(angle*7,crater*.67f));
  V land=V(.726f,.991f,1.23f)*(shade*(.86f+.22f*n.z+.085f*y));
  c=mix(c,land,ss(1.002f,.995f,r));
 }
 float cloud=fbm((d.x-.0019f*t)*9.7f,d.y*49.1f,4);
 float bank=ss(.303f,1.221f,cloud);
 c=mix(c,V(.067f,.13f,.196f),(.19f+.32f*ss(0,-.086f,d.y))*bank);
 float mountain=-.062f+.009f*fbm(d.x*18,37,5)+.157f*abs(d.x);
 float shade=ss(mountain+.008f,mountain-.006f,d.y);
 return mix(c,V(.036f,.087f,.131f),shade*.82f);
}
Frame skyfield(Stage&S,float t){
 Frame bg(S.w0,S.h0);
 for(int j=0;j<bg.h;j++)for(int i=0;i<bg.w;i++){
  V d=unit(S.eye.ray(2*i+1,2*j+1));
  bg(i,j)=moon(d,t);
 }
 RNG G{16265};
 for(int k=0;k<438;++k){
  V p(G.s()*.212f,G.span(-.01f,.13f),-1);
  float b=G.span(.06f,.56f)*(.66f+.33f*sin(2*t+k))*(1-ss(.079f,.093f,length(V(p.x+.018f,p.y-.006f,0)) )*.1f);
  int i=(S.eye.shiftX+dot(p,S.eye.u)*S.eye.f)/2,j=(S.eye.shiftY-dot(p,S.eye.v)*S.eye.f)/2;
  if(i<1||i>=bg.w-1||j<1||j>=bg.h-1||length(V(p.x+.018f,p.y-.006f,0))<.097f)continue;
  bg(i,j)+=rime*b;
 }
 return bg;
}
void fog(Stage&S,Stag& deer){
 float t=deer.t;
 int w=S.w0/2,h=S.h0/2;
 Frame mistline(w,h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float u=float(i)/w,v=float(j)/h;
  float layer=fbm(u*6-t*.139f,v*21,4);
  float cloud=ss(-.761f,.938f,layer)*ss(.524f,.846f,v)*ss(1.013f,.769f,v);
  float drift=ss(.54f,.806f,v)*ss(.998f,.82f,v)*(.76f+.24f*fbm(u*9-t*.331f,v*23,4));
  mistline(i,j)=V(.061f*cloud,.048f*drift,.022f*cloud);
 }
 for(int j=int(.511f*S.h);j<S.h;++j)for(int i=0;i<S.w;++i){
  int k=j*S.w+i;
  float z=S.z[k];
  V q=mistline.sample(i*.25f,j*.25f);
  float haze=q.x*ss(20.13f,26.22f,z)+q.y*ss(21.74f,34.12f,z)+q.z*.27f;
  S.image.px[k]+=V(.39f,.76f,1.21f)*haze;
 }
 // The vapour is emitted at the jaw in world space. Every puff keeps its
 // launch direction as the head settles away from it.
 RNG R{54681};
 for(int i=0;i<119;i++){
  float born=R.span(3.22f,4.53f),dt=t-born;
  V speed=V(R.span(.76f,1.32f),R.span(.26f,.73f),R.span(-.23f,.32f));
  float radius=R.span(.041f,.168f);
  float a=R.r();
  if(dt<0||dt>1.56f)continue;
  Stag past(born);
  V start=past.head(V(1.378f,-.98f,0));
  V p=start+speed*(dt*(1.68f-.429f*dt))+V(.061f*sin(7*dt+a*TAU),.102f*cos(dt*4.1f+i),.026f);
  V q=S.eye.scan(p);
  float size=radius*(1+dt*2.52f)*S.eye.f/q.z;
  float weight=ss(0,.17f,dt)*ss(1.57f,.39f,dt)*.129f;
  for(int j=max(0,int(q.y-size));j<min(S.h,int(q.y+size+1));j++)
  for(int i=max(0,int(q.x-size));i<min(S.w,int(q.x+size+1));i++){
   int k=j*S.w+i;
   float r=(sq(q.x-i)+sq(q.y-j))/sq(size);
   if(r>1||q.z>S.z[k])continue;
   V c=mix(V(.152f,.263f,.451f),V(.882f,1.132f,1.506f),ss(.09f,.47f,lum(S.image.px[k])));
   S.image.px[k]=mix(S.image.px[k],c,weight*sq(1-r));
  }
 }
}
void draw(int W,int H,int f){
 float t=f/24.f;
 Stag deer(t);
 Stage S(W,H,2);
 S.aim(V(-.069f+.14f*t/6,.014f,28),V(-.124f,.075f,0),10.91f-.56f*ss(.06f,5.61f,t));
 Frame sky=skyfield(S,t);
 deer.model(S);ridgeLine(S);flock(S,t);
 S.resolve([&](int k,V p,V N,V E,Film a){
  if(a.tag==LAMP)return a.c*1.43f;
  if(a.tag==FIR||a.tag==ROCK||a.tag==WALL)return mix(black,V(.013f,.030f,.056f),.91f*ss(6.59f,2.85f,p.z));
  if(a.tag==FEATHER)return V(.012f,.027f,.048f);
  float rim=sq(sat(1-dot(N,E)));
  float sky=sat(dot(N,unit(V(.26f,.69f,-.31f))));
  V c=a.c+rime*(rim*sky*.087f);
  if(a.tag==EYE)c+=rime*.56f*pow(sat(dot(N,unit(V(.46f,.47f,.72f)))),19.f);
  if(control)c+=V(.14f,.36f,.46f)*(.22f+.78f*sat(dot(N,unit(V(.28f,.66f,1)))));
  return c;
 },[&](V d){
  float z=dot(d,S.eye.n);
  return sky.sample((S.w*.5f+S.eye.f*dot(d,S.eye.u)/z)*.5f-.5f,(S.h*.5f-S.eye.f*dot(d,S.eye.v)/z)*.5f-.5f);
 });
 deer.fur(S);
 fog(S,deer);
 S.print(28,0,8,.021f,.008f,.911f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)draw(w,h,f+i);
}
