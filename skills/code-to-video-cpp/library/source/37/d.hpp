namespace D{
const V verm=rgb(0xd31a37),red=rgb(0xf13635),wine=rgb(0x55122a),rose=rgb(0xf59274),butter=rgb(0xffda7c),cream=rgb(0xfff3dc),gold=rgb(0xe69835),sea=rgb(0x087a94),navy=rgb(0x191830);
struct Sock{
 Stage& d;float f;Prop o;bool behind=false;
 float front(){return behind?-.6f:mix(.588f,4.84f,s(23,114,f));}
 float taper(float y){return .416f+.051f*y+.137f*bell(y,3.6f,1.02f)+.053f*bell(y,.32f,.19f);}
 V tube(float y,float a,float dr=0){
  float r=taper(y)+dr;return V{.037f*y*sn(f*.054f)+.012f*y*y,y,.12f*y*cs(f*.022f)}+(X*sn(a)+Z*cs(a))*r;
 }
 void lining(){
   d.grid(STAIN,92,84,[&](float u,float v){
     float y=v*5.8f-.28f,a=tau*u;

     V c=sea;
     return Vertex{o(tube(y,a,-.052f+.012f*cs(9*a+y*3))),c,{a,y,0}};
   },true);
   // Invisible under the knit until the break reaches each row.
   for(float k:{-1.f,1.f})d.grid(behind?NYLON:CLOTH,52,135,[&](float u,float v){
     float y=4.89f*v,a=.743f*s(-.17f,.091f,front()-y);a=k*mix(a,pi,u);
     return Vertex{o(tube(y,a,-.008f)),behind?verm:wine,{a,y,0}};});
   for(int j=0;j<3;j++){
    float y=4.89f+j*.132f;
    o.pipe(SILK,[&](float u){return tube(y,u*tau,.024f);},j==1?.105f:.068f,j==1?sea:butter,76,10);
   }
   for(int j=0;j<26;j++)o.egg(METAL,tube(5.016f,tau*j/26,.127f),{.041f,.045f,.041f},gold,{},10);
   // Double-flounced satin pantaloons.
   for(int j=0;j<2;j++)d.grid(SILK,160,31,[&](float u,float v){
     float a=u*tau,y=5.162f+j*.318f+v*.826f+.079f*cs(8*a+j);
     float r=.379f+.28f*s(0,.27f,v)-.071f*v+.092f*sn(18*a+.33f*cs(v*6+j));
     return Vertex{o(tube(y,a,r)),v<.144f?gold:j?sea:cream,{a,y,r}};
   },true);
 }
 void knit(){
   int rows=62;
   float h=4.90f/rows;
   for(int j=0;j<rows;j++){
    float y=h*(.5f+j),b=front()-y;
    float stretch=s(-.121f,.093f,b);
    float sag=.124f*sn(25*b)*expf(-max(0.f,b*4.1f));
    for(int i=-15;i<15;i++){
     float w=.124f,mid=(i+.5f)*w;
     bool release=abs(mid)<.743f;
     if(release&&control&&b>0)continue;
     if(release&&stretch>=.999f&&i!=-6)continue;
     int loops=release&&stretch>=.999f?21:12;
     o.pipe(NYLON,[&](float t){
      float q=t*tau,advance=t+.188f*sn(q*2)-.082f*sn(q);
      float a=w*(i+advance);
      float high=(-.747f*cs(q)-.096f*cs(2*q))*h,depth=.012f+.022f*sn(q);
      if(release){
        a=mix(a,loops==21?mix(-.744f,.744f,t):w*(i+t),stretch);
        high=mix(high,(-.013f+sag)*max(0.f,1-sq(a/.744f)),stretch);
        depth=mix(depth,.007f+.038f*bell(b,.218f,.19f),stretch);
      }
      float shift=(.128f*bell(abs(a),.753f,.168f)*bell(b,.11f,.166f));
      a+=copysignf(shift,a);
      return tube(y+high,a,depth);},
      mix(.023f,.012f,release?stretch:0.f),j%5==0?red:verm,loops,6);
    }
   }
 }
};
void ermine(Sock& sock){
 auto& d=sock.d;float f=sock.f;
 float pull=s(11,34,f),run=max(0.f,f-36),phase=.437f*run;
 float leap=s(22,36,f)*(.5f-.5f*cs(phase)),rear=1-s(16,34,f);
 V anchor=sock.o(sock.tube(.751f,-.40f,.069f));
 V hip{.183f-.806f*pull-.067f*run,.308f+.126f*leap,.83f};
 Prop h{d,hip,ry(.26f+.13f*rear)*rz(-.064f-1.32f*rear+.10f*sn(phase))};
 Prop b{d,h.at(-.717f,.107f,.075f),ry(-1.08f+1.83f*(1-s(11,26,f)))*rz(.112f*sn(.254f*f))*rx(-.086f+.09f*sn(phase)+.104f*rear)};
 V lip=b.at(.012f,-.092f,.268f);
 if(f<67){
   h.shape(THREAD,{0,0,.003f},{-.672f,.092f,-.051f},[&](float u){
      float w=.145f+.091f*bell(u,.08f,.34f)+.019f*sn(pi*u*3);
      return Vertex{{0,.091f*sn(pi*u)*(1-leap),-.031f*sn(phase)*u},cream,gray(w)*V{.91f,1,1}};},Z,28,24);
   h.egg(THREAD,{.008f,.04f,.002f},{.239f,.218f,.223f},cream);
   h.d.loft(THREAD,52,14,[&](float u){
     V q{u*.752f,.89f*sn(pi*u)*.113f+u*.22f+.19f*sn(u*6.41f+phase*.41f)*u,u*(-.072f+.123f*cs(u*3+f*.13f))};
     q=rz(1.33f*rear)*q;
     return Vertex{h(q),u>.709f?navy:cream,gray(.098f*sqrtf(max(.01f,s(1,.75f,u))))};
   });
   // Hip load passes to alternate feet during the escape.
   for(int j=0;j<2;j++)for(float k:{-1.f,1.f}){
     float step=phase+k*.7f+j*pi;
     V root=h.at(j?-.482f:.022f,.011f,k*.138f);
     V paw{root.x-.058f+.152f*sn(step)*s(21,35,f),.055f+.114f*max(0.f,cs(step))*s(22,34,f),root.z+k*.018f};
     if(j)paw=mix(paw,h.at(-.574f,.205f,k*.128f+.11f),rear);
     V bend=lk(root,paw,.216f,.202f,j?X:-X);
     Prop line{d};line.limb(THREAD,root,bend,.099f,.073f,cream);
     line.limb(THREAD,bend,paw,.062f,.053f,cream);d.ell(THREAD,paw,{.113f,.056f,.072f},cream);
   }
   b.egg(CLOTH,{0,0,0},{.258f,.221f,.241f},cream,{},34,.016f);
   for(float k:{-1.f,1.f}){
    b.egg(THREAD,{k*.189f,.143f,-.049f},{.087f,.094f,.055f},cream,rz(-.21f*k));
    b.egg(THREAD,{k*.189f,.148f,-.012f},{.053f,.057f,.032f},rose);
    b.egg(EYE,{k*.112f,.037f,.196f},{.046f,.053f,.039f},navy);
    b.egg(BRIGHT,{k*.111f-.016f,.054f,.231f},{.011f,.012f,.008f},cream);
    b.egg(THREAD,{k*.057f,-.048f,.216f},{.092f,.073f,.076f},cream);
    for(int j=0;j<3;j++)b.pipe(THREAD,[&](float t){return V{k*(.086f+.217f*t),-.065f+.026f*(j-1)*(2*t+1),.278f-.085f*t};},.004f,cream,11,5,.002f);
   }
   b.egg(THREAD,{0,-.125f,.203f},{.09f,.043f,.062f},cream);
   b.egg(GLAZE,{0,-.002f,.273f},{.047f,.037f,.04f},navy);
   h.ring(SILK,{-.553f,.08f,-.021f},ry(pi*.5f),.158f,.029f,sea);
 }
 for(int k=0;k<2;k++)d.tube(THREAD,80,7,[&](float u){
    float y=-min(.12f,.174f*len(lip-anchor))*sn(pi*u)+.074f*sn(6*u-f*.31f)*sn(pi*u);
    float flutter=s(13,24,f);
    V curve=bez(lip,lip+V{-.048f,.034f,.51f}*flutter,mix(lip,anchor,.83f)+Z*.42f*flutter,anchor,u);
    return curve+V{.05f*sn(6*u),y+.03f*k*sn(pi*u),.079f*k*sn(pi*u)};
 },red,.016f);
 if(f<39)d.tube(THREAD,39,8,[&](float t){return anchor+V{.131f*sn(t*tau),.108f*(1-cs(t*tau)),.063f*sn(t*tau)}*s(39,13,f);},red,.017f);
}
void tent(Stage&d){
 d.grid(CLOTH,20,20,[&](float u,float v){V p{u*14-7,0,v*12-7};return Vertex{p,rgb(0xcb9554),p};});
 for(int k=-8;k<=8;k++){
  V a{k*.81f,-.11f,-2.62f};
  Prop p{d,a};
  p.box(CLOTH,{0,.376f,0},{.410f,.448f,.135f},k%2?sea:navy,.36f,14);
  p.egg(LAMP,{0,.448f,.143f},{.076f,.076f,.046f},gold*1.9f,{},12);
 }
 d.bar(METAL,{-8,.797f,-2.62f},{8,.797f,-2.62f},.079f,butter,12);
 d.grid(CLOTH,220,30,[&](float u,float v){
   float x=u*29-14.5f,y=v*14-.553f,z=-6+.33f*sn(5*x);
   return Vertex{{x,y,z},mix(wine,navy,.56f+.35f*sn(x*4)),{x,y,z}};
 });
 for(int j=0;j<3;j++){
   auto y=[&](float x){return 2.47f+j*2.67f+.58f*cs(x*1.084f+.71f*j);};
   d.tube(THREAD,90,5,[&](float t){return V{t*16-8,y(t*16-8),-4.17f};},butter,.013f);
   for(int k=-16;k<=16;k++){
     float x=k*.43f;
     if(j==1){
      d.ell(LAMP,{x,y(x),-4.136f},{.079f,.081f,.063f},butter*1.27f,{},10);
      continue;
     }
     d.grid(SILK,8,4,[&](float u,float v){
       float a=x+(u-.5f)*.41f*(1-v);
       return Vertex{{a+.066f*v,y(a)-.582f*v,-4.11f+.069f*cs(tau*u+.046f*d.frame)*v},k%3==0?verm:k%3==1?butter:sea,{u,v,0}};
     });
   }
 }
}
void boot(Prop r,float f){
 r.egg(GLAZE,{0,.157f,.176f},{.559f,.168f,.744f},navy,{},36);
 r.egg(SILK,{0,.296f,.16f},{.54f,.261f,.687f},butter,{},36);
 r.egg(SILK,{0,.43f,.748f},{.439f,.304f,.38f},verm,{},32,.021f);
 r.egg(THREAD,{0,.563f,1.001f},{.163f,.17f,.151f},cream,{},22,.12f);
 r.ring(METAL,{0,.473f,0},rx(pi/2),.473f,.042f,gold,48);
}
void shoot(Stage& d){
 float f=d.frame,tilt=s(30,117,f),swing=s(12,48,f),pull=s(105,143,f);
 float x=.865f;
 Prop p{d,{x,0,0},ry(-.037f-.18f*tilt)};
 Sock sock{d,f,p};
 float y=.771f+3.374f*tilt-.426f*pull;
 V target{.052f+.941f*tilt-.447f*bell(f,33,15),y,.543f};
 V eye=target+V{-.77f+.996f*tilt,.359f-2.045f*tilt,3.831f-.416f*tilt};
 d.view(eye,target,3.773f-1.126f*tilt+.776f*pull,target+Z*(.42f*(1-tilt)),26,.033f-.119f*tilt);
 d.sun({-.732f,.939f,1},target,5.06f);d.keep=.329f;
 d.key={.81f,.75f,.69f};d.ambient=.26f;d.fill=.13f;d.ground=rgb(0xcc8a57);d.sky=rgb(0xb1deff);d.grain=1.24f;d.fogColour=rgb(0x571638);d.fogAmount=.416f;d.fogEnd=9;d.bloom=.076f;
 tent(d);sock.lining();sock.knit();boot(p,f);ermine(sock);
 V back{2.256f+.22f*swing,0,-1.176f};
 Sock other{d,f,{d,back,rz(.086f*sn(.041f*f))},true};
 other.lining();boot(other.o,f);
}
}
