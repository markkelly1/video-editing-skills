// TEA BREAK. Every phosphor line is a coordinate curve of a depth-tested solid.
// The stream is a history of parcels launched from the moving spout.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <vector>
#include <array>
using namespace std;
constexpr double pi=3.14159265359;
double sq(double x){return x*x;}
double sat(double t){return clamp(t,0.,1.);}
double step(double a,double b,double t){t=sat((t-a)/(b-a));return t*t*(3.-2.*t);}
struct V{
 double x=0,y=0,z=0;
 V operator+(V q)const{return{x+q.x,y+q.y,z+q.z};}
 V operator-(V q)const{return{x-q.x,y-q.y,z-q.z};}
 V operator*(double t)const{return{x*t,y*t,z*t};}
};
double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V unit(V a){return a*(1./sqrt(max(1.e-10,dot(a,a))));}
V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V ry(V p,double t){return{cos(t)*p.x+sin(t)*p.z,p.y,-sin(t)*p.x+cos(t)*p.z};}
V rz(V p,double t){return{cos(t)*p.x-sin(t)*p.y,sin(t)*p.x+cos(t)*p.y,p.z};}
V mix(V a,V b,double f){return a+(b-a)*f;}
V bez(V a,V b,V c,V d,double t){return a*pow(1-t,3)+b*(3*t*sq(1-t))+c*(3*t*t*(1-t))+d*(t*t*t);}
V ring(double u){return{cos(2*pi*u),0,sin(2*pi*u)};}
struct Pose{
 double angle,yaw;
 V centre;
 V operator()(V v)const{return centre+ry(rz(v,angle),yaw);}
};
Pose kettle(double t){
 double tilt=step(.62,2.05,t)-step(3.79,5.17,t);
 double lift=step(.08,1.58,t)-step(4.28,5.88,t);
 return {-(.597+.076*step(1.82,3.73,t))*tilt+.018*sin(2.87*t)*lift,.06*sin(1.45*t),
  {-1.28+.60*lift,-.765+1.62*lift+.029*sin(2.12*t)*lift,0}};
}
constexpr V lip={2.31,.71,0};
constexpr V cup={2.66,-.71,0};
constexpr double fillStart=1.98,fillEnd=4.78;
double teaLevel(double t){return -1.69+.852*step(fillStart,fillEnd,t);}
double power(double t){return step(1.54,1.83,t)-step(3.89,4.16,t);}
V parcel(double t,double age){
 double birth=t-age;
 V start=kettle(birth)(lip);
 V target=cup+V{.025*cos(4*birth),teaLevel(birth+.53)-cup.y,.015*sin(3.71*birth)};
 double flight=sqrt((start.y-target.y+.01)/5.9);
 double k=age/flight;
 return mix(start,target,k)+V{0,5.9*flight*flight*k*(1-k),0};
}
struct Film{
 int W,H,w,h,S;
 double scale,t,yaw,pitch;
 struct Sample{float z,val;unsigned char hot;};
 struct Point{V p;double u,v;};
 vector<Sample> screen;
 Film(int W,int H):W(W),H(H){
  S=clamp(int(ceil(2300./W)),2,5);
  w=W*S;h=H*S;scale=w/9.98;
  screen.resize(w*h);
 }
 Point project(V p,double u,double v){
  double reframe=step(.12,1.70,t)-step(4.18,6.12,t);
  p=ry(p-V{.28+.47*reframe,-.535+.742*reframe,0},yaw);
  p={p.x,p.y*cos(pitch)-p.z*sin(pitch),p.z*cos(pitch)+p.y*sin(pitch)};
  double k=scale*19/(19-p.z);
  return {{w*.5+k*p.x,h*.5-k*p.y,p.z},u,v};
 }
 // Analytic distance to grid lines on each visible patch. There are no
 // construction diagonals in the print, even around a tight reverse curve.
 void tri(Point A,Point B,Point C,bool hot,double weight){
  V a=A.p,b=B.p,c=C.p;
  double det=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
  if(abs(det)<1.e-8)return;
  double ax=(c.y-a.y)/det,ay=(a.x-c.x)/det,bx=(a.y-b.y)/det,by=(b.x-a.x)/det;
  double u1=B.u-A.u,u2=C.u-A.u,v1=B.v-A.v,v2=C.v-A.v;
  double du=1./max(1.e-9,hypot(ax*u1+bx*u2,ay*u1+by*u2));
  double dv=1./max(1.e-9,hypot(ax*v1+bx*v2,ay*v1+by*v2));
  double wu=sat(du/(4.9*scale/107)),wv=sat(dv/(4.9*scale/107));
  double width=weight*scale/107.;
  int x0=max(0,int(floor(min({a.x,b.x,c.x})))),x1=min(w-1,int(ceil(max({a.x,b.x,c.x}))));
  int y0=max(0,int(floor(min({a.y,b.y,c.y})))),y1=min(h-1,int(ceil(max({a.y,b.y,c.y}))));
  for(int y=y0;y<=y1;y++){
   double r=(x0+.5-a.x)*ax+(y+.5-a.y)*ay,s=(x0+.5-a.x)*bx+(y+.5-a.y)*by;
   for(int x=x0;x<=x1;x++,r+=ax,s+=bx){
    if(r<-.00001||s<-.00001||r+s>1.00001)continue;
    double z=a.z+(b.z-a.z)*r+(c.z-a.z)*s;
    Sample& p=screen[y*w+x];
    if(z<p.z)continue;
    double u=A.u+u1*r+u2*s,v=A.v+v1*r+v2*s;
    double dx=abs(u-round(u))*du,dy=abs(v-round(v))*dv;
    double f=max(wu*sat(width+.48-dx),wv*sat(width+.48-dy));
    p={float(z),float(f),static_cast<unsigned char>(hot)};
   }
  }
 }
 template<class F>void skin(int U,int Vv,int nu,int nv,F f,bool hot=false,double weight=.70,double offset=0){
  vector<Point> last(U+1),now(U+1);
  for(int j=0;j<=Vv;j++){
   for(int i=0;i<=U;i++){
    double u=i*1./U,v=j*1./Vv;
    now[i]=project(f(u,v),u*nu,v*nv+offset);
    if(i&&j){
     tri(last[i-1],last[i],now[i],hot,weight);
     tri(last[i-1],now[i],now[i-1],hot,weight);
    }
   }
   swap(now,last);
  }
 }
 template<class F>void sweep(int count,int rings,F path,bool hot=false,double width=.70){
  skin(count*4,rings*4,count,rings,[&](double u,double v){
   auto [p,r]=path(v);
   V tangent=unit(path(min(v+.0001,1.)).first-path(max(v-.0001,0.)).first);
   V side=unit(cross(tangent,{0,0,1})),up=cross(side,tangent);
   return p+(side*cos(2*pi*u)+up*sin(2*pi*u))*r;
  },hot,width);
 }
 void hoop(Pose pose,double radius,double height,double thick,int lines,bool hot=false){
  skin(lines*4,24,lines,4,[&](double u,double v){
   return pose(ring(u)*(radius+thick*cos(2*pi*v))+V{0,height+thick*sin(2*pi*v),0});
  },hot,.58);
 }
 void teapot(){
  Pose pot=kettle(t);
  // Broad belly, turned foot, inset collar, low domed lid and finial.
  skin(96,54,24,13,[&](double u,double v){
   double a=-1.025+v*1.95;
   return pot(ring(u)*(1.47*cos(a)*(1-.09*sin(a)))+V{0,1.165*sin(a),0});
  });
  skin(80,10,20,2,[&](double u,double v){return pot(ring(u)*(.82-.052*v)+V{0,-1.098+.132*v,0});});
  hoop(pot,.81,-1.094,.032,20);
  hoop(pot,.826,.919,.047,24);
  skin(80,21,20,5,[&](double u,double v){return pot(ring(u)*(.873*(1.-v))+V{0,.94+.23*(1.-sq(1.-v)),0});});
  skin(56,20,12,5,[&](double u,double v){return pot(ring(u)*(.176*sin(pi*v))+V{0,1.28-.154*cos(pi*v),0});},true,.64);
  hoop(pot,.111,1.173,.024,14,true);
  sweep(8,15,[&](double v){
   V c=bez({-1.15,.56,0},{-2.65,1.05,0},{-2.41,-.56,0},{-1.17,-.58,0},v);
   return pair{pot(c),.115+.07*pow(2*v-1,4)};
  });
  auto nozzle=[&](double v){
   V c=bez({1.18,-.375,0},{1.93,-.23,0},{1.865,.595,0},lip,v);
   double r=.118+.245*sq(1.-v)+.04*step(.85,1.,v);
   return pair{pot(c),r};
  };
  sweep(10,12,nozzle);
  sweep(10,3,[&](double s){auto [p,r]=nozzle(.85+.15*s);return pair{p,r-.026};});
  V a=pot(lip),axis=unit(a-nozzle(.994).first);
  skin(40,16,10,4,[&](double u,double v){
   V n=unit(cross(axis,{0,0,1})),b=cross(n,axis);
   return a+(n*cos(2*pi*u)+b*sin(2*pi*u))*(.148+.018*cos(2*pi*v))+axis*(.018*sin(2*pi*v));
  },false,.55);
 }
 void vessel(){
  Pose p={0.,.18,cup};
  auto bowl=[&](double v){return .915-.38*pow(1.-v,2.55);};
  skin(88,40,22,8,[&](double u,double v){return p(ring(u)*bowl(v)+V{0,-1.13+1.13*v,0});});
  skin(88,40,22,8,[&](double u,double v){return p(ring(u)*(bowl(v)-.058)+V{0,-1.04+v*1.04,0});});
  hoop(p,.885,0,.035,22);
  hoop(p,.52,-1.135,.05,20);
  sweep(7,12,[&](double v){
   V c=bez({.87,-.15,0},{1.65,.055,0},{1.56,-.83,0},{.709,-.815,0},v);
   return pair{p(c),.072+.038*sq(2*v-1)};
  });
  double top=teaLevel(t);
  double radius=bowl(sat((top-cup.y+1.04)/1.04))-.054;
  // Ripple crests travel out from the impact. The inner wall hides the
  // liquid on the near side until it rises almost to the lip.
  skin(84,34,20,6,[&](double u,double v){
   V q=ring(u)*(radius*v);
   double dy=.056*(1-v)*(step(2.08,2.26,t)-step(4.62,5.74,t))*sin(v*14.-t*16.);
   return cup+q+V{0,top-cup.y+dy,0};
  },true,.78);
 }
 void pour(){
  double first=max(1.54,t-.7),last=min(t,4.16);
  if(first>=last)return;
  // Clip the history at the actual height of the free surface.
  for(int i=0;i<12&&parcel(t,t-first).y<teaLevel(t)-.024;i++){
   double a=first,b=last;
   for(int j=0;j<11;j++){
    double m=(a+b)*.5;
    if(parcel(t,t-m).y<teaLevel(t)-.024)a=m;else b=m;
   }
   first=b;
  }
  if(last-first<.001)return;
  skin(24,68,5,16,[&](double u,double v){
   double birth=first+(last-first)*v,age=t-birth;
   double r=(.096-.052*age)*sqrt(power(birth));
   V pos=parcel(t,age);
   V tangent=unit(parcel(t,age+.001)-parcel(t,age-.001));
   V axis=unit(cross(tangent,{0,0,1}));
   return pos+(axis*cos(2*pi*u)+cross(axis,tangent)*sin(2*pi*u))*r;
  },true,.66,t*14);
  for(int i=0;i<6;i++){
   double a=fmod(t*2.43+i*.17,1.),theta=i*2.4+t*.87;
   double gain=power(t-.55-.35*a);
   double r=.041*sin(a*pi)*gain;
   if(r<.006)continue;
   V p=V{cup.x,teaLevel(t),cup.z}+ring(theta/(2*pi))*(.05+.32*a)+V{0,.245*sin(pi*a)*gain,0};
   skin(10,7,5,3,[&](double u,double v){return p+ring(u)*(r*sin(pi*v))+V{0,r*cos(pi*v),0};},true,.67);
  }
 }
 void print(){
  // Add an uninterrupted contour on a depth break. Average supersamples
  // before the halo, so the viewer sees even strokes on moving oblique lines.
  vector<V> light(W*H);
  int gap=max(1,int(ceil(.8*scale/107.)));
  double inv=1./(S*S);
  for(int y=gap;y<h-gap;y++)for(int x=gap;x<w-gap;x++){
   int j=y*w+x;
   auto p=screen[j];
   if(p.z<-10)continue;
   double fringe=min({screen[j-gap].z,screen[j+gap].z,screen[j-w*gap].z,screen[j+w*gap].z});
   double v=max(double(p.val),step(.18,.62,p.z-fringe));
   V colour=p.hot?V{255,150,37}:V{122,255,191};
   double bright=.88+.23*sat(.35+p.z*.55);
   int i=y/S*W+x/S;
   light[i]=light[i]+colour*(inv*(.012+bright*v));
  }
  vector<V> glow=light,tmp(W*H);
  for(int pass=0;pass<3;pass++){
   int a=max(1,int((pass==0?2:6)*W/1024.));
   for(int y=0;y<H;y++){
    V v;
    for(int x=-a;x<W;x++){
     if(x+a<W)v=v+glow[y*W+x+a];
     if(x>a)v=v-glow[y*W+x-a-1];
     if(x>=0)tmp[y*W+x]=v*(1./(2*a+1));
    }
   }
   for(int x=0;x<W;x++){
    V v;
    for(int y=-a;y<H;y++){
     if(y+a<H)v=v+tmp[(y+a)*W+x];
     if(y>a)v=v-tmp[(y-a-1)*W+x];
     if(y>=0)glow[y*W+x]=v*(1./(2*a+1));
    }
   }
   if(pass==0)for(int i=0;i<W*H;i++)light[i]=light[i]+glow[i]*.19;
  }
  vector<unsigned char> rgb(W*H*3);
  for(int i=0;i<W*H;i++){
   V c=V{3,10,15}+light[i]*1.05+glow[i]*.37;
   rgb[3*i]=min(255.,c.x);rgb[3*i+1]=min(255.,c.y);rgb[3*i+2]=min(255.,c.z);
  }
  fwrite(rgb.data(),1,rgb.size(),stdout);
 }
 void frame(int f){
  t=(f+.5)/24.;
  yaw=-.355+.652*step(-.66,6.7,t);
  pitch=.238+.086*sin(.82*t-.48);
  fill(screen.begin(),screen.end(),Sample{-20,0,0});
  teapot();vessel();pour();print();
 }
};
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Film film(atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)film.frame(atoi(argv[4])+i);
 return ferror(stdout);
}
