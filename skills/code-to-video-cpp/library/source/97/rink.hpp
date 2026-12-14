// A spiral of elapsed time, sampled at the supporting blade rather than the body centre.
struct Rink:Lab{
 enum{stand=31,rimLamp,slats,skirt,steel,gold,cloth,stream,rib,etch,stars};
 float f;
 V coral=V(1,.238,.16),blue=V(.12,.79,1.03);
 struct Trace {V toe,F,L,radial;float angle,r,link;};
 static float integral(float k,float a,float b){
  float x=step(a,b,k);return max(0.f,k-b)+(b-a)*x*x*x*(1-.5f*x);
 }
 Trace sample(float k,int id)const{
  float r=2.19f-1.205f*(ease(14,62,k)-ease(85,132,k));
  float turn=.066f*k+.078f*(integral(k,19,64)-integral(k,84,130))+(id?pi:0)+.19f;
  float velocity=.066f+.078f*(ease(19,64,k)-ease(84,130,k));
  float u=step(14,62,k),v=step(85,132,k);
  float slope=1.205f*6*(v*(1-v)/47-u*(1-u)/48);
  V outward=xz(turn),F=unit(outward*slope+xz(turn+pi*.5f)*(r*velocity));
  return {outward*r,F,cross(F,Y),outward,turn,r,ease(34,62,k)-ease(85,114,k)};
 }
 Rink(int w,int h,float t):Lab(w,h),f(t*143){
  spans=true;
  float blow=ease(-.05f,.93f,t);
  float beta=1.4f-1.95f*t;
  V aim={0,.526f+1.348f*blow+.18f*ease(.77f,1.f,t),0};
  V eye=aim+xz(beta)*(4.94f+3.47f*blow)+Y*(4.31f-2.66f*blow);
  cam.look(eye,aim,62+8*(ease(0,.085f,t)-ease(.16f,.36f,t))+3.5f*ease(.71f,1.f,t),-.068f+.118f*blow);
  sun={unit(V(.46,1,-.37)),{0,.72,0},7.65f,1250,.004f};
  stock={cam.focus,2.18f,17,.385f,.245f,.011f,1.10f,.85f,.67f};
  foot=V(.48,.34,.49);bounce=V(.58,.71,.91);sunlight=V(.74,.74,.9);rim=V(.88,.89,1);width=.12f;
  for(int j:{0,1}){skater(j);coil(j);}
  mirror(live);mirror(ghost);bowl();shoot(*this);
 }
 void mirror(Set &s){
   int count=s.tris.size();
   s.tris.reserve(count*2+19000);
   for(int i=0;i<count;i++){
    Face q=s.tris[i];
    if(q.ink.mat==etch)continue;
    q.p.y*=-1;q.q.y*=-1;q.r.y*=-1;q.n.y*=-1;q.l.y*=-1;q.k.y*=-1;
    s.tris.push_back(q);
   }
 }
 void skater(int id){
   auto [toe,F,L,out,angle,r,link]=sample(f,id);
   Athlete dancer(live,false,f);
   V hue=id?coral:blue;
   Ink wool(hue,cloth),hem(id?0xffd092:0xf1fff8,gold);
   dancer.shirt=wool;dancer.stripe=hem;dancer.shorts=Ink(hue*.38f,cloth);dancer.shoe=hem;
   dancer.skin=id?Ink(0xffb184,22):Ink(0xb77451,22);dancer.hair=id?Ink(0x492634,22):Ink(0x241227,22);
   float sw=wave(f*.147f+id*.32f),extension=1-link;
   V pivot=toe+Y*.156f;V hip=pivot+Y*(.753f+.049f*sw)+L*(.105f+.095f*link)+F*(.04f-.092f*sw);
   Basis b=Basis{hip,F,Y,L}.pitch(.088f+.155f*link).roll(-.43f*extension-.12f+.13f*sw).yaw(-.132f-.144f*extension);
   dancer.torso(b,.06f+.23f*extension,.27f+.27f*extension);
   V hand=V(0,1.341f,0);
   for(float sign:{-1.f,1.f}){
    V shoulder=b.at(0,.446f,sign*.159f);
    V target=shoulder+L*(sign*.51f)+F*(.154f*sign)+Y*((.38f*sw-.223f)*sign+.03f);
    if(sign>0)target=mix(target,hand,ease(40,61,f)-ease(84,107,f));
    else target+=Y*((id?.41f:.17f)*link);
    dancer.arm(shoulder,target,-F+.38f*L*sign-Y*.34f,L,L,false);
    V hipJoint=b.at(0,0,sign*.09f);
    bool work=sign>0;
    V ankle=work?pivot:pivot-F*(.778f-.398f*link)-L*.297f+Y*(.47f+.28f*sw-.413f*link);
    Basis skate={ankle,F,Y,L};
    if(!work)skate=skate.roll(-.733f-.415f*extension);
    ankle=Athlete::reach(hipJoint,ankle,.888f);skate.p=ankle;
    dancer.leg(hipJoint,ankle,F+L*.05f,L,skate);
    // Outer boot, two heel pillars, tempered rocker and toe pick
    live.ell(skate.shift({-.01,.039,0}),{.064,.088,.058},hem,12,7);
    for(float u:{-.017f,.127f})live.box(skate,{u,-.119,0},{.029,.062,.021},Ink(0xd5edfe,steel));
    live.wire(12,6,[&](float u){return skate.at(-.108f+.34f*u,-.149f+.019f*q4(2*u-1),0);},.008f,Ink(0xf8feff,steel));
   }
   // Two asymmetric bias-cut skirts, separated at their hems.
   for(int j=0;j<2;j++){
    V prev[7];
    for(int i=0;i<=66;i++){
     float a=i*tau/66;
     V last;
     for(int k=0;k<=6;k++){
       float v=k/6.f,fold=.024f*sinf(9*a+v*2+.043f*f)+.017f*cosf(15*a-v*3);
       float r=.14f+v*(.19f+fold+j*.027f)+sq(v)*.094f*extension;
       float y=.139f-v*(.324f-j*.088f)+sq(v)*(.039f*sinf(5*a+f*.185f)+.025f*fold+.055f*cosf(a));
       V q=b.at(cosf(a)*r-.103f*v*v,y,r*sinf(a));
       Ink c=Ink(hue*(.7f+.44f*j+.4f*wave(9*a+v*2+.043f*f)),skirt);
       if(i&&k)live.quad(prev[k-1],last,q,prev[k],c);
       if(i&&k==6)live.rod(prev[k],q,.007,hem,5,false);
       if(k)prev[k-1]=last;last=q;if(k==6)prev[k]=q;
     }
    }
   }
 }
 void coil(int j){
   V base=j?coral:blue;
   float first=-21.f;int N=int((f-first)*3+.5f);
   auto path=[&](float age,float u){
    auto a=sample(f-age,j);
    float v=control?0.f:age*.0268f;
    V edge=a.toe+a.L*(.147f*u+.024f*sinf(2*a.angle+u)*u);
    return edge+Y*(.009f+v+u*(control?.001f:.09f));
   };
   for(float u:{-1.f,-.65f,.81f,1.f}){
    float radius=(abs(u)>.95f?.013f:.0055f);
    ghost.wire(N,6,[=,this](float t){return path((f-first)*t,u);},radius,Ink(mix(base,ivory,abs(u)>.95?.58f:.21f)*1.22f,rib),Y);
   }
   for(int i=1;i<=N;i++){
    float t=(i-1)/3.f,u=i/3.f;
    if(!control)ghost.quad(path(t,-1),path(t,1),path(u,1),path(u,-1),Ink(base*(1+.21f*wave(t*.76f)),stream));
    if(i%5==1&&!control)ghost.rod(path(t,-1),path(t,1),i%20==1?.006f:.002f,Ink(base*.99f,rib),4,false);
    V a=sample(f-t,j).toe,b=sample(f-u,j).toe;
    live.rod(a+Y*.008f,b+Y*.008f,.008f,Ink(base*.46f,etch),4,false);
   }
 }
 void bowl(){
   auto&s=live;
   s.rod({0,-5.11f,0},{0,-5.16f,0},36,Ink(0x0a1028,stand),32);
   for(int i=0;i<64;i++){
    float a=tau*i/64;
    Basis b={xz(a)*9,-xz(a+pi*.5f),Y,xz(a)};
    s.box(b,{0,2.32,0},{.911,4.65,.28},Ink(0x112746,stand));
    s.box(b,{0,2.78,-.21},{.67,3,.12},Ink(0x0a1227,stand));
    s.box(b,{0,1.133,-.273},{.9,.057,.034},Ink(0x507894,rimLamp));
    for(float k:{.14f,.35f})s.box(b,{0,k,-.21},{.896,.032,.038},Ink(0x276482,rimLamp));
    s.rod(b.at(.42,.061,-.21),b.at(.42,5.1,-.21),.06f,Ink(0x234461,slats),7);
    for(int q=0;q<6;q++)
     s.box(b,{0,1.6f+.51f*q,-.34f},{.043,.368,.039},Ink(q==0?0x7bd0d9:0x32688a,rimLamp));
    if(!(i%3))for(float n:{-.15f,.15f})s.ball(b.at(n,1.96,-.35),V(.073),Ink(0xffd6a4,stars),9,6);
   }
 }
 V sky(V ray)const{return rgb(0x060e1e);}
 V ice(V ray,V val)const{
   if(ray.y>-.002f)return val;
   V p=cam.b.p+ray*(-cam.b.p.y/ray.y);
   float r=rad(p.x,p.z),a=atan2f(p.x,p.z);
   float micro=noise(p.x*7,p.z*144),grain=noise((p.x+p.z)*73,p.z*79),b=fb(p.x*2,p.z*2);
   V film=mix(rgb(0x12213e),rgb(0x28556a),bell(.91f*(r-1.7f))*.76f)*(.94f+b*.142f+.063f*grain+.059f*micro);
   float score=bell(saw((r+.16f*cosf(3*a)+.27f*sinf(a))*7)*18);
   float lines=bell((r-3.03f)*102)+bell((r-3.09f)*75)+bell((r-3.42f)*80)*wave(64*a)+bell((r-.398f)*96);
   film+=cold*(.028f*score+.154f*lines+.12f*bell(saw(32*a/tau)*52)*bell((r-3.38f)*16));
   for(int j:{0,1}){
    V q=p-sample(f,j).toe;
    film*=1-.67f*bell(len2(q)*11);
    film+=(j?coral:blue)*(.19f*bell(len2(q)*.94f));
   }
   return film*(.97f-.57f*ease(2,7,r))+val*(.213f+.21f*sq(1+ray.y)+.052f*micro+.06f*grain);
 }
 V surface(const Pixel&p,const Raster&r)const{
   int m=p.ink.mat;V c=p.ink.color,u=p.p;
   V out;
   if(m==rib||m==etch)out=c*(.97f+.19f*p.n.y)+ivory*(.21f*sq(1-p.nv));
   else if(m==stand||m==slats)out=c*(.69f+.15f*p.n.y+.073f*noise(u.x*6+u.z*6,u.y*13));
   else if(m==rimLamp||m==stars)out=c*(m==stars?1.42f:.88f);
   else if(m==gold||m==steel)out=metal(p,c,.4f)+.22f*c;
   else {
     out=paint(p,c,m==skirt?.36f:.11f)+c*(m==skirt?.28f:.047f);
     if(m==skirt)out+=V(.21f)*q8(1-p.nv);
   }
   if(u.y<0)return ice(p.ray,out);
   return out;
 }
 V layer(V v,const Pixel&p,float depth,int m)const{
  float rim=q4(1-p.nv),k=(m==22||m==skirt||m==cloth||m==gold)?.10f:1;
  V c=p.ink.color*(.95f+.32f*p.n.y+.74f*rim);
  float alpha=k*(p.ink.mat==rib?.994f:.56f+.31f*rim)*(p.p.y<0?.32f:1);
  return mix(v,c,alpha);
 }
};
