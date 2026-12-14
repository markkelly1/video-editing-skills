namespace farm {
const V cream=rgb(0xffe7a7),core=rgb(0xffefe0),pink=rgb(0xfb8180),rose=rgb(0xc03d4d),eye=rgb(0x372339),navy=rgb(0x24485d),tan=rgb(0xdf9037),peony=rgb(0xf95363);
float wave(float x){return 4*abs(frac(x)-.5f)-1;}
// Each longitudinal gore is a separate panel. Slight overlap at one lip exposes the white cut stock.
void gore(Stage& d,V center,M R,V size,V colour,int n=14,float skew=.0f){
 auto point=[&](float u,float v,float lift){
   float a=u*tau+skew*v,b=(v-.5f)*pi;
   V q{cosf(b)*sinf(a),sinf(b),cosf(b)*cosf(a)};
   return Vertex{center+R*((q*size)*(1+lift)),colour,q*size};};
 if(control){
   d.grid(PAPER,36,20,[&](float u,float v){return point(u,v,0);},true);
   return;
 }
 for(int k=0;k<n;k++){
   V c=colour*(1+.041f*bipolar(k+476));
   auto panel=[&](float u,float v){
     float l=(.04f*(1-u)+.019f*sinf(pi*u))*cosf((v-.5f)*pi);
     auto a=point((k+u*1.056f+.389f*sinf(pi*v))/n,.0001f+.9998f*v,l);a.col=c;return a;};
   d.grid(PAPER,2,10,panel,false,false,.67f);
   d.grid(EDGE,1,10,[&](float u,float v){
      auto a=panel(.027f*u,v);a.col=core;
      a.p+=norm(a.p-center)*(.0011f+.002f*u);return a;});
 }
}
void flap(Stage& d,V a,V b,V c,V e,V middle,V col,float crease=.015f){
 auto patch=[&](float u,float v){
   V base=mix(mix(a,b,u),mix(c,e,u),v);
   V delta=middle-(a+b+c+e)*.25f;
   float h=control?.52f*sinf(pi*u)*sinf(pi*v):(1-abs(2*u-1))*sinf(pi*v);
   return Vertex{base+delta*h,col,{u,v,0}};};
 d.grid(PAPER,control?10:2,control?10:4,patch,false,false,control?0:.88f);
 if(!control&&crease>0){
    for(float u:{0.f,1.f})d.tube(EDGE,5,4,[&](float v){return patch(u,v).p;},core,crease);
    d.bar(EDGE,c,e,crease,core,5);
 }
}
void animal(Stage& d,V p,M B,float r,float blink,float spring,float look,float flapAngle,bool small,V dye){
 auto point=[&](float x,float y,float z){return p+B*V{x*r,y*r,z*r};};
 V skin=dye;
 V snout=small?peony:pink;
 if(!small){
   V q={-3.211f+.145f*spring,1.78f,-1.455f};M body=ry(.627f)*rz(-.043f*spring);
   gore(d,q,body,{1.21f*r,1.04f*r,1.41f*r},dye*.87f,18,.41f);
   for(int j:{-1,1})for(int l:{-1,1}){
    V hoof=V{-3.211f,.286f,-1.455f}+ry(.627f)*V{j*.591f*r,0,l*.702f*r};
    d.solid(PAPER,hoof,hoof+Y*(1.064f*r)+X*(.145f*spring),.219f*r,dye*.813f,.322f*r,control?22:6);
    d.solid(PAPER,hoof-Y*(.204f*r),hoof,.207f*r,rose,.222f*r,control?21:6);
   }
   d.loft(PAPER,37,control?10:4,[&](float u){
     V v=q+body*V{-1.34f-.182f*cosf(u*11),.296f+u*.36f-.179f*sinf(11*u),-1.246f-u*.45f};
     return Vertex{v,pink,gray(.041f)};});
 }
 M S=B*rx(-.09f*spring);
 gore(d,p,S,{r*(1-.053f*spring),r*(.87f+.069f*spring),.872f*r},skin,small?9:13);
 for(int j:{-1,1}){
   V ear=point(j*.529f,.584f,-.14f);
   M E=B*rz(-j*(.381f+flapAngle))*ry(j*.244f);
   auto P=[&](float x,float y,float z){return ear+E*V{x*r,y*r,z*r};};
   V end=P(-j*.062f,.742f,.108f);
   if(control){
      d.lens(PAPER,ear-E.y*.25f*r,end,.285f*r,.147f*r,skin,E.z,.65f,16,-.73f);
      d.lens(PAPER,ear+E.z*.112f*r,end*.89f+ear*.11f+E.z*.054f*r,.189f*r,.042f*r,peony,E.z,.71f,16,-.71f);
   }else{
      V a=P(-.361f,-.165f,0),b=P(.36f,-.165f,0),m=P(0,-.215f,-.189f),t=end;
      flap(d,a,b,t-E.x*.01f,t+E.x*.01f,P(0,.271f,-.275f),rose,.012f*r);
      for(int side:{-1,1}){
        V c=side<0?a:b;
        flap(d,c,mix(c,m,.233f)+E.z*.099f*r,t,t+E.z*.062f*r,mix(c,t,.54f)+E.z*.091f*r,pink,.008f*r);
      }
      flap(d,t+E.z*.062f*r,t,t+E.z*.29f*r-E.x*.184f*r*j-E.y*.276f*r,t+E.z*.375f*r+E.x*.106f*r*j-E.y*.192f*r,t+E.z*.127f*r,pink,.008f*r);
   }
   M C=B*ry(j*.528f);
   V z=point(j*.472f,.163f,.745f);
   float h=max(.08f,1-blink);
   d.ell(PAPER,z,{.087f*r,.131f*r*h,.049f*r},eye,C,control?24:13);
   d.ell(EDGE,z+C*V{(look*.018f-.021f)*r,.04f*r*h,.047f*r},{.027f*r,.026f*r*h,.009f*r},core,C,11);
   d.tube(PAPER,7,4,[&](float u){return z+C*V{(u-.51f)*.216f*r,(.209f+.052f*sinf(pi*u)+.081f*spring+.082f*j*(u-.52f)*look)*r,-.054f*r};},rose*.61f,.018f*r,.008f*r);
   V cheek=point(j*.604f,-.16f,.681f);
   d.ell(PAPER,cheek,{.183f*r,.116f*r,.036f*r},peony,C,control?25:11);
   for(int i=-1;i<=1;i++)d.bar(EDGE,cheek+C*V{r*.065f*i,.025f*r,.043f*r},cheek+C*V{r*(.065f*i-.031f),-.017f*r,.043f*r},.01f*r,core,5);
 }
 V nose=point(.012f,-.16f,.842f);
 auto oval=[&](V q,float W,float H,float T,V col){
  d.grid(PAPER,control?36:13,4,[&](float u,float v){
    V vtx{cosf(tau*u)*W,sinf(tau*u)*H,T*v};return Vertex{q+B*vtx,col,vtx};},true,false,control?0:.85f);
  d.grid(PAPER,control?36:13,3,[&](float u,float v){
    V vtx{cosf(tau*u)*W*v,sinf(tau*u)*H*v,T};return Vertex{q+B*vtx,col,vtx};},true);
  if(!control)d.tube(EDGE,13,4,[&](float u){return q+B*V{cosf(tau*u)*W,sinf(tau*u)*H,T};},core,.009f*r);
 };
 oval(nose,.41f*r,.282f*r,.243f*r,snout);
 for(int j:{-1,1}){
    oval(nose+B*V{j*.158f*r,0,.243f*r},.073f*r,.119f*r,.008f*r,rose*.51f);
 }
 d.tube(PAPER,11,4,[&](float u){
   return point(.24f*(u*2-1),-.46f-.082f*sinf(pi*u),.754f-.024f*sinf(pi*u));},rose*.65f,.018f*r);
 if(small)for(int j:{-1,1}){
   M H=B*rz(j*(.461f+.231f*spring));
   V knee=point(j*.548f,-.474f,.243f);
   V hoof=knee-H.y*.31f*r;
   d.solid(PAPER,hoof,knee,.147f*r,skin,.188f*r,control?18:5);
   d.solid(PAPER,hoof-H.y*.182f*r,hoof,.159f*r,rose,.146f*r,control?18:5);
 }
}
// Solve the displacement of every ridge from constant diagonal length in the unfolded sheet.
void accordion(Stage& d,V a,V b,V width,float span,int count,V dye){
 V along=b-a,fold=norm(cross(along,width));
 if(fold.y<0)fold=-fold;
 float h=.5f*sqrtf(max(.001f,sq(span)-len2(along)/sq(count)));
 auto patch=[&](float u,float v){
   float ridges=control?.17f*cosf(u*pi*2):wave(u*.5f*count);
   V q=mix(a,b,u)+width*(v-.5f)+fold*(h*ridges);
   return Vertex{q,dye,{span*count*u,v,0}};};
 d.grid(PAPER,count,2,patch,false,false,control?0:1);
 if(!control)for(float v:{0.f,1.f})d.tube(EDGE,count,4,[&](float u){return patch(u,v).p;},core,.008f);
}
void field(Stage& d){
 for(int i=0;i<3;i++){
   float z=-7.f+1.7f*i;
   d.grid(PAPER,46,3,[&](float u,float v){
    float x=(u-.5f)*35,y=v*(3.65f-i*.65f+.91f*sinf(.44f*x+i*1.4f)+.61f*cosf(.241f*x));
    V q{x,y-.15f,z+.1f*sin(x)};
    return Vertex{q,mix(rgb(0x467d83),rgb(0x99ad54),i*.45f),q};},false,false,.94f);
 }
 for(int i=0;i<13;i++){
   float x=i*2-12.1f,y=4.33f+2.32f*rnd(i+42);
   for(int j=-2;j<=2;j++)d.ell(PAPER,{x+j*.36f,y-.101f*abs(j),-9.f},{.61f,.436f+.12f*rnd(i+j),.41f},core,{},11);
 }
 for(int i=-10;i<11;i++){
   float x=i*.669f;
   d.box(PAPER,{x,.864f,-2.591f},{.286f,.86f,.097f},rgb(0x9a532c),rz(.029f*bipolar(i+42)));
   d.solid(PAPER,{x,1.72f,-2.59f},{x,2.079f,-2.59f},.302f,rgb(0xba6e33),.011f,4);
   for(int k=0;k<3;k++){
      float z=-2.05f+.378f*k;
      V p{x+.22f*rnd(i*17+k),0,z};
      V leaf{.921f*bipolar(56+i*k),.53f+.986f*rnd(i*12+k),-.28f};
      V c=mix(rgb(0x688832),rgb(0xc4c54b),rnd(i*12+k+324));
      flap(d,p-X*.161f,p+X*.161f,p+leaf,p+leaf+X*.019f,p+leaf*.52f+Z*.282f,c,.008f);
   }
 }
 // Folded sunflowers and a spinning paper mill behind the fence.
 for(int i=0;i<8;i++){
   float x=-4.4f+i*1.38f,y=1.91f+.681f*rnd(412+i);
   V q{x,y,-2.89f};
   d.bar(PAPER,{x,.066f,-3},q,.039f,navy,5);
   for(int k=0;k<11;k++){
     M U=rz(tau*k/11+.22f*i);
     V end=q+U.y*(.351f+.096f*rnd(i+k+27));
     flap(d,q-U.x*.103f,q+U.x*.103f,end,end-U.x*.018f,mix(q,end,.49f)+Z*.085f,k%2?tan:cream,.003f);
   }
   d.ell(PAPER,q+Z*.065f,{.177f,.177f,.092f},rgb(0x713725),{},11);
 }
 {
  V q{3.41f,3.674f,-4.23f};
  d.solid(PAPER,{3.41f,.07f,-4.44f},q,.832f,cream,.541f,8);
  d.solid(PAPER,q,q+Y*.954f,.722f,rose,.024f,7);
  V hub=q+Z*.731f;
  for(int k=0;k<4;k++){
    M W=rz(k*pi*.5f+.26f+d.frame*.015f);
    d.bar(PAPER,hub,hub+W.y*1.61f,.046f,navy,5);
    flap(d,hub+W.y*.382f,hub+W.y*.372f+W.x*.128f,hub+W.y*1.61f,hub+W.y*1.61f+W.x*.401f+Z*.131f,hub+W.y*.91f+W.x*.157f+Z*.144f,core,.008f);
  }
  d.ell(PAPER,hub,gray(.139f),tan,{},10);
 }
 d.box(PAPER,{0,-.086f,0},{10,.085f,8},rgb(0xe5ae59));
 for(int i=0;i<85;i++){
   float x=bipolar(i+78)*7,z=1.95f+2.72f*bipolar(i+173);
   V p{x,.019f+.007f*rnd(i),z};
   M R=ry(6*rnd(i+507));
   flap(d,p,p+R.z*.082f,p+R.x*.592f,p+R.x*.611f+R.z*.073f,p+R.x*.28f+Y*.064f,cream,.003f);
 }
 for(int j:{-1,1}){
   for(int i=-1;i<3;i++){
    d.box(PAPER,{j*5.411f,i*1.631f,-1.45f},{.295f,.824f,.266f},navy);
   }
   for(int i=0;i<14;i++){
     float x=(i*.463f+.06f)*j;
     V stem{x,5.87f,-1.69f},end{x,4.67f+.21f*rnd(i),2.3f};
     flap(d,stem-X*.25f,stem+X*.25f,end-X*.29f,end+X*.29f,mix(stem,end,.5f)+Y*.312f,mix(tan,cream,rnd(i+17)),.013f);
   }
 }
}
void barn(Stage& d){
 float f=d.frame,a=floorf(f*.5f)*2,arc=s(0,140,f),nudge=pulse(5,29,32,54,a);
 float hop=sat((a-74)/42.f),bound=4*hop*(1-hop),settle=bell((a-116)/4.f);
 float surprise=pulse(29,39,114,121,a),look=s(82,115,a);
 V target{-.471f+.851f*arc,2.146f+.646f*bound+.106f*arc,.402f};
 V cam=target+V{-2.861f+6.254f*arc,1.386f-1.011f*arc,10.6f};
 d.view(cam,target,9.116f-.296f*arc+1.11f*bound,target+Z*.286f,29,-.028f+.053f*arc);
 d.sun({-.71f,.74f,.681f},{0,1.8f,0},12);
 d.edge={.734f,.45f,.133f};d.sky=rgb(0x98bcdd);d.ground=rgb(0xf28b52);d.zenith=rgb(0x578faa);d.horizon=rgb(0xffecab);
 d.key={1,.84f,.61f};d.fill=.163f;d.ambient=.347f;d.exposure=1.058f;d.keep=.748f;d.fogColour=rgb(0xffcc87);d.fogStart=1.3f;d.fogEnd=12;d.fogAmount=.471f;d.vignette=.39f;d.bloom=.052f;
 field(d);
 float sx=-2.337f+.414f*nudge+.067f*surprise,sy=2.38f-.433f*nudge+.21f*surprise-.108f*settle;
 M B=ry(.52f+.108f*nudge-.133f*look)*rx(.056f+.21f*nudge-.35f*look)*rz(-.098f+.13f*look-.089f*settle);
 V sow{sx,sy,-.053f};
 animal(d,sow,B,1.426f,max({bell((a-8)/2.f),bell((a-36)/2.f),bell((a-116)/4.f)}),surprise-.6f*settle,1-2*look,.241f*nudge+.141f*settle,false,rgb(0xffab96));
 // A carton folded around a green lining and reinforced with a second strip at the rim.
 for(int j:{-1,1}){
   M K=rx(j*.202f);
   V q{1.581f,.548f,.463f+j*.536f};
   d.box(PAPER,q,{2.442f,.515f,.059f},navy,K);
   d.box(PAPER,q+K.y*.469f,{2.51f,.061f,.084f},tan,K);
   d.box(EDGE,q+K.y*.521f,{2.51f,.014f,.093f},cream,K);
   for(int k=-1;k<=1;k++)d.box(PAPER,q+K.z*.053f*j+X*(2.28f*k),{.071f,.502f,.031f},rgb(0x2c6d6b),K);
   d.box(PAPER,{1.581f+j*2.418f,.542f,.467f},{.064f,.501f,.653f},navy);
 }
 for(int k=0;k<17;k++){
    V q{-.53f+.265f*k,.51f,1.097f};
    d.box(PAPER,q,{.078f,.081f,.008f},k%2?cream:tan,rz(.785f));
 }
 for(int k=0;k<9;k++){
   V p{3.658f,.08f,1.317f};
   float ang=.89f*bipolar(k+1654);
   V q=p+rz(ang)*V{.174f*bipolar(45+k),.41f+.534f*rnd(611+k),.17f+.241f*rnd(431+k)};
   flap(d,p-X*.105f,p+X*.106f,q,q+X*.012f,mix(p,q,.49f)+Z*.149f,k%2?rgb(0x6e9738):rgb(0xb5bd40),.005f);
 }
 float expansion=s(29,67,a);
 V begin{-.761f,1.224f,.526f};
 accordion(d,begin,{.229f+3.417f*expansion,1.241f,.308f},Z*.693f,.412f,14,pink);
 for(int i=0;i<4;i++){
  float t=sat((a-28-i*12)/27.f),open=s(0,.76f,t),pop=sin(pi*t),rest=bell((a-57-i*12)/4.f);
  float x=3.334f-1.18f*i;
  x=mix(-.40f,x,s(24+i*2,49+i*6,a));
  float y=.682f+open*1.162f+pop*(i==0?.867f:.729f)-rest*.096f+.062f*open*sinf(a*.123f+i*1.87f);
  float z=.502f+.237f*open+.112f*pop;
  float r=.208f+.352f*open;
  M K=ry(-.216f+.29f*sin(a*.067f+i*2))*rz(.17f*sin(a*.093f+i*3)+.21f*pop);
  if(i==3){
    V goal=sow+B*V{.11f,.319f,1.171f}*1.426f;
    V pos=mix(V{x,y,z},goal,hop)+Y*(1.84f*bound-.116f*settle);
    x=pos.x;y=pos.y;z=pos.z;
    K=rz(hop*tau+.167f*look-.19f*settle)*ry(-.384f+.37f*hop);
    r*=1-.182f*hop;
  }
  V q{x,y,z};
  {
    V b{i==3?-.206f:x,.901f,.551f};
    accordion(d,b,{b.x,max(1.006f,mix(y-.292f,1.018f,i==3?s(76,85,a):0.f)),i==3?.735f:z},X*.581f,.31f,8,peony);
  }
  float blink=bell((a-64-i*12)/2.72f);
  if(i==3)blink=max(blink,settle);
  animal(d,q,K,r,blink,pop-rest*.42f,-1,.241f*pop+.081f*sin(a*.26f+i),true,i%2?rgb(0xffc5a6):rgb(0xff9481));
 }
}
}
