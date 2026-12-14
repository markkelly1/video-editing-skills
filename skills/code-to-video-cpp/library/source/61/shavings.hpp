#pragma once
#include "air.hpp"
namespace planer{
using namespace air;
using namespace cast;
constexpr V varnish=rgb(0xa7441b),wood=rgb(0xe4a34a),honey=rgb(0xf4c57a),brass=rgb(0xc79851),copper=rgb(0xc66234),teal=rgb(0x174649),night=rgb(0x171426),iron=rgb(0x37434b),pale=rgb(0xe2cfac);
constexpr int slots=6;
constexpr float offset=.094f+pi/6;
inline float shutter(float t){return S(.372f,.555f,t);}
inline float suction(float t){return S(.397f,.644f,t);}
inline V vector2(float a){return V(cs(a),sn(a),0);}
inline float sector(float a){
 float period=tau/slots;return offset+floorf((a-offset)/period+.5f)*period;
}
// Thin planed ribbons and larger grain fragments. Match the angular catchment of
// each channel to the lip that steers its adjacent suspended fines.
inline V spiral(float t,bool off){
  // One last shaving climbs from the tool, circles over the eyepiece and
  // turns into the upper-right mouth. The observer follows this same pass.
  float u=lin(.566f,.84f,t);
  V a=cubic(V(-45,-96,-89),V(-39,49,-95),V(32,4,-31),V(56,46,-3),u);
  if(off)return a-V(0,93,25)*sq(S(.599f,.85f,t));
  return mix(a,vector2(offset)*63+Z*7,S(.801f,.84f,t));
}
struct Chip{
 int seed;
 V p,drift;
 float age,spin,r,twist,tear,capture;
 bool flake;
 Chip(int i,float t,bool off):seed(i),flake(i>=416){
   if(i==0){
    age=t-.566f;p=spiral(t,off);r=3.62f*window(.566f,.588f,.829f,.84f,t);
    float along=lin(.566f,.84f,t);
    drift=unit(spiral(t+.002f,off)-p);spin=-2.8f+along*7.3f;
    twist=1.48f;tear=.14f;capture=along;
    return;
   }
   float born=-.118f+.938f*noise(i,7);
   age=t-born;r=0;
   if(age<0)return;
   float h=noise(i,31),x=-104+173*noise(i,19);
   float z=-29-173*sq(noise(i,21));
   float duration=.18f+.26f*noise(i,3);
   float angle=randpm(i,2);
   auto free=[&](float u){
    float lift=371+334*noise(i,55),v=pos(u);
    return V(x+(119+174*angle)*u+22*sn(23*v+28*h),-94+21*angle+v*(lift-v*779)+27*sn(22*v+8*x),z+20*cs(19*u+h*18));
   };
   float catchAt=max(born+.063f,.393f+.116f*h);
   float reached=sat((t-catchAt)/duration);
   capture=off?0:smooth(reached);
   if(capture>.99998f||age>1.03f)return;
   V a=free(age);
   V ref=free(catchAt-born);
   float theta=sector(atan2f(ref.y,ref.x));
   V radial=vector2(theta),tangent=cross(Z,radial);
   V goal=radial*63+Z*11;
   V midway=radial*(51+34*noise(i,98))+tangent*(37*angle)+Z*min(-14.f,.33f*ref.z);
   V roll=bez(ref,midway,goal,capture);
   p=mix(a,roll,S(0,.52f,capture));
   if(p.y< -154||p.y>174||abs(p.x)>235||p.z< -232||p.z>6)return;
   drift=unit(mix(free(age+.006f)-a,goal-p,capture));
   float scale=S(.999f,.952f,capture)*S(0,.013f,age)*S(7,-4,p.z);
   r=scale*(flake?.093f+.49f*sq(noise(i,88)):.63f+3.25f*sq(noise(i,11)));
   spin=19*noise(i,4)+(12+14*angle)*age+capture*9;
   twist=.83f+1.66f*noise(i,6);
   tear=randpm(i,17);
 }
 void draw(Film&s)const{
  if(r<.015f)return;
  V col=seed?mix(wood,honey,noise(seed,22))*(.68f+.58f*noise(seed)):rgb(0xffd680)*1.28f;
  V q=s.cam.screen(p);float m=s.cam.lens*r*q.z*8;
  if(q.x< -m||q.x>s.W+m||q.y< -m||q.y>s.H+m)return;
  if(flake){
   s.egg(p,{.48f*r,1.87f*r,.64f*r},col,DUST,4,3,axis({},drift));
   return;
  }
  Frame orient=pose(p,spin*.832f,spin*.639f+31*tear,spin*.773f);
  float winding=twist*tau;
  auto ribbon=[&](float u,float v){
   float a=u*winding+spin;
   float width=(v-.5f)*(1.02f+.43f*tear)*sqrtf(pos(sn(pi*u)));
   float radius=(.53f+.87f*u+.111f*sn(a*2+spin)+.053f*width*sn(a*5));
   float y=1.74f*twist*(u-.5f)+width+.391f*sn(a+tear);
   return orient(V(radius*sn(a),y,radius*cs(a))*r);
  };
  s.grid(31,3,EMBER,[&](float u,float v){
   float edge=1-.271f*S(.69f,1,v);
   return Point(ribbon(u,v),col*edge,u*twist*19,v*2.9f);
  });
  s.thread([&](float u){return ribbon(u,0);},.036f*r,honey,EMBER,31,3);
 }
};
// The cloud is reconstructed at frame time. A pressure front propagates from
// the mouth to the far pane. Trace the material back against the flow, then
// take a second sweep in the light direction before marching the camera rays.
struct Fines{
 static constexpr int nx=125,ny=87,nz=72;
 static constexpr float dx=3.22f;
 static constexpr int plane=nx*ny;
 struct Cell{float density=0,light=1;
  friend Cell mix(Cell a,Cell b,float t){return {::mix(a.density,b.density,t),::mix(a.light,b.light,t)};}
 };
 vector<Cell> field;
 float t;bool off;
 Fines(Film&s):field(nx*ny*nz),t(s.t),off(s.control){}
 V grid(V p)const{return V(p.x/dx+nx/2,p.y/dx+ny/2,(p.z+231.f)/dx);}
 void shed(const Chip&part){
  if(part.flake||part.r<=.12f)return;
  V p=grid(part.p);
  int i=int(p.x),j=int(p.y),k=int(p.z);
  if(i<2||i>=nx-2||j<2||j>=ny-2||k<2||k>=nz-2)return;
  for(int dz=-2;dz<=2;dz++)for(int dy=-2;dy<=2;dy++)for(int dl=-2;dl<=2;dl++){
   float score=sq(i+dl-p.x)+sq(j+dy-p.y)+sq(k+dz-p.z);
   field[(k+dz)*plane+(j+dy)*nx+i+dl].density+=part.r*.089f*pos(1-score*.154f);
  }
 }
 void fill(){
  float feed=S(-.019f,.287f,t),power=off?0:suction(t);
  for(int k=0;k<nz;k++){
   float z=k*dx-231,dist=pos(-z)/231;
   float advance=off?0:S(.425f+.126f*dist,.688f+.159f*dist,t);
   float scaling=1+pos(-z)/592;
   for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
    float x=(i-nx/2)*dx,y=(j-ny/2)*dx;
    V p(x,y,z);
    int id=k*plane+j*nx+i;
    float r=sqrt(x*x+y*y);
    float a=atan2f(y,x);
    float turn=(a-offset)*slots;
    float lobe=powf(.5f+.5f*cs(turn),1.56f);
    float vent=(19.25f+26*lobe)*scaling;
    float pulse=t*11.4f+z*.058f;
    float pull=power*(.33f+.67f*lobe)*S(128,7,r);
    V axis=vector2(sector(a));
    V lateral=cross(Z,axis);
    // Roll over the beveled baffle near each intake, and shear toward the slot.
    float current=34*pull+power*19*expf(-r*.02f);
    V source=p-axis*current+lateral*(pull*sn(turn)*17)-Z*(.516f*current);
    source.x+=7*sn(source.y*.066f+t*9)+6*sn(pulse+x*.056f);
    source.y-=t*214+9*sn(x*.079f+t*7);
    source.z+=34*sn(t*4.6f+y*.04f)+t*59;
    float churn=noise3.billow(source*V(.053f,.056f,.027f));
    float flash=noise3(source*V(.092f,.109f,.048f));
    float spread=noise3(source*V(.029f,.032f,.013f));
    float flow=feed*S(-.31f,.107f,t-.099f-(y+67)*.00124f+.056f*churn);
    float plume=.011f+flow*(.058f+.871f*S(-.37f,.341f,churn+.82f*spread+.287f*flash));
    float radius=advance*(vent+churn*7.24f+sn(pulse+3*a)*2.21f+spread*2.91f+flash*1.86f);
    float bank=r-radius;
    float core=mix(1.f,S(-2.61f,2.75f,bank),S(.01f,.52f,advance));
    float concentration=plume*(1+power*1.53f*g(bank,4,3.21f));
    Cell &v=field[id];
    v.density+=concentration*core*S(-231,-219,z)*S(-3,-21,z);
    float light=1;
    if(k&&i+1<nx&&j+1<ny){
     int prev=id-plane;
     light=mix(mix(field[prev].light,field[prev+1].light,.71f),
               mix(field[prev+nx].light,field[prev+nx+1].light,.71f),.53f);
    }
    v.light=light*expf(-v.density*.066f);
   }
  }
 }
 Cell at(V p)const{
  if(p.x<0||p.y<0||p.z<0||p.x>=nx-1||p.y>=ny-1||p.z>=nz-1)return {0,1};
  int i=int(p.x),j=int(p.y),k=int(p.z);
  int l=i+j*nx+k*plane;
  float u=p.x-i,v=p.y-j,w=p.z-k;
  auto row=[&](int l){return mix(mix(field[l],field[l+1],u),mix(field[l+nx],field[l+nx+1],u),v);};
  return mix(row(l),row(l+plane),w);
 }
 Mist illuminate(Film&s){
  float near=s.cam.f.p.z;
  Mist fog(s,near-6,near+239,59,2.98f);
  fog.transport([&](V p,V ray,float z)->Haze{
    auto cell=at(grid(p));if(cell.density<.0001f)return {{},0};
    float lamp=S(-99,129,p.x+p.y*.65f);
    float glitter=cell.density-.38f;
    V warm=V(43,15,18)+V(161,77,21)*(cell.light*.89f+lamp*.316f+.89f*glitter);
    warm+=V(271,179,49)*(cell.light*(.41f+lamp*.93f));
    return {warm,cell.density*.0423f};
  });
  return fog;
 }
};
}
