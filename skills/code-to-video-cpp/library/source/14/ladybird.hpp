// Ladybird in a local anatomical frame. The six feet walk over the sampled relief.
struct Scarab {
 V origin,side,fore,up;
 float f,open,air,gait;
 Scarab(const Face& face,const Canvas& s,V landed):f(face.f){
  float take=ease(94,101,f),launch=ramp(95,143,f);
  air=take;open=ease(95,102,f);
  V n=face.normal(landed.x,landed.y,.089f);
  gait=f*.86f;
  float move=.12f+.17f*sinf(.15f*f)+.51f*ease(31,49,f)+.33f*sinf(.18f*f)*ease(46,68,f);
  V u=norm(V(cosf(move),sinf(move),0));
  V t=norm(u-n*dot(n,u));
  V at=landed+n*(.039f+.004f*cosf(2*gait));
  if(f>94){
   float turn=ease(101,125,f);
   float range=mix(2.73f,1.161f,ease(95,119,f))+.112f*sinf(launch*7.1f+1.53f);
   V dir=s.F+s.R*(.156f*sinf(launch*4.87f+.17f)-.075f*turn
             +.104f*ease(94,103,f)*ease(118,106,f))
             +s.U*(.066f*cosf(launch*7.63f-1.4f)+.011f);
   V route=s.eye+dir*range;
   at=mix(at,route,take);
   float yaw=1.14f-2.31f*turn;
   V cruise=norm(V(sinf(yaw),.17f*cosf(launch*7.32f-.82f),cosf(yaw)));
   V back=norm(V(.12f*sinf(launch*13),.84f,.635f));
   t=norm(mix(t,cruise,take)); n=norm(mix(n,back,take));
  }
  side=norm(cross(t,n));fore=t;up=norm(cross(side,fore));origin=at;
  float bank=.067f*sinf(.76f*f)*(1-take)+take*.24f*cosf(launch*13.64f-.3f);
  V a=side;side=a*cosf(bank)+up*sinf(bank);up=up*cosf(bank)-a*sinf(bank);
 }
 V dir(V v)const{return side*v.x+fore*v.y+up*v.z;}
 V point(V p)const{return origin+dir(p);}
 static V perch(const Face& face){
  float f=face.f,travel=ease(-12,53,f);
  float x=-.652f+.666f*travel;
  float y=-.191f+.101f*travel+.020f*sinf(.154f*f)+.065f*face.inhale+.044f*face.squeeze-.075f*face.jump;
  return face.point(x,y);
 }
 struct Foot{V p;bool stance;int i,j;};
 float phase(int leg,int sign)const{
  return 8.f*frac((f+4*((leg+(sign==1))%2))/8.f);
 }
 // Sample one point in the middle of each stance and choose the nearest
 // reachable nail head. The support does not change until the leg lifts.
 Foot anchor(const Canvas& s,const Face& face,int leg,int sign,float first)const{
  Face snap(std::clamp(first+2.25f,-2.f,94.f));
  Scarab pose(snap,s,perch(snap));
  V local(sign*(.144f+.026f*(leg==1)),.118f*(1-leg),-.041f);
  V guide=pose.point(local);
  Face enter(std::clamp(first,-9.f,94.f)),exit(std::clamp(first+4.5f,-4.f,94.f));
  Scarab approach(enter,s,perch(enter)),leave(exit,s,perch(exit));
  float best=1e6f;
  int ix=0,iy=0;
  int a=int(roundf(guide.x/pitch)),b=int(roundf(guide.y/gap));
  int radius=first>38.f?8:5;
  for(int i=a-radius;i<=a+radius;i++)for(int j=b-radius;j<=b+radius;j++){
   float x=pitch*(i+.5f*(j&1)),y=gap*j;
   V p=V(x,y,snap.z(x,y)+.005f);
   V d=p-guide;
   float loss=dot(d,d)+sq(dot(d,pose.up))*.63f;
   auto violation=[&](const Scarab& phase,const Face& face){
    V hip(sign*.062f,.059f*(1-leg),.013f);
    V local=phase.relative({x,y,face.z(x,y)+.0068f});
    float reach=max(0.f,len(local-hip)-.166f);
    float inside=max(0.f,.107f-local.x*sign);
    return 38*sq(reach)+1.2f*sq(inside);
   };
   loss+=violation(approach,enter)+violation(pose,snap)+violation(leave,exit);
   if(loss<best){ix=i;iy=j;best=loss;}
  }
  float x=pitch*(ix+.5f*(iy&1)),y=gap*iy;
  float cap=.0038f+.00084f*(random01((iy+114)*327+ix+163)-.5f);
  return {{x,y,face.z(x,y)+cap+.003f},true,ix,iy};
 }
 Foot contact(const Canvas& s,const Face& face,int leg,int sign)const{
  float t=phase(leg,sign),start=f-t;
  Foot foot=anchor(s,face,leg,sign,start);
  if(t<=4.5f)return foot;
  Foot next=anchor(s,face,leg,sign,start+8);
  float swing=ramp(4.5f,8.f,t);
  V p=mix(foot.p,next.p,smooth(swing));
  float height=.033f*sinf(pi*swing);
  p.z=max(p.z,face.z(p.x,p.y)+.007f)+height;
  return {p,false,0,0};
 }
 V relative(V p)const{
  V d=p-origin;return {dot(d,side),dot(d,fore),dot(d,up)};
 }
 // Release the planted feet in the bug’s local frame. Blending their old
 // world contacts into the flight pose would stretch them across the gap.
 V toe(const Canvas& s,const Face& face,int leg,int sign,V airFoot)const{
  if(air<=0)return relative(contact(s,face,leg,sign).p);
  if(air>=1)return airFoot;
  Face last(94.f);
  Scarab planted(last,s,perch(last));
  V from=planted.relative(planted.contact(s,last,leg,sign).p);
  V foot=mix(from,airFoot,air);
  foot-=V(0,.012f,.021f)*(4*air*(1-air));
  return foot;
 }
 void draw(Canvas& s,const Face& face,vector<V>& ink)const{
  V lamp=norm(V(-.56f,.57f,.84f)),cold=norm(V(.87f,.4f,-.1f));
  V coal(18,17,24),red(244,19,15),white(255,239,201);
  // A strip of warm light grazes each leg as it leaves the dark pins.
  float legLight=ease(79,92,f)*ease(113,101,f);
  auto enamel=[&](V p,V n,V color,float polish){
   V view=norm(s.eye-p),ref=mirror(-view,n);
   float glint=powf(sat(dot(n,norm(lamp+view))),32);
   float edge=powf(1-sat(dot(n,view)),3.f);
   float arc=ease(.9f,.992f,dot(ref,norm(V(.61f,.43f,.41f))));
   float bar=pulse(ref.x,-.52f,.054f)*ease(.17f,.42f,ref.y);
   V shade=color*(.42f+.57f*sat(dot(n,lamp))+.16f*sat(dot(n,cold)))+V(9,4,2);
   shade+=V(148,171,191)*edge*sat(n.y+.28f)*.46f;
   shade+=polish*(V(245,241,223)*(glint*.63f+bar*.68f)+V(190,211,255)*arc*.33f);
   if(legLight>0){
    float ribbon=ease(.23f,.91f,dot(n,norm(view+norm(V(.70f,-.68f,-.33f)))));
    float rim=ease(.89f,.12f,fabsf(dot(n,view)));
    shade+=V(247,156,71)*(.717f*ribbon+.41f*rim)*legLight;
   }
   return s.proj(p,shade);
  };
  auto ell=[&](V o,V r,V base,float shiny=1,int res=22,int pattern=0){
   s.grid(res,res/2,[&](float u,float v){
    float a=tau*u,b=pi*(v-.5f);
    V n(cosf(a)*cosf(b),sinf(a)*cosf(b),sinf(b));
    V p=o+n*r;
    V nn=norm(dir(n*V(1/r.x,1/r.y,1/r.z)));
    V color=base;
    if(pattern==1)color=mix(coal,white,max(ease(.492f,.57f,fabsf(n.x))*ease(-.11f,.094f,n.z)*ease(-.24f,-.10f,n.y),ease(.76f,.87f,n.y)));
    if(pattern==2)color=mix(coal,V(121,69,32),.78f*ease(.62f,.82f,cosf(31*n.y)));
    return enamel(point(p),nn,color,shiny);
   });
  };
  auto rod=[&](V a,V b,float r,float t,V base,int N=7){
   V d=norm(b-a),x=norm(cross(d,fabsf(d.y)<.84f?Y:Z)),y=cross(d,x);
   s.grid(N,1,[&](float u,float v){
    V n=x*cosf(tau*u)+y*sinf(tau*u);
    V p=mix(a,b,v)+n*mix(r,t,v);
    return enamel(point(p),dir(n),base,.39f);
   });
  };
  // The two tripod sets overlap by half a frame. A bounded two-link solve
  // keeps the tibia and femur outside the shell while the body advances.
  for(int sign:{-1,1})for(int j=0;j<3;j++){
   float k=sign,shift=1-j,cycle=gait+pi*(j+(sign==1));
   V hip(k*.062f,.059f*shift,.013f);
   V airFoot(.124f*k,.128f*shift-.044f,-.06f+.024f*cosf(cycle));
   V foot=toe(s,face,j,sign,airFoot);
   V d=foot-hip;
   float l=max(.0001f,len(d));
   V dir=d/l;
   V outside(k*.76f,.46f*shift+.31f,.68f);
   V axis=norm(outside-dir*dot(outside,dir));
   float a=.089f,b=.098f;
   float c=std::clamp((a*a-b*b+l*l)/(2*l),0.f,a);
   V knee=hip+dir*c+axis*sqrtf(max(.00001f,a*a-c*c));
   knee.x=k*max(.133f,k*knee.x);
   knee=mix(knee,V(.095f*k,.085f*shift,.017f),air);
   V ankle=mix(knee,foot,.762f)+V(.009f*k,0,-.009f);
   rod(hip,knee,.0091f,.0077f,coal);
   ell(knee,{.008f,.008f,.008f},coal,.41f,10);
   rod(knee,ankle,.006f,.0049f,coal);
   rod(ankle,foot,.0048f,.0038f,coal);
   ell(foot,{.0063f,.0056f,.0041f},coal,.54f,12);
  }
  legLight=0;
  ell({0,-.023f,.018f},{.105f,.115f,.045f},coal,.63f,44,2);
  // The two covers hinge independently at the front of the thorax.
  auto shell=[&](float a,float b,float k){
   float v=b*pi-.5f*pi;
   V p(k*(.0014f+.112f*sinf(a*1.57f)*cosf(v)),.123f*sinf(v)-.023f,.029f+.104f*cosf(a*1.57f)*cosf(v));
   V root(.021f*k,.067f,.053f);
   V a0=p-root;
   V result=root+rz(ry(rx(a0,-open*.48f),-k*.41f*open),k*open*.84f);
   return result;
  };
  for(float k:{-1.f,1.f}){
   s.grid(138,207,[&](float u,float v){
    V p=shell(u,v,k);
    V n=norm(cross(shell(u+.0005f,v,k)-p,shell(u,v+.0005f,k)-p))*k;
    V color=red;
    float spot=min({sq((u-.435f)/.133f)+sq((v-.29f)/.072f),
                    sq((u-.307f)/.134f)+sq((v-.56f)/.064f),
                    sq((u-.75f)/.144f)+sq((v-.48f)/.059f),
                    sq(u/.135f)+sq((v-.712f)/.060f)});
    color=mix(coal,color,ease(.85f,1.17f,spot));
    color*=.92f+.138f*v;
    if(u<.013f||u>.99f)color=V(48,9,12);
    return enamel(point(p),dir(n),color,.91f);
   });
  }
  ell({0,.088f,.044f},{.087f,.059f,.059f},coal,.83f,96,1);
  ell({0,.133f,.04f},{.054f,.043f,.044f},coal,.6f,40);
  for(float k:{-1.f,1.f}){
   ell({.046f*k,.14f,.053f},{.016f,.022f,.015f},V(14,19,21),1.31f,24);
   ell({.026f*k,.157f,.066f},{.011f,.007f,.008f},white,.62f,14);
   float sweep=.5f+.5f*sinf(.541f*f+k*1.8f);
   V a(.03f*k,.154f,.03f);
   V b((.051f+.011f*sweep)*k,.18f,.038f+.009f*sweep);
   V c((.074f+.017f*sweep)*k,.198f-.009f*sweep,.048f+.014f*sweep);
   rod(a,b,.0047f,.0027f,coal);rod(b,c,.003f,.0017f,coal);
   ell(c,{.005f,.008f,.005f},coal,.5f,12);
  }
  if(open>.08f){
   auto old=s.c;auto depth=s.d;
   int taps=13;
   P mid=s.proj(origin,{});
   float span=.52f*mid.z*s.f;
   int left=max(0,int(mid.x-span)),right=min(s.W,int(mid.x+span)+1);
   int top=max(0,int(mid.y-span)),bottom=min(s.H,int(mid.y+span)+1);
   for(int count=0;count<taps;count++){
   float dt=.245f*((count+.5f)/taps-.5f);
   for(float k:{-1.f,1.f}){
    float phase=(f+dt)*1.34f+k*.071f;
    float angle=.782f*sinf(phase);
    auto wing=[&](float u,float v){
     float w=.075f*sqrtf(sat(1-sq(2*u-1)))*(v-.46f)*2;
     float span=.326f*u*open;
     float tilt=angle+.28f*u*cosf(phase);
     return V(k*(.039f+span*cosf(tilt)),.071f-.126f*u+w,.035f+span*sinf(tilt)+.016f*sinf(pi*v));
    };
    s.grid(34,16,[&](float u,float v){
     V p=wing(u,v),n=norm(cross(wing(u+.0005f,v)-p,wing(u,v+.0005f)-p));
     n=dir(n);
     if(dot(n,s.eye-point(p))<0)n=-n;
     V color=mix(V(169,216,232),V(255,245,198),v);
     if(v>.93f||v<.033f)color=V(56,42,26);
     return enamel(point(p),n,color,.74f);
    });
    for(float v:{.11f,.42f,.84f}){
     for(int i=0;i<13;i++){
      auto p=[&](float t){return wing(t,.44f*(1-t)+v*t);};
      rod(p(i/13.f),p((i+1)/13.f),.0015f,.0011f,V(83,54,33),5);
     }
    }
   }
   for(int y=top;y<bottom;y++)for(int x=left;x<right;x++){
    int i=y*s.W+x;
    if(depth[i]<s.d[i]){
     ink[(y/s.ss)*s.w+x/s.ss]+=(s.c[i]-old[i])*(.63f/(taps*s.ss*s.ss));
     s.c[i]=old[i];s.d[i]=depth[i];
    }
   }
   }
  }
 }
};
