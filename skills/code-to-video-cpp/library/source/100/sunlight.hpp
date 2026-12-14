// Sun hours on a carved amphitheatre. The central bay telescopes into its plinth.
#pragma once
namespace sunhours{
enum {PALE,TREAD,FACING,BRONZE,FILLET,GNOMON,TRUNK,ACCORD,TOWER};
Ink plaster(0xffeaca,PALE),alabaster(0xfff1d8,TREAD),cream(0xf8e7cc,FACING),brass(0xce8c3d,BRONZE),edge(0x8d4c1d,FILLET),metal(0x925923,GNOMON),branch(0x5f4d47,TRUNK),sky(0x8198a9,ACCORD);
constexpr int SUNS=15;
constexpr float yaw=-.304f;
const Basis tower=Basis{{-2.143f,0,-.616f}}.yaw(yaw);
const V dial={1.353f,0,.481f};
V sun(float phase){
 return unit(tower.dir(V(-1,.626f-.107f*sq(phase),.483f*phase)));
}
struct Mass{
 float high[3],f;
 Mass(float frame):f(frame){
   high[0]=.772f+2.341f*ease(0,48,f);
   high[1]=.772f+2.311f*ease(3,51,f)-2.648f*ease(78,113,f);
   high[2]=.772f+2.123f*ease(5,51,f);
 }
 void build(Press &s){
   s.box(tower,{0,.122f,0},V(1.517,.252,2.289),cream);
   s.box(tower,{0,.255f,0},V(1.392,.047,2.226),brass);
   for(int k=0;k<3;k++){
     float y=high[k],z=(k-1)*.692f;Basis b=tower.shift({0,0,z});
     s.box(b,{0,(y+.224f)*.5f,0},V(1.114f,y-.224f,.674f),Ink(0xffeed9,TOWER));
     s.box(b,{0,y,0},V(1.174,.063,.695),brass);
     s.box(b,{0,y+.037f,0},V(1.133,.043,.649),plaster);
     for(float side:{-1.f,1.f}){
       for(int j=-2;j<=2;j++){
         V a=b.at(.565f*side,.293f,j*.128f);
         s.tube(a,a+Y*(y-.311f),.028f,.027f,j==-2||j==2?brass:cream,8);
       }
       for(int j=1;j<=13;j++){
         float level=y-.215f*j;if(level<.32f)continue;
         s.box(b,{0,level,side*.337f},V(1.15,.018,.027),Ink(0xd4a870,FACING));
         s.box(b,{.558f*side,level,0},V(.025,.019,.651),Ink(0xc8975b,FACING));
       }
       for(int j=0;j<8;j++){
         float x=(j-3.5f)*.134f;
         s.box(b,{x,.5f*(y+.283f),.341f*side},V(.037f,y-.283f,.022f),plaster);
       }
     }
   }
 }
 float shaft(V p,V dir)const{
   p=tower.inv(p);
   if(p.x<.65f)return 0.f;
   float k=1.f/max(.02f,-dot(dir,tower.x)),slope=dot(dir,tower.z)*k;
   float margin=.321f-abs(p.z+p.x*slope)-abs(slope)*.581f;
   float y=p.y+(p.x-.582f)*dir.y*k;
   return ease(-.017f,.032f,margin)*ease(high[1],high[1]+.107f,y)*ease(high[2]+.28f,high[2],y);
 }
 float lit(V p,V dir)const{
   p=tower.inv(p);
   float dx=dot(dir,tower.x),dz=dot(dir,tower.z);
   if(p.x<-.61f)return 1;
   float a=max(.012f,(.574f-p.x)/dx),b=(-.574f-p.x)/dx;
   if(b<a)return 1;
   float z0=p.z+a*dz,z1=p.z+b*dz;
   for(int k=0;k<3;k++){
     float z=(k-1)*.692f;
     if(min(z0,z1)>z+.343f||max(z0,z1)<z-.343f)continue;
     float entry=a;
     if(z0<z-.343f)entry+=(z-.343f-z0)/max(.0001f,dz);
     else if(z0>z+.343f)entry+=(z+.343f-z0)/min(-.0001f,dz);
     if(p.y+dir.y*entry<high[k]+.036f)return 0;
   }
   return 1;
 }
};
void tree(Press&s,V p,int seed,float size){
 auto branchlet=[&](auto&&self,V a,V v,float width,int k,int id)->void{
   V b=a+v;s.tube(a,b,width,width*.68f,branch,6,false,false);
   if(k==0)return;
   for(int j=-1;j<=1;j++){
      V dir=unit(v);
      int n=id*3+j;
      V w=unit(dir*.62f+Y*.19f+xz(n*2.39f+seed)*(.57f+.34f*randf(n)));
      self(self,b,w*len(v)*(.55f+.21f*randf(n+29)),width*.567f,k-1,n);
   }
 };
 branchlet(branchlet,p,Y*.409f*size,.054f*size,4,seed);
}
void forum(Press&s){
 // Carved sector stones and concentric brass inlay.
 // Keep the apron in small quads. A single camera-clipped ground
 // triangle loses depth precision among the thin paving stones.
 s.patch(44,42,plaster,[](float u,float v){
   return V(u*44-22,-.015f,21-v*42);
 });
 for(int x=-8;x<=8;x++)for(int z=-7;z<=7;z++){
   V p={x*.701f,0,z*.701f};
   s.box(p,V(.691,.026,.691),Ink((x+z)%3?0xf8ead2:0xe7dcce,PALE));
 }
 for(int i=0;i<8;i++){
   float d=1.896f-.132f*i,h=.042f+.048f*i;
   s.tube(dial+Y*max(.008f,h-.075f),dial+Y*h,d+.034f,d,alabaster,132);
   s.tor(dial+Y*(h-.006f),X,Z,d,.009f,i%2?brass:cream,128,6);
   for(int j=0;j<60;j++){
     V v=xz(j*tau/60);s.rod(dial+Y*(h+.001f)+v*d,dial+Y*(h+.001f)+v*(d-.131f),.0044,Ink(0xd1baa4,FACING),5,false);
   }
 }
 s.tube(dial+Y*.375f,dial+Y*.429f,.979,.977,brass,112);
 s.tube(dial+Y*.429f,dial+Y*.456f,.918,.918,alabaster,112);
 s.tor(dial+Y*.459,X,Z,.872,.011,edge,111,8);
 s.tor(dial+Y*.459,X,Z,.646,.011,edge,99,8);
 for(int i=0;i<48;i++){
   V u=xz(tau*i/48);
   s.rod(dial+u*.883+Y*.461,dial+u*(i%4?.779:.59)+Y*.461,i%4?.007:.016,metal,8);
 }
 for(int i=0;i<16;i++){
   V u=xz(tau*i/16),v=cross(u,Y);
   V q=dial+Y*.461+u*.178;
   s.tri(q+v*.041,q-v*.041,dial+Y*.461+u*(i%2?.329:.52),i%2?brass:edge);
 }
 s.tube(dial+Y*.441,dial+Y*.499,.179,.149,metal,51);
 Basis clock=Basis{dial+Y*.486}.yaw(.133);
 for(float k:{-1.f,1.f})s.tri(clock.at(-.204,0,k*.022),clock.at(-.204,.711,k*.022),clock.at(.341,0,k*.022),metal);
 s.rod(clock.at(-.204,0),clock.at(-.204,.721),.029,brass,18);
 s.rod(clock.at(-.204,.718),clock.at(.341,0),.031,brass,18);
 s.tor(clock.at(-.204,.793),clock.x,Y,.079,.021,brass,37);
 for(float k:{-1.f,1.f}){
   V center=clock.at(-.058,.217,k*.031);
   s.tor(center,clock.x,Y,.095,.013,brass,36,7);
   s.rod(clock.at(-.146,.074,k*.032),clock.at(-.146,.507,k*.032),.011,brass);
   s.rod(clock.at(-.135,.083,k*.032),clock.at(.188,.083,k*.032),.011,brass);
   s.rod(clock.at(-.139,.495,k*.032),clock.at(.191,.082,k*.032),.011,brass);
 }
 s.oval(clock.at(-.204,.793),clock.x*.025,Y*.027,clock.z*.022,brass);
 // Arcades are built from wedge-shaped voussoirs. Empty bays admit a second family of cast shadows.
 for(int side:{-1,1}){
   Basis lane=Basis{{0,0,-3.168f}};
   if(side<0)lane=Basis{{4.585f,0,0}}.yaw(pi*.5f);
   for(int i=-5;i<=5;i++){
     Basis b=lane.shift({i*1.141f,0,0});
     s.lathe(b,cream,{{0,.159},{.158,.166},{.223,.151},{.24,.098},{.933,.079},{1.016,.131},{1.11,.133}},24,false);
     for(float y:{.169f,.913f,1.053f})s.tor(b.at(0,y),b.x,b.z,.123f,.016f,brass,20,6);
     s.box(b,{0,1.116f,0},V(.295,.124,.311),cream);
     if(i==5)continue;
     for(int j=0;j<17;j++){
       V p=b.at(.571,1.166);
       float a=j*pi/17,c=(j+1)*pi/17;
       s.ring(p,b.x,b.y,j==8?.409f:.436f,j==8?.616f:.577f,a+.003f,c-.003f,.274f,j%2?cream:plaster,3);
       V p0=p+b.dir(xy(a))*.575f,p1=p+b.dir(xy(c))*.575f;
       V v=b.z*.132f;
       s.quad(p0+v,p1+v,V(p1.x,1.822,p1.z)+v,V(p0.x,1.822,p0.z)+v,plaster);
     }
     s.box(b,{.57f,1.84f,0},V(1.141,.092,.37),cream);
     s.box(b,{.57f,1.92f,0},V(1.141,.048,.451),brass);
     s.box(b,{.57f,1.989f,0},V(1.141,.092,.421),alabaster);
   }
 }
 for(float z:{-2.014f,2.484f}){
   for(int j=-4;j<=3;j++){
    if(abs(j)<2&&z>0)continue;
    float x=j*1.24f+.146f;
    s.tube({x,.01f,z},{x,.071f,z},.251,.251,cream,24);
    s.tube({x,.071f,z},{x,.089f,z},.211,.211,edge,21);
    tree(s,{x,.09f,z},28+j,.782f+.189f*randf(j));
   }
 }
 for(int i=0;i<6;i++){
   float y=.05f+.056f*i;
   s.box({-3.684f,y*.5f,0},V(.962f-.112f*i,y,7.91f),alabaster);
 }
}
struct Almanac{
 Press stones;
 vector<Raster> maps;
 V arc[SUNS];
 Almanac(){
   forum(stones);
   if(control)return;
   for(int k=0;k<SUNS;k++){
     float u=2*k/(SUNS-1.f)-1;
     V d=sun(u);arc[k]=d;
     maps.emplace_back(1,1);
     Camera c;c.look({0,12,2},{0,0,0});Sun src={d,{0,1,0},12.5,694,.012f};
     maps.back().draw(stones,c,src);
   }
 }
 float coverage(const Mass&m,V p,V normal)const{
   float sum=0;V q=p+normal*.026f;
   for(int i=0;i<SUNS;i++){
     if(dot(normal,arc[i])<.002f)continue;
     if(m.lit(q,arc[i])>.5f)sum+=maps[i].shadow(q,.012f);
   }
   return sum/SUNS;
 }
};
void take(int f,int w,int h){
 static Almanac day;
 Press s=day.stones;Mass m(f);m.build(s);
 Lens l(w,h);
 float u=f/143.f,pan=ease(8,139,f),close=ease(98,142,f);
 V at={-.27f+1.27f*close,1.011f+.357f*bell((f-69)/43.f)-.348f*close,0};
 l.view(at+V(3.955f-4.789f*pan,6.895f-2.53f*close,9.78f-2.678f*close),at,9.93f-.546f*pan-3.818f*close,.042f-.043f*pan);
 float turn=1.62f*ease(75,2,f)-.044f*ease(104,143,f);
 l.light(sun(turn),{0,1,0},13,1640,.012);
 auto shader=[&](Sample a){
   V p=a.p,n=a.n,c=a.base,r=a.ref;
   float light=a.sh*sat(a.nl*1.36f),occ=1-.664f*a.ao;
   float cost=0;
   if(a.m==BRONZE||a.m==FILLET||a.m==TRUNK||a.m==GNOMON){
     float spot=pow16(sat(dot(r,l.sun.dir)));
     float strip=bell((r.y-.341f)/.127f);
     float env=.168f+.529f*sat(.37f+r.y)+.264f*light+.253f*strip;
     return (c*(env+(a.m==GNOMON?.29f:0.f))+V(.86,.682,.423)*(spot+.26f*strip))*occ;
   }
   float grain=.037f*noise(p.x*21+p.z*23,p.y*23+p.z*28)+.025f*noise(p.x*81+p.z*63,p.z*84-p.y*89);
   V ambient=V(.429,.481,.63)*(.79f+.281f*sat(n.y));
   float slot=m.shaft(p,l.sun.dir)*a.sh*sat(a.nl*2.f);
   V pale=c*(ambient+V(.692,.561,.382)*light);
   if(control)return pale*occ+grain+V(.35,.25,.11)*slot;
   cost=day.coverage(m,p,n);
   float q=cost*6,band=(floorf(q)+ease(.67f,.86f,fract(q)))/6;
   V cold=mix(rgb(0x282545),rgb(0x4384a8),ease(.0f,.47f,band));
   V warm=mix(rgb(0xe99558),rgb(0xffe6a6),ease(.54f,1,band));
   V color=mix(cold,warm,ease(.36f,.612f,band));
   float ink=bell((fract(q)-.63f)/.114f);
   color*=.924f-.226f*ink+.161f*sat(n.y);
   V tint=color*(.742f+.33f*light)+V(.388,.236,.099)*sq(light);
   float grain2=grain+.009f*noise(p.x*6,p.y*5);
   float amount=(a.m==TOWER||a.m==FACING)?.324f:.89f;
   return mix(pale,tint,amount)*occ+grain2+V(.78,.556,.189)*slot;
 };
 l.shoot(s,shader,[](V v){return V(.61,.704,.812);});
 l.lensblur(l.cam.focus,26,.966f,8.47f);
 l.f.halo(.112,.802,.015f);
 l.print(.552,.007,.874,1.084);
}
}
