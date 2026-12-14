// DRACO. Painted and gilded relief on a single vellum leaf.
#include "atelier.hpp"
const V umber{62,29,23},indigo{17,34,82},rose{198,42,39},azurite{37,84,165},verdigris{44,143,110};
constexpr V up{0,0,1};
struct Leaf:Atelier{
 void floret(V p,float r,V colour,int n=6){
  for(int i=0;i<n;i++){
   float a=i*(2*pi/n)+.13f;
   oval(p+zrot({.57f*r,0,0},a),{r*.49f,r*.274f,r*.166f},colour,a,10);
  }
  gem(p+up*(r*.138f),r*.287f,gold,10);
 }
 void ivy(V a,float angle,float r,V colour){
  auto at=[&](float x,float y,float z=0){return a+zrot(V{x,y,z}*r,angle);};
  for(float side:{-1.f,1.f}){
   lance(at(.01f,0),at(.23f,.31f*side),at(.56f,.45f*side),at(.65f,.286f*side),r*.123f,colour,12,.51f);
   curve(at(.11f,.107f*side,.045f),at(.29f,.269f*side,.068f),at(.43f,.344f*side,.068f),at(.567f,.322f*side,.06f),.015f*r,.005f*r,chalk,9);
  }
  lance(at(0,0),at(.27f,.07f),at(.71f,-.17f),at(1,.13f),r*.173f,colour,15,.43f);
  curve(at(.09f,0,.07f),at(.35f,.03f,.08f),at(.67f,-.12f,.079f),at(.91f,.09f,.05f),r*.017f,r*.005f,chalk,10);
 }
 void diaper(){
  rect(-2.472f,-1.241f,.098f,1.241f,-.03f,umber);
  rect(-2.452f,-1.22f,.078f,1.22f,-.02f,gold);
  rect(-2.427f,-1.199f,.053f,1.199f,-.009f,red);
  rect(-2.373f,-1.146f,-.001f,1.146f,.001f,gold);
  rect(-2.349f,-1.122f,-.025f,1.122f,.011f,indigo);
  for(int j=0;j<=20;j++)for(int i=0;i<21;i++){
   float x=-2.288f+.11f*i,y=-1.064f+.106f*j;
   V col=((i+j)&1)?V{23,55,127}:V{26,68,148};
   block({x-.054f,y-.052f,.016f},{x+.054f,y-.052f,.016f},{x+.054f,y+.052f,.016f},{x-.054f,y+.052f,.016f},col,.005f);
   if((i+j)%2==0)gem({x,y,.02f},.009f,((i-j)&2)?chalk:gold,8);
  }
  for(int i=0;i<36;i++)for(float sgn:{-1.f,1.f}){
   gem({-2.405f+.0693f*i,sgn*1.171f,.009f},.0088f,chalk,8);
   if(i<34)gem({-1.187f+sgn*1.213f,-1.129f+.0685f*i,.009f},.0088f,chalk,8);
  }
 }
 V bowl(float t){
  if(t<.192f)return lerp3({-2.16f,.882f,.081f},{-1.07f,.882f,.081f},t/.192f);
  if(t>.808f)return lerp3({-1.07f,-.882f,.081f},{-2.16f,-.882f,.081f},(t-.808f)/.192f);
  float a=(t-.192f)*pi/.616f;
  return {-1.07f+.858f*sinf(a),.882f*cosf(a),.081f};
 }
 void initial(){
  diaper();
  for(auto setting:{V{.178f,.026f,0},V{.161f,.052f,1},V{.128f,.061f,2},V{.108f,.069f,3}}){
   auto rr=[&](float){return setting;};
   auto col=[&](float,float){return setting.z==0?umber:(setting.z==2?red:gold);};
   sweep([&](float t){return bowl(t);},rr,col,102,18);
   sweep([&](float t){return V{-1.926f,-.958f+t*1.916f,.086f};},rr,col,40,14);
  }
  for(int i=0;i<62;i++){
   V p=bowl((i+.5f)/62.f)+up*.071f;
   if(i%5==2)floret(p,.068f,i%2?lapis:rose,5);
   else{
    gem(p,.024f,umber,8);gem(p+up*.009f,.017f,chalk,8);
   }
  }
  for(int i=0;i<9;i++){
   V p{-1.926f,-.78f+.193f*i,.156f};
   floret(p,.081f,i%2?red:lapis,5);
  }
  for(float sg:{-1.f,1.f}){
   V p{-1.926f,sg*.88f,.15f};
   floret(p,.146f,red,7);
   ivy({-.07f,sg*.952f,.067f},sg>0?-2.41f:2.41f,.274f,red);
   ivy({-.166f,sg*1.052f,.068f},sg>0?-2.995f:2.995f,.29f,verdigris);
   floret({-.182f,sg*.948f,.098f},.076f,chalk,6);
  }
  for(int i=0;i<7;i++){
   float y=-.86f+.285f*i;
   V q{-2.204f,y,.063f};
   floret(q,.099f,i&1?gold:red,6);
   if(i<6)rod({-2.204f,y+.079f,.06f},{-2.204f,y+.212f,.06f},.015f,gold);
  }
 }
 // Cut strokes of Gothic minuscule. The raised capital and these four letters read together.
 void script(){
  const float y=.351f;
  for(float Y:{y-.055f,y+.584f})rod({.248f,Y,-.021f},{2.466f,Y,-.021f},.0048f,V{166,89,65},13);
  auto ink=[&](float x1,float y1,float x2,float y2,float w=.102f){
   V a{x1,y+y1,.001f},b{x2,y+y2,.001f},d{w,.054f,0};
   block(a-d*.5f,a+d*.5f,b+d*.5f,b-d*.5f,jet,.01f);
  };
  auto nib=[&](V a,V b,float w1,float w2){
   V k{0,y,.002f};
   V v=unit(cross(up,b-a));
   block(a+k-v*w1,a+k+v*w1,b+k+v*w2,b+k-v*w2,jet);
  };
  auto foot=[&](float l,float u){
   nib({l-.025f,u+.069f},{l+.052f,u},.063f,.047f);
   nib({l+.05f,u},{l+.168f,u+.101f},.042f,.006f);
  };
  auto lozenge=[&](float x,float u){
   block({x-.082f,y+u,0},{x,y+u+.082f,0},{x+.095f,y+u+.005f,0},{x+.006f,y+u-.082f,0},jet);
  };
  ink(.427f,.073f,.427f,.486f);foot(.427f,.022f);lozenge(.415f,.48f);nib({.276f,.424f},{.424f,.548f},.01f,.018f);
  nib({.452f,.347f},{.596f,.502f},.011f,.026f);lozenge(.617f,.484f);nib({.619f,.428f},{.754f,.505f},.015f,.004f);
  ink(1.082f,.062f,1.082f,.433f);foot(1.082f,.015f);
  nib({.839f,.514f},{1.108f,.421f},.047f,.061f);nib({.839f,.539f},{.765f,.411f},.025f,.005f);
  nib({1.064f,.352f},{.822f,.24f},.019f,.028f);ink(.828f,.098f,.828f,.238f);
  nib({.816f,.113f},{.921f,.018f},.061f,.04f);nib({.917f,.019f},{1.076f,.156f},.021f,.018f);
  ink(1.367f,.118f,1.367f,.411f);nib({1.33f,.38f},{1.517f,.532f},.023f,.026f);
  nib({1.498f,.511f},{1.644f,.432f},.048f,.067f);nib({1.347f,.118f},{1.525f,.023f},.064f,.049f);
  nib({1.52f,.021f},{1.715f,.163f},.03f,.006f);
  ink(1.839f,.112f,1.839f,.425f);ink(2.134f,.124f,2.134f,.427f);
  nib({1.8f,.395f},{1.99f,.535f},.021f,.028f);nib({1.968f,.513f},{2.156f,.427f},.047f,.06f);
  nib({1.817f,.115f},{2.019f,.025f},.06f,.05f);nib({1.996f,.012f},{2.176f,.145f},.038f,.019f);
  floret({2.344f,y+.197f,.016f},.066f,red,4);
 }
 void wing(float open){
  V a{-1.08f,-.255f,.19f};
  V b{-1.21f+.068f*open,.471f+.183f*open,.21f};
  V t[]={V{-1.661f,.393f+.224f*open,.224f},{-1.711f,.158f+.122f*open,.231f},{-1.655f,-.068f+.087f*open,.226f},{-1.496f,-.247f,.22f}};
  auto rib=[&](int i,float u){
   V left=i<4?t[i]:a;
   float lift=i<4?.082f:-.103f;
   return bez(b,b+(left-b)*.36f+V{-.054f,lift,.021f},left+V{.051f,.047f,.021f},left,u);
  };
  for(int i=0;i<4;i++){
   V left=t[i],right=i==3?a:t[i+1];
   V edge=lerp3(left,right,.5f)+(i==3?V{.01f,-.077f,0}:V{.157f,0,0});
   auto skin=[&](float u,float v){
    V q=lerp3(rib(i,u),rib(i+1,u),v);
    V pull=bez(left,edge,edge,right,v)-lerp3(left,right,v);
    return q+pull*sq(u)+up*(sinf(pi*u)*sinf(pi*v)*.024f);
   };
   grid(21,13,[&](float u,float v){
    V q=skin(u,v);
    float lift=sinf(.69f*pi*u)*sinf(pi*v);
    return Point{q,lerp3({118,16,24},{232,72,38},.17f+.74f*lift)};
   });
   sweep([&](float t){return rib(i,t)+up*.011f;},[](float u){float r=.021f-.015f*u;return V{r,r};},[](float,float){return gold;},16,8);
   curve(left+up*.006f,edge+up*.006f,edge+up*.006f,right+up*.006f,.009f,.006f,gold,13);
   for(int j=0;j<4;j++)gem(skin(.82f,.217f+j*.186f)+up*.006f,.0065f,chalk,7);
  }
  curve(a,a+V{-.231f,.18f,.021f},b+V{.131f,-.181f,.023f},b,.044f,.026f,leaf,25);
  curve(b,b+V{-.084f,.022f,.017f},b+V{-.153f,.053f,.021f},b+V{-.161f,.118f,.021f},.03f,0,gold,11);
 }
 V beast(){
  float wind=bell(f,34,15),puff=ease(31,57,f)-.4f*ease(70,116,f);
  float breath=.19f*sinf(.111f*f)+.38f;
  float reach=puff-.19f*wind-.128f*ease(98,143,f);
  float angle=.048f+.135f*wind-.357f*reach-.062f*ease(63,109,f);
  float jaw=.49f*(ease(32,45,f)-ease(58,73,f))+.039f;
  float eye=1-.92f*(bell(f,21,2.9f)+bell(f,121,3.5f));
  V head={-.76f+.355f*reach,.195f+.08f*wind-.076f*reach+.059f*breath,.302f+.074f*puff};
  auto at=[&](float x,float y,float z=0.f){return head+zrot({x,y,z},angle);};
  V root{-1.076f,-.277f,.271f};
  wing(.21f+.77f*bell(f,49,21)+.08f*breath);
  auto tail=[&](float t){return bez({-1.678f,-.113f+.044f*sinf(f*.104f),.357f},{-1.425f,-.826f,.292f},{-.637f,-.62f,.26f},root,t);};
  auto neck=[&](float t){return bez(root,root+V{.176f,.19f,.027f},head+V{-.341f,-.115f,.017f},head,t);};
  auto torso=[&](float t){return t<.5f?tail(t*2):neck(t*2-1);};
  auto size=[&](float t){return t<.49f?.011f+.151f*ease(-.08f,.47f,t):.161f-.085f*ease(.49f,.84f,t);};
  sweep(torso,[&](float t){return V{size(t),size(t)*.76f};},
        [&](float t,float u){return u>.32f&&t>.49f?V{224,169,76}:V{39,154,110};},90,24);
  V tailtip=tail(0);
  ivy(tailtip,1.91f,.126f,gold);
  for(int i=1;i<28;i++){
   float t=i/29.f;
   V p=torso(t),k=unit(torso(t+.002f)-torso(t-.002f)),side=unit(cross(up,k));
   float r=size(t);
   if(t>.53f){
    V a=p+side*(r*.86f)+up*.03f;
    curve(a,a+side*.031f,a+side*.056f-k*.012f,a+side*.08f-k*.061f,.026f,.001f,red,8);
   }
   for(int j=-1;j<=1;j++){
    float d=(j*.429f);
    V q=p+side*(r*d)+k*(j==0?.017f:0)+up*(r*.78f*sqrtf(1-d*d));
    float s=.207f*r;
    V col=j==-1?gold:(i&1?V{122,197,129}:V{83,176,112});
    oval(q,{s*.89f,s,.011f},col,atan2f(k.y,k.x),9);
   }
  }
  // A taloned foot grasps the gilded lower bow.
  V claw={-.731f,-.81f,.225f};
  V shoulder=neck(.127f)+up*.052f;
  V elbow={-.657f+.034f*reach,-.388f,.221f};
  curve(shoulder,shoulder+V{.122f,.07f,0},elbow+V{.037f,.158f,.061f},elbow,.067f,.046f,leaf,15);
  curve(elbow,elbow+V{.03f,-.114f,.044f},claw+V{-.073f,.146f,0},claw,.047f,.025f,verdigris,13);
  for(int i=-1;i<=1;i++){
   V tip=claw+V{.022f+.074f*i,-.057f+.029f*i,.003f};
   curve(claw,tip+V{0,.027f,.059f},tip,tip+V{.032f,-.004f,-.081f},.024f,.001f,gold,10);
  }
  V heel{-1.31f,-.609f,.245f};
  curve(root,{-1.32f,-.211f,.344f},{-1.5f,-.427f,.225f},heel,.115f,.053f,verdigris,20);
  curve(heel,{-1.261f,-.689f,.245f},{-1.361f,-.785f,.244f},{-1.351f,-.83f,.244f},.052f,.032f,leaf,11);
  for(int i=-1;i<=1;i++){
   V e{-1.337f+i*.089f,-.878f,.238f};
   curve({-1.351f,-.818f,.245f},e+V{-.019f,.01f,.024f},e,e+V{.038f,-.012f,-.068f},.025f,.002f,gold,10);
  }
  for(int i=0;i<2;i++){
   float dy=i*.046f;
   curve(at(-.074f,.089f+dy,-.061f+i*.07f),at(-.182f,.215f+dy),at(-.24f,.142f+dy),at(-.309f,.289f+dy),.048f,.001f,gold,15);
  }
  lance(at(-.069f,.035f,.071f),at(-.16f,.089f,.068f),at(-.252f,.042f,.038f),at(-.31f,.135f,.011f),.046f,red);
  oval(head,{.194f,.151f,.119f},verdigris,angle,26);
  V hinge=at(.064f,-.059f,.021f);
  auto mouth=[&](float x,float y,float z){return hinge+zrot({x,y,z},angle-jaw);};
  oval(mouth(.113f,-.041f,0),{.165f,.053f,.062f},V{211,150,60},angle-jaw,24);
  curve(mouth(.01f,.003f,.064f),mouth(.116f,.018f,.046f),mouth(.19f,.009f,.042f),mouth(.253f,.006f,.023f),.021f,.017f,red,12);
  oval(at(.169f,.018f,.031f),{.182f,.085f,.091f},leaf,angle,24);
  oval(at(.304f,.041f,.045f),{.071f,.073f,.066f},verdigris,angle,16);
  oval(at(.324f,.075f,.096f),{.021f,.013f,.014f},jet,angle+.48f,14);
  for(int i=0;i<4;i++){
   float x=.154f+i*.049f;
   curve(at(x,-.042f,.103f),at(x,-.063f,.087f),at(x-.007f,-.076f,.084f),at(x-.012f,-.099f,.069f),.015f,.001f,chalk,8);
  }
  curve(at(.109f,-.044f,.104f),at(.16f,-.063f,.101f),at(.22f,-.05f,.109f),at(.349f,-.015f,.091f),.009f,.005f,jet);
  V e=at(.053f,.066f,.125f);
  oval(e,{.064f,.056f*eye,.025f},gold,angle,20);
  oval(e+up*.009f,{.047f,.045f*eye,.024f},chalk,angle,18);
  oval(e+V{.015f,-.004f,.021f},{.022f,.035f*eye,.021f},jet,angle-.21f,16);
  gem(e+V{.023f,.01f*eye,.043f},.008f*eye,chalk,8);
  curve(at(-.037f,.104f,.121f),at(.014f,.143f,.131f),at(.078f,.148f,.122f),at(.128f,.097f,.106f),.018f,.008f,umber);
  for(int i=0;i<4;i++)gem(at(-.095f+.042f*i,-.019f,.123f),.011f,gold,8);
  return at(.341f,-.117f,.071f);
 }
 void garden(V nose){
  float arrive=ease(69,78,f),bloom=ease(73,118,f)+.05f*bell(f,118,8);
  float sway=.028f*sinf(.095f*f)*bloom;
  V heart{1.769f+sway,-.363f+.039f*bloom,.165f};
  curve({.083f,-1.113f,.021f},{.72f,-1.36f,.022f},{1.656f,-.813f,.026f},heart,.022f,.032f,leaf,38);
  curve({.092f,-1.086f,.042f},{.749f,-1.314f,.049f},{1.62f,-.77f,.053f},heart,.006f,.008f,gold,36);
  curve({1.108f,-.972f,.024f},{1.552f,-1.177f,.021f},{2.78f,-1.292f,.031f},{2.36f,-.532f,.042f},.021f,.009f,gold,39);
  curve({.411f,-1.122f,.052f},{.119f,-.64f,.043f},{.936f,-.461f,.039f},{.904f,-.794f,.045f},.022f,.008f,gold,31);
  ivy({.329f,-1.053f,.066f},1.56f,.355f,red);
  ivy({.618f,-1.14f,.072f},.964f,.367f,verdigris);
  ivy({1.278f,-.88f,.069f},2.436f,.458f,azurite);
  ivy({1.38f,-1.037f,.051f},-.171f,.403f,red);
  ivy({1.849f,-1.088f,.055f},.412f,.468f,leaf);
  ivy({2.377f,-.933f,.073f},1.295f,.348f,azurite);
  floret({.885f,-.768f,.075f},.11f,red,6);
  floret({2.397f,-.523f,.077f},.09f,gold,7);
  curve({.186f,-.459f,.021f},{.122f,-.647f,.025f},{.314f,-.687f,.044f},{.388f,-.876f,.042f},.006f,.011f,gold,19);
  floret({.185f,-.433f,.045f},.068f,lapis,5);
  for(int i=0;i<5;i++)gem({2.411f,.158f-i*.098f,.033f},.014f,gold,8);
  for(float s:{1.f,-1.f}){
   V dir{.177f*s,-.024f,.0f};
   lance(heart,heart+dir*.42f,heart+dir*.99f+V{0,.012f,0},heart+dir*1.19f+V{0,.104f,0},.043f,leaf);
  }
  if(f>41){
   float u=clamp((f-42)/34.f);
   auto flight=[&](float t){return bez(nose,{.629f,.111f,.461f},{1.324f,.284f,.307f},heart,t);};
   for(int i=0;i<16;i++){
    float v=u-.022f*i,amp=clamp((1.12f-u)*7.f)*ease(98,74,f);
    if(v<=0||amp<.02f)continue;
    V p=flight(v)+V{0,.056f*sinf(15*v+.17f*f),.052f}*(i/16.f);
    gem(p,(.036f-.0015f*i)*amp,i%3?gold:rose,11);
   }
   float g=.081f*ease(41,46,f);
   V star=flight(u)+up*.062f;
   gem(star,g,gold,20);
   if(f<82)for(int i=0;i<6;i++){
    V arm=zrot({1,0,0},pi*i/3.f+u*3.57f);
    float span=g*(.89f+1.02f*sinf(pi*u));
    curve(star+up*.071f,star+up*.074f+arm*(span*.493f),star+arm*(span*.731f)+up*.056f,star+arm*span+up*.037f,.022f,.001f,chalk,6);
   }
  }
  if(arrive<.001f)return;
  for(int ring=0;ring<2;ring++){
   int n=ring?7:10;
   float opening=ring?ease(83,119,f):bloom;
   float r=(ring?.304f:.514f)*(.09f*arrive+.91f*opening);
   for(int j=0;j<n;j++){
    float a=2*pi*j/n+.26f*ring+.48f*(1-opening);
    V axis=zrot({1,0,0},a),b=cross(up,axis);
    V p=heart+up*(ring*.051f+.022f);
    V X=axis*(r*.358f)+up*(.116f*(1-opening)),Y=b*(r*.263f),Z=unit(cross(X,Y))*(r*.087f);
    ellipse(p+axis*(r*.618f),X*1.063f,Y*1.067f,Z*.801f,gold,20);
    ellipse(p+axis*(r*.59f)+up*.013f,X,Y*.959f,Z,ring?V{236,66,40}:rose,19);
    curve(p+axis*(r*.336f)+up*.051f,p+axis*(r*.521f)+b*(r*.088f)+up*.068f,p+axis*(r*.687f)+up*.068f,p+axis*(r*.832f)+up*.039f,.009f*opening,.001f,ring?gold:V{255,155,87},9);
   }
  }
  gem(heart+up*.139f,.107f*bloom,gold,23);
  for(int i=0;i<8;i++)gem(heart+zrot({.062f*bloom,0,.212f},pi*i/4.f),.012f*bloom,umber,8);
 }
 void page(){
  initial();script();V spark=beast();garden(spark);
 }
};
void render(int w,int h,int f){
 int aa=2;
 float u=ease(-36,176,f);
 Studio studio(w*aa,h*aa,-.183f+.288f*u,.105f-.087f*u,5.67f-.236f*u);
 studio.time=f;
 Leaf leaf{{studio,float(f)}};leaf.page();
 studio.expose(aa);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)render(w,h,f);
 return fflush(stdout)!=0;
}
