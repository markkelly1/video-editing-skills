struct Story {
 float f,smile,blink,surprise,reach,release,close;
 Space chest,head,hand;V wrist,shoulder,elbow,tip,bfly;
};
// The moth and her gaze both derive from the surface of the last fingertip.
Space digit(const Story&p,int i,int joint){
 float x=(i-1.5f)*.032f;
 float l=(i==0?.174f:i==1?.18f:i==2?.163f:.131f);
 float curl=(i?.584f+.111f*i:.096f)+p.close*(i?.214f:.24f);
 Space h=p.hand.child({x,.144f-.006f*sq(i-1.42f),0},rz(-x*2.1f));
 for(int j=0;j<joint;j++){
    h=h.child({},rx(curl*(j==0?.39f:j==1?.902f:.59f)));
    h.p=h(0,l*(j==0?.448f:j==1?.315f:.237f),0);
 }
 return h;
}
Story pose(float f){
 Story p{};
 float reach=p.reach=s(12,59,f),release=p.release=s(95,127,f);
 float smile=p.smile=s(49,88,f)-.23f*s(111,139,f);
 p.blink=bell((f-21)/2.01f)+bell((f-88)/2.48f)+.79f*bell((f-115)/2.f);
 p.surprise=pulse(6,24,36,60,f)+.49f*s(107,125,f);p.close=1-reach+.723f*release;
 float breath=.016f*sinf(f*.089f);
 float lean=.071f*reach-.066f*release;
 p.f=f;
 p.chest={{-.683f+.04f*reach,.012f+breath,.032f},ry(.751f+.14f*reach-.04f*release)*rx(.03f+lean)*rz(-.048f)};
 V neck=p.chest(0,.899f,.018f);
 float yaw=key(f,{{0,.79f},{27,1.092f},{61,.832f},{98,.788f},{143,1.221f}});
 float pitch=key(f,{{0,.244f},{21,-.079f},{41,.032f},{72,.231f},{97,.194f},{119,-.033f},{143,-.198f}});
 M R=ry(yaw)*rx(pitch)*rz(-.069f-.124f*smile+.117f*release);
 p.head={neck+R*V{0,.209f,.038f},R};
 p.shoulder=p.chest(-.327f,.563f,0);
 float drop=bell((f-68)/4);
 p.wrist={-.144f+.331f*reach+.018f*release,.241f+.462f*reach-.041f*drop+.151f*release,.471f-.091f*release};
 p.elbow=knuckle(p.shoulder,p.wrist,.568f,.567f,-Y+Z*.32f);
 float elevation=.261f+.18f*reach+.051f*release-.118f*drop;
 V dir=norm(V{cosf(elevation),sinf(elevation),-.048f});
 p.hand={p.wrist,up(dir,-Y)*ry(-.869f)};
 p.tip=digit(p,0,3).p+Y*.021f;
 float u=s(0,33,f),v=s(30,65,f),w=s(102,143,f);
 V a=bez({1.081f,.309f,-.174f},{1.387f,.772f,.012f},{.827f,1.287f,.391f},{.539f,1.255f,.413f},u);
 V b=bez(a,{.181f,1.264f,.413f},{.319f,1.086f,.356f},p.tip,v);
 b.y+=.059f*cosf(f*.24f)*sq(1-v);
 V c=bez(b,{.602f,1.277f,.38f},{1.213f,1.294f,.314f},{1.351f,1.594f,-.538f},w);
 p.bfly=c+Y*.012f;
 return p;
}
struct Portrait{
 const Story& T;
 vector<Sec> sculpt={
    {-.315f,.018f,.022f,.161f},{-.293f,.092f,.094f,.129f},
    {-.252f,.161f,.169f,.078f},{-.178f,.212f,.233f,.027f},
    {-.106f,.252f,.26f,.001f},{-.036f,.269f,.273f,-.008f},
    {.033f,.269f,.285f,-.02f},{.119f,.27f,.298f,-.019f},
    {.207f,.251f,.281f,-.023f},{.289f,.208f,.224f,-.029f},
    {.343f,.116f,.134f,-.036f},{.361f,.013f,.021f,-.041f}};
 Sec at(float y)const{
    int j=0;while(j<10&&y>sculpt[j+1].y)j++;
    float t=sat((y-sculpt[j].y)/(sculpt[j+1].y-sculpt[j].y));
    return section(sculpt,(j+t)/11.f);
 }
 float relief(float x,float y)const{
    float w=abs(x),s=T.smile;
    float nose=.037f*bell(y/.128f)*bell(x/.032f)+.058f*bell((y+.084f)/.036f)*bell(x/.049f);
    float wing=.032f*bell((y+.102f)/.022f)*bell((w-.044f)/.023f);
    float socket=-.026f*bell((w-.112f)/.082f)*bell((y-.011f)/.063f);
    float cheek=(.021f+.015f*s)*bell((w-.153f)/.084f)*bell((y+.083f-.011f*s)/.067f);
    float lips=.013f*bell((y+.166f)/.049f)*bell(x/.097f);
    return nose+wing+socket+cheek+lips;
 }
 V local(float x,float y,float extra=0.f)const{
    Sec k=at(y);
    float z=k.z+k.d*sqrtf(max(0.f,1-sq(x/k.w)));
    return {x,y,z+relief(x,y)+extra};
 }
 V q(float x,float y,float z=0)const{return T.head(local(x,y,z));}
 void face(Stage&d){
   auto H=T.head;
   d.grid(SKIN,156,117,[&](float u,float v){
      float y=mix(-.315f,.361f,v);
      float a=u*tau;
      Sec b=at(y);
      float x=b.w*sinf(a);
      V p={x,y,b.z+b.d*cosf(a)+relief(x,y)*s(.1f,.57f,cosf(a))};
      float cheek=.448f*bell((abs(x)-.159f)/.068f)*bell((y+.084f)/.052f);
      float nose=.315f*bell(x/.042f)*bell((y+.084f)/.04f);
      float shadow=.27f*bell((abs(x)-.118f)/.091f)*bell((y-.048f)/.036f);
      return Vertex{H(p),mix(mix(skin,blush,cheek+nose),lip,shadow),p};
   },true);
   for(int j:{-1,1}){
      d.ell(SKIN,H(j*.269f,-.063f,-.016f),{.046f,.079f,.036f},honey,H.B*rz(-j*.178f),23);
      d.ell(SKIN,H(j*.276f,-.06f,.004f),{.027f,.047f,.017f},blush,H.B,17);
      d.ell(CHIN,q(j*.032f,-.107f,.0007f),{.012f,.0043f,.003f},umber,H.B*ry(j*.46f)*rx(.651f),13);
      eye(d,j);
   }
   float smile=T.smile;
   for(int j:{-1,1}){
     d.grid(CHIN,41,12,[&](float u,float v){
       float t=u*2-1,x=t*(.069f+.035f*smile),r=1-t*t;
       float h=-.174f+.031f*smile*t*t+.003f*t*smile;
       float top=(.014f+.009f*bell((abs(t)-.31f)*5.7f))*powf(max(.001f,r),.68f);
       float bottom=.025f*powf(max(.001f,r),.842f);
       float y=h+(j>0?top:-bottom)*v;
       return Vertex{q(x,y,r*(.005f+.009f*sinf(pi*v))+.001f),mix(lip,j>0?honey:blush,v*.824f),{x,y,0}};
     });
   }
   d.loft(INK,31,8,[&](float u){
      float t=2*u-1,x=t*(.069f+.035f*smile),r=1-t*t;
      float y=-.174f+.031f*smile*t*t+.003f*t*smile;
      return Vertex{q(x,y,.004f+.005f*r),umber,{.0047f*r,.0026f*r,0}};
   },H.B.z);
 }
 void eye(Stage&d,int j){
    auto H=T.head;float f=T.f;
    Space E={q(.109f*j,.007f),H.B*ry(j*.392f)};
    V centre=E(0,0,-.061f);
    V gaze=norm(T.bfly-centre);
    V look=H.B.inv(gaze);
    M G=orient(E.B*norm(V{.612f*look.x+.038f-.043f*j-.186f*(j>0),.68f*look.y,.988f}));
    float open=max(.019f,1-T.blink);
    float size=.046f+.01f*T.surprise-.008f*T.smile;
    float width=.076f;
    auto lens=[&](float t,float k,float inflate){
       float h=powf(max(.0001f,1-t*t),.767f);
       float x=t*width*j,y=.008f*t+h*size*(k*open-.354f*(1-open))+.006f*h;
       float z=sqrtf(max(.00001f,sq(.0977f)-x*x-y*y));
       return centre+E.B*V{x,y,z+inflate};
    };
    if(open>.041f)d.grid(IRIS,36,21,[&](float u,float v){
       V p=lens(2*u-1,2*v-1,0);
       V n=norm(p-centre);
       V g=G.inv(n);
       return Vertex{p,ivory,{g.x*2.04f,g.y*2.04f,1-v},n};
    });
    for(int side:{1,-1}){
       auto rim=[&](float t){return lens(t,float(side),.0021f);};
       d.grid(SKIN,36,9,[&](float u,float v){
          float t=2*u-1; V a=rim(t);
          V b=H.B.inv(a-H.p);
          float k=powf(max(.001f,1-t*t),.436f);
          float x=b.x+.004f*j*t*v;
          float y=b.y+v*side*(side>0?.061f:.048f)*k;
          V p=mix(a,q(x,y,-.001f),v);
          p+=E.B.z*(.005f*sinf(pi*v)*k);
          return Vertex{p,mix(side>0?lip:honey,skin,.51f+.49f*v),{x,y,v}};
       });
       d.loft(HAIR,29,8,[&](float u){
          float t=u*2-1;
          float r=(side>0?.0077f:.0021f)*powf(max(.0001f,sinf(pi*u)),.49f)*(.53f+.981f*u);
          return Vertex{rim(t)+E.B.z*.0013f,side>0?dark:umber,{r,r*.74f,0}};
       },E.B.z);
       if(side>0)for(int k=0;k<7;k++){
          V a=rim(.29f+.109f*k),b=a+E.B*V{j*.015f,.005f,.008f};
          V end=b+E.B*V{.018f*j,.016f+.003f*k,.006f};
          d.stroke(HAIR,a,b,b,end,dark,.0043f,.0001f,10);
       }
    }
    d.loft(HAIR,32,10,[&](float u){
       float x=j*(.047f+.151f*u);
       float y=.103f+.019f*sinf(pi*u)-.019f*u+.027f*T.surprise-.012f*T.smile+.009f*j*T.smile;
       float w=.013f*powf(max(.0001f,sinf(pi*u)),.48f)*(1.416f-.998f*u);
       return Vertex{q(x,y,.004f),umber,{w,.007f,0}};
    },E.B.z);
 }
};
void coronet(Stage&d,const Story&p){
 Space a=p.head;
 d.ell(HAIR,a(0,.074f,-.156f),{.313f,.341f,.279f},hair,a.B,38);
 d.ell(HAIR,a(.021f,.288f,-.286f),{.229f,.199f,.196f},umber,a.B,29);
 for(int j:{1,-1}){
    for(int k=0;k<8;k++){
       float t=powf(k/7.f,1.319f);
       V root=a(.084f,.287f+.084f*t,.205f-.23f*t);
       V u=a(j*.146f,.208f+.27f*t,.369f-.275f*t);
       V v=a(j*(.317f+.052f*t),.164f+.136f*t,.179f-.241f*t);
       V end=a(j*.212f,-.144f+.17f*t,-.193f-.183f*t);
       lobe(d,HAIR,root,u,v,end,mix(umber,hair,.366f+.221f*sinf(31*k)),.104f,.087f,a.B.z,.356f,-.485f,29);
    }
 }
 for(int j:{1,-1}){
   // Two spirals spring from the same temple, but never agree on phase.
   for(int k=0;k<(j<0?2:1);k++){
     auto path=[&](float t){
        float az=t*10.86f+1.4f*k+.15f*sin(p.f*.14f);
        return a(j*(.244f+.063f*sinf(az)*t+.037f*sinf(t*pi)),.153f-(.484f+.114f*k)*t,
                   .121f+.057f*cosf(az)-.186f*t*k+.03f*t*sinf(p.f*.121f+k));
     };
     d.loft(HAIR,47,12,[&](float t){
        float w=.042f*powf(max(.0001f,1-t),.561f);
        return Vertex{path(t),mix(hair,umber,t),{w,.84f*w,0}};
     },a.B.z);
   }
   V start=a(j*.269f,-.118f,.003f);
   V end=start+V{.007f*sin(p.f*.28f),-.081f,.017f*sin(p.f*.23f)};
   d.tube(GOLD,8,7,[&](float t){return mix(start,end,t);},gold,.0041f);
   bead(d,GOLD,start,.022f,gold);
   d.ell(METAL,end,{.025f,.041f,.025f},pond,a.B,17);
   d.ring(GOLD,end,ry(1.39f),.029f,.0041f,gold,19,6);
 }
 for(int j=0;j<5;j++){
    float t=j/4.f;
    Space e=a.child({-.271f-.021f*sinf(pi*t),.137f+.155f*t,-.149f+.257f*t},ry(-1.203f)*rz(.537f));
    for(int i=0;i<5;i++){
       M B=e.B*rz(tau*i/5);
       d.ell(GOLD,e.p+B.y*.032f,{.019f,.034f,.009f},gold,B,12);
    }
    bead(d,METAL,e(0,0,.021f),.023f,pond);
 }
 // Curved filigree follows the crown of the coiffure.
 auto arc=[&](float t){return a(.31f*sinf(t),.244f+.142f*cosf(t),.093f-.032f*cosf(t));};
 d.tube(GOLD,45,8,[&](float u){return arc(3.21f*(u-.5f));},gold,.012f);
 for(int i=-5;i<=5;i++){
    float t=i*.244f;
    V q=arc(t);M b=a.B*rz(-t*.66f);
    float r=(.037f+.036f*bell(t*2.61f))*(i%2?.67f:1);
    d.ell(GOLD,q+b.y*r,{r*.409f,r,.021f},gold,b,14);
    d.ell(METAL,q+b.y*r+b.z*.016f,{r*.271f,r*.641f,.017f},pond,b,12);
    bead(d,GOLD,q+b.y*(2*r),.013f,ivory);
 }
}
void hand(Stage&d,const Story&p){
 Space h=p.hand;
 turn(d,SKIN,h,skin,{{-.061f,.052f,.048f},{.011f,.057f,.046f},{.067f,.071f,.04f},{.113f,.074f,.035f},{.153f,.069f,.029f},{.174f,.041f,.018f}},25,21);
 for(int i=0;i<4;i++){
    V a=digit(p,i,0).p,b=digit(p,i,1).p,c=digit(p,i,2).p,e=digit(p,i,3).p;
    d.loft(SKIN,24,13,[&](float t){
       V q=t<.45f?mix(a,b,t/.45f):t<.76f?mix(b,c,(t-.45f)/.31f):mix(c,e,(t-.76f)/.24f);
       float r=(.0193f-.0052f*t+.0014f*bell((t-.468f)*24))*(1-i*.034f);
       return Vertex{q,mix(skin,honey,.31f*t),{r,r*.94f,0}};
    },h.B.z);
    bead(d,SKIN,e,.0141f*(1-.027f*i),skin,13);
    Space tip=digit(p,i,3);
    sphere(d,CHIN,tip.child({0,-.011f,-.012f}),{.011f,.017f,.004f},rgb(0xffb8ad),12);
 }
 V q=h(-.054f,.063f,.002f);
 V end=h(-.051f,.201f,.072f);
 d.loft(SKIN,18,12,[&](float t){
    float r=mix(.037f,.019f,t);
    return Vertex{bez(q,h(-.099f,.091f,.021f),h(-.086f,.147f,.069f),end,t),skin,{r,r*.936f,0}};
 },h.B.z);
 bead(d,SKIN,end,.019f,skin,14);
}
void puff(Stage&d,Space a,float j){
 d.grid(SILK,84,24,[&](float u,float v){
   float b=v*pi,angle=tau*u;
   float fold=.91f+.079f*cosf(12*angle+.43f*v);
   V q=cycle(angle)*(.184f*fold*powf(max(.001f,sinf(b)),.674f))+Y*(.233f*cosf(b));
   return Vertex{a(q),mix(gown,rose,.084f*fold),q};
 },true);
 for(int i=0;i<12;i++){
   d.tube(GOLD,19,6,[&](float v){
       float angle=(tau*(i+.5f)-.43f*v)/12;
       return a(cycle(angle)*(.157f*powf(max(.001f,sinf(pi*v)),.673f))+Y*(.233f*cosf(pi*v)));
   },gold,.0031f);
 }
 for(float y:{-.157f,-.181f})d.ring(GOLD,a(0,y,0),a.B*rx(pi*.5f),.139f-(abs(y)-.157f),.009f,gold,32,6);
}
void costume(Stage&d,const Story&p){
 Space a=p.chest;
 turn(d,SKIN,a,skin,{{.321f,.273f,.182f},{.502f,.335f,.174f},{.589f,.341f,.15f},{.659f,.191f,.113f},{.728f,.112f,.111f},{.939f,.105f,.116f}},48,37);
 vector<Sec> k={{-.721f,.843f,.697f},{-.351f,.657f,.453f},{-.041f,.213f,.184f},{.18f,.251f,.181f},{.369f,.351f,.281f,.049f},{.504f,.385f,.227f,.019f}};
 auto surface=[&](float angle,float v){
    Sec b=section(k,v);
    float w=.079f*s(.48f,.19f,v)*cosf(19*angle+1.11f*v);
    b.w*=1+w;b.d*=1+w;
    b.y+=.071f*s(.74f,1,v)*(1-1.586f*cosf(3*angle)*bell(angle*.64f));
    return a(profile(b,angle));
 };
 d.grid(SILK,142,49,[&](float u,float v){
   float angle=tau*(u-.5f);
   V q=surface(angle,v);
   return Vertex{q,mix(blue,gown,s(.37f,.94f,v)),a.B.inv(q-a.p)};
 },true);
 for(float v:{.957f,.986f,1.f,.392f,.422f}){
    d.tube(GOLD,99,7,[&](float u){return surface(tau*(u-.5f),v);},gold,v==1?.009f:.0047f);
 }
 for(int i=-5;i<=5;i++){
   float t=i*.251f;
   d.tube(GOLD,22,6,[&](float u){return surface(t*(1+.213f*u),.456f+.487f*u);},gold,.0038f);
   bead(d,GOLD,surface(t,.959f),.011f,ivory);
 }
 auto necklace=[&](float t){
     float x=.183f*sinf(t);
     return a(x,.663f-.116f*pow4(cosf(t)),.188f*cosf(t)+.001f);
 };
 d.tube(GOLD,39,7,[&](float u){return necklace((u-.5f)*pi);},gold,.0044f);
 for(int j=-8;j<=8;j++)bead(d,METAL,necklace(.116f*j),j?.009f:.032f,j?ivory:pond);
 V far=a(.328f,.559f,0);
 V e0=far+V{.131f,-.537f,-.061f};
 V w0=e0+V{-.186f,-.468f,.052f};
 M arm=up(far-e0,Z),brace=up(e0-w0,Z);
 turn(d,SILK,{e0,arm},blue,{{.022f,.064f,.059f},{.089f,.084f,.086f},{.393f,.103f,.105f},{.597f,.086f,.088f}},22,14);
 turn(d,SKIN,{w0,brace},skin,{{-.002f,.05f,.051f},{.311f,.089f,.086f},{.492f,.09f,.081f},{.587f,.064f,.056f}},21,14);
 turn(d,SILK,{e0,brace},gown,{{-.152f,.064f,.066f},{-.151f,.099f,.101f},{-.053f,.111f,.106f},{.057f,.107f,.106f},{.115f,.084f,.093f},{.111f,.054f,.065f}},21,16);
 for(float y:{-.143f,-.091f})d.ring(GOLD,e0+brace.y*y,brace*rx(pi*.5f),.107f,.006f,gold,23,6);
 puff(d,{far-arm.y*.032f,arm},1);
 V el=p.elbow,w=p.wrist;
 M top=up(p.shoulder-el,Z),fore=up(el-w,Z);
 turn(d,SILK,{el,top},blue,{{-.031f,.027f,.011f},{.016f,.072f,.068f},{.093f,.087f,.091f},{.32f,.112f,.103f},{.514f,.109f,.096f},{.603f,.062f,.056f}},24,29);
 turn(d,SKIN,{w,fore},skin,{{-.022f,.051f,.041f},{.02f,.058f,.049f},{.221f,.074f,.07f},{.419f,.094f,.089f},{.518f,.091f,.086f},{.574f,.084f,.071f},{.619f,.036f,.033f}},24,24);
 turn(d,SILK,{w,fore},gown,{{.409f,.081f,.079f},{.414f,.104f,.103f},{.473f,.107f,.105f},{.555f,.113f,.109f},{.614f,.107f,.105f},{.656f,.078f,.072f},{.678f,.008f,.011f}},28,12);
 for(float t:{.422f,.452f,.495f})d.ring(GOLD,w+fore.y*t,fore*rx(pi/2),t<.43f?.108f:.112f,.006f,gold,29,6);
 for(float t:{.036f,.074f})d.ring(GOLD,w+fore.y*t,fore*rx(pi/2),.066f,.008f,gold,29,6);
 puff(d,{p.shoulder-top.y*.052f,top},-1);
 hand(d,p);
}
void dancer(Stage&d,const Story&p){
 costume(d,p);
 Portrait face{p};face.face(d);
 coronet(d,p);
}
void butterfly(Stage&d,const Story&p){
 float f=p.f;
 float landed=pulse(59,67,101,113,f);
 float wing=.851f+.434f*sinf(.914f*f)*(1-landed)+landed*(.367f*sinf(.221f*f)+.133f);
 float yaw=-.744f+.269f*sinf(f*.083f)+2.04f*s(105,143,f);
 Space b{p.bfly,ry(yaw)*rx(-.089f-.121f*cosf(.621f*f)*(1-landed))};
 d.ell(BRIGHT,b(),{.016f,.021f,.071f},V{412,202,58},b.B,16);
 bead(d,BRIGHT,b(0,0,.053f),.024f,V{432,279,111});
 for(int j:{-1,1}){
    V q=b(0,.006f,.051f),end=b(.042f*j,.061f,.124f);
    d.stroke(BRIGHT,q,q+Y*.056f,end,end,V{493,269,75},.0031f,.0016f);
    bead(d,BRIGHT,end,.0057f,V{511,331,199});
    Space B=b.child({},rz(j*wing));
    for(int k=0;k<2;k++){
       auto patch=[&](float u,float v){
          float length=(k?.13f:.22f);
          float taper=powf(max(.001f,sinf(pi*v)),k?.58f:.714f);
          float w=(k?.069f:.09f)*taper*(1+.084f*cosf(u*6+v*15));
          float x=j*(.008f+length*v);
          float y=.048f*v*(1-v)+.014f*sinf(u*pi)*taper;
          float z=(k?-.031f-.091f*v:.013f+.133f*v*v)+(u*2-1)*w;
          return B(x,y,z);
       };
       d.grid(BRIGHT,26,24,[&](float u,float v){
          V col=mix(V{527,381,134},V{344,106,29},s(.26f,.99f,v));
          if(abs(u-.5f)>.408f)col=V{512,271,95};
          return Vertex{patch(u,v),col,{u,v,0}};
       });
       for(float t:{.041f,.19f,.436f,.65f,.87f,.966f})d.tube(BRIGHT,17,5,[&](float v){return patch(t,v)+B.B.y*.0016f;},V{256,86,21},.0027f,.0018f);
       for(int i=0;i<6;i++){
          V x=patch(.088f+.121f*i,.764f+.041f*sinf(i))+B.B.y*.0021f;
          bead(d,BRIGHT,x,.007f,V{531,431,241},8);
       }
    }
 }
 for(int j=0;j<61;j++){
    float t=frac(.022f*f+rnd(93*j));
    V q=pose(max(0.f,f-32*t)).bfly;
    q+=V{bipolar(219*j),bipolar(517*j),bipolar(72*j)}*(.034f+t*.183f)-Y*(t*.23f);
    bead(d,SPECK,q,.001f+.009f*sinf(pi*t)*rnd(412*j),V{546,337,97}*(1-.365f*t),7);
 }
}
