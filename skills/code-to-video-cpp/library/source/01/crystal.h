// 01c. Crystal elevator. Two depth fields, one for metal and light and one for cut glass.
// The blackout, the upward contact and the bloom of the crown share a single clock.
#pragma once
#include "studio.h"
namespace Crystal {
constexpr float size=2.61f,cellH=size*1.7320508f,cols=22,radius=1.5f*size*cols/tau;
constexpr float dock=20.16f,arrival=.534f;
enum Mat {metal,lit,matte,aperture,timber,fluid};
const Ink dark(0x102035,metal),silver(0x6e9eb4,metal),black(0x060b19,matte),
 brass(0xb57843,metal),bronze(0x5b312c,metal),red(0xbe271d,metal),
 cyan(0x4fefed,lit),ice(0xc9ffff,lit),gold(0xffac42,lit),warm(0xffe699,lit),ember(0xff4631,lit);
const V ocean=rgb(0x4ee3ea),fire=rgb(0xff742c),berry=rgb(0xe75ea6),peach=rgb(0xffb357);
V radial(float a){return V(sinf(a),0,cosf(a));}
Basis polar(float a,float h=0,float r=radius){return {radial(a)*r+Y*h,radial(a+pi*.5f),Y,radial(a)};}
struct Room {
 V p,axis,bulb,light;
 float power;
};
struct Tower:Scene {
 Scene panes;
 vector<Room> rooms;
 float t,sec,height,charge;
 Camera camera;
 float wave(float x,float span,float fade=.023f)const{return ease(x,x+fade,t)*ease(x+span,x+span-fade,t);}
 V sky(V ray)const{
   return mix(rgb(0x29334a),rgb(0x050822),ease(-.61f,.36f,ray.y));
 }
 // Honeycomb centres lie on a cylinder. Shared edges use identical angular endpoints.
 void apartment(int col,int row){
   int seed=col*717+row*19;float ca=col*tau/cols;
   float h=(row+.5f*(abs(col)%2))*cellH;
   Basis b=polar(ca,h);
   if(h<-51||h>21.1f)return;
   int k=abs(col);
   float death=.121f+(h+12)*.0051f+col*.014f+.031f*signedf(seed,417);
   float birth=arrival+.057f+.0085f*fabsf(dock-h)+k*.022f+.009f*signedf(seed,127);
   float blacked=ease(death,death+.031f,t),turned=ease(birth,birth+.037f,t);
   float power=1-blacked+turned;
   float kickoff=wave(birth,.112f,.038f),dip=wave(death+.02f,.06f,.021f)*randf(seed+33)*.43f;
   float pick=randf(seed);
   V old=pick<.21f?ocean:pick<.43f?berry:peach;
   V next=pick<.15f?berry:pick<.39f?ocean:pick<.64f?peach:fire;
   V illumination=mix(old,next,turned);
   float litroom=.66f+.5f*randf(seed+31);
   if(randf(seed+48)<.11f)litroom=.18f;
   power=power*litroom+kickoff*.47f+dip;
   V bulb=b.at(-.71f*signedf(seed,8),.92f,-1.44f);
   int tag=(rooms.size()+1)*100;
   rooms.push_back({b.p,b.z,bulb,illumination,power});
   size_t start=tris.size();
   auto at=[&](float a,float scale,float depth){
     float x=size*cosf(a)*scale,y=size*sinf(a)*scale;
     return radial(ca+x/radius)*(radius+depth)+Y*(h+y);
   };
   const Ink line(ocean*(.216f+.2f*power)+illumination*power*.38f,lit);
   for(int i=0;i<6;i++){
     float a=i*tau/6,d=(i+1)*tau/6;
     auto face=[&](Scene &s,float r1,float r2,float depth1,float depth2,Ink ink){
       s.quad(at(a,r1,depth1),at(d,r1,depth1),at(d,r2,depth2),at(a,r2,depth2),ink);
     };
     face(*this,.96f,1.012f,.025f,.005f,dark);
     face(*this,.918f,.963f,.014f,.068f,line);
     face(*this,.865f,.919f,-.123f,.018f,silver);
     face(*this,.865f,.865f,-.127f,-3.04f,Ink(0x728ebe,aperture));
     tri(b.at(0,0,-3.13f),at(a,.869f,-3.f),at(d,.869f,-3.f),Ink(0x9ac7c7,aperture));
     face(panes,.764f,.865f,-.035f,-.116f,Ink(0x61ccff,2));
     panes.tri(b.at(0,0,-.041f),at(a,.766f,-.035f),at(d,.766f,-.035f),Ink(0x7bbbd9,1));
     if(i%2==0)rod(at(a,.87f,-.291f),at(d,.87f,-.291f),.024f,line*.75f,5,false);
   }
   bool close=abs(col)<=4&&h>=-21&&h<=22;
   if(close){
     auto block=[&](V p,V dim,Ink ink){box(b,p,dim,ink);};
     // Actual furniture and lamps sit between the glass and the back of each chamber.
     rod(bulb,b.at(0,1.97f,-1.48f),.022f,dark,5,false);
     tube(bulb-Y*.095f,bulb+Y*.23f,.294f,.105f,Ink(illumination*(.141f+power*1.79f),lit),8);
     ball(bulb-Y*.09f,{.13f,.16f,.13f},warm*(power*1.69f),7,5);
     Ink seat=Ink((seed%3==0)?0x9c5366:0x345668,timber);
     float side=(seed&1)?1:-1;
     if(seed%3){
       block({-.31f*side,-1.59f,-1.44f},{1.32f,.41f,.78f},seat);
       for(float x:{-.49f,.49f})block({x-.31f*side,-1.88f,-1.46f},{.15f,.245f,.66f},dark);
       block({-.31f*side,-1.34f,-1.76f},{1.36f,.71f,.22f},seat);
       for(float x:{-.59f,.59f})block({x-.31f*side,-1.43f,-1.46f},{.14f,.43f,.78f},seat);
       block({.41f*side,-1.62f,-.82f},{.68f,.112f,.38f},dark);
       block({.42f*side,-1.81f,-.82f},{.29f,.31f,.32f},dark);
       block({.43f*side,-.24f,-2.83f},{1.32f,.91f,.09f},dark);
       block({.43f*side,-.24f,-2.77f},{1.15f,.74f,.09f},Ink(illumination*(.23f*power),lit));
       for(int j=0;j<4;j++)
         block({.43f*side-.45f+.31f*j,-.49f,-2.71f},{.17f,.13f+.31f*randf(j+seed),.048f},black);
       rod(b.at(.43f*side-.26f,-.095f,-2.769f),b.at(.43f*side-.26f,-.095f,-2.67f),.083f,warm*power,10);
     }else{
       block({-.15f,-.95f,-1.46f},{1.65f,.105f,.84f},silver);
       for(float x:{-.72f,.55f})block({x,-1.47f,-1.46f},{.079f,1.f,.87f},metalBlack());
       block({-.14f,-.72f,-1.69f},{.11f,.44f,.11f},dark);
       block({-.14f,-.29f,-1.69f},{1.08f,.616f,.124f},dark);
       block({-.14f,-.29f,-1.6f},{.97f,.547f,.06f},cyan*(power*.83f));
       block({-.08f,-1.18f,-.73f},{.58f,.76f,.16f},seat);
       block({-.08f,-1.44f,-.91f},{.58f,.19f,.48f},seat);
       rod(b.at(-.08f,-1.42f,-.93f),b.at(-.08f,-1.98f,-.93f),.062f,silver,6);
     }
     V plant=b.at(side*.97f,-1.95f,-1.03f);
     tube(plant,plant+Y*.42f,.108f,.181f,dark,7);
     for(int j=0;j<4;j++){
        V q=plant+Y*.41f;
        V v=b.dir(V(signedf(j,seed)*.33f,.45f+.41f*randf(seed,j+1),signedf(j,seed+12)*.19f));
        V stem=unit(cross(v,b.z))*.078f;
        tri(q,q+v*.54f+stem,q+v,dark);
        tri(q,q+v*.54f-stem,q+v,dark);
     }
     if(!((col+row)%3)){
       float x=side*.99f;
       block({x,1.26f,-1.02f},{.69f,.165f,.217f},dark);
       for(float u:{-.24f,.24f})rod(b.at(x+u,1.27f,-1.02f),b.at(x+u,1.97f,-1.02f),.024f,dark,5);
       for(int j=0;j<8;j++){
         float f=.074f+.081f*j;
         float u=side*(1.33f-f);
         float depth=2.72f+.18f*sinf(.93f*j+.69f*sec);
         float z=-1.06f+.05f*cosf(j*pi);
         block({u,1.25f-.5f*depth,z},{.088f,depth,.061f},Ink(0xc93d67,timber));
       }
     }
   }
   for(size_t i=start;i<tris.size();i++)if(tris[i].ink.mat!=lit)tris[i].ink.mat+=tag;
 }
 Ink metalBlack()const{return {0x17202f,metal};}
 void lift(){
   const float dz=radius+2.42f;
   V p(0,height,dz);
   float pulse=.13f*sinf(sec*7.78f)+.09f*sinf(12*sec)+.7f*wave(.47f,.141f,.035f);
   Ink torch=warm*(.93f+pulse*.57f);
   for(float side:{-1,1}){
     float x=side*1.56f;
     box({x,-12,dz-.52f},{.19f,72,.32f},dark);
     box({x,-12,dz-.36f},{.112f,72,.073f},cyan*.81f);
     box({x+.087f*side,-12,dz-.31f},{.043f,72,.07f},silver);
     for(int j=-27;j<32;j++){
       float h=j*.711f;
       box({x,h,dz-.31f},{.207f,.079f,.099f},silver);
     }
     box({x-.16f*side,-12,dz-.71f},{.057f,72,.15f},silver);
     for(int j=-9;j<=4;j++){
       float h=j*cellH+cellH*.5f;
       box({x,h,dz-1.34f},{.241f,.21f,2.34f},dark);
       box({x,h,dz-.32f},{.27f,.087f,.129f},h<height?ember:cyan);
     }
     box(p+V(x*.951f,0,-.498f),{.34f,2.84f,.522f},red);
     for(int k:{-1,1}){
       V a=p+V(x,k*1.31f,-.428f);
       rod(a-Z*.548f,a+Z*.44f,.294f,brass,12);
       rod(a+Z*.426f,a+Z*.51f,.198f,ember,12);
       rod(a+Z*.508f,a+Z*.54f,.118f,torch,12);
     }
   }
   // The lift is itself the light source. The copper coil heats then makes contact.
   for(int sign:{-1,1}){
     V q=p+Y*(sign*1.49f),d=Y*sign;
     rod(q-d*.11f,q+d*.11f,1.47f,red,16);
     rod(q+d*.123f,q+d*.217f,1.52f,torch,16);
     rod(q+d*.023f,q+d*.072f,1.49f,brass,16);
     for(int j=0;j<28;j++){
       V u=radial(j*tau/28);
       rod(q+u*1.46f,q+u*1.51f,.041f,brass,6);
     }
     tube(q+d*.221f,q+d*.54f,1.46f,.72f,bronze,16,true,false);
     rod(q+d*.54f,q+d*.68f,.66f,brass,12);
     rod(q+d*.68f,q+d*.77f,.54f,ember*1.61f,12);
     rod(q+d*.77f,q+d*.93f,.32f,torch,12);
     rod(q-d*.135f,q-d*.076f,1.34f,brass,12);
     for(int j=0;j<16;j++){
       V u=radial(j*tau/16);
       beam(q+u*1.47f+d*.217f,q+u*.733f+d*.544f,.054f,.081f,brass);
     }
   }
   for(int j=0;j<12;j++){
     float a=(j+.5f)*tau/12,h=(j+1.5f)*tau/12;
     V u=radial(a),v=radial(h);
     V l=p+u*1.29f,k=p+v*1.29f;
     rod(l-Y*1.403f,l+Y*1.403f,.032f,j%3?brass:ember,6,false);
     panes.quad(l-Y*1.38f,k-Y*1.38f,k+Y*1.38f,l+Y*1.38f,Ink(0xffb665,3));
     if(j%3==0){
       rod(l-Y*1.403f,l+Y*1.403f,.073f,bronze,7,false);
       rod(l+u*.061f-Y*1.372f,l+u*.061f+Y*1.372f,.024f,torch,5,false);
     }
   }
   for(int j=0;j<2;j++){
     V last;
     for(int i=0;i<=86;i++){
       float v=i/86.f,a=v*3.71f*tau+j*pi+sec*(1.84f+j*.055f);
       V u=radial(a);float r=.19f+.55f*sq(sinf(pi*v));
       V q=p+Y*(v*2.74f-1.37f)+u*r;
       if(i)rod(last,q,.049f+.014f*sinf(v*8),j?torch*1.18f:ember*1.7f,6,false);
       last=q;
     }
   }
   rod(p-Y*1.41f,p+Y*1.41f,.118f,red,12);
   for(int j=-3;j<=3;j++)rod(p+Y*(.317f*j-.046f),p+Y*(.317f*j+.046f),.244f,brass,10);
   // The last copper shoe stops against the underside of the socket. Its
   // two ceramic rings change colour before the current reaches the crown.
   V c={0,dock+2.42f,dz};
   float strike=wave(arrival-.003f,.059f,.014f);
   Ink pilot(mix(ocean*.81f,peach,charge)+warm.color*(1.04f*strike),lit);
   rod(c,c+Y*.19f,.73f,pilot,24);
   tube(c+Y*.19f,c+Y*.62f,.73f,1.16f,bronze,24);
   rod(c+Y*.39f,c+Y*.53f,1.077f,pilot,24);
   rod(c+Y*.61f,c+Y*.72f,1.24f,brass,24);
   box(c+V(0,1.025f,-1.87f),{3.87f,.63f,5.95f},dark);
   for(float sign:{-1,1}){
     box(c+V(sign*1.86f,.86f,-1.87f),{.174f,.12f,6.01f},brass);
     box(c+V(sign*1.86f,1.154f,-1.87f),{.18f,.168f,6.01f},pilot*.78f);
     box(c+V(sign*1.01f,1.007f,1.14f),{1.81f,.184f,.113f},pilot*.77f);
   }
   V apex=c+Y*1.393f;
   rod(apex-Y*.06f,apex+Y*.11f,1.37f,bronze,24);
   rod(apex+Y*.11f,apex+Y*.212f,1.12f,pilot,24);
   rod(apex+Y*.21f,apex+Y*.263f,.762f,brass,24);
   // A pair of inlaid rails leads the eye across the foreshortened roof.
   for(float sign:{-1,1}){
     V from=apex+X*(sign*.54f)-Z*.84f;
     V to=V(sign*.54f,apex.y,4.45f);
     beam(from-Y*.082f,to-Y*.082f,.54f,.22f,bronze);
     for(int i=0;i<24;i++){
       float a=i/24.f;
       float at=arrival+.005f+.064f*a;
       Ink chase(mix(ocean*.26f,fire*.92f,ease(at,at+.009f,t))+
                 warm.color*(wave(at,.039f,.013f)*2.f),lit);
       beam(mix(from,to,a),mix(from,to,(i+.93f)/24.f),.432f,.156f,chase);
     }
   }
 }
 void roof(){
   const float live=ease(arrival+.041f,arrival+.093f,t);
   rod({0,17.9f,0},{0,22.27f,0},radius-3.56f,dark,66);
   for(int j=0;j<22;j+=2){
     Basis b=polar(tau*j/22,21.23f,radius-1.56f);
     box(b,{0,0,0},{2.71f,2.33f,2.86f},dark);
     box(b,{0,0,1.47f},{2.2f,.11f,.18f},Ink(mix(ocean*.25f,fire*1.19f,live),lit));
   }
   rod({0,22.25f,0},{0,22.55f,0},radius+.23f,silver,66);
   rod({0,22.56f,0},{0,22.99f,0},radius+.41f,Ink(mix(ocean*.39f,peach*1.48f,live),lit),66);
   rod({0,23,0},{0,23.41f,0},radius+.06f,dark,66);
   for(int j=0;j<4;j++){
     float r=radius-1.f-2.01f*j;
     float at=arrival+.021f+.012f*j;
     ring({0,23.49f,0},X,Z,r-.23f,r,0,tau,.076f,Ink(mix(ocean*.27f,peach,ease(at,at+.029f,t)),lit),72);
   }
   for(int j=0;j<32;j++){
     V u=radial(j*tau/32);
     beam(u*3.6f+Y*23.6f,u*radius+Y*23.6f,.179f,.173f,dark);
     beam(u*3.6f+Y*23.707f,u*radius+Y*23.707f,.059f,.049f,Ink(mix(ocean*.19f,fire*1.11f,live),lit));
   }
   for(int layer=0;layer<2;layer++){
     const int count=layer?10:16;
     for(int j=0;j<count;j++){
       float a=tau*(j+.5f*layer)/count;
       float start=arrival+.063f+.06f*(1-cosf(a))*.5f+.016f*layer;
       float open=ease(start,start+.254f,t);
       V u=radial(a),v=cross(Y,u);
       float root=layer?2.73f:4.52f,span=layer?8.1f:14.27f;
       float angle=(layer?1.516f:1.49f)-(layer?.86f:1.409f)*open;
       float reach=sinf(angle),out=cosf(angle);
       auto leaf=[&](float f,float s){
          float r=root+out*span*f;
          float w=(layer?.95f:1.03f)*min(2.97f,r*tanf(pi/count)*.97f);
          float y=23.74f+reach*span*f+(layer?1.7f:1.23f)*sq(f)*open;
          w*=powf(max(.00001f,sinf(f*pi)),.59f);
          return u*(r+.491f*sinf(f*pi)*(1-open))+Y*(y+(.86f-.73f*f)*(1-fabsf(s))*open)+v*(w*s);
       };
       Ink vein(mix(ocean*.68f,(layer?peach:fire)*1.14f,ease(start,start+.102f,t)),lit);
       for(int i=0;i<10;i++){
         float f=i*.1f,g=f+.1f;
         float hot=ease(start+.094f*f,start+.108f*f+.083f,t);
         V colour=mix(layer?peach:berry,layer?warm.color:fire,ease(.04f,.61f,f));
         if(!layer)colour=mix(colour,peach,ease(.49f,1.f,f));
         vein=Ink(mix(ocean*.63f,colour*1.23f,hot),lit);
         for(float side:{-1,1}){
           V a0=leaf(f,side),a1=leaf(g,side),c0=leaf(f,0),c1=leaf(g,0);
           panes.quad(a0,a1,c1,c0,Ink(mix(ocean,colour,hot),4));
           rod(a0,a1,.068f,vein,6,false);
           if(i>0)rod(a0,c1,.037f,layer?vein*.76f:vein*.59f,5,false);
         }
         rod(leaf(f,0),leaf(g,0),layer?.086f:.11f,vein*1.14f,6,false);
       }
       rod(leaf(0,0)-Y*.42f,leaf(0,0)+Y*.312f,.43f,brass,9);
     }
   }
   V center={0,24,0};
   for(int j=0;j<21;j++){
      V u=radial(j*tau/21);
      float level=1.f-(j%3)*.37f;
      V a=center+u*1.45f,b=center+u*(3.72f-level*2.85f)+Y*(2.81f+4.39f*live*level);
      tube(a,b,.18f,.086f,Ink(mix(ocean*.16f,fire*.82f,live),lit),8);
      tube(b-Y*.11f,b+Y*.68f,.303f,.16f,Ink(mix(ocean*.36f,warm.color*1.27f,live),lit),8);
   }
 }
 void city(){
    // Secondary towers have independent ferry lights. The bridges sit below the open roof.
    for(int j=0;j<50;j++){
      float a=j*2.39996f+.68f;
      if(cosf(a)>.26f&&sinf(a)>-.49f)continue;
      float d=39.f+randf(j,1)*51.f;
      V p=radial(a)*d;
      float r=3.1f+6.18f*randf(j,52),top=-17.81f+randf(j+21,5)*47.84f;
      int n=8+(j%4)*2;
      rod(p-Y*80,p+Y*top,r,dark,n);
      tube(p+Y*top,p+Y*(top+4.1f),r*.72f,.92f,metalBlack(),n,true,false);
      rod(p+Y*(top+4.f),p+Y*(top+9.f),.13f,silver,5);
      rod(p+Y*(top+8.94f),p+Y*(top+9.59f),.19f,ember*(.44f+.4f*sq(sinf(sec*2.13f+j))),6);
      for(int k=0;k<n;k++){
        float q=k*tau/n;V l=radial(q),h=radial(q+tau/n);V v=p+l*(r+.03f);
        if(dot(l,-p)<-r*.41f)continue;
        beam(v-Y*53,v+Y*top,.128f,.16f,cyan*(.19f+.21f*randf(j,k)));
        for(int i=0;i<21;i++){
          float y=top-1.51f-i*3.29f;
          V A=v+Y*y,B=p+h*(r+.03f)+Y*y;
          int seed=j*172+k*1361+i*99;
          Ink color=randf(seed)>.71f?gold:cyan;
          color=color*(.106f+.77f*sq(randf(seed+1)));
          quad(mix(A,B,.09f),mix(A,B,.91f),mix(A,B,.91f)-Y*.87f,mix(A,B,.09f)-Y*.87f,color);
        }
      }
    }
    for(float a : {-1.31f,1.76f,2.82f,-2.35f}){
       V u=radial(a),v=cross(Y,u);float y=a*3.31f-4.72f;
       V p=u*(radius-.1f)+Y*y,q=u*58.f+Y*y;
       beam(p,q,4.2f,1.08f,dark);
       // The crest sends a pulse over each bridge to the receiving towers.
       float trigger=.762f+.024f*fabsf(a);
       float progress=ease(trigger,trigger+.139f,t);
       if(progress>.002f){
         V m=mix(p,q,progress);
         beam(p+Y*.56f,m+Y*.56f,.19f,.05f,ember*.94f);
         for(float sign:{-1,1}){
            V off=v*(sign*1.96f)+Y*.77f;
            beam(p+off,m+off,.172f,.11f,gold*1.13f);
         }
       }
       float on=ease(trigger+.096f,trigger+.149f,t);
       rod(q-Y*61,q+Y*12.5f,4.67f,dark,10);
       tube(q+Y*12.5f,q+Y*15.7f,4.75f,1.45f,metalBlack(),10,true,false);
       rod(q+Y*15.21f,q+Y*18.95f,.23f,silver,7);
       for(int j=0;j<9;j++){
          V center=q+Y*(11.69f-j*2.61f);
          rod(center,center+Y*.44f,4.73f,Ink(mix(ocean*.26f,peach*.69f,on),lit),10);
       }
       rod(q+Y*18.95f,q+Y*19.56f,.49f,Ink(mix(ocean*.31f,warm.color,on),lit),8);
       for(int k:{-1,1}){
         V b=v*(1.99f*k);
         beam(p+b+Y*.66f,q+b+Y*.66f,.134f,.11f,cyan*.84f);
         for(int j=0;j<24;j++){
           V l=mix(p,q,j/24.f)+b,h=mix(p,q,(j+1)/24.f)+b;
           beam(l-Y*.38f,h-Y*1.91f,.146f,.151f,silver);
           beam(l-Y*1.91f,h-Y*.38f,.146f,.151f,silver);
           beam(l-Y*1.91f,h-Y*1.91f,.186f,.159f,brass);
         }
       }
       for(int j=0;j<3;j++){
         float f=fract(j*.34f+sec*.092f+a*.1f)*.77f;
         V pos=mix(p,q,f)+Y*1.15f;
         block(pos,u*1.86f,Y*.42f,v*.67f,dark);
         block(pos+Y*.22f,u*1.89f,Y*.14f,v*.71f,warm);
       }
    }
 }
 void build(float phase){
    t=phase;sec=t*6;
    float u=sat(t/arrival),travel=u<.8f?u/.9f:1-sq(1-u)/.36f;
    height=mix(-12.f,dock,travel);
    charge=ease(arrival-.003f,arrival+.015f,t);
    for(int i=-8;i<=9;i++)for(int j=-11;j<=4;j++)apartment(i,j);
    lift();roof();city();
    // Keep the underside in view until the shoe seats. The head of
    // the travelling light motivates the crane above the parapet.
    float begin=ease(-.07f,.57f,t),pull=ease(.358f,.951f,t),end=ease(.436f,1.0f,t);
    float angle=-.592f+1.336f*begin;
    V eye=V(11.22f*sinf(angle)+30.f*pull,height+1.12f+32.7f*end,radius+2.42f+11.22f*cosf(angle)+29.31f*pull);
    V look=V(0,height+1.35f*ease(.34f,.497f,t)+4.54f*ease(.494f,.647f,t)-14.33f*ease(.611f,1.044f,t),
             (radius+2.42f)*(1-ease(.446f,.858f,t)));
    camera.look(eye,look,60.5f+12.4f*ease(.496f,.657f,t)-10.96f*ease(.687f,1,t),.132f-.193f*begin+.128f*end);
 }
 V shade(const Pixel&a,V lightdir)const{
   int mat=a.ink.mat%100,tag=a.ink.mat/100;
   V c=a.ink.color,p=a.p,n=a.n;
   V view=reflect(a.ray,n);
   float glint=ease(.124f,.004f,fabsf(.61f*view.y-.39f*view.z-.28f*view.x));
   float edge=sq(1-a.nv);
   float delta=sq(p.y-height)+sq(p.x)+sq(p.z-radius-2.43f);
   float local=1.f/(1+.22f*delta);
   if(tag){
     auto &f=rooms[tag-1];
     V l=f.bulb-p;float d=len2(l);
     float near=1/(1.f+.4f*d);
     float nd=sat(dot(n,unit(l)));
     float reach=(.41f+.61f*nd)*(near+.27f);
     float atBack=sat(dot(f.p-p,f.axis)*.37f);
     V spill=fire*(local*.35f);
     V bounce=ocean*(.031f+.024f*edge)+V(.021f,.008f,.051f);
     V room=f.light*(f.power*(.231f+reach*.92f));
     if(mat==aperture){
       c=bounce*(.83f+.32f*atBack)+room*(.87f+.34f*atBack)+spill;
     }else if(mat==timber)c=c*(bounce+room*.64f+spill)+f.light*(.073f*edge*f.power);
     else c=c*(bounce+room*.39f+spill)+ocean*(edge*.18f+glint*.13f);
   }else if(mat==lit)c*=1.16f;
   else if(mat==metal){
     float streak=sq(sq(sat(.51f+.49f*sinf(view.y*16.13f+view.x*8.7f+.22f*p.y))));
     c=c*(.24f+.52f*sat(dot(n,lightdir))+edge*.61f+.31f*streak)+ocean*(glint*.27f+.16f*edge+.074f*streak);
     c+=fire*(local*(.55f+glint*.51f));
     if(p.y>22.f)c+=peach*(.17f*charge);
   }
   float distance=ease(19.f,139.f,a.d);
   V mist=mix(rgb(0x0b1434),rgb(0x493351),ease(17.f,-47.f,p.y));
   return mix(c,mist,distance*.68f);
 }
 Frame print(int width,int height,int frame,int ss=2,float ox=0,float oy=0)const{
   const int w=width*ss,h=height*ss;
   Raster main(w,h),glass(w,h);
   Sun sun;sun.resolution=0;
   main.ox=glass.ox=ox;main.oy=glass.oy=oy;
   main.draw(*this,camera,sun);
   if(!control)glass.draw(panes,camera,sun);
   Frame film(w,h);
   V vY=camera.b.y/main.focal,vX=camera.b.x/main.focal;
   auto direction=[&](int x,int y){return camera.b.z+vX*(x-(w-1)*.5f-ox)+vY*((h-1)*.5f+oy-y);};
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=x+y*w;
     V v=direction(x,y),ray=unit(v);
     if(main.ids[i]<0){film.pix[i]=sky(ray);continue;}
     auto& f=tris[main.ids[i]];
     float d=1.f/main.z[i];V p=camera.b.p+v*d;
     V n=f.smooth?unit(main.normal[i]):main.normal[i];
     if(dot(n,ray)>0)n=-n;
     Pixel a={p,n,ray,f.ink,d,-dot(ray,n),0,0,0,i,x,y};
     film.pix[i]=shade(a,sun.dir);
   }
   Frame out(width,height);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=x+y*w;
     V c=film.pix[i];
     if(!control&&glass.z[i]>main.z[i]){
       auto& f=panes.tris[glass.ids[i]];
       int id=f.ink.mat;
       V n=glass.normal[i],v=direction(x,y),ray=unit(v);
       if(dot(n,ray)>0)n=-n;
       V p=camera.b.p+v/glass.z[i],tint=f.ink.color;
       float fresnel=sq(1+dot(ray,n));
       float radialStrip=id==2?.37f:id==3?.071f:id==4?.119f:.026f;
       float bend=(1.f+fresnel*.5f)*main.focal*glass.z[i]*radialStrip;
       float dx=dot(n,camera.b.x)*bend,dy=-dot(n,camera.b.y)*bend;
       auto through=[&](float s){
          int u=std::clamp(int(x+dx*s+.5f),0,w-1),v=std::clamp(int(y+dy*s+.5f),0,h-1),j=u+v*w;
          return main.z[j]>glass.z[i]+.001f?c:film.bilerp(x+dx*s,y+dy*s);
       };
       c=V(through(1.28f).x,through(.99f).y,through(.72f).z);
       V refl=reflect(ray,n);
       float blade=fract(refl.y*3.487f+refl.x*1.41f-refl.z*.63f+p.y*.008f);
       float stripe=ease(.01f,.037f,blade)*ease(.179f,.127f,blade);
       float glint=sq(sat(dot(refl,unit(V(-.37f,.42f,.89f)))));
       float streak=ease(.94f,.99f,fabsf(cosf(refl.y*8.77f+refl.x*5.78f+.331f*p.x)));
       float cut=id==2?.68f:id==3?.43f:id==4?.57f:.185f;
       float shine=(.094f+.51f*fresnel+stripe*.69f+glint*.56f+streak*.31f)*cut;
       if(id==4)shine+=.32f*charge+.21f*fresnel;
       c=c*(V(.938f)+tint*.057f)*(1.f-.27f*shine)+tint*shine;
       if(id==2||id==3)c+=berry*(.154f*stripe);
       if(id==3)c+=V(.028f,.084f,.131f)*(stripe+.27f);
       if(id==1)c+=V(.021f,.064f,.101f)*sq(1+dot(n,ray));
     }
     out.at(x/ss,y/ss)+=c*(1.f/(ss*ss));
   }
   out.halo(.51f,.716f,.018f);
   out.halo(.24f,1.01f,.005f);
   for(int y=0;y<height;y++)for(int x=0;x<width;x++){
     V &c=out.at(x,y);
     float x1=(x-width*.5f)/width,y1=(y-height*.5f)/width;
     c*=1-.79f*(x1*x1+y1*y1);
     auto tonemap=[](float v){return v<.76f?v:.76f+.27f*(1-expf(-3.69f*(v-.76f)));};
     c=V(tonemap(c.x),tonemap(c.y),tonemap(c.z))+.011f*signedf(x+frame*117,y);
   }
   return out;
 }
};
inline Frame render(int w,int h,float t,int frame){
 float shutter=.316f*ease(.485f,.293f,t);
 if(shutter<.031f){Tower scene;scene.build(t);return scene.print(w,h,frame);}
 // Seven staggered spatial samples spread over the fast part of the ride.
 Frame film(w,h);
 for(int i=0;i<7;i++){
   Tower scene;scene.build(t+shutter*(i-3)/(7.f*143.f));
   Frame pass=scene.print(w,h,frame,1,((i*3)%7-3)/7.f,((i*5)%7-3)/7.f);
   for(int j=0;j<int(film.pix.size());j++)film.pix[j]+=pass.pix[j]*(1.f/7);
 }
 return film;
}
}
