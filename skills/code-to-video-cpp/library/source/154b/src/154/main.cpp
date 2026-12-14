#include "spritz.hpp"
struct Terrace{
 Stage&S;
 float t;
 Soda soda;
 Ice cubes[4];
 float swivel;
 V lamp;
 Terrace(Stage&S,float t):S(S),t(t),soda(t),cubes{
  Ice(V(.161f,1.412f,.134f),.201f,1.31f,t),
  Ice(V(-.234f,1.468f,.083f),.168f,-.63f,t),
  Ice(V(.043f,1.57f,-.229f),.207f,2.11f,t),
  Ice(V(.257f,1.038f,-.101f),.18f,2.68f,t)}{
  swivel=ss(.03f,5.93f,t);
  lamp=unit(V(-.574f+.28f*swivel,.773f,-1.f));
  S.aim(V(-.729f+1.187f*swivel,1.463f+.236f*swivel,5.47f),V(0,1.037f+.041f*swivel,0),5.338f-.384f*swivel);
 }
 V reflections(V p,V d)const{
  float x=d.x+.21f*p.x;
  float a=peak(x,-.827f,.052f)+.51f*peak(x,-.701f,.092f);
  float b=peak(x,.926f,.061f)+.41f*peak(x,.776f,.066f);
  float k=peak(d.y,.133f,.687f);
  V c=V(.007f,.012f,.014f)+V(.39f,.84f,1.17f)*ss(.057f,.58f,d.y);
  float glint=powf(sat(dot(d,lamp)),151.f);
  c+=V(1.136f,1.041f,.917f)*(glint*12.77f+k*(6.92f*a+3.16f*b));
  c+=V(.41f,.47f,.52f)*ss(-.22f,-.84f,d.y);
  return c;
 }
 V field(V d)const{
  float u=5.4f*d.x-.106f*swivel,v=4.83f*d.y;
  float n=fbm(1.716f*u+.026f*t,1.419f*v,3);
  V c=mix(col(0x07342c),col(0x546331),sat(.42f+.332f*n+.351f*v));
  c=mix(c,col(0x297e77),.67f*peak(v,-.291f,.746f));
  float glow=peak(u,-.79f,1.369f)*peak(v,.391f,1.27f);
  c+=V(.963f,.681f,.245f)*(glow+.142f*n);
  c+=V(.092f,.086f,.046f)*ss(.021f,.296f,n);
  float x=2.42f*u-.059f*t,y=2.81f*v;
  int i=int(floorf(x)),j=int(floorf(y));
  for(int a=i-1;a<=i+1;a++)for(int b=j-1;b<=j+1;b++){
   unsigned h=unsigned(a*8721+b*747);
   float power=randf(h+75);
   if(power<.712f)continue;
   float radius=.112f+.351f*randf(h+87);
   float aperture=sq(x-a-randf(h))+sq(y-b-randf(h+1));
   float circle=ss(sq(radius+.091f),sq(radius-.049f),aperture);
   c+=V(1.f,.919f,.587f)*(circle*sq((power-.711f)/.289f)*.812f);
  }
  return vmax(c,V(.006f));
 }
 V stone(V p)const{
  float x=p.x,w=p.z;
  float n=fbm(x*4.14f,w*4.861f,4);
  float s=fbm(x*19.1f,w*16.9f,2);
  float grain=noise(218*x,234*w);
  V c=mix(col(0xe5c6a1),col(0xc7ba99),sat(.571f+.471f*n));
  c*=.887f+.143f*n+.121f*s+.091f*grain;
  float horizon=ss(.271f,-4.63f,w);
  c+=V(.147f,.093f,.013f)*horizon;
  V ray=unit(V(-lamp.x,0,-lamp.z));
  float along=dot(ray,p),lateral=dot(cross(Y,ray),p);
  float caustic=peak(lateral,.006f,.202f+.023f*along)*peak(along,1.41f,.73f);
  float wet=peak(len(x,w),.624f,.188f);
  float shadow=ss(.622f,.339f,abs(lateral))*ss(-.48f,-.07f,along)*ss(3.04f,1.08f,along);
  c*=V(1.f)-V(.381f,.653f,.772f)*shadow;
  c+=V(1.237f,.504f,.052f)*caustic;
  c+=V(.183f,.194f,.224f)*wet*ss(.121f,.488f,s);
  c*=.274f+.726f*ss(.476f,.716f,len(x,w));
  return c;
 }
 // Exact nearest and farthest intersections with the circular wall.
 bool tube(V p,V d,float rad,float &a,float &b)const{
  float h=d.x*d.x+d.z*d.z;
  float m=p.x*d.x+p.z*d.z;
  float disc=m*m-h*(p.x*p.x+p.z*p.z-rad*rad);
  if(disc<=0||h<1.e-6f)return false;
  float q=sqrt(disc);
  a=(-m-q)/h;b=(-m+q)/h;
  return true;
 }
 V norm(V p)const{return unit(V(p.x,0,p.z));}
 V slice(V a,V glint)const{
   float r=len(a.x,a.y)/.335f,u=atan2f(a.y,a.x)/TAU+.5f;
   float pore=noise3(a*246.f),grain=fbm(398*u,29*r,3);
   float spoke=ss(.061f,.013f,abs(frac(11*u+.017f*grain+.5f)-.5f));
   float membrane=max({spoke,ss(.814f,.899f,r),ss(.139f,.043f,r)});
   V c=mix(V(1.563f,.294f,.011f)*(.88f+.251f*grain+.118f*pore),pith*1.21f,membrane);
   c=mix(c,peel,ss(.918f,.951f,r));
   return c+glint*.041f;
 }
 V path(V o,V d,float &depth)const{
  float a,b;
  depth=9999.f;
  if(!tube(o,d,radius,a,b))return V(-1);
  if(d.y<0.f){
   a=max(a,(lip-o.y)/d.y);
   b=min(b,-o.y/d.y);
  }else if(d.y>0.f){
   a=max(a,-o.y/d.y);
   b=min(b,(lip-o.y)/d.y);
  }
  if(a>=b||b<0)return V(-1);
  depth=max(.0001f,a);
  V p=o+d*depth,n=norm(p);
  bool top=p.y>=lip-.0005f;
  V front=p;
  V reflected=reflections(p,reflect(d,top?Y:n));
  float fres=fresnel(.044f,-dot(d,top?Y:n));
  float y=p.y;
  bool fluid=false;
  if(!top){
   d=bend(d,n,1.f/1.517f);
   float in,out;
   if(!tube(p,d,well,in,out))return mix(field(d)*.181f,reflected,fres);
   p+=d*in;
   n=norm(p);
   fluid=p.y>=base&&p.y<=fill;
   if(p.y<base){
    float rib=peak(front.y,.062f,.014f)+.54f*peak(front.y,.097f,.006f);
    return mix(V(.141f,.177f,.161f)+V(.721f,.537f,.192f)*rib+V(.317f,.249f,.213f)*peak(n.x,-.388f,.214f),reflected,.204f+fres*.51f);
   }
   d=bend(d,n,1.517f/(fluid?1.342f:1.f));
  }
  if(p.y>1.36f && p.x<-.094f){
   Axes axes=Axes{}.turn(Z,.284f).turn(Y,-.521f).turn(X,-.133f);
   V center(-.413f,1.769f,.198f);
   float t0=(dot(center-p,axes.z)+.046f)/dot(d,axes.z);
   V q=axes.local(p+d*t0-center);
   if(t0>=0&&t0<.91f&&len(q.x,q.y)<.334f){
    V c=slice(q,V(0));
    if(fluid)c=mix(c,V(1.07f,.521f,.027f),.371f);
    return mix(c,reflected,fres);
   }
  }
  if(!fluid&&p.y>1.61f&&p.x>.019f){
   float dist=(.014f-p.z)/min(-.001f,d.z);
   V q=p+d*dist;
   float f=(q.y-1.612f)/.426f;
   float core=abs(q.x-.229f-.084f*f);
   if(dist>0.f&&dist<1.f&&f>0.f&&core<.012f)return mix(leaf*.67f,reflected,fres);
  }
  if(!fluid){
   float plane=(fill-p.y)/min(-1e-7f,d.y);
   V q=p+d*plane;
   if(plane>.0001f&&len(q.x,q.z)<well){
    p=q;
    V surface=unit(Y+V(.014f*sin(p.x*24.f+4.88f*t),0,.023f*sin(p.z*13.f-3.715f*t)));
    reflected=mix(reflected,reflections(p,reflect(d,surface)),.773f);
    fres=.179f+.481f*fresnel(.023f,-dot(d,surface));
    d=bend(d,surface,1/1.342f);
    fluid=true;
   }
  }
  if(!tube(p,d,well,a,b)||b<.0001f)return mix(field(d),reflected,fres);
  bool floor=d.y<0&&p.y+d.y*b<base;
  if(floor)b=(base-p.y)/d.y;
  V end=p+d*b;
  V outward=floor?Y:-norm(end);
  V glass=bend(d,outward,(fluid?1.342f:1.f)/1.517f);
  V z=glass;
  float s,u;
  if(!floor&&tube(end,glass,radius,s,u)){
   V q=end+glass*u;
   z=bend(glass,-norm(q),1.517f);
  }
  V env=field(z);
  if(!fluid){
   float edge=peak(p.y,fill+.015f,.017f);
   return mix(env*.811f+V(.78f,.346f,.048f)*edge,reflected,fres);
  }
  float tint=ss(.359f,1.781f,p.y);
  V extinction=V(.112f,1.721f,5.339f)*mix(1.34f,.529f,tint);
  V transmission=vecexp(-extinction*b);
  float caustic=peak(n.x,-.273f,.63f);
  V inner=V(1.811f,.863f,.217f)*(.356f+.632f*caustic);
  V c=(env*.382f+inner)*transmission;
  float lateral=abs(dot(norm(front),V(d.z,0,-d.x)));
  float taper=.384f+.616f*ss(.76f,.48f,lateral);
  c*=taper*(.673f+.327f*ss(.118f,1.111f,p.y));
  c+=V(.986f,.375f,.023f)*peak(n.x,-.294f,.217f)*ss(.17f,1.671f,p.y);
  c+=V(.43f,.094f,.008f)*peak(front.y,.149f,.019f);
  c+=V(.378f,.372f,.112f)*peak(p.y,fill-.021f,.022f);
  if(floor)c*=.49f+.49f*ss(base,base+.13f,p.y);
  V iceN,coord;
  float stop=b;
  if(p.y>.701f)for(auto&cube:cubes)stop=cube.hit(p,d,stop,iceN,coord);
  if(stop<b){
   float k=sat(-dot(iceN,d));
   V glow=reflections(p+d*stop,reflect(d,iceN));
   float tiny=fbm3(coord*43.721f,3);
   V c2=V(.972f,.851f,.634f)*(.392f+.417f*noise3(coord*9.4f)+.177f*tiny);
   c2+=root(glow)*(.306f+.431f*fresnel(.04f,k));
   V ice=vecexp(-extinction*stop)*c2;
   c=mix(c,ice,.489f+.39f*pow(1-k,2.f));
   c+=V(.249f,.178f,.076f)*peak(k,.31f,.127f);
  }
  V N;float size=.01f;
  float bubble=soda.hit(p,d,stop,N,size);
  if(bubble<stop){
   float k=sat(-dot(N,d));
   V L=reflect(d,N);
   float glint=pow(sat(dot(L,lamp)),17.f);
   V shine=reflections(p+d*bubble,L)*.368f;
   V bcol=c*(.141f+.961f*k*k)+V(.741f,.439f,.123f)*ss(0,-.76f,N.y);
   bcol+=(shine+V(4.f,3.22f,1.97f)*glint)*vecexp(-extinction*bubble);
   c=mix(c,bcol,.678f);
  }
  if(control)c=V(.351f,.124f,.013f);
  return mix(c,reflected,fres);
 }
 V shade(V p,V N,V d,Film a)const{
  V reflectDir=reflect(d,N);
  V glint=reflections(p,reflectDir);
  if(a.tag==LEAF){
   float u=a.s.x,v=a.s.y;
   float ribs=peak(u,0,.042f)+peak(frac(v*8.f-abs(u)*1.281f+.5f),.51f,.041f)*.5f;
   float n=fbm(34*u,39*v,3);
   V c=leaf*(.62f+.122f*n+.56f*abs(dot(sun,N)));
   c+=V(.247f,.216f,.046f)*ribs;
   return c+.063f*glint;
  }
  if(a.tag==STEM)return leaf;
  if(a.tag==PEEL)return peel*(.671f+.125f*noise3(a.s*191))+.038f*glint;
  if(a.tag==FRUIT)return slice(a.s,glint);
  V refracted=bend(d,N,.764f);
  float z;
  V q=path(p-d*.098f,refracted,z);
  if(q.x<0)q=field(refracted);
  if(a.tag==LIP){
   return mix(q*V(.84f,.899f,.833f),glint,.33f+fresnel(.031f,-dot(d,N))*.52f);
  }
  float k=sat(-dot(N,d));
  float f=fresnel(.071f,k);
  float shadow=.16f+.692f*ss(.461f,.813f,k);
  return q*shadow+V(.568f,.331f,.117f)*ss(-.17f,-.72f,N.y)+glint*(.228f+.748f*f);
 }
 void shoot(){
  SurfaceDetail detail{S,t};detail.garnish();detail.dew();
  for(int j=0;j<S.h;j++)for(int i=0;i<S.w;i++){
   int k=i+j*S.w;
   V ray=S.eye.ray(i+.5f,j+.5f),d=unit(ray);
   float z;
   V c=path(S.eye.p,d,z);
   float depth=z*dot(S.eye.n,d);
   Film a=S.hit[k];
   if(a.tag&&S.z[k]<=depth+.019f){
    V p=S.eye.p+ray*S.z[k],N=unit(a.n);
    if(dot(N,d)>0)N=-N;
    c=shade(p,N,d,a);
   }else if(c.x<0){
    c=field(d);
    if(d.y<-.01f){
     V p=S.eye.p-d*(S.eye.p.y/d.y);
     if(p.z>-2.62f){
      c=mix(c,stone(p),ss(-2.62f,-2.38f,p.z));
      S.z[k]=dot(p-S.eye.p,S.eye.n);
     }
    }
   }else S.z[k]=depth;
   S.image.px[k]=c;
  }
  S.print(5.11f,22.f,9,.078f,.009f,1.141f,.886f).write();
 }
};
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i){Stage S(w,h,2);Terrace drink(S,(f+i)/24.f);drink.shoot();}
}
