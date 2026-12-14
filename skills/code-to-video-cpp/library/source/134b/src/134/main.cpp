// OUT LATE. A two-ink seacoast. The beacon, fog and birds share world space.
// X east, Y up, Z toward us. The image is printed at 512 x 288 logical dots.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <array>
#include <cmath>
using namespace std;
constexpr double pi=3.14159265359;
double sq(double t){return t*t;}
double sat(double x){return clamp(x,0.,1.);}
double step(double a,double b,double t){t=sat((t-a)/(b-a));return t*t*(3-2*t);}
double rand01(unsigned v){v^=v>>16;v*=0x7feb352d;v^=v>>15;v*=0x846ca68b;v^=v>>16;return v/4294967296.;}
struct V{
 double x,y,z;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(double t)const{return{x*t,y*t,z*t};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
};
double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V unit(V a){return a*(1./sqrt(max(1e-7,dot(a,a))));}
V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V ry(V p,double t){return{cos(t)*p.x+sin(t)*p.z,p.y,-sin(t)*p.x+cos(t)*p.z};}
V rz(V p,double t){return{cos(t)*p.x-sin(t)*p.y,sin(t)*p.x+cos(t)*p.y,p.z};}
template<typename T>T mix(T a,T b,double w){return a+(b-a)*w;}
double noise(double x,double y){
 int i=floor(x),j=floor(y);x=step(0,1,x-i);y=step(0,1,y-j);
 unsigned k=80711u*i+1999u*j;
 return mix(mix(rand01(k),rand01(k+80711),x),mix(rand01(k+1999),rand01(k+80711+1999),x),y);
}
struct Pose{
 V p;double r=0,t=0;
 V d(V v){return ry(rz(v,r),t);}
 V operator()(V v){return p+d(v);}
};
struct Beacon{
 V pos={-996,675,-4000},dir;
 double half=.030;
 void aim(double time){
  double azimuth=.251-.073*(time-3.46)-.011*pow(time-3.40,3);
  dir=unit({sin(azimuth),-.119,cos(azimuth)});
 }
 double light(V p){
  V q=p-pos;
  double h=dot(q,dir);
  if(h<45)return 0;
  double r=half*h+12;
  return step(1.08,.64,sqrt(max(0.,dot(q,q)-h*h))/r);
 }
 // Analytic ray through the cone. Clip at the first visible surface.
 double fog(V from,V ray,double far){
  V a=from-pos;
  double dd=dot(ray,dir),ad=dot(a,dir),k=half*half+1;
  double A=dot(ray,ray)-k*dd*dd;
  double B=dot(a,ray)-k*ad*dd;
  double C=dot(a,a)-k*ad*ad;
  double d=B*B-A*C;
  if(d<0||A<1.e-7)return 0;
  double l=max(0.,(-B-sqrt(d))/A),r=min(far,(-B+sqrt(d))/A);
  if(r<=l)return 0;
  double h=ad+.5*(l+r)*dd;
  if(h<=0)return 0;
  return .71*min(1.,(r-l)/(1.35*half*h+9))*exp(-h*.00017);
 }
};
struct Picture{
 static constexpr int w=1024,h=576;
 V eye={0,131,2000};
 struct Pixel{float z,value;};
 struct Point{V p;double v;};
 vector<Pixel> pix;
 Beacon lamp;
 double t;
 Picture():pix(w*h){}
 V project(V p){
  double k=2000./(2000-p.z);
  return{512+p.x*k,299-(p.y-131)*k,p.z};
 }
 V ray(double x,double y){return{(x-512)/2000.,(299-y)/2000.,-1};}
 void tri(Point A,Point B,Point C){
  V a=A.p,b=B.p,c=C.p;
  double det=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
  if(abs(det)<1e-8)return;
  int x0=max(0,(int)floor(min({a.x,b.x,c.x}))),x1=min(w-1,(int)ceil(max({a.x,b.x,c.x})));
  int y0=max(0,(int)floor(min({a.y,b.y,c.y}))),y1=min(h-1,(int)ceil(max({a.y,b.y,c.y})));
  double ux=(c.y-a.y)/det,uy=(a.x-c.x)/det,vx=(a.y-b.y)/det,vy=(b.x-a.x)/det;
  for(int y=y0;y<=y1;y++){
   double u=(x0+.5-a.x)*ux+(y+.5-a.y)*uy,v=(x0+.5-a.x)*vx+(y+.5-a.y)*vy;
   for(int x=x0;x<=x1;x++,u+=ux,v+=vx){
    if(u<-.00001||v<-.00001||u+v>1.00001)continue;
    double z=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
    Pixel& q=pix[y*w+x];
    if(z>=q.z)q={float(z),float(A.v+(B.v-A.v)*u+(C.v-A.v)*v)};
   }
  }
 }
 Point point(V p,V n,double shade){
  double value;
  if(shade<0)value=-shade;
  else{
   double key=max(0.,dot(n,V{-.53,.82,.22}));
   double light=lamp.light(p);
   double bounce=max(0.,dot(n,unit(lamp.pos-p)));
   double rim=pow(1-abs(dot(n,unit(eye-p))),3);
   value=shade*(.42+.58*key+light*(.33+1.24*bounce))+.17*rim+.052*light;
   if(shade<.11)value=shade*(.28+.66*key)+.23*rim+.07*light;
  }
  return{project(p),sat(value)};
 }
 template<class Map>void surface(int slices,int rows,Map map){
  vector<Point>A(slices+1),B(slices+1);
  for(int j=0;j<=rows;j++){
   for(int i=0;i<=slices;i++){
    B[i]=map(i*1./slices,j*1./rows);
    if(i&&j)tri(A[i-1],A[i],B[i]),tri(A[i-1],B[i],B[i-1]);
   }
   swap(A,B);
  }
 }
 void ball(Pose pose,V r,double ink,int n=34){
  surface(n,n/2,[&](double a,double b){
   double u=2*pi*a,v=pi*(b-.5);
   V p={cos(u)*cos(v),sin(v),sin(u)*cos(v)};
   V normal=unit({p.x/r.x,p.y/r.y,p.z/r.z});
   return point(pose(p*r),pose.d(normal),ink);
  });
 }
 void stick(V a,V b,double r,double R,double ink,int n=18){
  V u=unit(b-a),v=unit(cross(u,abs(u.y)>.8?V{1,0,0}:V{0,1,0})),w=cross(u,v);
  surface(n,4,[&](double s,double t){
   double a0=s*2*pi;
   V rad=v*cos(a0)+w*sin(a0);
   return point(mix(a,b,t)+rad*mix(r,R,t),rad,ink);
  });
 }
 // Each bird has its own centre of gravity. It bends its ankles, reaches
 // forward and draws its neck against its breast in a single continuous arc.
 void auk(int id,V ground,double scale,double phase){
  double a=t-phase;
  double dip=step(-.27,.17,a)-step(.63,1.39,a);
  double startle=step(-.68,-.33,a)-step(-.33,-.10,a);
  double blink=step(-.2,-.04,a)-step(.34,.53,a);
  double lag=step(-.15,.29,a)-step(.56,1.09,a);
  double turn=.16*sin(t*1.8+id*.7)+.35*startle+.34*step(.6,1.57,a);
  double breath=sin(2.55*t+id)*2;
  double bend=.13+dip*.59+.025*cos(3*t+id);
  auto pt=[&](V p){return ground+p*scale;};
  auto sz=[&](V p){return p*scale;};
  // Webbed toes and planted feet.
  ball({pt({5,-1.,7}),0,0},sz({53,1.5,35}),-.034,34);
  for(int side:{-1,1}){
   V foot=pt({-9,4.2,side*19.});
   stick(foot,pt({0,38-10*dip,side*18.}),4.2*scale,5*scale,.85);
   ball({foot,-.05,0},sz({22,4.9,11}),.90);
   for(int j=-1;j<=1;j++)stick(foot,foot+sz({-24.,-.5,9.*j}),3*scale,1.7*scale,.80,8);
  }
  V centre=pt({4-5*dip,89-17*dip+breath,0});
  Pose body={centre,bend,-.10};
  ball({body(sz({44,-42,0})),.03+.52*dip,0},sz({33,15,24}),.054);
  ball(body,sz({55,73,49}),.075,54);
  // Pale breast emerges from the black mantle.
  ball({body(sz({-20,-9,3})),bend+.04,-.08},sz({42,59,47}),.95,48);
  for(int s:{-1,1}){
   Pose shoulder={body(sz({13,4,34.*s})),bend+.44+.19*lag,-.10};
   ball(shoulder,sz({30,66,18}),.079,42);
   for(int i=0;i<4;i++){
    V start=shoulder(sz({-14.+i*8,-16.,14.*s}));
    ball({start,shoulder.r+.08*i,0},sz({6,38-2.*i,3}),.19+.047*i,16);
   }
  }
  V neck=body(sz({-8,69+7*startle-9*dip,0}));
  Pose head={neck,.01+.42*lag-.23*startle+.045*sin(3.6*t+id*2),turn+.10+.19*dip};
  ball(head,sz({52,53,45}),.06,52);
  for(int side:{-1,1}){
   ball({head(sz({-14,2,side*25.})),head.r-.08,head.t},sz({42,39,23}),1.19,52);
   V e=head(sz({-25,8,side*47.}));
   ball({e,head.r+.22,head.t},sz({11,11-8*blink,3}),-.008,26);
   if(blink<.77)ball({e+head.d(sz({-2.9,3,side*2.9})),head.r,head.t},sz({2.8,3*(1.-blink),1.5}),-1,14);
   if(blink<.44){
    V p=head(sz({-25,2,side*46.}));
    stick(p,p+head.d(sz({5,-14,-2.*side})),4*scale,.2*scale,-.015);
   }
  }
  // Compressed horn with cross-bands of colour and a curved mouth seam.
  auto bill=[&](double u,double v){
   double h=sin(v*2*pi),b=cos(v*2*pi);
   double R=pow(max(.001,1.-u*u),.78),c=-u*u*13+4;
   V q={-38-57*u,c+27*h*R,23*b*R};
   V n=unit({-u*.73,h,b});
   return point(head(sz(q)),head.d(n),u<.07?.02:u<.23?.98:u<.31?.10:u<.46?.99:u<.54?.09:u<.92?.97:.02);
  };
  surface(46,36,bill);
  for(int side:{-1,1}){
   for(int i=0;i<16;i++){
    auto lip=[&](double u){
     double r=pow(max(.001,1.-u*u),.78);
     return head(sz({-38-57*u,4-u*u*13-9*r,22.6*r*side}));
    };
    stick(lip(i/16.),lip((i+1)/16.),1.6*scale,1.6*scale,-.016,8);
   }
  }
 }
 void tower(){
  V base={-996,0,-4000};
  auto p=[&](double x,double y,double z=0){return base+V{x,y,z};};
  // A low basalt skerry and the white watchtower above it.
  for(int j=0;j<36;j++){
   double x=(rand01(j+97)-.5)*881;
   double y=135*exp(-sq(x/316))*(.55+.66*rand01(j+51));
   ball({p(x,-173,231*rand01(j+375)-144),.16*(rand01(j+26)-.5)}, {60+rand01(j+111)*126,y+60,143},.084+rand01(j+73)*.18,10);
  }
  stick(p(0,-156),p(0,72),155,128,.87,42);
  for(int i=0;i<6;i++)stick(p(0,72+90*i),p(0,162+90*i),128-11.*i,117-11.*i,i%3==1?.055:1.01,42);
  for(int i=0;i<3;i++){
   double y=21+i*222;
   V x=p(-18,y,139-i*25);
   stick(x,x+V{0,43,0},11,11,-.014);
  }
  stick(p(0,566),p(0,604),68,106,-.06);
  stick(p(0,604),p(0,617),105,105,-.02);
  for(int i=0;i<15;i++){
   double a=2*pi*i/15,b=2*pi*(i+1)/15;
   V lo=p(99*cos(a),608,99*sin(a)),hi=lo+V{0,42,0};
   stick(lo,hi,2.5,2.5,-.02,8);
   stick(hi,p(99*cos(b),650,99*sin(b)),3,3,-.02,8);
  }
  stick(p(0,610),p(0,638),65,59,.9);
  stick(p(0,642),p(0,720),50,50,-1);
  for(int i=0;i<7;i++){
   double a=2*pi*i/7;
   V lo=p(57*cos(a),631,57*sin(a));
   stick(lo,lo+V{0,93,0},4.8,4.8,-.013);
  }
  stick(p(0,715),p(0,730),75,75,-.02);
  stick(p(0,730),p(0,782),72,7,.19);
  stick(p(0,770),p(0,827),5,2,-.015);
  ball({p(0,805)}, {10,10,10},-.2);
 }
 void rock(){
  // Fractured columns on the near headland.
  for(int i=0;i<46;i++){
   double x=-295+i*19;
   double y=-35+8*sin(i*.7)+7*rand01(i+512);
   double z=98+36*rand01(348+i);
   if(i<10)y-=(10-i)*9;
   V top={x,y,z};
   V bot={x+19*(rand01(i+562)-.1),-320,z+41.};
   stick(bot,top,31,30,.08+rand01(i+421)*.22,6);
   ball({top,.14*rand01(i+555)}, {37,12,33},.39+rand01(i+144)*.37,8);
  }
  surface(41,18,[&](double u,double v){
   double x=-240+830*u,z=-80+218*v;
   double y=-.17*max(0.,z)-max(0.,-177-x)*.6;
   return point({x,y,z},unit({0,1,.2}),.47+.18*noise(31*u,19*v));
  });
  for(int i=0;i<220;i++){
   double x=-245+rand01(i*27+457)*800;
   double y=-13+7*rand01(i*17+326);
   double z=rand01(i+627)*125;
   if(x<-177)y+=.6*(x+177);
   y-=.19*z;
   V pos={x,y,z};
   ball({pos},{14+rand01(i+331)*18,12.,27},.44+rand01(i+97)*.5,8);
   if(i%3==0){
    for(int l=0;l<5;l++){
     double dx=6*sin(l*11+i)+2*sin(t*3+i);
     stick(pos,pos+V{dx-6,11+23*rand01(225+i*3+l),double(l)},1.8,.2,.46,6);
    }
   }
  }
 }
 double horizon(double x,double y){
  if(y>299){
   double z=293./(y-299)*2000.;
   double ripple=noise(.025*x+.7*t,y*.61-.69*t);
   double ridge=noise(x*.015-t*.24,y*.14-t*.44);
   double v=.19+.17*ridge+.12*step(.44,.86,ripple);
   if(ripple>.82)v+=.57;
   v+=.39*exp(-sq((x-180)/41.));
   v+=.32*exp(-(y-299)/6.);
   return sat(v+.35*lamp.light(eye+ray(x,y)*z));
  }
  double storm=.56*noise(x*.005+t*.038,y*.035)+.44*noise(x*.012+t*.07,y*.071);
  double c=.008+.31*pow(y/299.,1.63);
  c+=step(.44,.92,storm)*.145*step(11,190,y);
  if(rand01(int(y*.25)*313+int(x*.25))>.995&&y<158)c+=.73*(.78+.22*sin(x+t*2.9));
  c+=.28*exp(-sq((x-180)/113)-sq((y-101)/90))+.15*exp(-sq((x-180)/53)-sq((y-118)/50));
  return c;
 }
 void frame(int f,int W,int H){
  t=(f+.5)/24;
  lamp.aim(t);
  fill(pix.begin(),pix.end(),Pixel{-35000,0});
  tower();rock();
  auk(0,{-126,0,5},1.04,4.19);
  auk(1,{120,0,5},1.17,2.82);
  auk(2,{369,0,5},1.055,2.21);
  // Binary plate. Antialias lighting and silhouette before comparing to the
  // screen, never filter the two inks after that comparison.
  static constexpr int bayer[8][8]={
   {0,48,12,60,3,51,15,63},{32,16,44,28,35,19,47,31},
   {8,56,4,52,11,59,7,55},{40,24,36,20,43,27,39,23},
   {2,50,14,62,1,49,13,61},{34,18,46,30,33,17,45,29},
   {10,58,6,54,9,57,5,53},{42,26,38,22,41,25,37,21}};
  vector<unsigned char> bits(512*288);
  for(int y=0;y<h;y+=2)for(int x=0;x<w;x+=2){
   double v=0;
   for(int j=y;j<y+2;j++)for(int i=x;i<x+2;i++){
    Pixel hit=pix[j*w+i];
    double far=2000-hit.z;
    if(j>=299)far=min(far,293.*2000./(j-298.5));
    double light=hit.z<-34000||far<2000-hit.z?horizon(i,j):hit.value;
    if(hit.z>-185&&hit.z<170&&i>1&&i<w-2&&j>1&&j<h-2&&j<422){
     if(min({pix[(j-2)*w+i].z,pix[(j+2)*w+i].z,pix[j*w+i-2].z,pix[j*w+i+2].z})<hit.z-99)light=0;
    }
    double fog=lamp.fog(eye,ray(i+.5,j+.5),far);
    v+=light+(1-light)*fog*(hit.z>-600?.26:1.);
   }
   bits[y/2*512+x/2]=sat(.27*v-.043)>(bayer[(y/2)%8][(x/2)%8]+.5)/64.;
  }
  vector<unsigned char> out(W*H*3);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   bool lit=bits[(y*288/H)*512+x*512/W];
   int i=3*(y*W+x);
   out[i]=lit?250:10;out[i+1]=lit?247:15;out[i+2]=lit?226:23;
  }
  fwrite(out.data(),1,out.size(),stdout);
 }
};
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Picture p;
 for(int i=0;i<atoi(argv[5]);i++)p.frame(atoi(argv[4])+i,atoi(argv[2]),atoi(argv[3]));
 return ferror(stdout);
}
