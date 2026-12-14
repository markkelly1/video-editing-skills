// Transfer 253 - TENSOR / RADIUS
// True fixed drivetrain, hand-lofted forgings and five-lobed track blades.
// Modified version of the extracted Stage. World distances in mm. Y up, drive side +Z.
#include "studio.hpp"
#include <chrono>
#include <cstring>
using namespace std;
const float R=334.f,WB=976.f;
const V front{WB*.5f,R},rear{-WB*.5f,R};
const V bb{rear.x+391.495f,279.f}; // 395.34 centre span -> 98 pitches.
const V stAxis=norm(V{-.269f,1}),ha=norm(V{-.281f,1});
const V st=bb+stAxis*537.f,head{348,701},ht=head+ha*122.f;
const V ti{1,.968f,.896f},alloy{.94f,.985f,1.f},amber{1.f,.716f,.365f},bronze{1.f,.652f,.326f};
const V scarlet{1,.172f,.059f},copper{1,.406f,.175f},gun{.35f,.36f,.374f};
const V radial(float a){return {cosf(a),sinf(a),0};}
static float quint(float u){u=sat(u);return u*u*u*(10+u*(-15+6*u));}
static float ramp(float a,float b,float x){return quint((x-a)/(b-a));}
static float lum(V c){return dot(c,{.218f,.718f,.064f});}
enum {TITAN=101,SPIN,TURN,FORGE,ANOD,LINK,IRON,CARBON,RIM,SPOKE,TYRE,TAN,TAPE,SADDLE,VOID,LACQUE,STRIPE,DRILLED,SPOUT};

