#pragma once
// Dry ink. The same moving brush builds the basalt, buffalo and shattered lip.
struct Bison {
 Canvas &p;
 float f;
 const V ice=rgb(0xfbf5e8),ink=rgb(0x111218),black=rgb(0x090b12),grey=rgb(0x625c5a),red=rgb(0xd3351b);
 Pose bull,head;
 float fall,swing,beat,jolt,bob;
 Bison(Canvas &p,float t):p(p),f(143*t){}
 Pose course(float u){
  float dz=min(0.f,u-85.f)*.161f;
  if(u>74&&u<96)dz=-.161f*sq(96-u)/44;
  float dx=(u>103?.0043f*sq(min(u,122.f)-103):0.f)+.1634f*max(u-122,0.f);
  float a=.335f+1.222f*ease(83,115,u)+.07f*sinf(u*.068f);
  return Pose{{.35f*dz+dx,0,dz+.27f*ease(87,120,u)}}.turn(Y,a);
 }
 // Spread a wedge of individually unloading filaments. Each strand follows a
 // spatial cubic and parts on a second axis after the brush rolls off the page.
 void brush(int id,V a,V b,V c,V d,V axis,float width,V col,int hairs=6,float twist=.27f,float load=1){
  V A=unit(axis),D=unit(d-a),B=unit(cross(D,A));
  if(p.control){p.stroke(9,[&](float u){return bez(a,b,c,d,u);},width*.61f,col);return;}
  float phase=id*.037f,skew=.29f*sn(id+71);
  for(int h=0;h<hairs;h++){
   U k=id*76381u+113*h;
   float s=(h+.5f+.3f*sn(k+11))/hairs*2-1,stop=.80f+.21f*rnd(k+1)+.09f*(1-s*s);
   float lift=twist*(s*.75f+.83f*sn(k+3)),drift=s*skew+.22f*sn(k+6),lead=.105f*rnd(k+8);
   float pressure=width/hairs*(1.05f+.73f*rnd(k+30))*load;
   V tint=col+V(.019f*sn(k+16)+.069f*q8(s)*rnd(k+26));
   V last,lc;float lr=0;
   for(int j=0;j<=10;j++){
    float u=j*.1f,t=lead*(1-u)+stop*u;float w=.55f+.45f*bell(u)+.91f*u*u;
    V v=bez(a,b,c,d,t)+width*(A*(s*w+drift*u*u+.08f*sinf(phase+t*6))+B*(lift*(t-.5f)+.045f*sinf(phase*17+t*8)));
    V x=p.project(v);
    float r=fmaxf(0,pressure*p.focal*x.z*(.12f+1.19f*bell(.81f*u+.062f))*(1-.98f*sq(u))*mix(.86f,1.12f,rnd(k+19*j)));
    V cc=tint+V((.17f+.13f*sn(k+43))*q4(u));
    if(j)p.segment(last,x,lr,r,lc,cc);last=x;lr=r;lc=cc;
   }
  }
 }
 void ravine(){
  p.clear(ice);V sun={-16.5f,7.1f,-43};
  p.disk(sun,X*3.74,Y*3.74,red,92);
  for(int i=0;i<68;i++){
   U k=i*1731; V a={sn(k+2)*26,2+10*rnd(k),-42};
   brush(k,a,a+X*2,a+X*6,a+X*11,Y,.025f+.08f*rnd(k+1),mix(ice,rgb(0xffe6d3),rnd(k+2)),4);
  }
  for(float s : {-1.f,1.f})for(int i=0;i<54;i++){
   U k=i*91491+(s<0?11:0);float z=-38+i*.65f,x=course(100+z*5.8f).o.x+s*(4.9f+.11f*fabsf(z)+1.9f*sinf(.31f*z+s));
   float h=1.2f+(.19f*fabsf(z)+1.6f)*(.35f+.76f*wave(.57f*z+s))+.72f*sn(k);
   if(z>-16&&s<0)continue; if(s<0)h*=.69f; else h*=.85f;
   V o={x,0,z},a=o+Y*h+X*sn(k+6);float r=.2f+.45f*rnd(k+73);
   V c=mix(rgb(0x64737a),ice,.12f+.70f*sat(-z/38)+.09f*sn(k+2));
   brush(k,o-Y*1.05f,o+Y*.042f,o+Y*h*.41f,a-Y*h*.31f,X,2.1f*r,mix(c,ice,.52f),5,.47f);
   brush(k,a,a-Y*h*.16f,o+Y*.24f,o-X*s*1.5f,X,1.8f*r,c,7,.68f);
   for(int j=0;j<14;j++){
    U g=631*j+k; V b=a+X*(sn(g)*r)+Z*sn(g+73)-Y*(rnd(g+9)*h*.32f);
    brush(g,b,b-Y*2,b-Y*h*.84f+X*s*sn(g),b-Y*h-X*s*rnd(g+16),X,.024f+.12f*rnd(g+35),mix(c,ice,.15f+.26f*sn(g+613)),4);
   }
   if(i%3==0&&h>1){
    V b=a-X*s*.58f;float ht=.48f+1.27f*rnd(k);
    brush(k,b,b+Y*ht*.35f,b+Y*ht,b+Y*ht,X,.038f,c*.66f);
    for(int j=0;j<27;j++){
     float t=(j+.2f)/27;V m=b+Y*ht*t,v=X*ht*(.15f+.26f*rnd(k+j))*(1-t)*(j%2?1.f:-1.f);
     brush(k+j,m,m+v*.3f,m+v-Y*.1f,m+v-Y*.16f,Y,.065f,c*(.58f+.37f*t),4);
    }
   }
  }
  // Crows start up along the far side of the track.
  for(int i=0;i<16;i++){
   U k=i*35;float u=max(0.f,f-9*rnd(k)),a=.45f+.76f*cosf(.46f*f+i);
   V o=V(2.1f+3*sn(k+1),.12f+(.048f+.021f*sn(k+4))*u,-17+4*sn(k+7)+.024f*u)+X*u*(.063f+.02f*sn(k+6));
   for(float s:{-1.f,1.f}){
    V b=o+V(.24f*s,.22f*sinf(a),.02f);V d=b+V(.18f*s,.23f*sinf(a-.9f),-.14f);
    p.arc(o,b,b,d,.023f,ink,.8f);
   }
  }
  for(int i=0;i<315;i++){
   U k=i*431+18; float z=-17+16.7f*rnd(k);V a={sn(k+10)*7,0,z};
   brush(k,a,a+Z*.3f,a-X*.06f+Z*.74f,a+Z*min(.78f-z,.96f+2*rnd(k+61)),X,.02f+.15f*rnd(k+53),mix(ice,rgb(0xadbec0),rnd(k+2)*.76f),4);
  }
  // The broken bank is built from upright strips below a dense scarlet edge.
  for(int i=0;i<260;i++){
   float x=-9+i*.075f,z=1.17f+.29f*sinf(x*.78f)+.1f*sn(i+819);
   V o={x,0,z},v=Z*.42f+X*.12f-Y*1.35f;
   V c=mix(rgb(0x7b1920),red,.11f+.72f*rnd(i*13));
   brush(i,o,o+v*.36f,o+v*.7f,o+v,X,.09f,c,7);
   V a=o-Z*(.12f+.25f*rnd(i*9));
   brush(i,a,a+Z*.2f,a+Z*.26f,o,X,.085f,red,4);
  }
  for(int i=0;i<52;i++){
   V a=course(f)(-.14f+sn(i+62)*.29f,.014f,-.62f+.53f*sn(i+57));
   brush(i+331,a-bull.z*(1.1f+.45f*sn(i+13))-.24f*X,a,a+bull.z*.34f,a+bull.z*(.62f+.55f*rnd(i+45)),bull.x,.106f,mix(grey,ice,.24f+.53f*rnd(i+14)),5);
  }
 }
 void back(){
  // Rib line along spine. Drop the back behind the dorsal hump, pinch the waist.
  auto rib=[&](float z,float a){
   float t=sat((z+2.19f)/2.86f),end=sqrtf(ease(-2.19f,-1.82f,z)*ease(.69f,.39f,z));
   float r=.35f+.19f*pulse(.0f,.81f,z)+.097f*pulse(-1.67f,.4f,z);
   float h=.46f+.33f*pulse(-.08f,.72f,z)+.085f*pulse(-1.15f,.45f,z);
   float mid=1.17f+.17f*pulse(-.18f,.53f,z)+.035f*(1-t);
   return bull(r*end*sinf(a),mid+end*h*cosf(a),z);
  };
  for(int i=0;i<88;i++){
   U k=77191*i; float z=-.72f+1.26f*rnd(k),shift=sn(k+14)*.29f;
   V a=rib(z,-.77f+shift),d=rib(z-.33f,.81f+shift);
   V b=rib(z,-.22f+shift)+bull.y*.041f,c=rib(z-.17f,.21f+shift)+bull.y*.041f;
   brush(k,a,b,c,d,bull.z,.064f+.065f*rnd(k+5),mix(ink,grey,.22f*rnd(k)),6,.27f,1.18f);
  }
  for(int i=0;i<455;i++){
   U k=i*16471;float z=-2.15f+2.65f*rnd(k),a=PI*sn(k+17);
   float s=a>0?1:-1,da=s*(.44f+.78f*rnd(k+57)),dz=-.19f-.55f*rnd(k+711);
   V a0=rib(z,a),a1=rib(z+dz*.23f,a+da*.28f),a2=rib(z+dz*.64f,a+da*.72f),a3=rib(z+dz,a+da);
   V light=unit(V(-.58f,.85f,-.34f));
   float n=dot(light,bull.vec({sinf(a),cosf(a),.15f})),L=sq(sat(n))*(.17f+.71f*rnd(k+31));
   V c=mix(black,rgb(0x887771),L);
   brush(k,a0,a1,a2,a3,bull.z,.064f+.128f*rnd(k+43),c,6,.88f,1.22f);
  }
  for(float s:{-1.f,1.f})for(int i=0;i<120;i++){
   U k=i*767;float z=-.89f+1.41f*rnd(k+4),a=s*(.08f+1.66f*rnd(k+68));
   V o=rib(z,a),n=rib(z-.18f,a+.54f*s),r=rib(z-.25f,a+.85f*s);
   V tip=r+V(-.17f*swing,-(.079f+.20f*rnd(k+21)),-.17f+.065f*sin(f*.34f+i));
   V c=mix(black,rgb(0xc2a381),q4(sat(.57f+.35f*cosf(a)-s*.11f))*rnd(k+3));
   brush(k+25,o,n+(n-o)*.23f,r,tip,bull.z,.036f+.047f*rnd(k+32),c,6,.57f);
  }
  V t=rib(-1.99f,0),m=bull(.31f*sinf(f*.26f),1.18f,-2.47f),e=bull(.38f*sinf(f*.26f-1),.86f+.17f*cosf(f*.18f),-2.36f);
  p.arc(t,t-bull.z*.44f,m,e,.029f,ink,.16f);
  brush(918,m,e,e,e-Y*.44f-bull.z*.15f,bull.x,.075f,ink);
 }
 void foot(float s,bool fore){
  float phase=fore?(s<0?81:84):(s<0?73:75);
  float step=17.4f;
  float n=floorf((f-phase)/step+.18f),l=phase+n*step,h=l+step;
  
  
  float stride=ease(l+((fore&&n==0)?9.1f:3.2f),h-3.13f,f),lift=bell(stride);
  auto stake=[&](float u){
   Pose root=course(u);
   return root(s*(fore?.27f:.25f),0,fore?.14f:-1.63f);
  };
  V o=mix(stake(l),stake(h),stride)+Y*(lift*(fore?.34f:.27f));
  V hoof=bull.z*cosf(lift*.67f)-Y*sinf(lift*.67f);
  V ankle=o+Y*.137f-bull.z*(.045f+.075f*lift);
  V joint=bull(s*(fore?.31f:.32f),fore?1.32f:1.17f,fore?.0f:-1.71f);
  V bend=solve(joint,ankle,fore?.77f:.745f,fore?.73f:.70f,bull.z*(fore?-.75f:1)+bull.x*s*.20f);
  V knee=solve(bend,ankle,fore?.37f:.36f,fore?.39f:.39f,bull.z*(fore?1:-1)+bull.x*s*.065f);
  V path[4]={joint,bend,knee,ankle};float radius[4]={fore?.276f:.301f,fore?.165f:.131f,.078f,.064f};
  for(int j=0;j<3;j++){
   V a=path[j],d=path[j+1],u=unit(cross(bull.x,d-a)),v=unit(cross(u,d-a));
   for(int i=0;i<24;i++){
    U k=i*6617+j*714;float t=i*TAU/24;V g=u*cosf(t)+v*sinf(t);
    V A=a+g*radius[j],D=d+g*radius[j+1];
    V c=mix(black,rgb(0x978376),sat(dot(g,unit(V(-1,.75f,.05f))))*.61f*rnd(k));
    brush(k,A-(d-a)*.32f,mix(A,D,.14f)+.058f*g,mix(A,D,.74f),D+.11f*(d-a)-Y*(j==0?.055f:0.f),unit(cross(g,d-a)),radius[j]*.38f,c,5,.38f);
   }
  }
  for(float x:{-1.f,1.f}){
   V base=o+bull.x*x*.041f+Y*.045f;
   p.egg(base,hoof*.119f,Y*.058f,bull.x*.045f,ink);
   p.arc(base+hoof*.11f,base+hoof*.08f+Y*.044f,base+Y*.056f,ankle,.011f,grey,1);
  }
  if(o.y<.16f)for(int i=0;i<12;i++){
   V a=o+X*.067f*sn(i*18)-Y*o.y;
   brush(i,a-Z*.144f,a,a+X*.12f,a+X*.22f,Z,.044f,mix(ink,ice,sat(.26f+o.y*5)),4);
  }
 }
 void face(){
  auto P=[&](V v){return head(v);};
  // Barrel forehead and squared cheek masses transition into a low muzzle.
  auto skin=[&](float a,float t){
   float x=cosf(t)*sinf(a),y=sinf(t),z=cosf(t)*cosf(a);
   return P({x*(.40f+.05f*y),y*.429f,z*.345f-.09f*y});
  };
  for(int i=0;i<510;i++){
   U k=i*917;float a=sn(k+14)*PI,t=sn(k+182)*1.37f;
   float dt=-.48f-.83f*rnd(k+82),da=(a>0?1:-1)*(.18f+.41f*rnd(k+18));
   V o=skin(a,t),b=skin(a+.11f*da,t+.28f*dt),c=skin(a+da*.67f,t+.74f*dt),d=skin(a+da,t+dt);
   if(t+dt<-.37f)d+=-Y*(.19f+.19f*rnd(k+11))-head.z*.16f;
   float L=sat(.55f*sinf(t)-.31f*sinf(a)+.19f);
   V col=mix(black,rgb(0xb49d8d),L*L*rnd(k+51));
   brush(k,o,b,c,d,head.x*cosf(a)-head.z*sinf(a),.028f+.059f*rnd(k+19),col);
  }
  for(float s:{-1.f,1.f}){
   // Crescent horn with narrow scraped edge.
   auto horn=[&](float u){
    V a={.325f*s,.125f,-.07f},b={.764f*s,.076f,-.088f},c={.73f*s,.38f,.032f},d={.535f*s,.592f,.06f};
    return P(bez(a,b,c,d,u));
   };
   auto hr=[](float t){return .104f*(1-t)+.003f;};
   p.wire(28,18,horn,hr,[&](V,V n,float u,float v){
    return mix(ink,rgb(0xead9b8),(.74f-.54f*u)*ease(-.28f,.92f,dot(n,unit(V(-.31f,.91f,.65f))))*(.87f+.13f*sinf(v*3)));
   });
   for(int i=0;i<12;i++){
    float a=i*TAU/12;
    p.trace(26,[&](float u){V d=unit(horn(u+.01f)-horn(u-.01f));return horn(u)+1.01f*hr(u)*(unit(cross(d,head.z))*cosf(a)+head.z*sinf(a));},
    [&](float u){return .005f*(1-u);},[&](float u){return i%5==2?ice:ink;},.87f,.00035f);
   }
   for(int i=0;i<21;i++){
    float a=sn(i*801);V tip=P({s*(.69f+.054f*a),.035f+.066f*sn(i)+.054f*sinf(f*.4f),-.19f});
    brush(i,P({s*.31f,.064f,-.083f}),P({s*.47f,-.06f+a*.09f,-.12f}),tip,tip,Y,.025f,i%5?ink:grey);
   }
   // Eyes under the boss, white cut and tiny ember.
   Pose H=head.translate({s*.314f,-.056f,.214f}).turn(Y,s*.72f).turn(Z,s*.29f);
   auto eye=[&](V v){return H(v);};
   p.egg(eye({0,0,.021f}),H.x*.118f,H.y*.068f,H.z*.036f,black);
   p.arc(eye({-.12f*s,-.025f,.065f}),eye({-.034f*s,.027f,.072f}),eye({.08f*s,.066f,.062f}),eye({s*.13f,.037f,.005f}),.013f,ice,.94f);
   p.egg(eye({0,-.006f,.061f}),H.x*.047f,H.y*.027f,H.z*.013f,rgb(0xf4a536));
   p.egg(eye({.002f,-.006f,.071f}),H.x*.028f,H.y*.023f,H.z*.009f,black);
   p.egg(eye({-.016f,.006f,.079f}),H.x*.009f,H.y*.009f,H.z*.004f,ice);
   for(int j=0;j<12;j++){
    float y=.04f+j*.006f;
    brush(j,eye({-.155f*s,y-.04f,.053f}),eye({-.053f*s,y+.008f,.069f}),eye({.055f*s,y+.022f,.051f}),eye({.17f*s,y-.024f,-.058f}),H.y,.016f,j%4?ink:grey,4);
   }
   p.arc(eye({-.08f*s,-.05f,.043f}),eye({.045f*s,-.085f,.05f}),eye({.114f*s,-.025f,.05f}),eye({.173f*s,-.039f,-.05f}),.009f,rgb(0xb5a494),1);
  }
  // Beard carried beyond the wheel by inertia.
  for(int j=0;j<121;j++){
   U k=j*83;float x=sn(k)*.178f,y=sn(k+14)*.082f;
   V root=P({x,-.306f+y,.269f}),tip=P({.74f*x,-.77f+y,.136f})-head.x*(.31f*swing+.061f*sinf(.33f*f+j*.02f))+head.z*(.25f*jolt-.08f*cosf(beat));
   brush(k,root,root-Y*.22f,mix(root,tip,.63f),tip,head.x,.024f,mix(black,grey,q4(x/.178f)*rnd(k)),4);
  }
  for(int i=0;i<174;i++){
   U k=627*i;float t=TAU*rnd(k);
   V v=V(.186f*sinf(t),.141f*cosf(t),0);
   V a=P({v.x*1.42f,-.046f+v.y,.15f}),b=P({v.x,-.248f+v.y,.36f}),c=P({v.x,-.353f+v.y,.493f});
   V col=mix(ink,rgb(0xb4a899),sq(sat(.27f+.59f*cosf(t)-.41f*sinf(t)))*(.38f+.53f*rnd(k+5)));
   brush(k,a,mix(a,b,.4f),b,c,head.x*cosf(t)-head.y*sinf(t),.027f,col,4);
  }
  Pose nose=head.translate({0,-.338f,.506f}).turn(X,.46f);
  p.oval(nose.o,nose.x*.229f,nose.y*.147f,nose.z*.11f,28,[&](V,V n,float u,float v){
   return mix(black,grey,.75f*q4(sat(dot(n,unit(V(-.35f,.61f,.55f)))))+.05f*sn((int)(u*7+v*10)));
  });
  for(float s:{-1.f,1.f}){
   Pose N=nose.translate({s*.114f,.018f,.096f}).turn(Y,s*.37f).turn(Z,-s*.55f);
   p.arc(N(-.077f,0,0),N(-.06f,.072f,.014f),N(.067f,.064f,.02f),N(.068f,-.016f,0),.012f,ice);
   p.egg(N.o,N.x*.061f,N.y*.031f,N.z*.016f,V(.008f));
   p.arc(nose(0,-.109f,.075f),nose(.143f*s,-.105f,.085f),nose(.19f*s,-.114f,0),nose(.198f*s,-.073f,-.102f),.009f,rgb(0xdebea2),.91f);
  }
 }
 void spray(){
  for(int i=0;i<420;i++){
   U k=i*183;float tt=(f-80-12*rnd(k))/24;if(tt<=0)continue;
   float v=.55f+3.1f*rnd(k+4);V speed={sn(k+7)*2.8f,v,-1.5f+3.6f*rnd(k+81)};
   V a=V(sn(k+5)*.31f,.04f,.09f)+speed*tt-Y*4.8f*tt*tt;
   if(a.y<0)continue;
   V c=i%5?ink:red;float r=.006f+.039f*q4(rnd(k+611));
   p.arc(a,a,a,a+(Y*(9.6f*tt)-speed)*r*1.24f,r,c,.7f,1,0,4);
  }
 }
 void shoot(){
  fall=1-ease(74,89,f)+ease(100,124,f);beat=(f-84)*TAU/17.4f;
  jolt=pulse(88,6,f);swing=pulse(103,12,f)-.53f*pulse(119,8,f);
  bob=-.086f*cosf(beat-.36f)*fall-.19f*jolt+.085f*pulse(99,8,f);
  bull=course(f).translate({0,bob,0}).turn(X,.05f*cosf(beat+.33f)*fall+.16f*jolt).turn(Z,.073f*sinf(.5f*beat)+.14f*swing);
  head=bull.translate({0,1.16f-.075f*cosf(beat-.91f)*fall,.77f}).turn(Y,.36f*pulse(99,10,f)-.15f*ease(113,142,f)).turn(X,.08f+.14f*cosf(beat-.73f)*fall-.32f*pulse(100,10,f)).turn(Z,-.29f*swing);
  float t=ease(0,80,f),u=ease(75,143,f);
  V pivot=course(f).o;float close=ease(26,83,f)*(1-ease(87,121,f));
  V aim=pivot+V(-.27f*(1-t)+.23f*u,1.055f-.144f*jolt+.11f*u,.07f);
  V eye=pivot+V(-4.9f+3.51f*t+1.71f*u+2.70f*close,.46f+.049f*cosf(f*.83f)*jolt,9.1f-4.62f*t-1.71f*u+.38f*close);
  p.camera(eye,aim,26.1f+6.9f*t+1.3f*u,-.023f+.047f*swing);
  ravine();back();face();for(float s:{-1.f,1.f})for(bool fore:{false,true})foot(s,fore);
  spray();p.paper(.019f,.021f,.15f);p.print(0,.031,.006);
 }
};
