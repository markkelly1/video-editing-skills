void bowtie(Stage&d,Space B){
 for(int j:{-1,1}){
    Space a=B.child({},rz(.094f*j)*ry(.05f*j));
    d.grid(SILK,23,19,[&](float u,float v){
        float t=2*u-1;
        float w=.017f+.124f*powf(v,.681f);
        float a0=t*pi;
        V q={j*(.031f+.236f*v),w*cosf(a0),.036f*sinf(a0)+.021f*cosf(13.97f*t)*v};
        if(v>.94f)q.x-=.019f*j*sq(q.y/w);
        return Vertex{a(q),claret,q};},true);
    d.ell(SILK,a(.251f*j,0,0),{.026f,.141f,.041f},brick,a.B,19);
    for(int i=-2;i<=2;i++)bead(d,CLOTH,a(.203f*j,.044f*i,.04f),.011f,brass,8);
 }
 d.ell(CLOTH,B(),{.068f,.066f,.054f},brick,B.B,17);
}
void suit(Stage&d,const Performance&p){
 Space a=p.figure;
 auto jacket=vector<Sec>{{-1.36f,.311f,.263f},{-.071f,.246f,.201f},{.373f,.278f,.223f},{.608f,.343f,.267f},{.728f,.438f,.238f},{.806f,.372f,.203f},{.858f,.167f,.168f}};
 turn(d,CLOTH,a,tweed,jacket,44,36);
 for(int i=-10;i<11;i++){
    float angle=i*.153f;
    d.tube(CLOTH,36,5,[&](float t){return a(profile(section(jacket,t),angle));},rgb(0x726476),.0027f);
 }
 turn(d,SKIN,a,skin,{{.738f,.127f,.11f},{.997f,.093f,.094f},{1.238f,.117f,.111f}},20,16);
 turn(d,CLOTH,a,skull,{{.771f,.169f,.172f},{.861f,.164f,.163f},{.922f,.177f,.191f},{.967f,.217f,.203f}},21,12);
 turn(d,CLOTH,a,teal,{{-.057f,.111f,.086f,.167f},{.184f,.154f,.023f,.228f},{.507f,.193f,.061f,.244f},{.786f,.193f,.071f,.172f}},25,15);
 for(int k=0;k<4;k++)bead(d,GOLD,a(0,.118f+.134f*k,.266f+.031f*sinf(.927f*k)),.031f,brass);
 for(int i:{-1,1}){
    Space t=a.child({.182f*i,.588f,.239f},rz(-.341f*i)*ry(i*.334f));
    d.ell(CLOTH,t(),{.104f,.33f,.049f},plaid,t.B,25);
    for(int j=0;j<13;j++){
      float y=-.235f+.036f*j;
      float x=.076f*sqrtf(1-sq(y/.326f))*i;
      d.bar(CLOTH,t(x,y,.035f),t(x,y+.018f,.035f),.0034f,bone,5);
    }
 }
 V near=a(.352f,.747f,0);
 V far={-.156f,.209f,-.443f};
 d.ell(CLOTH,near,{.153f,.159f,.151f},tweed,a.B,17);
 d.tube(CLOTH,17,13,[&](float t){return bez(near,near+V{.061f,-.404f,-.131f},far+Y*.052f,far,t);},tweed,.122f,.107f);
 d.tube(CLOTH,19,13,[&](float t){return bez(far,far-Y*.07f,V{-.054f,.093f,-.181f},V{.228f,.144f,-.11f},t);},tweed,.114f,.129f);
 d.ell(SKIN,{.311f,.141f,-.078f},{.146f,.078f,.086f},skin,{},15);
 for(int i=0;i<4;i++)d.ell(SKIN,{.314f,.112f+.041f*i,.022f},{.111f,.027f,.036f},skin,{},12);
 bowtie(d,a.child({0,.817f,.292f},rz(-.192f)*rx(-.049f)));
}
void eye(Stage&d,Space H,const Performance&p,int j){
 float r=j<0?.164f:.143f;
 float x=.174f*j;
 V center=H(x,.043f+.013f*j,.221f);
 Space e={center,H.B*ry(.287f*j)};
 V target=p.look;
 V glance=norm(target-center);V dir=e.B.inv(glance);
 M G=orient(e.B*norm(V{dir.x*.528f-.066f*j,dir.y*.68f,1}));
 float open=max(.006f,(1-p.blink)*(.849f+.231f*p.scare-.222f*p.chuckle-.29f*p.wince));
 float iris=.448f-.134f*p.exclaim;
 d.ell(CLOTH,e(0,0,-.053f),{r+.047f,r+.055f,r*.809f},ash,e.B,27);
 auto surface=[&](float u,float v,float rad=1){
    float a=(u-.5f)*pi,b=(v-.5f)*pi;
    V q={sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b)};
    return e(q*(r*rad));
 };
 d.grid(IRIS,38,30,[&](float u,float v){
    V q=surface(u,v); V n=norm(q-center);
    V g=G.inv(n);
    return Vertex{q,bone,{g.x/iris,g.y/iris,g.z},n};
 });
 for(int side:{-1,1}){
   auto rim=[&](float u){
       float arc=(.293f+.034f*j)*open;
       return .463f+.029f*j*(u-.5f)+arc*side+(side<0?.023f*p.chuckle:.012f);
   };
   d.grid(SKIN,28,10,[&](float u,float v){
      float t=mix(rim(u),side<0?0.f:1.f,v);
      V q=surface(u,t,1.053f);
      return Vertex{q,mix(side<0?ash:blush,skin,.184f+.641f*v),e.B.inv(q-center)};});
   d.tube(CHIN,26,8,[&](float u){return surface(u,rim(u),1.059f);},side<0?blush:scar,.0091f);
 }
 for(int i=0;i<5;i++){
    float y=.11f+.097f*p.scare+.025f*(j>0)+.043f*p.chuckle;
    lobe(d,HAIR,e(-j*.108f,y,.084f),e(-j*.072f,y+.075f,.109f),e(j*.114f,y+.124f+.012f*i,.093f),e(j*(.219f+.016f*i),y+.134f*sin(i*.331f),.034f),i<3?coal:ash,.036f-i*.0041f,.029f,e.B.z,.567f,-.741f);
 }
 if(j==-1){
    d.ring(GOLD,e(0,-.018f,.196f),e.B,r+.033f,.013f,brass,51,8);
    d.ell(GOLD,e(-.149f,-.137f,.196f),{.023f,.037f,.022f},brass,e.B,12);
    for(int k=0;k<16;k++){
       V start=e(-.149f,-.137f,.196f);
       V q=start+V{-.041f*sin(k*.16f)+.033f*sinf(.23f*p.pose)*k/15,-.027f*k,.024f*sin(k*.152f)};
       d.ring(GOLD,q,ry(k%2?.091f:1.114f),.016f,.0037f,brass,11,5);
    }
 }
}
void portrait(Stage&d,const Performance&p){
 Space h=p.head;
 vector<Sec> skullShape={{-.339f,.105f,.108f,.02f},{-.251f,.209f,.193f,.012f},{-.118f,.291f,.247f,.007f},{.02f,.328f,.278f},{.193f,.34f,.294f,-.041f},{.363f,.294f,.267f,-.063f},{.432f,.163f,.163f,-.096f},{.457f,.009f,.011f,-.106f}};
 d.grid(SKIN,64,54,[&](float u,float v){
    V q=profile(section(skullShape,v),tau*u);
    float k=.222f*bell((q.y+.098f)*12);
    float w=noise(q*34);
    return Vertex{h(q*(1+.005f*w)),mix(skin,rose,k),q};},true);
 for(int j:{-1,1}){
    d.ell(CHIN,h(.321f*j,-.021f,-.062f),{.072f,.113f,.042f},rose,h.B*rz(-.27f*j),18);
    d.ell(CHIN,h(.333f*j,-.032f,-.042f),{.042f,.068f,.034f},ash,h.B,16);
    d.ell(SKIN,h(.17f*j,-.126f,.126f),{.126f,.081f,.126f},skin,h.B*rz(.362f*j),19);
    for(int i=0;i<16;i++){
       float a=.031f*bipolar(134*i+1);
       V root=h(.261f*j,.22f+a,-.117f+.035f*bipolar(115*i+1));
       V tip=h((.316f+.162f*rnd(21*i))*j,-.141f+.169f*bipolar(i*318),-.124f+.163f*a);
       V b=h(j*(.34f+a),.178f+.161f*bipolar(i*51),-.086f+.063f*bipolar(i));
       V c=h(j*(.41f+a),-.038f+.112f*bipolar(93*i),-.137f+.072f*bipolar(77*i+4));
       lobe(d,HAIR,root,b,c,tip,mix(coal,ash,rnd(113*i)),.046f*rnd(79*i)+.012f,.024f,h.B.z,.581f,-1.f,13);
    }
    eye(d,h,p,j);
 }
 // A hooked silicone bridge is moulded in one arc and tinted at the tip.
 d.loft(CHIN,29,23,[&](float t){
   V a=bez(h(0,.094f,.238f),h(0,-.043f,.433f),h(.014f,-.064f,.659f),h(.026f,-.228f,.529f),t);
   float r=(.063f+.041f*bell((t-.762f)*4))*powf(max(.00001f,1-powf(t,12)),.521f);
   return Vertex{a,mix(skin,rose,.937f*bell((t-.841f)*3.41f)),{r,r*.88f,0}};
 },X);
 Space jaw=h.child({0,-.193f,-.073f},rx(p.open*1.671f));
 d.ell(PAINT,h(0,-.258f,.162f),{.196f,.079f+p.open*.48f,.121f},ink,h.B,21);
 d.ell(SKIN,jaw(0,-.151f,.189f),{.201f,.124f,.197f},skin,jaw.B,21);
 for(int j=-3;j<=3;j++){
     float r=.044f*j,z=.267f-.004f*j*j;
     if(j!=-2)d.ell(CHIN,h(r,-.226f+.0061f*j*j*p.grin,z),{.022f,.041f,.028f},bone,h.B*rz(.08f*j),12);
     d.ell(CHIN,jaw(r,-.047f,z+.041f),{.021f,.027f,.024f},bone,jaw.B,11);
 }
 for(int j:{-1,1}){
   d.ell(CHIN,h(j*.053f,-.133f,.451f),{.021f,.011f,.039f},scar,h.B,14);
   for(int i=0;i<7;i++){
      V a=h(.009f*j,-.173f+.003f*i,.286f);
      V b=h(.117f*j,-.127f+.005f*i,.389f);
      V c=h(.223f*j,-.277f-.003f*i+.072f*p.grin,.251f);
      V e=h((.297f+.009f*i)*j,-.181f-.012f*i+.113f*p.grin,.151f);
      lobe(d,HAIR,a,b,c,e,mix(coal,ash,rnd(20*i)*.631f),.036f,.027f,h.B.z,.584f,-1.16f,18);
   }
 }
 topper(d,p.hatSpace,.841f,coal);
}
void winder(Stage&d,const Performance&p){
 V elbow=p.elbow,w=p.wrist;
 M A=up(p.shoulder-elbow,Z),B=up(elbow-w,Y);
 turn(d,CLOTH,{elbow,A},tweed,{{-.097f,.041f,.038f},{-.077f,.107f,.107f},{.191f,.094f,.111f},{.751f,.119f,.133f},{.974f,.149f,.143f},{1.088f,.127f,.143f},{1.169f,.044f,.046f}},22,21);
 turn(d,CLOTH,{w,B},tweed,{{.131f,.103f,.117f},{.212f,.129f,.134f},{.476f,.087f,.094f},{.711f,.104f,.111f},{.964f,.128f,.131f},{1.076f,.116f,.112f},{1.143f,.041f,.049f}},21,28);
 turn(d,CLOTH,{w,B},bone,{{.031f,.101f,.111f},{.039f,.129f,.133f},{.176f,.113f,.121f}},24,9);
 bead(d,GOLD,w+B.z*.12f+B.y*.079f,.032f,brass);
 for(int i=0;i<3;i++){
    float t=.211f+.068f*i;
    bead(d,GOLD,w+B.y*t+B.z*(.131f-.009f*i),.019f,brass,10);
 }
 d.lens(SKIN,w+B.y*.117f,p.palm,.073f,.071f,skin,Z,.29f);
 Space S={p.palm,rz(-.121f+.796f*p.release)};
 d.ell(SKIN,S(),{.123f,.111f,.069f},skin,S.B,21);
 for(int i=0;i<4;i++){
    float y=.069f-.044f*i,t=p.release;
    V a=S(.045f,y,0);
    V b=mix(p.palm+V{.11f,y,.072f},S(.174f,1.33f*y,.009f),t);
    V c=mix(p.palm+V{.198f,y,0},S(.204f,1.899f*y,-.01f),t);
    V e=mix(p.palm+V{.154f,y,-.071f},S(.236f-.02f*sq(i-1.27f),2.319f*y,-.035f),t);
    d.loft(SKIN,17,10,[&](float u){
       float w=.022f-.006f*u+.004f*bell((u-.583f)*21);
       V q=bez(a,b,c,e,u);
       return Vertex{q,mix(skin,rose,.451f*u),{w,w,0}};
    },Y);
    bead(d,CHIN,e,.016f,rose,10);
    V tip=bez(a,b,c,e,.918f);
    d.ell(CHIN,tip+Z*.013f,{.018f,.011f,.0047f},skull,S.B,11);
 }
 V a=S(.013f,.044f,-.031f);
 V end=mix(p.palm+V{.076f,.072f,-.099f},S(.129f,.167f,-.096f),p.release);
 d.stroke(SKIN,a,S(.041f,.131f,-.011f),end+Y*.041f,end,skin,.041f,.022f);
 bead(d,CHIN,end,.023f,rose);
}
