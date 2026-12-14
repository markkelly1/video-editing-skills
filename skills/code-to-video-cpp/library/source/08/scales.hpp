// D. A Cubist fish market. The fish and the lemon trade places.
#pragma once
#include "media.hpp"
namespace poissonnier {
enum {Billow=1,Sky,Sea,Sail,House,Roof,Tile,Table,Cloth,Foot,Stand,Arm,Pan,Face,Needle,Ticks,Dark,Body,Scale,Fin,Eye,Mouth,Branch,Citrus,Green,Trim,Seam,Dot,Sun,Edge};
const V ink=col(0x16133a),cream=col(0xffe7b6),navy=col(0x1c2770),cobalt=col(0x204dcb),turq=col(0x03b8bd),coral=col(0xfc5031),gold=col(0xfab40b),red=col(0xcc261a),green=col(0x297b3b),slate=col(0x443678);
constexpr float armLen=1.337f,panHeight=.06f;
float pivot(float t){
 struct Key{float t,p;};
 constexpr Key keys[]={{0,.06f},{.086f,.121f},{.154f,.035f},{.20f,.107f},{.254f,-.129f},{.31f,.325f},{.388f,.038f},{.454f,-.113f},{.529f,.061f},{.563f,.027f},{.611f,.229f},{.645f,.191f},{.68f,-.31f},{.731f,-.037f},{.786f,-.231f},{.837f,-.09f},{.892f,-.19f},{.946f,-.123f},{1,-.156f}};
 for(int i=1;i<size(keys);i++){
  if(t<=keys[i].t)return mix(keys[i-1].p,keys[i].p,smooth(keys[i-1].t,keys[i].t,t));
 }
 return keys[size(keys)-1].p;
}
V pan(float t,int h){
 float dy=pivot(t);
 return V{h*sqr(sq(armLen)-sq(dy)),panHeight+h*dy,0};
}
float dish(float x,float z){
 float a=sat(sq(x/1.143f)+sq(z/.68f));
 return .144f*a*(.31f+.69f*a);
}
void block(Screen&r,int id,V p,V size,V pigment,Basis b={},float shear=0){
 for(int k=0;k<3;k++)for(int h:{-1,1}){
  V n=(k==0?X:k==1?Y:Z)*h,ex=k==0?Z:X,ey=k==1?Z:Y;
  float sx=dot(ex,size),sy=dot(ey,size);
  r.patch(id,2,2,[&](float u,float v){
   V q=(n*.5f+ex*(u-.5f)+ey*(v-.5f))*size;
   q.x+=shear*q.y;
   return Sample{p+b(q),pigment,u*sx,v*sy};
  });
 }
}
float needleAngle(float t){
 // Give the pointer its own inertia. Integrate from rest on a fixed
 // clock so even a single requested frame includes all earlier shocks.
 constexpr float w=85.f,damping=.53f,step=1.f/1716;
 float a=-3.91f*pivot(0),v=0;
 int n=lroundf(t/step);
 for(int i=1;i<=n;i++){
  float goal=-3.91f*pivot(i*step);
  v+=step*(w*w*(goal-a)-2*damping*w*v);
  a+=step*v;
 }
 return a;
}
void balance(Screen&r,float t){
 V root={0,-.506f,-.012f};
 Basis b=Basis{}.turn(Z,asinf(pivot(t)/armLen));
 block(r,Foot,{0,-1.026f,0},{1.826f,.174f,1.018f},navy,Basis{}.turn(Y,.074f));
 block(r,Foot,{0,-.899f,0},{1.457f,.126f,.844f},coral,Basis{}.turn(Y,.074f));
 r.patch(Stand,8,4,[&](float u,float v){
  V q=V{c(tau*u),0,s(tau*u)};
  return Sample{Y*(-.884f+v*1.06f)+q*V(.391f-.237f*v,.0f,.369f-.183f*v),gold,u,v};
 },true);
 for(float z:{-.241f,.205f})for(float y:{-.036f,.148f}){
  block(r,Arm,root+V{0,y,z},{2*armLen+.12f,.104f,.096f},y<0?red:coral,b);
 }
 for(int h:{-1,1}){
  V p=pan(t,h);
  block(r,Arm,p-Y*.321f,{.124f,.544f,.475f},navy);
  for(float y:{-.594f,-.417f}){
   r.ball(Trim,p+V{0,y,.247f},V(.089f,.087f,.047f),gold,{},11);
   r.ball(Dark,p+V{0,y,.289f},V(.039f,.042f,.015f),ink,{},9);
  }
  r.patch(Stand,12,5,[&](float u,float v){
   float radius=.084f+.32f*v*v;
   return Sample{p+V{radius*c(tau*u),-.27f+.253f*v,radius*.78f*s(tau*u)},gold,u,v};
  },true);
  auto bowl=[&](float u,float v){
   float x=1.167f*c(tau*u)*v,z=.701f*s(tau*u)*v;
   return p+V{x,dish(x,z),z};
  };
  r.patch(Pan,22,8,[&](float u,float v){return Sample{bowl(u,v),cream,u,v};},true);
  r.patch(Trim,22,3,[&](float u,float v){
   V q=bowl(u,1-v*.12f)-Y*(v*.13f);
   return Sample{q,mix(coral,red,v),u,v};
  },true);
  r.pipe(Dark,[&](float u){return bowl(u,1);},[&](float u){return .016f;},ink,22,6);
 }
 V dial={0,-.361f,.421f};
 r.ball(Dark,dial,{.514f,.509f,.115f},ink,{},24);
 r.patch(Face,42,8,[&](float u,float v){
  V q={.438f*v*c(tau*u),.438f*v*s(tau*u),.119f};
  return Sample{dial+q,cream,u,v};
 },true);
 for(int j=-7;j<=7;j++){
  float a=1.722f*j/7;
  V d={s(a),c(a),0};
  r.link(Ticks,dial+Z*.126f+d*(j%2?.361f:.319f),dial+Z*.127f+d*.411f,j%2?.009f:.015f,ink,2,5);
 }
 float ang=needleAngle(t);
 V tip={s(ang),c(ang),0};
 r.pipe(Needle,[&](float u){return dial+Z*.159f+tip*(u*.533f-.147f);},[&](float u){return .04f-.034f*u;},red,3,6);
 r.ball(Dark,dial+Z*.191f,V(.057f,.057f,.026f),ink,{},11);
}
struct Fish{
 static constexpr int N=144;
 struct Part{V p;Basis axis;};
 array<Part,N+1> spine;
 V root;
 float t,flight,wob,roll,air;
 float endTime=.643f,startTime=.31f;
 Fish(float t):t(t){
  flight=sat((t-startTime)/(endTime-startTime));air=hump(flight);
  float w=max(.0f,t-endTime);
  wob=s(53*w)*expf(-11*w);
  float whip=bell(.247f,.038f,t)-.9f*bell(.305f,.027f,t);
  float yaw=-.072f-.335f*air+.114f*s(19*t);
  float head=.047f*s(18*t)+.412f*bell(.332f,.071f,t)-.334f*bell(.579f,.068f,t)+.197f*wob;
  float amplitude=.137f+.218f*air+.123f*bell(.267f,.085f,t);
  // Turn the ventral stripe into the sun at the top of the arc,
  // then recover to a level flank before meeting the tray.
  roll=.118f*s(29*t)+.164f*wob+air*(.307f*s(7*flight-.09f)-.413f*bell(.482f,.244f,flight));
  for(int i=0;i<=N;i++){
   float x=(i-N/2)*2.64f/N;
   float tail=smooth(.218f,-1.26f,x);
   float sweep=yaw+tail*(amplitude*1.61f*s(31*t+x*3.4f)+.525f*wob);
   float pitch=head+tail*(-.242f-1.044f*whip+.321f*s(28*t+5*x)+.421f*air*c(7*x+19*t)-.733f*wob);
   V main=unit(V(c(pitch)*c(sweep),s(pitch),-c(pitch)*s(sweep)));
   V up=unit(cross(Z,main));
   V side=cross(main,up);
   spine[i].axis=Basis{main,up,side}.turn(main,roll+.356f*tail*s(26*t+3*x));
  }
  spine[N/2].p={};
  for(int h:{-1,1})for(int i=N/2+h;i>=0&&i<=N;i+=h){
   spine[i].p=spine[i-h].p+(spine[i-h].axis.x+spine[i].axis.x)*(h*1.32f/N);
  }
  // Solve for the supporting point, including the bent tail and the pan's rolled lip.
  float floor=-1.f;
  for(int test=0;test<2;test++){
   float bodyHeight=0,tailHeight=0;
   auto contact=[&](V q){
    float x=q.x+.037f,z=q.z;
    float edge=sqr(sq(x/1.167f)+sq(z/.701f))-1;
    // Include the rolled rim. Outboard tips may hang past it.
    return dish(x,z)+.016f*sqr(1-sq(edge/.018f))-3.7f*max(0.f,edge)-q.y;
   };
   for(int j=0;j<88;j++)for(int i=0;i<64;i++)
    bodyHeight=max(bodyHeight,contact(body(j/87.f,tau*i/64.f)));
   for(int h:{-1,1})for(int i=0;i<=9;i++)for(int j=0;j<=9;j++)
    bodyHeight=max(bodyHeight,contact(pectoral(h,i/9.f,j/9.f)));
   for(int x=0;x<=8;x++)for(int y=0;y<=18;y++){
    float u=x/8.f,v=y/18.f,g=2*v-1;
    V q=point({-.648f-u*(.299f+.283f*abs(g)),(.077f+.326f*u)*g,.059f*s(20*t+6*v)*u});
    tailHeight=max(tailHeight,contact(q));
   }
   floor=max(bodyHeight,tailHeight);
   float slack=.022f+.293f*bell(.301f,.039f,t);
   if(test==0&&tailHeight-bodyHeight>slack){
    float d=-.817f*(tailHeight-bodyHeight-slack)*(1-air);
    for(auto& p:spine){p.p=rot(p.p,Z,d);p.axis=p.axis.turn(Z,d);}
   }else break;
  }
  float k=flight;
  V p=t<startTime?pan(t,-1):t>endTime?pan(t,1):mix(pan(startTime,-1),pan(endTime,1),k);
  float bounce=.201f*bell(.709f,.026f,t)*hump(sat((t-.667f)/.088f));
  p.y+=mix(floor,.471f,smooth(.0f,.32f,air))+1.742f*air+bounce+.178f*bell(.397f,.053f,t)*smooth(.31f,.35f,t);
  root=p+V(.037f,0,.173f*air);
 }
 Part frame(float x)const{
  float k=clamp(N*.5f+x*(N/2.64f),0.f,N-.0001f);
  int i=int(k);float f=k-i;
  auto&a=spine[i];auto&b=spine[i+1];
  return {mix(a.p,b.p,f),{mix(a.axis.x,b.axis.x,f),mix(a.axis.y,b.axis.y,f),mix(a.axis.z,b.axis.z,f)}};
 }
 V point(V q)const{
  Part p=frame(q.x);
  return root+p.p+p.axis.y*q.y+p.axis.z*q.z;
 }
 V pectoral(int h,float u,float v)const{
  // Sweep the lower rays clear at impact. The same moving vertices
  // drive the support solve and the visible paint planes.
  float fold=smooth(.559f,.641f,t)*smooth(.793f,.718f,t);
  V delta=V{-.38f-.128f*v,-.246f*v+.044f*s(6*t),h*(.141f+.045f*fold+.048f*s(27*t))};
  V q=V(.464f,-.042f,h*.225f)+rot(delta,Z,-fold*(h>0?.501f:.453f))*u;
  return point(q);
 }
 float radius(float u)const{return .429f*powf(hump(u)+.0001f,.661f)*(.39f+.79f*u)+.065f*(1-u);}
 V body(float u,float phi)const{
  float x=-.754f+1.755f*u;
  float h=radius(u);
  float w=.728f*h;
  float y=.015f*s(4.75f*u)+h*c(phi);
  float z=w*s(phi);
  return point({x,y,z});
 }
};
void mackerel(Screen&r,float t){
 Fish f(t);
 auto P=[&](V q){return f.point(q);};
 r.patch(Body,29,21,[&](float u,float v){
  return Sample{f.body(u,v*tau),col(0x1faea8),u,v};
 },false,true);
 // Diamond iron scales catch alternating strokes of chalk and cobalt.
 for(int h:{-1,1}){
  for(int i=0;i<10;i++)for(int j=0;j<5;j++){
   float u=.135f+.056f*i+.026f*(j%2),phi=.782f+.396f*j;
   if(u>.695f)continue;
   Rng R{uint32_t(i*41+j*19+27)};
   V a=j==0?navy:j==1?cobalt:j==2?turq:j==3?col(0x77dcbe):cream;
   a=mix(a,R()<.4f?ink:cream,R(0,.38f));
   r.patch(Scale,4,3,[&](float x,float y){
    float q=u+.041f*(2*x-1);
    float g=phi+.209f*(y*2-1)*hump(x);
    V d=f.frame(-.754f+1.755f*q).axis.z*h;
    return Sample{f.body(q,g*h)+d*(.006f+.019f*hump(x)*hump(y)),a,x,y};
   });
  }
  auto arc=[&](float u,float phi,float rad,V a){
   r.pipe(Seam,[&](float v){
    float g=.584f+phi*v;
    float q=u-.077f*hump(v);
    return f.body(q,h*g)+f.frame(-.754f+1.755f*q).axis.z*(h*.021f);
   },[&](float v){return rad*(.21f+.92f*hump(v));},a,13,5);
  };
  arc(.79f,1.984f,.026f,ink);arc(.823f,1.862f,.016f,coral);
  V eye=P({.636f,.079f,h*.237f});Basis B=f.frame(.636f).axis;
  V z=B.z*h;
  r.ball(Dark,eye,{.158f,.151f,.051f},ink,B,18);
  r.ball(Eye,eye+z*.043f,{.127f,.115f,.032f},gold,B,15);
  r.ball(Eye,eye+z*.065f,{.096f,.092f,.024f},cream,B,14);
  V shift=B.x*(.031f*c(12*t))+B.y*(.031f*s(13*t));
  r.ball(Dark,eye+z*.097f+shift,{.061f,.067f,.019f},ink,B,14);
  r.ball(Eye,eye+z*.115f+shift+B.y*.025f+B.x*.021f,V(.019f),cream,B,8);
  r.pipe(Mouth,[&](float u){
   float q=.881f+.119f*u;
   return f.body(q,h*(1.984f-.303f*u+.084f*s(pi*u)))+B.z*(h*.009f);
  },[&](float u){return .011f+.015f*hump(u);},ink,14,6);
  r.patch(Fin,9,9,[&](float u,float v){
   return Sample{f.pectoral(h,u,v),coral,u,v};
  });
 }
 // The tail is a continuous fork, driven by the same spine as the body.
 r.patch(Fin,8,18,[&](float u,float v){
  float g=2*v-1;
  float x=-.648f-u*(.299f+.283f*abs(g));
  float y=(.077f+.326f*u)*g;
  float z=.059f*s(20*t+6*v)*u;
  return Sample{P({x,y,z}),coral,u,v};
 });
 for(int j=0;j<2;j++){
  r.patch(Fin,13,6,[&](float u,float v){
   float x=(j?-.565f:-.19f)+u*(j?.327f:.598f);
   float q=(x+.754f)/1.755f;
   float y=f.radius(q)-.04f+(.096f+(j?.082f:.193f)*u)*v;
   return Sample{P({x-.131f*v,y,.056f*v*s(20*t)}),j?navy:coral,u,v};
  });
 }
}
void lemon(Screen&r,float t){
 constexpr float launch=.293f,arrive=.566f;
 float u=sat((t-launch)/(arrive-launch)),h=hump(u);
 V p=t<launch?pan(t,1):t>arrive?pan(t,-1):mix(pan(launch,1),pan(arrive,-1),powf(u,1.339f));
 float jolt=bell(.655f,.025f,t);
 float spin=6.021f*u+.144f+.184f*s(18*t)+.349f*jolt;
 Basis B=Basis{}.turn(Z,spin).turn(Y,.314f*s(22*t)-.12f*h);
 float l=.466f,w=.358f;
 float floor=sqr(sq(B.x.y*l)+sq(B.y.y*w)+sq(B.z.y*w));
 p.y+=.377f*h+floor+.16f*bell(.713f,.048f,t)+.077f*bell(.819f,.022f,t);
 p.z-=h*.113f;
 p.x+=.182f*s(14*t)*smooth(.616f,.75f,t);
 auto L=[&](V q){return p+B(q);};
 r.patch(Citrus,16,12,[&](float a,float b){
  float x=l*c(pi*b),rho=w*s(pi*b)*(1+.053f*s(tau*a+3*b));
  x+=.051f*pow4(c(pi*b))*c(pi*b);
  return Sample{L({x,rho*c(tau*a),rho*s(tau*a)}),col(0xffde06),a,b};
 },true);
 r.link(Branch,L({-.436f,0,0}),L({-.576f,.148f,.0f}),.019f,green);
 for(int k=0;k<2;k++){
  V a={-.532f,.111f,.0f},b={-.185f,.461f,.113f},d={k?-.721f:-.285f,k?.251f:.465f,k?-.129f:.229f};
  if(k)b={-.677f,.341f,-.114f};
  float flex=.061f*s(26*t+k);
  r.patch(Green,7,5,[&](float x,float y){
   float g=y*2-1;
   V q=bez(a,b,d,x)+V{g*.105f,.089f*g+.037f*abs(g),.115f*g+flex}*hump(x);
   q.z+=.281f*bell(.34f,.133f,u)*hump(x);
   q.y-=.264f*bell(.34f,.133f,u)*x;
   V world=L(q);
   // A soft blade deflects off the near rim rather than cutting through the tray.
   V off=world-pan(t,1);
   if(abs(off.x)<1.165f&&abs(off.z)<.659f)world.y=max(world.y,pan(t,1).y+dish(off.x,off.z)+.006f);
   return Sample{world,g<0?green:col(0x70ad26),x,y};
  });
 }
}
void market(Screen&r,float t){
 r.casts=false;
 for(int j=0;j<11;j++){
  float x=(j-5)*2.26f;
  block(r,Sky,{x,2.41f,-15.8f},{2.57f,15,.12f},j%3?col(0xa9ded8):col(0x96d9dd),{},.18f);
 }
 r.patch(Sun,29,8,[&](float u,float v){
  V p=V{-5.62f,1.99f,-13.86f}+V{c(tau*u),s(tau*u),0}*(.973f*v)+Z*(.179f*hump(v));
  return Sample{p,(p.x+.7f*p.y)<-3.87f?gold:col(0xffdf67),u,v};
 },true);
 r.patch(Sea,24,11,[&](float u,float v){
  return Sample{V{(u-.5f)*27,.67f-4.34f*v,-10.1f+v*8.24f},col(0x55c9c5),u,v};
 });
 Rng R{121};
 for(int j=0;j<98;j++){
  float x=R(-10,10)+.27f*s(7*t+j);
  float y=R(-3.16f,.56f),z=-10.1f+(.67f-y)*1.897f;
  float w=R(.12f,2.29f);
  V pigment=mix(col(0x0c4ea2),cream,R());
  r.patch(Sea,3,2,[&](float u,float v){
   return Sample{V{x+(u-.5f)*w,y+v*.096f*hump(u),z+.081f},pigment,u,v};
  });
 }
 for(int side:{-1,1})for(int j=0;j<11;j++){
  float x=side*R(5.27f,11.17f),y=R(1.01f,3.16f),z=R(-9.7f,-5.8f),w=R(1.04f,2.2f);
  V pigment=mix(col(0xe49e72),cream,R());
  Basis B=Basis{}.turn(Y,R(-.446f,.421f));
  block(r,House,{x,y-2.43f,z},{w,4.86f,.972f},pigment,B,R(-.124f,.124f));
  float quay=.668f-4.34f*(z+10.1f)/8.24f;
  block(r,Roof,{x,quay+.068f,z+.691f},{w+.413f,.277f,.863f},col(0x423876),B);
  block(r,House,{x+.281f*w,y+.138f,z-.221f},{.261f,.784f,.237f},cream,B);
  block(r,Roof,{x+.281f*w,y+.528f,z-.221f},{.323f,.119f,.276f},red,B);
  block(r,Roof,{x,y+.06f,z},{w+.332f,.227f,1.02f},j%2?col(0xbd3843):col(0xee773a),B.turn(Z,R(-.127f,.121f)));
 }
 for(int j=0;j<3;j++){
  V p={j*3.91f-4.25f,.0f,R(-9.07f,-7.21f)};
  if(j==0)p.z-=1.074f;
  p.y=.67f-4.34f*(p.z+10.1f)/8.24f+.111f;
  float height=j==0?.85f:1.456f;
  if(j==1)continue;

  // Leave clean sky over both catches as the camera arcs.
  p.x+=.359f*t+(j==2?1.322f:.52f);
  r.link(Dark,p,p+Y*(height+.1f)-X*.091f,.022f,navy);
  for(float h:{-1.f,1.f}){
   r.patch(Sail,5,4,[&](float u,float v){
    V a=p+Y*(.094f+height*v)+X*((.063f+u*(1-v)*height*.372f)*h-.091f*v)+Z*(.167f*hump(u)*(1-v));
    return Sample{a,h>0?cream:(j==0?coral:col(0xffd788)),u,v};
   });
  }
  r.patch(Roof,9,4,[&](float u,float v){
   return Sample{p+V{height*(u-.5f)*(1-.37f*v),.068f-.197f*v-.072f*hump(u),.078f+.123f*hump(u)},navy,u,v};
  });
 }
 // The diagonals in the harbour are repeated as seams in the canopy.
 for(int j=-7;j<=7;j++){
  r.patch(Billow,7,14,[&](float u,float v){
   float x=.746f*(j+u-.5f)+.384f*v;
   float y=2.765f-.016f*x+.317f*c(x*.927f)+.274f*bell(.0f,1.48f,x)+.123f*hump(u)*v+.027f*s(5*u+11*t+j)*pow4(v);
   float z=-1.738f+1.64f*v;
   y+=1.443f*(1-v)-.195f*smooth(.84f,1,v);
   return Sample{V{x,y,z},j%2?cream:coral,u,v};
  });
 }
 r.casts=true;
 r.patch(Cloth,23,16,[&](float u,float v){
  float x=(u-.5f)*11.1f,z=-2.34f+v*4.62f;
  return Sample{V{x,-1.129f+.023f*s(x*6)*s(z*2.1f),z},col(0xffc99d),x,z};
 });
 block(r,Table,{0,-1.352f,1.317f},{9.11f,.41f,.224f},red);
}
V pigment(const Hit&f,V p,float scuff){
 float u=f.u+.003f*scuff,v=f.v+.0021f*scuff;
 V a=f.a;
 switch(f.id){
 case Sea:{
  if(u>0&&u<1&&abs(f.a.y-201.f)<.004f){
   float q=.56f*u+.29f*v+.002f*scuff;
   if(q<.367f)a=col(0x1d9ab2);
   if(q>.515f)a=col(0x42bdca);
  }
  break;
 }
 case Body:{
  float phi=tau*v,y=c(phi)+.083f*s(17*u+phi);
  float g=fract(u*12+.419f*y);
  a=y>.688f?navy:y>.28f?cobalt:y>-.021f?turq:y>-.441f?col(0x87ded5):cream;
  if(y>.61f&&g<.144f)a=ink;
  if(u>.776f+.041f*y){
   a=y>.48f?col(0x156778):y>-.31f?col(0x67cab9):cream;
   if(u+.096f*y>.914f&&y>-.31f)a=col(0x44b4ac);
   if(y>-.36f&&y<-.083f&&u<.859f)a=col(0xff9472);
  }
  break;
 }
 case Fin:{
  float d=fract(11*v+.634f*u);
  if((d<.153f&&u>.17f)||u>.97f||v<.033f||v>.971f)a=ink;
  else if(d>.73f)a=gold;
  break;
 }
 case Scale:{
  if(u<.127f||v<.082f)a=navy;
  if(v>.834f&&u>.42f)a=cream;
  break;
 }
 case Citrus:{
  float x=fract(7*u+.65f*v),y=fract(6*v+.43f*u);
  a=v<.29f||u<.2f?col(0xffee32):col(0xffce01);
  if(v>.735f)a=gold;
  if(v-.523f*u<.124f&&v>.238f)a=col(0xfff799);
  if(sq(x-.5f)+sq(y-.5f)<.008f)a=col(0xe28609);
  break;
 }
 case Cloth:{
  float x=fract(.88f*u+.237f*v),y=fract(1.38f*v-.181f*u);
  a=mix(col(0xe2b082),col(0xffedbc),.28f*(x<.51f)+.41f*(y>.57f));
  if(x<.065f||y<.071f)a=col(0xd85648);
  if((x>.109f&&x<.132f)||(y>.129f&&y<.15f))a=col(0x3564ae);
  break;
 }
 case Billow:{
  if(v>.91f&&v<.934f)a=navy;
  break;
 }
 case Pan:{
  float c=fract(32*u);
  a=v>.84f?gold:v<.28f?col(0xffbd75):cream;
  if(v>.71f&&v<.767f)a=red;
  if(v>.79f&&c<.15f)a=ink;
  break;
 }
 case House:{
  float x=fract(u*1.539f),y=fract(v*1.163f);
  if(x>.37f&&x<.66f&&y>.314f&&y<.858f)a=navy;
  break;
 }
 }
 return a;
}
struct Brush{
 static constexpr int N=512;
 float tone[N*N];
 Brush(){
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   float x=.023f*i,y=j*.128f;
   float u=x+.144f*noise(y*.21f,x*.67f),v=y+.493f*noise(x*.313f,y*.227f);
   float k=noise(u*.443f,v*.39f);
   float scuff=.34f*k+.37f*noise(1.251f*u,2.84f*v)+.204f*noise(.67f*u,.941f*v);
   tone[i+j*N]=scuff+.044f*rnd(i,j)+.384f*smooth(.434f,.79f,scuff);
  }
 }
 float operator()(float x,float y)const{
  int i=int(N*fract(x)),j=int(N*fract(y));
  return tone[(i&511)+N*(j&511)];
 }
};
void draw(Screen&r){
 float t=r.t;
 float jump=hump(sat((t-.27f)/.395f)),side=smooth(.21f,.84f,t);
 V aim={mix(-.195f,.179f,side),.613f+.348f*jump,0};
 V eye={mix(-1.041f,1.027f,side),2.19f+.11f*jump,7.571f-.419f*side};
 r.lens(eye,aim,4.287f+.343f*jump,{-1.02f,1.71f,.732f},8.23f,unit(V{-.047f+.107f*side-.036f*s(6*t)*jump,1,0}));
 r.facets=!control;
 market(r,t);balance(r,t);lemon(r,t);mackerel(r,t);
 int stride=r.W;
 static Brush brush;
 r.print([&](const Hit&f,V n,V p,V dir,int i,int x,int y){
  if(!f.id)return cream;
  float wheel=f.id*.417f;
  float grit=.52f*noise(36*f.u,43*f.v)+1.27f*brush(f.u*.39f+.101f*f.v+wheel,f.v*.571f-.137f*f.u+wheel);
  V a=control?f.a:pigment(f,p,grit);
  float l=dot(n,r.light);
  float sh=r.shadow(p,.014f+.026f*(1-abs(l)));
  if(f.id==Sky||f.id==Sea||f.id==Sail||f.id==House||f.id==Roof||f.id==Billow)sh=1;
  if(control)return a*(.47f+.583f*sat(l)*sh);
  float tone=l*sh;
  V c=tone<-.323f?mix(navy,a,.46f):tone<.088f?mix(slate,a,.64f):tone<.36f?a*.883f:tone<.71f?a:mix(a,cream,.217f);
  if(f.id==Sky||f.id==Sea)c=mix(a,c,.26f);
  if(f.id==House||f.id==Billow||f.id==Sail)c=mix(c,a,.31f);
  if(sh<.49f){
   if(f.id==Citrus)c=mix(a,col(0xed7611),.613f);
   else c=mix(c,col(0x161b73),.38f);
  }
  if(f.id==Sun)c=a;
  c*=1+.158f*grit-.308f*r.cavity(i,r.F/(f.z*4.61f));
  if(f.id==Sky)c=mix(c,col(0xf3e6ba),.178f);
  if(f.id==Dark||f.id==Seam||f.id==Mouth||f.id==Ticks)c=ink;
  if(f.id==Eye)c=a;
  if(x>3&&y>3&&x<r.W-3&&y<r.H-3){
   float thick=(f.id==Sky||f.id==Sea||f.id==House||f.id==Billow||f.id==Roof||f.id==Sun)?0.f:1.f;
   float line=0;
   int width=grit>.161f?3:2;
   for(int j:{width,-width,stride*width,-stride*width}){
    float gap=r.hit[i+j].z-f.z;
    if(gap>.061f&&f.id!=Cloth&&f.id!=Pan)line=max(line,.841f);
    if(gap>.041f&&f.id!=r.hit[i+j].id&&f.id!=Cloth)line=max(line,.61f);
   }
   c=mix(c,ink,line*thick);
  }
  return c;
 },3.69f);
}
}
