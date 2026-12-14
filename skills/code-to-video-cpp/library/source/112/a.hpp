// The Bell at Snowbreak • indigo, raw sienna, vermilion & reserved paper.
namespace snow {
V umber=rgb(0x7a3e25),sienna=rgb(0xe79c45),rye=rgb(0xf2bf73),cream=rgb(0xfff4de),coal=rgb(0x312438),scarf=rgb(0xd32d32),rim=rgb(0xf4c058);
float top(float x){return .066f*sq(x+.27f)-.064f;}
struct Kid{
 float f,dx,j,jump,slip,land,catching,lift,dangle,anticipate,pitch,slide,settle,h=1;
 M root,head;
 V torso,face,hook;
 Kid(float f):f(f){
  j=span(32,66,f);
  jump=arc(32,66,f); land=pulse(62,69,73,80,f);
  anticipate=pulse(19,28,29,35,f);
  slip=s(68,87,f);catching=s(96,109,f);dangle=s(106,123,f);settle=s(126,141,f);
  slide=s(83,110,f);
  dx=-2.59f+3.16f*(j*.74f+.26f*s(29,69,f))+.77f*slip-1.34f*slide+1.52f*s(109,143,f);
  lift=1.15f*jump+.66f*dangle-.6f*settle;
  pitch=.045f*sin(f*.078f)+.45f*pulse(27,36,38,51,f)-.29f*pulse(48,61,65,73,f)+.15f*slip+.21f*dangle-.27f*settle+.085f*ringdown(f-68);
  root=rz(pitch)*ry(-.086f+.093f*jump);
  torso={dx,(f<32?top(-2.59f):mix(top(-2.59f),top(dx),j))+.95f+lift-.22f*anticipate-.22f*land-.11f*pulse(76,94,104,113,f)+.021f*sin(.2f*f),0};
  float nod=.22f*s(0,16,f)-.36f*anticipate-.26f*jump-.36f*land+.26f*slip-.21f*dangle+.29f*ringdown(f-105);
  head=ry(-.40f-.32f*s(123,139,f))*rz(nod-.14f);
  face=torso+root*V{.76f-.133f*slip,.60f-.124f*anticipate-.08f*land,0};
  hook=face+head*V{-.241f,.584f,-.08f};
 }
};
void goat(Stage&d,const Kid& k){
 float f=k.f;
 M A=k.root,B=k.head;
 auto body=[&](V q){return k.torso+A*q;};
 auto H=[&](V q){return k.face+B*q;};
 // Curved haunch and keel, with cream stockings and a broken winter saddle.
 d.globe(HIDE,54,31,[&](V q,float u,float v){
  V p={q.x*.745f,q.y*(.35f-.045f*q.x)+.052f*q.x+.035f*q.x*q.x,q.z*(.31f+.041f*q.x)};
  float r=noise(q*9);
  V col=mix(cream,sienna,s(-.79f,-.51f,q.y+.12f*r+.08f*q.x));
  col=mix(col,umber,s(.56f,.89f,q.y+.20f*r));
  p=p*(1+.029f*r);
  return Vertex{body(p),col,p};
 });
 d.loft(HIDE,17,27,[&](float u){
    V p=bez(body({.25f,.023f,0}),body({.54f,.12f,0}),k.face-B*V{.17f,.18f,0},k.face,u);
    return Vertex{p,mix(sienna,rye,u),V{.32f-.15f*u,.27f-.105f*u,0}};
 });
 for(int i=0;i<36;i++){
  float u=i/35.f,b=bipolar(i+17)*.51f;
  V p=body({-.62f+u*1.04f,.354f*sqrtf(max(.001f,1-sq((u*1.04f-.62f)/.745f)))*cosf(b)+.04f*u,.28f*sinf(b)});
  d.path(HIDE,p,p-A.x*.046f+A.y*.044f,p-A.x*.106f,p-A.x*(.119f+.086f*rnd(33+i))+A.y*(.015f+.056f*rnd(i*11)),.022f,.0003f,mix(umber,rye,rnd(i+8)),5,5);
 }
 auto tail=[&](float t){return body({-.54f-.39f*t,.085f+t*(.36f+.061f*sin(.44f*f))-.08f*sq(t),.092f*sin(f*.26f)*t});};
 d.loft(HIDE,13,13,[&](float u){return Vertex{tail(u),mix(umber,cream,s(.42f,.64f,u)),gray((.09f+.05f*sin(pi*u))*(1-pow4(u)))};});
 // Hocks bend forward on the hind pair, rearward on the fore pair. Separate dewclaws from the split hoof.
 for(float side:{-1.f,1.f})for(int front=0;front<2;front++){
  float dir=front?1.f:-1.f;
  V hip=body({.431f*dir,-.057f,side*.186f});
  float xt=k.dx+dir*(.434f+.07f*k.land+.24f*pulse(72,88,98,114,f)) +.118f*side*dir;
  float lateral=side*(.165f+.09f*k.land+.055f*k.slip);
  V foot={xt, mix(top(-2.59f)+.113f,top(xt),k.j)+.082f,lateral};
  float fly=arc(32+dir*2,66-dir*2,f);
  float fold=(front?.40f:.21f)+side*.065f;
  V air=hip+A*V{dir*(.36f+.11f*side),-.58f+fold*.48f,.072f*side};
  foot=mix(foot,air,s(.01f,.51f,fly));
  float hang=pulse(105,115,126,141,f);
  foot=mix(foot,hip+V{-.093f-.14f*sin(.23f*f+side+dir),-.824f+.07f*sin(.3f*f+dir),.022f*side},hang);
  V fet=foot+V{-.055f-.052f*fly,.096f-.031f*fly,0};
  V joint=ik(hip,fet,.39f,.38f,X*(-dir));
  V knee=joint;
  d.loft(HIDE,21,15,[&](float u){
   V p=bez(hip+A.y*.14f,hip, mix(hip,knee,.77f)-X*.05f*dir,knee,u);
   float r=keys<float>({front?.115f:.138f,front?.166f:.193f,.136f,.069f,.063f},u);
   return Vertex{p,mix(sienna,rye,u),V{r,r*.79f,0}};
  });
  d.ell(HIDE,joint,gray(.067f),rye,{},13);
  d.loft(HIDE,15,12,[&](float u){
    float r=keys<float>({.064f,.056f,.042f,.041f,.048f},u);
    return Vertex{mix(joint,fet,u),mix(rye,cream,s(.27f,.38f,u)),gray(r)};
  });
  d.ell(HIDE,fet,gray(.05f),cream,{},11);
  d.bar(HIDE,fet,foot,.047f,cream,9,.069f);
  for(float split:{-1.f,1.f}){
   d.globe(MATTE,11,9,[&](V q,float u,float v){
    V p{q.x*.082f-.029f*q.y,max(-.086f,q.y*.113f),split*.036f+.034f*q.z};
    return Vertex{foot+rz(-fly*.82f-.31f*hang+.10f*s(59,89,f))*p,coal,p};
   });
  }
 }
 // Silken muffler, tassels delayed along its length by the jump.
 V neck=mix(k.face,k.torso,.34f);
 M basis=aimY(k.face-k.torso)*ry(.22f);
 for(int i=0;i<4;i++){
  d.ring(MATTE,neck+basis.y*(i*.047f-.088f),basis*rx(pi*.5f-.077f*i),.238f,.067f,i!=1?scarf:rgb(0xfc5440),39,10);
 }
 for(int j=0;j<2;j++){
   auto ribbon=[&](float a,float t){
    float w=f*.186f-5.4f*t+j*.7f;
    V p=neck+V{-.12f,.045f,.17f}+V{-(1.11f-j*.29f)*t,.07f*t+.135f*t*sin(w)+.27f*k.jump*t+.098f*j*t,.086f*sin(w*.4f)*t};
    return p+V{.022f*sin(w),.066f+.032f*j,.031f*cosf(w)}*a;
   };
   d.grid(MATTE,6,49,[&](float u,float v){V p=ribbon(2*u-1,v);return Vertex{p,(v>.83f&&v<.89f)?rim:scarf,p};});
   for(int i=0;i<7;i++){V p=ribbon(i/3.f-1,1);d.bar(MATTE,p,p+V{-.107f,.042f*sin(f*.32f+i),.026f},.009f,scarf,5,.004f);}
 }
 // Broad brow and narrow flared muzzle from one skin. The eye stripe pinches out at the nose.
 d.globe(HIDE,60,40,[&](V q,float u,float v){
   float x=q.x,slim=1-.42f*s(.08f,.82f,x);
   V p={.434f*x+.064f,.346f*q.y*slim-.118f*s(.06f,.85f,x),q.z*.322f*slim};
   float bleach=s(.213f,.49f,x-1.65f*abs(p.z)-.041f*noise(q*13));
   V col=mix(rye,cream,max(bleach,max(s(.47f,.65f,x),s(-.27f,-.52f,q.y))));
   col=mix(col,umber,.79f*bell((q.y-.21f+.51f*x)*4)*s(.23f,.68f,abs(q.z)));
   return Vertex{H(p),col,p};
 });
 d.ell(HIDE,H({.331f,-.148f,0}),{.177f,.135f,.167f},cream,B,31);
 d.ell(MATTE,H({.466f,-.111f,0}),{.068f,.047f,.116f},coal,B*rz(-.27f),22);
 for(float a:{-1.f,1.f}){
  d.ell(MATTE,H({.506f,-.11f,.062f*a}),{.017f,.017f,.026f},ink,B,13);
  d.path(MATTE,H({.485f,-.163f,a*.049f}),H({.394f,-.21f,a*.135f}),H({.339f,-.231f,a*.155f}),H({.281f,-.179f,a*.153f}),.009f,.004f,coal);
  // Leaf-shaped folded ears and ridged, swept-back horns.
  float ear=.159f+.136f*sin(.13f*f)+.37f*ringdown(f-69)+.46f*pulse(83,98,107,129,f);
  M ears=B*rz(-ear)*ry(a*.69f);
  d.grid(HIDE,22,20,[&](float u,float v){
    float w=sinf(pi*v),b=tau*u;
    V p={-.466f*v,.133f*sinf(b)*w+.045f*v,a*(.034f*cosf(b)*w+.076f*v+.061f*w*sq(sinf(b)))};
    return Vertex{H({-.168f,.102f,.155f*a})+ears*p,mix(cream,rgb(0xd99371),s(.042f,.719f,cosf(b))*w),p};
  },true);
  d.loft(MATTE,46,18,[&](float t){
    V p=bez(V{-.06f,.224f,.134f*a},V{-.06f,.553f,.157f*a},V{-.26f,.752f,.213f*a},V{-.47f,.58f,.224f*a},t);
    float b=sin(52*t),r=.088f*powf(max(.001f,1-t),.74f)*(1+.14f*b);
    return Vertex{H(p),mix(rye,coal,.51f+.17f*b+.26f*t),gray(r)};
  },B.z);
  float blink=max(max(pulse(16,19,20,23,f),pulse(63,66,68,72,f)),pulse(103,106,107,111,f));
  V ec=H({.10f,.046f,.305f*a});
  M E=B*ry(a*.181f)*rx(-a*.11f);
  d.ell(MATTE,ec,{.099f,.123f*(1-.92f*blink),.052f},coal,E,26);
  float gaze=.026f-.044f*s(76,88,f)+.024f*k.dangle;
  V iris=ec+E*V{gaze,.014f*abs(sin(.049f*f)),.031f*a};
  d.ell(MATTE,iris,{.071f,.091f*(1-.96f*blink),.041f},rgb(0x251725),E,21);
  if(blink<.85f) d.ell(BRIGHT,iris+E*V{.023f,.043f*(1-blink),a*.035f},gray(.025f*(1-blink)),white,E,12);
  float brow=.17f+.034f*k.slip+.019f*ringdown(f-67);
  d.tube(MATTE,13,6,[&](float u){return H({-.024f+.191f*u,brow+.023f*sin(pi*u)-.033f*k.land,.271f*a-.017f*a*u});},umber,.017f,.005f);
 }
 for(int i=0;i<8;i++){
  V p={-.038f+.019f*i,.258f,.043f*bipolar(i)};
  d.path(HIDE,H(p),H(p+Y*.143f),H(p+Y*.136f-X*.08f),H(p+Y*.157f-X*(.09f+.083f*rnd(i+5))),.024f,.001f,rye);
 }
}
float sweep(float f){return mix(-1.046f,3.66f,s(-9,64,f));}
void chime(Stage&d,const Kid& k){
 float f=k.f,ringback=s(52,104,f),t=s(22,65,f),catchpin=s(98,104,f);
 V clapper=mix(V{sweep(f),top(sweep(f))+.164f+.08f*t,-.03f},V{.81f,2.52f,-.19f},ringback);
 clapper.y+=arc(53,104,f)*.83f;
 clapper=mix(clapper,k.hook+V{.048f,.098f,.041f},catchpin);
 float angle=-.26f+.53f*s(-13,50,f)-.57f*s(57,96,f)+.51f*s(97,129,f);
 M A=rz(angle)*ry(.11f*f/8);
 V lip=clapper+A.y*(.434f+.076f*sin(.135f*f)+.06f*ringback);
 d.turn(METAL,lip,A,76,64,[&](float u){
   V profile=keys<V>({{.02f,.11f,0},{.61f,.063f,0},{.786f,-.038f,0},{.82f,.046f,0},{.79f,.091f,0},{.688f,.18f,0},{.55f,.391f,0},{.46f,.799f,0},{.428f,.926f,0},{.377f,.99f,0},{.20f,1.05f,0},{.013f,1.078f,0}},u);
   return Vertex{profile,u<.192f?umber:mix(rgb(0xbb561a),rim,s(.05f,.86f,profile.y)),profile};
 });
 for(auto r: {V{.805f,.037f,.037f},V{.735f,.144f,.019f},V{.648f,.239f,.026f},V{.503f,.655f,.014f},V{.436f,.912f,.022f},V{.396f,.966f,.011f}})d.ring(METAL,lip+A.y*r.y,A*rx(pi*.5f),r.x,r.z,rim,70,9);
 d.ring(METAL,lip+A.y*1.178f,A,.151f,.047f,umber);
 d.bar(MATTE,lip+A.y*1.175f,lip+A.y*7,.061f,umber,13);
 for(int i=0;i<26;i++){
  float a=tau*i/26;
  M R=A*ry(a);
  for(int j=0;j<2;j++){
    d.ell(METAL,lip+R*V{0,.427f,.546f},j?V{.018f,.115f,.012f}:V{.062f,.019f,.016f},cream,R*rx(-.268f)*rz(.27f*i),12);
  }
 }
 d.ell(MATTE,lip+A.y*1.204f,{.193f,.103f,.129f},scarf,A,19);
 for(float sign:{-1.f,1.f}){
  d.tube(MATTE,21,8,[&](float t){return lip+A*V{.59f*sign*sin(pi*t),1.21f+.109f*sin(tau*t)+.142f*sin(pi*t),.096f};},scarf,.059f,.061f);
  d.grid(MATTE,4,23,[&](float u,float v){
   V p=lip+A*V{sign*(.041f+.77f*v),1.21f-.31f*v+.09f*u+.12f*v*sin(5*v-.116f*f),.083f+.149f*v+.052f*u};
   return Vertex{p,scarf,p};});
 }
 d.bar(MATTE,clapper,lip+A.y*.26f,.045f,coal,17);
 d.ell(METAL,clapper,gray(.162f),rim,A,26);
 d.ring(METAL,clapper-A.y*.073f,A*rx(.64f),.165f,.024f,umber,32,7);
}
void pine(Stage&d,V p,float r,int seed,V col){
 d.bar(HIDE,p,p+Y*r,r*.021f,col,5,r*.003f);
 for(int j=0;j<6;j++){
   float t=j/6.f;
   float angle=rnd(seed*7+j)*pi;
   d.grid(HIDE,13,4,[&](float u,float v){
     float a=tau*u+angle,k=(1-v)*(1-.69f*t),b=cos(6*a+seed);
     V q=p+V{.283f*k*sinf(a)*(1+.23f*b),.13f+t*.658f+(.42f-.141f*t)*v+.047f*b,.247f*k*cosf(a)*(1+.288f*b)}*r;
     return Vertex{q,mix(col,cream,s(.01f,.39f,v)*.86f),q};
   },true);
 }
}
void valley(Stage&d,float f){
 for(int j=0;j<3;j++){
  d.grid(BRIGHT,290,26,[&](float u,float v){
    float x=(u-.5f)*42,a=x*.31f+1.27f*j+.12f;
    float ridge=.39f+3.6f*abs(sin(a))+1.48f*noise2(1.36f*a,j+.213f)+.52f*noise2(6*a,j+.4f)+.34f*noise2(x*3.1f,j);
    float y=ridge-j*1.47f-13*v+.18f*noise2(x*7,v*51);
    V p={x,y,-19+4.2f*j+4.9f*v+.39f*noise2(x,j+v)};
    V col=mix(rgb(0x879fbb),rgb(0x294e72),j*.31f);
    col=mix(col,rgb(0xfffbef),s(.45f,.04f,v+.324f*noise2(x*1.52f+v*5,1+v*8)));
    return Vertex{p,mix(col,rgb(0xaabbcf),.11f*(2-j)+.24f*v),p};
  });
 }
 for(int i=0;i<66;i++){
   float x=24*bipolar(i*17+7),z=-5.51f-5.73f*rnd(i*17+8);
   float y=-3.81f+1.11f*sin(x*.58f)+.32f*noise2(x,z);
   pine(d,{x,y,z},1.26f+2.82f*rnd(i*17+13),i,mix(rgb(0x19344f),rgb(0x44668a),rnd(i+9)));
 }
 for(int i=0;i<2;i++){
   float x=i?4.81f:-3.91f;
   d.grid(HIDE,69,82,[&](float u,float v){
    float a=tau*u;
    V p={x+2.31f*sinf(a)*(1+.4f*v),top(x*.66f)+.039f-6.73f*v,cosf(a)*2.32f};
    p.x+=.72f*v*noise2(a*9,v*2);
    V col=mix(rgb(0x263453),rgb(0x638aae),.5f+.47f*noise2(a*26,v*3));
    return Vertex{p,col,p};
   },true);
   d.grid(HIDE,80,25,[&](float u,float v){
    float a=tau*u;
    V p={x+2.339f*v*sinf(a),top(x*.66f)-.075f*pow8(v)+.183f,.022f+2.354f*v*cosf(a)};
    p.y+=.123f*noise2(p.x,p.z)-.091f+.08f*noise2(4*a,v)*pow4(v);
    return Vertex{p,rgb(0xfffdfa),p};
   },true);
 }
 for(int i=0;i<14;i++){
   float x=i%2?4.38f+1.91f*rnd(29*i+3):-4.37f-1.26f*rnd(30*i+14);
   pine(d,{x,.03f,bipolar(19*i+78)*1.34f},1.1f+rnd(i*8)*3.09f,i,rgb(0x245263));
 }
 float end=sweep(f)+.061f;
 // Preserve the leading front of the sweep while the capillary edge stains below it.
 d.grid(WATER,145,36,[&](float u,float v){
   float x=mix(-2.21f,end,u),a=tau*v;
   float r=.8f+.067f*sin(x*7.17f);
   float k=.36f+.25f*spow(cosf(3.23f*x),.55f)+.039f*cosf(32*x);
   V p{x,top(x)-k*(1-cosf(a))*.5f,r*sinf(a)};
   float soak=s(.32f,.02f,end-x);
   V col=mix(rgb(0x143771),rgb(0x8adef4),.51f+.39f*cosf(a)+.12f*noise2(3*x,a*2)-.44f*soak);
   return Vertex{p,col,p};
 },false,true);
 for(int i=0;i<81;i++){
    float x=-1.67f+.061f*i+.02f*bipolar(i*3+2);
    if(x>end-.05f)continue;
    float v=s(.05f,.29f,end-x);
    V p={x,top(x)-(.36f+.25f*spow(cosf(3.23f*x),.55f))*.486f,.64f+.069f*sin(x*7.17f)};
    d.bar(WATER,p,p-Y*(v*(.087f+.52f*pow4(rnd(i*4+7)))),.055f*v,rgb(0x69b8d8),7,.0003f);
 }
 for(int i=0;i<176;i++){
   float a=rnd(i*31+5),b=rnd(i*31+6),c=rnd(i*31+7);
   V p={-8+17*a+.69f*f/143+.13f*sin(.057f*f+i),6*frac(b-.0027f*f*(1+c))-1.9f,12*c-8};
   float r=(.01f+.024f*rnd(i*31+8));
   d.ell(BRIGHT,p,{r,r*1.16f,r},white,{},6);
 }
}
}
V aSky(Stage&d,float x,float y){
 V v=d.ray(x,y);float clouds=noise2(v.x*4,v.y*11)+.34f*noise2(v.x*17,v.y*24);
 return mix(rgb(0xffefda),rgb(0x89bdd7),s(.014f,.31f,v.y+.032f*clouds))*(1+.035f*clouds);
}
V aShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float sh=d.shade(p,n),ndl=dot(n,d.lamp),k=s(-.8f,.92f,ndl)*(.46f+.54f*sh);
 float spec=pow8(sat(dot(n,norm(eye+d.lamp))));
 V b=mix(c*V{.53f,.61f,.73f}+rgb(0x243650)*.39f,c*V{1.19f,1.08f,.95f},k);
 if(m==METAL)b+=V{82,70,54}*(spec+.23f*pow8(sat(n.x+.41f)));
 if(m==WATER){
   b=mix(c,rgb(0x184a83),s(.7f,-.32f,n.y)*.54f);
   b=mix(b,white,s(.83f,1.f,n.y)*.69f); b=mix(b,rgb(0x26577d),.5f*(1-sh)*max(0.f,n.y));
 }
 if(!control) {
   float wash=noise(uv*4.63f)+.54f*noise(uv*10.72f)+.27f*noise(uv*28.91f);
   float rim=pow4(1-sat(dot(n,eye)));
   float drag=noise2((uv.x+.44f*uv.y)*19,uv.y*62+12*uv.z);
   b=mix(b,white,.265f*s(.12f,.87f,wash)+.101f*s(.31f,.67f,drag));
   b=b*(.98f+.084f*wash-.127f*rim);
   if(m==WATER){
     float strut=noise2(p.x*19-p.y*2,p.z*4+p.y);
     b=mix(b,rgb(0x222e68),.46f*s(.72f,.981f,strut+wash*.35f)*s(.93f,.34f,n.y));
     b=mix(b,white,.55f*s(.41f,.78f,-strut-.3f*wash));
   }
 }
 return mix(b,rgb(0xd5e4e9),s(1.61f,11,z-d.focus)*.71f);
}
void aScene(Stage&d){
 using namespace snow;
 float f=d.frame;
 Kid k(f);
 float travel=s(16,83,f),back=s(86,108,f),settle=s(110,143,f);
 float center=-1.83f+3.72f*travel-1.71f*back+1.57f*settle;
 float y=1.165f+.63f*k.jump+.39f*s(54,82,f)+.23f*k.dangle-.11f*settle;
 d.view({center+2.13f-3.41f*f/143,2.13f-.67f*travel,8.3f},{center,y,0},6.32f+.92f*pulse(23,43,59,81,f)+.94f*travel-.34f*back-.41f*settle,{k.dx,y,0},0,-.046f+.077f*travel-.063f*settle);
 d.sun({-.45f,.89f,.71f},{0,.55f,0},9.7f);d.softness=.042f;d.bloom=0;d.grain=.8f;d.vignette=.019f;
 valley(d,f);chime(d,k);goat(d,k);
}
void aFinish(Stage&d){
 if(control)return;
 // Lift bare white through diluted glazes. Accumulate pigment inside
 // a ragged meniscus using two diffusion lengths and the untouched image.
 int w=d.w,h=d.h;
 auto sample=[&](int x,int y){return d.image[clamp(x,0,w-1)+w*clamp(y,0,h-1)];};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float r1=noise2(x*.281f,y*.284f),r2=noise2(x*.121f+49,y*.102f),pulp=bipolar(i*17+6);
   float tooth=.74f*r1+.39f*pulp+.31f*r2;
   float dx=r2*.83f+.51f*tooth,dy=.74f*r1-.37f*pulp;
   int u=x+int(floorf(dx)),v=y+int(floorf(dy));
   V fill=mix(mix(sample(u,v),sample(u+1,v),frac(dx)),mix(sample(u,v+1),sample(u+1,v+1),frac(dx)),frac(dy));
   V c=mix(d.image[i],fill,.69f);
   V start{},wet{};
   int b=2+int(3*abs(r2));
   for(int j:{-1,1}){
      start+=sample(x+j,y)+sample(x,y+j);
      wet+=sample(x+j*b,y+j)+sample(x+j,y-j*b);
   }
   start=start*.25f;wet=wet*.25f;
   float edge=dot(start-c,V{.26f,.49f,.25f}),bloom=dot(wet-c,V{.26f,.49f,.25f});
   float val=.27f*c.x+.46f*c.y+.27f*c.z;
   float bleed=s(.019f,.91f,-tooth);
   c=mix(c,start,.094f+.176f*bleed);
   c=mix(c,wet,.019f+.071f*bleed);
   c=c-V{.91f,.97f,.83f}*((.92f*max(0.f,edge)+.715f*max(0.f,bloom))*(1+.37f*tooth));
   float grain=7.21f*pulp+5.4f*r1+6.94f*r2;
   c+=gray(grain*(1-.46f*s(175,250,val)));
   c=mix(c,rgb(0xfffdf4),s(.68f,1.26f,tooth+.054f*r2)*(.19f+.53f*s(71,231,val)));
   d.work[i]=c;
 }
 d.work.swap(d.image);
}
