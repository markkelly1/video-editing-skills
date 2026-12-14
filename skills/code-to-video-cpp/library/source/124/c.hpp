// Three harbour cranes, one belt loop.
struct FilmC:Stage{
 using Stage::Stage;
 enum{IRON=SPECIAL,STRIPE,WHARF,SEA,ROOF};
 V ochre=rgb(0xe09326),steel=rgb(0x254253),wood=rgb(0x96684d),ink=rgb(0x131426),bone=rgb(0xffe8c1),skin=rgb(0xf9985e),red=rgb(0xe8331f),denim=rgb(0x20406a);
 V lampCol={493,246,99},warning={535,57,9},tip,catchPoint,hip,hook;
 float f,crawl,turn,raise,kick,shock,look,step;
 V background(float x,float y)override{
   V d=ray(x,y);float q=fb(d.x*6+.002f*f,d.y*17);
   V c=mix(rgb(0xffb47c),rgb(0x468595),s(.016f,.349f,d.y+.074f*q));
   return c+V{1,.67f,.33f}*(145*bell((d.x-.18f)/.226f)*bell((d.y-.11f)/.188f)+21*q);
 }
 V custom(int m,V p,V n,V e,V col,V q,int x,int y,float z)override{
   float rough=noise(q*74),w=fb(q.x*3.57f+q.z*4.53f,q.y*4.91f),A=ao(x,y,n,z),sh=shade(p,n);
   float d=sat(.14f+.87f*dot(n,lamp)),rim=pow4(1-sat(dot(n,e))),spec=pow16(sat(dot(norm(lamp+e),n)));
   if(m==SEA){
      float w=fb(p.x*4,p.z*16-.029f*f);
      return atmosphere(mix(rgb(0x1d4a61),rgb(0x80aba9),s(-.41f,.71f,w))+V{1,.71f,.38f}*(88*s(.56f,.78f,w)),p,z,m);
   }
   if(m==IRON){
     float rust=s(.326f,.66f,w+.26f*rough);
     col=mix(col,rgb(0x8c3926),rust*.78f)*(.97f+.107f*rough);
   }
   if(m==STRIPE){
     col=mix(ink,bone,s(-.11f,.11f,cs(q.x*47)));
     col=col*(.964f+.054f*rough+.055f*sn(308*q.z+sn(q.y*12)));
   }
   if(m==ROOF)col=col*(.8f+.131f*sn(62*q.x)+.087f*rough+.091f*w);
   if(m==WHARF){
     float v=p.z/.28f,j=floorf(v+.5f),u=p.x/2.41f+j*.345f;
     float seam=s(.465f,.499f,max(abs(frac(u)-.5f),abs(frac(v+.5f)-.5f)));
     float nail=s(.032f,.015f,len(V{(abs(frac(u)-.5f)-.475f)*2,abs(frac(v)-.5f)-.29f,0}));
     float grain=noise2(p.x*3,p.z*136)+.41f*noise2(p.x*13,p.z*57);
     col=mix(col,rgb(0xc7b19a),.53f*rnd(int(j+94)))*(.973f-.62f*seam-.43f*nail+.106f*grain+.049f*rough);
     col=col*(1-.32f*bell((p.x-hip.x)/.96f)*bell((p.z-hip.z)/.525f)*(1-raise));
   }
   V c=col*sqrt3(V{.26f,.366f,.45f}+key*(sh*d))*(A*.74f+.26f);
   c+=V{1,.727f,.43f}*(47*rim+27*spec*sh+21*sh*sq(1-sat(abs(dot(lamp,n))))*s(.5f,.15f,d));
   if(m==IRON)c+=V{.61f,.76f,1}*(76*sq(spec)*sh+19*max(0.f,reflect(-e,n).y));
   return atmosphere(c,p,z,m);
 }
 void harbour(){
   block(WHARF,{0,-.13f,.279f},{10,.13f,1.23f},wood);
   block(IRON,{0,-.113f,-1.023f},{10,.12f,.087f},steel);
   block(SEA,{0,-.41f,-7},{21,.09f,9},steel);
   for(int i=-6;i<=6;i++){
     V p{i*1.91f+.96f,0,-.81f};
     prof(IRON,p,{{0,.125f},{.049f,.111f},{.073f,.079f},{.201f,.083f},{.218f,.131f},{.254f,.126f},{.259f,0}},steel,{},12);
     tube(IRON,26,5,[&](float u){return p+V{1.91f*u,.18f-.195f*sn(u*pi),0};},steel,.018f);
   }
   block(IRON,{0,-.269f,-4.897f},{16,.314f,.644f},steel);
   for(int i=-6;i<=5;i++){
     V p{i*2.27f+.791f,0,-6.7f+.76f*sn(i*11)};
     V color=i%2==0?rgb(0x486b73):rgb(0x7d4939);
     float h=1.12f+.37f*rnd(i*19);
     block(ROOF,p,{1.099f,h,1.72f},color);
     for(int d:{-1,1})block(IRON,p+V{d*.568f,h+.171f,0},{.67f,.057f,1.772f},steel,rz(-d*.32f));
     for(int j=0;j<6;j++)for(int k=0;k<3;k++){
        V a=p+V{(j-2.5f)*.306f,.162f+.321f*k,1.729f};
        block(BRIGHT,a,{.121f,.111f,.022f},lampCol*(.31f+.36f*rnd(j*18+i*242+k)));
        for(int d:{-1,1})bar(IRON,a+V{.116f*d,-.109f,.025f},a+V{.116f*d,.117f,.025f},.017f,steel,4);
        bar(IRON,a+V{-.116f,0,.031f},a+V{.116f,0,.031f},.013f,steel,4);
     }
     V top=p+V{.481f,h+.097f,-.563f};
     bar(IRON,top,top+Y*1.55f,.152f,color,14,.109f);
     for(int j=0;j<3;j++)ring(IRON,top+Y*(1.52f-j*.11f),rx(pi/2),.113f,.026f,steel,18,5);
     for(int j=0;j<3;j++){
       V c=p+V{-.919f+j*.884f,.11f,1.794f};
       block(IRON,c,{.098f,.122f,.274f},steel);
     }
   }
   for(int d:{-1,1})for(int i=0;i<3;i++){
     V p{d*(2.922f+i*.72f),.292f,.89f+i*.047f};
     M B=ry(i*.36f);
     block(WOOD,p,gray(.291f),wood,B,.02f);
     for(int j:{-1,1}){
      block(IRON,p+B*V{j*.212f,0,.002f},{.022f,.31f,.31f},steel,B);
      beam(p+B*V{-.243f,.237f*j,.3f},p+B*V{.243f,-.237f*j,.3f},.03f,.02f,IRON,ochre,Y);
     }
   }
 }
 void frameTruss(V origin,V destination,float r,V colour,int bays){
   M B=orient(destination-origin);V h=B*Y;
   for(int d:{-1,1})for(int e:{-1,1}){
     V q=B*V{d*r,e*r,0};
     bar(IRON,origin+q,destination+q,r*.217f,colour,5);
     for(int i=0;i<bays;i++){
       float a=i/float(bays),b=(i+1.f)/bays;
       V p=mix(origin,destination,a),m=mix(origin,destination,b);
       if(e==1){
         bar(IRON,p+q,p+q-h*(2*r),.014f,colour,4);
         bar(IRON,p+q-h*((i%2)*2*r),m+q-h*(((i+1)%2)*2*r),.017f,colour,4);
       }else{
         bar(IRON,p+q,p+q-B*X*(2*r*d),.013f,colour,4);
       }
     }
   }
 }

