#pragma once
#include "people.hpp"
namespace blueNote {
using namespace players;
const V mahogany=rgb(0xa9441c),amber=rgb(0xff962b),cream=rgb(0xf8dc9e),black=rgb(0x150f26),lilac=rgb(0x75438a),indigo=rgb(0x061867),azure=rgb(0x169de7),cobalt=rgb(0x114af4),lagoon=rgb(0x23bfd8);
struct Phrase{
 float f,step,lean,retract,tremble,pluck,lose;
 V base,bass,peg,hook,gaze;
 M tilt;
 Phrase(float t):f(t){
  step=ease(0,85,t,.34f);
  lean=s(13,62,t);retract=s(82,117,t);
  tremble=.104f*bell((t-89)/21.f)*sinf(.437f*t);
  pluck=pulse(57,83,93,118,t);
  lose=s(68,120,t);
  base={-1.45f+.386f*step,0,-1.73f+2.23f*step};
  float r=sin(step*3.92f*pi);
  bass=base+V{1.135f-.126f*retract,.169f+.087f*abs(r),.168f};
  tilt=rz(.114f-.328f*lean+.17f*retract+tremble*.47f)*ry(-.169f+.266f*lean);
  peg=bass+tilt*V{.022f,2.978f,.051f};
  hook=peg+tilt*V{.174f,.116f,.041f};
 }
 V at(V q)const{return bass+tilt*q;}
};
void hall(Stage&d){
 d.grid(WOOD,24,14,[&](float u,float v){V p{u*24-12,-.01f,12*v-6};return Vertex{p,rgb(0x492134),p};});
 for(int j=-11;j<12;j++){
   d.grid(VELVET,13,9,[&](float u,float v){
    V p{.61f*(j+1.018f*u),6.24f*v,-4.907f+.242f*cosf(tau*u)+.148f*sin(5*v+2.99f*j)};
    return Vertex{p,mix(rgb(0x6c2042),lilac,rnd(j+32)),p};});
 }
 for(int j=-4;j<=4;j++){
    V c{1.49f*j,.124f,-3.67f};
    turn(d,GOLD,c,{},gold,{{-.12f,.227f},{.018f,.21f},{.071f,.033f},{2.031f,.027f}},10);
    for(int k=-2;k<=2;k++){
      V p=c+V{k*.134f,2.17f-.153f*abs(k),0};
      d.bar(GOLD,p,c+Y*1.39f,.03f,gold);
      d.ell(LAMP,p,{.051f,.17f,.068f},mix(amber,cream,rnd(j*13+k))*1.47f,{},11);
    }
 }
 V c{-.517f,.01f,.376f};
 d.ell(VELVET,c,{2.66f,.024f,1.88f},wine,{},61);
 for(int i=0;i<3;i++)d.tube(THREAD,117,8,[&](float t){return c+V{(2.27f+.071f*i)*cosf(t*tau),.021f,(1.584f+.053f*i)*sinf(t*tau)};},gold,.014f);
}
constexpr float bassH=1.765f;
float outline(float y){
 float t=2*y-1;
 return sqrtf(max(.0005f,1-t*t))*(.484f-.089f*t-.188f*bell((t-.023f)*4.4f)+.095f*bell((t+.58f)*3.17f)+.072f*bell((t-.514f)*3.99f));
}
void instrument(Stage&d,const Phrase&a){
 auto shell=[&](float u,float y){
    float r=outline(y),b=tau*u;
    return V{cosf(b)*r,y*bassH,sinf(b)*.183f};};
 d.grid(WOOD,38,69,[&](float u,float v){V q=shell(u,v);return Vertex{a.at(q),mahogany,q};},true);
 for(float h:{-1.f,1.f}){
   auto line=[&](float u,float v){float x=2*u-1;return V{x*outline(v),v*bassH,h*(.179f+.051f*(1-x*x)*sin(pi*v))};};
   d.grid(WOOD,29,58,[&](float u,float v){V q=line(u,v);return Vertex{a.at(q),mix(mahogany,amber,.22f+.43f*bell((u-.5f)/.41f)),q};});
   for(float j:{0.f,1.f})d.tube(WOOD,69,8,[&](float v){return a.at(line(j,v));},cream,.014f);
   auto soundHole=[&](float u){V q=line(.5f+h*(.284f+.078f*cosf(pi*u)),.358f+.267f*u);q.z=abs(q.z)+.004f;return a.at(q);};
   d.tube(WOOD,42,8,soundHole,ebony,.022f);
   for(float u:{0.f,1.f})d.ell(WOOD,soundHole(u),{.041f,.045f,.029f},black,a.tilt,12);
 }
 d.bar(WOOD,a.at({0,1.41f,.139f}),a.at({0,3.106f,.097f}),.111f,ebony,17,.066f);
 d.ell(WOOD,a.at({0,.283f,.244f}),{.109f,.268f,.061f},black,a.tilt);
 box(d,WOOD,a.at({0,.763f,.256f}),{.154f,.027f,.079f},cream,a.tilt);
 for(int i=0;i<4;i++){
   float x=i-1.5f;
   V bridge=a.at({.06f*x,.773f,.336f});
   d.bar(STEEL,a.at({.043f*x,.438f,.291f}),bridge,.006f,cream,6);
   d.bar(STEEL,bridge,a.at({.034f*x,2.97f,.161f}),.0057f,cream,6);
   V p=a.peg+a.tilt*V{0,x*.126f,0};
   float h=i%2?1.f:-1.f;
   d.bar(GOLD,p,p+a.tilt.x*(.206f*h),.029f,gold,9);
   d.ell(WOOD,p+a.tilt.x*(.201f*h),{.046f,.081f,.067f},black,a.tilt,14);
 }
 d.ell(WOOD,a.peg+a.tilt.y*.16f,{.094f,.232f,.098f},mahogany,a.tilt,22);
 d.tube(WOOD,32,9,[&](float t){float b=t*tau*1.479f;return a.peg+a.tilt*V{cosf(b)*.113f*t,.329f+.113f*sin(b)*t,.093f};},amber,.035f);
 d.bar(STEEL,a.bass,a.bass-Y*.18f,.019f,cream);
 for(int j=0;j<4;j++)d.ell(GOLD,a.at({.054f*(j-1.5f),.394f,.294f}),gray(.021f),gold,{},11);
}
void bassist(Stage&d,const Phrase&a){
 V hip=a.base+Y*(1.32f+.069f*abs(cosf(a.step*4*pi))-.172f*a.pluck);
 M R=rz(.134f-.218f*a.lean+.143f*a.lose)*ry(.312f);
 for(int j=0;j<2;j++){
    float h=j*2-1;
    float cycle=a.step*2+.5f*j,u=frac(cycle),swing=s(.54f,1.f,u);
    float place=sat((floorf(cycle)+swing-.5f*j+.25f)*.5f);
    V foot=V{-1.45f+.386f*place+.229f*h,.116f+.257f*sin(pi*swing),-1.73f+2.23f*place+.146f*h};
    V start=hip+R.x*.17f*h,k=knee(start,foot,.679f,.687f,Z+X*h*.24f);
    anatom(d,CLOTH,start,k,black,.161f,.126f);anatom(d,CLOTH,k,foot,black,.136f,.089f);
    d.ell(GLAZE,foot+Z*.095f,{.136f,.107f,.239f},ebony,ry(h*.216f),21);
    d.ell(GLAZE,foot+Z*.227f,{.134f,.083f,.108f},ivory,ry(h*.216f),15);
 }
 V shoulder=hip+R.y*.85f;
 d.grid(CLOTH,46,33,[&](float u,float v){
    float x=sinf(tau*u),z=cosf(tau*u),w=.351f+.067f*cosf(tau*v)+.081f*s(.22f,0.f,v);
    V q{w*x,1.219f*v-.234f,w*.716f*z};return Vertex{hip+R*q,abs(x)<.36f&&z>0?ivory:cream,q};},true);
 for(float h:{-1.f,1.f}){
   d.ell(SILK,hip+R*V{h*.174f,.698f,.265f},{.08f,.349f,.062f},black,R*rz(-.386f*h));
   d.ell(SILK,hip+R*V{h*.091f,.859f,.324f},{.104f,.071f,.069f},wine,R);
   V p=shoulder+R.x*h*.366f;
   V hand=h<0?a.at({-.685f+.16f*a.lose,.904f,.465f}):a.at({-.102f,2.236f,.173f});
   if(h<0){
     V finish=a.at({.569f,.982f,.389f});
     V bow=norm(finish-hand);
     V frog=hand-bow*.167f;
     d.tube(WOOD,23,6,[&](float t){return bez(frog,mix(frog,finish,.54f)+Y*.146f,finish,t);},ebony,.015f);
     d.bar(THREAD,frog,finish,.013f,cream,7);
     d.ell(METALDARK,frog,{.081f,.038f,.049f},black,orient(bow)*ry(pi/2),16);
   }
   V e=knee(p,hand,.641f,.697f,X*h*.467f-Y+Z*.849f);
   anatom(d,CLOTH,p,e,cream,.146f,.128f);anatom(d,CLOTH,e,hand,cream,.132f,.091f);
   finger(d,FLESH,hand,h<0?a.tilt*ry(1.44f)*rx(-.48f):orient(hand-e)*rx(.36f),h,copper,1.067f,.96f);
   d.ring(SILK,mix(hand,e,.167f),orient(e-hand),.107f,.025f,black,21,6);
 }
 d.ell(CLOTH,shoulder+R.y*.114f,{.401f,.078f,.314f},cream,R,24);
 V head=shoulder+R*V{0,.448f,.152f};
 M B=R*ry(.536f*a.lean-.29f*a.lose)*rx(.18f-.422f*a.pluck+.296f*a.lose);
 anatom(d,FLESH,shoulder,head,copper,.127f,.12f);
 visage(d,head,B,copper,ebony,1.17f,false,.491f,1-.919f*pulse(78,85,90,94,a.f),.11f+.536f*a.pluck);
 M T=B*rz(.152f+.086f*a.pluck);
 V cap=head+T.y*.29f;
 d.ell(VELVET,cap,{.507f,.048f,.462f},black,T,34);
 turn(d,VELVET,cap,T,black,{{0,.363f},{.34f,.321f},{.367f,.24f},{.294f,.001f}});
 turn(d,SILK,cap,T,wine,{{.031f,.357f},{.112f,.355f}});
}
}
namespace blueNote {
const V casePos{1.678f,.092f,1.566f};const M caseB=ry(.212f);
void velvetCase(Stage&d){
 auto profile=[](float t){float r=cosf(t);return V{1.416f*r,0,.657f*sinf(t)*(1-.449f*r-.323f*bell((r+.066f)/.244f))};};
 for(int j=0;j<2;j++){
   V c=casePos+caseB*V{0,j*.107f,-j*.591f};
   M B=caseB*rx(j*1.326f);
   d.grid(VELVET,74,7,[&](float u,float v){
      V q=profile(tau*u)*(v*.989f);
      return Vertex{c+B*q,lilac,q};},true);
   d.grid(CLOTH,74,4,[&](float u,float v){
      V q=profile(tau*u)+Y*(.213f*v-.052f);
      return Vertex{c+B*q,v>.71f?mahogany:black,q};},true);
   d.tube(GOLD,74,7,[&](float t){return c+B*(profile(tau*t)+Y*.169f);},gold,.018f);
   if(!j)for(float x:{-.54f,.35f}){
      V q=profile(acosf(x))+Y*.031f;
      box(d,GOLD,c+B*q,{.069f,.086f,.05f},gold,B);
   }
 }
}
void tubeGlass(Stage&d,V mid,V axis,V hue,float h,float r,float roll){
 M R=orient(axis,Z)*rz(roll);
 if(control){
   d.bar(MATTE,mid-axis*h,mid+axis*h,r,hue,8);
   d.ell(MATTE,mid+axis*h,{r,r,.009f},hue,R,8);
   d.ell(MATTE,mid-axis*h,{r,r,.009f},hue,R,8);
   return;
 }
 constexpr float profile[7][2]={{-.92f,1},{.92f,1},{1,.86f},{1,.42f},{-1,.42f},{-1,.86f},{-.92f,1}};
 d.grid(JEWEL,8,6,[&](float u,float v){int i=int(v*6+.31f);
   float x=profile[i][1],y=profile[i][0];
   V q{cosf(tau*u)*x,sinf(tau*u)*x,y};
   return Vertex{mid+R*(q*V{r,r,h}),hue,q};},true,true,.706f);
}
constexpr int count=25;
array<V,count+1> route(const Phrase&a,int slot,bool caught){
 float x=slot*.181f,spread=s(0,51,a.f);
 V top{x,4.718f,.047f};
 V peg=a.hook+V{.073f*(slot-3),.007f,.058f*(slot-3)};
 float flank=slot<0?-1.f:1.f;
 float reach=s(3.19f,.33f,abs(x))*spread;
 float co=slot<0?2.193f:1.326f;
 V q{flank*(max(co-abs(x),0.f)+.103f*sinf(.147f*a.f+slot))*.913f,0,.18f};
 auto spline=[&](float t){
   if(caught){
     float hook=s(13,49,a.f);
     V p=top-Y*4.537f*t;
     V tap=peg+V{.459f+.176f*sinf(a.f*.108f),-2.75f,.591f};
     V live=t<.347f?mix(top,peg,t/.347f):bez(peg,peg+V{.827f,-.574f,.19f},tap,(t-.347f)/.653f);
     return mix(p,live,hook);
   }
   float row=sin(t*pi*.589f)*(.88f+.116f*cosf(slot*.489f));
   V away=q*(row*reach)+V{.062f*sin(.117f*a.f-.63f*slot+2.7f*t),0,.04f*sin(5*t-.025f*a.f)};
   if(t>.342f)away.x+=flank*reach*max(0.f,co-abs(x))*.32f*s(.342f,.546f,t);
   return top-Y*4.532f*t+away*min(1.f,3.6f*t);
 };
 array<V,count+1> p{};
 constexpr float pitch=.177f;
 p[0]=top;int next=1;
 V prev=top;float len0=0;
 for(int j=1;j<=104&&next<=count;j++){
   V q=spline(j/104.f);
   float len1=len0+len(q-prev);
   while(next<=count&&next*pitch<=len1){
    p[next]=mix(prev,q,(next*pitch-len0)/(len1-len0));next++;
   }
   prev=q;len0=len1;
 }
 while(next<=count){p[next]=p[next-1]-Y*pitch;next++;}
 return p;
}
void rain(Stage&d,const Phrase&a){
 for(int slot=-25;slot<=25;slot++){
   if(slot==-1||slot==0)continue;
   bool caught=slot>=1&&slot<=5;
   auto p=route(a,slot,caught);
   for(int i=0;i<count;i++){
     int seed=51*(slot+29)+i;
     float breakAt=59.5f+2.73f*slot+1.257f*(count-1-i);
     float drop=a.f-breakAt;
     V center=mix(p[i],p[i+1],.5f),axis=norm(p[i]-p[i+1]);
     V hue=mix(cobalt,lagoon,.63f*rnd(seed));
     if((i+slot)%5==0)hue=indigo;
     if(caught&&drop>0){
       auto src=route(Phrase(breakAt),slot,true);
       V start=(src[i]+src[i+1])*.5f;
       V t=casePos+caseB*V{.993f*bipolar(seed+234),.081f+.089f*rnd(seed+6),.239f*bipolar(seed+27)};
       float flight=sqrtf(max(.01f,start.y-t.y)/.0051f);
       float u=sat(drop/flight),spin=drop*.227f;
       center=mix(start,t,u);center.y=mix(start.y,t.y,u*u);
       center.x+=.193f*sin(pi*u)*bipolar(seed+2);
       float recoil=drop-flight;
       if(recoil>0){
         float b=sat(recoil/8.4f);
         center.y+=.194f*sin(pi*b);center.z+=.091f*sin(pi*b);spin=min(spin,(flight+8.4f)*.227f);
       }
       V sideways=ry(seed*1.42f+spin)*X;
       axis=norm(mix(ry(2*spin)*rz(spin)*axis,sideways,s(flight,flight+8.f,drop)));
     }else d.bar(THREAD,p[i],p[i+1],.0087f,cream,5);
     float rad=(caught?.047f:.038f)*(1+.12f*rnd(seed+3));
     if(caught&&i==count-1&&drop>0)d.ell(GOLD,center-axis*.087f,gray(.063f),gold,{},12);
     tubeGlass(d,center,axis,hue,.077f,rad,5*rnd(seed+5)+.039f*a.f);
   }
   if(!caught||a.f<59.5f+slot*2.73f)d.ell(GOLD,p[count],gray(.061f),gold,{},12);
 }
}
}
void blueRoom(Stage&d){
 using namespace blueNote;
 Phrase a(d.frame);
 float linger=s(29,110,a.f),push=s(3,74,a.f);
 V target{-.2f+.708f*linger,1.824f-.089f*linger,.08f+.89f*push};
 d.view(target+V{1.439f-2.966f*linger,1.006f+.759f*linger,9.87f},target,7.818f-.639f*push+.481f*linger,target,36,.044f-.067f*linger);
 d.sun({.718f,1.091f,.684f},target,9.96f);
 d.key={1.22f,.843f,.598f};d.edge={.26f,.686f,1.187f};d.fill=.166f;d.ambient=.26f;d.sky=rgb(0x758cd9);d.ground=rgb(0xb67395);d.grain=1.9f;d.vignette=.649f;d.bloom=.067f;d.softness=.183f;
 d.fogColour=rgb(0x151438);d.fogEnd=7.41f;d.fogStart=.987f;d.fogAmount=.47f;d.keep=1.32f;
 d.horizon=rgb(0x481638);d.zenith=rgb(0x151633);
 hall(d);velvetCase(d);bassist(d,a);instrument(d,a);rain(d,a);
}
