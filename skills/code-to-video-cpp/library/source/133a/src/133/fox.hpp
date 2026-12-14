struct Flight{
 float f,air,swing,width,spring,tilt,t,load,reach;
 V hip,aim,head,hilt,tip,wrists[2],shoulders[2],ankle[2],knee[2];
 Space chest,mask;
 M grip;
};
Flight pose(float f){
 Flight p{};
 float t=sat((f-34)/54),u=t+.144f*sinf(t*tau);
 float air=p.air=4*u*(1-u);
 float load=p.load=pulse(4,25,25,36,f)+pulse(86,97,98,134,f);
 float wind=s(0,28,f),swing=p.swing=s(62,82,f),recover=s(102,142,f);
 float twist=key(f,{{0,.78f},{26,.91f},{54,.15f},{89,1.18f},{98,1.33f},{136,.75f}});
 float tilt=p.tilt=key(f,{{0,.21f},{26,.93f},{43,-.14f},{60,.03f},{82,.61f},{98,1.18f},{137,.36f}});
 p.f=f;p.t=u;
 float h=key(f,{{0,.902f},{26,.566f},{32,.788f},{35,1.006f},{87,1.006f},{93,.674f},{98,.534f},{137,.809f}});
 // The take-off and landing happen on the forward foot. Elongate the
 // physical arc over the anticipatory turn, compress the time at its ends.
 h+=1.036f*air;
 float advance=mix(-2.14f,2.02f,u)+key(f,{{0,0},{23,-.13f},{34,.27f},{88,.22f},{95,.16f},{106,.093f},{141,-.06f}});
 p.hip=east*advance+Y*h;
 p.chest={p.hip,ry(twist)*rx(tilt)*rz(.13f*air-.059f)};
 V neck=p.chest(0,.653f,0);
 float pitch=.173f+load*.39f+.28f*air-.23f*recover;
 p.head=neck+Y*.203f+east*.061f;
 p.mask={p.head,ry(.91f+.19f*load-.26f*air-.23f*recover)*rx(pitch)*rz(-.12f*air)};
 for(int i:{0,1}){
    int sign=i?1:-1;
    V hip=p.hip+near*(sign*.11f);
    V a=east*((f<64?-2.14f:2.02f)+(i?-.578f:.38f))+near*(.18f*sign)+Y*.104f;
    V flying=hip+east*(i?-.78f:.49f)+Y*(i?-.243f:-.297f)+near*(i?.079f:-.125f);
    float airborne=i?pulse(25,42,78,96,f):pulse(34,42,79,88,f);
    a=mix(a,flying,airborne);
    a=hip+norm(a-hip)*min(.989f,len(a-hip));
    p.ankle[i]=a;
    p.knee[i]=knuckle(hip,a,.507f,.492f,east+near*(i?.29f:-.49f));
    p.shoulders[i]=p.chest(-sign*.219f,.548f,0);
 }
 float arm=key(f,{{0,4.39f},{25,3.56f},{46,2.951f},{62,2.69f},{80,-.19f},{99,-.75f},{136,-.51f}});
 float blade=key(f,{{0,3.62f},{24,3.13f},{45,2.96f},{61,2.84f},{83,-.32f},{101,-.271f},{138,.22f}});
 float fwd=key(f,{{0,-.36f},{24,.257f},{51,.70f},{75,3.34f},{98,3.13f},{136,4.21f}});
 float extension=.59f+.096f*pulse(61,71,83,103,f);
 p.hilt=p.wrists[1]=p.shoulders[1]+norm(X*cosf(arm)+Y*sinf(arm)+Z*(.291f+.31f*pulse(57,69,77,86,f)))*extension;
 p.wrists[0]=p.shoulders[0]+norm(east*cosf(fwd)+Y*sinf(fwd)-near*.28f)*(.547f+.136f*air);
 V axis=norm(X*cosf(blade)+Y*sinf(blade)+Z*(.171f+.39f*pulse(58,71,75,88,f)));
 p.grip=orient(axis,Z);
 p.tip=p.hilt+p.grip.z*1.248f+p.grip.x*.079f;
 p.width=key(f,{{0,5.08f},{23,4.79f},{37,5.69f},{45,5.36f},{59,5.16f},{72,7.68f},{79,7.82f},{93,5.36f},{98,4.99f},{143,5.09f}});
 p.aim=p.hip+Y*(key(f,{{0,.169f},{23,.293f},{36,.146f},{46,.36f},{58,.381f},{71,1.018f},{79,1.076f},{91,.189f},{98,.226f},{143,.144f}})-.099f*air)
                +east*key(f,{{0,-.24f},{26,-.017f},{55,-.278f},{72,.009f},{89,.633f},{102,.701f},{143,.326f}});
 return p;
}
void blade(Stage&d,Flight p){
 Space a{p.hilt,p.grip};
 d.solid(METAL,a(0,0,-.187f),a(0,0,.147f),.032f,indigo,.029f,12);
 for(int j=0;j<7;j++)d.ring(GOLD,a(0,0,-.174f+.047f*j),a.B,.029f,.0043f,gold,14,5);
 d.solid(GOLD,a(0,0,.12f),a(0,0,.137f),.09f,gold,.076f,16);
 d.grid(METAL,6,24,[&](float u,float v){
   float b=.025f*(1-.91f*powf(v,16));
   V q={.079f*v*v+b*cosf(u*tau),.011f*sinf(u*tau),.135f+1.113f*v};
   return Vertex{a(q),cosf(tau*u)<0?V{399,442,498}:ice,q};
 },true);
 d.tube(BRIGHT,27,6,[&](float t){return a(.079f*t*t-.024f*(1-powf(t,16)),.001f,.135f+1.113f*t);},V{501,615,691},.009f,.002f);
 if(p.f<62||p.f>97)return;
 float tmax=p.f,tmin=max(62.f,p.f-15*s(86,77,p.f));
 if(tmin>=tmax)return;
 for(int j=0;j<4;j++){
   d.grid(BRIGHT,6,54,[&](float u,float v){
     float f=mix(tmin,tmax,v);Flight q=pose(f);
     float e=powf(v,.66f)*s(86,78,p.f);
     float wt=j==0?.216f+.027f*sinf(f*1.73f)*sq(1-v):.017f;
     float a=-j*.104f*s(.995f,.801f,v)*s(61,68,p.f)+(u-.95f)*wt*e+.013f*sinf(11*v+j)*j*sq(1-v);
     V r=q.tip+q.grip.z*a-q.grip.y*.03f;
     V col=j?V{293,483,530}:mix(V{41,167,255},V{364,551,606},u);
     return Vertex{r,col*(.64f+.36f*e),{}};
   });
 }
}
void leggings(Stage&d,const Flight& p,int i){
 float j=i?1:-1;
 V hip=p.hip+near*(.11f*j),k=p.knee[i],a=p.ankle[i];
 M U=up(hip-k,east),L=up(k-a,east);
 float m=len(k-hip),n=len(k-a);
 turn(d,CLOTH,{k,U},indigo,{{-.049f,.037f,.053f},{.054f,.085f,.088f},{m*.71f,.123f,.131f},{m,.117f,.124f},{m+.093f,.062f,.069f}},21,19);
 turn(d,CLOTH,{a,L},purple,{{-.048f,.05f,.055f},{0,.069f,.084f},{n*.65f,.092f,.113f,-.015f},{n,.082f,.082f},{n+.077f,.047f,.058f}},19,16);
 turn(d,METAL,{a,L},indigo,{{-.053f,.082f,.086f},{.09f,.078f,.093f},{.258f,.098f,.117f,-.009f},{.384f,.118f,.131f,-.019f},{.395f,.067f,.077f}},20,16,.86f);
 for(float t:{.304f,.344f,.371f})turn(d,GOLD,{a,L},t<.33f?wine:gold,{{t-.012f,.124f,.135f,-.013f},{t+.012f,.123f,.138f,-.013f}},19,2);
 d.ell(METAL,k+U.z*.056f,{.095f,.121f,.046f},wine,U,16);
 d.ell(GOLD,k+U.z*.088f,{.049f,.075f,.024f},gold,U,12);
 float roll=i?pulse(26,39,81,95,p.f):pulse(36,44,77,87,p.f);
 M R=ry(1.253f+.163f*j)*rx((i?1.18f:.67f)*roll);
 Space boot={a,R};
 turn(d,METAL,boot,ink,{{-.093f,.048f,.137f,.069f},{-.076f,.071f,.168f,.075f},{-.03f,.078f,.176f,.075f},{.023f,.078f,.089f,.007f},{.084f,.073f,.078f}},22,18,.73f);
 turn(d,GOLD,boot,wine,{{-.104f,.066f,.167f,.075f},{-.078f,.072f,.173f,.075f}},21,3,.67f);
}
void arms(Stage&d,const Flight&p,int i){
 V a=p.shoulders[i],b=p.wrists[i];
 V el=knuckle(a,b,.351f,.36f,(i?Z:-Z)*.51f-Y-.364f*east);
 M U=up(a-el,Z),F=up(el-b,Y);
 Space A{el,U},B{b,F};
 turn(d,CLOTH,A,bone,{{-.107f,.051f,.052f},{-.057f,.117f,.121f},{.04f,.146f,.133f},{.182f,.146f,.138f},{.304f,.102f,.106f},{.379f,.093f,.087f},{.431f,.012f,.02f}},24,18);
 for(float t:{.032f,.068f})turn(d,SILK,A,wine,{{t,.148f,.139f},{t+.018f,.152f,.142f}},24,2);
 turn(d,METAL,B,indigo,{{-.02f,.049f,.048f},{.041f,.062f,.061f},{.192f,.093f,.083f},{.276f,.09f,.087f},{.37f,.071f,.073f}},19,17,.84f);
 for(float t:{.013f,.184f,.231f})d.solid(GOLD,B(0,t,0),B(0,t+.018f,0),t<.1f?.065f:.096f,gold,-1,16);
 if(i){
    Space W{p.hilt,p.grip};
    d.ell(CLOTH,W(0,-.032f,0),{.059f,.071f,.079f},indigo,W.B,18);
    for(int j=0;j<4;j++){
       float z=.047f-.031f*j;
       d.tube(CLOTH,12,7,[&](float u){V q=wheel(-1.3f+u*4.44f)*.047f;return W(q+Z*z);},purple,.019f,.014f);
    }
    d.ell(CLOTH,W(.017f,.029f,.054f),{.052f,.024f,.029f},indigo,W.B*rz(.311f),10);
 }else{
    d.ell(CLOTH,B(0,-.041f,0),{.055f,.079f,.029f},indigo,F,14);
    for(int j=0;j<4;j++){
       float x=(j-1.5f)*.025f;
       d.tube(CLOTH,6,7,[&](float u){return B(x*(1+.6f*u),-.08f-u*(.108f-sq(j-1.42f)*.014f),-.052f*u*u);},indigo,.014f,.008f);
    }
    d.lens(CLOTH,B(-.028f,-.05f,0),B(-.103f,-.113f,-.061f),.022f,.017f,indigo);
 }
}
void fox(Stage&d,const Flight&p){
 auto B=p.mask;float f=p.f;
 auto head=[&](float y,float a){
    float r=sqrtf(max(.000001f,1-y*y));
    return V{.19f*r*sinf(a)*(1+.32f*y),.222f*y,.158f*r*cosf(a)+.061f*sq(sat(-y))};};
 d.grid(SKIN,42,26,[&](float u,float v){V q=head(2*v-1,u*tau);return Vertex{B(q),rgb(0xffb586),q};},true);
 d.ell(HAIR,B(0,.041f,-.057f),{.215f,.239f,.201f},hair,B.B,29);
 auto front=[&](float x,float y,float z=0.f){
   float r=sqrtf(max(.004f,1-y*y));
   V q{.211f*x*r*(1+.263f*y),.219f*y,
        .221f*r*sqrtf(max(.01f,1-x*x))+.161f*sq(sat(-y))+.066f*bell(x*3.9f)*bell((y+.47f)*2.6f)+z};
   return B(q);};
 d.grid(PAINT,40,31,[&](float u,float v){
    float x=u*2-1, y=-.864f+1.731f*v+.224f*x*x*(1-v);
    return Vertex{front(x,y),chalk,V{x,y,0}};
 });
 for(int j:{-1,1}){
    Space e=B.child({.136f*j,.121f,.015f},rz(-.309f*j)*rx(-.25f));
    turn(d,PAINT,e,chalk,{{-.076f,.07f,.069f},{.036f,.094f,.077f},{.143f,.073f,.06f},{.267f,.003f,.005f}},18,14,.83f);
    turn(d,SILK,e.child({0,0,.041f}),vermilion,{{.019f,.041f,.04f},{.102f,.044f,.042f},{.213f,.001f,.017f}},16,10);
    d.loft(INK,24,9,[&](float t){
       float x=.117f+.76f*t, y=-.161f+.259f*t*t+.113f*t;
       float r=.027f*powf(max(.0001f,sinf(pi*t)),.61f);
       return Vertex{front(j*x,y,.011f),ink,{r,r*.65f,0}};
    },B.B.z);
    d.ell(BRIGHT,front(.429f*j,-.051f,.026f),{.009f,.019f,.009f},V{404,295,73},B.B,10);
    for(int k=0;k<2;k++)d.loft(INK,12,8,[&](float t){
        float x=(.261f+.682f*t+.084f*k),y=-.244f+.31f*t*t-.16f*k;
        float r=(.014f+.009f*k)*powf(max(.001f,sinf(pi*t)),.72f);
        return Vertex{front(j*x,y,.01f),vermilion,{r,r*.6f,0}};
    },B.B.z);
    flourish(d,front(.104f*j,.028f,.015f),front(.177f*j,.684f,.054f),front(.598f*j,.269f,.04f),front(.639f*j,.707f,.003f),vermilion,.017f);
    V a=B(.159f*j,.15f,.107f),b=B(.26f*j,.042f,.164f),c=B(.181f*j,-.219f,.096f),end=B(.076f*j,-.281f,.093f);
    lobe(d,HAIR,a,b,c,end,hair,.057f,.038f,B.B.z);
    d.ring(GOLD,B(.205f*j,-.08f,-.011f),B.B*ry(j*.66f),.052f,.007f,gold,17,5);
    bead(d,GOLD,B(.211f*j,-.134f,-.015f),.019f,gold);
 }
 d.ell(INK,front(0,-.678f,.007f),{.029f,.018f,.016f},ink,B.B,11);
 d.ell(SILK,front(0,.466f,.006f),{.022f,.071f,.013f},vermilion,B.B*rx(-.42f),13);
 // Springy locks have independent drag. Their tapered ends break the outer silhouette.
 V tie=B(0,.157f,-.202f);
 for(int j=0;j<18;j++){
    float t=j/17.f,a=.12f*bipolar(3*j+41);
    float phase=.151f*f+2.19f*t;
    float height=.261f+.112f*sinf(phase)-.22f*p.air+.21f*p.load;
    V tip=tie-east*(.522f+.503f*rnd(795+j))+Y*(height-.64f*t+.074f*bipolar(781+j))+near*a;
    V b=tie-east*.284f+Y*(.408f-.176f*t)+near*a;
    V c=tie-east*.631f+Y*(height-.518f*t)+near*a;
    lobe(d,HAIR,tie,b,c,tip,mix(hair,purple,.37f*rnd(221+j)),.077f-.038f*sq(t),.043f,Z,.61f,-.86f,17);
 }
 d.ell(GOLD,tie,{.104f,.104f,.091f},gold,B.B,18);
}
void cloth(Stage& d,const Flight&p){
 Space a=p.chest;
 turn(d,CLOTH,a,indigo,{{-.092f,.186f,.154f},{.012f,.193f,.134f},{.175f,.139f,.123f},{.31f,.155f,.119f},{.459f,.206f,.159f,.019f},{.544f,.221f,.13f},{.613f,.106f,.091f}},25,22);
 turn(d,SILK,a,wine,{{.08f,.175f,.147f},{.104f,.192f,.155f},{.201f,.164f,.134f},{.214f,.139f,.106f}},27,11);
 for(float t:{.103f,.171f})turn(d,GOLD,a,gold,{{t,.193f-.16f*(t-.1f),.161f-.219f*(t-.1f)},{t+.016f,.19f-.14f*(t-.1f),.159f-.218f*(t-.1f)}},25,2);
 bead(d,GOLD,a(0,.139f,.15f),.055f,gold);
 for(int j:{-1,1}){
    d.grid(CLOTH,4,19,[&](float u,float v){
       V q=bez(V{j*.133f,.593f,.077f},V{j*.114f,.43f,.251f},V{j*-.091f,.335f,.125f},V{j*-.119f,.177f,.111f},v);
       q+=V{(u-.5f)*.089f,.016f*(u-.5f)*j,0};
       return Vertex{a(q),u<.74f?bone:gold,q};
    });
 }
 for(int j=0;j<7;j++){
    float a0=.44f+j*.851f;
    d.grid(CLOTH,12,19,[&](float u,float v){
       float k=a0+(.861f*u-.406f);
       float w=.17f+.187f*v+.039f*sinf(9*u)*v;
       V q=cycle(k)*w+Y*(.085f-.28f*v);
       V r=mix(a(q),p.hip+ry(1.08f)*q,v);
       r+=-east*(v*v*(.439f-.24f*cosf(k)))+Y*(v*v*(.137f*p.air+.069f*cosf(p.f*.153f+j)));
       return Vertex{r,v>.782f&&v<.89f?gold:indigo,q};
    });
 }
 V neck=a(0,.611f,0);
 d.ell(SILK,neck,{.218f,.116f,.201f},vermilion,ry(1.19f)*rx(-.19f),28);
 d.ell(SILK,neck-Y*.061f,{.229f,.091f,.195f},wine,ry(1.19f)*rx(.258f),28);
 V tie=neck-east*.141f;
 for(int j=0;j<2;j++){
   d.grid(SILK,12,66,[&](float u,float v){
      float phase=10.96f*v-.152f*p.f+j*1.71f;
      float w=(j?.052f:.103f)*(.73f+.27f*sinf(3*v));
      float height=.126f+.593f*p.load-.38f*p.air;
      V q=tie-east*(v*(j?1.43f:1.93f)+.139f*powf(v,10)*abs(u-.5f)*2)
             +Y*(v*(height-.474f*j)+sinf(phase)*.17f*v)
             +near*(v*(.173f*cosf(phase*.63f)+.18f*j));
      q+=(Y*cosf(phase*.551f)+near*sinf(phase*.551f))*((2*u-1)*w);
      q+=near*(.024f*sinf(u*6.1f+phase));
      return Vertex{q,(u>.81f&&u<.96f)||v>.926f&&v<.954f?gold:vermilion,{u,v,0}};
   });
 }
}
void perform(Stage&d,const Flight&p){
 leggings(d,p,0);leggings(d,p,1);cloth(d,p);
 arms(d,p,0);arms(d,p,1);blade(d,p);fox(d,p);
}
