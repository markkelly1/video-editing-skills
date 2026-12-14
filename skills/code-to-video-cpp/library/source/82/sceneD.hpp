// 82d | Guard hairs over hooked qiviut
namespace Thaw {
enum {SNOW=M01,STONE,IVORY,MOZZLE,SOFT,COARSE,WILLOW,SLATE};
void coat(Stage&g,Skin& f){
 if(f.m==FUR||f.m==SOFT||f.m==COARSE){
   float glint=pow8(sat(1-sq(f.n.y-.3f)));
   f.wrap=.42f;f.sp=.036f;
   V edge=(f.m==SOFT?V{1,.91f,.78f}:V{1,.66f,.47f});
   f.glow=edge*((f.m==SOFT?44:23)*glint*(.22f+.78f*f.sh)*f.ao+54*pow4(1-f.nv)*f.sh);
   if(f.m==FUR)f.c=f.c*(1+.11f*noise(f.uv*47));
 }
 if(f.m==SNOW){
   float n=noise(f.uv*14),fine=noise(f.uv*53);
   f.c=f.c*(.968f+.053f*n+.04f*fine);
   f.n=norm(f.n+V{.067f*n,0,.059f*fine});f.sp=.084f;f.wrap=.29f;
   f.glow=V{.56f,.72f,1}*(27*sq(1-f.sh));
 }
 if(f.m==IVORY){
   float mark=noise2(f.uv.z*87,f.uv.x*16)+.27f*sinf(167*f.uv.z);
   f.c=f.c*(.96f+.11f*mark);f.sp=.22f;
 }
 if(f.m==MOZZLE){
   float skin=noise(f.uv*71);
   f.c=f.c*(.91f+.13f*skin);f.n=norm(f.n+V{.094f,.051f,.079f}*skin);f.sp=.23f;
 }
 if(f.m==WILLOW){
   float bark=noise(f.p*V{57,8,58});
   f.c=f.c*(1+.17f*bark);f.sp=.145f;
 }
 if(f.m==SLATE){
   float n=noise(f.p*2.41f);
   f.c=f.c*(.94f+.108f*n);f.sp=.04f;
 }
}
V sky(Stage&g,V d){
 float low=s(.46f,-.086f,d.y);
 float cloud=noise2(d.x*7,d.y*31)+.54f*noise2(d.x*12,d.y*71);
 V c=mix(rgb(0x437db1),rgb(0xffca9b),low);
 return c+V{1,.67f,.43f}*(s(.24f,.89f,cloud)*36+172*expf(-len2(d-norm(V{.28f,.24f,-1}))*21));
}
float snow(float x,float z){
 float behind=s(2,9,abs(z));
 return .074f*noise2(1.72f*x,1.72f*z)+.028f*noise2(7*x,7*z)+behind*(.72f+.44f*noise2(x*.62f,z*.83f));
}
void hills(Stage&g){
 g.grid(SNOW,156,98,[&](float u,float v){
   float x=(u-.5f)*20,z=v*16-11;
   V p{x,snow(x,z),z};
   return Vertex{p,rgb(0xb5d4ef),p};
 });
 for(int i=0;i<3;i++)g.grid(SLATE,172,23,[&](float u,float v){
   float x=(u-.5f)*54;
   float az=abs(x+3.21f*sinf(i*71));
   float y=(2.61f+i*.85f+1.46f*noise2(x*.15f,i)+.47f*noise2(x*.74f,i)+.22f*noise2(x*5,i)-.067f*az);
   y=y*v;
   float z=-10.5f-i*4.51f-3.26f*v+noise2(x*.61f+.22f*y,y*.19f)*1.3f;
   V p{x,y,z};
   float ice=s(1.02f+i*.36f,3.93f+i*.41f,y+1.61f*noise2(x*1.3f,y*.67f));
   return Vertex{p,mix(rgb(0x3b557e),rgb(0xffd9b8),ice),p};
 });
 for(int i=0;i<183;i++){
   float x=10*bipolar(i*7),z=-1.68f-7*rnd(i*7+3);
   if(i<20){x=copysignf(2.71f+2*rnd(i*7+8),bipolar(i*7+4));z=2.39f+.61f*rnd(i*7+11);}
   float y=snow(x,z),r=.036f+.37f*sq(rnd(i*7+1));
   V p{x,y,z};
   g.ell(EARTH,p,{r*1.31f,r*.76f,r},rgb(0x77545a),ry(i*4),10,.28f);
   g.ell(SNOW,p+Y*(r*.38f),{r*1.32f,r*.64f,r*1.1f},rgb(0xf1ece2),ry(i*4),10,.15f);
   if(i%3==0){
     for(int k=0;k<13;k++){
       V a=p+V{.24f*bipolar(41*i+k),0,.17f*bipolar(61*i+k)};
       V c=a+V{.24f*bipolar(72*i+k),.26f+.66f*rnd(81*i+k),.012f};
       V b=mix(a,c,.74f)-X*.12f;
       g.tube(WILLOW,6,5,[&](float u){return bez(a,b,c,u);},rgb(0x883920),.011f,.004f);
       g.ell(WILLOW,c,V{.019f,.043f,.018f},rgb(0xee5723),rz(1.1f*bipolar(i*91+k)),7);
     }
   }
 }
}
float progression(float t){
   return -2.31f+1.58f*s(0,31,t)+.62f*s(28,59,t)+.61f*s(57,82,t)+4.54f*s(78,138,t);
}
float shag(float t){return s(8,27,t)*s(91,67,t);}
float beats(float t){return (progression(t)+1.48f)/1.28f;}
struct Calf {
 float t,x,bob,rub;
 V o;
 M R;
 Calf(float f):t(f),x(progression(f)),bob(sinf(tau*2*beats(f)+.5f)),rub(shag(f)){
   float rubWave=sinf(f*.25f);
   o=V{x,1.16f+.029f*bob-.057f*rub*sq(rubWave),-.11f+.118f*rub};
   R=rx(.169f*rub*abs(rubWave))*rz(.034f*bob);
 }
 V P(V p)const{return o+R*p;}
 V body(V v)const{
    float shoulder=.078f*s(.12f,.66f,v.x);
    V w{1.24f*v.x,(.79f+shoulder)*v.y+.091f*v.x,.675f*v.z};
    w.y+=.024f*noise(v*5);
    return w;
 }
 V fur(V q)const{
   float saddle=s(.27f,.87f,q.y)*s(.6f,-.21f,q.x);
   V c=mix(rgb(0x43202a),rgb(0xa65d34),.41f+.34f*noise(q*6)+.13f*noise(q*32));
   return mix(c,rgb(0xb47d58),saddle*.72f);
 }
};
float bend(float t){
 float x=progression(t);
 float hook=s(-1.38f,-.55f,x);
 float flex=hook*(.26f+.179f*(x+.55f)+.043f*sinf(t*.25f)*shag(t));
 if(t<97)return flex;
 float dt=t-97;
 return (.26f+.179f*(progression(97)+.55f))*expf(-dt*.079f)*cosf(.389f*dt);
}
V forkPos(float t,int arm,float u){
 float a=bend(t);
 float reach=arm<0?u:.332f+arm*.083f;
 V root{.06f,-.027f,.787f};
 V trunk=V{.048f*sinf(reach*5),1.447f*reach,.036f*sinf(11*reach)};
 if(arm<0)return root+rz(-a)*trunk;
 int d=arm%2?1:-1;
 V branch=V{d*u*(.29f+.217f*rnd(arm*21))+.047f*sinf(4*u)*sinf(9*arm),u*(.386f+.256f*rnd(arm*24+12))+.067f*sq(u),-.16f*u+.043f*sinf(8*u)};
 return root+rz(-a)*(trunk+branch);
}
void willow(Stage&g,float t){
 V pale=rgb(0xffc688),ochre=rgb(0x793822);
 for(int i=-1;i<8;i++){
   float r=i==-1?.061f:.031f;
   g.loft(WILLOW,23,9,[&](float u){
     V c=mix(ochre,rgb(0xd46c23),u);
     return Vertex{forkPos(t,i,u),c,gray(mix(r,r*.21f,u))};
   });
   if(i<0)continue;
   for(int j=1;j<=6;j++){
     float u=j/6.f;V p=forkPos(t,i,u);
     int d=(i+j)%2?1:-1;
     V b=p+rz(-bend(t))*V{d*.096f,.112f,.045f};
     g.tube(WILLOW,5,6,[&](float x){return bez(p,p+V{.091f*d,.029f,.027f},b,x);},ochre,.012f,.004f);
     g.ell(WILLOW,b,{.017f,.038f,.021f},pale,rz(-bend(t)-d*.21f),9);
   }
 }
}
void legs(Stage&g,Calf &a){
 V dark=rgb(0x2c2026),sock=rgb(0xd9a077),bone=rgb(0x886447);
 for(int i:{-1,1})for(int d:{-1,1}){
    float phase=i==1?(d==1?0:.5f):(d==1?.69f:.19f);
    float Q=beats(a.t)+phase;
    float u=frac(Q),swing=s(.56f,1,u);
    float lifted=4*swing*(1-swing);
    float x=a.x+.684f*i+1.28f*(.27f-u+swing);
    float z=d*.357f-.11f;
    V sole{x,snow(x,z)+.081f+.271f*lifted,z};
    V hip=a.P({.701f*i,-.023f,.352f*d});
    V knuckle=sole+V{-.059f*i,.245f,-.024f*d};
    V knee=(hip+knuckle)*.5f+V{.146f*i,.033f,.096f*d};
    g.loft(FUR,18,14,[&](float v){
       float r=.213f-.121f*v+.032f*sq(cosf(v*pi*1.3f));
       return Vertex{bez(hip,knee,knuckle,v),mix(dark,sock,s(.56f,.89f,v)),gray(r)};
    });
    g.bar(FUR,knuckle,sole,.103f,sock,13,.093f);
    for(int h:{-1,1}){
      g.globe(IVORY,15,11,[&](V q,float u,float v){
        V p=q*V{.154f,.117f,.076f};
        p.x+=.05f*(1-q.y);p.y=max(-.078f,p.y);p.z+=.056f*h;
        return Vertex{sole+rz(-.25f*lifted)*p,mix(dark,bone,s(.1f,.92f,q.y)),q};
      });
    }
    if(lifted>0)for(int k=0;k<12;k++){
       V dir{-.436f*rnd(k),.33f*rnd(k+13),bipolar(k+17)*.17f};
       g.ell(SNOW,sole+lifted*dir-V{.101f,.081f,0},gray(.021f*lifted+.001f),rgb(0xffebe0),{},6);
    }
 }
}

void guard(Stage&g,Calf &a){
 g.globe(FUR,62,36,[&](V q,float u,float v){return Vertex{a.P(a.body(q)),a.fur(q),q};});
 float shake=sin(a.t*.28f)*a.rub;
 // Underfur shows through longitudinal partings. Lock the curls in the coat's rest frame.
 if(!control)for(int i=0;i<5280;i++){
    int k=723+i*17;
    float x=bipolar(k),angle=(rnd(k+1)*1.31f-.33f)*pi;
    V q{x,sqrtf(1-x*x)*sinf(angle),sqrtf(1-x*x)*cosf(angle)};
    if(q.z<-.29f)continue;
    V origin=a.body(q)+q*.031f;
    float length=.174f+.31f*rnd(k+4);
    V c=mix(rgb(0xb07454),rgb(0xf2cb9b),rnd(k+5));
    g.strand(SOFT,16,[&](float u){
      float w=u*13.8f+angle*6+x*13;
      V p=origin+q*(.073f+.049f*sinf(u*pi))*(.54f+.46f*u);
      p+=V{.029f*cosf(w)-.068f*u,.019f*sinf(w)-u*length,.031f*sinf(w)};
      p.x+=sq(u)*(.059f*a.bob+.071f*shake);
      return Vertex{a.P(p),c*(.76f+.32f*u),{x,u,angle},a.R*norm(q+V{.37f*cosf(w),.15f,.31f*sinf(w)})};
    },.0075f,.0021f);
 }
 // Fibres in locks share their swing but vary in length and transverse offset.
 for(int i=0;i<1250;i++){
   int seed=33+i*127;
   float y=.76f*bipolar(seed)+.213f,ang=tau*rnd(seed+1);
   V q{sqrtf(1-y*y)*sinf(ang),y,sqrtf(1-y*y)*cosf(ang)};
   if(q.z<-.43f)continue;
   float lean=.11f*cosf(ang*12)+.1f*sinf(27*q.x+3*q.y);
   float length=.26f+.33f*rnd(seed+3)+.167f*sat(q.y);
   V tint=a.fur(q)*(.78f+.46f*rnd(seed+4));
   int n=8+int(rnd(seed+5)*10);
   for(int j=0;j<n;j++){
      int k=seed+6*j;
      V v=norm(q+V{bipolar(k+1),bipolar(k+2),bipolar(k+3)}*.058f);
      V root=a.body(v);
      V col=tint*(.76f+.47f*rnd(k+4));
      float l=length*(.89f+.21f*rnd(k+5));
      float phase=ang*8+v.x*2;
      float sway=(.053f*a.bob+.067f*shake+.024f*sinf(.16f*a.t+phase));
      g.strand(COARSE,6,[&](float u){
         float wave=.022f*sinf(phase+u*7.6f);
         V p=root+v*(.025f+.178f*s(0,.71f,u));
         p.x+=-.134f*u+(lean+sway)*sq(u)+wave;
         p.z+=.024f*cosf(phase+6*u)+.023f*bipolar(k+7)*u;
         p.y-=u*l*(.74f+.26f*u);
         p.y=max(-.916f+.071f*bipolar(k+8),p.y);
         V N=norm(v+V{.16f*bipolar(k+9),-.47f*u,.18f*bipolar(k+10)});
         return Vertex{a.P(p),col*(.84f+.19f*u)+rgb(0xc28653)*(.17f*pow4(u)),{v.x,v.y,u},a.R*N};
      },.0077f,.00051f);
   }
 }
}
void face(Stage&g,Calf &a){
 float t=a.t;
 float nod=.094f*a.bob+.093f*a.rub*sinf(t*.25f);
 V center=a.P({1.042f,0,.157f});
 M R=a.R*ry(-.39f-.381f*s(68,98,t)-.16f*pulse(0,9,16,29,t))*rz(-.26f+nod+.18f*s(61,92,t));
 auto P=[&](V q){return center+R*q;};
 V dark=rgb(0x381d24),brown=rgb(0x643523),cinnamon=rgb(0xa4542d),pale=rgb(0xe9be84);
 Pelage::skin(g,[&](V q){
    V p=q*V{.569f,.582f,.518f};
    p.x+=.171f*sq(min(0.f,q.y));
    return P(p);
 },[&](V q){
    V c=mix(brown,dark,s(.03f,-.39f,q.y));
    c=mix(c,cinnamon,s(.05f,.59f,q.y));
    return mix(c,pale,s(.58f,.88f,-q.y));
 },9780,513,.083f,R*V{.18f,-1,0},46);
 float blink=1-.92f*(pulse(20,23,25,29,t)+pulse(68,73,80,85,t));
 for(int d:{-1,1}){
   V eye{.357f,.061f,.367f*d};
   M Q=R*ry(d>0?.68f:2.49f);
   g.ell(FUR,P(eye),V{.145f,.103f*blink+.014f,.062f},pale,Q,25);
   g.ell(EYE,P(eye)+Q.z*.044f,V{.112f,.091f*blink,.068f},rgb(0x200f14),Q,26);
   for(int k=-4;k<=4;k++){
     V v=Q*V{.024f*k,.076f*blink+.021f*cosf(k*.47f),.069f};
     g.filament(FUR,P(eye)+v,P(eye)+v+Q.z*.039f,P(eye)+v+Q*V{k*.006f,.036f,.066f},dark,.007f);
   }
   V ear{-.285f,.103f,d*.426f};
   M side=ry(.27f*d)*rx(d*(-.37f+.16f*sinf(t*.29f+d)));
   g.globe(FUR,21,14,[&](V q,float u,float v){
     V p=q*V{.147f,.123f,.243f};
     return Vertex{P(ear+side*p),mix(brown,pale,s(.4f,.91f,d*q.z)),q};
   });
   // Horn boss, hanging outer curve and a light polished point.
   g.loft(IVORY,40,12,[&](float u){
     V p=bez({.113f,.531f,.066f*d},{-.121f,.56f,.611f*d},{.061f,-.225f,.576f*d},{.389f,.345f,.79f*d},u);
     float r=.155f*powf(1-u,.76f)+.002f;
     return Vertex{P(p),mix(rgb(0x997662),rgb(0xffe3a3),s(.18f,.89f,u)),{r,r*.81f,0}};
   });
   for(int i=0;i<379;i++){
     float x=.421f*bipolar(i*71),z=.148f+.253f*rnd(i*17);
     V p{x,.41f-.43f*sq(x),z*d};
     V b=p+V{.173f,.014f,.059f*d};
     V q=b+V{.046f,-.29f*rnd(i*71+2),.021f*d};
     g.filament(FUR,P(p),P(b),P(q),mix(brown,cinnamon,rnd(i*13)),.005f,.0004f,5);
   }
 }
 V muzzle{.554f,-.258f,0};
 Pelage::skin(g,[&](V q){return P(muzzle+q*V{.325f,.254f,.394f});},[&](V q){return mix(pale,rgb(0xf5dfb4),s(.28f,-.62f,q.y));},3230,873,.044f,R*V{-.22f,-.91f,0},33);
 g.globe(MOZZLE,34,21,[&](V q,float u,float v){
   V p=q*V{.159f,.136f*(1+.22f*abs(q.z)),.316f};
   return Vertex{P({.792f+p.x,-.206f+p.y,p.z}),mix(rgb(0x422534),rgb(0x784637),s(.14f,.67f,q.y)),q};
 });
 for(int d:{-1,1}){
   V v{.916f,-.201f,d*.161f};
   g.ell(MOZZLE,P(v),V{.027f,.054f,.079f},rgb(0x170e19),R*ry(-d*.36f)*rx(d*.32f),18);
 }
 g.tube(MOZZLE,25,6,[&](float u){
   float z=(u-.5f)*.56f;
   return P({.846f-1.29f*z*z,-.39f+.61f*z*z,z});
 },dark,.019f);
}
struct Hook{
 int arm;
 float u,caught,released;
 V q;
};
Hook locate(int i){
 int arm=i%8;
 float u=.55f+.45f*rnd(i*13+6);
 float best=100,hit=0;V q;
 for(int f=19;f<=81;f++){
   Calf a(f);
   V tip=a.R.inv(forkPos(f,arm,u)-a.o);
   V v=norm(tip*V{1/1.24f,1/.79f,1/.675f});
   V fibre=a.body(v)+v*.112f;
   float gap=len2(tip-fibre)+.0000012f*sq(f-27-51*rnd(i*31));
   if(gap<best){q=v;hit=f;best=gap;}
 }
 return {arm,u,hit,83+15*rnd(i*23+3),q};
}
void qiviut(Stage&g,Calf &a){
 if(control)return;
 static vector<Hook> hooks;
 if(hooks.empty())for(int i=0;i<34;i++)hooks.push_back(locate(i));
 for(int i=0;i<int(hooks.size());i++){
   Hook h=hooks[i];
   float t=a.t;
   V tip=forkPos(t,h.arm,h.u),fibre=a.P(a.body(h.q)+h.q*mix(.014f,.109f,s(h.caught-5,h.caught+1,t)));
   float hook=s(h.caught-3,h.caught+3,t);
   V at=mix(fibre,tip,hook);
   float release=s(h.released,h.released+8,t);
   float flutter=sinf((t-97)*.389f)*expf(-max(0.f,t-97)*.058f)*s(96,101,t);
   for(int j=0;j<41;j++){
      int k=701*i+19*j;
      float p=tau*rnd(k+2),w=.016f+.023f*rnd(k+3);
      V end=V{.13f*bipolar(k+1)+.14f*flutter,-.041f-.22f*rnd(k+5),.073f*bipolar(k+6)};
      V root=V{.069f*bipolar(k+7),.062f*bipolar(k+8),.073f*bipolar(k+9)};
      V col=mix(rgb(0xc9966a),rgb(0xffedbe),.32f+.68f*rnd(k+11));
      g.strand(SOFT,29,[&](float v){
         float phase=p+v*(13+8*rnd(k+4));
         V curl=V{cosf(phase),sinf(phase),cosf(.5f*phase)};
         V leak=mix(fibre+root,at+end,release);
         V base=mix(at+root,leak,v);
         V sag=V{.029f*sinf(9*v+p)+.074f*flutter,-.061f,.036f}*sinf(pi*v);
         V normal=norm(V{curl.x,.61f*curl.y,.61f+.43f*curl.z});
         return Vertex{base+sag+curl*w,col*(.86f+.21f*v),{v,p,w},normal};
      },.0056f,.0017f);
   }
 }
}
}
void sceneD(Stage&g){
 using namespace Thaw;
 float t=g.frame,pan=s(4,92,t),end=s(97,143,t);
 Calf a(t);
 V target{-1.39f+1.62f*pan-.16f*end,1.074f+.013f*end,.31f+.41f*end};
 g.view(target+V{2.12f-3.51f*pan,.49f+.251f*end,9},target,6.47f-.72f*pan-1.61f*end,{.02f,1,.47f},22,-.021f+.029f*end);
 g.keep=.73f;g.env=Thaw::sky;g.paint=Thaw::coat;
 g.sun({.97f,1,.21f},{0,.93f,0},8.84f);
 g.key={1,.72f,.46f};g.sky=rgb(0xb2d8ff);g.ground=rgb(0xa3bbe3);
 g.kicker=norm(V{-.21f,.42f,-.81f});g.edge={.73f,.83f,1.1f};g.ambient=.32f;g.fill=.21f;
 g.fogColour=rgb(0x6999c4);g.fogStart=.93f;g.fogEnd=16;g.fogAmount=.53f;
 g.grain=2;g.hue=1.04f;g.bloom=.071f;g.exposure=1.03f;
 hills(g);if(a.x<4.47f){legs(g,a);guard(g,a);face(g,a);}willow(g,t);qiviut(g,a);
}
