// A chance to make a wish. One large pose, then the smallest possible reversal.
#include "craft.hpp"
namespace party{
const V terracotta=rgb(0xdc6d42),cheek=rgb(0xf0784b),skin=rgb(0xf99d62),chestnut=rgb(0x461d29),ink=rgb(0x211424);
const V lemon=rgb(0xffc833),white=rgb(0xffeed6),plum=rgb(0x2b275a),candy=rgb(0xef3056),blue=rgb(0x1ba7b9);
struct Birthday{
 Stage& d;float t,air,blow,brake,burn,see,rest,shock,flinch,lids,nod,smear,quiver,flame;
 V wick,origin;M rot;
 Birthday(Stage& d):d(d),t(d.frame){
   auto beat=[&](float a,float b,float c,float e){return pulse(a,b,c,e,t);};
   air=beat(15,42,54,65);
   blow=beat(54,64,74,87);
   brake=wind(t,63,11,.49f);
   burn=s(102,109,t);
   see=s(107,111,t);
   rest=beat(76,92,108,115);
   shock=beat(109,115,124,136);
   flinch=beat(111,115,124,142);
   lids=max({beat(9,11,12,15),beat(36,46,78,89),beat(98,100,102,105)});
   nod=.17f*air-.095f*blow+.06f*brake;
   smear=beat(54,58,59,62)+.8f*beat(109,112,113,116);
   quiver=wind(t,57,15,.45f)+.53f*wind(t,112,8,.62f);
   flame=1-s(64,68,t)+burn;
   wick={1.612f,.122f,.943f};
   origin={-.838f-.231f*air+.367f*blow+.091f*brake-.156f*flinch,-.137f+.064f*sinf(.072f*t)+.106f*air-.086f*blow+.093f*flinch,.018f};
   float yaw=.589f-.146f*air+.093f*blow-.327f*rest-.214f*shock-.328f*s(127,143,t);
   float pitch=.089f-.214f*air+.109f*blow+.037f*brake-.103f*flinch-.043f*rest;
   rot=ry(yaw)*rz(-.059f+.083f*rest+.031f*quiver)*rx(pitch);
 }
 void face(Rig h){
   // Long flat cuts across the jaw meet round cheek volumes. The upper skull leads the puff.
   int first=int(d.verts.size());
   auto chin=[&](float a,float b){
     float y=1.05f*sinf(b),r=powf(max(.00001f,cosf(b)),.52f);
     float width=.679f-.103f*y+.081f*bell((y+.64f)/.29f);
     float x=spow(sinf(a),.827f)*r*width,z=spow(cosf(a),.824f)*r*(.652f-.118f*y);
     float full=bell((y+.23f)/.371f)*(.058f+.313f*air);
     float cheekPlane=bell((abs(sinf(a))-.659f)/.436f)*s(.1f,.65f,cosf(a));
     x+=full*sinf(a)*(.72f+.28f*cheekPlane);
     z+=full*cheekPlane+.115f*s(.11f,.89f,cosf(a))*bell((y+.8f)/.242f);

     return V{x,y*(1-.094f*air+.041f*flinch),z};
   };
   h.patch(SKIN,148,91,[&](float u,float v){
      float a=(u-.5f)*tau,b=(v-.5f)*pi;
      V p=chin(a,b);
      float cheeks=bell((p.y+.246f)/.257f)*s(.1f,.5f,abs(p.x));
      return Vertex{p,mix(skin,cheek,.845f*cheeks),p};
   },true);
   for(float side:{-1.f,1.f}){
      h.egg(SKIN,{side*.667f,.015f,-.095f},{.181f,.249f,.145f},cheek,rz(side*-.19f));
      h.egg(SKIN,{side*.733f,.031f,.014f},{.082f,.128f,.054f},terracotta);
      float wide=.098f+.934f*shock+.319f*rest;
      V glance{.303f+.096f*see-.04f*rest,-.135f-.126f*shock,.956f};
      V gaze=mix(h.P(glance*5+V{0,.211f,.56f}),V{-.121f,.112f,8.14f},s(128,135,t));
      gaze+=Y*(.266f*rest-.138f*s(105,113,t));
      V anchor{side*.244f,.246f+.054f*flinch,.561f};
      h.ballEye(anchor,.227f,.183f+.085f*wide,.151f,gaze,lids,side*(.179f-.269f*shock),skin,chestnut,.485f-.103f*shock,.549f*(1-shock));
      float brow=.438f+.176f*shock+.116f*rest+.048f*side+.051f*air-.044f*blow;
      h.sculpt(HAIR,24,[&](float u){
         float y=brow+.112f*sinf(pi*u)-.021f*u+(.209f-.422f*shock)*(u-.5f);
         return V{side*(.021f+.541f*u),y,.682f-.312f*powf(u,2.4f)};
      },[&](float u){return V{.081f,.044f,0}*(1-.764f*u)*(.85f+.43f*sinf(pi*u));},chestnut);
      for(int i=0;i<4;i++){
        V a{side*(.272f+.089f*i),.853f-.093f*i,.059f};
        V b{side*(.642f+.099f*i),1.067f-.153f*i,-.12f};
        V c{side*(.73f+.083f*i),1.154f-.18f*i+.054f*quiver,-.383f};
        h.sculpt(HAIR,16,[&](float u){return bez(a,b,c,u);},[&](float u){return V{.154f,.193f,0}*powf(max(.0001f,1-u),.62f);},chestnut*(1+.116f*i));
      }
   }
   h.egg(HAIR,{0,.892f,-.031f},{.649f,.277f,.632f},chestnut);
   // A long hooked bridge, curling side-whiskers and a puckered mouth.
   h.sculpt(SKIN,38,[&](float u){
      return bez(V{0,.263f,.521f},V{0,.055f,.919f},V{0,-.093f,1.106f},V{0,-.187f,1.007f},u);
   },[&](float u){
     float r=(.093f+.106f*u)*powf(max(.0001f,1-pow4(u)),.41f);
     return V{r,r*.749f,0};
   },cheek,24);
   for(float side:{-1.f,1.f}){
      h.sculpt(HAIR,36,[&](float u){
        V a{-.026f*side,-.187f,.785f},b{side*(.266f+.105f*air),-.127f,.832f+.117f*air};
        V c{side*(.524f+.298f*air),-.563f+.239f*rest,.685f+.248f*air};
        V e{side*(.804f+.342f*air+.101f*quiver),-.207f+.237f*air+.123f*rest+.222f*quiver,.399f+.157f*air};
        return bez(a,b,c,e,u);
      },[&](float u){return V{.143f,.089f,0}*powf(max(.0001f,1-u),.55f);},chestnut,18);
   }
   V mouth{0,-.441f,.74f+.106f*blow+.064f*air};
   float purse=air+blow;
   float round=s(.0f,.58f,purse+.88f*shock);
   h.egg(SKIN,mouth,{.156f*round+.0001f,.109f*round+.0001f,.081f*round+.0001f},terracotta);
   h.sculpt(INK,28,[&](float u){
     float x=u*2-1;return V{(.276f-.201f*round)*x,-.464f+.024f*round+(.093f*rest-.059f)*x*x*(1-round),.753f+.079f*round+(.061f*air+.095f*blow)-.045f*x*x*(1-round)};
   },[&](float u){return V{.021f+.036f*round,.018f,0}*sqrtf(max(.0001f,sinf(pi*u)));},chestnut);
   // A miniature cone rocks a little later than the forehead.
   Rig hat=h.frame({-.212f,1.021f,-.166f},rz(.258f+.183f*quiver-.255f*blow-.174f*flinch));
   hat.patch(CLOTH,72,62,[&](float u,float v){
      float r=.272f*(1-v);V p{r*sinf(tau*u),v*.615f,r*cosf(tau*u)};
      return Vertex{p,mix(lemon,candy,s(.017f,.04f,frac(v*4))*s(.493f,.458f,frac(v*4))),p};
   },true);
   hat.egg(SILK,{0,.613f,0},gray(.086f),blue);
   for(int i=first;i<int(d.verts.size());i++){
      Vertex& f=d.verts[i];
      float factor=smear*.213f;
      f.p+=rot.z*(factor*(h.local(f.p).y+.226f));
      f.n=norm(f.n-rot.y*(factor*dot(rot.z,f.n)));
   }
 }
 void suit(){
   Rig r{d,{-.961f,-1.612f,-.812f},ry(.379f)*rz(-.057f-.121f*blow+.148f*air)};
   d.tube(SKIN,19,32,[&](float u){return mix(r.P({0,.174f,0}),origin-rot.y*.714f,u);},skin,.329f,.246f);
   r.egg(CLOTH,{0,-.245f,-.034f},{1.274f,.891f,.65f},plum,{},59);
   for(float side:{-1.f,1.f}){
     r.egg(CLOTH,{side*.195f,.301f,.298f},{.17f,.338f,.19f},white,rz(-.52f*side));
     r.egg(SILK,{side*.233f,.261f,.579f},{.183f,.165f,.085f},candy,rz(side*.247f));
   }
   r.egg(SILK,{0,.274f,.65f},gray(.105f),candy);
 }
 void cake(){
   Rig plate{d,{wick.x,-1.403f,wick.z},{}};
   plate.egg(SILK,{0,-.011f,0},{.979f,.103f,.979f},blue,{},72);
   d.solid(MATTE,plate.P({0,.028f,0}),plate.P({0,.737f,0}),.753f,candy,-1,60);
   for(float v:{.19f,.369f,.574f})d.solid(MATTE,plate.P({0,v,0}),plate.P({0,v+.059f,0}),.761f,white,-1,68);
   plate.egg(MATTE,{0,.748f,0},{.767f,.131f,.767f},white,{},80);
   for(int i=0;i<12;i++){
      float a=tau*i/12;
      V p{.638f*sinf(a),.784f,.638f*cosf(a)};
      plate.egg(MATTE,p,{.144f,.128f,.144f},white);
      plate.egg(GLAZE,p+Y*.12f,gray(.072f),i%2?candy:lemon);
   }
   V lean{.117f*blow+.034f*wind(t,78,7,.74f),0,0};
   d.grid(MATTE,68,72,[&](float u,float v){
      V p{.088f*sinf(tau*u),mix(-.57f,wick.y-.078f,v),.088f*cosf(tau*u)};
      return Vertex{p+V{wick.x,0,wick.z}+lean*v,mix(blue,white,s(.45f,.53f,frac(3*v-u))),p};
   },true);
   d.tube(INK,8,8,[&](float u){return wick+lean-Y*(1-u)*.122f;},ink,.013f);
   float range=flame*(1+.187f*arch(t,103,112));
   if(flame>.001f){
     d.grid(GLOW,40,30,[&](float u,float v){
       float radius=.124f*range*powf(max(.0001f,sinf(pi*v)),.54f)*(1.49f-v);
       V p=wick+lean+V{.628f*blow*range*powf(v,1.2f)+.053f*sq(v)*sinf(t*.361f),v*range*(.386f-.179f*blow),0};
       return Vertex{p+V{radius*sinf(tau*u),0,radius*cosf(tau*u)},mix(white,lemon,v),{u,v,0}};
     },true);
   }
   if(t>66&&t<110){
     float drift=s(81,108,t);
     d.loft(PANE,38,8,[&](float v){
       float u=mix(s(92,110,t),s(66,91,t),v);
       V p=wick+lean+V{u*(.79f-.49f*drift)+.097f*u*sinf(10*u-t*.182f),u*(.814f+.339f*drift),-.168f*u};
       float r=.019f*sqrtf(sat(sinf(pi*v)))*pulse(66,78,93,108,t);
       return Vertex{p,rgb(0xc2e3dd),gray(r)};
     });
   }
 }
 void act(){
   suit();face({d,origin,rot});cake();
   d.box(SET,{0,-1.622f,2.21f},{8,.124f,2.267f},rgb(0x186e83));
   d.box(SKY,{0,0,-4.32f},{8,5,.064f},rgb(0x2091ad));
 }
};
}
V Stage::background(float,float){return rgb(0x199ab6);}
V Stage::material(int m,V p,V n,V eye,V base,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 V R=reflect(-eye,n);
 if(m==SKY){
   float field=s(.71f,1.08f,p.x-.87f*p.y);
   float glow=bell((p.x+.74f)/4.16f)*bell(p.y/4.41f);
   float flame=(1-s(64,68,frame)+s(102,109,frame))*bell((p.x-2.54f-.469f*pulse(54,64,74,87,frame))/.594f)*bell((p.y-.24f+.159f*pulse(54,64,74,87,frame))/.642f);
   return mix(rgb(0x11547b),rgb(0x43d3d5),.26f+.35f*field+.47f*glow)+V{149,53,4}*flame;
 }
 if(m==GLOW)return mix(V{384,354,215},V{311,141,32},uv.y);
 if(m==PANE)return base;
 if(m==EYE)return irisPaint(n,eye,base,uv,party::ink,rgb(0x713e29),rgb(0xdb903d));
 if(m==INK)return base;
 float shadow=shade(p,n),occ=ao(x,y,n,z);
 float view=sat(dot(n,eye)),satin=sq(1-view);
 float front=dot(n,lamp),key=s(-.21f,.72f,front)*(.45f+.55f*shadow);
 float gloss=pow8(sat(dot(R,lamp)));
 float edge=pow4(sat(dot(n,norm(V{.879f,.441f,-.33f}))));
 V col=base*(V{.368f,.293f,.378f}+V{.76f,.667f,.541f}*key+V{.041f,.199f,.217f}*s(.38f,-1.f,n.y));
 V extra=V{243,181,86}*((.24f+.5f*satin)*edge);
 if(m==SKIN)extra+=V{43,13,2}*(satin+.622f*bell((front-.034f)/.48f))+V{28,21,15}*gloss;
 if(m==HAIR)extra+=V{67,35,33}*(.61f*gloss+.52f*satin);
 if(m==GLAZE||m==SILK)extra+=V{255,246,216}*(.539f*sq(gloss)+.224f*satin);
 if(m==CLOTH)col=col*(1+.037f*noise(uv*129));
 float fire=(1-s(64,68,frame)+s(102,109,frame))/(1+3*len2(p-V{1.61f,.215f,.943f}));
 return (col+extra+V{108,46,7}*fire)*(.535f+.465f*occ);
}
void Stage::run(int f){
 frame=f;verts.clear();faces.clear();
 party::Birthday party(*this);party.act();
 view({.074f,.383f,9.44f},{0,-.016f,0},7.41f-.121f*s(93,120,frame),{0,0,.443f},23);
 sun({-.68f,.912f,.661f},{0,0,0},6.6f);
 softness=.118f;aoStrength=.817f;grain=.819f;keep=.73f;vignette=.41f;bloom=.063f;
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage stage('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)stage.run(atoi(argv[4])+i);
 return 0;
}
