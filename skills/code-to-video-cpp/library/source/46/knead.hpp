#pragma once
namespace kneadfilm {
const V orange=rgb(0xff9124),pool=rgb(0x16d5ce),cherry=rgb(0xf52449),lemon=rgb(0xffdd11),citron=rgb(0xc9e838),grape=rgb(0x7f44da),ink=rgb(0x251332),milk=rgb(0xffffef);
const V hues[]={cherry,pool,orange,lemon,citron,grape};
void lump(Stage&d,V loc,V size,V col,M R={},int res=32,float rough=.055f){
 d.globe(DOUGHSKIN,res,max(6,res/2),[&](V q,float u,float v){
    V a=q*size;
    float w=control?0.f:rough*(noise(q*1.63f)+.43f*noise(q*4.9f)+.125f*noise(q*13.7f));
    return Vertex{loc+R*(a*(1+w)),col,a};});
}
void counter(Stage&d,float f){
 // Sunlit playroom, open tubs, loose lids and cut-out dough.
 d.grid(BOARD,38,15,[&](float u,float v){
   V q{42*u-21,0,15*v-7.5f};return Vertex{q,rgb(0x3986b7),q};});
 box(d,MATTE,{0,3,-12},{21,4,.27f},rgb(0x5f9eb1));
 for(int i=-4;i<=4;i++){
   V c{i*3.45f,3.4f,-11.42f};
   box(d,LAMP,c,{1.59f,3.17f,.08f},i%3?rgb(0xffedb3):rgb(0xbcf7ff));
   box(d,MATTE,c+Z*.18f,{1.69f,.12f,.12f},milk);
 }
 for(int i=-3;i<=5;i++){
   V c{i*2.67f-1.77f,0,-5.43f+.51f*bipolar(i+13)};
   int n=(i+13)%6;
   if(i==0||i==2)continue;
   V hue=hues[n];
   turn(d,PLASTIC,c,{},mix(lemon,hue,.24f),{{0,.01f},{0,.94f},{.11f,.96f},{2.25f,1.06f},{2.26f,1.12f},{2.36f,1.12f},{2.4f,1.06f},{2.39f,.002f}});
   turn(d,PLASTIC,c+Y*.07f,{},hue,{{2.28f,1.08f},{2.29f,1.15f},{2.48f,1.15f},{2.55f,1.12f},{2.57f,1.f},{2.47f,.98f},{2.47f,.0f}});
   d.ring(PLASTIC,c+Y*.18f,rx(pi/2),.948f,.038f,hue);
   for(int j=0;j<14;j++){
     float a=tau*j/14;
     d.bar(PLASTIC,c+ry(a)*V{0,2.38f,1.15f},c+ry(a)*V{0,2.52f,1.15f},.035f,hue);
   }
 }
 for(int j=0;j<8;j++){
  M R=ry(j*2.1f);
  V c{(j-3)*2.19f,.08f,j%3==1?2.55f:-2.85f};
  if(j%3==1)c+=X*1.12f;
  int n=j%2?7:5;float h=j%3==1?.078f:.156f;
  V col=hues[(j*7+1)%6];
  d.grid(DOUGHSKIN,64,8,[&](float u,float v){
    float a=tau*u,r=(.54f+.12f*cosf(a*n))*s(0,.39f,v)*(1-.92f*s(.85f,1,v));
    V q{cosf(a)*r,s(.34f,.86f,v)*h*2-h,sinf(a)*r};return Vertex{c+R*q,col,q};},true);
  if(j%3!=1){
   V o=c+Z*.25f-X*.44f;
   auto arm=[&](float u){float a=tau*u,r=.558f+.12f*cosf(a*n);return R*V{r*cosf(a),0,r*sinf(a)};};
   d.grid(PLASTIC,80,1,[&](float u,float v){V q=arm(u);q.y=v*.51f;return Vertex{o+q,pool,q};},true);
   d.tube(PLASTIC,80,8,[&](float u){return o+arm(u)+Y*.51f;},pool,.057f);
  }
 }
 for(int i=0;i<240;i++){
   int k=67*i+305;float z=bipolar(k+1)*3.68f;
   float x=bipolar(k+3)*8.22f;
   if(abs(z)<1.08f&&x<6)continue;
   float r=.017f+.104f*pow4(rnd(k+2));
   V col=hues[k%6];
   lump(d,{x,r*.49f,z},{r*1.36f,r*.62f,.86f*r},col,ry(3*k),8,.194f);
 }
}
struct Act{
 float f,roll,wind,rise,hop,jump,coilX,coilY,slide,travel,pinX,pinY,angle,height;
 static constexpr float len=7.09f,base=-3.64f,pinR=.86f;
 Act(float t):f(t){
   roll=ease(0,40,f,.16f);
   wind=ease(38,82,f,.18f);
   rise=s(50,81,f);
   hop=s(99,114,f)+s(121,138,f);
   jump=pulse(94,102,106,117,f)+pulse(117,125,130,140,f);
   travel=1.36f*hop;
   slide=-1.68f*rise+travel;
   coilX=base+wind*len+slide;
   coilY=.415f+.461f*rise+.074f*jump;
   float follow=3.201f*s(55,87,f)+1.32f*s(106,121,f)+1.34f*s(128,142,f);
   pinX=4.15f-8.83f*roll+follow;
   pinY=pinR+.797f*s(38,34,f)+.55f*s(7,0,f)+.074f*bell((f-42)/1.7f)+.29f*bell((f-87)/3.1f);
   angle=(4.15f-pinX)/pinR;
   height=.79f;
 }
};
void machine(Stage&d,const Act&a){
 float spin=a.angle;
 V c{a.pinX,a.pinY,-.46f*s(39,66,a.f)};
 M R=rz(spin)*rx(pi/2);
 // Lemon coloured hand roller, turned cheeks and buttoned wooden grips.
 turn(d,PLASTIC,c,R,lemon,{{-1.25f,.012f},{-1.25f,.685f},{-1.23f,.764f},{-1.18f,.828f},{-1.11f,.86f},{1.11f,.86f},{1.18f,.828f},{1.23f,.764f},{1.25f,.686f},{1.25f,.001f}},68);
 for(float h:{-1.f,1.f}){
  M B=R*rx(h>0?0:pi);
  d.ring(PLASTIC,c+B.y*1.208f,B*rx(pi/2),.781f,.042f,orange,52,9);
  d.ring(PLASTIC,c+B.y*1.251f,B*rx(pi/2),.55f,.034f,orange,52,9);
  for(int i=0;i<9;i++){
    float r=tau*i/9.f;
    d.ell(PLASTIC,c+B*V{cosf(r)*.43f,1.25f,sinf(r)*.43f},{.05f,.022f,.05f},milk,B,10);
  }
  turn(d,WOOD,c,B,rgb(0xf3c380),{{1.22f,.21f},{1.5f,.165f},{2.07f,.168f},{2.11f,.01f}},26);
  turn(d,PLASTIC,c,B,cherry,{{1.37f,.164f},{1.44f,.22f},{1.54f,.25f},{1.94f,.294f},{2.06f,.262f},{2.13f,.16f},{2.15f,.002f}},32);
  d.ring(PLASTIC,c+B.y*1.57f,B*rx(pi/2),.252f,.025f,milk,30,7);
  d.ring(PLASTIC,c+B.y*1.95f,B*rx(pi/2),.283f,.027f,milk,30,7);
 }
 for(int i=0;i<16;i++){
  float r=tau*rnd(17*i+42);V c0=c+R*V{.86f*cosf(r),.83f*bipolar(14*i+8),.86f*sinf(r)};
  lump(d,c0,{.065f,.045f,.015f},hues[i%3],orient(c0-c),9,.2f);
 }
}
struct Slice{V p,up;float squash;};
void windDough(Stage& d,const Act&a){
 // Integrate the angle along the released length backwards from the fixed tangent at the table.
 constexpr int N=306;
 array<Slice,N+1> path;
 const float k=.119f,ds=a.len/N;
 auto turnAngle=[=](float l){return (sqrtf(.161f*.161f+2*k*l)-.161f)/k;};
 float bent=a.wind*a.len,theta=turnAngle(bent);
 V pos{a.base+a.len+a.slide,a.coilY,0},prev=X;
 float curl=s(.03f,.16f,a.wind);
 // Carry the free end a little past the tangent. Seat the whole outer wrap, not just its tip.
 float load=s(69,89,a.f),lean=load*(.527f-.047f*a.jump+.038f*bell((a.f-89)/4.2f));
 M seat=rz(lean);
 V pivot{a.coilX-k,a.coilY+sqrtf(.161f*.161f+2*k*bent),0};
 V offset=V{-.146f,-.114f,0}*load;
 if(curl>0){
   V center{a.coilX-k,a.coilY+sqrtf(.161f*.161f+2*k*bent),0};
   lump(d,center+offset,{.485f*curl,.505f*curl,.81f*curl},orange,rz(-theta+lean),48,.062f);
 }
 for(int i=N;i>=0;i--){
  float u=ds*i;
  float r=turnAngle(min(u,bent))-theta;V t{cosf(r),sinf(r),0};
  float press=s(-.83f,-.19f,a.base+u-a.pinX);
  if(a.f>=40)press=1;
  if(i!=N)pos=pos-ds*.5f*(t+prev);
  path[i]={pos,V{-t.y,t.x,0},press};
  prev=t;
 }
 const V colour[3]={cherry,pool,orange};
 for(int layer=0;layer<(control?1:3);layer++){
 int seg=control?64:38;
 d.grid(control?RUBBER:DOUGHSKIN,seg,N,[&](float u,float v){
   float r=tau*u,ss=a.len*v;
   Slice q=path[int(v*N+.5f)];
   float P=q.squash,ramp=s(.02f,.92f,P);
   float T=mix(1.46f,.785f,ramp);
   float taper=min(ss,a.len-ss),cap=sqrtf(max(.001f,1-sq(sat(1-taper/.235f))));
   float along=spow(sinf(r),.79f),across=spow(cosf(r),mix(.95f,.58f,P));
   float swell=1+curl*.319f*s(6.5f,1.08f,ss);
   float depth=.348f*1.46f/T;
   float D=(1.02f+.046f*P)*depth*across*cap*swell;
   float y=control?.5f*along*cap:(layer-1)*.316f+.190f*along*cap;
   V uv{ss,y*1.09f+layer*.5f,D*.91f};
   float rid=sin(4.6f*ss+layer*4.f),pinch=noise(uv*5.f);
   float seam=s(.1f,.8f,abs(across));
   if(!control){
     // Each pinch becomes part of the strip before it winds. Vary the width and the squeezed lip separately.
     D+=cap*(.036f*rid+.014f*sin(12*ss-1.5f*layer)+.023f*pinch+.004f*noise(uv*19.f)+.004f*noise(uv*34.f)*seam);
     float stamp=frac(.94f*ss+.39f*layer)-.45f;
     float dent=bell(stamp/.239f)*bell((along-.29f)/.62f);
     D-=.052f*dent*seam*P;
     y+=.019f*sin(5.6f*ss+across*.78f)+.016f*rid+.012f*pinch+.006f*noise(uv*17);
   }
   float level=(.5f*(T-.79f))*s(.25f,.0f,a.wind)-(.461f*a.rise+.074f*a.jump)*s(.0f,1.06f,ss-bent);
   V p=q.p+q.up*(T*y)+Z*D+Y*level;
   p=pivot+seat*(p-pivot)+offset;
   float crush=load*s(.92f,.285f,p.y-.074f*a.jump);
   p.y+=.068f*crush;
   p.z*=1+.084f*crush;
   p.x+=.12f*crush*(p.x-a.coilX+.29f);
   p.y=max(.006f,p.y);
   V col=colour[control?clamp(int(1.5f+3*y),0,2):layer];
   return Vertex{p,col,control?V{0,y,0}:uv};
 },true);
 }
}
V footTail(const Act&a){return {a.coilX-.25f-1.31f*a.rise+.091f*a.jump,.17f,.17f};}
// Flakes peel away from the near shoulder exactly when the barrel reaches them.
void scatter(Stage&d,const Act&a){
 for(int i=0;i<31;i++){
   int j=977*i+414;float x=3.33f-6.55f*rnd(j),r=.025f+.043f*rnd(j+1);
   float start=37.4f-32.6f*(x+3.33f)/6.66f;
   if(a.f<=start)continue;
   float t=sat((a.f-start)/(6+5*rnd(j+2))),u=s(0,1,t);
   V c{x+.38f*bipolar(j+4)*u,r*.57f+(.19f+.24f*rnd(j+5))*sin(t*pi),.49f+u*(.46f+.67f*rnd(j+6))};
   lump(d,c,{r*1.31f,r*.71f,r*.84f},hues[i%3],ry(3*j+t*6)*rx(.77f*sin(pi*t)),9,.16f);
 }
}
void feet(Stage&d,const Act&a){
 if(a.wind<=0)return;
 V tail=footTail(a);
 V attach{a.pinX+.515f,a.pinY-.569f,.37f};
 tail=tail+X*.142f-Y*.076f;
 float grow=s(38,44,a.f);
 float pull=sat((tail.x-attach.x)/2.82f);
 if(tail.x>attach.x){
  d.loft(DOUGHSKIN,67,16,[&](float u){
    V c=mix(attach,tail,u);c.y-=.14f*sin(pi*u);c.z+=.17f*sin(3*pi*u)*(1-.86f*pull);
    float r=(.035f+.056f*(1-pull)+.078f*pow8(2*u-1))*(.89f+.12f*sinf(18*u))*grow;
    c.y=max(c.y,r);return Vertex{c,citron,gray(r)};
  });
 }
 float ready=a.rise;
 V tip{a.coilX+1.9f*ready+.35f*a.jump,.17f,.32f*ready};
 d.grid(DOUGHSKIN,42,112,[&](float u,float v){
   float r=tau*u;
   float h=grow*(.1f+.26f*ready)*powf(max(.0001f,sin(pi*v)),.49f);
   float w=(.084f+.71f*ready)*powf(max(.0002f,sin(pi*v)),.46f)*grow;
   float j=.072f*sin(v*23.f-.29f*a.f)*ready;
   V vtx=mix(footTail(a),tip,v)+V{0,-.14f,0};
   vtx.y+=h*(.79f+spow(sinf(r),1.19f))+a.jump*bell((v-.461f)*5.f)*.096f+j*.4f;
   vtx.z+=w*spow(cosf(r),.73f)*(1+.72f*j);
   // Press a socket into the arched foot, rolling up the flanks where the spiral bears down.
   float weight=s(62,86,a.f),dx=vtx.x-a.coilX+.242f;
   float ledge=weight*s(1.44f,.65f,abs(dx))*s(.0f,.25f,v)*s(.93f,.74f,v);
   float ridge=.126f+.178f*sq(dx)-.044f*bell(dx/.416f);
   float rim=s(-.31f,.76f,sinf(r));
   vtx.y+=ledge*ridge*rim;
   vtx.z+=ledge*.081f*cosf(r);
   vtx.y=max(.009f,vtx.y);
   float nook=s(.064f,.64f,sinf(r))*s(1.063f,.744f,abs(vtx.z))*ledge;
   V hue=mix(citron,lemon,s(-.12f,-.37f,sinf(r)));
   hue=mix(hue,rgb(0x747121),nook*.781f);
   return Vertex{vtx,hue,V{3*v,h*sinf(r),w*cosf(r)}};
 },true);
}
void greet(Stage&d,const Act&a){
 float f=a.f,head=s(67,89,f);
 if(head<=.001f)return;
 float surprise=pulse(102,110,114,126,f),look=pulse(111,121,133,141,f);
 float lean=.22f*a.jump-.13f*surprise;
 V base{a.coilX+1.16f*a.rise,.22f,.192f};
 V top=base+V{.62f+lean,1.03f+.072f*sinf(f*.31f)+.15f*surprise,.08f}*head;
 float bob=.21f*bell((f-88)/4.1f);
 top.y+=bob;
 M R=ry(.288f-.49f*look+.052f*a.jump)*rz(-.092f+.16f*a.jump-.19f*surprise);
 // Rolled neck and soft cheek mass share the same undercut.
 d.loft(DOUGHSKIN,33,26,[&](float t){
   V q=bez(base,base+V{.46f,0,0}*head,top-Y*(.42f*head),top,t);
   float r=(.451f+.125f*t-.075f*sinf(pi*t)+.021f*sinf(4*pi*t))*head;
   return Vertex{q,citron,V{r,r*1.1f,0}};
 });
 auto headPiece=[&](V where,V rad,V col,int slices=28,float rough=.05f){lump(d,top+R*(where*head),rad*head,col,R,slices,rough);};
 headPiece({0,0,0},{.767f,.619f,.648f},citron,58,.043f);
 for(float h:{-1.f,1.f}){
   float grow=s(75+(h+1)*2,92+(h+1)*2,f);
   headPiece({.481f*h,-.049f,.449f},{.153f,.099f,.052f},rgb(0xff785b),28,.08f);
   for(int j=0;j<3;j++)headPiece({(.462f+.07f*(j-1))*h,.058f+.037f*(j%2),.499f-.05f*j},gray(.027f),orange,9);
   if(grow<=.001f)continue;
   V root=top+R*V{h*.298f,.34f,0}*head;
   float sway=.048f*sin(.281f*(f-90)+h*.36f)+.08f*surprise+.065f*look;
   float spring=.19f*bell((f-92-2*h)/3.7f);
   V tip=root+R*V{h*.158f+sway,.826f+.078f*h+spring+.087f*cosf(f*.39f+h),.105f}*grow;
   d.loft(DOUGHSKIN,20,18,[&](float t){
    V p=bez(root,mix(root,tip,.44f)+R*V{-.083f*h,.061f,.064f}*grow,tip,t);
    float r=(.14f-.052f*sinf(t*pi)+.012f*sinf(t*14.f))*grow;
    return Vertex{p,citron,gray(r)};});
   float blink=1-.952f*(pulse(95,99,100,103,f)+pulse(133+h,136+h,137+h,140+h,f)*(h<0));
   M S=R*ry(-.05f*h-.09f*look);
   V off{.078f-.163f*look,.04f*surprise-.056f*look,0};
   auto eye=[&](V loc,V rad,V col,int res){lump(d,tip+S*loc*grow,rad*grow,col,S,res,.031f);};
   eye({0,0,0},gray(.338f),citron,36);
   eye({0,0,.117f+.21f*(1-blink)},{.32f,.313f*blink,.277f*blink},milk,39);
   eye(off+V{0,0,.345f},{.163f,.182f*blink,.081f*blink},ink,29);
   if(blink>.3f){
    eye(off+V{-.043f,.073f,.421f},{.043f,.048f,.024f},milk,13);
    eye(off+V{.057f,-.062f,.42f},gray(.019f),milk,9);
   }
 }
 float mouth=.105f+.036f*surprise+.008f*a.jump;
 d.grid(DOUGHSKIN,40,14,[&](float u,float v){
   float x=.35f*(2*u-1)*(1-.52f*surprise),y=-.063f-sinf(pi*u)*(.068f+(2*v)*mouth);
   float z=.647f*sqrtf(max(.002f,1-sq(x/.77f)-sq(y/.62f)))+.013f+.022f*sinf(v*pi);
   V q{x,y,z};
   return Vertex{top+R*(q*head),v>.65f&&sq((u-.45f)*2.65f)+sq((v-.98f)*3.17f)<1?cherry:ink,q};
 });
 for(float h:{-1.f,1.f})headPiece({h*.087f,.073f,.641f},{.031f,.039f,.022f},rgb(0xa5b423),15);
}
}
void knead(Stage&d){
 using namespace kneadfilm;
 Act a(d.frame);float f=a.f;
 float drift=s(0,39,f),roll=s(37,80,f),close=s(70,97,f);
 float x=1.23f-2.81f*drift+3.05f*roll+.17f*close+1.27f*s(97,115,f)+1.33f*s(120,138,f);
 V target{x,1.12f+.62f*roll,.1f};
 d.view(target+V{-3.85f-.65f*drift+6.18f*roll,4.10f-2.79f*roll,11.78f},target,
        8.45f+.23f*drift-.74f*roll-.08f*close+.77f*s(97,112,f),target+Z*.51f,49.f,-.016f+.024f*roll);
 d.sun({-.81f,1.19f,.82f},{x,.54f,0},11.5f);
 d.fogStart=1.74f;d.fogEnd=9.5f;d.fogAmount=.46f;d.fogColour=rgb(0xa4d6e0);
 d.sky=rgb(0x9db6e9);d.ground=rgb(0xca8575);d.ambient=.31f;d.fill=.15f;d.keep=1.44f;
 d.key={1.07f,1.f,.84f};d.edge={.59f,.68f,.76f};d.vignette=.57f;d.aoStrength=1.16f;d.grain=2.39f;d.bloom=.031f;d.softness=.173f;
 d.zenith=rgb(0xb2f4ff);d.horizon=rgb(0xffdc99);
 counter(d,f);machine(d,a);windDough(d,a);feet(d,a);greet(d,a);scatter(d,a);
}
