namespace D{
const V coral=rgb(0xe23f2d),ink=rgb(0x14213b),yellow=rgb(0xf5b025),milk=rgb(0xffefc6),jade=rgb(0x087e87),blue=rgb(0x154f77);
const V brass=rgb(0xcb7832),bamboo=rgb(0xc17039),burnt=rgb(0x713623),cream=rgb(0xf1ce88),tide=rgb(0x058594),sky=rgb(0x87d5d0);
float plateY(float x,float z){
 float r=sq(x/5.329f)+sq(z/3.62f);
 return -.037f*x+.092f*r+.193f*s(.587f,.899f,r);
}
float shift(float x){return .139f*sn(1.907f*(x+3.318f));}
float tool(float f){return -3.318f+.0631f*min(54.f,f);}
void platter(Stage&d){
 d.grid(GLAZE,212,83,[&](float u,float v){
   float a=tau*u,t=.00016f+v;
   float lobe=1+.012f*sn(a*26)*s(.76f,.9f,v);
   float x=5.329f*t*cs(a)*lobe,z=3.62f*t*sn(a)*lobe;
   float y=plateY(x,z)+.031f*sn(52*a)*s(.837f,.939f,t);
   V col=mix(milk,cream,.196f+.064f*noise2(x*4,z*4));
   if((v>.755f&&v<.784f)||(v>.93f&&v<.972f))col=blue;
   if(v>.981f)col=brass;
   if(v>.799f&&v<.913f){
      float d0=cs(a*52+(v-.85f)*28.f);
      col=mix(jade,milk,s(.45f,.72f,d0));
   }
   return Vertex{{x,y,z},col,{x,z,0}};
 },true);
 d.grid(GROG,212,10,[&](float u,float v){
   float a=tau*u,t=1+.012f*sn(a*26);
   float x=5.329f*t*cs(a),z=3.62f*t*sn(a);
   V top{x,plateY(x,z)+.031f*sn(52*a),z};
   V base{x*.82f,-.322f,z*.819f};
   return Vertex{mix(top,base,v),v<.14f?yellow:v<.33f?blue:cream,{a*4,v,0}};
 },true);
 d.grid(WOOD,18,18,[](float u,float v){V q{u*46-23,-.325f,v*46-23};return Vertex{q,burnt*.82f,q};});
 for(int j=-7;j<=7;j++){
    Prop jar{d,{j*1.417f,.071f,-4.313f-.383f*cs(j*3.f)}};
    float h=1.16f+.612f*sn(1.146f*j);
    V glaze=j%3==0?jade:j%3==1?coral:j%2?yellow:cream;
    jar.shape(GLAZE,{0,-.399f,0},{0,h,0},[&](float u){
      float r=cue(u,{{0,.406f},{.49f,.586f},{.702f,.53f},{.871f,.359f},{1,.389f}});
      return Vertex{{},u>.67f&&u<.816f?milk:glaze,gray(r)};
    },Z,21,26);
    jar.ring(GLAZE,{0,h,0},rx(pi/2),.397f,.037f,blue);
    jar.egg(GROG,{0,h-.09f,0},{.36f,.071f,.36f},ink);
    for(int k=-1;k<=1;k++){
       V end{.483f*sn(k*5.f+j),h+1.412f+.173f*k,-.421f*cs(k*3.f)};
       jar.rod(WOOD,{0,h-.201f,0},end,.038f,k?bamboo:burnt,10);
       jar.egg(GROG,end,{.064f,.247f,.066f},burnt);
    }
 }
}
void beach(Stage&d){
 V cliff=rgb(0xca6c38);
 for(int j=0;j<5;j++){
    float radius=1-.114f*j;
    V center{1.168f,-.046f+.112f*j,-1.691f-.096f*j};
    d.ell(GROG,center,{1.403f*radius,.144f+.017f*sn(3*j),.63f*radius},j%2?brass:cliff,rz(-.132f),32,.138f);
 }
 for(int i=0;i<63;i++){
    float x=.161f+rnd(i*HX)*3.423f,z=-1.419f+rnd(i*HY)*2.913f;
    if(abs(x-1.577f)<.578f&&abs(z)<.763f)continue;
    float r=.016f+.067f*sq(rnd(i*HZ));
    d.ell(GROG,{x,plateY(x,z)+.017f,z},{r,r*.706f,r*.847f},i%3?brass:milk,ry(2.88f*i),9,.211f);
 }
}
void hut(Stage&d,float f){
 float alarm=s(73,86,f),hit=s(129,137,f),shock=bell(f,134,5);
 V location{1.607f,.01f,-.112f};
 Prop h{d,location,ry(.488f)*rz(-.021f-.051f*shock)};
 for(float k:{-1.f,1.f})for(float j:{-1.f,1.f})
   h.rod(WOOD,{.229f*k,-.122f,.217f*j},{.229f*k,.221f,.217f*j},.044f,burnt,12);
 h.box(WOOD,{0,.194f,.029f},{.399f,.054f,.398f},ink,.177f,15);
 h.box(GLAZE,{0,.23f,.029f},{.397f,.022f,.403f},cream,.222f,16);
 for(int i=0;i<9;i++){
   float x=(i-4)*.072f;
   h.box(GLAZE,{x,.533f,0},{.037f,.294f,.31f},i%2?milk:coral,.153f,12);
   for(float k:{-1.f,1.f})h.box(GLAZE,{k*.331f,.533f,x},{.018f,.296f,.037f},i%2?milk:coral,.166f,9);
 }
 h.box(WOOD,{0,.496f,.326f},{.146f,.267f,.021f},ink,.173f,15);
 h.box(GLAZE,{0,.495f,.348f},{.127f,.256f,.016f},jade,.178f,17);
 for(float k:{-1.f,1.f}){
  h.box(WOOD,{k*.153f,.508f,.361f},{.016f,.279f,.019f},milk,.192f,10);
  h.box(WOOD,{k*.325f,.516f,.314f},{.026f,.298f,.025f},cream,.199f,10);
 }
 h.box(GLAZE,{0,.782f,.362f},{.182f,.015f,.022f},milk,.247f,11);
 h.ring(METAL,{0,.637f,.373f},M{},.068f,.014f,yellow,31,8);
 h.egg(MIRROR,{0,.637f,.369f},{.059f,.059f,.024f},ink);
 h.egg(METAL,{.082f,.45f,.387f},gray(.029f),yellow);
 for(float k:{-1.f,1.f}){
   d.grid(GLAZE,32,4,[&](float u,float v){
     float x=(u-.5f)*.664f,y=.767f+(.28f-.706f*abs(x))*v;
     V q{x,y,k*.324f};
     return Vertex{h(q),int(floorf(u*8))%2?yellow:milk,q};
   });
 }
 for(float k:{-1.f,1.f}){
   Prop slope=h.sub({.197f*k,.914f,0},rz(-k*.612f));
   slope.box(GLAZE,{},{.267f,.033f,.393f},blue,.246f,18);
   for(int i=0;i<=8;i++)slope.rod(GLAZE,{-.222f,.029f,i*.093f-.372f},{.23f,.029f,i*.093f-.372f},.012f,jade,7);
   slope.box(GLAZE,{0,0,.395f},{.269f,.047f,.023f},yellow,.294f,16);
 }
 h.rod(GLAZE,{0,1.051f,-.409f},{0,1.051f,.411f},.036f,ink,16);
 Prop flag=h.sub({0,1.049f,.186f},rz(-1.159f*alarm));
 flag.rod(METAL,{0,0,0},{0,.291f,0},.011f,brass,10);
 flag.egg(METAL,{0,.295f,0},gray(.024f),yellow);
 d.grid(SILK,32,7,[&](float u,float v){
   float toss=sn(6*u-.274f*f)*(.027f+alarm*.021f);
   V q{.021f+(.298f-.146f*alarm)*u,.235f+(v-.5f)*(1-u)*.142f+u*toss-.01f*hit*u,.038f*sn(11*u-.39f*f)*u};
   return Vertex{flag(q),u<.193f?milk:coral,q};
 });
 for(int i=0;i<3;i++){
   h.box(WOOD,{0,.201f-.079f*i,.479f+.078f*i},{.171f,.031f,.062f},i%2?ink:cream,.226f,12);
 }
 for(float k:{-1.f,1.f}){
   h.rod(WOOD,{k*.136f,.162f,.333f},{k*.136f,-.043f,.661f},.026f,burnt,8);
   h.rod(WOOD,{k*.136f,-.067f,.484f},{k*.136f,.183f,.484f},.019f,burnt,8);
 }
 h.ring(GLAZE,{-.267f,.532f,.375f},M{},.088f,.024f,milk,25,8);
 for(int j=0;j<4;j++)h.egg(GLAZE,{-.267f+.089f*cs(j*pi/2),.532f+.089f*sn(j*pi/2),.378f},gray(.026f),coral);
}
struct Crest{
 float q,f,z;
 V profile(){
   float b=q;
   if(b<.141f)return bez({-4.16f,.06f,0},{-3.881f,.164f,0},{-3.13f,.089f,0},{-2.683f,.126f,0},b/.141f);
   if(b<.49f)return bez({-2.683f,.126f,0},{-.749f,.158f,0},{-.274f,2.227f,0},{1.072f,2.227f,0},(b-.141f)/.349f);
   if(b<.64f)return bez({1.072f,2.227f,0},{1.982f,2.227f,0},{2.644f,1.811f,0},{2.617f,1.239f,0},(b-.49f)/.15f);
   if(b<.715f)return bez({2.617f,1.239f,0},{2.591f,.803f,0},{2.283f,.711f,0},{2.146f,1.052f,0},(b-.64f)/.075f);
   if(b<.86f)return bez({2.146f,1.052f,0},{1.892f,1.784f,0},{.986f,1.727f,0},{.804f,1.129f,0},(b-.715f)/.145f);
   if(b<.958f)return bez({.804f,1.129f,0},{.69f,.672f,0},{.855f,.221f,0},{1.058f,.123f,0},(b-.86f)/.098f);
   return bez({1.058f,.123f,0},{1.216f,.054f,0},{1.312f,.076f,0},{1.379f,.019f,0},(b-.958f)/.042f);
 }
 Vertex panel(bool under){
   // Pair the climbing face with its return around the lip. Squeeze the two faces
   // into a shared seam to get a rolled end even in a grazing profile.
   float end=.678f;
   V outer=profile();
   float qi=pcurve(q,{{0,1},{.32f,1},{.36f,.961f},{.421f,.86f},{.49f,.805f},{.55f,.766f},{.607f,.729f},{.64f,.711f},{end,end}});
   V inner=Crest{qi,f,z}.profile();
   if(q<.32f)inner={mix(-4.16f,1.379f,q/.32f),.019f,0};
   inner.x+=.151f*bell(q,.61f,.063f)*s(.678f,.61f,q)-.245f*bell(q,.334f,.058f);
   inner.y+=.082f*bell(q,.535f,.089f)*s(.678f,.604f,q);
   float source=q*6.343f-4.126f;
   float tr=tool(f);
   float draw=s(-.236f,.104f,tr-source);
   float rake=(z+shift(source))*tau/.362f;
   float peak=.5f-.5f*cs(rake);
   float pile=draw*(.117f*peak+.044f*pow4(peak)-.044f)+.163f*bell(source-tr,.061f,.074f)*s(74,51,f);
   float high=s(51,95,f+2*z),reach=s(61,114,f+3*z),breaks=s(116,141,f);
   float curl=bell(q,.676f,.088f);
   float fore=sat((z-.294f)/1.616f),aft=sat((-z-1.231f)/.859f);
   float edge=cs((fore+aft)*pi*.5f);
   float toggle=under?-1.f:1.f;
   V wave=mix(inner,outer,.5f+.5f*edge*toggle);
   float wind=.061f*sn(z*7+q*8-f*.113f)+.027f*sn(z*21.3f+q*9);
   float body=bell(q,.5f,.39f);
   float x=mix(source,wave.x,reach)+(.373f*breaks*curl+wind*body)*high+.181f*reach*bell(q,.651f,.097f);
   float smooth=.96f-.148f*fore-.133f*aft;
   float shrink=s(.142f,.374f,q);
   float edgeZ=z*mix(1.f,.642f-.165f*fore,shrink)-shrink*.167f-.174f*fore;
   float side=mix(z,edgeZ,high)+.074f*sn(16*q+4.17f*z)*high*edge+.118f*reach*cs(8*q+3*z);
   float y0=(.117f+pile)*s(0,.021f,q);
   y0+=.131f*draw*bell(q,.453f,.297f)*sn(source*7.96f+.848f*z)*s(86,54,f);
   y0*=under?mix(1.f,.021f,edge*s(0,.052f,end-q)):1;
   float y=mix(y0,wave.y-.967f*breaks*curl+wind*body,high);
   y+=high*(.046f*peak*draw+.073f*sn(7*z+q*17))*(.17f+.83f*shrink);
   y+=(.874f*bell(f,94,12.8f)+.171f*bell(f,84,6.2f))*s(.485f,.649f,q);
   y*=mix(edge,smooth,high);
   if(under)y=mix(y,.001f,s(.406f,.345f,q)*s(0,.49f,edge));
   // A puddle rounds over at the edges before the first stroke arrives.
   float wet=1-high;
   side+=wet*(.046f*sn(source*6.1f)+.102f*sn(source*2.42f))*sq(1-edge);
   x+=wet*sq(s(.477f,.672f,q))*(.035f*sn(19*z)+.051f*sn(5*z)-.182f*sq(1-edge));
   V point{x,plateY(x,side)+max(.009f,y),side};
   return {point,blue,{under?.35f-source:source,z,draw}};
 }
};
void sea(Stage&d,float f){
 for(int j=0;j<2;j++){
  d.grid(AQUA,244,164,[&](float u,float v){
     return Crest{.678f*u,f,4.f*v-2.09f}.panel(j);
  });
 }
}
void comb(Stage&d,float f){
 float x=tool(f),kick=s(53,73,f),up=s(61,92,f);
 if(f>94)return;
 V origin{x-.343f*up,plateY(x,-shift(x))+.076f+up*3.658f,-shift(x)};
 Prop p{d,origin,rz(-.143f-.231f*kick)*rx(-.048f-.056f*kick)};
 p.box(WOOD,{0,.744f,0},{.126f,.179f,1.711f},bamboo,.299f,24);
 p.box(METAL,{.036f,.631f,0},{.111f,.058f,1.672f},brass,.387f,18);
 p.box(METAL,{.026f,.851f,0},{.126f,.027f,1.719f},yellow,.414f,18);
 for(int i=-4;i<=4;i++){
   float z=i*.362f;
   V a{0,plateY(x,z)-plateY(x,0)-.036f,z},b{0,.655f,z};
   p.shape(METAL,a,b,[&](float u){
     float r=.025f+.033f*sn(.93f*pi*u);
     return Vertex{-.057f*X*sn(pi*u),u<.16f?cream:brass,{r,.055f+.061f*u,0}};
   },Z,16,15,.26f);
   p.egg(METAL,a,{.028f,.023f,.059f},yellow);
   float pull=s(61,68,f)*s(79+i*.347f,71+i*.347f,f);
   if(pull>.003f){
     V tip=p(a),base=Crest{.64f,f,z-shift(x)}.panel(false).p;
     d.loft(GLAZE,17,10,[&](float u){
        V q=bez(base,mix(base,tip,.412f)-V{.028f,.135f,0},tip,u);
        float r=(.018f+.038f*pow4(1-u)+.021f*pow8(u))*pull;
        return Vertex{q,i%3?jade:milk,gray(r)};
     });
     p.egg(GLAZE,a-Y*.029f,{.039f,.051f,.036f},jade,{},13);
   }
   p.egg(METAL,{.124f,.723f,z},{.036f,.043f,.042f},yellow);
 }
 for(float k:{-1.f,1.f}){
   p.box(GLAZE,{0,.746f,k*1.673f},{.137f,.184f,.076f},jade,.39f,15);
   p.egg(METAL,{.137f,.741f,k*1.673f},{.025f,.046f,.043f},yellow);
 }
 V handle{-.426f,3.789f,-.391f},start{0,.851f,.012f};
 p.rod(WOOD,start,handle,.175f,burnt,26,.194f);
 for(int i=0;i<6;i++)p.ring(METAL,mix(start,handle,.014f+.026f*i),orient(handle-start),.183f,.026f,i%3?yellow:jade,29);
}
void lip(Stage&d,float f){
 float strength=s(69,91,f);
 if(strength<.005f)return;
 // Cream slip pulls itself into a round meniscus at the two free edges.
 for(int side=0;side<2;side++){
   float z=side?1.91f:-2.09f;
   d.loft(GLAZE,126,9,[&](float u){
       V p=Crest{.274f+.404f*u,f,z}.panel(false).p;
       float r=strength*(.014f+.008f*sn(23*u)+.009f*sq(sn(15*u)))*s(0,.127f,u);
       return Vertex{p,side?cream:jade,gray(r)};
   });
 }
 d.loft(GLAZE,88,13,[&](float u){
    V p=Crest{.678f,f,-2.09f+u*4}.panel(false).p;
    float r=strength*(.074f+.021f*sn(27*u)+.017f*sn(49*u));
    return Vertex{p,mix(tide,milk,s(.386f,.815f,sn(24*u))),gray(r)};
 });
 for(int j=0;j<19;j++){
    float u=(.123f+j)/18.123f,z=-2.09f+4*u;
    V p=Crest{.678f,f,z}.panel(false).p;
    float sag=.141f*sq(rnd(j*HX))*(.6f+.4f*sn(f*.17f+j))+.021f;
    float r=(.037f+.067f*rnd(j*HY))*strength;
    d.ell(GLAZE,p-Y*sag*.41f,V{r,r+.681f*sag*strength,r},j%4?jade:milk,rz(.173f*sn(4*j)),15,.095f);
 }
}
void drops(Stage&d,float f){
 for(int j=0;j<64;j++){
    float t=87+38*rnd(j*HY),age=f-t;
    if(age<=0)continue;
    float u=rnd(j*HX),z=u*3.758f-1.99f;
    V origin=Crest{.669f,t,z}.panel(false).p;
    V vel{.021f+.052f*rnd(j*HX+181),.033f+.073f*rnd(j*HX+71),.079f*(u-.36f)};
    float r=(.014f+.058f*sq(rnd(j*HX+14)))*s(0,3,age);
    float touchdown=25;
    for(int k=0;k<3;k++){
       V look=origin+vel*touchdown;
       float h=max(0.f,origin.y-plateY(look.x,look.z));
       touchdown=(vel.y+sqrtf(sq(vel.y)+.01592f*h))/.00796f;
    }
    float dt=max(0.f,age-touchdown);
    float t0=min(age,touchdown)+1.238f*(1-expf(-dt*.803f));
    V p=origin+vel*t0-Y*(.00398f*t0*t0);
    V v=vel-Y*(.00796f*t0);
    float wet=s(touchdown-.737f,touchdown+.364f,age);
    p.y=max(p.y,plateY(p.x,p.z)+.003f);
    M axis=orient(mix(norm(v),-Y,wet),X);
    V size=mix(V{.82f,.82f,1.56f},V{1.68f,1.68f,.291f},wet)*r;
    d.ell(GLAZE,p,size,j%5?jade:milk,axis,12,.058f);
 }
}
void shoot(Stage&d){
 float f=d.frame,travel=s(0,69,f),crest=s(51,113,f);
 V target{-.819f+1.576f*travel+.307f*crest,.332f+.718f*crest-.138f*s(111,136,f),-.126f};
 d.view(target+V{2.481f-.771f*crest,3.097f-2.763f*crest,4.81f-.166f*crest},target,7.63f-1.186f*travel-.864f*crest+.408f*s(114,143,f),target,38,-.073f+.116f*crest);
 d.keep=.763f;d.sun({-.531f,.873f,.682f},target,8.432f);
 d.key={1.03f,.967f,.859f};d.ground=rgb(0x99563e);d.sky=rgb(0xc2e9f0);d.fill=.12f;d.ambient=.33f;d.edge={.279f,.346f,.381f};
 d.fogStart=.83f;d.fogEnd=7.253f;d.fogAmount=.61f;d.fogColour=rgb(0xf2cf9b);d.zenith=rgb(0xf2bb80);d.horizon=rgb(0xffdfaa);
 d.grain=1.323f;d.vignette=.38f;
 platter(d);beach(d);hut(d,f);sea(d,f);comb(d,f);lip(d,f);drops(d,f);
}
}
