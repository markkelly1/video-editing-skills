#pragma once
// A floating ice body. World units are metres, seconds, radians.
struct Berg{
 static constexpr float gravity=9.81f;
 static constexpr float relative=.843f;
 static constexpr float fps=24.f;
 struct Pose{
  float y,heave,angle,omega;
  V spin(V p)const{return rz(-angle)*p;}
 };
 array<Pose,144> poses;
 struct SampleMass{float x,y,v;};
 vector<SampleMass> quadrature;
 V centre;
 float weight=0,inertia=0,waterline=0;
 static V shape(float u,float a){
  float cap=powf(up(1-p4(2*u-1)),.334f);
  float bevel=ss(.49f,.965f,u);
  float w=cap*(1-.474f*bevel);
  float x=1.327f*w*sp(cos(a),.723f)+.366f*bevel-.163f*cos(6*u)-.696f*ss(.282f,.039f,u);
  float z=2.221f*w*sp(sin(a),.831f)-.384f*bevel;
  float y=-3.117f+7.43f*u;
  V p(x,y,z);
  float chisel=abs(fbm3(p*V(1.73f,.538f,1.14f),4));
  float chip=fbm3(p*V(2.117f,2.607f,2.11f),4);
  float lump=noise3(p*V(.703f,.718f,.619f));
  float weather=(.018f*chip+.062f*lump)-(.053f+.108f*bevel)*chisel;
  x+=x*weather;z+=z*weather;
  y+=(.164f*lump+.077f*chip)*(.6f+.47f*bevel);
  y+=ss(.743f,.938f,u)*(.672f*noise(x*1.61f,z*1.47f)-.37f*abs(z-.042f)-.617f*chisel);
  return {x,y,z};
 }
 void volume(){
  struct Tetra{V p;float v;};
  vector<Tetra> points;
  int nx=81,ny=52;
  auto triangle=[&](V a,V b,V c){
   float v=-dot(a,cross(b,c))/6;
   weight+=v;
   centre+=(a+b+c)*(v*.25f);
   for(int i=0;i<3;i++){
    float s=powf((i+.5f)/3,.3333333f);
    points.push_back({(a+b+c)*(s/3),v/3});
   }
  };
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   float a=TAU*i/nx,b=TAU*(i+1)/nx;
   float y=float(j)/ny,t=float(j+1)/ny;
   V p=shape(y,a),q=shape(y,b),r=shape(t,a),s=shape(t,b);
   triangle(p,q,r);triangle(r,q,s);
  }
  centre=centre/weight;
  for(auto&t:points){
   V p=t.p-centre;
   float v=t.v/weight;
   inertia+=v*(sq(p.x)+sq(p.y));
   quadrature.push_back({p.x,p.y,v});
  }
  // The equilibrium reference surface anchors both the melt scallops and
  // the air content long after they have rolled clear of the sea.
  float lo=-4,hi=5;
  for(int i=0;i<20;i++){
   float mid=(lo+hi)*.5f;
   float wet=0;
   for(auto p:quadrature)wet+=p.v*ss(.083f,-.083f,p.y-mid);
   if(wet<relative)lo=mid;else hi=mid;
  }
  waterline=centre.y+(lo+hi)*.5f;
 }
 static float surge(float t){return .119f*sin(2.791f*t+.27f);}
 static float swell(float t){return .116f*cos(2.791f*t+.27f)-.161f*bell(t-5.21f,.514f);}
 void solve(){
  Pose f{centre.y-waterline,.029f,-.086f,.073f};
  for(int frame=0;frame<144;frame++){
   poses[frame]=f;
   for(int j=0;j<6;j++){
    float dt=1/(fps*6),t=(frame+j/6.f)/fps;
    float buoy=0,torque=0;
    float wave=surge(t);
    float incline=swell(t);
    float s=sin(f.angle),c=cos(f.angle);
    for(const auto& p:quadrature){
     float x=c*p.x+s*p.y,y=c*p.y-s*p.x;
     float wet=p.v*ss(.091f,-.091f,y+f.y-wave-x*incline);
     buoy+=wet;
     torque+=x*wet;
    }
    float rise=gravity*(buoy/relative-1)-.383f*f.heave;
    float spin=-gravity*torque/(inertia*relative)-(.129f+2.42f*ss(.3f,-.012f,f.omega)*ss(1.01f,1.48f,f.angle))*f.omega-.073f*abs(f.omega)*f.omega;
    f.heave+=rise*dt;
    f.y+=f.heave*dt;
    f.omega+=spin*dt;
    f.angle+=f.omega*dt;
   }
  }
 }
 Berg(){volume();solve();}
};
