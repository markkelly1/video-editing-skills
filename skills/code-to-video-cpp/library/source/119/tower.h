#pragma once
namespace tower{
enum {BASALT=161,SLATE,WINDOW,LANTERN,DRAPE,SHADE,FIGURE,CLASP,SCALE,CLOCKFACE,PEARL};
const Ink blocks(0x4d5278,BASALT),stone(0xa798a3,BASALT),copper(0x0c7d8d,SLATE),coal(0x1a1835,IRON),metal(0xd8965c,GILT),torch(0xffaf6e,LANTERN),tunic(0x181b30,FIGURE),hair(0x121025,FIGURE);
constexpr float wing=1.44f,story=1.57f,base=.44f,clockTop=base+3*story,deep=clockTop+story*3;
float blaze(float f){return 1-ease(128,134,f)+.168f*bell((f-131)*.91f);}
float draw(float f){return ease(98,123,f);}
float width(float f){return mix(.611f,-.026f,draw(f));}
template<size_t n>V travel(float f,const pair<float,V>(&anchors)[n]){
 for(unsigned j=1;j<n;j++){
   auto [a,u]=anchors[j-1];auto [b,v]=anchors[j];
   if(f>b)continue;
   auto [g,p]=anchors[j>1?j-2:0];auto [h,q]=anchors[min(j+1,unsigned(n-1))];
   float t=step(a,b,f);
   return mix(u,v,curve(t))+((v-p)*((1-t)/(b-g))-(q-u)*(t/(h-a)))*((b-a)*t*(1-t));
 }
 return anchors[n-1].second;
}
struct Tide:Light{
 float f;V eye;float under;
 Tide(float frame,V p):f(frame),eye(p){
   under=ease(.896f,-1.584f,eye.y);
   skyfill=mix(V(.57f,.55f,.994f),V(.314f,.938f,1.418f),under);
   key=mix(V(1.24f,.75f,.82f),V(.347f,1.13f,1.33f),under);
   bounce=mix(V(.46f,.14f,.41f),V(.093f,.267f,.502f),under);
   rim=mix(V(.83f,.57f,.83f),V(.19f,.68f,.794f),under);
   horizon=rgb(0x8074c1);zenith=rgb(0x0d285c);
   ambient=.632f;shine=.43f;occlusion=1.461f;
 }
 V evening(V ray)const{
  V d={ray.x,abs(ray.y),ray.z};
  float v=d.y;
  float m=d.x-.49f*v+.03f,vapor=noise(m*9-f*.0014f,v*33)+.39f*noise(m*27,v*88);
  V c=mix(rgb(0xff9080),rgb(0x935da2),ease(-.009f,.119f,v));
  c=mix(c,rgb(0x302d73),ease(.053f,.248f,v));
  c=mix(c,rgb(0x0d1644),ease(.17f,.43f,v));
  c+=V(.368f,.139f,.095f)*ease(.01f,.92f,vapor)*ease(.345f,.031f,v);
  float moon=len(d-unit(V(.589f,.135f,-1)));
  c+=V(1.64f,1.24f,.69f)*(.31f*bell(moon*7)+.172f*bell(moon*16)+.92f*ease(.056f,.054f,moon));
  return c;
 }
 V abyss(V ray)const{
   float height=ray.y-eye.y*.002f;
   float stripe=ray.x+.29f*ray.y+.04f*ray.x*ray.y+.016f*eye.y-.008f*eye.x;
   float g=.484f+.236f*cosf(26*stripe-.023f*f)+.101f*sinf(61*stripe+.052f*f)+.082f*cosf(105*stripe-.019f*f)+.073f*noise(77*stripe,.016f*f);
   float sun=ease(-.63f,.57f,height);
   V c=mix(rgb(0x011432),rgb(0x117392),sun);
   c+=V(.097f,.554f,.578f)*bell((stripe+.186f)*2.4f)*g*(.4f+sun);
   c+=V(.082f,.236f,.211f)*p4(sun)*g;
   return c;
 }
 V sky(V ray)const{return mix(evening(ray),abyss(ray),under);}
 V surface(Pixel a,const Raster&r)const{
   V p=a.p,n=a.n;
   float z=abs(p.y),u=p.x+.963f*p.z;
   float cold=p.y<0?under:0;
   auto kind=a.ink.mat;
   float heat=1-ease(73+z*1.3f,82+z*1.3f,f);
   float blaze0=blaze(f);
   if(kind==BASALT){
     float v=z*6.6f,x=(u+.192f*floorf(v))*2.71f;
     float seam=min(abs(.5f-fract(.5f+x))*2,abs(.5f-fract(.5f+v)));
     a.ink.color*=.776f+.104f*signedf(floorf(x),floorf(v))+.121f*ease(.008f,.089f,seam)+.162f*noise(6*u,12*z)+.094f*noise(61*u,84*z);
   }
   if(kind==SLATE){
     float v=z*9,x=(u+.153f*floorf(v))*3.3f;
     a.ink.color*=.843f+.11f*signedf(floorf(x),floorf(v))+.137f*ease(.072f,.66f,fract(v));
   }
   V c=paint(a,r);
   c*=mix(V(.54f,.489f,.716f),V(.52f,.728f,.83f),cold);
   if(kind==WINDOW||kind==CLOCKFACE){
     V c0=a.ink.color*(kind==CLOCKFACE?1.47f:1.51f+.287f*sin(p.y*5.486f-p.x*.792f));
     c=mix(rgb(0x0d2f42),c0,heat);
   }
   if(kind==LANTERN){
     float t=1+.151f*sin(p.y*3.17f+1.7f)+.132f*noise(u*2,z*3);
     c=mix(V(.046f,.119f,.219f),a.ink.color*(1.493f*t),blaze0);
   }
   if(kind==DRAPE||kind==SHADE){
     float x0=abs(p.x),v=p.y+deep+1.13f,fold=p.z-1.299f;
     float u0=(x0-width(f))*(1.71f/(.967f-width(f)));
     float a0=cosf(u0*14.58f*pi)*sinf(v*21.0f*pi);
     float chevron=p8(sat(.51f+.497f*a0));
     V fabric=a.ink.color*(.694f+.238f*sat(.5f+fold*6.46f)+.106f*noise(79*p.x,61*p.y))+V(.066f,.027f,.016f)*chevron;
     c=mix(fabric*V(.217f,.571f,1.083f),fabric*V(1.416f,1.164f,.936f),blaze0);
     c*=.31f+.739f*sat(a.nv)+.337f*sat(.5f+fold*8);
   }
   if(kind==FIGURE){
      c+=a.ink.color*V(.368f,.214f,.096f)*sat(n.z)*blaze0;
      c+=V(.82f,.34f,.084f)*p4(1-a.nv)*blaze0*(.209f+.793f*sat(n.y));
   }
   if(kind==CLASP)c+=V(.877f,.437f,.132f)*(.294f+.61f*blaze0);
   if(kind==SCALE)c+=V(.719f,.426f,.154f)*sat(.56f+.51f*n.y)*.42f;
   if(kind==PEARL)c=V(.089f,.58f,.634f)*(.698f+.453f*sq(1-a.nv))+V(.73f,.956f,.92f)*p8(sat(n.y));
   if(p.y<0 && kind!=FIGURE && kind!=LANTERN){
      float wave=p.x*1.73f-p.y*.381f+.638f*p.z;
      float caustic=sin(wave+f*.061f)+.62f*cosf(.93f*wave-p.y*.82f-f*.023f)+.213f*sin(wave*2.66f+u*.71f-f*.029f);
      c+=V(.137f,.527f,.627f)*(.119f+.518f*bell(caustic*4.886f))*cold*sat(.39f+.61f*n.y);
      V delta=p-V(0,-deep-1.004f,1.21f);
      if(kind==BASALT||kind==SLATE||kind==GILT||kind==IRON)
       c+=V(1.03f,.396f,.061f)*(blaze0*.39f*bell(delta.y*.812f)*bell(delta.x*.951f)*bell(delta.z)*(.391f+.572f*sat(n.z)));
   }
   if(a.d>24)c=mix(c,evening(a.ray)*V(.69f,.56f,.689f),.89f*ease(21,68,a.d));
   if(under>0){
    if((abs(p.x)>3.1f||p.z< -3.1f)&&p.z<0){
      c=mix(c,abyss(a.ray),ease(72,99,f));
    }
    float fog=1-expf(-.024f*max(0.f,a.d-2.7f));
    c=mix(c,abyss(a.ray),under*sat(fog*(p.y>0?2.039f:1.06f)));
   }
   return c;
 }
};

// The sea-facing room is built upright beneath the inverted clock rooms.
// The ends of both arm chains use the same point as the leading gather.
void tenant(Shape&s,Basis b,float f){
 float reach=ease(79,98,f),close=draw(f),turn=.43f*sin(.097f*f+.19f);
 float lean=.118f*pulse(79,96,116,125,f);
 Basis body=b.shift({.076f*sinf(.097f*f),-.959f,.796f+lean}).roll(.034f*cosf(.12f*f));
 s.turn(body,{{0,.352f,.201f},{.094f,.311f,.168f},{.268f,.206f,.147f},{.422f,.195f,.134f},{.555f,.236f,.173f},{.684f,.216f,.148f},{.727f,.156f,.11f},{.748f,.041f,.046f}},tunic,31);
 s.turn(body,{{.721f,.149f,.105f},{.788f,.121f,.091f},{.856f,.074f,.061f}},Ink(0x9d503d,FIGURE),24);
 for(int i=0;i<5;i++)s.ball(body.at(0,.218f+i*.088f,.163f),.017f,{0xd38939,CLASP},10,7);
 Basis head=body.shift({0,.95f-.046f*close,0}).yaw(turn).pitch(-.081f+.172f*close).roll(-.091f*turn);
 s.oval(head,O,{.171f,.204f,.16f},{0x6b3429,FIGURE},28,19);
 s.oval(head,{0,.071f,-.047f},{.196f,.198f,.184f},hair,25,17);
 s.oval(head,{.043f,.236f,-.106f},{.117f,.099f,.124f},hair,20,13);
 s.torus(head.at(.05f,.19f,-.108f),head.x,head.z,.109f,.013f,metal,22,6);
 s.oval(head,{0,-.011f,.144f},{.032f,.051f,.049f},{0x854030,FIGURE},14,9);
 s.wire(head.at(-.041f,-.083f,.139f),head.at(0,-.112f,.155f),head.at(.041f,-.083f,.139f),.007f,Ink(0xd05235,FIGURE),9,5);
 for(int k:{-1,1}){
   s.oval(head,{k*.163f,-.039f,.009f},{.037f,.051f,.03f},{0x9e4c29,FIGURE});
   s.ball(head.at(k*.182f,-.089f,.023f),.018f,{ivory,CLASP});
   s.oval(head.roll(k*.406f),{k*.139f,.089f,.096f},{.063f,.097f,.052f},hair);
   s.oval(head,{k*.071f,.022f,.144f},{.026f,.021f,.013f},{0x7a4827,FIGURE},12,9);
   s.ball(head.at(k*.071f,.023f,.155f),.013f,hair);
   s.ball(head.at(k*.074f-.007f,.03f,.168f),.006f,Ink(0xeba158,CLASP),8,5);
   s.wire(head.at(k*.041f,.081f,.146f),head.at(k*.086f,.117f,.147f),head.at(k*.114f,.091f,.116f),.012f,hair,8,6);
   s.torus(head.at(k*.071f,.022f,.148f),head.x,head.y,.056f,.008f,metal,20,6);
   s.wire(head.at(k*.13f,.032f,.146f),head.at(k*.17f,.053f,.106f),head.at(k*.167f,.051f,.026f),.008f,metal,6,5);
   V shoulder=body.at(k*.188f,.643f,.004f);
   float release=ease(114,123,f);
   V grab=b.at(k*(width(f)+.029f),-.148f+.056f*k+.057f*sinf(close*pi),1.264f-.218f*release);
   V hand=mix(body.at(k*.254f,.145f,.193f),grab,reach);
   V wrist=hand+V(-k*.011f,-.082f,-.074f);
   V elbow=joint(shoulder,wrist,V(k*.424f,-1,-.061f),.318f,.318f);
   elbow.z=min(elbow.z,1.083f);
   s.loft({{shoulder+Y*.043f,.035f,.056f},{shoulder,.09f,.092f},{mix(shoulder,elbow,.381f),.099f,.093f},{elbow,.063f,.069f},
     {mix(elbow,wrist,.59f),.087f,.082f},{wrist,.071f,.059f}},Z,tunic,15,3);
   s.tube(mix(elbow,wrist,.83f),wrist,.073f,.069f,{0xbc7d60,FIGURE},14);
   s.oval(hand,X*.059f,Y*.068f,Z*.056f,{0x80462d,FIGURE},15,9);
   for(int j=0;j<4;j++){
     V p=hand+Y*(.018f*j-.032f);
     s.wire(p-X*k*.021f,p+Z*.089f-X*k*.041f,p+Z*.078f+X*k*.034f,.012f,Ink(0x995236,FIGURE),7,5);
   }
 }
 s.rod(head.at(-.017f,.032f,.169f),head.at(.017f,.032f,.169f),.007f,metal,8);
}
void chamber(Shape&s,Basis b,float f){
 s.box(b,{0,0,-.57f},{2.88f,2.272f,1.74f},blocks);
 s.box(b,{0,0,.301f},{2.17f,2.188f,.051f},torch);
 // Ceiling transom with little fan lights, lit sill and inset panels.
 for(int k:{-1,1}){
   s.box(b,{1.214f*k,0,.812f},{.458f,2.21f,1.19f},blocks);
   s.box(b,{0,1.041f*k,.814f},{2.17f,.238f,1.25f},blocks);
   s.slab(b,{1.004f*k,0,1.42f},{.137f,1.946f,.136f},.031f,stone);
   s.rod(b.at(k*1.109f,-.96f,1.473f),b.at(k*1.109f,.96f,1.473f),.059f,copper,13);
   for(int i=0;i<13;i++){
     s.slab(b,{1.318f*k,-.911f+.15f*i,1.437f},{.247f,.146f,.159f},.016f,i%2?stone:blocks);
   }
   for(float h:{-.92f,-.824f,.478f,.57f,.902f}){
     s.turn(b.shift({k*1.109f,h,1.476f}),{{-.042f,.073f},{-.02f,.102f},{.027f,.094f},{.048f,.069f}},metal,15);
   }
 }
 s.slab(b,{0,-.937f,1.426f},{2.54f,.152f,.5f},.037f,stone);
 s.slab(b,{0,.966f,1.441f},{2.851f,.126f,.286f},.036f,stone);
 s.box(b,{0,.504f,1.407f},{2.052f,.067f,.128f},coal);
 s.rod(b.at(-.977f,.527f,1.476f),b.at(.977f,.527f,1.476f),.021f,metal,10);
 s.box(b,{0,.72f,1.319f},{2.043f,.394f,.047f},torch);
 for(int i=-5;i<=5;i++){
    float a=i*.221f;
    s.rod(b.at(.18f*sinf(a),.5f+.033f*cosf(a),1.382f),b.at(i*.185f,.924f,1.382f),.017f,coal,7);
 }
 for(float r:{.191f,.29f,.377f}){
    s.torus(b.at(0,.511f,1.396f),X,Y,r,.014f,metal,33,6,0,pi);
 }
 for(int k:{-1,1})s.torus(b.at(k*.668f,.506f,1.398f),X,Y,.292f,.017f,metal,27,6,0,pi);
 s.ball(b.at(0,.519f,1.417f),.078f,metal,20,11);
 tenant(s,b,f);
 float x0=width(f);
 
 for(int k:{-1,1}){
   auto cloth=[&](float u,float v){
    float lag=.117f*sin(pi*draw(f))*sq(1-v);
    float low=.024f*sin(pi*v)*sq(1-draw(f));
    float x=mix(x0+lag+low,1.019f,u);
    float theta=u*tau*6+.899f*(v-.5f)+1.13f*sin(pi*v)*draw(f);
    return b.at(k*x,-.916f+v*1.434f,1.286f+(.034f+.036f*draw(f))*(.87f+.13f*cosf(v*6))*sinf(theta));
   };
   s.mesh(112,34,cloth,Ink(0x9c253e,DRAPE));
   s.sweep([&](float v){return cloth(.003f,v)+Z*.018f;},[](float){return .016f;},metal,39,8);
   for(float v:{.076f,.112f,.848f,.901f})s.sweep([&](float u){return cloth(u,v)+Z*.012f;},[](float){return .009f;},metal,110,6);
   for(int i=0;i<9;i++){
    V h=cloth(i/8.f,.848f);
    s.rod(h,h-Y*.049f,.005f,metal,6);
    s.ball(h-Y*.057f,.012f,metal,7,4);
   }
 }
 // Carried by the outer ledge, openwork just below the hands.
 for(int i=-8;i<=8;i++){
   V p=b.at(.132f*i,-.869f,1.632f);
   s.turn({p},{{0,.024f},{.04f,.033f},{.14f,.014f},{.206f,.019f},{.242f,.014f},{.302f,.026f}},coal,9);
   if(i<8)s.torus(p+X*.066f+Y*.187f,X,Y,.057f,.009f,metal,13,5);
 }
 s.rod(b.at(-1.129f,-.565f,1.639f),b.at(1.129f,-.565f,1.639f),.031f,metal,16);
 for(int k:{-1,1})s.ball(b.at(k*1.104f,-.567f,1.635f),.069f,copper,13,8);
}

void guard(Shape&s,Basis b,float depth){
 for(int k:{-1,1}){
   s.box(b,{0,0,k*depth},{2*depth+.04f,.062f,.088f},metal);
   s.box(b,{k*depth,0,0},{.088f,.062f,2*depth},metal);
   for(int j=-5;j<=5;j++){
     float x=j*depth/5.5f;
     s.box(b,{x,-.133f,k*depth},{.031f,.263f,.04f},coal);
     s.box(b,{k*depth,-.133f,x},{.04f,.263f,.031f},coal);
   }
 }
}
void room(Shape&s,Basis b,int idx){
 s.box(b,{0,.774f,0},{2*wing,story,2*wing},idx==2?stone:blocks);
 for(float y:{.012f,.119f,1.484f}){
   float d=y<.09f?3.221f:3.036f;
   s.slab(b,{0,y,0},{d,.107f,d},.029f,y>.09f?stone:copper);
 }
 for(int k:{-1,1})for(int j:{-1,1}){
  Basis u=b.shift({k*1.384f,.079f,j*1.384f});
  s.turn(u,{{.019f,.186f},{.207f,.164f},{.251f,.106f},{1.192f,.102f},{1.218f,.151f},{1.302f,.149f},{1.387f,.174f}},stone,13);
  s.torus(u.at(0,1.196f),u.x,u.z,.142f,.022f,metal,12,5);
 }
 for(int j:{-1,0,1}){
   Basis side=b.yaw(.5f*pi*j).shift({0,0,wing});
   for(int i=-3;i<=3;i++)s.box(side,{i*.38f,1.37f,.025f},{.208f,.142f,.118f},stone);
   if(idx==2){
     V p=side.at(0,.743f,.061f);
     s.rod(p-Z*.011f,p+side.z*.062f,.65f,copper,44);
     s.rod(p+side.z*.063f,p+side.z*.081f,.557f,{0xffbf60,CLOCKFACE},55);
     s.torus(p+side.z*.093f,side.x,side.y,.582f,.043f,metal,47,7);
     for(int d=0;d<12;d++){
       Basis q=side.shift({0,.743f,.163f}).roll(d*pi/6);
       s.box(q,{0,.447f,0},{.061f,.127f,.032f},coal);
     }
     for(float a:{-.91f,1.27f}){
       Basis q=side.shift({0,.743f,.184f}).roll(a);
       s.box(q,{0,.132f,0},{.047f,a>0?.482f:.599f,.036f},coal);
     }
     s.ball(side.at(0,.743f,.219f),.073f,metal);
     for(int k:{-1,1}){
       V lamp=side.at(k*1.012f,.841f,.084f);
       s.oval(lamp,side.x*.106f,side.y*.241f,side.z*.103f,{0xff913a,WINDOW},13,8);
       for(float h:{-.24f,.238f})s.ball(lamp+side.y*h,.09f,metal);
     }
   }else for(int i=-1;i<=1;i++){
     float x=.777f*i;Basis window=side.shift({x,.307f,.037f});
     float e=.692f+.334f*randf(idx*27+i*41,j*131);
     Ink lamp(V(1.32f,.629f,.221f)*e,WINDOW);
     s.box(window,{0,.304f,0},{.494f,.621f,.033f},lamp);
     s.rod(window.at(0,.606f,0),window.at(0,.606f,.016f),.247f,lamp,18);
     s.torus(window.at(0,.609f,.058f),window.x,window.y,.268f,.044f,stone,17,6,0,pi);
     for(int k:{-1,1})s.rod(window.at(k*.267f,0,.058f),window.at(k*.267f,.615f,.058f),.047f,stone,7);
     s.box(window,{0,.391f,.038f},{.036f,.817f,.037f},coal);
     s.box(window,{0,.586f,.039f},{.501f,.02f,.039f},coal);
     s.slab(window,{0,-.006f,.016f},{.66f,.074f,.268f},.023f,stone);
     if((j+i+idx)%3==0){
       s.oval(window,{.12f,.362f,.021f},{.081f,.081f,.022f},hair,9,6);
       s.oval(window,{.116f,.149f,.023f},{.12f,.172f,.021f},tunic,9,6);
     }
   }
 }
 if(idx!=2)guard(s,b.shift({0,.391f,0}),1.58f);
}
void crown(Shape&s,Basis b){
 s.slab(b,{0,.038f,0},{3.44f,.184f,3.44f},.043f,stone);
 s.turn(b,{{.132f,1.637f},{.281f,1.51f},{.708f,1.182f},{.946f,.979f},{1.162f,.643f},{1.27f,.332f}},copper,32,.239f,false);
 for(int j=0;j<12;j++){
    float a=j*tau/12;V p{super(cosf(a),.239f),0,super(sinf(a),.239f)};
    s.wire(b.at(p*1.64f+Y*.131f),b.at(p*1.022f+Y*1.148f),b.at(p*.306f+Y*1.266f),.028f,metal,11,6);
 }
 s.turn(b,{{1.195f,.389f},{1.27f,.43f},{1.32f,.253f},{1.681f,.19f},{1.77f,.274f},{1.96f,.087f},{2.195f,.015f}},metal,20);
 s.ball(b.at(0,2.16f),.102f,{0xffae58,WINDOW},15,9);
 for(int k:{-1,1})for(int j:{-1,1}){
   Basis t=b.shift({1.393f*k,0,1.393f*j});
   s.turn(t,{{.071f,.211f},{.341f,.132f},{.581f,.16f},{.966f,.014f}},copper,14);
   s.ball(t.at(0,.936f),.067f,metal);
 }
}
void spire(Shape&s,bool below,float f){
 Basis b{O,X,below?-Y:Y,Z};
 s.slab(b,{0,.082f,0},{3.789f,.216f,3.789f},.05f,blocks);
 s.slab(b,{0,.302f,0},{3.503f,.251f,3.503f},.059f,stone);
 for(int j=0;j<3;j++)room(s,b.shift({0,base+j*story,0}),j);
 float y=clockTop;
 if(below&&!control)for(int j=0;j<4;j++){
   float start=14+14*j;
   float t=ease(start,start+21,f);
   if(t<.0001f)break;
   size_t before=s.tris.size();
   if(j<3)room(s,b.shift({0,y,0}),j+3);else chamber(s,{{0,-y-1.13f,0}},f);
   for(size_t i=before;i<s.tris.size();i++){
     Face& g=s.tris[i];
     for(V*p:{&g.p,&g.q,&g.r})p->y=-y+(p->y+y)*t;
     for(V*p:{&g.n,&g.l,&g.k}){p->y/=t;*p=unit(*p);}
   }
   y+=t*(j<3?story:2.26f);
 }
 crown(s,b.shift({0,y,0}));
}
void town(Shape&s){
 for(int j=0;j<38;j++){
   int a=j<19?j-9:j-28;
   float x=4.017f*a+1.7f*signedf(j,5),z=(j<19?-11:-23)-5.9f*randf(j);
   float h=2+4*randf(j,7)+(j>=19?3.14f:0);
   Basis b=Basis{{x,0,z}}.yaw(.267f*signedf(j,98));
   float w=3.4f+1.4f*randf(j,424);
   s.box(b,{0,h*.495f,0},{w,h,3.45f},Ink(0x605570,BASALT));
   s.turn(b.shift({0,h,0}),{{0,w*.541f,1.871f},{.24f,w*.46f,1.521f},{1.84f,.334f,.221f}},Ink(0x382e55,SLATE),12,.372f,false);
   for(float k=1;k<h-.35f;k+=1.26f)for(int i=-2;i<=2;i++){
     float x=i*.197f*w;
     Ink ink(V(.993f,.637f,.322f)*(.49f+.523f*randf(j*7+i,k*9)),WINDOW);
     if(randf(j*11+i,k*137)<.23f)ink=coal;
     s.box(b,{x,k,1.748f},{.351f,.719f,.074f},ink);
     s.box(b,{x,k-.381f,1.784f},{.43f,.087f,.173f},blocks);
   }
   if(j%4==0){
     s.turn(b.shift({1.131f,h-.3f,.644f}),{{0,.483f},{2,.521f},{2.461f,.64f},{3.69f,.046f}},blocks,10,1,false);
     s.ball(b.at(1.131f,h+3.37f,.644f),.083f,torch);
   }
 }
 for(int k:{-1,1}){
  for(int j=0;j<=6;j++){
   float x=k*(3.923f+j*4.792f);
   Basis b{{x,.123f,-1.651f}};
   s.ring(b.p,X,Y,1.881f,2.488f,0,pi,1.438f,blocks,31);
   s.box(b,{0,2.516f,0},{4.805f,.29f,1.455f},stone);
   for(int i=0;i<13;i++)s.box(b,{(i-6)*.369f,2.879f,.641f},{.087f,.531f,.083f},coal);
   s.rod(b.at(-2.41f,3.092f,.641f),b.at(2.414f,3.092f,.641f),.058f,metal,8);
   Basis p=b.shift({k*2.395f,0,0});
   s.box(p,{0,1.118f,0},{.794f,2.518f,1.581f},blocks);
   s.turn(p,{{.016f,.688f},{.772f,.524f},{2.401f,.387f},{2.659f,.484f},{2.701f,.118f},{3.851f,.08f},{3.952f,.241f}},coal,10,1,false);
   s.oval(p,{0,4.131f,0},{.181f,.351f,.181f},Ink(0xffa85f,WINDOW),10,7);
   s.turn(p,{{4.433f,.277f},{4.54f,.261f},{4.793f,.049f}},coal,10);
  }
 }
 size_t n=s.tris.size();
 for(size_t i=0;i<n;i++){
   Face g=s.tris[i];
   for(V*p:{&g.p,&g.q,&g.r,&g.n,&g.l,&g.k})p->y*=-1;
   s.tris.push_back(g);
 }
}

void fish(Shape&s,Basis b,float t,float size,int seed){
 b.x*=size;b.y*=size;b.z*=size;
 float beat=sin(t*.45f+seed);
 Ink kin=seed%2?Ink(0xf2a13d,SCALE):Ink(0xde5132,SCALE);
 auto path=[&](float u){return b.at(1-1.851f*u,.037f*sin(t*.251f+u*6),.378f*sq(u)*sin(t*.46f-5*u));};
 s.mesh(23,14,[&](float v,float u){
   float r=super(sin(pi*u),.699f)*(1.362f-.714f*u);
   return path(u)+b.y*(.496f*r*cosf(v*tau))+b.z*(.207f*r*sinf(v*tau));
 },[&](float,float u){return abs(u-.361f)<.036f||abs(u-.719f)<.066f?Ink(0x1d3040):kin;},true);
 for(int k:{-1,1}){
  V p=path(.191f)+b.z*(.151f*k)+b.y*.124f;
  s.ball(p,.072f*size,coal,8,5);
  s.ball(p+b.z*(.052f*k)+b.y*.023f,.026f*size,torch,6,4);
  s.leaf(path(.321f)+b.z*(.149f*k),path(.526f)+b.z*(.564f*k)+b.y*.083f*beat,path(.664f)+b.z*(.492f*k)+b.y*.083f,.128f*size,.451f,kin);
  V a=path(.899f);
  s.mesh(7,5,[&](float u,float v){
    return a+b.x*(-u*(.432f+.191f*v))+b.z*(.304f*u*beat)+b.y*(k*(.07f+v*(.071f+.369f*u)));
  },kin);
 }
}
void shoal(Shape&s,float f){
 for(int j=0;j<23;j++){
    float depth=-4.29f-5.59f*randf(j,54);
    float z=3.151f+5.f*randf(j);
    float x=(f-64)*.21f+7.619f*signedf(j,32);
    if(abs(x)>13||f<22)continue;
    V p{x,depth+.328f*sinf(.08f*f+j),z};
    fish(s,Basis{p}.pitch(.036f*sinf(f*.034f)).roll(.098f*sinf(.094f*f+j)).yaw(-.331f),f+j,.104f+.105f*randf(j,34),j);
 }
 for(int j=0;j<19;j++){
  float u=f*.038f+j*1.93f;
  V p={signedf(j)*5.91f+.2f*cosf(u*1.45f),-13.71f+f*.051f+signedf(j,33)*3.51f,2.3f+randf(j)*4};
  for(int i=0;i<5;i++)s.ball(p+V(.08f*sin(i*5+u),.171f*i,.07f*cosf(u+i)),.016f+.034f*randf(j,i),{0x53bfbf,PEARL},8,6);
 }
 if(f>103){
   for(int i=0;i<2;i++){
     V p={-2.917f+.088f*(f-103-6*i),-11.341f+.284f*i+.117f*sin(f*.091f+i),2.102f+i*.39f};
     fish(s,Basis{p}.roll(.176f*sinf(.107f*f+i)).yaw(-.23f),f+i,.118f-.031f*i,19+i);
   }
 }
}
void surface(Print&out,const Tide& sh){
 V eye=sh.eye;
 if(eye.y< -11)return;
 Frame t=out.film;
 float f=sh.f,w=out.w,h=out.h;
 for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){
  int id=y*out.w+x;
  V d=out.primary(x,y);
  float skim=bell(eye.y*2.33f)*bell((d.y+eye.y*.47f+.0051f*sinf(x*.079f+f*.38f))*19);
  if(skim>.001f){
    V c=t.bilerp(x,y+.025f*h*skim);
    out.film.pix[id]=mix(t.pix[id],c*.91f+V(.132f,.256f,.311f),skim*.936f);
  }
  float distance=-eye.y/d.y;
  if(distance<=0||distance>out.depth[id])continue;
  V meet=eye+d*distance;
  float z=meet.z;
  float u=meet.x;
  float cap=ease(8.4f,2.7f,abs(z))*ease(10.81f,3.932f,abs(u));
  float ripple=sin(5.611f*z-.22f*f+.79f*cosf(1.63f*u+.056f*f))+.61f*sin(15.17f*z+1.041f*u+.119f*f)+.217f*sin(28*z+5.18f*u-.3f*f);
  float glare=.051f+.49f*p4(1-sat(abs(d.y)+.063f*ripple));
  float calm=ease(2.04f,.14f,abs(eye.y));
  float amount=(.72f+.27f*sin(2.618f*z-f*.079f))*(1+.79f*calm);
  float dx=w*.00421f*ripple*amount;
  float dy=h*.0091f*amount*(.824f*sin(u*1.72f-f*.19f+z*4.81f)+.374f*ripple);
  V c=t.bilerp(x+dx,y+dy);
  V sky=mix(V(.186f,.191f,.351f),V(.061f,.526f,.611f),sh.under);
  c=mix(c,sky,.117f+glare*.39f);
  c*=V(.861f,.934f,1.031f);
  c+=V(.417f,.712f,.846f)*p8(sat(.52f*ripple+.069f))*(.419f+.29f*cap);
  out.film.pix[id]=mix(out.film.pix[id],c,ease(0,.191f,abs(eye.y)));
 }
}
Frame render(int w,int h,float f){
 const pair<float,V> eyeKeys[]={{0,{-6.39f,3.31f,24.61f}},{19,{-3.89f,1.951f,24.92f}},{34,{-.993f,-.561f,24.43f}},
    {55,{4.42f,-5.991f,18.36f}},{74,{5.33f,-12.638f,11.09f}},{85,{3.082f,-12.602f,7.16f}},
    {100,{.661f,-11.513f,4.931f}},{116,{.016f,-11.076f,4.23f}},{143,{-.322f,-10.913f,4.876f}}};
 const pair<float,V> targetKeys[]={{0,{.047f,-.014f,.023f}},{19,{-.352f,-.5f,0}},{34,{-.421f,-2.468f,0}},
    {55,{.653f,-6.117f,0}},{74,{.63f,-9.911f,.214f}},{85,{.212f,-10.762f,.677f}},
    {100,{-.084f,-11.013f,1.24f}},{116,{0,-11.086f,1.31f}},{143,{-.041f,-11.007f,1.417f}}};
 V eye=travel(f,eyeKeys),aim=travel(f,targetKeys);
 Camera camera;camera.look(eye,aim,58.3f+4.629f*ease(31,63,f)-4.404f*ease(94,118,f),.026f*pulse(23,49,63,96,f));
 Shape s;
 if(f<102)town(s);
 s.firstCaster=s.tris.size();
 if(f<102)spire(s,false,f);
 spire(s,true,f);shoal(s,f);
 Tide tide(f,eye);Print out(w,h);
 Sun key={unit(V(-.46f,1,.481f)),aim,23.1f-18.1f*ease(63,109,f),1192,.008f};
 out.expose(s,camera,key,tide);
 surface(out,tide);
 out.soften(dist(eye,aim)-1.213f*(1-ease(83,103,f)),6.224f+7.36f*ease(66,108,f),1.942f-1.391f*ease(67,108,f),9);
 return out.finish(.488f,.375f,.008f,1.036f);
}
}
