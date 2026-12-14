#pragma once
namespace updraft{
const V night=C(0x152240),steel=C(0x405276),turq=C(0x188e93),iris=C(0x353067),brass=C(0xce7b3d),cream=C(0xffdfad),paper=C(0xfff5df),ember=V(405,186,81),cool=V(106,221,249),cafe=C(0x511c12),red=C(0xc33826);
float shaft(float t,float y=0){
 float d=pos(-y-.67f);
 return 2.273f*S(.107f,.366f,t-.0032f*d)*S(.82f,.536f,t-.002f*d)*S(34,15,d);
}
float carY(float t){return 2.46f-11.93f*t-10.316f*t*t;}
void bay(Salon& s,int side,float t,float x){
 Local q(s,Frame{{side*x,0,0},X*side,Y,Z});
 s.box({.527,-.189,0},{1.133,.177,3.8},iris,WALL);
 s.box({.05,-.091,0},{.222,.051,3.793},brass,BRASS);
 s.box({.068,-.059,0},{.201,.027,3.793},C(0xa6654c),BARK);
 for(float d:{-1.f,1.f}){
    s.box({.403,.227f,d*1.143f},{.732,.997,1.052f},C(0x163152),WALL);
    s.box({.083,.345f,d*.617f},{.117,1.33,.097},brass,BRASS);
    s.box({.107,.343f,d*.562f},{.061,1.35,.033},C(0x172136),BARK);
    s.box({-.037f,-.217f,d*.469f},{.084,.254,.076},steel,METAL);
    s.box({-.112f,-.127f,d*.713f},{.263,.193,.397},C(0x477d74),METAL);
    for(int k=0;k<24;k++){
       float a=tau*noise(k,side),r=.111f+.067f*noise(k,71);
       V o(-.111f+.088f*randpm(k,76),-.063f,d*.719f+.143f*randpm(k,73));
       V e=o+V(r*sn(a),.043f+.14f*noise(k,13),r*cs(a));
       s.grid(3,5,LEAF,[&](float u,float v){
          V p=mix(o,e,v)+V(-cs(a),0,sn(a))*((u-.5f)*.096f*sn(pi*v));
          p.y+=.066f*sn(pi*v)+.018f*sq(2*u-1);
          return Point(p,k%3?C(0x187c64):C(0x509343));
       });
       if(k%4==0){
          for(int j=0;j<5;j++)s.ell(e+V(.026f*sn(tau*j/5),.0f,.026f*cs(tau*j/5)),{.022,.017,.022},side>0?C(0xff6757):C(0xedba49),CLOTH,8);
          s.ell(e,{.027,.021,.027},cream,LAMP,9);
       }
    }
 }
 s.box({.262,-.125,0},{.482,.057,1.15},C(0x7b4434),BARK);
 s.box({.333,-.082,0},{.229,.037,1.09},night,WALL);
 s.box({.261,.21,-.492},{.261,.741,.108},V(354,171,74),LAMP);
 // The arms disappear under real lintels. Roof lanterns and raised ribs remain visible from above.
 s.box({1.632,.619f,0},{2.923,.391,4.95},night,WALL);
 s.box({.195,.616f,0},{.093,.493,4.96},C(0x38426c),METAL);
 s.box({.188,.862f,0},{.121,.055,4.976},brass,BRASS);
 for(int i=-7;i<=7;i++)s.box({1.62,.821f,i*.331f},{2.83,.046,.024},steel,METAL);
 for(float d:{-1.f,1.f}){
    s.box({.748,.872f,d*.866f},{.608,.115,.773},night,METAL);
    s.box({.748,.941f,d*.866f},{.541,.046,.72},d>0?cool:ember,LAMP);
    for(int j=-2;j<=2;j++)s.box({.748f+.123f*j,.981f,d*.866f},{.026,.026,.741},steel,METAL);
    s.box({.748,.993f,d*.866f},{.583,.02,.043},steel,METAL);
 }
 (void)t;
}
void city(Salon& s,float t,float opening){
 auto span=[&](float h){return s.control?.589f:.589f+shaft(t,h);};
 // Recessed galleries and warm kitchen windows. One transform per occupied bay keeps the railings rigid.
 for(int floor=0;floor<23;floor++){
    float h=-.248f-1.49f*floor;
    float x=span(h),z=1.374f+1.214f*(x-.589f);
    bool simple=floor>7;
    for(float d:{-1.f,1.f}){
       Local side(s,Frame{{x*d,h,0},X*d,Y,Z});
       s.grid(1,1,WALL,[&](float u,float v){return Point({.007f,-v*1.64f,(2*u-1)*(z+.231f)},floor%2?C(0x2a3f66):C(0x163950));});
       s.box({-.021,-1.441,0},{.143,.079,2*z+.241f},steel,METAL);
       for(int j=-3;j<=3;j++){
          if(abs(j)*1.317f>z+.53f)continue;int seed=floor*67+j*13+int(d);
          V frame(-.033f,-.72f,j*1.317f);
          V window=noise(seed,19)>.64f?(noise(seed,38)>.571f?ember:cool):C(0x163054);
          s.box(frame,{.093,.806,.832},window,EDIT4);
          s.box(frame+V(-.062f,-.039f,0),{.041,.054,.839},night,METAL);
          s.box(frame-X*.062f,{.043,.834,.036},night,METAL);
          if(simple)continue;
          s.box(frame+V(-.112f,-.426f,0),{.273,.079,1.013},iris,WALL);
          if(noise(seed,111)>.416f){
            s.box(frame+V(-.252f,-.127f,0),{.029,.049,.977},steel,METAL);
            for(int k=-2;k<=2;k++)s.box(frame+V(-.252f,-.261f,.231f*k),{.023,.27,.026},steel,METAL);
          }
       }
       for(float a:{-.437f,2.579f})s.rod({0,-1.551f,a},{0,.014f,a},.046f,brass,METAL,6);
    }
    for(float d:{-1.f,1.f}){
       Local back(s,Frame{{0,h,z*d},X,Y,Z*d});
       s.grid(1,1,WALL,[&](float u,float v){return Point({(2*u-1)*(x+.218f),-1.642f*v,-.048f},floor%2?iris:night);});
       for(int j=-3;j<=3;j++){
          if(abs(j)*1.014f>x+.431f)continue;int seed=floor*179+j*17+int(d);
          V window=noise(seed,2)>.471f?(noise(seed,3)>.73f?cool:ember):C(0x425080);
          V p(j*1.014f,-.694f,-.087f);
          s.box(p,{.668,.804,.137},window,EDIT4);
          if(!simple&&noise(seed,80)>.241f){
             float blinds=.119f+.297f*noise(seed,19);
             s.box(p+V(0,.4f-blinds*.5f,-.082f),{.684f,blinds,.027},C(0x4d4155),WALL);
             for(int k=0;k<4;k++)s.box(p+V(0,.392f-k*.25f*blinds,-.112f),{.683f,.016,.024},brass,METAL);
          }
          s.box(p-Z*.086f,{.033,.834,.037},night,METAL);
          s.box(p+V(0,.115,-.085),{.721,.032,.03},night,METAL);
          if(!simple)s.box(p+V(0,-.429,-.091),{.821,.069,.261},steel,METAL);
       }
       if(!simple)s.box({0,-1.428,-.093},{2*x+.104f,.061,.241},turq,METAL);
    }
 }
 for(int i=0;i<8;i++){
    float y=-1.347f-2.616f*i,x=span(y);
    auto cable=[&](float u){return V(x*(2*u-1),y-.42f*sn(u*pi),(i%2?1:-1)*(1.129f+.693f*(x-.589f))+.047f*sn(13*t+5*u));};
    s.rope(cable,.015,night,METAL,18,5);
    for(int j=1;j<13;j++){
       float u=j/13.f;V p=cable(u);
       s.ell(p-Y*.094f,{.044,.071,.044},j%3?ember:cream,LAMP,8);
       s.stick(p,p-Y*.061f,.013,night,METAL,5);
    }
 }
 for(float d:{-1.f,1.f}){
    float depth=1.369f+1.214f*opening;
    s.box({0,.126f,d*(depth+1.316f)},{1.569f+opening*2,.727,2.637},iris,WALL);
    s.box({0,.508f,d*depth},{1.612f+opening*2,.049,.089},brass,BRASS);
    s.box({0,.552f,d*(depth+.192f)},{.85,.111,.226},steel,METAL);
 }
 s.box({0,-34.61,0},{11,.1,16},V(48,86,106),LAMP);
 for(float d:{-1.f,1.f})bay(s,int(d),t,.589f+opening);
}
void lift(Salon& s,float t,float opening){
 float y=carY(t);
 Local e(s,pose({0,y,-.791f-.23f*opening}));
 s.box({0,0,0},{.623,.968,.594},C(0x814024),WALL);
 s.box({0,0,.298},{.523,.852,.055},ember,LAMP);
 for(float d:{-1.f,1.f}){
    for(float q:{-1.f,1.f}){
       s.rod({.308f*d,-.544f,.3f*q},{.308f*d,.623f,.3f*q},.033,brass,BRASS,10);
       s.ell({.31f*d,.642f,.299f*q},{.054,.064,.056},cream,BRASS,10);
    }
    s.box({0,d*.501f,0},{.729,.067,.723},night,METAL);
    s.box({0,d*.547f,0},{.716,.036,.703},brass,BRASS);
    s.rod({d*.331f,-16,-.34f},{d*.331f,min(13.f,-y+.131f),-.34f},.009,steel,METAL,6);
    for(int k=0;k<5;k++){
       float x=-.192f+k*.097f;
       for(int j=0;j<4;j++)s.beam({x-.05f*d,-.422f+j*.208f,.336f},{x+.05f*d,-.213f+j*.208f,.336f},.014,.019,night,METAL);
    }
 }
 s.box({0,.574,0},{.61,.054,.596},turq,METAL);
 s.box({0,.61,0},{.459,.034,.442},V(387,233,146),LAMP);
 for(int i=-2;i<=2;i++)s.box({.11f*i,.64,0},{.027,.03,.48},night,METAL);
 for(int i=-2;i<=2;i++)s.box({0,.64,.11f*i},{.48,.03,.025},night,METAL);
 s.hoop({0,.664,0},.158,.017,brass,BRASS,Y,22,6);
}
void hand(Salon& s,int side,float t,float bend){
 V skin=side>0?C(0xdd906d):C(0xab6143),knit=side>0?C(0xc84530):C(0x086868);
 // The index passes through the handle. Each successive finger curls under the previous one.
 for(int i=0;i<4;i++){
   float k=1-.067f*i,y=.137f-.043f*i,x=.263f+.012f*i;
   V root(x,y,.062f),mid(x-.061f,y-.003f,.048f),pad(x-.111f+.013f*i,y-.012f,-.007f),end(x-.077f+.012f*i,y-.017f,-.044f);
   if(i==0){pad.x=.148f;pad.y=.105f;end.y=.105f;}
   s.sweep({root+V(.062f,-.037f,-.029f),root,mid,pad,end,end+X*.024f},
      {{.012f*k,.012f*k},{.027f*k,.028f*k},{.024f*k,.027f*k},{.022f*k,.024f*k},{.019f*k,.022f*k},{.009f*k,.012f*k}},skin,FACE,22,5,Y);
   if(i==2&&side<0)s.hoop(mid,.025,.0042,brass,BRASS,unit(pad-root),18,6);
 }
 s.sweep({{.223,.086,.084},{.279,.086,.052},{.345,.078,.036},{.412,.067,.027},{.481,.064,.024},{.556,.052,.012}},
       {{.054,.019},{.088,.061},{.084,.071},{.063,.062},{.073,.074},{.071,.06}},skin,FACE,24,6);
 V tip(.159,.184,.009),joint(.227f,.163f,.051f),base(.29f,.111f,.073f);
 s.sweep({base+V(.056f,-.032f,-.043f),base,mix(base,joint,.61f),joint+Y*.005f,mix(joint,tip,.514f)+Y*.005f,tip,tip+V(-.019,-.008,-.008)},
      {{.012,.014},{.049,.034},{.038,.03},{.029,.029},{.026,.025},{.021,.023},{.006,.013}},skin,FACE,27,5);
 s.ell(tip+V(.003,.019,.003),{.021,.005,.016},side>0?C(0x952634):C(0xd38965),CHINA,16,pose({},-.574f,0,.104f));
 V wrist(.376,.074,.037);
 for(int i=0;i<(side>0?3:1);i++)s.hoop(wrist+X*(.012f*i),.071f+i*.004f,i?.004f:.006f,i==1?turq:brass,BRASS,X,28,6);
 // Taper the knit cuff to the narrower wrist.
 s.grid(48,24,CLOTH,[&](float u,float v){
    float r=.092f+.036f*S(0,.37,v)+.004f*cs(22*tau*u)+.006f*sn(v*36+1.37f*sn(u*9));
    float x=.398f+v*.441f;
    return Point({x,.052f+.015f*v+r*sn(tau*u)+bend*v*.023f,.026f+r*cs(tau*u)},(v>.083f&&v<.19f)||(v>.282f&&v<.33f)?cream:knit,u,v);
 },true);
 (void)t;
}
void drink(Salon& s,int side,float t,float opening){
 float lift=S(.018f,.13f,t),withdraw=S(.916f,1.1f,t);
 float recoil=s.control?0:g(t,.861f,.028f)*S(.819f,.847f,t);
 float x=.1125f+.107f*(1-lift)+opening+.051f*recoil+.069f*withdraw;
 float y=.034f+.022f*lift+.016f*sn(t*13+side)*S(.773f,.514f,t)+.027f*recoil+.017f*withdraw;
 float tilt=-.14f*(1-lift)+.039f*sn(t*11)*S(.812,.656,t)+.097f*recoil-.117f*withdraw;
 float z=.038f*side*(1-lift)+.038f*sn(9*t+side*.32f)*S(.741,.579,t);
 Local arm(s,Frame{{x*side,y,z},X*side,Y,Z});
 Local wrist(s,pose({0,.198,0},side*.062f+.064f*sn(t*8+side),.039f*side*sn(11*t),tilt));
 Local origin(s,pose({0,-.198,0}));
 V c=side>0?C(0xffa629):C(0x45baba);
 s.grid(72,32,EDIT1,[&](float u,float v){
    V p=profile({{.0001,.003},{.065,.004},{.074,.009},{.082,.023},{.095,.059},{.107,.121},{.112,.175},{.111,.192},{.107,.197},{.101,.192},{.1,.165},{.095,.119},{.079,.051},{.061,.023},{.001,.021}},v);
    return Point({p.x*sn(tau*u),p.y,p.x*cs(tau*u)},v>.536f?paper:c,u,v);
 },true);
 s.hoop({0,.194,0},.108,.005,cream,BRASS,Y,58,7);
 s.hoop({0,.031,0},.087,.004,paper,CHINA,Y,52,7);
 s.sweep({{.097,.155},{.145,.167},{.186,.149},{.184,.105},{.146,.064},{.09,.062}},
       {{.019,.017},{.015,.015},{.015,.016},{.015,.016},{.016,.014},{.016,.017}},c,CHINA,14,4);
 hand(s,side,t,tilt);
 float dt=t-117.f/143;
 float slosh=s.control?0:.012f*sn(t*23)*window(.133f,.207f,.699f,.811f,t)+.046f*sn(61*dt+.9f)*expf(-16*pos(dt))*S(-.023f,.013f,dt);
 // Cap, crema and a rising sheet share the same moving meniscus.
 s.grid(80,22,EDIT2,[&](float u,float v){
    float ripple=s.control?0.f:window(0,.029f,.053f,.186f,dt);
    float a=tau*u,r=.098f*v,h=.172f-slosh*sn(a)*v+.003f*v*v+.003f*sn(4*a+7*v+19*t)*v+.008f*sn(18*v+5*cs(a)-124*t)*ripple-.006f*S(.0f,.053f,dt)*(!s.control);
    return Point({sn(a)*r,h,cs(a)*r},cafe,u,v);
 },true);
 if(!s.control){
   for(int i=0;i<23;i++){
      int seed=side*32+i;
      float age=dt-.021f*noise(seed,3)-.003f*side;
      if(age<0)continue;
      float k=age*6,phase=1.14f*randpm(seed,59),v=.761f+.862f*noise(seed,1);
      V start(-.079f,.188f,.048f*sn(phase)),p=start+V(-.158f-.513f*noise(seed,45),v,.713f*sn(phase)+.162f*side)*k-Y*(4.91f*k*k);
      if(p.y<-.069f&&abs(p.x)>.482f)continue;
      float r=(.0021f+.0064f*noise(seed,24))*S(0,.024f,k);
      s.ell(p,{r,r*1.817f,r},C(0xa3471f),EDIT3,10,pose({},0,phase*.5f,.547f));
   }
   float a=window(-.011f,.028f,.033f,.069f,dt-.003f*side);
   if(a>.006f){
      s.grid(41,13,EDIT3,[&](float u,float v){
         float angle=(u-.5f)*(1.446f-.564f*v)+side*(.413f+.186f*v);
         float edge=(.067f+.039f*P4(sn(11*u+side))+.014f*cs(u*27))*sn(pi*u);
         float r=.092f+.101f*v*v*a*sn(pi*u);
         return Point({-r*cs(angle),.167f+a*v*edge+.021f*a,r*sn(angle)},C(0x8b3617),u,v);
      });
   }
 }
}
}
void courts(Salon& s){
 using namespace updraft;
 float t=s.t,width=shaft(t),opening=s.control?0:width,w=width/2.273f;
 V aim(.013f*sn(t*7),.123f-.364f*w,.011f-.036f*w);
 V eye=aim+V(.072f*sn(8*t)+w*.157f*sn(10*t),.923f+4.837f*w,.827f+.341f*w);
 s.cam=View(s.W,s.H,eye,aim,.913f,{-.094f*w*sn(t*6.1f),1,0});
 s.lamp({0,-.12f,0},{-.422f,1,.393f},2.7f+4.362f*w,1112);
 s.key={.723,.571,.38};s.fill={.591,.529,.649};s.sky={.111,.124,.165};s.glance={.201,.213,.14};
 s.glow=.187f;s.grain=2.14f;s.threshold=161;s.vignette=.204f;s.focus=len(eye-aim);s.iris=2.126f;s.occlusion=.224f;
 city(s,t,opening);lift(s,t,opening);
 for(int d:{-1,1})drink(s,d,t,opening);
 s.expose([&](Surface a,Light l,float){
   V c=s.shade(a,l);
   if(a.mat==EDIT1){
       if(a.v>.169f&&a.v<.436f){
          float leaf=.015f+.036f*sq(sn(12*pi*a.u));
          a.c=mix(a.c,paper,S(.009f,.001f,abs(abs(a.v-.303f)-leaf)));
       }
       a.mat=CHINA;c=s.shade(a,l)+V(41,26,19);
   }
   if(a.mat==EDIT2){
      float u=a.u*tau,r=a.v;
      float left=a.p.x<0;
      float disturb=s.control?0:S(.805f,.873f,t);
      u+=.431f*sn(11*r+3*t)*disturb;r+=.094f*sn(5*u+3*r+33*t)*disturb;
      float foam=left?.327f+.168f*cs(9*u+4*r)+.061f*sn(13*u+3*r):.341f+.147f*cs(3*u+.12f)+.063f*sn(6*u);
      foam+=.017f*sn(12*u+19*t)+.013f*n2(21*r*cs(u),21*r*sn(u));
      float k=S(.078f,.027f,abs(r-foam))+S(.027f,.008f,abs(r-.859f+.022f*sn(8*u)));
      c=mix(C(0x48160c),C(0xd38b41),.27f+.234f*sn(6*u+13*r)+.182f*n2(18*r*sn(u),18*r*cs(u)));
      float cremeRim=S(.924f,.982f,r+.016f*sn(39*u));
      c=mix(c,cream,sat(k*(.81f-.52f*disturb)+cremeRim*.81f));c+=V(143,91,51)*(P32(l.spec)+.29f*g(l.ref.z,.668f,.104f));
      c*=.8f+.243f*P4(1-r)+.121f*S(.65f,.12f,r);
   }
   if(a.mat==EDIT3)c+=V(139,73,28)*(.16f+.84f*l.rim)+V(161,184,189)*(P32(l.spec)+.67f*g(l.ref.x,.36,.083f));
   if(a.mat==EDIT4){
      float d=pos(-a.p.y-.248f),v=frac(d/1.49f),u=abs(a.n.z)>.81f?a.p.x:a.p.z;
      c=a.c*(.41f+.19f*sn(13*u)+.041f*sn(u*37)+.26f*sq(sn(pi*v))+.106f*g(u,0,.183f));
      c=mix(c,C(0x633c50),S(.39f,.46f,abs(frac(u*.944f+.5f)-.5f))*.617f);
   }
   if(a.mat==CLOTH)c*=.972f+.054f*sn(106*a.u)*cs(137*a.v)+.061f*n2(a.u*78,a.v*104);
   if(a.mat==FACE){l.sh=.31f+.69f*l.sh;c=s.shade(a,l)+V(16,8,6)*l.ao;}
   if(a.mat==LAMP)c=a.c;
   else c+=V(129,62,14)*g(a.p.y,carY(t),.863f)*g(a.p.z,-.833f,1.207f)*g(a.p.x,0,1.675f);
   float haze=S(0,25,-a.p.y);
   if(a.mat!=LAMP&&a.mat!=EDIT4)c*=1-.457f*S(.091f,2.43f,-a.p.y);
   return mix(c,C(0x307097),.903f*haze)+V(5,15,34)*S(.12f,2.66f,-a.p.y);
 },[&](V){return C(0x13274b);});
 s.finish();
}
