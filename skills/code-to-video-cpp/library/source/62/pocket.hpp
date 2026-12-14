#pragma once
#include "kitchen.hpp"
namespace kitchen::pocket {
// A pressure pulse crosses the dough at the seams. The volume removed
// under the jaw goes first to one neighbour. The air spaces unite as
// strain exceeds a local threshold, yielding a much larger laminar pocket.
struct Cell{
 V p;float r,h,bursted,drive,filling;
};
struct Membrane{
 vector<Cell> c;
 float f,squeeze,touch,rolloff,inflated,merged;
 V mark={-23,16};
 Membrane(Lens&s):f(s.f){
   squeeze=window(24,41,47,61,f);
   touch=S(0,24,f);rolloff=S(47,73,f);
   c.push_back({mark,21,16,999,0,16});
   c.push_back({{10,7},23,12,999,0,12});
   for(int j=-4;j<=4;j++)for(int i=-4;i<=4;i++){
     V p={i*23+11.5f*(j%2)+4*randpm(i,j,7),j*20.9f+4*randpm(i,j,3)};
     if(sq(p.x/86)+sq(p.y/74)>1||len(p-mark)<25||len(p-c[1].p)<24)continue;
     float h=2.7f+9.4f*sq(noise(i,j,21));
     c.push_back({p,11.1f+5.7f*noise(i,j,91),h,999,0,h});
   }
   vector<vector<int>> neighbours(c.size());
   for(int i=0;i<c.size();i++)for(int j=0;j<c.size();j++)if(i!=j&&len(c[j].p-c[i].p)<36.6f)neighbours[i].push_back(j);
   if(!s.control){
     float previous=0;
     for(int t=0;t<=f;t++){
       float cl=window(24,41,47,61,t);
       if(cl>.21f&&c[1].bursted>t){c[0].bursted=c[1].bursted=t;}
       // Conserved initial charge, normalised by the receiving area.
       if(c[1].bursted<=t){
         c[1].drive+=pos(cl-previous)*c[0].h*sq(c[0].r/c[1].r);
         c[1].filling=c[1].h+c[1].drive;
         c[0].filling=c[0].h*(1-.89f*cl);
       }
       previous=cl;
       vector<float> flux(c.size(),0);
       for(int i=0;i<c.size();i++)if(t>=c[i].bursted){
         float hot=pos(c[i].drive)+.52f*pos(t-c[i].bursted);
         float stress=S(1,10,t-c[i].bursted)*hot/c[i].r;
         for(int j:neighbours[i])if(c[j].bursted>t){
           float d=len(c[j].p-c[i].p);
           float seam=(.35f+.29f*noise(i,j))*(.78f+d*.008f);
           if(stress>seam){c[j].bursted=t+1;flux[j]+=min(5.f,hot*.35f);}
         }
       }
       for(int i=0;i<c.size();i++)if(i!=1)c[i].drive+=flux[i];
     }
   }
   float sum=0,wet=0;
   for(int i=0;i<c.size();i++){
     auto &q=c[i];
     float a=S(0,22,f-q.bursted);
     if(i>1)q.filling=q.h+q.drive*window(0,9,17,38,f-q.bursted);
     if(i==0)q.filling=q.h*(1-.921f*squeeze);
     sum+=q.r*q.r;
     wet+=q.r*q.r*a;
   }
   merged=wet/sum;
   inflated=S(.041f,.96f,merged)*S(48,103,f);
   inflated*=1+.087f*g(f,108,7)-.043f*g(f,123,9)+.011f*sn(.16f*f);
   if(getenv("PRESSURE_TRACE"))fprintf(stderr,"f %.0f cells %zu squeeze %.2f adjacent %.2f joined %.3f dome %.2f\n",f,c.size(),squeeze,c[1].filling,merged,inflated);
 }
 float boundary(float a)const{
   return 1+.019f*sn(3*a+.7f)+.012f*sn(7*a)+.014f*cs(11*a)+.009f*cs(19*a+.7f)+.0081f*fbm(8*sn(a),8*cs(a));
 }
 struct Spot{float y,brown,join;};
 Spot shape(float x,float z)const{
   float edge=sqrt(sq(x/92)+sq(z/78))/boundary(atan2f(z/78,x/92));
   float rough=fbm(x*.16f,z*.16f);
   float wrinkle=fnoise(.31f*x,.33f*z);
   V p={x+1.71f*fnoise(.12f*x,.12f*z),z+1.71f*fnoise(.116f*z,.093f*x)};
   int j=0,l=1;float d=1e6,e=1e6;
   for(int i=0;i<c.size();i++){
     V u=p-c[i].p;
     float q=dot(u,u)/sq(c[i].r);
     if(q<d){e=d;l=j;d=q;j=i;}
     else if(q<e){e=q;l=i;}
   }
   float gap=e-d;
   float seam=S(-.04f,.77f,gap);
   float cap=sqrt(pos(1-d*.67f))*S(1.61f,.035f,d)*(.61f+.39f*seam);
   float nearJoin=S(3,28,f-c[j].bursted);
   float both=S(3,28,f-max(c[j].bursted,c[l].bursted));
   float join=mix(both,nearJoin,seam);
   float bump=cap*c[j].filling*(.911f+.12f*S(0,37,f)+.034f*sn(f*.11f+.71f*j));
   float bubble=.55f*rough+.44f*wrinkle+.16f*sn(.98f*x+.37f*z+rough);
   float rim=g(edge,.925f,.061f)*(1.71f+.91f*fnoise(x*.11f,z*.11f));
   float broad=pos(1-edge*edge);
   float h=3.39f+rim+.42f*rough;
   float crown=57*inflated*pos(cs(1.36f*edge)-cs(1.36f))/(1-cs(1.36f));
   float escape=S(32,83,f)*join;
   h+=S(1,.882f,edge)*(bump*(1-.963f*escape)+bubble*(1-.48f*escape))+crown*(.31f+.69f*join);
   h+=escape*S(1,.73f,edge)*3.21f*fbm(x*.032f+.71f,z*.019f);
   float indent=g(x,mark.x,18)*g(z,mark.y,14)*squeeze;
   h=mix(h,min(h,4.72f+1.42f*(1-indent)),indent);
   // Brown faces record a first side-down bake. The inversion maps the
   // contact patches back onto the same material coordinates after turning.
   float speck=fbm(.23f*x,.24f*z);
   float prior=cap*(.68f+.55f*noise(j))+.17f*rough+.19f*wrinkle+.037f*rim+.107f*speck;
   prior=max(prior,.62f*S(.46f,1.43f,speck)+.19f*rough+.13f*wrinkle+.081f*rim);
   float score=(S(.29f,.96f,prior)+.5f*S(.09f,.94f,prior))*(1-.47f*S(.78f,.98f,edge));
   return {max(2.74f,h),score,join};
 }
 // Bow radial material lines into the cap instead of drawing the last
 // annulus vertically. The edge stays clamped to its baked footprint.
 V material(float x,float z,float y)const{
   float r=sqrt(sq(x/92)+sq(z/78))/boundary(atan2f(z/78,x/92));
   float q=mix(1.f,sn(1.36f*r)/(max(r,.0001f)*sn(1.36f)),.94f*inflated);
   return V(x*q,y,z*q);
 }
 V point(float x,float z)const{return material(x,z,shape(x,z).y);}
};
struct Tawa:Counter{
 Membrane m;
 Tawa(Lens& s):Counter(s),m(s){}
 void puff(){
  auto coord=[&](float u,float v){
    // Square to disc map keeps triangles approximately uniform at centre.
    float a=2*u-1,b=2*v-1;
    float x=a*sqrt(1-.5f*b*b),z=b*sqrt(1-.5f*a*a);
    float r=m.boundary(atan2f(z,x));
    return V(92*r*x,78*r*z);
  };
  s.grid(207,189,LOAF,[&](float u,float v){
   V q=coord(u,v);auto a=m.shape(q.x,q.y);
   return Point(m.material(q.x,q.y,a.y),V(a.brown,a.join,1),q.x,q.y);
  });
  s.grid(364,11,LOAF,[&](float u,float v){
    float a=tau*u,r=m.boundary(a);
    V p=m.point(92*r*cs(a),78*r*sn(a));
    p.y=mix(p.y,.021f,v);
    p.x+=1.76f*cs(a)*sn(v*pi);p.z+=1.76f*sn(a)*sn(v*pi);
    return Point(p,V(.43f*S(.32f,1,v),0,0),p.x+cs(a)*v*4,p.z+sn(a)*v*4);
  },true);
  // Nigella and coarse salt stick to the material, not the moving image.
  for(int j=0;j<237;j++){
    float a=noise(j,39)*tau,r=.93f*sqrt(noise(j,51));
    float x=92*cs(a)*r,z=78*sn(a)*r;
    V p=m.point(x,z),t=unit(m.point(x+.24f,z)-m.point(x-.24f,z)),b=unit(m.point(x,z+.24f)-m.point(x,z-.24f));
    V n=unit(cross(b,t));float ang=noise(j,33)*pi;
    V u=unit(t*cs(ang)+b*sn(ang)),v=unit(cross(n,u));
    float size=.39f+.74f*noise(j,21);
    bool dark=noise(j,71)<.59f;
    V col=dark?rgb(0x281514):rgb(0xffda96);
    s.grid(8,7,SEED,[&](float h,float k){
     float w=.71f*sqrt(pos(sn(k*pi)))*(1.15f-.42f*k);
     V q=n*(.24f+.56f*w*sn(tau*h))+v*w*cs(tau*h)+u*((k-.5f)*3.2f);
     return Point(p+q*size,col,h,k);
    },true);
  }
 }
 void tongs(){
   float take=m.touch,exit=m.rolloff;
   float x=m.mark.x-34*sq(1-take)-61*exit,z=m.mark.y-5*(1-take)+4*exit;
   float h=m.point(x,z).y+.41f+83*(1-take)+85*exit;
   V tip={x,h,z};
   float gap=5+14*(1-m.squeeze)+11*exit;
   for(float d:{0.f,1.f}){
    auto spine=[&](float u){return tip+V(-184*u,86*u+56*u*u+gap*d*(1-u),-28*u+6*d);};
    s.grid(38,43,STEEL,[&](float u,float v){
      float a=u*tau;
      float r=(3.7f+5.4f*g(v,.069f,.097f))*(.95f+.077f*cs(103*v)*S(.23f,.12f,v))*sqrt(S(0,.038f,v));
      V p=spine(v)+Z*(r*cs(a))+Y*(1.28f*sn(a)+2.61f*sq(cs(a))+.97f*cs(a)*sn(6*v));
      p.y-=1.87f*g(v,.044f,.041f)*(1-d);
      return Point(p,steel,v*187,a*5);
    },true);
    for(int j=0;j<5;j++){
      float t=.038f+.017f*j;
      s.arc(spine(t)+V(0,1.98f,-6),spine(t)+V(0,3,-2),spine(t)+V(0,3,2),spine(t)+V(0,1.98f,6),.49f,brass,METAL,8,5);
    }
   }
 }
 void oven(){
  drum({},116,10,soot,SLATE,155);
  hoop({0,-3,0},116,2,soot,SLATE,131);
  hoop({0,-.72f,0},116,.62f,rgb(0x7d5134),METAL,131);
  for(float d:{-1.f,1.f}){
    V p=V(d*83,-2,-78);
    s.arc(p,p+V(d*8,52,-28),p+V(d*78,49,29),p+V(d*33,-2,56),4.19f,brass,METAL,32,13);
    s.arc(p,p+V(d*8,50,-29),p+V(d*78,47,28),p+V(d*33,-2,56),4.26f,soot,STEEL,32,13);
    for(int j=0;j<2;j++)s.egg(p+V((4+j*5)*d,1,8+5.f*j),{2,1.8f,2},steel,METAL,14,6);
  }
  hoop({0,-12,0},117,1.71f,brass,METAL,133);
  drum({0,-13,0},121,63,soot,STEEL);
  for(int j=0;j<72;j++){
    float a=tau*j/72;
    V p={121*cs(a),-17,121*sn(a)};
    float h=(8+7*sq(noise(j,8)))*(1+.18f*sn(.34f*f+4*j));
    s.tube(14,9,FLAME,rgb(0xf9ad56),[&](float u){return p+V(4.9f*sn(a+.33f*f)*u,h*u,5.51f*cs(a+4*u)*u);},[](float u){return 6.71f*sqrt(pos(sn(pi*sqrt(u))));});
    s.egg(p,{4,4,4},rgb(0xf9ad56),FLAME,8,5);
  }
  s.block({0,51,-313},{591,271,22},rgb(0x352431),WALL);
  for(int j=-7;j<=7;j++){
    V p={61.f*j,72+29*randpm(j),-261+34*noise(j,29)};
    s.block(p,{27,117,7},j%2?rgb(0x231a24):rgb(0x532927),ARCH);
    s.stick(p-X*19-Y*64+Z*13,p-X*19+Y*44+Z*13,2.31f,brass,METAL,8);
    for(int k=0;k<3;k++)s.egg(p+V(-13+12.f*k,6+21*randpm(j,k),17),{3,5,3},brass,LAMP,8,5);
  }
 }
 V shade(Surface a,int x,int y){
  V p=a.p,n=a.n,v=a.view;
  if(a.mat==FLAME){
    float k=S(-16,5,p.y);
    return mix(V(.037f,.24f,.87f),V(3.1f,.49f,.052f),k)*(.29f+.69f*S(-19,-1,p.y));
  }
  if(a.mat==LAMP)return V(3.4f,.71f,.24f);
  V d=unit(s.light.f.p-p);float l=dot(n,d),fr=high(1-sat(dot(v,n)));
  float sh=s.visible(p,n,l);
  float r=sqrt(p.x*p.x+p.z*p.z);
  if(a.mat==STEEL||a.mat==METAL){
    float marks=fnoise(a.u*.18f,a.v*9.7f)+.29f*fnoise(a.u*1.2f,a.v*14);
    V c=softbox(n,v,a.c,.037f,marks);
    float spec=sq(sat(dot(reflect(v,n),unit(V(.65f,.62f,-.52f)))));
    return c*(.46f+.54f*sh)+warm*(.24f*sat(-n.y)+.14f*fr)+cool*(.061f+.63f*spec+.073f*marks);
  }
  if(a.mat==SLATE){
    float coarse=fbm(p.x*.54f,p.z*.54f);
    float ring=sin(5.71f*r+.5f*coarse);
    float ao=.17f+.83f*S(77,104,r);
    float k=.69f+.34f*coarse+.093f*ring;
    V c=V(.023f,.014f,.021f)*k+cool*(.29f*p32(sat(dot(v,reflect(d,n))))*k);
    return c*(.16f+.84f*sh)*ao+V(.079f,.018f,.007f)*S(90,114,r);
  }
  if(a.mat==LOAF){
    float u=a.u,t=a.v;
    float dough=fbm(u*.094f,t*.091f),crumb=fbm(.88f*u,.92f*t);
    float dust=fnoise(u*3.51f,t*3.71f);
    float dark=a.c.x+.241f*dough+.31f*crumb+.213f*dust;
    float burn=S(.87f,1.61f,dark);
    V c=mix(rgb(0xffe4aa),rgb(0xd87b31),S(-.041f,.936f,dark));
    c=mix(c,rgb(0x633619),burn);
    c=mix(c,rgb(0x221112),S(1.38f,1.81f,dark));
    c=mix(c,rgb(0xffedc8),S(.67f,1.32f,crumb+.43f*dust)*.48f);
    c*=.918f+.046f*dough+.084f*dust+.034f*crumb;
    n=unit(n+V(.126f*crumb,.034f*dough,.134f*dust));
    float ao=s.obscurance(p,n,x,y);
    V rim=warm*(sq(sat(dot(n,unit(V(1,.59f,-.67f)))))*.86f);
    float subsurface=sat((dot(n,d)+.34f)/1.34f);
    V illumination=V(.16f,.129f,.136f)*ao+V(.51f,.26f,.104f)*sat(.43f-.57f*n.y)+rim+warm*(sh*1.96f*subsurface);
    float grease=sat(.23f+.54f*dough+.17f*crumb)*(1-burn);
    float spec=p16(sat(dot(v,reflect(d,n))));
    return albedo(c)*illumination*ao+warm*(sh*grease*(.24f*spec+.13f*fr))+rim*(.17f*fr);
  }
  return s.shade(a,x,y,.44f,.15f,.047f);
 }
 void execute(){
   float t=f/143,unfold=S(44,106,f);
   float angle=-.26f+.72f*S(0,143,f);
   float power=331+49*unfold;
   V eye={power*sn(angle),202-75*unfold,power*cs(angle)};
   V aim={-6+9*unfold,8+20*unfold,8-9*unfold};
   s.camera(eye,aim,68-6*unfold);
   s.focus=len(eye-aim)-19-21*unfold;
   s.aperture=72;s.keep=27;s.maxdisc=28;
   s.shadows(1152,{-194,284,-166},{0,0,0},1.32f);
   s.bias=.21f;s.penumbra=5.3f;s.ao=.64f;
   oven();puff();tongs();
   s.shoot([&](Surface p,int x,int y){return shade(p,x,y);},[&](int,int){return V(.011f,.009f,.016f);});
   s.focusPull();
   // The moving refractive layer is confined to the hot air behind the pan.
   vector<V> copy=s.color;
   for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
     int i=y*s.w+x;
     float behind=S(398,542,1/max(.0001f,s.z[i]));
     if(behind<.03f)continue;
     float plume=fnoise(12.f*x/s.w,.024f*y+.116f*f)+.41f*fnoise(.041f*x,.067f*y+.23f*f);
     float bend=(s.w/1024.f)*behind*plume*4.21f;
     s.color[i]=sample(copy,s.w,s.h,x+bend,y+.43f*bend);
   }
   s.exposure=.91f;s.bloom=.071f;s.contrast=1.085f;s.grain=1.23f;s.falloff=.87f;
   s.print();
 }
};
}
inline void pocketShot(Lens&s){kitchen::pocket::Tawa(s).execute();}
