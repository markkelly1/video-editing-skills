#pragma once
namespace plate {
using namespace cast;
const V ruby=rgb(0x94182c),rose=rgb(0xde4838),gold=rgb(0xcd9249),oak=rgb(0x984427),blue=rgb(0x305771),silk=rgb(0xb5ebec);
struct Cue{
 float t,hold,dip,extend,spin,final,glow;
 V waist,palm0;
 Cue(float frame):t(frame){
   hold=S(13,47,t);dip=g(t,51,10);extend=S(50,74,t);
   spin=S(15,85,t);final=S(97,139,t);
   glow=(.38f+.62f*S(0,18,t))*(1-.65f*g(t,87,1.2f)-.46f*g(t,94,1.1f))*S(99,95,t);
   waist={-1.04f+.49f*hold-.1f*extend,2.44f-.30f*hold-.17f*dip+.49f*extend,0};
   palm0=waist+V(.47f,-.248f,.18f);
 }
};
V ripple(float a,float t,float v,int k){
   float delay=.017f*v+.019f*k,phi=a+t*3+delay,fold=sn(22*phi+.34f*sn(13*a+3*t));
   float r=.137f+(.416f-k*.029f)*v+v*(.012f*fold+.037f*sn(8*phi));
   float y=.12f-(.124f+.038f*k)*v-.048f*pow4(v)+(.067f*sn(4*phi+1)+.019f*fold)*v+.022f*sn(3*a+7*t)*v;
   return {sn(a)*r,y,cs(a)*r};
}
void dancer(Stage&s,Cue k){
    float t=k.t,spiral=tau*k.spin;
    float reach=S(45,83,t),pull=window(11,28,48,70,t);
    Look m;m.bun=true;m.female=1;m.loose=0;m.sleeve=0;
    m.skin=rgb(0xf8bc9a);m.hair=rgb(0xdb8655);m.trousers=rgb(0xf3d8ce);m.shirt=silk;
    m.blink=g(t,21,2)+g(t,71,2);m.smile=.96f;m.gaze=.55f;
    Frame hip=pose({0,-.12f,0},.31f+spiral+.34f*reach,.06f*cs(t*.14f),-.12f*reach);
    Frame torso=hip.child(pose({},.18f*sn(3+spiral),-.16f*reach,-.26f*reach+.12f*pull));
    body(s,torso,m);
    head(s,torso.child(pose({0,.702f,.019f},.43f-.35f*pull+.31f*reach,.2f-.38f*reach,.11f*reach)),m);
    // Jewelled straps and the open V above the silver waist.
    for(float d:{-1.f,1.f}){
       s.tube(18,6,GEM,ivory*1.2f,[&](float u){return torso(d*(.124f-.107f*u),.512f-.372f*u,.087f+.067f*sn(pi*u)+.023f*sn(2*pi*u));},.007f);
       for(int n=0;n<6;n++)s.bead(torso(d*(.102f-.016f*n),.37f-.036f*n,.171f-.009f*n),.009f,ivory*1.5f,METAL,8);
       V shoulder=torso(.181f*d,.474f,0);
       float angle=d<0? .10f+.94f*pull+.13f*reach : -.32f+1.42f*pull+1.64f*reach;
       V dir=torso.dir(unit(V(d*cs(angle),sn(angle),.22f+.55f*pull)));
       V wrist=arm(s,m,shoulder,shoulder+dir*(.558f-.104f*pull+.032f*reach),torso.dir({d*.8f,-1,-.87f}));
       V hand=torso.dir(unit(V(d*cs(angle+.21f),sn(angle+.21f),.04f)));
       palm(s,wrist,hand,torso.z,d,m,.08f,.36f);
    }
    for(float d:{-1.f,1.f}){
       V socket=hip(d*.087f,0,0);
       float a=d<0?.42f+.33f*pull+.99f*reach:-.14f+.14f*pull+.39f*reach;
       V dir=hip.dir(unit(V(d*sn(a),-cs(a),d<0?-.46f*reach:.025f)));
       V ankle=socket+dir*(d<0?.892f-.21f*pull:.895f-.248f*window(5,34,52,79,t));
       V knee=leg(s,m,socket,ankle,hip.dir({.77f*d,.15f,.89f}));
       V toe=unit(ankle-knee+hip.z*.24f+hip.x*(.22f*d));
       V axes=unit(cross(hip.z,dir));
       s.egg(ankle+toe*.054f,{.049f,.138f,.046f},rgb(0xffaaa1),SILK,16,9,segment(ankle,ankle+toe,hip.z));
       for(int i=0;i<3;i++)s.ring(mix(ankle,knee,.058f+i*.038f),axes*(.036f+i*.003f),unit(cross(axes,dir))*.04f,.007f,ivory,SILK,18,5);
    }
    {
       Local skirt(s,hip);
       for(int n=2;n>=0;n--){
         s.grid(210,10,SILK,[&](float u,float v){
             return Point(ripple(u*tau,k.spin,v,n),mix(silk,ivory,.46f*v)*(1-.18f*n),u,v);
         },true);
         s.tube(222,5,GEM,n?ivory:silk*1.52f,[&](float u){return ripple(u*tau,k.spin,1,n);},.005f);
         for(int i=0;i<77&&n==0;i++){
             float a=tau*i/77;
             s.tube(9,4,SILK,i%4==0?gold*1.2f:ivory*1.08f,[&](float v){return ripple(a+.075f*sn(v*6),k.spin,.54f+.44f*v,n)+Y*.004f;},.003f);
             s.bead(ripple(a,k.spin,.972f,n)+Y*.009f,.009f,ivory*1.21f,GEM,6);
         }
       }
       s.ring({0,.132f,.011f},X*.14f,Z*.11f,.016f,gold,GEM,36);
    }
}
void cleaner(Stage&s,Cue k){
    float t=k.t,release=S(4,31,t),lift=k.hold,bend=S(104,141,t);
    V centre(1.04f-.20f*lift+.1f*bend,.927f-.134f*k.dip+.055f*k.extend-.086f*bend,0);
    Look m;m.hat=m.beard=m.bib=true;m.skin=rgb(0xe89857);m.trousers=blue*1.2f;m.shirt=rgb(0xffd589);
    m.raise=.23f+g(t,101,7);m.smile=.82f-k.final;m.blink=g(t,40,2)+g(t,97,2.5f);
    Frame bodyF=pose(centre,-.41f-.39f*lift,.145f*(1-lift)+.52f*bend,.09f+.16f*lift+.47f*bend);
    body(s,bodyF,m);
    head(s,bodyF.child(pose({0,.72f,.031f},-.41f-.3f*release,-.02f-.47f*lift+.86f*bend,.13f)),m);
    for(float d:{-1.f,1.f}){
        V ankle(.918f+.205f*d,.088f+(.021f*k.extend*(1-bend))*(d<0?1.f:0.f),-.14f*d);
        leg(s,m,centre+V(d*.096f,0,.035f*d),ankle,unit(V(-.7f+.32f*d,0,.74f)));
        shoe(s,pose(ankle,-.51f+.48f*d,d<0?.094f*k.extend*(1-bend):0),m.boots);
    }
    V broom(1.46f,.078f,.098f);
    float theta=-.115f-.407f*S(9,31,t)+.059f*g(t,34,3);
    V shaft(-sn(theta),cs(theta),0);
    s.stick(broom,broom+shaft*1.64f,.018f,oak*1.4f,WOOD,10);
    s.box(broom,{.516f,.065f,.153f},oak,WOOD);
    for(int j=0;j<35;j++){
       V q=broom+V(-.23f+.0136f*j,-.027f,.034f);
       s.stick(q,q+V(.007f*randpm(j),-.051f,.008f*randpm(5,j)),.011f,gold*(.61f+.29f*noise(j)),CLOTH,5);
    }
    // Trolley stop receives the broom.
    s.box({2.36f,.265f,-.23f},{.74f,.43f,.55f},blue*.62f,PAINT);
    for(float d:{-1.f,1.f}){
       V p(2.36f+d*.29f,.09f,.053f);s.bead(p,.089f,ink);s.bead(p+Z*.067f,.041f,gold,METAL);
       s.stick(p,p+Y*1.07f,.019f,gold,METAL);
    }
    s.stick({2.07f,1.151f,.053f},{2.65f,1.151f,.053f},.025f,gold,METAL);
    for(int i=0;i<3;i++)s.box({2.39f,.531f+.092f*i,-.11f},{.44f,.086f,.26f},ivory*(.84f+.06f*i),CLOTH);
    for(float d:{-1.f,1.f}){
        V sh=bodyF(.186f*d,.464f,0);
        float take=d<0?lift:S(22,56,t);
        V toward=d<0?k.palm0-V(.052f,.042f,.0f):k.palm0+V(.156f,-.042f,.147f);
        V rest=d<0?sh+V(-.139f,-.55f,.116f):broom+shaft*1.13f-X*.064f;
        V target=mix(rest,toward,take)+V(d*.085f,.04f,.17f)*sn(take*pi);
        target=mix(target,sh+V(.45f*d,-.39f,.17f),bend);
        V wrist=arm(s,m,sh,target,V(d*.13f,-.82f,-.56f));
        V hand=mix(d<0?-Y:X,V(-.52f,.88f,.067f),take);
        palm(s,wrist,mix(hand,V(.45f*d,-.78f,.18f),bend),Z,d,m,d>0?.88f*(1-release):.18f);
    }
}
void theatre(Stage&s,Cue k){
    // Staggered velvet travellers tucked behind carved picture-frame wings.
    for(int n=0;n<3;n++){
      float layer=n==2?1.f:.81f;
      for(float d:{-1.f,1.f}){
        auto fold=[&](float u,float v){
           float a=u*tau*(9+n*3)+.6f*sn(6*v+u*5),x=(n==2?-.04f:3.13f+.36f*n-.49f*sq(v))*d;
           float spread=n==2?7.f:2.4f;
           return V(x+d*(u*spread+.013f*sn(a)),v*7-.04f+.037f*cs(a*2),1.24f-2.51f*n+.134f*cs(a)+.032f*sn(2*a)+.026f*sn(v*9+a*3));
        };
        s.grid(266,39,SUEDE,[&](float u,float v){return Point(fold(u,v),ruby*layer*(n==2?.65f:1.11f),u,v);});
        for(float z:{.024f,.031f})s.tube(204,5,METAL,gold,[&](float u){return fold(u,z)+Z*.021f;},.008f);
      }
    }
    for(float d:{-1.f,1.f}){
       float x=d*3.61f;
       for(int n=0;n<4;n++){
          V p(x+.072f*d*n,-.31f,1.58f+.032f*cs(n*2));
          rod(s,p,p+Y*7,.043f,.047f,gold*(.67f+.36f*cs(n*3)),METAL,12);
       }
       for(int i=0;i<16;i++){
          V p(x+.097f*d,.025f+i*.331f,1.65f);
          s.ring(p,X*.073f,Y*.139f,.011f,gold,METAL,18,6);
          s.egg(p,{.036f,.074f,.029f},gold,METAL,9,6);
       }
       for(int n=0;n<2;n++){
          auto rope=[&](float u){return V(d*(3.11f+.77f*u),2.01f-.54f*sn(pi*u)+n*.063f,1.52f+.194f*sn(pi*u));};
          s.tube(52,7,METAL,gold,rope,.028f);
          for(int i=0;i<36;i++)s.bead(rope(i/35.f),.033f,ivory*.68f,METAL,7);
       }
       V p(d*3.10f,2.035f,1.52f);
       s.egg(p,{.074f,.095f,.068f},gold,METAL,12,7);
       for(int i=0;i<31;i++){
          V off=wave(tau*i/31);
          s.stick(p+off*.034f,p-Y*(.39f+.06f*noise(i))+off*.098f,.009f,gold,CLOTH,5);
       }
    }
    // Suspended swags and working lamps.
    for(int n=-1;n<2;n++){
      auto swag=[&](float u,float v){
          return V(n*3.84f+3.87f*(u-.5f),6.78f-(.45f+v*1.07f)*sn(pi*u)-.71f*v,-2.32f+.37f*sn(pi*u)+.052f*sn(28*v));
      };
      s.grid(65,55,SUEDE,ruby*1.11f,3,2,swag);
      for(float q:{.91f,.97f})s.tube(72,5,METAL,gold,[&](float u){return swag(u,q)+Z*.041f;},.013f);
      for(int i=0;i<73;i++){
         V a=swag(i/72.f,1);s.stick(a,a-Y*(.08f+.029f*cs(i)),.014f,gold,CLOTH,5);
      }
    }
    // A swinging bare work light, chain, enamel shade and bulb.
    V point(-3.49f,3.22f+.015f*cs(k.t*.075f),-1.6f);point.x+=.106f*sn(k.t*.075f);
    s.stick({-3.49f,6,-1.6f},point,.012f,ink,STEEL);
    Local lamp(s,pose(point,0,0,.04f*sn(k.t*.075f)));
    shape(s,blue,PAINT,{{0,.218f,.218f},{.026f,.222f,.222f},{.061f,.181f,.181f},{.124f,.053f,.053f},{.215f,.033f,.033f}},30);
    s.ring({},X*.218f,Z*.218f,.012f,gold,METAL);
    s.egg({0,-.043f,0},{.084f,.11f,.084f},V(36,17,9)+V(560,360,173)*k.glow,LAMP,18,12);
}
void shot(Stage&s){
    Cue k(s.t);
    V eye(.06f*sn(.033f*k.t),1.24f,10.24f-.49f*S(0,127,k.t));
    s.cam=View(s.W,s.H,eye,{-.04f+.74f*k.final,2.085f-.91f*k.final,0},1.055f+.73f*S(99,143,k.t));
    Lights L;L.key=unit(V(-4,6,3.8f));L.direct={1.14f,.835f,.648f};L.fill={.305f,.297f,.385f};L.rim={.76f,.52f,.29f};
    cleaner(s,k);theatre(s,k);
    s.shadows(1200,{-4,6,3.8f},{0,1.19f,0},.86f);
    for(int i=-12;i<10;i++){
      s.box({0,-.051f,i*.384f},{12,.10f,.38f},oak*(.88f+.21f*noise(i)),WOOD);
    }
    for(int i=-6;i<=6;i++){
       V p(.57f*i,.015f,2.79f);
       s.egg(p,{.114f,.117f,.129f},ink,METAL,16,9);
       s.egg(p+Y*.087f-Z*.053f,{.071f,.083f,.072f},V(484,326,148),LAMP,14,9);
       s.ring(p,X*.127f,Z*.131f,.012f,gold,METAL,22);
    }
    s.def={16,5,16};
    s.develop([&](Surface a,int,int){
       V p=a.p;
       float vis=s.visibility(p+a.n*.0041f,.006f);
       V col=L.shade(a,vis);
       float lamp=k.glow*1.64f/(1+sq(len(p-V(-3.46f,3.17f,-1.72f))*.84f));
       if(a.mat==SUEDE){
          float r=sq((p.x+.07f*p.y)/4.4f)+sq((p.y-1.4f)/3.25f);
          float fold=.32f+.66f*pos(dot(a.n,unit(V(-.24f,.3f,.73f))));
          col=(col*fold+a.c*(.041f+.12f*sq(1-abs(a.n.z))))*(.69f+.23f*lamp-.21f*sat(r));
          col+=a.c*(.14f+.074f*sn(p.x*6))*S(3,.08f,p.y);
       }
       if(a.mat==WOOD&&p.y<0){
          float n=value(p.x*2,p.z*102),st=sn(p.z*160+value(p.x*.6f,p.z*12)*4);
          float shine=pow8(pos(dot(a.n,unit(a.view+unit(V(-.16f,.32f,-1))))));
          col*=.65f+.19f*n+.064f*st;
          col+=V(73,36,13)*(g(p.x,-3.49f,.16f)*k.glow+g(p.x,.8f,.28f)*.37f)*(1.3f+st*.43f)*g(p.z,1.62f,.95f);
          col+=V(92,54,29)*shine*(.74f+.22f*cs(6*p.x)+.34f*n)*vis;
          col*=.66f+.58f*g(p.x,.23f,1.92f)*g(p.z,0,1.57f);
          col*=1-.38f*g(p.z,.04f,.40f)*g(p.x,.89f,.44f);
       }
       if(a.mat!=LAMP)col+=V(36,20,10)*lamp;
       return col+V(4,2,6);
    });
    contact(s,.31f);
    if(!s.control&&k.glow>0){
       // The real dancer stands on a side rostrum. Reflect its whole local frame
       // through a raked vertical plate before projecting the virtual set.
       Stage b(s.w,s.h,2,s.t,'a');b.cam=s.cam;b.def={};
       V n=unit(V(-.71f,.023f,.77f)),o(0,1.5f,7.41f);
       auto fold=[&](V p){return o+reflect(p-o,n);};
       V virtualHip=mix(eye,k.waist,.44f);
       Frame live{fold(virtualHip),reflect(X,n),reflect(Y,n),reflect(Z,n)};
       float scale=.44f*2.004f;
       b.F={fold(live.p),reflect(live.x,n)*scale,reflect(live.y,n)*scale,reflect(live.z,n)*scale};
       dancer(b,k);
       Lights l;l.key=unit(V(3,4,3));l.direct={1.03f,1.12f,1.2f};l.fill={.27f,.44f,.55f};l.rim={.55f,.9f,1.17f};
       b.shadows(768,virtualHip+V(3,4,3),virtualHip,2.27f);
       b.develop([&](Surface a,int,int){
          float vis=b.visibility(a.p+a.n*.0013f,.002f);
          V c=l.shade(a,vis);
          return c+V(59,108,119)*pow4(1-dot(a.n,a.view));
       });
       contact(b,.26f);
       auto aura=b.blur(b.color,s.w/49);
       auto soft=b.blur(b.color,max(1,s.w/530),1);
       for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
          int i=y*s.w+x;
          V r=s.cam.f.dir(V((x+.5f-s.w*.5f)*s.ss/s.cam.lens,-(y+.5f-s.h*.5f)*s.ss/s.cam.lens,-1));
          float d=dot(o-eye,n)/dot(r,n);
          if(d<=0||s.z[i]*d>1)continue;
          V p=eye+r*d;
          float u=dot(p-o,unit(cross(Y,n)));
          float brassline=1-S(.001f,.006f,abs(u+.695f));
          float R=.57f+.23f*sq(1+dot(unit(r),n));
          V reflected=(b.color[i]*.91f+soft[i]*.09f+sample(soft,s.w,s.h,x+.0046f*s.w,y-1)*.089f+aura[i]*.24f)*R;
          s.color[i]+=reflected*(k.glow*(1-brassline));
       }
    }
    // Exposure blooms around the practical light itself.
    V bulb=s.cam.screen({-3.49f+.106f*sn(k.t*.075f),3.17f,-1.6f})/s.ss;
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
       float r=(sq(x-bulb.x)+sq(y-bulb.y))/sq(s.w*.039f);
       s.color[y*s.w+x]+=V(114,54,25)*(k.glow/(1+r));
       float dy=(y-bulb.y)/s.w,dx=(x-bulb.x)/s.w;
       float cone=S(-.002f,.021f,dy)*S(.289f,.034f,dy)*S(.045f+dy*.62f,.012f+dy*.24f,abs(dx));
       s.color[y*s.w+x]+=V(46,24,10)*(cone*k.glow);
    }
    print(s,.20f,.38f,3.1f,.089f);
}
}

