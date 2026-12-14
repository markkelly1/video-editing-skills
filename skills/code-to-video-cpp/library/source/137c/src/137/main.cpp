#include "craft.hpp"
// Morning duty. The bearing of the doorman and the behaviour of the hare disagree.
namespace hotel{
const V rust=rgb(0xc2743e),wheat=rgb(0xe79b53),cream=rgb(0xffdfab),rose=rgb(0xe38172);
const V navy=rgb(0x0f3941),wine=rgb(0x92283e),scarlet=rgb(0xd64a45),ink=rgb(0x351c23),gold=rgb(0xffc05d);
struct Porter{
 Stage& d;float t,spring,peek,frown,crouch,launch,catcher,split,pride,eyes,air,nod;
 V base;M turn;
 Porter(Stage& d):d(d),t(d.frame){
   auto phase=[&](float a,float b,float c,float e){return pulse(a,b,c,e,t);};
   peek=phase(12,20,24,32);
   frown=phase(21,30,38,46);
   crouch=phase(32,44,48,60);
   launch=s(44,54,t);
   spring=wind(t,53,10,.467f);
   catcher=wind(t,87,12,.47f);
   air=arch(t,54,87);
   split=s(58,79,t);
   pride=s(103,125,t);
   eyes=max({phase(7,10,11,14),phase(34,42,48,54),phase(85,88,90,95),phase(123,127,132,139)});
   nod=arch(t,120,140);
   base={-.407f+.131f*sinf(.041f*t)+.371f*split,-.206f-.199f*launch-.172f*crouch+.047f*spring-.073f*catcher-.056f*nod,.061f*crouch+.14f*nod};
   turn=ry(.286f-.218f*frown-.352f*split+.248f*pride)*rz(-.071f-.133f*peek+.099f*launch+.067f*spring-.081f*catcher-.132f*pride)*rx(-.046f+.206f*crouch-.132f*air+.175f*nod);
 }
 // Volumetric clumps with a sparse fringe of fine triangular guard hairs.
 template<class F>void coat(Rig r,int n,F sample){
   for(int i=0;i<n;i++){
     auto vertex=sample(rnd(i*33+71),rnd(i*57+27));
     V p=r.P(vertex.p),N=r.axes*vertex.n;
     V shaft=norm(N*.74f+V{bipolar(i+81)*.178f,-.83f,-.67f});
     M axes=orient(shaft);
     V v=vertex.col*(.782f+.339f*rnd(i+67));
     V b=p+shaft*(.017f+.029f*rnd(i+97));
     V a=p-N*.006f;
     int k=int(d.verts.size());
     for(int j=0;j<3;j++){
       V q=a+(axes.x*cosf(tau*j/3)+axes.y*sinf(tau*j/3))*.0039f;
       d.verts.push_back({q,v,vertex.p,N});
       d.faces.push_back({k+j,k+(j+1)%3,k+3,HAIR});
     }
     d.verts.push_back({b,v*1.13f,vertex.p,N});
   }
 }
 void head(Rig h){
   auto skull=[&](float u,float v){
     float a=(u-.5f)*tau,b=(v-.5f)*pi;
     V n{cosf(b)*sinf(a),sinf(b),cosf(b)*cosf(a)};
     V p=n*V{.792f,.761f,.722f};
     p.x*=1+.191f*bell((p.y+.192f)/.281f)-.137f*max(0.f,p.y);
     p.z+=.075f*bell((p.y+.161f)/.181f)*s(.31f,.84f,n.z);
     float blaze=s(.058f,.004f,abs(p.x)-(.099f-.052f*p.y))*s(.29f,.74f,n.z);
     V c=mix(rust,wheat,.49f+.39f*n.y);
     c=mix(c,cream,sat(blaze+s(-.112f,-.366f,p.y)));
     return Vertex{p,c,p,n};
   };
   h.patch(HAIR,129,81,skull,true);
   coat(h,11763,skull);
   V aim{.064f+.023f*air+.047f*split-.16f*pride,.032f+.441f*peek+.299f*frown+.392f*launch-.386f*pride,1};
   V target=h.P(aim*7+Z*.69f);
   float sniff=.018f*sinf(t*.479f)*(.5f+.5f*cosf(.139f*t));
   float gape=.178f*air+.08f*peek;
   h.egg(INK,{0,-.399f,.718f},{.178f,.073f+gape,.089f},ink);
   h.egg(SKIN,{0,-.432f-gape,.75f},{.11f,.046f,.056f},rose);
   for(float side:{-1.f,1.f}){
      h.egg(MATTE,{.044f*side,-.393f,.812f},{.042f,.078f,.025f},rgb(0xfff8e1),rz(-side*.07f));
      V jaw{side*.201f,-.241f+sniff+.034f*pride,.755f};
      h.egg(HAIR,jaw,{.302f,.207f,.208f},cream,rz(side*.153f),54);
      for(int i=0;i<7;i++){
        float a=i*2.4f;
        V p=jaw+V{side*(.07f+.057f*sinf(a)),cosf(a)*.057f,.191f};
        h.egg(HAIR,p,gray(.0095f),rust,{},10);
      }
      for(int i=0;i<5;i++){
        V p=jaw+V{side*.091f,(2-i)*.027f,.183f};
        V m=p+V{side*.529f,.109f-.069f*i,.074f};
        V q=p+V{side*(.856f-.046f*i),.181f-.102f*i+.082f*spring-.063f*catcher+.018f*sinf(.227f*t+i),-.146f};
        h.stroke(INK,21,[&](float u){return bez(p,m,q,u);},rgb(0xffead3),.0068f,.001f,6);
      }
      float brow=.418f+.085f*air+.084f*peek*side-.091f*frown+.044f*pride;
      V centre{side*.318f,.126f,.647f};
      h.ballEye(centre,.199f,.247f-.044f*frown+.037f*air,.155f,target,eyes,-side*.169f,wheat,ink,.717f-.12f*air,pride);
      h.sculpt(HAIR,22,[&](float u){
        float x=.169f+.361f*u;
        return V{side*x,brow+.063f*sinf(pi*u)+.113f*frown*(u-.5f)-.044f*u,.597f-.209f*u+.025f*air};
      },[&](float u){return V{.044f,.031f,0}*powf(max(.0001f,sinf(pi*u)),.44f);},rgb(0x683621));
   }
   h.patch(GLAZE,39,25,[&](float u,float v){
      float a=tau*u,b=pi*(v-.5f);
      V q{.117f*cosf(b)*sinf(a)*(.871f+.303f*sinf(b)),.077f*sinf(b),.072f*cosf(b)*cosf(a)};
      return Vertex{V{0,-.117f+sniff, .955f}+q,rgb(0x733640),q};
   },true);
 }
 float height(float side)const{
   float stretch=s(44+(side>0?0:2),54,t);
   return .741f+.122f*peek*(side<0)+stretch*(.922f+.077f*spring-.134f*catcher)-(side<0?.263f:.055f)*split;
 }
 V earTip(float side)const{
   float sp=s(40,61,t);
   return {side*(.303f+.103f*sp+.171f*split+.105f*spring+.077f*catcher),height(side),-.074f+.022f*spring};
 }
 void ears(Rig h,float side){
   auto ribbon=[&](float u,float v){
     float a=tau*u;
     V tip=earTip(side);
     V a0{side*.262f,.392f,-.115f};
     V middle{side*(.354f+.062f*spring+.107f*catcher),.5f*(tip.y+a0.y),-.326f+.285f*launch};
     V centre=bez(a0,middle,tip,v);
     float r=powf(max(.000001f,sinf(pi*v)),.584f)*(.799f+.355f*v);
     float x=sinf(a),z=cosf(a),width=.186f+.042f*launch;
     V p=centre+V{x*r*width,.0f,z*.101f*r};
     float inside=s(.809f,.546f,abs(x))*s(.17f,.35f,z)*pulse(.075f,.193f,.897f,.986f,v);
     p.z-=.047f*inside*r;
     V col=mix(mix(rust,cream,.32f*r),rose,inside);
     return Vertex{p,col,p,norm(V{x,sq(v),z})};
   };
   h.patch(HAIR,54,54,ribbon,true);
   coat(h,1098,ribbon);
 }
 void cap(Rig h){
   V L=earTip(-1),R=earTip(1);
   float roll=atan2f(R.y-L.y,R.x-L.x)+.27f*air;
   V p=mix(L,R,.5f)+Y*(-.013f+.466f*air)+X*(.139f*air);
   Rig hat=h.frame(p,rz(roll));
   // Plush velvet pillbox, gold piping and one central brass medallion.
   hat.egg(CLOTH,{0,.025f,0},{.716f,.078f,.636f},navy,{},60);
   hat.patch(CLOTH,87,26,[&](float u,float v){
      float a=tau*u;
      float r=.633f+.039f*sinf(pi*v)+.038f*v;
      V p{r*sinf(a),.033f+.445f*v,.891f*r*cosf(a)};
      return Vertex{p,mix(wine,scarlet,.41f*v),p};
   },true);
   for(int i:{0,1,2}){
      float r=i==2?.679f:.65f;
      hat.stroke(GOLD,78,[&](float u){return V{r*sinf(tau*u),i==2?.468f:.084f+.058f*i,.897f*r*cosf(tau*u)};},gold,i==1?.009f:.017f);
   }
   hat.egg(CLOTH,{0,.467f,0},{.685f,.061f,.604f},wine,{},60);
   hat.egg(GOLD,{0,.283f,.629f},{.088f,.104f,.026f},gold);
   hat.egg(GLAZE,{0,.283f,.651f},{.055f,.065f,.023f},navy);
 }
 void uniform(){
   Rig r{d,{base.x*.72f,-1.531f-.124f*crouch-.078f*launch,-.163f},ry(.164f-.143f*split)*rz(.028f+.031f*catcher)};
   d.tube(HAIR,12,27,[&](float u){return mix(r.P({0,.257f,0}),base-turn.y*.428f,u);},cream,.416f);
   r.egg(CLOTH,{0,-.221f,0},{1.125f,.769f,.612f},wine,{},67);
   r.egg(CLOTH,{0,.402f,0},{.634f,.208f,.531f},navy,{},57);
   r.stroke(GOLD,65,[&](float u){return V{.621f*sinf(tau*u),.351f,.52f*cosf(tau*u)};},gold,.021f);
   for(float side:{-1.f,1.f}){
      M axis=rz(-side*.294f);
      r.egg(CLOTH,{side*1.003f,-.251f,-.063f},{.248f,.537f,.344f},wine,rz(side*.271f),46);
      r.egg(CLOTH,{side*.832f,.247f,.007f},{.378f,.121f,.31f},navy,axis,39);
      for(int i=0;i<17;i++){
        float u=i/16.f;
        V p=V{side*.832f,.23f,.007f}+axis*V{side*.363f*cosf(pi*u),0,.288f*sinf(pi*u)};
        V q=p+V{side*.063f,-.138f+.037f*spring-.025f*catcher,.072f};
        r.stroke(GOLD,7,[&](float v){return bez(p,(p+q)*.5f+Z*.017f,q,v);},gold,.018f,.022f);
      }
      for(int i=0;i<3;i++){
        float y=.218f-i*.231f;
        float z=.612f*sqrtf(max(.01f,1-sq((y+.221f)/.769f)-sq(.331f/1.125f)));
        r.egg(GOLD,{side*.331f,y,z},{.061f,.061f,.032f},gold);
        r.stroke(GOLD,20,[&](float u){
           float x=.33f*u;
           return V{side*x,y-.036f*(1-u*u),.628f*sqrtf(max(.01f,1-sq((y+.221f-.036f*(1-u*u))/.769f)-sq(x/1.125f)))};
        },gold,.011f);
      }
   }
 }
 void stage(){
   d.box(SET,{0,0,-4.182f},{11,6,.175f},rgb(0x1c5354));
   for(float side:{-1.f,1.f}){
      d.box(SET,{side*3.169f,0,-3.91f},{.066f,6,.092f},gold);
      d.box(SET,{side*4.27f,0,-3.884f},{.978f,6,.146f},navy);
      d.box(SET,{side*3.573f,0,-3.654f},{.074f,6,.092f},gold);
      d.bar(GOLD,{side*3.67f,-1.36f,-3.031f},{side*3.67f,.543f,-3.031f},.053f,gold);
      d.ell(GLOW,{side*3.67f,.655f,-3.031f},{.317f,.704f,.31f},cream);
      for(float v:{-.044f,1.35f})d.ell(GOLD,{side*3.67f,v,-3.031f},{.235f,.092f,.21f},gold);
   }
 }
 void act(){
   Rig h{d,base,turn};
   ears(h,-1);ears(h,1);head(h);uniform();cap(h);stage();
 }
};
}
V Stage::background(float,float){return hotel::navy;}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 if(m==GLOW)return mix(V{260,165,98},V{298,242,172},s(0,.43f,n.z));
 if(m==SET){
    float glow=bell((abs(p.x)-3.7f)/.972f)*bell((p.y-.631f)/1.68f);
    return c*(.46f+.499f*bell(p.y/2.51f))+V{137,71,20}*glow;
 }
 if(m==EYE)return irisPaint(n,eye,c,uv,hotel::ink,rgb(0x482424),rgb(0xb57126));
 if(m==INK)return c;
 V R=reflect(-eye,n);
 float light=dot(n,lamp),side=s(-.46f,.912f,light),vis=shade(p,n),aoV=ao(x,y,n,z);
 float view=sat(dot(n,eye)),fr=sq(1-view);
 float spec=pow8(sat(dot(R,lamp)));
 float rim=pow4(sat(dot(n,norm(V{-.913f,.451f,-.371f}))));
 V illumination=V{.313f,.216f,.228f}+V{.774f,.709f,.656f}*(side*(.423f+.577f*vis))+V{.085f,.196f,.234f}*s(.43f,-.81f,n.x);
 V extra=V{255,198,113}*((.44f+.61f*fr)*rim);
 if(m==HAIR||m==SKIN){
    c=c*(1+.066f*noise(uv*V{131,71,118})+.034f*noise(uv*47));
    extra+=V{83,47,23}*(fr+.19f*spec);
 }
 if(m==CLOTH)c=c*(1+.042f*noise(uv*157));
 if(m==GOLD||m==GLAZE){
    extra+=V{255,219,141}*(.83f*sq(spec)+.47f*s(.24f,.66f,R.y)+.166f*fr);
 }
 return (c*illumination+extra)*(.52f+.48f*aoV);
}
void Stage::run(int f){
 frame=f;verts.clear();faces.clear();
 hotel::Porter actor(*this);
 actor.act();
 float follow=s(35,62,frame);
 V target{-.068f,-.314f+.517f*follow+.185f*actor.air,0};
 view({.056f,.193f,9.661f},target,6.11f+1.207f*follow+.452f*actor.air,actor.base+actor.turn.z*.663f,41);
 sun({.659f,.843f,.921f},{0,.07f,0},5.042f);
 keep=.685f;aoStrength=.671f;bloom=.064f;softness=.172f;grain=.896f;vignette=.407f;
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage stage('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)stage.run(atoi(argv[4])+i);
 return 0;
}
