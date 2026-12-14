// One small lift. A hydraulic elbow, two nested rams and a heavy hook do the acting.
#include "craft.hpp"
namespace dock{
const V yellow=rgb(0xf19521),red=rgb(0xd84922),navy=rgb(0x183643),blue=rgb(0x247980),chrome=rgb(0xd6ebe3),cream=rgb(0xffe9bc);
constexpr float quay=-.94f,sea=-1.704f;
struct Lift{
 float t,dip,rise,turn,land,hop,release,sway,notice,look,fold,joy;
 Stage& d;
 V seat,duck,top,pivot,elbow,axle;
 M swing;
 Lift(Stage& d):t(d.frame),d(d){
   notice=arch(t,5,23);
   dip=s(15,42,t);rise=s(56,87,t);
   turn=s(79,112,t);land=s(103,118,t);hop=arch(t,117,132);
   release=s(117,132,t);sway=wind(t,80,18,.249f)-.72f*wind(t,108,16,.26f);
   look=s(121,136,t);joy=s(129,144,t);
   fold=arch(t,128,144);
   float tension=wind(t,60,12,.438f);
   
   float barX=.689f+.296f*notice+.522f*dip-2.2f*turn+.361f*release;
   top={barX,1.151f-.251f*dip+.812f*rise-.292f*land-.391f*fold+.336f*notice,.182f};
   swing=rz(.038f*sinf(t*.139f)+.071f*sway-.024f*tension+.143f*notice);
   float height=-.674f+.186f*notice-1.876f*dip+2.587f*rise-.617f*land+.176f*release-.206f*fold+.064f*wind(t,83,11,.452f);
   axle={top.x,height+1.137f,.182f};
   seat=axle+swing*V{.482f,-1.137f,0};
   float swim=s(35,59,t);

   float surface=sea-.171f+.043f*sinf(t*.251f);
   V carried=seat+swing*V{.062f,.154f,.186f};
   float aboard=s(-.057f,.057f,carried.y-surface)*s(56,61,t);
   V swimming=mix(V{3.411f-.201f*s(0,32,t),surface,.44f},V{carried.x,surface,carried.z},swim);
   V safe{-1.437f,quay+.082f-.023f*arch(t,132,138),.604f};
   duck=mix(mix(swimming,carried,aboard),safe,release)+Y*(.462f*hop)+Z*(.632f*hop);
   pivot={-2.831f,-.004f,.173f};
   V ray=top-pivot;
   float dist=len(ray),l1=2.18f,l2=2.475f;
   float a=(l1*l1-l2*l2+dist*dist)/(2*dist);
   float b=sqrtf(max(.0001f,l1*l1-a*a));
   elbow=pivot+ray*(a/dist)+norm(cross(Z,ray))*b;
 }
 void drum(V p,float r,float z0){
   d.solid(METAL,p-Z*z0,p+Z*z0,r,navy,-1,53);
   for(float side:{-1.f,1.f}){
     d.solid(MATTE,p+Z*((z0-.013f)*side),p+Z*((z0+.039f)*side),r*.843f,yellow,-1,48);
     d.solid(METAL,p+Z*((z0+.033f)*side),p+Z*((z0+.067f)*side),r*.581f,navy,-1,36);
     d.solid(METAL,p+Z*((z0+.065f)*side),p+Z*((z0+.093f)*side),r*.304f,chrome,-1,8);
   }
 }
 void beam(V a,V b,float r){
   V x=norm(b-a),up=norm(cross(Z,x)),z=Z;
   M r0{x,up,z};
   d.box(MATTE,(a+b)*.5f,{.5f*len(b-a),r,.163f},yellow,r0);
   d.box(MATTE,(a+b)*.5f+up*(r*.92f),{.467f*len(b-a),.031f,.186f},cream,r0);
   d.box(MATTE,(a+b)*.5f-up*(r*.87f),{.463f*len(b-a),.034f,.179f},red,r0);
   for(float side:{-1.f,1.f}){
      V at=(a+b)*.5f+Z*(side*.165f);
      d.box(MATTE,at,{.339f*len(b-a),r*.36f,.012f},red,r0);
      for(int i=0;i<7;i++)d.ell(METAL,at+Z*(.011f*side)+x*((i-3)*.092f*len(b-a)),gray(.027f),navy,{},12);
   }
 }
 void ram(V a,V b){
   V q=mix(a,b,.647f);
   d.solid(METAL,a,b,.051f,chrome,-1,21);
   d.solid(METAL,a,q,.094f,navy,-1,24);
   d.solid(METAL,mix(a,q,.855f),q,.113f,red,-1,24);
   d.ell(METAL,b,gray(.096f),navy);
 }
 void machinery(){
   V base={pivot.x,quay+.054f,pivot.z};
   d.solid(METAL,base-Y*.054f,base+Y*.261f,.828f,navy,-1,64);
   d.solid(MATTE,base+Y*.221f,base+Y*.31f,.773f,yellow,-1,64);
   d.solid(METAL,base+Y*.286f,pivot,.511f,red,.326f,49);

   d.solid(MATTE,pivot-Z*.419f,pivot+Z*.145f,.548f,red,-1,58);
   beam(pivot,elbow,.255f);
   beam(elbow,top,.184f);
   V front=Z*.32f;
   ram(base+V{.534f,.337f,.34f},mix(pivot,elbow,.691f)+front);
   ram(mix(pivot,elbow,.564f)+front,mix(elbow,top,.348f)+front);
   drum(pivot,.387f,.411f);drum(elbow,.295f,.339f);drum(top,.225f,.233f);
   // The hoist motor points the working side of the machine towards the duckling.
   V arm=norm(top-elbow),normal=cross(Z,arm);
   d.bar(METAL,elbow+normal*.309f,top+normal*.236f,.027f,navy);
   d.bar(METAL,top-Y*.122f,axle,.034f,navy);
   d.bar(METAL,top+V{.083f,-.09f,0},axle+X*.041f,.013f,chrome);
   Rig hook{d,axle,swing};
   hook.egg(METAL,{0,-.043f,0},{.179f,.247f,.157f},navy);
   hook.egg(MATTE,{0,-.017f,.102f},{.154f,.192f,.092f},yellow);
   hook.egg(METAL,{0,.001f,.186f},{.081f,.084f,.041f},chrome);
   hook.egg(METAL,{.49f,-1.102f,.138f},{.347f,.075f,.293f},navy,{},36);
   hook.stroke(METAL,9,[&](float u){return V{0,-.129f-.512f*u,0};},navy,.084f,.107f,13);
   hook.sculpt(METAL,65,[&](float u){
     float a=pi*u;
     return V{.482f*(1-cosf(a)),-.638f-.499f*sinf(a),0};
   },[&](float u){return gray(.109f*(1-.814f*pow4(u)));},navy,16);
   hook.stroke(MATTE,42,[&](float u){
     float a=pi*u;return V{.482f*(1-cosf(a)),-.638f-.499f*sinf(a),.092f*(1-.831f*pow4(u))};
   },red,.034f,.008f);
 }
 void chick(){
   float wiggle=.054f*sinf(.417f*t)*(1-rise);
   Rig bird{d,duck,rz(.051f*wind(t,61,12,.48f)-.171f*hop+wiggle+.055f*fold+.092f*fold)*ry(-.21f+.126f*look)};
   V down=rgb(0xffd849),warm=rgb(0xff8733);
   bird.egg(HAIR,{.032f,.289f,0},{.441f,.294f,.282f},down,rz(-.09f),52);
   bird.egg(HAIR,{.394f,.364f,-.012f},{.168f,.08f,.158f},down,rz(.398f));
   for(float sign:{-1.f,1.f}){
      float flap=.187f+.635f*hop*sinf((t-116)*1.272f)+.182f*rise;
      bird.egg(HAIR,{.123f,.274f,sign*.224f},{.276f,.156f,.102f},rgb(0xffe669),rz(flap),37);
      bird.egg(GLAZE,{.054f+.063f*sign,.008f,sign*.111f},{.149f,.045f,.061f},warm,rz(-.181f*hop));
   }
   Rig head=bird.frame({-.131f,.635f,.018f},rz(-.266f*notice+.161f*hop-.325f*fold)*ry(-.51f-.229f*look));
   head.egg(HAIR,{0,0,0},{.326f,.309f,.311f},down,{},51);
   head.egg(HAIR,{.062f,.268f,0},{.144f,.08f,.057f},down,rz(.489f));
   head.egg(HAIR,{.113f,.285f,.014f},{.114f,.036f,.038f},down,rz(.17f));
   float blink=max(pulse(9,11,12,16,t),pulse(115,117,119,121,t));
   for(float side:{-1.f,1.f}){
      head.egg(EYE,{.147f*side,.04f,.264f},{.045f,.061f*(1-.92f*blink),.043f},navy);
      head.egg(MATTE,{.184f*side,-.026f,.235f},{.056f,.024f,.024f},warm,{},18);
   }
   head.egg(GLAZE,{0,-.039f,.336f},{.127f,.063f,.148f},warm,rx(.021f));
   head.egg(GLAZE,{0,-.089f-.044f*fold,.324f},{.115f,.04f,.126f},red,rx(.221f*fold));
 }
 void wharf(){
   d.box(MATTE,{-4.127f,-1.64f,.02f},{3.817f,.698f,1.113f},navy);
   d.box(MATTE,{-4.127f,-.968f,.022f},{3.852f,.064f,1.19f},rgb(0xb68d6b));
   d.box(MATTE,{-4.127f,-1.216f,1.133f},{3.796f,.166f,.035f},red);
   for(int i=0;i<11;i++){
     float x=-.671f-.492f*i;
     d.box(MATTE,{x,-.906f,.016f},{.004f,.003f,1.172f},navy);
     d.box(MATTE,{x,-1.216f,1.176f},{.086f,.176f,.016f},cream,rz(-.5f));
   }
   d.grid(SKY,196,98,[&](float u,float v){
     V p{(u-.5f)*28,sea,-15.f+21*v};
     p.y+=.016f*sinf(p.x*4-p.z*6+.109f*t)+.019f*cosf(p.z*9+.047f*t)*sinf(p.x*1.7f);
     float ring=len(V{p.x-1.83f,0,p.z-.306f})-(t-65)*.083f;
     p.y+=.069f*bell(ring/.199f)*pulse(60,66,86,111,t);
     return Vertex{p,blue,p};
   });
   for(int i=0;i<24;i++){
     float u=(t-64-rnd(3*i+7)*7)/(11+7*rnd(i+513));
     if(u<0||u>1)continue;
     float a=tau*rnd(i+44),r=.37f+.882f*u;
     V p{1.889f+r*sinf(a),sea+(.237f+.37f*rnd(i+9))*4*u*(1-u),.153f+r*cosf(a)};
     d.ell(GLOW,p,gray(.015f+.034f*rnd(i+14)),rgb(0xd7fcfa),{},12);
   }
   for(int i=0;i<38;i++){
      float x=-14.f+i*.741f;
      float y=.264f+.831f*rnd(2*i+19);
      d.box(SET,{x,sea+y*.5f,-13.56f+1.014f*bipolar(i+11)},{.389f,y*.5f,.434f},rgb(0x629b9e));
   }
 }
 void act(){wharf();machinery();chick();}
};
}
V Stage::background(float x,float y){
 float u=x/rw,v=y/rh;
 float sun=bell((u-.793f)/.185f)*bell((v-.515f)/.219f);
 return mix(rgb(0x6bc4cc),rgb(0xffd4a8),s(.017f,.773f,v))+V{136,73,29}*sun;
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 float view=sat(dot(n,eye)),fr=sq(1-view);
 V R=reflect(-eye,n);
 if(m==SKY){
   float sparkle=s(.371f,.714f,noise2(p.x*4+.052f*frame,p.z*13-.041f*frame));
   float refl=bell((p.x-3.69f)/1.973f);
   V c=mix(rgb(0x166676),rgb(0x70c5bf),s(-.53f,.59f,R.y));
   float under=bell((p.x-(3.411f-.201f*s(0,32,frame)-1.459f*s(35,59,frame)))/.611f)*s(71,61,frame);
   return c*(1-.47f*under)+V{249,201,133}*(sparkle*(.46f+.49f*refl)+.233f*refl);
 }
 if(m==SET)return mix(c,rgb(0xffd5ac),.421f+.15f*s(-9,9,p.x));
 if(m==GLOW)return c;
 if(m==EYE)return c*.49f+V{247,246,255}*s(.149f,.052f,len2(R-lamp));
 float incidence=dot(n,lamp);
 float vis=shade(p,n),occ=ao(x,y,n,z);
 float rim=pow4(sat(dot(n,norm(V{.754f,.409f,-.414f}))));
 float spec=pow8(sat(dot(R,lamp)));
 V light=V{.337f,.373f,.424f}+V{.879f,.704f,.546f}*(s(-.52f,.891f,incidence)*(.373f+.627f*vis));
 light+=V{.039f,.111f,.158f}*s(.01f,-1,n.y);
 V extra=V{234,147,57}*(.518f*rim)+V{156,224,238}*(.117f*fr);
 if(m==MATTE){
   extra+=V{49,41,31}*spec;
   c=c*(1+.031f*noise(uv*37));
 }
 if(m==HAIR){
   c=c*(1+.061f*noise(uv*91));
   extra+=V{82,51,0}*(fr+.26f*spec);
 }
 if(m==METAL||m==GLAZE){
   float strip=s(.02f,.218f,R.y)*s(.608f,.349f,R.y);
   extra+=V{91,112,122}*(.714f*strip+.239f*fr)+V{255,218,147}*(.619f*pow4(spec));
 }
 return (c*light+extra)*(.468f+.532f*occ);
}
void Stage::run(int f){
 frame=f;verts.clear();faces.clear();
 dock::Lift lift(*this);lift.act();
 V target{.038f-.32f*lift.turn,.057f+.177f*lift.turn,0};
 view({1.516f,1.693f,13.175f},target,10.621f-.779f*lift.turn,{0,.151f,.186f},19);
 sun({-.536f,.934f,.747f},{0,0,0},9.482f);
 grain=.814f;keep=1.841f;softness=.117f;vignette=.419f;aoStrength=.712f;bloom=.047f;
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage stage('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)stage.run(atoi(argv[4])+i);
 return 0;
}
