#pragma once
namespace song{
const V gold=rgb(0xe0a043),lemon=rgb(0xffcf73),bronze=rgb(0x85432a),copper=rgb(0xbd5932),
 walnut=rgb(0x5f2824),cherry=rgb(0xa74a31),russet=rgb(0x813125),ink=rgb(0x18182b),
 enamel=rgb(0x113a47),aqua=rgb(0x34968e),cream=rgb(0xf9dfad),wine=rgb(0x96212c);
constexpr float cx=-.55f, cy=.86f, sill=2.24f, pivotZ=-.705f, arm=2.84f, high=1.04f;
const V hub{cx,cy,pivotZ};
struct Swing{
 float angle;
 M R;
 V bob,perch;
 Swing(float frame) {
   float a=frame-86, t=a/58.f;
   // The extra load slows the escapement slightly, with a soft kick on arrival.
   if(a<0) t=a/54.f;
   angle=(.5f-.052f*s(88,143,frame))*cosf(t*tau)+.036f*bell((frame-90)/4.2f);
   R=rz(angle);bob=hub-R.y*arm+Z*.23f;
   perch=bob+R.y*high+Z*.64f;
 }
};
void workshop(Stage& d,float a){
 // Dark pressed-paper wallpaper with a network of little gilt stars.
 d.grid(FOG,160,100,[&](float u,float v){
    float x=(u-.5f)*29,y=1+(v-.5f)*20;
    float f=.61f*bell((x-2)*.15f)+.09f*noise2(x*1.7f,y*.7f)+.27f*bell((y-4)*.24f);
    return Vertex{{x,y,-6.6f},mix(rgb(0x0c1228),rgb(0x304e61),f),{x,y,0}};});
 for(int i=-7;i<=7;i++)for(int j=-5;j<=5;j++){
   V c{1.28f*i+.64f*(j&1),1.05f*j,-6.44f};
   d.ell(FOG,c,{.033f,.127f,.028f},rgb(0x6b7978),{},8);
   d.ell(FOG,c,{.104f,.027f,.028f},rgb(0x6b7978),{},8);
   for(int k:{-1,1})d.bar(FOG,c,c+V{k*.64f,1.05f,0},.012f,rgb(0x46626c),5);
 }
 for(int j:{-1,1}){
  V x{cx+j*4.75f,1.1f,-5.16f};
  d.box(WOOD,x,{.16f,7,.154f},walnut);
  d.bar(METAL,x-Y*7+Z*.17f,x+Y*7+Z*.17f,.039f,bronze);
  for(int i=-3;i<=4;i++){
    V p=x+Y*(i*1.3f)+Z*.27f;
    d.ell(BRIGHT,p,{.083f,.117f,.071f},{467,259,91},{},13);
    d.ell(METAL,p-Y*.127f,{.156f,.058f,.13f},gold);
  }
 }
 // Very distant brass light flecks are only visible away from the central shutter.
 for(int i=1;i<=108;i++){
   V p{bipolar(i*43)*8,1.62f+bipolar(i*71)*6,-3.2f-2.1f*rnd(i*11)};
   p+=V{.05f*sinf(i+a*.028f),-.004f*a+.03f*sinf(a*.032f+i*3.f),0};
   V c=mix(rgb(0x923c21),V{450,293,123},rnd(i*172));
   d.ell(BRIGHT,p,gray(.009f+.038f*pow4(rnd(i+99))),c,{},7);
 }
}
void leaf(Stage& d,V p,M R,float l,float w,V c){
 d.grid(WOOD,16,10,[&](float u,float v){
  float a=2*v-1,r=sqrtf(max(.0001f,sinf(pi*u)));
  V uv{w*a*r*(1+.078f*cosf(8*pi*u)),l*u,.42f*w*r*(1-.86f*abs(a))};
  return Vertex{p+R*uv,c*(.93f+.09f*a),uv};
 });
 d.tube(METAL,12,6,[&](float u){return p+R*V{0,l*u,.44f*w*sqrtf(max(.001f,sinf(pi*u)))};},gold,.012f,.003f);
}
void clockCase(Stage& d,float a){
 // Clock cabinet, rosewood and inlaid verdigris. The front plane of the arch is relieved.
 auto at=[](float x,float y,float z){return V{cx+x,y,z};};
 d.box(WOOD,at(0,2,-3.22f),{1.57f,2.59f,.53f},walnut);
 d.box(WOOD,at(0,.9f,-2.624f),{1.59f,1.47f,.128f},russet);
 for(int j:{-1,1}){
   d.box(WOOD,at(j*1.338f,3.545f,-2.491f),{.292f,1.301f,.263f},cherry);
   d.box(WOOD,at(j*1.59f,2.11f,-2.456f),{.143f,2.498f,.23f},walnut);
   for(int k:{-1,1})d.bar(METAL,at(j*1.59f+k*.082f,-.31f,-2.21f),at(j*1.59f+k*.082f,4.66f,-2.21f),.023f,gold);
   d.box(WOOD,at(j*.915f,4.941f,-2.464f),{1.204f,.146f,.638f},cherry,rz(-.522f*j));
   d.box(WOOD,at(j*.944f,4.911f,-1.801f),{1.177f,.043f,.043f},gold,rz(-.522f*j));
   for(int k=0;k<8;k++){
    V p=at(j*1.593f,-.078f+.563f*k,-2.17f);
    d.ell(METAL,p,{.062f,.118f,.055f},bronze,{},15);
    d.ell(GLAZE,p+Z*.037f,gray(.039f),aqua,{},12);
   }
 }
 d.box(WOOD,at(0,4.966f,-2.757f),{.806f,.269f,.317f},russet);
 d.ell(METAL,at(0,4.824f,-2.14f),gray(.138f),gold,{},23);
 d.ell(GLAZE,at(0,4.824f,-2.057f),gray(.096f),aqua,{},23);
 for(int j:{-1,1}){
   leaf(d,at(.151f*j,4.789f,-2.146f),rz(-1.52f*j),.42f,.109f,enamel);
 }
 d.box(WOOD,at(0,4.52f,-2.446f),{1.28f,.386f,.23f},walnut);
 for(int j=0;j<3;j++){
   float w=1.87f-.12f*j;
   d.box(WOOD,at(0,-.52f-.087f*j,-2.41f),{w,.049f,.43f},j==1?cherry:walnut);
   d.box(METAL,at(0,-.483f-.087f*j,-1.973f),{w,.011f,.022f},j==1?bronze:gold);
 }
 for(int j:{-1,1}){
   for(int k=0;k<3;k++){
    V p=at(j*(1.27f-.207f*k),-.337f,-2.217f);
    leaf(d,p,rz(j*(-.21f+.35f*k)),.698f-.113f*k,.14f,k==1?aqua:enamel*1.67f);
    d.ell(GLAZE,p,gray(.075f),wine,{},13);
   }
 }
 // A deep arched door with scalloped edges and two open painted shutters.
 auto arch=[](float u,float r){
    float b=pi*sat(2*u-.5f);
    float x=cosf(b)*r,y=3.427f+r*sinf(b)-1.216f*max(0.f,(abs(u-.5f)-.25f)*4);
    return V{cx+x,y,-2.186f};};
 d.grid(MATTE,93,4,[&](float u,float v){
    V e=arch(u,1.128f);e.x=mix(cx,e.x,v);e.y=mix(2.22f,e.y,v);return Vertex{e,ink*.59f,e};});
 for(int j=0;j<4;j++)d.tube(j==1||j==3?METAL:WOOD,112,12,[&](float u){
    return arch(u,1.053f+.075f*j)+Z*(.036f+.032f*j);
 },j==0?cherry:j==1?gold:j==2?russet:bronze,j==0||j==2?.071f:.022f);
 for(int j:{-1,1}){
    V p=at(j*1.237f,3.187f,-2.036f);
    M R=ry(-j*.92f);
    V c=p+R.x*(j*.399f);
    d.box(WOOD,c,{.407f,.906f,.073f},cherry,R);
    d.box(WOOD,c+R.z*.078f,{.338f,.84f,.03f},enamel,R);
    for(int k:{-1,1}){
      d.box(METAL,c+R*V{0,k*.612f,.128f},{.346f,.028f,.016f},gold,R);
      d.ell(METAL,p+R*V{0,k*.612f,.112f},{.051f,.116f,.051f},gold,R);
      leaf(d,c+R*V{0,-.11f,.127f},R*rz(k*.61f),.412f,.099f,aqua);
    }
    d.ell(GLAZE,c+R*V{0,-.113f,.152f},gray(.088f),wine,R);
    leaf(d,c+R*V{0,-.184f,.127f},R*rz(pi),.31f,.105f,gold);
 }
 // Turned brass apron of the balcony, projecting clear of the mechanism.
 V p=at(0,sill,-1.29f);
 d.box(WOOD,p-Y*.096f,{1.36f,.096f,.858f},cherry);
 d.box(WOOD,p-Y*.198f,{1.26f,.067f,.79f},walnut);
 d.box(METAL,p-Y*.157f+Z*.864f,{1.355f,.018f,.014f},gold);
 for(int j:{-1,1}){
   V v=p+V{1.312f*j,.03f,.803f};
   d.solid(WOOD,v,v+Y*.242f,.054f,walnut,.045f,13);
   d.ell(METAL,v+Y*.254f,gray(.089f),gold,{},16);
 }
 for(int j=-8;j<=8;j++){
   V v=p+V{j*.149f,-.072f,.862f};
   d.ell(WOOD,v,{.046f,.033f,.017f},j&1?bronze:lemon,{},10);
 }
 // Face, raised chapter ring and ticks, fluted star and two hand-set pointers.
 V f=at(0,cy,-2.41f);
 d.solid(WOOD,f,f+Z*.228f,1.304f,walnut,1.25f,80);
 d.solid(GLAZE,f+Z*.216f,f+Z*.25f,1.174f,cream,1.166f,88);
 d.ring(METAL,f+Z*.24f,{},1.205f,.072f,gold,100,12);
 d.ring(METAL,f+Z*.262f,{},1.12f,.015f,bronze,100);
 d.ring(WOOD,f+Z*.261f,{},.803f,.017f,bronze,100);
 d.solid(GLAZE,f+Z*.25f,f+Z*.26f,.786f,enamel,-1,98);
 for(int i=0;i<60;i++){
   M B=rz(i*tau/60);bool tick=i%5==0;
   d.box(WOOD,f+B*V{0,tick?.957f:1.065f,.262f},{tick?.044f:.009f,tick?.111f:.035f,.012f},ink,B);
   if(!tick)continue;
   d.ell(METAL,f+B*V{0,.69f,.277f},{.035f,.076f,.023f},gold,B,13);
   d.lens(WOOD,f+B*V{0,.178f,.274f},f+B*V{0,.573f,.274f},.064f,.026f,aqua*.68f,Z,.81f);
 }
 for(int i=0;i<2;i++){
   float z=.341f+i*.075f,r=i?.668f:.99f;
   M B=rz(i?1.019f:-1.076f-float(int(a)/24)*tau/60);
   d.bar(METAL,f+B*V{0,-.26f,z},f+B*V{0,r,z},.05f,lemon,12,.016f);
   d.lens(METAL,f+B*V{0,.18f,z},f+B*V{0,r,z},.072f,.023f,gold,Z,.882f);
   d.ell(METAL,f+B*V{0,-.22f,z},gray(.072f),gold,B);
 }
 d.solid(METAL,f+Z*.379f,hub,.131f,bronze,.087f);
 for(int j:{-1,1}){
   // Hanging chains and pinecone weights remain behind the swinging rod.
   float x=j*1.407f;
   for(int i=0;i<34;i++){
     V p=at(x,-.762f-.083f*i,-2.328f);
     d.ring(METAL,p,ry(i%2?.99f:0)*rx(.19f),.05f,.012f,gold,10,5);
   }
   V p=at(x,-2.08f+.4f*j,-2.233f);
   d.ell(WOOD,p,{.216f,.48f,.199f},bronze,{},21);
   for(int i=-3;i<=3;i++)for(int k=0;k<6;k++){
     M B=ry((k+.5f*(i&1))*tau/6);
     float r=.207f-.011f*i*i;
     d.ell(WOOD,p+Y*(i*.103f)+B.z*r,{.100f,.126f,.050f},mix(bronze,gold,.27f+.14f*bipolar(i+7*k)),B*rx(.32f),11);
   }
 }
}
void bob(Stage& d,const Swing &sw){
 M R=sw.R;
 V p=sw.bob;
 d.box(WOOD,hub-R.y*(arm*.5f),{.091f,arm*.504f,.039f},walnut,R);
 for(int j:{-1,1})d.bar(METAL,hub+R*V{j*.056f,0,.044f},p-Z*.181f+R.x*(j*.056f),.019f,gold);
 d.ell(METAL,hub+Z*.068f,{.177f,.177f,.081f},gold,R,29);
 d.ell(WOOD,hub+Z*.127f,gray(.081f),walnut,R);
 d.ell(METAL,p,{.777f,.777f,.211f},bronze,R,76);
 d.ring(METAL,p+Z*.105f,R,.71f,.073f,gold,85,14);
 d.ring(METAL,p+Z*.153f,R,.658f,.022f,lemon,86,10);
 d.ell(GLAZE,p+Z*.096f,{.633f,.633f,.14f},enamel,R,64);
 d.ring(METAL,p+Z*.18f,R,.562f,.011f,gold,86,8);
 for(int i=0;i<24;i++){
  M B=R*rz(tau*i/24);
  d.ell(METAL,p+B*V{0,.606f,.168f},gray(.021f),lemon,B,10);
  d.lens(METAL,p+B*V{0,.107f,.23f},p+B*V{0,(i&1)?.428f:.536f,.193f},(i&1)?.021f:.044f,.024f,(i&1)?bronze:gold,Z,.829f,10,-.47f);
 }
 d.ring(METAL,p+Z*.247f,R,.199f,.029f,gold);
 d.ell(GLAZE,p+Z*.249f,{.174f,.174f,.086f},wine,R,33);
 // Two wrought arms cradle the turned rail. The bird grips the rail with six wired toes.
 V c=sw.perch;
 for(int j:{-1,1}){
   V e=c+R.x*(j*.532f);
   d.stroke(METAL,p+R*V{.344f*j,.594f,.071f},p+R*V{.524f*j,.905f,.049f},e-R.y*.333f,e,gold,.042f,.054f);
   d.ring(METAL,e-R.y*.098f,R,.079f,.021f,gold,22);
   d.ell(METAL,e+R.x*(j*.111f),gray(.081f),gold,R,18);
 }
 d.solid(WOOD,c-R.x*.612f,c+R.x*.612f,.066f,cherry,-1,24);
 for(int j:{-1,1})d.ring(METAL,c+R.x*(j*.513f),R*ry(pi/2),.066f,.014f,gold,22);
}
}
