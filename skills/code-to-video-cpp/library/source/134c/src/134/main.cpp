// UPPER POUND. An orthographic lock, built and inked on a 256 x 144 grid.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <array>
#include <algorithm>
using namespace std;
constexpr double pi=3.14159265359;
double sq(double t){return t*t;}
double sat(double x){return clamp(x,0.,1.);}
double step(double a,double b,double t){t=sat((t-a)/(b-a));return t*t*(3-2*t);}
double rand01(unsigned v){v^=v>>16;v*=0x7feb352d;v^=v>>15;v*=0x846ca68b;v^=v>>16;return v/4294967296.;}
struct V{
 double x=0,y=0,z=0;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(double t)const{return{x*t,y*t,z*t};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
};
V mix(V a,V b,double k){return a+(b-a)*k;}
using Ink=unsigned;
constexpr Ink black=0x232443,blueblack=0x283050,indigo=0x3f4664,petrol=0x1d5562,cream=0xffedb6,white=0xfffee1,
 red=0xd43944,coral=0xff604c,brick=0x8b3442,yellow=0xffc34c,gold=0xd88239,gum=0x985257,
 pool=0x319dad,aqua=0x57ced0,foam=0xc4f8da,deep=0x1c7289,
 grass=0x82ba48,lime=0xb4d868,green=0x549440,pine=0x24634e,bark=0x683d44;
struct Ramp{Ink top,left,right;};
constexpr Ramp china{white,cream,0xde9b68},tile{coral,red,brick},wood{0xffb768,0xb66344,0x7e4246},
 stone{0xf8d196,0xc08b6a,0x93545a},iron{0x627078,indigo,blueblack},
 hull{0x588092,0x304760,0x202d4e},teal{0x63d5c7,0x358f8e,petrol},gilt{0xffde5a,0xf49b38,0xbd543b};
struct Lock{
 static constexpr int W=256,H=144;
 struct Dot{double z=-1000;Ink c=0;};
 array<Dot,W*H> buf;
 double t,low,bx,yBoat=40.,swing,speed;
 V eye(V p){return{105+p.x-p.y,22+.5*(p.x+p.y)-p.z,p.x+p.y+p.z};}
 void put(int x,int y,double z,Ink c){
  if(unsigned(x)>=W||unsigned(y)>=H)return;
  auto&q=buf[x+W*y];if(z>=q.z-.0001)q={z,c};
 }
 void tri(V a,V b,V c,Ink ink){
  a=eye(a);b=eye(b);c=eye(c);
  double det=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
  if(abs(det)<1.e-7)return;
  for(int y=int(floor(min({a.y,b.y,c.y})));y<=int(ceil(max({a.y,b.y,c.y})));y++)
   for(int x=int(floor(min({a.x,b.x,c.x})));x<=int(ceil(max({a.x,b.x,c.x})));x++){
    double u=((x+.5-a.x)*(c.y-a.y)-(y+.5-a.y)*(c.x-a.x))/det;
    double v=((b.x-a.x)*(y+.5-a.y)-(b.y-a.y)*(x+.5-a.x))/det;
    if(u>=-1.e-6&&v>=-1.e-6&&u+v<=1.000001)put(x,y,a.z+(b.z-a.z)*u+(c.z-a.z)*v,ink);
   }
 }
 void quad(V a,V b,V c,V d,Ink i){tri(a,b,c,i);tri(a,c,d,i);}
 void edge(V a,V b,Ink ink,double bias=.1){
  a=eye(a);b=eye(b);
  int n=int(ceil(max(abs(a.x-b.x),abs(a.y-b.y))));
  for(int i=0;i<=n;i++){
   V p=mix(a,b,i*1./max(1,n));
   put(int(floor(p.x)),int(floor(p.y)),p.z+bias,ink);
  }
 }
 void prism(V a,V x,V y,V z,Ramp p){
  V b=a+x,c=a+y,d=b+y,e=a+z;
  quad(e,b+z,d+z,c+z,p.top);
  quad(c,d,d+z,c+z,p.left);quad(a,b,b+z,e,p.left);
  quad(a,c,c+z,e,p.right);quad(b,d,d+z,b+z,p.right);
  quad(a,b,d,c,p.right);
 }
 void box(double x,double y,double z,double u,double v,double h,Ramp r){prism({x,y,z},{u,0,0},{0,v,0},{0,0,h},r);}
 void cap(double x,double y,double z,double u,double v,Ink c){quad({x,y,z},{x+u,y,z},{x+u,y+v,z},{x,y+v,z},c);}
 void barrel(V p,double r,double h,Ramp ramp,int n=16){
  for(int i=0;i<n;i++){
   double a=2*pi*i/n,b=2*pi*(i+1)/n;
   V s=p+V{r*cos(a),r*sin(a),0},q=p+V{r*cos(b),r*sin(b),0},u={0,0,h};
   quad(s,q,q+u,s+u,sin(a)>cos(a)?ramp.left:ramp.right);
   tri(p+u,q+u,s+u,ramp.top);
  }
 }
 void tuft(V p,V radius,Ramp r,Ink highlight=0){
  constexpr int N=10;
  for(int j=0;j<7;j++)for(int i=0;i<N;i++){
   auto unit=[](int i,int j){double a=i*2*pi/N,b=j*pi/7-pi/2;
    return V{cos(b)*cos(a),cos(b)*sin(a),sin(b)};};
   auto pos=[&](int i,int j){return p+unit(i,j)*radius;};
   V u=unit(i,j);
   double a=u.y*.28-u.x*.41+u.z*.78;
   Ink k=a>.62&&highlight?highlight:a>.34?r.top:a>-.2?r.left:r.right;
   quad(pos(i,j),pos(i+1,j),pos(i+1,j+1),pos(i,j+1),k);
  }
 }
 void tree(double x,double y,double height,int id){
  V p={x,y,2};
  barrel(p,1.7,height*.66,wood);
  for(int i=0;i<14;i++){
   double a=i*2.4,u=i<9?5:2;
   double h=height*(i<9?.66:.88)+rand01(i*44+id)*3;
   V c=p+V{u*cos(a)+.4*sin(t*2+a),u*sin(a),h};
   tuft(c,{4.5,4.5,5.9},{grass,green,pine},lime);
   if(i%2)tuft(c+V{1.7,3.4,1.3},{1.3,1.3,1.4},gilt);
  }
 }
 void bank(){
  // The two long walls stop at the open ends of the cutaway.
  for(int side:{0,1}){
   double y=side?58:0,dy=side?16:22;
   box(0,y,-16,120,dy,17,iron);
   box(0,y,-14,120,dy,12,stone);
   for(int j=0;j<3;j++)for(int i=0;i<16;i++){
    double x=i*8-(j%2)*4;
    double a=max(0.,x),b=min(120.,x+8);
    if(b<=a+.5)continue;
    double h=j*4-14;
    Ramp r=rand01(j*42+i)<.35?Ramp{0xd3a47a,0xa07466,0x72445b}:Ramp{0xe6b17d,0xb98266,0x74445a};
    box(a,y-.15,h,b-a-.16,dy+.35,3.6,r);
    edge({a,y+dy+.4,h},{b,y+dy+.4,h},j?0x955b5a:indigo,.6);
    edge({a,y+dy+.33,h},{a,y+dy+.33,h+3.5},0x905664,.65);
    edge({a+1,y+dy+.36,h+3},{b-.6,y+dy+.36,h+3},0xd6956e,.85);
    if(i%2)edge({a+1,y+dy+.4,h+1},{a+2,y+dy+.4,h+1},0xa2655b,.7);
   }
   for(int i=0;i<15;i++)box(i*8,y,-2,7.81,dy,4,stone);
   for(int j=0;j<3;j++){
    double h=j*4-14;
    edge({120.1,y,h},{120.1,y+dy,h},0x6d4055,.6);
    for(int n=0;n<4;n++){
     double a=y+n*8+(j%2)*4;
     if(a>=y+dy)continue;
     edge({120.1,a,h},{120.1,a,h+3.8},0x6d4055,.6);
     edge({120.1,a+.4,h+3},{120.1,min(y+dy,a+7.3),h+3},0xb26459,.95);
    }
   }
   double g=side?64.:0.;
   box(0,g,1,120,dy-6,1.2,{grass,green,pine});
   for(int i=0;i<118;i++){
    double a=rand01(4451+i+75*side)*116,b=rand01(1715+i)*(dy-7);
    cap(a,g+b,2.3,1.+2*rand01(i),1.,i%3?lime:green);
   }
   for(int i=0;i<23;i++){
    double x=1+i*5.;
    cap(x,side?58.5:16.5,2.15,4.5,4,i%4?0xffda97:cream);
   }
   double yy=side?60:20;
   for(double x:{6.,26.,46.,87.,113.}){
    barrel({x,yy,2},1.7,2,iron);
    barrel({x,yy,4},2.2,1.3,gilt);
   }
  }
  // Cutaway water columns, including the exposed lower end.
  box(0,22,-16,60,36,16+low,{deep,deep,petrol});
  box(60,22,-16,60,36,16,{deep,deep,petrol});
  for(int y=22;y<58;y+=4){
   quad({120.1,double(y),-14},{120.1,y+3.,-14},{120.1,y+3.,-1.5},{120.1,double(y),-1.5},y%3?deep:pool);
   edge({120.,double(y),-.5},{120.,y+4.,-.5},aqua);
  }
  for(int i=0;i<3;i++)tree(14.+17*i,8.,13+3*i,i+15);
  tree(110,9,23,43);
  // Soft hedges, wildflowers, little fences.
  for(int i=0;i<34;i++){
   double x=4+112*rand01(i*1197+477);
   if(x>=48&&x<72)continue;
   V c={x,68+rand01(i+751)*3,3};
   tuft(c,{4,3,2+3*rand01(i*521+336)},{grass,green,pine},lime);
   for(int j=0;j<3;j++){
    V e=c+V{1.*j,1+rand01(i+j)*1.7,2.3+3*rand01(i*3+j)};
    tuft(e,{.85,.85,.94},(i+j)%3?gilt:tile);
   }
  }
  for(int k=0;k<26;k++){
   double x=4+109*rand01(k+7484);
   double length=2+rand01(k+349)*4.8;
   for(int j=0;j<3;j++){
    V q={x+j,74.5,2.2};
    V r=q-V{0,0,length*(j==1?1.:.67)};
    edge(q,r,pine,.9);
    edge(q+V{.6,.1,0},r+V{.6,.1,1.5},green,1.);
   }
  }
  for(int i:{0,1,2}){
   int a=i==0?1:i==1?71:98,b=i==0?35:i==1?89:120;
   for(int j=a;j<=b;j+=6)box(j,63,2,1.35,1.4,6,china);
   for(int j:{4,6})edge({a*1.,63.9,j*1.},{b*1.,63.9,j*1.},cream,1.5);
  }
 }
 void water(){
  // Ripples, wall reflection and eddies on the two horizontal water levels.
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   for(int k=0;k<2;k++){
    double h=k?0:low;
    double a=x+.5-105,b=2*(y+.5-22+h);
    double X=(a+b)*.5,Y=(b-a)*.5;
    if(X<k*60||X>60+k*60||Y<22||Y>58)continue;
    double wrinkle=sin(X*.13+Y*.78+3*t)+sin(Y*1.14-X*.33-3.7*t);
    double r=(Y-22)+1.78*wrinkle;
    Ink colour=r<3?deep:r<8?pool:r<11?aqua:0x53c4c1;
    if(Y>53+wrinkle)colour=pool;
    if(sq((X-bx)/24)+sq((Y-yBoat)/10)<1.16+.1*wrinkle)colour=deep;
    else if(X<bx&&X>bx-41&&abs(Y-yBoat)<(bx-X)*.35&&speed>.2&&wrinkle>.53)colour=foam;
    else if(abs(wrinkle)>1.74)colour=0x88e2cb;
    if(Y-22<.9||58-Y<.85)colour=foam;
    if(speed>.16){
     double r=sq((X-bx)/23)+sq((Y-yBoat)/8);
     if(X>bx+8&&r>1.+.09*wrinkle&&r<1.35+.12*wrinkle)colour=(X>bx+17?white:foam);
    }
    put(x,y,X+Y+h+.22,colour);
   }
  }
  for(int i=0;i<41;i++){
   double x=fmod(.84+116*rand01(91+i)+1.65*t,116.);
   double y=24+32*rand01(i*711+419);
   double h=x<60?low:0;
   double d=1.+.95*sin(t*4+i);
   if(d<.77)continue;
   edge({x,y,h},{x+d,y-d,h},i%5?foam:white,.51);
  }
 }
 void cottage(){
  box(70,1,2,26,16,19,china);
  box(69,0,2,28,18,3,wood);
  for(int j=0;j<3;j++){
   double x=72+j*8;
   if(j==1){
    box(x,17,4,6,1,12,teal);
    box(x+.8,18,10,4,1,5,iron);
    cap(x-.4,18,4,6.8,2.7,cream);
   }else{
    box(x,17,9,5.8,1,7,wood);
    box(x+.3,18,10,4.4,.4,5,teal);
    edge({x+2.4,18.4,10},{x+2.4,18.4,15},cream);
    box(x-1,17,8,7,1.3,1.5,tile);
    for(int b=0;b<5;b++)tuft({x+b*1.2,18.2,9.6},{1.1,1.,1.4},b%2?gilt:tile);
   }
  }
  for(int j=0;j<2;j++){
   box(96,3.+8*j,10,.8,5,7,wood);
   box(96.85,3.6+8*j,11,.5,4,5,teal);
  }
  // Full triangular gable, alternating tile rows and a capped chimney.
  for(double x:{70.,96.})tri({x,1,21},{x,17,21},{x,9,32},0xdfa26c);
  for(int s:{-1,1}){
   for(int i=0;i<6;i++){
    V a={68.,9.+s*1.8*i,34.-2.2*i},b={28,0,0},c={0,1.8*s,-2.2};
    prism(a-V{0,0,2},b,c,{0,0,2},s>0?tile:Ramp{red,brick,brick});
    edge(a+c,a+b+c,s>0?0xdf3940:brick);
    for(int j=0;j<7;j++){
     V q=a+V{4.*j+i%2,0,0};
     edge(q,q+c,rand01(i*13+j)>.75?0xff9961:0xeb4b40,.6);
    }
   }
   edge({96.,9.,34.},{96.,9.+s*11,21.},cream,1.1);
  }
  box(67,8,33,31,2,2,tile);
  box(96.1,6.5,22,.5,5.,5.,wood);
  box(96.65,7.1,22.6,.6,3.8,3.8,teal);
  edge({97.4,9.,22},{97.4,9.,26},cream);
  box(73,4,23,4,4,15,wood);
  box(72,3,37,6,6,1.8,iron);
  // Orchard wall and bench.
  for(int i=0;i<4;i++)box(98+i*4,17,2,1,1,8,china);
  for(double z:{5.,8.})edge({98,18,z},{111,18,z},white);
  box(29,62,2,11,4,3,wood);box(29,65,4,11,1,4,wood);
 }
 void gate(int s){
  // Both leaves swing about the same sill. Let them clear the gunwales.
  V hinge={60,s>0?22.:58.,-11};
  V across={sin(swing),s*cos(swing),0};
  V side={-cos(swing),s*sin(swing),0};
  V p=hinge-side*.8;
  prism(p,across*18,side*1.6,{0,0,15},{0xa36d4e,0x874b43,0x623a48});
  for(double i:{0.,6.,12.,17.1}){
   prism(p+across*i-side*.6,across*1.4,side*2.8,{0,0,16},iron);
  }
  for(double z:{4.,13.})prism(p-side*.7+V{0,0,z},across*18,side*3,{0,0,1.15},wood);
  for(int i=0;i<6;i++)prism(p+across*(i*3.)+V{0,0,15.},across*3.1,side*2.,{0,0,2.2},i%2?china:tile);
  V lamp={60.,s>0?19.:61.,2.};
  barrel(lamp,2.6,3,iron);
  barrel(lamp,1.,10,iron);
  barrel(lamp+V{0,0,9},2.4,6,iron);
  tuft(lamp+V{1.65,1.65,12},{2.14,2.14,2.34},swing>1.38?Ramp{0xe8ff87,0x75f585,0x19ad77}:Ramp{0xffd27a,0xff4e38,0xd02641});
  tuft(lamp+V{2.55,3.,12.45},{.75,.85,1.1},china);
  // Gearbox, counterweight and stripes.
  barrel(hinge+V{0,0,13.},2.6,5,iron);
  barrel(hinge+V{0,0,18.},2.2,1.3,gilt);
 }
 void boat(){
  V p={bx,yBoat,(bx<60?low:0)+.25*sin(4.7*t)};
  // Loft the flared bow from elliptical sections.
  auto ring=[&](double a,double r,double z){
   double x=cos(a),y=sin(a);
   return p+V{(x>0?23.:21.)*r*x,8.*r*y*(1.-.17*x),z+1.7*pow(max(x,0.),5)};
  };
  double radii[]={.76,.94,.98,1.,1.03,1.0};
  double heights[]={-3,1.6,3.2,6.,7.,7.7};
  Ink strips[]={indigo,red,blueblack,yellow,cream};
  for(int i=0;i<50;i++){
   double a=2*pi*i/50,b=2*pi*(i+1)/50;
   for(int k=0;k<5;k++){
    quad(ring(a,radii[k],heights[k]),ring(b,radii[k],heights[k]),ring(b,radii[k+1],heights[k+1]),ring(a,radii[k+1],heights[k+1]),strips[k]);
   }
   tri(p+V{0,0,7.7},ring(a,1,7.7),ring(b,1,7.7),0xd27c49);
  }
  auto cabin=[&](double x,double y,double z,double u,double v,double q,Ramp c){
   box(p.x+x,p.y+y,p.z+z,u,v,q,c);
  };
  cabin(-13,-6,7.5,23,12,10,china);
  cabin(-13,-6,7.5,23,12,2.7,tile);
  for(int j=0;j<4;j++){
   cabin(-11+j*5,6,11,3,.5,5,iron);
   cabin(-11+j*5,6.5,13,3,.3,2,teal);
  }
  for(int j=0;j<2;j++)cabin(10,-4+j*5,11,.6,4,5,teal);
  cabin(-14,-7,17,25,14,1.5,iron);
  cabin(-14,-7,18.5,25,14,1.9,tile);
  for(int j=0;j<4;j++)edge(p+V{-12.,-5.+3*j,20.4},p+V{9.,-5.+3*j,20.4},0xff8360,.6);
  barrel(p+V{4.,0,20.1},2.8,7.,iron);
  barrel(p+V{4.,0,24.},2.85,2.,gilt);
  barrel(p+V{4.,0,27.},3.45,2.,iron);
  barrel(p+V{4.,0,29.},2.2,.3,{black,black,black});
  V mast=p+V{-17.,0,8.};
  edge(mast,mast+V{0,0,13},black);
  for(int i=0;i<8;i++){
   auto cloth=[&](int j){return mast+V{-1.*j,.54*sin(6*t-.55*j),12.+.56*sin(t*6-j*.61)};};
   V a=cloth(i),b=cloth(i+1),drop={0,0,4.};
   quad(a,b,b-drop,a-drop,i<5?red:cream);
  }
  // A striped life ring lashed to the foredeck.
  for(int i=0;i<24;i++){
   double a=2*pi*i/24,b=2*pi*(i+1)/24;
   auto v=[&](double angle,double r){return p+V{14.8+r*cos(angle),r*sin(angle),9.45};};
   quad(v(a,1.7),v(a,3.95),v(b,3.95),v(b,1.7),(i/3)%2?white:red);
  }
  // Individual steam bubbles drift inland. Their size and release are
  // functions of age, so a single frame may be printed independently.
  for(int j=0;j<5;j++){
   double k=fmod(.58*t+.25*step(2.76,5.94,t)+j*.2,1.);
   double r=1.25+2.1*sin(k*pi);
   V c=p+V{4-12*k,1.2*sin(t*2.7+k*7),30+13*k};
   if(k<.89)tuft(c,{r,r*.94,r*1.16},{white,cream,0xe9c994});
  }
 }
 void frame(int f,int w,int h){
  t=(f+.5)/24;
  low=-10.5*(1.-step(.14,2.38,t));
  swing=1.56*step(2.38,3.43,t);
  speed=step(3.23,3.82,t)-step(5.29,5.94,t);
  bx=28+64*step(3.23,5.91,t);
  fill(buf.begin(),buf.end(),Dot{});
  bank();water();cottage();gate(-1);gate(1);boat();
  vector<Ink> plate(W*H);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   auto q=buf[y*W+x];
   Ink c=q.c?q.c:0xf9dfcf;
   if(x&&x<W-1&&y&&y<H-1){
    double high=-1000;
    for(int i:{-1,1,-W,W})high=max(high,buf[y*W+x+i].z);
    if(high>q.z+9.)c=black;
   }
   plate[y*W+x]=c;
  }
  vector<unsigned char> pixels(w*h*3);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   Ink c=plate[(y*H/h)*W+x*W/w];
   int i=(y*w+x)*3;
   pixels[i]=c>>16;pixels[i+1]=c>>8;pixels[i+2]=c;
  }
  fwrite(pixels.data(),1,pixels.size(),stdout);
 }
};
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Lock lock;
 for(int i=0;i<atoi(argv[5]);i++)lock.frame(atoi(argv[4])+i,atoi(argv[2]),atoi(argv[3]));
 return ferror(stdout);
}
