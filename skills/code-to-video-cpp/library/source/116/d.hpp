// Encore for a Hat • oils laid directly on the turning models.
namespace gala{
V lamp=rgb(0xffb14e),gold=rgb(0xe49731),red=rgb(0xbd273c),rose=rgb(0xe9434b),wood=rgb(0x522438),night=rgb(0x201c3c),silk=rgb(0x198c87),bloom=rgb(0x42ada4),claret=rgb(0x8e294f),ice=rgb(0xffe8bf),sable=rgb(0x25112b),ivory=rgb(0xffffe2);
struct Patron{
 V base,skin,coat,hair,head,waist;
 M Q,A;
 float S,glance,lean,blink,gasp,tilt,stand,f;
 int index;
 bool diva;
 Patron(int i,V p,float scale,float f):base(p),S(scale),f(f),index(i),diva(i==0){
   float t=f-2.6f*i;
   stand=diva?(s(6,27,f)-.376f*s(120,143,f)):0;
   lean=diva?.131f*sin(.077f*f):(.372f+.064f*sin(i*3.49f))*(s(54,76,t)-2*s(85,104,t)+s(115,139,t));
   tilt=diva?.041f*sin(.182f*f)+.069f*stand:lean*.83f;
   float start=48+i*7;
   blink=max(pulse(start,start+2,start+3,start+5,f),pulse(120,122,123,126,t));
   glance=diva?-.181f*s(69,89,f)+.727f*s(124,141,f):.631f*s(52,65,t)-1.247f*s(83,96,t)+.554f*s(119,132,t);
   gasp=diva?.186f*sin(f*.115f)+.617f*s(126,143,f):pulse(55,80,112,135,t);
   skin=diva?rgb(0xffaa79):array<V,5>{rgb(0xef915e),rgb(0xac4d34),rgb(0xf29c66),rgb(0xf8ac81),rgb(0xd4694b)}[i%5];
   hair=diva?rgb(0x622339):array<V,5>{night,sable,rgb(0xffcb90),rgb(0x643431),rgb(0xd2662c)}[i%5];
   coat=diva?red:array<V,5>{claret,silk,night,rose,wood}[i%5];
   V root=base+Y*(stand*.71f);
   A=ry(pi+.031f*i)*rz(lean);
   waist=root+A.y*(.211f*S);
   head=root+A*V{.069f*lean,.817f+.021f*sinf(.084f*t),0}*S;
   Q=ry(pi-.499f*glance+.076f*p.x)*rz(tilt)*rx(.114f+.027f*sinf(f*.14f)-.123f*stand);
 }
 V P(V q)const{return head+Q*(q*S);}
};
void plumage(Stage&d,Patron&b){
 auto P=[&](V q){return b.P(q);};
 V lilac=rgb(0x54336c);
 d.grid(VELVET,70,15,[&](float u,float v){
   float a=tau*u;
   V p={.938f*v*cos(a),.277f+.101f*sq(v)*sin(a*2+.27f)+.061f*pow4(v),.697f*v*sin(a)};
   return Vertex{P(p),v>.89f?gold:lilac,p};
 },true);
 d.grid(VELVET,45,11,[&](float u,float v){
   float a=tau*u;
   V p={.489f*powf(1-v,.36f)*cosf(a),.293f+.359f*v,.412f*powf(1-v,.36f)*sinf(a)};
   return Vertex{P(p),v<.29f?red:lilac,p};
 },true);
 for(int i=0;i<7;i++){
   float theta=(i-3)*.198f+.141f+.094f*sin(.108f*b.f+i);
   float a=i*2.44f,depth=.038f*i-.21f;
   float L=.952f+.24f*sin(8*i+.51f);
   V anchor{.217f,.33f,depth};
   auto point=[&](float t,float width){
    float x=L*t*theta*1.71f+.167f*t*t+.061f*sin(.167f*b.f+i-4*t)*t*t;
    float y=L*t*(.978f-abs(theta)*.351f)-.218f*sq(t);
    float z=.102f*sin(t*pi+i)+.207f*t*t;
    return anchor+V{x+width,y-width*.516f*theta,z+.46f*width*sin(a+t)};
   };
   V c=i%2?silk:bloom;
   // Separate cut barbs around a loaded shaft, with a golden eye in the vane.
   for(int side:{-1,1})for(int j=0;j<31;j++){
    float t=.11f+.845f*j/31;
    float w=side*(.071f+.129f*sin(pi*t))*s(.98f,.751f,t);
    d.grid(LEAF,4,2,[&](float u,float v){
      float t2=t+.05f*v+.12f*u*(1-.55f*t);
      V q=point(t2,u*w*(1+.103f*noise2(i*38+j,t)));
      V tone=mix(c,lilac,s(.721f,.965f,u));
      if(j>18&&j<26&&u<.701f)tone=u<.39f?night:gold;
      return Vertex{P(q),tone,V{t2,u*.21f,float(i)}};
    });
   }
   d.tube(GOLD,21,6,[&](float t){return P(point(t,0));},gold,.014f,.002f);
 }
 for(int j=0;j<8;j++){
   M R=rz(j*tau/8);
   d.ell(VELVET,P({.23f,.348f,.404f})+b.Q*R.x*.116f,{.106f,.067f,.042f},rose,b.Q*R,12);
 }
 d.ell(GOLD,P({.23f,.348f,.442f}),gray(.081f),gold,b.Q,16);
}
void face(Stage&d,Patron&b){
 float S=b.S;
 int id=b.index;
 auto P=[&](V q){return b.P(q);};
 auto ell=[&](int m,V p,V r,V c,M B={},int n=18){d.ell(m,P(p),r*S,c,b.Q*B,n);};
 bool male=id%2;
 float width=(male?.316f:.286f)+.024f*sin(id*2.74f);
 // The cheek plane, brow and chin are sculpted into a single continuous shell.
 d.grid(HIDE,51,37,[&](float u,float v){
   float a=(u-.5f)*tau,y=2*v-1;
   float r=sqrtf(max(.0001f,1-y*y))*(1-.245f*sq(min(y,0.f)));
   V p={width*sinf(a)*r,.412f*y,.288f*cosf(a)*r+.061f*sq(min(y,0.f))};
   float cheek=bell((abs(p.x)-.161f)*13)*bell((p.y+.078f)*13)*s(.11f,.197f,p.z);
   p.z+=.044f*cheek;
   V c=mix(b.skin,rose,.58f*cheek);
   return Vertex{P(p),c,p};
 },true);
 ell(HIDE,{0,-.049f,.292f},{male?.081f:.059f,.116f,male?.11f:.074f},mix(b.skin,rose,.24f),rx(-.298f));
 for(float sign:{-1.f,1.f}){
   ell(HIDE,{sign*width*.994f,-.024f,.012f},{.059f,.112f,.069f},b.skin,rz(sign*.141f),14);
   if(!male)ell(GOLD,{sign*.281f,-.154f,.047f},{.043f,.063f,.041f},gold);
   float blink=max(.03f,1-b.blink);
   V p={.116f*sign,.037f,.249f};
   M E=ry(.341f*sign);
   ell(MATTE,p,{.079f,.077f*blink,.057f},ivory,E);
   V eye=p+E*V{.041f*b.glance,.009f-.022f*b.gasp,.039f};
   ell(IRIS,eye,{.041f,.052f*blink,.023f},sable,E);
   ell(BRIGHT,eye+E*V{-.013f,.022f*blink,.021f},gray(.012f*blink),ivory*1.23f,E,9);
   d.tube(HAIR,14,7,[&](float t){return P(p+E*V{(t-.5f)*.178f,.073f*blink*sin(pi*t)-.003f,.027f+.019f*sin(pi*t)});},sable,.011f*S,.006f*S);
   float arch=.124f+.047f*b.gasp;
   d.path(HAIR,P({.043f*sign,arch,.273f}),P({.077f*sign,arch+.061f,.264f}),P({.176f*sign,arch+.078f,.19f}),P({.208f*sign,arch-.011f,.163f}),.023f*S,.006f*S,b.hair,14,8);
   if(id==1||id==4){
    d.ring(GOLD,P(p+E.z*.091f),b.Q*E,.097f*S,.009f*S,gold,26,6);
    d.bar(GOLD,P({.206f*sign,.049f,.281f}),P({.287f*sign,.061f,0}),.009f*S,gold,7);
   }
   if(male){
     d.loft(HAIR,16,9,[&](float t){
       V p={.011f*sign+.194f*t*sign,-.138f-.051f*sinf(t*pi)+.058f*sq(t),.331f-.145f*t*t};
       float r=(.039f+.017f*sin(t*pi))*(1-pow4(t))*S;
       return Vertex{P(p),b.hair,gray(r)};
     });
   }
 }
 if(id==1||id==4)d.bar(GOLD,P({-.043f,.054f,.346f}),P({.043f,.054f,.346f}),.009f*S,gold,6);
 float a=.019f+max(0.f,b.gasp)*.042f;
 ell(MATTE,{0,-.191f,.258f},{.064f,a,.028f},wood);
 d.path(HIDE,P({-.083f,-.171f,.243f}),P({-.041f,-.213f-a,.282f}),P({.052f,-.218f-a,.272f}),P({.079f,-.163f,.247f}),.021f*S,.009f*S,male?b.skin:red);
 ell(HAIR,{0,.143f,-.103f},{.351f,.353f,.272f},b.hair);
 for(int i=0;i<14;i++){
   float a=tau*i/14;
   float bang=male?.079f*pow4(sat(cos(a))):.016f*sin(i*5.f);
   V p={(width-.052f)*sin(a),.24f+.071f*cos(a)+.011f*sin(i*3.f)+bang,.227f*cos(a)};
   ell(HAIR,p,{.102f,.111f+.062f*(i%2),.11f},b.hair,rz(.44f*sin(a)+.294f*cos(id*4.f)),13);
 }
 if(b.diva){
   ell(HAIR,{0,-.102f,-.291f},{.268f,.229f,.199f},b.hair);
   plumage(d,b);
 }
}
void patron(Stage&d,Patron b){
 float S=b.S;
 auto A=[&](V q){return b.waist+b.A*q*S;};
 d.grid(VELVET,34,17,[&](float u,float v){
  float a=tau*u;
  float r=keys<float>({.292f,.324f,.39f,.44f,.462f,.287f,.129f},v);
  V p={r*cosf(a),-.623f+v, .64f*r*sinf(a)};
  V c=abs(p.x)<.317f*v*v&&sinf(a)>.4f?ice:b.coat;
  return Vertex{A(p),c,p};
 },true);
 for(float side:{-1.f,1.f}){
   d.ell(VELVET,A({.393f*side,-.08f,.046f}),V{.149f,.347f,.164f}*S,b.coat,b.A*rz(side*.193f),16);
   d.ell(CLOTH,A({.086f*side,.226f,.224f}),V{.121f,.071f,.057f}*S,b.diva?ice:red,b.A*rz(side*.291f));
 }
 d.ell(GOLD,A({0,.218f,.264f}),gray(.052f*S),gold,b.A,14);
 d.bar(HIDE,b.waist,b.head,.139f*S,b.skin,23);
 // A lap between the velvet sides, boots under it and a creased programme in the gloves.
 bool skirt=b.index%2==0;
 if(!b.diva){
   if(skirt)d.grid(VELVET,31,27,[&](float u,float v){
      float a=u*tau;
      float radius=.363f+.043f*v+.027f*sin(a*9);
      V p={radius*cosf(a),-.269f-.488f*v, .739f*(.5f+.5f*sinf(a))-.114f+.086f*v};
      p.y+=.126f*(1-v)*sinf(a)+.039f*sq(sin(7*a))*v;
      return Vertex{b.base+ry(pi)*p*S,v>.9f?wood:b.coat*.77f,p};},true);
   for(float side:{-1.f,1.f}){
     V joint=b.base+V{side*.164f,-.222f,-.558f}*S;
     V ankle=joint+V{.019f*side,-.401f,-.107f}*S;
     d.bar(CLOTH,b.base+V{side*.164f,-.246f,0}*S,joint,.148f*S,skirt?b.coat*.82f:night,17);
     d.ell(CLOTH,joint,V{.146f,.146f,.141f}*S,skirt?b.coat*.82f:night,{},13);
     d.bar(CLOTH,joint,ankle,.132f*S,night,14,.074f*S);
     d.ell(HAIR,ankle+V{0,-.034f,-.078f}*S,V{.106f,.072f,.191f}*S,sable,ry(.18f*side),14);
   }
 }else{
   d.grid(VELVET,44,31,[&](float u,float v){
     float a=tau*u,r=.258f+.103f*v+.041f*v*sin(12*a+v);
     V p={r*cosf(a),-.061f-v*(b.waist.y-.12f),r*sinf(a)-.094f*v};
     return Vertex{b.waist+p,v>.897f?wood:red,p};},true);
 }
 float lift=b.diva?.188f+.086f*sinf(.142f*b.f):-.107f+.061f*sin(b.index+.027f*b.f);
 V crease=A({0,lift-.107f,.398f});
 M paper=b.A*rx(.692f);
 for(float side:{-1.f,1.f}){
   V e=A({.39f*side,-.221f,.119f}),hand=crease+paper*V{side*.176f,.005f,.019f}*S;
   d.bar(VELVET,e,hand,.093f*S,b.coat,16,.054f*S);
   d.ell(VELVET,e,V{.112f,.102f,.103f}*S,b.coat,b.A,14);
   d.ell(CLOTH,hand,V{.057f,.042f,.061f}*S,ice,paper);
   M page=paper*ry(.146f*side);
   d.box(CLOTH,crease+page.x*(.084f*side*S),V{.084f,.121f,.006f}*S,ivory,page);
   d.box(CLOTH,crease+page*V{.084f*side,.063f,.007f}*S,V{.053f,.018f,.003f}*S,claret,page);
   for(int i=0;i<4;i++)d.bar(GOLD,crease+page*V{.036f*side,.022f-i*.027f,.008f}*S,crease+page*V{.131f*side,.022f-i*.027f,.008f}*S,.003f*S,wood,4);
   for(int i=0;i<4;i++)d.ell(CLOTH,hand+paper*V{-.042f*side,.043f-i*.019f,.024f}*S,V{.042f,.012f,.019f}*S,ice,page,9);
 }
 face(d,b);
}
void seat(Stage&d,V p,float S){
 V c=p+Z*(.391f*S);
 d.ell(VELVET,c,V{.636f,.679f,.241f}*S,claret,{},21);
 d.ring(GOLD,c,{},.634f*S,.043f*S,gold,36,7);
 d.box(WOOD,c-Y*(.512f*S),V{.603f,.394f,.123f}*S,wood);
 d.ell(VELVET,p-Y*(.322f*S),V{.562f,.198f,.59f}*S,red,{},17);
 for(int side:{-1,1}){
   V q=p+V{.588f*side,-.119f,.046f}*S;
   V foot=q-Y*(.611f*S);
   d.bar(WOOD,q,foot,.067f*S,wood,8,.096f*S);
   d.bar(GOLD,q+Z*.387f*S,q-Z*.427f*S,.073f*S,gold,8);
   d.ell(VELVET,q,V{.096f,.086f,.428f}*S,claret,{},13);
   d.ell(GOLD,q-Z*.439f*S,gray(.091f*S),gold,{},12);
 }
}
void orchestra(Stage&d){
 for(int j=0;j<4;j++){
   int n=j==0?5:j==1?4:3;
   float r=j==0?1:j==1?1.81f:j==2?3.28f:4.84f;
   float z=j==0?0:j==1?3.01f:j==2?6.31f:11.211f;
   for(int i=0;i<n;i++){
     float x=(i-.5f*(n-1))*1.323f*r;
     if(j==0&&i>0)continue;
     int id=j*5+i+1;
     V p={x,.412f+.241f*j,z};
     seat(d,p,r);
     patron(d,Patron(id,p,r,d.frame+2.6f*id-4.37f*(j-1)-i*2.18f));
   }
 }
 V front={0,.416f,0};
 seat(d,front,1);
 patron(d,Patron(0,front,1,d.frame));
}
void house(Stage&d,float f){
 d.grid(VELVET,39,47,[&](float u,float v){
   float z=32*v-11;
   float riser=.071f+.596f*s(.51f,1.691f,z)+.794f*s(3.653f,4.113f,z)+.906f*s(7.33f,7.81f,z);
   V p={u*23-11.5f,-riser,z};
   return Vertex{p,mix(rgb(0x841f37),wood,.271f+.229f*cosf(p.x*3.87f)*sin(p.z*5.693f)),p};});
 d.grid(VELVET,123,21,[&](float u,float v){
   V p={(u-.5f)*30,18*v,16.8f+.359f*sin(u*167)+.27f*sin(v*8)};
   return Vertex{p,claret*.57f,p};
 });
 for(int j=0;j<5;j++){
   float r=1.717f+j*1.91f;
   d.ring(GOLD,{0,3.993f,15.973f},{},r,.089f,gold*.81f,57,7);
   for(int i=0;i<21;i++){
     float a=tau*i/21+j;
     d.ell(BRIGHT,{r*cos(a),r*sin(a)+3.993f,15.832f},gray(.086f),lamp*1.42f,{},8);
   }
 }
 for(float side:{-1.f,1.f})d.box(GOLD,{1.033f*side,-.064f,-1.73f},{.021f,.016f,2.06f},gold);

 d.box(MATTE,{0,4.882f,-8.376f},{10,7,.145f},night);
 d.grid(WOOD,38,9,[&](float u,float v){
   V p={u*18-9,.761f,-8.624f+v*5.379f};
   return Vertex{p,wood,p};});
 d.grid(WOOD,37,4,[&](float u,float v){
   V p={u*18-9,.761f*v,-3.251f};
   return Vertex{p,v>.78f?gold:claret,p};});
 for(int i=0;i<23;i++)d.ell(BRIGHT,{-4.18f+i*.376f,.773f,-3.311f},gray(.081f),lamp*1.41f,{},8);
 for(int j=-1;j<=1;j+=2){
   float side=j;
   for(int i=0;i<5;i++){
    float x=side*(2.24f+i*.169f);
    d.bar(GOLD,{x,.34f,-4.371f},{x,4.67f,-4.371f},.118f,i%2?lamp:gold);
   }
   d.grid(VELVET,87,34,[&](float u,float v){
    V p={side*(.353f+1.451f*sin(pi*v)+u*3.1f),5.131f*v,.33f*sin(u*36.12f+2*v)-5.126f};
    return Vertex{p,red,p};});
   for(int i=-3;i<6;i++){
    V p={side*5.902f,0,i*2.217f};
    d.box(CLOTH,p+Y*3.713f,{.203f,4.133f,1.109f},wood);
    for(int row=0;row<3;row++){
      V q=p+V{-.324f*side,1.276f+2.17f*row,0};
      d.box(VELVET,q,{.257f,.53f,1.071f},claret);
      d.box(GOLD,q+Y*.542f,{.267f,.054f,1.113f},gold);
      d.bar(GOLD,q+Z*.98f,q+Z*.98f+Y*2.3f,.101f,gold,8);
      d.ell(BRIGHT,q+Y*1.263f,gray(.111f),lamp*1.73f,{},9);
      for(int i=0;i<4;i++){
        d.ring(GOLD,q-X*.25f*side+Z*(.519f*i-.786f),ry(pi*.5f),.194f,.037f,gold,16,6);
      }
    }
   }
 }
 for(int i=0;i<3;i++)d.ring(GOLD,{0,1.146f,-4.494f},{},3.291f+.111f*i,.076f,gold,57,7);
 for(int i=0;i<21;i++){
  float a=(.217f+.566f*i/20)*pi;
  d.ell(BRIGHT,{cosf(a)*3.321f,1.146f+sinf(a)*3.331f,-4.351f},gray(.084f),lamp*1.52f,{},9);
 }
 // A singer with a broad taffeta skirt bows into the rising brim.
 float bow=s(5,29,f)-.9f*s(33,52,f);
 V hip={0,1.598f,-5.713f};M B=rx(.819f*bow);
 d.grid(VELVET,55,23,[&](float u,float v){
  float a=tau*u,r=.136f+.624f*powf(1-v,.481f)+.046f*sin(a*13)*(1-v);
  V p=hip+V{r*cos(a),-.831f+.903f*v,r*sin(a)};
  return Vertex{p,v<.086f?ivory:bloom*1.28f,p};},true);
 d.ell(CLOTH,hip+B*Y*.307f,{.22f,.356f,.191f},ivory,B);
 V h=hip+B*Y*.814f;
 d.ell(HIDE,h,{.153f,.193f,.148f},rgb(0xffb878),B);
 d.ell(HAIR,h+B*V{0,.083f,-.049f},{.184f,.211f,.159f},gold,B);
 d.ell(MATTE,h+B*V{0,-.072f,.129f},{.038f,.049f-.024f*bow,.014f},wood,B);
 d.ell(HAIR,h+B*V{0,.259f,-.096f},{.107f,.122f,.127f},gold,B);
 for(int i=-2;i<=2;i++)d.ell(GOLD,h+B*V{.052f*i,.247f-.009f*i*i,.071f},{.024f,.063f-.011f*abs(i),.024f},ice,B*rz(-.187f*i));
 for(float side:{-1.f,1.f}){
   V a=hip+B*V{.176f*side,.479f,0},e=a+V{side*.311f,-.061f-.143f*bow,.082f};
   V b=e+V{side*(.304f-.312f*bow),.209f+.047f*sin(.271f*f+side)-.511f*bow,.056f};
   d.bar(CLOTH,a,e,.086f,ice,10,.061f);
   d.ell(CLOTH,e,gray(.063f),ice);
   d.bar(CLOTH,e,b,.059f,ice,8,.041f);
   d.ell(HIDE,b,{.082f,.057f,.045f},rgb(0xffb878),rz(.131f*side));
   for(int i=0;i<4;i++)d.bar(HIDE,b+V{.012f*side,.007f*i,0},b+V{.12f*side,.092f-i*.027f,0},.014f,rgb(0xffbc85),7,.009f);
   d.ell(MATTE,h+B*V{.057f*side,0,.131f},gray(.018f),sable);
 }
}
struct Mark{float stroke,body,scratch;};
Mark load(V uv,int m){
 // Lay slightly curved fans of overlapping bristles along each modelling patch.
 float k=m==HIDE?22.f:m==HAIR?16.f:m==GOLD?13.f:11.f;
 float x=(uv.x+.361f*uv.z)*k;
 float y=(uv.y-.407f*uv.z)*k;
 if(m==HAIR||m==VELVET)swap(x,y);
 y+=.21f*sin(2*x+1.62f*uv.z)+.183f*x;
 float tooth=noise2(x*6.93f,y*14.51f);
 float sx=x+noise2(x*.49f,y*.72f)*.357f;
 float sy=y+noise2(y*.61f,x*.321f)*.382f;
 float stroke=0,amount=0,drag=0;
 for(int j=-1;j<=1;j++){
   int b=int(floorf(sy))+j;
   float t=sx*.477f+rnd(b*17111+61);
   int n=int(floorf(t));
   uint32_t id=n*5917+b*39337;
   float u=frac(t)-.5f;
   float v=sy-b-.5f-.143f*bipolar(id+3)+u*(.612f*bipolar(id+7));
   float r=(3.361f*sq(u)+1.391f*sq(v));
   float bristle=noise2(.691f*sx+u*3.17f,v*14+b*9);
   float weight=s(1.07f,.611f,r+.211f*bristle+.164f*tooth);
   stroke=mix(stroke,bipolar(id+5),weight);
   amount=mix(amount,rnd(id+9),weight);
   drag=mix(drag,bristle,weight);
 }
 return {stroke,amount,.68f*drag+.32f*tooth};
}
}
V dSky(Stage&d,float x,float y){return gala::night;}
V dShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float N=dot(d.lamp,n),sh=N>.05f?d.shade(p,n):0;
 float occ=z<d.focus+1.34f?d.ao(x,y,n,z):1;
 V foot=norm(V{.113f,-.32f,-1});
 float warm=sat(dot(n,foot)+.22f);
 float spec=pow16(sat(dot(n,norm(d.lamp+eye))));
 float rim=pow4(1-sat(dot(n,eye)));
 float key=sat(N)*sh;
 V gold=V{1.12f,.664f,.349f},cool=V{.362f,.416f,.652f};
 float shine=spec*(m==GOLD?.846f:.337f)+rim*.091f;
 V light=V{.298f,.199f,.253f}+cool*(.289f+sat(n.y)*.493f)+gold*(.591f*warm+.953f*key);
 V result=c*sqrt3(light)*occ+V{245,192,126}*shine;
 if(!control&&m!=IRIS){
   gala::Mark brush=gala::load(uv,m);
   float grit=brush.scratch;
   float w=brush.stroke;
   float dither=(w*.172f+.093f*grit);
   float tint=m==HIDE?.43f:(m==IRIS||m==MATTE?.24f:m==HAIR?.71f:.86f);
   V clean=result;
   float hue=brush.body-.5f;
   result=result*(1+dither)+V{34,14,-35}*(w+hue)+V{19,26,21}*grit;
   float loaded=s(.241f,.681f,w+.37f*grit);
   result=mix(result, V{271,211,128},.42f*loaded*sat(.36f*warm+key+1.613f*shine));
   result=mix(result, V{41,21,81},.32f*s(-.44f,-1.f,w-.44f*hue)*(1-key));
   result=mix(clean,result,tint);
 }
 if(m==IRIS)result=mix(c,result,.421f);
 return mix(result,gala::night,s(1.19f,9.141f,z-d.focus)*.37f);
}
void dScene(Stage&d){
 float f=d.frame;
 float stand=s(5,26,f),arc=s(22,83,f),final=s(97,143,f);
 float t=arc*2.942f+.244f*final;
 V eye={.041f+2.684f*sinf(t),3.043f-1.049f*stand+.498f*arc-.683f*final,2.334f*cosf(t)-.638f*arc};
 V target={0,2.488f-.495f*stand+.249f*arc-.147f*final,-2.16f+2.61f*s(2,44,f)+.832f*arc};
 float width=5.57f-2.037f*s(2,44,f)+.491f*pulse(12,24,28,41,f)+3.937f*arc+.562f*final;
 d.view(eye,target,width,{0,2.14f,.091f},2.16f+4.91f*arc,.023f-.056f*arc+.023f*final);
 d.sun({-.723f,.609f,-.916f},{0,1.971f,1.8f},15);
 d.bloom=.083f;d.softness=.163f;d.exposure=1.031f;d.grain=.92f;d.vignette=.542f;d.keep=.981f;
 gala::house(d,f);gala::orchestra(d);
}
void dFinish(Stage&d){}
