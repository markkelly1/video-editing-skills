// Couture masthead. All outlines, including the fine cuts of E, are solids.
#include "press.hpp"
struct Matrices {
 Studio& s;
 V offset{};
 float thick=.085f;
 V face{16.f,12.f,14.f};
 void rim(V a,V b){
  V n=unit({b.y-a.y,a.x-b.x,0}),d{0,0,-thick};
  float l=.19f+.45f*sq(n.x+.12f*n.y)+.36f*powf(fabsf(dot(n,{.75f,.6614f,0})),12);
  V edge=V{101.f,78.f,65.f}*l;
  s.quad(a+offset,b+offset,b+offset+d,a+offset+d,edge);
 }
 void panel(V a,V b,V c,V d){
  V z{0,0,-thick};
  s.quad(a+offset,b+offset,c+offset,d+offset,face);
  s.quad(a+offset+z,b+offset+z,c+offset+z,d+offset+z,face);
 }
 void stroke(V a,V b,V c,V d){
  panel(a,b,c,d);rim(a,b);rim(b,c);rim(c,d);rim(d,a);
 }
 void bar(float l,float b,float r,float t){stroke({l,b},{r,b},{r,t},{l,t});}
 void bowl(V a,V b,V c,V d,V e,V f,V g,V h){
  V p=a,q=e;
  for(int i=1;i<=64;i++){
   float u=i/64.f;
   V r=bez(a,b,c,d,u),t=bez(e,f,g,h,u);
   panel(p,q,t,r);rim(p,r);rim(q,t);p=r;q=t;
  }
  rim(a,e);rim(d,h);
 }
 void capM(){
  bar(.092f,0,.111f,1);bar(.805f,0,.964f,1);
  bar(0,.984f,.251f,1);bar(.793f,.984f,1.054f,1);
  bar(0,0,.222f,.016f);bar(.7f,0,1.066f,.016f);
  stroke({.104f,1},{.264f,1},{.542f,.219f},{.467f,-.014f});
  stroke({.468f,-.014f},{.489f,-.014f},{.815f,.986f},{.796f,1});
 }
 void capO(){
  for(float x:{1.f,-1.f})for(float y:{1.f,-1.f}){
   auto p=[&](float a,float b){return V{.413f+x*a,.5f+y*b,0};};
   bowl(p(0,.516f),p(.222f,.516f),p(.413f,.276f),p(.413f,0),
        p(0,.5f),p(.185f,.5f),p(.237f,.352f),p(.237f,0));
  }
 }
 void capD(){
  bar(.089f,0,.249f,1);bar(0,0,.327f,.016f);bar(0,.984f,.327f,1);
  for(float y:{1.f,-1.f}){
   auto p=[&](float x,float a){return V{x,.5f+y*a,0};};
   bowl(p(.327f,.5f),p(.639f,.5f),p(.808f,.289f),p(.808f,0),
        p(.327f,.484f),p(.560f,.484f),p(.632f,.364f),p(.632f,0));
  }
 }
 void capE(){
  bar(.088f,0,.246f,1);
  bar(0,.984f,.639f,1);bar(0,0,.677f,.016f);bar(.231f,.509f,.455f,.525f);
  auto finial=[&](float x,float y,float w,float h,float slope){
   V a{x,y},b{x-w,y},c{x-w-.012f,y+h},d{x+slope,y+h};
   V p=a,q=b;
   for(int i=1;i<=48;i++){
    float u=i/48.f;
    V r=lerp3(a,d,u),t=bez(b,{x-.052f,y},{x+slope-.016f,y+h*.34f},{x+slope-.014f,y+h},u);
    panel(p,q,t,r);rim(p,r);rim(q,t);p=r;q=t;
   }
   rim(p,q);
  };
  finial(.639f,.988f,.212f,-.231f,.019f);
  finial(.677f,.012f,.260f,.263f,.025f);
  finial(.454f,.519f,.123f,.135f,0);
  finial(.454f,.515f,.123f,-.134f,0);
 }
 float set(float tracking){
  float width=1.066f+.826f+.808f+.702f+.115f+tracking*3.f;
  float left=-.5f*width;
  offset={left,-.5f,0};capM();
  offset.x+=1.093f+tracking;capO();
  float centre=offset.x+.413f;
  offset.x+=.875f+tracking;capD();
  offset.x+=.847f+tracking;capE();
  return centre;
 }
};
// The eye of the O is the throat. Coordinate u advances with the cloth.
struct Silk{
 Studio& s;
 float centre,time,tail,phase;
 Silk(Studio& s,float centre,float frame):s(s),centre(centre),time(frame){
  tail=-2.54f+5.51f*ease(-10,163,frame);
  phase=tail*3.6f+frame*.016f;
 }
 V spine(float u)const{
  float a=ease(.04f,.84f,fabsf(u));
  float y=-.784f*tanhf(1.86f*u)+a*(.102f*sinf(3.75f*u-phase)+.072f*cosf(1.81f*u+phase*.5f));
  float z=.269f*tanhf(4.87f*u)-.019f+a*(.067f*sinf(4.31f*u-phase*.75f));
  return {centre+u+.078f*a*sinf(3.09f*u-phase*.79f),y,z};
 }
 V point(float u,float v)const{
  float l=u-tail;
  float a=ease(.06f,.87f,fabsf(u));
  float g=expf(-sq(l/.16f));
  float k=u+.069f*g*(v+.38f*v*v);
  V p=spine(k),t=unit(spine(k+.0015f)-spine(k-.0015f));
  V w=unit(cross({0,0,1},t)),n=cross(t,w);
  float r=a*(1.125f*sinf(2.73f*k-phase*.92f)+.771f*cosf(4.65f*k-phase*.67f)+.335f*k);
  float width=.099f+a*(.122f+.025f*cosf(3.02f*k-phase));
  float b=v*width;
  float fold=(.016f*sinf(6.25f*v+2.27f*k-phase*.67f)+.007f*sinf(11.f*v-4.05f*k+phase*.65f)+.005f*sinf(15.8f*v+2.4f*k-phase)+.052f*(v*v-.31f)*sinf(3.2f*k-phase))*width/.226f;
  V q=p+w*(b*cosf(r)-fold*sinf(r))+n*(b*sinf(r)+fold*cosf(r));
  // Hold both sides clear of the mouldings, even in the tightest twist.
  float d=k<0?-.287f:.231f;
  q.z=lerp1(q.z,d+.174f*tanhf((q.z-d)/.174f),ease(.151f,.312f,fabsf(k)));
  return q;
 }
 V satin(V p,V a,V b,float u,float v)const{
  V t=unit(a),n=unit(cross(a,b));
  if(dot(s.Z,n)<0)n=n*(-1);
  V w=cross(n,t);
  float nd=dot(n,unit(V{-.64f,1,1}));
  float diff=clamp(.34f+.66f*nd);
  V c=lerp3({47,0,13},{195,2,32},diff);
  auto lamp=[&](V dir,float exponent){
   V h=unit(unit(dir)+s.Z);
   float x=dot(h,t),y=dot(h,w);
   return expf(-exponent*(.315f*x*x+1.214f*y*y))*clamp(dot(h,n)*4);
  };
  float sh=lamp({-.93f,.87f,.37f},21.f)+.61f*lamp({.96f,.24f,.32f},41.f);
  float edge=1.f-fabsf(dot(s.Z,n));
  float rim=powf(edge,3);
  c=c+V{96,74,64}*sh+V{74,24,26}*rim+V{28,8,8}*lamp({.31f,-1.f,.15f},26);
  float border=fabsf(v),hem=ease(.941f,.956f,border)*ease(.993f,.979f,border);
  float piping=ease(.858f,.88f,border)*ease(.907f,.888f,border);
  c=c*(1.f-.28f*hem-.16f*piping)+V{46.f,36.f,25.f}*ease(.979f,1.f,border);
  if(u<tail+.022f)c=c*(.83f+.17f*ease(tail+.011f,tail+.022f,u));
  return c;
 }
 void weave(){
  constexpr int rows=112;
  int cols=std::max(2,int((3.24f-tail)*144));
  vector<V> p((cols+1)*(rows+1));
  vector<Point> row[2];
  row[0].resize(rows+1);row[1].resize(rows+1);
  auto at=[&](int i,int j)->V&{return p[(rows+1)*std::clamp(i,0,cols)+std::clamp(j,0,rows)];};
  for(int i=0;i<=cols;i++)for(int j=0;j<=rows;j++)at(i,j)=point(tail+i/144.f,2.f*j/rows-1);
  for(int i=0;i<=cols;i++){
   auto& curr=row[i%2];auto& prev=row[(i+1)%2];
   for(int j=0;j<=rows;j++){
    V a=at(i+1,j)-at(i-1,j),b=at(i,j+1)-at(i,j-1);
    curr[j]={at(i,j),satin(at(i,j),a,b,tail+i/144.f,2.f*j/rows-1)};
    if(i&&j)s.quad(prev[j-1],curr[j-1],curr[j],prev[j]);
   }
  }
 }
};
void frame(int w,int h,int f){
 float draw=.17f*ease(15,59,float(f))+.83f*ease(48,111,float(f))+.05f*bell(f,113,9);
 float yaw=-.216f+.318f*ease(-20,171,float(f));
 float tilt=.092f-.161f*ease(-32,173,float(f));
 float gate=4.79f-.398f*ease(2,164,float(f));
 int aa=3;
 Studio studio(w*aa,h*aa,yaw,tilt,gate);
 Matrices matrices{studio};
 float centre=matrices.set(.106f*(1-draw)+.004f);
 Silk silk{studio,centre,float(f)};
 silk.weave();
 studio.expose(aa);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)frame(w,h,f);
 return fflush(stdout)!=0;
}
