#pragma once
namespace survey {
const V brass=rgb(0xe3a458), dark=rgb(0x291f1c), bronze=rgb(0xae6230), nickel=rgb(0xb9c3c9), blue=rgb(0x38536e);
enum { FACE=20,FLANK,SHARD,RAIL,RUBY,BASE,ETCH };
struct Clock{
 Stage&A; float f,t,travel,ang;
 static constexpr float pitch=.68f,R=18*pitch/tau;
 V C={0,-.857f,0};
 V top=C+Y*R;
 Clock(Stage& a):A(a),f(a.frame),t(f/143),travel(-3.81f*(1-s(-18,77,f))+1.91f*s(112,152,f)),ang(-travel/R){}
 V radial(float a)const{return {cosf(a),sinf(a),0};}
 // A bevel, a cylindrical throat and a second bevel catch three different strips of the light box.
 void band(V p,float r0,float r1,float d,V col,int n=96){
   float e=min(.024f,(r1-r0)*.19f);
   V shape[]={{r0,0},{r0,d-e},{r0+e,d},{r1-e,d},{r1,d-e},{r1,0},{r0,0}};
   for(int j=0;j<6;j++){
     A.grid(j==2?FACE:FLANK,n,1,[&](float u,float v){
       V t=shape[j+int(v)];V q=radial(tau*u)*t.x+Z*t.y;
       return Vertex{p+q,col,q};
     },true);
   }
 }
 void screw(V p,float r,float a,V col){
   A.disc(METAL,p,Z,r*1.2f,.042f,dark,28);
   A.disc(STEEL,p+Z*.032f,Z,r,.057f,col,28,.014f);
   A.block(RUBBER,p+Z*.089f,V{r*1.73f,r*.228f,.006f},rgb(0x171919),.002f,rz(a));
   A.ring(METAL,p+Z*.072f,{},r*.98f,.011f,col*.87f,32,6);
 }
 void jewel(V p,float r){
   A.disc(GOLD,p,Z,r*1.31f,.117f,brass,65,.031f);
   A.disc(STEEL,p+Z*.11f,Z,r*1.13f,.026f,rgb(0x32211f),61);
   A.globe(RUBY,30,12,[&](V q,float u,float v){
      V local=q*V{r,r,r*.51f};return Vertex{p+Z*.134f+local,rgb(0xdf152c),q};
   },.51f);
   A.ring(GOLD,p+Z*.152f,{},r*1.004f,r*.073f,brass,52);
   A.disc(METAL,p+Z*(.117f+r*.43f),Z,r*.32f,.052f,dark,36);
   A.disc(STEEL,p+Z*(.146f+r*.45f),Z,r*.235f,.049f,nickel,36);
 }
 static constexpr float edgeFraction[8]={-.157f,-.201f,-.072f,-.188f,-.124f,-.21f,-.079f,-.145f};
 static constexpr float phi[13]={-.5f,-.373f,-.31f,-.282f,-.23f,-.144f,-.122f,.122f,.144f,.23f,.282f,.31f,.373f};
 // Extruded involute-like tooth sections retain the broken root on just one station.
 void gear(V c,int count,float pitch,float turn,float d,V col,bool damaged=false){
   float r=count*pitch/tau;float root=r-.28f*pitch,mid=root-.23f*pitch;
   int n=count*16;
   band(c,r*.663f,mid+.02f,d,col*.89f,n);
   band(c+Z*d,r*.687f,r*.72f,.021f,col*.76f,n);
   band(c+Z*d,mid-.061f,mid-.028f,.024f,col*1.13f,n);

   constexpr float high[13]={-.295f,-.295f,-.25f,-.11f,.044f,.206f,.23f,.23f,.206f,.044f,-.11f,-.25f,-.295f};
   vector<V> contour;vector<int> broken;
   for(int i=0;i<count;i++)for(int k=0;k<13;k++){
     float a=pi*.5f+turn+(i+phi[k])*tau/count;
     bool chipped=damaged&&i==0&&k>=3&&k<=10;
     float nr=r+pitch*(chipped?edgeFraction[k-3]:high[k]);
     contour.push_back(radial(a)*nr);broken.push_back(chipped);
   }
   int N=contour.size();
   for(int i=0;i<N;i++){
     int j=(i+1)%N;
     V a=contour[i],b=contour[j];bool chipped=broken[i]&&broken[j];
     V na=norm(a),nb=norm(b);
     V u=norm(cross(Z,b-a)),e=-u*.018f;
     float bevel=chipped?.008f:.024f;
     V s0[]={a,a+Z*(d-bevel),a+Z*d-na*bevel,na*mid+Z*d,na*mid,a};
     V s1[]={b,b+Z*(d-bevel),b+Z*d-nb*bevel,nb*mid+Z*d,nb*mid,b};
     for(int k=0;k<5;k++){
       A.grid(k==2?FACE:chipped?SHARD:FLANK,1,1,[&](float x,float y){
         V q=(x?s1:s0)[k+int(y)];
         return Vertex{c+q,col*(chipped?.77f:1.f),rz(-turn)*q};
       });
     }
   }
   int branches=count<12?4:6;
   for(int i=0;i<branches;i++){
     float a=tau*i/branches+turn;
     M Q=rz(a);
     A.block(METAL,c+radial(a)*(.451f*r)+Z*(d*.49f),V{.514f*r,.14f*r,.94f*d},col,.054f,Q);
     A.block(METAL,c+radial(a)*(.491f*r)+Z*(d*.936f),V{.282f*r,.053f*r,.021f},col*.68f,.008f,Q);
     if(count>12){
       V p=c+radial(a)*(.758f*r)+Z*d;
       screw(p,.036f*r,a+.53f,blue);
       A.disc(METAL,c+radial(a+pi/branches)*(.751f*r)+Z*d,Z,.038f*r,.008f,dark,20);
     }
   }
   A.disc(METAL,c,Z,r*.282f,d+.078f,col,76,.032f);
   band(c+Z*d,r*.29f,r*.332f,.044f,col*.77f,52);
   band(c+Z*d,r*.184f,r*.214f,.104f,brass,54);
   jewel(c+Z*(d+.076f),r*.161f);
 }
 void rack(){
   V center=top+Y*(.435f*pitch);
   for(int side:{-1,1}){
     V bar=center+X*(travel+side*4.06f);
     A.block(METAL,bar,V{7.04f,.287f,.72f},blue,.026f);
     for(int k=0;k<2;k++){
       A.block(METAL,bar+V{0,.19f,(k-.5f)*.6f},V{7.04f,.132f,.133f},k==0?blue:nickel,.034f);
     }
     A.block(MATTE,bar+V{0,.174f,0},V{7.04f,.07f,.48f},dark,.013f);
     A.block(STEEL,center+V{travel+.607f*side,.351f,-.21f},V{.133f,.795f,.209f},blue,.026f);
   }
   A.block(METAL,center+V{travel,.693f,-.125f},V{1.4f,.168f,.55f},blue,.038f);
   for(int side:{-1,1})screw(center+V{travel+side*.517f,.691f,.142f},.069f,.24f+side,brass);
   for(int j=-10;j<=10;j++){
      float x=travel+(j+.5f)*pitch;
      if(abs(x)>5.6f||j==-1||j==0)continue;
      // Taper the two working flanks across the rack.
      V stop=top+X*x;
      for(int k=0;k<3;k++){
        A.grid(RAIL,1,1,[&](float u,float v){
          float h=k==0?v*.08f:k==1?.08f+.81f*v:.89f+.11f*v;
          float w=k==0?.115f+.03f*v:k==1?.145f+.104f*v:.249f+.045f*v;
          V q{(2*u-1)*pitch*w,pitch*(-.224f+h*.503f),.355f};
          return Vertex{stop+q,blue,q+X*x-X*travel};
        });
      }
      for(float sign:{-1,1})A.grid(FLANK,1,3,[&](float u,float v){
        float w=v<.1f?.115f:v<.5f?.145f:v<.9f?.249f:.294f;
        float h=v<.1f?0:v<.5f?.08f:v<.9f?.89f:1;
        V q{sign*pitch*w,pitch*(-.224f+h*.503f),.71f*(u-.5f)};
        return Vertex{stop+q,blue,q};
      });
      A.block(STEEL,stop+V{0,-.224f*pitch,0},V{.23f*pitch,.019f,.709f},nickel*.58f,.007f);
      if(j%2==0)screw(center+X*x+Z*.36f,.074f,j+2.3f,nickel);
      else A.disc(STEEL,center+X*x+Z*.36f,Z,.041f,.015f,bronze,18);
   }
   // A break in the rack makes room for the spring arbor. Both sides of the
   // fracture share the same edge samples as the original pinion contour.
   float seat=s(68,86,f),press=s(98,104,f),release=s(105,112,f);
   float lift=.431f*(1-seat)+.113f*(1-press);
   V P=C+rz(ang)*Y*R+Y*lift;
   M Q=rz(ang*press);
   if(f<78)P=top+X*travel+Y*lift;
   V S[14];
   for(int k=0;k<8;k++){
     float d=phi[3+k]*pitch/R;
     S[k]=V{-sinf(d),cosf(d),0}*(R+pitch*edgeFraction[k])-Y*R;
   }
   S[8]={-.156f,.028f};S[9]={-.105f,.132f};S[10]={-.086f,.154f};
   S[11]={.086f,.154f};S[12]={.105f,.132f};S[13]={.156f,.028f};
   for(int i=0;i<14;i++){
      V a=S[i],b=S[(i+1)%14];
      A.grid(i<7?SHARD:FLANK,1,1,[&](float u,float v){
        V q=mix(a,b,u)+Z*((v-.5f)*.64f);
        return Vertex{P+Q*q,brass,q};});
      for(int side:{-1,1})A.grid(FACE,1,1,[&](float u,float v){
        V q=mix(a,b,u)*v+Z*(side*.32f);return Vertex{P+Q*q,brass,q};});
   }
   // The paint is cut along the same sloping fault as the metal.
   for(int part:{0,1}){
     V p=part?P:C+rz(ang)*Y*R; M orientation=part?Q:rz(ang);
     A.grid(BRIGHT,1,1,[&](float u,float v){
       float x=(u-.5f)*.075f;
       float mid=mix(S[3].y,S[4].y,(x-S[3].x)/(S[4].x-S[3].x));
       V q{x,mix(mid,part?.125f:-.306f,v),.324f};
       return Vertex{p+orientation*q,V{236,29,18}*(.93f+.072f*u),q};
     });
   }
   V boss=top+X*travel;
   float baseY=.155f+lift+.432f*release;
   A.disc(STEEL,boss+Y*baseY,Y,.101f,.079f,blue,42);
   A.disc(METAL,boss+Y*(baseY+.064f),Y,.067f,1.104f,nickel,40);
   A.disc(METAL,boss+Y*.919f,Y,.148f,.176f,bronze,44);
   A.ring(GOLD,boss+Y*.93f,orient(Y),.149f,.019f,brass);
   A.tube(STEEL,210,7,[&](float u){
      return boss+V{.098f*cosf(5*tau*u),mix(baseY+.074f,.909f,u),.098f*sinf(5*tau*u)};
   },nickel,.013f);
 }
 void movement(){
   A.block(BASE,{0,0,-2.36f},{22,19,.51f},rgb(0x2e3f42),.15f);
   for(int k=0;k<9;k++){
     V pos{bipolar(k*4)*4.5f,bipolar(k*3)*3.6f,-1.79f};
     float r=.28f+1.04f*rnd(7*k);
     band(pos,r*.86f,r,.13f,brass*.54f);
     screw(pos+Z*.17f,.089f,k*.21f,nickel);
   }
   gear({3.19f,.72f,-1.42f},21,.633f,-ang*.67f,.48f,rgb(0x9c724f));
   gear({-2.69f,.41f,-1.12f},15,.57f,ang*1.35f,.34f,nickel*.69f);
   gear(C-Z*.32f,18,pitch,ang,.64f,brass,true);
   for(int k:{-1,1}){
     float a=k==1?-.149f:pi+.197f;int n=k==1?11:13;
     V center=C+radial(a)*(R+n*pitch/tau)-Z*.15f;
     gear(center,n,pitch,-ang*18/n+(a+pi*.5f)+(a-pi*.5f)*18/n-pi/n,.57f,k==1?nickel:bronze);
   }
   rack();
   // Foreground bearing bridge.
   for(int j:{-1,1}){
      V p{2.82f*j,-1.81f,.42f};
      A.disc(STEEL,p,Z,.58f,.34f,blue,65,.058f);
      jewel(p+Z*.34f,.231f);
      A.block(METAL,p+V{.92f*j,0,.19f},{1.84f,.83f,.34f},blue,.088f);
      screw(p+V{-.04f*j,.414f,.34f},.079f,.5f,brass);
   }
 }
 V optics(Hit h)const{
   auto [m,p,n,v,c,q,z,x,y]=h;
   if(m==RUBY){
      V r=reflect(-v,n);float l=sat(dot(n,v));
      return V{114,3,18}+V{247,12,22}*(bell((l-.65f)*5)+.21f*sinf(q.x*15+q.y*4))+A.studioWindow(r,.012f)*107;
   }
   if(m>=FACE){
     h.m=STEEL;
     float angle=atan2f(q.y,q.x),r=sqrtf(q.x*q.x+q.y*q.y);
     float radial=noise2(r*123,angle*3.2f);
     float chips=noise(q*89),flaw=noise(q*15),wear=1-.11f*s(.38f,.93f,flaw+.71f*chips);
     float brush=m==FACE?.031f*radial+.016f*sinf(247*r):.024f*noise2(q.x*11+q.z*54,q.y*108);
     if(m==SHARD)brush+=.28f*chips;
     h.n=norm(n+V{brush,.69f*brush+.014f*chips,.6f*brush});
     h.c=c*(wear*(.99f+.065f*chips+.052f*flaw));
     if(m==BASE)h.m=MATTE;
   }
   V L=A.surface(h,m==FLANK?.06f:.16f);
   return mix(L,V{25,33,44},.42f*s(8.92f,12.f,z));
 }
 // In an object-registered stack each pixel can be evaluated at its present depth. A visibility
 // change is a fresh sample, never a transparent blend with a former, closer silhouette.
 void stack(){
    float nearZ=A.focus+1.004f,farZ=A.focus-1.843f;
    float pass=s(-11,124,f)*20;
    float current=mix(nearZ,farZ,pass/20);
    array<float,21> plane;for(int i=0;i<=20;i++)plane[i]=mix(nearZ,farZ,i/20.f);
    for(int y=0;y<A.h;y++)for(int x=0;x<A.w;x++){
      auto& d=A.depths[x+y*A.w];float z=d.z;
      float dist=abs(z-current);
      if(!control){
        for(int k=0;k<=int(pass);k++)dist=min(dist,abs(z-plane[k]));
      }
      d.coc=min(.028f*A.w,max(0.f,dist-.105f)*A.aperture/z);
    }
    A.develop();
    // Integrate the footprint of foreground circles over a registered sharp layer. Two
    // offset aperture sizes soften their edge while the depth test excludes rear ghosts.
    struct Fog{
      V col{};float z=0,w=0;
      void add(const Fog& b){col+=b.col;z+=b.z;w+=b.w;}
    };
    vector<Fog> fog(A.w*A.h);
    for(int y=0;y<A.h;y++)for(int x=0;x<A.w;x++){
       int i=y*A.w+x;
       auto& d=A.depths[i];if(d.coc<1.4f||d.z>current)continue;
       for(float k:{.47f,.86f}){
          int b=max(1,int(d.coc*k+.5f)),l=max(0,x-b),r=min(A.w-1,x+b+1),t=max(0,y-b),s1=min(A.h-1,y+b+1);
          float mass=.5f*s(1.4f,4.f,d.coc)/sq(2*b+1.f); V c=A.image[i]*mass;
          Fog pos{c,d.z*mass,mass},neg{-c,-d.z*mass,-mass};
          fog[l+t*A.w].add(pos);fog[r+t*A.w].add(neg);fog[l+s1*A.w].add(neg);fog[r+s1*A.w].add(pos);
       }
    }
    for(int y=0;y<A.h;y++){
       Fog sum;
       for(int x=0;x<A.w;x++){
         int i=x+y*A.w;sum.add(fog[i]);fog[i]=sum;
         if(y)fog[i].add(fog[i-A.w]);
         auto a=fog[i];if(a.w<.003f)continue;
         if(a.z/a.w>A.depths[i].z+.26f)continue;
         A.image[i]=mix(A.image[i],a.col/a.w,sat(a.w));
       }
    }
 }
 void shoot(){
    float q=s(0,140,f);
    float check=pulse(42,92,105,143,f);
    V center=mix(V{-.81f+1.49f*q,.355f+.423f*q,.09f},top+V{0,.082f,.102f},check);
    V eye=center+mix(V{3.49f-.96f*q,3.17f+.85f*q,7.23f},V{.38f-.27f*s(77,105,f),.896f-.21f*s(74,105,f),7.23f},check);
    A.view(eye,center,mix(7.58f-1.34f*q,3.293f,check),center,116,(.03f+.058f*q)*(1-check));
    A.sun({-.71f,.86f,.48f},C+Y*.92f,9.91f);
    A.lampTint={1,.875f,.664f};A.bounceTint={.44f,.66f,.89f};
    A.bloom=.125f;A.vignette=.52f; A.exposure=1.113f;
    movement();
    A.expose([&](Hit h){return optics(h);},[&](int x,int y){return V{17,21,26};});
    stack();A.write();
 }
};
}
void shoot_d(Stage& A){survey::Clock(A).shoot();}