struct Track:Stage{
 using Stage::Stage;
 float g,span,rollAngle,frontTravel,speed,lightTravel,shutter,contrast;
 float cycle,crank,nearScale;
 int subs,step;
 V hero;
 bool wide=false;
 // Turn a bevelled, closed cross-section. Normalise segment tangents BEFORE blending
 // so that a 0.2 mm chamfer can remain tangent to a 25 mm land.
 template<class F>void lathe(int m,V p,V d,V tint,initializer_list<V> path,int nu,F deform,float twist=0){
   M A=orient(d)*rz(twist);int nv=int(path.size())-1;
   vector<V> slope;
   auto at=[&](int j){return path.begin()[j];};
   for(int j=0;j<=nv;j++){
     V q=at(j),a=norm(q-at(max(j-1,0))),b=norm(at(min(j+1,nv))-q);
     slope.push_back(norm(a+b));
   }
   grid(m,nu,nv,[&](float u,float v){
     int j=roundf(v*nv); V a=at(j),b=slope[j];
     V e=radial(u*tau);float h=deform(a,u*tau);
     V local=e*(h*a.x)+Z*a.y;
     V N=h==1.f?A*(e*b.y-Z*b.x):V{};
     return Vertex{p+A*local,tint*max(.014f,a.z==0.f?1.f:a.z),{a.x,a.y,u*tau},N};
   },true);
 }
 void turn(int m,V p,V d,V colour,initializer_list<V> path,int nu=48,float twist=0){
   lathe(m,p,d,colour,path,nu,[](V q,float a){return 1.f;},twist);
 }
 void drum(int m,V p,V axis,float radius,float start,float end,V c,float bevel=.45f,int sides=32){
   float b=min({radius*.45f,(end-start)*.47f,bevel});
   turn(m,p,axis,c,{{.001f,start},{radius-b*1.3f,start},{radius-b*.7f,start},{radius,start+b*.7f},{radius,start+b*1.25f},{radius,end-b*1.25f},{radius,end-b*.7f},{radius-b*.7f,end},{radius-b*1.25f,end},{.001f,end}},sides);
 }
 void recess(V p,V axis,float rad,float twist=0,int n=6){
   // bevel and flat walls of hex recess
   M A=orient(axis)*rz(twist);
   disc(VOID,p+axis*(rad*.045f),axis,rad*.925f,.06f,gun,.01f,n);
   grid(IRON,n,2,[&](float u,float v){
    V x=radial(u*tau);float k=v<.5f?1.f:.85f;
    return Vertex{p+A*(x*(rad*k)+Z*(v==.5f?.04f:.04f+.09f*rad)),alloy*(v<.5f?.75f:.085f),{u,v}};
   },true,false,.94f);
   grid(VOID,n,1,[&](float u,float v){
     return Vertex{p+A*(radial(u*tau)*(.852f*v*rad)+Z*.056f),gun,{u,v}};
   },true);
 }
 void screw(V p,V axis,float rad,V c=alloy,float b=0){
   drum(IRON,p,axis,rad,-.56f*rad,.15f*rad,c,.13f*rad,wide?12:24);
   recess(p+axis*(.15f*rad),axis,.5f*rad,b);
 }
 // An elliptic section aligned to the frame plane. The section may taper and move its crown.
 template<class P,class F>void aero(int m,V tint,int stations,int sides,P path,F profile,float bias=0){
   grid(m,sides,stations,[&](float u,float v){
     V p=path(v),h=profile(v);
     V t=norm(path(min(v+.0004f,1.f))-path(max(v-.0004f,0.f))),B=norm(cross(t,Z)),C=norm(cross(B,t));
     float a=u*tau,x=cosf(a),z=sinf(a),scale=1-bias*x;
     V q=p+B*(h.x*x)+C*(h.y*z*scale);
     return Vertex{q,tint*max(.05f,h.z==0?1.f:h.z),{v,a,0}};
   },true);
 }
 // Forged hubs. Bearings and shoulders rotate with the wheel. The bolt and
 // dropout stay in the fork, including the witness mark in the recessed cap.
 void hub(bool isFront,float theta){
   V p=isFront?front:rear;
   int n=wide?48:168;
   for(int j:{1,-1}){
     V d=Z*j;
     float z=isFront?50:60;
     V ax=p+d*z;
     drum(IRON,p,d,8,0,z+14,gun,.8f,24);
     // Deep dished flange sweeping into the barrel
     turn(TURN,p,d,alloy,{{34,-.25f},{36,.5f},{38,4},{37.8f,7.6f},{37.4f,8.1f},{36.6f,8.45f},{32.4f,8.5f},{30.7f,8.7f},{29.1f,9.6f},{27.8f,10.6f},{26,13},{24.5f,16.5f},{23.f,21},{21.f,26.1f},{20.5f,28.f},{20.5f,30.f},{20.9f,31.f},{21.8f,32.0f},{21.9f,33.0f},{21.4f,33.5f},{19.5f,33.5f},{19.25f,34.f},{19,35.2f},{18.6f,35.4f},{16.5f,35.4f},{16.3f,35.4f},{15.9f,35.0f},{15.5f,34.8f},{1,34.8f}},n,theta*j);
     if(!wide||isFront){
       turn(ANOD,p,d,scarlet,{{37.5f,7.9f},{37.9f,8.1f},{37.3f,8.7f},{36.8f,8.8f},{35.7f,8.8f},{35.5f,8.45f},{34,8.4f}},n);
       for(int i=0;i<10;i++){
         float a=theta+tau*(i+.24f)/10.f;
         V pivot=p+radial(a)*33.5f+d*8.52f;
         drum(IRON,pivot,d,1.62f,-.55f,.21f,alloy*.65f,.14f,wide?6:12);
         if(!wide)recess(pivot+d*.205f,d,.9f,a);
       }
       turn(ANOD,p,d,scarlet,{{20,27.4f},{20.94f,27.6f},{20.98f,28.f},{20.94f,30.0f},{20.6f,30.1f},{20,30.1f}},n);
       for(float k:{32.38f,32.87f})
          ring(IRON,p+d*k,orient(d),21.89f,.116f,gun,n,6);
       ring(TURN,p+d*9,orient(d),30.f,.281f,ti*.72f,n);
     }
     drum(IRON,p,d,16.1f,34.1f,36.7f,gun,.58f,n);
     drum(IRON,p,d,13.8f,36.3f,z-.8f,alloy*.45f,.74f,n);
     for(int k=0;k<2;k++)
       drum(IRON,p,d,14.6f,37.8f+2.6f*k,39.6f+2.6f*k,ti*.78f,.3f,n);
     drum(ANOD,p,d,14.9f,z-2.2f,z+.14f,scarlet,.4f,n);
     // Closed dropout forging with a relieved perimeter
     turn(FORGE,ax,d,ti,{{6,-.8f},{14,-.8f},{16,-.3f},{16.7f,.2f},{17.3f,1.4f},{17.4f,2.8f},{17.4f,10.1f},{17.3f,10.8f},{16.1f,12.1f},{14.75f,12.4f},{13.1f,12.4f},{12.8f,12.2f},{12.65f,11.6f},{12.5f,11.3f},{5.f,11.3f}},n);
     drum(IRON,ax,d,12.52f,11.13f,12.06f,gun,.13f,n);
     drum(ANOD,ax,d,12.2f,12.f,12.97f,scarlet,.15f,n);
     turn(TURN,ax,d,alloy,{{9,12.9f},{10.7f,12.9f},{11,13.23f},{11,13.71f},{10.82f,14.02f},{10.47f,14.12f},{9.6f,14.12f},{9.6f,14.12f},{9.16f,14.4f},{8.5f,15.07f},{8.49f,15.86f},{8.08f,16.9f},{7.24f,17.49f},{6.4f,17.53f},{4.56f,17.53f},{4.13f,17.38f},{3.9f,16.97f},{.001f,16.97f}},n);
     recess(ax+d*17.02f,d,4.21f,.17f);
     if(!wide){
       for(int i=0;i<24;i++){
         float a=tau*i/24+.06f;
         V x=radial(a),t=radial(a+pi/2);
         V ctr=ax+x*9.92f+d*14.125f;
         block(i==0?ANOD:IRON,ctr,{.4f,.12f,.023f},i==0?scarlet:gun,.016f,rz(a),1);
       }
       ring(IRON,ax+d*17.52f,orient(d),6.64f,.076f,gun,n,5);
       for(int k=0;k<5;k++)ring(IRON,ax+d*(4.2f+.69f*k),orient(d),17.4f,.094f,ti*.62f,n,5);
     }
   }
 }
 // Rolling radius 334. Deform the last 1.8 mm into the floor. All sidewalls,
 // blades, valves and shoulders use the same angular clock.
 void wheel(bool isFront,float theta){
   V c=isFront?front:rear;
   int n=wide?192:232;
   float rim=isFront?251.f:234.f;
   auto aPos=[&](float a,float r,float z){return c+radial(a)*r+Z*z;};
   array<V,11> rubber={V{309,-9.9f},V{312.5f,-11.8f},V{317,-12.91f},V{323,-12.8f},V{331.4f,-9.7f},V{335.8f,0},V{331.4f,9.7f},V{323,12.8f},V{317,12.91f},V{312.5f,11.8f},V{309,9.9f}};
   grid(TYRE,n,28,[&](float u,float v){
     V b=cat(rubber,v);V p=aPos(tau*u+theta,b.x,b.y);
     p.z*=1+.045f*s(25,0,p.y);p.y=max(0.f,p.y);
     return Vertex{p,W,{b.x,b.y,tau*u}};
   },true);
   for(int d:{-1,1}){
     // Spline from bead to lenticular inner edge
     array<V,12> rimSect={V{313.2f,9.8f},V{313.1f,12.4f},V{312.2f,13.1f},V{311.3f,13.38f},V{307.2f,13.55f},V{298,13.72f},V{284,13.87f},V{rim+24,13.21f},V{rim+12,10.52f},V{rim+5,7.23f},V{rim+.8f,3.25f},V{rim-.3f,-.1f}};
     grid(RIM,n,33,[&](float u,float v){
        V b=cat(rimSect,v);V p=aPos(tau*u+theta,b.x,b.y*d);
        return Vertex{p,W,{b.x,tau*u,v}};
     },true);
     ring(IRON,c+Z*(13.43f*d),{},308.64f,.32f,ti*.62f,n,6);
   }
   // Five closed, swept carbon blades with a rounded low-pressure edge,
   // twisted centre and tangent flare at both shoulders.
   for(int k=0;k<5;k++){
     float a=theta+k*tau/5;
     float swept=isFront?1.f:.86f;
     grid(SPOKE,wide?28:48,wide?28:42,[&](float u,float v){
       float angle=a+swept*(.284f*v+.12f*sinf(pi*v));
       float r=mix(24.f,rim+12.f,v);
       float width=17.74f+5*sinf(2.3f*v)+9*pow4(v)+2*pow8(1-v)+10*pow16(v);
       float h=6.8f+1.22f*cosf(pi*v)+1.58f*pow8(v);
       float q=u*tau,b=cosf(q);
       float dx=width*b,dy=h*sinf(q)*(1+.36f*b)+.086f*dx*sinf(v*pi);
       V p=aPos(angle,r,dy)+radial(angle+pi*.5f)*dx;
       return Vertex{p,W,{b,v,q}};
     },true);
   }
   V e=radial(theta+tau*.108f);
   drum(IRON,c,e,2.6f,rim-15.f,rim+1.2f,gun,.49f,12);
   drum(ANOD,c,e,3.53f,rim-18.f,rim-11.f,scarlet,.45f,12);
   drum(IRON,c,e,4.3f,rim-3.f,rim+2.6f,alloy*.67f,.8f,16);
   hub(isFront,theta);
 }
 void bicycle(){
   // Forged fork. Flatten into the dropout boss, bow gently around the tyre,
   // then merge in a common crown below the steerer bearing.
   for(int j:{-1,1}){
     V jz=Z*j,p=front+jz*56.f;
     auto fork=[&](float u){
       return bez(p-X*2.f+Y*8.f,p+V{-34,79,-16.f*j},head+V{36,-18,42.f*j},head-ha*11+jz*9.f,u);
     };
     aero(TITAN,ti,68,44,fork,[&](float v){
         return V{12.4f+7*s(.05f,.6f,v)+6*s(.7f,1.f,v),5.45f+4*s(.01f,.5f,v)+5*s(.75f,1,v),.8f+.2f*s(.015f,.09f,v)};
     },.19f);
     // fork boss relief and outer polished spline
     if(!wide){
       tube(FORGE,28,7,[&](float u){float v=u*.177f+.035f;return fork(v)+jz*(5.54f+4*s(.01f,.5f,v));},ti*.82f,.31f,.09f);
     }
   }
   aero(TITAN,ti,26,52,[&](float u){return head+ha*mix(-25.f,-2.f,u);},[](float v){return V{9.f+14.5f*s(0,.72f,v),9.f+15.f*s(0,.38f,v),1};});
   drum(IRON,head,ha,24.5f,-4,1,gun,1,48);
   drum(ANOD,head,ha,24.85f,-1.8f,.6f,scarlet,.3f,48);
   turn(TITAN,head,ha,ti,{{9,.3f},{25,.3f},{25.6f,1},{26,2},{26.2f,6},{24.8f,26},{23,56},{22.75f,79},{23.3f,104},{24,118},{23.9f,121},{23.4f,122},{22,122.2f},{10,122.2f}},56);
   // Down tube and top tube. Chord swells at the welds.
   aero(TITAN,ti,64,48,[&](float v){
       return bez(bb,bb+V{117,149},head+V{-122,-86},head+ha*32,v);
   },[&](float v){return V{28.f+5*sq(sinf(pi*v))+4*pow8(v),22.f+6*pow4(1-v)-1.4f*sinf(pi*v),1};},.13f);
   aero(TITAN,ti,32,44,[&](float v){return bez(st,st+V{180,6},ht+V{-121,-14},ht-ha*19,v);},
     [](float v){return V{14.72f+5.16f*pow4(v)+2.58f*pow8(1-v),16.78f+.99f*pow4(v)+1.9f*pow8(1-v),1};});
   // Seat mast
   aero(TITAN,ti,47,44,[&](float v){
     return bb+stAxis*(v*561.f)+X*(4*sinf(pi*v));
   },[&](float v){return V{20.4f+11*s(.6f,.07f,v),17.82f+5*s(.6f,.07f,v),1};},.09f);
   drum(TITAN,st,stAxis,18.85f,21,28,ti,.6f);
   drum(ANOD,st,stAxis,18.37f,28,30,scarlet,.38f);
   drum(IRON,st,stAxis,18.73f,30,42,gun,1.8f);
   drum(CARBON,st,stAxis,15.65f,40,137,W,1.6f);
   V fixing=st+stAxis*35-X*18;
   block(IRON,fixing,{6,7,12},gun,2.4f,rz(.27f));
   screw(fixing+Z*12,Z,4.4f);
   for(int k=0;k<4;k++)
      ring(IRON,st+stAxis*(58+k*4),orient(stAxis),15.74f,.51f,alloy*.42f,28,6);
   for(int j:{-1,1}){
     V a=rear+Z*(j*66.f);
     // The chain stays splay early for the tyre and curve back into the BB shell.
     aero(TITAN,ti,33,24,[&](float v){return bez(a, a+V{152,-26,-37.f*j},bb+V{-123,0,32.f*j},bb+Z*(25.f*j),v);},
       [](float v){return V{11.1f+5.1f*v,6.29f+3.2f*v,1};});
     aero(TITAN,ti,53,26,[&](float v){
       return bez(a,a+V{64,122,-22.f*j},st+V{-34,-46,34.f*j},st+Z*(j*8.f)-stAxis*20,v);
      },[](float v){return V{10.41f-2.04f*s(0,.3f,v)+2.15f*s(.76f,1,v),5.4f+1.73f*v,1};});
     V cres=a+V{11,2,0};
     ell(TITAN,cres,{19,12,6},ti,rz(.48f),22);
   }
   drum(TITAN,bb,Z,31.47f,-35.f,35.f,ti,2.f,48);
   bars();seat();drive();
 }
 void seat(){
   V c=st+stAxis*133;
   for(int j:{-1,1}){
     V z=Z*j;
     // forged cradle, two Ti rails
     tube(TURN,28,9,[&](float u){return bez(c+V{-96,33,41.f*j},c+V{-42,-6,16.f*j},c+V{55,-7,16.f*j},c+V{106,33,7.f*j},u);},ti,3.7f);
     block(IRON,c+z*15.f,{25,7,9},gun,4,rz(-.05f));
     screw(c+z*24.f,z,5.21f);
   }
   V centre=c+Y*32;
   // Compound curved leather cap and a fine laminate reveal
   array<V,12> saddle={V{-138,9,1},V{-134,9,44},V{-124,6,61},V{-105,3,69},V{-88,0,70},V{-61,-2,64},V{-31,-5,47},V{9,-5,30},V{64,-3,20},V{116,-4,18},V{134,-6,15},V{141,-10,1}};
   grid(SADDLE,34,80,[&](float u,float v){
      V b=cat(saddle,v);
      float a=tau*u,q=cosf(a),z=sinf(a);
      return Vertex{centre+V{b.x,b.y+(q*(10.7f+2.9f*s(.9f,.6f,v))-3.f*bell(z*3.2f)*s(1,.7f,v))*sqrtf(s(0,.09f,v)*s(1,.88f,v)),b.z*z},W,{q,v,z}};
   },true);
 }
 void bars(){
   V c=ht+ha*33.f;
   drum(IRON,ht,ha,21.8f,.1f,8.8f,gun,.86f,40);
   drum(TURN,ht,ha,20,8.7f,14.3f,ti,.82f,40);
   drum(IRON,ht,ha,21.3f,14.3f,53.6f,gun,1.7f,36);
   drum(TURN,ht,ha,18.6f,53,55.6f,ti,1,36);
   screw(ht+ha*55.4f,ha,5.7f);
   V pole=c+V{132,-8};
   aero(IRON,gun*1.15f,18,26,[&](float v){return mix(c,pole,v);},[](float v){return V{15.7f+2.f*sq(2*v-1),18.8f+1.5f*sq(2*v-1)};});
   drum(IRON,pole,Z,21.84f,-24,24,gun,1.8f,40);
   V bolt=pole+X*20.f;
   for(int j:{-1,1}){
      float z=j;
      V end=pole+V{-36,-151,z*183};
      array<V,12> points={pole,pole+V{1,-1,z*65},pole+V{7,-4,z*114},pole+V{27,-17,z*146},pole+V{65,-43,z*161},pole+V{99,-71,z*170},pole+V{110,-90,z*175},pole+V{105,-109,z*179},pole+V{88,-127,z*182},pole+V{60,-142,z*183},pole+V{15,-149,z*183},end};
      loft(TAPE,118,26,[&](float u){
        float radius=15.65f-3.43f*s(0,.34f,u)+2.17f*s(.29f,.303f,u);
        V tint=W*(.51f+.49f*s(.29f,.3f,u));
        return Vertex{cat(points,u),tint,gray(radius)};
       },Y);
      V d=norm(end-points[10]);
      drum(ANOD,end,d,14.5f,-2.91f,-.34f,scarlet,.28f,24);
      drum(IRON,end,d,14.34f,-.34f,2.8f,gun,1,24);
      drum(TURN,end,d,9.7f,2.8f,3.7f,ti,.4f,24);
      for(float k:{-1.f,1.f})screw(bolt+Z*(j*16.f)+Y*(12*k)-X*2,X,3.9f,ti);
   }
 }
 #include "drive.hpp"
 #include "lighting.hpp"
};
int main(int argc,char**argv){
 if(argc<5)return 2;
 Track a('a',atoi(argv[1]),atoi(argv[2]));
 for(int j=0;j<atoi(argv[4]);j++){
   auto m=chrono::steady_clock::now();
   a.shoot(atoi(argv[3])+j);
   fprintf(stderr,"frame %03d %.2fs\n",j+atoi(argv[3]),chrono::duration<double>(chrono::steady_clock::now()-m).count());
 }
}
