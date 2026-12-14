#pragma once
struct Pews {
 Lens& s;
 Sister l,r;
 float f,shift;
 V axis,amber;
 bool raw=getenv("RAW");
 Pews(Lens& s):s(s),l(s,true),r(s,false),f(s.f){}
 float beam(V p){
   V v=s.light.f.inverse(p);
   float k=780/-v.z,u=v.x*k,w=v.y*k;
   float house=S(1,24,u);
   float slot=w-.22f*u-shift;
   float band=S(57,34,abs(slot));
   return .021f+.979f*max(house,band);
 }
 V ocular(const Sister& actor,Surface a,V dir,float sh,float light,float occ,Sister::Eye e){
    auto& A=actor.look[a.u>0];
    float x=(a.u-A.x)/(6.03f*sqrt(pos(1-.49f*sq(A.dir.x)))),y=(a.v-A.y)/6.11f;
    float radius=sqrt(sq(x)+sq(y)),theta=atan2f(y,x);
    float fibre=.08f*sn(56*theta+1.36f*sn(23*theta+4*radius))+.14f*fnoise(theta*26,6*radius)+.09f*fnoise(theta*14,radius*5);
    V pigment=actor.iris*(1.12f-.37f*y+fibre);
    pigment=mix(pigment,rgb(0x985629),g(radius,.56f,.096f)*.52f);
    pigment=mix(pigment,rgb(0x1d1415),S(.79f,1.02f,radius));
    pigment=mix(pigment,rgb(0x0b0707),S(.46f,.398f,radius));
    V sclera=mix(rgb(0xc4b7ab),rgb(0x975146),S(.44f,.97f,abs(e.t)));
    float veins=S(.71f,.945f,fnoise(a.v*3.7f+.44f*sn(a.u*.98f),a.u*.74f))*S(.17f,.77f,abs(e.t));
    sclera=mix(sclera,rgb(0xb26258),veins*.32f);
    V base=mix(pigment,sclera,S(.87f,1.109f,radius));
    float margin=e.top-a.v;
    float caruncle=S(-.57f,-.89f,e.t+.062f*(a.v-e.bot));
    base=mix(base,rgb(0x8c4b40),caruncle);
    float shade=(.16f+.84f*S(-.49f,5.67f,margin))*(1-.64f*sq(e.t))*(.39f+.61f*S(-.47f,2.14f,a.v-e.bot));
    float wet=g(a.v,e.bot+.16f,.091f)*.31f*S(-.6f,.47f,e.t);
    V n=actor.skull.dir(unit(V((a.u-A.cx)*.064f,(a.v-A.cy)*.074f,1.f)+A.dir*.1f));
    float nv=sat(dot(a.view,n));
    float diffuse=pos(.38f+.61f*dot(n,dir))*(.67f+.31f*nv);
    V c=albedo(base)*shade*(s.sky*1.32f*occ+s.key*(light*(.087f+.56f*sh)*diffuse));
    if(s.control)c+=albedo(base)*shade*V(1,.86f,.72f);
    // A curved tear film reflects the exposed slit and a narrow cool aisle.
    V refl=reflect(a.view,n);
    float glint=p64(p8(sat(dot(refl,dir))));
    float second=p64(p16(sat(dot(refl,unit(dir+V(.21f,-.31f,.05f))))));
    float transom=p64(sat(dot(refl,unit(V(-.34f,.64f,.78f)))));
    c+=V(.12f,.19f,.27f)*(.014f+transom*.36f+.18f*high(1-nv));
    c+=s.key*(.16f+.84f*light)*((glint*.31f+second*.13f)*(.46f+.54f*sh)+wet*sq(nv)*.28f+.02f*pos(refl.y));
    float box=g(x,.31f-.18f*A.dir.x,.078f)*g(y,.154f-.16f*A.dir.y,.071f);
    float spark=g(x,.49f-.18f*A.dir.x,.049f)*g(y,.012f-.16f*A.dir.y,.046f);
    c+=V(1.18f,1.03f,.89f)*(box*1.47f+spark*.77f)*(.061f+.937f*light)*S(.01f,.82f,margin);
    c+=V(.01f,.012f,.015f)*g(y,.14f,.12f)*g(x,.24f,.4f)*(.51f+.49f*light);
    return c;
 }
 V develop(Surface a,int i,int j){
   V p=a.p,n=a.n,v=a.view,dir=unit(s.light.f.p-p);
   if(a.mat==LAMP)return albedo(a.c)*3;
   if(a.mat==WALL)return albedo(a.c);
   bool face=a.mat==FACE||a.mat==SKIN;
   bool flesh=face||a.mat==SKIN2;
   bool fibre=a.mat==FIBRE||a.mat==LASH||a.mat==THREAD;
   float nd=dot(n,dir),nv=sat(dot(n,v)),lit=beam(p),sh=s.visible(p,n,nd);
   float occ=s.obscurance(p,n,i,j);
   V key=s.key*lit*(.77f+.23f*g(p.y,4,132));
   V half=unit(v+dir);
   float x=a.u,y=a.v,k=abs(x);
   float rough=.034f,wrap=.09f;
   float f1=fnoise(x*2.1f,y*2.12f),f2=fnoise(x*1.18f+132,y*1.21f);
   V sheen;
   if(fibre){
     float glint=p32(sat(1-sq(dot(n,half))))*.067f;
     float edge=sq(sat(1-sq(dot(n,unit(v+s.rimDir)))));
     float strength=a.mat==FIBRE?1:.21f;
     return albedo(a.c)*(s.sky*occ+key*((.39f+.24f*(1-abs(nd)))*sh)+s.rim*edge*.5f)+
       (key*(sh*glint)+.025f*s.rim*edge)*strength;
   }
   if(flesh){
     float fine=fnoise(x*4.33f,y*4.25f);
     float pores=.033f*f1-.026f*fine-.047f*S(.41f,.8f,f2);
     float field=fbm(.12f*x,.12f*y);
     float spot=fbm(.57f*x+1.5f,.59f*y);
     a.c*=1+pores+.026f*field+.023f*spot;
     a.c=a.c*V(1+.013f*field,1+.028f*spot,1+.023f*spot);
     n=unit(n+V(f1,f2,fine)*.076f);
     wrap=.25f;
     if(face&&y<144){
       auto& A=a.mat==FACE?l:r;
       float mark=1;
       float freckles=S(.39f,.96f,spot)*S(.1f,.43f,field)*g(k,31,27)*g(y,-19,18);
       mark-=freckles*(A.younger?.32f:.13f);
       if(A.younger)mark-=.48f*g(x,-39,.91f)*g(y,-32,1.05f);
       else mark-=.49f*g(x,33,.98f)*g(y,-47,1.16f);
       a.c*=mark;
       if(k<19&&abs(y-A.noseY())<9){
         float hole=A.nostril(x,y);
         a.c=mix(rgb(0x37100c),a.c,S(.16f,1.47f,hole));
         rough*=S(0,.94f,hole);
       }
       if(k<37&&abs(y-A.mid)<19){
         auto M=A.lips(x);
         float rel=y-M.line,thick=rel>0?M.up:M.dn,h=abs(rel)-M.gap;
         float m=S(1.26f,-.68f,h-thick+.19f*f1+.18f*spot)*S(1.08f,.9f,abs(M.u));
         V lip=A.lip*(rel>0?.92f:1.08f);
         lip*=.93f+.09f*spot+.053f*fnoise(x*2.9f,.62f*y)+.11f*g(h,thick*.62f,2.3f);
         a.c=mix(a.c,lip,m*.87f);
         float cleft=S(.83f,-.08f,h)*S(1.07f,.897f,abs(M.u));
         a.c=mix(a.c,rgb(0x280908),cleft);
         rough=mix(rough,rel>0?.07f:.16f,m)*(1-.89f*cleft);
       }
       if(k>9&&k<56&&y>-19&&y<29){
          auto e=A.edges(x);
          if(abs(e.t)<1&&y<e.top&&y>e.bot)return ocular(A,a,dir,sh,lit,occ,e);
          float liner=g(y,e.top+.23f,.8f)*g(e.t,0,.97f);
          float fold=e.top+2.41f+1.29f*e.h+3.61f*(1-A.look[x>0].aperture)*e.h;
          a.c*=1-.56f*liner-.36f*g(y,fold,1.01f)*g(e.t,0,.86f);
          a.c=mix(a.c,A.flush,.28f*g(y,e.bot-.57f,1.23f)*g(e.t,0,.94f));
          a.c*=1-.115f*g(y,e.bot-3.44f-.65f*e.h,1.28f)*g(e.t,.16f,.97f);
          a.c*=1-.081f*g(y,-9+.019f*sq(k-A.ex)+1.35f*A.joy,1.97f)*g(e.t,-.1f,1.28f);
       }
       if(k<52&&k>12&&y>9&&y<34){
          float u=(k-13.56f)/40.f;
          float line=19.1f+1.13f*(1-A.age)+A.look[x>0].br*(1.37f-.84f*u)+5.17f*sn(2.83f*u)-4.1f*S(.6f,1,u);
          float m=g(y,line,2.37f+1.07f*S(.78f,.26f,u))*S(0,.1f,u)*S(1,.77f,u);
          a.c=mix(a.c,A.hair,.69f*m);
       }
       rough+=.094f*g(k,0,21)*g(y,-17,27);
     }
   }
   if(a.mat==CREAM){
      V q=l.skull.inverse(p);auto m=l.lips(q.x);
      float margin=m.line+m.gap-q.y;
      return albedo(a.c)*(V(.087f,.069f,.057f)+key*(.148f+.11f*sh))*(.39f+.61f*S(-.3f,1.43f,margin))*S(23,6,y);
   }
   if(a.mat==ROUGE)return albedo(a.c)*(.062f+.4f*sh*lit);
   if(a.mat==TEAR){
      V inner=albedo(a.c)*(s.sky+key*(.097f+.59f*sh*sat(nd)));
      return inner+s.key*(g(x,.67f,.135f)*g(y,.23f,.14f)*(.032f+.49f*sh*lit));
   }
   if(a.mat==HAIR){rough=.021f;a.c*=.93f+.18f*fnoise(x*3,y*.077f);}
   if(a.mat==CLOTH||a.mat==SILK){
    rough=a.mat==CLOTH?.009f:.071f;
    a.c*=1+.127f*f1+.14f*f2;
    sheen=albedo(a.c)*(.24f*high(1-nv)+.012f);
   }
   if(a.mat==METAL||a.mat==PEARL){
     V d=reflect(v,n);
     rough=.82f;
     sheen=albedo(a.c)*(.036f+.17f*high(1-nv))+
       V(.84f,.94f,1.11f)*(.24f*p16(sat(dot(d,unit(V(-.68f,.48f,.31f))))))+
       V(1.06f,.7f,.43f)*(2.3f*p32(sat(dot(d,unit(V(.22f,.52f,.49f))))))*lit;
     if(a.mat==METAL)a.c=rgb(0x916536);
   }
   float nl=sat((dot(n,dir)+wrap)/(1+wrap)),blinn=sat(dot(n,half));
   float spec=mix(p16(blinn),p64(blinn),.73f);
   if(flesh)spec+=.46f*p8(blinn)+.41f*p64(sq(blinn));
   V rim=s.rim*sq(sat(dot(n,s.rimDir)))*occ;
   V fill=mix(s.bounce,s.sky,sat(.5f+.5f*n.y))*sq(occ);
   if(s.control)fill+=V(1.46f,1.14f,.97f)*(.72f+.29f*nv)*occ;
   V sub=flesh?V(.083f,.021f,.008f)*lit*sat(nd+.41f)*(1-sh):V();
   V res=albedo(a.c)*(fill+key*(sh*nl*(.6f+.4f*occ))+rim+sub)+key*(sh*spec*rough*(1+.7f*high(1-nv)))+rim*(.025f+.29f*high(1-nv))+sheen;
   return res;
 }
 // Three radii per wavelength, always stop at a genuine surface boundary.
 void diffuse(){
   int w=s.w,h=s.h;
   vector<V> orig=s.color,spread=s.color,temp(w*h);
   vector<int> mat(w*h,-1);vector<float> dep(w*h);
   for(int y=0;y<h;++y)for(int x=0;x<w;++x){
     int i=y*w+x,j=(y*s.ss)*s.W+x*s.ss;
     if(s.hits[j].t<0)continue;
     int material=s.tri[s.hits[j].t].mat;
     if(material==FACE||material==SKIN||material==SKIN2)mat[i]=material;
     if(material==FACE||material==SKIN){
       auto a=s.surface(s.hits[j]);auto& A=material==FACE?l:r;
       if(abs(a.v)<13&&abs(abs(a.u)-A.ex)<15){
         auto e=A.edges(a.u);if(a.v<e.top&&a.v>e.bot)mat[i]=-1;
       }
     }
     dep[i]=s.z[i]>0?1/s.z[i]:0;
   }
   auto scatter=[&](int stride,int count,int radius){
     float gate=1/(3.f+radius*1.76f);
     for(int i=0;i<w*h;i++)if(mat[i]>=0){
       V sum=spread[i];float wt=1;
       int x=stride==1?i%count:i/stride;
       for(int k=-radius;k<=radius;k++)if(k&&x+k>=0&&x+k<count){
         int j=i+stride*k;if(mat[i]!=mat[j])continue;
         float m=pos(1-abs(dep[i]-dep[j])*gate)*pos(1-sq(k/(radius+.48f)));
         sum+=spread[j]*m;wt+=m;
       }
       temp[i]=sum/wt;
     }
     spread.swap(temp);
   };
   for(int k=0;k<3;++k){
     int radius=max(1,int((k==0?1.4f:k==1?3.4f:7.5f)*w/1024+.3f));
     scatter(1,w,radius);scatter(w,h,radius);
     V amount=k==0?V(.24f,.22f,.19f):k==1?V(.236f,.095f,.065f):V(.153f,.038f,.026f);
     for(int i=0;i<w*h;i++)if(mat[i]>=0)s.color[i]+=(spread[i]-orig[i])*amount;
   }
 }
 // A mild emulsion shoulder to take the digital edge off hairs against skin.
 void soften(){
   auto c=s.color;int w=s.w,h=s.h;
   for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){
     int i=y*w+x;V cross=(c[i-1]+c[i+1]+c[i+w]+c[i-w])*.25f;
     V corners=(c[i-w-1]+c[i-w+1]+c[i+w-1]+c[i+w+1])*.25f;
     s.color[i]=.716f*c[i]+.228f*cross+.056f*corners;
   }
 }
 void setting(){
   s.block({0,0,-478},{850,466,16},rgb(0x131b2e),WALL);
   for(int j=-4;j<6;++j)s.egg(V(-351+4*sn(j*.96f),j*80.f,-365),V(13.5f,11.5f,12),rgb(0x90441e),LAMP);
   for(int j=-6;j<7;++j)s.block(V(57.f*j,0,-430),V(25,410,10),mix(rgb(0x240d09),rgb(0x11070a),noise(j,3)),WALL);
 }
 void run(){
   float orbit=S(-16,163,f);
   shift=142-242*S(9,135,f);
   s.camera(V(104-54*orbit,39-10*orbit,611-19*orbit),V(.84f+1.8f*sn(f*.047f),-17.6f+1.25f*orbit,52),58.6f);
   if(getenv("SIDE"))s.camera(V(-96+54*orbit,-5+9*orbit,605-14*orbit),V(-5.2f,-17,53),56.8f);
   if(getenv("OTHER"))s.camera(V(117-43*orbit,52-8*orbit,611-19*orbit),V(2,-17,53),57.8f);
   s.focus=len(s.cam.f.p-mix(r.skull(14,2,62),l.skull(-14,2,62),.21f+.46f*window(32,65,83,113,f)));s.keep=24;s.aperture=36;s.maxdisc=32;
   s.shadows(1856,V(713,263,487),V(0,-7,53),1.77f);
   s.key=V(1.98f,1.13f,.73f);
   s.sky=V(.022f,.026f,.037f);s.bounce={.017f,.009f,.007f};
   s.rim=V(.188f,.259f,.368f);s.rimDir=unit(V(-.72f,.46f,-.82f));
   s.contrast=1.071f;s.bloom=.084f;s.grain=1.74f;s.falloff=.89f;s.ao=.88f;s.bias=.73f;s.penumbra=12;
   setting();l.body();r.body();l.face();r.face();
   s.shoot([&](Surface a,int x,int y){return develop(a,x,y);});
   if(!raw){diffuse();s.focusPull();soften();}else s.grain=s.bloom=0;
   s.print();
 }
};
