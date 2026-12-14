// A single hinged reduction block and one registered print.
#include "block.hpp"
constexpr V up{0,0,1};
struct Bench:Work{
 Plate& plate;
 int stage;
 float fold,pass;
 Bench(Studio& s,Plate& p,float frame):Work{s,frame},plate(p){
  stage=f<54?0:1;
  float t=f-(stage?54:0);
  fold=pi*(ease(24,37,t)-ease(39,52,t));
  pass=-1.715f+.166f*t;
 }
 V swing(float u,float y,float z)const{return {-u*cosf(fold)+z*sinf(fold),y,u*sinf(fold)+z*cosf(fold)};}
 void block(){
  float l=.061f,r=2.208f,b=-1.16f,t=1.16f;
  auto plank=[&](float z,V wood){
   grid(117,79,[&](float u,float v){
    V p=swing(lerp1(l,r,u),lerp1(b,t,v),z);
    float grain=noise(u*12,v*103)+.42f*noise(u*4,v*36);
    return Point{p,wood*(.845f+.24f*grain)};
   });
  };
  plank(-.036f,{152,91,51});plank(-.136f,{182,121,68});
  for(float u:{l,r})s.quad(swing(u,b,-.036f),swing(u,t,-.036f),swing(u,t,-.136f),swing(u,b,-.136f),{137,84,43});
  for(float v:{b,t})s.quad(swing(l,v,-.036f),swing(r,v,-.036f),swing(r,v,-.136f),swing(l,v,-.136f),{116,65,31});
  // The back of the platen carries a turned wooden handle in brass sockets.
  for(float y:{-.342f,.342f}){
   rod(swing(1.151f,y,-.156f),swing(1.151f,y,-.343f),.058f,brass);
   gem(swing(1.151f,y,-.171f),.109f,brass);
  }
  rod(swing(1.151f,-.388f,-.345f),swing(1.151f,.388f,-.345f),.087f,ebony,15);
  for(float u:{.164f,2.084f})for(float y:{-1.06f,1.06f})gem(swing(u,y,-.137f),.035f,brass);
  for(float y:{-.342f,.342f}){
   rod(swing(1.151f,y-.036f,-.345f),swing(1.151f,y+.036f,-.345f),.091f,brass,4);
   gem(swing(1.151f,y,-.341f),.076f,brass);
  }
  for(float y:{-.956f,.956f}){
   rod(swing(.142f,y,-.137f),swing(2.126f,y,-.137f),.019f,brass,9);
   for(float x:{.301f,1.977f})gem(swing(x,y,-.159f),.037f,ebony);
  }
  if(cosf(fold)<-.284f)return;
  int N=Plate::N;
  int M=fold>.21f?N/2:N-1;
  grid(M,M,[&](float u,float v){
   int k=int(u*(N-1)+.5f)+int(v*(N-1)+.5f)*N;
   float x=1.136f+(u-.5f)*Plate::X,y=(v-.5f)*Plate::Y;
   float change=ease(y-.358f,y-.109f,pass);
   const auto& a=plate.stage[stage];const auto& b=plate.stage[stage+1];
   float z=lerp1(a.z[k],b.z[k],change);
   V colour=lerp3(a.face[k],b.face[k],ease(y-.093f,y+.051f,pass));
   if(change>.001f&&plate.keep[k]==stage+1)colour=lerp3(a.face[k],b.face[k],change);
   return Point{swing(x,y,z),colour};
  });
 }
 void sheet(){
  // A felt-lined recess receives the platen handle while the press is open.
  rect(-2.268f,-1.215f,-.051f,1.215f,-.147f,{47,71,65});
  rect(-2.216f,-1.161f,-.094f,1.161f,-.141f,{32,51,49});
  rect(-1.376f,-.567f,-.89f,.567f,-.139f,{106,86,52});
  rect(-1.339f,-.538f,-.926f,.538f,-.138f,{27,21,18});
  for(float x:{-2.09f,-.216f})for(float y:{-1.045f,1.045f}){
   oval({x,y,-.14f},{.088f,.088f,.004f},ebony,0,17);
   oval({x,y,-.136f},{.043f,.043f,.008f},brass,0,14);
  }
  rect(.02f,-1.24f,2.277f,1.24f,-.035f,{64,76,64});
  rect(.047f,-1.201f,2.244f,1.201f,-.004f,plate.ink[0]);
  auto& image=plate.stage[(f>=37)+(f>=91)].paper;
  int N=Plate::N;
  grid(N-1,N-1,[&](float u,float v){
   int k=int(u*(N-1)+.5f)+int(v*(N-1)+.5f)*N;
   V p{1.136f+(u-.5f)*Plate::X,(v-.5f)*Plate::Y,0};
   return Point{p,image[k]};
  });
  for(float y:{-1.135f,1.135f}){
   rod({-.024f,y-.127f,0},{-.024f,y+.127f,0},.039f,brass);
   gem({2.162f,y,.016f},.032f,brass);
   gem({.113f,y,.012f},.023f,brass);
  }
 }
 void roller(){
  if(pass>2.91f)return;
  auto pos=[&](float x,float y,float z){return V{-1.136f+x,pass+y,.118f+z};};
  rod(pos(-1.068f,0,0),pos(1.068f,0,0),.041f,steel);
  rod(pos(-.99f,0,0),pos(.99f,0,0),.118f,plate.ink[stage+2],41);
  for(float x:{-1.041f,1.041f}){
   rod(pos(x,0,0),pos(x,-.326f,.118f),.034f,steel);
   gem(pos(x,0,.015f),.045f,brass);
  }
  rod(pos(-1.041f,-.326f,.118f),pos(1.041f,-.326f,.118f),.034f,steel);
  rod(pos(0,-.326f,.118f),pos(0,-1.156f,.307f),.072f,ebony);
  gem(pos(0,-1.143f,.307f),.074f,ebony);
  rod(pos(0,-.328f,.117f),pos(0,-.449f,.144f),.081f,brass);
 }
 void pull(){sheet();block();roller();}
};
void pull(int w,int h,float f,vector<V>& sum){
 static Plate plate;
 float travel=ease(96,154,float(f));
 Studio s(w*2,h*2,-.166f+.286f*ease(-32,173,float(f)),.063f-.086f*travel,5.218f-.198f*travel);
 Bench scene(s,plate,f);
 scene.pull();s.expose(2,sum);
}
void render(int w,int h,int f){
 int t=f>=54?f-54:f;
 int n=((t>=27&&t<=35)||(t>=41&&t<=49))?12:1;
 vector<V> sum(w*h);
 for(int k=0;k<n;k++)pull(w,h,f+.237f*((k+.5f)/n-.5f),sum);
 vector<unsigned char> out(w*h*3);
 for(int k=0;k<w*h;k++){
  V c=sum[k]/float(n);
  auto cv=[&](float a){return (unsigned char)std::clamp(a+3.9f*(hash(k)-.5f)+.5f,0.f,255.f);};
  out[3*k]=cv(c.x);out[3*k+1]=cv(c.y);out[3*k+2]=cv(c.z);
 }
 fwrite(out.data(),1,out.size(),stdout);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)render(w,h,f);
 return fflush(stdout)!=0;
}
