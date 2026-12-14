#pragma once
namespace halite {
float river(float x){return .56f*sin(x*1.56f+.28f)-.43f*x;}
float width(float t){return 1.01f-.58f*ss(.15f,.95f,t);}
struct Crystal {
 V p;
 Axes A;
 float radius,salt,seed;
 int steps;
 void make(Stage &S)const{
  if(radius<.002f)return;
  for(int face=0;face<6;++face){
   V n=A(face/2==0?X:face/2==1?Y:Z)*(face&1?-1:1);
   if(p.y+radius*(n.y+1.42f)<-.02f)continue;
   if(dot(n,unit(S.eye.p-p))<-.76f&&dot(n,S.sun)<-.49f)continue;
   V a=A(face/2==0?Y:face/2==1?Z:X),b=cross(n,a);
   const int rings=control?0:steps;
   auto point=[&](float u,float v,float setback,float ledge,float layer){
    V d=n*(1-setback)+a*u+b*v;
    return Point{p+d*radius,V(u,v,layer),V(salt,ledge,seed),1};
   };
   float step=1.f/(rings+1);
   auto off=[&](float s){return .738f*s+.0034f*sin((17.f*s+face)*seed)*ss(.0f,.16f,s);};
   auto band=[&](float r,float r1,float h,float h1,float ledge,float layer){
    for(int q=0;q<4;++q){
     auto corner=[&](int i,float x,float y){
       return point((i==1||i==2)?x:-x,(i==2||i==3)?x:-x,y,ledge,layer);
     };
     S.face(corner(q,r,h),corner((q+1)&3,r,h),corner((q+1)&3,r1,h1),corner(q,r1,h1));
    }
   };
   for(int k=0;k<rings;++k){
    float d=k*step;
    float h=off(d),h1=off(d+step);
    float r=1-d,r1=r-step;
    band(r,r1+.15f*step,h,h+.026f*step,0,k);
    band(r1+.15f*step,r1+.052f*step,h+.026f*step,h+.15f*step,1,k);
    band(r1+.052f*step,r1,h+.15f*step,h1,.3f,k);
   }
   float r=step,h=off(1-step);
   S.face(point(-r,-r,h,0,rings),point(r,-r,h,0,rings),point(r,r,h,0,rings),point(-r,r,h,0,rings));
  }
 }
};
V studio(V r){
 // The last band of sun over a cold basin, and the dark mountain reflection beneath.
 float amber=gauss((r.y-.12f)/.23f)*ss(.43f,-.71f,r.x);
 float blue=gauss((r.y-.46f)/.41f)*ss(-.24f,.83f,r.x);
 float stripe=gauss((r.x+.18f*r.z+.11f)/.12f)*gauss((r.y-.56f)/.61f);
 float sun=gauss(length(r-unit(V(-.75f,.58f,-.67f)))/.29f);
 return V(.022f,.028f,.072f)+V(1.81f,.68f,.137f)*amber+V(.48f,.91f,1.56f)*blue+V(.94f,.88f,.77f)*stripe+V(3,2.2f,1.18f)*sun;
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 float f=ss(-.24f,1.23f,t);
 Stage S(w,h);
 S.aim(V(1.43f-2.57f*f,3.37f-1.61f*f,4.16f),V(-.34f+.67f*f,.03f+.23f*f,.02f),4.8f-1.03f*f);
 S.light(V(-.75f,.58f,-.67f),0,6.25f,1512);
 std::vector<Crystal> garden;
 RNG R{4819};
 auto nucleus=[&](float x,float z,float radius,float onset,float duration,float tilt,float turn,float yaw,int steps){
   float growth=ss(onset,onset+duration,t);
   float size=radius*growth;
   V p(x,size*.29f-.006f,z);
   Axes A=Axes{}.turn(X,tilt).turn(Z,turn).turn(Y,yaw);
   garden.push_back({p,A,size,R.r(),R.r(),steps});
 };
 // A persistent distribution of sites is exposed as the liquid front recedes.
 for(int i=0;i<3190;++i){
  float x=R.s()*4.8f,z=R.span(-6.4f,2.36f);
  float dist=abs(z-river(x))+.102f*noise(4*x,5*z);
  float edge=ss(1.43f,.42f,dist);
  float onset=.29f+(1-dist)*.82f+R.span(-.21f,.03f);
  float maxR=R.span(.018f,.087f)+.144f*pow(R.r(),6.f)*(.44f+.63f*edge);
  if(dist<.443f||len(x-.18f,z+.34f)<.52f)continue;
  nucleus(x,z,maxR,onset,.39f,R.s()*.88f,R.s()*.95f,R.s()*1.44f,maxR>.125f?3:(maxR>.068f?1:0));
 }
 nucleus(-1.23f,.84f,.331f,-.02f,.63f,.73f,-.18f,.47f,5);
 nucleus(-.67f,-.84f,.42f,-.11f,.67f,.12f,.08f,-.55f,6);
 nucleus(1.43f,.41f,.34f,-.23f,.84f,.29f,.23f,-.21f,5);
 nucleus(-.18f,.41f,.28f,.14f,.48f,.41f,.26f,-.39f,5);
 nucleus(.38f,-.31f,.617f,.168f,.751f,.54f,-.25f,.52f,8);
 nucleus(.75f,.46f,.212f,.31f,.67f,1.04f,-.37f,.27f,4);
 // Minor crystallites share the parent lattice and grow on selected outer edges.
 int base=garden.size();
 for(int i=base-6;i<base;++i){
  Crystal c=garden[i];
  for(int j=0;j<74;++j){
   int edge=j%3;
   V off(R.s(),R.s()>0?1:-1,R.s()>0?1:-1);
   for(int l=0;l<edge;++l)off=swizzle(off);
   float scale=R.span(.006f,.05f)*ss(.12f,.95f,c.radius/.45f);
   V p=c.p+c.A(off)*c.radius;
   if(p.y<0)continue;
   garden.push_back({p,c.A.turn(Y,R.s()*.23f),c.radius*scale,R.r(),R.r(),0});
  }
 }
 for(auto &c:garden){
  V q=S.eye.scan(c.p);
  float r=1.96f*c.radius*S.eye.f/max(.01f,q.z);
  if(q.x<-r-91||q.x>S.w+r+58||q.y<-r-100||q.y>S.h+r+35)continue;
  if(c.p.z< -1.75f)c.steps=0;
  c.make(S);
 }
 S.resolve([&](int k,V p,V N,V E,Film a){
  float vis=S.shade(p,.007f,.82f);
  float oc=S.z[k]<6.6f?S.occlusion(k,N,.21f):.29f,edge=ss(.982f,1,max(abs(a.c.x),abs(a.c.y)));
  float direct=sat(dot(N,S.sun));
  V r=reflect(-E,N);
  float fres=sq(1-dot(E,N));
  float tint=a.s.x;
  V reflection=studio(r);
  float fine=noise(68*a.c.x,76*a.c.y),hair=noise(a.c.x*12,a.c.y*142);
  float layer=a.c.z;
  float flaw=sat(.35f*fine+.19f*hair+.17f*sin(71*max(abs(a.c.x),abs(a.c.y)))+.21f);
  V ice=mix(V(.53f,.65f,.81f),V(.99f,.712f,.48f),tint);
  float ambient=.074f+.092f*sat(N.y);
  float through=.17f*sat(-dot(S.sun,N))*vis+.18f*sq(sat(1-length(a.c*.5f)));
  V c=ice*(V(.64f,.76f,1)*(ambient+through)+V(1.72f,.84f,.20f)*(vis*direct*.68f));
  c+=reflection*(.29f+.44f*fres+.533f*a.s.y)*(.53f+.47f*vis);
  c+=V(1.8f,1.49f,.99f)*((.26f+.76f*vis)*a.s.y*.53f+edge*.55f);
  c*=1-.62f*oc;
  c+=V(.32f,.48f,.84f)*ss(.56f,.98f,dot(N,Y))*sat(1-vis)*(.25f+.75f*flaw);
  c*=.84f+.51f*flaw+.091f*sin(layer*4.4f+a.s.z*7.1f);
  c*=.68f+.32f*ss(.0f,.096f,p.y);
  return c;
 },[](V d){return V(0);});
 // Reflect the visible facets across the brine surface and fill small interpolation holes.
 Frame glint(w,h);
 for(int j=0;j<S.h;j+=2)for(int i=0;i<S.w;i+=2){
  int k=j*S.w+i;if(!S.hit[k].tag)continue;
  V p=S.eye.unproject(i+.5f,j+.5f,S.z[k]);
  if(p.y<0)continue;
  p.y=-p.y;
  V m=S.eye.scan(p);
  int x=int(m.x*.5f),y=int(m.y*.5f);
  if(unsigned(x)>=w||unsigned(y)>=h)continue;
  glint(x,y)=S.image.px[k]*expf(3*p.y);
 }
 glint.blur(2,2);
 for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
  int k=j*S.w+i;
  V dir=S.eye.ray(i+.5f,j+.5f);
  float depth=S.eye.p.y/max(.002f,-dir.y);
  if(depth>S.z[k])continue;
  V p=S.eye.p+dir*depth;float x=p.x,z=p.z;
  float dist=abs(z-river(x))+.102f*noise(4*x,5*z);
  float wave=fbm(x*9,z*21-t*3,3);
  float margin=dist-width(t)+wave*.02f;
  float sun=gauss((x+1.22f+.54f*z+wave*.061f)/.19f);
  V water=V(.005f,.009f,.022f)+glint.sample(i*.5f+wave*1.43f,j*.5f)*.41f;
  water+=V(.49f,.133f,.038f)*sun*(.56f+.44f*wave);
  float dry=ss(-.03f,.15f,margin);
  float grit=fbm(43*x,37*z,3);
  float vis=S.shade(p,.011f,1);
  V shore=V(.54f,.41f,.36f)*(.61f+.29f*grit)+V(.08f,.1f,.16f);
  V film=V(.63f,.41f,.28f)*gauss(margin/.012f)*(.68f+.33f*wave);
  S.z[k]=depth;
  S.image.px[k]=(mix(water,shore,dry)+film)*(.36f+.64f*vis);
 }
 float focus=length(S.eye.p-V(.12f,.27f,-.19f))+mix(.71f,-.47f,ss(.0f,.77f,t));
 S.print(focus,26,16,.091f,.012f,1.12f,1.1f).write();
}
}
