#pragma once
// World units cm. The sole, displaced paste, stones and drainage bridges share one tread.
namespace concrete {
const V leather=rgb(0xb95723),welt=rgb(0xb66f28),sole=rgb(0x232024),thread=rgb(0xffd985),
        cuff=rgb(0x213951),paste=rgb(0x87929a),paint=rgb(0xe19019);
inline float bootRadius(float x){
 return 5.91f+.43f*g(x,-7,5.36f)-1.36f*g(x,4.2f,3.6f)-.46f*S(6,12,x);
}
float boundary(float x,float z){
 float r=pow4(x/15.54f)+pow4(z/bootRadius(x));
 return (sqrt(sqrt(r))-1)*6.24f;
}
inline float soleLine(float x){
 return .043f*sq(pos(-10.f-x))+.53f*g(x,3.7f,2.3f);
}
float tread(float x,float z){
 float w=abs(z);
 float chevron=teeth((x-.52f*w*mix(1.f,-1.f,S(2.9f,5.f,x))+.74f)/2.75f);
 float big=window(.38f,.63f,3.61f,3.8f,w)*S(.33f,.23f,chevron);
 float track=S(3.92f,4.2f,w)*S(.4f,.27f,teeth((x+.25f*w)/2.75f));
 return max(big,track);
}
inline float soleFloor(float x,float z){
 return soleLine(x)+.95f*(1-tread(x,z));
}
V contour(float a,float r=1){
 float c=cs(a),u=sn(a);
 float x=15.54f*copysignf(sqrt(abs(c)),c)*r;
 return {x,0,bootRadius(x)*copysignf(sqrt(abs(u)),u)*r};
}
Frame foot(float t){
 float angle=.336f*S(13,43,t)-.23f*S(48,78,t);
 float dt=pos(t-29);
 float lift=.0185f*dt*dt-.16f*g(t,12,4);
 V toe(-10.5f,0,0);
 Frame f=pose({-.019f*sq(pos(t-34)),lift-1.44f,1.6f+.12f*dt},-.029f*dt/12,S(33,52,t)*.119f,angle);
 f.p+=toe-f.dir(toe);
 return f;
}
// A lasted toe and instep, with stitch lines cut into the same loft.
Knot last(float x){
 static const vector<Knot> sizes={{0,.11f,.32f},{.027f,3.47f,3.03f},{.11f,5.26f,4.52f},
 {.27f,5.76f,4.88f},{.38f,5.41f,5.41f},{.47f,5.1f,6.77f},{.57f,4.27f,11.97f},
 {.64f,4.18f,13.11f},{.78f,4.8f,12.88f},{.93f,4.16f,9.88f},{.989f,2.52f,7.26f},{1,.23f,.41f}};
 return curve(sizes,(x+14.8f)/29.42f);
}
V hide(float x,float a,float extra=0){
 auto k=last(x);
 float c=cs(a),u=sn(a);
 float crease=.17f*sn(5.1f*x+.29f*a)*g(x,-3.2f,1.5f)+.09f*sn(a*6+x)*g(x,3.f,4.6f);
 float h=k.z+crease+extra;
 float z=k.x+crease*.39f+extra;
 return {x,2.13f+.28f*soleLine(x)+h*powf(pos(c),.72f),z*copysignf(powf(abs(u),.89f),u)};
}
void boot(Studio&s,float t){
 if(t>81)return;
 Local m(s,foot(t));
 // Lugs with the same depth profile as the floor impression.
 s.grid(220,86,RUBBER,[&](float u,float v){
  float x=mix(-15.54f,15.54f,u);
  float z=bootRadius(x)*(2*v-1)*sqrt(sqrt(pos(1-pow4(x/15.54f))));
  float h=soleFloor(x,z);
  return Point({x,h,z},mix(sole,paste,.52f*S(.3f,.7f,wave(x*1.37f,z*1.27f))),x,z);
 });
 for(int side:{-1,1})s.grid(242,5,RUBBER,[&](float u,float v){
  float x=mix(-15.54f,15.54f,u);
  float z=side*bootRadius(x)*sqrt(sqrt(pos(1-pow4(x/15.54f))));
  return Point({x,mix(soleFloor(x,z),soleLine(x)+1.83f,v),z},sole,x,v);
 });
 s.grid(132,8,RUBBER,[&](float u,float v){
  V q=contour(tau*u,1+.013f*sn(pi*v));
  q.y=1.47f+.51f*v+.82f*soleLine(q.x);
  return Point(q,rgb(0x372e2a),u*79,v);
 },true);
 s.grid(142,12,SKIN,[&](float u,float v){
  V q=contour(tau*u,1.014f-.15f*pow4(v));
  q.y=1.93f+.68f*v+.43f*soleLine(q.x);
  return Point(q,welt,u*79,v);
 },true);
 for(float h:{1.58f,1.87f,2.19f,2.47f}){
  s.tube(206,6,h<2?RUBBER:BRAID,h<2?soot:thread,[&](float u){
   V p=contour(tau*u,1.01f);
   p.y=h+.55f*soleLine(p.x);
   return p;
  },[&](float u){return h<2?.072f:.023f+.055f*S(.3f,.17f,teeth(89*u));});
 }
 s.grid(144,48,SKIN,[&](float u,float v){
  float x=mix(-14.8f,14.62f,u),a=mix(-1.571f,1.571f,v);
  V col=mix(leather,V(161,61,25),.39f+.23f*wave(1.2f*x,a*4));
  if(x<-7.8f+.57f*a*a)col=rgb(0x913e18);
  if(x>9.1f-2*a*a)col=rgb(0x692d1f);
  return Point(hide(x,a),col,x,6*a);
 });
 Frame shaft=pose({7.95f,0,0});
 s.profile(shaft,7,20.3f,{{0,6,4.7f},{.43f,6.37f,5.24f},{.71f,6.31f,5.02f},{.92f,6.72f,5.68f},{1,6.43f,5.5f}},leather,SKIN,48,22);
 s.profile(shaft,17.46f,20.87f,{{0,6.43f,5.16f},{.21f,6.82f,5.74f},{.68f,6.96f,5.93f},{.9f,6.79f,5.63f},{1,5.6f,4.53f}},sole,RUBBER,43,11);
 for(int k:{0,1}){
  s.tube(54,6,BRAID,thread,[&](float v){
   float a=pi*(v-.5f);
   return hide(-7.8f+.57f*a*a+.39f*k,a,.088f);
  },.052f);
  s.tube(60,6,BRAID,welt,[&](float v){
   return shaft(6.65f*cs(tau*v),17.34f-.4f*k,5.48f*sn(tau*v));},.081f);
  s.tube(54,6,BRAID,welt,[&](float v){
   float a=pi*(v-.5f);
   return hide(9.1f-2*a*a+.34f*k,a,.09f);
  },.075f);
 }
 for(float sign:{-1.f,1.f}){
  s.grid(34,13,SKIN,[&](float u,float v){
   float x=mix(-4.95f+2.04f*v,5.7f+4.3f*v,u);
   float a=sign*mix(.29f,1.45f,v);
   return Point(hide(x,a,.17f),rgb(0xb85d28),x,6*a);
  });
  for(float v:{.91f,.97f}){
   s.tube(46,6,BRAID,thread,[&](float u){
    float x=mix(-4.95f+2.04f*v,5.7f+4.3f*v,u);
    return hide(x,sign*mix(.29f,1.45f,v),.21f);
   },.064f);
   s.tube(37,6,BRAID,thread,[&](float z){
    return hide(-4.95f+2.04f*z+v*4-3.71f,sign*mix(.29f,1.45f,z),.22f);
   },.054f);
  }
 }
 auto hook=[&](int i,float k){
  constexpr float x[]={-3.68f,-2.1f,-.91f,.04f,.85f,1.47f,1.75f};
  V q=hide(x[i],k*.487f,.21f);
  if(i>4)q=V(2.26f,14.54f+1.78f*(i-5),2.52f*k);
  return q;
 };
 for(int i=0;i<7;i++)for(float sign:{-1.f,1.f}){
  V a=hook(i,sign);
  V out=unit(V(-.41f-.22f*i,1-.131f*i,sign*.56f));
  s.cylinder(a-out*.09f,a+out*.14f,.42f,.42f,soot,IRON,12);
  s.ring(a+out*.14f,out,.342f,.107f,brass,GOLD,18);
  if(i==6)continue;
  V b=hook(i+1,-sign),up=unit(V(-.25f-.25f*i,1-.11f*i,0));
  auto lace=[&](float u){
   V p=mix(a+out*.16f,b,u);
   return p+up*((.71f+.28f*(sign+1))*sn(pi*u));
  };
  s.tube(19,8,BRAID,rgb(0xffc44c),lace,.19f);
  s.tube(81,5,BRAID,soot,[&](float u){return lace(u)+(.174f*cs(tau*8*u))*X+up*(.175f*sn(tau*8*u));},.052f);
 }
 for(int i:{-1,1}){
  V q(1.15f,16.91f,.14f*i);
  s.sweep(q,q+V(-3.45f,2.91f,6.f*i),q+V(-2.31f,-5.41f,5.51f*i),q,.21f,amber,BRAID,26);
  s.sweep(q,q+V(-3.4f,2.11f,5.32f*i),q+V(-3.52f,-3.67f,5.1f*i),q+V(-4.1f,-5.01f+.71f*sn(.28f*t),5.72f*i),.194f,amber,BRAID,22);
 }
 // Work trousers lean back as weight transfers from heel to toe.
 float tilt=.23f*sn(t*.049f)+.22f*S(22,59,t);
 s.grid(51,66,CLOTH,[&](float u,float v){
  float h=18.34f+57*v,a=tau*u;
  float fold=.41f*sn(a*6+v*13)+.26f*cs(a*9+v*6)+.57f*sn(1.31f*h+3*cs(a))*g(h,24,9);
  float r=6.21f+fold+1.92f*S(20,24,h)+.62f*g(h,21.85f,1.4f);
  V q=shaft(xz(a)*r+V((h-19.7f)*tilt,h,0));
  return Point(q,mix(cuff,dusk,.25f*sn(a*5+.29f*h)),a*7,h);
 },true);
 // Flecks of mortar stay with the hide and sole as the boot rises.
 for(int i=0;i<151;i++){
  float a=tau*noise(i,45);
  V q=contour(a,1.002f);q.y=.91f+1.67f*noise(i,6)+.38f*soleLine(q.x);
  if(i%5==0)q=hide(randpm(i,1)*13,1.5f-.48f*sq(noise(i,42)),.09f);
  float r=.057f+.269f*sq(noise(i,2));
  s.egg(q,{r*1.21f,r,r},paste,CONCRETE,6,4);
 }
}
float edgeZ(float x,float t){return -37.03f+.414f*t+.127f*x;}
struct Bed{
 float t;
 bool control;
 struct Spot{float h,d,water,done;};
 Spot surface(float x,float z)const{
  float q=z-1.6f;
  float d=boundary(x,q);
  float phase=z-edgeZ(x,t);
  float rough=wave(x*.781f,z*.81f);
  float wet=wave(x*.22f,z*.19f);
  float y=.26f*wet+.127f*rough+.038f*value(x*4.31f,z*4.6f);
  float water=0,done=0;
  if(control)return {y,0,0,0};
  if(d<3.6f){
   float bed=S(.28f,-.16f,d+.079f*rough);
   float ridges=soleFloor(x+.032f*wet,q+.045f*rough);
   float release=S(15,59,t+.78f*x);
   float lift=S(26,68,t+.35f*x);
   float compression=1.49f+.134f*g(t,12,4)-.101f*release;
   float raw=pos(compression-ridges);
   // Thin slurry seeps into the deepest tread before the raised wave can reach it.
   water=S(.59f,1.41f,raw)*(.26f+.74f*lift)*bed;
   float depth=raw-lift*(.097f+.33f*water);
   y=mix(y,-depth+.12f*rough+.04f*wet,bed);
   y+=g(d,.24f,.41f+.13f*release)*(.79f-.32f*release+.19f*wet+.23f*rough);
   y=mix(y,-.957f+.016f*wet,water*.83f);
  }
  float turbulence=wave(x*.52f,t*.094f+z*.57f);
  float pile=g(phase,.78f+.24f*turbulence,1.32f)*(.84f+.42f*turbulence+.22f*rough);
  float filled=S(1.89f,-.79f,phase-.21f*turbulence);
  float closed=S(.03f,-1.34f,phase);
  done=closed;
  float track=.016f*value(1.41f*x,z*.04f)+.018f*value(x*4.93f,z*.18f)+.012f*wet;
  float scar=water*.119f*S(-23,-1,phase);
  y=mix(mix(y,-.13f,filled)+pile,track-scar,closed);
  return {y,d,water*(1-closed),done};
 }
 void pour(Studio&s)const{
  // Preserve 1 mm samples at the footprint and coarsen continuously into the distance.
  s.grid(442,289,CONCRETE,[&](float u,float v){
   float x=23*(2*u-1),z=16*(2*v-1)+2;
   x+=copysignf(.278f*sq(pos(abs(x)-15.6f))*pos(abs(x)-15.6f),x);
   z+=copysignf(.174f*sq(pos(abs(z)-8.6f))*pos(abs(z)-8.6f),z);
   Spot a=surface(x,z);
   return Point({x,a.h,z},paste,a.water,a.done);
  });
  for(int i=0;i<1163;i++){
   float x=randpm(i,47)*30,z=randpm(i,85)*22+1;
   Spot spot=surface(x,z);
   if(spot.done>.93f||(!control&&spot.d<.04f))continue;
   float r=(.064f+.41f*pow4(noise(i,8)))*(1-spot.done);
   V pt(x,spot.h-.43f*r,z);
   V tint=mix(rgb(0x484444),rgb(0x8f7863),noise(i,72));
   s.grid(6,4,SLATE,[&](float u,float v){
    float a=tau*u,b=(v-.5f)*pi;
    V p=V(cs(a)*cs(b),sn(b),sn(a)*cs(b))*(r*(1+.19f*randpm(i,int(u*6+.1f)%6,int(v*4+.1f))));
    return Point(pt+p*V(1.38f,.86f,.91f),tint);
   },true);
  }
 }
 void strands(Studio&s)const{
  if(control||t>88)return;
  Frame sole=foot(t);
  for(int n=0;n<49;n++){
   float x=randpm(n,57)*14.23f;
   float z=(n%4==3?-1:1)*bootRadius(x)*(.08f+.87f*noise(n,18));
   if(n<9){x=13.05f-3.12f*n;z=bootRadius(x)*.84f;}
   if(boundary(x,z)>-.012f)continue;
   float y=soleFloor(x,z);
   V a(x,0,z+1.6f);
   float length=4.1f+7.5f*noise(n,25)+2.65f*noise(n,68);
   if(n%7==2)length+=4.41f;
   float radius=(n<9?.58f:.19f)+.38f*sq(noise(n,51));
   auto top=[&](float f){return foot(f)(x,y+.11f,z);};
   a.y=surface(a.x,a.z).h-.07f;
   V b=top(t);
   float stretch=len(b-a);
   if(stretch<.27f||b.y<a.y)continue;
   float flow=1.f;
   float breaking=0;
   if(stretch>=length){
    float left=10,right=67;
    for(int i=0;i<10;i++){
     float m=(left+right)*.5f;
     if(len(top(m)-a)>length)right=m;else left=m;
    }
    breaking=pos(t-(left+right)*.5f);
    flow=S(6.1f,0,breaking);
   }
   float neck=sat(stretch/length);
   float thread=radius/sqrt(1+.28f*min(length,stretch));
   auto locus=[&](float u){
    float f=sn(pi*u);
    return mix(a,b,u)+V(.16f*sn(x*8+t*.12f),-.117f*stretch,.073f*sn(z))*f;
   };
   auto width=[&](float u){
    float r=thread*(.94f-.78f*sq(neck)*g(u,.55f,.222f)+.075f*sn(26*u+n*.43f));
    return r+radius*(1.49f*expf(-13*u)+.86f*pow4(u));
   };
   if(stretch<length){
    s.tube(23,9,CONCRETE,paste,locus,width);
    s.egg(a,{radius*1.35f,radius*.61f,radius*1.32f},paste,CONCRETE,9,6);
   }else{
    // Once pinched off, the lower column falls and the cap recoils against the moving sole.
    if(breaking<9){
     float h=.51f*length*flow+.57f*S(9,4,breaking);
     V tip=mix(a,b,.49f*flow);tip.y=a.y+h;
     s.tube(11,8,CONCRETE,paste,[&](float u){return mix(a,tip,u);},
      [&](float u){return (.59f*thread+radius*1.55f*pow4(1-u))*S(9,5,breaking);});
     float r=radius*.54f*S(9,5,breaking);
     s.egg(tip,{r,r*1.4f,r},paste,CONCRETE,8,5);
    }
    V cap=b-Y*(.69f+.39f*flow*length);
    s.tube(13,8,CONCRETE,paste,[&](float u){return mix(b,cap,u);},
     [&](float u){return radius*(.41f+.72f*sq(1-u));});
    s.egg(cap,{radius*.51f,radius*.77f,radius*.53f},paste,CONCRETE,8,5);
    V drop=mix(a,top(t-breaking),.551f)+V(-.21f*breaking,-.119f*sq(breaking),.13f*breaking);
    if(drop.y>a.y){
     float r=thread*.87f;
     s.egg(drop,{r,r*1.97f,r},paste,CONCRETE,8,5);
    }
   }
  }
 }
};
void blade(Studio&s,float t){
 Local m(s,pose({.15f*sn(t*1.57f),0,edgeZ(0,t)},-.12632f));
 s.box({0,1.09f,-.97f},{113,2.31f,1.98f},slate,IRON);
 s.box({0,.77f,-.24f},{113,1.42f,.69f},silver,STEEL);
 s.box({0,2.78f,-1.98f},{114,2.62f,4.02f},paint,LACQUER);
 s.box({0,4.28f,-2},{114,.64f,4.22f},amber,SATIN);
 for(float y:{1.61f,3.86f})s.stick({-58,y,.23f},{58,y,.23f},.17f,silver,CHROME,8);
 for(int k=-6;k<=6;k++){
  V p(k*9.f,2.69f,.099f);
  bolt(s,p,Z,.49f);
  for(int i=0;i<3;i++){
   V q=p+X*(1.92f+i*1.84f);
   s.plank(q+V(-.6f,-.84f,.04f),q+V(.53f,.84f,.04f),.92f,.13f,soot,RUBBER);
  }
  s.box({p.x,4.8f,-2},{1.28f,1.15f,3.6f},slate,IRON);
  bolt(s,{p.x,5.24f,-2},Y,.49f);
 }
 for(int k=-2;k<=2;k++){
  V p(k*22.f+6,4.2f,-1.7f);
  s.cylinder(p,p+Y*13,1.27f,1.21f,paint,SATIN,16);
  s.cylinder(p+Y*3,p+Y*8.72f,1.57f,1.68f,steel,STEEL,16);
  s.cylinder(p+Y*6,p+Y*13,1.13f,1.19f,silver,CHROME,14);
  for(float h:{3.2f,5.1f,7.9f})s.ring(p+Y*h,Y,1.58f,.19f,soot,RUBBER,16);
  s.plank(p+X*2.2f,p+Y*13+X*10+Z*4,1.2f,1.7f,slate,STEEL);
  pipe(s,p+V(1.46f,5,.6f),p+V(9,4.6f,6),p+V(12,15,5),p+V(6,15,3),.47f,soot);
 }
 s.box({0,18,-1.12f},{114,5.63f,6.23f},paint,LACQUER);
 s.box({0,15.92f,1.99f},{114,1.64f,.14f},soot,RUBBER);
 for(int k=-3;k<=3;k++){
  V p(k*14.f,18.78f,2.13f);
  s.box(p,{7.54f,2.9f,.95f},slate,IRON);
  s.box(p+Z*.43f,{6.84f,2.3f,.63f},k%2?redOx:cream,BULB);
  for(int j=0;j<6;j++)s.stick(p+V(j*1.21f-3,-1,.81f),p+V(j*1.21f-3,1,.81f),.077f,soot,IRON,6);
 }
}
void background(Studio&s){
 s.box({0,48,-134},{330,119,4},rgb(0xc37254),WALL);
 for(int i=-14;i<=14;i++){
  V p(i*11.f,0,-98);
  float h=19+25*noise(i,42);
  s.box(p+Y*(h*.5f),{9.3f,h,12},dusk,WALL);
  s.stick(p+Z*29,p+Z*29+Y*65,.71f,soot,IRON,7);
  for(int k=0;k<3;k++)s.box(p+V(0,7.1f*k+9,7),{5.37f,4,1},k==0?amber:cream,BULB);
 }
 for(int j=0;j<3;j++)s.stick({-154,j*7.f+6,-69},{154,j*7.f+6,-69},.46f,steel,IRON,7);
}
V sky(V r){
 float trace=.52f+.48f*value(r.x*8.61f,r.z*3.21f);
 V c=mix(V(240,132,75),V(91,142,175),S(.07f,.71f,r.y));
 c=mix(V(39,38,43),c,S(-.03f,.36f,r.y));
 float sun=g(r.x,-.34f,.091f)*S(-.3f,-.78f,r.z);
 float glare=g(r.x,-.37f,.37f)*S(-.28f,-.64f,r.z);
 c+=V(412,234,97)*(sun+.41f*glare)*(.46f+.54f*trace);
 c+=V(211,174,119)*g(teeth(r.x*8.7f-.61f),0,.071f)*g(r.y,.34f,.19f);
 return c;
}
void shoot(Studio&s){
 float t=s.frame,rise=S(22,85,t),away=S(85,142,t);
 V aim(-1.9f+3.8f*rise,5.46f-5.09f*rise,1.8f+1.13f*away);
 V eye=aim+V(-13.3f+26*rise-7.6f*away,13.26f+21.51f*rise+12.11f*away,45.21f-16*rise-16.1f*away);
 s.eye(eye,aim,1.079f+.091f*rise+.025f*away);
 V light(-36,48,-53);
 s.shadows(1152,light,aim,1.07f);
 background(s);blade(s,t);boot(s,t);
 Bed bed{t,s.control};bed.pour(s);bed.strands(s);
 s.develop([&](Surface q,int x,int y){
  V p=q.p,l=unit(light-p),v=q.view,n=q.n;
  float vis=s.visibility(p,.08f),ao=1-.53f*s.ao(x,y,.69f);
  float diff=pos(dot(n,l))*.64f+.21f*pos(n.y)+.14f;
  if(q.mat==CONCRETE){
   float noise=value(p.x*2.3f,p.z*2.61f);
   float ripple=value(p.x*15.1f+p.y,p.z*14.8f+.23f*p.y);
   float a=(1-.86f*sat(q.v))*(1-.76f*sat(q.u));
   V normal=unit(n+V(.073f*ripple,.015f*noise,.091f*noise)*a);
   V r=refl(-v,normal);
   float edge=pow4(1-dot(normal,v));
   float rough=1+.075f*ripple+.082f*noise;
   V stone=mix(V(58,70,86),V(151,157,155),diff*(.36f+.64f*vis));
   V wet=sky(r)*(.54f+.43f*edge+.14f*sat(q.u)-.16f*sat(q.v));
   // The smoothed bed catches a line of roof glass, separated by its narrow steel mullions.
   float glazing=S(.64f,.99f,q.v);
   if(glazing>0){
    V h=p+r*(25.3f/max(.19f,r.y));
    float x=h.x-.32f*h.z;
    float sky=S(8.1f,6.7f,abs(x+5.1f))*(.27f+.73f*S(.03f,.079f,teeth((h.z+.14f*h.x)/8.3f)));
    float rail=S(.071f,.014f,teeth(x/13.78f));
    wet+=V(104,73,29)*glazing*(sky+.42f*rail);
   }
   V c=(stone*(.66f-.24f*sat(q.u))+wet*(.65f+.35f*vis))*rough;
   c+=V(201,159,93)*spec(dot(unit(v+l),normal),117)*vis;
   float rope=S(.37f,1.62f,p.y);
   c+=V(37,42,49)*rope+V(128,101,61)*rope*g(r.x,-.28f,.104f);
   return c*ao;
  }
  V c=foundry(q,l,vis,ao,V(.83f,.71f,.67f),V(1.27f,.83f,.44f));
  if(q.mat==SKIN){
   float fleck=wave(q.u*2.8f,q.v*2.5f)+.49f*value(q.u*21,q.v*19);
   float scuff=wave(q.u*.76f,q.v*3.4f);
   c*=1+.178f*fleck+.13f*scuff;
   c+=V(71,36,13)*(pos(n.y)+spec(dot(unit(v+l),n),14)*vis);
  }
  if(q.mat==RUBBER)c*=.77f+.25f*wave(q.u*4.27f,q.v*2.91f);
  if(q.mat==CLOTH)c=c*V(.89f,1.28f,1.71f)*(1+.1f*sn(23*q.u+17*q.v));
  if(q.mat==SLATE)c+=V(21,41,64)*pos(n.y)+V(68,78,91)*spec(dot(n,unit(v+l)),17);
  if(q.mat==WALL)c+=V(225,122,56);
  if(q.mat==STEEL||q.mat==CHROME)c=mix(c,sky(refl(-v,n)),.26f);
  return c;
 });
 s.finish(.22f,.29f,1.84f,len(eye-aim)-1.74f,18.7f);
}
}
