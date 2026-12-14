#pragma once
#include "people.hpp"
namespace roseWindow {
using namespace players;
const V ocean=rgb(0x143e51),cyan=rgb(0x76dad8),bronze=rgb(0xa47b53),milk=rgb(0xfffcf1),blue=rgb(0x20325a),sable=rgb(0x111526),carmine=rgb(0xc82d42);
struct Adagio{
 float f,dip,load,rip,give,wind;
 V pelvis,partner,neck,bridge,catcher,hair,snag,pin;
 M dress,coat,chin,chin2;
 Adagio(float t):f(t){
   dip=s(12,91,f)-.235f*s(114,143,f);
   load=s(23,102,f)-.129f*s(123,143,f);
   rip=bell((f-94)/7.9f);
   give=pulse(44,83,111,145,f);
   wind=sinf(f*.098f)*(.5f+.5f*give);
   pelvis={-.745f+.69f*(1-dip),1.74f-.231f*dip,.081f};
   partner={-2.24f+.58f*(1-dip),1.853f-.151f*dip,-.256f};
   dress=rz(.126f-.988f*dip+.051f*rip)*ry(-.571f-.124f*load);
   coat=rz(-.174f-.278f*dip)*ry(.642f);
   neck=pelvis+dress*V{0,1.112f,.067f};
   chin=dress*ry(-.285f-.372f*(1-dip))*rx(-.086f-.287f*dip+.172f*s(98,132,f));
   hair=neck+chin*Y*.296f;
   bridge=partner+coat*V{0,1.292f,.075f};
   chin2=coat*ry(.328f)*rx(.117f+.37f*dip);
   catcher=bridge+chin2*Y*.282f;
   snag=pelvis+dress*V{.204f,-.006f,-.189f};
   pin={3.672f,3.062f,-.268f};
 }
};
void pavilion(Stage&d,const Adagio&a){
 d.grid(GLAZE,23,19,[&](float u,float v){V p{u*21-10,-.012f,v*11-6};return Vertex{p,rgb(0x376170),p};});
 for(int j=0;j<6;j++)d.ring(GOLD,{0,0,-.334f},rx(pi/2),2.31f+.16f*j,.023f,bronze,97,5);
 for(int j=-4;j<=4;j++){
   V c{j*2.67f,.0f,-4.9f};
   box(d,FOG,c+V{0,3.9f,-.38f},{1.34f,4.12f,.091f},mix(rgb(0x1a334f),rgb(0x1a5461),rnd(j+12)));
   for(int i=0;i<16;i++){
     int k=(j+9)*16+i;
     V loc=c+V{1.28f*bipolar(k+12),1.88f*rnd(k)+.51f,-.187f};
     box(d,LAMP,loc,{.069f,.052f,.071f},mix(cyan,gold,rnd(k+24)));
   }
   for(float h:{-1.f,1.f}){
      V o=c+X*h*1.262f;
      turn(d,WOOD,o,{},ocean,{{-.04f,.273f},{.286f,.283f},{.367f,.202f},{3.87f,.122f},{4.027f,.247f},{4.09f,.244f}},17);
      d.ring(GOLD,o+Y*3.913f,rx(pi/2),.198f,.042f,bronze,20,6);
   }
   for(float r:{1.15f,1.306f}){
     auto arch=[&](float u){return c+V{r*cosf(pi*u),3.872f+r*sinf(pi*u),.053f};};
     d.tube(GOLD,41,8,arch,bronze,.048f);
   }
   for(int i=-4;i<=4;i++){
     V o=c+X*.207f*i;
     d.bar(WOOD,o+Y*.377f,o+Y*4.58f,.018f,ocean,7);
   }
   if(j>0)continue;
   V glow=c+Y*3.855f+Z*.132f;
   d.bar(GOLD,glow,glow+Y*.97f,.018f,gold);
   for(int i=0;i<7;i++){
     V o=glow+V{(i-3)*.113f,-.29f+.044f*abs(i-3),0};
     d.ell(LAMP,o,{.044f,.119f,.056f},mix(gold,milk,.35f)*1.39f,{},13);
     d.bar(GOLD,o,glow,.014f,bronze);
   }
 }
 for(int i=0;i<4;i++){
   V c=a.pin+V{i*.53f,-i*.11f,-.48f*i};
   turn(d,METALDARK,c,{},bronze,{{-3.061f,.206f},{-2.887f,.197f},{-2.774f,.123f},{-.49f,.078f},{-.391f,.183f},{-.321f,.158f},{-.051f,.073f},{0,.046f}},20);
   d.ell(GOLD,c,{.144f,.141f,.149f},gold,{},22);
   if(i<3)d.bar(GOLD,c-Y*.194f,c+V{.531f,-.304f,-.48f},.074f,bronze,13);
   d.ring(GOLD,c-Y*.517f,rx(pi/2),.104f,.021f,gold,21,7);
   for(float h:{.561f,-.561f})d.tube(GOLD,24,7,[&](float t){return c+V{h*sinf(pi*t),-.38f-1.22f*t,-.32f*sin(pi*t)};},bronze,.025f);
 }
}
struct Ground{
 Stage&d;const Adagio&a;V o,u,v;float reach;
 Ground(Stage&s,const Adagio&t):d(s),a(t){
   o=(a.pin+a.snag)*.5f;u=(a.pin-a.snag)*.5f;
   v=V{-u.y,u.x,.125f};
   reach=.322f+.585f*a.load;
 }
 V position(V p)const{
   // Keep the two selvedge points planted while the scalloped ground opens.
   float g=1-p.x*p.x;
   float r=sin(7*p.x+2.06f*p.y+.075f*a.f);
   float width=reach+.067f*a.rip*g;
   float sag=.807f*(1-a.load);
   float wave=(.81f-.684f*a.load)*sin(8.44f*p.y+2.743f*p.x+a.f*.061f);
   V q=o+p.x*u+p.y*width*v;
   q.y-=sag*g*(.77f+.23f*r);
   q.z+=p.z-.63f*g+wave*g+.263f*p.y*r+.116f*a.rip*g*sin(p.x*9.01f-.19f*a.f);
   return q;
 }
 template<class F>void line(int n,F gen,float r,V colour=milk,int wraps=5){
   vector<V> pts(n+1);
   for(int i=0;i<=n;i++)pts[i]=position(gen(i/float(n)));
   auto normal=[&](int i){return norm(cross(pts[min(n,i+1)]-pts[max(0,i-1)],Z));};
   if(control){
     d.grid(CLOTH,n,1,[&](float u,float v){int i=int(n*u+.51f);V q=pts[i]+normal(i)*(v-.5f)*(4.1f*r);q.z-=gen(u).z;
       return Vertex{q,colour,{u,v,0}};});
   }else for(float h:{-1.f,1.f}){
     d.loft(LACE,n,5,[&](float t){
      int i=int(t*n+.51f);float theta=tau*t*wraps;
      V q=pts[i]+h*(normal(i)*cosf(theta)+Z*sinf(theta))*(1.17f*r);
      return Vertex{q,colour,gray(r)};});
   }
 }
 V polar(float angle,float rad,float z=0)const{
   float scallop=1+.042f*sq(rad)*(.5f*cosf(24*angle)-.5f);
   return {rad*cosf(angle)*scallop,rad*sinf(angle)*scallop,z};
 }
 void make(){
   // Diamonds, picots and two offset petal crowns all share one cloth map.
   for(float r:{.055f,.117f,.144f,.294f,.336f,.707f,.739f,.877f,.969f,.999f}){
     line(182,[&](float t){return polar(tau*t,r);},r>.849f?.0123f:.0099f,milk,37);
   }
   for(int j=0;j<12;j++){
     float theta=tau*j/12;
     for(float side:{-1.f,1.f}){
       for(int k=0;k<3;k++){
         float taper=1-.229f*k;
         line(51,[&](float t){
           float r=.126f+.587f*t;
           return polar(theta+side*.243f*powf(max(.00001f,sinf(pi*t)),.764f)*taper,r,.012f*(k%2?1:-1)*sin(pi*t));
         },k==0?.013f:.008f,k==0?milk:ivory,11);
       }
       line(25,[&](float t){
        return polar(theta+pi/12+side*.119f*sinf(t*pi),.378f+.314f*t);
       },.011f,milk,6);
     }
     for(int i=0;i<12;i++){
       float base=.287f+i*.031f;
       line(9,[&](float t){return polar(theta+(.116f*sin(pi*(base-.114f)/.591f))*(2*t-1),
         base+.021f*sin(pi*t));},.0067f,milk,2);
     }
   }
   for(int j=0;j<24;j++){
      float angle=tau*j/24;
      for(float h:{-1.f,1.f}){
        line(44,[&](float t){
          float b=angle+h*t*pi/6,r=.713f+.226f*t;
          return polar(b,r,.023f*h*sinf(tau*2*t));},.0091f,milk,8);
        line(25,[&](float t){
          return polar(angle+h*.128f*sinf(t*pi),.742f+.25f*t,.011f*sin(tau*t));
        },.0099f,milk,6);
        line(16,[&](float t){return polar(angle+h*.102f*sinf(t*pi),.046f+t*.222f);},.0084f,milk,3);
      }
      for(int k=-2;k<=2;k++){
        float b=angle+k*tau/120;
        line(11,[&](float t){return polar(b+.029f*cosf(pi*t),.969f+.043f*sin(pi*t));},.0076f,ivory,2);
      }
   }
 }
};
void playersOnFloor(Stage&d,const Adagio&a){
 M B=a.dress,R=a.coat;V l=a.pelvis,m=a.partner;
 V bodice=l+B*Y*.858f,shirt=m+R*Y*1.032f;
 V inside=blush,outside=ivory;
 // The planted heels carry the two changes of weight.
 for(float h:{-1.f,1.f}){
   V hip=m+R.x*(h*.182f);
   V shoe{h*.401f-1.94f,.119f,-.223f-.229f*h};
   V k=knee(hip,shoe,.883f,.937f,X*.733f+Z);
   anatom(d,CLOTH,hip,k,sable,.162f,.118f);
   anatom(d,CLOTH,k,shoe,sable,.12f,.113f);
   d.ell(GLAZE,shoe+X*.094f,{.286f,.112f,.153f},jet,ry(-.73f));
   V heel=V{h*.379f-.366f,.154f,.124f*h};
   heel.y=.154f;
   d.ell(GLAZE,heel,{.232f,.085f,.126f},carmine,ry(-.39f)*rz(.231f*h));
   V skirt=l+X*.12f*h;
   V shin=knee(skirt,heel,.821f,.843f,{-1,.1f,.21f});
   anatom(d,FLESH,skirt,shin,blush,.147f,.116f);
   anatom(d,FLESH,shin,heel,blush,.103f,.069f);
 }
 d.grid(SILK,74,34,[&](float u,float t){
   float q=u*tau;
   float r=.33f+.284f*s(0,.21f,t)+.503f*powf(t,1.98f);
   float ripple=.132f*powf(t,1.49f)*sin(q*10-a.f*.071f)+.031f*sin(15*q+3*t);
   V c=mix(l,V{-.237f,.113f,l.z+.056f},t)-X*((.334f+.093f*a.dip)*sin(pi*t));c.y+=.219f*sq(1-t);
   V p=V{(r+ripple)*cosf(q),.099f*sin(5*q+.047f*a.f)*t*t,(r*.81f+ripple)*sinf(q)};
   V col=mix(blue,jet,.65f+.31f*cosf(q*4));
   return Vertex{c+p,t>.943f?carmine:col,p};
 },true);
 auto chest=[&](V o,M R,bool male){
  d.grid(male?CLOTH:VELVET,39,34,[&](float u,float v){
    float r=(male?.36f:.257f)+.077f*cosf(tau*v)+.053f*v;
    float h=male?1.233f:1.021f;
    V p{r*cosf(tau*u),v*h-.083f,(r*.73f+(male?0:.064f*bell((v-.77f)/.119f)))*sinf(tau*u)};
    return Vertex{o+R*p,male?ivory:jet,p};},true);
 };
 chest(l,B,false);chest(m,R,true);
 d.ell(CLOTH,m-R*Y*.012f,{.402f,.257f,.283f},sable,R);
 for(float h:{-1.f,1.f}){
   d.ell(VELVET,bodice+B*V{.151f*h,-.116f,.152f},{.163f,.19f,.157f},jet,B,23);
   d.ell(VELVET,bodice+B*V{h*.297f,.016f,0},{.153f,.101f,.158f},jet,B,20);
   d.grid(CLOTH,12,22,[&](float u,float t){
      V q{h*(.074f+.28f*u+.176f*t),.247f-(.82f+.293f*(1-u))*t,-.261f+.182f*sq(u)-.161f*t+.09f*sinf(pi*u)};
      return Vertex{m+R*q,ivory,q};});
 }
 for(int j=0;j<6;j++){
   V q=a.hair+a.chin*V{.125f+.066f*cosf(tau*j/6),.175f+.057f*sin(tau*j/6),-.241f};
   d.ell(SILK,q,{.044f,.081f,.054f},carmine,a.chin*rz(tau*j/6),14);
 }
 for(float h:{-1.f,1.f}){
   d.ell(SILK,m+R*V{h*.272f,.663f,.156f},{.118f,.536f,.203f},outside,R*rz(-h*.188f),25);
   d.ell(SILK,m+R*V{h*.217f,.791f,.273f},{.082f,.419f,.073f},milk,R*rz(-h*.31f),21);
   d.ell(VELVET,m+R*V{h*.093f,1.047f,.351f},{.127f,.059f,.074f},wine,R*rz(.248f*h));
 }
 for(int i=0;i<3;i++)d.ell(GOLD,m+R*V{0,.624f+.116f*i,.256f},gray(.032f),gold);
 lathe(d,SILK,m,R,7,32,wine,[&](float t){return V{-.071f+t*.228f,.452f-.006f*t,.344f-.011f*t};});
 d.ell(GOLD,m+R*V{0,.019f,.351f},{.081f,.082f,.021f},gold,R,16);
 anatom(d,FLESH,shirt,a.catcher,copper,.151f,.146f);
 anatom(d,FLESH,bodice,a.hair,inside,.138f,.108f);
 visage(d,a.hair,a.chin,inside,auburn,1.076f,true,-.69f,1-.96f*a.give,.33f);
 visage(d,a.catcher,a.chin2,copper,ebony,1.128f,false,.63f,1-.56f*a.give,.11f);
 for(int i=0;i<28;i++){
   V p=rz(0)*l+ B*V{.225f*cosf(tau*i/28),.981f-.068f*sin(tau*i/28),.214f*sinf(tau*i/28)};
   d.ell(GLAZE,p,gray(.026f),ivory,{},10);
 }
 d.ell(GOLD,a.snag,{.153f,.141f,.088f},gold,B);
 V join=mix(shirt,bodice,.53f)+V{-.012f,-.258f+.093f*a.dip,.624f};
 V back=l+B*V{.051f,.274f,-.16f};
 for(float h:{-1.f,1.f}){
   V shoulder=shirt+R*V{h*.353f,0,0},hand=h<0?join:back;
   V e=knee(shoulder,hand,.632f,.662f,V{h*.763f,-1.29f,h<0?.214f:-.916f});
   anatom(d,CLOTH,shoulder,e,ivory,.176f,.138f);
   anatom(d,CLOTH,e,hand,ivory,.131f,.107f);
   M glove=orient(hand-e);
   d.ring(GOLD,mix(e,hand,.847f),glove,.116f,.015f,gold,18,6);
   finger(d,FLESH,hand,glove,h,copper,1.12f,.64f);
   V start=bodice+B*V{h*.279f,0,0};
   V stop=h<0?join+V{.026f,.032f,.051f}:start+V{.811f+.299f*a.dip,.601f-.886f*a.dip,.281f};
   V elbow=knee(start,stop,.59f,.601f,V{h*.46f,-1,.592f});
   anatom(d,FLESH,start,elbow,inside,.122f,.083f);
   anatom(d,SILK,elbow,stop,jet,.093f,.058f);
   M A=orient(stop-elbow);
   d.ring(GOLD,elbow,A,.096f,.012f,gold,18,6);
   d.ring(GLAZE,stop,A,.076f,.019f,ivory,18,6);
   finger(d,SILK,stop,A,h,jet,.983f,h<0?.716f:.169f);
 }
}
}
void ballroom(Stage&d){
 using namespace roseWindow;
 Adagio a(d.frame);
 float t=s(0,127,a.f);
 V c{.05f+.224f*t,2.01f+.167f*t,-.114f};
 d.view(c+V{2.743f-4.74f*t,1.432f-.963f*t,13.68f},c,8.91f-.23f*s(4,57,a.f)+.384f*s(72,113,a.f),c,31,.029f-.046f*t);
 d.sun({-.432f,1.19f,1.031f},c,10.52f);
 d.key={1.047f,.823f,.67f};d.edge={.47f,.79f,1.38f};d.fill=.19f;d.ambient=.27f;d.sky=rgb(0x90acd2);d.ground=rgb(0xda9570);d.grain=1.83f;d.vignette=.487f;d.bloom=.047f;d.softness=.115f;
 d.fogColour=rgb(0x122043);d.fogEnd=7.11f;d.fogStart=1.33f;d.fogAmount=.57f;d.keep=1.34f;
 d.horizon=rgb(0x296782);d.zenith=rgb(0x151631);
 pavilion(d,a);playersOnFloor(d,a);Ground net(d,a);net.make();
}