 void crane(int index){
   int i=index;
   V base{2.81f-i*3.80f-(i==1?1.19f:0.f),-.32f,-2.57f-.21f*i};
   V pivot=base+Y*1.879f;
   float t=control?0:s(25+i*3,64+i*3,f);
   float a=mix(2.93f,.0f,t);
   V target={-.088f,.0f,.35f};
   float endYaw=atan2f(target.x-base.x,target.z-base.z);
   a=i==0?mix(-2.83f,endYaw,t):mix(-1.8f+.17f*i,endYaw,t);
   float b=mix(.21f+.15f*sn(i+.9f),.164f,t)+.089f*sn(t*pi);
   M B=ry(a);
   V end=pivot+B*V{0,.113f+4.248f*sn(b),4.248f*cs(b)};
   if(i>0)end=pivot+B*V{0,.376f+(1.97f+.47f*i)*sn(b),(1.97f+.47f*i)*cs(b)};
   for(int d:{-1,1})for(int e:{-1,1}){
     V p=base+V{.51f*d,0,.43f*e},q=pivot+V{.235f*d,-.08f,.217f*e};
     bar(IRON,p,q,.123f,steel,7,.072f);
     block(IRON,p,{.172f,.123f,.22f},steel);
     if(d==1)bar(IRON,p,q-X*.47f,.057f,ochre,5);
   }
   prof(IRON,pivot,{{-.153f,.45f},{-.099f,.449f},{-.063f,.319f},{.052f,.36f},{.118f,.369f}},ochre,{},24);
   V head=pivot+B*V{.259f,.364f,.043f};
   block(IRON,head,{.347f,.293f,.36f},ochre,B,.047f);
   block(IRON,head+B*Y*.324f,{.393f,.047f,.421f},steel,B);
   for(int d:{-1,1}){
     V p=head+B*V{d*.164f,.06f,.357f};
     block(BRIGHT,p,{.126f,.128f,.018f},lampCol*(.79f+.29f*t),B);
     V lens=p+B*V{-.031f*d,-.056f,.038f};
     ell(MATTE,lens,{.061f,.064f,.02f},ink,B,11);
     ell(BRIGHT,lens+B*V{-.018f,.013f,.021f},gray(.018f),bone,B,8);
     block(IRON,p+B*Z*.019f,{.012f,.139f,.008f},steel,B);
     bar(IRON,p+B*V{-.116f,.149f,.043f},p+B*V{.116f,.149f,.047f},.019f,steel,5);
     ell(BRIGHT,p+B*V{0,-.18f,.043f},gray(.041f),warning,B,9);
     block(BRIGHT,head+B*V{.35f*d,.06f,.017f},{.015f,.113f,.237f},lampCol*.62f,B);
   }
   V hinge=pivot+B*V{-.089f,.14f,0};
   V counter=pivot+B*V{0,.218f,-.81f-.346f*sn(pi*t)};
   frameTruss(hinge,end,.119f,ochre,14);
   frameTruss(hinge,counter,.099f,steel,4);
   block(IRON,counter,{.267f,.201f,.244f},steel,B,.036f);
   V top=pivot+B*V{0,1.318f,-.075f};
   for(int d:{-1,1}){
     V q=B*X*(.084f*d);
     bar(IRON,top,pivot+q*3,.038f,ochre);
     bar(IRON,top+q,end+q,.012f,steel,5);
     bar(IRON,top+q,counter+q,.014f,steel,5);
     ell(IRON,end+q,{.089f,.109f,.104f},steel,B,12);
   }
   ell(BRIGHT,top,gray(.069f),warning,{},10);
   if(i==0){tip=end;return;}
   V c=end+V{.16f*sn(.089f*f+i)*sn(t*pi),-.91f-.231f*sn(i+t),.062f*cs(.114f*f)};
   bar(IRON,end,c,.014f,steel,6);
   block(IRON,c,{.083f,.104f,.053f},ochre,B,.018f);
   spline(IRON,c,c-Y*.217f,c+V{.174f,-.229f,0},c+V{.179f,-.071f,0},steel,.025f,.014f);
 }
 V joint(V a,V b,float r,V bend){
   V n=norm(b-a);
   V k=norm(bend-n*dot(bend,n));
   return (a+b)*.5f+k*sqrtf(max(.001f,r*r-.25f*len2(a-b)));
 }
 void thief(){
    V body=hip+V{.47f,-.225f*raise,.007f};
    M B=rz(-.43f*raise+.077f*sn(.22f*f));
    float slip=raise*sn(f*.201f);
    loft(STRIPE,26,25,[&](float u){
        V p=mix(hip,body,u)+Y*(.057f*sn(pi*u));
        float r=.15f+.024f*cs(2*pi*u)+.009f*sn(14*pi*u);
        return Vertex{p,bone,{r,r*.96f,0}};
    });
    int start=verts.size()-(27*26);
    for(int j=0;j<=26;j++)for(int i=0;i<=25;i++)verts[start+j*26+i].uv.x=j/26.f*.65f;
    ell(MATTE,hip-X*.059f,{.206f,.192f,.183f},denim,B,21);
    prof(MATTE,hip,{{-.053f,.176f},{-.04f,.202f},{.052f,.202f},{.078f,.174f}},ink,rz(-pi/2),22);
    ring(MATTE,hip+Y*.228f,ry(-.13f),.084f,.024f,red,30,8);
    block(GOLD,hip+Z*.204f,{.047f,.057f,.011f},ochre,{},.009f);
    for(int d:{-1,1}){
       float period=step+(d>0?.5f:0.f),a=frac(period);
       float xoff=.551f*(s(.47f,.99f,a)-a+.227f);
       float b=frac(period+.5f),yoff=.551f*(s(.47f,.99f,b)-b+.227f);
       float lift=pulse(.47f,.74f,.74f,1,a),reach=pulse(.47f,.74f,.74f,1,b);
       V root=hip+Z*(.103f*d);
       V toe=hip+V{-.505f+xoff,-hip.y+.087f+lift*.118f,.142f*d};
       toe=mix(toe,hip+V{-.351f+.157f*d*slip,-.417f+.129f*d*cs(f*.231f),.177f*d},raise);
       V knee=joint(root,toe,.349f,V{.11f,-1,d*.292f});
       knee.y=max(.096f,knee.y);
       knee.x+=.09f*(1-raise)*s(.112f,.077f,knee.y);
       loft(MATTE,13,13,[&](float u){float r=.106f-.039f*u+.016f*cs(11*u);
         return Vertex{sampleSpline({root,knee,toe},u),denim,{r,r*.89f,0}};});
       M boot=rz(.19f+.73f*raise+.213f*slip*d);
       ell(MATTE,toe+boot*X*(-.059f),{.162f,.085f,.085f},ink,boot,17);
       bar(MATTE,toe+boot*V{-.185f,-.051f,0},toe+boot*V{.066f,-.061f,0},.027f,steel,7);
       V shoulder=body+Z*(.129f*d);
       V hand=body+V{.197f+yoff,-body.y+.057f+.109f*reach,.165f*d};
       hand=mix(hand,body+V{.156f+.149f*d*slip,-.382f+.113f*sn(f*.214f+d),.26f*d},raise);
       V elbow=joint(shoulder,hand,.287f,V{-.57f,.03f,.43f*d});
       elbow.y=max(.092f,elbow.y);
       int first=verts.size();
       loft(STRIPE,13,11,[&](float u){float r=.081f-.032f*u+.007f*cs(19*u);
         return Vertex{sampleSpline({shoulder,elbow,hand},u),bone,{r,r,0}};});
       for(int j=0;j<=13;j++)for(int i=0;i<12;i++)verts[first+j*12+i].uv.x=.62f*j/13;
       M glove=rz(-1.25f*raise);
       ell(MATTE,hand,{.086f,.062f,.077f},ink,glove,12);
       for(int k=-1;k<=2;k++)bar(MATTE,hand+Z*(.031f*k),hand+glove*V{.110f,-.016f,.041f*k},.021f,ink,7,.013f);
    }
    V head=body+V{.194f,.138f+.139f*look-.12f*raise,0};
    M H=ry(.771f-.39f*look-.51f*raise)*rz(-.17f+.64f*look-.38f*raise+.082f*sn(.187f*f));
    auto P=[&](V q){return head+H*q;};
    bar(HIDE,body,head,.111f,skin,14);
    globe(HIDE,28,20,[&](V q,float u,float v){V x=q*V{.193f*(1+.045f*q.y),.221f,.207f};
       return Vertex{P(x),skin,x};});
    ell(HIDE,P({0,-.031f,.207f}),{.063f,.051f,.091f},rgb(0xf67d47),H,16);
    ell(MATTE,P({0,-.102f,.179f}),{.066f,.017f+.036f*shock,.019f},ink,H,14);
    for(int d:{-1,1}){
      ell(HIDE,P({.183f*d,-.011f,0}),{.034f,.068f,.052f},skin,H,14);
      ell(MATTE,P({.078f*d,.022f,.162f}),{.112f,.085f,.048f},ink,H*ry(.31f*d),16);
      ell(GLAZE,P({.077f*d,.026f,.199f}),{.059f,.041f+.017f*shock,.027f},bone,H,15);
      V iris=P({.077f*d+.023f-.043f*look,.024f+.021f*look,.224f});
      ell(GLAZE,iris,{.027f,.031f,.012f},ink,H,13);
      ell(BRIGHT,iris+H*V{-.005f,.013f,.012f},gray(.009f),bone*1.24f,H,8);
      spline(MATTE,P({.017f*d,.072f,.176f}),P({.04f*d,.12f,.171f}),P({.103f*d,.141f,.146f}),P({.139f*d,.09f,.128f}),ink,.015f,.009f);
    }
    prof(CLOTH,head,{{.089f,.181f},{.111f,.209f},{.162f,.206f},{.181f,.17f},{.241f,.142f},{.275f,.074f},{.28f,.01f}},red,H,25);
    for(int i=0;i<29;i++){
       V q=horiz(i*tau/29);
       bar(CLOTH,P(q*.195f+Y*.114f),P(q*.191f+Y*.155f),.013f,red*.83f,6);
    }
 }
 void hookUp(){
    V p=catchPoint;
    float enter=s(48,82,f),twist=sn(.146f*f)*sn(pi*turn);
    V local=tip+V{.28f*twist,-.876f-.061f*sn(f*.12f),.213f*twist};
    hook=control?local-Y*enter:mix(local,p,enter)+V{0,-.041f*bell(f,79,4),.39f*bell(f,67,6)};
    V top=hook+Y*.398f;
    for(float d:{-.036f,.036f})bar(IRON,tip+X*d,top+X*d,.009f,ink,6);
    block(IRON,top,{.104f,.113f,.076f},ochre,rz(.19f*twist),.027f);
    for(int i=-1;i<=1;i++)block(MATTE,top+V{.057f*i,0,.081f},{.017f,.069f,.004f},ink,rz(-.47f));
    M Q=ry(.91f+.26f*twist);
    loft(IRON,27,11,[&](float u){
       float r=.042f-.026f*sq(u);
       V q=sampleSpline({V{0,.336f,0},V{-.123f,.228f,0},V{-.149f,.087f,0},V{-.071f,.009f,0},V{.037f,0,0},V{.127f,.072f,0},V{.117f,.144f,0}},u);
       return Vertex{hook+Q*q,ochre,{r,r,0}};
    });
 }
 void direct()override{
    f=frame;step=min(f,58.f)/24;turn=control?0:s(25,64,f);
    raise=control?0:s(86,122,f);
    look=s(57,74,f);shock=s(67,76,f);
    hip={-1.422f+.551f*step+.106f*raise*sn(.134f*f),.391f+.036f*sn(step*tau*2)+1.025f*raise,.35f};
    catchPoint=hip+Y*.257f;
    float up=s(49,96,f);
    V eye{-.896f+1.442f*s(0,94,f),1.201f+.33f*up,4.253f+.26f*sn(.037f*f)};
    V target{-.44f+.704f*s(0,76,f),1.099f+.235f*up,0};
    view(eye,target,len(eye-target)*(1.228f+.151f*sn(pi*f/143)),hip,2.309f,-.029f+.031f*cs(.043f*f));
    sun({.62f,.816f,.47f},{0,.79f,-.641f},8.04f);
    fogStart=4.9f;fogEnd=14;fogAmount=.691f;fogColour=rgb(0xffbc83);
    ambient=.32f;fill=.178f;edge={.72f,.42f,.16f};key={1.21f,.937f,.623f};sky=rgb(0x92bdd0);ground=rgb(0xde925c);
    grain=2.5f;bloom=.104f;vignette=.421f;
    harbour();for(int j=0;j<3;j++)crane(j);thief();hookUp();
 }
 void mist()override{
   for(int i=-4;i<=3;i++){
      V o{i*2.27f+1.272f,2.767f+.37f*rnd(i*19),-7.263f+.76f*sn(i*11)};
      for(int j=0;j<66;j++){
        float u=frac(.004f*f+j*.03812f);
        V p=o+V{.81f*u*u+.083f*u*sn(j*5+i*3),.032f+1.42f*u,.084f*cs(7*j)};
        splat(p,.107f+.57f*u,rgb(0x726065),.114f*s(1,.1f,u),false,.2f);
      }
   }
 }
};
