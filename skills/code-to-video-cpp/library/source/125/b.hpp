// Shelter. Rain is tested against a top-down depth field, which never enters
// the colour pass. A camera-facing query collects the light of the runoff.
struct FilmB:Phantom{
 using Phantom::Phantom;
 enum {ROAD=SPECIAL,WALL,COAT,COPPER};
 V slate=rgb(0x142c3a),stone=rgb(0x4c6471),steel=rgb(0x31646b),coat=rgb(0xffa306),black=rgb(0x18182a);
 V lampLight={486,239,63},moon={137,218,265},bronze=rgb(0xbe7826),milk=rgb(0xffede4),skin=rgb(0xeb995d);
 V lightPos,body,origin;M H;
 float f,walk,wave,up,stop,wet,drain;
 vector<float> rainMap;
 V rainCenter;M skyPose;float rainScale;
 V atmosphere(V c,V p,float z,int m)override{
    float glow=bell(len(p-lightPos)/.87f);
    return mix(c,rgb(0x163a56),.81f*s(7.1f,14,z))+lampLight*(.116f*glow);
 }
 V custom(int m,V p,V n,V e,V c,V q,int x,int y,float z)override{
   float grit=noise(q*121),rough=fb(p.x*2.86f+p.z*3.91f,p.y*4.74f);
   float sh=shade(p,n),A=ao(x,y,n,z),d=sat(dot(n,lamp)*.84f+.159f),rim=pow4(1-sat(dot(n,e)));
   float lampSpec=pow16(sat(dot(norm(lamp+e),n)));
   float local=bell(len(p-lightPos)/1.067f);
   if(m==ROAD){
     float b=p.z*3.62f,a=p.x*2.29f+.5f*floorf(b);
     float u=frac(a)-.5f,v=frac(b)-.5f;
     float stone=s(.51f,.419f,max(abs(u),abs(v))+.025f*grit+.029f*rough);
     float puddle=fb(p.x*3,p.z*4);
     float ripple=noise2(p.x*38,p.z*174)+.46f*sn(143*p.z+sn(p.x*24)+.26f*f);
     float dry=control?0:bell((p.x-origin.x)/1.37f)*bell(p.z/.847f);
     c=mix(rgb(0x0c1726),slate,stone);
     c=c*(.842f+.12f*rough+.113f*grit+.124f*bipolar(int(floorf(a))*41+int(floorf(b))));
     V r=reflect(-e,norm(n+V{.073f*u+.076f*rough,.068f*grit,.113f*ripple}));
     V glint{};
     for(float x:{-3.37f,.12f,3.61f}){
       float d=p.x-x+rough*.17f+.09f*grit;
       float reflection=bell(d/.29f)+.196f*bell(d/.727f);
       glint+=lampLight*(.231f*reflection*sat(.54f+.26f*ripple+.11f*grit));
     }
     glint+=moon*((.183f+.127f*puddle+.051f*ripple)*s(.02f,.46f,r.y));
     c+=glint*((1-.79f*dry)*(.4f+.6f*stone));
     c+=lampLight*(.41f*bell((p.x-lightPos.x+puddle*.071f)/.153f)*bell((p.z-lightPos.z-.157f)/.781f)*sat(.59f+.334f*ripple));
     c+=lampLight*(.051f*local);
     return atmosphere(c*(1-.67f*bell((p.x-body.x)/.389f)*bell(p.z/.287f)),p,z,m);
   }
   if(m==WALL){
      float a=p.y*4.156f,b=p.x*2.141f+.5f*floorf(a);
      float seam=max(s(.428f,.49f,abs(frac(a)-.5f)),s(.452f,.49f,abs(frac(b)-.5f)));
      c=c*(.993f-.44f*seam+.216f*rough+.104f*grit);
   }
   if(m==COAT){
      float drops=noise2(q.x*108+q.z*114,q.y*44);
      c=c*(.97f+.051f*grit);
      n=norm(n+V{.079f*drops,.068f*rough,.013f*grit});
   }
   V cool=m==COAT?V{.45f,.391f,.273f}:V{.137f,.205f,.34f};
   V light=cool+key*(d*sh)+V{1,.515f,.231f}*(local*.66f);
   V C=c*sqrt3(light)*(.163f+.837f*A)+moon*(.266f*rim+.24f*lampSpec*sh);
   if(m==COPPER)C+=V{369,175,53}*(.15f*local+.69f*sq(lampSpec)*sh);
   return atmosphere(C,p,z,m);
 }
 void alley(){
    grid(ROAD,44,20,[&](float u,float v){ V p{19*u-9.5f,-.001f,8.9f*v-4.4f};return Vertex{p,slate,p,Y};});
    for(int j=-3;j<=3;j++){
      float x=j*3.49f+.113f;V p{x,0,-4.06f-.345f*sn(j*11)};
      block(WALL,p,{1.734f,7.2f,1.78f},j%2==0?stone:slate);
      for(int d:{-1,1}){
         V c=p+V{d*1.614f,1.427f,1.849f};
         block(MATTE,c,{.126f,2.24f,.152f},slate);
         for(int l=0;l<3;l++)block(COPPER,c+Y*(-1.137f+1.269f*l),{.152f,.078f,.193f},bronze);
      }
      for(int d=-1;d<=1;d++)for(int i=0;i<4;i++){
         V a=p+V{d*.936f,.91f+1.79f*i,1.816f};
         block(MATTE,a,{.414f,.663f,.057f},black);
         V c=(i+j+d)%3==0?lampLight*.51f:moon*.416f;
         for(int k:{-1,1})for(int l:{-1,1}){
            V e=a+V{k*.181f,l*.28f,.063f};
            block(BRIGHT,e,{.157f,.245f,.026f},c*(.76f+.21f*sn(j+k*i+d)));
         }
         block(COPPER,a-Y*.66f,{.473f,.057f,.146f},steel);
      }
      V b=p+V{1.267f,1.921f,1.975f};
      bar(COPPER,b,b+Z*.431f,.039f,bronze);
      V a=b+Z*.398f-Y*.21f;
      ell(BRIGHT,a,{.127f,.18f,.119f},lampLight,{},16);
      prof(COPPER,a,{{.107f,.213f},{.164f,.19f},{.232f,.066f}},steel,{},11);
      prof(COPPER,a,{{-.251f,.023f},{-.213f,.117f},{-.143f,.138f}},steel,{},11);
      for(int j=0;j<6;j++)bar(COPPER,a+horiz(j*tau/6)*.125f-Y*.163f,a+horiz(j*tau/6)*.162f+Y*.142f,.013f,steel,5);
    }
    block(MATTE,{0,.079f,-1.893f},{11,.089f,.647f},slate);
    for(int i=-12;i<=12;i++){
      V p{i*.773f,.11f,-1.269f};
      block(WALL,p,{.386f,.116f,.117f},stone,{},.026f);
      if(i%4==1){
         V q=p+Y*.056f+Z*.14f;
         prof(COPPER,q,{{0,.118f},{.06f,.131f},{.116f,.077f},{.492f,.069f},{.548f,.104f},{.614f,.086f},{.66f,.014f}},steel,{},14);
      }
    }
 }
 void guard(){
    M B=ry(.933f-.46f*wave)*rz(-.083f+.119f*wave);
    auto P=[&](V q){return body+B*q;};
    float cycle=walk*tau,heel=sn(cycle);
    for(int d:{-1,1}){
       float v=frac(walk+.5f*(d>0));
       V shoe{body.x+.932f*(s(.49f,1,v)-v+.231f),.082f+.141f*pulse(.499f,.788f,.788f,1,v),-d*.081f};
       shoe=mix(shoe,V{body.x+.109f*d,.082f,-d*.092f},stop);
       V knee=mix(P({d*.109f,0,0}),shoe,.49f)+X*(.081f+.096f*max(0.f,d*heel)*(1-stop));
       bar(MATTE,P({d*.096f,0,0}),knee,.084f,black,10,.066f);
       bar(GLAZE,shoe,knee,.061f,slate,11,.091f);
       ell(GLAZE,shoe+X*.053f,{.146f,.079f,.081f},black,{},17);
    }
    prof(COAT,body,{{-.176f,.261f},{-.14f,.268f},{.057f,.218f},{.231f,.196f},{.328f,.232f},{.388f,.184f},{.399f,.063f}},coat,B,32,.84f);
    for(int j=0;j<3;j++)for(int k:{-1,1})ell(COPPER,P({k*.076f,.016f+.096f*j,.18f}),gray(.014f),bronze,B,9);
    V head=P({0,.56f,.026f});
    M H=B*rx(-.64f*wave)*ry(.073f-.19f*wave);
    auto V0=[&](V q){return head+H*q;};
    ell(HIDE,head,{.184f,.21f,.18f},skin,H,25);
    ell(HIDE,V0({0,-.017f,.181f}),{.054f,.046f,.073f},rgb(0xf47b4d),H,14);
    for(int d:{-1,1}){
       ell(GLAZE,V0({d*.071f,.031f,.156f}),{.043f,.041f,.029f},milk,H,13);
       ell(GLAZE,V0({d*.066f,.041f+.012f*wave,.182f}),{.019f,.022f,.009f},black,H,11);
       spline(MATTE,V0({d*.014f,-.052f,.184f}),V0({d*.057f,-.064f,.193f}),V0({d*.086f,-.096f,.177f}),V0({d*.127f,-.047f,.154f}),black,.024f,.005f,11,6);
       ell(HIDE,V0({.171f*d,.006f,0}),{.033f,.051f,.039f},skin,H,11);
    }
    prof(COAT,head,{{.068f,.271f},{.079f,.273f},{.123f,.184f},{.201f,.174f},{.237f,.136f},{.266f,.004f}},coat,H,33);
    ring(COPPER,V0({0,.129f,0}),H*rx(pi/2),.183f,.013f,bronze,23,6);
    V hand=P({.327f,.192f,.269f})+X*(.041f*heel);
    for(int d:{-1,1}){
      V a=P({d*.184f,.304f,0});
      V b=d>0?hand:mix(P({-.246f,.012f,.01f}),V0({-.218f,.074f,.128f}),wave);
      V elbow=mix(a,b,.5f)+B*V{d*.095f,-.068f,-.079f};
      loft(COAT,14,11,[&](float t){
         float r=.079f-.031f*t+.009f*cs(t*15);
         return Vertex{sampleSpline({a,elbow,b},t),coat,{r,r,0}};
      });
      ell(MATTE,b,gray(.061f),black,{},12);
    }
    V lamp=lightPos=hand+V{.034f*heel,-.239f,.024f};
    ring(COPPER,lamp+Y*.162f,{},.079f,.011f,bronze,19,6);
    prof(COPPER,lamp,{{-.174f,.097f},{-.121f,.111f},{-.098f,.091f}},bronze,{},17);
    prof(COPPER,lamp,{{.081f,.121f},{.116f,.112f},{.164f,.032f}},bronze,{},17);
    ell(BRIGHT,lamp,{.073f,.111f,.073f},lampLight*1.39f,{},15);
    for(int i=0;i<4;i++)bar(COPPER,lamp+horiz(i*pi/2)*.078f-Y*.117f,lamp+horiz(i*pi/2)*.093f+Y*.099f,.01f,black,5);
 }
 V finger(int j,float v){
    float a=j-1.5f;
    float L=j==0?1.424f:j==1?1.821f:j==2?1.94f:1.709f;
    float bend=.161f+.106f*sn(f*.071f+j*.57f)+.188f*drain;
    float x=.039f+L*v-.071f*a*a;
    float z=a*(.373f+.462f*v)+.062f*sn(v*pi)-.156f*s(0,1,v)*max(0.f,-a);
    float y=-.04f-.029f*a*a-.072f*v-bend*sq(v)-.114f*s(.61f,1,v)+.026f*cs(4*pi*v)+.147f*sq(max(0.f,-a-.5f))*v;
    return origin+H*V{x,y,z};
 }
 V thumb(float t){
    return origin+H*bez(V{-1.409f,-.109f,.368f},V{-1.007f,-.071f,1.023f},V{-.834f,-.207f,1.498f},V{-.488f,-.455f-.143f*drain,1.67f},t);
 }
 void hand(){
   grid(0,62,67,[&](float u,float v){
      float a=tau*u;V r=sampleSpline({V{-3.89f,.379f,.691f},V{-2.341f,.271f,.533f},V{-1.797f,.218f,.471f},V{-1.449f,.222f,.574f},V{-.991f,.27f,.723f},V{-.568f,.247f,.768f},V{-.118f,.186f,.767f},V{.214f,.113f,.57f}},v);
      float y=spow(cs(a),.73f)*r.y-.141f*sq(sn(a))+.031f*cs(11*sn(a))*s(.49f,1,v);
      V p{r.x,y,spow(sn(a),.73f)*r.z};
      return Vertex{origin+H*p,{},p};
   },true);
   ell(0,origin+H*V{-.213f,-.058f,0},{.592f,.227f,.702f},{},H,32);
   for(int j=0;j<4;j++){
     loft(j+1,34,28,[&](float v){
       float r=(.211f-.061f*v+.014f*cs(5*pi*v)-.011f*abs(j-1.5f))*sqrtf(sat(1-sq(sat((v-.905f)/.095f))));
       return Vertex{finger(j,v),{},V{r,r*.973f,0}};
     });
   }
   loft(5,31,26,[&](float v){float r=(.294f-.115f*v+.014f*cs(3*pi*v))*sqrtf(sat(1-sq(sat((v-.831f)/.169f))));return Vertex{thumb(v),{},V{r,r,0}};});
 }
 float entry(float x,float z){
    if(control)return -1000;
    V a=skyPose.inv(V{x,0,z}-rainCenter);
    int u=int(a.x*rainScale+.5f*sz),v=int(a.y*rainScale+.5f*sz);
    if(u<0||v<0||u>=sz||v>=sz)return -1000;
    return rainMap[u+v*sz]+rainCenter.y;
 }
 void rainfall(bool front){
    V pale=moon*.96f;
    for(int i=0;i<4067;i++){
       float u=frac(f*(.057f+.028f*rnd(i+22))+rnd(i*18));
       float x=bipolar(i*31)*5.61f+.342f*u,z=-2.19f+5.35f*rnd(i*71);
       float y=(1-u)*5.39f;
       V a{x,y,z};float h=entry(x,z);
       if(y<h)continue;
       if(front!=(z>.622f||y>1.67f))continue;
       V end{x+.017f,max(h,y-.129f-.114f*rnd(53*i)),z};
       filament(a,end,.0039f,pale,(.19f+.421f*rnd(i*72))*wet,true);
       if(h>.4f&&y<h+.151f){
         splat({x,h,z},.027f,moon,.82f*wet,true);
         filament({x,h,z},{x+.041f,h+.093f*u,z+.028f},.0041f,moon,.77f*wet,true);
       }
       if(y<.17f){
         float r=(.17f-y)*.89f;
         for(int j=0;j<12;j++)filament({x+r*cs(j*tau/12),.014f,z+r*sn(j*tau/12)},{x+r*cs((j+1)*tau/12),.014f,z+r*sn((j+1)*tau/12)},.004f,moon,.49f*wet,true);
       }
    }
 }
 void mist()override{
   if(!control){
      verts.clear();faces.clear();hand();
      sun(Y,{origin.x,0,origin.z},8.37f);raster<true>();
      rainMap=shadow;skyPose=light;rainScale=shadowScale;rainCenter=center;
   }
   rainfall(false);
   for(int i=0;i<w*h;i++)image[i]=depths[i].light;
   if(!control){
      trace([&](int x,int y,const Contact& hit){
         int j=y*w+x;
         V n=hit.n,e=hit.eye,r=reflect(-e,n);
         V local=H.inv(hit.p-origin);
         float flow=local.x-.017f*f;
         float ripples=fb(flow*13,local.z*39,3),run=noise2(flow*6,local.z*117+4*ripples);
         float film=fb(flow*6+run,local.z*24+1.7f*ripples);
         float edge=1-sat(dot(n,e));
         float fringe=s(.38f,.83f,edge),bright=s(.24f,.71f,run+.384f*film+.321f*ripples);
         float charge=hit.material?.69f:.53f;
         int dx=roundf((n.x*.87f+ripples*.32f)*w*.026f),dy=roundf((n.y*.48f+run*.2f+film*.26f)*w*.028f);
         V background=image[clamp(y+dy,0,h-1)*w+clamp(x+dx,0,w-1)];
         V glass=mix(background,moon*.65f,.106f+.18f*charge+.16f*film);
         float env=bell(r.y,.221f,.131f)*s(-.02f,.37f,abs(r.z))+.51f*bell(r.x,.372f,.086f);
         V c=glass+V{.533f,.874f,1.017f}*(213*fringe+89*env+128*bright+36*ripples+27*run);
         c+=V{1,.54f,.27f}*(76*bell(r.x,-.279f,.079f)*max(0.f,r.z));
         float opacity=s(drain-.09f,drain+.13f,.864f+.37f*film-.134f*ripples+.221f*edge-.12f*local.x);
         depths[j].light=mix(depths[j].light,c,sat(.87f*opacity*(1-.48f*drain)));
         if(opacity>.69f)depths[j].z=min(depths[j].z,hit.z+.018f);
      },false);
      for(int d=0;d<5;d++){
        for(int j=0;j<9;j++){
           float start=.82f+.168f*rnd(j*31+d);
           V p=d==4?thumb(start):finger(d,start);
           p+=H*V{.03f,-.096f,.112f*bipolar(173*d+j)};
           V last=p;
           for(int k=1;k<=31;k++){
              float a=k/31.f;float phase=sqrtf(a)*15-f*.46f;
              float mass=s(1.37f,.22f,drain)*(.77f+.23f*sn(phase+j*30))*(.49f+.47f*rnd(d+j*11));
              V q=p+V{a*(.101f+.16f*rnd(j*71+d))+.028f*sn(phase+d+j*.751f)*a,-p.y*a,.13f*a*bipolar(j+17*d)};
              filament(last,q,.008f+.009f*rnd(d+j*52),moon*1.33f,.509f*mass);
              if(j<4)splat(q,.026f+.016f*sn(phase*2+j),moon,.393f*mass,true);
              if(k==31)splat(q+Y*.035f,.169f,moon,.393f*mass,true);
              last=q;
           }
        }
      }
   }
   rainfall(true);
   splat(lightPos+Z*.087f,.573f,lampLight,.239f,true);
   splat(lightPos+Z*.091f,.221f,lampLight,.41f,true);
 }
 void direct()override{
    f=frame;stop=s(76,98,f);walk=min(f,93.f)/31.f;
    up=s(12,96,f);wave=pulse(62,94,120,141,f);
    drain=1.69f*s(115,144,f);wet=s(138,111,f);
    body={-1.61f+walk*.932f,.471f+.028f*cs(walk*2*tau)*(1-stop),0};
    origin=V{body.x-.031f,2.12f+.047f*sn(f*.065f)+.362f*drain,-.327f};
    H=ry(-.021f+.152f*up)*rz(-.069f+.046f*sn(f*.084f))*rx(.019f);
    V eye{body.x+.87f-.81f*up,1.081f+4.72f*up,4.221f+.416f*up};
    V at{body.x,.93f+.44f*up,.026f};
    view(eye,at,len(eye-at)*(.921f+.162f*up),body+Y*(.449f+.619f*up),4.131f-.892f*up,-.014f*sn(f*.072f));
    sun({-.759f,.942f,.561f},{body.x,.82f,0},7.761f);
    ambient=.241f;fill=.104f;edge={.219f,.54f,.791f};key={.737f,.957f,1.23f};sky=rgb(0x6ba9ca);ground=rgb(0xbd7226);
    bloom=.099f;grain=1.94f;vignette=.513f;
    alley();guard();
 }
 void finish()override{spread(7,.112f,156);spread(21,.081f,188);}
};
