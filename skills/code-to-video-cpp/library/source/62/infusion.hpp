#pragma once
#include "kitchen.hpp"
namespace kitchen::infusion {
// Egg ribbons are translucent both below and above the liquid interface.
// Integrate the optical path through every fold, stopping at the spoon.
// A weighted colour moment accompanies the total Beer optical thickness.
struct Beer{
 V radiance={};float optical=0;
 void add(V c,float opacity){radiance+=c*opacity;optical+=opacity;}
 V over(V base)const{
   if(optical<.0001f)return base;
   V pass={expf(-.93f*optical),expf(-1.21f*optical),expf(-1.65f*optical)};
   return base*pass+(radiance/optical)*(K-pass);
 }
};
struct Pool{
 Lens&s;
 vector<Beer> wet,dry;
 vector<float> depth;
 View camera;
 Pool(Lens&s):s(s),wet(s.w*s.h),dry(s.w*s.h),depth(s.w*s.h),camera(s.cam){camera.lens/=s.ss;camera.w2/=s.ss;camera.h2/=s.ss;}
 struct Sheet{V p,c;float tau,water;};
 void integrate(const vector<Sheet>&q,const vector<Tri>&tri){
   vector<V> pt;pt.reserve(q.size());
   for(auto a:q)pt.push_back(camera.screen(a.p));
   int w=s.w,h=s.h;
   for(auto [i,j,k,m]:tri){
     V p=pt[i],a=pt[j],b=pt[k];
     float x0=min(p.x,min(a.x,b.x)),x1=max(p.x,max(a.x,b.x));
     float y0=min(p.y,min(a.y,b.y)),y1=max(p.y,max(a.y,b.y));
     if(x1<0||x0>w||y0>h||y1<0)continue;
     int left=max(0,int(x0+.5f)),right=min(w,int(x1+.5f));
     int up=max(0,int(y0+.5f)),low=min(h,int(y1+.5f));
     V e=a-p,f=b-p;
     float det=e.x*f.y-e.y*f.x;if(abs(det)<.00001f)continue;
     float du=f.y/det,dv=-e.y/det;
     const auto& l=q[i];const auto& r=q[j];const auto& t=q[k];
     for(int y=up;y<low;y++){
       float u=(left+.5f-p.x)*du-(y+.5f-p.y)*f.x/det,v=(left+.5f-p.x)*dv+(y+.5f-p.y)*e.x/det;
       for(int x=left;x<right;x++,u+=du,v+=dv){
          if(u<0||v<0||u+v>1)continue;
          int index=y*w+x;
          float z=p.z+e.z*u+f.z*v;
          if(z<s.z[index])continue;
          float j=u*a.z/z,k=v*b.z/z,g=1-j-k;
          float alpha=l.tau*g+r.tau*j+t.tau*k;
          float level=l.water*g+r.water*j+t.water*k;
          V c=l.c*g+r.c*j+t.c*k;
          if(level>=0)dry[index].add(c,alpha);
          else wet[index].add(c,alpha);
          if(alpha>.034f)depth[index]=max(depth[index],z);
       }
     }
   }
 }
};
// Splat the sheet weights into light space and sum toward the source.
// A 2 mm cell lets light travel through a few folds before it turns amber.
struct Scatter {
 static constexpr int M=114;
 Frame axis=basis({},V(-.43f,.78f,-.59f));
 vector<float> cells=vector<float>(M*M*M);
 template<class Fn>void stencil(V p,Fn fn){
    V q=axis.inverse(p)*.5f+K*(M*.5f);
    if(min(q.x,min(q.y,q.z))<1||max(q.x,max(q.y,q.z))>M-2)return;
    int l=int(q.x)+M*int(q.y)+M*M*int(q.z);
    float x=frac(q.x),y=frac(q.y),z=frac(q.z);
    for(int i=0;i<2;i++)for(int j=0;j<2;j++)for(int k=0;k<2;k++)
      fn(cells[l+i+M*(j+M*k)],(i?x:1-x)*(j?y:1-y)*(k?z:1-z));
 }
 Scatter(const vector<Vertex>&v){
   for(auto&a:v)stencil(a.p,[&](float& c,float w){c+=a.c.y*w;});
   for(int i=int(cells.size())-M*M-1;i>=0;i--)cells[i]+=cells[i+M*M];
 }
 float field(V p){
    float val=0;
    stencil(p,[&](float c,float w){val+=c*w;});
    return expf(-.054f*val);
 }
};
struct Passage{
 float f,lift,churn;
 V bowl;
 Frame cutlery;
 Passage(float time):f(time){
   float t=S(0,77,f);lift=S(76,122,f);churn=sn(pi*t);
   float dx=62*S(0,38,f),out=34*S(36,78,f);
   float settle=S(112,143,f);
   bowl=V(28-dx+out+14*lift+6*settle,-4-12*churn+48*lift-3*settle+1.57f*sn(.071f*f),12-22*sn(5.3f*t)-36*S(52,83,f)+17*lift+5*settle);
   cutlery=pose(bowl,.61f+.14f*sn(4*t)-.18f*lift,-.01f-.06f*lift+.19f*settle,.041f+.11f*lift+.073f*settle);
 }
 static V pour(float t){return {-38+8*sn(.079f*t)-2*sn(.174f*t),0,-13+6*cs(.091f*t)};}
};
struct RibbonPot:Counter{
 Passage current,catchPose{76};
 Pool path;
 V porcelain=rgb(0x12333d),dark=rgb(0x1d1015),egg=rgb(0xffcb54),chive=rgb(0x72a74c),saffron=rgb(0xee6314);
 RibbonPot(Lens&s):Counter(s),current(f),path(s){}
 static float distXZ(V a,V b){return sqrt(sq(a.x-b.x)+sq(a.z-b.z));}
 float level(V p)const{
   float r=distXZ(p,current.bowl)+1.84f*sn(p.z*.129f+.051f*f)+1.14f*sn(p.x*.19f+.067f*f)+1.5f*cs((p.x-p.z)*.12f-.053f*f),flow=distXZ(p,Passage::pour(f));
   float z=.57f*sn(.083f*p.x+.023f*p.z+.124f*f)+.38f*cs(.134f*p.z+.04f*p.x-.091f*f);
   z+=sn(r*.45f-.49f*f)*(.59f-.32f*current.lift)*g(r,19,29);
   z+=sn(flow*.74f-.74f*f)*.68f*g(flow,11,21)*(1-S(69,87,f));
   z+=.37f*sn(.18f*distXZ(p,{0,0,0})-.26f*f);
   if(f>92){
     V tip=current.cutlery(-31,-2,7.4f);
     float drain=distXZ(p,tip);
     z+=.59f*sn(drain*.82f-.83f*f)*g(drain,5,15)*window(92,104,125,143,f);
   }
   return z;
 }
 void setting(){
   // A spun sea-green porcelain bowl with a copper lip.
   lathe({0,-52,0},178,72,porcelain,BOWL,[&](float t){
     if(t<.77f){float u=t/.77f;return V(89*u,64*sq(u)*(.53f+.47f*u*u));}
     float v=(t-.77f)/.23f;
     return V((93+2*sn(pi*v))*(1-v)+89*v-49*sq(v),64*(1-v)-4*v);
   });
   hoop({0,12,0},90,2.11f,porcelain,BOWL,171,12);
   hoop({0,13.04f,0},90,1.23f,brass,METAL,164);
   hoop({0,9.1f,0},88.1f,.57f,brass,METAL,165);
   s.block({-1,-63,-3},{351,5,313},rgb(0x472121),WOOD);
   for(int j=0;j<14;j++){
      float x=(j-6.5f)*35;
      s.block({x,-58,-11},{17,2,207},j%2?rgb(0x211722):rgb(0x351e26),WOOD);
   }
   for(int j=0;j<2;j++)s.stick({-132+11.f*j,-49,-152},{-91+11.f*j,-51,147},3.51f,brass,METAL,13);
 }
 void spoon(){
   Local local(s,current.cutlery);
   for(int k=0;k<2;k++){
    s.grid(96,31,STEEL,[&](float u,float v){
      float q=u*tau;
      V p={30*v*cs(q),-12*(1-v*v)-1.24f*k,21*v*sn(q)*(1-.137f*v*cs(q))};
      return Point(p,steel,q*24,v*21);
    },true);
   }
   // The bright concave bottom is seen through the stock in the spoon.
   // Leave a narrow silver band inside the lip as the excess spills off.
   float drain=S(91,129,f);
   s.grid(72,18,STOCK,[&](float u,float v){
      float q=tau*u;
      float rad=v*(.961f-.172f*drain),c=rad*cs(q),r=rad*sn(q);
      float x=c*30,z=r*21*(1-.137f*c);
      float y=-.88f-4.22f*drain-(.104f*x+.034f*z)*current.lift+.25f*sn(.33f*z+.23f*f);
      return Point({x,y,z},brass,c,r);
   },true);
   s.tube(98,9,METAL,brass,[&](float u){return V(30*cs(tau*u),-.41f,21*sn(tau*u)*(1-.137f*cs(tau*u)));},.91f,Y);
   auto shaft=[&](float u){return cubic(V(25,-3,0),V(57,12,0),V(90,43,1),V(189,87,7),u);};
   s.grid(24,42,STEEL,[&](float u,float v){
     float r=4+4*g(v,.02f,.12f)+4*S(.21f,.55f,v);
     return Point(shaft(v)+V(0,1.42f*sn(tau*u),r*cs(tau*u)),steel,v*177,u*31);
   },true);
   for(float d:{-1.f,1.f})s.tube(27,9,METAL,brass,[&](float t){
     float r=4+4*g(t,.02f,.12f)+4*S(.21f,.55f,t);return shaft(t)+V(0,.41f,r*d*.91f);
   },.65f);
   s.tube(27,8,GEM,rgb(0xad2916),[&](float t){return shaft(.15f+.85f*t)+Y*1.29f;},1.54f);
 }
 void garnishes(){
  // Chopped greens drift in two weak annular currents. The little discs
  // sitting just above the surface carry their own tilted specular rims.
  for(int j=0;j<23;j++){
    float a=(j<14?.71f:3.86f)+1.24f*randpm(j,113)+.0042f*f;
    float r=47+26*noise(j,27)+2*sn(.1f*f+3*j);
    V p={r*cs(a),0,r*sn(a)};
    p.y=level(p)+.19f;
    float rad=2.69f+2.57f*noise(j,72);
    Frame frame=pose(p,2.4f*j+.041f*f,.33f*randpm(j,51),.31f*sn(a+.043f*f));
    Local local(s,frame);
    V green=mix(chive,rgb(0xa7bf68),noise(j,21));
    s.grid(24,8,FIBRE,[&](float u,float v){
     float q=u*5.67f,ring=rad*(.85f+.15f*cs(tau*v))*(.95f+.08f*sn(q*3+1.3f*j));
     V p=V(ring*sn(q),1.29f*sn(tau*v)+.68f*sn(q*2),.84f*ring*cs(q));
     return Point(p,green*(.77f+.23f*sn(v*tau)),q*rad,v*7);
    },false,true);
  }
  for(int j=0;j<107;j++){
    float a=tau*noise(j,33)+.0028f*f;
    float r=53+29*noise(j,19);
    V p={r*cs(a),0,r*sn(a)};
    p.y=level(p)-.24f;
    float w=.47f+2.12f*sq(noise(j,21));
    s.egg(p,{w,.47f*w,w},rgb(0x8e4917),FOAM,11,7);
  }
  for(int j=0;j<7;j++){
    float a=1.4f*noise(j,21)+.004f*f-.2f;
    float r=54+11*noise(j,61);
    V p={r*cs(a),0,-r*sn(a)};
    p.y=level(p)-.81f;
    s.arc(p,p+V(3,1,1),p+V(3,.31f,5),p+V(6,0,8),.84f,rgb(0xb8250c),SEED,12,6);
  }
 }
 void stream(){
   if(f<68){
    float remaining=1-S(57,68,f);
    V p=Passage::pour(f);
    s.grid(28,64,EGG,[&](float u,float v){
      float h=123*v*remaining;
      float r=(1.79f+.33f*sn(.36f*h+.69f*f+2*u*tau)+1.71f*g(h,0,4)+.017f*h)*sqrt(remaining);
      V q=Passage::pour(f+h*.092f)+V(-.19f*h-.00231f*h*h,h,-.19f*h+.71f*sn(.1f*h+.21f*f));
      return Point(q+V(r*sn(tau*u),-.31f,r*cs(tau*u)),egg,u*tau,v*95);
    },true);
    for(int j=0;j<12;j++){
     float a=tau*noise(j),t=frac(f*.102f+noise(j,21));
     V q=p+V(cs(a)*15*t,6*sn(pi*t),sn(a)*13*t);
     float w=(.51f+.68f*noise(j,37))*sqrt(remaining);
     s.egg(q,{w,w*1.34f,w},egg,EGG,10,6);
    }
   }
   if(f>91){
    // The liquid drains toward the low side as the spoon rolls up.
    float wet=window(91,99,114,129,f);
    if(wet>.012f){
      auto drain=[&](float u){
        Passage d(f-6.7f*u*u);
        V p=d.cutlery(-27.2f,-1.8f,7.4f);
        p.y=mix(p.y,-2.f,u);
        p.x-=u*(.63f*sn(.23f*f+4*u)+u*3.7f);
        return p;
      };
      s.tube(24,11,FOAM,brass,drain,[&](float u){
        return wet*(.72f+1.43f*sq(1-u)+.28f*sn(u*14-.93f*f)+1.46f*high(u));
      });
    }
   }
   if(f>82)for(int j=0;j<12;j++){
    float age=f-81-j*4.56f;
    if(age<0)continue;
    float a=2.4f*j;
    Passage start(f-max(age-4,0.f));
    V p=start.cutlery(28*cs(a),-2,19*sn(a));
    float t=pos(age-4);
    p.y-=.45f*age+.41f*sq(t);
    if(p.y<-.91f)continue;
    float r=.89f+.79f*noise(j,34);
    s.egg(p,{r,1.72f*r,r},brass,FOAM,13,9);
    if(age<5)s.stick(start.cutlery(28*cs(a),-1,19*sn(a)),p,r*.57f,brass,FOAM);
   }
 }
 // Integrate emitted material in half-frame steps. The spoon advects nearby
 // sheets, the bowl keeps its circulation. Curdled folds are lifted with the
 // scoop. Removing that lock lets the same flow continue around the handle.
 V flow(float born,int j,float limit){
   V p=Passage::pour(born);
   float seed=noise(j,ical(j)),w=tau*seed+born*.11f;
   p+=V(3.9f*cs(w),-.32f,3.9f*sn(w));
   float d=noise(j,43);
   for(float t=born;t<limit;t+=.5f){
      float dt=min(.5f,limit-t);
      Passage a(t),b(t+dt);
      V imp=b.bowl-a.bowl;
      V scoop=a.bowl-p;
      float close=g(distXZ(p,a.bowl),0,39);
      float stir=(1-S(72,99,t));
      float drift=.041f+.007f*sn(.18f*t+1.9f*d);
      V driftV={-p.z*drift,p.y,p.x*drift};
      V eddy={.61f*sn(.12f*p.z+.13f*t+6*d),0,.62f*cs(.144f*p.x-.071f*t+7*seed)};
      float capture=S(21,70,t)*stir;
      V velocity=driftV*(.89f-.56f*capture)+eddy+V(scoop.x,0,scoop.z)*(.033f*capture*(.51f+.49f*close));
      p+=imp*(close*(.46f+.43f*capture)*stir*(1-.76f*S(56,77,t)))+velocity*dt;
      float radius=distXZ(p,{});
      if(radius>79){p.x*=79/radius;p.z*=79/radius;}
      p.y=-1.8f-(5+7*d)*S(0,13,t-born)+3.7f*sn(.14f*t+.33f*born+4*seed);
   }
   return p;
 }
 static int ical(int i){return i*7+29;}
 V lift(V p,float born,int j,float u,float age){
   float setSpace=(s.control?0:S(5,21,age));
   V local=(f<76?current.cutlery:catchPose.cutlery).inverse(p);
   float q=sqrt(sq(local.x/29.f)+sq(local.z/21.f));
   float bind=(1-S(1.12f,2.16f,q))*setSpace;
   float catchUp=S(57,83,f);
   float feather=.5f+.5f*sn(.391f*born+3*j+u*4);
   float upper=(8+14*noise(j,61)+6.8f*feather)*S(1.42f,.14f,q);
   float bowl=-11.4f*pos(1-q*q);
   // Fold the loose overhang around the rim. The unattached end trails back
   // into the liquid, while the middle lifts off the bottom of the spoon.
   V stuck=local;
   stuck.y=bowl+(upper+4.41f*sn(.27f*born+.82f*j)+3.28f*u+2.7f*fnoise(.14f*born+j,u*2.1f))*(.53f+.59f*current.lift);
   stuck.y+=current.lift*(1.76f*sn(.27f*born+.11f*f+j)+1.29f*sn(.17f*f+local.z*.23f));
   stuck.x+=current.lift*(2.1f*sn(.24f*born+j+u*2)+.93f*fnoise(.54f*born+.12f*f,u+j)); 
   stuck.z+=current.lift*(.79f+2.11f*cs(.31f*born+1.23f*j+u));
   stuck.x-=current.lift*S(111,143,f)*(1.12f+2.8f*S(0,16,stuck.y));
   if(q<.976f)stuck.y=max(bowl+.61f,stuck.y);
   if(q>1)stuck.y-=pos(q-1)*24;
   stuck.x*=1-.14f*current.lift*S(.68f,1.36f,q);
   stuck.z*=1-.18f*current.lift*S(.68f,1.36f,q);
   V folded=current.cutlery(stuck);
   V locked=mix(p,folded,bind*catchUp);
   return locked;
 }
 void ribbons(){
  Stage mesh(s.w,s.h,1,f/143.f,'c');
  const int lanes=22;
  int count=0,collected=0;V sum;
  for(int j=0;j<lanes;j++){
    float first=-18+noise(j,82),last=min(f,67.f),t=s.control?f:min(f,76.f);
    int steps=std::max(1,int(ceilf((last-first)/.73f)));
    vector<V> spine(steps+1);
    for(int i=0;i<=steps;i++){
      float born=min(first+.73f*i,last);
      spine[i]=flow(born,j,t);
      if(distXZ(spine[i],catchPose.bowl)<25)collected++;sum+=spine[i];count++;
    }
    mesh.grid(9,steps*2,EGG,[&](float u,float v){
       float id=v*steps;
       int i=min(steps-1,int(id));
       float born=mix(first+.73f*i,min(first+.73f*(i+1),last),id-i),age=t-born;
       V core=spline(spine[max(i-1,0)],spine[i],spine[i+1],spine[min(steps,i+2)],id-i);
       float set=S(1,17,age),a=noise(j,89)*tau+born*.109f+.7f*sn(born*.32f+.13f*t);
       float x=u*2-1,twist=sn(.41f*born+1.33f*j);
       float w=(1.1f+set*(2.8f+3.1f*noise(j,82)))*(.79f+.22f*twist+.18f*fnoise(born*.97f,j));
       float fringe=1+.24f*fnoise(.65f*born,j+u)*high(x);
       V p=core+V(cs(a),.6f*twist,sn(a))*(x*w*fringe);
       p.y+=set*(2.3f*sn(6*u+.42f*born+.38f*j)+1.45f*cs(.83f*born+4*j)+1.26f*sq(x));
       p.y=min(p.y,-.36f+level(p));
       p=lift(p,born,j,x,age);
       float pigment=.54f+.43f*noise(j,61)+.14f*sn(.61f*born+u*5);
       float weight=(.32f+.68f*S(0,7,age))*S(1,.71f,abs(x))*(.64f+.36f*twist);
       float lace=S(.51f,.94f,fnoise(born*.53f,u*6+j));
       return Point(p,V(pigment,weight*(1-lace),set),u,born);
    });
  }
  if(getenv("BROTH_TRACE"))fprintf(stderr,"f %.0f caught %d/%d at %.1f %.1f vs %.1f %.1f\n",f,collected,count,sum.x/count,sum.z/count,current.bowl.x,current.bowl.z);
  Scatter light(mesh.verts);
  vector<Pool::Sheet> shades;shades.reserve(mesh.verts.size());
  for(auto &a:mesh.verts){
    V p=a.p,n=a.n,v=unit(s.cam.f.p-p);
    if(dot(n,v)<0)n=-n;
    float depth=p.y-level(p);
    V d=unit(V(-.43f,.78f,-.59f));
    float forward=sat(.49f+.51f*dot(n,d));
    float edge=1-sat(dot(n,v));
    float hot=.11f+.63f*forward+.49f*edge;
    V yolk=mix(V(1.42f,.27f,.017f),V(1.49f,1.18f,.58f),sat(a.c.x*a.c.z));
    float abs=expf(-.041f*pos(-depth));
    V color=yolk*(V(1,.81f,.49f)*hot+V(.49f,.35f,.27f)*sat(n.y+.41f));
    color=color*V(.37f+.63f*abs,abs,abs*abs)+V(.095f,.014f,.004f)*(1-abs);
    color+=K*(.57f*p16(sat(dot(v,reflect(d,n))))+.17f*high(edge));
    float scatter=light.field(p+d*1.49f);
    color=color*mix(V(.48f,.29f,.14f),V(1.12f,1.09f,1.09f),scatter);
    color+=V(1.87f,1.34f,.63f)*(.32f*scatter*high(edge));
    float tau=(.049f+.307f*a.c.z)*a.c.y/max(.27f,sat(dot(n,v)));
    shades.push_back({p,color,tau,depth});
  }
  path.integrate(shades,mesh.tri);
 }
 V shade(Surface a,int x,int y){
   V n=a.n,p=a.p,v=a.view,d=unit(s.light.f.p-p);
   float l=dot(n,d),sh=s.visible(p,n,l);
   float depth=pos(-p.y);
   float fr=high(1-sat(dot(n,v)));
   if(a.mat==BOWL){
     float r=distXZ(p,{}),q=atan2f(p.x,p.z);
     float wave=.54f*sn(71*q+sin(p.y*.76f)*1.9f)+.25f*cs(37*q-.54f*p.y);
     a.c=mix(porcelain,rgb(0x5e9a88),S(.19f,.49f,wave)*.61f);
     float g=.16f+.79f*S(-27,1,p.y);
     return s.shade(a,x,y,.76f,.12f,.097f)*g+V(.049f,.013f,.004f)*(1-g);
   }
   if(a.mat==STEEL||a.mat==METAL){
     float brushed=fnoise(.39f*a.u,5.61f*a.v);
     V c=softbox(n,v,a.c,.039f,brushed);
     V r=reflect(v,n);
     float egg=g(p.x-current.bowl.x,0,31)*g(p.z-current.bowl.z,0,26);
     c=mix(c,albedo(a.c)*V(.27f,.124f,.011f),.42f*sat(-r.y+.41f));
     float cover=egg*current.lift*(s.control?0:1);
     return c*(.67f+.33f*sh)*(1-.77f*cover)+V(.16f,.047f,.002f)*cover;
   }
   if(a.mat==STOCK){
     V r=reflect(v,n);
     float glaze=g(r.z,-.71f,.052f)*g(a.u,-.57f,.25f);
     float deep=sat(1-sq(a.u)-sq(a.v));
     float shadow=1-.72f*(s.control?0:1)*g(a.u,.12f,.78f)*g(a.v,-.12f,.72f);
     return mix(V(.44f,.196f,.034f),V(.233f,.075f,.007f),deep)*shadow+K*(.19f*glaze);
   }
   if(a.mat==FOAM){
     V refl=reflect(v,n);
     return V(.14f,.041f,.004f)+V(.47f,.24f,.03f)*fr+warm*g(refl.x,-.43f,.147f)*.51f+V(1.8f,1.53f,.74f)*p16(sat(dot(refl,d)))+cool*p8(sat(refl.x));
   }
   if(a.mat==EGG)return s.shade(a,x,y,.87f,.31f,.144f)+V(.36f,.117f,.001f)+warm*.46f*fr;
   if(a.mat==WOOD){
     a.c*=1+.37f*fnoise(p.x*1.66f,p.z*.041f)+.17f*fbm(p.x*.19f,p.z*.041f);
     return s.shade(a,x,y,.54f,.11f,.041f)*.21f;
   }
   return s.shade(a,x,y,.77f,.17f,.15f);
 }
 void liquid(){
   int w=s.w,h=s.h;
   V origin=path.camera.f.p;
   vector<V> layer(s.color);
   for(int i=0;i<w*h;i++){
     float z=s.z[i];if(z<=0)continue;
     float y=origin.y+path.camera.f.dir(V((i%w+.5f-w*.5f)/path.camera.lens,(h*.5f-i/w-.5f)/path.camera.lens,-1)).y/z;
     float depth=pos(-y),tau=expf(-depth*.067f);
     V base=layer[i]*V(sqrt(tau),tau*.84f+.16f,tau*tau*.91f+.09f);
     layer[i]=path.wet[i].over(base+V(.041f,.009f,.001f)*(1-tau));
   }
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=y*w+x;
     V ray=path.camera.f.dir(V((x+.5f-w*.5f)/path.camera.lens,(h*.5f-y-.5f)/path.camera.lens,-1));
     float d=-origin.y/ray.y;
     V p=origin+ray*d;
     if(distXZ(p,{})>89||s.z[i]*d>1.04f){
       s.color[i]=path.dry[i].over(s.color[i]);
       s.z[i]=max(s.z[i],path.depth[i]);continue;
     }
     float wave=level(p);d=(wave-origin.y)/ray.y;p=origin+ray*d;
     float r=distXZ(p,{});
     if(r>86.1f||s.z[i]*d>=1){
       s.color[i]=path.dry[i].over(s.color[i]);s.z[i]=max(s.z[i],path.depth[i]);continue;
     }
     float wx=level(p+X*.34f)-level(p-X*.34f),wz=level(p+Z*.34f)-level(p-Z*.34f);
     V n=unit(V(-wx,.91f,-wz)),v=unit(-ray),rfl=reflect(v,n);
     float bend=sat((1/max(.0001f,max(s.z[i],path.depth[i]))-d)/21);
     V through=sample(layer,w,h,x+n.x*w*.021f*bend,y-n.z*w*.019f*bend);
     V soup=mix(through,V(.074f,.019f,.001f),.13f+.08f*g(r,74,11));
     float light=p32(sat(dot(rfl,unit(V(-.41f,.67f,-.76f)))));
     float strip=g(rfl.z,-.61f,.088f)*g(rfl.x,.16f,.67f);
     float white=p64(sat(dot(rfl,unit(V(.69f,.62f,-.69f)))));
     float oil=fbm(p.x*.15f,p.z*.15f+.011f*f);
     float fres=high(1-sat(dot(n,v)));
     float mark=1-.59f*current.lift*g(p.x,32,34)*g(p.z,27,28);
     V shine=V(1,.77f,.41f)*(.23f*light+.079f*strip)+cool*(white*.62f+.047f*fres);
     soup=soup*mark+shine*sat(.7f+.31f*oil);
     s.color[i]=path.dry[i].over(soup);
     s.z[i]=max(1/d,path.depth[i]);
   }
 }
 void execute(){
   setting();spoon();garnishes();stream();
   s.shadows(1088,{-233,241,-163},{0,4,0},1.61f);
   s.bias=.17f;s.penumbra=4.1f;s.key={2.32f,1.72f,1.06f};s.sky={.26f,.26f,.27f};
   s.rim={.31f,.57f,.83f};s.rimDir=unit(V(.73f,.43f,-.61f));s.ao=.61f;
   s.shoot([&](Surface a,int x,int y){return shade(a,x,y);});
   ribbons();liquid();
   float lift=current.lift;
   s.focus=len(s.cam.f.p-current.bowl)-2-6*lift;
   s.keep=24;s.aperture=89;s.maxdisc=24;s.focusPull();
   s.bloom=.066f;s.exposure=.93f;s.contrast=1.093f;s.falloff=.77f;s.grain=1.04f;
   s.print();
 }
};
}
inline void infusionShot(Lens&s){
 float t=S(0,143,s.f),lift=S(76,122,s.f);
 V eye={-29+59*t,221-65*lift,183+65*lift};
 s.camera(eye,V(-5+16*lift,4+39*lift,-2+13*lift),52+9*lift);
 kitchen::infusion::RibbonPot(s).execute();
}
