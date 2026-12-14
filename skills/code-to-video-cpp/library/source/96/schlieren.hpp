// A warm jet on a transmissive optical bench. Lengths are in chess squares.
#pragma once
namespace air{
enum {VELVET,LACQUER,BRASS,BOARD,STEEL,RED,SCREEN,RUBBER,ETCH};
Ink ebony(0x0c1923,LACQUER), gold(0xe9a954,BRASS),gun(0x243C48,STEEL),red(0xb42217,RED),black(0x06141a,STEEL);
void piece(Press& s,V pos,bool king,float angle){
 int first=s.tris.size();
 Basis b{pos};
 Ink wood=king?red:ebony;float r=king?.404f:.313f;
 s.lathe(b,wood,{{0,0},{0,r-.02f},{.023f,r},{.055f,r},{.085f,r-.022f},{.09f,r-.046f},{.107f,r-.047f},{.119f,r-.025f},{.158f,r-.016f},{.205f,r-.03f},{.25f,r-.094f},{.281f,r-.13f},{.285f,0}},48);
 s.tor(b.at(0,.105f),X,Z,r-.037f,.014f,gold);
 s.tor(b.at(0,.027),X,Z,r-.005f,.009f,king?gold:gun);
 if(king){
  s.lathe(b,wood,{{.24,.18},{.268,.292},{.29,.31},{.319,.31},{.35,.272},{.361,.24},{.393,.22},{.5,.195},{.68,.16},{.9,.134},{1.18,.125},{1.39,.139},{1.49,.166},{1.51,.24},{1.527,.262},{1.553,.267},{1.573,.24},{1.592,.17},{1.645,.185},{1.666,.247},{1.68,.263},{1.695,.257},{1.704,.18},{1.75,.17},{1.82,.21},{1.93,.244},{2.02,.306},{2.085,.329},{2.106,.312},{2.108,.257},{2.13,.254},{2.169,.225},{2.20,.151},{2.212,0}},72);
  for(float y:{.32f,1.532f,1.666f,2.079f})s.tor(b.at(0,y),X,Z,y<.5f?.301f:y<1.6f?.259f:y<1.8f?.247f:.321f,.013f,gold,64,10);
  for(int i=0;i<20;i++){
    V d=xz(i*tau/20);
    s.oval(b.at(0,2.019)+d*.301f,d*.014f,Y*.022f,cross(Y,d)*.018f,gold);
  }
  s.lathe(b,gold,{{2.19,.09},{2.214,.115},{2.236,.108},{2.252,.067},{2.254,0}},36);
  Basis top=b.yaw(.23);
  s.cushion(top.shift({0,2.385,0}),{.103,.344,.092},.014,gold);
  s.cushion(top.shift({0,2.412,0}),{.304,.093,.098},.014,gold);
  s.oval(top.at(0,2.412,.055),top.x*.036f,Y*.038f,top.z*.021f,red);
  s.tube(b.at(0,-.001f),b.at(0,-.003f),.288f,.288f,Ink(0x174139,RUBBER),48);
  // Rock around the foot, support the bevel and crown exactly as it lands.
  float base=100;
  Basis tilt=Basis{}.roll(-angle);
  for(int i=first;i<s.tris.size();i++){
    auto&f=s.tris[i];for(V *v:{&f.p,&f.q,&f.r}){*v=tilt.dir(*v-pos-X*r)+pos+X*r;base=min(base,v->y);}
    for(V *v:{&f.n,&f.l,&f.k})*v=tilt.dir(*v);
  }
  for(int i=first;i<s.tris.size();i++)for(V *v:{&s.tris[i].p,&s.tris[i].q,&s.tris[i].r})v->y-=base;
 }else{
  s.lathe(b,wood,{{.211,.136},{.242,.185},{.26,.197},{.288,.187},{.301,.16},{.312,.149},{.39,.12},{.52,.097},{.65,.103},{.71,.133},{.727,.187},{.75,.192},{.772,.156},{.79,.093},{.793,0}},40);
  s.tor(b.at(0,.738f),X,Z,.186,.009,gold,36);
  s.ball(b.at(0,.948f),V(.204f),wood,38,24);
 }
}
void diaphragm(Press& s,int f,float x,float y){
  Basis b=Basis{{x,y,0}}.roll(-pi/2);
  float kick=ease(6,14,f)-.8f*ease(16,33,f)+.05f*bell((f-35)*.12f)*sinf((f-18)*.64f);
  s.lathe(b,gun,{{-3,1.04},{-.86,1.04},{-.85,1.085},{-.65,1.085},{-.621,1.05},{-.62,.95},{-.3,.935},{-.267,.91},{-.113,.91},{-.11,1.01},{-.015,1.01},{0,.99},{0,.77},{-.013,.74},{-.41,.73}},80,false);
  for(int i=0;i<5;i++)s.tor(b.at(0,-.92f-.14f*i),b.x,b.z,1.039,.038f,gold,72);
  for(int i=0;i<10;i++)s.tor(b.at(0,-.575f+.028f*i),b.x,b.z,.945f,.009f,black,72);
  for(float v:{.771f,.966f})s.tor(b.at(0,0),b.x,b.z,v,.021f,gold,90);
  s.tor(b.at(0,-.08f),b.x,b.z,1.01,.02f,gold,90);
  for(int i=0;i<16;i++){
   V a=b.dir(xz(tau*i/16));
   V p=b.p+a*.866f;
   s.tube(p,p+X*.041f,.055,.057,black,6,true,false);
   s.tube(p+X*.04f,p+X*.06f,.032,.031,gold,12);
  }
  s.patch(80,45,Ink(0x9b2415,RUBBER),[&](float a,float t){
    float r=.745f*t,dx=-.255f+.018f*sinf(t*54)*t+(-.124f+.587f*kick)*powf(1-t*t,1.15f);
    return b.at(cosf(a*tau)*r,dx,r*sinf(a*tau));
  },true);
  V end=b.at(0,-.379f+.587f*kick);s.tube(end-X*.02,end+X*.025,.16,.16,black,60);s.tor(end+X*.026,Y,Z,.123,.014,gold);
  for(int k:{-1,1}){s.box(b.at(0,-.685,.47*k)-Y*1.07,V(.45,1.07,.185),gun);s.box(b.at(0,-.685,.47*k)-Y*(y-.075),V(.78,.15,.32),black);}
}
// Axisymmetric scalar temperature with a rolled-up shear layer. Cache axial derivative in meridian coordinates.
struct Vortex {
 static constexpr int U=672,H=244;
 vector<float> g;
 float pos,axis,age,radius,gain,turb;
 Vortex(float x,float y,float frame):g(U*H),pos(x),axis(y){
   age=(frame-13)/65.f;
   float impact=ease(73,111,frame);
   radius=.61f+.163f*age+.29f*impact;
   gain=ease(6,17,frame)*(.05f*ease(118,96,frame)+.95f*ease(103,68,frame));
   turb=.57f*age+.71f*impact;
   for(int b=0;b<H;b++)for(int a=0;a<U;a++){
     float u=(a-526.f)/115.f,v=b/115.f-radius;
     float m=noise(3.7f*u+2*age,5.1f*v),n=noise(9*u,9*v-4*age);
     u+=turb*(.045f*m+.009f*n);v+=turb*(.042f*noise(6*v,4*u+age)+.012f*n);
     float r=sqrtf(u*u+v*v);
     float roll=-(6.15f+2.6f*age)*expf(-sq(r/.363f));
     float w=u*sinf(roll)+v*cosf(roll);
     float warm=.48f*bell(r/.326f)+(.55f+.18f*cosf(34*w))*(1-.88f*ease(-.091f,.092f,w))*bell(r/.533f);
     float trail=v+.144f+.129f*sin(5*u+age*4.4f)+(.052f*n+.043f*m)*(1+turb);
     warm+=window(-3.9f,-1.f,-.56f,-.1f,u)*(.22f*bell(trail/.134f)+.043f*bell(trail/.025f));
     warm+=.16f*bell((u-.24f+v*.62f)/.24f)*bell((v+.3f)/.69f);
     warm+=.12f*bell((u-.514f+.73f*v*v+.5f*v)/.074f)*bell(v/.65f);
     warm+=.42f*bell((u+1.08f+age*.36f)/.13f)*bell((v+.22f)/.181f);
     g[b*U+a]=warm*ease(1.83f,1.71f,b/115.f);
   }
   for(int b=0;b<H;b++){
     int j=b*U;float prev=g[j];for(int a=0;a<U-1;a++){float c=g[j+a];g[j+a]=g[j+a+1]-prev;prev=c;}
   }
 }
 float sample(float u,float v){
   int i=int(u),j=int(v);if(i<0||i>=U-2||j<0||j>=H-1)return 0;
   float *p=&g[i+j*U];
   return mix(mix(*p,p[1],u-i),mix(p[U],p[U+1],u-i),v-j);
 }
 void expose(Lens &l,float mouth){
   if(control||gain<.001f)return;
   int w=l.w,h=l.h;Frame image=l.f;
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     V ray=l.ray(x,y),eye=l.cam.b.p;
     V d=ray/(-ray.z),p=eye+d*eye.z;
     float u=p.x-pos,v=p.y-axis;
     if(p.x<mouth-.78f||u>1.83f||u<-4.9f||abs(v)>2.03f)continue;
     float zend=eye.z+ray.z*l.depth[y*w+x],vort=0;
     float q=sin(10*v+u*6+age*2.8f);
     for(int k=0;k<103;k++){
        float z=1.56f-.0306f*k;
        if(z<zend)break;
        float a=u-z*d.x,b=v-z*d.y;
        float r=sqrtf(b*b+z*z);
        a+=turb*(.031f*q+.092f*z*b+.025f*z*(z-2*b));
        r+=turb*(.07f*b*z+.04f*q+.027f*z*z);
        if(r>=1.89f || a+pos<mouth-.079f)continue;
        vort+=sample(a*115+526,abs(r)*115);
     }
     float core=vort*gain*.62f;
     if(abs(core)<.0003f)continue;
     V through=image.bilerp(x+w*.003f*core,y-h*.0012f*core);
     float bright=ease(0,1.04f,core*1.37f),dark=ease(0,-1.14f,core*1.15f);
     float edge=ease(.12f,.63f,abs(core))*ease(1.31f,.54f,abs(core));
     V val=mix(through,rgb(0x030c26),dark*.9f);
     val=mix(val,rgb(0xfffdeb)*1.28f,bright*.91f);
     val+=V(.049f,.08f,.187f)*edge;
     l.f.at(x,y)=val;
   }
 }
};
void take(int f,int w,int h){
  Lens l(w,h); Press s;
  float t=f/143.f,move=ease(15,137,f),impact=ease(65,123,f);
  float mouth=-3.04f,axis=1.6f,king=1.53f;
  float x=mouth+(f-12)*.069f-.38f*ease(75,118,f);
  V at={-.8f+2.03f*move+1.47f*impact,1.26f-.62f*impact,0};
  l.view(at+V(7.56f-8.85f*move,2.19f+2.76f*impact,13.9f-3.28f*impact),at,8.9f-1.14f*move-2.65f*impact);
  l.light({-1,1.8,-.72},{0,0,0},13);
  diaphragm(s,f,mouth,axis);
  for(int j=0;j<8;j++)for(int i=0;i<8;i++){
    float xx=king+(i-4)*1.12f,zz=(j-4)*1.12f;
    s.box({xx,-.063f,zz},V(1.114,.126,1.114),Ink((i+j)%2?0x34414b:0xc9b397,BOARD));
  }
  s.box({.97,-.2,-.56},V(10.6f,.36f,10.4f),black);
  for(int j:{-2,2})for(int i=-3;i<=3;i++){
    if((j==-2&&i==-1)||(j==2&&(i==0||i==1||i==2))||(j==-2&&i==-3))continue;
    piece(s,{king+i*1.12f,0,j*1.12f},false,0);
  }
  for(int i:{-2,2,3})if(i!=-2)piece(s,{king+i*1.12f,0,-1.12f},false,0);
  float a=step(75,106,f);
  float angle=1.607f*(.296f*a+.704f*sq(a))-.21f*bell((f-111.3f)/3.2f)*ease(106,108,f)-.052f*bell((f-121.f)/3.55f);
  piece(s,{king,0,0},true,angle);
  // A large circular knife-edge plate and its brass indexing divisions behind the bench.
  V screen={-2.77f,1.1f,-5.85f};
  s.box(screen-Z*.18,V(48,20,.35),Ink(0xf3d6a2,SCREEN));
  for(float rad:{5.04f,5.29f,5.83f}){
    s.tor(screen,X,Y,rad,rad>5.2?.128f:.021f,rad<5.2?gun:gold,140,9);
  }
  s.ring(screen-Z*.032,X,Y,5.2,14,0,tau,.12,black,180);
  for(int i=0;i<240;i++){
    V a=xy(tau*i/240);s.beam(screen+a*5.01f,screen+a*(i%10==0?4.75f:i%5==0?4.86f:4.93f),.012,.012,gun,Z);
  }
  auto shader=[&](Sample a){
   V p=a.p,n=a.n,c=a.base,v=a.ref;
   if(a.m==SCREEN){
     float d=len2(p-screen);
     return mix(rgb(0xffddb4),rgb(0x66c2c6),sat(.01f+.036f*d))*(.98f+.026f*noise(p.x,p.y)+.014f*noise(11*p.x,12*p.y));
   }
   float side=sat(n.x),rim=pow4(1-a.nv);
   float occ=1-.57f*a.ao;
   float light=.28f+max(0.f,a.nl)*a.sh*.78f+.1f*sat(n.y)+.12f*sat(n.z);
   float bands=(window(-.92f,-.79f,-.52f,-.43f,v.x)+.5f*window(.62f,.68f,.81f,.85f,v.x))*ease(-.39f,.5f,v.y);
   float strip=bell((v.y-.4f)/.10f)*ease(.1f,-.5f,v.z);
   float gloss=pow16(pow4(sat(dot(v,l.sun.dir))))*a.sh;
   V shine=V(1,.84f,.63f)*(gloss+.53f*strip)+V(.46,.93,1.13)*(bands*.61f+.26f*rim);
   if(a.m==BOARD){
    float texture=noise(p.x*16,p.z*3)+.47f*noise(p.x*64,p.z*7);
    V col=c*(light+.043f*texture);
    float shade=bell((p.z)/.49f)*bell((p.x-king-.34f-1.28f*impact)/(1.55f*impact+.22f));
    return (col*occ+V(.17,.28,.29)*rim)*(.99f-.35f*shade);
   }
   if(a.m==RUBBER)return c*light+shine*.12f;
   if(a.m==BRASS||a.m==STEEL){
    float env=.14f+.55f*sat(v.y+.29f)+.36f*window(-.56f,-.41f,-.25f,-.16f,v.y)+.17f*sat(v.x);
    return (c*env+shine*mix(c,V(1),.43f)*1.7f)*occ;
   }
   return (c*light+shine*.72f+V(.52,.79,.98)*(rim*.26f+.17f*sat(v.y-.32f)))*occ;
  };
  l.shoot(s,shader,[](V v){return rgb(0x152836);});
  l.lensblur(l.cam.focus,27,.84f,6.1f);
  Vortex(x,axis,f).expose(l,mouth);
  l.f.halo(.074f,.79f);
  l.print(.54,.015,.9,1.05);
}
}
