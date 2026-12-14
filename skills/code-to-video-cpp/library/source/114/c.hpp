// Windproof. Axle support, wheel builder and pedal IK adapted from Night Shift 112b.
namespace gale{
V navy=rgb(0x161d39),flash=rgb(0xffbd21),tomato=rgb(0xf44b32),mint=rgb(0x6cecca),tyre=rgb(0x151228),grey=rgb(0xc7d6df),steel=rgb(0x618ba6),hair=rgb(0x452033),boots=rgb(0xb64730),paper=rgb(0xffe9b6),blue=rgb(0x28627d),indigo=rgb(0x393165),copper=rgb(0xcb6f24),lime=rgb(0xbad13c);
struct Storm{
 Stage&d;float f,draw,ready,rain,shut,closed,power,wind,open,lightning;
 Storm(Stage&d):d(d),f(d.frame){
   draw=s(43,108,f);
   ready=pulse(19,39,115,137,f);
   shut=s(106,117,f);
   open=s(37,56,f)*(1-shut);
   closed=1-open;
   power=pulse(24,51,86,107,f);
   rain=1-s(39,77,f);
   wind=1-s(84,118,f);
   lightning=pulse(9,11,12,15,f)+.52f*pulse(16,18,19,22,f)+pulse(37,40,42,46,f)+.58f*pulse(76,80,83,89,f);
 }
};
struct Ride{
 Stage&d;Storm&k;
 static constexpr bool big=false;
 static constexpr float scale=1,wheel=.345f,crankY=.328f;
 float f,dist,phase,ang,tilt,glance;
 V paint=rgb(0x39baa4),skin=rgb(0xc9754d),cloth=flash,bar={.413f,1.147f,0},pelvis,shoulder,head,base{},pocket;
 M A,Q,G,H;
 Ride(Storm&k):d(k.d),k(k),f(k.f){
  dist=.258f*f;phase=dist/wheel;ang=1.07f+.196f*f;
  glance=pulse(3,17,28,47,f);
  float look=pulse(29,48,111,132,f);
  tilt=1.17f-.117f*k.open+.041f*sin(ang*2);
  A=rz(tilt);
  pelvis={-.171f,1.044f+.014f*sin(2*ang),.014f*cos(ang)};
  shoulder=pelvis+A.x*.507f+Z*(.017f*cos(ang));
  head=shoulder+V{.071f+.058f*look,.218f+.014f*cos(2*ang)+.017f*look,.018f+.064f*look};
  Q=ry(1.284f-1.939f*glance-1.259f*look)*rx(.051f+.398f*look-.451f*glance)*rz(.079f*cos(ang)-.244f*look);
  pocket=pelvis+V{.014f,.187f,.232f};
  G=rz(-.119f+.049f*sin(ang))*ry(.058f);
  H=G*rx(-.014f-1.988f*k.open-.112f*ringdown(f-56)-.113f*ringdown(f-117));
 }
 V P(V q)const{return q;}
 V L(V q)const{return pocket+G*q;}
 V flap(V q)const{return L({0,.113f,.018f})+H*q;}
 void pole(V a,V b,float r,V c,int m=METAL,int n=10,float r2=-1){d.bar(m,P(a),P(b),r*scale,c,n,(r2<0?r:r2)*scale);}
 void ell(V a,V ext,V c,M R={},int m=MATTE,int n=18){d.ell(m,P(a),ext*scale,c,R,n);}
 void hoop(V p,float r,float w,V c,int mat=METAL,int n=52){d.ring(mat,P(p),{},r*scale,w*scale,c,n,8);}
 void rim(V at,bool rear){
   int n=big?102:72;
   hoop(at,wheel-.028f,.029f,tyre,RUBBER,n);
   hoop(at,wheel-.062f,.017f,navy,METAL,n);
   for(float side:{-1.f,1.f})hoop(at+Z*side*.017f,wheel-.046f,.0037f,paint,BRIGHT,n);
   pole(at-Z*.078f,at+Z*.078f,.024f,steel);
   for(int i=0;i<22;i++){
     float a=tau*i/22-phase;
     V u{cosf(a),sinf(a),0};
     V b=at+u*(wheel-.066f);
     pole(at+Z*(i%2?.044f:-.044f)+u*.011f,b,.0024f,i%3?grey:navy,METAL,5);
     if(i%11==0)ell(at+u*(wheel-.064f)+Z*.021f,{.047f,.012f,.0038f},flash,rz(a+pi*.5f),BRIGHT,9);
   }
   hoop(at+Z*.043f,.081f,.012f,grey);
   if(rear){
     pole(at+Z*.045f,at+Z*.091f,.053f,navy);
     hoop(at+Z*.092f,.053f,.007f,grey);
   }
 }
 V pedal(float a,float side){return V{.176f*cosf(a),crankY-.176f*sinf(a),.173f*side};}
 void cycle(){
   float wheelbase=big?.671f:.573f;
   V a={-wheelbase,wheel,0},b={wheelbase,wheel,0},q={0,crankY,0},post={-.176f,big?1.169f:.979f,0};
   V headtube={.391f,bar.y-.124f,0};
   rim(a,true);rim(b,false);
   for(float side:{-1.f,1.f}){
    V z=Z*(.063f*side);
    pole(a+z,post-Y*.112f,.013f,paint);
    pole(a+z,q,.017f,paint);
    pole(headtube-Y*.081f,b+z,.024f,paint,METAL,11,.014f);
    ell(b+z,gray(.022f),navy);
   }
   pole(post,q,.026f,navy);
   pole(post-Y*.127f,q,.033f,paint);
   d.path(METAL,post-Y*.29f,q+Y*.119f,headtube-Y*.544f,headtube-Y*.111f,.028f,.028f,paint,22);
   pole(q,headtube-Y*.096f,.048f,paint,METAL,11,.034f);
   pole(headtube-Y*.124f,headtube+Y*.073f,.042f,paint);
   pole(headtube+Y*.05f,bar,.019f,navy);
   pole(bar-Z*.238f,bar+Z*.238f,.017f,navy);
   ell(post,{.15f,.033f,.081f},navy,rz(.04f),RUBBER);
   for(int i=0;i<3;i++)pole(mix(q,headtube-Y*.096f,.21f+.07f*i),mix(q,headtube-Y*.096f,.24f+.07f*i),.047f,i%2?white:navy);
   V chain=q+Z*.081f;hoop(chain,.106f,.015f,navy);hoop(chain+Z*.008f,.106f,.004f,grey);
   for(int i=0;i<5;i++)pole(chain,chain+rz(tau*i/5-ang)*X*.105f,.013f,navy);
   for(float side:{-1.f,1.f}) {
      pole(chain+Y*(.112f*side),a+Y*(.055f*side)+Z*.087f,.006f,navy);
      V pedalpos=pedal(ang+(side<0?pi:0),side);
      V crank=pedalpos-Z*(.071f*side);
      pole(q+Z*(side*.102f),crank,.023f,navy);
      pole(crank,pedalpos+Z*(.051f*side),.014f,steel);
      d.box(METAL,P(pedalpos),V{.079f,.017f,.076f}*scale,navy);
      d.box(BRIGHT,P(pedalpos+Z*.077f),V{.063f,.009f,.003f}*scale,flash);
      for(float c:{-.055f,.055f})pole(pedalpos+V{c,.016f,.07f},pedalpos+V{c,.016f,-.07f},.007f,steel);
      V grip=bar+Z*(.201f*side);
      pole(grip-Z*.044f,grip+Z*.044f,.024f,steel);
      d.path(METAL,P(grip),P(grip+V{.15f,-.03f,0}),P(grip+V{.11f,-.191f,0}),P(grip+V{-.043f,-.159f,0}),.021f*scale,.017f*scale,boots);
      ell(grip+V{-.043f,-.159f,0},{.013f,.022f,.022f},navy,{},RUBBER,8);
      d.path(RUBBER,P(grip),P(grip+V{.29f,-.05f,-.06f*side}),P(b+Y*.18f),P(b),.004f*scale,.004f*scale,navy,24,5);
   }
 }
 void leg(float side){
   V pedalpos=pedal(ang+(side<0?pi:0),side);
   V ankle=pedalpos+V{-.092f,.094f,-.008f*side};
   V hip=pelvis+Z*(.081f*side);
   V knee=ik(hip,ankle,.447f,.451f,X+.19f*side*Z);
   // The sole lies flat on the pedal. The ankle works over the heel cup.
   d.globe(CLOTH,24,13,[&](V q,float u,float v){
     V p={-.039f+.144f*q.x,.066f+max(-.047f,.054f*q.y)-.021f*q.x,.061f*q.z};
     p.y=max(.018f,p.y);
     return Vertex{P(pedalpos+p),p.y<.031f?navy:(boots),p};});
   for(int j=0;j<3;j++){
     d.tube(CLOTH,12,6,[&](float t){float a=t*1.68f-.24f;return P(pedalpos+V{-.063f+j*.028f-.029f*t,.069f+.053f*sinf(a),.062f*side*cosf(a)});},paper,.006f*scale);
   }
   d.loft(CLOTH,18,15,[&](float t){
     V p=mix(hip,knee,t);
     V col=navy;
     float r=keys<float>({.092f,.114f,.092f,.082f,.069f,.057f},t);
     return Vertex{P(p),col,V{r,.82f*r,0}*scale};});
   ell(knee,{.067f,.064f,.052f},navy);
   d.loft(CLOTH,21,14,[&](float t){
     float r=keys<float>({.053f,.065f,.072f,.055f,.038f,.039f},t);
     return Vertex{P(mix(knee,ankle,t)-X*(.018f*sinf(t*pi))),t<.52f?navy:(t<.62f?paper:boots),gray(r*scale)};
   });
 }
 void arm(float side){
   V a=shoulder+V{-.031f,-.041f,.138f*side};
   V grip=bar+Z*(.201f*side);
   float u=side>0?k.ready:0;
   V point=flap({.159f,-.187f,.019f});
   V knuckle=mix(grip+V{0,.027f,0},point+V{.051f,.006f,.007f},u)+Y*(.126f*4*u*(1-u));
   V wrist=knuckle+V{-.041f+.112f*u,.064f,.013f*side};
   V e=ik(a,wrist,.32f,.314f,V{-.331f+1.319f*u,-.764f,.419f*side});
   ell(a,gray(.104f),flash,{},CLOTH);
   auto sleeve=[&](V a,V b,float r,float r2,bool cuff){
      d.loft(CLOTH,29,19,[&](float t){
        float w=mix(r,r2,t)+.006f*sin(t*18)*sin(t*pi);
        return Vertex{mix(a,b,t),cuff?(t>.874f?navy:t>.781f?paper:flash):flash,gray(w)};
      });
   };
   sleeve(a,e,.099f,.082f,false);ell(e,gray(.083f),flash,{},CLOTH);sleeve(e,wrist,.082f,.052f,true);
   ell(wrist,gray(.055f),navy,{},RUBBER);
   M D=rz(u*2.597f-.732f);
   ell(knuckle,{.076f,.043f,.051f},navy,D,RUBBER);
   for(int i=0;i<4;i++){
     V p=knuckle+Z*(i-1.5f)*.021f;
     d.path(RUBBER,p,p+D*V{.061f,.018f,0},p+D*V{.091f,-.027f,0},p+D*V{.052f,-.06f,0},.013f,.011f,navy,9,7);
   }
   ell(knuckle+D*V{.036f,-.022f,.046f},{.039f,.024f,.017f},navy,D,RUBBER);
 }
 void face(){
   auto h=[&](V p){return head+Q*p;};
   auto E=[&](V q,V r,V c,M B={},int m=HIDE,int n=19){ell(h(q),r,c,Q*B,m,n);};
   d.globe(HIDE,44,31,[&](V q,float u,float v){
     V p=q*V{.176f,.209f,.188f};p.z+=.032f*sq(min(q.y,0.f));
     p.x*=1-.239f*sq(min(q.y,0.f));
     float cheek=bell((abs(p.x)-.102f)*29)*bell((p.y+.058f)*29)*s(.056f,.131f,p.z);
     p.z+=.021f*cheek;
     return Vertex{h(p),mix(skin,tomato,.54f*cheek),p};
   });
   E({0,-.049f,.179f},{.039f,.034f,.044f},skin);
   float blink=max(pulse(34,36,37,39,f),pulse(109,111,114,117,f));
   for(float side:{-1.f,1.f}){
     E({side*.166f,-.017f,.006f},{.031f,.047f,.028f},skin);
     d.ring(GOLD,h({.169f*side,-.086f,.028f}),Q*ry(side*.762f),.036f,.008f,flash,18,6);
     V a={side*.073f,.018f,.159f};
     M eye=ry(side*.36f);
     float lift=.012f*glance-.007f*k.ready;
     E(a,{.054f,.044f*(1-.921f*blink),.027f},paper,eye,MATTE);
     V c=a+eye*V{-.013f*glance,lift,.023f};
     E(c,{.029f,.036f*(1-.93f*blink),.017f},hair,eye,EYE);
     E(c+eye*V{-.009f,.012f,.014f},gray(.007f*(1-.91f*blink)),white,{},BRIGHT,9);
     d.tube(HAIR,15,6,[&](float t){return h(a+eye*V{.119f*(t-.5f),.042f*sin(pi*t)*(1-blink),.011f});},hair,.007f,.004f);
     d.path(HAIR,h({.024f*side,.073f,.188f}),h({.067f*side,.099f+.011f*glance,.166f}),h({.116f*side,.112f,.127f}),h({.143f*side,.079f,.091f}),.011f,.004f,hair);
   }
   E({0,-.104f,.174f},{.041f,.014f+.018f*glance,.009f},hair);
   d.path(HIDE,h({-.054f,-.093f,.159f}),h({-.021f,-.141f,.18f}),h({.041f,-.131f,.183f}),h({.053f,-.091f,.157f}),.009f,.006f,tomato);
   E({0,.022f,-.095f},{.198f,.213f,.174f},hair,{},HAIR);
   for(int j=0;j<13;j++){
     float t=tau*j/13;
     V p={.153f*sin(t),.087f+.062f*cos(t),.151f*cos(t)};
     E(p,{.066f,.091f,.069f},mix(hair,boots,.08f*(j%3)),rz(.342f*sin(t)),HAIR,14);
   }
   V root=h({0,.042f,-.194f});
   for(int j=0;j<7;j++)d.loft(HAIR,32,8,[&](float t){
     float a=f*.186f+j*.716f-t*5;
     V p=root+V{-.382f*t-.071f*sin(a)*t*t,.021f+.137f*sin(t*pi)+.059f*t*cos(a)-.137f*t,.062f*sin(a)*t+.043f*cosf(j)};
     float w=(.041f+.013f*sin(t*13))*(1-pow4(t));
     return Vertex{p,mix(hair,boots,.111f*(j%3)),gray(w)};
   });
   // Oilskin rain hat, turned brim and one brass stud.
   E({0,.157f,-.018f},{.252f,.161f,.276f},flash,rx(-.177f),RUBBER,31);
   d.grid(CLOTH,57,11,[&](float u,float v){
     float a=tau*u;
     V p={(.144f+.141f*v)*sin(a),.149f-.044f*sq(v)+.081f*cos(a)*v,(.177f+.161f*v)*cos(a)};
     return Vertex{h(p),v>.926f?copper:flash,p};
   },true);
   d.tube(CLOTH,42,8,[&](float t){return h({.246f*cos(t*tau),.167f+.029f*sin(t*tau),.27f*sin(t*tau)-.018f});},blue,.016f);
 }
 void coat(){
   pole(shoulder,head,.086f,skin,HIDE);
   d.grid(CLOTH,61,42,[&](float u,float v){
     float a=tau*u;
     float r=keys<float>({.236f,.214f,.19f,.169f,.173f,.211f,.172f,.106f},v);
     float pleat=.021f*cos(9*a+v*5+f*.19f)*(1-v)*(1-v);
     V q={v*.746f-.139f,(r+pleat)*cosf(a),r*sinf(a)};
     q.x-=.169f*pow4(1-v)*sq(max(0.f,cosf(a)));
     q.y+=.031f*sin(f*.261f+v*7)*(1-v);
     return Vertex{pelvis+A*q,v<.049f?copper:flash,q};
   },true);
   for(int i=0;i<4;i++)ell(pelvis+A*V{.111f+i*.096f,-.181f,.069f},gray(.024f),copper,{},GOLD);
   d.ring(CLOTH,shoulder+A.x*.043f,orient(A.x),.136f,.061f,tomato,32,9);
   // Box pleat, lined pocket and two rows of running stitch.
   // Soft gussets run back to the coat. The darker lining is recessed in the welt.
   d.grid(CLOTH,96,23,[&](float u,float v){
     float a=tau*u;
     V q={.201f*spow(cosf(a),.26f),.144f*spow(sinf(a),.26f),0};
     q=q*(1-.036f*cos(v*11)+.023f*sin(a*5+f*.139f)*v);
     q.z=.006f-.142f*v;
     return Vertex{L(q),mix(flash,copper,.44f*v+.176f*cos(8*v)),q};},true);
   d.grid(CLOTH,96,14,[&](float u,float v){
     float a=tau*u;
     V q={.196f*spow(cosf(a),.243f)*v,.141f*spow(sinf(a),.243f)*v,.005f+.003f*v};
     return Vertex{L(q),flash,q};},true);
   d.grid(INK,84,6,[&](float u,float v){
     V q={.173f*spow(cos(tau*u),.298f)*v,.008f+.1f*spow(sin(tau*u),.298f)*v,.009f};
     return Vertex{L(q),navy,q};},true);
   d.tube(CLOTH,84,7,[&](float t){return L({.176f*spow(cos(t*tau),.298f),.008f+.101f*spow(sin(t*tau),.298f),.012f});},copper,.009f);
   for(int j=0;j<28;j++){
     float x=j*.0129f-.173f;
     pole(L({x,-.119f,.009f}),L({x+.007f,-.119f,.009f}),.0017f,paper,CLOTH,5);
     pole(flap({x,-.211f,.021f}),flap({x+.007f,-.211f,.021f}),.0017f,paper,CLOTH,5);
   }
   for(float side:{-1.f,1.f})d.grid(CLOTH,89,14,[&](float u,float v){
     float a=tau*u;
     V q={.191f*spow(cosf(a),.234f)*v,-.119f+.122f*spow(sinf(a),.237f)*v,.007f+side*.012f};
     q.y+=.016f*sq(q.x/.191f)*s(-.106f,-.193f,q.y);
     q.z+=.003f*sin(q.x*34+f*.313f)*v;
     return Vertex{flap(q),side>0?flash:mix(flash,copper,.528f),q};},true);
   d.tube(CLOTH,63,7,[&](float u){
     float a=tau*u;
     V q={.191f*spow(cosf(a),.234f),-.119f+.122f*spow(sinf(a),.237f),.007f};
     q.y+=.016f*sq(q.x/.191f)*s(-.106f,-.193f,q.y);
     return flap(q);},copper,.011f);
   for(int j=0;j<22;j++){
     float x=j*.016f-.17f;
     pole(flap({x,-.177f+.008f*sq(x/.176f),-.007f}),flap({x+.009f,-.177f+.008f*sq(x/.176f),-.007f}),.0016f,paper,CLOTH,5);
   }
   for(int j=0;j<16;j++){
     float y=j*.0146f-.107f;
     for(float side:{-1.f,1.f})pole(L({side*.187f,y,.011f}),L({side*.187f,y+.009f,.011f}),.0016f,paper,CLOTH,5);
   }
   for(float side:{-1.f,1.f})ell(flap({side*.124f,-.18f,.023f}),{.023f,.023f,.007f},copper,H,GOLD);
 }
 void draw(){
   cycle();for(float side:{-1.f,1.f})leg(side);coat();face();for(float side:{-1.f,1.f})arm(side);
 }
};
V raincloud=rgb(0x384466),flashwhite=rgb(0xfff6c3)*1.83f;
void bolt(Stage&d,V a,V b,float r,float f,int seed,int n=13){
 V q=a;
 for(int i=1;i<=n;i++){
   float t=float(i)/n;
   V v=mix(a,b,t);
   if(i!=n){
    float freq=seed*1.74f+f*.441f+i*8.07f;
    v+=V{.123f*sin(freq),.097f*cos(freq*1.118f),.031f*sin(freq*2)}*len(b-a);
   }
   float w=r*(1-.685f*t);
   d.bar(BRIGHT,q,v,w,flashwhite,6);
   d.ell(BRIGHT,q,gray(w),flashwhite,{},7);
   q=v;
 }
}
void puff(Stage&d,V p,V r,int id,int count=14){
 d.globe(FOG+60,count,max(6,count/2),[&](V q,float u,float v){
    float rough=1+.187f*noise(q*2.13f+X*id)+.046f*noise(q*4.66f+Z*id);
    V point=q*r*rough;
    return Vertex{p+point,raincloud*(.858f+.287f*rnd(id)),point+X*id};
 });
}
V mouth(Ride&b){return b.L({-.134f,-.039f,.018f});}
void weather(Ride&b){
 Storm&k=b.k;Stage&d=k.d;float f=k.f;
 V origin=mouth(b),cloud={-1.713f+.684f*s(1,43,f),2.419f+.041f*sin(.16f*f),-.472f};
 auto spine=[&](float t){
   return bez(origin,origin+V{-.389f,.011f,.214f},V{-1.216f,1.903f,.38f},cloud,t);
 };
 float small=1-s(45,75,f);
 if(small>.01f){
   for(int i=0;i<104;i++){
     float a=i*2.41f+f*.008f;
     float j=rnd(i+77),r=(.164f+.334f*rnd(i*71))*small;
     V shift={1.2f*cos(a)*j,.422f*sin(i*.219f)+.044f*cos(a),.517f*sin(a)};
     puff(d,cloud+shift*small,V{1.28f,.724f,.933f}*r,i,17);
   }
   for(int i=0;i<711&&k.rain>.014f;i++){
     float t=frac(.073f*f+rnd(79*i+8));
     float x=cloud.x+small*(1.297f*bipolar(31*i+3)-t*.633f);
     V p={x,2.281f-t*2.179f,-.623f+.811f*bipolar(i*9)};
     d.bar(CLAY,p,p+V{-.037f,-.137f,0},.004f*k.rain,rgb(0x99cfea),4,.001f);
   }
   if(k.lightning>.001f){
    V c=cloud+V{-.278f,-.074f,.429f}*small;
    V a=mix(c,V{-2.122f,.027f,-.233f},small);
    bolt(d,c,a,.026f*k.lightning,f,1);
    bolt(d,mix(c,a,.42f),mix(c,a,.831f)-X*(.493f*small),.014f*k.lightning,f,2);
   }
 }
 // Successively smaller lobes of the same storm wrap the mouth in a helix.
 if(!control){
   float low=1-s(36,61,f),high=1-s(55,108,f);
   if(high>low)for(int j=0;j<168;j++){
     float t=frac(.01191f*j-.031f*f);
     if(t<low||t>high)continue;
     float size=min(s(low,low+.083f,t),s(high,high-.106f,t));
     float r=(.016f+.214f*t)*size;
     if(r<.002f)continue;
     float a=31*t+f*.314f+j*2.39f;
     V axis=spine(t+.0001f)-spine(t-.0001f);
     M U=orient(axis,Y);
     V pos=spine(t)+(U.x*cos(a)+U.y*sin(a))*r*.686f;
     puff(d,pos,V{r*1.17f,r,r*.916f}*(.664f+.623f*rnd(j)),j,18);
   }

 }
 if(f>=59&&!control){
   float release=s(59,71,f),drag=s(73,108,f);
   V root=mix(origin,b.L({-.184f,-.109f,.037f}),k.shut);
   V tip=root+V{-.673f-.343f*k.shut,.039f+.134f*sin(.496f*f)-.181f*k.shut,.196f+.046f*sin(.291f*f)};
   V joint=mix(root,tip,.381f)+Y*(.12f*sin(f*.241f));
   V start=mix(root,joint,release);
   bolt(d,root,start,.009f+.004f*k.shut,f,11,6);
   bolt(d,start,mix(root,tip,release),.006f+.005f*k.shut,f,14,7);
   bolt(d,start,start+V{-.229f,.151f-.359f*drag,.161f}*release,.005f,f,19,6);
 }
}
void interior(Ride&b){
 auto&k=b.k;Stage&d=k.d;float f=k.f;
 if(control||k.open<.023f)return;
 int start=d.faces.size();
 auto P=[&](V q){return b.L(q);};
 d.apertureMask(84,[&](float t){return P({.174f*spow(cos(t*tau),.298f),.008f+.099f*spow(sin(t*tau),.298f),.014f});});
 d.entryPlane(P({0,0,.014f}),b.G.z);
 d.box(BRIGHT,P({0,0,-2.111f}),{3,3,.031f},rgb(0x7ab9d8),b.G);
 for(int j=0;j<3;j++)d.grid(LEAF,71,14,[&](float u,float v){
    float x=u*1.3f-.65f;
    float h=-.076f+.021f*j+.019f*sin(21*x+3*j)+.006f*noise2(x*87,j);
    V p={x,h-.391f*v,-.246f-.198f*j};
    return Vertex{P(p),mix(lime,blue,.31f*(j+v)),p};});
 V mill={.116f,-.072f,-.356f};
 d.bar(CLAY,P(mill),P(mill+Y*.128f),.029f,paper,14,.016f);
 d.bar(CLOTH,P(mill+Y*.128f),P(mill+Y*.157f),.023f,tomato,14,.0004f);
 d.box(WOOD,P(mill+V{0,.017f,.028f}),{.007f,.019f,.001f},navy,b.G);
 for(int j=0;j<3;j++)d.box(WOOD,P(mill+V{.001f,.047f+j*.019f,.023f}),{.004f,.006f,.003f},blue,b.G);
 for(int j=0;j<3;j++){
   V home={-.063f+j*.044f,-.069f+.008f*j,-.542f};
   d.box(CLAY,P(home),{.016f,.026f,.018f},paper,b.G);
   for(float side:{-1.f,1.f})d.box(CLOTH,P(home+V{side*.011f,.029f,0}),{.017f,.003f,.023f},tomato,b.G*rz(-side*.716f));
   d.box(WOOD,P(home+V{0,.011f,.021f}),{.006f,.011f,.003f},navy,b.G);
 }
 V hub=mill+V{0,.106f,.024f};
 for(int i=0;i<4;i++){
   M R=rz(.121f*f+i*pi*.5f);
   d.bar(WOOD,P(hub),P(hub+R.x*.084f),.002f,navy,6);
   d.box(CLOTH,P(hub+R*V{.051f,.009f,0}),{.031f,.009f,.002f},paper,b.G*R);
   for(int j=0;j<4;j++)d.bar(WOOD,P(hub+R*V{.026f+.015f*j,.002f,.002f}),P(hub+R*V{.026f+.015f*j,.019f,.002f}),.001f,copper,5);
 }
 for(int j=0;j<17;j++){
    float x=-.267f+j*.031f;
    V p={x,-.079f+.025f*sin(17*x)+.007f*bipolar(j),-.323f-.019f*rnd(j)};
    float h=.026f+.018f*rnd(j);
    d.bar(WOOD,P(p-Y*.011f),P(p+Y*h),.002f,hair,6,.001f);
    for(int i=0;i<3;i++)d.bar(LEAF,P(p+Y*(.005f+i*.008f)),P(p+Y*(.681f*h+i*.008f)),.012f-i*.0019f,mix(navy,blue,.57f),8,.001f);
 }
 for(int i=0;i<64;i++){
   float t=frac(.021f*f+i*.616f);
   V p={-.133f+.411f*t,-.043f+.231f*sin(t*1.416f),-.029f-.758f*t};
   float r=(.009f+.079f*t)*(.701f+.514f*rnd(i));
   puff(d,P(p+V{0,r*bipolar(i*2),r*bipolar(i)}),V{1.393f,.717f,.91f}*r,i,19);
 }
 if(f>58){
   V tip=P({-.029f,.051f,-.261f});
   bolt(d,mouth(b),tip,.005f,f,7,9);
   bolt(d,tip,P({.061f,-.062f,-.259f}),.004f,f,70,7);
 }
 d.through(start);
}
void meadow(Ride&b){
 Stage&d=b.d;float D=b.dist;
 d.grid(WOOD,47,18,[&](float u,float v){
   V p={u*28-14,0,3.6f*v-1.911f};
   return Vertex{p,rgb(0x84615a),p+X*D};});
 for(float side:{-1.f,1.f})d.grid(LEAF,128,22,[&](float u,float v){
   float x=u*58-29;
   float h=.127f+.633f*noise2((x+D)*.331f,v*3);
   V p={x,.017f+v*h,side*(1.63f+v*9)};
   return Vertex{p,mix(rgb(0x63853f),lime,noise2(.243f*(x+D),v*7)*.594f+.491f),p+X*D};});
 for(int j=0;j<3;j++)d.grid(LEAF,141,17,[&](float u,float v){
   float x=u*115-36;
   V p={x-D,.612f+j*.473f+(1+j)*.659f*noise2(x*.114f,j)-v*4,-10-6.f*j};
   return Vertex{p,mix(rgb(0x46774f),blue,j*.241f),p};});
 for(int i=-7;i<43;i++){
   float x=i*1.331f-D;
   if(abs(x)>14)continue;
   d.box(WOOD,{x,.34f,-1.622f},{.038f,.411f,.051f},paper,rz(.036f*bipolar(i)));
   for(float h:{.266f,.564f})d.box(WOOD,{x+.666f,h,-1.621f},{.687f,.036f,.03f},paper);
   for(int j=0;j<24;j++){
     int id=i*71+j;
     V p={x+1.333f*rnd(id),0,-1.762f-1.871f*rnd(412*id)};
     float g=.26f+.567f*rnd(id*11);
     V head=p+V{.127f*sin(id-b.f*.316f),g,0};
     d.bar(LEAF,p,head,.012f,blue,6,.005f);
     for(float side:{-1.f,1.f})d.ell(LEAF,mix(p,head,.54f)+X*.053f*side,{.096f,.037f,.034f},rgb(0x528946),rz(.459f*side),7);
     V colour=id%4?flash:tomato;
     d.ell(CLOTH,head,{.059f,.053f,.041f},colour,rz(id),8);
     if(abs(x)<8&&j%2==0)for(int n=0;n<6;n++){
       M B=rz(tau*n/6);
       d.ell(CLAY,head+B.x*.069f,{.047f,.033f,.031f},paper,B,7);
     }
   }
 }
}
}
V cSky(Stage&d,float x,float y){
 V v=d.ray(x,y);float t=s(46,122,d.frame);
 V low=mix(rgb(0x7b8199),rgb(0xffebb2),t),high=mix(rgb(0x3c5776),rgb(0x24b1da),t);
 return mix(low,high,s(.041f,.366f,v.y));
}
V cShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 bool second=m>=100;m%=100;if(m==BRIGHT)return c;
 float fill=s(48,117,d.frame);
 float N=dot(n,d.lamp),shadow=!second&&N>.0f?d.shade(p,n):1;
 float key=shadow*sat(N);
 float glint=pow16(sat(dot(norm(d.lamp+eye),n)));
 float rim=pow4(1-sat(dot(eye,n)));
 if(m==FOG+60){
   float grain=noise(uv*13.1f)+.307f*noise(uv*61.81f);
   float w=s(-.751f,.913f,N+.391f*grain);
   float flash=.431f*pulse(9,11,12,15,d.frame)+pulse(37,40,42,46,d.frame)+.576f*pulse(76,80,83,89,d.frame);
   return c*(.393f+.943f*w)+V{118,131,197}*(.271f*rim+.242f*w+.23f*glint+.251f*flash);
 }
 float oc=z<d.focus+1.119f?d.ao(x,y,n,z):1;
 if(m==WOOD||m==LEAF)c=c*(1+.121f*noise(uv*8)+.064f*noise(uv*44));
 if(m==CLOTH)c=c*(1+.051f*noise(uv*179));
 V tone=c*(V{.576f,.643f,.749f}+V{.067f,.064f,.123f}*n.y+V{.684f,.499f,.244f}*(key*(.831f+.432f*fill)));
 float gloss=m==METAL||m==GOLD?.73f:m==CLOTH?.214f:.097f;
 tone=tone*oc+V{215,227,246}*(shadow*glint*gloss+.147f*rim);
 tone+=V{43,56,113}*(pow4(sat(dot(n,norm(V{-.67f,.289f,.311f}))))*(1-fill));
 return mix(tone,rgb(0xb1c8d9),s(2,16,z-d.focus)*.671f);
}
void cScene(Stage&d){
 gale::Storm k(d);gale::Ride b(k);float f=d.frame;
 float in=s(7,51,f),macro=s(47,81,f),out=s(91,139,f);
 V aim=mix(V{-.921f,1.476f,0},V{-.29f,1.528f,.139f},in);
 aim=mix(aim,b.pocket+V{-.049f,.016f,.021f},macro);
 aim=mix(aim,V{-.091f,1.155f,.057f},out);
 V view=aim+V{.746f-.361f*in-.431f*macro+1.591f*out,.351f-.421f*in-.018f*macro+.193f*out,6.143f-2.064f*in-2.111f*macro+2.815f*out};
 float width=6.691f-3.766f*in-2.159f*macro+3.814f*out;
 d.view(view,aim,width,aim,7.31f,.052f-.116f*in+.124f*macro-.091f*out);
 d.sun({.751f,1,.693f},{0,1,.221f},max(width,1.44f));d.softness=.068f;d.keep=.216f;
 d.grain=.997f;d.bloom=.114f;d.vignette=.352f;d.exposure=1.111f+.16f*k.lightning;
 gale::meadow(b);b.draw();gale::weather(b);gale::interior(b);
}
void cFinish(Stage&d){
 int w=d.w,h=d.h;
 for(int i=0;i<w*h;i++){
   V a=d.image[i];
   d.work[i]=a*s(269,357,a.x);
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=x+w*y;
   V glow{};
   for(auto t:Stage::taps){
     int a=x+int(t.x*.011f*w),b=y+int(t.y*.011f*w);
     if(a<0||b<0||a>=w||b>=h)continue;
     glow+=d.work[a+b*w];
   }
   d.image[i]+=glow*V{.011f,.023f,.086f};
 }
}
