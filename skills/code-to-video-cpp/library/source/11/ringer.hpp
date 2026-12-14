// A saddle facings workshop. An oxblood leather horseshoe with chamfered
// edges and a recessed running stitch turns over a tooled saddle skirt.
// The contact, scatter and projected shadow use the earlier casting path.
#pragma once
#include "lens.hpp"
#include "aperture.hpp"
namespace ringer{
enum Mat {Iron=1,Post,Land,Timber,Cloth,Steel,Rock,Grain,Brass,Stitch,Tack,Border,Burnished};
const V wine=col(0x9a2517), cherry=col(0xd64224), clay=col(0xd28444), dark=col(0x401c17), cream=col(0xffdd99), turquoise=col(0x198781);
const V key=unit(V(-.48f,.62f,.74f));
constexpr float STRIKE=89.f,SKIP=64.f,R=.073f;
struct Footprint {V p,n;float w;};
inline Footprint rim(float u){
 float a=pi*sat((u-.236f)/.528f);
 V n=V(-sinf(a),0,-cosf(a));
 float s=1-sat(min(u,1.f-u)/.236f);
 V p=V(-.014f,0,0)+R*n+.111f*s*X;
 p-=n*(.004f*s*s);
 return {p,n,.0178f+.004f*sq(s)+.003f*ease(.42,.493,min(u,1-u))};
}
struct Shoe{
 float f,angle,height;
 Axis Q;
 V o;
 V touched;
 Shoe(float f):f(f){
  float a=f-SKIP,b=f-STRIKE;
  float x,z,tilt,roll,y;
  if(a<0){
   x=-.431f+.0236f*a;
   y=-.0103f*a-.000071f*sq(a);
   angle=-.292f+.105f*a;
   tilt=-.352f+.85f*sinf(-.0741f*a);
   roll=.055f+.68f*sinf(.0741f*a+.33f);
   z=-.014f-.0014f*a;
  }else{
   float u=sat(a/25);
   x=-.431f+.4825f*(1.19f*u-.19f*u*u);
   y= max(0.f,.00045f*a*(17-a))+max(0.f,.00028f*(a-17)*(25-a));
   angle=mix(-.292f,.035f,u)+.096f*sinf(pi*u);
   tilt=-.352f*expf(-a*.085f)*cosf(.20f*a);
   roll=.275f*expf(-a*.093f)*cosf(.244f*a);
   z=-.014f+.016f*u;
  }
  if(b>=0){
   x=.0515f-.0225f*ease(0,7,b)+.002f*ease(7,10,b);
   z=.002f+.023f*ease(0,11,b);
   y=.00054f*b*max(0.f,5-b);
   tilt=(-.011f*expf(-.21f*b)-.066f*sinf(.7f*b)*expf(-.22f*b))*ease(7,4,b);
   roll=(.026f*expf(-.17f*b)+.11f*sinf(.66f*b)*expf(-.18f*b))*ease(8,4,b);
   angle=.035f+.691f*ease(0,11,b)-.053f*ease(11,15,b);
  }
  V A(cosf(angle),0,sinf(angle)),B=Y,C=cross(A,B);
  V r=rotate(A,C,tilt),d=rotate(B,C,tilt);
  Q={r,rotate(d,r,roll),rotate(C,r,roll)};
  float lo=99;
  for(int i=0;i<=96;i++){
   float u=i/96.f;
   Footprint p=rim(u);
   for(float w:{p.w,-p.w}){
    V a=Q(p.p+p.n*w-Y*.0108f);
    if(a.y<lo){lo=a.y;touched=a;}
   }
  }
  float altitude=y-lo+.00015f;
  if(a<0)altitude=.066495f+y;
  else if(a<=17)altitude=mix(.066495f,.019896f,a/17)+.00029f*a*(17-a);
  else if(a<=25)altitude=mix(.019896f,.01437f,(a-17)/8)+.00028f*(a-17)*(25-a);
  else if(b<=5)altitude=mix(.01437f,.011f,b/5)+.00154f*b*(5-b);
  o=V(x,max(altitude,.00015f-lo)-.00167f*ease(94,97,f),z);
  if(b>=0&&b<4){
   float gap=1;
   float w=.071f*expf(-b*.128f)*sinf(b*1.43f);
   for(int i=0;i<=140;++i){
    auto a=rim(.27f+i*.46f/140);
    for(float side:{-.006f,.007f}){
     V p=at(a.p-a.n*a.w+side*Y);
     gap=min(gap,hypotf(p.x-(w-.041f)*p.y,p.z-.26f*w*p.y)-.014f);
    }
   }
   if(b==0||gap<.00006f)o.x+=gap-.00006f;
  }
  touched+=o;height=y;
 }
 V at(V q)const{return o+Q(q);}
};
struct Shot{
 Lens& l;
 float f,t;
 Shoe shoe;
 float focus;
 Shot(Lens& l,float frame):l(l),f(frame),t(frame/143),shoe(f){
  float a=ease(3,82,f),b=ease(66,126,f),c=ease(88,131,f);
  float kick=max(f-STRIKE,0.f);
  float jolt=.017f*expf(-kick*.22f)*sinf(kick*1.74f);
  float look=mix(shoe.o.x+.026f,-.016f,ease(59,87,f));
  V aim(look,shoe.o.y*(.996f-.25f*a)+.016f*a+.014f*b,0);
  aim.x+=.061f*c;
  aim.y+=.023f*rise(f,29,39,48,58);
  V view=unit(V(-.069f-.25f*cosf(f*.021f)+.49f*c,-.162f+.411f*a+.76f*b,-1));
  float range=.613f+.134f*a-.21f*b+.024f*cosf(.071f*f);
  V eye=aim+view*range;
  l.cam=Camera(l.w,l.h,eye,aim,40.f+9.f*a-7.f*b,.04f*sinf(5.7f*t)+jolt);
  focus=len(eye-shoe.o);
 }
 V shade(V n,V p,float level,float gloss=.0f)const{
  V eye=unit(l.cam.eye-p);
  float lambert=sat(dot(key,n));
  V ray=bounce(-eye,n);
  float glint=powf(sat(dot(ray,key)),17)+.44f*ease(-.09f,.16f,ray.y)+.29f*rise(ray.y,.08,.13,.22,.33);
  float v=level*(.38f+.7f*lambert+.11f*n.y)+gloss*glint;
  return V(v,.87f*v+.03f,.78f*v+.04f);
 }
 void bar(V a,V b,float radius,float top,float tone,int mat=Steel,int n=9){
  l.tag=mat;
  l.tube(a,b,radius,top,[&](V p,V n,float,float){return shade(n,p,tone,.12f);},n,1,true);
 }
 void plank(V o,V dx,V dy,V dz,float tone,int mat=Timber){
  l.tag=mat;
  for(float sign:{-1.f,1.f}){
   for(int i=0;i<3;i++){
    V a=i==0?dx:i==1?dy:dz,b=i==0?dy:i==1?dz:dx,c=i==0?dz:i==1?dx:dy;
    V center=o+sign*a;
    l.face(center-b-c,center+b-c,center+b+c,center-b+c,shade(unit(a)*sign,center,tone));
   }
  }
 }
 V hide(V p,V n,V dye)const{
  V to=unit(l.cam.eye-p);
  V fill=unit(V(-.38f,.64f,-.8f));
  float tan=.51f+.48f*sat(dot(key,n))+.47f*sat(dot(fill,n));
  float sheen=powf(sat(dot(bounce(-to,n),fill)),16);
  float rim=powf(1.f-fabsf(dot(n,to)),3);
  return dye*tan+V(1,.52,.29)*(.11f*rim+.084f*sheen);
 }
 V gold(V p,V n)const{
  V e=unit(l.cam.eye-p),r=bounce(-e,n);
  float a=powf(sat(dot(key,r)),13.f);
  float sky=ease(.045f,.27f,r.y),glow=rise(r.y,-.58f,-.48f,-.28f,-.18f);
  float gleam=.27f+.42f*sky+.28f*sat(dot(key,n))+.67f*a+.53f*glow;
  return mix(col(0x682915),col(0xffc561),sat(gleam))+max(0.f,gleam-.79f)*V(1.4f,1.27f,.86f);
 }
 void thread(V a,V b,float width,V color,int mat=Stitch){
  l.tag=mat;
  l.tube(a,b,width,width,[&](V p,V n,float,float){return mat==Brass?gold(p,n):hide(p,n,color);},7);
 }
 void iron(const Shoe& s){
  l.tag=Iron;
  // Narrow double bevels surround a deep channel cut through red leather.
  float profile[][2]={{-1,-.007f},{-.86f,-.0107f},{.84f,-.0107f},{1,-.006f},{1,.008f},{.87f,.012f},{.55f,.012f},{.49f,.008f},{.13f,.008f},{.08f,.012f},{-.82f,.012f},{-1,.007f},{-1,-.007f}};
  auto point=[&](float u,int j){
   auto f=rim(u);
   return s.at(f.p+f.n*(f.w*profile[j][0])+Y*profile[j][1]);
  };
  auto material=[&](float u,int j,float k){
   float dx=(profile[j+1][0]-profile[j][0])*.018f;
   float dy=profile[j+1][1]-profile[j][1];
   Footprint spot=rim(u);
   V n=s.Q(unit(spot.n*dy-Y*dx));
   V p=point(u,j+int(k));
   V dye=j==9||j==1?wine:j==5?cherry:j==7?dark:j==4||j==10?clay:col(0x5b211a);
   return l.point(p,hide(p,n,dye)*(.91f+.2f*noise(u*41.f,j*.61f)));
  };
  for(int j=0;j<12;j++)for(int i=0;i<120;i++){
   float a=i/120.f,b=(i+1)/120.f;
   l.quad(material(a,j,0),material(b,j,0),material(b,j,1),material(a,j,1));
  }
  for(float u:{0.f,1.f}){
   Footprint a=rim(u);
   for(int j=0;j<12;j++)l.flat(s.at(a.p),point(u,j),point(u,j+1),dark);
   // Cast heel caps have a rolled edge, recessed leather and a centre pin.
   V cap=s.at(a.p-X*.004f-a.n*.005f+Y*.002f);
   V out=s.Q(a.n);
   auto square=[](float x){return copysignf(powf(fabsf(x),.236f),x);};
   l.tag=Brass;
   l.patch(36,9,[&](float u,float v){
    float h=v*1.18f-.09f;
    V side=out*square(cosf(tau*u)),up=s.Q.y*square(sinf(tau*u));
    V n=unit(out*powf(cosf(tau*u),3.f)+s.Q.y*powf(sinf(tau*u),3.f));
    float bevel=ease(0,.14f,h)*ease(1,.86f,h);
    V p=cap+(side*.024f+up*.0128f)*(.88f+.12f*bevel)+(2*h-1)*.011f*s.Q.x;
    n=unit(n+(1-bevel)*(h<.5f?-1.f:1.f)*s.Q.x);
    return l.point(p,gold(p,n));
   });
   for(float dir:{-1.f,1.f}){
    V center=cap+dir*.0129f*s.Q.x;
    for(int i=0;i<36;i++){
     auto corner=[&](float u){return center+.0212f*square(cosf(tau*u))*out+.01129f*square(sinf(tau*u))*s.Q.y;};
     l.flat(center,corner(i/36.f),corner((i+1)/36.f),gold(center,dir*s.Q.x));
    }
    for(float k:{-1.f,1.f}){
     V pin=center+k*.011f*out;
     l.oval(pin,V(.00182f,.00364f,.00364f),s.Q,[&](V p,V n,V){return gold(p,n);},12,8);
    }
   }
   for(float dir:{-1.f,1.f}){
    V stud=cap+.01289f*s.Q.y+dir*.011f*out;
    l.oval(stud,V(.0032f,.00146f,.0032f),s.Q,[&](V p,V n,V){return hide(p,n,turquoise);},12,7);
   }
  }
  if(control)return;
  // Waxed saddle stitches bend over the edge before dipping through a hole.
  auto needle=[&](float u,float edge,float y){
   auto d=rim(u);
   return s.at(d.p+d.n*(edge*d.w)+Y*y);
  };
  for(float side:{1.f,-1.f}){
   float edge=side>0?.325f:.57f;
   float base=side>0?.0112f:.01072f;
   for(int i=2;i<52;i++){
    float a=(i+.11f)/54,b=(i+.88f)/54;
    V start=needle(a,edge-.043f,side*(base-.0012f)),middle=needle((a+b)*.5f,edge,side*(base+.00016f)),end=needle(b,edge+.043f,side*(base-.0012f));
    thread(start,middle,.00134f,cream);
    thread(middle,end,.00134f,cream);
   }
   for(int i=3;i<91;i++){
    float a=i/94.f,b=(i+1)/94.f;
    float h=side>0?.01194f:.01069f;
    thread(needle(a,-.701f,side*h),needle(b,-.701f,side*h),.00073f,col(0x4e1a15));
   }
  }
  for(int i=4;i<98;i++){
   float a=i/102.f,b=(i+1)/102.f;
   for(float v:{-.0036f,.0036f})
    thread(needle(a,.99f,v),needle(b,.99f,v),.00097f,clay);
   thread(needle(a,-1,.0),needle(b,-1,0),.00131f,col(0xb55724));
  }
  // Rolled grommets. The far end of each tapered bore remains dark.
  for(float u:{.074f,.164f,.265f,.36f,.64f,.735f,.836f,.926f}){
   auto a=rim(u);
   for(float side:{-1.f,1.f}){
    V p=s.at(a.p-a.n*.0058f+Y*(side>0?.01198f:-.01068f+.0032f*ease(.034f,.004f,s.height)));
    V dir=side*s.Q.y;
    l.tag=Brass;
    l.patch(22,8,[&](float u,float v){
     V around=s.Q(V(cosf(tau*u),0,sinf(tau*u)));
     V n=around*cosf(v*tau)+dir*sinf(v*tau);
     V q=p+around*.00545f+.00167f*n;
     return l.point(q,gold(q,n));
    });
    l.tag=Tack;
    for(int i=0;i<18;i++){
     float h=tau*i/18,k=tau*(i+1)/18;
     V at=p+.00022f*dir;
     l.flat(at,at+s.Q(V(cosf(h),0,sinf(h)))*.0047f,at+s.Q(V(cosf(k),0,sinf(k)))*.0047f,col(0x261617));
    }
   }
  }
  // Stamped concho. Small separate petals, a raised brass surround and a
  // veined turquoise centre are visible against both faces as it turns.
  for(float side:{-1.f,1.f}){
   V p=needle(.5f,-.21f,side>0?.01197f:-.01065f+.0054f*ease(.045f,0,s.height)),n=s.Q.y*side;
   for(int i=0;i<12;i++){
    float angle=i*tau/12;
    V a=s.Q(V(cosf(angle),0,sinf(angle))),b=cross(n,a);
    l.tag=Brass;
    l.oval(p+a*.0102f,V(.0043f,.0016f,.00225f),{a,n,b},[&](V p,V normal,V){return gold(p,normal);},10,5);
   }
   l.tag=Brass;
   l.oval(p+n*.0007f,V(.009,.0024f,.009),s.Q,[&](V p,V n,V){return gold(p,n);},18,10);
   l.tag=Tack;
   l.oval(p+n*.0023f,V(.0068f,.0027f,.0068f),s.Q,[&](V p,V n,V m){
    return hide(p,n,col(0x24bcac))*(.78f+.47f*noise(4*m.x,5*m.z))+.35f*powf(sat(dot(n,unit(l.cam.eye-p+Y*.31f))),12);
   },30,14);
  }
 }
 V post(float y)const{
  float dt=max(f-STRIKE,0.f);
  float w=.071f*expf(-dt*.128f)*sinf(dt*1.43f);
  return V(y*(w-.041f),y,y*w*.26f);
 }
 void stake(){
  l.tag=Post;
  l.patch(42,69,[&](float u,float v){
   V n(cosf(tau*u),0,sinf(tau*u)),p=post(.343f*v-.007f)+n*.014f;
   V dye=(v>.72f||v<.24f)?dark:turquoise;
   return l.point(p,hide(p,n,dye));
  });
  if(control)return;
  for(float y:{.077f,.092f,.222f,.235f,.317f,.333f}){
   l.tag=Brass;
   l.tube(post(y),post(y+.004f),.0153f,.0153f,[&](V p,V n,float,float){return gold(p,n);},34);
  }
  for(int j=0;j<80;j++){
   float a=j*.27f,b=(j+1)*.27f;
   V start=post(.096f+j*.00153f)+V(cosf(a),0,sinf(a))*.014f;
   V end=post(.096f+(j+1)*.00153f)+V(cosf(b),0,sinf(b))*.014f;
   thread(start,end,.00091f,cream);
  }
  for(int i=0;i<7;i++){
   float a=tau*i/7;V center=post(.083f)+.0143f*V(cosf(a),0,sinf(a));
   l.tag=Brass;l.oval(center,V(.00264f),{},[&](V p,V n,V){return gold(p,n);},10,7);
  }
 }
 void wheel(){
  V middle(-.875f,1.64f,5.05f);
  float size=1.51f,phase=f*.0018f;
  auto axle=[&](float a,float r,float z){return middle+V(cosf(a),sinf(a),0)*r+Z*z;};
  for(int layer:{-1,1}){
   float z=.13f*layer;
   for(int i=0;i<32;i++){
    float a=i*tau/32+phase,b=(i+1)*tau/32+phase;
    for(float radius:{size,size*.932f,size*.53f}){
     bar(axle(a,radius,z),axle(b,radius,z),.019f,.019f,.17f,Steel,5);
    }
    bar(axle(a,.13f,z),axle(a,size,z),.008f,.008f,.26f,Steel,5);
    bar(axle(a,size*.53f,z),axle(b,size,z),.007f,.007f,.3f,Steel,4);
    if(i%2==0&&layer==-1){
     V car=axle(a,size,0);
     for(float k:{-1.f,1.f}){
      bar(car+Z*(.135f*k),car-.135f*Y+k*Z*.135f,.0085f,.0085f,.19f,Steel,4);
     }
     plank(car-.15f*Y,.121f*X,.064f*Y,.151f*Z,.35f,Steel);
     plank(car-.047f*Y,.149f*X,.014f*Y,.148f*Z,.91f,Brass);
    }
   }
   for(float sign:{-1.f,1.f}){
    bar(middle+V(.74f*sign,-1.7f,.161f*layer),middle+Z*.17f*layer,.063f,.038f,.18f,Steel);
   }
  }
  bar(middle-Z*.22f,middle+Z*.22f,.142f,.142f,.48f,Steel);
 }
 void fair(){
  wheel();
  Rng rng{522};
  for(int tent=0;tent<6;tent++){
   float x=-6.5f+tent*2.43f,z=4.8f+rng(0,1.3f);
   V peak(x,rng(1.27,2.21),z);
   int count=18;
   for(int i=0;i<count;i++){
    float a=i*tau/count,b=(i+1)*tau/count;
    V p=V(x,.93f,z)+V(cosf(a),0,sinf(a))*1.27f;
    V q=V(x,.93f,z)+V(cosf(b),0,sinf(b))*1.27f;
    V n=unit(cross(peak-p,q-p));
    V c=hide(p,n,i%2?cream:cherry);
    l.tag=Cloth;
    l.flat(p,q,peak,c);
    l.face(p,q,q-.87f*Y,p-.87f*Y,c*.61f);
    l.flat(p,q,(p+q)*.5f-Y*.124f,c*.88f);
   }
  }
  for(int i=-9;i<7;i++){
   V p(.73f*i,0,2.34f);
   plank(p+.37f*Y,.035f*X,.49f*Y,.041f*Z,.52f);
   for(int k=0;k<3;k++)plank(p+.365f*X+Y*(.16f+.24f*k)-Z*.027f,X*.365f,Y*.049f,Z*.022f,.58f);
  }
  for(int k=0;k<2;k++){
   auto pos=[&](float x){return V(x,1.67f+.24f*k-.42f*cosf(1.05f*x-.54f*k),2.83f+.57f*k);};
   for(int i=-28;i<25;i++){
    V p=pos(i*.23f),q=pos((i+1)*.23f);
    bar(p,q,.004f,.004f,.12f,Steel,4);
    l.tag=Cloth;
    V c=(p+q)*.5f+V(.032f*sinf(6*t+i),-.227f,.1f*sinf(8*t+i));
    V mid=mix((p+q)*.5f,c,.57f)+Z*.049f;
    l.flat(p,q,mid,i%3?turquoise:cream);
    l.flat(p,c,mid,(i%3?turquoise:cream)*.87f);l.flat(q,c,mid,(i%3?turquoise:cream)*.7f);
   }
  }
 }
 void debris(V p,float r,float a,float tone,int mat){
  l.tag=mat;
  V up=Y*(.74f*r),side=V(cosf(a),0,sinf(a))*r,toe=cross(side,Y)*.67f;
  V ring[5]={p-side,p+toe,p+side,p-toe,p-side};
  for(int j=0;j<4;j++){
   l.flat(ring[j],ring[j+1],p+up,V(tone*(.63f+.14f*j)));
   l.flat(ring[j],ring[j+1],p-up,V(tone*.32f));
  }
 }
 void embroidery(){
  if(control)return;
  // Raised leather whipstitch. Below it, the debossed filigree is a
  // displacement field sampled in the tangent frame of the saddle skirt.
  for(float radius:{.146f,.22f}){
   int n=radius<.2f?84:121;
   for(int i=0;i<n;i++){
    auto stitch=[&](float u,float y){
     float a=tau*u/n;return V(radius*cosf(a),y,radius*sinf(a));
    };
    V a=stitch(i+.12f,0),b=stitch(i+.5f,.0013f),c=stitch(i+.91f,0);
    thread(a,b,.00087f,cream,Border);thread(b,c,.00087f,cream,Border);
   }
  }
  for(int i=0;i<32;i++){
   float a=i*tau/32;V n(cosf(a),0,sinf(a));
   V p=n*.196f+Y*.0006f;
   l.tag=Border;l.oval(p,V(.0028f,.00177f,.0028f),{},[&](V p,V n,V){return gold(p,n);},10,6);
  }
  for(int i=-152;i<38;i++){
   float x=i*.017f;
   for(float z:{-.293f,.293f}){
    V p(x,.0007f,z);
    if(l.visible(p,.023f))thread(p,p+V(.013f,0,.0021f),.00147f,cream,Border);
   }
  }
 }
 void ground(){
  l.tag=Land;
  for(int j=-3;j<16;j++)for(int i=-12;i<=9;i++){
   V p(i*.5f,-.0003f,j*.5f);
   if(l.visible(p+V(.25f,0,.25f),.41f))l.face(p,p+.5f*X,p+.5f*X+.5f*Z,p+.5f*Z,V(.55f));
  }
  for(int k=-4;k<4;k++)plank(V(.88f*k,.029f,.503f),X*.438f,Y*.034f,Z*.047f,.49f);
  plank(V(.621f,.026f,0),X*.047f,Y*.037f,Z*.542f,.48f);
  embroidery();
  Rng r{1891};
  // The same minimum of the casting starts each local fan of thrown grit.
  for(int impact=0;impact<3;impact++){
   float time=impact==0?SKIP:impact==1?81:STRIKE;
   Shoe source(time);
   V root=source.touched;
   if(impact==2)root=V(0,.01f,0);
   int n=impact==0?171:81;
   for(int i=0;i<n;i++){
    float dt=f-time-r(0,4);
    V offset=r.srandom()*V(.045f,0,.026f);
    V velocity=V(r(-.006f,.021f),r(.002f,.016f),r(-.009f,.009f));
    if(impact==2)velocity.x-=.009f;
    float s=r(.0006f,.0039f),a=r(0,tau),tone=r(.28f,.93f);
    if(dt<=0)continue;
    float dur=velocity.y/.00032f;
    dt=min(dt,dur);
    V p=root+offset+velocity*dt-Y*(dt*dt*.00032f);
    if(dt==dur)p.y=.0001f;
    debris(p,s,a+.17f*dt,tone,Grain);
   }
  }
 }
 // Project the moving leather edges and the stake onto the saddle skirt.
 static constexpr int res=344;
 vector<V> contact;
 V center;
 void contactMap(){
  Lens m(res,res);m.tag=1;
  center=shoe.o-key*(shoe.o.y/key.y);
  m.cam=Camera(res,res,center+Y,center,2*atanf(.245f)*180/pi,0,Z);
  auto projected=[&](V local){
   V p=shoe.at(local);
   return p-key*(p.y/key.y);
  };
  for(int i=0;i<124;++i){
   auto a=rim(i/124.f),b=rim((i+1)/124.f);
   V corners[2][4];
   for(int j=0;j<2;++j){
    auto v=j?b:a;
    for(int k=0;k<4;k++){
     V p=v.p+v.n*((k==0||k==3)?v.w:-v.w);
     V q=p+Y*(k<2?.012f:-.0107f);
     corners[j][k]=projected(q);
    }
   }
   for(int k=0;k<4;k++){
    int n=(k+1)%4;
    m.face(corners[0][k],corners[1][k],corners[1][n],corners[0][n],W);
   }
   for(auto& q:corners)m.face(q[0],q[1],q[2],q[3],W);
  }
  contact.resize(res*res);
  for(int k=0;k<res*res;++k)contact[k]=m.P[k].c;
  blur(contact,res,res,1+int(16*shoe.o.y),2);
 }
 float shadow(V p)const{
  V d=(p-center)*(res/.49f);
  int x=int(d.x+.5f*res),y=int(.5f*res-d.z);
  float dS=x<0||x>=res||y<0||y>=res?0:contact[y*res+x].x;
  float dP=ease(.021f,.009f,fabsf(p.x+.61f*p.z))*rise(p.z,-.423f,-.376f,-.003f,.014f);
  float occlusion=ease(.062f,.011f,sqrtf(p.x*p.x+p.z*p.z));
  float settle=ease(.043f,.012f,shoe.o.y);
  float cast=1-.69f*max({dS*(.96f-.39f*shoe.o.y-.73f*settle),dP*(1-.32f*settle),occlusion});
  V q=shoe.Q.local(p-shoe.o);
  float r=q.x<-.014f?hypotf(q.x+.014f,q.z):fabsf(q.z);
  float distance=sqrtf(sq(r-.073f)+sq(max(0.f,q.x-.098f)));
  float ao=ease(.031f,.015f,distance)*ease(.031f,.010f,fabsf(q.y));
  // The heel is wider than the U. Darken the shallow wedge under its
  // brass cap even while the projected shadow is offset in the second hop.
  float foot=ease(.013f,.096f,q.x);
  float edge=.018f+.0039f*foot*foot;
  float seal=ease(edge+.005f,edge-.002f,distance)*ease(.028f+.012f*foot,.011f,fabsf(q.y));
  return cast*(1-.62f*ao)*(1-.62f*seal);
 }
 void dust(){
  Rng r{41723};
  for(int hit:{64,81,89,94}){
   V source=Shoe(hit).touched;
   if(hit==89)source=0;
   for(int i=0;i<(hit==64?118:46);i++){
    float age=f-hit-r(0,7);
    V scatter=r.srandom(),velocity=V(r(-.004,.016),r(.00027,.005),r(-.007,.007));
    float radius=r(.009,.033);
    if(age<0||age>57)continue;
    float dt=age/(1+.026f*age);
    V p=source+scatter*V(.041f,0,.028f)+dt*velocity-Y*.001f;
    float size=radius*(.45f+.043f*age);
    V uv=l.cam.toscreen(p);
    if(uv.z<0)continue;
    float extent=size*uv.z*l.cam.f;
    float strength=.19f*ease(0,4,age)*ease(33,9,age);
    for(int y=max(0,int(uv.y-extent));y<=min(l.h-1,int(uv.y+extent));y++)
     for(int x=max(0,int(uv.x-extent));x<=min(l.w-1,int(uv.x+extent));x++){
      float dx=(x-uv.x)/extent,dy=(y-uv.y)/extent;
      float q=1-dx*dx-dy*dy;
      if(q<=0||l(x,y).z<1/uv.z)continue;
      auto& a=l(x,y);
      float density=strength*sq(q)*(.48f+.83f*noise(dx*3+i,dy*3));
      a.c=mix(a.c,col(0xf9c987),density*.73f);
     }
   }
  }
 }
 // Negative height is compressed hide. The chisel leaves a narrow,
 // glossy shoulder beside the cut. Arc-length along the stem controls the
 // closely spaced basket stamp around the outer band.
 static float tooling(float x,float z){
  float r=hypotf(x,z),a=atan2f(x,z);
  auto line=[](float d,float w){return ease(w,0,fabsf(d));};
  float val=-.82f*max({line(r-.032f,.002f),line(r-.044f,.0016f),line(r-.116f,.0022f),line(r-.139f,.0017f),line(r-.152f,.0021f),line(r-.21f,.0023f),line(r-.225f,.0022f)});
  if(r<.112f&&r>.044f){
   float u=frac(a/tau*14+.5f)-.5f;
   float petal=sq(u/.412f)+sq((r-.077f)/.029f);
   val-=.87f*line(petal-1,.21f)+.56f*line(u,.072f)*ease(.099f,.083f,r);
   val+=.33f*ease(1,.1f,petal);
  }
  if(r>.118f&&r<.139f){
   float stamp=fabsf(frac(58.f*a/tau)-.5f);
   val-=.82f*line(r-.124f-.021f*stamp,.002f);
  }
  if(r>.152f&&r<.21f){
   float u=frac(a/tau*16+.5f)-.5f,v=(r-.18f)/.026f;
   float scroll=sq(u/.47f)+sq(v*.98f);
   val-=line(scroll-.88f,.17f);
   float stem=fabsf(u)-.184f-.089f*sinf(v*3.8f);
   val-=.69f*line(stem,.055f)*ease(.96f,.55f,fabsf(v));
   val-=.79f*line(sq(u/.153f)+sq((v+.32f)/.4f)-1,.36f);
   val+=.36f*ease(.8f,0.f,scroll);
  }
  return val;
 }
 static V stamped(V p){
  constexpr int n=740;
  static const vector<V> table=[](){
   vector<V> a(n*n);
   float step=.46f/n;
   for(int y=0;y<n;y++)for(int x=0;x<n;x++){
    float u=(x-.5f*n)*step,v=(y-.5f*n)*step;
    float h=tooling(u,v),dx=tooling(u+step,v)-h,dy=tooling(u,v+step)-h;
    float lum=sat(.56f+.48f*h+.74f*dx-.61f*dy);
    float r=hypotf(u,v);
    V tan=mix(col(0x6a2816),col(0xffc285),lum);
    if((r>.115f&&r<.14f)||(r>.152f&&r<.21f))tan=tan*V(.82f,.74f,.69f);
    if(r>.143f&&r<.149f)tan=dark;
    if(r>.216f&&r<.223f)tan=wine*.54f;
    a[y*n+x]=mix(tan,col(0xbd7e54),ease(.226f,.23f,r));
   }
   return a;
  }();
  if(control)return clay;
  float x=p.x*n/.46f+n*.5f,y=p.z*n/.46f+n*.5f;
  if(x<0||y<0||x>=n-1||y>=n-1){
   float bands=ring((p.x+p.z)*18)+ring((p.x-p.z)*18);
   return mix(col(0xb06331),col(0xbd7e54),ease(.05,.18,bands));
  }
  int i=int(y)*n+int(x);
  return mix(mix(table[i],table[i+1],frac(x)),mix(table[i+n],table[i+n+1],frac(x)),frac(y));
 }
 static float pebble(float u,float v){
  float m=noise(103*u,113*v);
  float n=noise(u*476+1.23f*m,v*499-m);
  float cut=ease(.096f,.021f,fabsf(n-.48f));
  return .849f+.125f*m+.176f*n-.109f*cut;
 }
 void process(){
  for(int y=0,k=0;y<l.h;++y)for(int x=0;x<l.w;++x,++k){
   Pixel& a=l.P[k];
   V d=l.cam.ray(x+.5f,y+.5f),p=l.cam.eye+d*a.z;
   if(a.mat==-1){
    float sky=fbm(d.x*4.3f,d.y*11);
    a.c=mix(col(0xffdfb3),col(0x469492),ease(.04f,.37f,d.y+.11f*sky));
   }else if(a.mat==Iron){
    V q=shoe.Q.local(p-shoe.o);
    a.c*=pebble(q.x+q.y,q.z+.3f*q.y);
    a.c*=.38f+.62f*ease(-.0005f,.006f,p.y);
    if((q.y>.0105f||q.y<-.01f)&&!control){
     float along=q.x>-.014f?q.x+.014f:-.073f*atan2f(-q.x-.014f,fabsf(q.z));
     float edge=q.x>-.014f?fabsf(q.z):hypotf(q.x+.014f,q.z);
     float start=ring(68*along+.21f);
     float r=fabsf(edge-.069f);
     float shoulder=fabsf(r+.014f*start-.0059f);
     a.c*=1-.32f*ease(.0011f,.0002f,shoulder)+.13f*ease(.0014f,.0002f,fabsf(shoulder-.00112f));
    }
   }else if(a.mat==Post){
    float az=atan2f(p.z,p.x+.041f*p.y);
    a.c*=pebble(.014f*az,p.y);
    a.c*=.54f+.46f*ease(-.012f,.047f,p.y);
   }else if(a.mat==Land){
    a.c=stamped(p)*pebble(p.x,p.z)*(.87f+.23f*fbm(12*p.x,11*p.z));
    if(fabsf(p.z)>.27f)a.c=a.c*V(.65f,.48f,.45f);
    if(fabsf(p.z)>.31f)a.c*=.78f+.24f*noise(8*p.x,27*p.z);
    a.c*=shadow(p);
   }else if(a.mat==Border)a.c*=shadow(p);
   else if(a.mat==Grain)a.c=mix(col(0x612518),col(0xffc076),sat(a.c.x));
   else if(a.mat==Timber){
    a.c=mix(col(0x321312),clay,sat(.62f*a.c.x+.19f*noise(p.x*19,p.y*127)));
   }
   else if(a.mat==Steel)a.c=mix(col(0x142829),turquoise,sat(a.c.x*1.74f));
   
   if(a.mat!=-1){
    float fog=ease(.75f,7.7f,a.z);
    a.c=mix(a.c,col(0xffdf9e),.32f*fog);
   }
  }
 }
 void print(Film& film){
  aperture(film,l,focus,.0061f,.0102f*film.w);
  auto radiance=film.glow(.71f,.27f,int(.008f*film.w));
  film.process([&](V c,float x,float y,int k){
   float v=sq(x/film.w-.5f)+sq(y/film.h-.5f);
   return (c+.126f*radiance[k])*(1.024f-.52f*v)+(rand01(k+int(f)*80)-.5f)*.021f;
  });
 }
 void draw(Film& film){
  fair();ground();stake();iron(shoe);
  contactMap();process();dust();print(film);
 }
};
void render(Film& film,int frame){
 Lens l(film.w*film.ss,film.h*film.ss);
 Shot{l,float(frame)}.draw(film);
}
} // namespace ringer
