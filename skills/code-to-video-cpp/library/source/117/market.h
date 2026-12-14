#pragma once
// One beat shared between the felt hammer, the membrane, air, canvas, fruit and timber.
namespace market {
constexpr float hit=19,speed=.144f,spacing=2.72f;
constexpr unsigned pink=0xe23045,red=0xca1e29,inkblue=0x143364,teal=0x037f85,plum=0x4d233b,butter=0xffcd40;
const Ink mahogany(0x7f3627,WOOD),seawood(0x0c6268,WOOD),lemon(0xffcb29,CLOTH),rope(0xffdfa0,PLAIN);
enum {DRUM=50,PAVEMENT,FRUIT,PLASTER,LACE,HERO};
float front(float f){return (f-hit)*speed+.17f;}
float delay(float f,float z){return f-hit-(z-.17f)/speed;}
struct Bazaar:Light{
 float f;
 Bazaar(float frame):f(frame){
   skyfill={.36f,.48f,.71f};bounce={.53f,.26f,.25f};rim={.47f,.4f,.32f};ambient=.73f;key={1.24f,1.06f,.83f};
   zenith=rgb(0x26a4cf);horizon=rgb(0xfff1d1);atmos=rgb(0xffcf96);mist0=4.8f;mist1=23;haze=.78f;occlusion=1.15f;
 }
 V surface(Pixel a,const Raster&r)const{
  V p=a.p;V add=O;
  a.ao*=ease(28,86,min({a.x,a.y,r.w-1-a.x,r.h-1-a.y}));
  if(a.ink.mat==PAVEMENT)a.ao=0;
  switch(a.ink.mat){
   case PAVEMENT:{
    float u=p.z*2.62f,v=p.x*1.37f+.5f*floorf(u);
    int ux=floorf(u),vx=floorf(v);u=fract(u);v=fract(v);
    float edge=min(min(u,1-u),min(v,1-v)*1.85f);
    float seam=ease(.009f,.051f,edge+.008f*noise(p.x*58,p.z*78));
    a.ink.color*=.73f+.26f*seam+.098f*signedf(ux,vx)+.043f*noise(p.x*6,p.z*6)+.06f*noise(p.x*54,p.z*55);
    a.ink.color+=V(.09f,.06f,.05f)*bell((u-.057f)*54);
    if(!control && f>hit){
     float dz=p.z-front(f);
     add+=V(.27f,.52f,.47f)*bell((abs(p.x)-1.85f)*4)*bell((dz+1.5f)*.43f);
     add+=V(.86f,.91f,.59f)*bell(dz*11)*bell(p.x*.47f);
    }break;
   }
   case DRUM:{
    V q=p-Y*1.83f;float d=len(V(q.x,q.y,0)),angle=atan2f(q.y,q.x);
    float petal=cosf(12*angle+d*1.3f);V col=rgb(0xffe6a8);
    col*=1+.046f*noise(q.x*31,q.y*31)+.034f*noise(q.x*6,q.y*6);
    float ripple=.5f+.5f*sinf(28*d-(f-hit)*1.53f);
    col*=1+.25f*(ripple-.5f)*bell((d-(f-hit)*.11f)*3);
    if(d<.21f || (d>.29f && d<.31f)|| d>1.301f)col=rgb(inkblue);
    if(d>.22f&&d<.28f)col=rgb(red);
    if(d>.32f && d<.46f+.23f*p4(.5f+.5f*petal))col=rgb(0xd44825);
    if(d>1.02f+.13f*petal&&d<1.28f)col=rgb(petal<-.4f?red:teal);
    if(d>.76f&&d<.79f)col=rgb(0xbf762e);
    a.ink.color=col;break;
   }
   case PLASTER:{
    float v=p.x+p.z;
    a.ink.color*=1+.048f*noise(v*4,p.y*4)+.051f*noise(v*47,p.y*56)+.063f*noise(v*.8f,p.y*.7f);break;
   }
   case HERO:{
    float t=step(115,130.5f,f);
    float split=ease(130.5f,137.7f,f);
    int k=p.z>13.51f?1:-1;
    Basis frame=Basis{O,Z,Y,-X}.pitch(pi*t).yaw(-k*1.18f*split).roll((.196f+.08f*k)*split*k);
    V q=frame.inv(a.n);
    float m=atan2f(q.z,q.x)*10+.86f*sinf(q.y*5)+.14f*sinf(13*q.y+3*q.x);
    float stripe=cosf(m)+.09f*noise(q.x*31,q.y*31);
    a.ink.color=mix(rgb(0x0d4c36),rgb(0xbddb32),.11f+.76f*ease(-.24f,.27f,stripe));
    a.ink.color*=1+.054f*noise(q.x*41+q.z*16,q.y*38);
    a.ink.mat=LEAF;break;
   }
   case FRUIT:{
    float k=sinf(10*atan2f(a.n.x,a.n.z)+a.n.y*.85f+.7f*sinf(8*a.n.y));
    a.ink.color=mix(rgb(0x0a5844),rgb(0xadd741),ease(-.05f,.42f,k)*.75f+.18f);
    a.ink.mat=LEAF;break;
   }
  }
  V res=paint(a,r);
  if(a.ink.mat==DRUM)res+=a.ink.color*(.11f+.24f*bell((f-hit)*.25f));
  return fog(res+add,a.d);
 }
};
void drum(Loom&s,float f){
 V o=Y*1.83f;
 Basis t{o};
 for(int i:{-1,1}){
  s.slab(t,{i*1.13f,-1.23f,-.49f},{.19f,1.15f,.74f},.052f,mahogany);
  s.slab(t,{i*1.13f,-1.76f,-.49f},{.47f,.15f,1.38f},.048f,gold);
  s.rod(o+V(i*1.13f,-.74f,-.49f),o+V(i*1.56f,0,-.49f),.115f,mahogany);
 }
 s.tube(o-Z*1.05f,o,1.507f,1.507f,{red,WOOD},90);
 for(float d:{-.92f,-.18f,-.1f,.022f})s.torus(o+Z*d,X,Y,1.509f,.041f,gold,88);
 for(float d:{-.97f,.01f})s.torus(o+Z*d,X,Y,1.48f,.097f,{inkblue,WOOD},88,10);
 for(int j=0;j<32;j++){
  V v=xy(tau*j/32),n=xy(tau*(j+.5f)/32);
  for(int i:{0,1})s.rod(o+xy(tau*(j+i)/32)*1.55f,o+n*1.56f-Z*.945f,.017f,rope,7);
  s.ball(o+v*1.48f+Z*.094f,.039f,gold);
  s.tube(o+v*1.57f-Z*.1f,o+v*1.57f+Z*.07f,.04f,.032f,gold);
 }
 float u=max(0.f,f-hit);
 s.mesh(128,43,[&](float x,float y){
   float r=1.435f*y;
   float amp=-.074f*cosf(1.06f*u-2.8f*r)*expf(-.115f*u)*ease(hit-1,hit,f);
   return o+xy(x*tau)*r+Z*(.047f+amp*sq(1-y*y));
  },Ink(ivory,DRUM),true);
 s.torus(o+Z*.066f,X,Y,1.387f,.025f,gold,100);
 // Counterweighted mallet on a vertical brass spindle.
 V pivot{-2.07f,1.83f,.169f};
 float a=kf(f,{{0,.48f},{10,.86f},{15,.73f},{19,0},{25,.38f},{40,.25f},{68,.56f}});
 V axis=V(cosf(a),0,sinf(a)),head=pivot+axis*2.07f;
 s.tube(pivot-Y*1.82f,pivot+Y*.13f,.12f,.068f,gold,18);
 s.ball(pivot,{.19f,.18f,.19f},gold);
 s.rod(pivot-axis*.45f,head,.059f,mahogany,18);
 for(int k=0;k<4;k++)s.rod(head-axis*(.32f+k*.045f),head-axis*(.34f+k*.045f),.069f,gold,16);
 s.oval(head,axis*.237f,Y*.292f,cross(axis,Y)*(.287f-.091f*bell((f-hit)*1.2f)),{0xffdda2,CLOTH},32,17);
 s.torus(head,Y,cross(axis,Y)*(1-.31f*bell((f-hit)*1.2f)),.285f,.023f,{red,CLOTH});
 s.rod(head-axis*.37f,head-axis*.24f,.084f,gold,20);
 s.ball(pivot-axis*.45f,.216f,gold,18,11);
}
void arch(Loom&s,Basis b,float r,float crown,float thick,Ink t){
 for(int side:{-1,1})s.box(b,{side*(r+thick*.5f),crown*.5f,0},{thick,crown,thick},t);
 s.ring(b.at(0,crown,0),b.x,b.y,r,r+thick,0,pi,thick,t,26);
}
void arcade(Loom&s){
 s.box({0,-.067f,5},{30,.13f,38},{0xdeaa77,PAVEMENT});
 s.box({0,3,-3.5f},{15,9,.47f},{0x06455b,STONE});
 Basis b{{0,0,-1.36f}};
 for(int side:{-1,1})s.box(b,{side*3.9f,2.7f,0},{3.1f,6,.45f},{0xea804a,PLASTER});
 for(int i=0;i<5;i++)arch(s,b.shift(Z*(i%2*.21f)),2.12f+.103f*i,2.18f,.103f,i%2?gold:Ink(inkblue));
 for(int i=0;i<29;i++){
  V v=b.at(0,2.18f,.22f)+xy(pi*(i+.5f)/29)*2.39f;
  Basis a=Basis{v}.roll(pi*(i+.5f)/29+pi/4);s.box(a,O,{.113f,.113f,.044f},ivory);
 }
 for(int i:{-1,1}){
  s.box({i*2.85f,3.61f,-1.5f},{1,7.25f,.4f},{0xf2bc71,STONE});
  for(int j=0;j<5;j++)s.box({i*2.85f,6.46f+.15f*j,-1.5f},{1+.11f*j,.135f,.7f+.08f*j},j%2?gold:Ink(teal));
  s.turn({{i*2.85f,7.06f,-1.5f}},{{0,.56f},{.33f,.52f},{.65f,.34f},{1.22f,.01f}},teal,18);
 }
 s.box({0,5.25f,-1.62f},{6.41f,.91f,.48f},{0xffbc6b,PLASTER});
 s.turn({{0,5.63f,-1.7f}},{{0,2.18f},{.42f,2.2f},{.94f,2.05f},{1.42f,1.67f},{2.42f,.3f},{2.94f,.02f}},teal,36);
}
void fruit(Loom&s,V p,float r,int kind,int quality){
 Ink t=kind==0?Ink(0x297a46,FRUIT):kind==1?Ink(0xff9412,SKIN):kind==2?Ink(0xc92a19,SKIN):Ink(0xffcc0e,SKIN);
 if(kind){
   s.mesh(quality,10,[&](float x,float y){
    float a=pi*(y-.5f),g=tau*x;
    return p+Y*(r*(sinf(a)*.96f-.146f*bell((y-1)*7.3f)))+xz(g)*(r*cosf(a)*(1+.061f*sinf(a)+.019f*cosf(g*6)));
   },t,true);
 }else s.ball(p,{r,r*1.13f,r},t,quality,quality*2/3);
 if(quality>11){s.tube(p+Y*(r*.71f),p+Y*(r*1.14f)+Z*(r*.11f),.019f,.011f,{0x643d1f,WOOD},6);
  s.oval(p+V(r*.26f,r*(kind?.98f:1.11f),.02f),X*(r*.4f)+Y*(r*.12f),Y*.023f,Z*(r*.22f),{0x75a630,LEAF},7,5);}
}
// Turn the closing emblem into a physical punchline. The two halves share
// a single skin until ground contact. Their seeds are embedded in the flesh.
void lastFruit(Loom&s,Basis stall,float f){
 const float radius=.355f;
 float start=115,span=15.5f;
 float t=step(start,start+span,f),landed=max(0.f,f-start-span);
 float crest=4*t*(1-t),split=ease(0,7.2f,landed);
 float rise=max(0.f,1-sq((landed-2.92f)/2.92f));
 float height=mix(1.53f,radius,t)+crest*.951f+.164f*rise;
 V pos=stall.at(mix(-.582f,0.f,t),height,1.566f+t*1.36f+.22f*split);
 for(int k:{-1,1}){
   float roll=pi*t;
   float yaw=-k*(1.18f*split+.159f*rise);
   float tilt=(.196f+.08f*k)*split;
   Basis turn=stall;turn.p=pos+stall.x*(k*(.424f*split+.077f*rise));
   turn=turn.pitch(roll).yaw(yaw).roll(tilt*k);
   s.mesh(56,19,[&](float a,float h){
    float r=cosf(h*pi*.5f);
    return turn.at(V(sinf(h*pi*.5f)*k,cosf(a*tau)*r,sinf(a*tau)*r)*radius);
   },Ink(0x4e7932,HERO),true);
   if(landed>0){
    V normal=-turn.x*k;
    for(int j=0;j<4;j++){
      unsigned col[]={0x155239,0xb8dc4a,0xffeda1,0xf53e35};
      s.arc(turn.p+normal*(j*.0018f),turn.y,turn.z,0,radius*(1-j*.061f),0,tau,{col[j],SKIN},53);
    }
    for(int j=0;j<14;++j){
     V axis=turn.dir(yz(j*tau/14+.15f+.09f*signedf(j,k)));
     V p=turn.p+normal*.007f+axis*(.132f+.089f*randf(j,k+2));
     s.oval(p,axis*.032f,cross(axis,normal)*.013f,normal*.009f,0x1e1c23,10,6);
    }
    for(int j=0;j<18;++j){
     float u=step(0,6.4f+4.8f*randf(j,k),landed);
     float x=k*(.081f+.84f*randf(j+41,k))*u;
     float y=mix(.231f,.016f,u)+4*u*(1-u)*(.18f+.52f*randf(j,k+24));
     float z=2.99f+(.79f*randf(j+41,k+10)-.35f)*u;
     float size=(.014f+.023f*randf(j+78,k))*(1-.53f*u);
     s.ball(stall.at(x,y,z),V(size,size*(2.18f-1.58f*u),size),Ink((j%4)?0xf22925:0x281829,SKIN),8,6);
    }
   }
 }
}
void stall(Loom&s,float f,int side,int j){
 float z=2.63f+j*spacing; bool end=side==1 && j==4;
 if(z>front(f)+11 && j)return;
 Basis b{{side*3.61f,0,z},Z*side,Y,-X*side};
 float u=delay(f,z),response=ease(-3,2,u);
 Ink panel=j%2?mahogany:seawood;
 unsigned paint[]={0xf1b479,0xf18650,0xfaddad,0xf2b94f,0xe78a6a};
 unsigned stripe[]={0x008a89,0xe92c31,0xf2a11a,0x113d95,0xe12840};
 Ink band(stripe[(j+(side==-1?1:0))%5],CLOTH);
 // Sun-bleached residential floors behind the stall.
 s.box(b,{0,4.56f,-.84f},{spacing,9.1f,1.52f},{paint[(j+int(side<0))%5],PLASTER});
 s.box(b,{0,1.41f,.014f},{2.48f,2.84f,.2f},0x261928);
 if(!end){
  // Slatted shopfronts. The lamps swing a few beats after the canvas.
  for(int n=0;n<10;n++){
   Ink wood=Ink(j%2?0x693033:0x244252,WOOD)*(.73f+.24f*randf(n));
   s.box(b,{(n-4.5f)*.232f,1.52f,.132f},{.212f,2.22f,.036f},wood);
   for(float y:{1.03f,2.08f})s.ball(b.at((n-4.5f)*.232f,y,.162f),.022f,gold,6,4);
  }
  for(float y:{1.08f,1.94f,2.08f,2.45f})s.box(b,{0,y,.175f},{2.32f,.057f,.046f},panel);
  for(int k:{-1,1}){
   float phase=delay(f,z+.79f*k);
   float sway=.68f*sinf(max(0.f,phase)*.273f)*expf(-max(0.f,phase)*.043f);
   Basis d=b.shift({k*.77f,2.94f,.72f}).roll(side*sway);
   V m=d.at(0,-.81f,0);
   s.rod(d.p,m,.017f,gold,6);
   Basis q=d.shift({0,-.81f,0});
   s.turn(q,{{-.29f,.016f},{-.19f,.146f},{.10f,.163f},{.22f,.015f}},Ink(V(1.52f,.81f,.26f),LUME),8,1,false);
   for(int a=0;a<8;a++){
    V v=q.dir(xz(tau*a/8));
    s.rod(m-q.y*.201f+v*.148f,m+q.y*.105f+v*.166f,.016f,gold,5);
   }
   for(int a:{-1,1})s.tube(m+q.y*(.144f*a-.045f),m+q.y*(.239f*a-.045f),.19f,.08f,gold,8);
  }
 }
 s.box(b,{0,.15f,.85f},{spacing,.3f,1.86f},{0xa85b45,STONE});
 for(int k:{-1,1}){
  s.box(b,{k*1.251f,1.65f,.16f},{.129f,3.32f,.16f},panel);
  for(float h:{.4f,2.53f,3.21f})s.box(b,{k*1.25f,h,.198f},{.18f,.14f,.23f},gold);
 }
 for(int k=0;k<2;k++){
  Basis d=b.shift({0,3.73f+2.69f*k,0});
  s.box(d,{0,-.29f,.03f},{spacing,.134f,.28f},panel);
  for(int a:{-1,1}){
   Basis w=d.shift({a*.588f,0,0});
   s.box(w,{0,.5f,.027f},{.77f,1,.1f},0x172735);
   s.arc(w.at(0,1,.08f),w.x,w.y,0,.387f,0,pi,inkblue,20);
   arch(s,w.shift(Z*.12f),.39f,1,.09f,{0xffdfa3,STONE});
   for(int m=-2;m<=2;m++)s.box(w,{.129f*m,.62f,.116f},{.034f,1.23f,.05f},panel);
   for(int m=0;m<3;m++)s.box(w,{0,.35f*m+.25f,.137f},{.77f,.038f,.03f},gold);
  }
  s.box(d,{0,-.13f,.26f},{2.37f,.18f,.79f},panel);
  s.rod(d.at(-1.15f,.46f,.63f),d.at(1.15f,.46f,.63f),.039f,panel);
  for(int n=-8;n<=8;n++){
   V p=d.at(n*.14f,-.05f,.63f);s.rod(p,p+Y*.49f,.024f,panel,6);s.ball(p+Y*.24f,.048f,gold,6,4);
  }
 }
 // A painted pair of shutters on brass pins. Impulse closes the final bay.
 float shut=end?kf(u,{{-5,.0f},{-1,.04f},{5,1},{8,.82f},{11,1},{13,.955f},{15,1}}):0;
 if(end){
  // The open window has shelf rails and a hanging brass balance in deep shade.
  for(float y:{1.45f,2.49f})s.box(b,{0,y,.113f},{2.23f,.061f,.043f},{0x693338,WOOD});
  V top=b.at(0,2.82f,.155f);
  s.rod(top,top-Y*.66f,.024f,mahogany,7);
  s.rod(top-Y*.298f-Z*.517f,top-Y*.298f+Z*.517f,.026f,mahogany,7);
  for(int a:{-1,1}){
   V q=top-Y*.309f+Z*(a*.48f);
   for(int i:{-1,1})s.rod(q,q+Z*(i*.239f)-Y*.49f,.012f,mahogany,6);
   s.oval(q-Y*.51f,X*.039f,Y*.058f,Z*.275f,Ink(0xb97c35,WOOD),18,8);
  }
  for(int k:{-1,1}){
   Basis d=b.shift({k*1.17f,1.16f,.242f}).yaw(k*(1-shut)*1.525f);
   s.slab(d,{-k*.577f,.934f,0},{1.162f,1.86f,.117f},.032f,seawood);
   for(int m=0;m<6;m++)s.box(d,{-k*(m+.5f)*.192f,.955f,.076f},{.183f,1.8f,.046f},Ink(0x098e83,WOOD)*(.92f+.14f*randf(m)));
   for(float h:{.14f,1.74f})s.box(d,{-k*.57f,h,.119f},{1.12f,.1f,.053f},gold);
   V c=d.at(-k*1.167f,.966f,.109f);
   for(int m=0;m<4;m++)s.arc(c+d.z*(.006f*m),d.x,d.y,0,.72f-m*.058f,k<0?pi*.5f:-pi*.5f,k<0?pi*1.5f:.5f*pi,m==0?0x113b30:m==1?0x78b03e:m==2?0xffecb6:0xff4040,30);
   for(int m=0;m<8;m++){
    float a=(m+.5f)/8*pi,r=.27f+.14f*randf(m);
    s.oval(c+d.z*.03f+(d.x*(k*sinf(a))+d.y*cosf(a))*r,d.x*.019f,d.y*.049f,d.z*.008f,black,7,4);
   }
   s.ball(d.at(-k*.32f,.955f,.147f),.081f,gold);
  }
 }
 // Woven market crates sit in front of the shutters.
 s.box(b,{0,.562f,1.297f},{2.48f,.59f,.854f},panel);
 for(int m=0;m<14;m++)s.box(b,{-1.143f+.176f*m,.56f,1.735f},{.163f,.57f,.079f},panel*(.88f+.19f*randf(m,j)));
 for(float h:{.31f,.848f})s.box(b,{0,h,1.79f},{2.51f,.068f,.075f},gold);
 for(int k=0;k<2;k++)for(int m=0;m<6;m++){
   if(end&&(m==1||m==0))continue;
   float x=(m-2.5f)*.389f;
   int kind=end?0:int(randf(j*27+side*21,k)*2.99f)+1;
   float duration=5+8*randf(m+11*side,k+j);
   float tt=max(0.f,delay(f,z+side*x)-k*1.65f-3.3f*randf(j+14*k,m));
   float jump=(max(0.f,1-sq((2*tt-duration)/duration))*.00175f*sq(duration)+.092f*max(0.f,1-sq((tt-duration-3.4f)/3.4f)))*response;
   if(j>4)jump=0;
   if(end)jump*=k==1?.48f:.089f;
   if((m+2*k)%3==0)jump*=.17f;
   float r=end?.181f:.151f+.034f*randf(k,m);
   fruit(s,b.at(x,.86f+r*(end?1.13f:.91f)+jump,(end?1.36f+.374f*k:1.14f+.402f*k)),r,kind,end?20:16);
 }
 if(end){
  s.turn(b.shift({-.59f,.86f,1.55f}),{{0,.267f},{.055f,.198f},{.247f,.19f},{.28f,.21f},{.35f,.36f},{.37f,.362f}},gold,24);
  lastFruit(s,b,f);
 }
 // Axial delay through each strip. Stitches and valance inherit the free-edge tangent.
 auto canvas=[&](float x,float q){
   float elapsed=max(0.f,delay(f,z+x*side)-1.15f*q);
   float impulse=ease(0,6.9f,elapsed)*expf(-max(0.f,elapsed-9)*.054f)*cosf(.203f*max(0.f,elapsed-8));
   if(end)impulse=.19f+1.04f*ease(0,5,elapsed)-.77f*ease(9,24,elapsed);
   float angle=-.46f+1.51f*impulse;
   float bend=sin(pi*q)*(.136f+.115f*impulse);
   float flutter=.11f*impulse*sinf(q*7-.43f*elapsed+3*x);
   return b.at(x,3.18f+q*1.86f*sinf(angle)-bend+flutter+.031f*sinf(x*22),.16f+q*1.86f*cosf(angle));
 };
 int strips=7;float width=2.578f;
 for(int m=0;m<strips;m++){
  float lo=width*(float(m)/strips-.5f),hi=lo+width/strips;
  Ink t=m%2?Ink(0xffedc9,CLOTH):band;
  s.mesh(4,8,[&](float a,float d){return canvas(mix(lo,hi,a),d);},t);
  s.mesh(6,3,[&](float a,float d){
   float x=mix(lo,hi,a);
   V rim=canvas(x,1),dir=unit(rim-canvas(x,.92f)),hanger=unit(cross(b.x,dir));
   return rim+hanger*(d*(.11f+.091f*sinf(pi*a)))+dir*(.042f*sinf(d*pi));
  },t);
  if(m==0||m==strips-1){
   float x=m?hi:lo;s.rod(canvas(x,.0f),canvas(x,1),.024f,gold);
   s.ball(canvas(x,1),.046f,gold);
  }
 }
}
void optics(Print& out,float f){
 if(control||f<hit)return;
 Frame src=out.film;
 // Analytic rounded slab sections, intersected in depth in the same camera as the street.
 struct Ridge{float z,w,h,r,amp,turn;};
 Ridge waves[6];int count=0;
 for(int j=0;j<6;j++){
  float age=f-hit-j*6.68f;
  if(age<0)continue;
  float z=front(f-j*6.68f),birth=ease(0,8,age),w=.59f+1.61f*ease(0,21,age)-.069f*j;
  float h=.54f+1.18f*ease(0,13,age)-.063f*j;
  float r=mix(min(w,h)*.92f,.365f+.065f*sinf(.12f*age),ease(3,19,age));
  waves[count++]={z,w,h,r,birth*ease(119,99,f)*(1-j*.143f),.069f*sinf(.09f*age)+.012f*j};
 }
 int w=out.w,h=out.h;
 V eye=out.cam.b.p;float scale=w/1024.f;
 float focal=out.cam.focal(w);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int id=x+y*w;
   V v=out.primary(x,y);
   V light=O,offset=O;
   float transmission=1;
   for(int j=0;j<count;j++){
    auto a=waves[j];if(a.amp<.001f||v.z>-.01f)continue;
    float d=(a.z-eye.z)/v.z;if(d<.1f||d>out.depth[id]+.031f)continue;
    V p=eye+v*d-Y*1.92f;
    float c=cosf(a.turn),s=sinf(a.turn);
    float u=p.x*c+p.y*s,k=p.y*c-p.x*s;
    float dx=abs(u)-a.w+a.r,dy=abs(k)-a.h+a.r,rx=max(0.f,dx),ry=max(0.f,dy);
    float dist=sqrtf(rx*rx+ry*ry)+min(0.f,max(dx,dy))-a.r;
    if(dist>.38f||dist<-.42f)continue;
    float theta=2.2f*u+3.14f*k-.12f*f;
    dist+=.023f*sinf(theta)+.012f*cosf(3.7f*theta+.22f*f);
    float nx=copysignf(rx+.002f,u),ny=copysignf(ry+.002f,k);
    V n=unit({c*nx-s*ny,s*nx+c*ny,0});
    float ridge=bell(dist*10.8f),edge=bell((dist+.037f)*33.3f),core=bell((dist-.028f)*52);
    float drive=bell(dist*5.4f)*a.amp;
    float contrast=.59f+.39f*sinf(theta)*sinf(1.8f*theta+.04f*f);
    float amount=drive*(.033f+.149f*sinf(dist*22))*focal/d;
    offset+=V(dot(n,out.cam.b.x),-dot(n,out.cam.b.y),0)*amount;
    transmission*=1-drive*(.39f+.22f*ridge);
    light+=V(.04f,.45f,.62f)*(drive*.39f+ridge*.13f*a.amp);
    light+=V(.89f,1.19f,1.2f)*((edge+.51f*core)*contrast*a.amp);
    light+=V(1.32f,.65f,.19f)*bell((dist+.148f)*39)*a.amp*contrast;
   }
   if(transmission<.9997f){
    V a=src.bilerp(x+offset.x,y+offset.y);
    a.x=src.bilerp(x+offset.x*1.16f+.61f*scale,y+offset.y*1.16f).x;
    a.z=src.bilerp(x+offset.x*.88f,y+offset.y*.88f).z;
    out.film.pix[id]=a*transmission+light;
   }
 }
}
Frame render(int w,int h,float f){
 Loom s;float p=ease(77,108,f);
 auto ramp=[](float u){return u<0?0.f:u<14?sq(u)/28:u-7;};
 float z=4.83f+speed*(ramp(f-4)-ramp(f-91))-3.54f*ease(90,113,f)-.36f*ease(113,134,f);
 float x=1.22f-2.29f*ease(0,58,f)+1.65f*ease(59,84,f)-1.41f*p-.55f*ease(113,134,f);
 float jolt=sin((f-hit)*1.21f)*pulse(hit,hit+1,hit+3,hit+13,f);
 float low=ease(121,132,f);
 V eye{x,mix(1.81f+.49f*cosf(.06f*f),1.63f,p)-.924f*low+.09f*jolt+.039f*bell((f-131.5f)*.73f),z};
 V aim=mix(V(.05f,1.89f,z-5.63f),V(2.97f-2.48f*low,1.76f+.137f*pulse(114,120,123,128,f)-1.33f*low,13.52f),p);
 Camera cam;cam.look(eye,aim,63.5f+16.5f*ease(18,53,f)-20*p+3.7f*low,.023f*sinf(f*.071f)*(1-p)+.014f*jolt);
 Sun sun={unit(V(-.39f,1,.33f)),{0,1.83f,z-5.7f+p*4.42f},15,1536,.007f};
 arcade(s);drum(s,f);
 for(int k:{-1,1})for(int j=0;j<7;j++)stall(s,f,k,j);
 Print out(w,h);Bazaar light(f);
 out.expose(s,cam,sun,light);
 out.soften(mix(5.4f,4.1f,p)-2.57f*low,6.1f+9.81f*low,1.87f-1.42f*low,10);
 optics(out,f);
 return out.finish(.35f,.245f,.011f,1.1f);
}
}
