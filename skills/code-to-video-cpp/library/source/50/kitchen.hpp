namespace kitchen{
 const V cream=rgb(0xffefd1),custard=rgb(0xffca68),copper=rgb(0xd07041),teal=rgb(0x257369),ink=rgb(0x211928),
   green=rgb(0x305549),mint=rgb(0x71ada0),wood=rgb(0x6a332b),orange=rgb(0xe74428),hair=rgb(0x48202a),
   skin=rgb(0xd57c53),flush=rgb(0xd85441),lip=rgb(0x8c2428),white=rgb(0xfff9e8);
 constexpr float roof=3.846f,R=.386f,T=.103f;
 V paint(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
   V refl=reflect(-eye,n);
   float view=sat(dot(n,eye)),sh=d.shade(p,n),o=d.ao(x,y,n,z),fres=sq(1-view);
   float nl=dot(n,d.lamp),gloss=.36f,spec=13;
   V extra{},wrap{},peach{1,.816f,.576f};
   float beam=pulse(-1.63f,-1.39f,2.05f,2.38f,p.x+.813f*p.y-.272f*p.z);
   float sunlight=.561f+.439f*beam;
   if(m==SKIN){
      float pore=noise(uv*139),dye=noise(uv*29);
      col=col*(1+.021f*pore+.018f*dye);
      wrap=V{.193f,.061f,.026f}*sat(.718f-nl)+V{.063f,.072f,.096f}*fres;
      extra=V{43,13,7}*fres*sat(1-view);spec=19;gloss=.43f;
   }
   if(m==HAIR){
     float striae=sin(uv.x*182+uv.y*94+noise(uv*34)*3.3f);
     col=col*(1+.063f*striae+.053f*noise(uv*51));
     extra=V{31,14,12}*(.241f+.831f*fres)*s(.39f,.8f,refl.y);
     spec=13;gloss=.24f;
   }
   if(m==EYE||m==IRIS){
     float strip=s(.126f,.032f,len2(refl-norm(V{-.66f,.51f,1})));
     float orb=s(.023f,.007f,len2(refl-norm(V{.24f,.571f,1})));
     extra=peach*(193*strip+156*orb)+d.sky*(.161f*fres+.163f*sat(refl.y));
     spec=71;gloss=.96f;
     if(m==IRIS){
       float angle=atan2f(uv.y,uv.x),r=sqrtf(sq(uv.x)+sq(uv.y))/.082f;
       V amber=mix(rgb(0x501d14),rgb(0xd68f32),s(.081f,-.051f,uv.y));
       amber=amber*(.961f+.063f*sin(angle*33)+.061f*sin(angle*17))*(1-.593f*s(.72f,.85f,r));
       col=mix(ink,amber,s(.417f,.589f,r));o=mix(o,1.f,.51f);
     }
   }
   if(m==METAL||m==GOLD){
     float h=refl.y-.16f*refl.z;
     float shine=.151f+.601f*s(-.152f,.681f,h)+.73f*bell((h-.371f)*9)+.622f*bell((h+.641f)*16);
     float mark=.441f*bell((refl.x+.304f)*12);
     extra=col*(shine+mark)*(.266f+.616f*o)+peach*(73*fres);
     spec=169;gloss=.87f;col=col*.452f;
   }
   if(m==WOOD){
     float t=uv.x*10+uv.z*8+uv.y*34+noise(uv*7)*1.661f;
     col=col*(.96f+.077f*sin(t)+.088f*noise(uv*V{3.1f,34,46}));
     spec=13;gloss=.15f;
   }
   if(m==CLOTH||m==PLEAT||m==STRIPE||m==FOLD){
     float a=uv.x*132+uv.z*239,b=uv.y*237+uv.z*42;
     float stitch=cosf(a+1.621f*sin(b*.43f))*cosf(b+.34f*sin(a));
     if(m==STRIPE){
       float u=uv.x*10,v=uv.y*10;
       float plaids=s(.181f,.204f,abs(frac(u)-.5f))+s(.181f,.203f,abs(frac(v)-.5f));
       col=mix(col,cream,.218f*plaids);
     }
     if(m==PLEAT){
       float u=uv.x*9,v=uv.y*9;
       float r=sq(frac(u+.5f*floorf(v))-.5f)+sq(frac(v)-.5f);
       col=mix(col,cream,.91f*s(.017f,.01f,r));
     }
     col=col*(1+.076f*stitch+.052f*noise(uv*143));
     extra=col*(.143f*fres);spec=3;
   }
   if(m==GLAZE){extra=d.sky*(.077f+.113f*fres)*sat(refl.y+.3f);gloss=.92f;spec=102;}
   if(m==PORE){
      float fleck=noise(uv*73),cell=noise(uv*143),large=noise(uv*13),dark=s(.399f,.634f,cell+.211f*fleck);
      float crust=s(.019f,.043f,abs(uv.y)+.009f*large);
      col=mix(rgb(0xffc27b),rgb(0xc16022),crust+.142f*large+.112f*fleck);
      col=col*(1+.081f*fleck+.078f*cell-.31f*dark);
      n=norm(n+V{.077f*fleck,.038f*large,.091f*cell});
      extra=V{33,12,5}*(1-view)+peach*(18*max(0.f,fleck));
      wrap=V{.104f,.046f,.032f};
      spec=7;
   }
   float mid=.5f+.5f*n.y;
   V bounce=mix(d.ground,d.sky,mid)*(d.ambient/177.f)+gray(d.fill*sat(.25f+.75f*view));
   float shine=pow16(sat(dot(norm(eye+d.lamp),n)));
   shine=shine*mix(1.f,pow8(shine),gloss);
   float back=sq(sat(dot(n,norm(V{.67f,.931f,-.476f}))));
   V light=(bounce+wrap)*o*o+d.key*(sh*sunlight*sat((nl+.15f)/1.15f)*(.38f+.62f*o))+d.edge*((.09f+.91f*fres)*back*o);
   V c=col*sqrt3(light)+extra*o+peach*(spec*shine*sh*o)+d.edge*(49*fres*o);
   if(m==DECOR){
     for(auto foot:d.prints){
        float dx=sq((p.x-foot.x)/.164f)+sq((p.z-foot.z-.031f)/.299f);
        c=c*(1-.818f*expf(-dx)*s(.33f,.108f,foot.y));
     }
   }
   float air=beam*s(-1.71f,4.f,z-d.focus);
   return mix(c,rgb(0xc77f57),.246f*s(1.03f,6.31f,z-d.focus))+V{41,26,8}*air;
 }
 void pot(Stage& d,V p,M B,float r,V colour){
    d.solid(METAL,p,p+B.y*(r*.93f),r*.91f,colour,r,24);
    for(float y:{.1f,.844f})d.ring(METAL,p+B.y*(y*r),B*rx(pi*.5f),(.91f+.1f*y)*r,.043f*r,custard,25,6);
    d.ell(METAL,p+B.y*(r*.94f),{r,r*.213f,r},colour,B,21);
    d.ell(WOOD,p+B.y*(r*1.191f),{r*.162f,r*.109f,r*.169f},wood,B,11);
    for(int j:{-1,1})d.ring(METAL,p+B*V{j*r,r*.581f,0},B,.273f*r,.063f*r,custard,15,6);
 }
 void room(Stage& d){
   V tile=rgb(0x347269),wall=rgb(0x638379);
   for(int j=-6;j<7;j++)for(int i=-10;i<11;i++){
      d.box(DECOR,{i*.572f,-.054f,j*.572f},{.284f,.054f,.284f},(i+j)%2?tile:rgb(0xead4a2));
   }
   d.box(PANE,{0,roof+.113f,-1},{7,.113f,6},rgb(0x95553b));
   for(int i=-4;i<=4;i++)d.box(PANE,{1.392f*i,roof+.018f,-.467f},{.075f,.085f,4},wood);
   d.box(SET,{0,1.812f,-4.139f},{8,2.3f,.061f},wall);
   for(int i=-9;i<10;i++){
     for(int j=0;j<5;j++)
       d.box(GLAZE,{i*.54f-.27f*(j%2),1.033f+.226f*j,-4.033f},{.267f,.11f,.023f},i%3?mint:rgb(0x8dc6a4));
   }
   V win{-2.09f,2.178f,-3.831f};
   d.box(BRIGHT,win,{1.172f,1.232f,.044f},{385,314,172});
   for(int i=-2;i<=2;i++){
      d.box(WOOD,win+V{.576f*i,0,.149f},{.032f,1.25f,.033f},cream);
      d.box(WOOD,win+V{0,.593f*i,.15f},{1.21f,.034f,.033f},cream);
   }
   for(int j:{-1,1}){
      d.grid(STRIPE,40,17,[&](float u,float v){
       V q{(.932f+.621f*(u-.5f)+.167f*sinf(v*pi))*j,2.63f*(v-.5f),.253f+.047f*cosf(u*38)};
       return Vertex{win+q,orange,q};});
      d.bar(METAL,win+V{j*.73f,-1.285f,.194f},win+V{j*1.303f,-1.285f,.194f},.041f,cream);
   }
   d.box(WOOD,{0,.493f,-3.532f},{6,.492f,.476f},tile);
   d.box(WOOD,{0,1.01f,-3.52f},{6,.052f,.537f},rgb(0xb77046));
   for(int i=-6;i<7;i++){
     V p{i*.818f,.51f,-3.009f};
     d.box(WOOD,p,{.386f,.412f,.045f},teal);
     d.box(WOOD,p+Z*.051f,{.309f,.335f,.023f},green);
     d.ell(METAL,p+V{.263f,.16f,.115f},gray(.049f),custard,{},10);
   }
   for(int j=0;j<2;j++){
     d.box(WOOD,{2.341f,2.211f+.689f*j,-3.853f},{2.691f,.046f,.217f},wood);
     for(int i=0;i<11;i++){
       V p{.007f+.412f*i,2.267f+.689f*j,-3.792f};
       float r=.104f+.058f*rnd(i+j*71),t=r*(1.413f+.799f*rnd(i+j*24));
       V c=(i+j)%3==0?copper:(i+j)%3==1?green:cream;
       d.solid(GLAZE,p,p+Y*t,r,c,r*.9f,13);d.ell(METAL,p+Y*t,{r,r*.187f,r},custard,{},13);
       d.solid(GLAZE,p+Y*(.328f*t),p+Y*(.639f*t),r,cream,r,14);
     }
   }
   d.bar(METAL,{-2.98f,3.577f,-2.43f},{4.11f,3.577f,-2.43f},.029f,custard);
   for(int i=-2;i<=2;i++){
      V p{.337f+i*.547f,3.054f,-2.41f};
      d.bar(WOOD,p,p+Y*.53f,.043f,wood,9);
      d.ell(METAL,p,{.229f,.223f,.071f},i%2?copper:wood,ry(i*.349f),17);
      d.ring(METAL,p+Z*.037f,ry(i*.349f),.203f,.016f,custard,20,6);
   }
   for(int i=-3;i<=3;i++){
      float x=i*.819f;
      if(i%2)pot(d,{x,1.071f,-3.411f},{},.267f,copper);
      else for(int k=0;k<6;k++)d.ell(GLAZE,{x,1.11f+.049f*k,-3.32f},{.276f,.054f,.279f},cream,{},16);
   }
   for(int j:{-1,1}){
      V p{j*3.23f,.542f,-.961f};
      d.box(WOOD,p,{.739f,.54f,2.62f},tile);
      d.box(WOOD,p+Y*.567f,{.787f,.063f,2.624f},rgb(0xbc7644));
      for(int i=-1;i<2;i++)pot(d,p+V{-.269f*j,.643f,1.281f*i},ry(float(i)),.278f+.04f*i,i==1?cream:copper);
   }
 }
 struct Move{
   float f,duck,launch,fly,hop,stride,brace,catching,bounce,smile,peel,fall,bonk,shock,weight,upper;
   V hip,pan,plate,panGrip,plateGrip,face,cap;
   M torso,head,panR;
   Move(float time){
      f=time;
      duck=pulse(3,19,21,30,f);launch=pulse(21,32,33,47,f);
      fly=sat((f-32)/43);hop=pulse(43,56,57,67,f);
      stride=s(39,68,f);brace=pulse(60,73,76,84,f);
      catching=bell((f-84)/5.391f)*s(74,80,f);
      bounce=bell((f-94)/5.821f)-.499f*bell((f-101)/4.29f);
      smile=pulse(88,102,112,123,f);
      peel=s(108,123,f);
      fall=sat((f-119)/16);
      bonk=bell((f-135)/3.18f);shock=s(115,126,f);
      float body=1-.183f*duck+.261f*launch+.196f*brace-.346f*catching+.116f*bounce-.108f*bonk;
      weight=control?1:body;
      upper=control?1:1-.136f*duck+.163f*launch+.191f*brace-.33f*bell((f-85)/4.884f)+.121f*bell((f-94)/4.387f)-.198f*bonk;
      hip={.067f-.777f*stride-.044f*duck,.987f-.179f*duck+.078f*launch+.128f*hop+.113f*brace-.358f*catching+.057f*bounce-.067f*bonk,.018f-.124f*hop};
      torso=ry(-.239f-.211f*duck+.543f*stride)*rz(.241f*duck+.091f*launch-.249f*hop-.161f*brace-.387f*catching+.111f*bounce)*rx(.181f*duck-.134f*launch+.112f*catching);
      face=hip+torso*V{0,1.187f*weight,.027f};
      float turn=.493f*s(31,67,f)+.616f*s(59,76,f)-.39f*smile-.628f*shock;
      head=ry(-.53f+turn)*rz(.119f*duck-.089f*launch+.11f*smile-.257f*bonk)*rx(.477f-.879f*pulse(25,38,57,75,f)-.158f*brace-.311f*smile-.971f*shock+.424f*bonk-.709f*catching+.371f*s(133,140,f));
      cap=face+head*V{0,.822f*upper,0};
      float recovery=s(33,57,f);
      pan={-1.128f+.113f*launch-.736f*stride,1.46f-.429f*duck+.311f*launch-.579f*recovery+.167f*hop-.206f*catching,.837f-.129f*duck-.063f*launch-.356f*recovery};
      panR=rz(.116f*duck+.738f*recovery)*rx(.082f*duck-.41f*recovery);
      panGrip=pan+panR*V{.293f,-.027f,-.561f};
      plate={1.041f-.637f*stride+.143f*hop,1.287f-.175f*duck-.236f*launch+.346f*stride-.782f*catching+.167f*bounce-.137f*s(98,112,f)-.097f*bonk,.773f+.217f*stride};
      plateGrip=plate+V{-.316f,-.179f,-.286f};
   }
   V food(int i)const{
     float t=fly,u=4*t*(1-t);
     V from{-1.015f,1.771f,.774f},to{.404f,1.633f,.99f};
     V a=mix(from,to,t)+V{-.034f,.814f+.065f*i,-.153f}*u;
     return a+Y*(T*(i+.5f));
   }
 };
 void panAndPlate(Stage& d,const Move& a){
    V p=a.pan;M B=a.panR;
    d.solid(METAL,p-B.y*.117f,p,.387f,copper,.461f,49);
    d.solid(METAL,p,p+B.y*.002f,.444f,ink,.444f,47);
    d.ring(METAL,p+B.y*.012f,B*rx(pi*.5f),.455f,.022f,custard,40,8);
    V delta=B*V{.293f,-.027f,-.561f};
    d.bar(METAL,p+delta*.578f,p+delta*1.483f,.047f,copper,13);
    d.solid(WOOD,p+delta*.881f,p+delta*1.538f,.054f,wood,.073f,17);
    d.ring(METAL,p+delta*1.561f,orient(delta),.064f,.011f,custard,19);
    p=a.plate;
    d.grid(GLAZE,52,12,[&](float u,float v){
       float r=.563f*sqrtf(v);
       V q{cosf(tau*u)*r,.093f*s(.416f,.571f,r),sinf(tau*u)*r};
       return Vertex{p+q,cream,q};},true);
    d.ell(GLAZE,p-Y*.047f,{.492f,.083f,.492f},cream,{},31);
    d.ring(GLAZE,p+Y*.082f,rx(pi*.5f),.561f,.025f,cream,40);
    d.ring(GLAZE,p+Y*.087f,rx(pi*.5f),.579f,.011f,mint,41);
 }
 void cake(Stage& d,int i,V p,M B,float scale,float curl,float fold=0){
   if(control){scale=1;curl=0;fold=0;}
   float width=1/sqrtf(scale);
   // The same reference disc supplies the pore field while its rim bends.
   d.grid(PORE,42,22,[&](float u,float v){
      float a=u*tau,t=clamp((v-.318f)/.364f,0.f,1.f);
      float ext=sat(min(1-v,v)/.318f);
      float r=(R-.031f)*ext+.031f*sinf(pi*t);
      r*=1+.013f*cosf(a*7+i*2.21f)+.014f*cosf(a*5-i*1.338f)+.009f*sinf(a*11-i*.835f);
      float h=-T*.506f*cosf(pi*t)*(1+.053f*sinf(a*6)*ext);
      V local{cosf(a)*r,h,sinf(a)*r};
      float wave=curl*(sq(local.x/R)-.371f+.14f*sin(2*a)*ext);
      float roll=fold*sat(.436f+local.x/(1.75f*R));
      V q{width*local.x,scale*h+wave-.511f*roll*roll,width*local.z};
      q.x-=.092f*roll*roll;
      return Vertex{p+B*q,rgb(0xffb55c),local+Z*float(i)};
   },true);
 }
 void flapjacks(Stage& d,const Move& a){
   float h=0;
   for(int i=0;i<8;i++){
     float t=a.f-75-1.267f*i;
     float imp=bell((t-4.81f)/3.076f),rel=bell((t-11.823f)/3.071f),quiver=bell((t-17.3f)/5.1f);
     float scale=1-.348f*imp+.276f*rel-.119f*quiver+.138f*bell((t+3.7f)/3.91f);
     float jump=sin(pi*a.fly);
     float wave=.013f*jump+.043f*imp-.029f*rel;
     V p;
     M B{};
     if(a.f<32){
       p=a.pan+a.panR*Y*(T*(i+.506f));
       B=a.panR;wave=.009f*a.duck;scale=1;
     }else if(a.f<75){
       p=a.food(i);
       B=rz((-.233f+.031f*i)*jump)*rx(.126f*jump)*ry(.249f*i*jump);
       p.x+=.061f*sin(i*.913f+7*a.fly)*jump;
       p.z+=.06f*cos(i*.79f+a.fly*6)*jump;
       if(!control)wave+=.064f*jump*cosf(i*.617f+tau*a.fly);
     }else{
       p=a.plate+V{.027f*sinf(3.78f*i)+.048f*rel,h+T*(control?1:scale)*.5f,.021f*cosf(i*4.238f)};
       B=ry(.204f*i)*rz(.083f*imp-.048f*rel);
       h+=T*(control?1:scale);
     }
     float fold=0;
     if(i==7&&a.f>=32){
       float settle=s(32,52,a.f);
       V spot{-.589f,roof-T*.5f,.047f};
       p=mix(a.food(i),spot,settle);B=rz(-.183f*(1-settle));
       scale=1-.313f*bell((a.f-54)/3.181f)-.241f*a.bonk;
       wave=.063f*bell((a.f-48)/3.7f);
       float peel=a.peel*(1-a.fall),t=a.fall;
       fold=.851f*peel+.628f*s(129,137,a.f);
       B=rz(-.323f*peel)*rx(.088f*peel);
       B=M{norm(mix(B.x,a.head*ry(-1.12f).x,t)),norm(mix(B.y,a.head.y,t)),norm(mix(B.z,a.head*ry(-1.12f).z,t))};
       V target=a.cap+a.head*V{.015f,.056f,.171f};
       p=mix(p,target,t*t)+V{.029f*peel,-.083f*peel,.087f*peel};
     }
     cake(d,i,p,B,scale,wave,fold);
   }
 }
 void distort(Stage& d,int start,V centre,M B,float k){
   if(control)return;
   float w=1/sqrtf(k);V size{w,k,w},normal{1/w,1/k,1/w};
   for(int i=start;i<(int)d.verts.size();i++){
      auto& v=d.verts[i];
      V q=B.inv(v.p-centre);
      v.p=centre+B*(q*size);
      v.n=B*norm(B.inv(v.n)*normal);
   }
 }
 void smile(Stage& d,const Move& a){
   int start=d.verts.size();
   V p=a.face;M B=a.head;
   auto P=[&](float x,float y,float z){return p+B*V{x,y,z};};
   float alert=pulse(26,35,70,82,a.f)+a.shock;
   float blink=bell((a.f-19)/2.61f)+bell((a.f-84)/3.93f)+bell((a.f-110)/2.382f)+bell((a.f-135)/4.192f);
   float eyes=(1-.976f*sat(blink))*(.867f+.166f*alert-.141f*a.smile);
   float smile=.28f*s(0,8,a.f)*s(18,12,a.f)+a.smile;
   d.globe(SKIN,44,28,[&](V q,float u,float v){
      float cheek=bell((q.y+.25f)*5.01f),base=.193f*q.y+.046f*cheek;
      V local{.448f*(1+base)*q.x,.476f*q.y,.413f*q.z+.064f*sq(q.y)+.017f*cheek};
      float blush=s(.31f,.1f,sq(abs(q.x)-.596f)+sq(q.y+.253f));
      V col=mix(skin,flush,.611f*blush);
      return Vertex{p+B*local,col,local};
   });
   d.ell(HAIR,P(0,.129f,-.163f),{.518f,.49f,.399f},hair,B,32);
   d.ell(HAIR,P(0,.238f,-.411f),{.396f,.328f,.218f},ink,B,24);
   for(int j:{-1,1}){
     d.ell(SKIN,P(j*.432f,-.038f,-.026f),{.086f,.121f,.08f},skin,B*rz(-j*.248f),18);
     d.ell(SKIN,P(j*.456f,-.041f,.033f),{.048f,.072f,.021f},flush,B,15);
     d.ell(GOLD,P(j*.459f,-.143f,.012f),gray(.035f),custard,B,15);
     float base=.025f+.014f*smile;
     V e=P(.169f*j,base,.383f);
     M E=B*ry(j*.208f)*rz(.096f*j);
     float h=.139f*eyes;
     if(eyes>.126f)d.ell(EYE,e,{.138f,h,.067f*eyes+.002f},white,E,24);
     V watch=a.f<32?a.pan+Y*.64f:a.f<76?a.food(3):a.plate+Y*.423f;
     watch=mix(watch,V{-.551f,3.913f,.081f},a.shock);
     V shift=norm(B.inv(watch-e));
     shift.x+=.16f*smile;
     V pupil=e+E*V{.058f*clamp(shift.x,-.85f,.85f)-j*.013f,.052f*shift.y*eyes,.059f*eyes};
     if(eyes>.126f){
       d.ell(IRIS,pupil,{.081f,.093f*eyes,.027f*eyes},ink,E,25);
       d.ell(BRIGHT,pupil+E*V{-.027f,.036f*eyes,.026f*eyes},gray(.012f*eyes),{386,316,228},E,11);
     }
     auto lid=[&](float t){
       float x=cosf(pi*t),y=sinf(pi*t);
       return e+E*V{j*.14f*x,h*y-.02f*(1-eyes)*y,.009f+.026f*y};
     };
     d.tube(HAIR,19,8,lid,ink,.013f,.004f,B.z);
     d.stroke(HAIR,lid(.12f),lid(.07f)+E.y*.024f,lid(.03f)+E.x*(.021f*j),lid(0)+E*V{.041f*j,.057f,-.008f},ink,.012f,.0001f,10);
     float br=.172f+.048f*alert+.017f*smile+.043f*eyes-.046f*a.duck;
     lobe(d,HAIR,P(j*.058f,br,.393f),P(j*.102f,br+.079f,.394f),P(j*.237f,br+.039f,.327f),P(j*.31f,br-.023f,.241f),hair,.034f,.019f,B.z,.59f,-.64f);
     V cheek=P(j*.227f,-.133f+.023f*smile,.31f);
     d.ell(SKIN,cheek,{.144f,.103f,.081f},mix(skin,flush,.36f),B*ry(j*.504f),21);
     for(int i=0;i<7;i++){
       float u=.58f*bipolar(i+31*j),v=.52f*bipolar(i*29+5);
       V point=cheek+B*ry(j*.504f)*V{.144f*u,.103f*v,.081f*sqrtf(1-u*u-v*v)};
       d.ell(SKIN,point,gray(.004f+.006f*rnd(i+2)),wood,B,8);
     }
     for(int i=0;i<7;i++){
       float t=i*.261f;
       V centre=P(j*(.327f+.111f*cosf(t)),.267f-.316f*(t-.383f),-.186f+.349f*sinf(t));
       d.ell(HAIR,centre,{.096f,.119f,.094f},mix(hair,wood,.42f*rnd(i+3)),B*rz(j*.394f),16);
     }
   }
   d.ell(SKIN,P(0,-.084f,.442f),{.088f,.073f,.081f},mix(flush,skin,.631f),B,21);
   for(int j:{-1,1})d.ell(SKIN,P(.038f*j,-.117f,.502f),{.014f,.007f,.007f},lip,B,10);
   float height=.019f+.037f*alert+.044f*smile+.021f*a.bonk;
   float width=.108f-.049f*alert+.063f*smile;
   V mouth=P(0,-.231f+.015f*smile,.391f);
   M L=B*rx(.315f);
   d.globe(MATTE,27,13,[&](V q,float u,float v){
     V local{width*q.x,height*q.y+.073f*smile*sq(q.x),.024f*q.z-.026f*sq(q.x)};
     return Vertex{mouth+L*local,ink,local};});
   d.ell(SKIN,mouth+L*V{0,-height*.54f,.022f},{.619f*width,.397f*height,.011f},flush,L,18);
   if(smile>.001f){
     lobe(d,GLAZE,mouth+L*V{-width*.937f,.044f,.004f},mouth+L*V{-.052f,.009f,.042f},mouth+L*V{.049f,.012f,.042f},mouth+L*V{width*.931f,.044f,.004f},cream,.023f*smile,.016f*smile,L.z,.586f);
   }
   // Curls and the high pleated cap lag behind the change in head shape.
   for(int i=0;i<6;i++){
      float x=i*.104f-.324f;
      V q=P(x,.312f-.27f*x,.321f-.83f*x*x);
      lobe(d,HAIR,q+B*V{.102f,.131f,-.134f},q+B*V{.128f,.071f,.011f},q+B*V{-.043f,-.081f,.016f},q+B*V{-.139f,-.039f,-.062f},mix(hair,wood,.287f*rnd(i)),.099f,.073f,B.z,.52f);
   }
   M C=B*rz(.037f+.06f*a.launch-.074f*a.catching);
   V top=P(0,.416f,-.091f);
   d.solid(CLOTH,top-C.y*.074f,top+C.y*.148f,.412f,cream,.376f,36);
   d.ring(CLOTH,top-C.y*.04f,C*rx(pi*.5f),.419f,.029f,teal,40);
   for(int i=0;i<9;i++){
      float t=i*tau/9;
      V q=top+C*V{cosf(t)*.294f,.178f+.034f*cosf(t*2),.239f*sinf(t)};
      d.ell(CLOTH,q,{.206f,.171f,.178f},cream,C*ry(-t),19);
   }
   d.ell(CLOTH,top+C.y*.234f,{.339f,.192f,.301f},cream,C,24);
   distort(d,start,p,B,a.upper);
 }
 void cook(Stage& d,const Move& a){
   V hip=a.hip;M R=a.torso;
   auto P=[&](float x,float y,float z){return hip+R*V{x,y,z};};
   int torsoStart=d.verts.size();
   d.globe(STRIPE,32,20,[&](V q,float u,float v){
      V local{.382f*q.x*(1-.129f*q.y),.539f*q.y,.27f*q.z};
      return Vertex{P(0,.347f,0)+R*local,teal,local};});
   d.bar(SKIN,P(0,.71f,0),P(0,.982f,0),.137f,skin,21);
   int apronFirst=d.verts.size();
   d.grid(PLEAT,43,29,[&](float u,float v){
       float phi=(u-.5f)*(3.361f-2.17f*s(.5f,.81f,v)),ripple=.019f*cosf(phi*11)*s(.517f,0,v);
       float r=.344f+.113f*sq(1-v)-.071f*v+.09f*bell((v-.719f)/.198f);
       float y=-.361f+1.077f*v+.031f*sin(phi*5)*sq(1-v);
       float knees=s(.771f,.022f,v)*a.catching;
       V q{(r+.076f+ripple+.126f*knees)*sinf(phi),y+.151f*knees,(r+ripple+.176f*knees)*cosf(phi)};
       return Vertex{hip+R*q,orange,{phi*.371f,y,0}};
   });
   int apronLast=d.verts.size();
   d.tube(CLOTH,28,9,[&](float u){float h=(u-.5f)*3.141f;return P(.454f*sinf(h),.181f,.351f*cosf(h));},cream,.037f);
   for(int j:{-1,1}){
     d.stroke(CLOTH,P(.144f*j,.687f,.313f),P(.232f*j,.846f,.192f),P(.23f*j,.844f,-.116f),P(.193f*j,.647f,-.231f),cream,.04f,.046f,15);
     d.ell(METAL,P(j*.161f,.658f,.332f),gray(.039f),custard,R,16);
     lobe(d,CLOTH,P(.187f*j,.808f,-.054f),P(.257f*j,.734f,.128f),P(.194f*j,.623f,.288f),P(.056f*j,.692f,.343f),custard,.057f,.034f,R.z,.54f);
   }
   d.ell(CLOTH,P(0,.687f,.346f),gray(.065f),custard,R,15);
   distort(d,torsoStart,hip,R,a.weight);
   for(int j:{-1,1}){
      float step=j==-1?s(40,57,a.f):s(51,69,a.f);
      V ankle{.07f+.282f*j-.777f*step,.114f+.163f*sin(pi*step),.15f*j};
      d.prints[(j+1)/2]=ankle;
      V seat=hip+R.x*(.176f*j);
      V knee=knuckle(seat,ankle,.529f,.493f,{.55f*j,.113f,.941f});
      // Fit the fabric over the changing thigh and shin silhouettes, in waist space.
      for(int i=apronFirst;i<apronLast;i++){
         auto& vertex=d.verts[i];
         V q=R.inv(vertex.p-hip),axis=norm(V{q.x,0,q.z});
         float radius=dot(axis,q),want=radius;
         if(q.y>.217f)continue;
         for(int k=0;k<=18;k++){
           V centre=R.inv((k<10?mix(seat,knee,k*.1f):mix(knee,ankle,(k-10)*.125f))-hip);
           float along=dot(axis,centre);
           float dist=len2(centre-axis*along-Y*q.y);
           float r=k<10?.204f-.0028f*k:.174f-.0056f*(k-10);
           if(dist<sq(r+.081f)){
              float cover=along+sqrtf(max(0.f,r*r-dist));
              float falloff=s(sq(r+.081f),sq(r),dist);
              want=max(want,mix(radius,cover,falloff));
           }
         }
         vertex.p+=R*axis*(want-radius);
      }
      d.bar(CLOTH,seat,knee,.181f,green,17,.147f);d.ell(CLOTH,knee,gray(.15f),green,R,16);
      d.bar(CLOTH,knee,ankle,.141f,green,15,.086f);
      M shoe=ry(j*.311f)*rx(-.231f*sin(pi*step));
      d.ell(MATTE,ankle+shoe.z*.097f,{.156f,.125f,.267f},hair,shoe,19);
      d.ell(MATTE,ankle+shoe*V{0,-.077f,.097f},{.163f,.048f,.274f},ink,shoe,20);
      for(int k=0;k<3;k++)d.bar(CLOTH,ankle+shoe*V{-.08f,.116f,.06f+k*.041f},ankle+shoe*V{.08f,.116f,.06f+k*.041f},.011f,cream,7);
      V shoulder=hip+R*V{j*.301f/sqrtf(a.weight),.654f*a.weight,.03f};
      V hand=j<0?a.panGrip:a.plateGrip;
      V elbow=knuckle(shoulder,hand,.553f,.573f,{j*.61f,-.689f,-.29f});
      V unit=norm(hand-elbow);
      if(j>0){
         V edge=hand+V{-.197f,.017f,-.159f};
         elbow=mix(elbow,edge,.141f+.671f*a.launch);
         elbow.z=min(elbow.z,a.plate.z-.462f);
      }
      V bends=elbow+norm(hand-elbow)*.066f;
      d.ell(STRIPE,shoulder,{.187f,.181f,.164f},teal,R,18);
      lobe(d,STRIPE,shoulder+R.y*.116f,shoulder,elbow,elbow-unit*.098f,teal,.192f,.165f,R.z,.327f);
      d.ell(STRIPE,elbow,gray(.168f),teal,R,17);
      d.bar(SKIN,elbow,hand,.112f,skin,19,.071f);
      for(int k=0;k<3;k++){
        V ring=bends+unit*(.029f*k);
        d.ring(CLOTH,ring,orient(unit),.146f-.012f*k,.043f,cream,22);
      }
      M B=j<0?a.panR*ry(-.419f):ry(-.518f);
      d.ell(SKIN,hand,{.117f,.094f,.133f},skin,B,18);
      for(int i=0;i<4;i++){
         if(j<0){
           V c=hand+B*V{-.049f,.004f,(i-1.5f)*.054f};
           d.ell(SKIN,c,{.073f,.088f,.032f},skin,B*rz(.354f),15);
         }else{
           V c=hand+B*V{.038f,.023f,(i-1.5f)*.053f};
           d.ell(SKIN,c+B.x*.078f,{.124f,.044f,.032f},skin,B*rz(.111f),15);
         }
      }
      d.ell(SKIN,hand+B*V{-.037f,.064f,.073f},{.073f,.049f,.053f},skin,B,16);
   }
   constexpr int len=44;
   for(int i=apronFirst;i<apronLast;i++){
      int k=(i-apronFirst)%len;
      V dx=d.verts[i+(k<len-1)] .p-d.verts[i-(k>0)].p;
      V dy=d.verts[i+len<apronLast?i+len:i].p-d.verts[i-len>=apronFirst?i-len:i].p;
      d.verts[i].n=norm(cross(dx,dy));
   }
   smile(d,a);
 }
 void perform(Stage& d){
    Move a(d.frame);
    float lift=pulse(17,52,57,79,a.f),ease=s(92,124,a.f),wide=pulse(57,72,85,105,a.f),up=pulse(102,118,126,137,a.f);
    V target{-.237f+.178f*lift-.136f*ease,1.791f+1.037f*lift-.189f*wide+.271f*ease+.627f*up-.109f*a.catching,.194f};
    d.view(target+V{.961f-2.18f*lift-.769f*ease,1.127f-1.981f*lift-.79f*ease-.434f*up,6.513f},target,4.771f+.521f*lift+1.489f*wide-.268f*ease+.381f*up,target,21,.061f*(lift-a.catching));
    d.sun({-.951f,1.038f,.521f},{-.313f,1.792f,0},6.941f);
    d.keep=1.34f;d.key={1.262f,1.034f,.758f};d.edge={1.31f,.721f,.349f};
    d.sky=rgb(0x95b7cb);d.ground=rgb(0xe28158);d.ambient=.361f;d.fill=.194f;d.softness=.134f;
    d.bloom=.081f;d.vignette=.438f;d.grain=1.44f;
    room(d);panAndPlate(d,a);cook(d,a);flapjacks(d,a);
 }
}
