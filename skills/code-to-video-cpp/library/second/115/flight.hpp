// The Red Kite. Time is in frames, positive Z towards the reader.
namespace wind {
enum Elements { SAIL=30, SPAR, KNOT, BARK, BLADE, STONE, LEAVES, PEAK, VALLEY, PINE, GILT };
V pale=rgb(0xfff9e9), gold=rgb(0xf7bc41), madder=rgb(0xe21a21), rose=rgb(0xaf1434), blue=rgb(0x16344e), twine=rgb(0x552438);
struct Key{float f;V v;};
V move(float f,initializer_list<Key> k){
 const Key *list=k.begin(); int last=int(k.size())-1;
 if(f<=list->f) return list->v;
 if(f>=list[last].f) return list[last].v;
 int i=0; while(i<last-1&&list[i+1].f<f)i++;
 Key a=list[max(0,i-1)],b=list[i],c=list[i+1],d=list[min(last,i+2)];
 float t=(f-b.f)/(c.f-b.f);
 return bez(b.v,b.v+(c.v-a.v)*((c.f-b.f)/(3*(c.f-a.f))),
               c.v-(d.v-b.v)*((c.f-b.f)/(3*(d.f-b.f))),c.v,t);
}
float windload(float f){
 return .21f+.14f*cosf(.285f*f-4)+.10f*sinf(.37f*f)
     +.75f*s(27,43,f)*s(52,45,f)+.24f*ringdown(f-51,.08f,.48f);
}
struct Flight{
 V tip;M basis;
 Flight(float f){
   tip=move(f,{{-18,{-.03f,.48f,.0f}},{0,{.17f,.49f,.14f}},{11,{.36f,.87f,.07f}},
      {15,{.51f,.77f,.12f}},{25,{.10f,.20f,.42f}},{30,{.11f,.22f,.55f}},
      {40,{.793f,.93f,.35f}},{46,{.977f,1.19f,.48f}},{60,{2.91f,1.80f,1.51f}},
      {71,{4.12f,1.94f,1.66f}},{80,{4.89f,2.94f,1.04f}},
      {91,{5.36f,4.43f,-.58f}},{104,{5.49f,5.66f,-2.57f}},
      {119,{6.57f,5.46f,-4.73f}},{130,{8.04f,5.88f,-6.31f}},
      {145,{10.61f,7.36f,-8.02f}},{160,{13.02f,7.4f,-9.5f}}});
   V a=move(f,{{-18,{.23f,.14f,-.2f}},{0,{.43f,-.27f,.15f}},{10,{.20f,.26f,.39f}},
     {17,{.54f,.39f,.02f}},{25,{.95f,.11f,-.28f}},{30,{.81f,-.23f,-.39f}},{38,{.40f,-.46f,.12f}},
     {47,{.69f,.09f,.20f}},{58,{.97f,.39f,-.37f}},{68,{.91f,.63f,-.53f}},{81,{.12f,.31f,-.63f}},
     {95,{-.27f,-.71f,-.47f}},{103,{.02f,-.73f,-.18f}},{118,{.87f,.18f,-.05f}},
     {129,{.70f,.60f,-.08f}},{146,{.35f,-.19f,-.32f}}});
   float rip=.053f*sinf(f*.49f)+.042f*sinf(.67f*f);
   basis=rz(-a.x+rip*.45f)*ry(a.y+rip)*rx(a.z+.078f*sinf(f*.39f-.8f));
 }
 // A bowed split-bamboo spar, slack silk pulled into four cells by the bridle.
 V silk(float x,float y,float f)const{
   float r=abs(x),h=y<0?.93f:.48f;
   float z=-.16f*sq(r)+.059f*(1-r-abs(y))*sinf(r*pi)*sinf((1-abs(y))*pi*.8f)
         +.034f*sinf(11*r-4*y-f*.8f)*r*y;
   return tip+basis*V{x*.619f,.93f+y*h,z};
 }
};
V fork(float f){
 return {-1.47f+.34f*windload(f),.24f+.124f*windload(f),.09f+.044f*sinf(.16f*f)};
}
V prong(float f,float u){
 V p=fork(f);
 return bez(p,p+V{.08f,.09f,.023f},p+V{.08f+.061f*windload(f),.22f,0},p+V{.238f,.252f,.025f},u);
}
V catchpoint(float f){return prong(f,s(38,46,f)) + V{.011f,.017f,.019f};}
constexpr int joints=26;
using Cord=array<V,joints+1>;
Cord threadAt(float frame){
 Cord p{},old{};
 for(int i=0;i<=joints;i++)old[i]=p[i]=mix(Flight(-21).tip,catchpoint(-21),i/float(joints))-Y*(.48f*sinf(pi*i/joints));
 constexpr int sub=6;
 constexpr float length=2.064f/joints,dt=1.f/(24*sub);
 for(int k=-21*sub+1;k<=int(round(frame*sub));k++){
   float f=k/float(sub);
   bool held=f<=46;
   V pin=Flight(f).tip,other=catchpoint(f);
   p[0]=pin;
   for(int i=1;i<=joints;i++){
     V a=p[i];
     float t=float(i)/joints,b=tau*t-.39f*f;
     float gust=s(28,40,f);
     V accel={3+3*gust+1.8f*sinf(b),-13+gust*(9+6*sinf(b*1.25f)),4.1f*cosf(b)};
     // A descending eddy after the pop loads the bows at the free end.
     float release=s(46,56,f);
     accel=mix(accel,V{-5.5f+13*sinf(b*.91f)-8.0f*s(86,106,f),-12+9*sinf(b*1.25f),2.1f*cosf(b)-4.0f},release);
     p[i]+= (a-old[i])*.977f + accel*(dt*dt);
     old[i]=a;
   }
   for(int pass=0;pass<32;pass++){
     if(held)p[joints]=other;
     for(int j=0;j<joints;j++){
       int i=pass%2?joints-1-j:j;
       V v=p[i+1]-p[i];
       V delta=v*(1-length/max(.0001f,len(v)));
       if(i==0)p[1]=p[1]-delta;
       else if(i+1==joints&&held)p[i]+=delta;
       else{p[i]+=delta*.5f;p[i+1]=p[i+1]-delta*.5f;}
     }
   }
 }
 return p;
}
void block(Stage& d){
 float f=d.frame;
 V target=move(f,{{0,{-.46f,.55f,.0f}},{12,{-.40f,.735f,.0f}},{27,{-.32f,.50f,.04f}},{42,{-.01f,.83f,.08f}},
   {62,{1.82f,1.78f,.25f}},{80,{3.03f,2.62f,-.21f}},{104,{4.22f,4.16f,-.95f}},
   {123,{4.96f,4.42f,-1.53f}},{143,{5.73f,4.62f,-2.12f}}});
 V eye=move(f,{{0,{.23f,1.28f,7.14f}},{33,{-.66f,1.43f,7.35f}},{49,{-.48f,1.61f,7.61f}},
   {68,{1.41f,2.28f,7.89f}},{86,{2.82f,2.53f,8.13f}},
   {105,{3.95f,2.79f,8.89f}},{143,{6.24f,2.86f,9.78f}}});
 float width=6.44f+6.62f*s(29,154,f)-.29f*bell((f-24)/10);
 target.y-=.447f*bell((f-71)/12.8f);
 d.view(eye,target,width,Flight(f).tip,.0f,-.018f+.036f*pulse(30,61,65,98,f)-.007f*s(85,127,f));
 d.sun({.68f,.87f,.34f},{-.84f,.27f,.28f},10.6f); d.softness=.05f;
 d.bloom=0;d.grain=.68f;d.vignette=.018f;
}
void sail(Stage&d){
 float f=d.frame;
 Flight kite(f);
 auto at=[&](float u,float v){return kite.silk(u,v,f);};
 for(float side:{-1.f,1.f})for(float half:{-1.f,1.f}){
   d.grid(SAIL,31,29,[&](float u,float v){
      float x=side*u*(1-v),y=half*v;
      V c=half>0? (side>0?rgb(0xff4224):rgb(0xe02620)) : (side>0?rgb(0xe71c25):rgb(0xba1532));
      return Vertex{at(x,y),c,{x,y,side}};
   });
   d.tube(SPAR,26,6,[&](float u){return at(u*side,half*(1-u));},rose,.0085f);
   d.tube(SPAR,24,5,[&](float u){return at(u*side*.94f,half*(1-u)*.94f)+kite.basis.z*.006f;},gold,.0062f);
 }
 d.tube(SPAR,25,7,[&](float u){return at(2*u-1,0)+kite.basis.z*.008f;},rgb(0x953323),.012f);
 d.bar(SPAR,at(0,-1.03f),at(0,1.07f),.0125f,twine);
 for(float side:{-1.f,1.f}){
   V pin=at(side,0);
   d.ell(KNOT,pin,gray(.023f),gold,kite.basis,9);
   for(int j=0;j<2;j++){
     d.grid(SAIL,5,16,[&](float u,float v){
       float a=-f*.44f+8*v+side;
       V local{side*(.059f*v+.051f*sinf(a)*v),-.262f*v+j*v*.078f, .061f*cosf(a)*v};
       local+=V{.015f,.003f,.009f}*((2*u-1)*(1-.52f*v));
       return Vertex{pin+kite.basis*local,j==0?madder:gold,{2,v,j*1.f}};
     });
   }
 }
 Cord c=threadAt(f);
 d.tube(KNOT,joints,7,[&](float u){return c[int(roundf(u*joints))];},twine,.012f,.008f);
 for(int i:{0,6,12,19,26}){
   V p=c[i],tangent=norm(c[max(0,i-1)]-c[min(i+1,joints)]);
   M m=aimY(tangent)*ry(.59f*sinf(.34f*f-.48f*i)+.12f*sinf(.72f*f+i))*rz(.33f*sinf(.22f*f-i));
   float scale=i==26?1.26f:1;
   for(float side:{-1.f,1.f}){
     d.grid(KNOT,12,14,[&](float u,float v){
       float angle=tau*u,t=sin(pi*v);
       V a={side*(.173f*v+.017f*cosf(angle)*v),.062f*cosf(angle)*v-.052f*v*v,.019f*sinf(angle)*t+.033f*sin(6*v-.49f*f+side)*v};
       V col=(i==6||i==19)?gold:madder;
       return Vertex{p+m*a*scale,v>.86f?pale:col,a};
     },true);
   }
   d.ell(KNOT,p,gray(.033f*scale),i%2==0?gold:madder,m,12);
 }
}
}
