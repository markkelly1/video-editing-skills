// A stroke is released from each spar end into the air. Its carrying water spreads
// outwards as the pigment dries. Reproject it in the moving camera before laying
// it onto the paper, testing its depth against the kite, foliage and hill.
namespace wind {
struct Trace {
  float distance=1000,age=0, radius=0;
};
V drop(float birth,float age,float side){
  Flight k(birth);
  float u=age/32.f;
  V emission=k.silk(side,0,birth);
  return emission+V{.55f*u+.133f*sinf(4*u+birth*.13f)*u,
       -.46f*u*u+.46f*u*sinf(.205f*birth+.14f*age+side*.5f)+.22f*u*side,
       -.21f*sin(.13f*birth)*u-.39f*u};
}
void stroke(Stage&d,float side){
  int w=d.w,h=d.h,xlo=w,xhi=0,ylo=h,yhi=0;
  float f=d.frame;
  vector<Trace> buf(w*h);
  float lifetime=side<0?42.f:29.f;
  for(float a=0;a<lifetime;a+=.5f){
    float b=a+.5f;
    V p=d.screen(drop(f-a,a,side)),q=d.screen(drop(f-b,b,side));
    p.x=(p.x-.5f)*.5f;p.y=(p.y-.5f)*.5f;
    q.x=(q.x-.5f)*.5f;q.y=(q.y-.5f)*.5f;
    V delta=q-p;delta.z=0;
    float inv=1/max(.001f,len2(delta));
    auto size=[&](float t,float z){
      float u=t/lifetime;
      float rad=(.024f+.355f*sqrtf(u)+.094f*noise2((f-t)*.172f,side*.31f))*s(-4,5,t);
      return d.cam.focal*.5f*max(.009f,rad)*(side>0?.388f:1.f)/z;
    };
    float r0=size(a,p.z),r1=size(b,q.z),margin=1.65f*max(r0,r1)+3;
    int left=max(0,int(min(p.x,q.x)-margin)),right=min(w-1,int(max(p.x,q.x)+margin));
    int top=max(0,int(min(p.y,q.y)-margin)),bottom=min(h-1,int(max(p.y,q.y)+margin));
    xlo=min(xlo,left);xhi=max(xhi,right);ylo=min(ylo,top);yhi=max(yhi,bottom);
    for(int j=top;j<=bottom;j++)for(int i=left;i<=right;i++){
      int id=j*w+i;
      V xy={float(i)-p.x,float(j)-p.y,0};
      float t=sat(dot(xy,delta)*inv);
      float z=mix(p.z,q.z,t);
      // The spar and its ribbons reserve paper where they pass in front.
      if(d.depths[id].z < z+.48f || d.depths[id].z<d.focus+1.7f)continue;
      V offset=xy-delta*t;
      float r=mix(r0,r1,t);
      float dist=len(offset)/max(1.f,r);
      if(dist<buf[id].distance)buf[id]={dist,mix(a,b,t),r};
    }
  }
  V tint=side>0?rgb(0xff9b32):rgb(0xe03745);
  V edge=side>0?rgb(0xd2501e):rgb(0x8d2245);
  V inkline=side>0?rgb(0x873231):rgb(0x612443);
  for(int j=ylo;j<=yhi;j++)for(int i=xlo;i<=xhi;i++){
    int id=j*w+i;Trace n=buf[id];if(n.distance>1.61f)continue;
    float a=n.age,fresh=s(lifetime,4,a);
    float strength=s(28,49,f-a)*(.85f+.15f*sinf(.18f*(f-a)));
    float drifting=noise2((i-.11f*f)*.046f,j*.057f)+.46f*noise2(.127f*i,.116f*j);
    float n2=noise2(i*.24f,j*.22f);
    float shape=s(1,15,a);
    float u=n.distance+(.148f+.21f*shape)*drifting+.093f*n2;
    float backrun=noise2(.029f*i+.006f*j,.057f*j-.093f*f);
    u+=.31f*shape*backrun;
    float mask=s(1.02f,.72f,u);
    float core=s(.301f,.012f,n.distance);
    float rim=s(.161f,.017f,abs(u-.84f));
    float wet=s(.4f,1.f,u);
    float fine=s(1.35f,.13f,n.distance*n.radius+.29f*n2);
    float grain=s(-.61f,.34f,backrun+.32f*n2);
    V pigment=mix(tint,edge,wet);
    float impact=mask*(.16f+.28f*fresh+.26f*grain)+.17f*core+.42f*rim;
    float opacity=sat(impact)*fresh*strength*(.83f-.16f*drifting);
    fine*=s(.17f,.91f,1-.42f*drifting-.83f*shape*backrun);
    if(side>0){opacity*=s(-.6f,.32f,drifting+.28f);fine*=.51f;}
    V c=mix(d.image[id],pigment,opacity);
    c=mix(c,inkline,fine*fresh*strength*(.6f+.32f*grain));
    d.image[id]=c;
  }
}
// Flood the paper at scattered points along the open edge and let the pools
// drift with the same wind as the ribbon. Each pool starts on a real spar.
void spatters(Stage& d,float side){
  int f=int(d.frame);int w=d.w,h=d.h;
  for(int k=max(30,f-42);k<=f;k++)for(int j=0;j<3;j++){
    float age=f-k,u=age/42.f;
    int seed=113*k+7*j+(side<0?1923:3114);
    V scatter={bipolar(seed+3),bipolar(seed+5),bipolar(seed+6)};
    V p=drop(k,age,side)+scatter*((.19f+.51f*rnd(seed+4))*s(0,.7f,u));
    V a=d.screen(p);
    float x=(a.x-.5f)*.5f,y=(a.y-.5f)*.5f;
    float size=(.010f+.070f*pow4(rnd(seed+9)))*s(0,.46f,u);
    float r=.5f*size*d.cam.focal/a.z;
    if(r<.23f) continue;
    V hue=side<0?mix(rgb(0xdc2e39),rgb(0x903237),rnd(seed+7)):mix(rgb(0xfdbb34),rgb(0xde6c1d),rnd(seed+7));
    float strength=s(31,48,k)*s(.92f,.28f,u)*s(0,.16f,u);
    for(int iy=max(0,int(y-1-1.5f*r));iy<=min(h-1,int(y+1+1.5f*r));iy++)
    for(int ix=max(0,int(x-1-1.5f*r));ix<=min(w-1,int(x+1+1.5f*r));ix++){
      int id=iy*w+ix;
      if(d.depths[id].z<max(d.focus+1.7f,a.z)) continue;
      float dist=sqrtf(sq(ix-x)+sq(iy-y))/r+.25f*noise2(ix*.24f,iy*.21f);
      float opacity=s(1+.32f/r,.72f-.29f/r,dist)*(.37f+.28f*s(.33f,.85f,dist)+.23f*s(5,1,r))*strength;
      d.image[id]=mix(d.image[id],hue,opacity);
    }
  }
}
void afterimage(Stage&d){
 if(control||d.frame<28)return;
 stroke(d,1);
 stroke(d,-1);
 spatters(d,1);
 spatters(d,-1);
}
}
