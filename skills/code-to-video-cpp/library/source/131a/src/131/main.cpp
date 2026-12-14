// A variable-width display face, cut and bent in three dimensions.
#include "press.hpp"
// Coefficients of (advance, cap height, horizontal stem, vertical stem).
struct P{
 float x,y,r,b;
 P operator+(P q)const{return{x+q.x,y+q.y,r+q.r,b+q.b};}
 P operator-(P q)const{return{x-q.x,y-q.y,r-q.r,b-q.b};}
 P operator*(float s)const{return{x*s,y*s,r*s,b*s};}
};
P between(P a,P b,float t){return a+(b-a)*t;}
struct Height{
 float width[4],x[4],height,weight,stretch;
};
struct Slug{
 Studio& studio;
 float frame;
 int glyph;
 static constexpr int Table=1024;
 Height H[Table+1];
 float breath,compression,unroll,roll,swivel,decay;
 Slug(Studio& studio,float frame):studio(studio),frame(frame){
  breath=ease(0,25,frame);
  compression=bell(frame,25,12);
  unroll=ease(26,91,frame);
  roll=bell(frame,64,24);
  swivel=.126f-.157f*ease(-4,152,frame);
  decay=bell(frame,94,17);
  for(int j=0;j<=Table;j++){
   Height& k=H[j];
   float y=j/(float)Table-.5f;
   float u=frame+8.f*y;
   float walk[4];
   for(int i=0;i<4;i++){
    float t=u-i*9.5f;
    walk[i]=ease(26,56,t)+.142f*bell(t,57,8.5f)-.08f*bell(t,71,8.4f)+.027f*bell(t,89,10.5f);
   }
   float tight=bell(u,25,11);
   k.stretch=walk[0];
   k.weight=.175f+.048f*ease(34,75,u)-.024f*tight;
   k.width[0]=.898f+.529f*walk[0]-.098f*tight;
   k.width[1]=k.weight;
   k.width[2]=.574f+.39f*walk[2]-.045f*tight;
   k.width[3]=.475f+.363f*walk[3]-.048f*tight;
   float gap=.055f+.015f*ease(34,75,u)-.011f*tight+.044f*roll;
   float advance=k.width[0]+k.width[1]+k.width[2]+k.width[3]+gap*3.f;
   k.x[0]=-.5f*advance;
   for(int i=1;i<4;i++)k.x[i]=k.x[i-1]+k.width[i-1]+gap;
   k.height=1.418f+.185f*tight-.27f*ease(29,80,u)+.056f*decay;
  }
 }
 V map(P p,float z)const{
  float u=p.y+p.b*.172f;
  const Height& g=H[int(clamp(u)*Table+.5f)];
  float x=g.x[glyph]+p.x*g.width[glyph]+p.r*g.weight;
  float y=(p.y-.5f)*g.height+p.b*g.weight;
  float wave=(frame-60.f)*.124f-x*2.44f;
  float jump=roll*sinf(wave);
  float kink=.193f*roll*sinf(wave-.86f)+.072f*decay*cosf(x*3.4f+.1f*frame);
  float depth=.382f+.225f*roll;
  float arch=-.085f*sq(x)*(.44f+.56f*unroll);
  float offset=arch+.242f*jump-.086f*cosf(y*3.2f)*compression;
  return {x+y*swivel+.061f*kink,y+kink+.092f*jump*y,offset+depth*(z-.71f)};
 }
 Point material(P p,float z,int mode,V normal={})const{
  V v=map(p,z);
  if(mode==0){
   float tone=.25f*sinf((frame-60.f)*.124f-v.x*2.44f)*roll;
   return {v,V{233,255,25}+V{51,29,14}*tone};
  }
  if(mode==2)return{v,V{15,17,45}};
  float f=.32f+.68f*fabsf(dot(normal,{-.713f,.701f,0}));
  V c=V{5,5,20}+V{10,12,29}*f;
  if(mode==3)c=V{204,236,13}*(.47f+f*.51f);
  return{v,c};
 }
 void wall(P a,P b,int n){
  for(int j=0;j<n;j++){
   P e=between(a,b,j/(float)n),f=between(a,b,(j+1.f)/n);
   V d=map(f,1)-map(e,1),normal=unit({d.y,-d.x,0});
   float levels[]={0,.128f,.214f,.394f,.48f,.66f,.746f,1};
   for(int k=0;k<7;k++){
    float lo=levels[k],hi=levels[k+1];int mode=(k&1)?3:1;
    studio.quad(material(e,lo,mode,normal),material(f,lo,mode,normal),material(f,hi,mode,normal),material(e,hi,mode,normal));
   }
  }
 }
 void block(P a,P b,P c,P d,int m=18,int n=48,int sides=15){
  if(sides&1)wall(a,b,m);if(sides&2)wall(b,c,n);if(sides&4)wall(d,c,m);if(sides&8)wall(a,d,n);
  for(int j=0;j<n;j++){
   P e=between(a,d,j/(float)n),f=between(b,c,j/(float)n);
   P g=between(a,d,(j+1.f)/n),h=between(b,c,(j+1.f)/n);
   for(int i=0;i<m;i++)for(int k=0;k<2;k++){
    float u=i/(float)m,v=(i+1.f)/m;
    int mode=k?0:2;
    studio.quad(material(between(e,f,u),k,mode),material(between(e,f,v),k,mode),material(between(g,h,v),k,mode),material(between(g,h,u),k,mode));
   }
  }
 }
 void W(){
  block({.218f,0,-.5f},{.218f,0,.5f},{0,1,1},{0,1});
  block({.218f,0,-.5f},{.218f,0,.5f},{.5f,1,.46f},{.5f,1,-.46f});
  block({.782f,0,-.5f},{.782f,0,.5f},{.5f,1,.46f},{.5f,1,-.46f});
  block({.782f,0,-.5f},{.782f,0,.5f},{1,1},{1,1,-1});
 }
 void I(){block({0,0},{1,0},{1,1},{0,1});}
 void D(){
  block({0,0},{0,0,1},{0,1,1},{0,1});
  block({0,0},{.537f,0},{.537f,0,0,1},{0,0,0,1},38,12);
  block({0,1,0,-1},{.537f,1,0,-1},{.537f,1},{0,1},38,12);
  block({1,.336f,-1},{1,.336f},{1,.664f},{1,.664f,-1},12,19);
  for(float orientation:{1.f,-1.f}){
   auto arc=[&](float a,float inset){
    float x=cosf(a),y=sinf(a);
    return P{.537f+.463f*x,.5f+orientation*(.164f+.336f*y),-inset*x,-inset*y*orientation};
   };
   constexpr int N=46;
   for(int j=0;j<N;j++){
    float a=(j*.5f*pi)/N,b=((j+1)*.5f*pi)/N;
    block(arc(a,0),arc(b,0),arc(b,1),arc(a,1),1,14,5);
   }
  }
 }
 void E(){
  block({0,0},{0,0,1},{0,1,1},{0,1});
  block({0,0},{1,0},{1,0,0,1},{0,0,0,1},48,11);
  block({0,.5f,0,-.44f},{.867f,.5f,0,-.44f},{.867f,.5f,0,.44f},{0,.5f,0,.44f},48,11);
  block({0,1,0,-1},{1,1,0,-1},{1,1},{0,1},48,11);
 }
 void set(){
  glyph=0;W();glyph=1;I();glyph=2;D();glyph=3;E();
 }
};
void sample(int w,int h,float f,vector<V>& sum){
 float gate=4.028f+.56f*ease(33,82,f)-.19f*ease(94,157,f);
 float yaw=-.502f+.846f*ease(-10,91,f)-.415f*ease(87,154,f);
 float tilt=.205f-.492f*ease(4,69,f)+.493f*ease(68,142,f);
 constexpr int aa=2;
 Studio s(w*aa,h*aa,yaw,tilt,gate);
 Slug type{s,f};type.set();
 s.expose(aa,sum);
}
void render(int w,int h,int frame){
 vector<V> sum(w*h);
 for(int j=-1;j<=1;j++)sample(w,h,frame+.135f*j,sum);
 vector<unsigned char> rgb(w*h*3);
 for(int i=0;i<w*h;i++){
  float d=(hash(i)-.5f)*.92f;
  auto print=[&](float a){return (unsigned char)std::clamp(a/3.f+.5f+d,0.f,255.f);};
  rgb[3*i]=print(sum[i].x);rgb[3*i+1]=print(sum[i].y);rgb[3*i+2]=print(sum[i].z);
 }
 fwrite(rgb.data(),1,rgb.size(),stdout);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)render(w,h,f);
 return fflush(stdout)!=0;
}
