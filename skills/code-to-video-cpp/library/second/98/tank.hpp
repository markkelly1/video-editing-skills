// Oval wave tank, reflective rim. Heights and impulses live in the same world as the harp.
#pragma once
namespace tank{
constexpr float A=3.78f,B=2.859f,C=2.473f,delta=.028f;
template<int Xn,int Yn> struct Field{
 static constexpr int Nx=Xn,Ny=Yn;
 float pitch;
 vector<float> val;
 Field(float dx=delta):pitch(dx),val(Nx*Ny){}
 float& at(int i,int j){return val[j*Nx+i];}
 float x(int i)const{return (i-Nx/2)*pitch;}
 float z(int j)const{return (j-Ny/2)*pitch;}
 float read(float x,float z)const{
   float u=clamp(x/pitch+Nx/2,0.f,Nx-1.01f),v=clamp(z/pitch+Ny/2,0.f,Ny-1.01f);
   int i=u,j=v;const float *t=val.data()+j*Nx+i;
   return mix(mix(*t,t[1],u-i),mix(t[Nx],t[Nx+1],u-i),v-j);
 }
};
using Wave=Field<282,216>;
using Floor=Field<564,432>;
struct Tank{
 Wave level,prior,gx,gz;
 Floor light{.5f*delta},tmp{.5f*delta};
 int frame=-1;
 // Gate the harp from actual local pressure, including when seeking a still.
 // The direct and returned disturbances have very different amplitudes.
 int touch=1000,confluence=1000,launch=1000;
 float bob=0,pitch=0,speed=0,pitchSpeed=0;
 vector<int> dry;
 Tank(){
   for(int i=1;i<Wave::Nx-1;i++)for(int j=1;j<Wave::Ny-1;j++){
     if(sq(level.x(i)/A)+sq(level.z(j)/B)>1)dry.push_back(i+j*Wave::Nx);
   }
 }
 void simulate(int f){
  while(frame<f){
   frame++;
   for(int k=0;k<5;k++){
    auto *q=level.val.data(),*v=prior.val.data();
    // Simple Neumann boundary at each wet/dry interface.
    constexpr int n=Wave::Nx;
    for(int j=1;j<Wave::Ny-1;j++)for(int i=1;i<n-1;i++){
      int a=i+j*n;
      float lap=q[a-1]+q[a+1]+q[a-n]+q[a+n]-4*q[a];
      v[a]=q[a]+.9985f*(q[a]-v[a])+.42f*lap;
    }
    for(int a:dry){
      for(int d:{1,-1,n,-n})v[a+d]+=.42f*q[a+d];v[a]=0;
    }
    float t=frame+k*.2f;
    // One impact at frame 10. Oscillatory recoil models the collapse of its crown.
    if(t>10&&t<36){
      float age=t-10;
      float drive=-.0041f*(sinf(age*.876f)+.61f*sinf(age*1.67f))*window(0,.8f,11,26,age);
      for(int i=30;i<77;i++)for(int j=85;j<132;j++)
        v[i+j*n]+=drive*expf(-(sq(level.x(i)+C)+sq(level.z(j)))/sq(.162f));
    }
    prior.val.swap(level.val);
   }
   float surface=.5f*level.read(C,0)+.25f*(level.read(C-.17f,0)+level.read(C+.17f,0));
   float tilt=level.read(C+.17f,0)-level.read(C-.17f,0);
   speed=.785f*speed+.17f*(surface*1.53f-bob);bob+=speed;
   pitchSpeed=.85f*pitchSpeed+.115f*(tilt*7.9f-pitch)+.041f*max(0.f,surface)*4;
   pitch+=pitchSpeed;
   float center=level.read(C,0);
   if(center<-.01f)touch=min(touch,frame);
   if(center<-.056f)confluence=min(confluence,frame);
   if(frame>confluence&&center>-.021f)launch=min(launch,frame);
  }
  for(int i=1;i<Wave::Nx-1;i++)for(int j=1;j<Wave::Ny-1;j++){
    gx.at(i,j)=(level.at(i+1,j)-level.at(i-1,j))/(2*delta);
    gz.at(i,j)=(level.at(i,j+1)-level.at(i,j-1))/(2*delta);
  }
 }
 void focus(){
   if(control)return;
   std::fill(light.val.begin(),light.val.end(),0);
   // Trace a dense sheet of parallel rays and conserve each packet of light on the diffuser.
   for(int j=0;j<Floor::Ny*2;j++)for(int i=0;i<Floor::Nx*2;i++){
     float x=(i-Floor::Nx)*delta*.25f,z=(j-Floor::Ny)*delta*.25f;
     float a=gx.read(x,z),b=gz.read(x,z);
     float d=.843f/sqrtf(1+.82f*(a*a+b*b));
     float u=(x+a*d)*2/delta+Floor::Nx/2,v=(z+b*d)*2/delta+Floor::Ny/2;
     int X=floorf(u),Y=floorf(v);u-=X;v-=Y;
     if(X<0||Y<0||X>=Floor::Nx-1||Y>=Floor::Ny-1)continue;
     light.at(X,Y)+=.25f*(1-u)*(1-v);light.at(X+1,Y)+=.25f*u*(1-v);
     light.at(X,Y+1)+=.25f*(1-u)*v;light.at(X+1,Y+1)+=.25f*u*v;
   }
   for(int j=1;j<Floor::Ny-1;j++)for(int i=1;i<Floor::Nx-1;i++)tmp.at(i,j)=(light.at(i-1,j)+2*light.at(i,j)+light.at(i+1,j))*.25f;
   for(int j=1;j<Floor::Ny-1;j++)for(int i=1;i<Floor::Nx-1;i++)light.at(i,j)=(tmp.at(i,j-1)+2*tmp.at(i,j)+tmp.at(i,j+1))*.25f;
 }
};
}
