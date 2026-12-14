// The far wall of the substrate is z=0. Each lamella has a distinct time of loss of contact.
struct Slip:Lab{
 enum {hide=11,leg,web,ridge,iris0,iris1,scale,snout,lip,throat,claw,lamp,leaf,water,palm};
 float f,fall,save,slid,look,breath;Basis b;Basis pupils[2];V centres[4];V pads[4][5];float strength[4][5]{};
 Slip(int w,int h,float t):Lab(w,h),f(t*143){
  spans=true;
  save=ease(98,108,f);
  fall=ease(26,99,f)-.39f*ease(103,139,f);
  slid=.196f*ease(81,106,f);
  look=ease(32,88,f)-.967f*ease(104,144,f);
  breath=wave(f*.143f);
  float swing=-.419f*fall+.027f*wave(.185f*f)-.032f+.041f*sinf((f-106)*.31f)*bell((f-106)/9)*save;
  V origin={-.715,.816,-.125};
  b=Basis{origin-Y*slid}.roll(swing).shift(-origin).shift({0,0,-.17f*fall});
  body();feet();garden();
  V target={-.003f-.844f*look+.296f*(ease(85,103,f)-ease(103,137,f)),-.008f*fall+.689f*look-.196f*ease(99,143,f),-.096};
  V eye=target+V(.91f-1.13f*t, .29f-.47f*look,6.29f-4.13f*look);
  cam.look(eye,target,47.4f+2.6f*look,.039f-.108f*fall);
  sun={unit(V(-.44,.88,.71)),{0,0,-.12},5.64f,1360,.0022f};
  width=.058f;stock={cam.focus-.047f,.213f,30,.49f,.27f,.011f,1.01f,.846f,.72f};
  foot=V(.25,.457,.47);bounce=V(.455,.563,.481);sunlight=V(.78,.621,.437);rim=V(.28,.98,.98);
  shoot(*this);
 }
 // Loft an asymmetric belly around the S-shaped backbone.
 template<class Profile>void skin(int m,int n,Profile at,Ink ink){
  struct Node {V p,N;};
  vector<Node> data((m+1)*(n+1));
  for(int i=0;i<=m;i++)for(int j=0;j<=n;j++)data[i*(n+1)+j].p=at(i/float(m),j*tau/n);
  for(int i=0;i<=m;i++)for(int j=0;j<=n;j++){
   int ix=i*(n+1)+j;Node &q=data[ix];
   V x=data[min(m,i+1)*(n+1)+j].p-data[max(0,i-1)*(n+1)+j].p,y=data[i*(n+1)+(j+1)%n].p-data[i*(n+1)+(j+n-1)%n].p;
   q.N=unit(cross(x,y));if(!i||!j)continue;
   auto&a=data[ix-n-2],&d=data[ix-1],&c=data[ix-n-1];
   live.squad(a.p,c.p,q.p,d.p,a.N,c.N,q.N,d.N,ink);
  }
 }
 void body(){
   auto&s=live;
   auto trunk=[&](float t){return b.at(-.875f+1.97f*t,.047f*sinf(t*7.1f+.2f+fall*.62f)-.048f*t,-.282f-.024f*cosf(t*6)-.037f*sinf(f*.088f+t*3));};
   skin(62,56,[&](float t,float a){
    float w=.175f+.144f*bell((t-.471f)/.309f)+.041f*bell((t-.793f)/.094f)+.009f*breath;
    w*=1-.56f*ease(.871f,1.f,t);
    return trunk(t)+b.y*(w*cosf(a))+b.z*(w*.662f*sinf(a));
   },Ink(0x71bf78,hide));
   auto tail=[&](float t){
    float a=t*4.097f+(.26f*fall+.143f*sinf(f*.09f-2*t))*ease(0,.36,t);
    float r=(.485f-.091f*t)*(.98f+.19f*fall);
    return trunk(.833f)+b.x*(.451f*t+1.19f*r*sinf(a)+.256f*sinf(t*pi))+b.y*(r*(cosf(a)-1.f)+.19f*t+.104f*sinf(t*3.8f+f*.064f)*ease(0,.45,t))+b.z*(.042f*sinf(t*6+f*.17f)*t-.076f*t);
   };
   s.wire(91,20,tail,[](float t){return .004f+.176f*powf(1-t,1.27f);},Ink(0x63b773,hide),Z);
   // Muzzle is lifted slightly so the eye remains visible through the underside of the pane.
   Basis head=b.shift({-.974f,.011f,-.281f}).roll(.049f+.103f*fall-.047f*wave(.117f*f)).yaw(.13f).pitch(.36f+.19f*look);
   skin(41,48,[&](float u,float a){
     float x=-.488f+.84f*u;
     float fade=sqrtf(sat(1-sq(2*u-1)));
     float y=(.262f+.132f*ease(.14,.66,u))*fade*cosf(a);
     float z=.221f*fade*sinf(a)*(1+.084f*wave(a*2));
     return head.at(x,y,z);
   },Ink(0x77c976,hide));
   s.ell(head.shift({-.157,.0,.103}),{.31,.238,.109},Ink(0xc9ee9f,throat),32,17);
   for(int side:{-1,1}){
    V axis=unit(head.y*(side*.73f)+head.z*.6f-head.x*.45f);
    V at=head.at(-.108,side*.268,.042);
    Basis q=lookAt(at,axis,head.x);
    s.ell(q,{.164,.175,.119},Ink(0x6fb862,hide),28,19);
    pupils[side>0]=q.shift({0,0,.061});
    s.ell(q.shift({0,0,.061}),{.129,.143,.118},Ink(0xf6bd54,side>0?iris1:iris0),32,24);
    s.torus(at+axis*.092f,q.x,q.y*1.102,.127,.017,Ink(0x4a932f,snout),42,9);
    for(int j=0;j<14;j++){
      V pos=at+axis*.101f+along(j*tau/14,q.x,q.y*1.102f)*.137f;
      s.ball(pos,V(.013f),Ink(0xc2e659,scale),9,5);
    }
    s.spline(head.at(-.467,0,.04),head.at(-.457,side*.196,.061),head.at(-.209,side*.285,.131),head.at(-.007,side*.271,.129),.008f,Ink(0x38513b,lip),22,6);
    s.ell(head.shift({-.422f,side*.102f,.071}),{.029,.024,.011},Ink(0x293f2b,lip),9,7);
    for(int j=0;j<9;j++){
     float v=(j+.5f)/9;
     V pos=bez(head.at(-.455,0,.066),head.at(-.461,side*.191,.072),head.at(-.198,side*.286,.132),head.at(-.041,side*.261,.156),v);
     s.ball(pos,V(.014),Ink(0xe7df7c,scale),9,5);
    }
   }
 }
 void feet(){
   auto&s=live;
   for(int i=0;i<4;i++){
    bool front=i<2;float up=i%2?-1.f:1.f,sign=front?-1.f:1.f;
    float release=i==0?ease(80,109,f)-ease(106,134,f):i==1?ease(52,72,f)-ease(96,104,f):i==2?ease(27,46,f)-ease(98,104,f):ease(4,28,f)-ease(107,128,f);
    float stretch=i==1?ease(85,104,f):i==2?ease(82,102,f):i>1?ease(91+i*6,124+i*4,f):0;
    V elbowBase=b.at(sign*(front?.531f:.64f),.173f*up,-.276f);
    V wrist={sign*(front?.73f:.792f),up*(front?.779f:.731f),-.074f};
    if(i==0)wrist.y-=slid;
    if(i==1)wrist+=V(-.373f,-.084f,0)*stretch+V(-.023f,.022f,0)*wave(f*.4f)*release;
    if(i==3)wrist+=V(.11f,-.281f,0)*stretch;
    if(i==2)wrist+=V(-.666f,-.213f,0)*stretch;
    V lost=elbowBase+b.x*(sign*.17f)+b.y*(up*(.475f+.062f*cosf(f*.253f+i)))+V(.079f*sinf(f*.19f+i),.073f*cosf(f*.23f+i),-.055f-.101f*sinf(f*.122f+i));
    if(i==2)lost+=V(-.578f*stretch,.226f*stretch,.10f*stretch);
    if(i==1)lost+=V(-.328f*stretch,-.111f*stretch,.126f*stretch);
    if(i!=0)wrist=mix(wrist,lost,release);
    else wrist.z-=release*.066f;
    centres[i]=wrist;
    V hinge=mix(wrist,elbowBase,.52f)+b.x*(-sign*(.212f-.07f*release)+(i==2?.46f*stretch:0))+V(0,up*.046f,-.107f-.09f*release);
    auto path=[&](float t){
     if(t<.5f)return bez(elbowBase,elbowBase+b.y*up*.19f,hinge-b.y*up*.071f,hinge,t*2);
     return bez(hinge,hinge+b.y*up*.082f,wrist-b.x*sign*.071f-b.y*up*.06f,wrist,t*2-1);
    };
    s.wire(26,16,path,[](float u){return .052f+.058f*bell((u-.188f)*4)+.036f*bell((u-.689f)*7)+.012f*bell((u-.5f)*14);},Ink(0x57ab6c,leg),Z);
    float r=i==0?2.34f:i==1?3.77f:i==2?1.077f:-.911f;
    r+=.35f*up*release+(i==2?.79f*stretch:0);
    V fan=xy(r),crossFan=xy(r+pi*.5f);
    s.oval(wrist+fan*.073f,fan*.118f,crossFan*.089f,Z*.049f,Ink(0x9ddb75,palm),18,9);
    for(int j=-2;j<=2;j++){
     float a=r+.532f*j,splay=.25f*sinf(f*.108f+i*3+j)*release;
     V finger=xy(a+splay),lat=cross(Z,finger);
     V start=wrist+fan*.071f+crossFan*(j*.034f);
     float L=.258f+.065f*(1-abs(j)*.5f)+.028f*sinf(j*.918f);
     float peel=release;
     if(i==0)peel=(j==2? .0f:ease(66.f+7*(j+2),84.f+7*(j+2),f)-ease(106.f+2*(2-j),124.f+2*(2-j),f));
     auto line=[&](float t){
      V q=start+finger*(t*L)+lat*(.016f*cosf(2*t+j)*t);
      q.z=mix(wrist.z,-.031f,ease(0,.295,t))-.016f*bell((t-.15f)*17)-peel*ease(0,.49,t)*(.057f+.24f*t*t)-max(0.f,-wrist.z-.074f)*t*(i==0?0.f:1.f);
      q-=finger*(peel*t*t*.065f);
      if(i==0&&j==2)q.z-=.014f*ease(.0f,.29f,t)*ease(75.f+23.f*t,77.f+23.f*t,min(f,95.38f))*(1-save);
      return q;
     };
     float wid=.039f+.005f*(1-abs(j)*.5f);
     skin(19,10,[&](float t,float a){
      float w=(.023f+.022f*bell((t-.681f)/.298f))*(1-.81f*ease(.88f,1,t));
      return line(t)+lat*(w*cosf(a))+Z*(.018f*sinf(a));
     },Ink(0xade77c,web));
     for(int k=0;k<12;k++){
       float t=.34f+.053f*k,wide=wid*sqrtf(sat(1-sq((k-5.5f)/6.35f)));
       float peelBack=.0f;
       V pt=line(t)+Z*(.023f-peelBack);
       pads[i][j+2]=line(.715f);strength[i][j+2]+=expf(-max(0.f,-pt.z-.0086f)*399.f)/12;
       s.oval(pt,lat*wide,finger*.0062f,Z*.0086f,Ink(0xe6da69,ridge),12,6);
     }
     s.tube(line(.935f),line(1.046f)+Z*.018f,.012,.001,Ink(0xf6ebb8,claw),8);
    }
   }
 }
 void garden(){
  for(int i=0;i<132;i++){
   float z=-1.1f-randf(i+128)*4.56f,r=.012f+.106f*randf(761+i);
   V p={signedf(11,i)*5.4f,signedf(22,i)*3.36f,z};
   if(i%3)live.oval(p,xy(i)*(.33f+r),xy(i+pi*.5f)*(.039f+r),Z*.033f,Ink(0x12584b,leaf),9,6);
   else live.ball(p,V(r),Ink(i%6?0xffb863:0x52ceaa,lamp),10,6);
  }
  for(int i=0;i<83;i++){
   float r=.008f+.032f*q4(randf(332+i));
   V p={signedf(i,922)*2.85f,signedf(i,7272)*1.77f,-r*.44f};
   if(sq(p.x/1.93f)+sq(p.y/.934f)>1.11f)live.ball(p,V(r,r*1.26f,r*.57f),Ink(0x0c5954,water),11,8);
  }
 }
 V backdrop(V ray)const{
  float a=fb(ray.x*9,ray.y*9);
  return mix(rgb(0x06182a),rgb(0x155f59),sat(.43f+.61f*ray.y+a*.51f));
 }
 V pane(V ray)const{
    if(control)return O;
    V p=cam.b.p+ray*(-cam.b.p.z/ray.z);float l=0;
    for(int i=0;i<4;i++){
     if(abs(p.x-centres[i].x)>.66f||abs(p.y-centres[i].y)>.66f)continue;
     for(int j=0;j<5;j++){
      V d=p-pads[i][j];l+=strength[i][j]*bell(6.9f*rad(d.x,d.y));
     }
    }
    return V(.119f,.894f,.977f)*(.199f*l)+V(.54f,1,.92f)*(.021f*bell((p.x+.268f*p.y+.36f)*7));
 }
 V sky(V ray)const{return backdrop(ray)+pane(ray);}
 V surface(const Pixel&q,const Raster&r)const{
   int m=q.ink.mat;V v=q.p,n=q.n,c=q.ink.color;
   if(m==lamp)return c*(.35f+.73f*sq(q.nv))+pane(q.ray);
   if(m==leaf)return c*(.32f+.41f*q.nv)+pane(q.ray);
   if(m==water)return backdrop(q.ray)+cold*(q4(1-q.nv)*.4f+power(n,unit(V(-.48,.48,1)),32)*.61f);
   V uv=b.inv(v);float x=uv.x+.4f*uv.z,y=uv.y+.48f*uv.z;
   // Staggered scales with fine alveoli, dark seams and scattered orange ocelli.
   if(m==hide||m==leg||m==throat||m==snout||m==palm){
    float factor=m==hide?50.f:64.f;
    float u=x*factor+.23f*noise(9*x,12*y),w=y*factor*1.18f;
    float yy=saw(w),xx=saw(u+.5f*(int(floorf(w+.5f))&1));
    float cell=1-ease(.344f,.525f,rad(xx,yy));
    float grain=noise(x*357,y*311);
    float stain=fb(x*6,y*6)+.31f*noise(x*17,y*17);
    float p=ease(.29f,.57f,stain);
    c=mix(rgb(0x008985),rgb(0xd5f66c),.19f+.63f*sat(n.z)+.24f*stain);
    if(m==leg)c=mix(c,rgb(0x65c66d),.43f);
    if(m==throat)c=mix(c,rgb(0xe5efa7),.58f);
    if(m!=throat){
     c=mix(c,rgb(0x195939),.87f*p);
     c=mix(c,rgb(0xf09736),ease(.48f,.68f,stain));
    }
    c*=.817f+.23f*cell+.073f*grain+.069f*noise(x*87,y*87);
    n=unit(n+V(xx*.27f,yy*.24f,.01f)*cell);
   }
   if(m==iris0||m==iris1){
     Basis eye=pupils[m-iris0];V local=eye.inv(v);
     float u=local.x/.131f+(m==iris1?.21f:-.34f)+.12f*look,w=local.y/.145f+.146f-.057f*cosf(f*.152f);
     float l=rad(u,w),h=atan2f(w,u);
     float fibres=.08f*sinf(h*61)+.135f*cosf(h*31+l*12)+.12f*noise(32*u,42*w);
     V iris=mix(rgb(0xfdd654),rgb(0xa85412),ease(.28f,.99f,l))*(1+fibres);
     float pupil=ease(.108f,.219f,abs(u)+.203f*q4(w));
     c=mix(rgb(0x060f18),iris,pupil*(1-ease(.86f,.984f,l)));
     V ray=reflect(q.ray,q.n);
     c+=V(1.5f)*ease(.058f,.019f,len2(ray-unit(V(-.66,.58,1))))+cold*(.49f*sq(1-q.nv)+.73f*ease(.012f,.002f,len2(ray-unit(V(.33,.3,1)))));
     return c;
   }
   Pixel a=q;a.n=n;a.nd=dot(n,sun.dir);
   V lit=paint(a,c,.17f)+c*(.047f+.142f*(1-q.nv));
   if(control)return lit;
   // Sample the evanescent leak at the first bounce in the pane. An offset
   // second bounce along the internal ray gives the faint coloured fringe.
   V P=cam.b.p+q.ray*(-cam.b.p.z/q.ray.z);
   float gap=max(0.f,-v.z),near=expf(-gap*133.f);
   V bounceR=unit(V(q.ray.x+.707f,q.ray.y+.203f,-.529f));
   V P2=P-bounceR*(.077f/bounceR.z);
   float leak=m==ridge?expf(-gap*399.f):near*.263f;
   float atEdge=wave((P2.x+P2.y*.148f)*2.38f);
   float caustic=.12f*noise(P.x*118,P.y*130)+.14f*wave(P.y*65+P.x*66);
   V env=backdrop(q.ray)*(.44f+.11f*atEdge);
   V cyan=V(.46,1.25,1.34);
   V coated=mix(lit*V(.62,.88,.95),env,.12f+.34f*ease(.07f,.54f,gap));
   coated+=cyan*(.32f*sq(1-a.nv)+.046f*atEdge*near+.082f*wave(9*y+4*x)*sat(-n.y));
   return coated+pane(q.ray)*.63f+mix(cyan,V(1.37,1.121,.45),.43f*atEdge)*(leak*(1.44f+caustic));
 }
};
