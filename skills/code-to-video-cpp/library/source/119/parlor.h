#pragma once
namespace parlor{
float hop(float f,float a,float b){return max(0.f,1-sq((2*f-a-b)/(b-a)));}
enum {MIRROR=141,DAMASK,RUG,VELOUR,CHERRY,LAMP,BOOK,CHAIRLEG,FLOOR,COIN};
const Ink ruby(0x8c1834,VELOUR),velvet(0x0e887e,VELOUR),bronze(0xc78a32,GILT),walnut(0x5f271b,CHERRY),trim(0x8a4827,CHERRY),dark(0x1b121c,CHERRY);
const V pole{0,.068f,0};
float angle(float f){return control?0:kf(f,{{0,.008f},{20,.008f},{34,.188f},{58,.736f},{69,.679f},{86,-.034f},{91,.014f},{98,0}});}
Basis slope(float f){return Basis{pole}.pitch(angle(f));}
V weave(V p,V a,V b){
 float u=abs(fract(p.x*1.99f)-.5f)*2,v=abs(fract(p.z*1.99f)-.5f)*2;
 float x=abs(p.x)/1.98f,z=abs(p.z-2.23f)/1.962f;
 float r=max(x,z);
 float d=sqrtf(x*x+z*z),theta=atan2f(x,z);
 V color=a;
 if(r>.708f){
  float h=(r-.733f)*8;
  if(abs(h)<.1f || abs(h-1.88f)<.116f)color=b;
  else if(h>.25f&&h<1.53f)color=abs(u+v-1)<.24f?b:rgb(0x152d3c);
  else color*=.79f;
 }else{
  if(abs(u+v-1)<.16f)color*=1.211f;
  float ridge=d+.052f*cosf(theta*16);
  if(ridge<.532f)color=rgb(0x153042);
  if(abs(ridge-.531f)<.023f)color=b;
  if(d<.301f+.18f*cosf(theta*12))color=b;
  if(d<.202f)color=a;
 }
 return color*(1+.101f*noise(177*p.x,150*p.z)+.058f*sinf(p.x*331));
}
Basis action(float f);
struct Gloom:Light{
 const Print* reflected=nullptr;float f;Basis furniture;
 Gloom(float frame,bool second=false):f(frame){
   furniture=action(f);
   ambient=second?.876f:.742f;
   skyfill=second?V(.331f,.39f,.54f):V(.477f,.324f,.391f);
   key=second?V(.81f,.92f,1.23f):V(1.234f,.868f,.58f);
   bounce={.385f,.167f,.163f};rim={.43f,.28f,.181f};
   horizon=rgb(0xffba53);zenith=rgb(0x1f2545);mist0=5;mist1=19;atmos=rgb(0x471824);haze=.424f;
   occlusion=1.14f;
 }
 V sky(V v)const{return mix(rgb(0x262642),rgb(0x823445),sat(v.y+.24f));}
 V surface(Pixel a,const Raster&r)const{
   V p=a.p;float u=p.x+p.z*.87f;V n=a.n;
   if(a.ink.mat==MIRROR&&reflected){
    float x=a.x*.5f,y=a.y*.5f;
    float rim=min(2.146f-abs(p.x),min(p.y-.064f,4.173f-p.y));
    float d=len(V(p.x-1.03f,p.y-1.662f,0));
    float t=f-23;
    float ring=bell((d-.105f*t)*10)*pulse(22,25,35,51,f);
    float chairRipple=pulse(74,81,87,99,f)*bell((len(V(p.x+.12f,p.y-1.016f))-.121f*(f-73))*7);
    float wobble=ring+.69f*chairRipple+.1f*noise(p.x*4,p.y*4)*ease(.19f,.016f,rim);
    float wave=fabsf(sinf(26*d-.45f*t))*ring;
    float distortion=reflected->w*.014f*wobble;
    V c=reflected->film.bilerp(x+distortion*(p.x-1.03f),y-distortion*(p.y-1.662f));
    c*=V(.84f,.992f,1.11f);
    c+=V(.034f,.051f,.059f)+V(.59f,.78f,.941f)*(wave*.67f+.56f*chairRipple+ease(.06f,.011f,rim)*.31f);
    c+=V(.054f,.09f,.076f)*bell((p.x+.29f*p.y+.59f)*4);
    return c;
   }
   if(a.ink.mat==CHERRY){
    float stripe=14*u+126*p.y+.75f*noise(u*17,p.y*13);
    a.ink.color*=1+.064f*sinf(stripe)+.1f*noise(u*4,p.y*36);
   }
   if(a.ink.mat==RUG){V local=p;if(!reflected){local=rotate(p-pole,X,-angle(f));local.z+=5.37f;}a.ink.color=weave(local,a.ink.color,rgb(0xefba6e));}
   if(a.ink.mat==FLOOR){
    float u=p.x*2.58f,v=p.z*.63f+.49f*floorf(u);
    float m=fract(u),h=fract(v);
    a.ink.color*=.82f+.12f*signedf(floorf(u),floorf(v))+.068f*noise(u*13,v*1.48f)+.043f*sinf(m*76+3*noise(m*5,v));
    a.ink.color*=.72f+.28f*ease(.013f,.042f,min(min(m,1-m),min(h,1-h)*4));
   }
   if(a.ink.mat==DAMASK){
    float x=u*2.4f,y=p.y*1.921f;
    float flower=cosf(pi*x)*cosf(pi*y);
    float tendril=cosf(tau*x)*cosf(tau*y);
    float k=flower-.31f*tendril;
    a.ink.color*=.83f+.19f*flower+.089f*noise(u*53,p.y*54);
    a.ink.color+=V(.124f,.074f,.023f)*(.81f*bell((k-.29f)*35)+.61f*bell((k+.592f)*17));
   }
   if(a.ink.mat==LAMP)return a.ink.color*(1.01f+.16f*noise(u*71,p.y*83));
   V col=paint(a,r);
   if(a.ink.mat==RUG||a.ink.mat==FLOOR){
    V q=furniture.inv(p);
    float weight=reflected?ease(-.78f,.526f,furniture.p.z):ease(.78f,-.526f,furniture.p.z);
    float shade=.51f*bell((sq(q.x)+sq(q.z*1.18f))*.78f)/(1+.98f*sq(q.y));
    shade+=.39f*bell((abs(q.x)-.653f)*12)*bell((abs(q.z)-.507f)*12)*bell(q.y*10);
    col*=1-weight*shade;
   }
   if(a.ink.mat==VELOUR){
    float k=1-a.nv;
    col*=.82f+.17f*n.y+.084f*noise(146*u,152*p.y);
    col+=a.ink.color*(.203f+.409f*sq(k));
    col+=V(.74f,.52f,.286f)*p4(k)*(.29f+.62f*a.l);
    col+=V(.056f,.016f,.04f)*noise(u*33,p.y*31);
   }
   if(a.ink.mat==COIN)col+=V(.48f,.286f,.06f);
   if(a.ink.mat==VELOUR)col+=V(.221f,.521f,.62f)*bell(p.z*7.46f)*pulse(74,82,88,98,f);
   if(a.ink.mat==FLOOR){
    col+=V(.39f,.21f,.077f)*p4(1-a.nv);
    col+=V(.32f,.16f,.063f)*bell((p.x+2.72f)*2.3f);
   }
   if(reflected){
     V d=p-V(-2.88f,2.18f,.656f);
     col+=V(1.14f,.53f,.153f)*(a.ink.color+.3f)*(.22f+.62f*sat(-dot(n,unit(d))))/(.379f+len2(d));
   }
   return fog(col,a.d);
 }
};
void lamp(Shape&s,V p){
 Basis b{p};
 s.turn(b,{{0,.284f},{.046f,.32f},{.109f,.311f},{.16f,.137f},{.33f,.044f},{1.41f,.041f},{1.59f,.14f},{1.72f,.098f}},bronze,23);
 for(float y:{.184f,1.368f,1.521f})s.torus(p+Y*y,X,Z,.092f,.027f,gold,24,6);
 s.ball(p+Y*1.94f,{.126f,.211f,.134f},{V(2.4f,1.86f,.686f),LUME});
 s.mesh(80,6,[&](float a,float v){
  float r=mix(.496f,.263f,v)+.018f*cosf(tau*a*40);
  return p+Y*(1.71f+v*.678f)+xz(a*tau)*r;
 },[&](float u,float v){
  return Ink(mix(V(1.17f,.328f,.071f),V(1.84f,1.226f,.52f),sin(pi*v)*(.844f+.151f*sinf(40*u*tau))),LAMP);
 },true,false);
 for(int k=0;k<42;k++){
  float a=k*tau/42;V v=p+xz(a)*.492f+Y*1.713f;
  s.tube(v,v-Y*(.103f+.041f*sinf(k*2)),.009f,.019f,bronze,5);
 }
 s.torus(p+Y*1.713f,X,Z,.497f,.024f,bronze,40,6);
 s.torus(p+Y*2.39f,X,Z,.27f,.021f,bronze,35,6);
}
void parlor(Shape&s,bool virtualRoom){
 int k=virtualRoom?-1:1;
 Ink paper(virtualRoom?0x134454:0x7c1f32,DAMASK);
 s.box({0,-.079f,k*4.689f},{14,.158f,9.42f},{0xa96238,FLOOR});
 if(virtualRoom){
   s.slab({{0,.008f,-3.14f}},O,{4.04f,.018f,4.017f},.006f,Ink(0x371b57,RUG));
   s.box({0,2.89f,-7.52f},{12,6,.21f},paper);
   s.box({0,5.89f,-4},{12,.14f,8},dark);
 }else{
   s.box({0,2.91f,-.261f},{15,6,.39f},paper);
 }
 float z=virtualRoom?-7.35f:-.036f;
 for(int j=0;j<21;j++){
   float x=(j-10)*.617f;
   if(!virtualRoom&&abs(x)<2.22f)continue;
   s.slab({{x,.632f,z}},O,{.588f,1.241f,.096f},.044f,walnut);
   s.slab({{x,.621f,z+.052f}},O,{.436f,1.048f,.051f},.024f,trim);
 }
 for(float y:{.081f,.236f,1.209f,1.284f,4.691f,4.86f})for(int k:{-1,1}){
   float start=virtualRoom?0:2.298f;
   s.box({k*(start+7)*.5f,y,z+.118f},{7-start,.073f,.17f},y==1.284f?bronze:walnut);
 }
 for(int side:{-1,1}){
   float x=5.26f*side;
   s.box({x,2.8f,k*4.2f},{.18f,5.76f,8.42f},paper);
   if(virtualRoom){
    V v{side*2.521f,2.982f,-7.139f};
    s.box(v,{1.86f,2.987f,.076f},{V(.497f,.868f,.972f),LUME});
    for(int a=-2;a<=2;a++){
     s.box(v+X*(a*.458f)+Z*.064f,{.064f,3.08f,.086f},dark);
     s.box(v+Y*(a*.736f)+Z*.064f,{1.93f,.061f,.087f},dark);
    }
    for(int sign:{-1,1})s.mesh(40,26,[&](float u,float v0){
      float x=side*2.521f+sign*(.79f+.458f*sinf(pi*v0)+u*.84f);
      return V(x,4.68f*v0,-6.83f+.142f*sinf(8*pi*u+v0));
    },ruby);
   }
 }
 if(!virtualRoom){
   s.slab({{0,.018f,2.23f}},O,{3.96f,.046f,3.924f},.018f,{0x991630,RUG});
   for(int i=-58;i<=58;i++)for(int side:{-1,1}){
     V p{i*.033f,.031f,2.23f+side*1.961f};
     s.tube(p,p+Z*(side*(.109f+.026f*randf(i,side))),.013f,.009f,0xf5b46e,5);
   }
   lamp(s,{-2.964f,0,.637f});
   // A carved wood side cabinet and stacks of cloth-bound books.
   Basis d{{3.236f,0,.498f}};
   for(int k:{-1,1})s.slab(d,{k*.515f,.238f,0},{.144f,.459f,.676f},.038f,walnut);
   s.slab(d,{0,.74f,0},{1.47f,1.164f,.868f},.041f,walnut);
   for(int m=0;m<3;m++){
    s.slab(d,{0,.376f+.351f*m,.461f},{1.364f,.302f,.095f},.044f,trim);
    for(int k:{-1,1})s.ball(d.at(k*.378f,.388f+.351f*m,.534f),.061f,bronze);
   }
   s.slab(d,{0,1.37f,0},{1.62f,.125f,1},.036f,trim);
   for(int i=0;i<5;i++){
    Basis q=d.shift({-.17f+.127f*signedf(i),1.502f+.158f*i,.011f}).yaw(.31f*signedf(i,42));
    s.box(q,O,{.739f,.122f,.537f},ivory);
    for(int k:{-1,1})s.box(q,{0,k*.067f,0},{.806f,.023f,.613f},i%2?velvet:ruby);
    s.box(q,{0,0,.284f},{.769f,.142f,.047f},i%2?velvet:ruby);
    for(int k:{-1,1})s.box(q,{k*.252f,0,.31f},{.025f,.13f,.013f},bronze);
   }
 }
}
void glass(Shape&s){
 // A hard world-space aperture. The raised wood and ormolu hide its bevel.
 s.quad({-2.147f,.061f,.006f},{2.147f,.061f,.006f},{2.147f,4.18f,.006f},{-2.147f,4.18f,.006f},{0xffffff,MIRROR});
 for(int k:{-1,1}){
  Basis b{{k*2.224f,0,.119f}};
  s.slab(b,{0,2.167f,0},{.316f,4.39f,.29f},.049f,dark);
  for(float h:{-.144f,-.09f,.096f,.145f})s.rod(b.at(h,.073f,.161f),b.at(h,4.32f,.161f),.032f,bronze,10);
  for(int i=0;i<18;i++){
   Basis t=b.shift({0,.228f+.225f*i,.17f});
   s.oval(t.roll(.62f),O,{.048f,.104f,.031f},bronze,9,6);
   s.ball(t.at(0,.12f,0),.029f,gold,7,4);
  }
  for(float y:{.198f,4.143f}){
    s.slab(b,{0,y,.051f},{.419f,.378f,.37f},.045f,walnut);
    s.torus(b.at(0,y,.26f),X,Y,.131f,.026f,gold,22,6);
    for(int j=0;j<9;j++){
     Basis q=b.shift({0,y,.254f}).roll(j*tau/9);
     s.oval(q,{.066f,0,0},{.061f,.024f,.041f},bronze,7,4);
    }
  }
 }
 s.slab({{0,4.262f,.108f}},O,{4.561f,.286f,.229f},.046f,walnut);
 s.slab({{0,.049f,.003f}},O,{4.498f,.092f,.207f},.017f,bronze);
 for(float y:{4.11f,4.204f,4.376f})s.rod({-2.156f,y,.246f},{2.156f,y,.246f},.031f,gold,10);
 for(int i=0;i<38;i++)s.ball({(i-18.5f)*.112f,4.269f,.236f},.044f,bronze,8,5);
}
void chair(Shape&s,Basis b,float f){
 float load=.16f*bell((f-110)*.3f)+.06f*bell((f-122)*.45f);
 Ink seat(0xcd7623,VELOUR);
 for(float k:{-1.f,1.f})for(float j:{-1.f,1.f}){
   Basis foot=b.shift({k*.653f,0,j*.507f});
   s.turn(foot,{{0,.063f},{.036f,.078f},{.073f,.062f},{.128f,.066f},{.189f,.099f},{.224f,.089f},{.359f,.076f},{.407f,.123f}},walnut,16);
   for(float h:{.044f,.212f})s.torus(foot.at(0,h),foot.x,foot.z,.079f,.013f,bronze,15,5);
 }
 s.slab(b,{0,.446f,0},{1.577f,.197f,1.306f},.053f,walnut);
 s.slab(b,{0,.526f,0},{1.621f,.089f,1.354f},.032f,bronze);
 s.slab(b,{0,.611f-load*.18f,.043f},{1.518f,.172f,1.344f},.072f,seat);
 // Deep buttoning in a single quilted surface. Each tuft pulls the velvet and its highlight.
 Basis back=b.shift({0,.673f,-.461f}).pitch(-.134f);
 auto upholstery=[&](float u,float v){
   float x=(2*u-1)*(.79f+.063f*sinf(v*pi));
   float y=1.46f*v+.107f*sq(sinf(pi*u))*v;
   float a=5*u+2.5f*v,g=5*u-2.5f*v;
   float diamond=sq(cosf(pi*a))*sq(cosf(pi*g));
   float fold=p8(cosf(pi*a))+.83f*p8(cosf(pi*g));
   float depth=.17f+.128f*sqrtf(max(0.f,sinf(pi*u)*sinf(pi*v)))-.144f*diamond-.021f*fold;
   return back.at(x,y,depth);
 };
 s.mesh(86,58,upholstery,seat);
 for(int j=1;j<=4;j++)for(int i=0;i<5;i++){
   float u=(i+(j%2?.5f:0))/5.f,v=j*.2f;
   if(u<.026f)continue;
   s.oval(upholstery(u,v)+back.z*.033f,back.x*.039f,back.y*.037f,back.z*.023f,bronze,13,7);
 }
 s.slab(back,{0,.714f,-.065f},{1.647f,1.51f,.284f},.097f,walnut);
 for(int sign:{-1,1}){
  s.sweep([&](float t){return upholstery(sign<0?0:1,t);},[](float v){return .132f+.037f*cosf(v*pi*2);},seat,25,12);
  s.sweep([&](float t){return upholstery(sign<0?0:1,t)+back.z*.131f;},[](float){return .018f;},bronze,22,5);
  s.oval(b,{sign*.775f,.927f,.031f},{.193f,.294f,.721f},seat,25,13);
  s.oval(b,{sign*.781f,1.166f,.051f},{.213f,.19f,.796f},seat,31,13);
  s.torus(b.at(sign*.779f,1.16f,.771f),b.x,b.y,.131f,.017f,bronze,24,6);
  s.ball(b.at(sign*.779f,1.16f,.835f),.044f,bronze,13,7);
  s.tube(b.at(sign*.775f,.537f,.592f),b.at(sign*.775f,1.031f,.592f),.122f,.084f,walnut,16);
  s.sweep([&](float t){return b.at(sign*(.777f+.187f*sqrtf(1-sq((t-.5f)*1.545f))),.86f,-.538f+t*1.115f);},[](float){return .011f;},walnut,31,7);
  for(int q=0;q<13;q++){
   float t=q/12.f;
   s.ball(b.at(sign*(.777f+.193f*sqrtf(1-sq((t-.5f)*1.545f))),.86f,-.538f+t*1.115f),.023f,bronze,8,6);
  }
  Basis finial=back.shift({sign*.789f,1.46f,.118f});
  s.oval(finial,O,{.181f,.177f,.196f},seat,28,14);
  s.torus(finial.at(0,0,.171f),finial.x,finial.y,.086f,.017f,bronze,22,7);
  s.ball(finial.at(0,0,.194f),.049f,bronze,14,8);
 }
 auto edge=[&](float u){
   return back.at((u*2-1)*.805f,1.46f+.107f*sq(sinf(pi*u)),.123f);
 };
 s.sweep(edge,[](float v){return .134f+.014f*cosf(v*12*pi);},seat,50,14);
 s.sweep([&](float t){return edge(t)+back.y*.128f;},[](float){return .036f;},bronze,36,8);
 auto cushion=[&](float u,float v){
   float a=u*tau,phi=(v-.5f)*pi;
   float x=.713f*super(cosf(a),.47f)*super(cosf(phi),.53f);
   float z=.718f*super(sinf(a),.47f)*super(cosf(phi),.53f);
   float y=.767f+.196f*super(sinf(phi),.54f)-load*bell(z*1.64f)*bell(x);
   return b.at(x,y,z+.098f);
 };
 s.mesh(78,30,cushion,seat,true);
 for(float v:{.43f,.63f})s.sweep([&](float t){return cushion(t,v);},[](float){return .011f;},Ink(0xeeae4e,VELOUR),83,6);
 for(int k=-16;k<=16;k++)s.ball(b.at(k*.045f,.491f,.68f),.014f,gold,6,4);
}
void coin(Shape&s,float f){
 float t=step(0,23,f),after=step(23,38,f),roll=step(39,89,f);
 float tilt=1.57f*ease(81,92,f)-.32f*hop(f,92,97)-.109f*hop(f,97,101);
 V p=mix(V(1.094f,1.649f,4.63f),V(1.034f,1.662f,.006f),t)+Y*(2.69f*t*(1-t));
 float radius=.245f;
 if(f>=23){
   V q=mix(V(1.034f,1.5939f,.006f),V(1.336f,radius,-1.522f),after);
   q+=Y*(1.71f*after*(1-after));
   q.z+=4.74f*curve(roll);
   q.x+=.297f*sinf(pi*roll)-.141f*roll;
   q.y+=.34f*max(0.f,1-sq((f-43)/5))+.114f*max(0.f,1-sq((f-51)/3));
   q.y+=radius*(cosf(tilt)-1)+.037f*sinf(tilt);
   p=q.z<0?slope(f).at(q):q+Y*(.068f-.027f*ease(.22f,.39f,q.z));
 }
 float angleY=.46f*(1-t)+1.21f*ease(24,44,f)+.32f*sinf(f*.42f)*pulse(39,46,78,84,f);
 Basis b=Basis{p}.yaw(angleY).pitch(-tilt).roll(-t*tau*.86f-curve(roll)*15.9f);
 s.tube(b.at(0,0,-.037f),b.at(0,0,.037f),radius,radius,{0xf4a12d,COIN},44);
 for(int k:{-1,1}){
   V c=b.at(0,0,k*.039f);
   s.torus(c,b.x,b.y,.217f,.018f,gold,45,7);
   for(int j=0;j<11;j++){
    Basis q=b.shift({0,0,k*.043f}).roll(tau*j/11);
    s.oval(q,{0,.108f,0},{.031f,.078f,.016f},gold,8,5);
    s.ball(q.at(0,.183f,0),.009f,bronze,7,4);
   }
   s.ball(c,.061f,gold,14,8);
 }
 for(int j=0;j<44;j++)s.rod(b.at(xy(tau*j/44)*radius-b.z*.0f-Z*.029f),b.at(xy(tau*j/44)*radius+Z*.029f),.007f,bronze,5);
}
Basis action(float f){
 float start=step(43,87,f),fly=step(87,110,f);
 float z=mix(-3.54f,-.019f,sq(start))+2.44f*fly*(1.36f-.36f*fly)+.17f*ease(110,121,f);
 float y=.042f+2.811f*fly*(1-fly)+.164f*max(0.f,1-sq((f-116)/6))+.059f*max(0.f,1-sq((f-125)/3));
 float x=-.397f+.441f*start-.074f*ease(88,129,f);
 Basis p=slope(f);
 Basis b=Basis{p.at(x,0,z)}.pitch(angle(f));
 if(f>=87)b=Basis{{x,y+.033f*ease(93,87,f),z}};
 float turn=.237f*ease(39,78,f)+.197f*ease(78,119,f);
 b=b.yaw(turn).pitch(-.12f*ease(72,87,f)+.468f*ease(87,101,f)-.411f*ease(101,110,f)+.063f*ease(110,124,f)).roll(.266f*hop(f,81,110));
 float bottom=0;
 for(int k:{-1,1})for(int j:{-1,1})bottom=min(bottom,dot(b.dir({k*.653f,0,j*.507f}),p.y));
 b.p-=p.y*bottom;
 return b;
}
void partition(const Scene& geo,Shape& far,Shape& near){
 // Both passes use identical crossing points. A triangle is split once along the glass.
 for(auto&f:geo.tris){
   V p[]={f.p,f.q,f.r};V n[]={f.n,f.smooth?f.l:f.n,f.smooth?f.k:f.n};
   if(max({f.p.z,f.q.z,f.r.z})<.006f){far.tris.push_back(f);continue;}
   if(min({f.p.z,f.q.z,f.r.z})>=.006f){near.tris.push_back(f);continue;}
   for(int k:{-1,1}){
    Shape& side=k<0?far:near;
    V q[6],m[6];int count=0;
    for(int i=0;i<3;i++){
     int j=(i+1)%3;float u=p[i].z-.006f,v=p[j].z-.006f;
     if(u*k>=0){q[count]=p[i];m[count++]=n[i];}
     if(u*v<0){float t=u/(u-v);q[count]=mix(p[i],p[j],t);m[count++]=mix(n[i],n[j],t);}
    }
    for(int i=2;i<count;i++)side.stri(q[0],q[i-1],q[i],m[0],m[i-1],m[i],f.ink);
   }
 }
}
Frame render(int w,int h,float f){
 float reveal=ease(-9,37,f),retreat=ease(65,108,f),catchup=ease(109,143,f);
 V eye={1.78f-2.41f*reveal+2.51f*retreat+1.039f*catchup,1.572f+.321f*reveal-.537f*retreat+.26f*catchup,6.39f+.656f*reveal+.494f*retreat-.86f*catchup};
 V target={.32f-.44f*reveal+.22f*retreat,1.81f+.143f*reveal-.752f*retreat+.501f*hop(f,83,111),.17f+2.46f*retreat};
 Camera camera;camera.look(eye,target,60.44f+4.21f*reveal-3.29f*retreat-2.06f*catchup,.038f*hop(f,62,99)*sinf(.12f*f));
 Shape main,back,objects;
 parlor(main,false);glass(main);
 parlor(back,true);
 Basis pivot=slope(f);
 for(auto& g:back.tris){
   g.p=pivot.at(g.p);g.q=pivot.at(g.q);g.r=pivot.at(g.r);
   g.n=pivot.dir(g.n);g.l=pivot.dir(g.l);g.k=pivot.dir(g.k);
 }
 chair(objects,action(f),f);coin(objects,f);
 partition(objects,back,main);
 Print far(w,h),near(w,h);Gloom room(f,true),hall(f);
 Sun inside={unit(V(1.08f,1.07f,.73f)),{0,1.91f,-2.4f},9,1152,.006f};
 Sun outer={unit(V(-.564f,.75f,1.01f)),{0,1.51f,1.64f},9,1280,.006f};
 far.expose(back,camera,inside,room);
 far.soften(dist(eye,action(f).p),4.8f,1.61f,5);
 hall.reflected=&far;
 near.expose(main,camera,outer,hall);
 near.soften(mix(dist(eye,V(1.094f,1.649f,4.63f)),dist(eye,target)-.61f,ease(-1,17,f)),3.2f+5.26f*reveal+8*catchup,1.03f,10);
 return near.finish(.47f,.286f,.012f,1.11f);
}
}
