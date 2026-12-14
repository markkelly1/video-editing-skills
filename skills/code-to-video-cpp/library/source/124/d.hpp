// Drum joints ride a flexing centreline. The capitals remain under the entablature.
struct FilmD:Stage{
 using Stage::Stage;
 enum {MARBLE=SPECIAL,GILD,ROOF,POWDER,DOOR,FLUTE};
 V cream=rgb(0xf4e3cc),blue=rgb(0x205571),ink=rgb(0x123453),copper=rgb(0xc18045),gold=rgb(0xf7bf5f),white=rgb(0xe5f5ff);
 V flame={484,248,99};
 float f,draft,settle,wind,cap,shake,dolly;
 V solar;
 V background(float x,float y)override{
    V d=ray(x,y);float q=fb(4*d.x-f*.0012f,12*d.y);
    V c=mix(rgb(0xf6c9bf),rgb(0x335f90),s(-.053f,.332f,d.y+.047f*q));
    float r=len(solar-d);
    return c+V{1,.861f,.732f}*(34*q+129*bell(r/.177f)+288*s(.048f,.043f,r));
 }
 V custom(int m,V p,V n,V e,V c,V q,int x,int y,float z)override{
    float a=ao(x,y,n,z),sh=shade(p,n);
    float rim=1-sat(dot(n,e)),d=sat(.197f+.84f*dot(n,lamp));
    float spec=pow16(sat(dot(norm(lamp+e),n)));
    float w=fb(q.x*3.81f+q.z*4.28f,q.y*3.76f,3),grit=noise(q*159);
    if(m==MARBLE||m==FLUTE){
       float vein=sn((q.x+.982f*q.z)*14+q.y*3.29f+4.24f*w)+.18f*grit;
       c=mix(c,rgb(0x927c79),.29f*s(.88f,1.12f,vein));
       c=c*(.984f+.042f*grit+.046f*w);
       if(m==FLUTE){
          float r=q.x*tau*15;
          float raised=.5f+.5f*sn(r);
          c=c*(.833f+.186f*raised);
          n=norm(n+V{.132f*cs(r),.016f*w,-.159f*cs(r)});
          d=sat(.18f+.82f*dot(n,lamp));
       }
    }
    if(m==GILD){
      V r=reflect(-e,n);float h=s(.19f,.72f,r.y);
      float pane=bell(r.y,.278f,.087f)+.66f*bell(r.x,-.519f,.084f);
      V v=c*(.51f+.43f*h+.29f*w+.263f*sh*d+.061f*grit);
      return atmosphere(v*(.42f+.58f*a)+V{1,.823f,.524f}*(78*pane+201*spec*sh+32*sq(rim)),p,z,m);
    }
    if(m==ROOF){
      float u=q.x,v=q.y,j=floorf(v*18);
      float arc=frac(v*18)-.39f*sq(2*frac(u*63+.5f*j)-1);
      float seam=s(.094f,.029f,abs(arc-.34f));
      c=mix(blue,rgb(0x399b94),s(-.47f,.52f,w+.07f*grit))*(.965f+.083f*grit-.39f*seam);
      c=mix(c,white,s(.46f,.92f,v+.381f*w+.16f*grit));
    }
    if(m==POWDER)c=c*(.992f+.036f*grit+ .048f*w);
    if(m==DOOR)c=c*(.968f+.082f*grit+.088f*w);
    V cool=V{.156f,.245f,.44f}+V{.211f,.241f,.241f}*sat(.46f+.64f*n.y);
    V light=cool+V{1.32f,1.01f,.701f}*(sh*d);
    V C=c*sqrt3(light)*(.193f+.807f*a)+V{1,.847f,.731f}*(28*sq(rim)+46*spec*sh);
    if(m==MARBLE||m==FLUTE)C+=flame*(.145f*bell((abs(p.x)-.794f)/.41f)*bell((p.y-1.391f)/.54f));
    return atmosphere(C,p,z,m);
 }
 // The spring reverses once with full weight, then chatters to rest.
 float recoil(float t){
    if(control)return 0;
    return ftime(t,{{0,0},{38,0},{47,.39f},{54,.07f},{58,.28f},{63,0},{68,.035f},
      {80,1.02f},{86,.314f},{92,.91f},{97,.52f},{102,.904f},{107,.733f},{112,.955f},
      {119,.872f},{127,1.f},{136,.965f},{143,1.f}});
 }
 float shiver(float a){
   if(control)return 0;
   float lag=1.96f*(1-cs(a))+.91f*sn(5*a);
   float t=f-lag;
   float slosh=sn(t*.885f+1.72f*a)*pulse(61,68,105,117,t);
   return clamp(recoil(t)+.239f*slosh,-.154f,1.06f);
 }
 void shaft(V base,V foot,V head,int id,float r,float amount,bool hero){
    float sign=id%2==0?-1:1;
    float lag=(id%5)*1.124f+base.x*.52f;
    float tremor=control?0:sn((f-lag)*.929f)*pulse(46,63,102,117,f);
    V marble=hero?cream:rgb(0x7592a9);
    
    V tangent=norm(V{base.z,0,-base.x});
    V dir=norm(V{base.x,0,base.z});
    auto axis=[&](float t){
       float bow=sn(pi*t);
       return mix(foot,head,t)+dir*((amount*(hero?.588f:.297f)+.124f*tremor)*bow)
           +tangent*(sign*(amount*.07f*sn(t*tau)+.047f*tremor*bow));
    };
    int n=hero?13:8,N=hero?19:8;
    // Stone segments meet at a common sliding collar. Densify the hero drums.
    for(int j=0;j<n;j++){
       float a=j/float(n),b=(j+1.f)/n;
       V p=axis(a),q=axis(b);
       V d=norm(q-p);
       M R=orient(d,Z)*rx(pi/2);
       float h=.5f*len(q-p),radius=r*(.95f-.15f*a+.081f*sn(pi*a));
       if(hero){
         grid(FLUTE,N,3,[&](float u,float v){
           float f=s(.02f,.34f,v)*s(.984f,.61f,v);
           V off=horiz(tau*u)*(radius*(.941f+.061f*f));
           V x=(p+q)*.5f+R*(off+Y*((2*v-1)*(h+.019f)));
           return Vertex{x,cream,{u,(j+v)*.131f,off.z}};
         },true);
       }else bar(MARBLE,p-d*.008f,q+d*.008f,radius,marble,7,radius*.998f);
       if(hero||j%3==0){
          int m=(j%4==0)?GILD:MARBLE;
          float u=(j%4==0)?1.14f:1.043f;
          bar(m,p-d*(hero?.014f:.01f),p+d*(hero?.013f:.01f),radius*u,m==GILD?gold:marble,hero?15:8);
       }
    }
    float b=hero?1:.71f;
    V q=foot,p=head;
    prof(MARBLE,q,{{-.037f,1.43f*r},{.056f,1.42f*r},{.083f,1.19f*r},{.138f*b,1.19f*r},{.169f*b,r}},cream,{},hero?19:8);
    prof(GILD,p,{{-.206f*b,.906f*r},{-.161f*b,1.113f*r},{-.108f*b,1.59f*r},{-.05f*b,1.76f*r},{0,1.79f*r}},gold,{},hero?20:8);
    if(hero){
      for(float h:{.067f,.131f})ring(GILD,q+Y*h,rx(pi/2),1.235f*r,.015f,gold,17,5);
      for(int j=0;j<6;j++){
        float a=tau*j/6;
        V a0=p-Y*.27f+horiz(a)*r*.812f;
        V b=p-Y*.129f+horiz(a)*r*1.49f;
        spline(GILD,a0,a0+Y*.13f,b+Y*.063f,b,gold,.022f,.034f,6,5);
        ell(GILD,b,gray(.043f),gold,{},8);
      }
    }
 }
 void columns(){
    // 36 outer and 42 inner slots, plus four long galleries of 36 each.
    for(int k=0;k<2;k++){
      int count=k?42:36;float radius=k?1.864f:2.41f;
      for(int i=0;i<count;i++){
        float a=tau*(i+.5f)/count;
        if(cs(a)>.863f)continue;
        float g=shiver(a),pair=i%2==0?1:-1;
        V support=horiz(a)*radius;
        V foot=horiz(a+pair*.033f*g)*(radius-(k?.339f:.722f)*g)+Y*.219f;
        shaft(support,foot,support+Y*cap,i,k?.078f:.113f,g,k==0&&cs(a)>-.29f);
      }
    }
    for(int d:{-1,1})for(int row=0;row<2;row++){
       float z=-1.16f-row*.93f;
       float h=1.717f-.47f*recoil(f-2.5f);
       for(int j=0;j<36;j++){
         float x=d*(2.84f+j*.319f);
         V p{x,.192f,z};
         float a=shiver(d*(1.63f+j*.19f));
         shaft(p,p+V{.06f*a*(j%2?1:-1),0,-.397f*a},V{x,h,z},j,.079f,a,false);
       }
       V w{d*8.24f,h,z};
       block(MARBLE,w,{5.914f,.089f,.33f},cream);
       block(GILD,w+Y*.052f,{5.914f,.029f,.356f},gold);
       block(POWDER,w+Y*.145f,{5.914f,.053f,.343f},white);
       block(MARBLE,{w.x,.099f,z},{5.914f,.094f,.413f},cream);
    }
 }
 void entrance(){
    V p{0,.203f,1.887f};
    float h=cap-.234f;
    // Dark marble drum behind the open gallery.
    prof(DOOR,{0,.189f,0},{{0,1.64f},{h,1.64f},{h,.02f}},ink,{},89);
    for(int i=0;i<25;i++){
       float a=tau*i/25;
       if(cs(a)>.84f)continue;
       V at=horiz(a)*1.634f+Y*.841f;
       M R=ry(a);
       block(GILD,at,{.125f,.43f,.038f},copper,R);
       block(BRIGHT,at+R*Z*.044f,{.093f,.391f,.016f},flame*.62f,R);
       for(float q:{-.19f,.137f})block(DOOR,at+R*V{0,q,.072f},{.108f,.012f,.01f},ink,R);
    }
    for(int d:{-1,1}){
      V pivot=p+X*(.766f*d);
      M R=ry(d*.538f*draft);
      auto P=[&](V q){return pivot+R*q;};
      V mid=P({-d*.379f,h*.5f,0});
      block(DOOR,mid,{.376f,h*.48f,.071f},blue,R,.027f);
      for(int k=0;k<3;k++){
        V q=P({-.379f*d,h*(k+.5f)/3,.076f});
        block(GILD,q,{.329f,h*.139f,.025f},gold,R,.019f);
        block(DOOR,q+R*Z*.025f,{.307f,h*.128f,.021f},ink,R,.012f);
        for(int j=0;j<8;j++){
           V v=iris(j*pi/4);
           V c=q+R*Z*.065f;
           float a=.12f+.044f*cs(j*pi);
           beam(c,c+R*v*a,.011f,.008f,GILD,gold,Z);
           ell(GILD,c+R*v*a,gray(.021f),gold,R,9);
        }
      }
      for(float a:{.046f,.706f})for(int j=0;j<17;j++)ell(GILD,P({-d*a,h*(j+.5f)/17,.08f}),gray(.016f),gold,R,8);
      // Crystals climb the door from the gap under it.
      for(int j=0;j<12;j++){
        float progress=s(16+j*1.38f,39+j*1.47f,f);
        if(progress<.01f)continue;
        float x=-d*(.076f+.601f*rnd(j+42*d)),v=(.047f+(.093f+.279f*rnd(j*35))*progress);
        auto ice=[&](float u,float v){return P({u,h*v,.155f});};
        float start=.036f;
        V q=ice(x,start);
        for(int k=1;k<=7;k++){
          float m=mix(start,v,k/7.f);x+=d*.021f*bipolar(j*33+k);
          V b=ice(x,m);
          bar(POWDER,q,b,.009f,white,5,.003f);
          for(int e:{-1,1}){
            V tip=ice(x+.054f*e*progress,m+.031f*progress);
            bar(POWDER,b,tip,.004f,white,4,.001f);
          }
          q=b;
        }
      }
      V latch=P({-.631f*d,h*.47f,.148f});
      ring(GILD,latch,R*rx(draft*.33f*sn(f*.471f)),.077f,.021f,gold,18,8);
      ell(GILD,latch+Y*.079f,gray(.038f),gold,R,12);
      V jamb=p+X*(.858f*d);
      block(MARBLE,jamb+Y*(h*.5f),{.098f,h*.5f,.132f},cream);
      for(int i=0;i<5;i++)block(GILD,jamb+Y*(i*h/4),{.123f,.023f,.142f},gold);
      V flamePos=jamb+V{0,h*.614f,.257f};
      bar(GILD,flamePos,flamePos-Z*.21f,.037f,gold);
      prof(GILD,flamePos,{{-.19f,.013f},{-.139f,.075f},{-.109f,.094f}},copper,{},9);
      ell(BRIGHT,flamePos,{.078f,.135f,.078f},flame,{},14);
      prof(GILD,flamePos,{{.098f,.112f},{.128f,.111f},{.224f,.009f}},gold,{},9);
      for(int k=0;k<6;k++)bar(GILD,flamePos+horiz(k*tau/6)*.076f-Y*.107f,flamePos+horiz(k*tau/6)*.087f+Y*.107f,.009f,gold,4);
    }
    grid(BRIGHT,6,17,[&](float u,float v){
      V q{(u-.5f)*1.66f,.012f+h*v,-.18f};
      return Vertex{p+q,mix(ink*.54f,V{158,217,294},draft*bell(v/.24f)),q};
    });
    V step=p+Z*.628f;
    for(int i=0;i<7;i++)block(MARBLE,step+V{0,-.017f-.037f*i,.168f*i},{1.161f+.097f*i,.029f,.115f},cream,{},.016f);
    prof(POWDER,{},{{-.21f,2.692f},{.054f,2.709f},{.19f,2.601f},{.204f,0}},white,{},84);
 }
 void crown(){
    V p{0,cap,0};
    prof(MARBLE,p,{{-.057f,1.51f},{-.053f,2.672f},{.061f,2.687f},{.123f,2.545f},{.295f,2.527f},{.338f,2.619f},{.416f,2.64f},{.448f,2.442f},{.454f,.002f}},cream,{},119);
    for(float y:{.017f,.124f,.286f,.373f})ring(GILD,p+Y*y,rx(pi/2),y>.3f?2.644f:y<.1f?2.69f:2.548f,.032f,gold,114,6);
    for(int i=0;i<68;i++){
       float a=tau*i/68;
       V at=p+horiz(a)*2.56f+Y*.204f;
       block(DOOR,at,{.073f,.069f,.029f},ink,ry(a)*rz(pi/4));
       ell(GILD,at+horiz(a)*.038f,gray(.038f),gold,{},9);
    }
    auto skin=[&](float u,float v){
       float a=u*tau,q=v*pi*.5f;
       float r=2.372f*cs(q)*(1+.013f*sn(32*a));
       return p+V{r*sn(a),.418f+1.537f*sn(q)+.102f*sq(sn(2*q)),r*cs(a)};
    };
    grid(ROOF,229,39,[&](float u,float v){return Vertex{skin(u,v),blue,{u,v,0}};},true);
    for(int i=0;i<32;i++){
       float u=i/32.f;
       tube(GILD,36,6,[&](float v){return skin(u,v);},gold,.027f,.014f);
       V a=skin(u,.094f);
       ell(GILD,a,gray(.072f),gold,{},10);
    }
    prof(GILD,p,{{1.905f,.293f},{1.973f,.276f},{2.04f,.141f},{2.155f,.106f},{2.22f,.039f},{2.47f,.017f}},gold,{},28);
    ell(GILD,p+Y*2.276f,gray(.133f),gold,{},18);
 }
 void valley(){
   for(int j=0;j<4;j++){
      grid(POWDER,187,29,[&](float u,float v){
        float x=(2*u-1)*(14+j*6),z=-5.8f-j*4.72f-v*4.68f;
        float h=(1.78f+1.1f*j)*(.889f+.58f*fb(.42f*x,.29f*z));
        V q{x,mix(-1.27f,h,v)+.31f*fb(x*1.71f,9*v),z};
        return Vertex{q,rgb(0xbdd6ef),q};
      });
   }
   grid(POWDER,83,53,[&](float u,float v){
      V p{(u*2-1)*12,0,-6.76f+10.97f*v};
      p.y=-.098f+.11f*fb(p.x*1.6f,p.z*1.81f)*s(2,5,abs(p.x));return Vertex{p,white,p};
   });
   for(int i=0;i<42;i++){
      int d=i%2?1:-1;
      V p{d*(3.24f+3.3f*rnd(i*21)),0,-5.91f+3.42f*rnd(i+11)};
      float h=1.31f+1.56f*rnd(i*11);
      bar(MATTE,p,p+Y*h,.048f,ink,6);
      for(int j=0;j<8;j++){
         V a=p+Y*((.146f+j*.105f)*h);
         float r=(.221f-.021f*j)*h;
         for(int k=0;k<8;k++){
             V out=horiz((k+.382f*j)*tau/8+.19f*bipolar(i+k*51));
             V tip=a+out*r*(.89f+.22f*rnd(k+i*5+j*37))-Y*(.09f+.11f*rnd(i+k));
             V b=a+Y*(.17f*h);
             V col=mix(ink,rgb(0x426676),rnd(k*13+j));
             bar(DOOR,b,tip,r*.33f,col,5,.003f);
             bar(POWDER,b+Y*.056f,tip+Y*.058f,r*.272f,white,5,.004f);
         }
      }
   }
 }
 void direct()override{
    f=frame;dolly=s(3,58,f);draft=pulse(3,19,40,57,f);
    wind=pulse(9,26,56,81,f);
    settle=recoil(f);
    shake=control?0:pulse(34,44,82,107,f)*sn(f*.512f);
    cap=2.694f-1.002f*settle+.028f*shake;
    V eye{.218f+.964f*s(18,128,f),1.004f+1.248f*dolly,5.824f+2.401f*dolly};
    V target{0,1.008f+1.438f*dolly-.354f*s(72,123,f),1.493f*(1-dolly)};
    view(eye,target,len(eye-target)*(1.022f+.253f*dolly),{0,1.4f,1.77f},2.21f);
    solar=norm(V{-.54f,.223f,-1});
    sun({.41f,1.24f,.65f},{0,1.982f,0},9.89f);
    ambient=.24f;fill=.143f;key={1.2f,1.04f,.879f};edge={.55f,.449f,.314f};
    fogStart=7.86f;fogEnd=22.1f;fogColour=rgb(0xc2cde3);fogAmount=.91f;grain=1.96f;bloom=.083f;vignette=.391f;
    valley();entrance();columns();crown();
 }
 void mist()override{
    for(int i=0;i<1640;i++){
       float a=(f-6-41*rnd(i*17))/35;
       if(a<=0||a>=1)continue;
       int d=i%2?1:-1;
       V p{d*(.18f*rnd(i)+3.342f*sq(a))+.12f*bipolar(i*39),.235f+.887f*a*rnd(i+449)+.252f*sn(a*pi*2),2.034f+1.027f*sn(a*pi)+.214f*bipolar(i*51)};
       splat(p, .057f+.21f*a,rgb(0xc9e2ff),.144f*s(0,.31f,a)*s(1,.457f,a));
    }
    // The rebound shakes a thin skirt of settled snow off the eaves.
    if(!control)for(int k=0;k<2;k++)for(int i=0;i<1180;i++){
      float a=(f-84-12*k-4*rnd(i*45))/24;
      if(a<=0||a>1.24f)continue;
      float u=pi*bipolar(i*11);
      float y=2.69f-recoil(84+12*k+4*rnd(i*45));
      V p=horiz(u)*(2.657f+a*(.21f+.638f*rnd(i*613)))+Y*(y+.333f+1.536f*a*rnd(i+2)-4.18f*a*a);
      if(p.y<.16f)continue;
      splat(p,.011f+.052f*rnd(i*18),white,.785f*s(1.11f,.643f,a));
    }
    for(int i=0;i<2600;i++){
       float a=frac(.0041f*f+.64f*rnd(i*57)+.38f*rnd(771+i));
       V p{5.34f*bipolar(i)+.77f*sn(6*a+i)+wind*2.939f*a,6.27f*(1-a)-.118f,-4.66f+8.37f*rnd(85+i)};
       splat(p,.012f+.018f*rnd(i+32),white,.77f*s(0,.146f,a)*s(1,.916f,a),false,.031f);
    }
    for(int d:{-1,1}){
       V p{.858f*d,.203f+(cap-.234f)*.614f,2.18f};
       splat(p,.72f,flame,.14f,true);
       splat(p,.21f,flame,.31f,true);
    }
 }
};
