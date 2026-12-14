// 82a | Pigment organs, papillae and an independently beating peripheral fin
namespace Lagoon {
enum { MANTLE=M01, RUFFLE, ARM, REEF, CORNEA, SUCKER, SPONGE, SHRIMP };
float wake, lift, surge;
float travelling(V u){
  float station=.64f-u.x+.25f*u.y+.087f*sinf(u.z*14+u.x*4);
  float gate=s(-.35f,.22f,surge-station);
  float band=pulse(-.35f,-.13f,.53f,.82f,surge-station);
  float second=surge-4.04f-(3.15f-station);
  return gate*.35f+.65f*band+.54f*pulse(-.39f,-.11f,.34f,.66f,second);
}
float ridge(V p){
 float r=noise(p*5.15f)+.5f*noise(p*13)+.18f*noise(p*38);
 return .2f*r+.78f*sq(s(-.31f,1.18f,r));
}
void coat(Stage&g,Skin& f){
 int m=f.m;
 V u=f.uv;
 float caustic=sq(s(.28f,.016f,abs(noise(f.p*V{2.1f,.5f,2.7f}+V{g.frame*.003f,1.f,g.frame*.006f})+.2f*noise(f.p*5+X*g.frame*.009f))));
 f.c=f.c*(.95f+.18f*caustic);
 f.specTint={.73f,.98f,1};
 if(m==MANTLE||m==ARM||m==REEF){
   // Resting sacs on the same nominal body as the contracting surface.
   float co=noise(u*3.6f),fine=noise(u*14),mottle=noise(u*55),dust=noise(u*146);
   float base=co+.49f*fine+.31f*mottle;
   V rock=mix(rgb(0x274353),rgb(0xc08c67),s(-.62f,.37f,base));
   rock=mix(rock,rgb(0xffdb9e),s(.31f,.84f,base));
   if(m==REEF){
     f.c=mix(rock,f.c,.52f)*(.94f+.15f*mottle+.12f*dust+.12f*caustic);
     f.n=norm(f.n+V{.19f*mottle,.19f*dust,.18f*fine});
     f.sp=.08f;return;
   }
   float wave=control?0:travelling(u);
   float show=control?0:s(0,.31f,wave);
   if(m==ARM){show=f.c.x*(control?0:1);wave=.35f*show;}
   float band=s(.37f,.96f,wave);
   float angle=u.x*11+1.23f*sinf(u.y*9+u.x*3)+.59f*sinf(u.z*9)+1.58f*co+.31f*fine;
   float stripe=s(-.23f,.31f,sinf(angle)+.15f*base);
   float glow=s(.48f,.93f,sinf(angle))*(.55f+.45f*s(-.45f,.7f,fine));
   // Offset triangular lattice of expandable chromatophores.
   float X0=(u.x+.19f*u.z)*37, Y0=(u.y-.84f*u.z)*39;
   Y0+=.15f*co;
   int j=int(floorf(Y0)); X0+=.5f*(j&1);
   int i=int(floorf(X0));uint32_t k=i*HX+j*HZ;
   float x=frac(X0)-.5f+.085f*bipolar(k),y=frac(Y0)-.5f+.085f*bipolar(k+7);
   float rad=mix(.39f-.16f*base,.57f-.401f*stripe+.09f*base,show);
   rad=mix(rad,.84f,band);
   float sac=s(rad+.122f,rad-.115f,sqrtf(x*x+y*y));
   V pigment=mix(rgb(0x481643),rgb(0xe95427),s(-.92f,.75f,base+stripe*.62f));
   pigment=mix(pigment,rgb(0x0f102a),sat(band+.39f*stripe));
   V under=mix(rgb(0xffbc49),rgb(0x8bd9d2),stripe);
   V c=mix(under,pigment,sac);
   c=mix(c,rgb(0x193353),s(.035f,.0f,abs(sinf(angle)+.55f))*.24f);
   c=mix(c,rgb(0x3a2251),s(-.15f,-.58f,u.y)*.48f);
   c=mix(rock*(1.11f-.31f*sac),c,show);
   if(m==ARM){
     float ivory=s(.69f,.86f,cosf(6.2832f*u.z+4*u.x));
     c=mix(c,rgb(0xffddae),ivory*.74f);
   }
   f.c=c*(.99f+.12f*dust+.098f*mottle+.17f*caustic);
   f.glow+=V{.35f,1,.94f}*(22.f*glow*show*(1-band)*(1-sac));
   f.glow+=V{.39f,.82f,.92f}*(34*pow4(1-f.nv)*show);
   f.n=norm(f.n+V{.064f*mottle,.051f*dust,.04f*fine});
   f.sp=.118f;
   f.wrap=.26f;
 }
 if(m==CORNEA){
   V q=norm(f.uv);float r=sqrtf(sq(q.x)+sq(q.y)),a=atan2f(q.y,q.x);
   float fibre=noise2(a*19,r*3.8f)+.3f*sinf(97*a+8*r);
   float w=sq(.97f*q.x)+sq((q.y+.02f-.17f*cosf(q.x*6.9f)-.17f*sq(q.x))/.29f);
   V iris=mix(rgb(0xfff49c),rgb(0xe66b1f),s(.2f,.92f,r))*(1+.21f*fibre+.06f*sinf(a*53));
   iris=mix(iris,rgb(0x142238),s(.84f,.91f,r));
   iris=mix(iris,rgb(0x84eff4),pulse(.91f,.93f,.942f,.964f,r));
   f.c=mix(rgb(0x0b0817),iris,s(.81f,.95f,w));
   V d=reflect(-f.e,f.n);
   float sky=s(.28f,.8f,d.y)*s(0,.86f,d.z);
   float pane=s(.076f,.012f,len2(d-norm(V{-.52f,.82f,1})));
   float glint=s(.029f,.009f,len2(d-norm(V{.31f,.76f,1})));
   f.glow=V{.68f,.96f,1}*(42*sky+219*pane+186*glint+24*pow4(1-f.nv));
   f.sp=.37f;f.rough=.19f;f.sh=.45f+.55f*f.sh;
 }
 if(m==RUFFLE){
    float wave=(control?0:s(-.72f,.1f,surge+u.x-.53f));
    float thread=.68f+.32f*sq(sinf(116*u.x+4*u.y));
    float fringe=s(.84f,.95f,u.y);
    V blue=mix(rgb(0x165470),rgb(0x53fff1),fringe);
    blue=mix(blue,rgb(0xffaa32),pulse(.65f,.7f,.76f,.81f,u.y));
    f.c=mix(rgb(0x9c7961),blue,wave)*thread;
    f.glow=V{.21f,1,.88f}*(69*fringe*wave);f.pass=.78f;f.sp=.18f;
 }
 if(m==SHRIMP){f.sp=.31f;f.pass=.33f;f.glow+=f.c*.081f;}
 if(m==SPONGE){
   float pore=noise(u*92);
   f.c=f.c*(.96f+.15f*pore-.39f*s(.37f,.75f,pore));
   f.n=norm(f.n+V{.22f,.18f,.05f}*pore);f.wrap=.29f;
 }
}
void reef(Stage&g,float t){
 auto floorY=[](float x,float z){return .105f*noise2(x*1.8f,z*2)+.16f*sinf(x*1.83f+z*1.32f)+.039f*noise2(9*x,9*z)-.06f;};
 g.grid(EARTH,105,90,[&](float u,float v){
    float x=(u-.5f)*15,z=v*14-9;
    V p{x,floorY(x,z),z};
    return Vertex{p,mix(rgb(0x748c90),rgb(0xffdea2),.62f+.32f*noise(p*5)),p};
 });
 for(int i=0;i<470;i++){
   float x=6*bipolar(i*4+1),z=9*rnd(i*4+2)-5;
   float r=.014f+.076f*sq(rnd(i*4+3));
   g.ell(EARTH,{x,floorY(x,z),z},V{r*1.2f,r*.71f,r},mix(rgb(0x314a57),rgb(0xffce96),rnd(i*4)),ry(i),7,.18f);
 }
 for(int i=0;i<105;i++){
   float x=6*bipolar(41+i*7),z=-1.f-5.8f*rnd(i*7+2);
   if(i<20){x=(i&1?1:-1)*(3.26f+1.1f*rnd(i*7));z=2.44f+.6f*bipolar(i*7+3);}
   if(i>=20&&i<25){x=-2.4f-1.55f*rnd(i*7);z=1.69f*bipolar(i*7+3);}
   if(i>=25&&i<38){x=-1.34f+1.15f*bipolar(i*7+1);z=.58f+.48f*bipolar(i*7+3);}
   float r=i>=25&&i<38?.26f+.27f*rnd(i*7):.19f+.79f*sq(rnd(i*7+4));
   V size=V{1.28f,.58f+.83f*rnd(i*7+5)+max(0.f,(-z-2)*.45f),1}*r;
   V o{x,floorY(x,z),z};
   V c=mix(rgb(0x0b3a48),rgb(0x41a79a),rnd(i*7+6)*.69f);
   if(i>=20&&i<38)c=rgb(0x815d4d);
   g.globe(REEF,19,12,[&](V q,float u,float v){
     V p=o+q*size;
     p+=q*((ridge(p)*.25f+.12f*noise(p*2.8f))*r);
     return Vertex{p,c,p};
   });
   if(i%5==1&&(i<25||i>=38)){
     for(int h=0;h<5;h++){
       float k=i*51+h;
       float height=.23f+.6f*rnd(k),rad=.051f+.079f*rnd(k+6);
       V org=o+size*V{bipolar(k+7)*.62f,.72f,bipolar(k+2)*.6f};
       V tone=mix(rgb(0xcd3947),rgb(0xff9328),rnd(k+1));
       g.grid(SPONGE,16,9,[&](float u,float v){
         float a=u*tau;
         float y=min(1.f,v*1.28f)-.81f*s(.81f,1,v);
         float r=rad*(1+.11f*sinf(a*5+k)+.18f*sinf(y*8+k)-.37f*s(.78f,.91f,v));
         V p=org+V{r*cosf(a)+.21f*y*y*bipolar(k+4),height*y+.023f*sinf(3*a)*y,r*sinf(a)};
         return Vertex{p,mix(tone,rgb(0xffb529),s(.53f,.8f,v))*(1-.83f*s(.83f,.92f,v)),p};
       },true);
     }
   }
 }
 for(int i=0;i<14;i++){
   V root{(i&1?1:-1)*(2.8f+2.5f*rnd(i*9+4)),0,-1-4*rnd(i*9+35)};
   for(int k=-4;k<=4;k++){
     V mid=root+V{.12f*k,1,-.14f*k},end=mid+V{.19f*k,.34f+2.18f*rnd(i*33+k),.1f*k};
     V c=mix(rgb(0x82203c),rgb(0xff642b),rnd(i*9));
     g.tube(SPONGE,9,6,[&](float u){return bez(root,mid,end,u);},c,.056f,.011f);
     for(int j=1;j<7;j++){
        V p=bez(root,mid,end,j/7.f);
        g.tube(SPONGE,4,5,[&](float u){return bez(p,p+V{.16f*(j&1?1:-1),.07f,0},p+V{.25f*(j&1?1:-1),.36f,.06f},u);},c,.021f,.007f);
     }
   }
 }
}
void shrimp(Stage&g,float t){
 float j=s(84,101,t),jump=4*j*(1-j),escape=s(112,128,t);
 V o{2.13f+.045f*sinf(t*.14f)+.73f*j+.98f*escape,.49f+.032f*sinf(t*.21f)+.91f*jump+.55f*j+.85f*escape,.84f+.32f*j};
 M r=rz(-.14f-.56f*jump+.22f*j)*ry(.29f);
 auto P=[&](V p){return o+r*p;};
 V red=rgb(0xff4624),milk=rgb(0xffebc1);
 g.globe(SHRIMP,24,15,[&](V q,float u,float v){
   return Vertex{P({-.134f+q.x*.25f,q.y*(.105f+.023f*q.x),q.z*.089f}),mix(red,milk,s(.25f,.52f,sinf(q.x*6))),q};
 });
 V last{0,.053f,0};
 for(int l=0;l<7;l++){
   float a=.21f-l*.234f-.41f*jump;
   V next=last+V{.07f*cosf(a),.07f*sinf(a),0};
   g.ell(SHRIMP,P(next),V{.08f,.099f-.009f*l,.081f-.007f*l},l%3==1?milk:red,r*rz(a),14);
   last=next;
 }
 for(int d:{-1,1}){
   g.ell(SHRIMP,P(last+V{.059f,-.048f,d*.036f}),V{.127f,.041f,.03f},red,r*ry(-.4f*d)*rz(-.32f),14);
   g.ell(EYE,P({-.29f,.091f,d*.072f}),gray(.048f),rgb(0x080d1d),r,16);
   for(int i=0;i<5;i++){
     float x=-.22f+i*.078f,a=sin(i*1.9f+t*.48f);
     V p=P({x,-.05f,.047f*d}),b=P({x-.063f+.033f*a,-.143f,d*.107f}),c=P({x-.142f+.067f*a,-.223f+.04f*a,d*.127f});
     g.bar(SHRIMP,p,b,.017f,milk,6,.012f);g.bar(SHRIMP,b,c,.012f,red,6,.006f);
   }
   for(int k=0;k<2;k++){
     V a=P({-.33f,.02f,.035f*d}),b=P({-.66f,.29f-.18f*k,.112f*d}),c=P({-.81f-.18f*k,.17f-.23f*k+.088f*sinf(.095f*t+k+d),.27f*d});
     g.tube(SHRIMP,13,5,[&](float u){return bez(a,b,c,u);},milk,.009f,.0028f);
   }
 }
}
void sepia(Stage&g,float t){
 float rush=s(72,97,t),rise=s(15,78,t);
 V o{-.52f+.16f*rise+.39f*rush,.547f+.81f*rise+.086f*sinf(t*.097f)*(.21f+.79f*rise),.041f+.24f*rush+.26f*s(115,143,t)};
 M R=ry(-.12f-.30f*rise+.33f*rush-.87f*s(107,144,t))*rz(.057f+.113f*sinf(t*.063f)*rise+.19f*s(110,143,t));
 auto P=[&](V p){return o+R*p;};
 auto body=[&](V p,V q,float rough){
    float d=rough*(.112f*ridge(p)+.043f*noise(p*3.9f));
    return Vertex{P(p+q*d),{},p};
 };
 g.globe(MANTLE,172,90,[&](V q,float u,float v){
    float dia=1+.085f*q.x+.031f*sinf(t*.21f+q.x*1.97f);
    V p{-.61f+1.46f*q.x,.704f*dia*q.y-.045f*sq(q.x),1.035f*q.z*dia};
    return body(p,q,(1-s(39,71,t+10*p.x))*1.8f+.09f);
 });
 // Frilled lateral fins with a travelling muscular edge.
 for(int d:{-1,1}){
   g.grid(RUFFLE,158,14,[&](float u,float v){
     float a=u*2.61f;
     float x=-.61f-1.46f*cosf(a),z=d*1.035f*sinf(a)*(1-.085f*cosf(a));
     float width=.37f*(.49f+.51f*sinf(a))*s(1,.84f,u);
     float r=v*width-.071f;
     V p{x-r*cosf(a),-.048f+.044f*sinf(16*a-.27f*t)+v*v*(.105f+.056f*rise)*sinf(13.7f*a-.29f*t)+.028f*v*cosf(39*a+.1f*t),z+d*sinf(a)*r};
     return Vertex{P(p),{},{x,v,u}};
   });
 }
 g.globe(MANTLE,96,52,[&](V q,float u,float v){
    V p{.76f+.622f*q.x,.019f+.538f*q.y,.91f*q.z};
    return body(p,q,1.19f*(1-s(30,56,t))+.20f);
 });
 for(int d:{-1,1}){
    float awake=s(13+(d==1?0:7),37+(d==1?0:7),t);
    V pos{.882f,.123f+.195f*awake,d*(.51f+.134f*awake)};
    M ev=ry(d==1?.57f-.26f*s(91,123,t):2.05f)*rx(-.27f);
    auto E=[&](V v){return P(pos+ev*v);};
    g.globe(MANTLE,45,33,[&](V q,float u,float v){
       V p=pos+ev*(q*V{.445f,.386f,.342f});
       return body(p,ev*q,.78f*(1-awake)+.18f);
    });
    V rad{.356f,.304f,.201f};
    g.globe(CORNEA,58,42,[&](V q,float u,float v){
      return Vertex{E(q*rad+Z*.214f),{},q};
    });
    for(int lid:{-1,1}){
      float open=awake*(1-.64f*pulse(106,109,110,115,t));
      g.grid(MANTLE,68,13,[&](float u,float v){
         float a=(u-.5f)*3.13f;
         float b=lid*mix(-.028f+open*1.02f,1.94f,v);
         V q{sinf(a),cosf(a)*sinf(b),cosf(a)*cosf(b)};
         V p=pos+ev*(q*(rad+gray(.027f+.017f*s(.25f,0,v)))+Z*.207f);
         return Vertex{P(p),{},p};
      });
      g.tube(VARNISH,57,7,[&](float u){
        float a=(u-.5f)*3.13f,b=lid*(-.028f+open*1.02f);
        V q{sinf(a),cosf(a)*sinf(b),cosf(a)*cosf(b)};
        return E(q*(rad+gray(.049f))+Z*.207f);
      },mix(rgb(0x804931),rgb(0x22192a),awake),.012f);
    }
    // Pair of small defensive horns.
    g.loft(MANTLE,19,11,[&](float u){
      V p=pos+V{-.086f-u*.175f,.234f+.261f*u*(1-.29f*awake),.041f*d};
      return Vertex{P(p),{},gray(.13f*powf(1-u,.82f)+.001f)};
    });
 }
 for(int i=0;i<8;i++){
   float a=(i-3.5f)*.633f,b=sin(a),h=cosf(a);
   float len=.83f+.23f*sinf(i*1.13f)+.28f*rise;
   float snap=pulse(76,89,96,119,t);
   if(i==4||i==5)len+=.51f*snap;
   V base{.98f,.19f*h-.11f,.51f*b};
   auto arm=[&](float u){
     float turn=u*(3.89f+.83f*sinf(t*.083f+i)-1.87f*rise-.91f*snap+.85f*b);
     float curl=s(.50f,1,u)*(.66f+.25f*cosf(a*5))*(1-.89f*snap)*(.66f+.33f*rise);
     float curve=.22f*(1-cosf(turn));
     return base+V{len*u+curve*.08f-.26f*pow4(u)*(1-.83f*rise)-.35f*sq(curl)*u*u*u,-.16f*u-.22f*u*rise+curve*(h+.18f)+.16f*sq(u)*sinf(.12f*t+i)+.28f*curl*cosf(i*3.3f),.41f*u*b+.16f*sq(u)*cosf(4.6f*u+.082f*t+i)+.16f*curl*sinf(i*3.3f)};
   };
   auto radius=[](float u){return .176f*powf(1-u,.68f)+.005f;};
   g.grid(ARM,18,43,[&](float v,float u){
     V p=arm(u);M N=orient(arm(u+.001f)-arm(u-.001f),Y);
     float r=radius(u);
     V q=p+N*V{r*cosf(v*tau),r*sinf(v*tau),0};
     return Vertex{P(q),{wake,0,0},{q.x,q.y,v}};
   },true);
   for(int k=1;k<12;k++){
     float u=k/12.f;
     V p=arm(u);float r=radius(u);
     V ax=norm(V{.3f,-.56f,.84f});
     M N=R*orient(ax);
     g.ell(SUCKER,P(p+ax*r*.97f),V{.36f,.39f,.15f}*r,rgb(0xffc883),N,10);
     g.ell(SUCKER,P(p+ax*r*1.096f),V{.175f,.18f,.056f}*r,rgb(0x7e3238),N,8);
   }
 }
}
}
void sceneA(Stage&g){
 using namespace Lagoon;
 float t=g.frame;
 wake=s(38,56,t);lift=s(24,74,t);surge=(t-44)*.068f;
 g.view({3.1f-3.2f*s(0,143,t),3.36f+.41f*lift,9.46f},{-.03f+.32f*lift,1.06f+.26f*lift,.09f},6.95f-.83f*lift+.42f*s(88,109,t)-.52f*s(111,143,t),{0,1.22f,.94f},41);
 g.keep=1.06f+.39f*s(104,143,t);g.ambient=.32f;g.fill=.17f;g.hue=1.09f;
 g.sky=rgb(0x9bddf5);g.ground=rgb(0x66485f);g.key={.91f,.99f,1.02f};
 g.sun({-.34f,1,.23f},{0,.85f,0},9);
 g.kicker=norm(V{.61f,.69f,-.77f});g.edge={.44f,1.13f,1.28f};
 g.zenith=rgb(0x08446e);g.horizon=rgb(0x199eaa);
 g.fogColour=rgb(0x0c7790);g.fogStart=.51f;g.fogEnd=6;g.fogAmount=.79f;
 g.paint=coat;g.exposure=.975f;g.grain=2.f;
 reef(g,t);sepia(g,t);shrimp(g,t);
}
