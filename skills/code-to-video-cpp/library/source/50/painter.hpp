namespace painter{
 const V black=rgb(0x130d1f),blue=rgb(0x1a4473),navy=rgb(0x20243d),cyan=rgb(0x21a1b6),sky=rgb(0x79dbe2),yellow=rgb(0xffc226),gold=rgb(0xf29b18),orange=rgb(0xff6326),red=rgb(0xf51732),crimson=rgb(0xa60832),wine=rgb(0x681337),cream=rgb(0xffe4a6),white=rgb(0xfffbdf),skin=rgb(0xfa9854),ash=rgb(0x7e8796);
 V paint(Stage& d,int m,V p,V n,V eye,V col,V uv,float z){
    if(m==EYE)return col;
    float key=dot(n,d.lamp),view=dot(n,eye),shadow=d.shade(p,n);
    V reflected=reflect(-eye,n);
    bool fluid=m==PAINT,steel=m==METAL,shoe=m==STRIPE;
    if(control){
       float light=.294f+.408f*max(0.f,key)*shadow+.226f*(n.y*.48f+.52f);
       float spec=pow16(sat(dot(reflected,d.lamp)))*shadow*(steel||fluid?111:17);
       return col*(sqrtf(light)*1.04f)+V{.871f,.917f,1.f}*(spec+13*sq(1-view));
    }
    if(m<=DECOR){
       V tint=mix(col*.784f+blue*.21f,col,s(-.114f,.518f,key));
       float shadowTone=.921f+.028f*noise(uv*53);
       if(m==SET)shadowTone*=.39f+.61f*s(.293f,.687f,shadow);
       if(m==LAMP)return col;
       V screen=uv*V{9.127f,8.64f,8.523f};
       float pattern=s(.157f,.036f,sq(frac(screen.x+screen.z)-.5f)+sq(frac(screen.y+screen.x-screen.z)-.5f));
       V local=tint*shadowTone*(1-.166f*pattern);
       if(m!=SET&&p.z< -2.82f){
          float haze=s(-2.79f,-4.627f,p.z);
          local=mix(local,rgb(0xffb954),.251f+.492f*haze);
       }
       return local;
    }
    // Bend the printer's screen through the object's own coordinates. The
    // cross-hatching narrows to a hook as a plane turns into solid black.
    float ramp=.169f+.623f*key+.313f*n.y+.247f*view-.491f*(1-shadow);
    if(shoe){
       // The cut below the vamp follows the last all the way round the heel.
       float fall=.154f+.043f*sinf(8*uv.z)+.071f*abs(uv.x)+.033f*uv.z;
       float lip=s(fall-.066f,fall+.171f,uv.y);
       ramp=min(ramp,.186f+.771f*lip+.121f*n.y-.031f*uv.z);
    }
    float blackAt=fluid?-.297f:shoe?-.267f:m==SKIN?-.209f:-.051f;
    V flat=col;
    if(m==CLOTH&&col.z<69){
       flat=col+V{2,5,12};
    }
    V cool=m==SKIN?rgb(0xb64148):shoe?rgb(0x5aa7c7):fluid?crimson:mix(col*.547f,blue,.473f);
    float dotSize=(shoe?19.471f:m==SKIN?23.513f:17.26f);
    float a=(uv.x*.833f+uv.y*.557f+uv.z*.517f)*dotSize;
    float b=(uv.x*.311f-uv.y*.799f+uv.z*.948f)*dotSize;
    float radius=clamp(.448f-.313f*ramp,.087f,.471f);
    float dist=sqrtf(sq(frac(a)-.5f)+sq(frac(b)-.5f));
    float footprint=clamp(z*dotSize/d.cam.focal,.033f,.27f);
    float dotInk=s(radius+footprint,radius-footprint,dist);
    float curve=1.29f*a-.727f*b+.27f*sinf(1.22f*b)+.22f*sq(frac(a*.298f)-.24f);
    float stroke=abs(frac(curve)-.5f);
    float hook=s(.163f+footprint,.113f-footprint,stroke)*s(.091f,.33f,frac(b*.421f));
    float inked=s(blackAt+.019f,blackAt-.003f,ramp);
    V c=mix(cool,flat,s(.251f,.271f,ramp));
    if(ramp<.689f&&ramp>blackAt){
      V tint=ramp<.247f?black:cool*.717f;
      c=mix(c,tint,s(.706f,.565f,ramp)*dotInk*.812f);
      if(ramp<.413f)c=mix(c,black,hook*.941f*s(.429f,.251f,ramp));
    }
    c=mix(c,black,inked);
    if(steel||fluid||shoe||m==GLAZE){
       float axis=reflected.y+.114f*reflected.x-.074f*reflected.z;
       float hot=s(.101f,.065f,abs(axis-.436f))*s(.12f,.324f,key);
       float rim=s(.147f,.087f,view)*s(-.34f,.24f,key);
       float peak=s(.936f,.959f,dot(reflected,d.lamp));
       c=mix(c,fluid?rgb(0xffada0):white,max(rim,max(hot*(steel||fluid?.823f:.397f),peak)));
       if(fluid&&ramp<.181f)c=mix(c,crimson,.276f);
    }
    return c;
 }
 void gear(Stage& d,V p,float r,float angle){
   d.ring(DECOR,p,{},r,r*.14f,navy,37,9);
   d.ring(DECOR,p+Z*.034f,{},r*.706f,r*.048f,blue,31,7);
   for(int i=0;i<18;i++){
      M B=rz(tau*i/18+angle);
      d.box(DECOR,p+B.x*(r*1.173f),{r*.161f,r*.119f,.114f},navy,B);
      if(i%3==0)d.bar(DECOR,p,p+B.x*r,r*.066f,blue,7);
   }
   d.solid(DECOR,p,p+Z*.131f,r*.311f,navy,r*.318f,19);
   d.solid(DECOR,p+Z*.131f,p+Z*.166f,r*.139f,gold,r*.141f,6);
 }
 void mill(Stage& d){
   d.box(PANE,{0,3,-5.17f},{26,7,.094f},gold);
   for(int j=-14;j<=14;j++){
      float x=1.263f*j;
      d.box(DECOR,{x,3,-4.813f},{.071f,4,.11f},blue);
      d.box(DECOR,{x,3,-4.681f},{.026f,4,.011f},navy);
      for(int i=-1;i<6;i++){
         V p{x,i*1.336f,-4.666f};
         d.box(DECOR,p,{.128f,.082f,.077f},black);
         if(i%2==1)d.bar(DECOR,p,p+V{1.266f,1.336f,0},.021f,navy);
         d.bar(DECOR,p,p+X*1.266f,.023f,blue);
         d.ell(DECOR,p+Z*.088f,gray(.028f),white,{},7);
      }
   }
   d.box(SET,{0,.334f,-3.123f},{11,.334f,.127f},blue);
   for(int i=-9;i<10;i++){
      V q{i*.671f,0,-2.961f};
      d.bar(SET,q,q+Y*1.276f,.03f,navy);
      for(int j=0;j<5;j++){
          V a=q+V{j*.131f,.061f,.014f};
          d.bar(DECOR,a,a+V{.253f,.538f,0},.043f,black,4);
      }
   }
   d.bar(DECOR,{-9,1.282f,-2.972f},{9,1.282f,-2.972f},.051f,navy,10);
   for(int j=-3;j<4;j++){
      V p{j*1.611f,1.7f+.71f*sinf(41*j),-3.491f};
      gear(d,p,.742f,.01f*d.frame*(j%2?1:-1)+j*1.881f);
   }
   for(int j=-4;j<=4;j++){
     float x=1.441f*j;
     V q{x,0,-4.231f};
     d.bar(SET,q+Y*3.741f,q+Y*6.144f,.043f,black);
     d.solid(DECOR,q+Y*3.656f,q+Y*4.067f,.474f,navy,.113f,15);
     d.ell(LAMP,q+Y*3.636f,{.413f,.066f,.414f},cream,{},16);
   }
   for(int j=-9;j<=6;j++)for(int i=-13;i<16;i++){
      V p{i*.767f+(j%2)*.383f,-.068f,j*.694f};
      d.box(SET,p,{.381f,.068f,.346f},(i+j)%2?rgb(0x49889e):rgb(0x609aac));
      for(int k:{-1,1})d.ell(DECOR,p+V{.329f*k,.069f,.282f},gray(.017f),blue,{},7);
   }
   for(int i=-7;i<7;i++){
      V q{-.184f+.158f*i,.004f,-1.423f};
      d.bar(DECOR,q,q+V{.421f,0,.368f},.034f,yellow,5);
   }
 }
 struct Beat{
   float f,lift,drive,hit,settle,shock,shoe,whip;
   V dip,holder,tip,base,wet,arm;
   Beat(float frame){
     f=frame;lift=s(6,27,f);
     drive=powf(sat((f-29)/17),2.427f);
     hit=bell((f-47)/2.41f);
     settle=s(52,68,f);
     shock=s(45,59,f);
     shoe=s(75,91,f)+.079f*bell((f-93)/4.061f)-.133f*s(121,143,f);
     whip=bell((f-43)/4.672f);
     float y=.364f+.476f*lift-.912f*drive+.069f*settle-.034f*hit;
     dip={-1.284f,.766f,.978f};
     base={.033f,.944f,-.317f};
     tip=dip+Y*y;
     holder=tip+V{-.048f,.418f,-.011f};
     wet=base+Y*(1.682f*y);
     arm=wet+Y*1.184f;
   }
 };
 void rod(Stage& d,V a,V b,float width,V colour){
   V axis=norm(b-a),side=norm(cross(axis,Z));
   d.solid(METAL,a,b,width*.919f,black,width*.938f,14);
   d.box(METAL,mix(a,b,.5f),{width,.574f*width,len(b-a)*.446f},colour,orient(axis,Z));
   for(int j:{-1,1})d.bar(METAL,a+side*(j*.691f*width)+Z*(.67f*width),b+side*(j*.691f*width)+Z*(.67f*width),.113f*width,cream,7);
   for(int k=0;k<5;k++){
     V q=mix(a,b,.308f+.093f*k)+Z*(width*.919f);
     d.bar(INK,q-side*(.378f*width),q+side*(.381f*width)+axis*(.146f*width),width*.057f,black,5);
   }
 }
 void axle(Stage& d,V p,float r){
    d.solid(METAL,p-Z*r,p+Z*(.867f*r),r,navy,r,22);
    d.solid(METAL,p+Z*(.821f*r),p+Z*(1.016f*r),.796f*r,yellow,.716f*r,20);
    d.solid(METAL,p+Z*r,p+Z*(1.181f*r),.389f*r,ash,.354f*r,6);
    d.bar(INK,p+Z*(1.181f*r)-X*(.181f*r),p+Z*(1.181f*r)+X*(.181f*r),.041f*r,black,5);
 }
 void barrel(Stage& d,const Beat& a){
    V base=a.base,p=base-Y*.944f;
    d.solid(METAL,p,base,.461f,blue,.517f,36);
    for(float k:{.061f,.261f,.746f,.926f})
       d.ring(METAL,p+Y*k,rx(pi/2),.476f+.048f*k,.032f,cream,31);
    d.solid(PAINT,base-Y*.017f,base+Y*.009f,.481f,red,.489f,34);
    for(int i=0;i<9;i++){
       float x=(i-4)*.289f;
       V dir{sinf(x),0,cosf(x)};
       V q=base+dir*.536f;
       float dist=.14f+.263f*rnd(i*327);
       d.stroke(PAINT,base+dir*.436f,q+Y*.153f,q-Y*.024f,q-Y*dist,red,.027f,.018f,13);
       d.ell(PAINT,q-Y*dist,{.028f,.044f,.029f},red,{},11);
    }
    V q=a.dip-Y*.084f;
    d.solid(METAL,q-Y*.681f,q-Y*.569f,.26f,navy,.124f,15);
    d.bar(METAL,q-Y*.583f,q,.057f,cyan,11);
    d.solid(WOOD,q-Y*.066f,q,.363f,cream,.367f,22);
    d.ell(GLAZE,q+Y*.033f,{.254f,.056f,.254f},white,{},21);
    d.solid(PAINT,q+Y*.033f,q+Y*.084f,.213f,red,.216f,19);
    d.ring(GLAZE,q+Y*.073f,rx(pi*.5f),.235f,.021f,white,27);
 }
 void machine(Stage& d,const Beat& a){
   V motor{-1.664f,1.769f,-1.549f};
   V hinge=knuckle(motor,a.arm,1.714f,1.386f,V{-.77f,1,0});
   d.solid(METAL,motor-Y*1.863f,motor-Y*1.453f,.436f,navy,.321f,18);
   rod(d,motor-Y*1.469f,motor,.182f,yellow);
   rod(d,motor,hinge,.209f,orange);rod(d,hinge,a.arm,.173f,yellow);
   V n=norm(cross(hinge-motor,Z)),m=norm(cross(a.arm-hinge,Z));
   V piston=mix(motor,hinge,.331f)+n*.291f,end=mix(hinge,a.arm,.531f)+m*.192f;
   d.bar(METAL,piston,end,.067f,ash,13);
   d.solid(METAL,piston,mix(piston,end,.472f),.106f,cyan,.113f,12);
   for(int i:{-1,1}){
      V a0=motor+Z*(i*.204f),b0=hinge+Z*(i*.189f);
      d.stroke(METAL,a0,a0-n*.72f+Y*.42f,b0-n*.751f-Y*.431f,b0,navy,.041f,.043f,18);
      d.stroke(METAL,b0,b0-m*.487f+X*.153f,a.arm-m*.319f-X*.26f,a.arm,cyan,.037f,.034f,17);
   }
   axle(d,motor,.317f);axle(d,hinge,.294f);
   V tray=a.arm+Y*.134f;
   d.bar(METAL,a.arm+Y*.463f,a.wet+Y*.341f,.076f,navy,12);
   d.ring(METAL,a.arm+Y*.413f,rx(pi*.5f),.082f,.036f,orange,17);
   d.box(METAL,a.arm,{.168f,.181f,.153f},blue);
   axle(d,a.arm,.172f);
   d.solid(METAL,a.wet+Y*.291f,a.wet+Y*.583f,.236f,yellow,.173f,20);
   for(float y:{.329f,.396f,.52f})d.ring(METAL,a.wet+Y*y,rx(pi*.5f),.24f-.194f*(y-.39f),.024f,black,22);
   for(int i=0;i<27;i++){
      float b=2.399963f*i,r=.197f*sqrtf(i/27.f);
      V dir{cosf(b),0,sinf(b)};
      V root=a.wet+Y*.331f+dir*r;
      V e=a.wet+dir*(r*(1.363f+.831f*a.hit)) + Y*(.019f*sinf(i*41.f));
      V splay=dir*(.048f*a.whip+.051f*a.hit);
      d.loft(CLOTH,11,8,[&](float t){
         V p=bez(root,root-Y*.159f+splay,e+Y*.082f+splay,e,t);
         float wide=.041f+.024f*t;
         return Vertex{p,t<.416f?cream:t<.69f?orange:red,{wide,wide,0}};
      });
      d.ell(PAINT,e,{.061f,.024f,.063f},red,{},9);
   }
   // Articulated links couple the small brush to the larger lever.
   V control=a.holder+Y*.15f;
   V relay=mix(control,tray,.482f)+Y*.327f-X*.174f;
   rod(d,control,relay,.053f,cyan);rod(d,relay,tray,.063f,cyan);
   for(V q:{control,relay,tray})axle(d,q,.082f);
   d.bar(WOOD,a.holder+Y*.272f,a.tip+Y*.154f,.029f,gold,10);
   d.solid(METAL,a.tip+Y*.136f,a.tip+Y*.231f,.048f,ash,.041f,12);
   lobe(d,PAINT,a.tip+Y*.157f,a.tip+Y*.129f,a.tip+Y*.045f,a.tip-X*.032f,red,.038f,.042f,Z,.533f,-.41f);
 }
 void boot(Stage& d,V sole,M B,float k,bool fine){
   auto P=[&](float x,float y,float z){return sole+B*V{x*k,y*k,z*k};};
   auto pos=[&](float u,float t){
      float a=tau*u;
      float stride=sin(pi*t);
      float z=-.24f+.901f*t;
      float r=.223f*(.863f+.361f*cosf(7*t+.649f))*powf(max(.00001f,stride),.389f);
      float top=(.251f+.231f*bell((t-.241f)*3.443f)-.05f*bell((t-.501f)*7))*powf(max(.0001f,stride),.276f);
      return V{r*cosf(a),.093f+top*spow(sinf(a),.716f),z};
   };
   int m=fine?STRIPE:GLAZE;V cloth=fine?white:navy;
   d.grid(m,34,31,[&](float u,float v){
      V q=pos(.5f*u,v);
      return Vertex{sole+B*(q*k),cloth,q};});
   d.grid(MATTE,22,23,[&](float u,float v){
      float t=v,z=-.269f+.968f*t;
      float r=.247f*(.887f+.316f*cosf(7*t+.649f))*powf(max(.0001f,sinf(pi*t)),.357f);
      float y=.068f+.054f*spow(sinf(tau*u),.23f)+.044f*bell((v-.421f)*8);
      V q{r*spow(cosf(tau*u),.344f),y,z};
      return Vertex{sole+B*(q*k),black,q};},true);
   for(int j:{-1,1}){
     d.tube(INK,23,6,[&](float t){
       V q=pos(j<0?.499f:.001f,t);return sole+B*(q*k)+B.y*(.017f*k);
     },fine?blue:black,.009f*k);
   }
   if(!fine)return;
   for(int j:{-1,1}){
     // Broguing and a pale welt follow the curved last.
     auto edge=[&](float t){
       V q=pos(j<0?.481f:.019f,t);
       q.x+=j*.006f;
       q.y=.137f+.034f*bell((t-.411f)*7);
       return sole+B*(q*k);
     };
     d.tube(INK,36,6,edge,navy,.0041f*k);
     for(int i=2;i<30;i++){
         float t=i/32.f;
         d.bar(INK,edge(t)+B.y*(.009f*k),edge(t+.016f)+B.y*(.009f*k),.0039f*k,cream,5);
     }
     d.tube(INK,29,7,[&](float t){
       V q=pos(.25f+j*(.164f+.062f*t),.49f-.319f*t+.047f*sinf(t*pi));
       q.x-=j*.005f;
       return sole+B*(q*k);
     },blue,.0044f*k);
   }
   d.tube(INK,24,7,[&](float u){return sole+B*(pos(.5f*u,.786f-.117f*sinf(pi*u))*k)+B.y*(.003f*k);},navy,.008f*k);
   for(int i=0;i<=12;i++){
      float u=i/12.f;
      V p=sole+B*(pos(.5f*u,.796f-.111f*sinf(pi*u))*k)+B.y*(.004f*k);
      d.ell(INK,p,gray(.009f*k),black,B,7);
   }
   for(int i=0;i<5;i++){
      float t=.281f+.055f*i;
      for(int j:{-1,1}){
         V p=sole+B*(pos(.25f+j*.086f,t)*k);
         V q=sole+B*(pos(.25f-j*.086f,t+.037f)*k);
         d.ell(METAL,p,gray(.022f*k),yellow,B,10);
         d.stroke(INK,p,p+B.y*(.091f*k),q+B.y*(.071f*k),q,navy,.013f*k,.009f*k,11);
      }
   }
   
   for(int i=0;i<6;i++){
     float a=.046f+.061f*i;
     V p=sole+B*(pos(a,.923f)*k);
     flourish(d,p,p+B.z*(.052f*k),sole+B*(pos(a+.017f,.894f)*k)+B.y*(.018f*k),sole+B*(pos(a+.022f,.864f)*k),cream,.009f*k);
   }
   d.box(MATTE,P(0,.066f,-.141f),{.15f*k,.066f*k,.081f*k},black,B);
 }
 void fist(Stage& d,V p,M B,V flesh,bool rolled){
    auto P=[&](float x,float y,float z){return p+B*V{x,y,z};};
    d.ell(SKIN,p,{.112f,.111f,.087f},flesh,B,17);
    for(int i=0;i<4;i++){
      V q=P(.031f,(1.51f-i)*.053f,.066f);
      d.ell(SKIN,q,{.098f-.009f*i,.034f,.047f},flesh,B*rz(-.057f*i),13);
      flourish(d,q+B*V{-.047f,-.027f,.044f},q+B*V{.044f,-.031f,.034f},q+B*V{.062f,-.029f,.032f},q+B*V{.069f,.029f,.024f},black,.007f);
    }
    d.ell(SKIN,P(-.042f,.061f,.081f),{.056f,.084f,.049f},flesh,B*rz(.693f),15);
    if(rolled)d.ell(SKIN,P(.098f,.061f,-.002f),{.041f,.074f,.079f},flesh,B,12);
 }
 void face(Stage& d,V p,M H,float k,bool boss,const Beat& a){
    float surprise=boss?pulse(51,72,86,101,a.f):a.shock;
    auto P=[&](float x,float y,float z){return p+H*V{k*x,k*y,k*z};};
    V flesh=boss?rgb(0xfab46b):skin;
    float jaw=boss?.323f:.239f;
    d.globe(SKIN,33,21,[&](V q,float u,float v){
      V v0{spow(q.x,.762f)*(jaw+.021f*q.y),.347f*spow(q.y,.861f),.254f*spow(q.z,.788f)+.053f*sq(q.y)};
      return Vertex{p+H*(v0*k),flesh,v0};},.36f);
    for(int j:{-1,1}){
      d.ell(SKIN,P(j*jaw,-.027f,0),V{.081f,.105f,.058f}*k,flesh,H,13);
      float o=1-.964f*bell((a.f-(boss?93:47))/3.1f),h=(.067f+surprise*.036f)*o;
      float x=boss?.137f:.111f;
      V eye=P(j*x,.061f,.234f);
      M B=H*ry(.298f*j)*rz(j*(.131f-.097f*surprise));
      d.ell(EYE,eye,V{.096f,h,.03f}*k,white,B,19);
      V iris=eye+B*V{(boss?-.034f+.017f*a.shoe:.023f+.021f*a.shock)*k,(-.029f+.043f*a.lift-.046f*a.drive+.048f*a.shock-.034f*a.shoe)*k*o,.029f*k};
      d.ell(EYE,iris,V{.037f,.052f*o,.014f}*k,black,B,15);
      d.ell(BRIGHT,iris+B*V{-.01f*k,.021f*k,.015f*k},gray(.011f*k),white,B,8);
      float brow=.117f+.086f*surprise+(boss&&j>0?.063f*s(117,133,a.f):0.f);
      flourish(d,P(.019f*j,brow-.017f,.291f),P(.074f*j,brow-.014f,.292f),P(.188f*j,brow+.121f,.233f),P(.256f*j,brow+.066f,.169f),black,.04f*k);
      if(boss){
        lobe(d,HAIR,P(.012f*j,-.078f,.29f),P(.057f*j,-.021f,.353f),P(.212f*j,-.138f,.333f),P(.324f*j,-.017f,.188f),black,.057f,.051f,H.z,.498f,-.778f);
        for(int i=0;i<4;i++)flourish(d,P((.103f+i*.017f)*j,-.235f,.259f),P(.206f*j,-.217f,.257f),P(.238f*j,-.24f+.02f*i,.241f),P(.263f*j,-.18f+.023f*i,.201f),navy,.0059f*k);
      }
    }
    d.ell(SKIN,P(0,-.013f,.258f),V{.069f,.101f,.092f}*k,skin,H*rx(-.491f),15);
    float h=.019f+.069f*surprise;
    d.ell(INK,P(0,-.163f,.245f),V{.119f,h,.033f}*k,black,H,19);
    d.ell(EYE,P(0,-.156f+.039f*surprise,.271f),V{.086f,.016f,.014f}*k,white,H,13);
    d.ell(HAIR,P(0,.211f,-.049f),V{jaw+.041f,.227f,.257f}*k,black,H,23);
    for(int i=0;i<7;i++){
      float x=(i-3)*.083f;
      V start=P(x,.266f,-.186f),tip=P(x-.149f,.264f+.11f*sinf(8*x),.237f);
      lobe(d,HAIR,start,P(x+.151f,.491f,-.127f),P(x+.046f,.571f,.187f),tip,navy,.091f*k,.073f*k,H.x,.566f);
      flourish(d,P(x+.021f,.342f,.139f),P(x+.013f,.461f,.221f),P(x-.082f,.342f,.276f),tip,boss?ash:blue,.013f*k);
    }
    if(!boss){
       d.ell(CLOTH,P(0,.251f,.016f),V{.338f,.082f,.281f}*k,red,H,22);
       for(int j:{-1,1}){
          d.ell(GLAZE,P(.119f*j,.272f,.277f),V{.111f,.104f,.048f}*k,cyan,H,15);
          d.ring(METAL,P(.119f*j,.274f,.288f),H,.107f*k,.021f*k,yellow,17);
          V end=P(-.574f,.111f*j+.132f+.041f*a.hit,.013f);
          lobe(d,CLOTH,P(-.24f,.261f,0),P(-.361f,.261f+.093f*j,.072f),P(-.391f,.1f+.076f*j,.021f),end,red,.066f,.024f,H.z,.375f);
       }
    }
 }
 void apprentice(Stage& d,const Beat& a){
   float duck=.144f*a.drive+.083f*a.hit,tilt=.122f*a.lift-.326f*a.drive+.294f*a.shock;
   V waist{-2.176f,.871f-duck,.687f};
   M B=ry(.453f)*rz(tilt)*rx(.092f+.073f*a.hit);
   auto P=[&](float x,float y,float z){return waist+B*V{x,y,z};};
   d.globe(CLOTH,25,16,[&](V q,float u,float v){
      V local=q*V{.296f+.093f*q.y,.434f,.239f};
      return Vertex{P(0,.311f,0)+B*local,yellow,local};});
   d.ell(CLOTH,P(0,.073f,.061f),{.312f,.256f,.263f},blue,B,21);
   d.box(CLOTH,P(0,.307f,.237f),{.209f,.204f,.041f},blue,B);
   d.bar(SKIN,P(0,.567f,0),P(0,.81f,0),.111f,skin,16);
   for(int j:{-1,1}){
      V ankle{-2.18f+.308f*j,0,.633f+.196f*j};
      V top=P(j*.127f,0,0),knee=knuckle(top,ankle+Y*.157f,.407f,.449f,{.294f*j,0,1});
      d.bar(CLOTH,top,knee,.139f,blue,14,.102f);
      d.bar(CLOTH,knee,ankle+Y*.17f,.109f,blue,15,.091f);
      d.ell(CLOTH,knee,gray(.111f),blue,B,15);
      boot(d,ankle,ry(.472f*j+.319f),.527f,false);
      d.stroke(CLOTH,P(.163f*j,.382f,.261f),P(.251f*j,.701f,.267f),P(.219f*j,.849f,-.089f),P(.119f*j,.26f,-.221f),blue,.051f,.041f,13);
      d.ell(METAL,P(.157f*j,.447f,.286f),gray(.044f),gold,B,12);
      V shoulder=P(.281f*j,.503f,.01f);
      V hand=j>0?a.holder:P(-.418f,.167f+.128f*a.shock,.081f);
      V elbow=knuckle(shoulder,hand,.449f,.445f,{.46f*j,-.693f,.308f});
      if(j<0)elbow=P(-.512f,.306f,-.159f);
      d.ell(CLOTH,shoulder,{.138f,.163f,.126f},yellow,B,16);
      d.bar(CLOTH,shoulder,elbow,.134f,yellow,15,.109f);
      d.ell(SKIN,elbow,gray(.111f),skin,B,14);
      d.bar(SKIN,elbow,hand,.109f,skin,12,.067f);
      d.ring(CLOTH,mix(shoulder,elbow,.749f),orient(elbow-shoulder),.12f,.024f,cream,18);
      d.ring(METAL,mix(elbow,hand,.82f),orient(hand-elbow),.079f,.014f,cyan,15);
      fist(d,hand,ry(.276f*j)*rz(.121f*j),cream,true);
   }
   V head=P(0,.891f,.106f);
   M H=B*ry(-.011f+.224f*a.shock)*rx(.096f-.281f*a.lift+.249f*a.drive-.226f*a.shock)*rz(-.13f*a.shock);
   face(d,head,H,.87f,false,a);
 }
 void master(Stage& d,const Beat& a){
    V waist{2.622f+.059f*a.shoe,1.17f+.064f*a.shoe,.322f};
    M R=ry(-.586f)*rz(.058f*a.shock-.111f*a.shoe);
    auto P=[&](float x,float y,float z){return waist+R*V{x,y,z};};
    d.globe(CLOTH,30,21,[&](V q,float u,float v){
       V v0=q*V{.491f+.18f*q.y,.574f,.327f};
       return Vertex{P(0,.407f,0)+R*v0,cream,v0};});
    d.lens(CLOTH,P(0,.021f,.253f),P(0,.984f,.163f),.239f,.144f,navy,R.z,.796f,21,.891f);
    d.lens(CLOTH,P(0,.327f,.411f),P(0,.893f,.281f),.071f,.034f,red,R.z,.641f);
    d.bar(SKIN,P(0,.611f,0),P(0,1.109f,0),.166f,skin,18);
    for(int j:{-1,1}){
      bool lifted=j<0;
      V sole=lifted?V{2.111f-.122f*a.shoe,.047f+.759f*a.shoe,.781f+.386f*a.shoe}:V{2.969f,.019f,.117f};
      M B=lifted?ry(-1.241f+.096f*a.shoe)*rx(.071f-.144f*a.shoe)*rz(.077f*a.shoe):ry(-.087f);
      V ankle=sole+B*V{0,.304f,-.084f};
      V seat=P(j*.188f,0,0);
      V knee=knuckle(seat,ankle,.611f,.576f,{-.723f,1.41f,.889f});
      if(lifted)knee+=V{-.185f,.079f,.122f}*a.shoe;
      d.solid(CLOTH,seat,knee,.194f,navy,.154f,15);
      d.ell(CLOTH,knee,gray(.17f),navy,{},16);
      d.solid(CLOTH,knee,ankle,.164f,navy,.152f,16);
      d.ring(CLOTH,ankle,orient(ankle-knee),.159f,.027f,blue,17);
      flourish(d,seat+Z*.184f,knee+Z*.191f,knee+Z*.165f,mix(ankle,knee,.134f)+Z*.153f,ash,.011f);
      boot(d,sole,B,lifted?1.079f:.818f,true);
      V shoulder=P(j*.464f,.731f,.018f);
      V elbow=P(j*.521f,.21f,.257f);
      V hand=P(-j*.211f,.481f+.087f*j,.397f);
      d.ell(CLOTH,shoulder,gray(.193f),cream,R,20);
      d.bar(CLOTH,shoulder,elbow,.187f,cream,19,.156f);
      d.ell(CLOTH,elbow,gray(.154f),cream,R,16);
      d.bar(CLOTH,elbow,hand,.149f,cream,18,.109f);
      d.ring(CLOTH,mix(elbow,hand,.843f),orient(hand-elbow),.126f,.021f,white,19);
      fist(d,hand,R*rz(j*.69f),white,false);
    }
    face(d,P(0,1.153f,0),R*ry(-.271f)*rx(.031f+.401f*a.shoe),1.039f,true,a);
 }
 // u crosses the splash, v runs from the lip to the curling crest.
 V wave(const Beat& a,float u,float v,float size=0){
   float t=sat((a.f-46-1.9f*u*u)/49.f),swell=s(0,.287f,t);
   float spread=s(0,.386f,t),curl=pulse(.074f,.469f,.732f,.998f,t);
   float collapse=s(.586f,.976f,t),peak=sin(pi*t);
   float x=.311f+1.116f*t+.328f*s(.671f,1,t);
   float ruffle=.037f*sinf(12*u+3*v+a.f*.061f)+.071f*cosf(7*u-5*v)+.023f*cosf(21*u-6*v);
   float height=.933f+1.304f*peak-.139f*u*u;
   V root{.246f+.297f*t,.95f-.812f*collapse,-.317f+u*.279f};
   V crest{x+.076f*cosf(5*u),height*(1-collapse)+.157f*collapse+.618f*ruffle,root.z+.692f*t+u*.181f*spread};
   V pt;
   if(v<.64f){
     float l=v/.64f;
     V b=root+V{.318f*t,.183f+.269f*peak,.112f};
     V c=crest+V{-.771f*spread,.027f*peak,-.128f};
     pt=bez(root,b,c,crest,l);
   }else{
     float l=(v-.64f)/.36f;
     V e=crest+V{(.288f-.344f*curl)*spread,-.643f*curl+.071f*ruffle,.052f*spread};
     V b=crest+V{.648f*spread,-.047f*peak,.087f};
     V c=e+V{.39f*spread,-.214f*curl,.061f};
     pt=bez(crest,b,c,e,l);
   }
   pt.x+=ruffle*(.176f+.926f*pow4(v));pt.y+=ruffle*v;
   pt+=V{size*.364f,size*.136f,size*.887f};
   pt=mix(root,pt,swell);
   float pool=s(87,100,a.f),x0=2*v-1;
   V landing{1.314f+.621f*x0*sqrtf(1-.557f*u*u),-.124f,.597f+.476f*u*sqrtf(1-.527f*x0*x0)};
   return mix(pt,landing,pool);
 }
 void inkMarks(Stage& d,const Beat& a){
    if(control)return;
    float kick=pulse(76,82,86,94,a.f);
    if(kick>.02f){
       for(int i=0;i<5;i++){
         V hook{1.307f+.163f*i,.114f+.403f*a.shoe,1.249f+.046f*i};
         V tip=hook-X*.047f+Y*(.347f*kick);
         flourish(d,hook,hook+V{-.087f,.054f,.037f},tip-X*.029f,tip,i%2?black:cream,.011f*kick);
       }
    }
    float appear=pulse(30,39,49,56,a.f);
    if(appear<.02f)return;
    float impact=s(43,47,a.f);
    for(int i=-7;i<=7;i++){
       float u=i/7.f;
       V q=a.wet+V{(.31f+.32f*u*u)*float(i<0?-1:1),.339f,.268f};
       float height=1.211f*appear*(1-.711f*impact)*(.227f+.676f*rnd(i+37));
       q.x+=.049f*u+.391f*(1-impact)*u;
       q.y+=.026f*i*(1-impact);
       float hook=.261f*impact;
       V start=q+V{.018f*u,height,.021f};
       V end=q+V{u*hook,-.091f*impact,.038f};
       flourish(d,start,q+Y*(height*.27f),q-Y*.071f,end,i%3?black:cream,.017f*appear+.0111f*impact,Z,14);
    }
    for(int i=0;i<9;i++){
       float v=i/8.f;
       V q=a.tip+V{.089f+.111f*v,.067f,.058f};
       V b=q+Y*(.121f+.314f*v)*(1-.74f*impact);
       flourish(d,b,q+Y*.052f,q-X*.023f,q+X*.076f*impact,black,.0081f*appear);
    }
 }
 void paintWall(Stage& d,const Beat& a){
   if(a.f<=46)return;
   if(a.f<96){
     // Uneven fingers of paint outrun the crown and roll back upon themselves.
     float spread=pulse(51,67,77,94,a.f);
     if(spread>.039f)for(int i=0;i<12;i++){
       float u=-.988f+1.942f*i/11;
       V p=wave(a,u,.553f),a1=wave(a,u,.683f);
       float high=.071f+.286f*rnd(i*933);
       V q=a1+V{.104f*bipolar(7*i),high,.298f*bipolar(9*i)}*spread;
       V end=q+V{.131f,-.059f,.143f*bipolar(16*i)}*spread;
       lobe(d,PAINT,p,a1+V{0,.151f,.036f}*spread,q,end,red,.066f*spread,.051f*spread,Z,.469f,-.679f);
       d.ell(PAINT,end,V{.036f,.041f,.031f}*spread,red,{},10);
       if(!control)flourish(d,p+Z*.037f,a1+Z*.052f,q+Z*.029f,end,cream,.006f*spread);
     }
   }
   
   float strength=s(46,57,a.f)*s(101,95,a.f);
   if(strength>.001f){
      d.grid(PAINT,46,45,[&](float u,float v){
         V q=wave(a,2*u-1,v);
         return Vertex{q,red,{u*1.896f,v*2.057f,.113f*cosf(v*11+u*6)}};
      });
      for(int j:{-1,1}){
         d.tube(PAINT,42,9,[&](float v){return wave(a,j,v);},crimson,.023f*strength,.049f*strength);
      }
      d.tube(PAINT,33,9,[&](float u){return wave(a,u*2-1,1);},red,.061f*strength,.032f*strength);
      for(int i=0;i<9;i++){
        float v=.164f+.082f*i;
        V c=(i%4<2)?rgb(0xff964a):cream;
        if(!control)d.tube(INK,31,7,[&](float u){return wave(a,.979f-.35f*u,v+.211f*u,.008f);},c,(.019f-.0011f*i)*strength,.001f);
      }
      for(int j=0;j<7;j++){
         float u=-.97f+j*.322f;
         V q=wave(a,u,1);
         V p=wave(a,u,.832f);
         V e=q+V{.21f*bipolar(j*33),-.291f-.153f*rnd(j*11),.173f*bipolar(31*j)}*strength;
         lobe(d,PAINT,p,q+X*.069f,q,e,red,.046f,.058f,Z,.59f,.37f);
         d.ell(PAINT,e,gray(.051f*strength),red,{},10);
      }
   }
   for(int i=0;i<39;i++){
      float delay=13*rnd(i*113),time=sat((a.f-46-delay)/(28.f+23.f*rnd(i*81)));
      if(time<.001f||time>.999f)continue;
      float angle=tau*.381967f*i;
      float speed=.44f+1.289f*rnd(129*i);
      V drift{.377f+speed*cosf(angle),0,speed*sinf(angle)};
      if(i%3==0)drift.x*=1.474f;
      float h=.564f+1.378f*rnd(i+32);
      V p=a.base+drift*(time+.184f)+Y*(4*time*(1-time)*h-.943f*sq(time));
      V v=norm(drift+Y*(4*h*(1-2*time)-1.886f*time));
      float r=(.016f+.054f*rnd(i+19))*s(0,.082f,time);
      d.ell(PAINT,p,{r,r,r*(1.31f+1.62f*abs(v.y))},red,orient(v),10);
   }
   // The crest rolls out into a broad puddle without staining the raised shoe.
   float puddle=s(81,103,a.f);
   if(puddle>.003f){
     V q{.991f+.499f*puddle,.014f,.6f};
     d.grid(PAINT,56,13,[&](float u,float v){
        float angle=u*tau;
        float r=(.91f+.073f*cosf(angle*7)+.034f*sin(13*angle))*v;
        V p{1.132f*r*cosf(angle)*puddle,.012f*(1-v)+.016f*sin(v*18-a.f*.12f)*puddle,r*sinf(angle)*puddle};
        return Vertex{q+p,red,p};
     },true);
     for(int i=0;i<22;i++){
        float g=i*2.399963f;
        V p=q+V{1.098f*cosf(g),0,.861f*sinf(g)}*puddle;
        float r=.056f+.162f*rnd(i*7);
        d.ell(PAINT,p,V{r,.019f,r*.681f}*puddle,red,ry(-g),13);
     }
   }
   for(int i=0;i<17;i++){
      float f=sat((a.f-87-8*rnd(43*i))/31);
      if(f<.002f||f>.998f)continue;
      V p{1.345f+.799f*f+(.151f+.318f*f)*sinf(i*35),.036f+(.271f+.352f*rnd(373*i))*4*f*(1-f),.602f+(.23f+.647f*f)*cosf(41*i)};
      float size=(.029f+.033f*rnd(i*7))*s(1,.891f,f);
      d.ell(PAINT,p,{size,size*1.73f,size},red,rz(-.461f+1.131f*f),12);
   }
 }
 void perform(Stage& d){
   Beat a(d.frame);
   float swing=s(0,28,a.f),strike=s(28,46,a.f),turn=s(50,80,a.f),under=s(75,111,a.f),out=s(117,144,a.f);
   V aim{-1.471f+.56f*swing+.903f*strike+1.293f*turn+.504f*under+.346f*out,1.326f+.717f*swing-.511f*strike-.029f*turn-.595f*under+.587f*out,.369f-.599f*swing+.233f*strike+.451f*turn+.542f*under-.088f*out};
   V eye=aim+V{-.657f+.497f*swing+.693f*turn-.461f*under,-.271f-.721f*swing+1.742f*strike-1.533f*turn+1.184f*under-.416f*out,4.717f+.831f*strike-2.854f*under+.612f*out};
   d.view(eye,aim,4.129f+1.049f*swing+2.239f*strike-1.42f*turn-3.17f*under+2.379f*out,aim,6.64f,-.071f+.192f*swing-.134f*strike-.113f*turn+.214f*under+.049f*a.hit);
   d.sun({-.303f,1.063f,.863f},{.019f,1.571f,0},8.163f);
   d.softness=.017f;d.keep=1.298f;d.bloom=.006f;d.grain=2.89f;d.vignette=.164f;
   d.horizon=gold;d.zenith=orange;
   mill(d);barrel(d,a);machine(d,a);apprentice(d,a);master(d,a);
   paintWall(d,a);inkMarks(d,a);
 }
}
