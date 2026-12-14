#pragma once
#include "light.hpp"
namespace flock{
constexpr V ruby{245,35,41}, cobalt{21,97,194},cream{255,240,205}, ink{29,18,36},gold{255,179,16};
const V L=norm({.5f,.87f,.27f});
V sun(V base,V n,V v,float a=1){
 float k=dot(n,L),rim=sq(1.f-sat(dot(v,n)))*sat(n.y+.5f);
 return (base*(.67f+.34f*k)+V(17,7,2)*sat(k)+V(54,38,12)*rim+V(8,7,19)*sat(-k))*a;
}
void hills(Canvas& s,float t){
 V motion=X*(18*t);
 s.background([&](float x,float y){
  V v=norm(s.ray(x*s.W,y*s.H));
  float wx=atan2f(-v.x,-v.z),wy=v.y;
  float c=fbm(wx*4.f+7.f,wy*9.5f+.3f,5);
  float q=sq((wx-.198f)*.98f)+sq(wy-.154f);
  V a=mix(V(34,159,209),V(255,235,179),sat(.63f-wy*2.5f));
  a=mix(a,V(265,249,220),ease(.43f,.72f,c)*.75f);
  a+=V(125,61,9)*(.009f/(.012f+q))+V(72,62,77)*ease(.0006f,.00053f,q);
  return a;
 });
 const V front=norm(V(.51f,0,.87f)),side=cross(Y,front);
 // Mesh a receding succession of limestone ridges. A zero-width seam makes the
 // roots rise out of the mist instead of terminating in the middle of the valley.
 for(int j=0;j<6;j++){
  Random rand{1247u+unsigned(j)*977u};
  float distance=111.f*powf(.571f,j)+1;
  float base=distance*(-.022f-.013f*j)-.52f-.157f*j;
  float dist=max(distance,7.f);
  V start=-front*distance-motion;
  int count=830;
  float mist=sat(.893f-.141f*j);
  auto ht=[&](float x){
   float a=fbm(x*3.4f+j*17,7,4);
   float karst=ease(.38f,.78f,a);
   return base+dist*(karst*.112f+(a-.61f)*.23f+.006f*noise(149*x,j)+.009f*noise(249*x,j));
  };
  V air=mix(V(98,191,171),V(249,230,186),mist*.94f);
  P last[17]{};
  for(int i=0;i<=count;i++){
   float u=float(i)/count,x=u*3.45f-1.66f;
   float h=ht(x),value=fbm(x*27.f,j+5.f,4);
   V canopy=mix(V(5,57,65),V(114,188,85),value*value);
   P next[17];
   for(int k=0;k<=16;k++){
    float v=float(k)/16;
    float n=fbm(x*26+value*.6f-v*2,v*8+7.3f*j,3);
    V p=start+side*(x*dist+v*(.04f+.05f*n)*dist)+Y*(h-.65f*v*v*dist-.40f*v*dist)+front*((.12f*value+v*.22f+n*.10f)*dist);
    V leaf=mix(canopy,V(9,46,59),sat(v*1.65f))*(.63f+n*.67f)+V(85,83,29)*sat((n-.5f)*2.f)*(1-v)*(1-v);
    V col=mix(leaf,air,sat(mist+.68f*v+.10f*v*v+.085f*n));
    next[k]=s.proj(p,col);
    if(k&&i)s.quad(last[k-1],last[k],next[k],next[k-1]);
   }
   std::copy(next,next+17,last);
   if(i%2==0){
    float n=fbm(x*26+value*.6f,7.3f*j,3);
    V p=start+side*(x*dist)+Y*h+front*((.12f*value+n*.10f)*dist);
    V brush=mix(canopy,air,mist);
    float z=dist*.008f;
    for(int k=0;k<5;k++){
     V end=p+Y*(z*(.4f+rand()))+side*rand.uni()*z;
     V r=side*z*.57f;
     s.flat(p-r,p+r,end,brush*(.92f+.09f*rand()));
    }
   }
  }
 }
}
struct Flight {
 V pos,fore,up,wing;
 float scale;
 V point(float x,float y,float z)const{return pos+(fore*x+up*y+wing*z)*scale;}
 V point(V p)const{return point(p.x,p.y,p.z);}
 V dir(V v)const{return fore*v.x+up*v.y+wing*v.z;}
};
Flight birdAxes(V p,float a,float pitch,float yaw,float tilt){
 V d=ry(rz(X,pitch),yaw),u=ry(rz(Y,pitch),yaw),w=cross(d,u);
 return {p,d,u*cosf(tilt)+w*sinf(tilt),w*cosf(tilt)-u*sinf(tilt),a};
}
void small(Canvas& s,const Flight& f,float phase,V col,float shade){
 V p=f.pos;
 P c=s.proj(p,{});float r=f.scale*s.f*c.z;
 if(c.z<=0||c.x+3.6f*r<0||c.y+3.6f*r<0||c.x-3.6f*r>s.W||c.y-3.6f*r>s.H)return;
 V bright=col*shade,dim=bright*.64f+V(6,5,12);
 bool ruby=col.x>120 && col.y<90;
 V tipCol=ruby?mix(bright,V(25,53,115),.57f):bright*.73f+V(2,4,10);
 V cheek=col.y>160?bright:mix(bright,V(245,198,124),.34f);
 V top=f.point(.67f,.67f,0),a=f.point(1.f,.34f,0),b=f.point(.17f,.43f,0);
 V beak=f.point(1.19f,.16f,0),chest=f.point(.61f,-.24f,0);
 V m=f.point(-.13f,-.39f,0),d=f.point(-.94f,-.12f,0);
 V tail=f.point(-2.04f,-.38f+.19f*sinf(phase-.98f),0);
 float angle=.93f*sinf(phase),bend=.96f*sinf(phase-.69f);
 float sa=sinf(angle),ca=cosf(angle),sb=sinf(bend),cb=cosf(bend);
 if(r>5.1f){
  // In the approach, resolve the second scale into a real flock.
  constexpr float x[]={-1.04f,-.48f,.21f,.55f,.82f,1.06f};
  constexpr float y[]={-.08f,-.09f,.01f,.16f,.24f,.21f};
  constexpr float rad[]={.085f,.31f,.44f,.51f,.402f,.09f};
  P last[7]{};
  for(int j=0;j<6;j++){
   P prev{},old{};
   for(int i=0;i<7;i++){
    float a=i*(pi/3);
    V pt=f.point(x[j],y[j]+rad[j]*cosf(a),.91f*rad[j]*sinf(a));
    V base=mix(bright,cheek,(j==4)*.78f);
    P b=s.proj(pt,base*(.85f+.22f*cosf(a)+.08f*sinf(a)));
    if(i&&j)s.quad(prev,b,last[i],old);
    old=last[i];last[i]=b;prev=b;
   }
  }
  for(float k:{-1.f,1.f}){
   V h=f.point(.773f,.37f,.399f*k);
   V ca0=f.point(.87f,.51f,.22f*k);
   V ca1=f.point(.94f,.13f,.31f*k);
   V ca2=f.point(1.32f,.21f,0);
   V ca3=f.point(1.29f,.012f,0);
   V bc=mix(bright,cream,.58f);
   s.flat(ca0,ca1,ca2,bc);s.flat(ca1,ca2,ca3,ink);
   s.flat(h-.085f*f.up*f.scale,h+f.fore*(.083f*f.scale),h+.079f*f.up*f.scale,h-.085f*f.fore*f.scale,ink);
   V root=f.point(.39f,.15f,.28f*k);
   V joint=f.point(.09f,.16f+sa*.93f,k*(.28f+ca*.93f));
   V outer=joint+(f.wing*(1.37f*k*cb)+f.up*(1.37f*sb)-f.fore*(.48f+.27f*cosf(phase)))*f.scale;
   V back=f.point(-.81f,.04f,.21f*k);
   V feather=joint-f.fore*(f.scale*1.03f)-f.up*(.16f*f.scale);
   V mid=mix(root,joint,.62f)+f.up*(.105f*f.scale);
   V gain=bright*(.96f+.1f*ca-.095f*sa*k);
   s.quad(s.proj(root,gain),s.proj(mid,gain*1.06f),s.proj(feather,gain*.77f),s.proj(back,gain*.71f));
   V tint=ruby?mix(gain,V(251,177,43),.53f):gain*.91f;
   s.flat(mid,joint,feather,tint);
   V fan=mix(joint,outer,.27f);
   s.flat(fan,joint,feather,tint*.94f);
   V p0=outer;
   for(int j=1;j<=5;j++){
    float w=j/5.f;
    V p1=mix(outer,feather,w*.66f)-f.fore*(f.scale*.425f*sinf(pi*w*.84f));
    V p2=mix(fan,feather,(j-1)*.186f);
    V p3=mix(fan,feather,j*.20f);
    s.flat(p0,p1,p3,p2,tipCol*(.78f+.23f*cb-.08f*sb*k+.11f*(j%2)));
    p0=mix(p1,p3,.157f);
   }
   V a=f.point(-.56f,.09f,.22f*k),b=f.point(-.69f,-.17f,.17f*k);
   s.flat(a,b,tail+f.wing*(f.scale*.21f*k),tail,dim);
  }
  return;
 }
 for(int sign:{-1,1}){
  float k=sign;V h=f.point(.74f,.29f,.31f*k),body=f.point(.08f,.01f,.397f*k);
  s.flat(a,h,top,cheek);s.flat(top,h,b,bright*1.06f);
  s.flat(b,h,chest,body,bright*.9f);
  s.flat(b,body,d,bright*.96f);s.flat(body,d,m,dim);s.flat(m,body,chest,bright*.76f);
  s.flat(a,h,beak,V(36,24,27)+bright*.18f);
  s.flat(h,chest,beak,dim*.72f);
  V root=f.point(.33f,.11f,.25f*k);
  V joint=f.point(.01f,.16f+sa*.96f,k*(.28f+ca*.96f));
  V outer=joint+(f.wing*(1.39f*k*cb)+f.up*(1.39f*sb)-f.fore*(.53f+.28f*cosf(phase)))*f.scale;
  V feather=joint-f.fore*(f.scale*1.04f)-f.up*(.13f*f.scale);
  V side=tail+f.wing*(k*.175f*f.scale);
  V c1=bright*(.94f+.13f*ca-.086f*sa*k);
  s.quad(s.proj(root,c1),s.proj(joint,c1*1.07f),s.proj(feather,c1*.75f),s.proj(d,c1*.8f));
  V bars=joint+(outer-joint)*.37f;
  V tint=ruby?mix(c1,V(251,177,43),.44f):c1*.98f;
  s.flat(joint,bars,feather,tint);
  V edge=outer-f.fore*(.62f*f.scale)-f.wing*(k*.41f*f.scale);
  s.flat(feather,bars,outer,edge,tipCol*(.76f+.22f*cb-.1f*sb*k));
  s.flat(feather,edge,edge-(f.fore*.23f+f.wing*(.38f*k))*f.scale,tipCol*.71f);
  s.flat(d,tail,side,dim);s.flat(body,d,side,dim);
 }
}
void closeBird(Canvas& s,const Flight& f,float phase,float importance){
 V view=norm(s.eye-f.pos);
 auto ell=[&](V center,V radius,V colour,int res=22){
  s.grid(res,res/2,[&](float a,float b){
   float u=tau*a,v=pi*(b-.5f);
   V n=V(cosf(u)*cosf(v),sinf(v),sinf(u)*cosf(v));
   V p=center+n*radius;
   V normal=norm(f.dir(n*V(1/radius.x,1/radius.y,1/radius.z)));
   V c=sun(colour,normal,view,importance);
   return s.proj(f.point(p),c);
  });
 };
 struct Section{float x,y,h,r;};
 constexpr Section profile[]={
  {-1.12f,.01f,0,0},{-1.f,.015f,.128f,.14f},{-.71f,-.015f,.232f,.29f},
  {-.42f,-.043f,.318f,.399f},{-.12f,-.052f,.394f,.446f},{.19f,-.028f,.433f,.43f},
  {.41f,.092f,.513f,.42f},{.54f,.166f,.532f,.409f},{.7f,.235f,.483f,.40f},
  {.865f,.279f,.39f,.329f},{1.005f,.274f,.252f,.209f},{1.05f,.275f,0,0}};
 auto shape=[&](float r,float a){
  int n=std::min(10,int(r*11));float b=r*11-n;
  auto move=[&](int i){Section p=profile[std::clamp(n+i,0,11)];return V(p.x,p.y+p.h*cosf(a),p.r*sinf(a));};
  V p=move(0),q=move(1),v=.5f*(q-move(-1)),w=.5f*(move(2)-p);
  return mix(p,q,smooth(b))+b*(1-b)*(v*(1-b)-b*w);
 };
 auto feather=[&](float r,float a){
  V p=shape(r,a),n=norm(cross(shape(r,a+.002f)-p,shape(r+.001f,a)-p));
  if(n.y*cosf(a)+n.z*sinf(a)<0)n=-n;
  float marks=r*22+cosf(a)*.8f;
  float fleck=frac(a*7+.5f*floorf(marks));
  float tip=1-frac(marks+.53f*sq(2*fleck-1));
  V col=mix(V(173,11,42),V(255,55,24),sat(.73f+.36f*n.y+.31f*p.x));
  col*=.98f+.041f*tip+.018f*cosf(94*a+sin(50*r));
  V nn=f.dir(n);
  return s.proj(f.point(p+n*(.004f*tip)),sun(col,nn,view,importance));
 };
 s.grid(importance>1?138:44,importance>1?100:38,[&](float a,float b){return feather(a,tau*b);});
 // The ivory maxilla wraps down over the dark lower bill.
 for(int lower:{0,1}){
  s.grid(26,17,[&](float u,float v){
   float a=pi*(v-.5f),m=lower?-1:1;
   float h=(lower?.235f:.285f)*(1-u*u)*cosf(a);
   V p=V(.82f+(lower?.39f:.51f)*sinf(1.88f*u),.19f+h*m+.07f*sinf(u*pi)-.25f*u*u*(lower?.45f:1),.31f*sinf(a)*(1-u*u));
   V n=norm(f.dir(V(u*1.8f,m*(1.07f-u)*cosf(a),sinf(a))));
   return s.proj(f.point(p),sun(lower?ink:mix(cream,V(38,23,38),ease(.59f,.91f,u)),n,view,importance));
  });
 }
 float fl=.92f*sinf(phase),tip=.97f*sinf(phase-.77f);
 for(int si:{-1,1}){
  float k=si;
  ell({.754f,.292f,.31f*k},{.31f,.236f,.11f},V(248,232,203),26);
  ell({.787f,.396f,.402f*k},{.089f,.086f,.035f},V(110,31,23));
  ell({.794f,.402f,.42f*k},{.073f,.071f,.044f},V(255,200,76));
  ell({.808f,.407f,.449f*k},{.053f,.055f,.024f},V(13,18,24));
  ell({.823f,.428f,.47f*k},{.015f,.015f,.006f},V(310),10);
  for(int i=0;i<3;i++)for(int n=0;n<6;n++){
   float a=n/5.f,b=i/2.f;
   ell({.633f+.206f*a,.298f-.108f*b+.028f*sinf(a*pi),(.422f-.026f*sq(2*a-1)-.012f*b)*k},{.015f,.008f,.012f},V(123,42,28),8);
  }
  auto wing=[&](float u,float v){
   float h=min(u,1.f),j=max(0.f,u-1);
   float z=.22f+h*.995f*cosf(fl)+j*cosf(tip);
   float y=.15f+h*.995f*sinf(fl)+j*sinf(tip)+.13f*sinf(pi*v)-.095f*v*v;
   float x=.49f-.29f*h-.074f*sinf(h*pi)-j*(.21f+.18f*cosf(phase))-(1.28f-.14f*h+.05f*j)*v;
   return V(x,y,z*k);
  };
  auto colour=[&](float u,float v){
   float annular=sin(20*u+2*v);
   float g=ease(.69f,.84f,u+.26f*v+.03f*annular);
   return mix(mix(ruby,gold,g),cobalt,ease(1.08f,1.19f,u+.29f*v+.03f*annular));
  };
  s.grid(30,15,[&](float u,float v){
   u*=.984f;v*=.742f;V p=wing(u,v);
   V n=norm(cross(wing(u,v+.001f)-p,wing(u+.001f,v)-p))*k;
   if(dot(view,f.dir(n))<0)n=-n;
   return s.proj(f.point(p),sun(colour(u,v),f.dir(n),view,importance*(.88f+.12f*ease(0,.48f,u))));
  });
  // Overlapping curved flight feathers. Distinct shafts retain highlights through the downstroke.
  for(int layer=0;layer<3;layer++)for(int i=0;i<12;i++){
   float t=i/11.f,angle=layer==0?tip:fl;
   float u0=layer==0?.91f:mix(.13f,1.25f,t);
   float v0=layer==0?.07f+.66f*t:.09f;
   float span=layer==0?1.5f-.94f*powf(t,1.3f):.19f+.07f*t;
   float back=layer==0?.17f+.27f*t:(layer==1?.89f:.56f);
   s.grid(9,5,[&](float a,float b){
    float wid=(.116f+.015f*layer)*powf(max(0.f,1-a*a*a),.52f)*(b*2-1);
    float u=u0+span*a+(layer==0?wid*.28f:wid),v=v0+back*a+(layer==0?wid:0);
    V p=wing(u,v);p.y+=.021f*(layer+1)+.02f*sinf(b*pi)-.12f*a*a*(1+.45f*cosf(phase))+.004f*i;
    V n=f.dir(norm(V(.11f-.38f*v,cosf(angle),-sinf(angle)*k+.35f*(b-.5f))));
    n*=std::clamp(dot(n,view)*4.f,-1.f,1.f);
    V c=colour(u,v);
    if(layer==0)c=mix(V(18,112,191),V(26,37,87),.75f*a);
    c*=.82f+.18f*sinf(pi*b)+.055f*cosf(31.1f*i);
    return s.proj(f.point(p),sun(c,n,view,importance));
   });
  }
  for(int j=0;j<5;j++){
   float d=j*.25f;
   s.grid(11,4,[&](float a,float b){
    float len=1.95f-.61f*d,z=(.02f+d*(.22f+.13f*a)+.18f*(b*2-1)*sqrtf(1.f-a*a))*k;
    V p=V(-.44f-len*a,-.002f-.16f*a+.11f*a*a*sinf(phase-1.1f)+.03f*sinf(pi*b)-d*.11f,z);
    V c=mix(mix(ruby,cobalt,ease(.47f,.72f,d)),V(27,49,86),.25f*a);
    return s.proj(f.point(p),sun(c,f.up,view,.81f+.18f*sinf(pi*b)));
   });
  }
 }
}
void render(Canvas& s,float t){
 float f=t*143,zoom=ease(11,85,f),sweep=ease(64,143,f),g=tau*(2.56f*t-.14f);
 float flap=1.f-.13f*pulse(f,107,14);
 float beat=(.46f+.44f*sinf(g))*flap;
 float bank=.112f*sinf(g*.56f+.1f)-.063f*ease(108,139,f);
 V lift(0,-.21f*sinf(g-.85f)+.39f*ease(111,143,f),0);
 Flight giant=birdAxes(lift,1,.04f+.069f*sinf(g-1.9f)+.06f*ease(115,143,f),.065f*cosf(g*.4f),bank);
 float advance=ease(19,87,f);
 V scout=giant.point(2.5f-1.49f*advance,.44f+.56f*advance+.09f*sinf(f*.083f),.93f-.85f*advance);
 scout.y+=.0085f*sinf(f*.65f);
 float dist=.416f*expf(3.07f*zoom)*(1+.09f*beat*zoom);
 V at=mix(scout,giant.point(-.57f,-.13f+1.131f*beat,0),powf(zoom,2.36f));
 V dir=norm(V(.17f+.50f*zoom+.28f*sweep,.052f+.106f*zoom-.24f*sweep,1));
 s.look(at+dir*dist,at,32,.01f-.07f*sinf(g*.4f));
 hills(s,t);
 auto sky=s.reduce();sky=boxBlur(std::move(sky),s.w,s.h,max(1,int(s.w*(.0011f+.0089f*(1-zoom)))),2);
 for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){s.c[y*s.W+x]=sky[(y/s.ss)*s.w+x/s.ss];s.d[y*s.W+x]=0;}
 Random rng{55471};
 auto insert=[&](V p,V n,V tone,float size,float lead=0){
  float seed=rng(),seed2=rng();
  V jitter=rng.box();
  float q=tau*seed+f*(.54f+.18f*seed2);
  float orientation=sin(t*4+seed*47);
  float fac=.9f+.21f*rng();
  p+=jitter*(size*.30f)+V(.12f*cosf(q*.34f),.27f*sinf(q-.85f),.11f*cosf(q*.5f))*size;
  float arrive=ease(76+seed2*7,31+seed*24,f+lead);
  V flow=V(-.12f-.83f*seed2,.57f*cosf(seed*32+2*t),.88f*seed2-.21f);
  p+=arrive*arrive*(flow*1.26f+jitter*.63f);
  if(s.control){p+=jitter*1.5f;}
  V pos=giant.point(p);
  float k=dot(giant.dir(n),L);
  float shade=(.98f+.278f*k)*(.89f+.18f*seed2);
  Flight fly=birdAxes(pos,size*fac*.977f,.09f+.13f*sinf(seed*22+t*7),.11f*orientation,bank+.18f*cosf(q*.35f));
  small(s,fly,q,tone,shade);
 };
 auto ell=[&](V o,V radius,int count,auto shade,float size=.065f,float lead=0){
  for(int i=0;i<count;i++){
   float y=1-2*(i+.5f)/count,r=sqrtf(1-y*y),a=2.39996323f*i;
   V n=V(r*cosf(a),y,r*sinf(a));
   V p=o+n*radius;
   V c=shade(n);
   insert(p,n,c,size,lead);
  }
 };
 auto red=[](V n){return mix(V(179,9,42),V(255,49,27),sat(.66f+n.y*.36f));};
 ell({-.05f,0,0},{1.17f,.56f,.51f},601,red);
 ell({.67f,.25f,0},{.51f,.55f,.45f},177,red);
 ell({1.f,.44f,0},{.52f,.525f,.45f},340,[](V n){
  float d=sq((n.x-.35f)/.58f)+sq((n.y-.01f)/.55f);
  return d<1.19f?V(255,232,206):ruby;
 },.055f,5);
 // The eye and its catchlight collect first. The cheek follows them.
 for(int side:{-1,1}){
  float k=side;
  ell({1.155f,.53f,.422f*k},{.112f,.115f,.092f},66,[](V){return V(25,19,25);},.028f,14);
  ell({1.178f,.56f,.521f*k},{.034f,.038f,.04f},22,[](V){return V(290);},.01f,14);
 }
 // Interlocking beak shapes. A brief gap opens below the upper hook.
 float mouth=.105f*pulse(f,116,7);
 ell({1.46f,.29f-mouth,0},{.208f,.15f,.27f},101,[](V){return ink;},.041f);
 for(int i=0;i<235;i++){
  float a=frac(i*.618034f),b=(i+.5f)/235.f;
  float k=(a-.5f)*pi;
  V n=norm(V(b,cosf(k)*(1.1f-b),sinf(k)));
  V p(1.29f+.53f*sinf(b*1.84f),.385f+.35f*cosf(k)*(1-b*b)-.245f*b*b,.31f*sinf(k)*(1-b*b));
  insert(p,n,mix(cream,ink,ease(.51f,.78f,b)),.041f);
 }
 for(int side:{-1,1}){
  float k=side;
  float shoulder=.135f+.72f*flap*sinf(g),wrist=.10f+.99f*flap*sinf(g-.64f);
  auto wp=[&](float u,float v){
   float a=min(1.f,u),b=max(0.f,u-1);
   float z=.22f+1.45f*a*cosf(shoulder)+b*cosf(wrist);
   float y=.16f+1.45f*a*sinf(shoulder)+b*sinf(wrist);
   float span=.45f-.35f*a+.15f*sinf(pi*a);
   float x=span-v*(1.4f+.13f*sinf(a*pi))-.36f*b-.16f*b*b-.27f*cosf(g)*b;
   y+=.14f*sinf(pi*v)-v*v*(.21f+.12f*cosf(g))-.063f*b*b;
   return V(x,y,k*z);
  };
  for(int i=0;i<454;i++){
   float u=1.16f*frac((i+1)*.618034f),v=(i+.5f)/454;
   V p=wp(u,v);
   V n=norm(cross(wp(u,v+.01f)-p,wp(u+.01f,v)-p))*k;
   V col=mix(ruby,gold,ease(.62f,.72f,u+.27f*v+.035f*sinf(v*28)));
   col=mix(col,cobalt,ease(1,1.11f,u+.23f*v));
   insert(p,n,col,.068f);
  }
  for(int n=0;n<10;n++){
   float a=n/9.f;
   for(int j=0;j<34;j++){
    float b=(j+.5f)/34,u=1.02f+(1.9f-1.15f*a)*b,v=.8f*a+.20f*b+.058f*rng.uni()*(1-.3f*b);
    V p=wp(u,v);
    p.y+=b*.042f*sinf(9*n+g);
    insert(p,V(0,cosf(wrist),-sinf(wrist)*k),mix(V(14,121,220),V(20,35,105),b),.063f*(1.f-.26f*b));
   }
  }
  for(int n=0;n<5;n++){
   float a=n/4.f;
   for(int j=0;j<41;j++){
    float b=(j+.5f)/41.f;
    V p(-.56f-b*(3.1f-1.39f*a),-.04f-.4f*b-.18f*a+.17f*b*sinf(g-1.6f),(.16f*rng.uni()*(1-.6f*b)+a*(.28f+.18f*b))*k);
    // Flex the tail at its root to counter the final deep downstroke.
    p.y+=.435f*b*pulse(f,105+2*b,8.5f);
    insert(p,Y,mix(ruby,cobalt,ease(.43f,.75f,a)),.063f*(1-.31f*b));
   }
  }
 }
 // Gentle distance defocus on the flock behind the lead bird.
 if(zoom<.55f){
  auto a=boxBlur(s.reduce(),s.w,s.h,max(1,int(.004f*s.w*ease(.54f,0,zoom))),2);
  float blend=ease(.55f,.34f,zoom);
  for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
   auto& b=s.c[y*s.W+x];b=mix(b,a[(y/s.ss)*s.w+x/s.ss],blend);
  }
 }
 if(f<68)std::fill(s.d.begin(),s.d.end(),0.f);
 for(int i=1;i<=13;i++){
  float a=i*.823f;
  V relative(-.20f-.158f*(i%3)+.12f*sinf(a+t*4),.37f*cosf(a*4+4*t),-.29f-.126f*i);
  if(i>7){
   float q=i-7;
   relative=V(-.36f-.14f*cosf(q*6),.61f*cosf(q*2.5f+f*.026f),.25f+.088f*q);
  }
  V p=scout+relative;
  p=mix(p,giant.point(.71f+.28f*sinf(a),.824f+.077f*cosf(a),.326f*cosf(a)),ease(41+i*.8f,68+i*.93f,f));
  Flight wing=birdAxes(p,.051f+.008f*cosf(a),.12f*sinf(a+t*5),-.12f,.25f*cosf(t*6+a));
  if(zoom<.794f)closeBird(s,wing,f*.61f+a*4,.9f);else small(s,wing,f*.61f+a*4,ruby,.95f);
 }
 int samples=f<38?9:f<55?5:f<72?2:1;
 auto base=s.c;
 auto originalDepth=s.d;
 vector<V> avg(s.w*s.h);
 for(int i=0;i<samples;i++){
  float df=(float(i+.5f)/samples-.5f)*.245f;
  if(i>0){s.c=base;s.d=originalDepth;}
  Flight hero=birdAxes(scout,.071f,.1f+.075f*sinf((f+df)*.65f-2),.047f*sinf(f*.084f),.17f*cosf(f*.084f));
  closeBird(s,hero,(f+df)*.65f+.28f,1.13f);
  auto image=s.reduce();
  for(int j=0;j<s.w*s.h;j++)avg[j]+=image[j]/float(samples);
 }
 s.write(avg,1.82f,.115f);
}
}
