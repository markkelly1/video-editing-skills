#pragma once
#include "musicHall.hpp"
namespace listening {
// A window on the pass. Centred 39.5 mm objective, in millimetres.
// A second converging half-element on camera left resolves the listener.
struct Pass {
 Lens& s;float f;
 V navy=rgb(0x14192a),wine=rgb(0x751d28),cream=rgb(0xf1e6d6),gold=rgb(0xe7a95d);
 V hair=rgb(0x452123),pearl=rgb(0xfff6e4),jade=rgb(0x1e9994);
 const float glass=-148,bar=6.3f;
 float approach,flatten,release,turn,lift,alert;
 Pass(Lens&s):s(s),f(s.f){
   approach=S(5,37,f);flatten=S(28,46,f);release=S(81,95,f);
   turn=S(86,123,f);lift=S(46,73,f);alert=S(109,126,f);
 }
 void pinna(Actor& a){
   Local loc(s,a.skull);
   V o={69,-7.3f,-7.5f},n=unit(V(.92f,0,.48f)),side=unit(V(.48f,0,-.92f));
   auto body=[&](float x,float y,float t){return o+x*side+Y*y+n*t;};
   // The hollow of the concha, a rolled helix and two ridges of the
   // antihelix share the same tissue. The tragus leans over the opening.
   auto skin=a.skin,red=rgb(0xb55345);
   s.egg(o+Y*2-n*6,{14,22,11},skin*.84f,SKIN,31,18);
   s.grid(92,57,SKIN,[&](float u,float v){
     float a=tau*u,h=sn(a)*v,d=cs(a)*v;
     float y=h*28,x=d*(13.4f+3.2f*h-2.4f*g(h,-.66f,.21f))+h*6.3f+1.53f*h*h;
     float rim=g(v,.843f,.123f),cup=g(x,-3,6.8f)*g(y,-1,9);
     float helix=5*rim+3*g(y,-19,6)*g(x,-3,8);
     float z=12+helix-5.3f*cup-1.44f*g(v,.636f,.09f)-11*S(.89f,1,v);
     V c=mix(red*.72f,skin,S(.16f,.71f,v));c=mix(c,red,.31f*rim);
     c*=1-.64f*g(x,-4,3.24f)*g(y,-1,5)-.17f*g(x,1,7)*g(y,1,10);
     return Point(body(x,y,z),c,x,y);
   },true);
   auto strip=[&](V a,V b,V c,V d,float r,V col){
      auto to=[&](V p){return body(p.x,p.y,p.z);};
      s.arc(to(a),to(b),to(c),to(d),[&](float u){return r*sqrt(pos(sn(u*pi)));},col,SKIN,24,12);
   };
   strip({-5,-18,11},{4,-13,16},{11,8,14},{-5,9,13},3.1f,skin);
   strip({4,1,12},{9,6,16},{8,15,14},{2,17,11},2.5f,skin*.92f);
   strip({-8,4,11},{-10,14,18},{2,10,15},{7,11,11},2.2f,skin*.91f);
   strip({-8,-11,11},{-7,-8,16},{-4,-7,14},{-6,-3,10},2.64f,skin*.91f);
   V hole=body(-4,-19,15);
   s.egg(hole,{3.5f,3.4f,3.7f},gold,METAL,28,16);
   s.egg(hole+n*1.2f,{2.91f,2.97f,3.1f},pearl,PEARL,28,18);
   float swing=.3f*sn(.29f*f)*(.06f+window(17,33,42,66,f)+window(80,103,118,144,f));
   V hook=hole+Y*(-3.3f)+side*swing*4;
   s.tube(54,9,METAL,gold,[&](float u){
     V d=roll({5.2f*cs(tau*u),-8.1f+8.3f*sn(tau*u)},swing);
     return hook+side*d.x+Y*d.y;
   },.51f);
   V q=hook+side*sn(swing)*16-Y*cs(swing)*16;
   s.egg(q,{2.38f,3.4f,2.51f},jade,GEM,10,8);
   // Loose strands near the temple slide off the stretched skin.
   for(int j=0;j<72;j++){
     float w=noise(j,21),l=noise(j,29);
     V root=body(33+14*w,34,1);
     V b=body(16+7*l,21+15*w,11+2*l);
     V c=body(18+9*l,-11+45*w,12-5*l);
     V tip=body(11+11*l,-29+29*w-2*turn,4+3*w);
     s.arc(root,b,c,tip,[&](float u){return (.17f+1.6f*sq(w))*(1-u);},hair*(.51f+l),HAIR,17,5);
   }
 }
 void listener(){
   float pull=window(74,90,107,125,f);
   V p={-76-101*(1-approach)-1*turn-4*pull,9-16*turn-7*(1-approach)+1.31f*sn(.13f*f),-234-98*(1-approach)+5*flatten-18*release-17*pull};
   float angle=-1.17f-.082f*(1-approach)+1.052f*turn;
   Actor a{s};a.skull=pose(p,angle,-.028f-.049f*turn,.09f*(1-turn));
   a.female=.91f;a.blink=1-S(106,124,f);a.alarm=.51f+.29f*S(123,132,f);
   a.brow=.6f;a.open=.1f+.17f*alert;a.hair=hair;a.skin=rgb(0xe5a685);a.flush=rgb(0xd05d48);
   a.gaze={-2+62*S(120,124,f)+14*S(134,136,f),-15+18*S(126,130,f),83};
   int k=s.verts.size();
   a.head();pinna(a);
   {
     Local local(s,a.skull);
     s.egg({0,29,-42},{75,89,47},hair,HAIR,47,33);
     for(int j=0;j<92;j++){
        float w=noise(j),u=noise(j,21);
        V p={43+23*w,62+17*u,24+18*u};
        V b={63+22*w,51+13*w,19-34*u};
        V c={58+16*w,27-17*u,-42-12*w};
        V d={54+26*w,-23-47*u,-51+31*u};
        s.arc(p,b,c,d,[&](float t){return (.4f+6*sq(u))*sqrt(pos(sn(pi*(t*.8f+.1f))));},hair*(.39f+.93f*noise(j,24)),HAIR,19,6);
     }
   }
   // Soft tissue cannot cross the pane. Push the normal through the
   // derivative of the compression so the flat contact catches a broad light.
   for(;k<(int)s.verts.size();k++){
     auto &v=s.verts[k];float pen=v.p.z-glass+5;
     if(pen<=0)continue;
     float q=expf(-pen*.2f);
     v.p.z=glass-5*q;v.n=unit(v.n*V(q,q,1));
     if(v.c.x>111&&v.c.y>74&&v.c.x>v.c.z*1.21f)v.c=mix(v.c,rgb(0xf8b99d),sat(1-q)*.42f);
   }
 }
 void mullion(){
   s.block({bar,0,glass-3},{3.7f,53,4},rgb(0x534536),METAL);
   for(float d:{-1.f,1.f}){
    s.stick({bar+3.59f*d,-52,glass+.73f},{bar+3.59f*d,52,glass+.73f},.89f,gold,METAL,19);
    s.stick({bar+2.21f*d,-52,glass+1.02f},{bar+2.21f*d,52,glass+1.02f},.35f,gold,METAL,12);
   }
   s.stick({bar,-59,glass-.02f},{bar,59,glass-.02f},1.89f,rgb(0xb48348),METAL,22);
   for(int j=-1;j<=1;j++){
     V q={bar,29.f*j+4,glass+1.7f};
     s.egg(q,{1.36f,1.32f,.61f},gold,METAL,21,11);
     s.stick(q+Z*.53f-X*.93f-Y*.44f,q+Z*.53f+X*.93f+Y*.44f,.115f,navy,ARCH,7);
   }
 }
 void jewel(V center,float angle){
  Local loc(s,pose(center,-.28f+.36f*lift,.24f*(1-lift),angle));
  auto loop=[&](float z,float r,float d,V c){
   s.tube(76,12,GEM,c,[&](float u){return V(r*cs(u*tau),r*sn(u*tau),z);},d);
  };
  loop(0,20,3.94f,rgb(0xffc45e));loop(3.7f,20,1.12f,rgb(0xffdd8b));
  loop(3.5f,17.9f,.76f,rgb(0xb77b23));
  for(int i=0;i<9;i++){
    float a=i*.274f+.43f;
    s.egg({22*cs(a),22*sn(a),3.2f},{2,2,2},pearl,PEARL,9,6);
  }
  s.egg({0,-21,1},{10,9,7},gold,GEM,10,8);
  s.egg({0,-21,6},{7.1f,6.4f,4.9f},rgb(0xbc1538),GEM,8,6);
 }
 void waiter(){
  float reach=S(26,44,f),pluck=S(39,46,f),tip=S(69,90,f),hide=S(85,103,f),back=S(102,117,f);
  float lean=window(17,43,68,102,f),shift=sn(f*.102f);
  V shoulder={383-26*lean+5*alert,32-19*lean+8*alert,-1451+91*lean};
  Actor a{s};a.skull=pose(shoulder+V(-19-22*lean,156-15*lean+4*alert,23+49*lean),-.33f+.14f*alert,.49f-.47f*alert+.08f*lean,-.06f+.13f*lift-.15f*alert);
  a.skin=rgb(0xc98a58);a.hair=rgb(0x211723);a.stubble=.41f;a.age=.45f;
  a.alarm=.09f+1.6f*alert;a.brow=1.8f*(lift-alert);
  a.open=.07f+.36f*alert;a.pout=.16f;a.smile=.24f*(lift-alert);
  a.blink=window(31,34,35,39,f)+window(101,104,105,109,f);a.squint=.27f*(1-alert);
  a.gaze=mix(V(232,-74,-1030),V(-151,0,-147),S(105,109,f));a.head();
  Tailor w{s,a,shoulder};w.vest=rgb(0x2d3034);w.charcoal=navy;w.silk=wine;
  w.torso();w.pomade(1);w.moustache(.69f+.71f*alert);
  V pocket=shoulder+V(-78,-97,122);
  // A curved breast pocket and narrow folded welt follow the jacket.
  auto breast=[&](float u,float v){
     float a=u*2-1,w=52-11*sq(v);
     return pocket+V(a*w,27-94*v+4*a+11*a*a*v,33-22*a*a+23*a-61*v*v+3*sn(2*pi*u+v));
  };
  s.grid(38,25,CLOTH,[&](float u,float v){return Point(breast(u,v),w.vest,u*116,v*93);});
  s.grid(39,9,SILK,[&](float u,float v){
    return Point(breast(u,.127f*v)+Z*(2+3*sn(v*pi)),wine*.91f,u*116,v*13);
  });
  s.tube(33,8,METAL,gold,[&](float u){return breast(u,.026f)+Z*5;},1.43f);
  for(float d:{-1.f,1.f}){
    s.grid(18,21,CLOTH,[&](float u,float v){return Point(breast(d>0?1:0,v)-Z*u*84,w.vest,u*66,v*86);});
  }
  V arm=shoulder+V(144,-21,0),elbow=arm+V(52,-216,65);
  V wrist=elbow+V(-15,-73,212);
  w.arm(arm,elbow,wrist,w.vest,48);
  s.egg(wrist-Y*26,{41,56,24},a.skin,HAND);
  for(int j=0;j<4;j++)s.egg(wrist+V((j-1.5f)*17,-57,9),{11,32,14},a.skin,HAND,16,11);
  // The table sits closer than the jacket. The hand rises clear of the
  // jeweller's cushion, arcs to the pocket and finally releases the hoop.
  V base={208,-195,-1080};
  V hover=shoulder+V(-136,-3,297);
  V ring=mix(base,hover,lift)+X*(7*sn(lift*pi));
  ring=mix(ring,pocket+V(0,61,-9),tip);
  ring=mix(ring,pocket+V(1,-26,-23),hide);
  jewel(ring,.12f+.29f*sn(lift*pi)-.39f*tip);
  V pinch=ring+V(-3,19,0)+Y*(36*back+23*S(.64f,1,hide));
  pinch+=Z*(56*S(.58f,1,hide));
  pinch=mix(shoulder+V(-243,-147,176),pinch,reach);
  pinch+=Y*(49*sn(pi*reach));
  pinch+=V(-64,-136,41)*back;
  V palm=pinch+V(-74,19+12*tip,-11);
  V cuff=palm+V(-39,-2,-14);
  arm=shoulder+V(-146,-18,2);
  elbow=w.joint(arm,cuff,229,230,V(-.84f,-1,-.1f));
  w.arm(arm,elbow,cuff,w.vest,47);
  // Continuous wrist reaches through the turned-back cuff.
  V inlet=mix(cuff,elbow,.16f);
  s.tube(16,23,HAND,a.skin,[&](float u){
    return cubic(inlet,cuff,cuff+V(25,4,7),palm,u);
  },[](float u){return 24+3*sn(pi*u);});
  s.grid(42,21,HAND,[&](float u,float v){
    float m=tau*u,h=sqrt(S(0,.31f,v)*S(1,.75f,v));
    V p=V(-51+89*v,3*sn(pi*v)+(26+13*v)*sn(m)*h,(20+5*v)*cs(m)*h);
    return Point(palm+roll(p,.29f),a.skin,v*98,m*21);
  },true);
  V index=pinch+V(4,-3+23*(1-pluck)+21*back,1);
  ringFinger(s,index,pinch+V(-6,21,4),pinch+V(-31,47,-4),palm+V(8,21,0),Z,10,a.skin,pluck);
  V thumb=pinch+V(-6,-7-21*(1-pluck)-3*back,6);
  ringFinger(s,thumb,thumb+V(-23,-6,5),palm+V(14,-32,16),palm+V(1,-12,7),Z,12,a.skin,pluck);
  for(int j=0;j<3;j++){
    V p=palm+V(18,-21+j*17.f,1-3.f*j);
    ringFinger(s,p+V(8,-10,-35),p+V(33,-14,-10),p+V(39,-2,12),p,Z,10.1f,a.skin);
  }
 }
 void extra(){
   // The waiter passes in profile. The low pass window cuts above the
   // elbows. A short arm swing and the counter-rotation of the shoulders
   // share a stride phase, so the illuminated shoulder crosses the seam.
   if(f>41)return;
   float phase=.271f*f-.5f;
   V p={573-31.4f*f+4*sn(2*phase),56+8*cs(2*phase),-741-26*sn(phase)};
   Frame walk=pose(p,-1.33f+.147f*sn(phase),.047f,.052f*cs(phase));
   Frame face=pose({2,162,23},-.166f,.123f+.038f*cs(2*phase),.031f);
   Actor a{s};a.skull=walk.child(face);a.fast=true;
   a.hair=rgb(0x201828);a.skin=rgb(0x874927);a.gaze=walk(11,31,841);a.head();
   Local local(s,walk);a.skull=face;
   Tailor w{s,a,{}};
   w.vest=cream;w.charcoal=rgb(0xe0ceb8);w.silk=navy;w.cotton=cream;
   w.torso(false);w.pomade(1,false);
   s.tube(27,11,TAPE,cream,[&](float u){
     return V(49*cs(u*tau),40+5*sn(u*tau),11+49*sn(u*tau));
   },14.f);
   for(float d:{-1.f,1.f}){
     V from={142*d,-5,-6};
     V elbow=from+V(22*d,-275,79*d*sn(phase+.11f));
     V wrist=elbow+V(5*d,-214,64+92*d*sn(phase-.27f));
     auto centre=[&](float t){
        V a=from+V(-29*d,43,1);
        if(t<.59f)return cubic(a,from+V(16*d,-33,4),elbow+Y*93,elbow,t/.59f);
        return cubic(elbow,elbow-Y*63,wrist+Y*61,wrist,(t-.59f)/.41f);
     };
     s.grid(33,46,CLOTH,[&](float u,float t){
        float q=tau*u;
        V p=centre(t),axis=unit(centre(t+.001f)-centre(t-.001f));
        V x=unit(cross(Z,axis)),z=cross(axis,x);
        float sleeve=sqrt(S(0,.131f,t))*(61-18*t+5*g(t,.35f,.16f));
        float fold=1.92f*sn(31*t+2*sn(q*2))+.82f*sn(q*6-t*11);
        float r=sleeve+fold*g(t,.52f,.29f);
        return Point(p+(x*sn(q)+z*cs(q))*r,cream,q*57,t*540);
     },true);
     V tangent=unit(wrist-elbow);
     s.stick(wrist+Y*34,wrist,44,cream,TAPE,23);
     w.grasp(wrist+tangent*28,tangent,Z,unit(cross(Z,tangent)),a.skin);
   }
   for(int j=0;j<4;j++)s.egg({18,-70.f-j*44,91},{6,6,4},navy,TAPE,14,8);
 }
 void dining(){
  // Burgundy booth, linen service, a wine cabinet and the brass sconces.
  s.block({0,0,-2911},{1700,950,88},rgb(0x133647),ARCH);
  for(int j=-4;j<=5;j++){
    float x=j*340.f;
    s.block({x,0,-2781},{17,940,21},navy,ARCH);
    for(float d:{-1.f,1.f})s.stick({x+d*14,-751,-2761},{x+d*14,821,-2761},4.2f,gold,METAL);
    for(int k=0;k<4;k++){
      float y=363*k-551.f;
      s.block({x+163,y,-2653},{173,16,141},rgb(0x412125),WOOD);
      s.stick({x-5,y+13,-2508},{x+340,y+13,-2508},7,gold,METAL,9);
      for(int i=0;i<4;i++){
       V p={x+44+81.f*i,y+14,-2616};float h=241+62*noise(i,j,k);
       V c=noise(j,i,k)<.5f?rgb(0x193731):rgb(0x391a1e);
       s.tube(17,11,GLASS,c,[&](float u){return p+Y*(u*h);},[](float u){return 15+21*S(.77f,.56f,u)+4*S(.94f,.95f,u);});
       s.stick(p+Y*(h*.19f),p+Y*(h*.47f),36.9f,cream*.64f,TAPE,13);
       s.stick(p+Y*(h*.88f),p+Y*(h*1.03f),17,gold,METAL,11);
      }
    }
  }
  for(int j=0;j<4;j++){
    V p={14+447.f*j-183*(j==1),148+127*cs(2*j),-2123};
    s.stick(p+Y*629,p,7.6f,gold,METAL);
    s.egg(p,{37,57,39},cream,LAMP,23,14);
    s.grid(44,11,SILK,[&](float u,float v){
      float a=tau*u,r=99-42*v+2.2f*cs(22*a);
      return Point(p+V(r*sn(a),117*v-4,r*cs(a)),rgb(0xffbe65),u,v);
    },true);
    s.tube(44,8,METAL,gold,[&](float u){return p+V(99*sn(u*tau),-4,99*cs(u*tau));},3.7f);
  }
  for(int j=0;j<4;j++){
    V p={43+291.f*j,-156,-2018+17.f*j};
    for(int i=0;i<9;i++)s.egg(p+X*(31*i-124),{23,137+33*cs(.36f*(i-4)),44},wine,CLOTH,14,11);
    s.arc(p+V(-143,69,0),p+V(-114,207,0),p+V(101,205,0),p+V(146,69,0),12.f,gold,METAL);
  }
  // Pleated tablecloth and buttoned display pillow.
  s.block({398,-264,-984},{388,19,201},cream,CLOTH);
  s.grid(121,19,CLOTH,[&](float u,float v){
    float x=-5+858*u;return Point({x,-246-172*v,-789+v*(13*sn(62*u+sn(8*u))+9*sn(89*u))},cream,x,v*162);
  });
  s.egg({208,-239,-1080},{81,9,71},navy,CLOTH,31,12);
  s.egg({208,-230,-1080},{78,12,67},wine,SILK,31,12);
  s.tube(41,8,METAL,gold,[&](float u){return V(208+78*cs(tau*u),-232,-1080+65*sn(tau*u));},2);
  for(int j=0;j<4;j++){
    V p={489,-244+j*8.f,-1037};float r=115-j*4;
    s.egg(p,{r,8,r},cream,CREAM,51,10);
    s.tube(61,7,METAL,gold,[&](float u){return p+V(r*sn(tau*u),.3f,r*cs(tau*u));},1.83f);
  }
  for(int j=0;j<2;j++){
    V p={513+j*61.f,-219,-968-j*114.f};
    s.egg(p,{52,4.2f,52},pearl,GLASS,27,10);s.stick(p,p+Y*93,5,pearl,GLASS,11);
    s.grid(43,21,GLASS,[&](float u,float v){
      float r=6+51*sqrt(S(0,.57f,v))-11*sq(v);
      return Point(p+V(r*cs(tau*u),88+134*v,r*sn(tau*u)),pearl,u,v);
    },true);
    s.egg(p+Y*137,{45,39,45},wine,GLASS,31,19);
    s.tube(53,8,METAL,gold,[&](float u){return p+V(46*sn(tau*u),222,46*cs(tau*u));},1.21f);
  }
 }
 V shade(Surface a,int x,int y){
   V p=a.p,n=a.n,v=a.view,r=reflect(v,n);bool near=p.z>-394;
   float u=a.u,t=a.v;bool ear=a.mat==SKIN&&near;
   if(a.mat==LAMP)return V(3.6f,1.63f,.39f);
   if(a.mat==SILK&&p.z<-2010)return V(1.1f,.31f,.078f)*(.85f+.2f*sn(u*138.f))*(.86f+.48f*sat(-n.y));
   V warm=V(1,.62f,.34f),cold=V(.33f,.71f,1);
   V d=near?unit(V(.83f,.61f,.57f)):unit(s.light.f.p-p);
   float l=dot(n,d),fr=high(1-sat(dot(v,n)));
   float sh=near?1:s.visible(p,n,l);
   if(a.mat==EYE)return eyeLight(a,near?rgb(0x43947e):rgb(0x754724),warm*(near?1.46f:1.9f),d,cold*.32f,sh);
   float lamp=high(pos(1-abs(r.y-.48f)*3))*pos(.41f+.59f*sn(17*r.x+21*r.z));
   float pass=g(abs(r.x),.71f,.081f)*g(r.y,.11f,.33f);
   float window=g(r.x,-.29f,.18f)*g(r.y,.02f,.67f)+.28f*g(r.y,-.58f,.08f);
   if(a.mat==METAL||a.mat==GEM||a.mat==GLASS){
     float rub=near?fnoise(p.x*31,p.y*.9f):fnoise(u*13,t*.61f);
     V box=warm*(lamp*3.1f+pass*2.3f)+cold*(window*1.32f);
     if(a.mat==GLASS)return albedo(a.c)*V(.061f,.081f,.087f)+box*(.13f+fr)+warm*.39f*fr;
     V c=albedo(a.c)*(.74f+.17f*rub);
     if(a.mat==GEM)return c*(.76f+sq(sat(l))*1.53f)+box*(c*.93f+K*.23f)*2+warm*p16(sat(dot(d,r)))*3.1f;
     return c*(.084f+.42f*sat(l))+box*(c+.068f*K)+cold*fr*.31f;
   }
   if(a.mat==PEARL)return V(.81f,.67f,.53f)*(.55f+sat(l))+V(.25f,.17f,.45f)*r.y+warm*2.41f*p32(sat(dot(r,d)));
   bool skin=a.mat==SKIN||a.mat==FACE||a.mat==HAND||a.mat==NAIL||a.mat==SKIN2;
   float tex=fnoise(u*(near?4.1f:.52f),t*(near?4.1f:.42f));
   if(skin){
     float pores=fbm(u*2.4f,t*2.1f);
     a.c*=1+.041f*tex+.023f*pores;
     if(near){
       n=unit(n+V(tex,-pores,0)*.048f);
       float freckle=S(.5f,.84f,fnoise(u*.54f,t*.63f)) * S(.12f,.51f,tex);
       a.c*=1-.21f*freckle;
     }
   }
   if(a.mat==CLOTH||a.mat==SILK||a.mat==HAIR)a.c*=1+.091f*tex;
   float ao=s.obscurance(p,n,x,y);
   if(near){
     float key=sat((dot(d,n)+.071f)/1.071f);
     float rim=p8(sat(dot(v,n)*.43f+dot(n,unit(V(-1,.43f,0)))));
     V fill=V(.047f,.073f,.12f)+cold*(.22f*sat(-n.x)+.127f*sat(n.y));
     V c=albedo(a.c)*((fill+warm*(1.12f*key))*ao+V(.024f,.041f,.071f));
     return c+cold*(rim*.44f+fr*.05f)+warm*(p32(sat(dot(d,r)))*.073f)+V(.091f,.012f,.009f)*(ear?1:0)*sat(-l);
   }
   float dist=1-S(1490,2640,-p.z);
   V fill=V(.1f,.124f,.18f)*(1+.21f*n.y);
   V edge=cold*(sq(sat(dot(n,unit(V(.88f,.65f,-.58f)))))*.83f);
   V key=warm*(2.47f*sh*sat((l+.23f)/1.23f));
   float spec=p16(sat(dot(r,d)));
   V col=albedo(a.c)*((fill+key+edge)*ao+warm*.11f*sat(-n.y))+edge*(.06f+.71f*fr)+warm*(sh*spec*(skin?.054f:.03f));
   return col*(.176f+.824f*dist)+V(.006f,.009f,.015f)*(1-dist);
 }
 void steam(){
   // Trace the condensation in window coordinates. The ear sweeps a
   // depression in the film and a few heavy beads drain through its rim.
   vector<V> original=s.color;
   float clear=S(22,42,f);
   for(int y=0;y<s.h;y++)for(int x=0;x<int(.529f*s.w);x++){
     int i=y*s.w+x;
     float k=148.f*s.ss/s.cam.lens;
     float u=(x-s.w*.5f)*k,v=(y-s.h*.5f)*k;
     if(u>2.1f)continue;
     float el=sqrt(sq((u+47-.13f*v)/23.8f)+sq((v+.41f)/31.2f));
     float contour=el+.043f*fbm(u*.18f,v*.13f);
     float frost=(1-.92f*clear*S(1.09f,.87f,contour));
     float haze=.51f+.16f*fbm(u*.18f,v*.124f)+.121f*fnoise(u*5,v*5);
     haze*=1-.26f*turn*g(u,-41,19)*g(v,1,10);
     float fog=sat(frost*haze*(.54f+.18f*fnoise(u*1.4f,v*.21f))+.14f*clear*g(contour,1,.041f));
     V c=original[i];
     V stream;
     float bead=0,light=0;
     for(int j=0;j<2;j++){
       float d=j?2.4f:5.8f;
       float uu=u/d,vv=(v-(j?0:2.17f*f/24))/d;
       int ix=floorf(uu),iy=floorf(vv);
       float a=noise(ix,iy,5+j),b=noise(ix,iy,3+j);
       float dx=frac(uu)-.23f-.54f*a,dy=frac(vv)-.26f-.46f*b;
       float radius=.013f+.121f*high(noise(ix,iy,13+j));
       float r=(sq(dx)+sq(dy*.81f))/sq(radius);
       if(r<1.15f){
         float t=S(1.15f,.61f,r)*frost;
         bead+=t;stream+=V(dx,dy)*d*(2.7f*t/k);
         light+=t*(.67f*g(dx/radius,.19f,.34f)*g(dy/radius,-.57f,.32f)+.19f*S(.15f,1,r));
       }
     }
     V dark=V(.061f,.17f,.24f),sky=V(.33f,.59f,.67f);
     if(bead>0)c=mix(c,sample(original,s.w,s.h,x-stream.x,y-stream.y)*(.54f+.47f*sat(stream.y)),sat(bead));
     s.color[i]=mix(c,mix(dark,sky,.32f+.37f*sat(-u/64)),fog)+V(.71f,.94f,1)*light;
   }
 }
 void optics(){
   // Both pupils see the same original z. Convert each true reciprocal
   // distance to its circle of confusion, then gather with depth guarding.
   vector<float> discs(s.w*s.h);
   for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
     int i=y*s.w+x;float z=s.z[i];
     float m=s.control?0:S(.577f,.571f,float(x)/s.w);
     float near=51*pos(abs(1-z*163)-15*z);
     float far=12*pos(abs(1-z*1280)-147*z);
     float disc=min(61.f,mix(far,near,m));
     discs[i]=disc;
   }
   s.focusPull(&discs);
 }
 void run(){
   s.camera({0,0,0},{0,0,-1490},39.5f);
   s.shadows(1184,{-481,722,-739},{337,0,-1411},.81f);
   s.penumbra=6;s.bias=1.91f;s.ao=.63f;
   dining();waiter();extra();listener();mullion();
   s.shoot([&](Surface a,int x,int y){return shade(a,x,y);},[&](int,int){return V(.014f,.023f,.031f);});
   steam();optics();
   s.exposure=1.04f;s.contrast=1.127f;s.falloff=1.1f;s.bloom=.107f;s.grain=1.41f;
   s.print();
 }
};
}
inline void listeningShot(Lens&s){listening::Pass(s).run();}
