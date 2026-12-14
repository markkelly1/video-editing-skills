#pragma once
// Matched deformation: the same off-centre ridge lives in two meshes.
struct FilmA : Stage {
 using Stage::Stage;
 enum {SEA=SPECIAL, TABLE, SKIN, COAST};
 float f,hx,raise,stroke,release;V solar;
 float push(float k){return -1.76f+3.51f*s(17,102,k);}
 float pressure(float x, float t, bool sea){
   return sea&&control?0:s(-.18f,.08f,push(t-(sea?3:0))-x+.39f)*s(13,29,t);
 }
 float fold(float x,float v,float t,bool sea){
   float k=pressure(x,t,sea);
   float saddle=.78f+.22f*cs(x*2-.72f)+.047f*sn(8*x+.3f*t*.04f);
   float r=bell(v,0,.81f)*saddle+.13f*bell(v,1.46f,.43f)*(.8f+.2f*sn(8*x));
   return r*(1-k)*s(1.7f,1.03f,abs(x))*(1+.19f*k);
 }
 float ridge(float x){return .15f*cs(4*x)+.07f*sn(7*x);}
 V crests(float x,float v,float t){
   float u=x/2.79f,j=v-ridge(u);
   float a=fold(u,j,t,true);
   float rough=fb(x*2.5f,v*3.3f-.017f*t,3);
   float z=-4.1f+v*.93f+a*(.15f+.85f*s(-.76f,-.1f,j));
   return {x,.038f+2.49f*a+rough*(.045f+.195f*a)+.015f*sn(5*v+t*.11f),z};
 }
 V background(float x,float y)override{
   V d=ray(x,y);float k=len(d-solar);
   float c=fb(6*d.x+.0009f*f,17*d.y+.3f*cs(9*d.x));
   V col=mix(rgb(0xffecbb),rgb(0x399dd0),s(-.04f,.21f,d.y));
   col=mix(col,rgb(0xfff7eb),s(.08f,.53f,c+fb(d.x*2,d.y*10)*.36f)*.87f);
   return col+V{1,.72f,.39f}*(84*bell(k/.17f)+206*s(.039f,.035f,k));
 }
 V custom(int m,V p,V n,V eye,V col,V uv,int x,int y,float z)override{
   if(m==SEA){
     float u=uv.x,v=uv.y,a=sat(uv.z);
     float wav=fb(u*3.51f,2.84f*v-.016f*f,3);
     float wisp=fb(10*u+wav*2,5*v-.023f*f+wav*1.58f);
     float tangle=noise2(22*u,20*v-.044f*f);
     float flat=fb(u*4+wav,v*13-.029f*f,3);
     float wake=s(118,122,f)*bell(len(V{p.x+.22f,0,p.z+3.09f}),.29f+.057f*(f-121),.18f);
     if(!control)flat+=wake*(.38f+.55f*wisp);
     n=norm(n+V{.088f*wisp+.086f*wav,.039f*tangle,.20f*flat+.06f*wisp});
     float rim=1-sat(dot(n,eye)),hi=sat(dot(reflect(-eye,n),solar));
     float hollow=s(.2f,.79f,a+.14f*wav+.08f*wisp);
     V glass=mix(rgb(0x064570),rgb(0x0ebbba),hollow);
     glass=mix(glass,rgb(0x84edcf),s(.70f,1.1f,a+.28f*wav+.09f*wisp));
     glass+=rgb(0x0996ab)*((.22f+.26f*sat(n.y)+.36f*wav)*s(.36f,.01f,a));
     V c=glass*(.85f+.34f*wav+.11f*flat+.055f*tangle);
     V sky=mix(rgb(0x97dcf1),rgb(0xffefbf),bell((eye.x+solar.x)/.29f)*.88f);
     c=mix(c,sky,sq(rim)*.76f);
     float lips=s(.69f,.88f,1-abs(v-ridge(u/2.79f))*.79f+.31f*wav+.21f*wisp+.11f*tangle)*s(.08f,.23f,a);
     float ribbons=s(.51f,.85f,.53f*wav+.63f*wisp+.38f*tangle+.24f*a);
     float foam=max(lips,ribbons);if(!control)foam=max(foam,wake*sat(.52f+wav+tangle));
     c=mix(c,mix(rgb(0x86d6de),rgb(0xfffdec),s(-.5f,.29f,tangle+.92f*wisp+1.15f*n.y)),foam);
     c+=V{1,.8f,.49f}*(43*pow16(hi)+375*pow16(pow16(hi)));
     return mix(c,rgb(0xffebc4),s(9,35,z)*.67f);
   }
   if(m==COAST) {
     float m=fb(p.x*3,p.y*2);V c=mix(col,rgb(0x90673f),s(-.25f,.45f,m)*.7f);
     return atmosphere(c*(.66f+.42f*abs(dot(n,lamp))+.13f*m),p,z,0);
   }
   float sh=shade(p,n),ao0=ao(x,y,n,z),d=dot(n,lamp);
   if(m==TABLE){
     float a=uv.x,b=uv.z,q=frac(a*2.36f),r=frac(b*2.36f);
     auto band=[&](float x){return s(.09f,.067f,abs(x-.5f))+.85f*s(.021f,.007f,abs(abs(x-.5f)-.141f));};
     col=mix(rgb(0x056abe),rgb(0xffffff),sat(.61f*band(q)+.84f*band(r)));
     float weave=sn(a*704+sn(b*52))*cs(b*632)+.53f*noise2(450*a,400*b);
     col=col*(1+.055f*weave+.034f*noise2(a*12,b*22));
     float contact=1-.48f*bell((a-hx+.05f)/.59f)*bell((b-2.11f)/.39f)*s(.34f,0,raise);
     return col*sqrt3(V{.23f,.34f,.54f}+V{1.46f,1.17f,.73f}*(sh*sat(d+.08f)))*((.44f+.56f*ao0)*contact);
   }
   float fine=noise(uv*214),spot=noise(uv*41);
   float wrinkle=pow4(sat(cs(uv.x*179+1.7f*sn(uv.z*90)+noise(uv*72))))*bell((uv.x-.2f)/.064f);
   col=mix(col,rgb(0x853e22),s(.62f,.76f,spot+.13f*fine)*.23f)*(1+.032f*fine+.028f*spot-.095f*wrinkle);
   return col*sqrt3(mix(V{.36f,.33f,.41f},V{.64f,.52f,.5f},sat(.8f+n.y))*sq(ao0)+key*(sh*sat(.22f+d)*.64f))
      +rgb(0xff9960)*(.18f*pow4(1-sat(dot(eye,n)))+.06f*pow16(sat(dot(norm(lamp+eye),n))));
 }
 void hand(){
   M R=ry(.13f-.09f*stroke-.25f*s(99,139,f))*rz(.14f*raise-.062f);
   V P{hx,1.143f+raise,2.12f+.055f*sn(.047f*f)+2.5f*s(92,130,f)};
   auto H=[&](V q){return P+R*q;};
   V tan=rgb(0xeaa37e),pink=rgb(0xf29273),gold=rgb(0xffc662);
   // Flatten the pad at contact and taper through the knuckles to the finger webbing.
   grid(SKIN,48,44,[&](float u,float v){
    float a=tau*u;V r=sampleSpline({{-.97f,.175f,.23f},{-.65f,.132f,.188f},{-.40f,.118f,.155f},{-.27f,.123f,.208f},{-.10f,.108f,.235f},{.02f,.084f,.211f},{.105f,.032f,.156f}},v);
    float ridge=pow4(sat(cs(4.2f*pi*sn(a))))*max(0.f,cs(a))*bell((v-.77f)/.21f);
    V q{r.x,spow(cs(a),.78f)*r.y+.018f*ridge+.14f*sq(min(0.f,r.x))+.015f*sn(a),spow(sn(a),.77f)*r.z};
    return Vertex{H(q),tan*(1-.05f*ridge),q};
   },true);
   for(int i=0;i<4;i++){
     float j=i-1.5f,L=(i==0?.397f:i==1?.453f:i==2?.426f:.340f),thick=.055f-.003f*i;
     float curl=.027f*i*raise+.009f*sn(f*.12f+i)*s(103,132,f);
     auto joint=[&](float v){
       return V{-.042f+L*v,.002f-.023f*v-.032f*s(.38f,.95f,v)+.016f*sn(v*pi*2)-curl*sn(v*pi),.101f*j+.046f*j*v+.013f*sn(pi*v)};
     };
     grid(SKIN,18,32,[&](float u,float v){
       float a=tau*u;
       float r=thick*(1.06f-.32f*v+.075f*cs(4.38f*pi*v)-.05f*bell(v,.49f,.022f)) * sqrtf(sat(1-sq(s(.845f,1,v))));
       V q=joint(v)+V{0,r*cs(a),r*sn(a)};
       return Vertex{H(q),mix(tan,pink,s(.43f,.87f,v)*.68f),q};
     },true);
     ell(GLAZE,H(joint(.85f)+Y*(.80f*thick)),{.048f,.009f,.032f-.002f*i},rgb(0xb5392a),R*ry(-.13f*j)*rz(-.14f),20);
     if(i==2){
       for(int d:{-1,1})ring(GOLD,H(joint(.28f)+X*(.013f*d)),R*ry(pi*.5f),.055f,.01f,gold,30,9);
       ell(GOLD,H(joint(.28f)+Y*.053f),{.041f,.02f,.042f},gold,R,18);
       ell(GLAZE,H(joint(.28f)+Y*.069f),{.031f,.024f,.034f},rgb(0x099694),R,20);
     }
   }
   auto thumb=[&](float t){return bez(V{-.305f,-.026f,.076f},V{-.194f,-.018f,.265f},V{-.014f,-.057f,.368f},V{.143f,-.051f,.452f},t);};
   loft(SKIN,28,20,[&](float t){float r=(.101f-.049f*t+.005f*sn(t*13))*sqrtf(sat(1-sq(s(.83f,1,t))));return Vertex{H(thumb(t)),mix(tan,pink,t*.73f),{r*.8f,r,0}};});
   ell(GLAZE,H(thumb(.876f)+V{0,.047f,.002f}),{.052f,.008f,.038f},rgb(0xb5392a),R*ry(-.48f),18);
   grid(CLOTH,64,28,[&](float u,float v){
     float a=tau*u,r=.24f+.095f*v+.021f*cs(12*a+3*v)+.015f*sn(19*v+cs(7*a));
     V q{-.656f-4.4f*v,.069f+.35f*sq(v)+r*cs(a),r*sn(a)+1.16f*v};
     return Vertex{H(q),mix(rgb(0xffedd5),rgb(0xfb502a),s(-.53f,-.42f,cs(31*v+4*sn(7*a)))),q};
   },true);
   for(int i=0;i<3;i++)ring(GOLD,H({-.51f-i*.034f,.05f,0}),R*ry(pi*.5f),.203f+i*.007f,.014f,gold,54,8);
   for(int i=0;i<24;i++)ell(GLAZE,H(V{-.609f,.055f+.206f*sn(i*tau/24),.213f*cs(i*tau/24)}),{.03f,.03f,.03f},rgb(0xffe2a5),{},12);
 }
 void coast(){
   for(int dir:{-1,1}){
    auto h=[&](float x,float z){
      return .06f+3.8f*s(1.8f,11.f,abs(x))*(.68f+.22f*cs(x*2+z)+.29f*fb(x*.5f,z*.65f))+1.65f*fb(x*.63f,z*.52f)*s(1,6,abs(x));
    };
    grid(COAST,100,35,[&](float u,float v){
      float x=dir*(1.3f+u*15),z=-11-v*3-.87f*cs(4*u);
      V p{x,mix(-.4f,h(x,z),s(.04f,.56f,v))-.58f*s(.66f,1,v),z};
      return Vertex{p,rgb(0x435e3b),p};
    });
    for(int i=0;i<188;i++){
      float x=dir*(3.88f+rnd(i+33+dir)*8.2f),z=-12.02f+bipolar(i+173)*1.16f;
      float y=h(x,z)*s(.12f,.63f,(-z-11-.87f*cs((abs(x)-1.3f)/15*4))/3.f);
      if(y<.035f)continue;
      float a=.12f+.15f*rnd(i*181);
      a*=.83f;
      V col=mix(rgb(0xffeebb),rgb(0xffad8b),rnd(i+4));
      V p{x,y-.07f,z+.12f};
      if(i%5==0){
        bar(MATTE,p-Y*.46f,p+Y*.36f,.037f,rgb(0x5f4536));
        ell(LEAF,p+Y*.23f,{.095f,.51f,.11f},rgb(0x253e28),{},10,.08f);continue;
      }
      block(MATTE,p-Y*.81f,{a,.56f,a*.83f},col*.85f,ry(x*.07f));
      block(MATTE,p,{a,.39f,a*.83f},col,ry(x*.07f));
      block(MATTE,p+Y*.395f,{a+.012f,.033f,a*.87f},rgb(0xd0562e),ry(x*.07f));
      for(int d:{-1,1})for(float e:{.24f,.021f,-.193f})block(MATTE,p+ry(x*.07f)*V{a*.48f*d,e,a*.84f},{a*.17f,.066f,.025f},rgb(0x04476b),ry(x*.07f));
      if(i%4==0)block(MATTE,p+V{a*.65f,.445f,0},{.035f,.085f,.035f},col);
      if(i%7==0)ell(GLAZE,p+V{0,.392f,0},{a,.19f,a},rgb(0x056190),{},14);
    }
   }
   for(int j=0;j<7;j++){
     V p{-4.3f+j*1.58f+.002f*f+.74f*bipolar(j+273),.048f+.016f*sn(j+f*.13f),-9.2f+cs(5*j)*2.74f};
     M R=rz(.12f*sn(f*.045f+j));
     grid(MATTE,8,12,[&](float u,float v){V q{.216f*(1-v)*u,.091f+.586f*v,sn(u*pi)*.121f*(1-v)};return Vertex{p+R*q,j%3==0?rgb(0xe35221):rgb(0xffefbc),q};});
     grid(MATTE,6,10,[&](float u,float v){V q{-.154f*(1-v)*u-.02f,.115f+.4f*v,sn(u*pi)*.063f*(1-v)};return Vertex{p+R*q,rgb(0xfff4d8),q};});
     bar(MATTE,p,p+R*Y*.7f,.009f,rgb(0x554230));
     ell(MATTE,p,{.253f,.07f,.087f},rgb(0xeace82),R,12);
   }
   for(int j=0;j<7;j++){
     V p{3.5f-.037f*f+.57f*j,3.15f+.4f*sn(j)+.2f*cs(f*.079f+j),-11.f+cs(7*j)};
     for(int k:{-1,1})spline(MATTE,p,p+V{.103f*k,.16f,0},p+V{.18f*k,.11f,0},p+V{.26f*k,.115f*sn(j+f*.25f),.06f},rgb(0xfff5df),.036f,.001f,7,4);
   }
 }
 V rider(float t){
   float x=2.54f-.025f*t+.007f*max(0.f,t-74);
   float st=control?t:min(t,54.f);
   V boat=crests(x,ridge(x/2.79f),st);
   if(!control){
    V take=crests(2.54f-.025f*54,ridge((2.54f-.025f*54)/2.79f),54);
    boat.y=mix(boat.y,take.y+.07f*sn((t-54)*.075f),s(52,59,t));
    boat.y=max(-.27f,boat.y-2.88f*sq(max(0.f,(t-86)/38)));
    boat.y+=.31f*s(123,143,t);
   }
   return boat+V{0,.066f,.27f};
 }
 void surfer(){
   V p=rider(f),tan=rgb(0xd88032),red=rgb(0xed1c0e),ink=rgb(0x171323);
   float shock=s(60,76,f),drop=s(91,118,f);
   M B=rz(-.185f+.063f*sn(f*.13f)-.31f*shock+.85f*drop)*ry(-.29f);
   auto A=[&](V q){return p+B*q;};
   grid(MATTE,36,10,[&](float u,float v){
     float a=u*2-1;V q{a*.539f,(.035f+.045f*s(.71f,1,abs(a)))*cs(v*tau)+.143f*pow8(abs(a)),.157f*sn(v*tau)*sqrtf(sat(1-a*a))};
     return Vertex{A(q),abs(a)<.7f?rgb(0xffb318):rgb(0xe02a1c),q};
   },false,true);
   float tall=shock-.54f*drop;
   V hip{.02f,.32f+.091f*tall,0},neck=hip+V{-.098f+.1f*shock,.254f,0};
   for(int d:{-1,1}){
     V foot{.193f*d,.063f,.034f*d},knee=foot+V{-.14f+.079f*tall,.156f+.035f*tall,0};
     ell(HIDE,A(foot),{.095f,.036f,.045f},tan,B,12);
     bar(HIDE,A(foot),A(knee),.029f,tan,9,.047f);bar(HIDE,A(knee),A(hip),.045f,tan,9,.072f);
     bar(MATTE,A(mix(knee,hip,.27f)),A(hip),.074f,ink,10,.082f);
     V arm=neck+X*(.053f*d),elbow=arm+V{d*(.161f-.055f*shock),.032f+.105f*shock,.026f},fist=elbow+V{.174f*d-.03f*shock,.069f*sn(f*.16f)+.147f*shock,.021f};
     bar(HIDE,A(arm),A(elbow),.046f,tan,9,.036f);bar(HIDE,A(elbow),A(fist),.036f,tan,9,.023f);
     ell(HIDE,A(fist),{.038f,.046f,.034f},tan,B,12);
   }
   loft(MATTE,12,12,[&](float t){
      float q=.067f+.032f*t;return Vertex{A(mix(hip,neck,t)),red,{q,q*.83f,0}};});
   V head=neck+V{-.048f,.104f,0};bar(HIDE,A(neck),A(head),.048f,tan);
   ell(HIDE,A(head),{.076f,.101f,.07f},tan,B,16);ell(MATTE,A(head+V{.021f,.049f,0}),{.097f,.097f,.082f},ink,B,20,.045f);
   ell(MATTE,A(head+V{-.048f,.023f,.058f}),{.064f,.024f,.028f},ink,B,14);
 }
 void cup(){
   V p{1.142f,1.041f,3.12f},cream=rgb(0xfff2d3);
   prof(GLAZE,p,{{0,.09f},{.014f,.192f},{.056f,.353f},{.068f,.356f},{.063f,.318f},{.028f,.154f},{.03f,0}},cream,{},60);
   prof(GLAZE,p,{{.033f,.103f},{.05f,.12f},{.076f,.111f},{.095f,.14f},{.21f,.204f},{.344f,.227f},{.35f,.212f},{.19f,.19f},{.09f,.09f}},cream,{},60);
   for(float k:{.302f,.326f})ring(GOLD,p+Y*k,rx(pi/2),.222f,.006f,rgb(0xffc467),60,6);
   prof(GLAZE,p,{{.26f,0},{.26f,.2f},{.265f,.214f}},rgb(0x4b1a07),{},54);
   spline(GLAZE,p+V{.193f,.319f,.01f},p+V{.453f,.36f,.01f},p+V{.353f,.113f,.01f},p+V{.136f,.116f,.01f},cream,.028f);
 }
 void direct()override{
   f=frame;stroke=s(17,102,f);hx=push(f)-1.10f*s(62,99,f)-1.87f*s(94,136,f);
   raise=.29f*s(23,4,f)+.12f*s(94,110,f)-.11f*s(110,138,f);
   view({-.12f+.22f*f/143,2.22f,6},{.07f,1.63f+.08f*sn(pi*f/143)-.29f*s(88,125,f),0},5.94f,{0,1,0},1.25f);
   sun({.62f,1.05f,-.57f},{0,1,1},7.4f);
   solar=norm(V{-.21f,.101f,-1});fogBase=7;fogStart=4;fogEnd=24;fogColour=rgb(0xffe4bf);fogAmount=.68f;
   ambient=.42f;fill=.16f;edge={.57f,.4f,.21f};key={1.18f,1,.79f};grain=2.26f;vignette=.31f;bloom=.066f;
   sky=rgb(0x9dbfdb);ground=rgb(0xffae6e);
   coast();
   grid(SEA,308,155,[&](float u,float v){
     float x=(u*2-1)*7.8f,j=mix(-6.f,5.9f,v)-17*pow8(1-v);
     V p=crests(x,j,f);return Vertex{p,{},V{x,j,p.y/2.56f}};
   });
   grid(TABLE,144,86,[&](float u,float v){
     float x=5.8f*(u-.5f),z=1.36f+v*3.2f,j=(z-2.17f)*2.94f-ridge(x);
     float a=fold(x,j,f,false);
     V q{x,1.04f+a*.293f+.011f*sn(16*z+5*x)*a,z};
     return Vertex{q,{},V{x,0,z}};
   });
   cup();hand();surfer();
 }
 void mist()override{
  for(int i=0;i<4500;i++){
    float x=3.98f*bipolar(i*178+13),life=frac(f*.054f+rnd(481+i)),j=ridge(x/2.79f)+.08f*bipolar(i);
    V p=crests(x,j,f-life*15);float a=s(.13f,1.1f,p.y);
    p+=V{-.34f+.28f*bipolar(i+33),(.39f+.32f*rnd(i+344))*(1-life),-.025f+.23f*bipolar(i+32)}*life;
    float q=.014f+.036f*rnd(i*633);
    splat(p,q,rgb(0xfffdf0),a*.87f*s(.0f,.12f,life)*s(1,.56f,life));
  }
  if(!control&&f>118){
   for(int i=0;i<1240;i++){
    float t=(f-120-4*rnd(i))/22;if(t<=0||t>=1)continue;
    V d=horiz(tau*rnd(i+57));
    V a=rider(123);a.y=.09f;
    float spray=.6f+.4f*cs(5*atan2f(d.x,d.z));
    V p=a+d*((.17f+1.68f*t)*(.53f+.47f*rnd(i*13)))+Y*((2.9f+2.2f*spray)*t*(1-t)*rnd(i+32));
    splat(p,.013f+.061f*rnd(i+11),mix(rgb(0x55cbd9),rgb(0xffffef),rnd(i*327)),s(1,.57f,t));
   }
  }
 }
};
