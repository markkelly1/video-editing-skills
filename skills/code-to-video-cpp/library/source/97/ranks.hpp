#include "athlete.hpp"
inline float track(float x,std::initializer_list<std::pair<float,float>> keys){
 auto a=keys.begin(),b=a+1;
 if(x<a->first)return a->second;
 for(;b<keys.end();a++,b++){
  if(x>b->first)continue;
  auto slope=[](auto l,auto r){return (r->second-l->second)/(r->first-l->first);};
  float d=b->first-a->first,t=(x-a->first)/d,m=a==keys.begin()?slope(a,b):slope(a-1,b),n=b+1==keys.end()?slope(a,b):slope(a,b+1);
  if(a!=keys.begin()&&slope(a-1,a)*slope(a,b)<=0)m=0;if(b+1!=keys.end()&&slope(b,b+1)*slope(a,b)<=0)n=0;
  return mix(a->second,b->second,curve(t))+t*(1-t)*d*((1-t)*m-t*n);
 }
 return (keys.end()-1)->second;
}
struct Ranks:Lab{
 float f;
 V H,G;
 const float plant=54,bar=1.36f;
 Ranks(int w,int h,float t):Lab(w,h),f(t*143){
  spans=true; stadium();
  if(!control)for(int n=-23;n<=50;n+=9)if(n<f-.05f)jump(n,true);
  jump(f,false);
  float run=min(f,plant),x=-3.59f+(run-plant)*.145f;
  float d=ease(26,81,f),follow=ease(86,144,f);
  V aim={x-.44f+1.88f*d+5.69f*follow,1.035f+2.03f*d+.945f*ease(90,109,f)-2.59f*ease(111,143,f),0};
  V offset={3.26f-6.6f*ease(-10,90,f)+1.83f*follow,1.28f-2.51f*d+2.81f*follow,5.2f+6.44f*d-6.76f*follow};
  cam.look(aim+offset,aim,41+12*d-9*follow,-.04f+.078f*d-.075f*follow);
  sun={unit(V(-1.1f,1,.55f)),{aim.x-1,1.8,0},14.6f,1520,.005f};
  stock={cam.focus,1.95f,13,.29f,.18f,.018f,1.14f,.86f,.73f};
  foot=V(.47,.36,.38);bounce=V(.49,.67,.8);sunlight=V(.83,.67,.52);rim=V(.87,.9,1);width=.105f;
  shoot(*this);
 }
 struct Pole{
  float a,b;V o;
  V at(float u)const{
   V d=V(-cosf(a),sinf(a),0),n=V(sinf(a),cosf(a),0);
   if(b<.001f)return o+d*(u*4);
   float t=(u*2-1)*b;
   return o+(d*(sinf(t)+sinf(b))+n*(cosf(t)-cosf(b)))*(2/b);
  }
 };
 void jump(float k,bool cast){
  Athlete actor(live,cast,k);
  float run=min(plant,k),air=ease(54,65,k),phase=run-50;
  float theta=track(k,{{0,-.212},{36,-.245},{54,-.078},{62,.15},{72,1.28},{81,2.51},{91,2.97},{103,1.65},{112,.81},{124,-.8},{134,-1.54},{143,-1.34}});
  float swing=pi*ease(74,92,k),drop=ease(91,135,k);
  Basis body=Basis{}.roll(theta).yaw(swing);
  V hr=V(-3.59f+(run-plant)*.145f,.94f-.039f*cosf((phase-2)*tau/10),0);
  float raise=ease(30,54,k);
  V hand=hr+V(-.075f+.122f*raise,.119f+.856f*raise,.0);
  float angle=mix(-.21f,.486f,raise),bend=0;
  Pole p={angle,bend,hand+V(cosf(angle)*4,-sinf(angle)*4,.179f)};
  if(k>=54){
   angle=track(k,{{54,.486},{64,.786},{75,1.176},{90,1.615},{94,1.646},{116,1.04},{139,.014},{143,.128}});
   bend=1.10f*(ease(54,70,k)-ease(70,90,k));
   p={angle,bend,{0,.049,.179}};
  }
  V top=p.at(1),forward=p.at(.879f);
  float leap=step(54,91,k);
  V pull={track(k,{{54,.001},{61,.178},{69,.412},{75,.329},{83,.158},{91,.081}}),track(k,{{54,-.51},{61,-.46},{69,-.33},{76,-.04},{83,.273},{91,.362}}) ,-.176f};
  V shoulder=top+pull;
  V fly=shoulder-body.y*.479f;
  V hip=mix(hr,fly,ease(52,56,k));
  if(k>91){
   float x=track(k,{{91,.334},{102,1.48},{118,2.86},{135,3.95},{143,4.10}});
   float y=track(k,{{91,4.887},{101,5.19},{112,4.772},{126,3.056},{135,.87},{138,.826},{143,.912}});
   hip={x,y,-.017};
  }
  H=hip;G=top;
  body.p=hip;
  actor.torso(body,.116f-.34f*ease(61,77,k)+.55f*ease(109,130,k),.73f-.42f*air);
  for(float sign:{-1.f,1.f}){
   V pivot=body.at(0,.455f,.157f*sign);
   float release=ease(sign<0?80:91,sign<0?94:101,k);
   V grip=sign>0?top:forward;
   float arm=track(k,{{80,-2.1},{93,-2.17},{101,-3.02},{110,-3.79},{119,-3.03},{132,-1.76},{143,-2.21}});
   V free=pivot+V(.52f*cosf(arm),.52f*sinf(arm),-.234f*sign);
   free.y=max(.844f,free.y);
   V bendArm=unit(mix(V(-1,-.21,sign*.31f),V(.24,-.31,-.9f*sign),ease(70,92,k)));
   actor.arm(pivot,mix(grip,free,release),bendArm,body.z,unit(p.at(.98)-top),release<.25f);
   V hipJoint=body.at(0,0,.088f*sign);
   float v=fract((phase+(sign<0?10:0))*.05f)*20;
   float dx=track(v,{{0,.335},{5,-.39},{8,-.691},{11,-.609},{14,.01},{17,.434},{20,.335}});
   float y=track(v,{{0,.097},{3.5,.097},{5,.163},{8,.46},{10,.624},{13,.511},{16,.284},{19,.123},{20,.097}});
   float sole=track(v,{{0,.004},{3,0},{6,-.64},{10,-1.17},{14,-.747},{18,.075},{20,.004}});
   V floorAnkle=V(hr.x+dx,y,sign*.11f);
   float thigh=sign>0?track(k,{{54,-.03},{61,-.46},{67,.24},{74,1.89},{82,3.031},{91,3.11},{103,1.043},{116,.271},{131,-1.317},{135,-2.21},{139,-2.51},{143,-2.366}}):
    track(k,{{54,1.296},{61,1.82},{69,2.07},{78,2.67},{88,3.17},{93,2.89},{103,.893},{115,.157},{132,-1.71},{135,-2.031},{138,-2.26},{143,-2.103}});
   float flex=sign>0?track(k,{{54,.631},{60,.657},{70,.86},{78,.208},{90,.087},{103,-.217},{117,-.811},{132,-.53},{136,-.862},{143,-1.33}}):
    track(k,{{54,1.97},{61,2.16},{69,1.15},{78,.38},{91,-.083},{102,-.142},{118,-.458},{135,-.37},{143,-.834}});
   V airAnkle=hipJoint+V(.447f*sinf(thigh)+.439f*sinf(thigh-flex),-.447f*cosf(thigh)-.439f*cosf(thigh-flex),-.033f*sign*ease(71,92,k));
   V ankle=mix(floorAnkle,airAnkle,ease(54,61,k));
   V bendLeg=unit(mix(X,xy(thigh-.5f*flex),ease(55,61,k))).operator*(cosf(swing))+Z*sinf(swing);
   Basis foot=Basis{}.roll(mix(sole,thigh-flex-1.16f+2.1f*ease(75,90,k),ease(54,63,k))).yaw(swing);
   if(k>120){ankle.y=max(.908f,ankle.y);foot=Basis{}.roll(mix(thigh-flex+.94f,-1.052f,ease(124,137,k))).yaw(swing);}
   actor.leg(hipJoint,ankle,bendLeg,body.z,foot);
  }
  if(!cast){
   for(int i=0;i<64;i++){
    int label=i>=55?0x302336:i%9==2?0xeb1c2a:0xffda58;
    live.tube(p.at(i/64.f),p.at((i+1)/64.f),.023f,.023f,Ink(label,20),9,false);
   }
   live.rod(p.at(.988),p.at(1.034),.025,Ink(0xfa2851,20),10);
   live.rod(p.at(.0),p.at(.025),.032,Ink(0x162130,20));
  }
 }
 void stadium(){
  auto&s=live;
  s.box({-2,-.12,0},{44,.232,34},Ink(0x2e4d62,1));
  for(int i=-6;i<=4;i++){
   s.box({-10,-.046f,i*1.4f},{21,.093,1.35},Ink(i==0?0xc64527:0x24455c,1));
   for(float k:{-1.f,1.f})s.box({-10,.003f,i*1.4f+.66f*k},{21,.004,.034},Ink(i==0?0xfcdfbb:0x768595,2));
  }
  for(int i=-20;i<1;i++){
    for(int j=0;j<5;j++)s.box({i+.2f*j,.008,.545},{j==0?.017f:.009f,.007,j==0?.171f:.07f},Ink(0xffdcaa,2));
  }
  s.box({-.133f,.014f,0},{.43,.04,.33},Ink(0x142533,2));
  s.box({-.11f,.038,0},{.332,.009,.21},Ink(0xa3a580,2));
  for(float a:{-1.f,1.f}){
   V o={bar,0,2.33f*a};
   s.rod(o,o+Y*5.51f,.045,Ink(0xdb6126,3),14);
   for(int i=0;i<=18;i++)s.rod(o+Y*(4+.08f*i),o+Y*(4.013f+.08f*i),.047f,Ink(0xffca7a,2));
   s.box(o+Y*4.50f,{.124,.144,.113},Ink(0x18253c,3));
   s.rod(o+Y*4.495f,o+Y*4.495f-Z*(a*.24f),.027f,Ink(0xd1b699,3));
   s.rod(o,o+Y*.85f,.127,Ink(0x2d567c,2),16);
  }
  for(int i=0;i<13;i++)s.rod({bar,4.553f,-2.24f+.345f*i},{bar,4.553f,-2.24f+.345f*(i+1)},.027f,Ink(i%2?0xff5221:0xffda67,20),12);
  for(int j=0;j<4;j++){
    V p={1.32f+1.57f*j,.355,0};
    s.trim({p},{1.558,.713,4.26},.103,Ink(0x28618d,4));
    s.trim({p+Y*.338f},{1.55,.122,4.254},.042,Ink(0x609aae,4));
    for(float x:{-.618f,.618f}){
     s.box(p+X*x+Z*2.13f,{.058,.45,.029},Ink(0x113458,4));
     s.rod(p+X*x+Z*2.155f+Y*.193f,p+X*x+Z*2.155f+Y*.239f,.033f,Ink(0xf9b957,2));
    }
  }
  // Sweeping stands. A cut in the roof washes all plaster ranks from the same side.
  for(int i=0;i<22;i++){
   V p={-1.f,i*.305f+.12f,-8.f-.618f*i};
   s.box(p,{80,.307,.617},Ink(i%2?0x173447:0x152d41,5));
   for(int j=-29;j<16;j++){
    V q=p+X*(j*.74f+.07f*signedf(i,j));
    if((j+90)%12<2)continue;
    Ink ink=Ink(randf(j,i)>.9?0xaa543e:0x294963,5)*(.61f+.56f*randf(i,j));
    s.box(q+Y*.268f-Z*.11f,{.65,.268,.137},ink);
    s.box(q+Y*.162f,{.654,.077,.47},ink);
   }
   if(i%6==4)s.box(p+Z*.312f,{75,.051,.104},Ink(0x197c93,6));
  }
  for(int i=-8;i<7;i++){
   V p={i*4.63f,0,-14};
   s.rod(p,p+Y*10,.141,Ink(0x192f44,5));
   s.rod(p+Y*4.82f,p+Y*8.22f+X*4.63f,.097,Ink(0x192f44,5));
   for(int u=0;u<6;u++)for(int j=0;j<3;j++)
    s.rod(p+V(.37f*u,9.2f+.344f*j,0),p+V(.37f*u,9.2f+.344f*j,.2f),.119,Ink(0xffedcc,6),8);
  }
 }
 V sky(V ray)const{return mix(rgb(0x994941),rgb(0x0f192e),ease(.03f,.36f,ray.y));}
 V surface(const Pixel&p,const Raster&r)const{
   int m=p.ink.mat;V q=p.p,c=p.ink.color;float rimLight=sq(1-p.nv)*sat(p.n.y+.76f);
   if(m==6)return c*(c.x>.5f?1.25f:.89f);
   if(m==5)return c*(.51f+.24f*p.n.y+.09f*noise(q.x*4,(q.z+q.y)*8))+.037f*rgb(0x234976);
   if(m==3)return metal(p,c,.6f)*.79f;
   if(m==20)return c*(.92f+.257f*p.n.y)+ivory*.049f;
   if(m==21)return paint(p,c*(1+.066f*noise(q.x*69,q.y*69)),.115)+cold*(rimLight*.131f);
   if(m==22)return paint(p,c,.182f)+ivory*(.077f+.22f*rimLight)*sat(.69f+p.n.y)*(.8f+p.l*.31f);
   if(m==1)c*=.84f+.12f*noise(q.x*102,q.z*102)+.059f*noise(q.x*13,q.z*14);
   if(m==4)c*=.97f+.043f*noise(q.x*71,(q.z+q.y)*65)+.028f*sinf(q.x*93+q.y*3);
   V res=paint(p,c,.038f);
   float light=m==1?.18f+.73f*bell(q.z*.534f):.69f;
   return res*light+rgb(0xf4986c)*(.041f*ease(3.f,10.f,p.d));
 }
};
