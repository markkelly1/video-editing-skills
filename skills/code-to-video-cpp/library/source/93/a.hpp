// The kinematic travelling wave has a straight, planted interval.
// Its integral makes a whole interval of skin motionless in the dune's frame.
namespace A {
constexpr float period=4.55f, body=8.65f, endRun=period*1.71f;
struct Wave {
 static constexpr int N=1024;
 V P[N+1],step,velocity;
 static float lift(float x){return .39f*ease(.119f,.51f,abs(x-roundf(x)));}
 static float bend(float x){return 1.16f*clamp(cosf(tau*x)*1.48f,-1.f,1.f);}
 static V tangent(float x){float a=bend(x);return {-cosf(a),0,sinf(a)};}
 Wave(){
  velocity=tangent(0);
  for(int i=1;i<=N;i++){
    float dy=lift(float(i)/N)-lift(float(i-1)/N);
    P[i]=P[i-1]+Y*dy+tangent((i-.5f)/N)*sqrtf(sq(period/N)-dy*dy);
  }step=P[N];
 }
 V q(float s)const{
   int n=floorf(s/period);float f=sat(s/period-n)*N;int i=min(N-1,int(f));
   return step*n+mix(P[i],P[i+1],f-i);
 }
 V at(float s,float u)const{return q(s-u)+velocity*u;}
};
float sand(float x,float z){
 float a=noise(x*.84f,z*.74f),b=noise(x*2.12f,z*1.28f);
 float u=11*x-8.3f*z+1.41f*a+.53f*b;
 return .035f*z-.032f*x+.048f*a+.009f*b+(.013f+.006f*b)*(sinf(u)+.34f*sinf(2*u+.47f));
}
float radius(float s){return (.158f+.036f*ease(.1f,2,s)-.068f*ease(5.f,8.2f,s))*(1-.96f*ease(7.5f,body+.02f,s));}
struct Bed {
 static constexpr int W=960,H=888;
 static constexpr float scale=60;
 V origin;
 vector<V> heights; // height, local compression, ambient occlusion
 Bed(V target):origin(target-V(W*.5f/scale,0,H*.5f/scale)),heights(W*H){}
 V at(V p)const{
  float x=clamp((p.x-origin.x)*scale,.0f,W-1.01f),z=clamp((p.z-origin.z)*scale,.0f,H-1.01f);
  auto a=&heights[(int)z*W+int(x)];
  return mix(mix(a[0],a[1],fract(x)),mix(a[W],a[W+1],fract(x)),fract(z));
 }
 void imprint(const Wave&w,float u,float t){
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    V p=origin+V(i/scale,0,j/scale);heights[i+j*W]={sand(p.x,p.z),0,0};
  }
  for(int n=-2;n<=3;n++){
    float limit=min(body,n*period+u+.124f*period);
    if(limit<=0)continue;
    V a=w.step*n-w.velocity*(n*period),b=a+w.velocity*limit;
    int x0=clamp(int((b.x-origin.x-.37f)*scale),0,W-1),x1=clamp(int((a.x-origin.x+.37f)*scale)+1,0,W-1);
    int z0=clamp(int((a.z-origin.z-.37f)*scale),0,H-1),z1=clamp(int((b.z-origin.z+.37f)*scale)+1,0,H-1);
    for(int j=z0;j<=z1;j++)for(int i=x0;i<=x1;i++){
      V p=origin+V(i/scale,0,j/scale);p.y=a.y;
      float s=clamp(dot(w.velocity,p-a),0.f,limit),age=u+n*period-s;
      float speck=noise(42*p.x,38*p.z),wind=(.91f+.19f*noise(1.3f*p.x,1.7f*p.z)+.04f*speck);
      float years=max(0.f,age-.14f*period)*.18f+3.8f*ease(.65f,1.06f,t)*ease(.45f,1.f,age);
      float rest=control?0:1-expf(-years*wind*1.06f),retain=(1-rest)*ease(-.124f*period,-.06f*period,age);
      V q=p-a-w.velocity*s;
      float d=len(q)/max(.085f,radius(s))+.036f*speck;
      float side=dot(q,V(w.velocity.z,0,-w.velocity.x));
      float hollow=ease(1.01f+.15f*rest,.53f-.42f*rest,d),rim=gauss((d-1.08f)/(.22f+.3f*rest));
      V &v=heights[j*W+i];v.x+=retain*(rim*(.032f+side*.084f)*(1+.22f*speck)-hollow*.075f);
      v.y=retain*(hollow+.32f*rim);
    }
  }
  for(float s=0;s<body;s+=.041f){
    V p=w.at(s,u);float r=radius(s),k=1/(r*r+.002f),fade=1/(1+sq(5*p.y));
    for(int j=max(0,int((p.z-origin.z-.39f)*scale));j<min(H,int((p.z-origin.z+.39f)*scale));j++)
     for(int i=max(0,int((p.x-origin.x-.39f)*scale));i<min(W,int((p.x-origin.x+.39f)*scale));i++){
       float d=(sq(origin.x+i/scale-p.x)+sq(origin.z+j/scale-p.z))*k;
       float &v=heights[j*W+i].z;v=max(v,ease(4,.1f,d)*fade);
     }
  }
 }
};
struct Asp{
 const Wave &w;float u,t;
 V centre(float s)const{
   V p=w.at(s,u);float r=radius(s);p.y+=sand(p.x,p.z)+r*.78f-min(r*.49f,.055f)*ease(.12f,0,p.y);
   p.y+=.10f*ease(1.f,.04f,s)+ease(.60f,.77f,t)*.095f*ease(1.08f,0,s);
   return p;
 }
 Basis bone(float s)const{return frame(centre(s),centre(s-.042f)-centre(s+.042f));}
 void skin(Scene &sc){
  constexpr int N=170,M=22;
  auto shell=[&](float s,float a,float gain=1.f){
    Basis b=bone(s);float r=radius(s)*gain;
    return b.at(0,r*.86f*max(-.88f,cosf(a)),r*sinf(a)*(1-.10f*cosf(a)));
  };
  mesh(sc,40,255,[&](float u,float v){return shell(body*v,tau*u);},[&](float x,float){return Ink((x>.32&&x<.68)?0xc29363:0x452227,1);});
  // Staggered, bevelled keeled scales. The saddle follows the scale index.
  for(int j=-7;j<=7;j++)for(int i=0;i<N;i++){
    float s=(i+.5f*(j&1))*body/N,a=j*tau/M,h=body/N*.62f,k=tau/M*.61f;
    float stone=randf(i,j),g=abs(j),pattern=s*1.55f+.041f*g;
    float blotch=abs(fract(pattern+.025f*signedf(i,j))-.5f)+.011f*g;
    V c=rgb(0xe2b56b);
    if(blotch<.235f&&g<4)c=rgb(blotch<.125f?0x8f3926:0x47222b);
    else if((g<4&&blotch<.30f)||g==4)c=rgb(0xffe4ac);
    else if(g>=5&&g<=6&&fract(pattern+.33f+stone*.06f)<.42f)c=rgb(0x562831);
    c*=.80f+.31f*stone;
    V p=shell(s,a,1.075f),l=shell(s-h,a,1.034f),r=shell(s+h,a,1.015f),d=shell(s,a-k,1.009f),e=shell(s,a+k,1.009f);
    sc.tri(p,l,d,Ink(c,1));sc.tri(p,d,r,Ink(c*.95f,1));sc.tri(p,r,e,Ink(c*.98f,1));sc.tri(p,e,l,Ink(c,1));
  }
 }
 void head(Scene& sc){
  Basis neck=bone(0);V v=unit(mix(neck.x,V(.9,.01,.44),.57f+.13f*ease(.60f,.82f,t)));
  Basis b=frame(neck.p-v*.068f,v).yaw(-.15f*ease(.65f,.79f,t)+.037f*sinf(t*32));
  auto section=[](float q){return spline({{-.07,.052,.026},{.035,.148,.158},{.19,.197,.249},{.31,.182,.249},{.465,.151,.174},{.61,.129,.123},{.664,.071,.087},{.678,.008,.004}},q);};
  auto skinAt=[&](float a,float q,float grow=1.f){
    V r=section(q);float y=powSign(cosf(a),.77f),z=powSign(sinf(a),.82f);
    return b.at(r.x,r.y*y*grow-.03f*q,r.z*z*(1-.07f*y)*grow);
  };
  mesh(sc,54,54,[&](float a,float q){return skinAt(tau*a,q);},[&](float a,float q){
    float f=cosf(a*tau);V c=rgb(0xd19046);
    if(f<-.34f)c=rgb(0xffe1a1);
    if(f>-.19f&&f<.33f&&q<.67f)c=rgb(0x3a1c25);
    if(f>.33f&&f<.48f)c=rgb(0xffdf97);
    if(f>.78f&&q<.53f&&abs(f-.90f)<.06f)c=rgb(0x602e20);
    return Ink(c*(.88f+.2f*randf(int(a*18),int(q*28))),1);
  });
  for(int j=-6;j<=6;j++)for(int i=0;i<18;i++){
    float q=.19f+(i+.5f*(j&1))*.037f,a=.175f*j,k=.10f,h=.024f;
    V colour=mix(rgb(0x8d431e),rgb(0xe49b49),.5f+.5f*randf(i,j));
    if(cosf(a)>.78f&&q<.53f&&abs(cosf(a)-.90f)<.06f)colour=rgb(0x592419);
    V p=skinAt(a,q,1.039f),l=skinAt(a,q-h,1.009f),r=skinAt(a,q+h,1.009f),d=skinAt(a-k,q,1.008f),e=skinAt(a+k,q,1.008f);
    sc.tri(p,l,d,Ink(colour,1));sc.tri(p,d,r,Ink(colour*.92f,1));sc.tri(p,r,e,Ink(colour*.96f,1));sc.tri(p,e,l,Ink(colour,1));
  }
  for(int side:{-1,1}){
    float k=side;
    tube(sc,32,6,[&](float v){return skinAt(k*(2.01f-.19f*v),.22f+.775f*v,1.016f);},[&](float v){return V(.009f+.004f*sinf(v*pi));},0x240f1c);
    Basis eye=b.shift({.424,.052,k*.187f}).yaw(k*.46f).pitch(-k*.29f);
    ell(sc,eye,O,{.082,.079,.06},0x2c1621,26);
    ell(sc,eye,{0,0,k*.014f},{.072,.068,.059},Ink(0xffb044,2),28);
    ell(sc,eye,{0,0,k*.063f},{.016,.061,.013},0x160f18,18);
    ell(sc,eye,{.017f,.034f,k*.064f},.011f,Ink(0xffffff,3),12);
    twig(sc,b.at(.313,.104,k*.175f),b.at(.447,.168,k*.204f),b.at(.502,.085,k*.163f),.044,.023,Ink(0xe6ac57,1),12,11);
    twig(sc,b.at(.436,.106,k*.155f),b.at(.406,.208,k*.174f),b.at(.364,.283,k*.188f),.048,.002,Ink(0x7a4021,1),7,11);
    ell(sc,b,{.579f,.033f,k*.130f},{.024,.015,.011},0x301520,12);
  }
  float z=fract(4.6f*t+.20f);
  float f=sinf(pi*sat(z/.60f));if(f<.01f)return;
  V start=b.at(.646,-.055f,0),tip=b.at(.67f+f*.35f,-.068f+f*.048f*sinf(103*t),.037f*f*sinf(t*63));
  twig(sc,start,mix(start,tip,.46f)-Y*.034f,tip,.012,.007,0x7a1233);
  for(int k:{-1,1})twig(sc,tip,tip+.077f*f*b.x,tip+f*(.15f*b.x+b.z*(k*.044f)-Y*.042f),.008f,.001f,0xa62842,5,5);
 }
};
void wood(Scene&s,V p,int seed,int order,float radius,V dir){
 V pts[30];int n=order*6+3;
 for(int j=0;j<=n;j++){
  float x=float(j)/n;V v=dir*x;
  v+=V(.14f*sinf(7*x),.32f*sinf(3.6f*x),.20f*sinf(4.1f*x))*len(dir)*.48f;
  pts[j]=p+v+V(signedf(j,seed),signedf(j+31,seed),signedf(j+63,seed))*(j?radius*.15f:0);
 }
 mesh(s,21,n,[&](float f,float t){int j=int(n*t+.5f);V d=unit(pts[min(n,j+1)]-pts[max(0,j-1)]);Basis a=frame(pts[j],d,X);
   float ang=f*tau+1.7f*t,r=radius*(1-.88f*t)*(.88f+.18f*noise(f*18,seed+t*5));
   return a.at(0,r*cosf(ang),r*sinf(ang));},
   [&](float f,float t){return Ink(mix(rgb(0x351b27),rgb(0x926342),.48f+.37f*noise(f*18,seed+t*4)),4);});
 if(order>0)for(int k=0;k<3;k++){
   V d=rotate(dir,Y,(k-1.35f)*1.22f+signedf(k,seed)*.26f)*(.23f+.27f*randf(k,seed));
   d.y+=signedf(k+7,seed)*radius*1.8f;
   wood(s,pts[int((.31f+.21f*k)*n)],seed*4+k,order-1,radius*.44f,d);
 }
}
Frame shoot(int w,int h,float t,int){
 Wave wave;float stop=.72f,m=.59f;
 float f=t<m?t:t<stop?m+(t-m)*(1-.5f*(t-m)/(stop-m)):.5f*(m+stop);
 float u=mix(.2f,endRun,f/(.5f*(m+stop)));
 Asp asp{wave,u,t};V head=asp.centre(0),finalHead=Asp{wave,endRun,1}.centre(0);
 V target=(wave.velocity-wave.step/period)*u-V(1.58,0,.58)+V(.12f,0,.12f)*sinf(t*3.9f);
 target+=V(.13,0,.94)*ease(.48f,.75f,t);
 target.y=sand(target.x,target.z)+.06f;
 Camera cam;cam.look(target+V(2.16f-.66f*t,6.35f-.52f*t,5.05f+.44f*t),target,55-1.2f*ease(.63f,1.f,t),-.08f+.16f*t);
 Scene sc;asp.skin(sc);asp.head(sc);
 V root=finalHead+V(.57,.02,.46);root.y=sand(root.x,root.z)-.095f;
 wood(sc,root+V(2.14,0,-1.72),7,3,.36f,V(-2.51,.08,2.73));
 wood(sc,root+V(1.8,0,-1.73),21,2,.25f,V(.34,.22,3.42));
 for(int i=0;i<320;i++){
   V p=V(-6+13*randf(i,13),0,-3+14*randf(i,15));p.y=sand(p.x,p.z)-.015f;
   float r=.012f+.072f*fourth(randf(i,17));
   sc.ball(p,V(r*1.2f,r*.62f,r*.9f),Ink(mix(rgb(0xa86643),rgb(0xfbb780),randf(i,18)),4),6,4,false);
 }
 Bed bed(target);bed.imprint(wave,u,t);
 for(int i=0;i<620;i++){
   float k=fract(t*4+randf(i,131)),j=randf(i,73)*body;
   V p=wave.at(j,u-.25f*k);if(p.y>.09f)continue;
   float side=signedf(i,32);p.x+=copysignf(.15f+.28f*k,side);p.z+=.15f*k;
   p.y=sand(p.x,p.z)+.46f*k*(1-k)*randf(i,41)-.1f*ease(.68f,.79f,t);
   float r=.003f+.008f*randf(i,49);
   sc.tri(p-X*r,p+Y*r,p+X*r,Ink(0xffcd75,4));
 }
 Negative film(w,h,2);
 Sun sun={unit(V(-.93,.36,-.47)),target,11.6f,1690,.003f};
 Raster r(w*2,h*2);r.draw(sc,cam,sun);V sunv=sun.dir;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  V v=raydir(r,2*x+.5f,2*y+.5f);
  v+=.5f*(cam.b.x-cam.b.y)/r.focal;
  float d=(target.y-cam.b.p.y)/v.y;
  V p=cam.b.p+v*d;
  for(int k=0;k<4;k++){d=(bed.at(p).x-cam.b.p.y)/v.y;p=cam.b.p+v*d;}
  V h0=bed.at(p);float g=1.f/Bed::scale;
  V n=unit(V(bed.at(p-X*g).x-bed.at(p+X*g).x,2*g,bed.at(p-Z*g).x-bed.at(p+Z*g).x));
  float sparkle=noise(p.x*83,p.z*83)*.7f+.3f*noise(p.x*151+5,p.z*151),nd=dot(n,sunv);
  float shade=r.shadow(p+n*.004f,.002f),key=sqrtf(sat(nd*2.43f))*shade;
  V cool=mix(rgb(0x634157),rgb(0x87606c),.5f+.5f*n.y);
  V bright=mix(rgb(0xd67b3d),rgb(0xffce82),sat(.53f+.36f*noise(p.x*.4f,p.z*.52f)+.75f*(nd-.22f)));
  V sandCol=mix(cool,bright,key)*(.97f-.49f*h0.y-.55f*h0.z+.095f*sparkle)+V(.15f*ease(.57f,.95f,sparkle)*key);
  if(len2(p-head)<1.6f){
    float ao=len2(p-proj(p,head,head+V(.32,.0,.49)));
    sandCol*=1-.55f*expf(-ao*7);
  }
  float near=d;V acc;
  for(int j=0;j<2;j++)for(int i=0;i<2;i++){
    int l=(2*y+j)*r.w+2*x+i;
    if(r.ids[l]<0||r.z[l]*d<1){acc+=sandCol;continue;}
    float depth=1.f/r.z[l];near=min(near,depth);
    const auto &f=sc.tris[r.ids[l]];Ink ink=f.ink;V dir=raydir(r,x*2+i,y*2+j);
    V normal=unit(r.normal[l]);if(dot(dir,normal)>0)normal=-normal;
    V q=cam.b.p+dir*depth;float light=r.shadow(q+normal*.006f);
    float s=dot(normal,sunv),fr=1+dot(normal,unit(dir));
    V c=ink.color*(V(.42,.31,.41)+V(.34,.37,.4)*sat(normal.y)+V(.57,.51,.38)*light*sat(.19f+.93f*s));
    float sp=shine(dot(normal,unit(sunv-unit(dir))));
    if(ink.mat==1)c+=V(1,.76,.45)*(.24f*sp*light+.08f*sq(fr));
    if(ink.mat==2)c+=V(1,.86,.59)*(.33f+.62f*sp);
    if(ink.mat==3)c=V(1.7);
    if(ink.mat==4)c*=1+.24f*fractal((q.x+q.z)*22,q.y*62,3);
    acc+=c*(1-.30f*r.contact(l,depth,.16f));
  }
  film.f.at(x,y)=acc*.25f;film.depth[x+y*w]=near;
 }
 film.focus(cam.focus,14,.08f);return film.print(.11f,.084f);
}
}
