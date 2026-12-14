#pragma once
#include "tools.hpp"
namespace studyA {
struct Surf: Film{
 V gold=rgb(0xffbd41),cobalt=rgb(0x144b73),saffron=rgb(0xfa6924),red=rgb(0xd90d49),slate=rgb(0x718298),ivory=rgb(0xffefc6);
 vector<V> refract;
 Surf(Stage&s):Film(s){}
 float lift(float f)const{return window(32,59,113,141,f);}
 float reach(float f)const{return window(0,24,33,55,f);}
 // Two full breaths and a weaker last push. The chest leads the skull,
 // which in turn leads the curl out along the trunk.
 float exertion(float f)const{
   return g(f,61,5.6f)+.96f*g(f,86,5.9f)+.71f*g(f,105,5.6f)
          -.62f*g(f,51,5.4f)-.61f*g(f,74,6.5f)-.42f*g(f,96,4.5f)-.35f*g(f,116,5);
 }
 float lean(float f)const{
   return .086f*exertion(f)+.052f*reach(f)-.027f*g(f,41,6);
 }
 V skull(float f)const{
    float k=exertion(f-1.3f);
    return V(66-31*reach(f)+103*lift(f)+25*k,255+28*lift(f)-18*reach(f)+5*sn(.132f*f)-18*k,12+7*sn(f*.137f));
 }
 Frame face(float f)const{
    return pose(skull(f),-.037f*sn(f*.124f),.043f*sn(f*.194f),.12f*exertion(f-1.7f)+.066f*reach(f)-.028f*lift(f));
 }
 float angle(float f,float v)const{
    float m=-2.53f+.81f*v+3.42f*v*v;
    m=mix(m,-2.32f-1.39f*v+.61f*v*v,reach(f));
    float k=exertion(f-1.9f-3.7f*v),a=exertion(f-5.5f);
    float whip=.116f*k*cs(pi*v)+.079f*sn(.23f*f-5.1f*v)*sn(pi*v);
    float raised=-2.48f-2.54f*smooth(v)+.349f*p4(v)+whip+.19f*a*p4(v);
    m=mix(m,raised,lift(f));
    m-=.77f*window(117,125,131,142,f);
    return m;
 }
 V segment(float f,float v)const{
    return pitch(xy(angle(f,v))*6.3f+Z*(.37f+.54f*sn(pi*v)),-.684f*g(f,12.05f,5.1f));
 }
 V joint(float f)const{return face(f)(-65,-7,45);}
 V nozzle(float f)const{
    V p=joint(f);for(int i=0;i<48;i++)p+=segment(f,(i+.5f)/48);return p;
 }
 float wave(float y,float z)const{
    float d=sqrt(sq(y-312)+sq(z-87));
    float rip=14*window(10,36,112,143,t)*sn(.082f*d-t*.44f)*bell(d/183);
    float ring=sqrt(sq(y-129)+sq(z-94));
    rip+=11*window(17,24,41,52,t)*sn(ring*.134f-.91f*t)*bell(ring/104);
    return -256-126*S(234,372,y)-58*S(54,-315,z)-103*lift(t)*S(168,366,y)+13*cs(.037f*y-t*.12f+z*.023f)+8*sn(.017f*z+.064f*y+t*.16f)+12*sn(z*.014f+t*.076f)+rip;
 }
 void palace(bool under){
   V brick=under?V(106,153,167):V(187,53,46),rose=under?V(159,199,191):V(253,143,69);
   if(!under){
     for(int j=0;j<10;j++){
       float z=278+j*67;
       box({0,-39-j*24.f,z},{2400,70,70},brick*.86f,ARCH);
       box({0,-5-j*24.f,z+29},{2400,8,18},rose,METAL);
     }
     for(int j=-3;j<=1;j++)for(int i=-5;i<6;i++){
       V p={i*152.f,-26,j*138.f+34};
       box(p,{151,52,137},brick*(.77f+.29f*noise(i,j)),FLOOR);
     }
   }
   for(int i=-5;i<=5;i++){
      Local l(s,under?pose({-787,-249,i*166.f},pi*.5f):pose({i*229.f,-107,-552}));
      float h=408+22*sn(i*1.27f);
      float L=under?166:229;
      profile({},Y*h,[&](float u){
        float r=cue(u,{{0,53},{.08f,42},{.32f,21},{.88f,16},{1,47}});return V(r,r);
      },rose,ARCH,21,27);
      for(float w:{.06f,.18f,.21f,.79f,.89f,.92f,.98f})rod(Y*w*h,Y*(w*h+6),w<.3f?46:37,under?rose:gold,ARCH,14);
      for(int j=0;j<9;j++){
         float a=j*tau/9;
         rod(xz(a)*27+Y*66,xz(a)*18+Y*(h-28),4,brick,ARCH,6);
      }
      box({0,h+35,0},{L,64,75},brick,ARCH);
      V o(L*.5f,h-101,-5);
      for(int q=0;q<7;q++){
         float a=q*pi/7,b=(q+1)*pi/7;
         V v=o+xy(a)*L*.43f,w=o+xy(b)*L*.43f;
         cord(v,v+xy(a)*23,w+xy(b)*23,w,15,15,rose,ARCH,8,7);
         beam((v+w)*.5f,(v+w)*.5f+Y*(h+22-(v+w).y*.5f),len(w-v)+5,30,brick,ARCH);
      }
      box({0,h+68,0},{L+10,17,108},rose,ARCH);
      for(int a=0;a<8;a++)box({(a-4)*L/8,h+91,0},{12,38,38},brick,ARCH);
      if(i%2==0&&i!=-2){
        pole(Y*(h+68),Y*(h+131),62,59,brick,ARCH,19);
        egg({0,h+130,0},{78,66,78},under?rose:gold,METAL,26,13);
        pole(Y*(h+176),Y*(h+250),11,1,rose,ARCH,10);
      }
   }
 }
 void water(){
   if(plain){
      s.grid(54,97,WAVE,[&](float u,float v){float z=-760+1350*v;return Point({-1030+806*u,6+3*sn(24*u+32*v+t*.14f),z},V(0,0,0),u*806,z);});
      return;
   }
   s.grid(194,162,WAVE,[&](float u,float v){
      float z=-998+1665*u;
      float y=-38+v*(505+59*sn(z*.014f-t*.093f)+19*cs(z*.029f+.09f*t));
      float lip=S(.81f,.99f,v),a=lip*2.41f;
      float x=wave(y,z)+lip*(56+21*sn(z*.016f-t*.18f));
      y+=33*sn(a)-47*lip*lip;
      return Point({x,y,z},V(lip,0,0),y,z);
   });
   for(int j=0;j<1180;j++){
     float z=-843+noise(j)*1410;
     float amount=frac(noise(j,2)+t*(.012f+.008f*noise(j,1)));
     float y=461+59*sn(z*.014f-t*.093f)+19*cs(z*.029f+.09f*t)-47;
     V p={wave(y,z)+56+21*sn(z*.016f-t*.18f)+49*amount+11*randpm(j,6),y+71*amount-195*sq(amount)+8*randpm(j,7),z};
     float size=(1-amount)*(.54f+6*noise(j,6));
     if(size>.46f)egg(p,{size,size*(1+amount),size},ivory,WATER,7,5);
   }
 }
 void trunk(){
   V pts[49];pts[0]=joint(t);
   for(int i=0;i<48;i++)pts[i+1]=pts[i]+segment(t,(i+.5f)/48);
   auto path=[&](float v){
     float d=v*48;int i=clamp(int(d),0,47);return mix(pts[i],pts[i+1],d-i);};
   auto width=[&](float v){
     return 15.5f+20*p4(1-v)+12*(1-v)+.87f*sn(39*pi*v+1.65f*sn(v*12))+3.8f*g(v,.977f,.024f)
            +2.25f*g(v,.1f+.074f*fmodf(t+2,14.f),.14f)*window(48,60,111,119,t)*sn(v*pi);
   };
   s.tube(152,31,SKIN,slate,path,width);
   for(int i=0;i<25;i++){
     float u=.12f+.83f*(i+.29f*sn(1.9f*i))/25;
     Frame ringPlane=alignY(path(u),segment(t,u));
     arc(path(u),ringPlane.x,ringPlane.z,width(u)-.69f,.92f,.05f+.46f*sn(i*1.7f),3.f+.51f*sn(i*2.3f),slate*.72f,SKIN,18,5);
   }
   V tip=pts[48],n=unit(pts[48]-pts[47]);
   rod(tip-n*6,tip,16.5f,slate,SKIN,25);
   Frame rim=alignY(tip,n);
   ring(tip,rim.x,rim.z,14.75f,2.75f,slate*1.18f,SKIN,27,8);
   for(int i:{-1,1})rod(tip+Z*i*5,tip+n*1.5f+Z*i*5,5,rgb(0x241e35),SKIN);
 }
 void elephant(){
   float up=lift(t),nod=sn(t*.13f);
   float action=exertion(t);
   V belly(252+66*up+20*action-15*reach(t),195+3*nod-8*action-6*reach(t),0);
   Frame torso=pose(belly,.043f*sn(.118f*t),.018f*nod,lean(t));
   egg(belly,{189,147,123},slate,SKIN,64,43,torso);
   for(int d:{-1,1})for(int i:{0,1}){
     float x=i?361:133;
     float shift=window(35+4*i+3*d,52+4*i+3*d,114+3*i+3*d,132+3*i+3*d,t);
     // Plant each foot while the chest and pelvis roll over it. The knee
     // takes up the lost height, and the gold anklets follow the lower leg.
     V hip=torso(i?101:-111,6,d*49);
     V a(x+(i?d:-d)*19+37*shift,16*sn(shift*pi),d*81);
     V knee=mix(a,hip,.57f)+X*((i?-1:1)*(13+17*action+8*sn(shift*pi)));
     auto bone=[&](float u){return cubic(a,a+V(-4,69,0),knee*1.37f-a*.18f-hip*.19f,hip,u);};
     auto width=[&](float u){return cue(u,{{0,42},{.035f,44},{.21f,36},{.39f,37},{.53f,42},{.69f,43},{.89f,54},{1,55}});};
     V hide=slate*(d>0?.93f:.61f);
     s.grid(39,46,SKIN,[&](float u,float v){
       float f=u*tau;
       float radius=width(v)*(1+.011f*sn(60*v+1.5f*sn(f*3)));
       return Point(bone(v)+V(radius*cs(f),0,1.068f*radius*sn(f)),hide,u*251,v*191);
     },true);
     egg(hip,{55,65,58.7f},hide,SKIN,27,16);
     for(int j=0;j<4;j++){
        V n=xz(pi*(.273f+.154f*j));
        egg(a+n*42+Y*10,{9,11,8},rgb(0xd5b59a),SKIN,12,8);
     }
     for(float u:{.16f,.24f}){
       V p=bone(u);
       ring(p,X,Z,width(u)+3,3.7f,gold,METAL);
     }
   }
   auto tail=[&](float u){
     return torso(158+99*u-68*u*u+24*exertion(t-u*6)*u,20+16*sn(t*.14f+u*3)*u-178*u*u,44*sn(t*.097f-u*2));
   };
   s.tube(24,12,SKIN,slate,tail,[](float u){return 9-6*u;});
   for(int j=0;j<11;j++){
     V p=tail(.98f);
     cord(p,p+V(0,-11,6),p+V(7*randpm(j),-31,11*randpm(j)),p+V(14*randpm(j),-50+6*noise(j),18*randpm(j)),2.5f,.51f,rgb(0x332636),HAIR,8,6);
   }
   // Embroidered howdah cloth, cut on the actual ellipsoid.
   auto blanket=[&](float u,float v){
      float x=-109+226*u;
      float a=v*3.96f-1.98f;
      float r=sqrt(pos(1-sq(x/219)))+.013f*sn(35*u+sn(4*v+t*.06f));
      return torso(x,153*r*cs(a),(131*r+31*S(1.04f,1.96f,abs(a)))*sn(a));
   };
   s.grid(81,68,CLOTH,[&](float u,float v){return Point(blanket(u,v),red,u,v);});
   for(float u:{.028f,.1f,.91f,.976f})s.tube(51,7,METAL,gold,[&](float v){return blanket(u,v);},3.f);
   for(int i=0;i<15;i++){
      V p=blanket((i+.5f)/15,1);V q=p+V(7*sn(i*.46f+t*.132f)-13*exertion(t-4-.24f*i),-20-6*sn(i*.88f),7);
      rod(p,q,1.9f,gold,METAL,7);
      pole(q,q-Y*13,3,7,saffron,CLOTH,9);
      bead(q,4.5f,gold,METAL);
   }
   trunk();
   Local turn(s,face(t));
   V head;
   egg(head,{103,102,103},slate,SKIN,57,36);
   for(int d:{-1,1}){
     auto ear=[&](float u,float v){
       float a=u*tau;
       float w=1+.12f*sn(a*3)+.03f*sn(11*a);
       float x=cs(a)*w*v,y=sn(a)*w*v;
       float flap=exertion(t-3-.9f*v);
       float depth=99+9*(1-v*v)+9*sn(a*4)*v*v+x*(13*sn(.163f*t)-3)+29*flap*v*v+52*S(-.37f,.32f,x)+18*S(0,-.81f,y);
       // The thin anterior rim rolls over the cheek, clear of the forehead.
       depth=.5f*(depth+106+sqrt(sq(depth-106)+49));
       return head+V(61+76*x+13*y-18*flap*sq(v),7+97*y+11*x+13*flap*sq(v),d*depth);
     };
     s.grid(61,18,STRIPE,[&](float u,float v){
       return Point(ear(u,v),mix(rgb(0xc28079),slate,S(.34f,.86f,v)),u*350,v*113);
     },true);
     s.tube(65,9,SKIN,slate,[&](float u){return ear(u,1);},4.1f);
     V eye=head+V(-61,16,d*74);
     float blink=1-.97f*(g(t,31,2)+g(t,62,1.8f)+g(t,111,2));
     egg(eye,{19,15*blink,12},rgb(0xf3d9be),EYE,22,14);
     egg(eye+V(-7,1+up*5,d*7),{11,13*blink,9},rgb(0x2c1728),EYE,21,13);
     bead(eye+V(-11,6+up*4,d*15),3.5f*blink,V(369,331,246),GLINT);
     cord(eye+V(-19,2,6*d),eye+V(-9,21,12*d),eye+V(4,27,14*d),eye+V(21,13,8*d),5,2.5f,slate*.58f,SKIN);
     V base=head+V(-58,-47,d*55);
     auto tusk=[&](float u){
        return cubic(base,base+V(-36,-38,d*39),base+V(-91,-27,d*57),base+V(-118,5+24*up,d*62),u);
     };
     s.tube(38,18,CREAM,ivory,tusk,[](float u){return .75f+16.25f*powf(1-u,.82f);});
     for(float a:{.127f,.209f}){
       Frame band=alignY(tusk(a),tusk(a+.01f)-tusk(a-.01f));
       ring(band.p,band.x,band.z,16.9f-11*a,2.6f,gold,METAL,21,8);
     }
   }
   // Temple cap and forehead chain.
   auto cap=[&](float u,float v){
      float a=(u-.5f)*pi*1.62f,w=.05f+v*(.89f+.28f*p4(cs(a)));
      return head+V(-107*cs(a)*sn(w),108*cs(w),108*sn(a)*sn(w));
   };
   s.grid(48,24,CLOTH,[&](float u,float v){return Point(cap(u,v),cobalt,u,v);});
   for(float v:{.58f,.72f,1.f})s.tube(53,7,METAL,gold,[&](float u){return cap(u,v);},3.3f);
   for(int j=0;j<19;j++){
      V p=cap(j/18.f,1);
      bead(p-Y*6,5,gold,METAL,10);
      bead(p-Y*14,6,j%2?cobalt:saffron,GEM);
   }
   V p=head+Y*109;
   egg(p,{29,13,28},gold,METAL);
   for(int k=0;k<9;k++)egg(p+xz(k*tau/9)*18+Y*9,{11,13,11},saffron,CLOTH);
 }
 // Each bead has immutable launch conditions, including the moving nozzle.
 // Only the first few frames form a connected surface.
 struct Parcel{V p,v,inertia;};
 float pressure(float b)const{
    return window(55,59,109,114,b)*(.76f+.22f*exertion(b-.8f)+.045f*sn(b*1.04f));
 }
 Parcel launch(float b)const{
    float speed=9.61f+.95f*exertion(b-.5f)+.16f*sn(.63f*b);
    V hand=nozzle(b+.5f)-nozzle(b-.5f);
    return {nozzle(b),unit(segment(b,1))*speed,V(clamp(hand.x,-6.f,6.f)*.83f,hand.y*.42f,hand.z*.66f)};
 }
 V path(Parcel drop,float age)const{
    float u=plain?0:pos(age-3);
    V p=drop.p+drop.v*age+drop.inertia*(age/(1+.126f*age))+V(-.624f*u*u,-.226f*age*age+.042f*u*u,0);
    if(!plain)p.y-=.00196f*sq(pos(-p.x-237));
    return p;
 }
 // A swollen base, asymmetric transverse section and an attenuated tail.
 void spout(){
   const float limit=13.4f;
   float a=max(0.f,t-114),b=min(limit,t-55);
   if(b<=a)return;
   V line[81],axes[81];float sizes[81];
   for(int j=0;j<=80;j++){
     float age=mix(a,b,j/80.f),h=t-age,k=pressure(h);
     auto drop=launch(h);
     line[j]=path(drop,age);
     float wavelet=sn(h*2.1f)+.57f*sn(h*4.79f);
     float ripple=window(0,6,10,limit,age);
     line[j]+=V(.91f*sn(2.1f*h),.81f*sn(1.71f*h),1.56f*sn(1.73f*h))*ripple;
     sizes[j]=(8.74f+2.6f*k+(1.39f*wavelet)*ripple)*sqrt(k)*S(limit,1.6f,age);
     if(j==0&&a==0)line[0]-=unit(drop.v)*1.1f;
   }
   for(int j=0;j<=80;j++)axes[j]=unit(cross(Z,line[min(j+1,80)]-line[max(j-1,0)]));
   s.grid(23,80,GLASS,[&](float u,float v){
      int j=int(v*80+.5f);
      float phi=tau*u,age=mix(a,b,v);
      float r=sizes[j]*(1+.113f*cs(3*phi+.7f*(age-t))+.062f*sn(5*phi+.95f*(age-t)));
      return Point(line[j]+(axes[j]*cs(phi)+Z*sn(phi))*r,{r,.72f,0},age,u);
   },true);
 }
 void pearl(V p,V velocity,float radius,float stretch,float seed){
    if(radius<.26f)return;
    Frame ax=alignY(p,velocity);
    float l=radius*stretch;
    V glass(radius,seed,1);
    if(radius<2.15f){egg(p,{radius,l,radius},glass,GLASS,7,5,ax);return;}
    int n=radius>4?13:9;
    s.grid(n,n-1,GLASS,[&](float u,float v){
       float a=tau*u,b=pi*(v-.5f),k=sn(b);
       float r=cs(b)*radius*(1+.255f*k+.082f*sn(3*a+4*k+6*seed)*cs(b));
       float tail=.29f*sq(pos(-k));
       return Point(ax(r*sn(a),l*(k-tail),r*cs(a)),glass,v,u);
    },true);
 }
 void shower(){
   // Separate cohorts of liquid tongues, daughters torn from them and fine mist.
   int step=plain?61:36;
   Parcel samples[241];
   for(int i=0;i<=240;i++)samples[i]=launch(55+i*.25f);
   auto interpolate=[&](float b){
      float h=4*(b-55);
      int i=clamp(int(h),0,239);
      auto a=samples[i],z=samples[i+1];
      return Parcel{mix(a.p,z.p,h-i),mix(a.v,z.v,h-i),mix(a.inertia,z.inertia,h-i)};
   };
   for(int i=max(55,int(t)-step);i<=min(113,int(t));i++)for(int j=0;j<31;j++){
     int id=i*173+j;
     float b=i+(j<3?(j+.16f+.66f*noise(id,2))/3:noise(id,2)),age=t-b;
     float k=pressure(b);
     if(age<.15f||k<=0)continue;
     Parcel drop=interpolate(b);
     bool tongue=j<3,fine=j>=12;
     float seed=noise(id,15),shard=noise(id,22);
     float scatter=tongue?.22f:(fine?1.94f:.93f);
     float r0=tongue?4.6f+3.78f*seed:(fine?.52f+1.71f*sq(seed):1.58f+2.16f*seed);
     float splay=scatter*(.47f+.66f*shard);
     drop.v+=V(randpm(id,3),randpm(id,4),randpm(id,5))*splay;
     drop.p+=V(randpm(id,6)*6.1f,0,randpm(id,7)*6.1f);
     V p=path(drop,age);
     float fade=plain?S(61,48,age):S(36,28,age);
     float grow=tongue?S(3.2f,7.9f,age):S(.4f,3.8f,age);
     float r=r0*grow*fade*sqrt(k);
     if(r<.26f)continue;
     V vel=path(drop,age+.25f)-path(drop,age-.25f);
     float stretch=1+.57f*seed+.28f*sat(len(vel)*.09f);
     // At the vertical sea the same water fans out into a low return splash.
     if(!plain&&p.x<-272){
        float x=wave(p.y,p.z),hit=x-p.x;
        if(hit>0){
           float flight=hit/31;
           p.x=x+flight*(3.5f+10*shard);
           p.y+=flight*(randpm(id,24)*14-1.32f*flight)+.0022f*hit*hit;
           p.z+=flight*randpm(id,13)*11;
           vel=mix(vel,V(4+8*shard,randpm(id,24)*14-2.64f*flight,randpm(id,13)*11),S(0,2,flight));
           r*=S(5.7f,0,flight);
        }
     }
     float split=tongue?S(9+6*shard,21+5*shard,age):0;
     pearl(p,vel,r*(1-.57f*split),stretch+.27f*sn(1.2f*age+id),seed);
     if(split>0){
        for(int ch=0;ch<3;ch++){
          V dir(randpm(id,ch+27),randpm(id,ch+33),randpm(id,ch+51));
          V q=p+dir*((3+18*shard)*split)+vel*randpm(id,ch+75)*split;
          pearl(q,vel+dir*1.4f,r*sqrt(split)*(.26f+.21f*noise(id,ch+91)),1.22f+.49f*shard,shard);
        }
     }
   }
 }
 // The curved interface samples the rendered scene behind it. The opposite
 // sides of a drop pick up cool skylight and a sharper transmitted highlight.
 V glass(Surface q,int x,int y)const{
    V n=q.n,v=q.view;
    float mu=sat(dot(n,v)),edge=1-mu;
    float size=q.c.x,tint=q.c.y;
    float displacement=s.w/1024.f*(6+2.17f*size)*(.58f+.42f*mu);
    int sx=clamp(int(x*.5f-dot(n,s.cam.f.x)*displacement),0,s.w-1);
    int sy=clamp(int(y*.5f+dot(n,s.cam.f.y)*displacement),0,s.h-1);
    V scene=refract[sx+sy*s.w];
    float trans=.14f+.26f*tint+.18f*edge;
    float top=.5f+.5f*n.y;
    V clear=V(2,82,135)+V(15,72,60)*top;
    V c=clear+scene*V(.31f,.53f,.52f)*trans;
    c+=V(87,90,87)*sq(edge)+V(47,48,46)*p4(edge);
    float glint=pos(dot(n,unit(v+V(.22f,.84f,.52f))));
    float caustic=pos(dot(n,unit(v+V(-.34f,-1.8f,-.25f))));
    c+=V(309,288,231)*(.56f+.6f*tint)*p32(glint)+V(84,112,108)*p16(caustic);
    return mix(c,scene,.043f+.074f*(1-tint));
 }
 void sip(){
    // The crown of water closes on the exact place where the nose enters.
    V p=joint(t);
    float contact=window(17,23,38,45,t);
    for(int i=0;i<48;i++){
       V n=p+segment(t,(i+.5f)/48);
       if(n.x<=wave(n.y,n.z)){
          for(int j=0;j<12;j++){
             V m=(p+n)*.5f;
             if(m.x>wave(m.y,m.z))p=m;else n=m;
          }
          break;
       }
       p=n;
    }
    if(contact>0)for(int j=0;j<169;j++){
       float a=noise(j,87)*tau;
       float dt=frac(noise(j,13)+t*(.058f+.062f*noise(j)));
       float length=20+dt*(18+35*noise(j,72));
       V n(0,cs(a),sn(a)),q=p+n*length;
       q.x=wave(q.y,q.z)+dt*(1-dt)*(34+82*noise(j,4));
       float size=contact*(1-dt)*(2+4.4f*noise(j,25));
       pearl(q,n+X*(2-4*dt),size,1.42f,noise(j,83));
    }
    // A few drops follow the tip out of the wave, then fall away.
    for(int j=0;j<91;j++){
       float b=39+10*noise(j,30),dt=t-b;
       if(dt<0||dt>14)continue;
       V v=(nozzle(b+.26f)-nozzle(b-.26f))*.67f;
       v+=V(randpm(j,64)*2,-2+2*randpm(j,61),randpm(j,37)*3);
       V q=nozzle(b)+v*dt-Y*.39f*dt*dt+Z*(15*randpm(j,7));
       pearl(q,v-Y*.78f*dt,(1+3.5f*noise(j,2))*S(14,7,dt),1.38f,noise(j,39));
    }
 }
 void fountain(){
    if(t<17||(plain&&t<=55))return;
    s.verts.clear();s.tri.clear();
    if(!plain&&t<64)sip();
    if(t>55){spout();shower();}
    if(s.tri.empty())return;
    refract=s.color;
    s.raster<false>();
    int left=s.w,top=s.h,right=0,bottom=0;
    for(V p:s.pro){
       left=min(left,int(p.x*.5f)-1);right=max(right,int(p.x*.5f)+2);
       top=min(top,int(p.y*.5f)-1);bottom=max(bottom,int(p.y*.5f)+2);
    }
    for(int y=max(0,top);y<min(bottom,s.h);y++)for(int x=max(0,left);x<min(right,s.w);x++){
       int k=y*s.w+x;
       V c;
       float dep=s.z[k];
       for(int j=0;j<2;j++)for(int i=0;i<2;i++){
          int xx=2*x+i,yy=2*y+j;
          Hit h=s.hits[xx+s.W*yy];
          if(h.t>=0&&h.depth>s.z[k]){
            c+=glass(s.surface(h),xx,yy);
            dep=max(dep,h.depth);
          }else c+=refract[k];
       }
       s.color[k]=c*.25f;s.z[k]=dep;
    }
 }
 V shade(Surface a,int x,int y){
   V p=a.p,n=a.n;
   if(a.mat==WAVE){
      float q=a.c.x;
      int i=clamp(x/2+int(14*n.z),0,s.w-1),j=clamp(y/2+int(13*n.y),0,s.h-1);
      float foam=fbm(.018f*a.u-t*.032f,.021f*a.v);
      float point=pos(dot(n,a.view));
      float rib=abs(sn(.076f*a.u+sn(.031f*a.v+t*.11f)+foam));
      V c=mix(V(6,96,127),V(33,217,203),.41f+.24f*foam+.26f*point);
      c+=refract[i+j*s.w]*V(.11f,.29f,.31f);
      c+=V(88,84,36)*(S(.79f,.99f,rib)*.49f+q*.81f);
      c+=V(118,108,76)*(p4(1-point)+S(.36f,.88f,q+.21f*foam));
      return c;
   }
   if(a.mat==WATER)return a.c*(.66f+.57f*pos(n.y)+.59f*sq(1-dot(n,a.view)))+V(7,27,38);
   if(a.mat==CLOTH){
      float u=a.u,v=a.v;
      if(u<1.001f&&v<1.001f){
        float k=tile(u*6)+tile(v*12);
        a.c=mix(a.c,cobalt,S(.13f,.22f,k)*S(.49f,.43f,k));
        if(k<.126f||k>.78f||tile(v*12)>.463f)a.c=gold;
      }
   }
   if(a.mat==SKIN||a.mat==STRIPE){
      float wrinkle=fb(a.u*.109f,a.v*.42f)+fb(a.u*.23f,a.v*.076f);
      a.c*=1+.084f*wrinkle+.04f*sn(a.v*.69f+wrinkle*3);
   }
   if(a.mat==FLOOR||a.mat==ARCH)a.c*=1+.082f*fb(p.x*.06f,p.z*.09f)+.093f*fb(p.x*.32f,p.y*.17f);
   if(a.mat==GLINT)return a.c;
   V c=light(a,V(.39f,.35f,.46f),V(1.06f,.86f,.64f),V(.21f,.38f,.43f),V(1.07f,.74f,.34f),2.4f);
   if(a.mat==STRIPE)c=c*.80f+a.c*V(.29f,.25f,.24f);
   c+=V(8,62,72)*pos(-n.x)*S(242,-190,p.x);
   if(a.mat==FLOOR){
     c*=1-.35f*bell((p.x-236)/230)*bell(p.z/122);
   }
   return c*contact(x,y,16);
 }
 void print(){
   float look=window(32,59,127,148,t);
   s.cam=View(s.W,s.H,{215-142*t/143,249+102*look,1324-78*t/143},{42-17*look,209+44*look,0},1.155f-.152f*look);
   palace(true);
   expose([](Surface a,int,int){return a.c*(.41f+.59f*pos(a.n.x));},[](V){return V(22,81,89);});
   refract=std::move(s.color);s.verts.clear();s.tri.clear();
   s.shadows(1200,{626,1291,603},{92,183,0},1.26f);
   palace(false);water();elephant();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[](V r){return mix(V(248,151,83),V(220,79,101),S(0,.33f,r.y));});
   fountain();
   soft(1588,1930,.0033f,.77f);
   finish(.21f,.017f,.23f,2.4f);
 }
};
inline void run(Stage&s){Surf(s).print();}
}
