// Fourth Position • hard cel cuts on a moving shell.
namespace salon{
vector<V> unbroken;
V night=rgb(0x11132f),hair=rgb(0x2a2352),azure=rgb(0x2660ad),gold=rgb(0xf6a940),bone=rgb(0xf2eee8),wine=rgb(0xbb143f),lemon=rgb(0xffed89),rose=rgb(0xff4955);
float gate[4]={7,24,41,58};
float note[4]={71,82,93,104};
constexpr float pitch=1.49f;
float salute(int j,float f){
  return j<0?0:pulse(gate[min(2,j)]+4,gate[min(2,j)]+13,58+11*j,66+11*j,f);
}
struct Marks{
 float f,x0,bob,flash,jerk,rot,cut,nod,dash,kick,hop,slide,drift,reach,side,turn,back,detach;
 V hip,heart,helmet,wrist,heel,toe,outside,inside,left,right;
 M R,F;
 bool villain;
 int which;
 Marks(int j,float f):f(f),villain(j<0),which(j){
   side=villain?1:-1;
   if(villain){
    x0=-4.936f+.248f*s(12,48,f)+.59f*s(56,71,f);
    dash=pulse(54,70,76,99,f);
    jerk=pulse(60,71,73,97,f);
    rot=2.04f-1.177f*s(63,71,f)-.12f*pulse(68,75,78,99,f)+.14f*ringdown(f-72);
    hop=0;flash=jerk;kick=0;cut=0;drift=0;back=0;slide=0;
   }else{
    
    
    float p=0;
    hop=slide=0;
    for(int i=0;i<j;i++){
     float r=s(gate[i],gate[i]+17,f);
     p+=r;
     hop+=arc(gate[i],gate[i]+17,f);
     slide+=sinf(tau*r);
    }
    x0=-1.98f+pitch*p;
    cut=s(note[j]-3,note[j]+10,f);
    flash=arc(note[j],note[j]+14,f);
    jerk=pulse(note[j]-3,note[j]+4,note[j]+7,note[j]+14,f);
    kick=ringdown(f-note[j]-10);
    dash=.071f*hop;
    back=s(107,124,f)*float(j==3);
    drift=.095f*slide;
    rot=2.134f-.14f*hop-.093f*slide-1.205f*cut+.136f*kick;
   }
   float kneel=j>=0&&j<3?s(note[j]+8,note[j]+23,f):0;
   if(j==3)rot+=.929f*s(106,111,f);
   if(j>=0&&j<3)rot+=1.616f*kneel;
   float flinch=villain?0:jerk;
   bob=flinch;
   detach=j==3?s(112,116,f):0;
   float sway=.052f*sin(f*.149f)-.063f*jerk;
   hip={x0,.905f+.125f*hop-.121f*dash-.151f*flash-.31f*kneel,0};
   heart=hip+V{side*(.13f+.115f*dash-.102f*jerk-.204f*back-.211f*flinch+.257f*kneel),.47f+.021f*sway-.078f*flinch-.128f*kneel,.036f};
   helmet=heart+V{side*(.073f+.056f*dash-.09f*back-.171f*flinch+.081f*kneel),.31f-.034f*flash+.021f*hop,.004f};
   F=ry(-side*(.261f+.279f*flash+.37f*back))*rz(side*(-.08f-.11f*hop+.516f*flinch+.762f*back-.499f*kneel+.19f*kick));
   R=orient({0,0,1});
   toe=hip+V{side*(.48f+.22f*dash)+drift,-hip.y+.076f+.144f*hop*s(-.52f,.61f,slide),.123f};
   heel=hip+V{-side*.414f-drift,-hip.y+.076f+.182f*hop*s(.34f,-.58f,slide),-.117f};
   outside=heart+V{.071f*side,-.016f,.166f};
   inside=heart+V{-.023f*side,-.019f,-.148f};
   wrist=heart+V{side*(.568f+.135f*dash-.063f*hop-.034f*jerk+.087f*flinch-.15f*kneel),-.171f+.138f*jerk+.387f*flinch-.192f*kneel+.054f*hop+.121f*dash,.351f};
   // Rip the attacker's blade off the line before the next contact.
   if(villain){
     float deflect=s(70,78,f);
     float spring=pulse(70,78,80,94,f);
     rot+=1.551f*deflect-.334f*s(80,97,f);
     hip.x-=.07f*spring;
     heart.x-=.32f*spring;
     helmet.x-=.463f*spring;
     outside.x-=.32f*spring;inside.x-=.32f*spring;
     wrist+=V{.044f*dash-.544f*spring,.097f*spring,0};
     F=F*rz(.524f*spring);
     rot-=.708f*(1-s(58,66,f))+.489f*s(71,79,f);
   }
   if(j>=0){
     // Bring each guard into line in turn. The hand returns to its exact
     // striking plane one exposure before its neighbour catches up.
     float a=salute(j,f);
     float hold[4]={-.156f,-.415f,-.283f,-.338f};
     float swing=(hold[j]+.079f*ringdown(f-gate[j]-14))*a;
     float coil=arc(0,11,f)*(j==3);
     float shift=(j==0?-.033f:(j==1?.07f:(j==2?-.127f:0.f)))*a;
     V enter={-.085f*coil,-.091f*coil+shift,0};
     hip+=enter*.63f;heart+=enter;
     helmet+=enter+V{-.023f*coil,-.039f*coil,0};
     outside+=enter;inside+=enter;
     rot+=swing-.403f*coil;
     if(j==3)rot-=.368f*pulse(10,17,24,31,f)+.239f*pulse(28,33,36,44,f);
     wrist+=enter+V{-.074f*coil,.158f*coil+.329f*swing,.043f*coil};
     F=ry(.447f*(1-s(0,17,f))-.27f*swing)*F*rz(.223f*coil-.33f*swing);
   }
   if(j>=0&&j<3){
     float whip=pulse(note[j]-3,note[j]+2,note[j]+9,note[j]+15,f);
     V body={-.105f*whip,.022f*whip,0};
     heart+=body;
     hip+=body*.71f;
     outside+=body;inside+=body;
     helmet+=body*1.782f;
     // Spring the elbow clear as the departing plume curls in. Keep the
     // same blade length, and continue to solve the contact from both wrists.
     float part=(j==2?.13f:1.f)*pulse(note[j]+7,note[j]+10,note[j]+11,note[j]+14,f);
     V carry={.145f*part,-.018f*part,0};
     helmet+=carry;
     heart+=carry*.647f;
     outside+=carry*.63f;inside+=carry*.63f;
     float free=pulse(note[j]+10,note[j]+12,note[j]+13,note[j]+17,f);
     wrist.x-=.119f*free;
     rot+=.147f*free;
   }
   if(j==3&&f<32){
     // Raise the visor towards the shaft of light before the recoil.
     F=F*rz(-.167f*pulse(7,17,20,30,f));
   }
   if(j==3){
     float buck=pulse(102,109,113,124,f);
     float stumble=s(107,116,f);
     float catchup=s(116,128,f);
     float slide=.39f*stumble+.183f*catchup;
     float lift=.126f*arc(107,116,f)-.154f*arc(115,126,f);
     heel+=V{.573f*stumble,.237f*arc(107,116,f),0};
     toe+=V{.573f*catchup,.214f*arc(116,128,f),0};
     hip+=V{slide+.105f*buck,lift,0};
     V recoil={slide+.258f*buck,lift-.016f*buck,0};
     heart+=recoil;helmet+=recoil+V{.097f*buck,.006f,0};
     wrist+=recoil;outside+=recoil;inside+=recoil;
     F=F*rz(-.268f*buck);
     wrist+=V{-.091f,.57f,0}*s(104,112,f)*(1-s(112,126,f));
     V reach=wrist-outside;
     wrist=outside+norm(reach)*min(.744f,len(reach));
   }
 }
};
struct Costume{
 Stage&d;Marks k;V cloth,trim,steel,lining;float side;
 Costume(Stage&d,Marks k):d(d),k(k),side(k.side){
  cloth=k.villain?wine:azure;trim=k.villain?rose:gold;steel=k.villain?hair:bone;lining=k.villain?gold:rose;
 }
 void limb(V a,V b,float ra,float rb,V c,int mat=CLOTH){
   d.loft(mat,12,13,[&](float u){
     float r=mix(ra,rb,u)*(1+.174f*sin(u*pi));
     return Vertex{mix(a,b,u),c,V{r,r*.91f,0}};
   });
 }
 void cuff(V a,V b,float r,V c){
   M B=orient(b-a);
   d.ring(METAL,a,B,r,.014f,c,21,6);
 }
 void boots(bool front){
   V a=k.hip+(front?1:-1)*V{.041f*side,-.009f,.104f},b=front?k.toe:k.heel;
   V n=ik(a,b,.485f,.485f,{side,.019f,front?.117f:-.121f});
   limb(a,n,.137f,.084f,hair);
   V neck=mix(n,b,.177f);
   limb(n,neck,.084f,.071f,night);
   limb(neck,b,.097f,.05f,cloth);
   cuff(neck,b,.094f,trim);
   cuff(mix(neck,b,.86f),b,.057f,trim);
   d.ell(METAL,n,{.102f,.12f,.101f},steel,rz(.12f*side),17);
   d.ell(METAL,n+Z*.091f,{.051f,.072f,.015f},trim,rz(-side*.19f),15);
   M Q=ry(front?-.072f:.884f);
   d.globe(METAL,21,12,[&](V q,float u,float v){
     V p={side*(q.x*.173f+.055f-.04f*q.y),max(-.077f,q.y*.106f),q.z*.078f};
     return Vertex{b+Q*p,q.y<-.31f?night:steel,p};
   });
 }
 void cloak(){
  float f=k.f;
  d.grid(CLOTH,29,35,[&](float u,float v){
   float a=u*tau;
   float r=.173f+.15f*v+.13f*sq(v);
   float fold=sin(a*7+v*.41f)*(.027f+.039f*v);
   float length=.269f+.164f*(1-cosf(a))+.091f*sin(a*2);
   V p={side*((r+fold)*cosf(a)-.16f*v-.167f*v*k.hop),-.015f-length*v+.036f*v*sin(4*a-.238f*f),(.213f+.143f*v+fold)*sinf(a)};
   return Vertex{k.hip+p,v>.903f&&v<.964f?trim:(v>.943f?night:cloth),p};
  },true);
  M B=aimY(k.heart-k.hip);
  d.grid(CLOTH,31,32,[&](float u,float v){
   float r=keys<float>({.179f,.15f,.186f,.231f,.194f,.096f},v);
   float a=tau*u;
   V p={r*cosf(a),v*.631f,(.018f+r)*sinf(a)};
   V col=v<.146f?night:(v<.193f?trim:(cosf(a)*side>.57f?cloth:steel));
   return Vertex{k.hip+B*p,col,p};
  },true);
  d.ell(METAL,k.hip+B*V{.015f,.061f,.214f},{.09f,.062f,.014f},trim,{},14);
  for(int i=0;i<3;i++)d.ell(METAL,k.hip+B*V{.063f*side,.246f+.077f*i,.192f+.018f*i},gray(.022f),trim,{},10);
  for(int i=0;i<2;i++){
   // Fine tails of the sash follow with a delayed longitudinal wave.
   d.grid(CLOTH,4,22,[&](float u,float v){
     float a=(.105f*f-6.31f*v+1.48f*i);
     V p=k.hip+V{-.113f*side-side*v*(.801f-.26f*i),.011f+.074f*u-.37f*v+.086f*v*sin(a)+k.hop*.29f*v,.178f+.041f*cos(a)};
     return Vertex{p,v>.85f&&v<.91f?trim:lining,p};
   });
  }
 }
 void mask(){
   V h=k.helmet;
   M Q=k.F;
   auto H=[&](V p){return h+Q*p;};
   // Deep bombé visor with swept brow over a dark continuous eye slit.
   d.globe(STEEL,72,43,[&](V q,float u,float v){
      V p={.247f*q.x*(1-.097f*q.y)+side*.044f*pow4(max(-q.y,0.f)),.288f*q.y,.211f*q.z*(1+.184f*q.y)};
      return Vertex{H(p),steel,V{q.x*side,q.y,q.z}};
   });
   for(float z:{-.81f,.81f}){
    d.path(METAL,H({.263f*side,.021f,0}),H({.236f*side,.086f,.153f*z}),H({.136f*side,.121f,.237f*z}),H({-.053f*side,.114f,.264f*z}),.021f,.011f,trim);
    d.path(BRIGHT,H({.249f*side,-.003f,0}),H({.235f*side,.02f,.166f*z}),H({.134f*side,.04f,.234f*z}),H({.079f*side,.041f,.259f*z}),.008f,.004f,lemon);
   }
   d.path(METAL,H({.236f*side,.059f,0}),H({.254f*side,.166f,0}),H({.165f*side,.303f,0}),H({-.061f*side,.287f,0}),.029f,.032f,trim);
   V c=H({-.117f*side,.053f,.19f});
   d.ell(METAL,c,{.081f,.098f,.028f},night,Q,17);
   d.ell(METAL,c+Q.z*.021f,{.059f,.074f,.028f},trim,Q,16);
   d.ell(BRIGHT,c+Q.z*.044f,{.031f,.044f,.014f},lemon,Q,11);
   for(int i=0;i<4;i++){
     float a=i*pi*.5f+.791f;
     d.ell(METAL,c+Q*V{.052f*cosf(a),.062f*sinf(a),.031f},gray(.011f),gold,Q,11);
   }
   V knot=H({-.103f*side,.237f,0});
   float echo=k.which>=0&&k.which<3?1.f:0.f;
   float tail=echo*pulse(gate[max(0,k.which)],gate[max(0,k.which)]+6,gate[max(0,k.which)]+13,gate[max(0,k.which)]+18,k.f);
   float fold=echo*pulse(gate[max(0,min(k.which,3))]+1,gate[max(0,min(k.which,3))]+9,96,113,k.f);
   float t=note[max(0,k.which)];
   float snap=echo*pulse(t-3,t+2,t+9,t+15,k.f);
   for(int j=0;j<4;j++){
     d.loft(CLOTH,25,9,[&](float t){
       float a=.136f*k.f-3*t+.41f*j;
       V p=knot+V{-side*((.503f+j*.061f)*t*(1-.316f*fold-.887f*snap-.495f*tail)+.13f*k.hop*sq(t)),.604f*t-.723f*sq(t)+.071f*t*sin(a)-.049f*j*t+.31f*k.jerk*t+.106f*fold*t-.157f*snap*t,.081f*sin(a)*t+.041f*j*t-.314f*fold*t};
       float r=(.039f+.049f*sin(pi*t))*(1-pow4(t))*(1-.206f*snap);
       return Vertex{p,j==2?trim:lining,V{r,.68f*r,0}};
     });
   }
   for(int i=0;i<2;i++)d.ring(CLOTH,h+V{-.031f*side,-.245f+.049f*i,0},Q*rx(pi*.5f),.161f,.041f,lining,25,7);
 }
 void arms(bool front){
   V a=front?k.outside:k.inside;
   V b=front?k.wrist:k.heart+V{-.584f*side,.064f+.137f*k.flash+.177f*k.hop-.438f*k.jerk-.047f*k.which,-.17f};
   V e=ik(a,b,.368f,.377f,{-.185f*side,-1,.113f});
   limb(a,e,.081f,.059f,cloth);
   limb(e,b,.083f,.051f,steel,METAL);
   cuff(mix(e,b,.764f),b,.066f,trim);
   d.ell(METAL,e,gray(.079f),night);
   d.ell(METAL,a+Y*.037f,{.142f,.131f,.144f},steel,rz(-side*.16f),21);
   d.ring(METAL,a-Y*.008f,rx(.5f*pi)*ry(.18f),.137f,.015f,trim,22,6);
   if(!front){
     d.ell(CLOTH,b,{.073f,.058f,.041f},night,rz(.67f*side),12);
     for(int i=0;i<4;i++){
       V p=b+Z*(i-1.5f)*.021f;
       d.path(CLOTH,p,p+V{-.072f*side,.026f,0},p+V{-.132f*side,.04f-.011f*i,0},p+V{-(.12f-i*.013f)*side,.09f-.023f*i,0},.016f,.009f,night,8,5);
     }
   }
 }
 void sword(){
   V p=k.wrist;M U=rz(k.rot);
   d.ell(CLOTH,p,{.064f,.079f,.059f},night,U,17);
   for(int j=0;j<4;j++){
    V a=p+U*V{(j-1.5f)*.031f,.049f,.021f};
    d.path(CLOTH,a,a+U*V{0,-.022f,.061f},a+U*V{0,-.102f,.051f},a+U*V{k.detach*.055f,-.104f-k.detach*.094f,.004f},.021f,.014f,night,6,6);
   }
   d.ell(METAL,p+U*V{.049f,.041f,.039f},{.036f,.032f,.033f},trim,U,12);
   if(k.which==3&&k.f>112){
     float t=(k.f-112)/24;
     V release=Marks(3,112).wrist;
     V moving=release+rz(Marks(3,112).rot)*X*.236f+V{1.677f*t,4.593f*t-3.431f*t*t,.23f*t};
     float r=Marks(3,112).rot-6.414f*t*s(0,.58f,t);
     U=rz(r)*ry(t*.418f);p=moving-U.x*.236f;
   }
   d.bar(METAL,p-U.x*.184f,p+U.x*.123f,.024f,hair,13);
   d.ell(METAL,p-U.x*.186f,gray(.046f),trim,U,12);
   // Draw a narrow reflection of one window on the travelling wrist.
   int hit=k.which<0?67:67+k.which*11;
   float pass=s(hit-3,hit+5,k.f);
   d.grid(METALDARK,36,15,[&](float u,float t){
     float r=.142f*cosf(t*1.565f),x=.091f*sinf(t*1.565f);
     V q={.087f+x,r*cosf(u*tau),r*sinf(u*tau)};
     return Vertex{p+U*q,trim,V{(q.y+.419f*x)/.142f,pass,0}};
   },true);
   d.ring(METAL,p+U.x*.088f,U*ry(pi*.5f),.144f,.014f,lemon,23,6);
   d.path(METAL,p-U.x*.155f,p-U.y*.157f-U.x*.179f,p-U.y*.16f+U.x*.041f,p+U.x*.11f-U.y*.119f,.014f,.018f,trim);
   V blade=k.villain?rose:white;
   d.bar(METAL,p+U.x*.149f,p+U.x*1.519f,.029f,blade,6,.013f);
   d.bar(BRIGHT,p+U.x*.179f+U.z*.019f,p+U.x*1.513f+U.z*.008f,.013f,white*2,5,.007f);
 }
 void draw(){boots(false);boots(true);cloak();mask();arms(false);arms(true);sword();}
};
void collision(Stage&d,int j){
 float t0=j<0?67:(78+11*j);
 float t=d.frame-t0;
 if(t<0||t>3)return;
 // Solve on both visible blade segments EVERY exposure. A detached flash
 // reads as a second assailant when the old guard and the next overlap.
 auto a=Marks(j,d.frame),b=Marks(j+1,d.frame);
 V u=rz(a.rot)*X,v=rz(b.rot)*X;
 float denom=cross(u,v).z;
 if(abs(denom)<.002f)return;
 float h=cross(b.wrist-a.wrist,v).z/denom;
 float q=cross(b.wrist-a.wrist,u).z/denom;
 if(min(h,q)<.18f||max(h,q)>1.513f)return;
 V impact=a.wrist+u*h;
 float heat=1-.194f*t;
 d.ell(BRIGHT,impact,gray(.062f*heat),white*2,{},10);
 for(int i=0;i<12;i++){
   int key=i*37+1369*j;
   float angle=tau*i/12+.141f*bipolar(key)+t*.052f;
   V dir=norm(V{cosf(angle),sinf(angle),.31f*bipolar(key+3)});
   V end=impact+dir*((.175f+.282f*rnd(key+5))*heat);
   d.bar(BRIGHT,impact,end,.029f*heat,i%3?lemon*1.5f:white*2,5,.0001f);
 }
}
void gallery(Stage&d){
 V stone=rgb(0x544277),floor=rgb(0xebad86),shade=rgb(0x242249);
 for(int i=-11;i<=11;i++)for(int j=-5;j<=5;j++){
   float x=.984f*i,z=.972f*j;
   d.box(WOOD,{x,-.047f,z},{.489f,.047f,.483f},(i+j)%2?floor:rgb(0xc9806a));
 }
 for(float z:{-.816f,1.064f}){
  d.box(METAL,{0,.006f,z},{11,.002f,.041f},gold);

 }
 d.box(CLOTH,{0,.002f,.083f},{11,.002f,.834f},rgb(0x9e2549));
 d.box(MATTE,{0,-.118f,0},{15,.069f,6},night);
 int bgStart=d.verts.size();
 for(int i=-6;i<=6;i++){
   float x=2.19f*i;
   V p={x,0,-2.99f};
   d.box(MATTE,p+Y*2.64f-Z*.45f,{1.102f,3.91f,.211f},shade);
   d.box(BRIGHT,p+Y*2.69f,{.784f,2.18f,.042f},rgb(0xfda862));
   for(int j=0;j<4;j++)for(int h=0;h<5;h++){
    V pane=p+V{(j-1.5f)*.385f,1.316f+.887f*h,.048f};
    d.box(BRIGHT,pane,{.176f,.424f,.011f},mix(rgb(0xffae62),rgb(0xfff3c1),.232f*h+.175f*(j==1||j==2)));
   }
   for(int j=0;j<3;j++)d.box(MATTE,p+V{(j-1)*.38f,2.94f,.069f},{.028f,2.39f,.041f},stone);
   for(int j=0;j<4;j++)d.box(MATTE,p+V{0,.879f+.887f*j,.063f},{.793f,.026f,.053f},stone);
   for(float side:{-1.f,1.f}){
    V q=p+V{.835f*side,0,.124f};
    d.bar(MATTE,q,q+Y*3.56f,.139f,stone,11);
    for(int j=0;j<4;j++){
      V a=q+Y*(.148f+j*.041f);
      d.box(METAL,a,{.184f,.017f,.179f},j==2?gold:stone);
    }
    d.path(MATTE,q+Y*2.61f,q+Y*3.352f,q+V{-.625f*side,3.576f,0},p+V{0,3.9f,.124f},.129f,.092f,stone,22,9);
   }
   d.ring(MATTE,p+V{0,3.132f,.089f},{},.317f,.037f,stone,29,6);
   for(int m=0;m<5;m++)d.ring(MATTE,p+V{.16f*sinf(tau*m/5),3.13f+.16f*cosf(tau*m/5),.108f},{},.128f,.028f,stone,18,5);
   d.box(MATTE,p+V{1.094f,2.387f,.017f},{.214f,3.86f,.279f},stone);
   d.box(MATTE,p+V{1.094f,2.387f,.321f},{.101f,3.86f,.064f},shade);
   d.box(METAL,p+V{1.094f,2.387f,.411f},{.024f,3.86f,.017f},gold);
   d.box(MATTE,p+V{0,.364f,.061f},{1.115f,.37f,.124f},stone);
   d.box(METAL,p+V{0,.741f,.196f},{1.116f,.029f,.034f},gold);
 }
 for(int i=bgStart;i<int(d.verts.size());i++){
   auto &v=d.verts[i];
   float brightness=v.col.x/255.f;
   v.col=mix(rgb(0x303152),rgb(0x75678b),brightness*.74f);
   v.p.x*=1.361f;
   v.p.z-=.87f;
 }
}
}
V dShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 m%=100;
 if(m==BRIGHT)return c;
 bool plate=m==STEEL;
 if(plate){
   // Resolve a cut visor slit in object space with lacquer below its rim.
   float line=uv.y-.162f*sq(uv.z);
   if(c.z<134)c=rgb(0x513774);
   if(uv.y<-.76f) c=salon::night;
   if(uv.x<-.41f)c=c.z<134?salon::wine:salon::azure;
   if(line<.114f&&line>-.141f&&uv.x>-.079f)return salon::night*.52f;
   // Four recessed vents on either cheek stay flush during the turn.
   float rib=(abs(uv.z)+.293f*uv.y-.057f)*7.861f;
   if(uv.x>.526f&&rib>0&&rib<4&&abs(wrap(rib-.5f))<.261f&&abs(uv.y+.396f)<.142f-.011f*rib)return salon::night*.697f;
 }
 float t=dot(n,d.lamp),sh=t>.03f?d.shade(p,n):0;
 // Project the unseen facing arcade down the light vector.
 // Equal pitch on the floor, shoulder, visor and guard locks the shadows together.
 float bar=abs(wrap((p.x+.337f*p.y+.589f*p.z+1.204f)/salon::pitch))*salon::pitch;
 float window=s(.162f,.241f,bar);
 if(p.y<.012f)window=window*.53f+.47f;
 float vis=sh*window;
 float light=max(0.f,t)*vis;
 float l=control?light:.442f*(light>.184f)+.558f*(light>.689f);
 V halfVector=norm(d.lamp+eye);
 float spec=pow16(sat(dot(n,halfVector)));
 if(plate){
   float sweep=dot(n,norm(cross(halfVector,Y)));
   spec*=bell(sweep*5.317f);
 }
 float glint=pow4(1-sat(dot(n,eye)))*sat(t+.293f);
 float turn=(spec+glint*.811f)*vis;
 float whitehot=control?sat(turn*1.391f):float(turn>.588f);
 V shade=c*V{.238f,.251f,.475f}+V{13,7,29};
 V lighttone=c*V{1.083f,.999f,.901f}+V{2,0,0};
 V result=mix(shade,lighttone,l);
 if(m==METAL||plate||m==METALDARK)result=mix(result,white,.981f*whitehot);
 if(m==METALDARK){
   float strip=abs(uv.x-3.12f*uv.y+1.311f);
   float gleam=control?bell(strip*4.53f):float(strip<.207f);
   result=mix(result,white*1.19f,gleam);
 }
 if(p.z< -3.35f)result=mix(result,rgb(0x312859),.74f);
 return result;
}
void dScene(Stage&d){
 using namespace salon;
 float f=d.frame;
 float travel=s(-3,64,f),pan=s(79,114,f),push=s(83,132,f);
 V target={-3.516f+2.185f*travel+3.973f*pan+.287f*push+.598f*s(105,121,f),1.25f+.022f*travel+1.215f*s(103,114,f)+.243f*push-.252f*s(128,143,f)+.133f*pulse(126,134,138,145,f),.02f};
 float width=5.861f+3.896f*travel-4.207f*push+.673f*pulse(105,114,121,137,f)+.897f*pulse(126,134,139,148,f);
 V eye=target+V{.226f-1.821f*travel+2.587f*pan,.193f+.76f*travel-.974f*pan,7.63f+1.27f*travel-2.579f*push};
 // Run alongside the mask through the first bar of sunlight, then
 // widen far enough to recover the entire line for the first strike.
 float wide=s(13,50,f),yaw=s(0,30,f);
 Marks guard(3,f);
 V close=guard.helmet+V{-.109f,-.037f,.057f};
 V carriage=close+V{-.986f+1.458f*yaw,-.068f+.281f*yaw,2.51f+.39f*yaw};
 eye=mix(carriage,eye,wide);target=mix(close,target,wide);
 width=mix(1.867f+.352f*yaw,width,wide)-1.961f*pulse(69,97,101,111,f);
 d.view(eye,target,width,{target.x,1.26f,.18f},0,mix(-.113f+.187f*yaw,-.016f-.021f*travel+.106f*pan,wide));
 d.sun({-.78f,1.09f,.702f},{target.x,1.11f,0},mix(3.31f,12.4f,wide));d.softness=.011f;
 d.bloom=.024f;d.grain=.312f;d.vignette=.061f;
 d.zenith=night;d.horizon=wine;
 gallery(d);
 // The red pursuer and the last body are solid. Keep their actual 3D plate
 // under the departing poses, then glaze only fragments tagged as earlier echoes.
 Costume(d,Marks(-1,f)).draw();Costume(d,Marks(3,f)).draw();
 if(f>gate[0]&&f<123){
   d.raster<true>();d.raster<false>();d.resolve();unbroken=d.image;
   for(int i=0;i<3;i++)if(f>gate[i]+9&&f<note[i]+21){
     int k=d.faces.size();
     Costume(d,Marks(i,f)).draw();
     for(;k<(int)d.faces.size();k++)d.faces[k].m+=100*(i+1);
   }
 }
 for(int j=-1;j<3;j++)collision(d,j);
}
void dFinish(Stage&d){
 int w=d.w,h=d.h;
 if(!control)
 for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){
   int i=x+y*w;float z=d.depths[i].z;
   if(z>d.focus+2.4f)continue; if(d.image[i].x>247&&d.image[i].y>226)continue; if(y>h*.5f){
     V ray=d.ray(2*x,2*y);
     if((d.cam.eye+ray*(z/dot(-d.cam.axes.z,ray))).y<.014f)continue;
   }
   float dz=0;
   for(int q:{-1,1,-w,w})dz=max(dz,d.depths[i+q].z-z);
   if(d.frame<36&&x>=2&&x<w-2&&y>=2&&y<h-2){
     for(int q:{-2,2,-2*w,2*w})dz=max(dz,(d.depths[i+q].z-z)*s(36,24,d.frame));
   }
   float line=s(.021f,.073f,dz);
   d.image[i]=mix(d.image[i],rgb(0x090a23),.877f*line);
 }
 if(d.frame>salon::gate[0]&&d.frame<123){
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int j=y*2*d.rw+x*2,i=y*w+x;
     int count=0,tag=-1;
     for(int k:{j,j+1,j+d.rw,j+d.rw+1}){
       int face=d.samples[k].i;
       if(face>=0&&d.faces[face].m>=100){
         tag=d.faces[face].m/100-1;count++;
       }
     }
     if(tag<0)continue;
     float f=d.frame,age=f-salon::gate[tag],a=f-salon::note[tag];
     float settle=s(8,21,a),warm=pulse(-12,-4,8,15,a);
     V source=d.image[i],before=salon::unbroken[i];
     V apparition=mix(source*V{.441f,.837f,1.061f}+V{11,31,59},source,warm*.95f);
     float amount=mix(.661f,.952f,warm)*(1-settle)*s(9,14,age);
     d.image[i]=mix(before,apparition,amount*(.735f+.265f*count*.25f));
   }
 }
}
