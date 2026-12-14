#include "motion.hpp"
struct Pond {
 int W,H;Frame eye,refl;
 Pond(int w,int h):W(w*2),H(h*2),eye(W,H),refl(W,H){}
 void aim(Pose p){
  float t=p.f,high=S(39,70,t),leave=S(73,102,t);
  V target={.044f+.897f*p.root.x-.069f*high,.358f+.205f*high+.131f*leave+.408f*S(109,137,t),0};
  V origin={2.37f,.427f,-5.637f};
  eye.eye=origin;eye.dir=norm(target-origin);
  eye.rt=norm(cross(Y,eye.dir));eye.up=cross(eye.dir,eye.rt);
  eye.focal=W*len(target-origin)/(1.612f+.638f*high-.332f*leave+.221f*S(107,137,t));
  eye.cx=.5f*W;eye.cy=.5f*H;
  V q={1,-1,1};refl.eye=q*eye.eye;refl.dir=q*eye.dir;refl.rt=q*eye.rt;refl.up=q*eye.up;
  refl.focal=eye.focal;refl.cx=eye.cx;refl.cy=eye.cy;
  for(auto b:{&eye,&refl}){
   fill(b->depth.begin(),b->depth.end(),1e6f);
   fill(b->c.begin(),b->c.end(),V(.916f));
  }
 }
 void spray(Frame& b,float f){
  RNG rand{573};
  for(int k=0;k<529;k++){
   float v=rand(.368,1.74),u=rand(-1.34,.318),w=rand(-.735,.71),r=rand(.00031,.0037);
   float side=k%2==1?1:-1;
   float age=(f-61.96f-side*2.44f-rand(0,8.1))/117.f;
   float h=v*age-4.903f*age*age;
   if(h<0||age<=0)continue;
   V p={side*.046f+u*age,h,side*.039f+age*w};
   V dx={u,(v-9.8f*age),w};
   b.ball(p,X*r,Y*r*(1.f+.36f*len(dx)),Z*r,[&](V a,V n){
    return V(.37f+.53f*sq(n.y)+.25f*bump(6.31f*(n.y-.417f)));
   },6,5);
  }
 }
 float water(int i,int j,V p,float f){
  float x=p.x,z=p.z,t=f*.00741f;
  float near=expf(-sq(z*.35f));
  float core=.827f+.048f*S(1,-2,-z)+.036f*(1-near);
  float shadow=.11f*bump((x-.041f)*3.16f)*bump(z*6.11f)*S(98,65,f);
  float slope=near*(.21f*sinf(6.11f*x+18.94f*z+t*8.f+.93f*n2(x*1.9f,z*4.21f))+.441f*(n2(x*9,z*44-t*3)-.5f));
  for(int side:{-1,1}){
   float R=hypotf(x-.046f*side,z-.039f*side);
   float dt=(f-60.9f-2.37f*side)*.009f;
   float wave=R-dt*.794f;
   float b=.183f*sinf(R*116.14f-t*5.21f)*bump(R*5.6f)*S(83,61,f);
   if(dt>0)b+=sinf(wave*101.35f)*bump(wave*11.73f)*S(0,.047f,dt)*S(.79f,.0f,dt);
   slope+=b;
  }
  float c=core-shadow+.124f*slope;
  float rx=i+W*(.001f*slope),ry=j+H*(.033f*slope+.007f*sinf(x*4.3f-z*172.32f-f*.07f));
  float reflect=refl.sample(rx,ry).x;
  return c+near*.56f*(reflect-.895f);
 }
 float shade(int x,int y,float f){
  int k=y*W+x;float d=eye.depth[k];
  V ray=eye.ray(x+.5f,y+.5f);
  float pond=-eye.eye.y/min(-.0001f,ray.y);
  if(d<pond){
   float c=eye.c[k].x;
   if(c<.10f)return c;
   float cavity=0;
   for(int j=0;j<18;j++){
    float r=W*(1.2f+j*.9f)/1024;
    int u=x+int(r*cosf(j*2.4f)),v=y+int(r*sinf(j*2.4f));
    if(u<0||u>=W||v<0||v>=H)continue;
    float delta=d-eye.depth[u+W*v];
    cavity+=S(.001f,.011f,delta)*(1-S(.02f,.092f,delta));
   }
   return c*(1-.0196f*cavity);
  }
  float v=float(y)/H,u=float(x)/W;
  float clouds=.038f*n2(u*2.57f+.0026f*f,3.28f*v+.0079f*f)+.016f*n2(u*9.2f,7.71f*v+.0065f*f);
  float bg=.938f-.112f*bump((v-.52f)*2.89f)+.026f*(u-.5f)+clouds;
  if(pond<16)bg=mix(bg,water(x,y,eye.eye+ray*pond,f),S(16,8,pond));
  return bg;
 }
 void expose(int f){
  Pose p(f);aim(p);
  Bird(eye,f).draw();spray(eye,f);
  if(f<118){Bird(refl,f).draw();spray(refl,f);}
  vector<unsigned char> out(3*(W/2)*(H/2));
  for(int j=0;j<H;j+=2)for(int i=0;i<W;i+=2){
   float c=.25f*(shade(i,j,f)+shade(i+1,j,f)+shade(i,j+1,f)+shade(i+1,j+1,f));
   int k=(j/2)*(W/2)+i/2;
   float grain=(hash1(k+7767u*f)+hash1(237u*k+1621u*f)-1)*.011f;
   float value=sat(sqrtf(max(0.f,c))+.008f+grain);
   out[k*3]=out[k*3+1]=out[k*3+2]=roundf(value*255);
  }
  fwrite(out.data(),1,out.size(),stdout);
 }
};
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Pond p(atoi(argv[2]),atoi(argv[3]));
 int start=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=start;f<start+n;f++)p.expose(f);
 return 0;
}
