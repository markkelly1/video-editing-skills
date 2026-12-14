#pragma once
#include "bed.hpp"
namespace grain {
V soot=rgb(0x14151b),charcoal=rgb(0x282331),brass=rgb(0xe49335),electrum=rgb(0xffcf7a),vermilion=rgb(0xef4216),mint=rgb(0x61d8d0),verdigris=rgb(0x15555d);
void cellar(Rig g){
 g.box(WALL,v(0,1,-5),v(22,15,.3f),rgb(0x110e1a));
 for(int k=-9;k<=9;k++){
    float x=k*.86f;
    g.box(WALL,v(x,1,-4.61f),v(.78f,14,.24f),rgb(k%3?0x202126:0x332933));
    g.rod(PLATE,v(x-.26f,-3,-4.23f),v(x-.26f,7,-4.23f),.071f,brass);
    for(float y:{-1.87f,1.99f,3.81f})g.rod(BRASS,v(x-.26f,y,-4.23f),v(x-.26f,y+.19f,-4.23f),.12f,brass);
    if(!(k%3))g.box(LIGHT,v(x+.081f,-.47f,-4.32f),v(.064f,2.95f,.087f),tint(0xff811a,1.22f));
 }
 for(int i:{-1,1}){
    float x=3.734f*i;
    g.cyl(PLATE,v(x,-2.312f,-.51f),v(x,6,-.51f),.188f,brass,24);
    g.cyl(PAINT,v(x,-1.36f,-.51f),v(x,3,-.51f),.28f,soot,24);
    for(float h:{-2.31f,-.83f,1.18f,2.06f}){
      g.lathe(BRASS,v(x,h,-.51f),{{.38f,0},{.382f,.134f},{.299f,.19f},{.337f,.213f},{.301f,.29f},{.219f,.34f}},brass,30);
    }
    g.box(PLATE,v(x,1.95f,-.21f),v(.71f,.489f,1.19f),verdigris,.041f);
    for(int j=0;j<4;j++){
      V o=v(i*(2.34f+j*.362f),-1.24f,-2.49f);
      g.hose(RUBBER,27,8,[&](float t){return o+v(i*.34f*sinf(t*tau+j),1.87f*t,-.42f*sinf(t*pi));},.123f,soot);
      g.rod(PLATE,o-Y*.21f,o,.16f,electrum);
      g.rod(NEON,o-Y*.31f,o-Y*.21f,.084f,tint(0xff5f1e,1.6f));
    }
 }
 g.box(PAINT,v(0,-2.496f,.25f),v(17,.462f,5),charcoal,.059f);
 g.box(BRASS,v(0,-2.432f,2.764f),v(17,.042f,.021f),brass);
 g.box(PLATE,v(0,-2.283f,0),v(11,.066f,1.261f),brass,.019f);
}
float floorY(float x){return lip+incline*max(0.f,x-reach);}
void funnel(Rig g,float f){
 float h=gap(f);
 V shade=rgb(0x152830);
 for(int i:{-1,1}){
    auto at=[&](float x,float y=0,float z=0){return v(i*x,floorY(x)+y,z);};
    V a=at(h),b=at(half+.06f);
    g.quad(WALL,at(h,0,-.32f),at(half,0,-.32f),v(i*half,5,-.32f),v(0,5,-.32f),rgb(0x100818));
    // Heavy bronze diverter blade withdrawing along the wall
    auto leaf=[&](V a,V b,float offset){
      if(len2(a-b)<.00001f)return;
      g.beam(PLATE,a-Y*.135f,b-Y*.135f,.271f,.68f,brass,Z,.032f);
      g.beam(GRAPHITE,a-Y*.214f+Z*.363f,b-Y*.214f+Z*.363f,.305f,.091f,shade,Z,.021f);
      g.beam(BRASS,a-Y*.043f+Z*.387f,b-Y*.043f+Z*.387f,.072f,.121f,electrum,Z,.012f);
      g.beam(BRASS,a-Y*.349f+Z*.386f,b-Y*.349f+Z*.386f,.043f,.074f,electrum,Z,.009f);
    };
    if(h<reach)leaf(a,at(reach),0);
    leaf(at(max(h,reach)),b,0);
    g.box(PAINT,a-Y*.182f+X*(i*.038f),v(.086f,.375f,.868f),vermilion,.021f);
    for(int j=0;j<10;j++){
      float x=h+.221f+j*.355f;
      if(x<3.516f)g.bolt(at(x,-.2f,.412f),.049f,electrum);
    }
    V arm=at(h+.361f,-.305f,-.076f);
    V pin=at(half,-.91f,-.076f);
    g.rod(PLATE,pin,arm,.097f,brass,20);
    g.rod(PAINT,pin,mix(pin,arm,.49f),.135f,shade,16);
    g.rod(BRASS,pin-Z*.27f,pin+Z*.36f,.258f,brass,32);
    g.bolt(pin+Z*.364f,.119f,soot);
    g.box(PAINT,v(i*3.686f,3.69f),v(.365f,2.96f,.92f),verdigris,.041f);
    for(int j=0;j<6;j++)g.bolt(v(i*3.682f,2.4f+.389f*j,.476f),.069f,brass);
 }
 float top=squeeze(f);
 g.box(GRAPHITE,v(0,top+.19f),v(7,.38f,.739f),soot,.025f);
 g.box(PLATE,v(0,top+.087f,.372f),v(6.975f,.141f,.108f),brass,.023f);
 for(int i=-1;i<=1;i++){
   g.cyl(PLATE,v(2.13f*i,top),v(2.13f*i,6),.27f,brass);
   g.cyl(PAINT,v(2.13f*i,top+.36f),v(2.13f*i,top+.61f),.451f,verdigris);
 }
 // One spring hammer on a sliding bronze spindle, wound back and released.
 float travel=1.18f+.461f*s(12,42,f)-1.518f*s(49,58,f)+1.311f*s(59,72,f)+.137f*spring(f-59,.14f,.69f);
 V foot=v(-(h+.279f),floorY(h+.279f)-.227f,.606f);
 V cap=foot-X*travel;
 g.rod(BRASS,foot-Z*.171f,foot+Z*.181f,.126f,electrum,20);
 g.rod(GRAPHITE,foot+Z*.179f,foot+Z*.21f,.073f,soot,12);
 g.rod(PLATE,cap-X*3,cap-X*.1f,.052f,electrum);
 g.rod(PAINT,cap-X*.597f,cap-X*.02f,.173f,vermilion,28);
 g.rod(BRASS,cap-X*.062f,cap,.179f,electrum,24);
 g.rod(BRASS,cap-X*.576f,cap-X*.537f,.187f,electrum,24);
 g.rod(GRAPHITE,cap-X*3,cap-X*1.35f,.14f,shade,20);
 g.hose(BRASS,94,6,[&](float t){return cap-X*(.61f+.795f*t)+v(0,.096f*sinf(t*tau*9),.096f*cosf(t*tau*9));},.023f,brass);
}
void jar(Rig r,bool front){
 // A flask with a wide, ground rim. The rear and front halves bracket the grain bed.
 vector<pair<float,float>> profile={{.025f,-2.253f},{1.081f,-2.253f},{1.207f,-2.218f},{1.252f,-2.147f},{1.252f,-1.141f},{1.217f,-1.06f},{1.061f,-.874f},{1.022f,-.839f},{1.021f,-.779f},{1.069f,-.743f},{1.061f,-.701f},{.999f,-.695f}};
 int n=profile.size()-1;
 r.d.grid(front?GLASS:PAINT,62,n,[&](float u,float w){
   int k=int(w*n+.5f);V q=xz(pi*(front?u:-u))*profile[k].first;
   q.z*=.592f;q.y=profile[k].second;
   return Vertex{r(q),front?rgb(0xadf7f3):rgb(0x103d43),q};
 });
 if(front)return;
 r.d.grid(PLATE,57,1,[&](float u,float w){V p=xz(tau*u)*(1.21f*w);p.y=base;p.z*=.58f;return Vertex{r(p),brass,p,Y};},true);
 for(float y:{-.723f,-.797f,-2.19f,-2.132f}){
   float rad=y<-1?1.227f:1.034f;
   r.hose(PLATE,64,9,[&](float u){V p=xz(tau*u)*rad;p.z*=.592f;return p+Y*y;},y==-.797f?.016f:.03f,y<-1?brass:mint,Y);
 }
 for(int i=0;i<10;i++){
   float y=-2.05f+.094f*i;
   r.hose(BRASS,13,6,[&](float u){V p=xz(.642f+u*(i%3==0?.328f:.192f))*1.265f;p.z*=.592f;return p+Y*y;},.011f,electrum,Y);
 }
 for(int i:{-1,1}){
   r.hose(NEON,31,7,[&](float u){V p=v(i*1.178f,-2.09f+.908f*u,.238f);return p;},.008f,tint(0xb5ecdc,1.2f));
 }
}
void make(Snap const& snap,Rig g,float f){
 vector<float> factors(snap.stones.size(),0);
 vector<V> tips;
 V shades[]={rgb(0xe7d8ba),rgb(0x988e86),rgb(0x59686a),rgb(0xcead75),rgb(0xffecbf),rgb(0x8f735c),rgb(0x6d7977)};
 for(int k=0;k<int(snap.stones.size());k++){
   auto a=snap.stones[k];
   V q=a.p;float roll=a.a;
   M R=rz(roll)*rx(.17f*sinf(roll*1.1f+k));
   Rig rock=g.at(q,R);
   float r=a.R;
   float glow=control?0:s(.214f,.72f,a.weight)*s(14,40,f)*s(76,66,f);
   V c=shades[int(rnd(239*k+47)*7)]*(.82f+.193f*rnd(791*k+31));
   c=mix(c,rgb(0xf95024),glow*.51f)*(1-.393f*s(19,38,f)*s(68,54,f));
   int sides=k%3+11;
   g.d.globe(SLATE,sides,7,[&](V n,float u,float w){
     float h=1+.011f*cosf(4*tau*u)+(.025f+.043f*rnd(k+43))*noise(n*3+X*float(k));
     V m={n.x*(1+a.ellipse),n.y*(1-a.ellipse),n.z*a.ratio};
     V pt=m*r*h*1.019f;
     return Vertex{rock(pt),c,v(m.x,m.y,m.z+k*3.71f)};
   },.39f);
   tips.push_back(q+Z*(a.R*a.ratio+.021f));
 }
 if(control)return;
 float mount=s(13,31,f)*s(78,64,f);
 for(auto line:snap.loads){
   V a=tips[line.i],b=tips[line.j];
   V p=(a+b)*.5f;
   float k=mount*s(.083f,.338f,line.pressure)*s(4.71f,1.76f,p.y);
   if(k<.018f)continue;
   float width=.003f+.061f*sqrtf(k);
   V red=mix(rgb(0x980a06),rgb(0xff2004),s(0,.55f,k))*(.74f+.886f*sqrtf(k));
   g.ribbon(ECHO,6,12,[&](float w){
      V q=mix(a,b,w);
      float r=width*(.71f+.67f*pow4(1-2*w));
      return std::pair{q+Z*(.028f*sinf(w*pi)),gray(r)};
    },red);

   factors[line.i]=max(factors[line.i],k);factors[line.j]=max(factors[line.j],k);
 }
 for(int k=0;k<int(tips.size());k++)if(factors[k]>.018f){
   float t=factors[k];
   g.orb(ECHO,tips[k],gray(.009f+.073f*sqrtf(t)),tint(0xff2205,.76f+.74f*t),14);

 }
}
}
void arch(Stage& d){
 using namespace grain;
 static Cell cell;
 float f=d.frame;
 auto const& snap=cell.at(int(f));
 float near=s(0,45,f),open=s(51,87,f),low=s(69,143,f);
 V target=v(.27f-.367f*near,.692f+.701f*near-1.458f*open-.478f*low,0);
 float width=10.67f-4.54f*near+2.84f*open-1.29f*low;
 V eye=target+v(-1.73f+2.471f*near+.452f*open,1.371f-1.21f*near+2.14f*open,13.421f-1.61f*near+.72f*open);
 target+=v(.062f*spring(f-58,.152f,1.12f),.097f*spring(f-58,.14f,.83f),0);
 d.view(eye,target,width,v(0,1.43f-open*2.41f,.18f),55+19*low,.047f-.052f*near+.031f*open);
 d.slider=s(14,35,f)*s(78,63,f);d.keep=.42f;d.sun(v(-.53f,.73f,.96f),target,10);
 d.sky=rgb(0x93cada);d.ground=rgb(0x613735);d.fogColour=rgb(0x292536);
 d.key={1.23f,1.09f,.94f};d.ambient=.336f;d.fill=.067f;d.edge={.254f,.539f,.68f};
 d.grain=2.06f;d.fogStart=.98f;d.fogEnd=8;d.fogAmount=.53f;
 d.bloom=.127f;d.vignette=.83f;d.softness=.071f;d.exposure=.934f;d.aoStrength=1.11f;
 Rig g{d};
 cellar(g);funnel(g.at(X*bump(f)),f);
 jar(g,false);make(snap,g,f);pane(d);jar(g,true);
}
