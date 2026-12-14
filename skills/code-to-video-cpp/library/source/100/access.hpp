// A toy road network. Block elevation is excess journey time from the west junction.
#pragma once
namespace access{
constexpr int NX=6,NZ=6,N=NX*NZ;
constexpr float xx[NX]={-4.65,-3.15,-1.65,1.65,3.15,4.65};
float zz(int i){return (i-3)*1.60f;}
constexpr int west=2+3*NX;
enum{BASE,ROAD,EDGE,PANE,GLOW,RED,WHITE,PLEAT,LEAF,RIVER,ROUTE,GLASS};
Ink slate(0x172942,BASE),street(0x223047,ROAD),glass(0x1a4665,PANE),blue(0x4085a7,PANE),bronze(0xa5683f,EDGE),tarmac(0x10142c,ROAD),stripe(0xffc539,EDGE),light(0xffce65,GLOW),ruby(0xff3e37,RED),aqua(0x12fbd1,GLOW),white(0xfff1d8,WHITE);
struct Roads{
 float f,raised,gate;
 float wait[N],baseline[N];
 float swell(int j){return control?0:clamp(.211f*(wait[j]-baseline[j]),0.f,2.56f);}
 void find(float *d,float block,float park){
   std::fill(d,d+N,1e6f);d[west]=0;
   bool closed[N]{};
   for(int n=0;n<N;n++){
    int b=-1;for(int j=0;j<N;j++)if(!closed[j]&&(b<0||d[j]<d[b]))b=j;
    if(b<0)break;
    closed[b]=true;
    int x=b%NX,z=b/NX;
    auto link=[&](int i,int j){
      if(i<0||i>=NX||j<0||j>=NZ)return;
      bool river=(i==2&&x==3)||(i==3&&x==2);
      float cost=abs(xx[x]-xx[i])+abs(zz(j)-zz(z));
      if(river){
        if(j==3)cost+=block;
        else if(j==4)cost+=park;
        else if(j==0)cost+=1.8f;
        else return;
      }
      d[i+j*NX]=min(d[i+j*NX],d[b]+cost);
    };
    link(x+1,z);link(x-1,z);link(x,z-1);link(x,z+1);
   }
 }
 Roads(float frame):f(frame){
   raised=ease(22,54,f);gate=ease(58,78,f);
   find(baseline,0,0);find(wait,14.1f*raised,14.7f*(1-gate));
 }
 float h(float x,float z){
   if(x<=-.96f||control)return 0;
   float a=clamp((z/1.6f)+3,0.f,4.999f);int j=int(a);
   float grade=mix(swell(3+j*NX),swell(3+(j+1)*NX),ease(.203f,.797f,a-j));
   return ease(-.97f,.97f,x)*grade;
 }
 V at(float x,float z,float y=0){return {x,h(x,z)+y,z};}
 void causeway(Press&s,V a,V b,float width,bool edge=true,bool dots=true){
   float total=len(b-a);
   int n=max(2,int(total*7));V dir=unit(b-a),side=unit(cross(Y,dir));
   for(int i=0;i<n;i++){
      V p=mix(a,b,(float)i/n),q=mix(a,b,float(i+1)/n);
      p=at(p.x,p.z);q=at(q.x,q.z);
      V v=side*width*.5;
      s.quad(p-v,p+v,q+v,q-v,street);
      if(edge)for(int k:{-1,1}){
        V u=v*k;
        s.quad(p+u,q+u,q+u-Y*.095f,p+u-Y*.095f,slate);
        s.rod(p+u,q+u,.016f,bronze,5,false);
      }
      if(dots&&i%2==1)s.beam(p+Y*.006f,mix(p,q,.86f)+Y*.006f,.028,.008,Ink(0xb8b49e,EDGE));
   }
 }
 void deck(Press&s){
  s.box({0,-.959f,0},V(18,.121,19),Ink(0x11273f,RIVER));
  // Pleated banks descend from the actual junction heights.
  for(int side:{-1,1}){
    for(int row=-1;row<=5;row++){
     float front=zz(row+1),rear=zz(row);
     int count=32;
     for(int k=0;k<count;k++){
       float a=mix(rear,front,float(k)/count),b=mix(rear,front,float(k+1)/count);
       float x=(1.021f+.081f*(k%2))*side,z=(1.021f+.081f*((k+1)%2))*side;
       V p=at(x,a),q=at(z,b);
       s.quad(p,q,{z,-.905f,b},{x,-.905f,a},Ink(k%2?0x8b462e:0xc16e39,PLEAT));
       s.rod(p,q,.016,Ink(0xe19635,EDGE),6,false);
     }
     // A gently folding road foundation carrying the raised parcels.
     for(int i=0;i<12;i++){
       float a=mix(rear,front,i/12.f),b=mix(rear,front,(i+1)/12.f);
       s.quad(at(1.03f*side,a,-.042),at(7.6f*side,a,-.042),at(7.6f*side,b,-.042),at(1.03f*side,b,-.042),slate);
     }
    }
    for(int j=0;j<NZ;j++)causeway(s,V(1.03f*side,0,zz(j)),V(7.6f*side,0,zz(j)),.619f);
    for(int i=0;i<4;i++)causeway(s,{side*(1.65f+i*1.5f),0,-6.43f},{side*(1.65f+i*1.5f),0,4.81f},.615f,false);
    for(int i=0;i<3;i++)for(int j=1;j<5;j++){
      V stop=at((2.028f+i*1.5f)*side,zz(j)-.394f);
      s.rod(stop,stop+Y*.267f,.013f,bronze,6);
      s.ball(stop+Y*.273f,V(.031f),light,9,6);
      for(int k=-2;k<=2;k++){
        V p=at((2.083f+i*1.5f)*side,zz(j)+k*.094f,.007f);
        s.box(p,V(.136,.014,.036),Ink(0xb2bbb5,EDGE));
      }
    }
    for(int i=0;i<4;i++){
      float a=(1.65f+i*1.5f)*side,b=a+1.5f*side;
      int n=24;
      for(int j=0;j<n;j++){
        float x=mix(a,b,float(j)/n),z=mix(a,b,float(j+1)/n);
        V p=at(x,4.73f+.061f*(j%2)),q=at(z,4.73f+.061f*((j+1)%2));
        s.quad(p,q,q-Y*3.86,p-Y*3.86,Ink(j%2?0x95462f:0xac5933,PLEAT));
      }
    }
  }
  causeway(s,{-1.17f,0,-4.8},{1.17f,0,-4.8},.65f);
  causeway(s,{-1.13f,0,1.6},{1.13f,0,1.6},.633f,true,false);
  CauseBridge(s);
 }
 void CauseBridge(Press&s){
   Basis b=Basis{{-1.062f,.0f,0}}.roll(raised*1.176f);
   s.box(b,{1.081f,-.059f,0},V(2.167,.116,.68),street);
   for(float k:{-1.f,1.f}){
     s.rod(b.at(0,.172,k*.313),b.at(2.16,.172,k*.313),.024,bronze,9);
     for(int i=0;i<12;i++){
       float x=.18f*i;V p=b.at(x,.173,k*.313),q=b.at(x+.18f,.018,k*.313);
       s.rod(p,q,.015,bronze,7);s.rod(p,p-b.y*.167,.016,bronze,6);
     }
     s.tube(b.at(-.005,-.013,k*.337),b.at(-.005,-.013,k*.484),.102,.102,bronze,18);
     s.ball(b.at(2.112,.193,k*.316),V(.044),ruby,12,8);
   }
   for(int i=0;i<13;i++)s.box(b,{.109f+i*.163f,.011f,0},V(.109,.013,.04),stripe);
   for(int k=0;k<2;k++){
     V pivot={-1.159f,.184f,k?1.271f:-.33f};
     s.tube(pivot-Y*.204f,pivot+Y*.029f,.069,.071,tarmac,14);
     Basis arm=Basis{pivot}.pitch(-1.48f*(k?gate:1-ease(11,26,f)));
     for(int j=0;j<10;j++)s.box(arm,{0,0,.062f*(j+.5f)},V(.061,.063,.064),j%2?white:ruby);
     s.ball(arm.at(0,.014,.62),V(.052),k?(gate>.72f?aqua:ruby):ruby,14,8);
   }
 }
 void block(Press&s,int col,int row){
   float x=1.65f+(abs(col)+.5f)*1.50f; x*=col<0?-1:1;
   float z=zz(row)+.8f;
   float y=h(x,z)+.043f;
   V p={x,y,z};
   int id=row+18*col+173;
   bool hospital=col==0&&row==2,park=(row==3||row==4)&&abs(col)<=1;
   if(col<0)x+=1.5f;
   p.x=x;
   float btm=h(x,z);
   // Each building site remains level. Copper folds close the gap to the roads.
   for(int k=0;k<12;k++){
     float off=(k/12.f-.5f)*.917f;
     for(float side:{-1.f,1.f}){
       V a={x+off,y,z+.506f*side},b={x+off+.077f,y,z+.506f*side};
       s.quad(a,b,b-Y*(y+.49f),a-Y*(y+.49f),Ink(k%2?0x8e5127:0xa95b34,PLEAT));
       a={x+.459f*side,y,z+off*1.106f};b=a+Z*.085f;
       s.quad(a,b,b-Y*(y+.5f),a-Y*(y+.5f),Ink(k%2?0x84502a:0x9d5730,PLEAT));
     }
   }
   s.box(p-Y*.038f,V(.923,.076,1.011),park?Ink(0x1d775a,LEAF):Ink(0x304661,ROAD));
   if(hospital){
     s.cushion(Basis{p+Y*.598},V(.949,1.212,.954),.034f,white);
     for(int i=0;i<4;i++){
        float y=.284f+i*.23f;
        s.box(p+Y*y,V(.967,.111,.971),glass);
        for(int k=-2;k<=2;k++)s.box(p+V(.161f*k,y,.485),V(.079,.065,.013),i==3&&k%2?aqua:light);
     }
     s.cushion(Basis{p+V(.0,1.175,.283)},V(.857,.856,.548),.079,white);
     for(int i=0;i<4;i++){
        Basis cross=Basis{p+Y*1.25+Z*.282f}.yaw(i*pi/2);
        float d=i%2?.433:.283;
        for(V dim:{V(.172,.566,.053),V(.552,.174,.054)})s.box(cross,{0,0,d},dim,ruby);
     }
     s.box(p+V(0,.061,.547),V(.438,.122,.132),tarmac);
     s.box(p+V(0,.211,.56),V(.593,.047,.34),aqua);
     for(float k:{-1.f,1.f}){
       s.rod(p+V(k*.264f,0,.621f),p+V(k*.264f,.213f,.621f),.018f,bronze);
       s.box(p+V(.355f*k,.932,.48),V(.057,.363,.056),bronze);
     }
     s.rod(p+V(-.355,1.15,-.34),p+V(-.355,1.71,-.34),.016,bronze);
     s.ball(p+V(-.355,1.71,-.34),V(.042),ruby);
   }else if(park){
      for(int j=0;j<6;j++){
       V q=p+V(.344f*signedf(id+j*3),0,.433f*signedf(id+j*5+24));
       float height=(.203f+.237f*randf(id+j+18))*(col==0&&row==3?.67f:1.f);
       s.rod(q,q+Y*height,.026f,bronze,6);
       s.ball(q+Y*height,V(.114,.16,.124),Ink(j%2?0x54a75a:0x249476,LEAF),10,7,false);
      }
      s.box(p+Y*.028f,V(.113,.056,1.001),bronze);
   }else{
     float height=(.38f+1.49f*sq(randf(id+38)))*(row>=3?.284f:1.f);
     if(col==0&&row<2)height*=.64f;
     float w=.77f-.13f*randf(id-17);
     s.cushion(Basis{p+Y*height*.5f},V(w,height,.84),min(.033f,height*.18f),id%4==0?Ink(0x836c76,PANE):id%2?blue:glass,1);
     for(float k:{-1.f,1.f}){
       s.box(p+V(k*(w*.5f-.024f),height*.5f,.421),V(.044f,height,.039f),bronze);
       s.box(p+V(k*(w*.5f+.007f),height*.5f,-.13f),V(.043f,height,.096f),bronze);
     }
     for(int j=0;j<int(height/.224f);j++){
       float y=.117f+j*.218f;
       s.box(p+Y*y,V(w+.03f,.051f,.869),slate);
       for(int i=-2;i<=2;i++)if(randf(i+j*15,id)>.38f){
          s.box(p+V(i*.116f,y,.443f),V(.055,.033,.022),j%3?light:aqua);
       }
     }
     s.box(p+Y*(height+.03f),V(w+.018f,.07f,.879),slate);
     if(id%3==0){
        s.tube(p+Y*(height+.057f),p+Y*(height+.17f),.201f,.211f,blue,16);
        s.tube(p+Y*(height+.176f),p+Y*(height+.212f),.222f,.162f,bronze,16);
        s.rod(p+Y*(height+.201f),p+Y*(height+.382f),.016f,bronze);
     }else{
        s.box(p+V(.174,height+.116f,.173),V(.226,.089,.249),blue);
        for(int l=-2;l<=2;l++)s.box(p+V(.174f+.037f*l,height+.164f,.173f),V(.019,.013,.223),slate);
        s.box(p+V(-.144,height+.094,-.223),V(.228,.077,.205),bronze);
     }
     if(row<=2&&id%2==0){
        s.box(p+V(.019,.074,.424f),V(.22,.164,.063),tarmac);
        s.box(p+V(.019,.163,.477f),V(.332,.048,.187),Ink(0xc05536,EDGE));
     }
   }
 }
 // A rounded centreline through the park. Distance along it drives both body and flashing route studs.
 vector<V> path;
 vector<float> distances;
 void route(){
   auto add=[&](float x,float z){
     V p=at(x,z);distances.push_back(path.empty()?0:distances.back()+len(V(p.x-path.back().x,0,p.z-path.back().z)));path.push_back(p);
   };
   add(-4.573,0);add(-2.141,0);
   auto turn=[&](float x,float z,float a,float b){
    for(int i=1;i<=18;i++){
      float theta=mix(a,b,i/18.f);add(x+.491f*cosf(theta),z+.491f*sinf(theta));
    }
   };
   turn(-2.141,.491,-pi/2,0);add(-1.65,1.109);turn(-1.159,1.109,pi,pi/2);
   for(int i=1;i<24;i++)add(-1.159+3.818*i/23,1.6);
   turn(2.659,1.109,pi/2,0);add(3.15,.491);turn(2.659,.491,0,-pi/2);add(2.395,0);
 }
 V locate(float d){
   if(d<0)return path[0]+X*d;
   for(int i=1;i<path.size();i++)if(distances[i]>=d)return mix(path[i-1],path[i],(d-distances[i-1])/(distances[i]-distances[i-1]));
   return path.back()-X*(d-distances.back());
 }
 void ambulance(Press&s){
   route();
   float d0=2.431f*ease(-14,39,f);
   float d=d0+(distances.back()-2.431f)*ease(49,146,f);
   float fast=max(0.f,f-46);
   for(int i=0;i<86;i++){
     float u=i*.132f;
     if(u<d)continue;
     if(f<22&&u<7.108f){
       V p=at(u-4.572f,0,.045f);
       s.rod(p,p+X*.096f,.023f,light*ease(22,16,f),7);
     }else if(f>50&&u<min(distances.back(),fast*.331f)){
       V p=locate(u)+Y*.039f,q=locate(u+.101f)+Y*.039f;
       s.rod(p,q,(i+int(f/3))%7==0?.041:.024,aqua,8);
     }
   }
   V p=locate(d),v=unit(locate(d+.166f)-locate(d-.166f));
   Basis b=Basis{p}.yaw(atan2f(-v.z,v.x)).roll(asinf(v.y));
   Ink paint(0xffeaca,WHITE),glass(0x113359,GLASS),tyre(0x0d1320,BASE);
   s.cushion(b.shift({0,.148,0}),V(.971,.136,.422),.037f,paint);
   s.cushion(b.shift({-.158,.35,0}),V(.642,.388,.439),.043,paint);
   s.cushion(b.shift({.271,.281,0}),V(.337,.259,.404),.038f,paint);
   s.cushion(b.shift({.249,.363,0}),V(.278,.183,.422),.032f,glass);
   s.box(b,{.249,.459,0},V(.289,.033,.442),paint);
   for(int k:{-1,1}){
    s.box(b,{-.158f,.38f,k*.226f},V(.18,.046,.019),ruby);
    s.box(b,{-.158f,.38f,k*.226f},V(.046,.18,.02),ruby);
    s.box(b,{-.111f,.236f,k*.218f},V(.713,.063,.014),stripe);
    s.box(b,{.47f,.189f,k*.131f},V(.051,.072,.107),light);
    for(float x:{-.324f,.316f}){
      V t=b.at(x,.098,.19*k);s.tube(t,t+b.z*(.061f*k),.098,.098,tyre,23);
      s.tube(t+b.z*.062f*k,t+b.z*.067f*k,.044,.044,white,17);
    }
    float flash=.56f+.43f*sinf(.81f*f+k*pi*.5f);
    s.cushion(b.shift({.073,.579,k*.126f}),V(.125,.073,.17),.022f,(k>0?Ink(0x40a9ff,GLOW):ruby)*(.78f+flash));
   }
   // Sliding door frame, running boards, mirrors, bumper, grille and glass divider.
   s.box(b,{.487,.131,0},V(.043,.061,.453),tyre);
   s.box(b,{-.473,.146,0},V(.043,.058,.452),tyre);
   s.box(b,{-.482,.339,0},V(.016,.343,.012),bronze);
   for(float k:{-1.f,1.f}){
     s.box(b,{-.482f,.403f,k*.102f},V(.017,.132,.151),glass);
     s.box(b,{-.483f,.272f,k*.109f},V(.018,.047,.213),stripe);
     s.box(b,{-.489f,.201f,k*.041f},V(.014,.024,.033),glass);
   }
   for(int i=-1;i<=1;i++)s.box(b,{.469f,.183f+.017f*i,0},V(.057,.013,.134),glass);
   s.box(b,{.394f,.399f,0},V(.031f,.099f,.023f),tyre);
   for(int k:{-1,1}){
      float z=k*.227f;
      for(float x:{-.391f,.054f})s.box(b,{x,.364f,z},V(.009,.274,.009),bronze);
      s.box(b,{-.339f,.311f,z},V(.052,.016,.018),glass);
      s.box(b,{.163f,.369f,z},V(.016,.165,.021),paint);
      s.box(b,{.331f,.322f,z},V(.047,.059,.061),tyre);
      s.box(b,{.194f,.238f,z},V(.168,.063,.022),blue);
      s.box(b,{-.451f,.265f,z},V(.031,.106,.023),ruby);
      s.box(b,{-.043f,.084f,z},V(.392,.029,.033),bronze);
      for(float x:{-.324f,.316f}){
          V p=b.at(x,.098f,k*.259f);
          s.tube(p,p+b.z*(k*.011f),.023,.023,tyre,13);
          s.tor(p,b.x,b.y,.068,.006,bronze,20,6);
      }
   }
   s.box(b,{-.158f,.552f,0},V(.261,.025,.074),ruby);s.box(b,{-.158f,.553f,0},V(.074,.026,.261),ruby);
 }
};
void take(int f,int w,int h){
 Roads city(f);Press s;Lens l(w,h);
 city.deck(s);for(int i=-4;i<=3;i++)for(int j=-1;j<=5;j++)city.block(s,i,j);
 for(int j=-8;j<=8;j++){
   if(j==0)continue;
   float x=j*1.17f,z=-7.74f-.327f*signedf(j);
   float height=.682f+1.31f*randf(j+15);
   s.box({x,height*.5f-.211f,z},V(.811,height+.42f,.875),glass);
   for(int k=0;k<int(height/.266f);k++)for(int i=-1;i<=1;i++){
     if(randf(j+k,i)>.34f)s.box({x+i*.214f,k*.266f+.033f,z+.449f},V(.091,.051,.053),light);
   }
 }
 city.ambulance(s);
 float wide=ease(2,43,f),land=ease(77,143,f);
 V at={-1.79f+2.06f*wide+2.086f*land,.371f+.344f*wide+1.126f*city.raised*(1-ease(63,85,f))+.619f*land,.109f+.789f*bell((f-105)/20.f)};
 l.view(at+V(1.27f-3.55f*wide+5.58f*land,5.73f+2.98f*wide-4.11f*land,10.17f-1.42f*land),at,7.936f+2.377f*wide-4.994f*land+.378f*bell((f-117)/11.f),.028f*(1-wide));
 l.light({-.39,1,.48},{0,0,0},17);
 auto shader=[&](Sample a){
   V p=a.p,c=a.base,n=a.n;
   float occ=1-.48f*a.ao;
   float gleam=pow4(1-a.nv);
   if(a.m==GLOW)return c*1.408f;
   if(a.m==RED)return c*(.926f+.255f*sat(a.nl)+.088f*n.y)+V(.06,.014,.009f);
   float lit=.289f+.275f*sat(n.y)+.46f*sat(a.nl)*a.sh;
   if(a.m==WHITE)lit+=.21f;
   if(a.m==RIVER){
     float fz=11.4f*p.z+noise(8*p.x,4*p.z)-f*.118f;
     return V(.013,.087,.176)+V(.05,.131,.163)*(.54f+.47f*sinf(fz))+V(.33,.221,.083)*bell((abs(p.x)-.97f)*5)*(.54f+.36f*sinf(fz));
   }
   if(a.m==PLEAT){
      float count=ease(.016f,.182f,fract((p.y+.804f)*3.31f));
      c=mix(V(1.05f,.583f,.161f),c,count);
      lit+=.124f+.119f*sat(p.y);c*=.57f+.85f*sat(.41f*n.x+1.22f*n.z+.255f);c+=V(.81,.242,.082)*(1-count);
   }
   if(a.m==LEAF)lit+=.22f;
   V env=V(.234,.458,.657)*(gleam*.32f+.478f*bell((a.ref.y-.32f)*7));
   if(a.m==PANE||a.m==GLASS)c+=env*.987f;
   if(a.m==EDGE)c+=env*.55f;
   if(a.m==ROAD){
      c+=V(.029,.139,.113)*ease(.38f,.03f,abs(p.z-1.6f))*city.gate;
      c+=V(.23,.033,.013)*bell((p.x-2.353f)*1.43f)*bell(p.z*4);
   }
   float fog=ease(1.84f,8.89f,a.d-l.cam.focus);
   return mix(c*(lit*occ)+V(.025,.042,.073),V(.065,.133,.193),.74f*fog);
 };
 l.shoot(s,shader,[](V v){return V(.031,.075,.141);});
 l.lensblur(l.cam.focus,21,1.049f,10);
 l.f.halo(.202,.57,.011);
 l.print(.62,.008,.834,1.149);
}
}
