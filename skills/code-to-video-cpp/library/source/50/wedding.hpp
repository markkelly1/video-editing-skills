namespace wedding{
 const V navy=rgb(0x192049),black=rgb(0x2a1633),tux=rgb(0x304170),cream=rgb(0xffedca),white=rgb(0xfffcf0),
   teal=rgb(0x146571),wine=rgb(0xb32643),red=rgb(0xf95445),skin=rgb(0xffb379),rust=rgb(0xa94031),
   brown=rgb(0x702339),rose=rgb(0xff836d),gold=rgb(0xffbc3d),wood=rgb(0xbb5e40);
 V paint(Stage& d,int m,V p,V n,V eye,V col,V uv,float z){
   float h=dot(n,d.lamp),v=dot(n,eye);
   if(m<=DECOR){
     float mottled=.052f*noise(p*V{7,4,9})+.027f*noise(p*V{28,79,51});
     if(m==PANE)return col*(1.07f+mottled);
     float sun=.34f*s(.043f,.8f,h)+.18f*s(-.81f,.51f,sinf(1.71f*p.x-.9f*p.y+.45f*p.z));
     V c=col*(.662f+sun+mottled);
     if(m==SET)c=c*(.77f+.23f*s(.32f,.77f,d.shade(p,n)));
     return mix(c,rgb(0xffd8a8),.367f*s(1.16f,8.9f,z-d.focus));
   }
   float lit=h<-.179f?0.f:d.shade(p,n);
   float val=s(.37f,.64f,lit);
   V shadow=col*V{.694f,.603f,.729f}+V{17,7,21};
   if(m==EYE)val=1;
   if(m==SKIN||m==CHIN)shadow=col*V{.886f,.603f,.588f}+V{5,5,24};
   V c=mix(shadow,col,val);
   if(m==SILK||m==GOLD||m==GLAZE){
     float shine=dot(n,norm(d.lamp+eye));
     float hit=s(.849f,.861f,shine)*s(.955f,.937f,shine);
     c+=V{78,74,93}*hit*val;
   }
   if(m!=EYE&&m!=LEAF)c+=V{41,23,9}*s(.223f,.167f,v)*s(-.2f,.31f,h);
   return c;
 }
 void chapel(Stage& d){
   d.box(DECOR,{0,3.8f,-6.17f},{13,6,.1f},rgb(0x5687a2));
   d.box(SET,{0,-.1f,-2},{15,.1f,10},rgb(0xd17d59));
   for(int i=-9;i<=9;i++){
     float x=1.74f*i;
     V w{x,1.351f,-5.85f};
     for(int k=0;k<3;k++){
       float r=.767f-k*.116f;
       V c=k==0?rgb(0x355e80):k==1?rgb(0xffca76):rgb(0xffe6a5);
       int m=k<2?DECOR:PANE;
       d.box(m,w+V{0,.652f,.051f*k},{r,1.78f,.03f},c);
       d.ell(m,w+V{0,2.412f,.049f*k},{r,r*1.82f,.039f},c,{},23);
     }
     for(int j=-1;j<=1;j++)
       d.bar(DECOR,w+V{.328f*j,-1,.17f},w+V{.328f*j,2.99f,.17f},.027f,rgb(0xd08c4c));
     for(int j=0;j<4;j++){
       V q=w+V{0,.371f+j*.694f,.194f};
       d.ring(PANE,q,{},.301f,.046f,rgb(0x9dd9df),14,5);
       d.ell(PANE,q,{.135f,.135f,.036f},j%2?gold:rose,rz(pi*.25f),6);
       d.bar(DECOR,q-X*.55f-Y*.348f,q+X*.55f-Y*.348f,.024f,rgb(0xb37748));
     }
     d.solid(SET,{x+.86f,0,-5.483f},{x+.86f,6,-5.483f},.125f,rgb(0xb7d6ca),.096f,11);
     for(float y:{.4f,.56f,2.84f,2.99f,3.05f})
       d.solid(SET,{x+.86f,y,-5.483f},{x+.86f,y+.07f,-5.483f},.19f,gold,.18f,10);
   }
   for(int j:{-1,1}){
     for(int k=0;k<4;k++){
       float x=j*(3.73f+.61f*k);
       V base{x,0,-4.86f+1.3f*k};
       d.solid(SET,base,base+Y*6,.281f,rgb(0x437389),.231f,16);
       for(float h:{.15f,.31f,.43f,3.25f,3.41f})
         d.solid(SET,base+Y*h,base+Y*(h+.08f),.321f,gold,.318f,15);
     }
     for(int i=0;i<3;i++){
       V base{j*3.39f,.02f,-2.981f+.61f*i};
       d.box(SET,base+Y*.43f,{1.61f,.41f,.078f},rgb(0x663048));
       d.bar(SET,base+Y*.87f-X*1.61f,base+Y*.87f+X*1.61f,.063f,wood);
     }
   }
   for(int k=-3;k<=3;k++){
     V a{2.69f*k-1.345f,4.39f,-4.49f},b=a+X*2.69f;
     auto garland=[&](float t){return mix(a,b,t)-Y*(1.31f*sinf(t*pi));};
     d.tube(DECOR,34,9,garland,teal,.113f);
     for(int i=1;i<20;i++){
       V c=garland(i/20.f);
       d.ell(DECOR,c+Z*.09f,{.13f,.069f,.084f},i%3?rgb(0x598868):rgb(0x38856b),rz(.8f*sinf(3.451f*i)),8);
       if(i%3==0)d.ell(PANE,c+Z*.16f,{.092f,.088f,.045f},i%2?red:cream,{},8);
     }
   }
 }
 void topper(Stage& d,V p,M B,float r){
    auto at=[&](float h){return p+B.y*(r*h);};
    d.ell(SILK,p,{r*1.337f,r*.111f,r*1.223f},navy,B,34);
    d.solid(SILK,p,at(1.191f),r*.791f,navy,r*.935f,36);
    d.solid(CLOTH,at(.092f),at(.332f),r*.821f,wine,r*.843f,30);
    d.solid(GOLD,at(.086f),at(.129f),r*.832f,gold,r*.831f,30);
    d.ell(INK,at(-.109f),{r*.81f,r*.041f,r*.794f},rgb(0x170c21),B,27);
    d.ring(SILK,at(-.115f),B*rx(pi*.5f),r*.814f,r*.042f,rgb(0x69557a),30,6);
 }
 void tie(Stage& d,V p,M B,float r,V c){
    for(int j:{-1,1}){
      M W=B*rz(-j*.181f);
      d.ell(CLOTH,p+W.x*(r*.658f*j),{r*.533f,r*.596f,r*.241f},c,W,15);
      d.bar(INK,p+W.x*(r*.182f*j)+W.z*(r*.221f),p+W.x*(r*.79f*j)+W.z*(r*.26f),.021f,c*.51f,7,.001f);
    }
    d.ell(GLAZE,p+B.z*(r*.119f),{r*.38f,r*.37f,r*.29f},c,B,13);
 }
 void bench(Stage& d,V pivot,M tilt){
   auto P=[&](float x,float y,float z){return pivot+tilt*V{x,y,z};};
   d.box(WOOD,P(0,-.05f,0),{2,.083f,.382f},wood,tilt);
   d.box(WOOD,P(0,.411f,-.344f),{2,.453f,.069f},rgb(0x783446),tilt);
   d.bar(GOLD,P(-2,.901f,-.344f),P(2,.901f,-.344f),.043f,gold,9);
   for(int j:{-1,1}){
     d.box(WOOD,P(j*1.96f,.371f,-.351f),{.08f,.563f,.083f},wood,tilt);
     d.ell(GOLD,P(j*1.96f,.982f,-.351f),{.118f,.121f,.118f},gold,tilt,15);
     d.box(WOOD,pivot+V{j*1.921f,-.343f,0},{.092f,.31f,.273f},brown);
     d.bar(GOLD,pivot+X*(j*1.922f)+Z*.294f,pivot+X*(j*1.922f)+Z*.338f,.079f,gold,10);
   }
 }
 void guest(Stage& d,int k,V p,M B,float f){
    bool groom=k==2;float tall=k==0?1.f:groom?.76f:.37f;
    float ht=.69f+.319f*tall;
    V color=groom?navy:k?rgb(0x728c64):teal;
    float tilt=groom?.432f*s(12,26,f)*s(50,33,f):.55f*s(12+k*3,29+k*3,f)*s(61,45,f)-.24f*bell((f-57)/8);
    M A=B*rx(tilt);
    auto P=[&](float x,float y,float z){return p+A*V{x,y,z};};
    d.ell(CLOTH,P(0,ht*.45f,0),{.404f-.127f*tall,.638f,.315f-.113f*tall},color,A,24);
    d.lens(CLOTH,P(0,ht*.404f,.23f),P(0,ht+.115f,.161f),.146f,.049f,cream,A.z,.88f,12,1);
    for(int j:{-1,1}){
       V elbow=P(j*.335f,ht*.438f,.04f),hand=P(j*.205f,ht*.219f,.381f);
       d.ell(CLOTH,P(j*.286f,ht*.623f,.036f),{.097f,.239f,.115f},color,A*rz(.25f*j),14);
       d.bar(CLOTH,elbow,hand,.103f,color,11,.081f);
       d.ell(CLOTH,hand,{.107f,.089f,.138f},cream,A,13);
       for(int t=-1;t<2;t++){
          d.ell(FOLD,hand+A*V{.059f*t,-.028f,.088f},{.038f,.048f,.066f},cream,A,9);
       }
       V knee=p+B*V{.151f*j,.079f,.448f};
       if(groom)knee=p+V{.148f*j,-.407f,.014f};
       d.bar(CLOTH,p+B.x*(j*.148f),knee,.127f,navy,13,.111f);
       d.ell(CLOTH,knee,{.113f,.115f,.119f},navy,B,13);
       V ankle=knee-Y*(groom?.407f:.515f);
       d.bar(CLOTH,knee,ankle,.112f,navy,10,.089f);
       d.ell(SILK,ankle+B.z*.09f,{.115f,.102f,.203f},black,B,15);
    }
    float shock=s(44+k*3,55+k*3,f)*s(112,72,f);
    M H=A*ry((k==1?1.22f:.769f)*s(58,81,f))*rx(-.48f*shock+.235f*s(78,115,f)-.42f*s(115,135,f));
    V head=P(0,ht+.323f,.043f);
    auto Q=[&](float x,float y,float z){return head+H*V{x,y,z};};
    V flesh=k==2?rgb(0xd57755):k?rgb(0xffc582):rgb(0xf4854a);
    float ww=.354f-.146f*tall,hh=.271f+.118f*tall;
    d.ell(SKIN,head,{ww,hh,.25f},flesh,H,25);
    d.ell(HAIR,Q(0,.128f,-.117f),{ww+.021f,hh*.801f,.211f},k==1?gold:brown,H,18);
    tie(d,P(0,ht-.03f,.21f),A,.13f,k==1?teal:wine);
    for(int j:{-1,1}){
       d.ell(SKIN,Q(j*ww,0,0),{.071f,.112f,.052f},flesh,H,13);
       V e=Q(.071f*j,.046f,.235f);
       float op=1-.921f*sat(tilt*1.881f)+.338f*shock-.659f*bell((f-118)/3.2f);
       d.ell(EYE,e,{.067f,.094f*op,.034f},white,H,15);
       d.ell(INK,e+H*V{.028f*shock,.018f*shock,.033f},{.027f,.038f*op,.013f},black,H,12);
       flourish(d,Q(.011f*j,.147f+.052f*shock,.23f),Q(.031f*j,.209f+.045f*shock,.23f),Q(.131f*j,.181f+.053f*shock,.19f),Q(.151f*j,.141f+.041f*shock,.17f),black,.024f);
    }
    if(k==0){
       for(int j:{-1,1}){
          V eye=Q(j*.114f,.014f,.301f);
          d.ring(INK,eye,H,.106f,.012f,navy,20,6);
          d.bar(INK,eye+H.x*(.102f*j),Q(j*.223f,.027f,-.018f),.009f,navy,6);
       }
    }
    if(k==1){
       lobe(d,HAIR,Q(.248f,.218f,-.17f),Q(.129f,.297f,.17f),Q(-.184f,.371f,.272f),Q(-.136f,.076f,.24f),gold,.077f,.065f,H.z,.77f);
       for(int j:{-1,1})for(int t=0;t<4;t++)d.ell(INK,Q(j*(.161f+.027f*t),-.037f+.023f*sin(15*t+.9f),.228f-.009f*t),gray(.008f),rust,H,8);
    }
    d.ell(SKIN,Q(0,-.049f,.293f),{.068f+.048f*(1-tall),.071f,.089f+.121f*tall},rose,H*rx(.318f),17);
    d.ell(INK,Q(0,-.162f,.211f),{.057f,.009f+.054f*shock,.014f},black,H,14);
    if(!groom){
      float fly=sat((f-(45+k*3))/39.f);
      V h=Q(0,hh*.831f+.041f*k,-.011f)+V{-4.99f*fly,fly*(6.121f-7.42f*fly),-.521f*fly};
      topper(d,h,H*rz(8.49f*fly)*rx(4.11f*fly),.317f-.053f*tall);
    }
 }
 void bouquet(Stage& d,V grip,M B,float f){
   V stalk=rgb(0x2a8455),pink=rgb(0xf32657),carmine=rgb(0xd30c36);
   for(int i=0;i<9;i++){
      float a=2.399963f*i,r=.101f*sqrtf(i);
      V leaf=B*V{cosf(a),.19f,sinf(a)};
      V bud=grip+leaf*r+B.y*(.549f-.3f*r-.581f*sq(r));
      d.bar(LEAF,grip+leaf*(.027f*i/7.f)-B.y*.23f,bud,.012f,stalk,6);
      lobe(d,LEAF,grip+B.y*.145f,bud+leaf*.146f,bud+leaf*.198f,bud+leaf*.177f+B.y*.072f,stalk,.087f,.012f,leaf,.85f);
      V c=i%3?pink:carmine;
      M H=B*ry(a)*rz(-.34f-r*1.251f)*rx(.662f);
      d.globe(LEAF,19,10,[&](V q,float u,float v){
         float w=.147f*(1+.15f*q.y+.088f*cosf(5*tau*u));
         V local=q*V{w,.133f,w};
         return Vertex{bud+H*local,c,local};});
      d.loft(INK,21,6,[&](float t){
         float y=7*t,rad=.12f*(1-.85f*t);
         V v{rad*cosf(y),sqrtf(sq(.143f)-sq(rad))+.011f,rad*sinf(y)};
         return Vertex{bud+H*v,mix(rose,brown,t),gray(.018f-.012f*t)};
      },H.y);
   }
   tie(d,grip+B.y*.112f,B,.193f,gold);
   for(int j:{-1,1}){
     V p=grip+B.y*.124f;
     float wave=.031f*sin(.18f*f+j);
     lobe(d,FOLD,p,p+B*V{.193f*j,-.045f,.113f},p+B*V{.146f*j,-.229f,.058f},p+B*V{.297f*j+wave,-.269f,.091f},gold,.052f,.013f,B.z,.22f);
   }
 }
 V releasePoint{-1.346f,2.041f,-.267f};
 void bride(Stage& d,float f){
   V waist{-2.042f,1.123f,-.602f};
   float bow=pulse(9,27,33,43,f),wind=pulse(53,67,68,78,f),throwUp=pulse(68,78,83,103,f);
   M R=ry(.609f)*rz(.073f-.31f*wind+.189f*throwUp)*rx(.54f*bow);
   auto P=[&](float x,float y,float z){return waist+R*V{x,y,z};};
   d.grid(CLOTH,36,15,[&](float u,float t){
       float a=u*tau,r=.184f+.602f*powf(1-t,.69f);
       r+=.026f*sinf(a*13)*sq(1-t);
       V q{r*cosf(a),-1.068f*(1-t)+.024f*cosf(a*13),r*sinf(a)};
       return Vertex{waist+q,cream,q};
   },true);
   d.lens(CLOTH,P(0,-.273f,0),P(0,.594f,0),.238f,.216f,white,R.z,.61f,15,.35f);
   d.ell(GOLD,P(0,.043f,0),{.24f,.048f,.22f},gold,R,21);
   d.ell(SKIN,P(0,.56f,.031f),{.106f,.171f,.114f},skin,R,15);
   V head=P(0,.819f,.054f);
   M H=R*ry(.372f+.297f*wind-.549f*throwUp)*rx(.126f-.3f*throwUp);
   auto Q=[&](float x,float y,float z){return head+H*V{x,y,z};};
   d.globe(SKIN,25,14,[&](V u,float v,float w){
      V q{.244f*u.x*(1+.148f*u.y),.296f*u.y,.224f*u.z+.038f*sq(u.y)};
      return Vertex{head+H*q,skin,q};
   });
   d.ell(HAIR,Q(0,.096f,-.123f),{.297f,.319f,.227f},brown,H,25);
   d.ell(HAIR,Q(-.057f,.299f,-.236f),{.193f,.207f,.177f},rust,H,19);
   lobe(d,HAIR,Q(-.279f,-.067f,.028f),Q(-.284f,.269f,.178f),Q(.051f,.397f,.169f),Q(.237f,.169f,.09f),brown,.097f,.116f,H.z,.58f);
   d.grid(FOLD,23,13,[&](float u,float v){
     V q{(u-.5f)*(.213f+.782f*v),.391f-1.454f*v+.022f*sinf(28*u),-.254f-.391f*v+.037f*cosf(31*u+v*1.4f)};
     return Vertex{head+R*q,rgb(0xfff4e9),q};});
   for(int i=-2;i<=2;i++)d.ell(LEAF,Q(.068f*i,.341f+.087f*cosf(.78f*i),-.117f),gray(.061f),i%2?rose:cream,H,12);
   for(int j:{-1,1}){
     float o=1-.872f*bow;
     V e=Q(.089f*j,.019f,.208f);
     d.ell(EYE,e,{.052f,.078f*o,.016f},white,H,15);
     d.ell(INK,e+H*V{.019f,.003f,.013f},{.027f,.053f*o,.014f},brown,H,12);
     flourish(d,Q(.043f*j,.04f*o,.231f),Q(.084f*j,.104f*o,.219f),Q(.121f*j,.072f*o,.207f),Q(.181f*j,.067f*o,.163f),black,.015f);
     d.ell(SKIN,Q(.147f*j,-.051f,.172f),{.063f,.021f,.011f},rose,H,10);
     d.ell(GOLD,Q(.248f*j,-.089f,-.033f),{.029f,.057f,.029f},gold,H,12);
   }
   d.ell(SKIN,Q(0,-.048f,.224f),{.029f,.034f,.038f},skin,H,12);
   flourish(d,Q(-.059f,-.116f,.207f),Q(-.027f,-.161f,.218f),Q(.039f,-.154f,.218f),Q(.072f,-.107f,.207f),wine,.017f);
   V hand=mix(P(.193f,.137f-.131f*wind,.49f),releasePoint,throwUp);
   for(int j:{-1,1}){
     V shoulder=P(.239f*j,.399f,0);
     V wrist=hand+X*(.054f*j)+V{.126f*j,.078f*j,-.052f}*throwUp;
     V elbow=knuckle(shoulder,wrist,.381f,.354f,V{.273f*j,-1,-.088f});
     d.ell(CLOTH,shoulder,{.148f,.171f,.147f},white,R,15);
     d.bar(SKIN,shoulder,elbow,.073f,skin,12,.061f);
     d.bar(CLOTH,elbow,wrist,.072f,cream,11,.042f);
     d.ell(CLOTH,wrist,{.061f,.089f,.039f},cream,R,12);
     for(int k=0;k<3;k++)d.bar(FOLD,wrist+V{.023f*(k-1),.039f,.021f},wrist+V{(.04f*k-.049f)*throwUp,.084f+.097f*throwUp,.05f},.016f,cream,6,.011f);
   }
   if(f<78)bouquet(d,hand,rx(.34f+throwUp*.122f)*rz(-.463f+.342f*wind),f);
 }
 struct Head{
   V p; M B;
   float drop,sway,puff;
   V at(float x,float y,float z)const{
     float cheek=bell((y+.418f)*2.419f);
     return V{(.481f+.17f*cheek+.054f*puff*cheek)*x-sway*cheek,.581f*y-drop*sq(sat(-y)),(.471f+.087f*cheek)*z+.052f*cheek};
   }
   V front(float x,float y,float depth=.0f)const{
     return p+B*(at(x,y,sqrtf(max(.001f,1-x*x-y*y)))+Z*depth);
   }
 };
 void uncle(Stage& d,V p,M A,float f){
   float nap=sin(f*.243f),snore=pulse(17,40,48,66,f),wake=s(72,77,f),surprise=pulse(74,79,93,124,f),grin=s(121,134,f);
   float eclipse=bell((f-112)/3.51f),rush=pulse(73,92,109,118,f),squash=bell((f-113)/4.71f),settle=bell((f-123)/5.73f);
   float lean=.243f-.55f*snore+.061f*nap*(1-wake)-.129f*bell((f-69)/5)+.196f*rush+.26f*eclipse-.229f*wake;
   M R=A*ry(-.49f+.221f*wake)*rz(.116f+.078f*snore-.116f*wake+.103f*eclipse)*rx(lean);
   auto P=[&](float x,float y,float z){return p+R*V{x,y,z};};
   d.globe(CLOTH,36,19,[&](V q,float u,float v){
      V a=q*V{.669f*(1-.152f*q.y),.714f,.538f*(1-.21f*q.y)};
      return Vertex{P(0,.559f,0)+R*a,tux,a};});
   d.grid(CLOTH,14,17,[&](float u,float v){
      float y=-.339f+v*1.196f,x=(u-.5f)*(.183f+.892f*v),z=sqrtf(max(.001f,1-x*x-y*y));
      V a=V{x,y,z}*V{.675f*(1-.152f*y),.719f,.552f*(1-.21f*y)};
      return Vertex{P(0,.559f,0)+R*a,cream,a};});
   for(int i=0;i<3;i++){
      float y=.543f+.141f*i;
      d.ell(GOLD,P(0,y,.561f-.04f*i),{.031f,.031f,.024f},gold,R,13);
   }
   for(int j:{-1,1}){
      lobe(d,SILK,P(.057f*j,.291f,.507f),P(.311f*j,.727f,.443f),P(.461f*j,.973f,.342f),P(.407f*j,1.183f,.124f),navy,.09f,.056f,R.z,.78f,.934f);
      V knee=p+A*V{j*.33f,-.037f,.422f},ankle=knee+A*V{j*.04f,-.405f,.034f};
      d.bar(CLOTH,p+A.x*(j*.239f),knee,.217f,navy,17,.163f);
      d.ell(CLOTH,knee,{.17f,.161f,.169f},navy,A,15);
      d.bar(CLOTH,knee,ankle,.159f,navy,17,.116f);
      d.ell(SILK,ankle+A.z*.141f,{.151f,.118f,.268f},black,A,18);
   }
   d.tube(GOLD,21,7,[&](float u){return bez(P(.023f,.542f,.561f),P(.153f,.279f,.633f),P(.411f,.176f,.519f),P(.568f,.531f,.313f),u);},gold,.011f);
   tie(d,P(0,1.01f,.392f),R,.267f,red);
   // Separate drawings for the closed pose, one loose smear and the eye-popping recovery.
   float smear=f==75?1.f:0.f,rattle=bell((f-78)/6)*sin((f-74)*.896f);
   float sway=.139f*rattle+.728f*smear+.057f*snore;
   float drop=.096f+.127f*snore+.071f*surprise+.258f*smear+.059f*rattle-.06f*eclipse;
   M H=R*ry(-.098f-.257f*surprise-.017f*grin)*rz(-.073f+.156f*snore+.227f*grin)*rx(-.169f-.083f*snore-.224f*surprise+.279f*eclipse);
   V head=P(0,1.513f+.051f*nap*(1-wake)+.137f*surprise-.189f*squash+.071f*settle+.029f*grin*sinf(f*.85f),.092f+.091f*snore+.037f*surprise);
   Head form{head,H,drop,sway,snore+.513f*eclipse};
   auto Q=[&](float x,float y,float z){return head+H*V{x,y,z};};
   auto J=[&](float x,float y,float z=.01f){return form.front(x,y,z);};
   d.globe(CHIN,53,34,[&](V q,float u,float v){
      V a=form.at(q.x,q.y,q.z);return Vertex{head+H*a,skin,a};});
   d.ell(HAIR,Q(.014f,.039f,-.252f),{.488f,.342f,.247f},brown,H,24);
   float eyes=sat(wake*(1-eclipse)*(1-bell((f-94)/2.43f)))*(1-.173f*grin);
   for(int j:{-1,1}){
     d.ell(SKIN,Q(j*.501f,-.024f,.013f),{.138f,.154f,.083f},rose,H*rz(j*.242f),19);
     flourish(d,Q(.469f*j,-.043f,.096f),Q(.574f*j,.129f,.121f),Q(.648f*j,-.023f,.076f),Q(.539f*j,-.104f,.091f),rust,.023f);
     for(int k=0;k<3;k++){
       V a=Q(j*(.391f+.042f*k),.293f-.047f*k,-.132f);
       V end=Q(j*(.471f+.018f*k),.018f-.092f*k,.172f-.043f*k);
       lobe(d,HAIR,a,a+H*V{j*.082f,.021f,.113f},end+H*V{.042f*j,.043f,.067f},end,k==1?rust:brown,.065f,.063f,H.z,.672f);
     }
     V eye=J(.27f*j,.209f);
     float tall=.057f+.12f*eyes+.027f*surprise;
     M B=H*ry(j*.268f)*rz(.114f*j);
     if(eyes>.02f){
       d.ell(EYE,eye,{.131f,tall,.041f},white,B,25);
       V pupil=eye+B*V{-.053f*surprise-.047f*grin,.049f*surprise-.026f*grin,.041f};
       d.ell(INK,pupil,{.044f,.057f,.023f},black,B,17);
       d.ell(BRIGHT,pupil+B*V{-.012f,.019f,.023f},gray(.013f),white,B,8);
       flourish(d,J(.061f*j,.196f,.038f),J(.117f*j,.72f,.052f),J(.49f*j,.634f,.039f),J(.512f*j,.213f,.042f),brown,.018f*(1-grin));
     }else{
       V c=J(.299f*j,.193f,.039f);
       d.ell(SKIN,c,{.13f,.075f,.031f},rgb(0xf9a66f),B,19);
       flourish(d,J(.058f*j,.151f,.048f),J(.219f*j,.027f,.096f),J(.366f*j,.011f,.092f),J(.563f*j,.183f,.04f),black,.021f);
     }
     float brow=.386f+.23f*surprise+.12f*grin+.342f*smear;
     flourish(d,J(.081f*j,brow,.027f),J(.214f*j,brow+.17f,.083f),J(.327f*j,brow+.072f,.067f),J(.629f*j,brow-.019f,.027f),brown,.048f);
     V blush=J(.619f*j,-.239f,.003f);
     d.ell(INK,blush,{.119f,.065f,.014f},rose,H*ry(j*.521f)*rz(j*.164f),19);
     for(int k=0;k<3;k++){
       float x=.457f+.059f*k;
       flourish(d,J(j*x,-.309f,.036f),J(j*(x+.042f),-.254f,.039f),J(j*(x+.041f),-.21f,.039f),J(j*(x+.078f),-.151f,.033f),rust,.006f);
     }
   }
   V lip=J(0,-.517f,.035f);
   float lipW=.073f+.034f*nap*(1-wake)+.063f*surprise+.102f*grin;
   float lipH=.052f+.038f*snore+.063f*surprise+.04f*grin*(.78f+.22f*sinf(f*.86f));
   M L=H*rx(.45f);
   d.globe(INK,30,12,[&](V q,float u,float v){
      V t{lipW*q.x,lipH*q.y+sq(q.x)*.087f*grin,.032f*q.z};
      return Vertex{lip+L*t,black,t};});
   if(grin>.01f)
      d.ell(INK,lip+L*V{.002f,.041f,.029f},{lipW*.81f*grin,.032f*grin,.011f},white,L,18);
   d.ell(INK,lip+L*V{.005f,-lipH*.55f,.029f},{lipW*.661f,lipH*.294f,.011f},red,L,15);
   for(int j:{-1,1}){
     V q=J(.009f*j,-.207f,.078f);
     V end=J(j*.739f,-.182f+.147f*grin-.047f*snore,.096f);
     V middle=J(.396f*j,-.482f+.146f*grin,.171f);
     lobe(d,HAIR,q,q+H*V{j*.139f,.048f,.048f},middle,end,brown,.097f,.064f,H.z,.66f,-.71f);
     flourish(d,middle-H.y*.056f,J(j*.373f,-.331f,.202f),end+H*V{j*.063f,-.073f,.072f},end+H.y*.048f,brown,.028f);
     flourish(d,J(.081f*j,-.734f,.012f),J(.211f*j,-.847f,.04f),J(.407f*j,-.679f,.036f),J(.538f*j,-.463f,.024f),rust,.009f);
   }
   d.ell(SKIN,J(0,-.057f-.045f*grin,.081f),{.184f,.152f,.171f},red,H,27);
   d.ell(INK,J(.059f,.032f-.045f*grin,.24f),{.052f,.028f,.017f},cream,H*rz(.227f),13);
   // The hat turns mouth up as the hands extend.
   float flip=s(74,97,f),hit=bell((f-113)/3.51f)-.291f*bell((f-119)/4.08f);
   V catchPt{1.349f-.116f*s(116,136,f),1.227f-.199f*hit+.039f*grin,1.042f-.071f*grin};
   V brim=mix(Q(0,.436f,-.06f),catchPt,flip)+V{-.861f,1.323f,.562f}*(4*flip*(1-flip));
   M cap=ry(-.491f+.491f*flip)*rx((lean-.219f)*(1-flip)+pi*flip-.376f*flip)*rz(.169f*(1-flip)+.174f*hit);
   topper(d,brim,cap,.445f);
   for(int j:{-1,1}){
     V shoulder=P(j*.498f,.879f,.038f);
     V aim=brim+cap*V{j*.527f,-.009f,.042f};
     float reach=s(76,96,f);
     V hand=mix(P(j*.478f,.28f,.371f),aim,reach);
     V elbow=knuckle(shoulder,hand,.561f,.553f,{.82f*j,-.671f,.041f});
     lobe(d,CLOTH,shoulder+R.y*.147f,shoulder,elbow,elbow-Y*.11f,tux,.198f,.196f,R.z,.394f,-.26f);
     d.ell(CLOTH,elbow,{.157f,.16f,.157f},tux,R,16);
     d.bar(CLOTH,elbow,hand,.159f,tux,14,.123f);
     V end=mix(elbow,hand,.829f);
     d.solid(CLOTH,end,hand,.146f,white,.144f,14);
     d.ell(CLOTH,hand,{.128f,.111f,.12f},cream,R,17);
     for(int k=0;k<3;k++){
       V cen=hand+V{-.038f*j+.027f*k*j,.061f-.064f*k,.063f};
       d.ell(FOLD,cen,{.122f-.009f*k,.039f,.073f},white,rz(.176f*j),14);
     }
     d.ell(FOLD,hand+V{-.038f*j,.085f,-.013f},{.091f,.064f,.062f},white,R*rz(-j*.398f),14);
   }
   if(f>=78){
     float t=sat((f-78)/34.f);
     V target=catchPt+V{-.034f,.071f,.002f};
     V pos=mix(releasePoint,target,t)+V{.056f,.976f,.117f}*(4*t*(1-t));
     M B=rx(.455f-.277f*t+.117f*hit)*rz(-.473f+.82f*t+tau*t)*ry(.487f*t);
     bouquet(d,pos,B,f);
     if(f>=112){
       float q=(f-112)/28;
       for(int i=0;i<8;i++){
         float j=i%2?1:-1;
         V cen=target+V{-.091f,.431f,.021f}+V{(.193f+.73f*q)*j*(.61f+.442f*rnd(i+1)),(1.83f+1.2f*rnd(i))*q-4*q*q,q*.392f};
         d.ell(LEAF,cen,{.038f,.084f,.027f},i%3?red:wine,rz(j*(i*.621f+q*6))*ry(tau*q),13);
       }
     }
   }
 }
 void perform(Stage& d){
   float film=d.frame;
   float f=(film>=42&&film<98)||(film>=110&&film<117)?film:floorf(film*.5f)*2;
   float track=s(0,47,film),zoom=s(81,127,film),rise=pulse(43,61,89,101,film);
   V aim{.028f+.213f*track+1.28f*zoom,1.69f+.337f*rise+.051f*zoom,0};
   d.view(aim+V{-1.191f+1.891f*track-.881f*zoom,.793f-.689f*track+.517f*zoom,7.82f-.891f*zoom},aim,7.78f-.847f*track-3.04f*zoom,aim,5,.011f*sin(.069f*film));
   d.sun({1.13f,.84f,.447f},{0,1.7f,0},8.327f);
   d.softness=.007f;d.keep=2.59f;d.bloom=.049f;d.vignette=.259f;d.grain=1.81f;
   chapel(d);
   float rock=-.391f*s(24,44,f)+.496f*s(44,51,f)-.141f*s(51,59,f)+.036f*s(59,68,f);
   M tilt=rx(rock);
   V pew{.854f,.597f,0};
   bench(d,pew,tilt);
   bride(d,f);
   guest(d,2,{-2.85f,.91f,-.68f},ry(.45f),f);
   guest(d,0,pew+X*(-1.401f),tilt*ry(-.371f),f);
   guest(d,1,pew+X*(-.458f),tilt*ry(-.53f),f);
   uncle(d,pew+X*.991f,tilt,f);
 }
}
