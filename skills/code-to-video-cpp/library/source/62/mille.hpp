#pragma once
#include "kitchen.hpp"
namespace kitchen::mille {
constexpr float pitchH=24.f;
struct Cut{
 float f,stroke,blade,slip,part,sag,after;
 bool fused;
 Cut(float f,bool fused=false):f(f),fused(fused){
   stroke=S(1,86,f);
   blade=85-84*stroke+94*S(82,111,f);
   slip=S(58,104,f);part=S(41,101,f);
   sag=S(92,122,f)+.083f*g(f,121,4)-.036f*g(f,128,6);
   after=window(87,96,101,114,f);
 }
 float edge(float z)const{
   float q=z-12*sn(f*.17f)*window(3,18,72,94,f);
   return blade+(.135f*(1-stroke)+.04f)*q+11*sq(S(31,88,q));
 }
 float split(float y,float z)const{
   float level=85-84*stroke+(.135f*(1-stroke)+.04f)*z+11*sq(S(31,88,z));
   return S(y+1.6f,y-5,level);
 }
 V project(V p,float side,bool cream=false)const{
   float dx=abs(p.x),y=p.y,z=p.z;
   float broken=split(y,z);
   float d=abs(y-edge(z));
   p.x+=side*(broken*(1.92f+part*(side>0?7:4)));
   if(fused)return p;
   float layer=cream?0:S(46,48.5f,y);
   float bend=window(0,9,58,66,y);
   float crush=g(d,0,8)*g(dx,0,19);
   p.y-=4.13f*crush*bend;
   p.y+=g(dx,8,11)*broken*(1-S(89,128,f))*(1.43f+.61f*sn(.23f*z+y));
   if(side>0){
      float k=slip*layer;
      V origin={56,48,0};
      V local=p-origin;
      float tilt=-layer*(.031f*slip+.582f*sag+.043f*after);
      p=origin+euler(local,.052f*k,.066f*k,tilt);
      float reach=35*slip+3.6f*after;
      p+=V(reach,1.64f*sn(pi*slip)-reach*tanf(-tilt),12*slip)*layer;
      if(layer>.99f)p.y=max(p.y,21.27f+2*S(79,101,p.x));
   }else p.z-=2*part;
   return p;
 }
};
struct Pastry:Counter{
 Cut stage;
 V croissant=rgb(0xe29846),crumb=rgb(0xf9cd81),custard=rgb(0xffe19d),chocolate=rgb(0x4b261a);
 V stripe=rgb(0x24536c),ruby=rgb(0x9b0b22);
 Pastry(Lens&s):Counter(s),stage(s.f,s.control){}
 V laminate(int j,float side,float u,float v,float height,const Cut&t)const{
   float y=1.07f+pitchH*(j/12)+(j%12)*1.02f;
   float x=side*(54*u),z=34*(v*2-1);
   float r=noise(j,15),p=2.13f*j+side;
   float buckle=sin(.24f*x+.062f*z+p*.35f)*sin(.114f*z+.19f*y)+.39f*sn(.37f*z+p);
   float flake=fbm(.23f*x+.3f*j,.17f*z+4.7f*j);
   float cliff=1.5f*fnoise(.26f*z,p)+.67f*fnoise(.38f*z+p,.17f*y);
   float lip=1.1f*fbm(.32f*x,j*3.1f)+1.56f*(r-.5f);
   float loft=g(x,0,14)*t.split(y,z)*(1.9f*sn(.41f*z+3.4f*j+.17f*t.f))*g(y,t.edge(z)+4,15);
   x+=side*(cliff*sq(u)+.58f*flake*t.split(y,z)*sq(1-u));
   z+=lip*(2*v-1)+.68f*sn(y*.55f+.31f*x);
   y+=.55f*buckle+.28f*flake+loft+height*(.23f+.115f*r+.072f*sn(.64f*z+p));
   return t.project({x,y,z},side);
 }
 void layer(int j,float side){
   float roast=noise(j,32);
   V c=mix(croissant,crumb,.08f+.56f*roast);
   if(j%12==11||j%12==0)c=mix(c,rgb(0xb5531d),.68f);
   int count=(j%12==11?42:23);
   for(float h:{1.f,-1.f}){
     if(h<0&&j%12!=0&&j%12!=11)continue;
     s.grid(count,j%12==11?26:13,BUTTER,[&](float u,float v){
      V p=laminate(j,side,u,v,h,stage);
      return Point(p,c*(h>0?1:.78f),u*54+22*j,v*68);
     });
   }
   for(int i=0;i<4;i++){
     if(i==3&&side<0)continue;
     V edge=mix(c,crumb,.51f);
     if(i==2)edge=crumb;
     s.grid(43,3,FLAKE,[&](float u,float v){
        V p=laminate(j,side,i==0||i==3?u:i==1?1:0,i==0?1:i==3?0:u,2*v-1,stage);
        return Point(p,edge*(.61f+.41f*v),u*57+16*j,v*.78f+j*7);
     });
   }
 }
 void pastry(){
   for(float d:{-1.f,1.f}){
     if(s.control){
       for(int i=0;i<6;i++){
        s.grid(28,27,BUTTER,[&](float u,float v){
          V p=V(d*54*(i==0?0:i==1?1:u),i==2?61.f:i==3?0:v*61,34*(i<2?2*u-1:i<4?2*v-1:i==4?-1:1));
          return Point(stage.project(p,d),crumb,u*58,v*63);
        });
       }
     }else{
       for(int j=0;j<36;j++)layer(j,d);
       for(int k=0;k<2;k++)for(int j=0;j<5;j++)for(int r=0;r<4;r++){
        V p={d*(6+j*10.3f),18.65f+k*24,-25+r*16.7f};
        float w=noise(k,j,r);
        s.grid(22,12,CREAM,[&](float u,float v){
          float a=tau*u+v+.41f*w+2*p.x;
          float profile=.44f+.618f*sqrt(pos(sn(pi*v)))+.092f*cs(7*a+1.1f*v)+.023f*sn(12*a+.71f*w);
          float height=v*13.71f-6.76f;
          V q=p+V(6.37f*cs(a)*profile,height,9.68f*sn(a)*profile);
          float c=S(.03f,.36f,v)*S(1,.68f,v);
          if(k>0&&d>0){
           q.x+=stage.slip*sq(v)*3.42f;
           q.y-=1.75f*stage.sag*v;
          }
          return Point(stage.project(q,d,true),custard*(.79f+.21f*c),u*39+j*11,v*13);
        },true);
       }
     }
     // Fondant and feathered chocolate lines on the top sheet.
     s.grid(61,42,WAX,[&](float u,float v){
       float x=d*53.9f*u,z=(2*v-1)*33.9f;
       float y=61.79f+.29f*sn(.19f*x+.04f*z)+.13f*fbm(.42f*x,.23f*z);
       y-=.63f*S(.94f,1,u)+.47f*S(.91f,1,abs(2*v-1));
       return Point(stage.project({x,y,z},d),ivory,x,z);
     });
   }
 }
 void fruit(){
   V base={29,61.94f,-7};
   float tumble=S(105,136,f)+.044f*g(f,134,3);
   V pivot=base+Y*7.5f;
   auto berry=[&](V p){
     V q=pivot+roll(p-pivot,-tumble*1.89f)+V(14*tumble,1.2f*sn(pi*tumble),5*tumble);
     return stage.project(q,1);
   };
   for(int j=0;j<5;j++){
     int n=13-j;
     float r=8.3f-.21f*j*j;
     for(int k=0;k<n;k++){
       float a=tau*(k+.47f*(j%2))/n;
       V pos=base+V(r*cs(a),2.2f+j*3.02f+.67f*noise(j,k),r*sn(a));
       float red=.83f+.45f*noise(j,63,k);
       s.egg(berry(pos),{2.68f,2.81f,2.67f},rgb(0xc61933)*red,SEED,12,8);
     }
   }
   s.egg(berry(base+Y*7.1f),{7.9f,7.8f,7.9f},ruby*.72f,SEED,21,14);
   s.egg(berry(base+Y*14),{5,3,5},ruby,SEED,18,10);
   for(int j=0;j<3;j++){
     float angle=j*1.21f-1.57f;
     auto leaf=[&](float u,float v){
       float t=2*u-1;
       float r=(5.9f+.41f*cs(76*v))*sqrt(pos(sn(v*pi)));
       V p=yaw({t*r,3.3f*sn(pi*v)+v*(1.4f+4.2f*j)+1.13f*t*t+.24f*sn(v*52-4*abs(t)),v*(17+3*noise(j))},angle);
       return stage.project(base+V(-6,1.2f,7)+p,1);
     };
     s.grid(12,34,FIBRE,[&](float u,float v){
       V col=mix(rgb(0x3e7023),rgb(0x8eac31),.29f+.19f*sn(v*51-4*abs(u-.5f))+.33f*g(u,.5f,.06f));
       return Point(leaf(u,v),col,u*11,v*19);
     });
     s.tube(24,4,THREAD,rgb(0xbad055),[&](float v){return leaf(.5f,v)+Y*.18f;},.16f);
   }
 }
 void knife(){
  auto side=[&](float u,float v,float d){
    float z=-236+314*u+12*sn(f*.17f)*window(3,18,72,94,f);
    float h=35*(1-S(.895f,1.02f,u));
    float x=(.17f+1.41f*S(0,.14f,v)+.46f*v)*d;
    x+=.29f*sn(.14f*f)*S(5,18,f);
    return V(x,stage.edge(z)+h*v,z);
  };
  for(float d:{-1.f,1.f}){
    s.grid(87,21,STEEL,[&](float u,float v){
      return Point(side(u,v,d),steel,u*314,v*35);
    });
    for(int j=0;j<17;j++){
      float a=.94f-.025f*j;
      V p=side(a,.39f,d);
      s.egg(p,{.29f,6.1f,2.8f},steel,METAL,12,9);
    }
  }
  s.grid(79,3,METAL,[&](float u,float v){
    return Point(mix(side(u,1,-1),side(u,1,1),v),steel,u*314,v*4);
  });
  s.grid(5,18,STEEL,[&](float u,float v){return Point(mix(side(1,v,-1),side(1,v,1),u),steel,u*3,v*5);});
 }
 float cuffY(float x,float z)const{
   float t=(x-69)/95;
   float p=(z-23-4*t)/29;
   if(abs(p)>=1||t<0||t>1.15f)return -19;
   return -12+12*t+(31+2*sn(t*17))*sqrt(1-p*p);
 }
 float floorY(float x,float z)const{
   float r=sqrt(x*x+z*z);
   float plate=r<93?9.67f*S(.62f,.98f,r/93):-19.f;
   return max(plate,cuffY(x,z));
 }
 void cuff(){
    s.grid(61,72,CLOTH,[&](float u,float v){
      float a=tau*u;
      float x=69+109.25f*v,t=(x-69)/95;
      float z=23+4*t+29*cs(a);
      float y=-12+12*t+(31+2*sn(17*t))*sn(a);
      float border=window(.18f,.19f,.21f,.22f,v)+window(.233f,.241f,.249f,.253f,v);
      return Point({x,y,z},mix(ivory,stripe,sat(border)),u*180,v*109);
    },true);
    s.egg({69,-12,23},{4,31,29},ivory,CLOTH,28,14);
    V button={104,7,48};
    s.egg(button,{6.5f,6.5f,3.8f},brass,METAL,23,16);
    s.egg(button+Z*2,{4.6f,4.6f,2.1f},stripe,GEM,16,9);
 }
 void flecks(){
   if(s.control)return;
   for(int j=0;j<527;j++){
     float a=noise(j,31),b=noise(j,42),r=noise(j,19),w=noise(j,28);
     bool spill=j<362;
     int layer=spill?24+int(12*a):int(36*a);
     float h=1.07f+pitchH*(layer/12)+(layer%12)*1.02f;
     float start=59+19*b+32*r+8*w;
     if(!spill){
       float lo=0,hi=86;
       for(int k=0;k<9;k++){
         float z=(lo+hi)*.5f;
         if(Cut(z).edge(34)>h+.5f)lo=z;else hi=z;
       }
       start=hi+w*3;
     }
     if(f<start)continue;
     float d=j%4||spill?1:-1;
     V q=laminate(layer,d,spill?1:.17f*b,spill?.22f+.78f*b:1.f,1,Cut(start));
     float size=.34f+3.09f*high(w)+(spill?.52f:0);
     V speed=spill?V(.36f+1.72f*r,.82f+2.43f*a,.57f*randpm(j,72)+.23f):V(d*(.62f+1.2f*a),.52f+2.1f*b,1.6f+1.1f*r);
     float age=f-start,pitch=a*tau,roll=b*pi,spin=randpm(j,91)*.38f;
     float t=0;
     while(t<age){
       float dt=min(1.f,age-t);
       speed.y-=.391f*dt;speed.y=max(-4.21f,speed.y);
       q+=speed*dt;
       speed*=1-.022f*dt;
       float y=floorY(q.x,q.z)+.32f+.09f*size;
       if(q.y<y){q.y=y;speed.y=abs(speed.y)*.26f;speed.x*=.52f;speed.z*=.72f;spin*=.53f;pitch*=.49f;roll*=.48f;}
       pitch+=spin*dt;roll+=spin*.67f*dt;t+=dt;
     }
     V c=mix(crumb,croissant,noise(j,57));
     Frame ax=pose(q,b*7+sin(age*.093f)*spin,pitch,roll);
     s.grid(9,3,FLAKE,[&](float u,float v){
       float ang=tau*u;
       float s1=(.74f+.29f*sn(3*ang+11*a))*(.71f+.35f*cs(5*ang+2*w));
       V e=V(1.44f*cs(ang)*v*s1,.29f*v*v*(.62f+sn(ang*2)),sn(ang)*v);
       return Point(ax(e*size),c,u*size*7,v*size);
     },true);
   }
 }
 void studio(){
   plate({},93,ivory);
   s.grid(26,22,CLOTH,[&](float u,float v){
     V p={(u-.5f)*1040,-19,-301+544*v};
     return Point(p,rgb(0xe5e1db),p.x,p.z);
   });
   // Raised service plate on a turned pedestal.
   lathe({},102,26,ivory,BOWL,[](float v){return V(61-38*sqrt(pos(sn(v*pi))),-19*v);});
   hoop({0,-17.4f,0},48,.96f,brass,METAL);
   s.block({0,101,-277},{450,290,13},rgb(0x8ba5ac),WALL);
   for(int j=-5;j<6;j++){
     s.block({j*89.f,116,-260},{39,84,8},rgb(0xecf8ff),LAMP);
     s.block({j*89.f+39,157,-248},{6,267,8},stripe,ARCH);
   }
   for(int j=0;j<6;j++){
     float x=-161+44*randpm(j,41);
     V p={x,-19+11.f*j,-64};
     plate(p,73,ivory);
   }
   for(int j=0;j<4;j++){
     float x=173+23*randpm(j,61);
     V p={x,-19+11.f*j,-114};
     plate(p,73,ivory);
   }
   V p={-173,55,-72};
   lathe(p,49,31,ivory,BOWL,[](float t){return V(18+12*sqrt(t),t*44);});
   hoop(p+Y*44,30,.96f,brass,METAL);
 }
 V shade(Surface a,int x,int y){
   V p=a.p,n=a.n,v=a.view,d=unit(s.light.f.p-p);
   float l=dot(n,d),sh=s.visible(p,n,l);
   if(a.mat==LAMP)return V(1.42f,1.86f,1.93f)*(.72f+.33f*sat(p.y/111));
   if(a.mat==STEEL||a.mat==METAL){
    float scratch=fnoise(a.u*.097f,a.v*4.1f)+.3f*fnoise(a.u*.54f,a.v*17);
    V box=softbox(n,v,a.c,.064f,scratch);
    if(a.mat==STEEL){
      float cake=S(35,1,p.y-62)*S(101,54,abs(p.z));
      box+=V(.097f,.136f,.18f)*(.81f+.12f*scratch)+warm*((.141f+.092f*sn(p.y*.72f+.04f*a.u))*cake);
      box*=1+.23f*g(a.v,2.14f,1.1f);
    }
    return box*(.66f+.34f*sh);
   }
   if(a.mat==BUTTER||a.mat==FLAKE){
      float u=a.u,t=a.v;
      float flake=fbm(.87f*u,1.11f*t),bubble=fnoise(2.7f*u,2.52f*t);
      float porous=S(.28f,.71f,bubble+.17f*flake);
      float crust=fnoise(.094f*u,.134f*t);
      a.c=mix(a.c,rgb(0x944322),.28f*S(.08f,1,crust+.77f*flake));
      a.c*=1+.079f*flake-.31f*porous;
      a.n=unit(n+V(.12f*flake,.17f*bubble,.09f*crust));
      return s.shade(a,x,y,.35f,.23f,.047f)+albedo(a.c)*warm*(.157f+.074f*sat(n.y))*(.67f+.33f*sh);
   }
   if(a.mat==WAX){
     float h=a.u-.68f*sn(.62f*a.v);
     float feather=abs(frac((h+5.17f*sn(.299f*a.v)-1.83f*sn(.597f*a.v))/12)-.5f);
     a.c=mix(ivory,chocolate,S(.119f,.094f,feather));
     return s.shade(a,x,y,.72f,.14f,.19f);
   }
   if(a.mat==SEED){
     float detail=fbm(3.41f*a.u,3.36f*a.v);
     a.c*=1+.087f*detail;
     return s.shade(a,x,y,.74f,.26f,.071f)+V(.14f,.002f,.009f)*sat(-l);
   }
   if(a.mat==CLOTH)a.c*=.96f+.042f*fnoise(a.u*2.2f,a.v*1.92f)+.027f*sn(a.u*7)*sn(a.v*9);
   if(a.mat==CREAM){
     a.c*=1-.28f*S(.81f,.94f,fnoise(a.u*1.79f,a.v*1.62f));
     return s.shade(a,x,y,.83f,.23f,.067f)+V(.172f,.106f,.041f);
   }
   return s.shade(a,x,y,.61f,.16f,a.mat==BOWL?.14f:.036f);
 }
 void execute(){
    float t=S(0,143,f);
    V eye={104+79*t,139-51*t,319+53*t};
    V aim={-3+34*t,31-5*t,8};
    s.camera(eye,aim,65+3*t);
    s.focus=len(eye-aim)-13-26*stage.slip;
    s.aperture=95;s.maxdisc=24;s.keep=34;
    s.shadows(1232,{-213,321,51},{8,25,0},1.49f);
    s.bias=.142f;s.penumbra=5.3f;
    s.key={1.58f,1.42f,1.33f};s.sky={.32f,.36f,.39f};
    s.bounce={.141f,.078f,.058f};s.rim={.91f,.84f,.71f};s.rimDir=unit(V(.72f,.81f,-.51f));
    s.ao=.71f;
    studio();pastry();fruit();knife();cuff();flecks();
    s.shoot([&](Surface a,int x,int y){return shade(a,x,y);},[&](int,int){return V(.61f,.73f,.81f);});
    s.focusPull();
    s.exposure=.869f;s.bloom=.051f;s.contrast=1.142f;s.grain=1.03f;s.falloff=.37f;
    s.print();
 }
};
}
inline void milleShot(Lens&s){kitchen::mille::Pastry(s).execute();}
