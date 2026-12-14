namespace recital {
const V jet=rgb(0x242434),snow=rgb(0xf7e8cf),grey=rgb(0x878390),teal=rgb(0x2d7674),gold=rgb(0xe8ad4d),red=rgb(0xd53641);
void theatre(Stage& d){
 for(int i=-11;i<=11;i++){
  float a=i*.64f;
  d.box(WOOD,{0,-.075f,a},{11,.075f,.316f},rgb(0x905030)*(.95f+.14f*bipolar(44+i)));
  for(int j=-3;j<=3;j++)d.box(MATTE,{(j*3.35f+.92f*(i&1)),.0003f,a},{.003f,.001f,.321f},rgb(0x482c29));
 }
 d.grid(CLOTH,230,24,[&](float u,float v){
  float x=(u-.5)*22,y=v*12,f=cosf(x*6.5f+.31f*y);
  float z=-5.8f+.24f*f+.13f*sinf(x*13-.24f*y);
  return Vertex{{x,y,z},mix(rgb(0x181730),rgb(0x3c3968),.48f+.42f*f),{x,y,z}};});
 for(int j:{-1,1}){
   d.grid(CLOTH,84,20,[&](float u,float v){
    float x=(3.4f+.94f*cosf(v*5.77f-.4f)+u*4)*j,y=v*8.2f,f=cosf(u*43);
    float z=-1.8f+.23f*f+.07f*cosf(u*86-.52f*y);
    return Vertex{{x,y,z},mix(rgb(0x601331),rgb(0xa22133),.5f+.4f*f),{x,y,z}};});
   for(int i=0;i<3;i++)d.tube(METAL,32,8,[&](float v){return V{j*(3.4f+.94f*cosf(v*5.77f-.4f)+i*.064f),v*8.2f,-1.51f};},gold,.017f);
   for(int i=0;i<2;i++){
    auto path=[&](float u){return V{j*(.02f+6*u),6-3.2f*u-.76f*sinf(pi*u)+i*.55f,-4.28f+i*.2f};};
    d.tube(METAL,38,8,path,gold,.023f);
    for(int k=0;k<25;k++){
     V p=path((k+.42f)/25);d.ell(BRIGHT,p,{.052f,.073f,.052f},{372,221,104},{},10);
    }
   }
 }
 for(int i=-17;i<=17;i++){
   float x=i*.49f,z=-2.86f+.08f*cosf(x);
   d.solid(METAL,{x,.02f,z},{x,.22f,z},.146f,gold,.09f,12);
   d.ell(BRIGHT,{x,.3f,z},gray(.094f),{405,245,113},{},10);
 }
}
void head(Stage& d,V p,M A,float blink,float stare,float wince,float swing){
 auto L=[&](float x,float y,float z){return p+A*V{x,y,z};};
 d.globe(FELT,96,60,[&](V q,float u,float v){
   float f=q.z,a=abs(q.x);
   V uv{q.x*(.907f-.135f*q.y),q.y*.798f,q.z*.734f};
   uv.z+=.23f*bell(2.11f*(q.y+.32f))*pow4(max(0.f,f));
   float band=a+.17f*max(0.f,-q.y)-.08f*q.y+.019f*noise(uv*11);
   float mark=s(.14f,.235f,band)*s(.805f,.652f,band)*s(-.58f,-.23f,q.y);
   V c=mix(snow,jet,mark);
   c=mix(c,grey,s(.3f,-.22f,f));
   return Vertex{p+A*(uv*(1+.022f*noise(uv*8))),c,uv};});
 for(int j:{-1,1}){
   V ear=L(.684f*j,.526f+.051f*j*swing,-.05);
   M B=A*rz(-j*(.46f+.18f*wince));
   d.ell(FELT,ear,{.268f,.327f,.155f},snow,B,34,.04f);
   d.ell(COAT,ear+B.z*.066f,{.227f,.281f,.132f},jet,B,32,.04f);
   d.ell(FELT,ear+B.z*.13f-B.y*.03f,{.152f,.192f,.082f},rgb(0x99525a),B,30,.03f);
   V eye=L(j*.369f,.063f,.682f);
   M D=A*ry(j*.36f-.068f)*rx(.06f+stare*.27f);
   float open=1-.977f*blink;
   if(blink<.975f){
    d.ell(EYE,eye+D.z*.034f,{.095f,(.114f+.031f*stare)*open,.084f*sqrtf(open)},rgb(0x100e18),D,28);
    d.ell(BRIGHT,eye+D.z*(.108f*sqrtf(open)+.034f)-D.x*.026f+D.y*.033f*open,{.023f,.024f*open,.015f},snow,D,16);
   }
   d.tube(COAT,16,9,[&](float t){return eye+D*V{(2*t-1)*.134f,.094f*sinf(pi*t)*open+.033f*blink*sinf(pi*t),.088f-.04f*sq(2*t-1)};},jet,.021f);
   d.loft(FELT,15,10,[&](float u){
      float y=.24f+.068f*sinf(u*pi)+.072f*stare+.077f*j*swing+.087f*(.5f-u)*wince;
      float x=j*(.212f+.316f*u),z=.74f-.25f*abs(x)-.35f*y*y;
      return Vertex{L(x,y,z),snow,gray(.034f*sqrtf(max(.001f,sinf(pi*u))))};});
   V g=L(.374f*j,-.028f-.048f*wince,.841f);
   d.ring(METAL,g,A*ry(j*.28f),.244f,.015f,gold);
   d.bar(METAL,g+A*V{j*.225f,0,-.06f},L(j*.867f,.116f,.12f),.012f,gold);
   d.ell(FELT,L(j*.572f,-.219f,.601f),{.149f,.073f,.041f},rgb(0xdc9a87),A*ry(j*.65f),23,.08f);
 }
 d.stroke(METAL,L(-.143f,0,.892f),L(-.101f,.136f,.937f),L(.113f,.136f,.937f),L(.143f,0,.892f),gold,.014f);
 d.ell(FELT,L(0,-.299f,.875f),{.326f,.236f,.321f},snow,A,36,.036f);
 d.globe(COAT,34,20,[&](V q,float u,float v){
    V uv{(.19f+.064f*q.y)*q.x,.133f*q.y,.13f*q.z};
    return Vertex{L(0,-.286f,1.113f)+A*uv,jet*.66f,uv};});
 for(int j:{-1,1}){
   d.ell(MATTE,L(j*.1f,-.284f,1.218f),{.037f,.026f,.016f},rgb(0x0d0b1a),A*ry(j*.62f),13);
   d.stroke(COAT,L(0,-.382f,1.179f),L(j*.014f,-.445f,1.14f),L(j*.113f,-.492f,1.083f),L(j*.214f,-.379f+.025f*stare,1.092f),jet,.015f,.007f);
   for(int i=0;i<4;i++){
    float y=-.276f-.045f*i;
    V a=L(j*(.235f+.015f*(i%2)),y,1.043f-.012f*i);
    d.ell(COAT,a,gray(.017f),grey,A,10);
    d.stroke(MATTE,a,L(j*.361f,y+.068f,1.103f),L(j*.51f,y+.08f,1.193f),L(j*(.626f+.043f*i),y+.154f-.065f*i,1.286f),rgb(0x996b59),.0061f,.001f);
   }
 }
}
void violin(Stage& d,V p,M R){
 auto L=[&](float x,float y,float z){return p+R*V{x,y,z};};
 auto outline=[&](float u){
    float a=tau*u,x=cosf(a),y=sinf(a);
    float w=.68f+.68f*bell((abs(x)-.63f)*3.22f)-.055f*x-.053f*bell((x-.081f)*7);
    return V{.63f*x,.357f*y*w,0};};
 V top=rgb(0xe2792b),side=rgb(0x773421),ivory=rgb(0xffd78f);
 d.grid(WOOD,72,2,[&](float u,float v){V q=outline(u)+Z*(v-.5f)*.22f;return Vertex{p+R*q,side,q};},true);
 for(int j:{-1,1}){
   d.grid(WOOD,86,14,[&](float u,float v){V q=outline(u)*(v*1.034f)+Z*(j*(.115f+.049f*(1-v*v)));return Vertex{p+R*q,top,q};},true);
   d.tube(WOOD,76,8,[&](float u){return p+R*(outline(u)*1.034f+Z*(j*.115f));},ivory,.016f);
   d.tube(WOOD,76,7,[&](float u){return p+R*(outline(u)*.936f+Z*(j*.122f));},side,.006f);
   V a=L(-.137f,j*.13f,.15f),b=L(.138f,j*.143f,.151f);
   d.stroke(MATTE,a,L(-.178f,j*.223f,.154f),L(.197f,j*.048f,.164f),b,jet,.016f,.009f);
   d.ell(MATTE,a,gray(.023f),jet,R,12);d.ell(MATTE,b,gray(.022f),jet,R,12);
 }
 d.box(WOOD,L(-.122f,0,.199f),{.021f,.112f,.047f},ivory,R);
 d.bar(WOOD,L(.535f,0,.02f),L(1.717f,0,.054f),.103f,top,14,.072f);
 d.box(WOOD,L(.91f,0,.153f),{.756f,.087f,.029f},jet,R);
 d.lens(WOOD,L(-.684f,0,.163f),L(-.191f,0,.182f),.104f,.043f,jet,R.z,.38f,16,.88f);
 d.ell(WOOD,L(1.71f,0,.032f),{.19f,.094f,.083f},side,R);
 for(int i=0;i<4;i++){
  float x=1.535f+i*.09f,j=(i%2)*2-1,y=(i-1.5f)*.037f;
  d.bar(MATTE,L(x,0,.065f),L(x,.187f*j,.065f),.02f,jet);
  d.ell(WOOD,L(x,.17f*j,.073f),{.054f,.053f,.024f},jet,R,13);
  d.bar(METAL,L(-.374f,y,.222f),L(-.119f,y,.251f),.005f,ivory);
  d.bar(METAL,L(-.119f,y,.251f),L(1.6f,y*.65f,.187f),.005f,ivory);
 }
 d.ring(WOOD,L(1.933f,0,.046f),R,.094f,.049f,top);
 d.ell(WOOD,L(1.94f,0,.046f),{.075f,.075f,.045f},side,R);
}
void paw(Stage& d,V p,M B,int j){
 d.ell(FELT,p,{.186f,.194f,.147f},jet,B,28,.04f);
 for(int k=0;k<4;k++){
   V v{(k-1.5f)*.077f,.064f+.023f*sinf(floorf(d.frame*.5f)*.75f+k*1.73f)-.016f*abs(k-1.5f),.084f};
   V tip=p+B*(v+V{.011f,.101f,.052f});
   d.ell(COAT,p+B*v,{.051f,.11f,.075f},jet*1.4f,B*rx(.24f),17,.03f);
   d.ell(WOOD,tip,{.021f,.035f,.023f},snow,B,12);
 }
 d.ell(FELT,p+B*V{j*.16f,-.02f,.025f},{.069f,.109f,.097f},jet,B*rz(-.59f*j),18,.03f);
}
void shot(Stage& d){
 float f=d.frame,a=floorf(f*.5f)*2;
 float pull=.56f*s(0,26,f)+.44f*s(19,67,f),drop=s(87,100,a),rise=bell((a-108)/5.f),land=bell((a-100)/4.f);
 float draw=.5f-.5f*cosf((a-14)*pi/14.f);
 float yield=.078f*s(16,31,a)+.102f*s(43,58,a)+.137f*s(71,87,a);
 float height=1.416f-yield-.914f*drop+.154f*rise-.065f*land;
 float stare=pulse(10,20,33,42,a)+pulse(72,78,97,100,a)+pulse(109,114,121,132,a);
 float blink=max({bell((a-8)/1.7f),bell((a-50)/2.2f),bell((a-100)/4.4f),.83f*s(125,135,a)});
 float swing=cosf((a-15)*pi/14.f),sway=.09f*swing-.064f*land;
 float sit=1-.17f*land+.04f*rise;
 d.squish=land;
 float range=4.24f+4.29f*pull-1.69f*s(111,143,f);
 V aim{.07f+.19f*pull,2.645f-.664f*pull-.31f*bell((f-14)/6.4f)-.49f*s(85,112,f),.79f-.39f*pull};
 d.view(aim+V{-1.63f+2.11f*pull,1.11f-.75f*pull,8.5f+1.56f*pull},aim,range,aim+Z*.48f,38,-.041f*(1-pull));
 d.sun({-.58f,.96f,.72f},{0,2,0},9.5f);
 d.key={1.12f,.94f,.74f};d.sky=rgb(0x9bb1ed);d.ground=rgb(0xc35646);d.ambient=.32f;d.fill=.142f;
 d.edge={1.06f,.65f,.284f};d.fogAmount=.22f;d.fogColour=rgb(0x342045);d.fogStart=1.25f;d.fogEnd=8.6f;
 d.grain=2;d.bloom=.11f;d.keep=.872f;d.vignette=.54f;d.exposure=1.044f;
 theatre(d);
 V base{-.13f,height,0};
 auto L=[&](float x,float y,float z){return base+V{x+y*sway*.42f,y*sit,z};};
 d.globe(COAT,58,34,[&](V q,float u,float v){
   float w=1-.235f*q.y;
   V uv{q.x*.711f*w,q.y*.839f,q.z*.542f*w};
   return Vertex{L(uv.x,.76f+uv.y,uv.z),teal,uv};});
 d.ell(FELT,L(0,1,.471f),{.359f,.49f*sit,.137f},snow,rz(-sway),26,.027f);
 for(int j:{-1,1}){
  d.lens(COAT,L(j*.55f,1.37f,.296f),L(j*.047f,.291f,.534f),.117f,.047f,teal*.59f,Z,.315f);
  d.lens(COAT,L(j*.023f,1.309f,.566f),L(j*.391f,1.335f,.549f),.169f,.096f,gold,Z,.52f,15,.96f);
  for(int k=0;k<3;k++)d.ell(METAL,L(j*(.157f+.053f*k),.354f+.173f*k,.577f),gray(.045f),gold,{},17);
  V hip=L(j*.462f,.279f,.177f),knee=L(j*(.811f+.27f*drop),.105f+.21f*land,.557f);
  V foot=V{(1.106f+.303f*drop)*j-.125f,max(.23f,height-.46f)+.092f*(1-drop)*sin(a*.235f+j)+.347f*rise,1};
  d.lens(COAT,hip-X*(.16f*j),knee+X*(j*.22f),.254f,.243f,jet,Z,.38f);
  d.loft(FELT,18,14,[&](float u){return Vertex{bez(knee,foot-Y*.081f,foot,u),grey,gray(.171f+.034f*cosf(pi*u))};});
  M K=ry(j*.33f)*rx(-.24f+.33f*drop-.31f*rise);
  d.ell(FELT,foot,{.214f,.219f,.302f},jet,K,22,.03f);
  for(int k=-1;k<=1;k++){
   V t=foot+K*V{k*.114f,.023f,.203f-.039f*abs(k)};
   d.ell(COAT,t,{.103f,.128f,.12f},jet*1.24f,K,17,.03f);
   d.ell(WOOD,t+K.z*.111f,{.033f,.042f,.066f},snow,K,10);
  }
 }
 d.ell(COAT,L(0,1.326f,.631f),{.105f,.102f,.088f},gold*.88f);
 head(d,L(-.226f,2.076f+.056f*swing,.004f),rz(.135f+sway-.226f*land)*ry(-.231f+.165f*swing)*rx(.054f+.23f*stare-.17f*rise),blink,stare,land,swing);
 V p=L(.576f,1.531f,.852f);
 M R=rz(-.471f+.049f*swing+.286f*drop-.126f*rise)*ry(-.089f)*rx(-.079f);
 violin(d,p,R);
 V pivot=p+R*V{-.027f,0,.251f};
 float tuck=s(82,101,a);
 V heel=pivot-R.y*(1.833f-(1.141f-.356f*tuck)*draw-.661f*tuck);
 V end=heel+R.y*2.993f;
 d.bar(WOOD,heel+R.z*.081f+R.x*.046f,end+R.z*.081f+R.x*.046f,.024f,rgb(0x72392b),14,.024f);
 d.bar(MATTE,heel,end,.012f,snow);
 d.box(WOOD,heel+R.y*.116f+R.z*.035f,{.044f,.141f,.061f},jet,R);
 d.box(WOOD,end+R.z*.035f,{.034f,.043f,.066f},gold,R);
 for(int j:{-1,1}){
   V hand=j<0?heel+R.y*.293f+R.z*.175f:p+R*V{1.137f,-.082f,.243f};
   V start=L(j*.501f,1.153f,.069f);
   V elbow=j<0?L(-1.251f+.25f*draw,.368f+.48f*draw+.491f*tuck,.526f):L(1.291f,.26f+.43f*tuck,.678f);
   auto path=[&](float u){return bez(start,elbow+X*(j*.238f),elbow,hand,u);};
   d.loft(COAT,27,19,[&](float u){float r=.228f-.106f*u+.026f*sin(u*16);return Vertex{path(u),teal,gray(r)};});
   d.loft(FELT,9,16,[&](float u){return Vertex{path(.791f+.194f*u),snow,gray(.134f+.032f*sin(u*pi))};});
   paw(d,hand,R*rz(j<0?-1.16f:-.076f),j);
 }
 float radius=1.093f+.224f*drop+.11f*land;
 d.globe(FLUFF,76,52,[&](V q,float u,float v){
   float h=spow(q.y,.63f),w=powf(max(.00001f,1-pow4(h)),.29f),a=u*tau;
   float pinch=1-yield*.57f*bell((u-.873f)*11)*s(-.31f,.68f,h);
   V uv{sin(a)*w*pinch,h,cos(a)*w*pinch};
   float k=noise(uv*4);
   V pos=V{-.13f+uv.x*radius*(1+.054f*k),.5f*height*(1+h)+.017f*k,uv.z*radius*(1+.043f*k)};
   return Vertex{pos,red*(.89f+.15f*k),uv};});
 for(int i=0;i<8;i++){
   float r=radius*(.92f+.065f*sinf(pi*i/8.f));
   d.loft(FLUFF,90,9,[&](float t){
    float a=tau*t,m=r+.028f*sin(17*a+i);
    V v{-.13f+m*sinf(a),height*(.117f+i*.109f)+.048f*cos(7*a+i*.28f),m*cosf(a)};
    return Vertex{v,red*(.84f+.13f*sinf(i*8)),gray(.08f-.027f*drop)};}); 
 }
 float snag=s(11,15,a),twist=s(12,30,a)+s(42,58,a)+s(71,87,a);
 V anchor{-.449f-.11f*swing,height*.862f,1.012f};
 V to=heel+R.z*.04f;
 V from=mix(anchor,to,1-snag);
 if(a<14)from=anchor;
 V tip=a<14?anchor+V{.165f,.092f,.157f}:to;
 float wide=.041f+.017f*twist;
 d.loft(FLUFF,48,13,[&](float u){
   V q=bez(from,from+V{-.46f,.061f+.21f*draw,.25f}*snag,tip+V{-.341f,.027f-.16f*draw,.181f}*snag,tip,u);
   float arc=sinf(u*pi)*snag;
   q+=V{-.39f*sin(1.48f*tau*u)-.16f,-.33f+.39f*cosf(tau*u),.16f*sinf(tau*u)}*(arc*twist*.61f*(1-.63f*draw));
   q.y=max(.086f,q.y);
   return Vertex{q,red*1.21f,gray(wide*(1+.146f*sin(28*u)))};});
 if(snag>0)for(int i=0;i<3;i++){
   float fed=sat(twist-i);
   if(fed<.001f)continue;
   d.ring(FLUFF,to+R.y*(.058f*i)+R.z*.031f,R*rx(1.49f-.15f*i),(.118f+i*.020f)*fed,.06f*fed,red*1.11f,29,9);
 }
 for(int i=0;i<14;i++){
  float t=s(85+i*.43f,107+i*.7f,a),j=tau*i/14;
  float r=.84f+t*(.62f+.785f*rnd(i+9));
  V pos{-.13f+r*sinf(j),.101f+.511f*sin(pi*t),r*cosf(j)};
  d.ell(FLUFF,pos,{.23f,.106f,.182f},red*(.83f+.32f*rnd(i+3)),ry(j)*rz(pi*t),16,.18f);
 }
}
}
void solo(Stage& d){recital::shot(d);}
