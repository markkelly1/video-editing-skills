// A row of cheek teeth around a raised arterial road.
struct FilmB : Stage {
 using Stage::Stage;
 enum {PANE=SPECIAL, IVORY, GLASSOFFICE, LIP, TAR, STEELBEAM};
 float t,force,shock,phase;
 V pink=rgb(0xfe1963),lemon={390,256,120},mint={69,294,342},blue=rgb(0x184695),steel=rgb(0x294063),redHot={479,23,41};
 V background(float x,float y)override{
   V v=ray(x,y);float q=fb(4*v.x+.13f*t,9*v.y);
   return mix(rgb(0xea5e74),rgb(0x132769),s(-.16f,.29f,v.y+.018f*q))*(.98f+.20f*q);
 }
 float bite(float k,int i){
   float f=k-abs(i-2.5f)*3.2f;
   return .048f+.37f*sq(sn(.108f*f+.497f))*s(43,26,f)+.952f*s(39,58,f)-.89f*s(69,112,f)
       +.11f*bell(f,120,5)+.19f*s(125,143,f);
 }
 V custom(int m,V p,V n,V eye,V col,V q,int x,int y,float z)override{
   float nv=sat(dot(n,eye)),sh=shade(p,n),a=ao(x,y,n,z),rim=pow4(1-nv);
   V r=reflect(-eye,n);float ndl=sat(dot(n,lamp)*.86f+.14f);
   V c{},edgeLight=mix(V{.09f,.48f,.85f},V{1.2f,.095f,.23f},s(-.4f,.4f,n.x));
   float strip=bell(abs(r.y+.25f)-.21f,.0f,.029f)*s(.22f,.65f,abs(r.x));
   float gl=pow16(sat(dot(n,norm(lamp+eye))));
   if(m==IVORY||m==LIP){
     float y0=p.z+5.3f;
     c=col*sqrt3(V{.67f,.46f,.61f}+key*(sh*ndl*.58f)+edgeLight*(.36f*abs(n.x)));
     c=c*(a*(.91f+.13f*nv+.038f*noise(q*158)));
     c+=edgeLight*(94*rim+54*gl*sh);
     c+=V{1,.84f,.77f}*((m==LIP?153:78)*pow4(gl)*sh+101*strip);
     if(m==LIP){
       float ripple=sn(148*q.x+sn(93*q.y));
       c=c*(.99f+.041f*ripple)+redHot*(.073f*bell(y0/.68f));
       c+=V{1,.9f,.73f}*(196*bell(r.y,.63f,.084f)*bell(r.x,-.08f,.67f));
     }
     return c;
   }
   if(m==PANE||m==GLASSOFFICE){
     float u=(abs(n.x)>.5f?q.z:q.x),v=q.y;
     bool teeth=m==PANE;float mlt=teeth?1.f:1.5f;
     float a0=u*11/mlt,b0=v*8.9f/mlt;
     float i=floorf(a0),j=floorf(b0);int index=int(i+31)*4722+int(j+71)*71+int(roundf(col.z));
     float d=abs(frac(a0)-.5f),e=abs(frac(b0)-.5f);
     float win=s(.45f,.389f,d)*s(.33f,.26f,e);
     float broad=s(.49f,.318f,e);
     float lit=rnd(index)+.13f*bipolar(int(roundf(j*29+col.z)));
     float black=teeth?.38f:.7f;
     float flash=teeth?shock:0;
     V neon=mix(mint*.79f,lemon*.96f,s(.51f,.65f,rnd(788+index/5)));
     if(teeth){
       neon=mix(V{16,60,99},lemon*.81f,s(.8f,.9f,lit));neon=mix(neon,V{360,56,17},flash*.74f);
       c=rgb(0xedf1de)*sqrt3(V{.45f,.48f,.66f}+edgeLight*.37f+V{.75f,.63f,.44f}*(sh*ndl));
       c=c*(a*(.97f+.037f*noise(q*43)));
       c+=pink*(flash*.43f+bell(q.y,-2,.34f)*.23f);
       if(abs(n.y)<.4f)c=mix(c,neon,win*.98f);
     }else{
       c=col*(.45f+.53f*sh*ndl+.18f*rnd(index/3));
       c+=edgeLight*(29*rim+19*gl);
       float interior=s(black,black+.04f,lit);
       c=mix(c,neon*(.38f+.42f*rnd(index+431)),win*interior);
       c+=neon*(broad*.11f*interior);
     }
     c=c+V{12,32,51}*(s(-.12f,.29f,r.y)*(.42f+.48f*noise(q*9)));
   }else if(m==TAR){
     float rough=fb(p.x*16,p.z*32,2)+.27f*noise(q*209);
     float lane=abs(q.x);
     float markings=max(s(.017f,.009f,abs(lane-.501f)),s(.019f,.013f,abs(lane-.037f))*s(.31f,.22f,abs(frac(q.z*1.52f)-.5f)));
     markings=max(markings,s(.014f,.009f,abs(lane-.285f))*s(.27f,.19f,abs(frac(q.z*1.66f)-.5f)));
     float sheen=bell(lane,.22f,.14f);
     c=mix(rgb(0x232639),rgb(0xffdd8e),markings);
     c=c*(.84f+.27f*sh+.29f*rough+.14f*sheen);
     c+=V{195,11,64}*(bell(q.x+rough*.33f,0,.28f)*sat(.3f+.37f*rough+shock*.45f));
     c+=blue*((.31f+rough*.33f)*rim);
   }else c=col*(a*(.61f+.25f*sh+.12f*noise(q*36)))+edgeLight*(28*rim+57*gl)+V{18,31,61}*max(0.f,r.y);
   return atmosphere(c,p,z,m);
 }
 float gum(int d,float u,float amt){
   float k=sqrtf(sat(1-u*u));
   return .41f*u*u+d*(.304f*k+(1-amt)*.44f*sq(k));
 }
 void smile(){
   V C{0,2.657f,-5.35f};
   // A sculptural illuminated sign, with a truss and two gooseneck mounts.
   for(int d:{-1,1}){
     V base=C+V{2.16f*d,0,-.43f};
     for(int j:{-1,1}){
       V tail=base+V{.106f*j,-3.29f,.017f};
       bar(BRIGHT,tail,tail+Y*2.56f,.022f,mint,5);
     }
     for(int k=0;k<8;k++){
       V p=base+V{-.116f,-.65f-.297f*k,.051f};
       bar(BRIGHT,p,p+V{.235f,-.179f,.051f},.018f,redHot);
     }
     for(int j:{-1,1})bar(STEELBEAM,base+V{j*.119f,-3.2f,0},base+V{j*.119f,.99f,0},.052f,steel);
     for(int i=-8;i<3;i++)bar(STEELBEAM,base+V{-.11f,.38f*i,0},base+V{.11f,.38f*(i+1),0},.034f,steel,5);
     for(int j:{-1,1}){
       bar(STEELBEAM,C+V{-2.75f,j*.67f,-.52f},C+V{2.75f,j*.67f,-.52f},.077f,steel);
       bar(BRIGHT,C+V{-2.84f,j*.68f,-.469f},C+V{2.84f,j*.68f,-.469f},.016f,pink);
     }
     for(float r:{.78f,.87f,.93f}){
       float w=2.01f+r*.88f;
       spline(BRIGHT,C+V{w*d,-.63f,-.51f},C+V{(w+.34f)*d,-.33f,-.51f},C+V{(w+.34f)*d,.51f,-.51f},C+V{w*d,.68f,-.51f},redHot,.021f);
     }
   }
   block(STEELBEAM,C-Z*.573f,{2.75f,.72f,.09f},rgb(0x190d27),{},.071f);
   grid(MATTE,51,14,[&](float u,float v){
     float a=2*u-1;V q{2.74f*a,mix(gum(-1,a,phase),gum(1,a,phase),v),-.28f*sq(a)};
     return Vertex{C+q,rgb(0x300719),q};
   });
   for(int d:{-1,1}){
     grid(LIP,130,26,[&](float u,float v){
       float x=2*u-1,a=tau*v,mid=gum(d,x,phase);
       float puff=d==1?.88f+.39f*bell(abs(x),.273f,.192f)-.21f*bell(x/.114f):1.164f;
       float r=sqrtf(sat(1-pow4(x)))*.205f*puff+.012f;
       V q{2.735f*x,mid+d*(r*.56f+r*cs(a)),.17f-.39f*x*x+r*sn(a)*1.55f};
       return Vertex{C+q,rgb(0xeb0043),q};
     },false,true);
     for(int i=0;i<6;i++){
       float a=(2*i+1-6)/6.f,amt=bite(t,i),h=.218f*sqrtf(1-a*a);
       V q{2.55f*a,.354f*a*a+d*(h+.371f*(1-amt)*(1-a*a)),.075f-.29f*a*a};
       M R=rz(a*.255f+d*a*.07f*(1-amt))*ry(.23f*a);
       block(IVORY,C+q,{.417f,h+.012f,.163f},i==1&&d<0?rgb(0xffc658):rgb(0xfffff6),R,.085f);
     }
     for(int i=0;i<46;i++){
       float u=(2*i+1-46)/46.f;
       V q{2.733f*u,gum(d,u,phase)+d*(.38f*sqrtf(sat(1-pow4(u)))+.04f),.067f-.36f*u*u};
       ell(BRIGHT,C+q,gray(.042f),mix(redHot,lemon,cs(i*1.3f-.21f*t)*.46f+.54f),{},8);
     }
   }
 }
 void district(){
   for(int d:{-1,1})for(int i=0;i<101;i++){
     int k=i+d*229;
     float z=3.4f-.317f*i+.05f*bipolar(11+i*19);
     float x=d*(2.96f+.98f*rnd(i*87)+2.28f*rnd(int(k)*37)+max(0.f,-z-5)*bipolar(279+i)*.24f);
     float y=.3f+6.91f*rnd(int(k*21))+1.92f*rnd(91+i);
     V p{x,y,z};float a=.181f+.365f*rnd(i+31),b=.57f+.2f*bipolar(int(k*62));
     V dark=mix(rgb(0x091432),rgb(0x383453),rnd(k*74));
     block(GLASSOFFICE,p-Y*6,{a,6,b},dark);
     block(STEELBEAM,p,{a+.03f,.067f,b+.03f},steel);
     block(STEELBEAM,p+Y*.09f,{a*.73f,.15f,b*.65f},steel*.72f);
     V tint=i%5<2?mint:redHot;
     if(i%3==0){
       bar(STEELBEAM,p,p+Y*.88f,.014f,steel);
       ell(BRIGHT,p+Y*.88f,gray(.034f),redHot,{},7);
     }
     if(i%4!=1){
       V face=p+V{-d*(a+.014f),-.12f,b*.96f};
       bar(BRIGHT,face,face-Y*(2.4f+3*rnd(k*17)),.018f,tint,5);
       if(i%8<4)for(int j=0;j<6;j++)bar(BRIGHT,face-Y*(.18f*j),face-Z*.8f-Y*(.18f*j),.024f,tint,5);
     }
   }
 }
 void teeth(int d,int i){
   float k=control?0.f:bite(t,i),gap=1.61f+.073f*abs(i-2.5f);
   float pivot=asinf((gap-.37f)/4.04f)*k;
   V base{d*gap,-3.58f,1.57f-i*.756f};
   M R=rz(d*pivot);
   V crown=base+R*Y*4.16f;
   auto pt=[&](V q){return crown+R*q;};
   V pale=i==1&&d<0?rgb(0xf5ad46):rgb(0xe2fbfc);
   block(PANE,pt({0,-2.13f,0}),{.328f,2.07f,.349f},V{0,0,float(i+8*d)},R,.035f);
   block(IVORY,crown,{.355f,.203f,.368f},pale,R,.11f);
   for(int x:{-1,1})for(int z:{-1,1}){
     V q=pt({x*.325f,-.15f,z*.343f});
     bar(IVORY,q,q-R*Y*4,.025f,pale,6);
   }
   for(int k=0;k<9;k++){
     float y=-.19f-k*.432f;
     block(IVORY,pt({0,y,0}),{.349f,.032f,.366f},pale,R);
     block(BRIGHT,pt({-d*.353f,y+.029f,0}),{.006f,.013f,.35f},mix(mint,redHot,shock),R);
   }
   for(int j:{-1,1})bar(BRIGHT,pt({j*.27f,.169f,-.29f}),pt({j*.27f,.169f,.29f}),.014f,lemon,6);
 }
 void bridge(){
   
   for(int i=-7;i<=17;i++){
     bool cuttable=i>=0&&i<=5;
     float z=1.57f-i*.756f;
     for(int d:{-1,1}){
       // The inner deck seam rises as the opposing curbs run out of clearance.
       float age=t-49.f-3.2f*abs(i-2.5f);
       float fold=control||!cuttable?0.f:s(0,8,age);
       float eject=control||!cuttable?0.f:max(0.f,(age-7)/24.f);
       float phi=1.3f*fold;
       float lift=.297f*sn(phi)+.211f*fold;
       float fly=3.82f*eject-6.32f*eject*eject;
       M R=rz(-d*(phi+eject*4.81f))*rx(eject*(1.68f+1.34f*bipolar(i+32)))*ry(eject*2.57f*bipolar(i+335));
       V p{d*(.297f*cs(phi)+.09f*fold+eject*(1.46f+.45f*bipolar(i+6))),.45f+lift+fly,z+.81f*bipolar(i*24)*eject};
       if(i>10){p.x+=.078f*sq(i-10);R=ry(-.154f*(i-10));}
       auto pt=[&](V q){return p+R*q;};
       block(STEELBEAM,pt({0,-.076f,0}),{.297f,.084f,.378f},rgb(0x333e5a),R);
       grid(TAR,2,2,[&](float u,float v){V q{(2*u-1)*.297f,.01f,(2*v-1)*.378f};return Vertex{pt(q),{},q+V{.297f*d,0,z}};});
       if(fold>.02f)block(BRIGHT,pt({-d*.293f,-.074f,0}),{.011f,.042f,.374f},lemon*fold,R);
       block(STEELBEAM,pt({d*.289f,.053f,0}),{.023f,.071f,.378f},rgb(0x758798),R);
       block(BRIGHT,pt({d*.27f,.113f,0}),{.015f,.018f,.378f},lemon,R);
       block(BRIGHT,pt({d*.28f,-.101f,0}),{.023f,.017f,.378f},redHot,R);
       if(!cuttable&&i%3==0){
         bar(STEELBEAM,pt({0,-5,0}),p,.12f,steel);
         V lamp0=pt({d*.276f,.13f,0});
         bar(STEELBEAM,lamp0,lamp0+Y*.398f,.017f,steel);
         bar(BRIGHT,lamp0+Y*.398f,lamp0+Y*.398f-X*(d*.113f),.024f,lemon);
       }
     }
   }
   if(!control&&t>45&&t<88){
     for(int i=0;i<73;i++){
       float age=(t-52-12*rnd(i+723))/24.f;if(age<0||age>1.12f)continue;
       V p=V{.36f*bipolar(i*37),.52f,bipolar(i*67)*1.94f}
          +V{3.6f*bipolar(i),1.25f+2.86f*rnd(i+48)-6.61f*age,bipolar(i+144)}*age;
       float r=.012f+.061f*rnd(i*63);
       block(STEELBEAM,p,{r,r*.53f,r*1.21f},steel,rz(i+age*11)*ry(i+age*7));
     }
   }
   // Lower cross streets become visible through the missing road.
   block(GLASSOFFICE,{0,-5.63f,-2},{27,.04f,32},rgb(0x18233c));
   for(int i=0;i<5;i++){
     V p{0,-3.5f,-3.95f-1.41f*i};
     block(STEELBEAM,p,{3.5f,.121f,.55f},steel*.76f);
     for(int j:{-1,1}){
       bar(BRIGHT,p+V{-3.5f,.13f,.51f*j},p+V{3.5f,.13f,.51f*j},.014f,mint);
       for(int k=0;k<5;k++){
         V a=p+V{-2.5f+frac(t*.006f*j+.214f*k+.03f*i)*5,.14f,.27f*j};
         block(BRIGHT,a,{.057f,.018f,.021f},j<0?redHot:lemon);
       }
     }
   }

   for(int j=0;j<4;j++){
     block(STEELBEAM,{0,-2.2f,-2.2f+1.48f*j},{3.4f,.091f,.36f},steel*.62f);
     for(int d:{-1,1})bar(BRIGHT,{-3.4f,-2.1f,-2.2f+1.48f*j+.31f*d},{3.4f,-2.1f,-2.2f+1.48f*j+.31f*d},.015f,d>0?pink:mint);
   }
 }
 void direct()override{
    t=frame;phase=bite(t,2);force=control?0:phase;shock=control?0:pulse(50,58,65,76,t);
    float kick=bell(t,61,6)*sn(t*.93f),pitch=s(65,136,t);
    V eye{.671f*sn(t*.038f)+.029f*sn(t*.22f)+.038f*kick,1.88f+.94f*pulse(18,47,80,123,t)+.081f*sn(t*.056f)+.041f*kick+.29f*pitch,5.67f-.0034f*t};
    V center{.032f*cs(t*.17f),1.58f+.19f*pulse(18,47,80,123,t)-.17f*pitch+.036f*kick,0};
    view(eye,center,len(center-eye)*1.267f,{0,1,0},1.2f,.028f*sn(.056f*t)+.042f*kick-.049f*pitch);
    sun({-.97f,1.24f,.71f},{0,.2f,-1.21f},11);
    grain=2.6f;bloom=.205f;vignette=.47f;fogColour=rgb(0x6f459a);fogStart=5.6f;fogEnd=19;fogAmount=.75f;
    key={1.07f,.8f,.48f};sky=rgb(0x413bb3);ground=rgb(0x9f1534);ambient=.18f;fill=.057f;
    district();smile();for(int i=0;i<6;i++)for(int d:{-1,1})teeth(d,i);bridge();
 }
 void mist()override{
    if(!control){
      for(int i=0;i<403;i++){
        float f=(t-52-13*rnd(33*i))/24;if(f<=0||f>=1.45f)continue;
        float burst=rnd(i*31);
        V origin{bipolar(i)*.43f,.53f,bipolar(i*6)*2.15f};
        V vel{bipolar(i+8)*2.5f,1.26f+3.15f*burst,bipolar(i+334)*1.52f};
        V p=origin+vel*f-Y*(4.46f*sq(f));
        if(i%6==0){
           splat(origin+vel*(.31f*f)+Y*.21f*f,.11f+.42f*f,rgb(0xff8549),.12f*s(1.41f,.29f,f));
        }else for(int j=0;j<4;j++){
           splat(p-(vel-Y*(8.92f*f))*(j*.005f),.013f+.012f*rnd(i*31),V{349,76,21},.79f*(1-.195f*j)*s(.89f,.11f,f),true,.019f);
        }
      }
    }
    for(int i=0;i<6;i++)splat(V{0,2.49f,-5.01f}+X*((i-2.5f)*.94f),1.13f,V{220,18,73},.091f,true);
 }
};
