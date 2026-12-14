// Cadence. Two cycling clocks in one exposure. X is the road axis.
namespace road{
V navy=rgb(0x101533),flash=rgb(0xffca15),tomato=rgb(0xf34b26),mint=rgb(0x65ede6),tyre=rgb(0x151326),grey=rgb(0xc7d6df),steel=rgb(0x618ba6),brown=rgb(0x974734),salmon=rgb(0xee9561);
// Ease into the downhill sprint. Integrate one relative distance for both tyres and the road.
float sprint(float t){
 float u=max(0.f,t-89);
 return .14f*(u-5.f*(1.f-expf(-u/5.f)));
}
struct Ride{
 Stage& d;
 bool big;
 float f,scale,x0,dist,phase,moment,pose,duck,flick,look,drop,pitch,lean,crankY,wheel,ang;
 V base,paint,cloth,skin,pelvis,shoulder,head,bar;
 M A,B;
 Ride(Stage&d,bool big):d(d),big(big),f(d.frame){
  scale=big?3.91f:1;
  x0=big?.48f-(f-79)*.073f-sprint(f):0;
  base={x0,0,big?-.785f:0};
  wheel=big?.424f:.345f;
  crankY=big?.618f:.328f;
  dist=f*(big?.438f:.511f)+(big?0:sprint(f));
  phase=dist/(scale*wheel);
  float stride=(control|| (f>=63&&f<=94))?1:(big?3:2);
  moment=fmodf(f,stride);
  // Stagger the carried weight. Keep the gearing and the point of tyre contact on singles.
  pose=f-moment;
  auto crank=[&](float t){return (big?pi*.5f:17.68f)+(t-79)*(big?.103f:.301f)+(big?0:.589f*sprint(t));};
  ang=crank(f);
  float wind=crank(pose);
  duck=big?0:pulse(56,71,86,100,pose);
  flick=big?-1.18f*pulse(1,10,13,22,pose):pulse(32,49,54,61,pose)+.56f*pulse(110,121,129,140,pose);
  look=big?0:pulse(108,120,126,138,pose);
  drop=big?0:pulse(108,118,122,132,pose);
  pitch=(big?.66f:.722f)+.102f*cosf(wind)+.058f*sinf(wind*2)+.045f*flick-.544f*duck-.25f*drop;
  lean=.161f*sin(wind-.43f)+.41f*drop;
  float seat=big?1.169f:.979f;
  pelvis={-.184f,seat+.082f+.038f*sin(2*wind)+.035f*(1-duck),.038f*cos(wind)};
  shoulder=pelvis+V{.532f*cosf(pitch),.532f*sinf(pitch),.032f*cos(wind)+.082f*lean};
  head=shoulder+V{.151f+.061f*duck,.136f-.054f*duck+.022f*sinf(wind*2)+.057f*flick,.018f*cos(wind)}+V{-.164f,.054f,.071f}*look;
  bar={.455f,big?1.116f:.943f,0};
  A=rz(pitch)*rx(lean);
  B=ry(-.21f-.59f*flick-1.85f*look+(big?1.31f*flick:0.f))*rz(-.15f+(big?.39f:.74f)*flick-.27f*duck+.11f*sin(wind+.6f))*rx(.46f*lean);
  skin=big?brown:salmon;paint=big?mint:tomato;cloth=big?tomato:flash;
 }
 V P(V p)const{return base+p*scale;}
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
   pole(post-Y*.127f,headtube,.032f,paint);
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
      d.path(METAL,P(grip),P(grip+V{.15f,-.03f,0}),P(grip+V{.11f,-.191f,0}),P(grip+V{-.043f,-.159f,0}),.021f*scale,.017f*scale,big?navy:rgb(0x5ededa));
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
     return Vertex{P(pedalpos+p),p.y<.031f?navy:(big?tomato:grey),p};});
   for(int j=0;j<3;j++){
     d.tube(CLOTH,12,6,[&](float t){float a=t*1.68f-.24f;return P(pedalpos+V{-.063f+j*.028f-.029f*t,.069f+.053f*sinf(a),.062f*side*cosf(a)});},big?white:navy,.006f*scale);
   }
   d.loft(CLOTH,18,15,[&](float t){
     V p=mix(hip,knee,t);
     V col=(t<.61f)?navy:(t<.74f?paint:skin);
     float r=keys<float>({.092f,.114f,.092f,.082f,.069f,.057f},t);
     return Vertex{P(p),col,V{r,.82f*r,0}*scale};});
   ell(knee,{.067f,.064f,.052f},skin);
   d.loft(CLOTH,21,14,[&](float t){
     float r=keys<float>({.053f,.065f,.072f,.055f,.038f,.039f},t);
     return Vertex{P(mix(knee,ankle,t)-X*(.018f*sinf(t*pi))),t<.54f?skin:(t>.66f&&t<.77f?paint:grey),gray(r*scale)};
   });
 }
 void arm(float side){
   V upper=shoulder+V{-.05f-.07f*drop*side,-.013f-.061f*drop*side,.127f*side},grip=bar+Z*(.203f*side),wrist=grip+V{-.062f,.049f,0};
   V elbow=ik(upper,wrist,.331f,.32f,V{-.66f,-.72f,(.384f+.51f*duck)*side});
   ell(upper,{.112f,.099f,.082f},cloth,A,CLOTH);
   d.loft(CLOTH,16,13,[&](float t){
     float r=keys<float>({.093f,.078f,.062f,.043f},t);
     return Vertex{P(mix(upper,elbow,t)),t<.47f?cloth:t<.6f?navy:skin,gray(r*scale)};
   });
   ell(elbow,gray(.046f),skin);
   d.loft(HIDE,11,12,[&](float t){float r=keys<float>({.042f,.057f,.047f,.031f},t);
    return Vertex{P(mix(elbow,wrist,t)),skin,gray(r*scale)};});
   ell(grip+V{-.021f,.031f,0},{.079f,.036f,.061f},navy,rz(-.41f),CLOTH);
   for(int i=0;i<4;i++){
     V p=grip+Z*((i-1.5f)*.022f);
     d.path(CLOTH,P(p+V{-.035f,.039f,0}),P(p+V{.047f,.054f,0}),P(p+V{.065f,-.025f,0}),P(p+V{.022f,-.032f,0}),.014f*scale,.01f*scale,navy,8,6);
   }
   ell(grip+V{-.031f,-.008f,-.044f*side},{.031f,.021f,.018f},navy,rz(.612f),CLOTH,11);
 }
 void rider(){
   ell(pelvis,{.168f,.152f,.156f},navy,A,CLOTH);
   d.loft(CLOTH,32,22,[&](float t){
     float r=keys<float>({.122f,.12f,.141f,.152f,.141f,.088f},t);
     V c=(t<.12f||(t>.79f&&t<.86f))?navy:(t>.66f&&t<.76f)?white:cloth;
     return Vertex{P(mix(pelvis,shoulder,t)+Y*.03f*sin(t*pi)),c,V{r,.046f*sin(t*pi)+r,0}*scale};});
   for(float side:{-1.f,1.f}){leg(side);arm(side);}
   pole(shoulder,head,.077f,skin,HIDE);
   auto H=[&](V p){return head+B*p;};
   d.globe(HIDE,29,21,[&](V q,float u,float v){
      V p=q*V{.139f,.161f,.122f};p.x+=.046f*sq(min(q.y,0.f));
      p.z*=1-.24f*sq(min(q.y,0.f));return Vertex{P(H(p)),skin,p};
   });
   ell(H({.132f,-.035f,0}),{.036f,.024f,.029f},skin,B*rz(-.58f));
   d.tube(MATTE,14,6,[&](float u){float a=(u-.5f)*.74f;return P(H({.137f*cosf(a),-.08f+.051f*a*a,.122f*sinf(a)}));},navy,.006f*scale);
   d.tube(MATTE,15,6,[&](float u){float a=(u-.5f)*3.52f;return P(H({.162f*cosf(a)+.005f,.057f+.021f*sq(a),.136f*sinf(a)}));},navy,.01f*scale);
   // One reflective wraparound visor, shell slotted along the direction of travel.
   d.grid(GLAZE,36,10,[&](float u,float v){
      float a=(u-.5f)*3.52f;
      V p={.162f*cosf(a)+.005f,.064f-.111f*v+.021f*sq(a),.136f*sinf(a)};
      return Vertex{P(H(p)),v>.83f?paint:navy,p};});
   for(float side:{-1.f,1.f}){
    ell(H({-.052f,-.032f,.114f*side}),{.033f,.048f,.019f},skin,B);
    pole(H({-.112f,.054f,.098f*side}),H({.016f,-.142f,.086f*side}),.011f,navy);
    pole(H({.081f,.048f,.11f*side}),H({.016f,-.142f,.086f*side}),.01f,navy);
   }
   d.globe(CLOTH,47,22,[&](V q,float u,float v){
     V p={-.044f+q.x*.238f,.094f+q.y*.114f+.024f*q.x,.162f*q.z};
     V c=q.y<-.34f?navy:abs(q.z)<.27f?paint:cloth;
     return Vertex{P(H(p)),c,p};});
   for(float side:{-1.f,1.f})for(int i=0;i<3;i++){
     float a=i*.08f-.146f;
     ell(H({a,.113f+.015f*i,side*(.155f-.019f*abs(i-1))}),{.054f,.014f,.011f},navy,B*rz(.31f),MATTE,13);
   }
   if(big){
    // Two taped tails pick out the slower clock while the cranks are still visible.
    for(int j=0;j<2;j++)d.grid(CLOTH,4,38,[&](float u,float t){
      float a=pose*.328f-7*t+j;
      V p=shoulder+V{-.058f-.82f*t,.067f+.053f*u+.126f*t*sin(a)+.211f*sin(t*pi),-.011f+.061f*j+.121f*t*cosf(a)};
      return Vertex{P(p),t>.68f&&t<.81f?white:tomato,p};});
   }else{
    V pack=mix(pelvis,shoulder,.342f)+A.y*.264f;
    d.box(CLOTH,P(pack),{.209f,.123f,.174f},tomato,A);
    d.box(CLOTH,P(pack+A.y*.11f),{.214f,.028f,.181f},flash,A);
    for(float r:{-.138f,.138f})d.box(CLOTH,P(pack+A.x*r),{.019f,.141f,.184f},navy,A);
    d.box(CLOTH,P(pack+A.z*.178f),{.083f,.046f,.006f},white,A);
    for(float dir:{-1.f,1.f}) pole(pack+A.z*.185f+A.x*.08f*dir+A.y*.042f,pack+A.z*.185f-Y*.005f,.006f,tomato);
    // Scarf shares the held torso's exposure while the freewheels continue.
    for(int j=0;j<2;j++)d.grid(CLOTH,4,34,[&](float u,float t){
     float a=pose*.569f-9*t+1.4f*j;
     V p=mix(H({-.101f,0,.016f}),shoulder+V{-.063f,.056f,.039f},look)+V{-(1.08f+.123f*j)*t,.011f+.111f*t*sin(a)+.052f*u+(.259f-.061f*look)*sin(t*pi)+.07f*duck*t,.034f*j+.091f*cos(a)*t+.29f*look*s(.052f,.28f,t)+.468f*duck*s(.012f,.36f,t)};
     return Vertex{P(p),t>.81f&&t<.94f?white:tomato,p};
    });
   }
 }
 void draw(){cycle();rider();}
};
void scenery(Stage&d){
 float f=d.frame,D=f*.511f+sprint(f);
 V snow=rgb(0xe9f3f5),shade=rgb(0x7496bc),ice=rgb(0x3f718e);
 d.grid(WOOD,80,25,[&](float u,float v){
  V p={42*u-20,0,18*v-14};return Vertex{p,rgb(0x323b56),p+X*D};});
 for(int j=0;j<3;j++){
  float z=j==2?1.45f:-2.91f+j*.13f;
  d.box(MATTE,{0,.005f,z},{30,.004f,.037f},j?white:flash);
 }
 for(int j=-1;j<23;j++){
  float x=4.45f*j-D;
  if(abs(x)>23)continue;
  d.box(MATTE,{x,.002f,-.38f},{.97f,.005f,.061f},white);
  if(j>3&&j<13)continue;
  d.box(METAL,{x,.364f,-3.328f},{.067f,.41f,.059f},grey);
  d.box(MATTE,{x,.645f,-3.328f},{.073f,.088f,.064f},tomato);
  d.bar(METAL,{x,.411f,-3.332f},{x+4.45f,.411f,-3.332f},.016f,steel);
 }
 // A snowshed bored through the ridge in overlapping scallops, open on the camera side.
 for(int j=0;j<34;j++){
  float x=13.45f+j*1.306f-D;
  if(abs(x)>25)continue;
  d.grid(HIDE,7,47,[&](float u,float v){
    float a=v*2.223f-.121f,xx=x+u*1.306f;
    float r=4.32f+.157f*sin(u*pi)+.094f*noise2((xx+D)*.74f,v*16);
    V p={xx,.262f+1.94f*r*sinf(a),-r*cosf(a)-.66f};
    return Vertex{p,mix(snow,shade,.41f*pow4(v)+.12f*u),p+X*D};
  });
  if(j%3==0){
   d.path(MATTE,{x,.03f,-4.841f},{x,2,-4.826f},{x,4.91f,-4.05f},{x,6.49f,-3.22f},.054f,.032f,mint);
   d.box(BRIGHT,{x,1.16f,-4.654f},{.135f,.06f,.052f},rgb(0xffb03c)*1.45f);
  }
  if(j==0||j==33){
   d.grid(HIDE,9,55,[&](float u,float v){
    float a=v*2.223f-.121f,xx=x+(j?1.306f:0)+u*(j?3:-3);
    float r=4.32f+9*u+.12f*noise2(xx+D,v*18);
    V p={xx,.262f+1.94f*r*sinf(a),-r*cosf(a)-.66f};
    return Vertex{p,snow,p+X*D};});
  }
 }
 for(int i=0;i<3;i++)d.grid(MATTE,170,25,[&](float u,float v){
   float xx=u*180-43;
   float height=1.3f+2.23f*i+(1.14f+i)*noise2(xx*.099f,i)+.56f*noise2(xx*.42f,i);
   V p={xx-D,height-8*v,-12-9.f*i+3*v};
   return Vertex{p,mix(snow,ice,s(.08f,.38f,v+.097f*noise2(xx*.8f,v*3))),p+X*D};});
 // Plumes of hammered snow detached from the wall pass behind the rear wheel.
 float x0=.48f-(f-79)*.073f-sprint(f);
 for(int i=0;i<152;i++){
   float t=frac(.046f*f+rnd(i*12+2));
   V p={x0-1.83f-5*t,.092f+(2.2f+1.7f*rnd(i*12+8))*t*(1-t),-2.3f+.91f*bipolar(13*i+5)*t};
   float amount=pulse(11,16,56,60,p.x+D);
   if(amount>.015f)d.ell(MATTE,p,V{.081f,.042f,.048f}*(amount*(.38f+rnd(i*8))),snow,rz(i+t*16),7);
 }
}
}
V bSky(Stage&d,float x,float y){
 V v=d.ray(x,y);
 return mix(rgb(0xffdfad),rgb(0x34b5e4),s(.014f,.352f,v.y));
}
V bShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float N=dot(n,d.lamp),sh=z<d.focus+2.79f&&N>-.27f?d.shade(p,n):1;
 float diffuse=s(-.28f,.91f,N)*sh;
 float t=d.frame*.511f+road::sprint(d.frame)+p.x;
 float cave=pulse(12,19,53,58,t);
 float band=.07f+.93f*s(-.08f,.47f,cosf(t*.866f-.51f*p.y+.32f*p.z));
 float stripe=mix(1.f,band,cave);
 float spec=pow16(sat(dot(n,norm(eye+d.lamp))));
 V r=reflect(-eye,n);
 float rim=pow4(1-sat(dot(n,eye)));
 if(m==GLAZE){
   V dark=rgb(0x132560);
   c=mix(dark,rgb(0x216193),s(.02f,.47f,r.y));
   c+=V{43,67,73}*s(.084f,.013f,abs(r.y-.39f));
 }
 if(m==WOOD){
   c=c*(1+.127f*noise(uv*67)+.087f*noise(uv*6));
   spec+=.21f*pow4(1-sat(dot(eye,n)));
 }
 if(m==HIDE&&c.z>160) {
   c=c*(1+.063f*noise(uv*4.6f)+.052f*noise(uv*17));
   c=mix(c,rgb(0x768cbc),.31f*s(-.1f,-.9f,n.y));
 }
 if(m==CLOTH)c=c*(1+.038f*noise(uv*83));
 float oc=m==WOOD||z<d.focus+1.1f?d.ao(x,y,n,z):1;
 V lit=c*(V{.72f,.77f,.791f}+V{.073f,.091f,.091f}*n.y+V{.656f,.491f,.244f}*(stripe*diffuse))*oc;
 lit+=V{249,211,181}*(spec*(m==METAL?.64f:.161f)*sh*stripe+rim*.074f);
 if(m==METAL||m==GLAZE)lit+=V{.56f,.82f,1}*(56*pow8(sat(1-abs(r.y-.24f))));
 lit+=V{.39f,.86f,1}*(pow4(sat(dot(n,norm(V{.67f,.45f,-.41f}))))*52);
 return mix(lit,rgb(0x9ae8ff),s(3,25,z-d.focus)*.63f);
}
void bScene(Stage&d){
 float f=d.frame;
 float wide=s(4,51,f),close=s(42,77,f),exit=s(83,140,f);
 float x=3.33f-3.26f*wide-.21f*exit,y=3.93f-2.93f*wide-.094f*close+.038f*exit;
 float width=19.1f-14.55f*wide-.54f*close+1.03f*exit;
 V target{x,y,-.21f};
 d.view(target+V{1.12f-1.54f*wide+3.81f*exit,-.52f+.29f*wide+.43f*exit,14.91f-9.33f*wide-.84f*close},target,width,{0,.99f,.11f},12,-.012f-.056f*wide+.108f*exit);
 d.sun({-.67f,1,.53f},{x,y,0},width+2.12f);d.softness=.021f;
 d.vignette=.29f;d.grain=1.33f;d.bloom=.129f;d.exposure=1.067f;
 road::scenery(d);road::Ride(d,true).draw();road::Ride(d,false).draw();
}
void bFinish(Stage&d){
 // The wall runs on a short exposure. A rolling contour should stay sharp on each held drawing.
 int w=d.w,h=d.h;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x; float z=d.depths[i].z;
   float r=s(1.65f,4.1f,z-d.focus)*w*.012f;
   if(r<.5f)continue;
   V col=d.image[i];float weight=1;
   for(int j=-6;j<=6;j++){
     int q=clamp(x+int(j*r/6),0,w-1)+w*y;
     if(d.depths[q].z>d.focus+1.65f){col+=d.image[q];weight++;}
   }
   d.work[i]=col/weight;
 }
 for(int i=0;i<w*h;i++)if(s(1.65f,4.1f,d.depths[i].z-d.focus)*w*.012f>=.5f)d.image[i]=d.work[i];
}
