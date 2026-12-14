#pragma once
namespace foundry{
enum {BRICK=61,SLATE,BOILER,SOOT,WINDOW,COPPER};
constexpr float pitch=2.44f;

const Ink petrol(0x0e323c,IRON),patina(0x227575,BOILER),brown(0x6b271a,BRICK),coal(0x202635,STONE),umber(0x723f27,WOOD);
V solar=unit(V(-.54f,.34f,-.96f));
float base(int i){return (i-2.2f)*pitch;}
float pluck(int i){return 15+13*i;}
float height(int i){return i==5?3.19f:5.17f+.25f*sinf(i*1.78f);}
struct Evening:Light{
 Evening(){
  ambient=.73f;key={1.44f,.78f,.31f};skyfill={.25f,.48f,.59f};bounce={.24f,.115f,.15f};
  rim={.49f,.28f,.092f};occlusion=1.14f;zenith=rgb(0x097989);horizon=rgb(0xffba4e);
 }
 V sky(V v)const{
   float glow=max(0.f,dot(v,solar));
   float a=.51f*noise(v.x*5+v.z*3,v.y*13)+.24f*noise(v.x*12,v.y*57)+.17f*noise(v.x*18,v.y*79);
   V c=mix(horizon,zenith,ease(-.06f,.48f,v.y+.072f*a));
   c+=V(.85f,.42f,.09f)*p16(glow);
   c+=V(1.6f,1.29f,.91f)*ease(.995f,.9958f,glow);
   return c*(1+a*.118f);
 }
 V surface(Pixel a,const Raster&r)const{
   V p=a.p,n=a.n;float d=a.d;float edge=sq(1-a.nv);
   float glow=sat(dot(a.ray,solar));float w=p.x+.76f*p.z;
   V c;
   if(a.ink.mat==WINDOW)c=a.ink.color;
   else {
    if(a.ink.mat==BRICK){
     float grain=noise(w*75,p.y*65);
     a.ink.color*=1+.083f*noise(w*18,p.y*21)+.118f*grain;
     a.ink.color+=V(.10f,.035f,.015f)*max(0.f,grain);
    }
    if(a.ink.mat==SLATE){
     float x=p.x*2.6f,y=p.z*4.7f;
     float s=fract(x+floorf(y)*.5f),v=fract(y);
     a.ink.color*=.92f+.16f*signedf(floorf(x+floorf(y)*.5f),floorf(y))+.066f*noise(x*5,y*9);
     a.ink.color*=.67f+.33f*ease(.028f,.09f,min(s,v));
     a.ink.color+=V(.07f,.14f,.125f)*bell((v-.902f)*34);
     a.ink.color+=V(.03f,.09f,.094f)*sq(sat(reflect(a.ray,n).y));
    }
    if(a.ink.mat==BOILER){
      float m=noise(w*49,p.y*37),l=noise(w*5,p.y*8);
      a.ink.color=mix(a.ink.color,rgb(0x804329),.47f*ease(.4f,1,m+l));
      a.ink.mat=IRON;
    }
    if(a.ink.mat==SOOT){
     float q=fract(p.y*4+.01f*noise(p.z*4,p.x*6));
     float u=fract(w*2.18f+.5f*floorf(p.y*4));
     a.ink.color*=.83f+.17f*ease(.02f,.07f,min(u,q))+.046f*noise(w*11,p.y*9);
    }
    c=paint(a,r);
    if(a.ink.mat==BRICK){
      c+=V(.12f,.055f,.009f)*sat(.55f+n.y*.5f);
      c+=V(1,.31f,.044f)*a.ao*.29f;
    }
    c+=V(.51f,.32f,.14f)*edge*sat(-a.nd)*(.5f+.5f*p8(glow));
   }
   V mist=mix(rgb(0x56909a),V(1.32f,.75f,.31f),.16f+.84f*p8(glow));
   float age=max(0.f,d-mist0);
   return mix(c,mist,1-expf(-age*(.047f+.025f*ease(5,-1,p.y))))+V(.3f,.14f,.025f)*p16(glow);
 }
};
// Arc-length integration. Every course stays rigid even as the gaps between courses open.
struct Stack{
 static constexpr int n=31;
 Basis b[n+1];
 float radius(int j){return .418f-.14f*j/n;}
 Stack(int i,float f){
  float age=max(0.f,f-pluck(i)),ang=age*(.172f+i*.0147f);
  float drive=ease(-9,-.68f,f-pluck(i))*expf(-age*.0124f);
  float h=height(i);
  if(i==5)drive=0;
  V point(base(i),0,.26f*sinf(i*2.73f));
  V org=point;
  for(int j=0;j<=n;j++){
   float q=float(j)/n;
   float m1=1.25f*q*cosf(ang)*.212f;
   float m2=.72f*sinf(ang*1.66f)*sinf(q*pi*2.27f)*ease(.0f,.31f,q);
   float m3=.41f*sinf(2.21f*ang)*sinf(q*pi*3.44f)*q;
   float tilt=(m1+m2+m3)*drive;
   float yaw=.172f*drive*sinf(ang*1.36f)*q;
   b[j]=Basis{point}.roll(-tilt).pitch(yaw);
   point+=b[j].y*(h/n);
  }
  if(control){
   float a=drive*cosf(ang)*.123f;Basis z=Basis{org}.roll(-a);
   for(int j=0;j<=n;++j)b[j]=z.shift(Y*(h*j/n));
  }
 }
 Basis lip()const{return b[n];}
};
void courses(Loom&s,int i,float f){
 Stack stack(i,f);
 float h=height(i)/Stack::n;
 for(int j=0;j<Stack::n;j++){
   Basis b=stack.b[j];float a=stack.radius(j);
   bool belt=(j==0||j==1||j==29||j==30||j==7||j==15||j==23);
   a+=belt?.034f:0;
   bool cream=(j==6||j==14||j==22||j==28);
   Ink c=cream?Ink(0xeabc76,BRICK):Ink(i%2?0xc54d23:0xb23624,BRICK);
   float angle=acosf(clamp(dot(b.y,stack.b[j+1].y),-1.f,1.f));
   float pull=control?0:.31f*sat(angle/.24f);
   // A dark flue remains visible between the outside courses.
   s.box(b,{0,.5f*h,0},{1.69f*a,h*1.29f,1.69f*a},Ink(0x29151c)*(.84f+pull));
   for(int side:{-1,1}){
    float left=-a;
    int count=(j+(side+1)/2)%2?3:2;
    for(int k=0;k<count;k++){
     float width=count==2?a:(k==1?a:a*.5f);
     V p{left+width*.5f,h*.453f,side*a*.5f};
     float tint=.92f+.19f*signedf(i*39+j,side*17+k*31);
     if(k==1&&side==1&&j%4==0)tint*=.62f;
     s.slab(b,p,{width-.008f,h*(.954f-pull),a-.009f},.009f,c*tint);
     left+=width;
    }
   }
   if(belt&&j%2){
    for(int k=0;k<4;k++){Basis q=b.yaw(k*pi*.5f);
     s.box(q,{0,h*.59f,a+.012f},{2*a+.035f,h*.33f,.033f},patina);
     for(int u:{-1,1})s.ball(q.at(u*.21f,h*.59f,a+.029f),.027f,gold,6,4);
    }
   }
 }
 Basis b=stack.lip();
 s.slab(b,{0,.054f,0},{.79f,.099f,.79f},.021f,coal);
 s.tube(b.at(0,.101f,0),b.at(0,.119f,0),.296f,.296f,0x111320,26);
 s.torus(b.at(0,.12f,0),b.x,b.z,.287f,.031f,gold,32);
}
Basis pot(float f){
 float t=step(84,113,f);
 Basis start=Stack(4,min(f,84.f)).lip().shift(Y*.119f);
 Basis end=Stack(5,f).lip().shift(Y*.119f);
 V p=mix(start.p,end.p,t)+Y*(4*t*(1-t)*2.32f);
 float bounce=max(0.f,1-sq((f-118)/5))*.41f+.095f*max(0.f,1-sq((f-126)/3));
 float roll=atan2f(-start.y.x,start.y.y)*(1-t)-tau*curve(t)+.185f*bounce*sinf((f-113)*.61f);
 return Basis{p+Y*bounce}.roll(roll).pitch(atan2f(start.y.z,start.y.y)*(1-t));
}
void crown(Loom&s,float f){
 Basis b=pot(f);
 s.turn(b,{{0,.28f},{.046f,.29f},{.11f,.32f},{.21f,.28f},{.37f,.215f},{.54f,.265f},{.6f,.32f},{.67f,.32f},{.67f,.222f},{.44f,.184f}},Ink(0xff4122,BRICK),32);
 for(float v:{.085f,.31f,.605f,.668f})s.torus(b.at(0,v,0),b.x,b.z,v>.59f?.318f:v<.1f?.294f:.232f,.023f,gold);
 for(int i=0;i<12;i++){
  float a=tau*i/12;
  Basis k=b.yaw(a);
  s.oval(k,{0,.452f,.24f},{.043f,.099f,.026f},gold,7,6);
  s.ball(k.at(0,.169f,.307f),.017f,patina);
 }
 s.tube(b.at(0,.49f,0),b.at(0,.503f,0),.23f,.23f,{0x170f18,DARK},32);
}
void comb(Loom&s,float f){
 float lift=ease(68,84,f);
 if(lift>.999f)return;
 Basis b{{base(0)+1.82f+.105f*(f-15),6.77f+4.88f*lift,0}};
 // Suspended by two sprung arms. Each tooth slides in a shoe on the rail.
 for(int k:{-1,1}){
  Basis q=b.shift({k*3.84f,0,0});
  s.slab(q,{0,2.24f,-.08f},{.39f,4.64f,.36f},.021f,patina);
  for(int j=0;j<12;++j)s.slab(q,{0,.49f+.118f*j,-.08f},{.53f,.066f,.492f},.02f,gold);
  s.tube(q.at(0,0,.345f),q.at(0,0,.461f),.473f,.473f,petrol,28);
  s.torus(q.at(0,0,.48f),X,Y,.427f,.038f,gold,28,6);
  for(int j=0;j<12;j++){
    Basis v=q.roll((j*tau/12)+f*.044f);
    s.box(v,{.472f,0,.42f},{.139f,.102f,.139f},gold);
    s.box(v,{.196f,0,.5f},{.388f,.044f,.062f},gold);
  }
  s.tube(q.at(0,0,.45f),q.at(0,0,.58f),.173f,.142f,gold,16);
 }
 s.slab(b,O,{9.43f,.63f,.59f},.053f,patina);
 s.slab(b,{0,.33f,0},{9.73f,.16f,.74f},.045f,gold);
 s.slab(b,{0,-.33f,0},{9.68f,.08f,.68f},.027f,gold);
 for(int i=-9;i<=9;i++){
  float u=float(i)*.496f;
  s.torus(b.at(u,0,.298f),X,Y,.162f,.022f,gold,20,6);
  s.ball(b.at(u,0,.312f),.083f,gold);
 }
 for(int i=0;i<5;++i){
   float u=f-pluck(i),k=ease(-15,-9,u)*ease(4,.0f,u);
   float at=clamp(u,-9.f,0.f);
   Basis lip=Stack(i,pluck(i)+at).lip();
   V touch=lip.at(-.395f,.03f,0);
   float x=touch.x-.119f+(u-at)*.105f-(i==4?.86f*ease(0,4,u):0.f);
   float tip=touch.y-.011f;
   float y=mix(5.98f,tip,k)+4.88f*lift;
   Basis d{{x,y,.26f*sinf(i*2.73f)}};
   float l=b.p.y-y-.15f;
   s.slab(d,{0,l*.5f,0},{.205f,l,.315f},.037f,gold);
   s.slab(d,{0,.035f,0},{.235f,.187f,.326f},.053f,patina);
   for(int q=0;q<3;q++)s.box(d,{0,.151f+q*.063f,0},{.227f,.028f,.348f},q==1?patina:gold);
   s.slab({{x,b.p.y,0}},{.0f,-.24f,.0f},{.365f,.487f,1.05f},.04f,petrol);
   s.ball({x,b.p.y-.25f,.523f},.094f,gold);
 }
}
void roofs(Loom&s,float f){
 // Rows of steep mansards and chimney forests, cut through at intervals by belfries.
 for(int row=0;row<6;row++){
  int n=row==0?10:21;
  for(int ix=0;ix<n;ix++){
   float x=row?((ix-10)*3.38f+1.67f*(row%2)):(ix-4.2f)*pitch;
   if(row && abs(x)>20+2*row)continue;
   float z=row?-4-row*3.9f+signedf(ix,214+row):0;
   float h=row?1.57f+signedf(ix,row)*1.67f+row*.32f:-.36f;
   float width=row?1.7f:pitch*.5f;
   Basis b{{x,h,z}};
   Ink fac=Ink(row%2?0x6b3933:0x393642,SOOT)*(.91f+.21f*signedf(row,ix));
   s.box(b,{0,-7.85f,0},{2*width,13.3f,3.51f},fac);
   for(int side:{-1,1}){
    V a=b.at(-width,0,0),v=a+Z*(side*2.07f)-Y*1.41f;
    s.quad(a,v,v+X*width*2,a+X*width*2,{ix%2?0x244350u:0x1c3646u,SLATE});
    s.beam(v,v+X*width*2,.16f,.123f,patina);
    s.tri(b.at(width,0,0),b.at(width,-1.42f,0),b.at(width,-1.42f,side*2.07f),fac);
   }
   s.rod(b.at(-width,0,0),b.at(width,0,0),.081f,patina,7);
   if(row==0&&ix>=2&&ix<=7){
    s.slab(b,{0,.101f,0},{1.14f,.71f,1.34f},.045f,coal);
    s.slab(b,{0,.301f,0},{1.28f,.13f,1.41f},.041f,patina);
   }
   if(row){
    int count=randf(ix,row)>.45f?2:1;
    for(int k=0;k<count;k++){
      float off=(k?-.97f:.33f)+.26f*signedf(ix,row);
      float pipe=.7f+1.83f*randf(k+ix*24,row)+1.07f*randf(ix,k);
      s.box(b,{off,pipe*.5f,0},{.43f,pipe,.43f},fac);
      s.box(b,{off,pipe,0},{.58f,.12f,.58f},coal);
      for(int a:{-1,1})s.tube(b.at(off+a*.127f,pipe,0),b.at(off+a*.127f,pipe+.35f,0),.113f,.084f,brown,8);
    }
   }
   for(int k=-1;k<=1;k++)for(int j=0;j<5;j++){
    V p=b.at(k*width*.63f,-2.07f-j*1.31f,1.77f);
    float light=randf(ix*124+k+j,row*23);
    s.box(p,{.51f,.78f,.052f},Ink(light>.57f?V(1.67f,.76f,.25f):rgb(0x1c2d3b),WINDOW));
    s.box(p+Z*.042f,{.03f,.81f,.036f},coal);
    s.box(p+Z*.042f,{.51f,.052f,.036f},coal);
   }
   if(!row||row<=2){
    V p=b.at(0,-.68f,1.41f);
    s.box(p,{.84f,.81f,.96f},fac);
    s.box(p+Z*.49f,{.62f,.61f,.051f},Ink(V(1.68f,.83f,.25f),WINDOW));
    for(int q:{-1,1}){
      s.beam(p+Y*.66f+Z*.55f,p+V(.54f*q,.31f,.55f),.15f,.14f,petrol);
      s.box(p+V(.12f*q,0,.54f),{.036f,.62f,.06f},coal);
    }
    s.box(p+Z*.52f,{.69f,.05f,.039f},coal);
   }
  }
 }
 for(int k:{-1,1}){
   V p{k*10.28f,6.67f+k*.56f,-14.35f};
   s.box(p-Y*3.52f,{1.81f,9.19f,1.81f},{0x223441,SOOT});
   s.turn({p+Y*.82f},{{0,1.33f},{.24f,1.46f},{.39f,.86f},{2.25f,.28f},{3.68f,.01f}},patina,4,1,false);
   if(k<0)continue;
   s.arc(p+Z*.94f,X,Y,0,.684f,0,tau,{0xffc86a,LUME},28);
   s.torus(p+Z*.976f,X,Y,.68f,.068f,coal,26,5);
   s.rod(p+Z*.99f,p+Z*.99f+xy(1.18f-f*.001f)*.54f,.032f,coal,6);
   s.rod(p+Z*.99f,p+Z*.99f+xy(3.54f)*.37f,.049f,coal,6);
 }
}
void vapour(Print&out,float f){
 // Volume line integral through overlapping soot puffs, distributed along the moving flue's path.
 float F=out.cam.focal(out.w);
 vector<float> density(out.w*out.h),warm(out.w*out.h);
 for(int i=0;i<5;i++){
   for(int t=0;t<70;t++){
    float age=t+fract(f),u=f-age;
    Basis source=i==4?pot(u):Stack(i,u).lip();
    V p=source.at(0,i==4?.68f:.13f,0);
    p+=V(-age*(.054f+age*.00041f)+.24f*sinf(u*.147f+i)*ease(0,17,age),age*.071f+.23f*sinf(u*.209f+i*3.124f)*ease(0,15,age),
        .26f*cosf(u*.113f+i));
    float radius=(i==4?.207f:.112f)+age*.0131f;
    V c=out.screen(p);
    if(c.z<.4f)continue;
    float r=radius*F/c.z;
    float opacity=(i==4?.96f:.103f)*ease(70,26,age)*ease(0,2,age);
    for(int y=max(0,int(c.y-r));y<=min(out.h-1,int(c.y+r));y++)for(int x=max(0,int(c.x-r));x<=min(out.w-1,int(c.x+r));x++){
     int id=y*out.w+x;
     float q=1-(sq(c.x-x)+sq(c.y-y))/sq(r);
     if(q<=0||out.depth[id]<c.z-radius*.26f)continue;
     float a=opacity*sq(q);
     density[id]+=a;warm[id]+=a*(i==4?1:.17f);
    }
   }
 }
 for(int j=0;j<out.h;j++)for(int i=0;i<out.w;i++){
  int id=j*out.w+i;float d=density[id];if(d<.003f)continue;
  V v=out.ray(i,j);
  float n=noise(71*v.x+f*.16f,77*v.y-f*.34f)+.6f*noise(167*v.x+f*.35f,167*v.y-f*.72f);
  float a=1-expf(-d*(1+n*.39f));
  V c=mix(rgb(0x22707b),rgb(0xdbe1d6),warm[id]/d);
  c=mix(V(1.48f,1.12f,.61f),c,.34f+.66f*a);
  out.film.pix[id]=mix(out.film.pix[id],c,a*.87f);
 }
}
Frame render(int w,int h,float f){
 float dolly=ease(0,73,f),leap=ease(64,106,f),land=ease(99,142,f);
 float target=-3.9f+4.26f*dolly+5.6f*leap+.58f*land;
 float d=10.18f+3.56f*dolly-4.48f*leap-4.1f*land;
 V aim{target,3.97f+.12f*dolly+1.87f*pulse(70,95,99,117,f)-.86f*land,0};
 V eye=aim+unit(V(-.55f+.91f*dolly-.73f*land,.16f-.27f*dolly+.36f*land,1))*d;
 Camera cam;cam.look(eye,aim,57.8f+2*dolly+.046f*f-6*land,.055f*cosf(f*.046f));
 Sun sun={solar,aim,17,1408,.009f};
 Loom s;roofs(s,f);for(int i=0;i<6;i++)courses(s,i,f);comb(s,f);crown(s,f);
 Evening light;light.mist0=d-.8f;
 Print out(w,h);out.expose(s,cam,sun,light);
 out.soften(d,12.8f,1.8f,9);
 vapour(out,f);
 return out.finish(.37f,.25f,.014f,1.07f);
}
}
