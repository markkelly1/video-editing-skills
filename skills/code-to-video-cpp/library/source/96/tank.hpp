// Oval wave tank, reflective rim. Heights and impulses live in the same world as the duck.
#pragma once
namespace tank{
constexpr float A=3.78f,B=2.859f,C=2.473f,delta=.028f;
template<int Xn,int Yn> struct Field{
 static constexpr int Nx=Xn,Ny=Yn;
 float pitch;
 vector<float> val;
 Field(float dx=delta):pitch(dx),val(Nx*Ny){}
 float& at(int i,int j){return val[j*Nx+i];}
 float x(int i)const{return (i-Nx/2)*pitch;}
 float z(int j)const{return (j-Ny/2)*pitch;}
 float read(float x,float z)const{
   float u=clamp(x/pitch+Nx/2,0.f,Nx-1.01f),v=clamp(z/pitch+Ny/2,0.f,Ny-1.01f);
   int i=u,j=v;const float *t=val.data()+j*Nx+i;
   return mix(mix(*t,t[1],u-i),mix(t[Nx],t[Nx+1],u-i),v-j);
 }
};
using Wave=Field<282,216>;
using Floor=Field<564,432>;
struct Tank{
 Wave level,prior,gx,gz;
 Floor light{.5f*delta},tmp{.5f*delta};
 int frame=-1;
 float bob=0,pitch=0,speed=0,pitchSpeed=0;
 vector<int> dry;
 Tank(){
   for(int i=1;i<Wave::Nx-1;i++)for(int j=1;j<Wave::Ny-1;j++){
     if(sq(level.x(i)/A)+sq(level.z(j)/B)>1)dry.push_back(i+j*Wave::Nx);
   }
 }
 void simulate(int f){
  while(frame<f){
   frame++;
   for(int k=0;k<5;k++){
    auto *q=level.val.data(),*v=prior.val.data();
    // Simple Neumann boundary at each wet/dry interface.
    constexpr int n=Wave::Nx;
    for(int j=1;j<Wave::Ny-1;j++)for(int i=1;i<n-1;i++){
      int a=i+j*n;
      float lap=q[a-1]+q[a+1]+q[a-n]+q[a+n]-4*q[a];
      v[a]=q[a]+.9985f*(q[a]-v[a])+.42f*lap;
    }
    for(int a:dry){
      for(int d:{1,-1,n,-n})v[a+d]+=.42f*q[a+d];v[a]=0;
    }
    float t=frame+k*.2f;
    if(t>7&&t<40){
      float drive=-.0033f*(sinf((t-7)*.876f)+.62f*sinf((t-7)*1.67f))*window(7,8,23,40,t);
      for(int i=30;i<77;i++)for(int j=85;j<132;j++){
       v[i+j*n]+=drive*bell(sqrtf(sq(level.x(i)+C)+sq(level.z(j)))/.169f);
      }
    }
    if(t>98&&t<104){
      for(int j=122;j<142;j++)for(int i=175;i<198;i++)
        v[i+j*n]-=.00124f*sinf((t-98)*1.06f)*expf(-(sq(level.x(i)-1.267f)+sq(level.z(j)-.65f))/.012f);
    }
    prior.val.swap(level.val);
   }
   float surface=.5f*level.read(C,0)+.25f*(level.read(C-.17f,0)+level.read(C+.17f,0));
   float tilt=level.read(C+.17f,0)-level.read(C-.17f,0);
   speed=.785f*speed+.17f*(surface*1.53f-bob);bob+=speed;
   pitchSpeed=.85f*pitchSpeed+.115f*(tilt*7.9f-pitch)+.041f*max(0.f,surface)*4;
   pitch+=pitchSpeed;
  }
  for(int i=1;i<Wave::Nx-1;i++)for(int j=1;j<Wave::Ny-1;j++){
    gx.at(i,j)=(level.at(i+1,j)-level.at(i-1,j))/(2*delta);
    gz.at(i,j)=(level.at(i,j+1)-level.at(i,j-1))/(2*delta);
  }
 }
 void focus(){
   if(control)return;
   std::fill(light.val.begin(),light.val.end(),0);
   // Trace a dense sheet of parallel rays and conserve each packet of light on the diffuser.
   for(int j=0;j<Floor::Ny*2;j++)for(int i=0;i<Floor::Nx*2;i++){
     float x=(i-Floor::Nx)*delta*.25f,z=(j-Floor::Ny)*delta*.25f;
     float a=gx.read(x,z),b=gz.read(x,z);
     float d=.843f/sqrtf(1+.82f*(a*a+b*b));
     float u=(x+a*d)*2/delta+Floor::Nx/2,v=(z+b*d)*2/delta+Floor::Ny/2;
     int X=floorf(u),Y=floorf(v);u-=X;v-=Y;
     if(X<0||Y<0||X>=Floor::Nx-1||Y>=Floor::Ny-1)continue;
     light.at(X,Y)+=.25f*(1-u)*(1-v);light.at(X+1,Y)+=.25f*u*(1-v);
     light.at(X,Y+1)+=.25f*(1-u)*v;light.at(X+1,Y+1)+=.25f*u*v;
   }
   for(int j=1;j<Floor::Ny-1;j++)for(int i=1;i<Floor::Nx-1;i++)tmp.at(i,j)=(light.at(i-1,j)+2*light.at(i,j)+light.at(i+1,j))*.25f;
   for(int j=1;j<Floor::Ny-1;j++)for(int i=1;i<Floor::Nx-1;i++)light.at(i,j)=(tmp.at(i,j-1)+2*tmp.at(i,j)+tmp.at(i,j+1))*.25f;
 }
};
enum{PLATE,BASE,WATER,GLAZE,COPPER,RUBBER,EYE,DROPLET,HAT};
Ink copper(0xc77943,COPPER),brass(0xdfa147,COPPER),pool(0x38b9bb,WATER),jade(0x085762,GLAZE),porcelain(0xfff2c8,GLAZE),canary(0xffc810,RUBBER),lip(0xff6c17,RUBBER),milk(0xfff8da,HAT),dark(0x0b2a3a,HAT),pupil(0x0a101a,EYE);
void bird(Press&s,Basis b){
 auto P=[&](float x,float y,float z=0){return b.at(x,y,z);};
 auto round=[&](V p,V size,Ink ink,float a=0,int n=32){
   Basis k=b.roll(a);s.oval(b.at(p),k.x*size.x,k.y*size.y,k.z*size.z,ink,n,n*2/3);
 };
 // Full moulded body rises to a curled tail.
 s.patch(68,50,canary,[&](float u,float v){
   float x=cosf(v*pi),r=sinf(v*pi),up=pow4(sat(x));
   return P(.114f+x*.743f,.191f+.093f*x+.23f*up+r*.423f*cosf(tau*u),r*(.534f-.09f*x)*sinf(tau*u));
 },true);
 Basis head=b.shift({-.32,.743,0}).yaw(.112);
 s.oval(head.p,head.x*.468,head.y*.464,head.z*.462,canary,62,44);
 for(int j:{-1,1}){
   float k=j;
   // Flattened wing with three finger flutes in the same mould.
   round({.205f,.249f,k*.439f},V(.39,.222,.114),Ink(0xf8a907,RUBBER),.29f);
   for(int i=0;i<3;i++)round({.244f-.044f*i,.367f-.073f*i,k*(.484f+.032f*i)},V(.29f-.025f*i,.093f,.047f),canary,.265f+.09f*i,24);
   Basis eye=head.shift({-.26,.098,.351f*k}).yaw(-.61f*k);
   s.oval(eye.p,eye.x*.072,eye.y*.092,eye.z*.048,pupil,32,22);
   s.oval(eye.at(-.018,.031,.043*k),eye.x*.021,eye.y*.023,eye.z*.009,Ink(0xfffdec,EYE),18,10);
   s.oval(eye.at(.018,-.024,.043*k),eye.x*.009,eye.y*.011,eye.z*.007,Ink(0x9cdedf,EYE),14,8);
   V collar=P(-.265,.46);if(j>0)s.tor(collar,b.x,b.z,.344f,.032f,Ink(0xd23c1d,HAT),55,12);
 }
 s.patch(60,32,lip,[&](float u,float v){
    float x=cosf(v*pi),r=sinf(v*pi);
    return head.at(-.471f+.281f*x,-.092f+r*.095f*cosf(tau*u)+.032f*sq(x),r*.274f*sinf(tau*u));
 },true);
 s.oval(head.at(-.489,-.138),head.x*.262f,head.y*.033f,head.z*.264f,Ink(0x9e260f,RUBBER),48,26);
 s.oval(head.at(-.454,-.168),head.x*.261f,head.y*.067f,head.z*.277f,lip,48,26);
 for(int k:{-1,1})s.oval(head.at(-.57,.0,.08*k),head.x*.024f,head.y*.011f,head.z*.013f,Ink(0xc54114,RUBBER),16,9);
 // Raised crown, rolled white brim, navy band and a little cloth knot.
 Basis cap=head.shift({.075,.404,-.025}).roll(-.15f).pitch(-.19f);
 s.lathe(cap,milk,{{0,.05},{.016,.172},{.085,.202},{.12,.184},{.165,.128},{.189,.039},{.189,0}},58);
 s.lathe(cap,milk,{{-.021,.181},{-.021,.217},{-.002,.239},{.054,.242},{.081,.264},{.089,.26},{.091,.234},{.045,.191}},62);
 s.tor(cap.at(0,.073),cap.x,cap.z,.251,.009,dark,60);
 s.tor(cap.at(0,-.004),cap.x,cap.z,.228,.019,dark,60);
 s.oval(cap.at(0,.194),cap.x*.034,cap.y*.023,cap.z*.034,dark,22,13);
 for(int i=0;i<2;i++)s.cord(cap.at(.185,.029,0),cap.at(.351,.07,-.026+i*.059),cap.at(.367,-.091,-.04+i*.076),cap.at(.439,-.134+i*.077,-.051+i*.085),.032,.023,dark,18,8,cap.z);
}
void basin(Press&s,int f){
  // Keep the ceramic counter in short quads to preserve the depth
  // of the glazed tile through the final low-angle push.
  s.patch(28,26,Ink(0x073d47,BASE),[](float u,float v){
    return V(28*u-14,-.42f,13-26*v);
  });
  s.patch(150,1,pool,[](float t,float v){return V(cosf(t*tau)*(A+.02f)*v,0,sinf(t*tau)*(B+.02f)*v);},true);
  auto rim=[&](float d,float y,float r,Ink ink){
    s.patch(200,12,ink,[&](float t,float v){
      V p={A*cosf(t*tau),y,B*sinf(t*tau)},n=unit(V(B*cosf(t*tau),0,A*sinf(t*tau)));
      return p+n*(d+r*cosf(v*tau))+Y*r*sinf(v*tau);
    },true,true);
  };
  auto band=[&](float d,float h,float y,float thick,Ink ink){
    s.patch(200,1,ink,[&](float t,float v){return V(A*cosf(t*tau),y+thick*v,B*sinf(t*tau))+unit(V(B*cosf(t*tau),0,A*sinf(t*tau)))*(d+h*v);},true);
  };
  band(-.008,0,-.41,.53,porcelain);band(-.002,.314,.127,0,jade);band(.31,0,-.437,.56,copper);
  rim(.005,.117,.04,brass);rim(.04,.141,.014,porcelain);rim(.28,.123,.041,brass);rim(.304,.01,.026,jade);rim(.303,-.303,.054,brass);
  rim(.166,.124,.075,porcelain);
  for(int i=0;i<128;i++){
    float a=i*tau/128;V n=unit(V(B*cosf(a),0,A*sinf(a))),m=cross(Y,n);
    V p={A*cosf(a),0,B*sinf(a)};
    if(i%4==0){
      s.oval(p+n*.168+Y*.185,n*.063,Y*.037,m*.062,brass,12,9);
      s.oval(p+n*.168+Y*.209,n*.036,Y*.019,m*.036,jade,12,9);
    }else s.oval(p+n*.165+Y*.193,n*.058,Y*.018,m*.013,jade,9,6);
    s.rod(p+n*.314-Y*.068,p+n*.314-Y*.231,.021,brass,7);
  }
  float drop=.84f*ease(1,13,f)-.76f*ease(15,46,f)+.09f*ease(81,129,f);
  Basis head={{-C,.774f-drop,0}};
  s.lathe(head,copper,{{.003,0},{.003,.27},{.02,.298},{.142,.297},{.16,.269},{.175,.219},{.229,.209},{.24,.155},{.302,.144},{.371,.069},{4.5,.069},{4.51,0}},48);
  for(float y:{.04f,.153f,.218f,.401f,.5f,1.35f,1.41f})s.tor(head.at(0,y),X,Z,y<.16f?.295f:y<.24f?.209f:.071f,.017f,brass,48);
  s.lathe(head,jade,{{.534,.087},{.573,.117},{.67,.111},{.742,.078},{1.19,.075},{1.333,.121},{1.373,.089}},40);
  for(int i=0;i<68;i++){
    float a=tau*randf(i+153),t=(f-10-8*randf(i+183))/21.f,reach=.21f+.87f*randf(i+845);
    float h=.28f+.47f*randf(i+395);
    if(t<0||t>1)continue;
    V p=xz(a)*(.26f+reach*t)-X*C+Y*(4*h*t*(1-t));
    float r=.008f+.033f*randf(i+742);
    s.ball(p,V(r,r*(1+abs(t-.5f)),r),Ink(0xb6eafa,DROPLET),12,7);
  }
}
void take(int f,int w,int h){
 static Tank bath;
 bath.simulate(f);bath.focus();
 Lens l(w,h);Press s;basin(s,f);
 float move=ease(39,137,f),t=f/143.f;
 float pitch=clamp(bath.pitch,-.6f,.6f),bob=clamp(bath.bob,-.15f,.16f);
 float jolt=ease(86,99,f)*expf(-max(0,f-100)*.052f);
 float ang=pitch*.56f+.58f*jolt*cosf(.253f*(f-99));
 V pos={C-.145f+.074f*sinf(f*.048f),.023f+bob+.021f*sinf(f*.17f),.07f*sinf(f*.055f)};
 Basis b=Basis{pos}.yaw(.61f+.125f*sinf(.059f*f)).roll(ang).pitch(-.081f+.03f*sinf(.11f*f));
 bird(s,b);
 for(int i=0;i<44;i++){
   float u=(f-98-2.5f*randf(i+89))/(10.5f+6.f*randf(i+9));
   if(u<=0||u>=1)continue;
   float a=-.56f+3.92f*randf(i+527),d=.145f+u*(.14f+.23f*randf(i+106)),r=.009f+.018f*randf(i+46);
   V p=V(1.267f,4*u*(1-u)*(.143f+.171f*randf(i+397)),.65f)+xz(pi-a)*d;
   s.ball(p,V(r,r*(1+1.2f*abs(u-.5f)),r),Ink(0xbbe7ed,DROPLET),12,7);
 }
 V aim={2.31f*move,.27f+.176f*move,.0f};
 l.view(aim+V(-1.32f*move,8.724f-4.55f*move,6.61f-.24f*move),aim,9.43f-5.27f*move,-.113f+.131f*move);
 l.light({-.72f,1,-.19f},V(0,0,0),11);
 auto shader=[&](Sample a){
   V n=a.n,p=a.p,r=a.ref,c=a.base;
   float rim=pow4(1-a.nv),light=.52f+.44f*sat(a.nl+.083f)*a.sh+.135f*sat(n.y);
   float occ=1-.34f*a.ao;
   float sun=pow16(pow4(sat(dot(r,l.sun.dir))))*a.sh;
   float window=bell((r.x+.59f)/.125f)*ease(-.35f,.84f,r.y);
   float bar=bell((r.y-.41f)*12)*ease(0,.48f,r.x);
   V spec=V(1,.93,.71)*(sun+.36f*bar)+V(.7,.98,1.11)*(.52f*window+.38f*rim);
   if(a.m==WATER){
     float y=bath.level.read(p.x,p.z);p+=a.eye*(y/a.eye.y);
     float dx=bath.gx.read(p.x,p.z),dz=bath.gz.read(p.x,p.z);
     V q=b.inv(p);float dist=sqrtf(sq((q.x-.1f)/.69f)+sq(q.z/.462f));
     float meniscus=bell((dist-.945f)/.095f);
     V N=unit(V(-dx-.22f*meniscus*q.x,1,-dz-.32f*meniscus*q.z));
     V refl=reflect(-a.eye,N);
     float u=p.x-(a.eye.x+dx)*.126f,v=p.z-(a.eye.z+dz)*.126f;
     float caust=control?1:bath.light.read(u,v);
     float edge=sq(p.x/A)+sq(p.z/B);
     V base=mix(rgb(0x0f4755),rgb(0x00888b),.34f+.42f*ease(1.08f,.42f,edge));
     base+=V(.041f,.102f,.118f)*min(1.36f,caust);
     base+=V(1.16f,.456f,.127f)*(1-expf(-max(0.f,caust-.965f)*.68f));
     float dark=bell((p.x-pos.x-.28f)/.86f)*bell((p.z-pos.z-.09f)/.525f);
     base*=1-.55f*dark-.16f*(1-a.sh);
     base+=V(.3,.145,.036)*ease(.79f,1.f,edge);
     base+=V(.41f,.23f,.035f)*bell((q.x+.14f-refl.x*.31f)/.669f)*bell((q.z+.28f+refl.z*.48f)/.423f);
     base+=V(1,.997,.85)*(.38f*meniscus+.57f*pow16(pow8(sat(dot(refl,l.sun.dir))))+.08f*window);
     base+=V(.42,.92,1)*(.194f*bell((refl.x+.33f)*18)*ease(.37f,.73f,refl.y)+.031f*noise(u*9,v*9));
     return base;
   }
   if(a.m==BASE){
     float x=fract(p.x*.81f)+.0f,z=fract(p.z*.81f),r=sqrtf(sq(x-.5f)+sq(z-.5f));
     float rim=bell((r-.46f)/.019f)+bell((r-.405f)/.016f);
     float tile=abs(sinf(12*atan2f(z-.5f,x-.5f)))*ease(.46f,.32f,r)*ease(.076f,.29f,r);
     return (c+V(.08,.126,.134)*tile+V(.08,.16,.17)*rim+V(.21,.19,.14)*ease(.014f,0,min({x,1-x,z,1-z})))*light;
   }
   if(a.m==COPPER)return (c*(.27f+.49f*sat(r.y+.27f)+.27f*light+.44f*bell((r.y+.24f)*9))+spec*1.12f)*occ;
   if(a.m==RUBBER){
     V u=b.inv(p);
     float fleck=noise(u.x*92+u.z*36,u.y*98);
     return (c*(light+.019f*fleck)+V(.24,.098,0)*sat(-a.nl)+spec*.42f+V(.034,.11,.136)*sat(-n.y))*occ;
   }
   if(a.m==DROPLET)return c*.69f+spec+.173f;
   if(a.m==EYE)return c*.84f+spec*.73f;
   return c*light*occ+spec*(a.m==HAT?.31f:.74f);
 };
 l.shoot(s,shader,[](V v){return V(.03,.07,.12);});
 l.lensblur(l.cam.focus,15,.97,7);
 l.f.halo(.104,.72,.009f);
 l.print(.59,.009,.82,1.08);
}
}
