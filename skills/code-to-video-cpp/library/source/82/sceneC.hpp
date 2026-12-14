// 82c | A springboard, a drop and two tensioned patches
#include "fleece.hpp"
namespace Cedar {
enum {WEB=M01,CLAW,BEAD,GUARD,TRUNK,NEEDLE};
float deploy,bank;
void coat(Stage&g,Skin& f){
 if(f.m==WEB){
    float u=f.uv.x,v=f.uv.y;
    float expansion=f.uv.z;
    float drizzle=noise2(47*u,26*v);
    float vein=s(.14f,.027f,abs(sinf(29*u+.67f*sinf(v*6+u*7)+.08f*drizzle)));
    float crease=s(.79f,.99f,cosf(67*u+4*v+4.4f*sinf(v*7)));
    float open=control?.21f:s(.34f,1.37f,expansion);
    float thin=control?.14f:open*(1-.34f*vein-.17f*crease);
    float sh=g.shade(f.p,g.lamp);
    float limb=min(s(.02f,.22f,u),s(.98f,.78f,u))*s(.02f,.29f,v)*s(1,.88f,v);
    float through=thin*(.16f+.84f*limb)*(.28f+.72f*sh);
    V glow=mix(rgb(0xa53c21),rgb(0xffb634),s(.02f,.89f,through));
    glow=mix(glow,rgb(0xffde7b),s(.66f,.97f,through));
    V opaque=mix(rgb(0x552616),rgb(0xac4c24),.38f+.36f*drizzle+.19f*limb);
    f.c=mix(opaque,glow,s(0,.71f,through));
    f.c=f.c*(1+.054f*drizzle);
    f.sh=sh;f.wrap=.37f;f.pass=.12f;f.sp=.064f;
    f.glow=glow*(through*.75f+.037f);
 }
 if(f.m==FUR||f.m==GUARD){
   float side=pow4(1-f.nv),light=max(0.f,dot(f.n,g.lamp));
   float nap=noise(f.uv*68);
   f.c=f.c*(.98f+.11f*nap);
   f.wrap=.4f;f.sp=.029f;f.pass=.1f;
   f.glow=V{1,.61f,.29f}*((41*light+96*side)*(.36f+.64f*f.sh)*f.ao);
 }
 if(f.m==BEAD){
   V e=reflect(-f.e,f.n);
   float spot=s(.101f,.011f,len2(e-norm(g.cam.axes*V{-.35f,.51f,.69f})));
   float other=s(.026f,.009f,len2(e-norm(g.cam.axes*V{.31f,.14f,.84f})));
   float reflection=s(-.14f,.32f,e.y)*sat(e.z+.25f);
   f.glow=V{1,.96f,.79f}*(264*spot+203*other+57*reflection+32*pow4(1-f.nv));
   f.sp=.35f;f.rough=.27f;
 }
 if(f.m==TRUNK){
   float a=noise(f.uv*V{7,.81f,7}),b=noise(f.uv*V{29,3,29}),c=noise(f.uv*V{66,6,66});
   f.c=f.c*(.91f+.23f*a+.21f*b+.16f*c);
   f.n=norm(f.n+V{.24f*b,.017f*c,.23f*a});f.sp=.049f;
 }
 if(f.m==NEEDLE){
   f.pass=.49f;f.sp=.046f;
 }
}
V cedarSky(Stage&g,V d){
 float mist=noise2(d.x*6,d.z*5);
 float a=s(.07f,.69f,d.y+.16f*mist);
 float flare=len2(d-norm(V{-.17f,.73f,-.64f}));
 return mix(rgb(0x516d6a),rgb(0xfbd499),a)+V{1,.83f,.56f}*(375*expf(-flare*19)+685*s(.012f,.006f,flare));
}
float drop(float t){float f=max(0.f,t-22);return -.077f*s(4,21,t)+.32f*pulse(18,28,30,51,t)-.067f*f*s(18,55,t)+.89f*s(72,103,t);}
V flight(float t){
 float q=max(0.f,t-20);
 float z=.115f*q*s(20,41,t);
 return {-.79f*s(27,64,t)+1.42f*s(66,104,t)-.96f*s(111,143,t),.39f+drop(t),z};
}
void cedar(Stage&g,float t,V o){
 // Trunks continue through the entire move. Skip only those wholly behind the camera.
 for(int i=0;i<115;i++){
   int k=146*i+1;
   V p{11*bipolar(k),-16,-12+29*rnd(k+1)};
   float r=.19f+.72f*sq(rnd(k+2));
   if(abs(p.x)<2.68f&&p.z>-2.4f)p.x=copysignf(2.68f+abs(p.x),p.x);
   if(i==0){p={-1.21f,-16,-2.5f};r=.87f;}
   if(i==1){p={-2.29f,-16,7.55f};r=.65f;}
   if(i==2){p={2.53f,-16,12.61f};r=.65f;}
   if(p.z>g.cam.eye.z+4)continue;
   V lean{.047f*bipolar(k+4),1,.037f*bipolar(k+5)};
   V col=mix(rgb(0x40232a),rgb(0x945936),rnd(k+6));
   int close=abs(p.x)<5.5f&&p.z>-6;
   g.grid(TRUNK,close?33:13,close?27:9,[&](float u,float v){
     float a=tau*u,h=36*v;
     float radius=r*(1-.24f*v+.08f*sinf(9*a+v*4)+.041f*sinf(17*a)+.052f*noise2(4*a,v*29));
     V q=p+lean*h+V{cosf(a),0,sinf(a)}*radius;
     return Vertex{q,col*(1+.12f*cosf(13*a)),q};
   },true);
   for(int h=0;h<6;h++){
     int m=k+9*h;
     float a=tau*rnd(m+7),dist=.87f+2.66f*rnd(m+9);
     V v{cosf(a),0,sinf(a)};
     V root=p+lean*(6+19*rnd(m+8)),b=root+v*dist+Y*(.11f+.78f*rnd(m+10));
     if(abs(b.x)<2.65f&&b.z>-2.89f)continue;
     if(dot(g.cam.axes.z,g.cam.eye-b)<0)continue;
     g.tube(TRUNK,4,6,[&](float u){return bez(root,(root+b)*.5f-Y*.36f,b,u);},col,.144f,.023f);
     for(int j=1;j<6;j++){
       float u=j/5.f;
       V local=bez(root,(root+b)*.5f-Y*.36f,b,u);
       V c=mix(rgb(0x0a342c),rgb(0x668135),rnd(m+j));
       M R=ry(-a+.63f*bipolar(m+j+2));
       g.globe(NEEDLE,11,7,[&](V q,float u,float v){
          V point=local+R*(q*V{.695f,.173f,.56f})*(1+.33f*noise(q*7));
          return Vertex{point,c,point};
       });
       if(close&&j>1)for(int l=0;l<16;l++){
          V x=local+V{1.08f*bipolar(m+l+45),.42f*bipolar(m+l+4),.84f*bipolar(m+l+21)};
          g.filament(NEEDLE,local,(local+x)*.5f-Y*.13f,x,c,.054f,.001f,3);
          if(len2(local-g.cam.eye)<54)for(int v=0;v<8;v++){
             V base=mix(local,x,.43f+.077f*v);V tip=base+V{.16f*bipolar(197*l+v+7),.15f*bipolar(197*l+v+31),.182f*bipolar(197*l+v+22)};
             g.filament(NEEDLE,base,(base+tip)*.5f-Y*.052f,tip,c*(1+.26f*bipolar(97*l+v)),.011f,0,2);
          }
       }
     }
   }
 }
 // Cedar overhang with power-law cracking, short sprays and broken twigs.
 if(o.z<10){
   auto brace=[](float x){return V{-.022f*(.69f-x),-.124f-.046f*sq(x),x};};
   g.grid(TRUNK,38,70,[&](float u,float v){
     float z=-2.26f+2.96f*v,a=tau*u;
     float r=(.314f-.103f*v)*(1+.091f*sinf(9*a+3*v)+.061f*noise2(6*a,z*3));
     V q=brace(z)+V{cosf(a)*r,sinf(a)*r,0};
     return Vertex{q,rgb(0x7c482c),q};
   },true);
   g.ell(TRUNK,brace(.7f),V{.208f,.203f,.096f},rgb(0x94664a));
   for(int i=0;i<14;i++){
     int d=i%2?-1:1;V a=brace(.65f-.18f*i),b=a+V{.9f*d,-.31f,.29f};
     if(i==0||i==1)b.y-=.26f;
     g.tube(TRUNK,8,7,[&](float u){return bez(a,(a+b)*.5f-Y*.17f,b,u);},rgb(0x9b5527),.039f,.006f);
     for(int j=0;j<36;j++){
       float u=j/36.f;
       V p=bez(a,(a+b)*.5f-Y*.17f,b,u);
       V leaf=p+V{d*.25f,bipolar(i*36+j)*.19f,(j%2?1:-1)*.296f};
       g.filament(NEEDLE,p,(p+leaf)*.5f-Y*.039f,leaf,mix(rgb(0x246140),rgb(0x8f992a),rnd(i*36+j)),.015f,0,3);
     }
   }
 }
}

void pilot(Stage&g,float t,V o){
 using Pelage::skin;
 float q=deploy;
 float crouch=s(2,20,t);
 float transient=s(17,33,t);
 float turn=-.24f*pulse(22,40,51,79,t)+.33f*pulse(55,77,91,115,t)-.28f*s(104,138,t);
 M R=ry(turn)*rx(.066f+.22f*pulse(23,37,52,71,t)-.034f*s(79,137,t))*rz(bank);
 auto P=[&](V p){return o+R*p;};
 V rust=rgb(0xab5025),brown=rgb(0x663322),gold=rgb(0xd78c43),white=rgb(0xffe6bb),black=rgb(0x251821);
 // A broad flattened tail acts as a rudder. Outward flow changes with bank.
 auto rudder=[&](float u){
   V seated{-.74f*sinf(2.36f*u)-.24f*u,.36f*u+.41f*u*u,-.48f-.91f*sinf(2.71f*u)};
   V flying{-.5f*u-.41f*u*sinf(t*.091f-5*u)-bank*u*.48f,.04f-.28f*u+.17f*sinf(6*u-.12f*t)*u,-.51f-1.74f*u};
   return mix(seated,flying,transient);
 };
 auto width=[](float u){return .091f+.212f*powf(max(0.f,sinf(pi*u)),.64f);};
 g.grid(FUR,20,46,[&](float v,float u){
    float a=v*tau;
    V p=rudder(u)+V{width(u)*cosf(a),width(u)*.49f*sinf(a),0};
    return Vertex{P(p),mix(brown,rust,u),{u,v,0}};
 },true);
 for(int i=0;i<6200;i++){
    float u=rnd(i*9),a=rnd(i*9+1)*tau;
    V side=V{cosf(a),.48f*sinf(a),0};
    V root=rudder(u)+side*width(u);
    V flow=norm(rudder(u+.01f)-rudder(u-.01f));
    V end=root+side*(.07f+.079f*rnd(i*9+2))+flow*(.147f+.067f*rnd(i*9+3))+V{.03f*bipolar(i*9+4),.024f*bipolar(i*9+5),0};
    V col=mix(mix(brown,rust,rnd(i*9+7)),white,s(.65f,1.f,u)*.48f);
    g.strand(FUR,2,[&](float v){return Vertex{P(bez(root,root+side*.087f+flow*.08f,end,v)),col*(.73f+.48f*v),{u,v,0},R*norm(side)};},.0071f,.0003f);
 }
 // Pelvis to sternum.
 auto torso=[&](V v){
   float w=1-.08f*v.z-.11f*sinf(4.4f*v.z+.8f);
   return P({v.x*.336f*w,v.y*.308f*w-.03f,.77f*v.z-.034f});
 };
 auto belly=[&](V v){return mix(mix(brown,rust,s(-.1f,.5f,v.y)),white,s(.02f,-.22f,v.y+.066f*noise(v*8)));};
 skin(g,torso,belly,7400,661,.079f,R*(-Z+.3f*Y),49);
 // Fore and hind attachment coordinates also define the four corners of the patagium.
 for(int d:{-1,1}){
   float load=bank*d;
   V shoulder{d*.202f,-.012f,.468f},hip{d*.206f,.001f,-.432f};
   V wrist=mix(V{d*.115f,-.287f+.078f*crouch,.509f},V{d*(1.216f-.109f*load),.053f-.131f*load+.062f*sinf(.173f*t+d),.814f+.127f*load},q);
   V ankle=mix(V{d*.128f,-.343f+.077f*crouch,-.32f},V{d*(1.023f+.06f*load),-.03f+.063f*load,-.765f+.16f*load},q);
   V elbow=mix(shoulder,wrist,.53f)+V{d*.078f,.11f*q,-.101f-.12f*(1-q)};
   V knee=mix(hip,ankle,.50f)+V{d*.121f,-.042f+.15f*q,.161f};
   auto wing=[&](float u,float v){
     V front=bez(shoulder,elbow,wrist,v),back=bez(hip,knee,ankle,v);
     V p=mix(back,front,u);
     float buckle=.75f+.19f*load+.19f*sinf(8*u+.16f*t);
     float tension=(1-q)+.18f*abs(load);
     p.x+=d*(.083f*sinf(pi*u)*(1-v)-.081f*sq(v)*sinf(pi*u));
     p.y+=sinf(pi*u)*(.192f*buckle*sinf(pi*v)+.088f*sq(v)*sinf(7*u+.28f*t));
     p.y+=sinf(pi*u)*v*(.027f+.072f*tension)*sinf(32*u+5*v+t*.15f);
     return p;
   };
   g.grid(WEB,68,43,[&](float u,float v){
     V du=(wing(u+.003f,v)-wing(u-.003f,v))/.006f;
     V dv=(wing(u,v+.003f)-wing(u,v-.003f))/.006f;
     float area=len(cross(du,dv));
     float span=s(.07f,.94f,v),stretch=area/(1.25f-.15f*span);
     return Vertex{P(wing(u,v)),{},{u,v,stretch}};
   });
   g.loft(FUR,35,8,[&](float u){return Vertex{P(wing(u,1)),brown,gray(.023f)};});
   // Soft guard hairs mark the fold and flap towards the tail.
   for(int i=0;i<1710;i++){
      float u=rnd(13*i+2),v=(i%3==0?1-.087f*rnd(13*i+3):.06f+.22f*rnd(13*i+3));
      float fray=.019f*bipolar(13*i+4);
      V x=wing(u,v),end=x+V{d*.076f,fray-.051f,-.064f};
      g.filament(GUARD,P(x),P((x+end)*.5f-Y*.033f),P(end),mix(rust,gold,v),.0047f,0,2);
   }
   for(int k:{0,1}){
      V a=k?hip:shoulder,b=k?knee:elbow,c=k?ankle:wrist;
      g.loft(FUR,23,16,[&](float u){
         float r=mix(k?.154f:.102f,.048f,u)+.017f*sinf(pi*u)+.017f*sinf(tau*u);
         return Vertex{P(bez(a,b,c,u)),mix(k?white:gold,rust,u),gray(r)};
      });
      for(int j=0;j<1330;j++){
         float u=rnd(j*17+18),theta=tau*rnd(j*17+19);
         float r=mix(k?.154f:.102f,.048f,u)+.017f*sinf(pi*u)+.017f*sinf(tau*u);
         V T=norm(mix(b-a,c-b,u));
         M orientArm=orient(T,Y);
         V n=orientArm*V{cosf(theta),sinf(theta),0};
         V root=bez(a,b,c,u)+n*r;
         float l=.024f+.029f*rnd(j*17+21);
         V col=mix(k?white:gold,rust,u)*(.77f+.39f*rnd(j*17+22));
         g.strand(FUR,2,[&](float v){return Vertex{P(root+l*v*(T+n*(.69f-.27f*v))),col,{u,v,0},R*n};},.0038f,.0006f);
      }
      V tip=norm(mix(V{0,-.05f,1},V{d*.86f,-.15f,k?-.74f:.74f},q));
      M hand=orient(tip,Y);
      g.ell(FUR,P(c+.046f*tip),{.092f,.046f,.099f},brown,R*hand,16);
      g.ell(CLAW,P(c+.053f*tip-hand.y*.034f),{.059f,.018f,.046f},rgb(0xd47a57),R*hand,12);
      for(int i=-2;i<=2;i++){
         V start=c+hand*V{.032f*i,0,.054f};
         V end=start+hand*V{.025f*i,-.014f,.143f-.021f*abs(i)};
         V mid=(start+end)*.5f-Y*.013f;
         g.tube(CLAW,6,7,[&](float u){return P(bez(start,mid,end,u));},rgb(0xb85636),.023f,.013f);
         g.tube(CLAW,5,5,[&](float u){return P(end+tip*(.027f*u)-hand.y*(.039f*u*u));},black,.012f,.001f);
      }
   }
 }
 // Orbital mask and mobile ears on a head that leads the bank.
 float glance=-.28f*pulse(0,9,13,25,t)+.27f*pulse(61,70,82,99,t)-.21f*s(108,129,t);
 M head=R*ry(glance)*rx(-.078f+.15f*crouch+.52f*q+.048f*sinf(.19f*t));
 V center=P({0,.118f-.066f*crouch,.717f});
 auto H=[&](V p){return center+head*p;};
 auto face=[&](V q){
   V p=q*V{.432f,.376f,.362f};
   p.x*=1-.105f*q.y;
   p.z+=.088f*s(-.08f,-.42f,q.y)*s(.48f,.96f,q.z);
   return H(p);
 };
 auto mask=[&](V v){
   float y=v.y+.043f*noise(v*8),x=abs(v.x);
   V c=mix(rust,gold,s(-.1f,.93f,v.y));
   c=mix(c,white,s(-.08f,-.27f,y+.14f*x));
   c=mix(c,brown,s(.42f,.26f,len(V{x-.624f,y-.17f,0}))*s(.06f,.46f,v.z));
   c=mix(c,white,s(.17f,.009f,abs(y-.63f+.14f*x))*s(.27f,.57f,x)*s(.29f,.66f,v.z));
   return c;
 };
 skin(g,face,mask,11300,312,.051f,head*V{0,-.34f,-1},56);
 for(int d:{-1,1}){
    V ear{.275f*d,.281f,-.079f};
    M tilt=rz(-.39f*d)*rx(-.16f-.48f*q-.08f*sinf(t*.29f+d));
    g.globe(FUR,26,17,[&](V v,float u,float z){
       V p=tilt*(v*V{.139f,.189f,.066f});return Vertex{H(ear+p),mix(brown,rust,s(.12f,.87f,v.y)),v};
    });
    g.ell(CLAW,H(ear+tilt.z*.039f+tilt.y*.014f),{.096f,.142f,.041f},rgb(0xd37850),head*tilt,21);
    V eye{.229f*d,.079f,.234f};
    M gaze=ry(.43f*d)*rx(-.094f);
    float blink=1-.81f*(pulse(14,17,18,21,t)+pulse(112,115,116,119,t));
    g.ell(FUR,H(eye),{.152f,.149f*blink,.083f},brown,head*gaze,29);
    g.ell(BEAD,H(eye+gaze.z*.044f),{.125f,.134f*blink,.084f},rgb(0x241319),head*gaze,33);
    skin(g,[&](V v){return H(V{.111f*d,-.124f,.371f}+v*V{.146f,.108f,.087f});},[&](V v){return white;},725,92+d,.024f,head*V{.63f*d,-.49f,-.37f},26);
    for(int k=0;k<8;k++){
       V p{d*.129f,-.097f-.011f*k,.43f};
       g.filament(FUR,H(p),H(p+V{d*.286f,.047f,.021f}),H(p+V{d*(.371f+.129f*rnd(k)),.17f-.046f*k,-.19f-.11f*rnd(k+9)}),white,.0026f,0,10);
    }
 }
 g.globe(BEAD,28,18,[&](V q,float u,float v){
   V r=q*V{.104f*(1+.32f*q.y),.065f,.069f};return Vertex{H(r+V{0,-.073f,.454f}),rgb(0x4e2222),q};
 });
 g.ell(CLAW,H({0,-.192f,.361f}),{.093f,.045f,.045f},black,head,16);
}
}
void sceneC(Stage&g){
 using namespace Cedar;
 float t=g.frame;
 deploy=s(20,48,t);
 bank=-.57f*pulse(23,43,53,79,t)+.81f*pulse(61,86,95,120,t)-.68f*s(99,136,t);
 V o=flight(t);
 float tilt=s(16,55,t),pass=s(49,108,t);
 V cam=norm(V{-.49f+.78f*s(0,74,t)-.62f*s(88,143,t),.18f-1.42f*tilt+.64f*s(99,143,t),1});
 V center=o+V{.12f*bank,.17f*(1-tilt),.33f-.62f*tilt+.48f*pass};
 g.view(o+cam*5.1f,center,3.72f+1.54f*tilt-.41f*pass,o,.0f+36,.126f*bank);
 g.keep=1.17f;g.fogStart=.42f;g.fogEnd=12;g.fogAmount=.88f;
 g.fogColour=rgb(0xd7c998);g.env=cedarSky;g.paint=coat;
 g.sun({-.23f,1,-.22f},o,6.3f);g.ambient=.27f;g.fill=.21f;
 g.key={1.09f,.93f,.66f};g.edge={1.03f,.62f,.3f};
 g.sky=rgb(0xffc683);g.ground=rgb(0x877282);
 g.aoStrength=.84f;g.exposure=1.05f;g.bloom=.116f;g.vignette=.64f;
 cedar(g,t,o);g.castFrom=int(g.faces.size());pilot(g,t,o);
}
