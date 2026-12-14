// Passing shower. Density moves in cloud space while light crosses the volume in world space.
#include "craft.hpp"
namespace weather{
const V night=rgb(0x131e48),ocean=rgb(0x10254b),sun=rgb(0xffc654),bud=rgb(0xff7631),leaf=rgb(0x30ae87);
const float root=.858f,floorY=-1.48f;
struct Beat{
 float t,drift,press,pour,rise,warm,smile,blink,nod,rebound,mood;
 V centre,scale,bloom;M axes;
 Beat(float t):t(t){
   auto hold=[&](float a,float b,float c,float e){return pulse(a,b,c,e,t);};
   drift=s(24,67,t);press=hold(47,57,63,70);pour=hold(59,70,86,98);
   rise=s(86,120,t);warm=s(77,118,t);smile=s(101,128,t);
   blink=max({hold(12,15,16,19),hold(51,58,67,74),hold(113,118,130,138)});
   nod=arch(t,25,49);rebound=wind(t,65,12,.392f);
   mood=.31f+.64f*press+.28f*pour+.471f*smile;
   centre={-1.062f+1.831f*drift-1.143f*smile+.048f*sinf(t*.09f),.641f+.083f*sinf(t*.119f)-.142f*nod+.148f*press+.123f*rebound-.094f*smile,0};
   float height=1-.29f*press+.119f*rebound+.091f*smile;
   scale={1/sqrtf(height),height,1/sqrtf(height)};
   axes=ry(.382f-.301f*drift+.346f*smile)*rz(-.062f-.153f*nod+.105f*press-.131f*smile)*rx(.172f+.087f*nod-.144f*press-.134f*smile);
   bloom={root+.338f*(1-rise)+.059f*wind(t,112,14,.361f),floorY+.424f+.476f*rise+.056f*wind(t,111,14,.471f),.188f};
 }
 V world(V p)const{return centre+axes*(p*scale);}
 V local(V p)const{return axes.inv(p-centre)*V{1/scale.x,1/scale.y,1/scale.z};}
};
struct Mist{
 struct Cell{float a=0;V col{};};
 static constexpr int nx=136,ny=86,nz=76, slab=nx*ny;
 static constexpr float dx=.022f;
 V mid={.5f*(nx-1),.5f*(ny-1),.5f*(nz-1)};
 Beat b; vector<Cell> grid;vector<float> sunlight;
 Mist(Beat b):b(b),grid(slab*nz),sunlight(slab*nz,1){build();}
 float field(V p)const{
    float u=b.t*.042f;
    auto puffs=[](V v,V radii){
      V q=v*radii;
      return len2(q);
    };
    float d=puffs(p-V{0,-.038f,0},{1.12f,2.54f,1.81f});
    auto bulb=[&](V c,V r){d=min(d,puffs(p-c,r));};
    bulb({-.288f,.214f+.037f*sinf(u),-.037f},{2.04f,2.307f,2.176f});
    bulb({.277f,.169f+.034f*cosf(u),-.059f},{2.61f,2.59f,2.475f});
    bulb({-.74f,.02f,.006f},{2.54f,2.759f,2.62f});
    bulb({.721f,.013f,.031f},{2.224f,2.739f,2.62f});
    bulb({.486f,-.212f,.077f},{2.291f,3.747f,2.641f});
    bulb({-.411f,-.214f,.079f},{2.664f,3.91f,2.687f});
    if(d>2.55f)return 0;
    V q=p*V{4.7f,5.32f,4.95f}+V{u*.16f,-u*.261f,u*.17f};
    float chaos=noise(q)*.479f+noise(q*2.21f)*.259f+noise(q*4.82f)*.184f+noise(q*9.27f)*.097f;
    float sculpt=s(.079f,.22f,len(V{abs(p.x)-.267f,p.y+.063f,0}));
    float fog=s(1.53f,.447f,d-chaos*(.28f+.91f*sculpt));
    return fog*(1-.61f*s(.267f,.571f,p.z)*(1-sculpt));
 }
 void build(){
   // March the evening sun towards the camera through the density field once per frame.
   for(int z=0;z<nz;z++)for(int y=ny-1;y>=0;y--)for(int x=0;x<nx;x++){
      int i=x+nx*y+z*slab;
      V p=(V{float(x),float(y),float(z)}-mid)*dx;
      float den=field(p);
      float arrive=1;
      if(z>0&&y<ny-1&&x<nx-1){
        arrive=.47f*sunlight[i+nx+1-slab]+.26f*sunlight[i+nx-slab]+.27f*sunlight[i+nx+1];
      }
      sunlight[i]=arrive*(1-.126f*den);
      if(den<.0001f)continue;
      float top=s(-.52f,.471f,p.y);
      V diffuse=mix(rgb(0x645d98),rgb(0x75b8e9),top);
      V rim=mix(rgb(0xf87865),rgb(0xffc3a4),top);
      float core=bell(len(p-V{-.107f,.032f,-.051f})/.679f);
      float pink=bell((abs(p.x)-.475f)/.13f)*bell((p.y+.166f)/.086f)*s(.093f,.39f,p.z);
      float warm=bell((p.y+.461f)/.371f)*s(-.42f,.61f,p.x)*b.warm;
      V c=diffuse*(.725f+.101f*top)+rim*(.547f*arrive)+V{90,78,65}*(core*b.mood);
      c+=V{66,125,241}*(core*(b.press+.454f*b.pour))+V{231,107,24}*warm;
      c=mix(c,V{253,115,130},.789f*pink);
      grid[i]={den,c};
   }
 }
 Cell sample(V q)const{
    int x=int(q.x),y=int(q.y),z=int(q.z);
    if((unsigned)x>=nx-1||(unsigned)y>=ny-1||(unsigned)z>=nz-1)return {};
    int i=x+nx*y+slab*z;
    float a=q.x-x,b=q.y-y,c=q.z-z;
    auto combine=[](Cell x,Cell y,float v){return Cell{mix(x.a,y.a,v),mix(x.col,y.col,v)};};
    auto slice=[&](int n){return combine(combine(grid[n],grid[n+1],a),combine(grid[n+nx],grid[n+nx+1],a),b);};
    return combine(slice(i),slice(i+slab),c);
 }
 void scatter(Stage& d){
   V o=b.local(d.cam.eye)/dx+mid;
   float cut=d.cam.project(b.centre).z;
   V p=d.cam.project(b.centre);float ox=d.w*.5f+d.cam.focal*.5f*p.x/p.z;
   float oy=d.h*.5f-d.cam.focal*.5f*p.y/p.z;
   float screen=d.cam.focal*.5f/p.z;
   int l=max(0,int(ox-1.82f*screen)),r=min(d.w,int(ox+1.82f*screen));
   int top=max(0,int(oy-1.16f*screen)),bot=min(d.h,int(oy+1.16f*screen));
   for(int y=top;y<bot;y++)for(int x=l;x<r;x++){
     int k=x+y*d.w;
     V ray=d.cam.axes*V{(2*x+1.f-d.w)/d.cam.focal,(d.h-2*y-1.f)/d.cam.focal,-1};
     V dir=(b.local(d.cam.eye+ray)-b.local(d.cam.eye))/dx;
     float near=cut-1.51f,far=min(d.depths[k].z,cut+1.5f);
     auto bound=[&](float p,float slope,float maximum){
       if(abs(slope)<.00001f)return;
       float lo=-p/slope,hi=(maximum-p)/slope;if(lo>hi)swap(lo,hi);
       near=max(lo,near);far=min(hi,far);
     };
     bound(o.x,dir.x,nx-1.01f);bound(o.y,dir.y,ny-1.01f);bound(o.z,dir.z,nz-1.01f);
     if(near>=far)continue;
     float trans=1;
     V light{};
     constexpr float stride=.021f;
     V q=o+dir*(near+stride*.5f);
     V delta=dir*stride;
     for(float j=near;j<far&&trans>.004f;j+=stride,q+=delta){
        Cell cell=sample(q);
        if(cell.a<.0001f)continue;
        float opacity=min(.99f,cell.a*.35f)*sat((far-j)/stride);
        light+=cell.col*(opacity*trans);trans*=1-opacity;
     }
     d.image[k]=light+d.image[k]*trans;
   }
 }
};
void expression(Stage& d,const Beat& b){
   for(float side:{-1.f,1.f}){
     d.grid(EYE,39,17,[&](float u,float v){
       float a=tau*u,x=cosf(a)*v,y=sinf(a)*v;
       V p{side*.267f+.073f*x,-.063f+.115f*y*(1-.901f*b.blink)+.056f*b.blink*(.5f-x*x),.538f+.049f*(1-v*v)*(1-b.blink)};
       return Vertex{b.world(p),night,{x,y,b.blink}};
     },true);
   }
   d.tube(INK,44,8,[&](float u){
      float x=2*u-1;
      return b.world({x*(.091f+.043f*b.smile),-.177f+mix(.027f,-.049f,b.smile)*(1-x*x),.561f-.013f*x*x});
   },night,.0153f);
}
void blossom(Stage& d,const Beat& b){
   V plant{root,floorY,0};
   V bend=V{root-.094f+ .093f*b.rise,floorY+.792f,0};
   auto stem=[&](float v){return bez(plant,bend,b.bloom,v);};
   d.tube(LEAF,41,10,stem,leaf,.032f,.023f);
   for(float side:{-1.f,1.f}){
      V start=stem(.158f+.04f*side);
      d.grid(LEAF,29,18,[&](float u,float v){
        float q=v*2-1;
        float w=powf(max(.0001f,sinf(pi*u)),.724f);
        V p=start+V{side*.54f*u,.1f*w+.179f*u*b.rise-.137f*(1-b.rise)*u,.123f*u};
        p+=V{0,.068f*q+.027f*abs(q),.146f*q}*w;
        return Vertex{p,mix(leaf,rgb(0xccdb53),u*.62f+bell(q/.11f)*.41f),p};
      });
   }
   Rig face{d,b.bloom,ry(.223f-.89f*b.rise)*rx(1.213f-1.663f*b.rise)};
   for(int i=0;i<17;i++){
     float a=2.4f*i;
     float open=s(84+i*.57f,113+i*.35f,b.t);
     M turn=rz(a)*rx((1-open)*1.103f+(i%2?.182f:-.054f));
     V p=turn*V{0,.189f+.079f*open,0};
     face.egg(SILK,p,{.076f+.022f*open,.191f,.039f},mix(bud,sun,.31f+.65f*rnd(i+39)),turn,26);
   }
   face.egg(GLOW,{0,0,.036f},{.167f,.167f,.107f},sun,{},36);
   for(int i=0;i<48;i++){
      float a=2.4f*i,r=.151f*sqrtf(i/48.f);
      face.egg(GLOW,{r*cosf(a),r*sinf(a),.043f+.106f*sqrtf(1-sq(r/.17f))},gray(.022f),mix(bud,sun,rnd(221+i)),{},11);
   }
}
void shower(Stage& d,const Beat& b){
   for(int i=0;i<33;i++){
      float u=(b.t-101-26*rnd(i+51))/26;
      if(u<=0||u>=1)continue;
      float a=tau*rnd(i*13+41);
      V p=b.bloom+V{(.317f+.654f*u)*cosf(a)-.37f*u,.271f*sinf(a)+.74f*u,.3f*bipolar(i+77)};
      d.ell(GLOW,p,gray((.011f+.016f*rnd(i+33))*sinf(pi*u)),sun*1.33f,{},10);
   }
   for(int i=-1;i<42;i++){
     float start=i<0?8:59+i*.584f;
     float u=(b.t-start)/(i<0?18.f:12.6f+2.3f*rnd(i+19));
     if(u<0||u>1.43f)continue;
     Beat release(start);
     V from=release.world({i<0?.297f:.677f*bipolar(i*33+4),-.247f,.131f*bipolar(i+43)});
     float x=i<0?-.401f:root+.421f*bipolar(259+i),z=.278f*bipolar(i+163);
     V to{x,floorY+.006f,z};
     float r=i<0?.074f:.022f+.019f*rnd(i+6);
     if(u<=1){
       V p=mix(from,to,sq(u));
       d.globe(GLAZE,15,16,[&](V q,float u0,float v0){
        float taper=1-.311f*q.y;
        return Vertex{p+q*V{r*taper,r*(1.39f+1.003f*u),r*taper},rgb(0x7adff8),q};
       });
     }else{
       float v=(u-1)/.43f;
       for(int j=0;j<3;j++){
         float a=tau*j/3+i;
         V p=to+V{.157f*cosf(a)*v,.113f*4*v*(1-v),.157f*sinf(a)*v};
         d.ell(GLAZE,p,gray(r*.513f*(1-v)),rgb(0x86eafd),{},12);
       }
     }
   }
}
void hill(Stage& d){
 d.ell(SET,{0,-2.93f,0},{4.68f,1.49f,2.74f},ocean,{},98);
 for(int i=0;i<420;i++){
   float x=3.51f*bipolar(i*47+2),z=.786f*bipolar(i*53+2);
   float y=-2.93f+1.49f*sqrtf(max(.003f,1-sq(x/4.68f)-sq(z/2.74f)));
   V p{x,y,z};
   float r=.089f+.171f*rnd(i+23);
   d.tube(LEAF,8,5,[&](float u){return p+V{.039f*u*u,.76f*r*u,.041f*u};},mix(ocean,leaf,rnd(i+17)*.74f),.016f,.0001f);
 }
}
}
V Stage::background(float x,float y){
 float u=x/rw,v=y/rh;
 V sky=mix(rgb(0x21194c),rgb(0x715b96),s(.0f,.86f,v));
 float pool=bell((u-.689f)/.267f)*bell((v-.817f)/.243f);
 float halo=bell((u-.51f)/.457f)*bell((v-.282f)/.49f);
 return sky+V{191,93,21}*(.693f+.53f*s(90,123,frame))*pool+V{0,32,45}*halo;
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 V R=reflect(-eye,n);
 if(m==EYE){
    float glint=s(.335f,.19f,len(V{uv.x+.34f,uv.y-.4f,0}));
    float pin=s(.166f,.084f,len(V{uv.x-.122f,uv.y-.659f,0}));
    return V{23,16,49}+V{242,237,255}*((glint+pin)*(1-uv.z));
 }
 if(m==INK)return c;
 if(m==GLAZE)return V{52,144,192}+V{229,255,255}*(.527f*sq(1-dot(n,eye))+s(.51f,.809f,R.y)+.49f*s(-.43f,-.71f,R.y));
 if(m==GLOW)return c*(.759f+.51f*s(81,118,frame))+V{26,5,1};
 float a=s(-.43f,.869f,dot(n,lamp)),rim=pow4(sat(dot(n,norm(V{-.78f,.62f,-.317f}))));
 float warm=s(77,118,frame);
 float light=bell(len(p-V{.838f,-.676f,.212f})/.87f);
 if(m==SILK)return c*(.55f+.45f*a+.22f*warm)+V{174,88,9}*(rim+.354f*warm);
 return c*(.427f+.539f*a)+V{255,181,44}*(warm*light*.629f+.307f*rim);
}
void Stage::run(int f){
 frame=f;verts.clear();faces.clear();
 weather::Beat b(frame);weather::Mist volume(b);
 weather::expression(*this,b);weather::blossom(*this,b);weather::shower(*this,b);weather::hill(*this);
 view({.035f*sinf(frame*.021f),.114f,7.84f},{0,.013f,0},6.621f-.164f*b.smile,{0,0,.061f},9.f);
 sun({.811f,1.51f,.555f},{0,0,0},6.76f);
 keep=.831f;aoStrength=.66f;bloom=.076f;grain=1.04f;vignette=.563f;
 raster<false>();resolve();volume.scatter(*this);print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;Stage stage('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)stage.run(atoi(argv[4])+i);
 return 0;
}
