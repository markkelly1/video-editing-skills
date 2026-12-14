// A miniature operetta assembled in optical sections.
#pragma once
namespace confocal{
enum {VELVET,WOOL,SKIN,BRASS,LAMP,BLACK,EYE,TEETH,BOARD};
Ink grape(0x783693,VELVET),deep(0x341240,VELVET),silk(0xe3598f,VELVET),rim(0xffbc6a,BRASS),foot(0xffe1a0,LAMP),fur(0xfbe6ff,SKIN),pink(0xff86a6,SKIN),suit(0x4352a1,WOOL),ink(0x11132d,BLACK),mint(0x4ce2c0,WOOL);
void star(Press&s,Basis b,float r,Ink c){
 for(int j=0;j<10;j++){
  auto k=[&](int i){return b.at(xy(pi*.5f+pi*.2f*i)*r*(i%2?.47f:1));};
  s.tri(b.p+b.z*(.21f*r),k(j),k(j+1),c);s.tri(b.p-b.z*(.13f*r),k(j+1),k(j),c);
 }
}
void playhouse(Press&s,float f){
 // Powdered velvet with real radial folds and hanging scallops.
 s.box({0,1.28,-2.31},{14,8,.23},Ink(0x23133e,BOARD));
 for(float k:{-1.f,1.f}){
   s.patch(103,28,grape,[&](float t,float v){
    float w=sinf(v*pi-.552f),fold=sinf(t*41.1f+.43f*v);
    return V(k*(1.37f+1.18f*w*w+2.41f*t+.115f*fold),4.17f*(1-v)+.098f*cosf(t*41),-1.69f+.52f*v+.216f*fold+.29f*t);
   });
   s.cord({k*2.37f,1.45f,-1.31f},{k*3.11f,1.14f,-.94f},{k*3.52f,1.262f,-.83f},{k*4.32f,1.69f,-.77f},.063,.071,rim,32,9,Z);
   for(int j=0;j<3;j++){
     Basis pillar={{k*(2.97f+.367f*j),0,1.31f-.473f*j}};
     s.lathe(pillar,rim,{{0,.231},{.122,.234},{.169,.191},{.174,.155},{.273,.145},{.28,.167},{.351,.171},{.404,.113},{3.26,.112},{3.31,.166},{3.416,.157},{3.46,.216},{3.53,.217}},25);
     for(int i=0;i<9;i++){
        V a=xz(i*tau/9)*.109f;
        s.rod(pillar.p+a+Y*.421,pillar.p+a+Y*3.255,.017,grape,6,false);
     }
     for(int i=0;i<4;i++)s.tor(pillar.at(0,3.34f+.053f*i),X,Z,.183f+.016f*i,.016f,silk,22,6);
   }
 }
 for(int i=-1;i<=1;i++){
   V p={i*2.11f,3.95f,.63f};
   s.patch(64,15,grape,[&](float u,float t){
     float v=sin(pi*u);return p+V((u-.5f)*2.36f,-.83f*v+.81f*t+.026f*sin(50*u),.216f*v+.085f*sin(t*24+1.2f*u));
   });
   for(int j=0;j<23;j++){
    float u=(j+.5f)/23,v=sin(pi*u);
    V a=p+V((u-.5f)*2.36f,-.829f*v,.21f*v+.032f);
    s.rod(a,a-Y*.089,.018f,rim,7);s.ball(a-Y*.111,V(.037,.061,.037),rim,10,6);
   }
 }
 for(int j=0;j<13;j++){
   float x=(j-6)*.382f,y=2.617f+.498f*signedf(j+322);
   V p={x,y,-2.026f};s.rod(p,p+Y*2,.006,rim,6);
   star(s,Basis{p}.roll(f*.007f+j*.59f),.075f+.084f*randf(j+82),j%2?rim:mint);
 }
 float lid=1.55f*(ease(90,104,f)-ease(114,129,f));
 for(int i=0;i<24;i++){
    float x=(i-11.5f)*.339f;
    for(int j=0;j<3;j++){
      float z=j==0?-1.53f:j==1?-.054f:1.497f;
      if(j==1&&abs(x)<1.32f)continue;
      s.box({x,-.091f,z},V(.335,.18,j==0?1.494f:j==1?1.46f:1.627f),Ink(i%2?0x49447a:0x504183,BOARD));
    }
 }
 // Two trussed trap leaves swing down about fixed outer bearings.
 for(float side:{-1.f,1.f}){
    Basis b=Basis{{1.35f*side,0,-.052f}}.roll(side*lid);
    s.box(b,{-side*.669f,-.063f,0},V(1.337,.126,1.46),deep);
    for(int j=0;j<11;j++){
      s.box(b,V(-side*(.015f+j*.131f),.004f,0),V(.008,.009,1.443),grape);
    }
    s.ring(b.at(-side*1.349f,.013f),b.x*side,b.z,.45,.48,pi/2,pi*1.5f,.022,rim,39);
 }
 s.box({0,-.299,2.26},{8.15,.58,.216},deep);
 for(float y:{-.095f,-.381f,-.532f})s.rod({-4.1f,y,2.395f},{4.1f,y,2.395f},.029,rim,12);
 for(int i=-11;i<=11;i++){
   float x=i*.339f;
   s.ball({x,-.236f,2.39f},V(.052f),foot,12,7);
   s.tor({x,-.236f,2.404f},X,Y,.076f,.014f,rim,20,6);
 }
}
V magician(Press&s,float f){
 V grip;
 float up=ease(42,69,f),wave=ease(52,74,f),surprise=ease(84,94,f);
 float fall=step(92,110,f),down=3.79f*fall*fall;
 float pose=.125f*sinf(.108f*f)-.19f*surprise+.27f*ease(100,108,f);
 Basis b=Basis{{.053f*sinf(.125f*f),-down,.0f}}.yaw(-.18f+.165f*sinf(f*.086f));
 auto oval=[&](Basis a,V r,Ink m,int n=26){s.oval(a.p,a.x*r.x,a.y*r.y,a.z*r.z,m,n,n*2/3);};
 for(float k:{-1.f,1.f}){
   Basis shoe=b.shift({.184f*k,.113f,.082f}).yaw(.241f*k);
   oval(shoe,{.163,.114,.259},ink);
   oval(shoe.shift({0,.073f,.019f}),{.128,.068,.107},rim);
   s.tube(b.at(.16*k,.148,0),b.at(.126*k,.537,0),.109,.121,suit,25);
 }
 // Curved coat, waistcoat, lapels and a scalloped tail.
 Basis body=b.shift({0,.391,0}).roll(pose);
 s.lathe(body,suit,{{0,.212},{.089,.311},{.188,.316},{.333,.271},{.491,.277},{.719,.313},{.788,.229},{.824,.171}},44);
 oval(body.shift({0,.503,.191}),V(.19,.27,.129),fur);
 for(float side:{-1.f,1.f}){
   s.patch(25,15,suit,[&](float t,float u){
     return body.at(side*(.034f+.273f*t+.092f*u),.416f-.618f*u+.201f*t,-.257f+.061f*t-.19f*u);
   });
   s.tri(body.at(side*.282,.706,.158),body.at(side*.084,.735,.317),body.at(side*.107,.316,.29),mint);
   oval(body.shift({.112f*side,.772f,.289f}).roll(.296f*side),V(.144,.088,.064),silk);
 }
 oval(body.shift({0,.775,.349}),V(.066),rim);
 for(int i=0;i<3;i++)oval(body.shift({0,.31f+.114f*i,.321f}),V(.026f),rim,14);
 Basis head=body.shift({0,1.157f,.036f}).yaw(-.08f+.29f*wave-.44f*surprise).roll(.14f-.178f*up);
 oval(head,V(.417,.402,.359),fur,44);
 float blinking=1-.922f*(window(45,47,48,50,f)+window(75,76,77,79,f));
 for(float side:{-1.f,1.f}){
   Basis ear=head.shift({.225f*side,.226f,0}).roll(-side*(.37f+.079f*sinf(.21f*f+side)-.156f*surprise)).pitch(.08f);
   s.sweep(28,24,fur,[&](float t){return ear.at(.053f*sinf(pi*t)*side,.984f*t,-.07f*sq(t));},[&](float t){return V(.152,.082,.01)*(.074f+.926f*powf(max(0.f,sinf(pi*t)),.59f));},ear.z);
   oval(ear.shift({.043f*side,.55f,.031f}),V(.092,.343,.041),pink);
   Basis cheek=head.shift({.145f*side,.055f,.31f}).yaw(.315f*side);
   oval(cheek,{.074f,(.106f+.027f*surprise)*blinking,.038f},ink,30);
   if(blinking>.27f){
     oval(cheek.shift({-.013f,.014f,.031f}),{.044f,.066f*blinking,.021f},Ink(0x1b2654,EYE));
     oval(cheek.shift({-.029f,.044f,.049f}),V(.019f*blinking),foot,18);
   }
   s.cord(cheek.at(side*-.072,.146+surprise*.044,-.036),cheek.at(0,.217+surprise*.024,-.065),cheek.at(side*.083,.178,-.052),cheek.at(side*.104,.136,-.075),.018,.009,ink,14,7);
   oval(head.shift({.115f*side,-.103f,.306f}),V(.163,.122,.111),fur);
   for(int j=-1;j<=1;j++){
    s.cord(head.at(.183*side,-.108,.387),head.at(.32*side,-.118+.047*j,.41),head.at(.41*side,-.136+.082*j,.389),head.at(.54*side,-.12+.117*j,.321),.007,.0035,rim,14,6);
   }
 }
 oval(head.shift({0,-.051,.427}),V(.077,.055,.053),silk);
 oval(head.shift({0,-.216f,.272f}),V(.062f,.046f+.052f*surprise,.051f),ink);
 for(float k:{-1.f,1.f})s.box(head,{k*.026f,-.197f,.321f},V(.047,.073,.021),Ink(0xfffbdb,TEETH));
 // Elbows solved from the desired hand position and two fixed lengths.
 for(float k:{-1.f,1.f}){
   V shoulder=body.at(k*.249f,.637f,0);
   V delta=body.dir(V(k*(.45f+.13f*wave),-.288f+.626f*wave*(k==1?1:.44f)+.149f*surprise,.207f));
   delta=unit(delta)*min(.721f,len(delta));
   V hand=shoulder+delta;
   if(k<0)grip=hand;
   V elbow=(shoulder+hand)*.5f+unit(cross(unit(delta),body.z))*k*sqrtf(max(.0001f,.375f*.375f-len2(delta)*.25f));
   s.sweep(25,16,suit,[&](float u){return bez(shoulder,elbow,elbow,hand,u);},[](float t){return V(.101f-.033f*t+.034f*bell((t-.86f)/.106f));},b.z);
   s.tube(mix(elbow,hand,.83f),hand,.087,.09,fur,25);
   oval(Basis{hand},V(.114f,.115f,.103f),fur);
   oval(Basis{hand+Z*.057f+Y*.058f-X*k*.046f},V(.079f,.061f,.059f),fur,17);
   if(k>0){
     V dir=unit(V(.51f-.71f*wave+.37f*sinf(f*.31f),.833f,.33f));
     s.rod(hand-dir*.239f,hand+dir*.623f,.033,ink,18);
     s.rod(hand+dir*.624f,hand+dir*.729f,.037,foot,18);
     star(s,Basis{hand+dir*.764f}.roll(f*.127f),.087f+.072f*window(80,87,89,98,f),foot);
   }
 }
 return grip;
}
// The prop lags the falling artist, misses the closing doors and lands on the rosette.
void hat(Press&s,float f,V grip){
 float carry=max(0.f,f-92),air=min(1.f,carry/30.f),settle=max(0.f,f-122);
 if(carry>0){Press frozen;grip=magician(frozen,92);}
 float angle=-.103f+.082f*sinf(min(f,92.f)*.154f);
 float roll=angle*(1-air)+.29f*sinf(air*pi)+.22f*expf(-.14f*settle)*sinf(.41f*settle);
 V start=grip+Y*.081f,end={.03f,0,1.229f};
 V p=mix(start,end,air);
 p.y+=.317f*abs(sinf(roll))*air+3.36f*air*(1-air)+.168f*abs(sinf(.361f*settle))*expf(-.18f*settle);
 Basis b=Basis{p}.roll(roll);
 s.lathe(b,ink,{{0,.092},{0,.314},{.029,.318},{.043,.298},{.039,.224},{.322,.245},{.387,.259},{.404,.225},{.394,.206},{.069,.198},{.073,0}},48);
 s.tor(b.at(0,.029),b.x,b.z,.313,.009,rim,45);
 s.tor(b.at(0,.393),b.x,b.z,.246,.011,rim,48);
 s.lathe(b,silk,{{.079,.224},{.082,.233},{.152,.24},{.159,.225}},44);
 star(s,b.shift({0,.119,.24}),.071,rim);
 float rise=ease(125,139,f);
 if(rise>0)for(int k:{-1,1}){
   float tip=.972f*rise;
   Basis ear=b.shift({k*.093f,.293f,0}).roll(-k*(.28f+.206f*sinf(.32f*(f-129)+k)));
   s.sweep(26,21,fur,[&](float t){return ear.at(k*.053f*sinf(pi*t)*rise,tip*t,-.048f*t);},[&](float t){return V(.123,.061,.01)*(.012f+.98f*powf(max(0.f,sinf(pi*t)),.61f))*ease(.0f,.49f,rise);},ear.z);

   s.oval(ear.at(.04f*k*rise,.497f*tip,.04f*rise),ear.x*.068f*rise,ear.y*.337f*tip,ear.z*.027f*rise,pink,24,19);
 }
}
struct Stack {
 float gate;
 static float axial(V p){return p.z+.184f*p.x-.17f*p.y;}
 void admit(Press&s){
   if(control)return;
   vector<Face> dst;dst.reserve(s.tris.size());
   for(auto&f:s.tris){
     V pos[3]={f.p,f.q,f.r},n[3]={f.n,f.smooth?f.l:f.n,f.smooth?f.k:f.n};
     float dist[3]={gate-axial(f.p),gate-axial(f.q),gate-axial(f.r)};
     if(min({dist[0],dist[1],dist[2]})>=0){dst.push_back(f);continue;}
     if(max({dist[0],dist[1],dist[2]})<0)continue;
     V v[6],k[6];int count=0;
     for(int i=0;i<3;i++){
       int j=(i+1)%3;
       if(dist[i]>=0){v[count]=pos[i];k[count++]=n[i];}
       if((dist[i]>=0)!=(dist[j]>=0)){float t=dist[i]/(dist[i]-dist[j]);v[count]=mix(pos[i],pos[j],t);k[count++]=mix(n[i],n[j],t);}
     }
     for(int j=2;j<count;j++)dst.push_back({v[0],v[j-1],v[j],k[0],k[j-1],k[j],f.ink,true});
   }
   s.tris.swap(dst);
 }
 V expose(Sample a){
   float h=axial(a.p),v=gate-h,m=fract(h/.073f);
   float active=control?0:bell(v/.083f),rib=control?0:bell((m-.47f)/.172f);
   float retention=control?1.f:(.67f+.31f*expf(-v*.87f));
   float rim=pow4(1-a.nv);
   float nd=.31f+.36f*sat(a.n.y+.15f)+.34f*sat(a.nl)+.14f*a.nv;
   V color=a.base;
   if(a.m==BLACK)color+=V(.018,.023,.046);
   V c=color*nd*(.87f+.13f*a.sh);
   if(a.m==LAMP)c+=color*.41f;
   if(a.m==BOARD&&a.p.z<-2.f)rib*=.22f;
   if(a.m==BRASS)c+=V(.43,.31,.09)*(.22f+.87f*rim+.56f*pow16(sat(a.ref.y)));
   if(control)return c+V(.174,.126,.289)*rim;
   float yield=(a.m==BLACK?.29f:1.f);
   float fleck=noise(a.p.x*127+a.p.z*57,a.p.y*123);
   V dye=mix(color,rgb(0xbb7bff),.51f);
   c=c*(.68f+.081f*fleck)+dye*(.55f*rim+.447f*rib+.625f*rim*rib)*yield;
   c+=V(.149,.183,.47f)*(rim+.077f*rib)*yield;
   c*=retention*(1-.39f*a.ao);
   c+=V(.65,.43,1.13)*active*yield;
   return c;
 }
};
void take(int f,int w,int h){
 Press s;Lens l(w,h);playhouse(s,f);V grip=magician(s,f);hat(s,f,grip);
 float pan=ease(18,121,f);
 Stack stack{-1.598f+.049f*min(f,92)+.008f*max(f-92,0)};
 stack.admit(s);
 float close=ease(97,143,f);V at={-.077f+.091f*pan,1.345f-.645f*ease(90,136,f),-.11f+1.256f*close};
 l.view(at+V(2.61f-3.76f*pan,1.78f+.936f*pan,10.7f-1.34f*pan),at,8.06f-1.462f*pan-3.343f*close);
 l.light({-.46,.86,.39},{0,0,0},10);
 l.shoot(s,[&](Sample a){return stack.expose(a);},[](V v){return V(.025,.011,.071);});
 l.f.halo(.243,.463,.014f);
 l.lensblur(l.cam.focus,13,.84f,7);
 l.print(.62,.011,.77,1.24);
}
}
