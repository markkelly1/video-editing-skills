// Scutes of a hill fort. Both dome meshes are cut in the same polar chart.
struct FilmD:Stage{
 using Stage::Stage;
 enum {SCALE=SPECIAL,STONE,PLATE,SKIN,EYEBALL};
 V rock=rgb(0x635143),leaf=rgb(0x809438),sunlight=rgb(0xffdb71),bronze=rgb(0xd59539),wall=rgb(0xf5cb8f);
 V tort={-1.01f,.53f,2.92f},fort={1.17f,-.13f,-2.84f};
 float f,flinch,tuck,shut,reopen;
 V solar;
 float close(float t,float a){
   float delay=1.8f*(1+cs(a-1.19f));
   return s(29+delay,49+delay,t);
 }
 float scute(float a,bool citadel){
   return citadel?(control?0:close(f-7,a)):close(f,a);
 }
 V background(float x,float y)override{
   V d=ray(x,y);float q=fb(4*d.x+.00071f*f,14*d.y+.23f*sn(6*d.x));
   float r=len(d-solar);
   V c=mix(rgb(0xfbc481),rgb(0x417584),s(-.08f,.31f,d.y+.035f*q));
   c=mix(c,rgb(0xffdfac),s(.014f,.62f,q)*.82f);
   return c+V{1,.84f,.53f}*(133*bell(r/.149f)+302*s(.041f,.038f,r));
 }
 V custom(int m,V p,V n,V e,V col,V q,int x,int y,float z)override{
   float a=ao(x,y,n,z),sh=shade(p,n),d=dot(n,lamp),rim=pow4(1-sat(dot(n,e)));
   float gloss=pow16(sat(dot(n,norm(lamp+e))));
   if(m==EYEBALL){
      V v=norm(q);float radius=sqrtf(sq(v.x)+sq(v.y));
      float strand=sn(39*atan2f(v.y,v.x)+5*radius);
      V c=mix(rgb(0x100f0c),rgb(0xf9a32c)*(.85f+.12f*strand),s(.49f,.53f,radius));
      c=mix(c,rgb(0x28180b),s(.73f,.86f,radius));
      V r=reflect(-e,n);float glint=bell(len(r-norm(V{-.62f,.82f,.78f}))/.157f);
      return c*(.94f+.23f*n.y)+V{1,.98f,.94f}*(356*glint+23*rim+18*sat(r.y));
   }
   float fleck=noise(q*98);
   if(m==STONE){
     float w=fb(q.x*3+q.z*3,q.y*5);
     float moss=s(.21f,.63f,w+fleck*.23f+.16f*n.y);
     col=mix(col,rgb(0x757330),moss*.55f)*(.94f+.18f*w+.088f*fleck);
     if(y>rh*.55f&&z<4)col=col*(.85f+.18f*n.y);
   }
   if(m==SKIN){
      float u=q.x*12+q.z*18,v=q.y*13;
      u+=.159f*sn(v*4)+.5f*floorf(v);
      float dist=max(abs(frac(u)-.5f),abs(frac(v)-.5f));
      float spots=s(.22f,.49f,dist);
      col=mix(col,rgb(0xf3d06c),spots*.34f)*(.98f+.048f*fleck+.09f*noise(q*14));
   }
   if(m==PLATE||m==SCALE){
      float r=q.z,angle=atan2f(q.y,q.x);
      float patina=noise2(q.x*5,q.y*5)+.36f*noise2(q.x*22,q.y*22);
      float bands=sin(r*38+patina*.8f+cs(3*angle)*.46f);
      V ox=m==PLATE?rgb(0x135859):rgb(0x324721);
      V pale=m==PLATE?rgb(0x5eaa85):rgb(0x969948);
      col=mix(ox,pale,s(-.19f,.67f,patina+.26f*bands-.23f*r));
      float stripe=max(s(.022f,.008f,abs(r-.753f)),s(.889f,.924f,r));
      float gem=s(.165f,.109f,r+.046f*cs(6*angle));
      col=mix(col,bronze,max(stripe,gem));
      col=col*((.94f+.046f*fleck+.068f*bands)*(1-.54f*s(.959f,.991f,r)));
      gloss+=.27f*pow4(sat(dot(n,norm(V{.85f,.28f,.58f}))));
   }
   V light=V{.212f,.236f,.261f}+V{.17f,.16f,.117f}*(n.y+.6f)+V{1.46f,1.11f,.78f}*(sh*sat(d+.185f));
   V c=col*sqrt3(light)*(.21f+.79f*a)+sunlight*(.38f*rim*(.56f+.44f*n.y)+.34f*gloss*sh);
   return atmosphere(c,p,z,m);
 }
 V dome(float u,float v,bool city,float lift=0){
   float a=u*tau,k=scute(a,city);
   float base=city?1.75f-1.36f*k:.239f-.119f*k;
   float radius=city?2.25f:.617f;float h=city?1.24f:.456f;
   float q=v*1.484f;
   float r=radius*sn(q)*(1+.048f*k*v)+lift*sn(q);
   float y=base+(h+lift)*cs(q)-.028f*sn(3*a)*v;
   return (city?fort:tort)+V{r*sn(a)*(city?1.f:1.13f),y,r*cs(a)*(city?1.f:.84f)};
 }
 void shell(bool city){
    float g=city?1.f:.31f;
    grid(MATTE,78,26,[&](float u,float v){
       V p=dome(u,v,city,-.017f*g);return Vertex{p,rgb(0x282318),p};
    },true);
    // Trimmed hexagonal tiles run along offset latitudes.
    for(int l=0;l<4;l++){
      int count=l==0?1:l==1?7:l==2?13:20;
      for(int j=0;j<count;j++){
        float offset=.5f*(l%2);
        auto loc=[&](float a,float v){
           float x=cs(a),y=sn(a),X=x,Y=y;
           if(l>0){
             float margin=max(abs(x),.5f*abs(x)+.866f*abs(y));
             x/=margin;y/=margin;
           }
           float u=l==0?a/tau:(j+offset+.527f*x*v)/count;
           float t=l==0?.186f*v:(.305f+(l-1)*.277f+.158f*y*v);
           float raise=(.051f+.057f*(1-v*v)-.038f*s(.9f,1,v)+.005f*sn(41*v))*g;
           V p=dome(u,t,city,raise);
           return Vertex{p,{},V{X*v,Y*v,v}};
        };
        grid(city?PLATE:SCALE,l==0?48:30,13,[&](float u,float v){return loc(u*tau,v);},true);
        if(city)ell(GOLD,loc(0,0).p,gray(.059f),bronze,{},10);
      }
    }
    for(float v:{.976f,1.009f})tube(GOLD,114,7,[&](float u){return dome(u,v,city,.047f*g);},bronze,.037f*g);
    // A low skirt slides across the gap under the hinge line.
    grid(city?PLATE:SCALE,134,8,[&](float u,float v){
       V p=dome(u,1.009f,city,.027f*g);
       float leave=city?.15f:.069f;
       p.y-=leave*v+.036f*g*abs(sn(10*tau*u));
       return Vertex{p,{},V{frac(u*20),v,.8f+.17f*v}};
    },true);
 }
 void tortoise(){
    V skin=rgb(0xb9ae42);
    float emerge=s(106,135,f);float k=tuck-.771f*emerge;
    ell(SKIN,tort+Y*.135f,{.602f,.16f,.44f},rgb(0x897039),{},28,.012f);
    for(int d:{-1,1})for(int q:{-1,1}){
       V h=tort+V{.359f*d,.14f,.261f*q};
       float out=(1-.97f*tuck)+.09f*emerge;
       V foot=h+V{.095f*d*out,-.102f*out,.159f*q*out};
       loft(SKIN,11,15,[&](float u){float r=.128f-.048f*u+.011f*cs(16*u);
       return Vertex{mix(h,foot,u)+Y*(.041f*sn(pi*u)),skin,{r,r*.77f,0}};});
       ell(SKIN,foot,{.112f,.068f,.104f},skin,{},16);
       for(int i=-1;i<=1;i++)bar(HIDE,foot+V{.063f*d,.007f,i*.038f},foot+V{.175f*d,-.018f,i*.079f},.026f,rgb(0xffdf97),8,.006f);
    }
    V b=tort+V{.29f,.197f,0},c=tort+V{.87f-.61f*k,.323f-.142f*k+.074f*flinch+.018f*sn(f*.083f),.009f};
    M B=ry(-.373f+.05f*sn(.058f*f))*rz(.137f+.22f*flinch-.24f*k+.096f*sn(.115f*f));
    auto H=[&](V q){return c+B*q;};
    loft(SKIN,22,24,[&](float u){
       V p=bez(b,b+V{.36f,-.027f,0},c-X*.079f,c,u);
       float r=.143f-.027f*u+.008f*sn(38*u);
       return Vertex{p,skin,{r,r*.93f,0}};
    });
    globe(SKIN,42,21,[&](V q,float u,float v){
       V p=q*V{.215f,.163f,.179f};p.y-=.041f*s(.39f,.94f,q.x);
       return Vertex{H(p),mix(rgb(0xf2d883),skin,s(-.66f,.01f,q.y)),p};});
    ell(SKIN,H({.109f,-.112f,0}),{.125f,.046f,.127f},rgb(0xeacf6b),B,22);
    float blink=max(bell(f,14,2),max(pulse(31,36,111,117,f),bell(f,132,1.53f)));
    for(int d:{-1,1}){
       V a=H({.071f,.037f,d*.135f});
       M Q=B*ry(d*.41f+(d<0?pi:0.f));
       ell(SKIN,a,{.092f,.095f,.061f},rgb(0xb89a37),Q,25);
       if(blink<.99f){
          ell(EYEBALL,a+Q*Z*.033f,{.068f,.072f*(1-blink),.052f},rgb(0xda8c32),Q,25);
          ell(BRIGHT,a+Q*V{.003f,.028f,.081f},{.009f,.011f*(1-blink),.009f},gray(320),Q,9);
       }
       ell(MATTE,H({.201f,-.016f,.052f*d}),{.014f,.015f,.012f},rgb(0x392313),B,10);
    }
    tube(MATTE,32,6,[&](float u){float a=(2*u-1)*1.16f;return H({.099f+.132f*cs(a),-.092f+.031f*sq(sn(a)),.141f*sn(a)});},rgb(0x542c1f),.005f);
    shell(false);
 }
 void gate(){
    V stone=rgb(0xc5b086);
    float k=shut;
    prof(STONE,fort,{{-.19f,1.91f},{0,2.01f},{.14f,2.14f},{.21f,2.1f},{.28f,1.86f},{1.47f-1.21f*k,1.72f},{1.9f-1.23f*k,1.63f}},wall,{},78);
    for(int j=0;j<19;j++){
      float u=(j-1)/19.f,a=tau*u;
      float q=scute(a,true);
      V p=fort+horiz(a)*(1.818f-.37f*q)-Y*(1.43f*q);
      M B=ry(a);
      auto H=[&](V x){return p+B*x;};
      if(j==0){
        block(MATTE,H({0,.657f,.065f}),{.259f,.636f,.035f},rgb(0x1b1718),B);
        ell(MATTE,H({0,1.273f,.065f}),{.26f,.286f,.039f},rgb(0x1b1718),B,18);
        for(int i=0;i<11;i++){
          float phase=(i+.5f)*pi/11;
          block(STONE,H({.33f*cs(phase),1.24f+.33f*sn(phase),.106f}),{.076f,.044f,.093f},wall,B*rz(phase));
        }
        for(int i=0;i<11;i++){
          float t=(i+.5f)/11.f;
          block(STONE,H({0,.226f*(1-t),.23f+1.66f*t*(1-q)}),{.34f,.096f,.131f},stone,B);
        }
        for(int d:{-1,1}){
          bar(METAL,H({.22f*d,1.13f,.097f}),H({.34f*d,.16f,1.84f-1.61f*q}),.017f,bronze);
          V lp=H({d*.34f,.89f,.212f});
          ell(BRIGHT,lp,gray(.069f),{349,156,31},{},10);
          for(int j:{-1,1})ell(GOLD,lp+Y*(j*.07f),{.074f,.029f,.074f},bronze,{},9);
          bar(GOLD,lp+Y*.094f,lp+Y*.175f,.018f,bronze);
        }
      }else{
        for(int i=0;i<2;i++){
          V q=H({0,.578f+.677f*i,.08f});
          block(MATTE,q,{.111f,.21f,.078f},rgb(0x241b16),B);
          block(BRIGHT,q+B*Z*.081f,{.067f,.14f,.013f},rgb(0xffb342)*1.26f,B);
          bar(MATTE,q+B*V{0,-.17f,.098f},q+B*V{0,.17f,.098f},.011f,rgb(0x231d17),6);
          bar(MATTE,q+B*V{-.094f,.021f,.098f},q+B*V{.094f,.021f,.098f},.012f,rgb(0x231d17),6);
          block(STONE,q-Y*.246f,{.19f,.041f,.185f},stone,B);
        }
      }
      for(int d:{-1,1})for(int i=0;i<6;i++)block(STONE,H({.262f*d,.30f+i*.246f,.023f}),{.071f,.12f,.16f},i%2?stone:wall,B);
      block(STONE,H({0,1.62f,0}),{.326f,.069f,.282f},wall,B);
      block(STONE,H({.03f,1.77f,.192f}),{.093f,.158f,.082f},wall,B);
    }
    for(int j=0;j<7;j++){
      float a=tau*(j+.251f)/7.f;
      V p=fort+horiz(a)*(1.946f-.67f*k)-Y*(1.66f*k+.149f);
      if(a>5.42f)continue;
      prof(STONE,p,{{.08f,.28f},{.22f,.261f},{1.52f,.219f},{1.57f,.293f},{1.78f,.294f}},wall,{},20);
      for(int i=0;i<6;i++){
        float b=a+i*tau/6;
        block(MATTE,p+Y*1.124f+horiz(b)*.233f,{.037f,.145f,.02f},rgb(0x392714),ry(b));
        block(BRIGHT,p+Y*1.127f+horiz(b)*.254f,{.012f,.075f,.006f},rgb(0xffb45c),ry(b));
      }
      for(float h:{.38f,1.49f,1.75f})ring(STONE,p+Y*h,rx(pi/2),h<1.55f?.25f:.282f,.028f,stone,18,5);
      for(int i=0;i<9;i++)block(STONE,p+horiz(tau*i/9)*.26f+Y*1.825f,{.043f,.091f,.052f},stone,ry(tau*i/9));
    }
    shell(true);
    float flag=(1-k)+.94f*reopen*k;
    V top=fort+Y*(3.195f-1.36f*k+.842f*flag-.65f*(1-flag));
    bar(GOLD,top-Y*1.36f,top,.036f,bronze);
    ell(GOLD,top,gray(.088f),bronze,{},13);
    grid(CLOTH,31,10,[&](float u,float v){
      V q{u*(.86f-.163f*sn(v*pi)),-.063f-.414f*v+.076f*sn(u*6-.184f*f)*u,.157f*sn(8*u-.216f*f)};
      return Vertex{top+q,abs(v-.5f)<.079f?sunlight:rgb(0xdd2f18),q};
    });
 }
 void hills(){
   for(int i=0;i<13;i++){
     V c{-6.18f+.037f*f+.27f*i,3.22f+.53f*sn(i*.82f)+.46f*cs(.058f*f+i),-11.91f+2*sn(4*i)};
     for(int d:{-1,1})spline(MATTE,c,c+V{d*.041f,.072f,0},c+V{d*.106f,.039f,0},c+V{d*.164f,.064f*sn(.18f*f+i),.014f},rgb(0x31212b),.029f,.002f,6,4);
   }
   for(int j=0;j<4;j++){
     grid(STONE,347,38,[&](float u,float v){
       float x=(2*u-1)*(11+6*j),z=-7.65f-j*5.3f-v*3.9f;
       float y=(1.84f+1.361f*j)*(1.02f+.68f*fb(x*.39f,z*.23f))*(.5f+.55f*s(.6f,8,abs(x+1)));
       V q{x,mix(-3.f,y,v)+.36f*fb(x*1.51f,v*9)+.088f*noise2(x*6,v*8),z};return Vertex{q,j>0?rgb(0x355264):rgb(0x495b4c),q};
     });
   }
   grid(STONE,152,48,[&](float u,float v){
      float a=tau*u;
      float r=2.36f+1.38f*v+.39f*fb(6*cs(a),6*sn(a)+v*.64f);
      V q=horiz(a)*r-Y*(4.8f*v-.12f*sn(13*a));
      return Vertex{fort+q,rock,q};
   },true);
   prof(STONE,fort,{{-.2f,2.43f},{.014f,2.41f},{.019f,0}},rock,{},81);
   for(int i=0;i<164;i++){
      float x=bipolar(i*91)*10,z=-6.8f+6.9f*rnd(i*41);
      float b=abs(x-1.17f);
      if(b<2.93f&&z>-5.59f)continue;
      float y=-1.71f+.54f*sn(.71f*x)+.46f*cs(1.43f*z);
      float h=(1.96f+.95f*bipolar(i+8))*(z>0?.5f:1.f);
      V p{x,y,z};
      bar(MATTE,p,p+Y*h,.047f,rock,5);
      for(int j=0;j<5;j++){
        float k=j*.127f;
        V c=mix(rgb(0x172d28),rgb(0x6c7734),rnd(i+3))*(1-k*.42f);
        bar(MATTE,p+Y*(h*(.25f+k)),p+Y*(h*(.73f+k)),h*(.163f-.113f*k),c,8,.001f);
      }
   }
   grid(STONE,87,72,[&](float u,float v){
     float x=-2.9f+u*4.44f,z=2.14f+1.93f*v;
     float m=fb(x*4,z*5);V q{x,.515f+.057f*m-.84f*s(-.3f,1,x),z};return Vertex{q,rgb(0x918154),q};
   });
   for(int i=0;i<670;i++){
     float x=-1.7f+2.33f*rnd(i+11),z=2.16f+1.58f*rnd(i*811);
     if(sq((x+.89f)/.653f)+sq((z-3.02f)/.47f)<1||(z>3.5f&&x<-.05f))continue;
     V p{x,.515f+.057f*fb(x*4,z*5)-.84f*s(-.3f,1,x),z};
     V q=V{bipolar(i)*.11f,.19f*rnd(i+9),bipolar(i+7)*.09f};
     q.x+=.025f*sn(f*.075f+9*x);
     bar(LEAF,p,p+q,.012f,mix(leaf,sunlight,rnd(i*31)),4,.0004f);
     if(i%7==2){
       V top=p+q;ell(MATTE,top,gray(.019f),gilt(),{},7);
       for(int j=0;j<5;j++)ell(LEAF,top+iris(j*tau/5)*.022f,{.023f,.011f,.011f},rgb(0xffb927),rz(j*tau/5),7);
     }
   }
 }
 V gilt(){return rgb(0xac5419);}
 void dart(V impact,float t,V direction,float size,int index){
   V travel=norm(direction);
   V q=impact+travel*(t*size*.316f);
   if(t>0){
     V bounce=norm(V{bipolar(index),.83f,rnd(index*32)});
     q=impact+bounce*(t*size*.18f)-Y*(size*.0079f*t*t);
     travel=rz(.32f*t)*ry(.135f*t)*travel;
   }
   V a=q-travel*(size*.75f);
   bar(WOOD,q,a,.014f*size,rgb(0x96562b),6);
   bar(STEEL,q-travel*size*.131f,q,.054f*size,rgb(0xe5dac2),6,.0003f);
   for(int k=0;k<3;k++){
      V tip=orient(travel)*iris(tau*k/3)*size*.046f;
      beam(a+tip,a+travel*size*.134f+tip*.5f,.016f*size,.035f*size,MATTE,rgb(0xb5241f),norm(tip));
   }
 }
 void direct()override{
   f=frame;flinch=bell(f,27,5);tuck=s(29,46,f);shut=control?0:close(f-7,1.19f);
   reopen=.31f*pulse(101,110,113,117,f)+s(116,137,f);
   V eye{-.153f+.29f*f/143,1.227f,5.89f};
   V target{.044f,1.357f-.105f*shut+.048f*reopen,0};
   target.y=1.357f-.105f*close(f-7,1.19f)+.048f*reopen;
   view(eye,target,len(eye-target)*1.153f,{0,.8f,2.2f},2.08f);
   solar=norm(V{-.236f,.189f,-1});
   sun({-.52f,1,.38f},{-.11f,1,-.22f},8.78f);
   fogStart=5.4f;fogEnd=28;fogColour=rgb(0xffddae);fogAmount=.85f;
   grain=2.3f;ambient=.29f;fill=.137f;edge={.78f,.5f,.24f};key={1.13f,.86f,.48f};vignette=.41f;bloom=.12f;
   hills();gate();tortoise();
   dart(dome(.151f,.63f,false,.026f),f-51,{-1,-.43f,.042f},.61f,71);
   for(int i=0;i<42;i++){
     float age=f-59-33*rnd(i+5);
     if(age<-28||age>44)continue;
     float u=.24f*rnd(i*248),v=.21f+.69f*rnd(i*851);
     V hit=dome(u,v,true,.13f);
     if(control)hit.y-=1.36f;
     dart(hit,age,{-1,-.38f-rnd(i+33),-.36f},.76f+.51f*rnd(i+2),i);
   }
 }
 void mist()override{
   for(int i=0;i<55;i++){
     float x=bipolar(i)*12,y=-1.03f+.41f*sn(i)+.32f*cs(f*.011f+i);
     V p{x,y,-2+2*cs(i*18.f)};
     splat(p,1.22f+1.64f*rnd(i),rgb(0xffe6bf),.34f);
   }
 }
};
