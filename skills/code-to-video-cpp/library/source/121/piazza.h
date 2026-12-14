#pragma once
namespace piazza{
enum{CLAY=120,SHELL,EDGE,FACE,FOLDS,STRAW,PLASTER,CANAL,FOAM,POOL,MOSAIC,SKIRT,CANDY,LENS,JUICE};
const Ink sand(0xbf7d44,CLAY),sandstone(0xe3ab69,STONE),tile(0x16757b,MOSAIC),brick(0xb43b31,PLASTER),lemon(0xffb917,CANDY),rail(0x553441,IRON);
const Ink skin(0xbd5d31,FACE),nose(0xd4512f,FACE),skinLight(0xef8b51,FACE),coal(0x241426),ebony(0x1b1120),flax(0xffdda9,FOLDS),indigo(0x18528b,FOLDS),stripe(0xd62623,FOLDS),felt(0xc8872e,STRAW),leather(0x792c21,WOOD);
const V centre{.813f,0,0};
constexpr float radius=1.808f;
float jump(float f,float a,float b){return max(0.f,1-sq((2*f-a-b)/(b-a)));}
struct Act{
 float f,force,bulge,apex,through,burst,open,flow,lift,shock;
 Basis torso,head,helmet;
 V handle;
 Act(float frame):f(frame){
   force=kf(f,{{0,.07f},{6,0},{14,1},{23,0},{34,1},{45,.024f},{55,1},{64,.351f},{78,.201f},{97,.671f},{108,.39f},{143,.32f}});
   bulge=.21f*ease(8,17,f)+.326f*ease(27,37,f)+.464f*ease(49,61,f);
   apex=1.859f*bulge+.084f*jump(f,14,23)+.117f*jump(f,33,45)+.153f*jump(f,55,68);
   burst=ease(67,103,f);
   open=control?0:burst;
   through=control?0:pulse(27,65,74,99,f);
   flow=control?0:ease(81,109,f);
   shock=jump(f,71,91);
   lift=-1.923f+1.49f*bulge+.431f*(control?0:ease(79,102,f))+.116f*jump(f,93,107);
   handle={-1.52f,1.283f-.566f*force,.718f};
   torso=Basis{{-1.57f,.753f-.176f*force+.211f*shock,.182f}}.pitch(.293f+.386f*force-.536f*shock-.279f*ease(76,104,f)).yaw(.158f+.584f*ease(31,79,f));
   head=torso.shift({0,.973f,.01f}).yaw(-.636f+.673f*ease(13,45,f)+.296f*ease(96,125,f)).pitch(.086f-.39f*force-.413f*ease(37,72,f)+.222f*ease(86,119,f));
   helmet=head.shift({0,.196f,-.036f}).pitch(-.14f);
 }
};
void hat(Shape&s,Basis b){
 s.turn(b,{{-.058f,.093f},{-.036f,.377f},{-.004f,.469f},{.011f,.458f},{.029f,.34f},{.037f,.281f},{.132f,.268f},{.209f,.24f},{.224f,.196f},{.231f,.008f}},felt,60,.91f);
 s.turn(b,{{.046f,.281f},{.109f,.274f}},stripe,42,.906f);
 for(float h:{.039f,.114f})s.torus(b.at(0,h),b.x,b.z,.276f,.009f,gold,36,6);
 s.torus(b.at(0,.002f),b.x,b.z,.467f,.011f,felt,58,6);
 for(int j=0;j<6;j++)s.torus(b.at(0,.002f+.004f*j),b.x,b.z,.461f-j*.024f,.005f,felt,46,5);
}
void grasp(Shape&s,Basis b,int k,float relax){
 s.oval(b,O,{.084f,.091f,.063f},skinLight,14,8);
 for(int i=0;i<4;i++){
   float x=(i-1.5f)*.037f;
   V a=b.at(x,.041f,.021f),d=b.at(x*(1+.48f*relax),-.084f+.251f*relax,.099f+.043f*relax);
   s.wire(a,b.at(x,.11f,.176f),b.at(x,.014f+.184f*relax,.171f),d,.022f,skinLight,8,6);
   s.ball(d,.022f,skinLight,7,5);
 }
 s.wire(b.at(-.054f*k,-.047f,0),b.at(-.129f*k,-.057f,.064f),b.at(-.078f*k,.036f,.096f),.03f,skinLight,8,6);
}
void portrait(Shape&s,const Act&a){
 Basis h=a.head;
 float smile=ease(92,117,a.f),gasp=pulse(52,69,83,108,a.f);
 s.turn(h,{{-.266f,.074f,.064f},{-.218f,.162f,.178f},{-.121f,.214f,.224f},{.018f,.238f,.218f},
  {.118f,.221f,.209f},{.198f,.21f,.178f},{.269f,.147f,.139f},{.303f,.027f,.041f}},skin,31,.886f);
 for(int k:{-1,1}){
  Basis ear=h.shift({k*.228f,-.007f,-.047f}).roll(-.189f*k);
  s.oval(ear,O,{.076f,.099f,.052f},skinLight);
  s.oval(ear,{.021f*k,-.016f,.017f},{.048f,.064f,.043f},nose);
  for(int i=0;i<6;i++){
   float v=i/5.f;
   s.oval(h,{k*(.179f-.121f*v),.167f+.094f*v,-.026f-.139f*v},{.094f,.126f,.146f},coal,13,9);
  }
  s.oval(h,{k*.177f,.105f,.049f},{.081f,.117f,.078f},coal);
  s.oval(h,{k*.139f,-.054f,.172f},{.1f,.081f,.064f},nose,18,10);
  Basis b=h.shift({k*.094f,.042f,.211f}).yaw(k*.204f);
  float blink=1-.926f*max(bell((a.f-14)*.65f),max(bell((a.f-54)*.771f),bell((a.f-85)*.5f)));
  float y=.058f*blink*(1+.224f*gasp);
  s.oval(b,O,{.074f,y,.043f},{0xfff1c7,PLAIN},19,10);
  V pupil=b.at(.032f*ease(12,37,a.f),(.014f-.032f*a.force-.039f*ease(28,58,a.f)+.042f*ease(72,102,a.f))*blink,.038f);
  s.oval(pupil,b.x*.037f,b.y*(.041f*blink),b.z*.019f,coal,16,10);
  s.ball(pupil+b.z*.016f+b.y*.014f-b.x*.011f,.01f*blink,{ivory,LUME});
  float brow=.079f+.057f*gasp;
  s.sweep([&](float t){return bz(b.at(-.063f*k,brow+.033f*gasp,.024f),b.at(.033f*k,brow+.047f,.037f),b.at(.093f*k,brow-.011f,-.008f),t);},
    [](float t){return .018f+.012f*sinf(pi*t);},coal,11,7);
  s.sweep([&](float t){return bz(h.at(.006f*k,-.076f,.258f),h.at(.09f*k,-.09f,.321f),h.at(.244f*k,-.193f,.229f),h.at(.28f*k,-.068f+.027f*sin(a.f*.37f),.173f),t);},
    [](float t){return .068f*(1-t)+.012f*sinf(pi*t)+.002f;},coal,21,9);
 }
 s.oval(h,{0,-.156f,.214f},{.067f+.05f*smile,.023f+.043f*gasp+.016f*smile,.022f},ebony,19,10);
 if(smile>0)s.oval(h,{0,-.147f,.233f},{.094f*smile,.012f,.009f},ivory);
 s.oval(h,{0,-.016f,.246f},{.086f,.079f,.099f},skinLight,24,13);
 s.oval(h,{-.008f,-.026f,.295f},{.074f,.063f,.062f},nose,21,12);
}
void vendor(Shape&s,const Act&a){
 Basis b=a.torso;
 float release=ease(59,68,a.f);
 float check=ease(89,114,a.f);
 for(int k:{-1,1}){
   V ankle={-1.567f+.248f*k,.133f+.192f*a.shock,.278f+.091f*k};
   V hip=b.at(.143f*k,.019f),knee=joint(hip,ankle,Z,.364f,.34f);
   s.loft({{hip+Y*.048f,.142f,.139f},{hip,.14f,.158f},{mix(hip,knee,.61f),.114f,.107f},
      {knee,.111f,.116f},{mix(knee,ankle,.56f),.103f,.093f},{ankle,.096f,.088f}},X,Ink(0x37263b,FOLDS),17,4);
   Basis foot=Basis{ankle}.yaw(.37f*k);
   s.oval(foot,{0,-.026f,.089f},{.116f,.104f,.212f},leather,18,10);
   s.oval(foot,{0,-.093f,.099f},{.126f,.039f,.221f},rail);
 }
 s.turn(b,{{-.053f,.196f,.196f},{.009f,.304f,.244f},{.189f,.349f,.297f},{.402f,.318f,.241f},{.553f,.337f,.231f},
  {.614f,.341f,.213f},{.67f,.244f,.172f},{.717f,.133f,.123f}},flax,36,.921f);
 s.turn(b,{{.644f,.122f},{.836f,.126f}},skin,18);
 s.turn(b,{{-.177f,.342f,.29f},{-.034f,.343f,.292f},{.127f,.361f,.306f},{.304f,.329f,.295f}},indigo,30,.844f);
 s.slab(b,{0,.369f,.249f},{.39f,.434f,.061f},.027f,indigo);
 s.slab(b,{0,.313f,.309f},{.298f,.173f,.018f},.006f,{0x133766,FOLDS});
 for(int k:{-1,1}){
   s.wire(b.at(k*.139f,.55f,.269f),b.at(k*.233f,.826f,.187f),b.at(k*.192f,.73f,-.171f),b.at(k*.132f,.39f,-.239f),.033f,indigo,11,8);
   s.ball(b.at(k*.136f,.518f,.283f),.032f,gold);
   V target=a.handle+V(k*.161f,.006f,-.078f);
   V lifted=b.at(k*(.539f+.198f*a.shock),.759f+.264f*a.shock,.177f);
   V astonished=k<0?target:V(-.843f,1.431f+.091f*sinf(a.f*.192f),.401f);
   lifted=mix(lifted,astonished,check);
   V palm=mix(target,lifted,release);
   V shoulder=b.at(k*.304f,.571f,.001f);
   V elbow=joint(shoulder,palm,V(k*.79f,-.486f,-.328f),.358f,.433f);
   s.loft({{shoulder+Y*.059f,.076f,.094f},{shoulder,.128f,.151f},{mix(shoulder,elbow,.482f),.132f,.116f},
    {mix(shoulder,elbow,.766f),.114f,.112f},{mix(shoulder,elbow,.81f),.126f,.131f},{mix(shoulder,elbow,.924f),.114f,.117f}},Z,flax,21,4);
   s.loft({{mix(shoulder,elbow,.84f),.074f,.077f},{elbow,.087f,.084f},{mix(elbow,palm,.259f),.092f,.084f},
    {mix(elbow,palm,.724f),.064f,.066f},{palm,.055f,.052f}},Z,skin,17,4);
   float stretch=release*(1-(k<0?check:0));
   grasp(s,Basis{palm}.roll(-k*(.531f+.288f*check*sin(.337f*a.f))*stretch).pitch(-.811f*stretch),k,stretch);
 }
 portrait(s,a);
 Basis h=a.helmet;
 h.p+=Y*(.344f*jump(a.f,74,96)+.086f*jump(a.f,96,106));
 hat(s,h.roll(.412f*jump(a.f,74,96)));
}
void pump(Shape&s,const Act&a){
 V base{-1.52f,0,.718f};
 s.slab({base},{0,.036f,0},{.453f,.07f,.213f},.026f,rail);
 s.turn({base},{{.043f,.098f},{.112f,.083f},{.552f,.074f},{.578f,.089f},{.611f,.086f}},brick,28);
 for(float h:{.066f,.133f,.48f,.57f})s.torus(base+Y*h,X,Z,.086f,.014f,gold,24,6);
 s.rod(base+Y*.603f,a.handle,.024f,silver,13);
 s.rod(a.handle-X*.258f,a.handle+X*.258f,.041f,coal,15);
 s.tube(base+V(.062f,.43f,.01f),base+V(.087f,.47f,.136f),.073f,.087f,gold,23);
 s.rod(base+V(.086f,.469f,.135f),base+V(.089f,.472f,.144f),.069f,ivory,23);
 s.rod(base+V(.091f,.471f,.147f),base+V(.091f,.471f,.147f)+xy(2.794f-2.543f*a.bulge)*.056f,.006f,coal,8);
 V end={-1.991f,.164f,.659f};
 s.wire(base+Y*.105f,base+V(-.267f,.51f+.077f*a.force,.162f),end+V(.137f,.16f,.121f),end,.018f,coal,19,8);
}
void bicycle(Shape&s){
 V f{-2.193f,.437f,.538f},r=f-X*1.239f;
 for(V p:{f,r}){
  s.torus(p,X,Y,.401f,.037f,ebony,56,10);
  s.torus(p,X,Y,.363f,.019f,silver,53,6);
  for(int j=0;j<24;j++)s.rod(p+Z*(j%2?.027f:-.027f),p+xy(tau*j/24)*.363f,.004f,silver,5);
  s.rod(p-Z*.083f,p+Z*.089f,.044f,gold,12);
 }
 s.rod(f+xy(-.94f)*.34f,f+xy(-.94f)*.349f+Z*.129f,.016f,rail);
 V crank=r+V(.648f,-.11f),seat=crank+V(-.126f,.646f),tube=f+V(-.199f,.408f);
 for(auto [p,q]:{pair{r,seat},pair{r,crank},pair{crank,seat},pair{crank,tube},pair{seat,tube},pair{tube,f}}){
    s.rod(p,q,.032f,brick,11);
    s.ball(p,.048f,gold);
 }
 s.torus(crank+Z*.084f,X,Y,.137f,.012f,silver,22,6);
 s.rod(crank+Z*.091f,crank+V(.079f,-.139f,.091f),.018f,gold);
 s.box(crank+V(.079f,-.139f,.129f),{.067f,.032f,.111f},coal);
 s.rod(seat,seat+Y*.127f,.029f,silver);
 s.oval(seat+Y*.137f,X*.181f,Y*.056f,Z*.119f,leather,17,9);
 s.rod(tube,tube+V(-.059f,.381f),.027f,silver,10);
 V bar=tube+V(-.059f,.381f);
 for(int k:{-1,1}){
  s.wire(bar,bar+V(.09f,.063f,.271f*k),bar+V(-.139f,.047f,.31f*k),.022f,silver,9,6);
  s.rod(bar+V(-.139f,.047f,.31f*k),bar+V(-.281f,.026f,.307f*k),.034f,leather);
 }
 s.rod(r+V(-.402f,.504f),r+V(.191f,.504f),.03f,coal);
 Basis p{{r.x-.117f,.941f,r.z}};
 s.turn(p,{{.004f,.304f,.272f},{.294f,.351f,.309f}},felt,23,.39f);
 for(int i=0;i<19;i++){
   float a=i*2.39996f,t=sqrtf(i/19.f);
   s.ball(p.at(.286f*t*cosf(a),.317f+.161f*(1-t),.228f*t*sinf(a)),.086f,lemon,13,8);
 }
}

void place(Shape&s,const Act&a){
 // One continuous annulus, a cylindrical pit and two rings of sandstone arches.
 s.mesh(168,5,[&](float u,float v){ return centre+xz(tau*u)*(radius-.007f+v*22); },sand,true);
 s.turn({centre},{{-.044f,1.821f},{-1.862f,1.821f},{-2.034f,.001f}},tile,96);
 for(int j=0;j<14;j++){
  Basis p=Basis{centre}.yaw(tau*j/14).shift({0,-1.326f,1.681f});
  s.turn(p,{{-.192f,.166f},{.03f,.132f},{.084f,.084f},{.694f,.073f},{.811f,.109f},{.873f,.168f}},sandstone,10);
  V c=p.at(.381f,.816f,-.078f);
  s.ring(c,p.x,p.y,.282f,.388f,0,pi,.192f,sandstone,16);
  s.ball(c+p.y*.061f,.081f,{V(1.63f,.814f,.204f),LUME},12,8);
 }
 s.turn({centre},{{-1.487f,.001f},{-1.486f,1.811f}},Ink(0x147383,POOL),83);
 for(int j=-5;j<=4;j++){
  float x=j*3.8f;
  float z=-4.78f-.815f*randf(j);
  Basis house{{x,0,z}};
  const unsigned palette[]={0xe9603a,0xe2b265,0x1d908a,0xef803b,0xce4640};
  Ink colour(palette[(j+5)%5],PLASTER);
  s.box(house,{0,2.937f,-1.314f},{3.824f,5.92f,2.62f},colour);
  for(int i:{-1,0,1}){
    Basis door=house.shift({1.211f*i,.06f,.079f});
    s.box(door,{0,.793f,0},{.966f,1.647f,.093f},Ink(0x1b3043,WOOD));
    s.ring(door.at(0,1.598f),door.x,door.y,.471f,.59f,0,pi,.151f,sandstone,22);
    for(int k:{-1,1}){
     s.box(door,{.533f*k,.759f,.016f},{.149f,1.61f,.163f},sandstone);
     for(int m=0;m<3;m++)s.box(door,{k*.221f,.312f+.478f*m,.068f},{.324f,.407f,.046f},{0x125a68,WOOD});
     s.ball(door.at(.067f*k,.924f,.097f),.036f,gold);
    }
    s.rod(door.at(0,1.598f,.001f),door.at(0,1.598f,.053f),.461f,{0x15283a,WOOD},23);
    for(int k=-2;k<=2;k++)s.rod(door.at(0,1.598f,.067f),door.at(xy(pi*.5f+k*.446f)*.461f+Y*1.598f+Z*.067f),.014f,gold,6);
    for(float y:{3.342f,5.026f}){
     s.box(door,{0,y,0},{.726f,1.129f,.094f},{0x163450,PLAIN});
     for(int k:{-1,1}){
      s.box(door,{k*.393f,y,.061f},{.076f,1.201f,.077f},sandstone);
      s.box(door,{0,y+k*.607f,.061f},{.84f,.083f,.152f},sandstone);
      for(int h=-3;h<4;h++)s.box(door,{k*.261f,y+h*.152f,.152f},{.171f,.131f,.064f},Ink(0x17807a,WOOD));
     }
     s.slab(door,{0,y-.558f,.191f},{.934f,.081f,.493f},.029f,sandstone);
     for(int k=-3;k<=3;k++){
       V p=door.at(.139f*k,y-.509f,.341f);
       s.rod(p,p+Y*.372f,.018f,rail,6);
     }
     s.rod(door.at(-.444f,y-.137f,.341f),door.at(.444f,y-.137f,.341f),.027f,rail);
    }
  }
  if((j+6)%3!=2){
    for(int k=0;k<12;k++){
      Ink canvas=k%2?flax:(j%2?tile:stripe);
      s.mesh(3,8,[&](float u,float v){return house.at((k+u-6)*.316f,2.798f-.481f*v-.089f*sinf(v*pi),1.553f*v);},canvas);
      s.mesh(8,3,[&](float u,float v){return house.at((k+u-6)*.316f,2.316f-(.176f+.093f*sinf(pi*u))*v,1.564f+.017f*sin(a.f*.197f+k)*v);},canvas);
    }
  }
  s.slab(house,{0,5.926f,.004f},{3.881f,.239f,.544f},.053f,sandstone);
  s.slab(house,{0,.083f,.173f},{3.829f,.174f,.336f},.032f,sandstone);
 }
 for(int side:{-1,1}){
  V spot={side*4.19f,.091f,-1.824f};
  s.turn({spot},{{0,.284f},{.061f,.337f},{.374f,.408f},{.396f,.449f},{.542f,.419f},{.574f,.314f},{.663f,.299f}},brick,27);
  for(int j=0;j<26;j++){
    float g=j*2.4f;
    V d=xz(g);
    s.leaf(spot+Y*.507f,spot+Y*(1.501f+.738f*randf(j))+d*.173f,spot+d*(.381f+.387f*randf(j,7))+Y*(.666f+randf(j)),.132f,.657f,Ink(j%3?0x214e37:0x68a130,LEAF));
  }
 }
}
void gush(Shape&s,V nozzle,V landing,float rise,float radius,float time,float progress,int id){
 if(progress<.003f)return;
 auto arc=[&](float t){return mix(nozzle,landing,t)+Y*(4*rise*t*(1-t));};
 auto jet=[&](float v){return arc(v*progress)+V(.011f*sinf(v*24-time*.47f+id),0,.009f*cosf(v*17-time*.351f+id));};
 s.sweep(jet,[&](float v){return radius*(.96f+.127f*sinf(37*v-time*.61f+id)-.393f*v);},Ink(0x12cbd5,CANAL),36,9);
 for(int i=0;i<12;i++){
   float t=fract(i*.618f+time*.046f+id);
   if(t>progress)continue;
   V p=arc(t)+V(signedf(i,id),.86f*signedf(id,i),signedf(id+6,i))*(radius*(.675f+t*2.26f));
   float r=radius*(.281f+.428f*randf(i,id));
   s.ball(p,{r,r*1.46f,r},Ink(0xe2ffff,FOAM),8,6);
 }
}
void dolphin(Shape&s,Basis b,const Act&a){
 // A gilded fish, patinated fins and a flared spout over its open lower lip.
 b=b.yaw(.212f-.244f*ease(104,123,a.f));
 Ink fin(0x057e8a,MOSAIC),body(0xd36b18,GILT);
 s.loft({{b.at(.609f,-.022f,-.018f),.074f,.053f},{b.at(.481f,.037f,-.01f),.094f,.067f},
   {b.at(.387f,.176f,.029f),.138f,.139f},{b.at(.177f,.322f,.117f),.203f,.256f},{b.at(-.062f,.354f,.191f),.228f,.268f},
   {b.at(-.262f,.391f,.267f),.209f,.188f},{b.at(-.329f,.462f,.328f),.108f,.102f}},b.z,body,35,6);
 for(int k:{-1,1}){
   Basis eye=b.shift({-.201f,.455f,.259f+.188f*k});
   s.oval(eye,O,{.096f,.103f,.061f},fin,20,10);
   float blink=1-.957f*bell((a.f-131)*.404f);
   s.oval(eye,{-.007f,.006f,k*.032f},{.074f,.078f*blink,.063f},ivory,20,10);
   s.oval(eye,{-.021f,.016f,k*.078f},{.052f,.054f*blink,.031f},coal,17,9);
   s.ball(eye.at(-.033f,.032f,.106f*k),.014f*blink,{ivory,LUME});
   V start=b.at(.453f,.036f,.033f);
   s.mesh(17,11,[&](float u,float v){
    V e=b.at(.859f+.101f*cosf(v*pi),.023f+.219f*k*(.33f+v)+.048f*cosf(v*4*pi),.052f*(v-.5f));
    return mix(start,e,u)+b.y*(.046f*sin(u*pi))+b.z*(.028f*sin(v*13)*u);
   },fin);
   for(int j=0;j<4;j++){
     float v=j/3.f;
     V e=b.at(.859f+.101f*cosf(v*pi),.023f+.219f*k*(.33f+v)+.048f*cosf(v*4*pi),.052f*(v-.5f));
     s.wire(start,mix(start,e,.5f)+b.y*.067f,e,.009f,gold,9,5);
   }
   for(int j=0;j<6;j++){
     s.leaf(b.at(.007f,.301f,.142f+.206f*k),b.at(.131f,.187f,.205f+.223f*k),b.at(.219f+j*.027f,.076f+j*.039f,.145f+.194f*k),.041f,.39f,fin,8);
   }
   s.wire(b.at(-.086f,.496f,.184f+.186f*k),b.at(.032f,.358f,.181f+.293f*k),b.at(-.061f,.212f,.173f+.194f*k),.017f,fin,13,7);
   for(int i=0;i<3;i++)for(int j=0;j<3;j++){
    float x=.027f+.091f*i,y=.418f-.078f*j-.027f*i,z=.164f-.026f*i+.227f*k;
    s.torus(b.at(x,y,z),b.x,b.y,.052f,.008f,gold,12,5,-1.007f,1.073f);
   }
 }
 s.mesh(33,8,[&](float u,float v){
   return b.at(.366f-.463f*u,.117f+.383f*sinf(.669f*pi*u)+(.256f*sinf(pi*u)+.067f*sq(sin(6*pi*u)))*v,.061f+.114f*u);
 },fin);
 for(int i=1;i<6;i++){
   float u=(i+.5f)/6;
   V p=b.at(.366f-.463f*u,.117f+.383f*sinf(.669f*pi*u),.061f+.114f*u);
   s.rod(p,p+b.y*(.256f*sinf(pi*u)+.067f),.008f,gold,6);
 }
 V mouth=b.at(-.331f,.464f,.349f),dir=unit(b.dir({-.612f,.57f,.447f}));
 Basis lip=on(mouth,dir);
 s.torus(mouth,lip.x,lip.z,.098f,.034f,body,27,8);
 s.rod(mouth,mouth+dir*.024f,.077f,fin,20);
 gush(s,mouth,mouth+V(-.608f,-1.525f,.221f),(1.901f+.074f*sin(a.f*.26f))*a.flow,.063f,a.f,ease(82,105,a.f),83);
}
void fountain(Shape&s,const Act&a){
 Basis b{centre+Y*a.lift};
 s.turn(b,{{-1.95f,.393f},{-1.167f,.342f},{-.872f,.429f},{-.774f,.677f},{-.628f,.811f},{-.504f,.927f},{-.249f,1.327f},
  {-.191f,1.387f},{-.096f,1.407f},{-.043f,1.326f},{-.189f,1.232f},{-.332f,.295f}},sandstone,62);
 s.turn(b,{{-.084f,.001f},{-.084f,1.266f}},Ink(0x12c7bb,POOL),62);
 s.torus(b.at(0,-.158f),X,Z,1.386f,.034f,tile,58,8);
 s.turn(b,{{-.341f,.432f},{-.059f,.344f},{.006f,.424f},{.061f,.422f},{.141f,.236f},{.296f,.157f},{.398f,.178f},{.464f,.299f},{.538f,.447f},{.614f,.624f},{.711f,.656f},{.752f,.611f},{.68f,.494f},{.642f,.041f}},tile,48);
 for(float h:{.031f,.171f,.42f,.723f}){
   float r=h>.7f?.639f:h>.3f?.236f:h>.14f?.217f:.426f;
   s.torus(b.at(0,h),X,Z,r,.029f,gold,43,7);
 }
 for(int j=0;j<24;j++){
   V ray=xz(tau*j/24);
   s.oval(b.at(ray*.301f+Y*.098f),ray*.128f,Y*.052f,cross(ray,Y)*.061f,gold,10,6);
   s.ball(b.at(ray*.622f+Y*.658f),.037f,gold,8,5);
 }
 s.turn(b,{{.697f,.003f},{.699f,.613f}},Ink(0x1edbd1,POOL),46);
 s.turn(b,{{.693f,.317f},{.73f,.312f},{.85f,.211f},{.939f,.207f},{1.011f,.186f},{1.061f,.213f},{1.105f,.19f},{1.147f,.069f}},sandstone,31);
 s.torus(b.at(0,1.061f),X,Z,.21f,.022f,gold,24,7);
 dolphin(s,b.shift({-.133f,.927f,0}),a);
 for(int j=0;j<12;j++){
   float theta=tau*j/12;
   V d=xz(theta);
   V p=b.at(d*.51f+Y*.693f),q=b.at(d*1.159f-Y*.11f);
   float start=80+2.251f*(j%4);
   gush(s,p,q,(.759f+.103f*sinf(a.f*.169f-j))*a.flow,.024f,a.f,ease(start,start+14,a.f),j);
   if(j%2==0){
    V u=b.at(d*1.191f-Y*.111f);
    V v=b.at(d*.462f+Y*.692f);
    gush(s,u,v,(.739f+.092f*sinf(a.f*.149f+j))*a.flow,.028f,a.f,ease(start+4,start+24,a.f),j+16);
   }
 }
}

struct Petal{
 Act a;int j;
 float cut,fold;
 static constexpr int count=16;
 Petal(Act action,int id):a(action),j(id){
   float delay=4.537f*(1-sin(tau*(j+.5f)/count))+3.31f*randf(j);
   cut=control?0:ease(66+delay,84+delay,a.f);
   fold=control?0:ease(70+delay,95+delay,a.f);
 }
 V rind(float u,float t,float side=0)const{
   float theta=tau*(j+mix(u,.5f,cut*(.051f+.851f*t)))/count;
   V d=xz(theta);
   float r=radius*(1-t);
   float throat=.316f+.247f*sin(theta);
   float outer=radius+throat*(.463f*t+.524f*sin(pi*t*1.656f));
   float edge=.079f+.022f*cosf(theta*11);
   float open0=fold;
   float inflated=.013f+a.apex*curve(t);
   float relief=.017f+edge*(1-cosf(t*tau))*(1+.54f*sq(sinf(pi*u)))+.129f*t;
   float hump=sin(fold*pi);
   float h=mix(inflated,relief,open0)+hump*(.419f+.12f*sin(theta))*t;
   h+=.061f*sin(pi*u)*sin(pi*t)*hump;
   r=mix(r,outer,open0)+.41f*sin(pi*cut)*t;
   float depth=(.083f-.062f*a.bulge*t+.025f*fold)*side;
   return centre+d*(r-.049f*side*sin(pi*open0))+Y*(h-depth);
 }
 void build(Shape&s)const{
   s.mesh(13,64,[&](float u,float t){return rind(u,t,0);},[&](float u,float t){
      return Ink(V(t,u,fold),SHELL);
   });
   if(cut<.0001f)return;
   s.mesh(11,42,[&](float u,float t){return rind(u,t,1);},Ink(0x5a4952,EDGE));
   for(float u:{0.f,1.f})s.mesh(3,45,[&](float v,float t){return rind(u,t,v);},Ink(0x985332,EDGE));
   s.mesh(12,3,[&](float u,float v){return rind(u,1,v);},Ink(0x623028,EDGE));
 }
};
struct Plaza:Light{
 const Print* interior=nullptr;
 Act a;
 Plaza(Act action):a(action){
   skyfill={.61f,.784f,1.025f};key={1.21f,.962f,.671f};rim={.48f,.33f,.208f};bounce={.574f,.321f,.241f};ambient=.68f;
   horizon=rgb(0xffdeb4);zenith=rgb(0x4fcbd4);atmos=rgb(0xfdb27d);haze=.62f;mist0=5.63f;mist1=17.68f;
   occlusion=1.183f;
 }
 V surface(Pixel g,const Raster&r)const{
   V p=g.p,n=g.n;
   int kind=g.ink.mat;
   float u=p.x+p.z*.76f;
   float dirt=noise(p.x*86+p.z*27,p.y*93-p.z*68);
   if(kind==PLASTER)g.ink.color*=.969f+.078f*noise(u*3,p.y*6)+.068f*dirt;
   if(kind==SKIRT||kind==FOLDS)g.ink.color*=.986f+.061f*dirt+.043f*sin(u*68);
   if(kind==STRAW){
     float beat=sin(168*p.y+46*u);
     g.ink.color*=1+.164f*beat+.116f*noise(173*u,p.y*136);
   }
   if(kind==CLAY){
     float y=p.z*3.063f,x=p.x*1.754f-.521f*floorf(y);
     float seam=min(1.846f*abs(fract(x+.5f)-.5f),abs(fract(y+.5f)-.5f));
     g.ink.color=mix(rgb(0xca9d87),rgb(0xe9cbaa),.54f+.439f*signedf(floorf(x),floorf(y)));
     g.ink.color*=.716f+.271f*ease(.02f,.066f,seam)+.096f*dirt;
   }
   if(kind==MOSAIC){
     float x=7.38f*u,y=8.381f*p.y;
     float dx=abs(fract(x)-.5f),dy=abs(fract(y)-.5f);
     bool light=dx+dy<.294f;
     g.ink.color*=.942f+.088f*dirt+.108f*signedf(floorf(x),floorf(y));
     g.ink.color=mix(g.ink.color,rgb(0x27b9b4),light?.634f:.063f);
     g.ink.color+=V(.292f,.211f,.154f)*ease(.408f,.486f,max(dx,dy));
   }
   float alpha=1;
   if(kind==SHELL){
    float t=g.ink.color.x,h=g.ink.color.y,fold=g.ink.color.z;
    float ring=t*8,band=fract(ring);
    float w=fract(h*(t<.461f?3:t<.74f?2:1)+floorf(ring)*.51f);
    float mortar=min(min(w,1-w),min(band,1-band));
    float joint=min(h,1-h);
    V goldstone=mix(rgb(0xdca983),rgb(0xe9c89d),.491f+.442f*cosf(floorf(ring)*3.14159f));
    if(t<.059f||abs(t-.741f)<.031f)goldstone=rgb(0x296d76);
    g.ink.color=goldstone*(.761f+.242f*ease(.009f,.094f,mortar)+.074f*dirt);
    float cracks=ease(56,75,a.f)*ease(.097f,.003f,joint);
    g.ink.color*=1-.684f*cracks;
    alpha=1-.798f*a.through*ease(0,.426f,t)*(1-fold);
   }
   V c=paint(g,r);
   if(kind==SHELL&&interior&&alpha<1){
     float x=.5f*g.x,y=.5f*g.y;
     float scale=interior->w*.018f*a.through;
     V far=interior->film.bilerp(x+scale*n.x,y-scale*n.y);
     float fresnel=p4(1-g.nv);
     c=mix(far*V(.931f,1.014f,.977f),c,min(1.f,alpha+.593f*fresnel));
     float stripe=dot(n,V(-.459f,.651f,.428f))-.816f;
     c+=V(.977f,.913f,.667f)*a.through*(fresnel*.48f+.287f*bell(stripe*68));
     c+=V(.168f,.371f,.291f)*(1-alpha)*sq(1-g.nv);
   }
   if(kind==FACE){
     c+=V(.251f,.101f,.047f)*(.327f+.516f*sat(n.z));
     c+=V(.134f,.064f,.026f)*p4(1-g.nv);
   }
   if(kind==CANAL||kind==FOAM||kind==POOL){
      V dir=reflect(g.ray,n);
      float sparkle=sin(28*p.x+18*p.z+a.f*.275f)+.72f*sin(29*p.z-15*p.y+.227f*a.f);
      V b=mix(rgb(0x08799a),rgb(0x3ce1d4),.469f+.258f*sparkle);
      c=mix(b,sky(dir),.279f+.56f*sq(1-g.nv));
      c+=V(.808f,.891f,1.113f)*(.591f*bell((dir.y-.296f)*6)+p8(sat(.583f*sparkle))*.341f);
      if(kind==FOAM)c+=V(.226f,.328f,.503f)*.813f;
   }
   if(kind==POOL){
     V d=p-centre;
     float radius=len(d*V(1,0,1));
     float gleam=p8(cosf(radius*16-a.f*.394f));
     float strain=sin(p.x*17-p.z*9+a.f*.14f)*sin(13*p.z+6*p.x);
     float fade=1-.667f*bell((radius-.376f)*1.973f);
     c=mix(V(.014f,.351f,.479f),V(.091f,.799f,.778f),.367f+.321f*strain+.246f*gleam);
     c=c*fade+V(.237f,.601f,.617f)*gleam*sat(.296f+.671f*strain);
   }
   if(kind==EDGE){
    c=c*V(1.196f,1.062f,.922f)+V(.281f,.158f,.061f)*(.606f+.596f*a.through);
    c*=.96f+.12f*noise(13*u,63*p.y)+.074f*dirt;
   }
   if(kind==CLAY){
     float bottle=dist(p,centre);
     c*=1-.467f*expf(-sq((bottle-radius)*4.5f))*(.098f+a.bulge);
     float r=dist(p,V(-1.575f,0,.383f));
     c*=1-.411f*bell(r*1.88f);
   }
   if(p.y<-.028f&&kind!=CLAY&&kind!=POOL)c+=V(.51f,.206f,.014f)*bell((p.y+.551f)*1.21f)*sat(.734f+.24f*n.y);
   return fog(c,g.d);
 }
};
Frame render(int w,int h,float f){
 Act a(f);Shape s,dome;
 place(s,a);vendor(s,a);pump(s,a);bicycle(s);
 if(!control)fountain(s,a);
 for(int j=0;j<Petal::count;j++)Petal(a,j).build(dome);
 float widen=ease(-4,64,f),look=ease(26,72,f),lift=ease(64,98,f),hit=ease(104,143,f);
 V eye={-2.122f+2.592f*widen+1.65f*lift-.934f*hit,1.186f+.697f*widen+2.493f*lift-1.529f*hit,4.181f+2.33f*widen-.782f*lift-.111f*hit};
 V aim={-1.366f+1.379f*widen+.369f*lift-.084f*hit,1.007f-.021f*widen-.452f*lift+.284f*hit+.192f*jump(f,69,99),.407f-.346f*widen};
 Camera camera;camera.look(eye,aim,60.2f+3.117f*look+3.973f*lift,.023f*jump(f,63,99));
 Sun key={unit(V(.53f,.914f,.682f)),{-.38f,1,.037f},8.257f,1280,.005f};
 Print out(w,h),roof(w,h);
 Plaza light(a);out.expose(s,camera,key,light);
 light.interior=&out;
 key.resolution=752;
 roof.expose(dome,camera,key,light);
 for(int i=0;i<w*h;i++)if(roof.depth[i]<out.depth[i]-.0001f){
  out.film.pix[i]=roof.film.pix[i];out.depth[i]=roof.depth[i];
 }
 out.soften(dist(eye,aim)-.491f,15.19f,1.654f,12);
 return out.finish(.389f,.288f,.01f,1.013f);
}
}
