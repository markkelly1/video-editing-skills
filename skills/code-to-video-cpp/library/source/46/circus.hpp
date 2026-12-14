#pragma once
namespace circus {
const V sienna=rgb(0xdd854a),sun=rgb(0xfead59),lip=rgb(0x97282f),rose=rgb(0xc1343f),scarlet=rgb(0xee3328),navy=rgb(0x151331),blue=rgb(0x2b5e90),gold=rgb(0xffc044),white=rgb(0xffedce),black=rgb(0x251621),skin=rgb(0xf09350);
struct Flex{
 float f,pose,push,fall,burst,trav,flex,large,horror,side,arch,hat,snap;
 V crown;M H;
 Flex(float t):f(t){
   pose=s(0,24,f);fall=s(29,50,f);
   push=pulse(16,23,29,39,f);
   burst=s(75,110,f);large=s(80,115,f);snap=bell((f-113)/5.3f);
   trav=s(43,80,f);flex=s(58,89,f);
   horror=s(33,46,f);side=2*s(47,78,f)-1;
   arch=pulse(45,59,74,87,f);
   hat=s(92,116,f);
   crown={-.36f*large+.036f*sinf(f*.213f)-.139f*snap,3.39f+.074f*pose-.22f*fall+.24f*arch+.027f*sinf(f*.19f),.37f};
   H=ry(.124f*side+.055f*push)*rz(-.07f-.18f*side*horror+.47f*large+.07f*snap)*rx(.083f*horror-.21f*large);
 }
};
}
namespace circus {
// Facet a rolled pellet by a blunt knife. Keep the flat marks beside softer finger work.
void slab(Stage&d,V c,V size,V hue,M R={},float bevel=.77f,int res=28,float lump=.05f){
 d.globe(WAX,res,res/2,[&](V q,float u,float v){
   float p=control?.98f:bevel;V b{spow(q.x,p),spow(q.y,p),spow(q.z,p)};
   V local=b*size;
   if(!control){
     float groove=s(.28f,.03f,abs(q.x+.57f*q.y-.32f))*.12f;
     float crease=bell((local.x+.16f*local.y+.027f*sinf(15*local.z))/.029f);
     local=local*(1+lump*(noise(q*2.3f)+.39f*noise(q*6.1f)-.28f*crease)-.09f*groove);
     local.y=min(local.y,.956f*size.y);
     // Each new surface gets a skim of dragged pigment.
     return Vertex{c+R*local,hue*(1+.038f*noise(b*4)-.036f*crease),b*size};
   }
   return Vertex{c+R*local,hue,local};},control?0:.056f);
}
void marquee(Stage&d,const Flex& a){
 for(int i=0;i<34;i++){
   float c=i/34.f;
   d.grid(FOG,10,21,[&](float u,float v){
     float theta=tau*(c+u/34),r=1.f+8.33f*v;
     float h=5.75f-.111f*r+.12f*sinf(pi*u)*v-.071f*sin(pi*v);
     V p{r*cosf(theta),h,r*sinf(theta)};
     return Vertex{p,(i%2?rgb(0x74243f):rgb(0xb66a57))*(1-.40f*v+.086f*cosf(tau*u)),p};});
 }
 turn(d,FOG,{0,5.64f,0},{},rgb(0x9a3946),{{-.07f,.001f},{-.068f,.71f},{0,1.019f},{.057f,1.08f}});
 d.ring(FOG,{0,5.64f,0},rx(pi/2),1.f,.032f,rgb(0xf3aa44));
 for(int i=0;i<18;i++)d.ell(FOG,ry(i*tau/18)*V{0,5.6f,.87f},gray(.046f),gold,{},10);
 for(int i=-9;i<=9;i++){
   float x=i*1.5f;
   d.grid(VELVET,18,11,[&](float u,float v){V p{x+1.51f*u,-1.f+6.14f*v,-4.89f+.41f*cosf(tau*u)+.19f*sin(pi*v)};return Vertex{p,i%2?navy:rgb(0x29405a),p};});
   if(i%4==0)turn(d,GOLD,{x,0,-3.9f},{},gold,{{-.1f,.1f},{4.95f,.1f}});
   if(i%4==0){
     auto ribbon=[&](float u){return V{x+6*u,4.9f-1.81f*sin(pi*u),-3.77f};};
     d.tube(GOLD,56,8,ribbon,rose,.083f);
     for(int j=0;j<19;j++){
       V p=ribbon(j/19.f);
       d.ell(LAMP,p-Y*.138f,gray(.073f),rgb(0xffb65c)*1.8f,{},10);
     }
   }
 }
 for(float h:{-1.f,1.f}){
   V z{h*3.89f,2.7f,1.36f};M B=ry(-h*.12f);
   box(d,WOOD,z,{.23f,4.34f,.23f},rgb(0x682827),B);
   box(d,GOLD,z-X*h*.215f,{.039f,4.34f,.25f},gold,B);
   for(int i=0;i<10;i++){
     V p=z+V{0,(i-4)*.64f,.22f};
     d.ell(GOLD,p,gray(.165f),gold,B,16);
     d.ell(LAMP,p+Z*.128f,gray(.14f),rgb(0xffcb79)*2.3f,B,18);
   }
 }
 box(d,WOOD,{0,.47f,1.55f},{4.f,.19f,.4f},rgb(0x842620));
}
void fist(Stage&d,V c,M R,float h){
 auto part=[&](V offset,V rad,V hue,M D={},float k=.66f){slab(d,c+R*offset,rad,hue,R*D,k,20);};
 part({0,.06f,0},{.36f,.373f,.32f},skin);
 for(int i=0;i<4;i++){
   float t=i/3.f,w=.108f+.017f*sin(pi*t);
   V root{h*(.29f-.543f*t),.21f+.051f*sin(pi*t),.205f};
   part(root,{w,.224f,.176f},mix(skin,sun,.3f*t),rx(.19f)*rz(h*(.13f-.23f*t)));
   part(root-Y*.121f+Z*.055f,{w,.125f,.113f},skin);
   if(!control)d.tube(WAX,6,5,[&](float u){return c+R*(root+V{(u-.5f)*.152f,-.027f-.013f*sin(pi*u),.175f});},sienna,.013f);
 }
 part({-.236f*h,-.018f,.298f},{.239f,.134f,.123f},sun,rz(-.41f*h));
 part({-.127f*h,-.033f,.405f},{.09f,.07f,.025f},rgb(0xfbb581),rz(-.34f*h));
 turn(d,WAX,c,R,navy,{{-.51f,.288f},{-.474f,.344f},{-.306f,.337f},{-.263f,.31f}});
 for(float v:{-.456f,-.321f})d.ring(WAX,c+R.y*v,R*rx(pi/2),.327f,.022f,gold,28,6);
}
void arm(Stage&d,const Flex&a,float h){
 bool left=h<0;
 float flex=left?a.pose+.113f*s(123,139,a.f):a.pose*.55f+.45f*a.flex;
 float wilt=left?a.fall:0;
 float bulge=left?(1-a.fall)*(1.04f+.25f*a.push)+.237f*bell((a.f-136)/4.f):.27f+.17f*a.pose+1.31f*a.large+.102f*a.snap;
 float sweep=left?0:a.burst;
 V shoulder{1.05f*h,2.24f+.093f*flex,.07f};
 float tilt=-.54f+.68f*flex-.49f*wilt+.8f*sweep;
 V elbow=shoulder+V{h*cosf(tilt),sinf(tilt),.05f}*1.718f;
 float tuck=-.136f+.286f*flex-.532f*wilt-.968f*sweep+.252f*s(120,139,a.f)*wilt;
 V palm=elbow+V{-h*sinf(tuck),cosf(tuck),.07f}*1.61f;
 M R=rz(h*tuck)*ry(-.47f*h);
 auto limb=[&](V p,V q,float r,float thick,bool lower){
   d.grid(WAX,28,24,[&](float u,float v){
     float e=tau*u;
     float f=s(0,.22f,v)*s(1,.72f,v);
     float w=mix(r,thick,v)*(1+(lower?.148f:.16f)*sin(pi*v));
     V axis=norm(q-p);
     V across{axis.y,-axis.x,0};across=norm(across);
     V uv{w*cosf(e),len(q-p)*v,w*sinf(e)};
     float l=control?1:1+.054f*noise(uv*6)+.016f*sinf(v*40);
     V t=mix(p,q,v)+l*w*(across*cosf(e)+norm(cross(axis,across))*sinf(e));
     return Vertex{t,mix(sienna,skin,.38f+.62f*f),uv};},true);
 };
 limb(shoulder,elbow,.52f,.434f,false);
 limb(elbow,palm,.411f,.25f,true);
 slab(d,elbow,{.451f,.474f,.408f},skin,rz(-h*.21f));
 V mass=mix(shoulder,elbow,.53f)+V{-.19f*sweep*h,.23f+.32f*bulge-.25f*wilt,.11f};
 V rad{.626f+.214f*bulge,.39f+.469f*bulge,.373f+.207f*bulge};
 M B=rz(h*tilt*.32f);
 // Glued load-bearing slabs rolled upwards. The edges compress and rake under the thumb.
 if(!control){
    for(int j=0;j<3;j++){
      float u=j/2.f;
      V rr=rad*V{.96f-.21f*sq(u-.48f),j==1?.683f:j==0?.489f:.604f,j==1?.954f:j==0?.758f:.814f};
      V center=mass+B*(rad*V{h*(.12f-.28f*u),-.5f+1.015f*u,.084f*cosf(4*u)});
      M D=B*rz(h*(u-.56f)*(.59f+.19f*bulge));
      slab(d,center,rr,mix(sienna,sun,.52f+.205f*u),D,.83f,36,.043f);
      if(j==1||j==2)for(int k=0;k<(j==1?2:3);k++){
        float base=(k-1.5f)*.063f+(j==2?.08f:-.32f);
        d.loft(WAX,15,6,[&](float t){
          float x=base+(j==1?.38f:.18f)*t,y=-.185f+.39f*t+.083f*sin(t*pi);
          float z=powf(max(.001f,1-powf(abs(x),2.43f)-powf(abs(y),2.43f)),.414f);
          V q{x,y,z};
          return Vertex{center+D*(q*rr),k%2?sienna:sun,gray(.013f*sin(pi*t))};
        });
      }
    }
 }else slab(d,mass,rad,skin,B,.99f,44);
 slab(d,shoulder,{.58f,.553f,.544f},skin,rz(h*.21f));
 fist(d,palm,R,h);
}
void torso(Stage&d,const Flex&a){
 V c{0,1.31f,0};
 auto bulk=[&](float u,float v){
   float theta=tau*u,ry=sin((v-.5f)*pi),r=cos((v-.5f)*pi);
   float x=1.51f*powf(max(.0001f,r),.67f)*(.97f+.39f*ry),z=.86f*r;
   V q{sin(theta)*x,ry*1.58f,cos(theta)*z};
   q.y+=.06f*a.pose;q.x-=.12f*a.large*v;
   return q;
 };
 d.grid(HIDE,80,54,[&](float u,float v){
   V q=bulk(u,v);
   return Vertex{c+q,skin,q};},true);
 for(float h:{-1.f,1.f}){
   d.loft(WAX,35,16,[&](float t){V p=bez(V{h*.81f,1.51f,.728f},V{h*1.11f,2.08f,.85f},V{h*.95f,2.9f,-.11f},V{h*.97f,1.89f,-.55f},t);
     return Vertex{p,rose,{.161f,.091f,0}};},Z);
 }
 slab(d,{0,2.38f,.16f},{.54f,.77f,.536f},skin);
 for(float h:{-1.f,1.f}){
    V b{h*.837f,1.614f,.835f};
    slab(d,b,{.091f,.095f,.031f},gold,{},.913f,19);
    for(float k:{-1.f,1.f})slab(d,b+V{k*.031f,0,.029f},gray(.014f),sienna,{},.98f,9);
 }
 slab(d,{0,.84f,.63f},{.35f,.29f,.128f},gold);
}
}
namespace circus {
void clown(Stage&d,const Flex&a){
 V c=a.crown;M B=a.H;
 float f=a.f;
 auto put=[&](V p,V r,V hue,M R={},float b=.77f,int n=28){slab(d,c+B*p,r,hue,B*R,b,n,.049f);};
 auto cord=[&](V p,V q,V r,V hue,float w,float e){d.tube(WAX,28,10,[&](float t){return c+B*bez(p,q,r,t);},hue,w,e);};
 put({0,.088f,-.087f},{.788f,.791f,.72f},black);
 put({0,.0f,0},{.763f,.763f,.693f},skin,{},.82f,48);
 put({0,-.552f,.119f},{.774f,.536f,.696f},sun,{},.57f,40);
 for(float h:{-1.f,1.f}){
   put({.769f*h,.008f,.083f},{.216f,.289f,.161f},sienna,rz(h*.11f));
   put({.807f*h,.053f,.203f},{.102f,.176f,.06f},lip);
   put({.74f*h,-.041f,.25f},{.091f,.068f,.036f},skin);
   put({.692f*h,.348f,.234f},{.086f,.32f,.178f},black,rz(h*.25f));
   put({.566f*h,-.17f,.502f},{.248f,.167f,.134f},rgb(0xf1714b),rz(h*.26f));
   put({.305f*h,-.844f,.56f},{.411f,.214f,.271f},sun,rz(.034f*h));
 }
 float tension=pulse(22,25,28,34,f),unhappy=s(35,50,f),shock=s(78,96,f);
 float blink=1-.989f*(pulse(31,34,36,39,f)+pulse(104,107,111,114,f)+pulse(128,131,132,135,f));
 for(float h:{-1.f,1.f}){
   float fly=.08f*a.horror+.08f*a.arch+.046f*h*a.horror-.027f*a.push-.048f*tension;
   float open=(.186f+fly)*blink;
   V socket{.326f*h,.242f,.602f};
   put(socket-Z*.069f,{.283f,.29f+.3f*fly,.174f},sienna);
   put(socket,{.249f,open,.174f},white,{},.84f,36);
   V gaze{  .093f*(a.side+.14f)-.013f*h-.18f*s(129,134,f),-.016f+.081f*shock-.088f*a.arch-.124f*s(129,134,f),0};
   V at=socket+gaze+Z*.157f;
   put(at,{.089f,.122f*blink,.044f},black,{},.87f,25);
   if(blink>.4f)put(at+V{-.032f,.04f,.041f},gray(.024f),white,{},.96f,9);
   V brow=socket+V{0,.248f+fly,.014f};
   float angle=.086f-.097f*unhappy-.148f*shock*h;
   cord(brow-V{.247f*h,angle,.021f},brow+Y*(.052f+.081f*shock),brow+V{.29f*h,angle,-.092f},black,.09f,.049f);
   V eyeLine=socket+Z*.039f;
   cord(eyeLine+V{-.216f,-open*.48f,0},eyeLine+V{0,-open*1.53f,.023f},eyeLine+V{.22f,-open*.48f,0},mix(sienna,lip,.44f),.033f,.011f);
 }
 float jaw=.066f+.125f*a.arch+.06f*unhappy-.089f*shock-.037f*tension+.124f*bell((f-126)/4.f);
 V lips{0,-.59f,.808f};
 put(lips,{.333f,jaw+.066f,.077f},lip);
 put(lips+Z*.047f,{.306f,jaw,.07f},black);
 for(int i=0;i<6;i++){
   float x=(i-2.5f)*.091f;
   put(lips+V{x,.48f*jaw+.014f-.24f*x*x,.109f-.23f*x*x},{.044f,.034f,.023f},white,{},.62f,12);
 }
 put(lips+V{0,-.69f*jaw,.096f},{.177f,.46f*jaw,.033f},rose,{},.74f,20);
 // Bulge crosses the face. The two curls lift in sequence as the packet passes.
 float travel=pulse(36,50,76,90,f),mx=mix(-.95f,1.09f,a.trav);
 if(travel>.001f){
   V q{mx,-.34f-.163f*a.arch,.459f-.09f*abs(mx)};
   put(q,gray(travel)*V{.537f,.587f,.534f},skin,rz(a.trav*.75f),.7f,38);
   if(!control)put(q+V{0,-.133f,.041f},{.491f*travel,.326f*travel,.523f*travel},sun,rz(-.25f),.65f,34);
 }
 for(float h:{-1.f,1.f}){
   float shove=bell((mx-.49f*h)/.511f)*travel;
   auto curl=[&](float t){
     V o{.037f*h,-.264f,.937f},q{.72f*h,-.602f,.87f},r{1.076f*h,-.21f,.61f},tip{.852f*h,-.077f,.59f};
     V p=bez(o,q,r,tip,t);
     p.y+=shove*(.09f+.42f*t)+.18f*a.push*t-.164f*shock*t;
     p.z+=.192f*shove+.121f*a.arch;
     return p;
   };
   d.loft(WAX,54,24,[&](float t){
    V p=curl(t);float r=.024f+.124f*powf(1-t,.83f)+.068f*sin(t*pi);
    return Vertex{c+B*p,black,{r,r*.716f,0}};
   });
   if(!control)for(int i=0;i<3;i++)d.loft(WAX,32,6,[&](float t){
    float r=.024f+.124f*powf(1-t,.83f)+.068f*sin(t*pi);
    return Vertex{c+B*(curl(t)+V{0,(i-1)*r*.37f,r*.66f}),rgb(0x453137),gray(.014f*sin(t*pi))};});
 }
 put({0,-.021f,.872f+.046f*a.arch},{.209f,.258f,.237f},rgb(0xf3723c),rx(-.12f),.71f,34);
 for(float h:{-1.f,1.f})put({h*.109f,-.173f,1.052f+.046f*a.arch},{.061f,.042f,.027f},lip);
 // The tassel lags as the cap is swept up and trapped between the lump and the tent.
 V home=c+B*V{.097f,.724f,-.06f};
 float lock=s(106,115,f),rise=a.hat;
 V cap=mix(home,V{1.19f,5.034f,.616f},rise)+V{0,-.071f*sin(rise*pi),.045f*sin(rise*pi)};
 M F=rz(-.177f-.28f*sin(rise*pi)+.176f*rise);
 float r=1+.28f*lock,ht=1-.38f*lock;
 turn(d,WAX,cap,F,scarlet,{{0,.003f},{0,.491f*r},{.074f*ht,.517f*r},{.723f*ht,.396f*r},{.779f*ht,.351f*r},{.778f*ht,.001f}});
 d.ring(WAX,cap+F.y*.072f*ht,F*rx(pi/2),.511f*r,.041f,gold,36,8);
 V pin=cap+F.y*.792f*ht;
 slab(d,pin,gray(.075f),gold);
 V badge=cap+F*V{0,.385f*ht,.459f*r};M badgeR=F*rx(-.125f);
 slab(d,badge, V{.153f*r,.155f*ht,.033f},gold,badgeR,.94f,21);
 slab(d,badge+badgeR*V{.047f,.031f*ht,.011f},V{.119f*r,.12f*ht,.029f},scarlet,badgeR,.96f,20);
 slab(d,badge+badgeR*V{.081f,.042f*ht,.044f},gray(.035f),gold,badgeR,.53f,10);
 V end=cap+V{-.654f-.222f*sin(rise*pi),.232f*ht+.115f*cosf(f*.22f),.23f};
 d.tube(WAX,23,7,[&](float t){return bez(pin,pin+V{-.6f,.144f,.08f},end+Y*.24f,end,t);},gold,.028f);
 for(int i=0;i<6;i++)slab(d,end+V{(i-2.5f)*.036f,-.105f,0},{.031f,.152f,.04f},i%2?gold:sienna,rz(.1f*(i-2.5f)),.82f,14);
}
}
void circusScene(Stage&d){
 using namespace circus;
 Flex a(d.frame);
 float move=s(70,117,a.f);
 V t{.208f*move,2.78f+.87f*move,.01f};
 d.view(t+V{-.64f+1.45f*move,.89f-2.01f*move,12.8f},t,9.54f-.77f*s(0,36,a.f)-.07f*move,t+Z*.84f,37,-.023f+.05f*move);
 d.sun({-.69f,.94f,1.16f},t,11.91f);
 d.key={1.04f,.814f,.59f};d.edge={.87f,.43f,.192f};d.sky=rgb(0x8babe9);d.ground=rgb(0xc94b35);
 d.ambient=.249f;d.fill=.128f;d.keep=.82f;d.fogStart=1.57f;d.fogEnd=9.6f;d.fogColour=rgb(0x261634);d.fogAmount=.58f;
 d.zenith=rgb(0x291425);d.horizon=rgb(0x903644);d.grain=2.29f;d.bloom=.102f;d.vignette=.72f;d.aoStrength=1.29f;
 marquee(d,a);torso(d,a);arm(d,a,-1.f);arm(d,a,1.f);clown(d,a);
}
