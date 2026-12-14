// The Notch. A falling camera chases another body through stratified basalt.
// The reach of the wings is formed from the chest panel out to the glove.
// The banks of the river and the pilot share altitude but not their profile.
#pragma once
#include "lens.hpp"
namespace notch {
const V sun=unit(V(.51f,.149f,1.f));
inline float px(float z){return 6.4f*sinf(.037f*z-.7f)+.06f*z;}
inline float py(float z){return 105-.358f*z+.325f*max(0.f,z-145)*ease(139,186,z);}
inline V course(float z){return {px(z),py(z),z};}
inline float bank(float z){return .685f*sinf(.037f*z-.28f)+.235f*sinf(.081f*z+.4f)*rise(z,20,45,122,160);}
struct Flight{
 float z,t,angle;
 V p;
 Axis body;
 Camera cam;
 Flight(float t,int w,int h):t(t){
  z=203*t;
  angle=bank(z);
  p=course(z)+Y*(.25f*sinf(z*.107f)-.04f*cosf(z*.37f));
  V dir=course(z+.5f)-course(z-.5f);
  body=Axis::look(dir+V(.02f*sinf(t*13),.047f+.035f*sinf(t*12-.85),0),angle);
  Axis rig=Axis::look(dir);
  float far=ease(.56,.87,t),left=1-ease(.02,.28,t);
  float hand=sin(6*t+1.1f);
  V eye=p+rig(V(-1.12f*left+1.16f*sinf(8.5f*t-.8f)+.41f*hand+1.39f*rise(t,.41,.62,.73,.9)-1.19f*ease(.84f,1.f,t),
      1.11f+.26f*cosf(t*9.f)+.13f*left-.89f*far-.63f*rise(t,.35,.55,.65,.76)+.54f*ease(.84f,1.f,t),
      -2.96f+.72f*left-.26f*cosf(t*11)-.66f*far+.44f*rise(t,.6,.72,.87,1.07)));
  // Briefly lean out over the lower glove. The arch still feels narrow while
  // the foreshortened hand clears the lip against the river.
  eye+=rig(V(-.249f,.181f,-.191f))*rise(t,.492f,.58f,.604f,.671f);
  V target=p+rig(V(.1f*hand,-.096f-.104f*rise(t,.0,.061,.137,.21)+.243f*far+.131f*rise(t,.37,.56,.68,.8)-.133f*rise(t,.567,.677,.77,.86),-.39f+.31f*far));
  cam=Camera(w,h,eye,target,65.f+8.f*sinf(t*2.7f),.39f*bank(z-11)+.02f*cosf(37*t));
 }
};
struct Pilot{
 Lens& l;
 const Flight& s;
 float key;
 V arm(float side,float u)const{
  float bend=.045f*sinf(s.t*13+side*.97f)-.045f*side*s.angle;
  return V(side*(.144f+.627f*u),.022f-.038f*u+.03f*sinf(u*pi)+bend*u*u,
    .128f-.337f*u-.084f*u*u+.018f*u*sinf(s.t*12+side));
 }
 V leg(float side,float u)const{
  return V(side*(.083f+.247f*u),-.008f-.013f*u-.032f*sinf(pi*u)+.042f*u*u*side*s.angle,-.382f-.813f*u);
 }
 V world(V q)const{return s.p+s.body(q);}
 V lit(V p,V n,V base,float silk=.16f)const{
  n=s.body(n); p=world(p);
  V d=unit(l.cam.eye-p),h=unit(d+sun);
  float light=sat(dot(n,sun)*.79f+.26f);
  float rayEdge=powf(sat(dot(sun,-d)),9)*powf(1-fabsf(dot(d,n)),2);
  float spec=silk*(.56f*powf(sat(dot(n,h)),20)+.53f*powf(1-fabsf(dot(d,n)),4));
  return V(1,.57,.2)*rayEdge*key*.65f+base*(V(.55,.50,.59)+V(.18,.12,.08)*key+V(.68,.55,.43)*(key*light)+V(.034,.16,.22)*n.y)+
   V(.61,.72,.8)*(spec*(.73f+.45f*key))+V(.96,.54,.24)*(key*sq(light)*.068f);
 }
 void stitch(V a,V b,float w,V color){
  l.cord(world(a),world(b),w,w,color,5);
 }
 void ell(V p,V scale,Axis r,V color){
  l.oval(world(p),scale,{s.body(r.x),s.body(r.y),s.body(r.z)},[&](V q,V n,V){return lit(s.body.local(q-s.p),s.body.local(n),color);},18,12);
 }
 void draw(){
  l.tag=2;
  const V coal=col(0x1c2332),ebony=col(0x101724),ochre=col(0xff9408),ember=col(0xf6440e),white=col(0xfff4d6);
  float tm=s.t;
  for(float side:{-1.f,1.f}){
   // The cells change camber towards the wing's unsupported trailing edge.
   auto sheet=[&](float u,float v,float face){
    V a=arm(side,u), b=leg(side,1)+V(side*(.078f*u-.028f),.009f,-.006f);
    V q=mix(a,b,v);
    q.x+=side*(.071f*u-.008f)*sinf(pi*v);
    float rib=.5f-.5f*cosf(tau*(u*9));
    q.y+=face*((.036f-.025f*v)+.048f*sinf(pi*v)+.013f*rib);
    q.y+=.009f*u*v*sinf(u*8+v*26-tm*73+side)+.018f*v*side*s.angle;
    return q;
   };
   for(float top:{1.f,-1.f}){
    l.patch(162,95,[&](float u,float v){
     V q=sheet(u,v,top),n=unit(cross(sheet(u+.001f,v,top)-q,sheet(u,v+.001f,top)-q))*side*top;
     float flame=u+v*.47f-.074f*sinf(pi*v);
     V c=mix(ochre,ember,ease(.01,.99,flame));
     c=mix(c,coal,ease(.971f,.984f,flame));
     c=mix(c,white,rise(flame,.886,.897,.929,.94));
     if(v>.875f)c=coal;
     float seam=ring(9*u);
     if(seam<.036f)c*=.75f;
     if(u>.989f)c=ebony;
     return l.point(world(q),lit(q,n,c*(.7f+.31f*ease(0,.34,u)),.17f));
    });
   }
   l.patch(48,3,[&](float u,float v){
    V q=mix(sheet(1,u,-1),sheet(1,u,1),v);
    return l.point(world(q),lit(q,V(side*.89f,v-.5f,-.12f),coal));
   });
   for(int j=0;j<30;++j){
    float v=j/30.f;
    stitch(sheet(1,v,1),sheet(1,v+1/30.f,1),.004f,col(0x414052));
   }
   // Rounded air inlets wrap the leading edges of the arm and leg wings.
   auto limb=[&](bool upper){
    auto strip=[&](float u,float v){
     V a=upper?arm(side,v):leg(side,v);
     V w=upper?unit(arm(side,v+.001f)-a):unit(leg(side,v+.001f)-a),b=unit(cross(w,Y)),d=cross(b,w);
     float r=upper?.098f-.054f*v+.009f*sinf(pi*v):.102f-.051f*v-.016f*ease(.54f,.67f,v)+.005f*cosf(8*v);
     r*=1+.031f*sinf(v*63+u*7+tm*9);
     V n=unit(b*cosf(tau*u)+d*sinf(tau*u));
     V q=a+n*r;
     V c=upper?mix(ochre,ember,v):coal;
     if(upper && v>.76f)c=coal;
     if(upper && v>.637f&&v<.715f)c=white;
     if(!upper && v<.48f&&n.y>.32f)c=ebony;
     if(!upper && v>.71f&&v<.838f&&side*n.x>.25f)c=coal;
     if(v>.93f)c=ebony;
     if(upper&&v<.22f)c=col(0xeb5512);
     return l.point(world(q),lit(q,n,c,.19f));
    };
    l.patch(24,44,strip);
   };
   limb(true);limb(false);
   V glove=arm(side,1);
   Axis palm=Axis::look(unit(V(side*.73f,-.26f,-.59f)));
   ell(glove+palm.z*.05f,{.051f,.039f,.091f},palm,ebony);
   ell(glove+palm.z*.038f+palm.y*.022f,{.041f,.023f,.054f},palm,col(0x464858));
   for(int i=0;i<4;++i){
    V a=glove+palm(V((i-1.5f)*.021f,-.014f,.096f)),b=a+palm(V(0,-.032f,.041f-.004f*sq(i-1.3f)));
    stitch(a,b,.012f,ebony);
   }
   ell(glove+palm(V(.044f*side,-.012f,.052f)),V(.022,.031,.04),palm,coal);
   V foot=leg(side,1);
   Axis shoe=Axis::look(unit(V(.147f*side,-.653f,-.87f)));
   ell(foot+shoe.z*.038f,V(.057,.075,.14),shoe,ebony);
   ell(foot+shoe.z*.038f-shoe.y*.038f,V(.06,.04,.139),shoe,col(0x424246));
   for(int i=0;i<7;++i){
    V q=foot+shoe(V(0,-.073f,-.026f+i*.023f));
    stitch(q-shoe.x*.023f,q+shoe.x*.023f,.006f,ebony);
   }
   ell(foot+.103f*shoe.z+.061f*shoe.y,V(.032,.008,.028),shoe,col(0x625548));
  }
  for(float top:{-1.f,1.f}){
   auto tail=[&](float u,float v){
    V a=mix(leg(-1,v),leg(1,v),u);
    a.y+=top*(.038f+.04f*sinf(v*pi)+.01f*sinf(16*pi*u))+.007f*sinf(39*v+u*12-tm*77)*v;
    a.z+=.057f*4*u*(1-u)*v*v;
    return a;
   };
   l.patch(88,64,[&](float u,float v){
    V q=tail(u,v),n=unit(cross(tail(u+.001f,v)-q,tail(u,v+.001f)-q))*top;
    V c=ember;
    float chevron=v+fabsf(u-.5f)*.45f;
    c=mix(coal,c,ease(.764f,.795f,chevron));
    c=mix(c,ochre,rise(chevron,.822,.848,.914,.937));
    if(v>.961f)c=ebony;
    return l.point(world(q),lit(q,n,c));
   });
  }
  l.patch(96,6,[&](float u,float v){
   V q=mix(leg(-1,1),leg(1,1),u);
   q.y+=(v*2-1)*(.038f+.01f*sinf(16*pi*u))+.007f*sinf(39+u*12-tm*77);
   q.z+=.057f*4*u*(1-u);
   return l.point(world(q),lit(q,unit(V(.15f*sinf(24*u),v-.5f,-.88f)),col(0x262939)));
  });
  // Fitted chest and hips, then a separate packed parachute over the spine.
  l.patch(44,32,[&](float u,float v){
   float a=u*tau,w=.14f+.064f*rise(v,.35f,.8f,.94f,1.08f)+.036f*rise(v,-.1f,.06f,.18f,.4f);
   V n=unit(V(cosf(a),sinf(a),.18f*v)),q(w*cosf(a),.126f*sinf(a)-.004f,-.519f+.773f*v);
   return l.point(world(q),lit(q,n,coal));
  });
  ell(V(0,.004f,.2f),V(.143,.11,.106),{},coal);
  ell(V(0,0,-.475f),V(.155,.11,.094),{},ebony);
  for(float side:{-1.f,1.f}){
   V a(side*.102f,.12f,-.12f),b(side*.181f,.066f,.148f);
   stitch(a,b,.035f,col(0x29242a));
   stitch(a+Y*.018f,b+Y*.018f,.017f,col(0x5f5050));
  }
  auto bag=[&](float u,float v){
   float a=tau*u;
   auto square=[](float r){return copysignf(powf(fabsf(r),.45f),r);};
   float k=.89f+.11f*rise(v,0,.23f,.84f,1);
   return V(square(cosf(a))*(.126f+.013f*v)*k,.122f+.073f*k*square(sinf(a))+.016f*sinf(v*pi),-.422f+.566f*v);
  };
  l.patch(40,44,[&](float u,float v){
   V q=bag(u,v),n=unit(cross(bag(u+.001f,v)-q,bag(u,v+.001f)-q));
   V c=mix(coal,col(0x393643),ease(.109f,.02f,fabsf(q.x)));
   if(v<.069f||v>.941f)c=ebony;
   if(fabsf(q.x)>.106f&&v>.27f&&v<.85f)c=ember;
   return l.point(world(q),lit(q,n,c,.24f));
  });
  for(float v:{0.f,1.f})for(int i=0;i<40;i++)l.flat(world({0,.12f,-.422f+.566f*v}),world(bag(i*.025f,v)),world(bag((i+1)*.025f,v)),coal);
  for(float sgn:{-1.f,1.f}){
   for(int i=0;i<24;i++){
    float u=sgn<0?.408f:.092f;
    stitch(bag(u,i/24.f),bag(u,(i+1)/24.f),.004f,col(0x938572));
   }
   for(int j=0;j<2;j++){
    V a(.093f*sgn,.209f,.046f-j*.046f),b(0,.215f,-.01f-j*.046f);
    stitch(a,b,.01f,j==0?ochre:ember);
   }
   stitch({.09f*sgn,.207f,-.20f},{.0f,.211f,-.307f},.005f,col(0x67616b));
  }
  V neck(0,.011f,.23f);ell(neck,V(.083,.087,.12),{},coal);
  V head(0,.05f,.348f);
  Axis dome=Axis::look({-.18f*sinf(s.t*6.3f),.19f+.08f*sinf(9*tm),1},s.angle*-.33f);
  l.oval(world(head),V(.126f,.139f,.158f),{s.body(dome.x),s.body(dome.y),s.body(dome.z)},[&](V p,V normal,V m){
   V n=s.body.local(normal),q=s.body.local(p-s.p);
   V c=white;
   if(fabsf(m.x)<.23f||m.z<-.937f)c=ember;
   if(m.y<-.48f)c=coal;
   if(m.z>.36f&&m.y<.45f&&m.y>-.63f)c=col(0x24445a);
   return lit(q,n,c,.41f);
  },52,30);
  for(float side:{-1.f,1.f}){
   ell(head+dome.x*(side*.119f),V(.014,.048,.044),dome,coal);
   ell(head+dome.x*(side*.13f),V(.008,.024,.024),dome,col(0xd77a29));
  }
 }
};
struct Canyon{
 Lens& l;
 const Flight& f;
 V dark=col(0x102034), cliff=col(0x294557), blue=col(0x486479);
 float width(float z,float side)const{
  float shift=z+(side<0?17:0);
  float shell=12+4*sinf(.105f*shift)+2.1f*sinf(.278f*shift);
  shell-=rise(z,18,30,36,61)*(side>0?7:3);
  shell-=rise(z,39,62,80,113)*(side<0?5:1);
  shell=mix(max(4.65f,shell),3.65f+1.55f*sq((z-132)/8),rise(z,108,127,137,155));
  return shell+ease(139,189,z)*44+ease(145,254,z)*24;
 }
 float floor(float z)const{return mix(py(z)-19+5*rise(z,39,78,92,112),-37.f,ease(123,166,z));}
 float pathX(float z)const{return mix(px(z),px(z)*.49f-15*sinf(.013f*z),ease(144,229,z));}
 V bankPoint(float side,float z,float u)const{
  float gap=width(z,side),foot=floor(z);
  float top=py(z)+13+42*noise(z*.018f,side*23.4f)-24*ease(155,200,z);
  if(side<0)top+=18;
  float y=mix(foot,top,u);
  float fluting=fbm(z*.35f+.012f*y,y*.055f+side*5.06f)-.5f;
  float stepped=fbm(.095f*z-.007f*y,.43f*y)-.5f;
  float diagonal=fbm(z*.077f+y*.021f,side*4.313f)-.5f;
  float offset=fluting*4.2f+stepped*1.8f+diagonal*6;
  offset*=.3f+.73f*ease(4.9f,11,gap);
  float shelf=.16f*sinf(.123f*z);
  float x=max(2.8f,gap+offset+4.5f*ease(.69f,1,u)+1.4f*sinf(7*u+shelf)-min(gap*.49f,7.f)*ease(.26f,0,u));
  // The downstream face has a small recess exactly where the right glove
  // crosses it in projection. Carry that erosion through the arch springing.
  if(side>0)x+=2.04f*rise(z,118,127,138,151);
  return {pathX(z)+side*x,y,z};
 }
 V rock(V p,V n,float occ=1)const{
  float dx=p.x-pathX(p.z);
  float light=sat(dot(n,sun));
  float ridge=ease(-15,10,p.y-py(p.z)+11*sinf(.16f*p.z)-dx*.58f);
  float hue=fbm(.072f*p.z+.025f*p.x,p.y*.19f);
  V c=mix(dark,blue,hue*.7f+.3f*n.y);
  float shock=ease(.18f,.22f,light+.12f*hue);
  float key=(.16f+.84f*ridge)*(.3f*shock+.7f*light);
  c+=mix(col(0x6b4125),col(0xf3ba7b),hue)*key*.92f;
  if(n.y>.63f)c=mix(c,col(0x8a824b)*(.41f+.7f*ridge),.54f);
  return c*(occ*(.84f+.38f*ridge));
 }
 void pine(V p,float height,uint32_t seed){
  if(!l.visible(p+Y*height*.5f,height*.62f))return;
  Rng r{seed};
  float z=l.cam.R.local(p-l.cam.eye).z;
  if(z>height*72)return;
  float radius=height*r(.088f,.18f);
  V top=p+V(r(-.05,.05),1,r(-.04,.04))*height;
  V c=mix(col(0x0b2830),col(0x284b46),r());
  if(p.y>py(p.z)+.5f)c+=V(.09,.08,.01);
  V right=unit(cross(top-p,unit(l.cam.eye-p)));
  l.flat(p-right*height*.019f,p+right*height*.019f,top,col(0x192029));
  int n=z<18*height?28:12;
  for(int k=0;k<n;k++){
   float a=k*2.4f,t=r(.04f,.99f),rad=radius*powf(1-t,.76f)*r(.61f,1.4f);
   V origin=mix(p,top,t),u=V(cosf(a),0,sinf(a)),v=cross(u,Y);
   V b=origin+u*rad-Y*height*.052f;
   V tip=origin+(top-p)*min(.19f,1.f-t);
   V tone=c*(.63f+.48f*t+r(-.21f,.18f))+(col(0x91713b)*sat(dot(u,sun))*ease(2.f,17.f,p.y-py(p.z)+5)*.55f);
   l.flat(origin+v*rad*.61f,b,tip,tone);
   l.flat(origin-v*rad*.71f,b,tip,tone*.86f);
  }
 }
 void wall(float side){
  l.tag=0;
  constexpr int M=43;
  V a[M+1],b[M+1];
  for(int k=int(floorf(f.z/.84f))-22;k<317;k++){
   float z=.84f*k;
   for(int j=0;j<=M;++j) b[j]=bankPoint(side,z,j*1.f/M);
   if(k>int(floorf(f.z/.84f))-22){
    for(int j=0;j<M;++j){
     V p=a[j],q=a[j+1],r=b[j+1],s=b[j];
     if(!l.visible((p+r)*.5f,len(p-r)*.92f+1))continue;
     V n=unit(cross(q-p,s-p))*(-side),m=unit(cross(q-r,s-r))*side;
     float ao=.68f+.29f*ease(0,8,j);
     V g=rock(p,n,ao),h=rock(r,m,ao);
     l.flat(p,q,s,g);l.flat(s,q,r,h);
    }
   }
   Rng rng{hash32(40000+k+(side>0?88000:0))};
   l.tag=1;
   for(int j=0;j<4;j++){
    int i=rng()<.57f?int(rng(0,7)):int(rng(31,43));
    V p=b[i];p.y-=.43f;
    pine(p,rng(1.4f,8.f),rng.j);
   }
   if(rng()<.25f){
    int i=int(rng(11,32));
    V p=b[i];p.y-=.39f;
    pine(p,rng(1.2f,3.8f),rng.j);
   }
   l.tag=0;
   std::copy(b,b+M+1,a);
  }
 }
 void arch(){
  l.tag=0;
  auto sample=[&](float u,float v,float high){
   float z=126+12*v+1.8f*rough(4*u+6*v);
   float x=9.5f*(u-.5f);
   float y=py(z)+3.68f-.24f*sq(x)+5.4f*sq(v-.5f)+1.38f*(noise(x*1.3f,17*v)-.55f);
   return V(px(z)+x+2.04f*ease(.47f,.94f,u),y+high*(8+14*fbm(3*u,4*v)),z);
  };
  auto slab=[&](int n,int m,auto surface){
   for(int i=0;i<n;i++)for(int j=0;j<m;j++){
    V a=surface(i*1.f/n,j*1.f/m),b=surface((i+1.f)/n,j*1.f/m),c=surface((i+1.f)/n,(j+1.f)/m),d=surface(i*1.f/n,(j+1.f)/m);
    V n=unit(cross(b-a,d-a));
    if(dot(n,l.cam.eye-a)<0)n=-n;
    l.face(a,b,c,d,rock(a,n,.68f));
   }
  };
  slab(22,22,[&](float u,float v){return sample(u,v,0);});
  for(float s:{0.f,1.f})slab(22,7,[&](float u,float v){return sample(u,s,v);});
 }
 void water(){
  l.tag=3;
  for(int k=-10;k<175;k++){
   auto bank=[&](float z,int i){return V(pathX(z)+i*4.f,floor(z)-.04f,z);};
   for(int i=-35;i<35;i++){
    V a=bank(k,i),b=bank(k,i+1),c=bank(k+1,i+1),d=bank(k+1,i);
    if(l.visible(a,6))l.face(a,b,c,d,col(0x357b83));
   }
  }
  for(int z=170;z<940;z+=20)for(int j=-32;j<32;j++){
   V p(j*20,-37,z);
   if(l.visible(p+V(10,0,10),17))l.face(p,p+X*20,p+X*20+Z*20,p+Z*20,col(0x357b83));
  }
 }
 void mountain(){
  l.tag=4;
  for(int i=0;i<4;i++){
   int m=292;
   auto base=[&](float x,float y){
    float z=356+142*i+49*noise(x*.007f,i*67.2f);
    float a=fbm(.008f*x,i*79.7f)+.22f*noise(x*.02f,i*19.4f);
    float top=-26+(58+51*i)*(a+.165f)+22*sinf(x*.028f+i*.49f);
    top-=18*ease(155,17,fabsf(x-51))*((i<2)?1:0);
    // A different contact between hard and eroded strata on each range.
    float strata=fbm(x*.0081f+i*12.51f,18.719f*i+1.9f);
    float saddle=ease(.17f,.71f,strata);
    float off=x+13*rough(.019f*x+8.1f*i)+37*i;
    top+=(2+4*saddle)*rough(off*(.102f+.012f*i));
    top+=1.5f*rough(off*.39f)+(4+9*saddle)*rough(off*(.039f+.006f*i)+4*i);
    top+=(strata-.5f)*(25+7*i);
    if(i==0)top=top*.8f-13.f;
    V p(x,mix(-48.f,top,y),z);
    p.x+=(1-y)*(9.f*cosf(5*y+.013f*x)+24.f*sinf(.015f*x+2*i));
    // Eroded foothills break up the comb of long, evenly spaced rock faces.
    float toe=fbm(x*.028f+17*i+y*.62f,y*2.33f+i*91.7f)-.5f;
    p.z+=(y-.5f)*(73+42*saddle)+y*(.32f*top+29*(noise(.073f*x,y*4)-.5f))+2.2f*rough(y*13+x*.62f);
    p.z-=(1-y)*(38*toe+15*rough(.071f*x-2.73f*y+17*i));
    p.x+=14*toe*(1-y);
    p.y+=6*sinf(pi*y)*rough(x*.24f+y*4);
    return p;
   };
   for(int j=-m;j<m;j++)for(int k=0;k<20;k++){
    float d=1.66f+.73f*i;
    V a=base(j*d,.05f*k),b=base((j+1)*d,.05f*k),c=base((j+1)*d,.05f*(k+1)),e=base(j*d,.05f*(k+1));
    V n=unit(cross(e-a,b-a));
    float snow=ease(70,82,a.y+28*n.y+24*noise(a.x*.36f,a.z*.27f));
    V c1=mix(col(0x213753),col(0xbaceda),snow)+V(.6f,.48f,.31f)*sat(.34f*dot(sun,n)+.56f*n.x+.27f*n.y)+V(.12,.09,.07)*noise(a.x*.1f,a.y*.6f);
    c1*=.69f+.28f*ease(-37,42,a.y);
    l.flat(a,b,e,c1);
    l.flat(e,b,c,c1*(.86f+.19f*noise(b.x,c.y)));
   }
  }

 }
 void shade(){
  // A stepped range curve reserves the deepest blacks for nearby formations.
  int k=0;
  for(int y=0;y<l.h;y++)for(int x=0;x<l.w;x++,k++){
   Pixel& a=l.P[k];
   if(a.mat==2)continue;
   V ray=l.cam.ray(x+.5f,y+.5f);
   V d=unit(ray);
   float sunward=sat(dot(d,sun));
   V sky=mix(col(0xffe0ad),col(0x649dc8),ease(-.08f,.46f,d.y));
   if(a.mat==-1){
    float cloud=fbm(d.x*6,d.y*21);
    a.c=mix(sky,col(0xffe9c7),.77f*ease(.42,.77,cloud))+
      V(1,.69,.33)*(.39f*powf(sunward,14)+1.7f*powf(sunward,230));
    continue;
   }
   V p=l.cam.eye+ray*a.z;
   float u=p.x*.61f+p.z, v=p.y+.27f*p.z;
   if(a.mat==0 && a.z<86){
    float grit=noise(u*3.7f,v*2.4f);
    float grain=noise(u*.59f+v*.85f,v*4.83f+.24f*grit);
    float cut=noise(u*2.62f-.31f*v,v*.82f);
    float fissure=.82f+.37f*ease(.19f,.66f,cut+.127f*grit);
    float shale=noise(9*u+2.6f*v,2*grain+.51f*v);
    float slate=(.5f+.37f*grain+.37f*grit+.25f*cut+.5f*shale);
    a.c*=mix(1.f,fissure*slate,ease(86,19,a.z));
   }
   if(a.mat==3){
    float eddy=fbm(.42f*u,.149f*p.z+.55f*f.t);
    float n=noise(u*2+2*eddy,p.z*3.8f-f.t*4);
    float foam=ease(.57f,.84f,eddy+.085f*n);
    a.c=mix(col(0x17626e),col(0xa0ebda),.65f*eddy+.16f*n)+foam*V(.53,.52,.49);
    a.c*=.74f+.24f*ease(105,150,p.z);
   }
   if(control)continue;
   float v1=a.z*.017f;
   float cloudbank=ease(68,-25,p.y)*ease(10,82,a.z)*(.43f+.57f*noise(p.x*.023f,p.z*.015f));
   float m=1-1/(1+v1+1.23f*cloudbank);
   if(a.mat==3){
    float twinkle=noise(p.x*2+p.z*.08f,.93f*p.z-f.t*1.8f);
    float side=dot(unit(V(d.x,.13f,d.z)),sun);
    float reflection=powf(sat(side),38.f);
    a.c*=1.04f-.23f*ease(.11f,.65f,noise(.056f*p.x,.093f*p.z));
    a.c+=V(1,.8,.54)*reflection*(.22f+1.5f*ease(.66,.87,twinkle))*ease(125,164,p.z);
    m*=.91f;
   }
   V haze=mix(col(0x6995ab),col(0xfcd4a1),.58f*powf(sunward,4));
   if(a.mat==4){
    float stone=fbm(p.x*.43f+p.y*.11f,p.y*.27f-.14f*p.x);
    a.c*=.62f+.71f*stone;
    m=.09f+.46f*ease(120,739,a.z)+.21f*ease(92,-61,p.y);
    haze=mix(col(0x85aff0),col(0xffba8e),.72f*sq(sq(sunward)));
   }
   haze+=V(.145f,.11f,.072f)*cloudbank;
   a.c=mix(a.c,haze,m)+V(1,.62,.31)*(.36f*powf(sunward,14)*m+.28f*powf(sunward,148)*m);
  }
 }
 void shutter(Film& film){
  // Reproject the 3D sample into an earlier position of this same chase.
  // Body-space fabric is deliberately excluded from the world-space smear.
  Flight prev(f.t-.36f/143.f,l.w,l.h);
  for(int y=0;y<film.h;++y)for(int x=0;x<film.w;++x){
   V c=0;
   for(int j=0;j<film.ss;j++)for(int i=0;i<film.ss;i++){
    float u=x*film.ss+i+.5f,v=y*film.ss+j+.5f;Pixel& a=l(int(u),int(v));
    if(a.mat==2||a.mat==-1||control){c+=a.c;continue;}
    V q=prev.cam.toscreen(l.cam.world(u,v,a.z));
    float dx=q.x-u,dy=q.y-v;
    float d=sqrtf(dx*dx+dy*dy);
    if(d<1.7f){c+=a.c;continue;}
    float z=min(d,67.f);
    int n=min(13,1+int(.47f*z));
    V m=a.c;float sum=1;
    for(int k=0;k<n;k++){
     float p=((k+.5f)/n-.5f)*z/d;
     int sx=std::clamp(int(u+dx*p),0,l.w-1),sy=std::clamp(int(v+dy*p),0,l.h-1);
     Pixel& b=l(sx,sy);
     if(b.mat!=2){m+=b.c;sum++;}
    }
    c+=m/sum;
   }
   film.im[y*film.w+x]=c/sq(float(film.ss));
  }
 }
 void draw(Film& film,int frame){
  l.cam=f.cam;l.near=.23f;
  wall(-1);wall(1);arch();water();mountain();
  float shadow=1-.92f*rise(f.z,111,123,136,147)-.44f*rise(f.z,33,48,72,95);
  Pilot{l,f,shadow}.draw();
  if(std::getenv("BOUNDS")){
   int left=l.w,right=0,top=l.h,bottom=0,num=0;
   for(int y=0;y<l.h;++y)for(int x=0;x<l.w;++x)if(l(x,y).mat==2){
    top=min(top,y);bottom=max(bottom,y);left=min(left,x);right=max(right,x);++num;
   }
   fprintf(stderr,"%d %d %d %d %d %d\n",frame,left,top,l.w-1-right,l.h-1-bottom,num);
  }
  shade();
  shutter(film);
  vector<V> bloom=film.glow(.68f,.44f,int(.014f*film.w));
  film.process([&](V c,float x,float y,int k){
   float a=x/film.w-.5f,b=y/film.h-.5f;
   float grain=(rand01(k+0x9da5u*frame)-.5f)*.026f;
   c=(c-.36f)*1.12f+.351f;
   return c*(1-.53f*(a*a+b*b))+bloom[k]*.156f+grain;
  });
 }
};
void render(Film& film,int frame){
 Lens l(film.w*film.ss,film.h*film.ss);
 Flight f(frame/143.f,l.w,l.h);
 Canyon{l,f}.draw(film,frame);
}
} // namespace notch
