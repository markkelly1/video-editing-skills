// Bread at dawn. The lion is a collection surface, never an opaque body.
struct FilmA:Phantom{
 using Phantom::Phantom;
 enum {TERRACOTTA=SPECIAL,CRUST,APRON,BAG,BRICK,OVEN};
 enum {COAT=71,MANE,MASK,CREASE,NOSE,MUZZLE,PAW};
 V wood=rgb(0x844326),tile=rgb(0x6a422f),brass=rgb(0xfcad48),linen=rgb(0xffedc5),ink=rgb(0x171923),skin=rgb(0xe9a06e),cherry=rgb(0xa22c16),blue=rgb(0x164567);
 V flour=rgb(0xfff6e2),honey={440,182,38};
 V blast={-.372f,.47f,1.097f},face,head,nostril;
 M H;
 float f,trip,fall,afraid,relief,breath,breathing,door,scatter;
 V custom(int m,V p,V n,V e,V c,V q,int x,int y,float z)override{
   float grit=noise(q*92),rough=fb(q.x*3.64f+q.z*2.87f,q.y*3.74f,3);
   float sh=shade(p,n),A=ao(x,y,n,z),d=sat(dot(n,lamp)*.864f+.146f);
   float rim=pow4(1-sat(dot(n,e)));
   if(m==OVEN){
     float u=abs(p.x+2.46f);
     float flare=fb(p.x*6,p.y*4-.096f*f);
     return V{529,207,29}*(.39f+.51f*s(.69f,.31f,p.y+.47f*flare))*(1-.31f*u);
   }
   if(m==BRICK){
     float a=q.y*3.28f,b=(q.x+q.z)*1.66f+.5f*floorf(a);
     float grout=s(.434f,.486f,abs(frac(a)-.5f))+s(.469f,.496f,abs(frac(b)-.5f));
     c=c*(.92f+.153f*rough+.113f*grit-.56f*grout+.093f*bipolar(int(floorf(a))*121+int(floorf(b))));
   }
   if(m==CRUST){
     float split=s(.113f,.028f,abs(frac(q.x*4.86f+q.y*1.26f)-.5f))*s(-.061f,.099f,q.y);
     c=mix(c,linen,.21f*s(-.21f,.65f,rough+.41f*grit)+.68f*split)*(.979f+.16f*grit+.086f*rough);
   }
   if(m==APRON||m==BAG){
     float rib=sn(419*q.x+sn(44*q.y))*cs(398*q.y+sn(18*q.z));
     c=c*(.977f+.061f*rib+.043f*grit);
     if(m==BAG){
       float band=s(.029f,.009f,abs(abs(q.y)-.137f));
       c=mix(c,cherry,band);
     }
   }
   if(m==TERRACOTTA){
     float a=frac(p.x*1.62f),b=frac(p.z*1.62f);
     c=mix(tile,rgb(0x473a34),((int(floorf(p.x*1.62f))+int(floorf(p.z*1.62f)))&1));
     c=c*(.963f+.072f*rough+.051f*grit-.42f*s(.476f,.494f,max(abs(a-.5f),abs(b-.5f))));
     float dust=s(.28f,.68f,fb(p.x*8,p.z*9)+.38f*grit);
     c=mix(c,flour,s(37,58,f)*dust*bell((p.x+.25f)/1.74f)*bell((p.z-.71f)/.82f));
   }
   float lampOil=bell((p.x+2.32f)/1.35f)*bell((p.z+1.38f)/2.91f);
   V shaded=V{.121f,.16f,.26f}+key*(d*sh)+V{1.28f,.426f,.136f}*(lampOil*sat(.41f-.59f*n.z+.52f*n.x));
   V v=c*sqrt3(shaded)*(.19f+.81f*A)+V{1,.58f,.24f}*(42*rim);
   return atmosphere(v,p,z,m);
 }
 V atmosphere(V c,V p,float z,int m)override{
    float vignette=s(1.16f,3.46f,abs(p.x))*.37f+.28f*s(-.37f,-1.81f,p.z);
    V cool=rgb(0x132034);
    return mix(c,cool,vignette*.81f);
 }
 void kitchen(){
   block(BRICK,{0,1.693f,-3.077f},{8,3.112f,.167f},rgb(0x754130));
   block(TERRACOTTA,{0,-.067f,-.82f},{8,.066f,4.98f},tile);
   // A firebrick arch, cast iron lip and suspended pots.
   V hearth={-2.46f,.474f,-1.623f};
   block(BRICK,hearth+V{0,.831f,-.61f},{1.411f,2.123f,.57f},rgb(0x935238));
   grid(OVEN,42,6,[&](float u,float v){V q{1.096f*cs(pi*u),.814f*sn(pi*u)*v+.01f,0};return Vertex{hearth+q,honey,q};});
   for(int i=0;i<22;i++){
     float a=(i+.5f)*pi/22;
     V p=hearth+V{1.153f*cs(a),.868f*sn(a),.056f};
     block(MATTE,p,{.115f,.081f,.144f},rgb(0xc17d47),rz(a),.018f);
   }
   for(int i=0;i<12;i++){
      V p=hearth+V{-.874f+.157f*i,.093f,.048f};
      bar(METALDARK,p,p+Y*.215f,.017f,ink,6);
   }
   block(METALDARK,hearth-Y*.104f,{1.291f,.081f,.356f},ink,{},.04f);
   for(int i=0;i<4;i++){
      float h=1.862f+(.5f-i*.17f)*rnd(i+1);
      V top{-3.28f+.546f*i,h,-1.36f};
      bar(METALDARK,top,top+Y*1.68f,.036f,brass);
      ell(METAL,top,{.264f,.263f,.076f},brass,ry(.312f*sn(i)),22);
      ring(METAL,top+Z*.048f,{},.184f,.013f,brass,20,5);
   }
   for(int i=0;i<5;i++){
     float y=.156f+.566f*i;
     block(WOOD,{1.83f,y,-2.228f},{2.672f,.063f,.492f},wood,{},.027f);
     for(int j=0;j<9;j++){
       V p{-.412f+j*.584f,y+.237f,-2.014f+.1f*bipolar(71*i+j)};
       if((i+j)%4){
          globe(CRUST,23,12,[&](V q,float u,float v){
            V y=q*V{.273f,.164f,.308f};
            float groove=s(.137f,.037f,abs(frac(y.x*4.86f+y.y*1.26f)-.5f))*s(-.087f,.066f,y.y);
            y=y*(1-.128f*groove+.053f*noise(q*6));
            y.y=max(-.179f,y.y-.027f);
            return Vertex{p+ry(.431f*sn(.2f*j+i))*y,rgb(0xe69b53),y};
          });
       }else{
          prof(GLAZE,p,{{-.177f,.139f},{-.15f,.184f},{.038f,.196f},{.144f,.127f},{.22f,.124f},{.234f,.15f}},i%3==0?blue:linen,{},18);
          ell(WOOD,p+Y*.241f,{.151f,.036f,.151f},wood,{},12);
       }
     }
   }
   for(int j=0;j<3;j++)block(WOOD,{-.779f+j*2.46f,1.753f,-1.92f},{.069f,1.843f,.137f},wood);
   for(int i=0;i<7;i++){
     V p{2.349f+.184f*i,.153f,-.773f+.271f*sn(i)};
     ell(CRUST,p,{.282f,.185f,.19f},brass,ry(i),16,.027f);
   }
 }
 void baker(){
   float t=s(0,26,f),panic=afraid;
   V hip={-1.74f+1.019f*t-.159f*fall,.596f+.079f*sn(t*pi*3)-.371f*fall,.334f+.13f*fall};
   M B=rz(-.319f*trip+.231f*fall-.102f*relief)*ry(.74f-.54f*fall);
   auto P=[&](V q){return hip+B*q;};
   V sack={-1.318f+t*1.017f+.083f*trip,.807f+.14f*trip-.643f*fall,.731f+.212f*fall};
   M R=rz(-.095f-.362f*fall);
   V white=rgb(0xffd999);
   for(int d:{-1,1}){
      float a=d>0?s(0,15,f):s(11,24,f);
      float x=d>0?mix(-1.661f,-.561f,a):mix(-1.859f,-.91f,a);
      V boot={x,.081f+sn(pi*a)*.158f+(d>0?.218f:.085f)*trip,.413f-.073f*d+.319f*fall};
      V end=hip+V{.198f*d,.071f,.243f};
      V knee=mix(mix(boot,hip,.57f)+V{.098f*d+.087f,.045f,.041f},end,fall);
      for(auto ab:{pair<V,V>{hip+X*.101f*d,knee},pair<V,V>{knee,boot}}){
         bar(MATTE,ab.first,ab.second,.096f,blue,12,.078f);
         ell(MATTE,ab.second,gray(.078f),blue,{},12);
      }
      ell(GLAZE,boot,{.103f,.072f,.152f},ink,B,17);
   }
   prof(APRON,hip,{{-.077f,.185f},{-.058f,.216f},{.107f,.233f},{.286f,.232f},{.382f,.217f},{.442f,.149f},{.474f,.073f}},linen,B,26,.82f);
   for(int i=0;i<3;i++)for(int j:{-1,1})ell(GLAZE,P({j*.072f,.137f+.083f*i,.184f}),gray(.019f),ink,{},10);
   for(int d:{-1,1}){
      V shoulder=P({.191f*d,.35f,0}),grip=sack+R*V{.243f*d,.049f,.035f};
      V hand=P({.326f*d,.394f+.101f*d*panic,.206f});
      hand=mix(grip,hand,s(25,44,f));
      hand=mix(hand,P({.329f*d,.115f,.198f}),relief);
      V elbow=mix(shoulder,hand,.5f)+B*V{.113f*d,-.118f,.084f};
      loft(APRON,13,12,[&](float u){
         float r=.087f-.021f*u+.012f*sn(21*u);
         return Vertex{sampleSpline({shoulder,elbow,hand},u),linen,{r,r,0}};
      });
      bar(APRON,hand+norm(elbow-hand)*.043f,hand+norm(elbow-hand)*.094f,.076f,cherry,12);
      ell(HIDE,hand,{.077f,.081f,.083f},skin,B,15);
      ell(HIDE,hand+B*V{-.068f*d,.024f,.038f},{.032f,.053f,.031f},skin,B*rz(.47f*d),11);
      for(int i=-1;i<=2;i++){
        V q=hand+B*V{i*.026f,.022f,.039f};
        V end=q+B*V{.013f*i,.043f+.049f*panic,.034f};
        bar(HIDE,q,end,.02f,skin,8,.014f);ell(HIDE,end,gray(.014f),skin,B,9);
      }
   }
   ring(APRON,P({0,.437f,0}),B*rx(pi/2),.118f,.047f,cherry,28,8);
   V c=P({0,.637f,.029f});
   M F=B*ry(-.36f*trip+.349f*relief)*rz(.227f*panic-.21f*relief);
   face=c;
   auto J=[&](V q){return c+F*q;};
   globe(HIDE,34,19,[&](V q,float u,float v){V p=q*V{.23f,.227f,.215f};return Vertex{J(p),skin,p};});
   for(int d:{-1,1}){
     ell(HIDE,J({d*.214f,0,0}),{.039f,.063f,.049f},skin,F,14);
     ell(HIDE,J({d*.101f,-.057f,.143f}),{.104f,.087f,.063f},rgb(0xf48c60),F,16);
     float blink=max(bell(f,28,2),max(bell(f,44,5),relief));
     V a=J({d*.082f,.014f,.188f});
     ell(GLAZE,a,{.057f,.052f*(1-blink)+.001f,.027f},linen,F,16);
     if(blink<.973f)ell(GLAZE,a+F*V{.012f,.003f,.024f},{.025f,.031f*(1-blink)+.001f,.014f},ink,F,14);
     spline(MATTE,J({.031f*d,.079f+.026f*panic,.19f}),J({.053f*d,.131f,.19f}),J({d*.129f,.133f,.149f}),J({.143f*d,.081f,.134f}),wood,.018f,.013f);
     if(relief>.017f)spline(MATTE,J({.032f*d,.006f,.217f}),J({.071f*d,.048f,.236f}),J({.126f*d,.044f,.218f}),J({.13f*d,.003f,.201f}),wood,.013f*relief,.008f);
   }
   ell(HIDE,J({0,-.035f,.215f}),{.067f,.044f,.074f},rgb(0xf68150),F,18);
   ell(MATTE,J({0,-.11f,.183f}),{.041f,.013f+.036f*panic,.018f},wood,F,14);
   tube(MATTE,22,6,[&](float t){float x=t*2-1;return J({x*(.05f+.074f*relief),-.112f+.052f*relief*x*x,.198f-.013f*x*x});},rgb(0x67261e),.009f+.007f*relief);
   M hat=F*rz(.117f+.338f*trip-.16f*relief);
   prof(APRON,c,{{.106f,.209f},{.123f,.215f},{.242f,.229f},{.261f,.259f}},white,hat,28);
   for(int i=0;i<8;i++)ell(APRON,c+hat*(horiz(i*tau/8)*.149f+Y*.292f),{.15f,.137f,.143f},linen,hat,14,.022f);
   // Seam-puckered sack with a draw cord, then a torn mouth folded against the floor.
   auto bag=[&](float u,float v){
      float a=tau*u,rr=.278f*(.91f+.11f*sn(v*pi))*(1-.61f*s(.62f,.87f,v)+.20f*s(.91f,1,v));
      rr*=.99f+.047f*sn(a*7+v*3)+.049f*cs(a*12+v)*s(.59f,.82f,v);
      float y=(v-.44f)*(.672f-.36f*fall)+.024f*sn(a*5)*v+.089f*sn(v*6)*fall;
      V p{rr*spow(cs(a),.72f),y,rr*.86f*spow(sn(a),.74f)};
      p.y-=.021f*sq(cs(a))*v;
      p.x+=fall*s(.75f,1,v)*(.061f+.077f*sn(a*3));
      V pos=sack+R*p;pos.y=max(.011f,pos.y);return pos;
   };
   grid(BAG,43,22,[&](float u,float v){V pos=bag(u,v);return Vertex{pos,white,R.inv(pos-sack)};},true);
   for(float v:{.824f,.863f,1.f})tube(BAG,44,7,[&](float u){return bag(u,v);},v<1?cherry:linen,.012f);
   for(float u:{.042f,.466f})tube(BAG,17,6,[&](float v){return bag(u,v);},linen,.008f);
   for(int j=0;j<9;j++){
       V q=bag((j+.15f)/9.f,.974f);
       bar(BAG,q,q+V{.029f*bipolar(j),.032f,.043f},.006f,white,4,.002f);
   }
 }
 void lion(){
   // Form the jaws and cheek pads over a row of swept locks. Colour is a
   // collection coefficient for the powder in each region of the hidden coat.
   V c=head;
   auto P=[&](V q){return c+H*q;};
   V coeff=gray(1);
   ell(COAT,{.014f,.912f+.09f*breathing,-.846f},{1.82f,.809f+.064f*breathing,.877f},coeff,ry(.07f),56,.013f);
   ell(COAT,{-1.263f,.728f,-.278f},{.794f,.778f+.037f*breathing,.8f},coeff,rz(-.431f),44,.018f);
   ell(PAW,{-1.461f,.269f,.136f},{.661f,.272f,.676f},coeff,ry(.191f),33,.012f);
   auto tail=[&](float t){return sampleSpline({V{-1.723f,.44f,.421f},V{-2.041f,.177f,.827f},V{-1.61f,.09f,1.236f},V{-.981f,.111f,1.262f},V{-.681f,.126f+.092f*breathing,1.108f}},t);};
   tube(COAT,38,11,tail,coeff,.104f,.061f);
   ell(MANE,tail(1),{.171f,.121f,.128f},coeff,ry(.419f),17,.091f);
   for(int d:{-1,1}){
     V paw{d<0?.168f:1.38f,.198f,.78f+.023f*d};
     V shoulder{d<0?.18f:1.62f,.63f,-.45f};
     loft(PAW,25,21,[&](float t){
       float r=.287f-.103f*t+.041f*sn(t*pi*2);
       return Vertex{bez(shoulder,shoulder-Y*.47f,paw-Z*.311f,paw,t),coeff,{r,r*.839f,0}};
     });
     ell(PAW,paw,{.344f,.203f,.302f},coeff,{},26,.018f);
     for(int k=0;k<4;k++)ell(PAW,paw+V{(k-1.5f)*.141f,-.041f,.181f+.09f*sn(pi*k/3)},{.112f,.151f,.183f},coeff,ry((k-1.5f)*.18f),18,.019f);
   }
   ell(MANE,P({.062f,.14f,-.233f}),{.987f,1.073f,.709f},coeff,H,51,.082f);
   for(int i=0;i<114;i++){
     float a=i*2.39996323f,tier=rnd(i*71);
     V r=iris(a),perp=iris(a+pi/2);
     float start=.45f+.147f*tier,outer=.935f+.324f*tier;
     V root=r*start+V{.029f,.07f,.247f-.36f*tier};
     V tip=r*outer+V{.128f,.044f-.26f*sq(cs(a)),.173f-.279f*tier}+.154f*perp;
     float broad=.092f+.112f*rnd(i+37);
     loft(MANE,12,9,[&](float u){
       V q=bez(root,root+.26f*r-.21f*perp+Z*.143f,tip-r*.22f+Z*.16f,tip,u);
       q.y=max(-.93f,q.y);
       float rad=broad*(.75f+.39f*sn(pi*u))*sqrtf(sat(1-u*u));
       return Vertex{P(q),coeff,{rad,rad*.87f,0}};
     },H*Z);
   }
   for(int d:{-1,1}){
     V q=P({d*.567f,.545f,.329f});
     ell(MASK,q,{.204f,.221f,.082f},coeff,H*rz(-.53f*d),25);
     ell(CREASE,q+H*Z*.067f,{.137f,.156f,.042f},gray(.44f),H*rz(-.53f*d),20);
   }
   globe(MASK,66,39,[&](V q,float u,float v){
      V p=q*V{.644f*(.914f+.138f*q.y),.706f,.55f};
      p.z+=.073f*bell(q.y,-.246f,.24f);
      return Vertex{P(p),coeff,p};
   });
   for(int d:{-1,1}){
     // Brow, hollow bridge, closed lashes and lifted whisker pads.
     V brow=P({.254f*d,.119f,.451f});
     ell(MASK,brow,{.246f,.131f,.094f},coeff,H*rz(.196f*d),27);
     tube(CREASE,19,7,[&](float u){return P({d*(.144f+.267f*u),.041f-.05f*sn(pi*u)+.044f*u,.556f-.114f*u});},gray(.17f),.029f,.015f);
     ell(MUZZLE,P({.169f*d,-.338f,.573f}),{.234f,.178f,.211f},coeff,H*rz(.23f*d),26,.011f);
     for(int k=0;k<12;k++){
       V q{d*(.118f+.045f*(k%4)),-.282f-.049f*(k/4),.771f-.017f*(k%4)};
       ell(CREASE,P(q),gray(.013f),gray(.14f),H,8);
     }
   }
   ell(MUZZLE,P({0,-.507f,.411f}),{.271f,.171f,.289f},coeff,H,27);
   ell(MASK,P({0,-.068f,.563f}),{.163f,.271f,.13f},coeff,H,29);
   globe(NOSE,26,16,[&](V q,float u,float v){
     V p{q.x*.183f*(1+.44f*q.y),q.y*.105f,q.z*.099f};
     return Vertex{P(p+V{0,-.217f,.72f}),gray(.28f),p};
   });
   for(int d:{-1,1})ell(CREASE,P({d*.107f,-.213f,.787f}),{.038f,.028f,.027f},gray(.046f),H,12);
   tube(CREASE,22,6,[&](float u){float x=2*u-1;return P({x*.222f,-.459f-.037f*sn(abs(x)*pi),.703f-.063f*abs(x)});},gray(.24f),.021f);
 }
 float clearing(V p){
    V d=p-nostril;float dist=dot(d,norm(face-nostril));
    if(dist<0)return 0;
    float spread=.136f+.231f*dist;
    return s(1.3f,.61f,len(d-norm(face-nostril)*dist)/spread)*s(91+dist*8,102+dist*8,f);
 }
 void powder(){
    if(f<31||control)return;
    verts.clear();faces.clear();lion();
    // Visibility from the sack, then reproject the collected powder under the oven key.
    sun(blast-head,{0,.93f,.05f},5.44f);raster<true>();
    for(auto &v:verts){
       V n=dot(v.n,lamp)<0?-v.n:v.n;
       float contact=shade(v.p,n);
       v.col.y=contact;
    }
    sun({-.71f,1.41f,.88f},{0,1,0},5.68f);
    trace([&](int x,int y,const Contact& hit){
      V p=hit.p,n=hit.n,q=hit.q;
      float rough=fb(q.x*14+q.z*7,q.y*15);
      float grain=noise(q*177),talc=noise(q*83);
      float dist=len(blast-p);
      float t=f-34.5f-11.7f*dist+6.8f*rough+1.87f*grain;
      float deposit=s(-2,8,t);
      float gravity=sat(.51f+.53f*n.y);
      float incidence=.558f+.21f*hit.colour.y+.258f*gravity;
      float sheen=pow4(1-sat(dot(n,hit.eye)));
      float grainMask=s(.11f,.44f,incidence+.21f*talc+.17f*grain+.26f*rough);
      float blown=clearing(p)*s(.188f,.71f,len(p-nostril));
      float age=s(121,148,f)*(.689f+.63f*sat(.58f+rough+.46f*talc)+.091f*grain);
      float weight=deposit*sat(.88f*incidence+.173f+rough*.21f+.169f*grain)*grainMask*(1-blown)*sat(1-age);
      float sh=shade(p,n),d=sat(.29f+.71f*dot(n,lamp)),shadow=ao(x*2,y*2,n,hit.z);
      float coverage=hit.colour.x;
      V radiance=V{.259f,.371f,.542f}+V{1.09f,.782f,.494f}*(d*sh)+V{.435f,.171f,.044f}*sat(-n.x);
      V c=flour*sqrt3(radiance)*((.36f+.64f*shadow)*coverage*(.91f+.116f*grain+.083f*rough+.095f*talc));
      c+=V{1,.783f,.632f}*(37*sheen*coverage);
      auto &dst=depths[y*w+x];
      dst.light=mix(dst.light,c,weight);
      if(weight>.45f)dst.z=hit.z;
    });
    for(int j=0;j<8;j++)for(int d:{-1,1}){
      V a{.138f*d,-.299f-j*.016f,.782f},b{d*(.637f+.143f*sn(13*j)),-.25f-.048f*j,.771f};
      V from=head+H*a;
      for(int i=0;i<11;i++){
        float u=(i+1)/11.f;V q=head+H*mix(a,b,u)-Y*(.078f*u*u);
        filament(from,q,.004f,linen,.811f*pulse(56,74,111,144,f)*(1-clearing(q)));
        from=q;
      }
    }
    // Loose grains leave the model and fall on real ballistic paths.
    for(int i=0;i<11000;i++){
      Vertex v=verts[hash32(i+73)%verts.size()];
      float life=frac(f*.022f+rnd(i*93)),a=pulse(43,71,121,144,f)*s(0,.168f,life)*s(1,.69f,life);
      V p=v.p+V{bipolar(i*57)*.126f,-.737f*life*life,.129f*bipolar(i+791)}*life;
      if(p.y<.041f)continue;
      splat(p,.009f+.022f*rnd(i+2),flour,a*.534f*(1-clearing(p)),false,.031f);
    }
 }
 void mist()override{
   powder();
   if(f>30){
     for(int i=0;i<2700;i++){
       float u=(f-31-11*rnd(i+3))/48;
       if(u<=0||u>1)continue;
       float k=rnd(i+734);
       V v{bipolar(i*23)*3.02f,1.64f+2.44f*rnd(i+601),bipolar(i*71)*1.91f};
       V p=blast+v*(1-powf(1-u,2.62f))*.66f-Y*(3.49f*u*u);
       p.y=max(.038f,p.y);
       float w=.021f+.144f*sq(k);
       splat(p,w,mix(flour,rgb(0xe0ceaf),rnd(i+411)*.77f),.192f*s(0,.11f,u)*s(.913f,.181f,u)*(1-clearing(p)));
     }
     for(int i=0;i<746;i++){
       V p=face+V{bipolar(i*91)*.409f,bipolar(i)*.429f,.381f+.184f*rnd(i)};
       float age=s(95,126,f);
       V u=p+(face-nostril)*(.92f*age)+V{0,.513f*age*sn(i),.441f*age};
       splat(u,.049f+.079f*rnd(i*29),flour,.083f*pulse(37,61,105,126,f)*(1-clearing(p)));
     }
   }
   if(!control&&f>91){
     for(int i=0;i<451;i++){
       float u=(f-90-rnd(i*133)*9)/18.f;if(u<=0||u>1)continue;
       V pos=mix(nostril,face+V{-.46f,.03f,.41f},u)+V{.127f*bipolar(i),.212f*bipolar(4*i+71),.217f*bipolar(i+2)}*u;
       splat(pos,.021f+.04f*rnd(i+31),flour,.284f*s(0,.191f,u)*s(1,.521f,u));
     }
   }
   for(int j=0;j<6;j++)splat({-3.16f+.327f*j,.886f,-1.49f},.99f,honey,.146f,true);
 }
 void direct()override{
   f=frame;trip=pulse(19,26,29,39,f);fall=s(23,39,f);
   afraid=pulse(21,29,79,106,f);relief=s(103,121,f);
   breathing=sn(.075f*f)+.21f*sn(.128f*f);
   head={1.09f,.963f+.047f*breathing,.111f};
   H=ry(-.412f-.116f*s(87,108,f))*rz(-.107f+.046f*sn(.073f*f));
   nostril=head+H*V{-.092f,-.236f,.802f};
   float t=s(3,139,f);
   V eye{.37f-.519f*t,1.576f-.238f*t,6.41f-.826f*t};
   V target{-.209f+.227f*t,1.081f,.068f};
   view(eye,target,len(eye-target)*(.91f+.031f*t),{-.281f,.781f,.31f},4.73f,-.019f*trip);
   sun({-.83f,1.48f,1.02f},{0,.91f,-.114f},7.92f);
   ambient=.231f;fill=.146f;edge={.59f,.33f,.144f};key={1.43f,.976f,.65f};sky=rgb(0x93b1cb);ground=rgb(0xe18c5b);
   bloom=.097f;grain=2.73f;vignette=.543f;
   kitchen();baker();
 }
 void finish()override{spread(6,.062f,179);}
};
