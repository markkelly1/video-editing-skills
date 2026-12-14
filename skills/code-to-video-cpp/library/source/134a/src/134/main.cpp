// NIGHT WATCH. Distances in the sculpture are measured at the plane of focus.
// No font library. These are five by seven matrices punched here for the print.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
using namespace std;
constexpr double pi=3.14159265359;
double sat(double a){return clamp(a,0.,1.);}
double step(double a,double b,double x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
double sq(double a){return a*a;}
double bump(double x,double y){return exp(-x*x-y*y);}
double rnd(unsigned k){k^=k>>16;k*=0x7feb352d;k^=k>>15;k*=0x846ca68b;k^=k>>16;return k/4294967296.;}
struct V{
 double x=0,y=0,z=0;
 V operator+(V q)const{return {x+q.x,y+q.y,z+q.z};}
 V operator-(V q)const{return {x-q.x,y-q.y,z-q.z};}
 V operator*(double p)const{return {p*x,p*y,p*z};}
 V operator*(V p)const{return {x*p.x,y*p.y,z*p.z};}
};
template<typename T>T mix(T a,T b,double k){return a+(b-a)*k;}
V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
double len(V a){return sqrt(dot(a,a));}
V unit(V a){return a*(1./max(1e-6,len(a)));}
V rx(V a,double t){return{a.x,cos(t)*a.y-sin(t)*a.z,sin(t)*a.y+cos(t)*a.z};}
V ry(V a,double t){return{cos(t)*a.x+sin(t)*a.z,a.y,-sin(t)*a.x+cos(t)*a.z};}
V rz(V a,double t){return{cos(t)*a.x-sin(t)*a.y,sin(t)*a.x+cos(t)*a.y,a.z};}
struct Letter{int rows[7];};
constexpr Letter letters[]={
 {{0,0,0,0,0,0,4}},   // .
 {{0,0,0,0,0,4,8}},   // ,
 {{0,4,0,0,0,4,0}},   // :
 {{0,0,0,14,0,0,0}},  // -
 {{0,4,0,0,0,4,8}},   // ;
 {{0,0,4,14,4,0,0}},  // +
 {{0,0,14,0,14,0,0}}, // =
 {{0,2,4,4,4,4,2}},   // (
 {{0,0,0,22,9,9,9}},  // n
 {{0,0,14,17,17,17,14}}, // o
 {{0,10,4,27,4,10,0}}, // *
 {{0,0,14,1,15,17,15}}, // a
 {{0,17,10,4,10,17,0}}, // X
 {{14,17,16,14,1,17,14}}, // S
 {{14,17,19,21,25,17,14}}, // 0
 {{17,17,17,31,17,17,17}}, // H
 {{30,17,17,30,17,17,30}}, // B
 {{17,27,21,21,17,17,17}}, // M
 {{10,10,31,10,31,10,10}}, // #
 {{14,17,23,21,23,16,15}}, // @
 {{31,21,31,21,31,21,31}}, // dense grid
 {{31,31,31,31,31,31,31}}, // block
 {{0,0,0,31,0,0,0}}, // whisker
 {{0,0,0,31,31,0,0}}
};
struct Ink{V col;int glyph;double dim=.14;bool solid=true;};
Ink type(double light,V col,int k){
 double lv=sat(light*(.86+.25*rnd(k)));
 int g=clamp(int(21*lv+3*(rnd(k+19191)-.5)),0,20);
 return {col*(min(1.,.20+lv*.99)),g,.045+.105*lv};
}
struct Render{
 int W,H,w,h;
 double m,time,yaw,roll,pitch,lift,shut,alert,gaze,look,dilate;
 struct Sample{float z,r,g,b;};
 vector<Sample> film;
 Render(int a,int b):W(a),H(b){
  int ss=clamp(int(ceil(2400./W)),2,5);
  w=ss*W;h=ss*H;m=w/1024.;film.resize(w*h);
 }
 V rot(V p)const{return rz(rx(ry(p,yaw),pitch),roll);}
 V proj(V p){
  p=rot(p);
  double k=.97*2400/(2400-p.z);
  return {(.5*1024+(-54*yaw+p.x)*k)*m,(316-(lift+p.y)*k)*m,p.z};
 }
 void tri(V a,V b,V c,Ink ink,bool flip){
  V ab=b-a,ac=c-a;
  double det=ab.x*ac.y-ab.y*ac.x;
  if(abs(det)<1e-8)return;
  int x0=max(0,int(ceil(min({a.x,b.x,c.x})-.5))),x1=min(w-1,int(floor(max({a.x,b.x,c.x})-.5)));
  int y0=max(0,int(ceil(min({a.y,b.y,c.y})-.5))),y1=min(h-1,int(floor(max({a.y,b.y,c.y})-.5)));
  double ux=ac.y/det,uy=-ac.x/det,vx=-ab.y/det,vy=ab.x/det;
  for(int y=y0;y<=y1;y++){
   double u=(x0+.5-a.x)*ux+(y+.5-a.y)*uy,v=(x0+.5-a.x)*vx+(y+.5-a.y)*vy;
   for(int x=x0;x<=x1;x++,u+=ux,v+=vx){
    if(u<-.000001||v<-.000001||u+v>1.000001)continue;
    auto &p=film[y*w+x];
    double z=a.z+ab.z*u+ac.z*v;
    if(z<p.z)continue;
    double U=flip?1-u:u,Vv=flip?1-v:v;
    int row=int((1-Vv)*8.5-.75+1)-1,col=int(U*6.45-.725+1)-1;
    bool dot=row>=0&&row<7&&col>=0&&col<5&&(letters[ink.glyph].rows[row]&(16>>col));
    if(!dot&&!ink.solid)continue;
    double f=dot?1.:ink.dim;
    p={float(z),float(ink.col.x*f),float(ink.col.y*f),float(ink.col.z*f)};
   }
  }
 }
 void stamp(V a,V b,V c,V d,Ink ink){
  a=proj(a);b=proj(b);c=proj(c);d=proj(d);
  tri(a,b,c,ink,false);tri(d,c,b,ink,true);
 }
 // Arc length typing. A printed column has almost equal width even above
 // the projecting muzzle. Row boundaries are sampled on the same section.
 template<class Shape,class Shade>
 void row(int id,double y0,double y1,double du0,double du1,Shape shape,Shade shade,double pitch=7.05){
  constexpr int n=700;
  double cumulative[n+1]{};
  V last;
  for(int j=0;j<=n;j++){
   V p=shape(mix(du0,du1,j*1./n),(y0+y1)*.5);
   if(j)cumulative[j]=cumulative[j-1]+len(last-p);
   last=p;
  }
  int count=max(1,int(round(cumulative[n]/pitch))),j=1;
  V a=shape(du0,y0),c=shape(du0,y1);
  for(int i=1;i<=count;i++){
   double target=i*cumulative[n]/count;while(j<n&&cumulative[j]<target)j++;
   double u=mix(du0,du1,(j-1.+sat((target-cumulative[j-1])/max(1e-7,cumulative[j]-cumulative[j-1])))/n);
   V b=shape(u,y0),d=shape(u,y1);
   V normal=unit(cross((b-a)+(d-c),(c-a)+(d-b)));
   V center=(a+b+c+d)*.25;
   Ink ink=shade(center,normal,id*5741+i);
   stamp(a,b,c,d,ink);
   a=b;c=d;
  }
 }
 // The skull wraps continuously around the back. Its nose bridge, whisker
 // pads, orbit, nose leather and cheek ridge displace the front sections.
 V skull(double longitude,double lat){
  double y=167*sin(lat),r=cos(lat);
  double x=(212+20*exp(-sq((y+28)/60))-10*exp(-sq((y+142)/35)))*r*sin(longitude);
  double z=184*r*cos(longitude)-14;
  if(cos(longitude)>0){
   double u=abs(x);
   double depth=14*bump((u-142)/73,(y+28)/66);
   depth+=57*bump((u-38)/65,(y+81)/53);
   depth+=43*bump(x/37,(y+34)/79);
   depth+=26*bump(x/29,(y+54)/15);
   depth+=17*bump(x/70,(y+130)/30);
   depth+=16*bump((u-103)/72,(y-65)/27);
   double radius=hypot(u-94,y-18);
   double lens=radius<66?sqrt(66*66-radius*radius):0;
   depth+=step(68,49,radius)*(.69*lens-16);
   z+=depth*step(0,.26,cos(longitude))*step(0,.56,r);
  }
  return {x,y,z};
 }
 Ink tabby(V p,V n,int k){
  double x=abs(p.x),y=p.y,u=x-94,sgn=p.x<0?-1:1;
  double light=max(0.,dot(rot(n),V{-.44,.66,.61}));
  double rim=pow(1.-sat(abs(rot(n).z)),2);
  double face=step(-12,65,p.z);
  double power=.42+.45*light+.30*rim;
  double brow=x-20-abs(y-148)*.19;
  double bars=(.88*bump(brow/12,(y-140)/63)+.9*bump((x-68-(y-146)*.4)/13,(y-145)/39)+
    .95*bump((x-103-(y-130)*.69)/12,(y-128)/39));
  bars+=1.1*bump((x-202)/64,(y-25-(x-188)*.45)/10);
  bars+=1.1*bump((x-191)/65,(y+8-(x-201)*.35)/9);
  bars+=1.15*bump((x-181)/64,(y+40-(x-191)*.26)/10);
  bars+=1.1*bump((x-170)/60,(y+72-(x-184)*.21)/9);
  double muzzle=max(bump((x-49)/65,(y+83)/46),bump(x/67,(y+135)/53));
  double bib=sat(2.4*muzzle+1.3*bump(x/29,(y+15)/66))*face;
  power=(1-sat(bars)*.9)*power+.26*bib;
  V gold=mix(V{244,136,64},V{255,194,110},light);
  V colour=mix(gold,V{255,240,198},bib);
  if(face>0){
   double v=y-18-.15*u;
   double openness=(1-shut)*(.88+alert*.16);
   double rr=hypot(u/58,(v+6)/(44*openness+1));
   if(rr<1.10&&openness>.01){
    // The eye is part of the same embossed letter surface as the lids.
    double px=(p.x-sgn*94-gaze);
    double py=(y-14-look);
    double pupil=hypot(px/(9+15*dilate),py/44.);
    double iris=hypot(px,py);
    double l=sat(.67-.008*v+.20*sin(atan2(py,px)*27+iris*.13)+.15*rnd(k));
    V c=mix(V{32,161,130},V{139,255,187},l);
    if(iris>54)c=V{45,182,142};
    Ink out=type(.64+.35*l,c,k);
    out.col=out.col*mix(.035,1.,step(.82,1.19,pupil));
    double glint=max(step(12,3,hypot(px+10,py-13)),step(7,1,hypot(px-5,py-20)));
    if(glint>.03)out={mix(out.col,V{351,373,350},glint),21,.36*glint};
    out.col=out.col*(.04+.96*step(1.10,.90,rr)*step(.02,.15,openness));
    return out;
   }
   double limbus=hypot(u/66,(v+6)/(44*openness+10));
   if(limbus<1.06)power*=.12;
   else if(limbus<1.22&&v<0)colour=V{255,225,165},power+=.32;
   double lip=y+105+12*sin(x/21);
   if(abs(lip)<5.3&&x<67)power*=.11;
   if(x<4.8&&y<-70&&y>-107)power*=.09;
   if(y<-42&&y>-71&&x<32-.87*(-y-42)){
    bool nostril=abs(x-16)<6&&y<-49&&y>-58;
    return type(nostril?.12:.97,V{255,119,113},k);
   }
   if(y<-57&&y>-101&&x>25&&x<93&&rnd(k+74)>.85)power*=.26;
  }
  return type(power,colour,k);
 }
 void head(){
  constexpr int rings=55;
  for(int j=0;j<rings;j++)row(j,-pi/2+pi*j/rings,-pi/2+pi*(j+1)/rings,-pi,pi,
   [&](double u,double v){return skull(u,v);},
   [&](V p,V n,int k){return tabby(p,n,k);});
 }
 // A triangular pinna with a deep concha and a rolled rim. Both ears
 // rotate at the root when the animal catches a sound.
 void pinna(int side){
  const double twitch=(step(.22,.40,time)-step(.40,.84,time))*(side<0?.35:1)+
     (step(4.72,4.91,time)-step(4.91,5.31,time))*(side<0?.82:.23);
  double rotEar=-side*(.08+.19*twitch+.036*cos(3*time+side));
  auto ear=[&](double t,double s){
   double v=s/18.,r=pow(max(.00001,1-v),.69);
   double q=sin(t);
   double a=(v*46 + 81*q*r);
   double b=cos(t);
   double z=b>=0?(86*b-96*pow(b,3))*r+13*v:39*b*r+13*v;
   V p=ry({side*a,v*175-12+q*4,z},side*(.33+.54*twitch));
   return rz(p,rotEar)+V{135.*side,81,1};
  };
  for(int i=0;i<18;i++)row(230+side*22+i,i,i+1,-pi,pi,ear,[&](V p,V n,int k){
   double v=(p.y-68)/175;
   double r=max(.01,pow(sat(1-v),.69));
   double x=(abs(p.x)-135-v*(58+33*twitch))/(81*r);
   double centre=step(.88,.65,abs(x));
   double outer=(.52+.35*abs(rot(n).y));
   return type(mix(outer,.41+.20*v,centre),mix(V{255,173,81},V{242,105,101},centre),k);
  });
 }
 void hair(int side,int id){
  double x=42+id*8,y=-73+3*(id%2)-4*id;
  double v=asin(y/167.),a=asin(side*x/skull(pi/2,v).x);
  V root=skull(a,v)+V{0,0,3};
  double length=313+9*cos(id*3.7);
  auto whisker=[&](double t){
   return root+V{side*length*t, t*(100-id*27+5*sin(time*2.5+id*.3+side))-t*t*(63-id*6),-61*t*t+37*sin(pi*t)};
  };
  int count=36+id;
  for(int i=0;i<count;i++){
   double t=i*1./count;
   V a=whisker(t),b=whisker(t+1./count);
   V d=unit(cross(V{0,0,1},b-a))*(5.4-2*t);
   stamp(a-d,b-d,a+d,b+d,{V{330,284,207}*(1-.35*t),t<.35?23:22,0,false});
  }
 }
 void print(){
  vector<V> pix(W*H);
  int ss=w/W;double inv=1./(ss*ss);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   auto p=film[j*w+i];pix[j/ss*W+i/ss]=pix[j/ss*W+i/ss]+V{p.r,p.g,p.b}*inv;
  }
  // Small halation of the phosphor. Only the light emitted by type is diffused.
  vector<V> glow=pix,temp(W*H);
  for(int pass=0;pass<2;pass++){
   int r=max(1,int((pass?8:3)*W/1024.));
   for(int y=0;y<H;y++){
    V s;for(int x=-r;x<W;x++){
     if(x+r<W)s=s+glow[y*W+x+r];
     if(x>r)s=s-glow[y*W+x-r-1];
     if(x>=0)temp[y*W+x]=s*(1./(2*r+1));
    }
   }
   for(int x=0;x<W;x++){
    V s;for(int y=-r;y<H;y++){
     if(y+r<H)s=s+temp[(y+r)*W+x];
     if(y>r)s=s-temp[(y-r-1)*W+x];
     if(y>=0)glow[y*W+x]=s*(1./(2*r+1));
    }
   }
  }
  vector<unsigned char> rgb(W*H*3);
  for(int j=0;j<W*H;j++){
   double r=sq(2.*(j%W)/W-1)+sq(2.*(j/W)/H-1);
   V c=pix[j]*1.15+glow[j]*.32+V{3,8,11}+V{1,5,5}*exp(-r*2);
   rgb[j*3]=min(255.,c.x);rgb[j*3+1]=min(255.,c.y);rgb[j*3+2]=min(255.,c.z);
  }
  fwrite(rgb.data(),1,rgb.size(),stdout);
 }
 void frame(int frame){
  time=(frame+.5)/24;
  double t=time;
  double turn=step(.86,2.68,t);
  yaw=-.81+.818*turn+.043*sin(3*t)*exp(-sq((t-2.4)/1.35))-.056*step(4.61,5.52,t)+.018*sin(t*1.6);
  pitch=.05-.15*step(.21,1.03,t)+.17*step(1.39,2.61,t)+.043*sin(2.4*t);
  roll=.027*sin(t*2.2)-.109*step(4.41,5.33,t)+.024*step(5.40,6.12,t);
  lift=5*sin(t*2)+6*step(.5,1,t);
  shut=step(3.05,3.34,t)-step(3.44,3.93,t);
  alert=step(.48,1,t)-step(2.57,3.10,t)+step(3.47,4.17,t);
  gaze=18*(step(.51,.72,t)-step(1.53,2.51,t))+1.88*(step(4.44,4.62,t));
  look=7*(step(.49,.70,t)-step(1.41,2.3,t));
  dilate=.21+.52*step(1.,2.6,t)+.25*step(3.47,4.24,t);
  fill(film.begin(),film.end(),Sample{-1000,0,0,0});
  pinna(-1);pinna(1);head();
  for(int side:{-1,1})for(int i=0;i<6;i++)hair(side,i);
  print();
 }
};
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Render night(atoi(argv[2]),atoi(argv[3]));
 int first=atoi(argv[4]);
 for(int i=0;i<atoi(argv[5]);i++)night.frame(first+i);
 return ferror(stdout);
}
