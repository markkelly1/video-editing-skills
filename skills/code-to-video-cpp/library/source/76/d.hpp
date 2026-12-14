#include "vault.hpp"
struct FilmD final: Stage{
 using Stage::Stage;
 enum { SKIN=100,SINGLET,STRIPE,STUD,SOLE,LOCKS,EYELINE,WRAP,GRAPHITE,GRIP,CROSS,BOX,LANE,ROSTRUM,TRUSS,SEAT,FLAG,SKY };
 Vault v;
 V ink=rgb(0x19152d),black=rgb(0x0e0f1c),suit=rgb(0x30255f),purple=rgb(0x48367d),brick=rgb(0x922f42),coral=rgb(0xfe4734),orange=rgb(0xff8b2e),silver=rgb(0xd4dfed),bone=rgb(0xffedd9),yellow=rgb(0xffdb05),skin=rgb(0x9f4937);
 M basis(V up,V front)const{
   V y=norm(up),z=norm(cross(front,y));
   if(len2(z)<.5f)z=norm(cross(Z,y));
   return{cross(y,z),y,z};
 }
 void rod(){
   // The angular taper is deliberately indexed by arc station. The lacquer
   // highlights and every circumferential mark follow the released rod.
   grid(GRAPHITE,23,190,[&](float u,float w){
      float s=w*v.L,a=tau*u;
      V t=v.tanPole(s),n=Z*cosf(a)+cross(Z,t)*sinf(a);
      float r=mix(.036f,.028f,w);
      return Vertex{v.pole(s)+n*r,ink,{s,a,w},n};
   },true);
   for(int j:{0,1}){
     V g=v.grip[j];
     float l=j?v.bottom:v.top;
     V tangent=v.tanPole(l);
     disc(GRIP,g,tangent,.035f,.096f,ink,.003f,19);
     for(int k:{-1,1})disc(WRAP,g+tangent*(.09f*k),tangent,.036f,.007f,coral,.003f,17);
   }
   for(int j:{0,1}){
      float s=j?v.L-.016f:.024f;
      disc(GRIP,v.pole(s),v.tanPole(s),.042f,.042f,j?coral:ink,.012f,19);
   }
 }
 void torso(){
    // Profile keys run from the seated seam, through the iliac crest,
    // waist, ribs, clavicle and the neck binding.
    const array<V,12> sections={V{.038f,.044f,-.029f},V{.108f,.161f,-.028f},V{.112f,.177f,-.019f},V{.098f,.147f,-.007f},V{.081f,.124f,-.006f},V{.083f,.129f,.001f},V{.095f,.143f,.011f},V{.112f,.159f,.017f},V{.111f,.173f,.012f},V{.097f,.181f,0},V{.072f,.174f,0},V{.054f,.071f,.003f}};
    auto surface=[&](float u,float w,float allowance=0.f){
      V b=cat(sections,w);
      float x=cosf(u),z=sinf(u);
      float ribs=.003f*gauss(w,.43f,.134f)*sinf(117*w+5*z);
      V p=mix(v.H,v.S,-.129f+1.256f*w);
      return p+v.body*V{b.z+(b.x+allowance+ribs)*spow(x,.929f),0,(b.y+allowance+ribs)*spow(z,.937f)};
    };
    grid(SINGLET,47,61,[&](float u,float w){
      float a=tau*u;
      return Vertex{surface(a,w),mix(suit,ink,.7f*s(.43f,.27f,w)),{a,w,0}};
    },true);
    for(float j:{-1,1})for(int band=0;band<3;band++){
      grid(STRIPE,5,32,[&](float u,float w){
        float t=mix(.122f,.975f,w);
        float a=pi*.5f+.343f*sinf(t*4.28f-.18f)+.157f*band+u*(band==0?.133f:.042f);
        return Vertex{surface(a*j,t,.0017f),band==0?coral:band==1?orange:bone,{u,w,0}};
      });
    }
    for(float w:{.241f,.264f,.947f}){
      tube(STRIPE,56,7,[&](float u){return surface(tau*u,w,.0008f);},w<.25f?ink:w>.9f?coral:orange,w<.25?.0069f:.0039f);
    }
    V neck0=v.S+v.body.y*.013f,neck1=v.head-v.cranium.y*.034f;
    loft(SKIN,21,22,[&](float u){
      float r=.057f+.021f*sq(1-u)+.007f*s(.76f,1,u);
      return Vertex{mix(neck0,neck1,u),skin,{r*.89f,r,0}};
    },v.F);
 }
 void features(){
   auto head=[&](V p){return v.head+v.cranium*p;};
   const array<V,10> face={V{.017f,.021f,.056f},V{.054f,.048f,.034f},V{.073f,.064f,.014f},V{.09f,.078f,.005f},V{.096f,.079f,.001f},V{.101f,.078f,-.003f},V{.101f,.082f,-.008f},V{.09f,.074f,-.015f},V{.071f,.056f,-.017f},V{.002f,.002f,-.019f}};
   grid(SKIN,41,31,[&](float u,float w){
     float a=tau*u,x=cosf(a),z=sinf(a);
     V c=cat(face,w);
     float nose=.026f*gauss(z,0,.156f)*gauss(w,.323f,.084f)*pos(x);
     float lip=.006f*gauss(w,.201f,.044f)*pow4(pos(x));
     float cheek=.006f*gauss(w,.337f,.086f)*pow4(sinf(2*a));
     V p={c.z+x*c.x+nose+lip+cheek,-.106f+.244f*w,z*c.y};
     return Vertex{head(p),skin,{a,w,0}};
   },true);
   for(float j:{-1,1}){
      ell(SKIN,head({-.034f,-.017f,j*.077f}),{.017f,.023f,.011f},skin,v.cranium,13);
      ell(METAL,head({-.032f,-.032f,j*.087f}),gray(.006f),yellow,v.cranium,9);
      tube(EYELINE,8,6,[&](float u){return head(V{.096f-.017f*u,.006f+.009f*u,j*(.014f+.036f*u)});},ink,.0046f,.0037f);
      tube(EYELINE,8,6,[&](float u){return head(V{.095f-.014f*u,-.006f+.005f*u,j*(.013f+.034f*u)});},ink,.0021f,.003f);
   }
   tube(EYELINE,9,6,[&](float u){return head({.094f-.004f*sq(2*u-1),-.053f+.002f*sinf(u*pi),.036f*(u-.5f)});},brick,.003f);
   ell(LOCKS,head({-.038f,.052f,0}),{.091f,.102f,.091f},black,v.cranium,25,.054f);
   for(int k=0;k<19;k++){
     float a=tau*k/19;
     tube(LOCKS,17,7,[&](float u){
       return head(bez(V{.013f+.074f*cosf(a),.044f+.009f*sinf(a*6),.082f*sinf(a)},V{-.021f+.084f*cosf(a),.176f,.103f*sinf(a)},V{-.136f,.081f,0},u));
     },k%4?ink:black,.012f,.009f);
   }
   for(int i=0;i<3;i++)tube(WRAP,41,6,[&](float u){
      float a=u*tau;return head({-.014f+.114f*cosf(a),.029f+.008f*i+.013f*cosf(a),.089f*sinf(a)});
   },i==1?orange:coral,.0054f);
   V tie=head({-.116f,.095f,0});
   ell(WRAP,tie,gray(.047f),coral,v.cranium,17);
   // Braids have a short delay in each change of direction.
   for(int i=0;i<15;i++){
     float a=tau*i/15,l=.228f+.095f*rnd(i+713);
     V shift=v.cranium*V{0,.035f*cosf(a),.031f*sinf(a)};
     float drag=.31f*s(68,96,frame);
     V tip=tie+norm(-v.cranium.x*(1-drag)+V{-.47f,-.49f+.62f*s(97,112,frame),.134f*sinf(i)}+v.cranium.y*(.182f*cosf(i+frame*.158f)))*l;
     V p1=tie+shift-v.cranium.x*.152f+v.cranium.y*.077f;
     V p2=mix(p1,tip,.498f)+v.cranium.z*(.02f*sinf(a+frame*.118f))-X*(.079f*s(108,138,frame));
     tube(LOCKS,18,7,[&](float u){
       return bez(tie,p1,p2,tip+shift,u)+v.cranium.z*(.006f*sinf(tau*u*2+i));
     },i%4?ink:black,.012f,.0048f);
   }
 }
 // Radius, transverse extent and anterior centre are independent profiles.
 void limb(V p,V q,V front,int type,int side){
    M A=basis(q-p,front);
    float L=len(q-p);
    const array<V,9> sets[]={
      {V{.032f,.041f,0},V{.107f,.087f,-.019f},V{.099f,.084f,-.014f},V{.103f,.083f,.002f},V{.091f,.075f,.009f},V{.078f,.067f,.007f},V{.066f,.065f,.002f},V{.062f,.055f,.003f},V{.027f,.035f,0}},
      {V{.023f,.022f,0},V{.061f,.053f,0},V{.056f,.048f,-.008f},V{.066f,.051f,-.022f},V{.064f,.046f,-.023f},V{.052f,.041f,-.019f},V{.039f,.034f,-.011f},V{.035f,.03f,-.003f},V{.026f,.031f,0}},
      {V{.024f,.042f,0},V{.076f,.074f,-.007f},V{.071f,.065f,.002f},V{.057f,.052f,.009f},V{.061f,.05f,.013f},V{.056f,.044f,.009f},V{.042f,.038f,-.001f},V{.045f,.04f,-.004f},V{.02f,.025f,0}},
      {V{.019f,.024f,0},V{.044f,.041f,0},V{.053f,.043f,.004f},V{.048f,.041f,.004f},V{.039f,.032f,.002f},V{.032f,.027f,.001f},V{.027f,.025f,0},V{.026f,.024f,0},V{.02f,.02f,0}}
    };
    float end=type==0?.31f:type==1?.08f:type==2?.173f:.096f;
    float start=type==0?-.189f:type==1?-.11f:type==2?-.173f:-.113f;
    auto station=[&](float a,float s,float add){
      float u=sat((s-start)/(1.09f-start));
      V rad=cat(sets[type],u);
      float twist=(.17f+.187f*u)*side;
      float tension=.006f*gauss(u,.542f,.271f)*cosf(3*a+twist);
      float x=(rad.x+add+tension)*cosf(a)+rad.z;
      float z=(rad.y+add+tension)*sinf(a);
      return p+A*V{x,s*L,z};
    };
    grid(SKIN,25,37,[&](float u,float w){
      float a=tau*u,s=mix(start,1.071f,w);
      V c=type==0&&s<end?ink:skin;
      return Vertex{station(a,s,0),c,{a,s,float(type+1)}};
    },true);
    if(type==0||type==1||type==3){
      float from=type==0?start:type==1?.831f:.704f;
      float to=type==0?.427f:type==1?1.f:.921f;
      grid(WRAP,31,24,[&](float u,float w){
        float a=tau*u,s=mix(from,to,w);
        V c=type==0?suit:bone;
        if(type==0&&(w>.901f||cosf(a*2+.64f)>.895f))c=coral;
        if(type>0&&((w>.124f&&w<.19f)||(w>.22f&&w<.292f)))c=ink;
        return Vertex{station(a,s,.0038f),c,{a,s,float(type)}};
      },true);
    }
 }
 void shoes(int i){
    M R=v.foot[i];V p=v.ankle[i];
    auto shoe=[&](float t,float a,float add){
      float x=mix(-.074f,.201f,t);
      float w=(.038f+.018f*gauss(t,.729f,.2f))*
         sqrtf(max(.001f,1-pow4(s(.19f,-.035f,t))-pow4(s(.798f,1.013f,t))));
      float height=.119f-.063f*s(.192f,.672f,t)-.026f*s(.858f,1,t);
      float y=-.064f+(.52f+.5f*spow(sinf(a),.627f))*(height+add)+.022f*sq(s(.791f,1,t));
      return p+R*V{x,y,(w+add)*spow(cosf(a),.729f)};
    };
    grid(STUD,23,28,[&](float u,float w){return Vertex{shoe(w,u*tau,0),silver,{u,w,0}};},true);
    grid(SOLE,28,12,[&](float u,float w){
      float a=tau*w;
      V q=shoe(u,cosf(a)>0?0:pi,.002f);
      V L=R.inv(q-p);L.y=-.063f+.009f*sinf(a)+.018f*sq(s(.82f,1,u));L.z*=spow(abs(cosf(a)),.619f);
      return Vertex{p+R*L,coral,{u,w,0}};
    },false,true);
    for(int j=0;j<4;j++){
      tube(WRAP,13,6,[&](float w){return shoe(.289f+.077f*j,w*2.294f+.424f,.003f);},j==0?coral:bone,.0043f);
      for(float side:{-1,1}){
        V at=p+R*V{.076f+.028f*j,-.067f,side*.024f};
        bar(METAL,at,at-R.y*.007f,.005f,ink,7,.001f);
      }
    }
    for(float side:{-1,1})tube(WRAP,16,6,[&](float w){
      float a=.369f+.382f*w;
      return shoe(.07f+.586f*w,side>0?a:pi-a,.002f);
    },ink,.0051f,.0021f);
 }
 void fist(int j){
    V p=v.palm[j],E=norm(p-v.elbow[j]);
    V t=v.tanPole(j?v.bottom:v.top);
    float open=j?s(83,99,frame):s(105,118,frame);
    V side=norm(cross(E,Z));
    if(j)side=-side;
    t=norm(mix(t,side,open)); 
    V d=norm(E-t*dot(E,t)),N=cross(t,d);
    if(len2(d)<.25f)d=norm(cross(t,v.T));
    M Q={d,N,t};
    V center=p-d*(.033f*(1-open));
    ell(WRAP,center,{.037f,.039f,.051f},skin,Q,15);
    for(int k=0;k<4;k++){
       float h=(k-1.5f)*.022f;
       tube(SKIN,13,7,[&](float u){
         float a=u*4.181f+.565f;
         V wrapped=p+Q*V{-.043f*cosf(a),.041f*sinf(a),h};
         V free=p+E*(.012f+.093f*u-.054f*sq(h*11)*u)+t*(h*(1+.43f*u))+N*(.007f*sinf(u*pi));
         return mix(wrapped,free,open);
       },skin,.0127f,.008f);
    }
    tube(SKIN,14,8,[&](float u){
      V bent=center+Q*V{.041f*u,-.026f-.017f*sinf(pi*u),-.041f+.063f*u};
      V straight=center+Q*V{.043f*u,-.013f-.01f*sinf(pi*u),-.031f-.048f*u};
      return mix(bent,straight,open);
    },skin,.017f,.009f);
 }
 void athlete(){
   torso();features();
   for(int j=0;j<2;j++){
     int side=j?-1:1;
     V normal=norm(cross(v.T,v.knee[j]-v.hip[j]));
     limb(v.hip[j],v.knee[j],normal,0,side);
     limb(v.knee[j],v.ankle[j],norm(cross(v.T,v.ankle[j]-v.knee[j])),1,side);
     ell(SKIN,v.knee[j],{.061f,.059f,.054f},skin,v.body,16);
     shoes(j);
     limb(v.clav[j],v.elbow[j],v.F,2,side);
     ell(SKIN,v.clav[j],{.072f,.072f,.071f},skin,v.body,17);
     limb(v.elbow[j],v.palm[j],v.F,3,side);
     ell(SKIN,v.elbow[j],{.044f,.042f,.039f},skin,v.body,14);
     fist(j);
   }
 }
 void field(){
   V crossbar={v.barX,v.barY,0};
   disc(CROSS,crossbar,Z,.024f,3.313f,coral,.003f,19);
   for(int j:{-1,1}){
     V p={v.barX,0,j*3.342f};
     block(BOX,p+Y*2.873f,{.054f,2.891f,.054f},ink,.014f);
     block(STRIPE,p+Y*2.898f+X*.054f,{.006f,2.87f,.031f},bone,.002f);
     block(BOX,p+Y*v.barY,{.079f,.107f,.091f},brick,.01f);
     bar(METAL,p+Y*(v.barY-.034f),p+Y*(v.barY-.034f)-Z*(j*.191f),.012f,silver,9);
     for(int k=0;k<6;k++)disc(STRIPE,crossbar+Z*(j*(2.707f-.276f*k)),Z,.026f,.031f,k%2?bone:ink,.002f,17);
     for(int k=0;k<12;k++)block(STRIPE,p+Y*(5.309f-.078f*k)+Z*.055f,{k%5?.027f:.049f,.007f,.003f},bone,.001f);
   }
   grid(LANE,25,25,[&](float u,float w){
      return Vertex{V{-17+35*u,0,-18+29*w},rgb(0xbc473b),{u,w,0}};
   });
   for(int j=-6;j<=6;j++){
     float z=j*1.22f+.61f;
     block(STRIPE,{-5,.002f,z},{5,.002f,.028f},bone);
   }
   for(int j=0;j<18;j++)block(STRIPE,{-j*.471f,.005f,.516f},{.018f,.003f,j%3?.057f:.116f},j%3?orange:bone);
   block(BOX,{-.262f,.007f,0},{.408f,.014f,.398f},ink,.009f);
   block(BOX,{.126f,.086f,0},{.034f,.102f,.384f},silver,.013f);
   for(int j=-1;j<=1;j++)block(BOX,{2.26f,.304f,j*1.809f},{2.084f,.303f,.892f},purple,.067f,{},3);
   for(int i=-15;i<=16;i++){
     float a=i*.105f;
     M M0=ry(-a);
     V radial=ry(-a)*(-Z);
     for(int j=0;j<9;j++){
       float distance=9.214f+.434f*j;
       V pos=radial*distance+Y*(.474f+.443f*j+.531f*cosf(a*3.18f+.27f));
       V color=mix(ink,brick,.052f+.196f*rnd(i+133*j));
       block(ROSTRUM,pos,{distance*.053f,.259f,.241f},color,.022f,M0,1);
       if(j==3||j==7)block(BRIGHT,pos+M0*V{0,.131f,.245f},{distance*.05f,.031f,.022f},j==3?V{289,83,34}:V{321,227,111},.006f,M0,1);
       for(int k=0;k<5;k++){
         int key=611*(i+17)+71*j+13*k;
         if(rnd(key+1)<.18f)continue;
         float x=distance*(k-2)*.019f;
         V c=mix(brick,orange,rnd(key+13)*.624f);
         block(SEAT,pos+M0*V{x,.302f,.114f},{.081f,.113f,.046f},c,.027f,M0,1);
       }
     }
     float height=4.618f+.531f*cosf(a*3.18f+.27f);
     V roof=radial*13.213f+Y*height;
     block(TRUSS,roof,{.717f,.087f,.961f},ink,.021f,M0,1);
     bar(TRUSS,roof-M0.x*.69f+Y*.061f,roof+M0.x*.69f+Y*.617f,.019f,brick);
     bar(TRUSS,roof+Y*.621f-M0.x*.69f,roof+Y*.621f+M0.x*.69f,.022f,ink);
     if(i%4==0){
       V p=roof-M0.x*.41f;
       bar(TRUSS,p,p+Y*1.646f,.037f,ink);
       grid(FLAG,21,5,[&](float u,float v){
         V q={.731f*u,1.604f-.41f*v+.047f*u*sinf(frame*.077f-4.69f*u),.159f*u*sinf(frame*.119f-7.51f*u+v*1.47f)};
         return Vertex{p+M0*q,i%8?coral:bone,{u,v,0}};
       });
     }
   }
 }
 void setup()override{
   v.pose(frame);
   float x=v.k({{0,-4.192f},{11,-3.249f},{22,-2.346f},{38,-1.967f},{53,-1.018f},{69,-.612f},{84,-.403f},{98,-.167f},{109,.544f},{124,1.196f},{143,2.432f}});
   float y=v.k({{0,1.029f},{17,1.186f},{22,1.224f},{35,1.597f},{45,2.101f},{56,2.287f},{68,2.953f},{79,3.866f},{89,4.695f},{99,5.61f},{104,5.713f},{113,5.754f},{126,5.794f},{143,4.52f}});
   float span=v.k({{0,6.406f},{18,5.86f},{30,6.008f},{45,5.137f},{54,4.691f},{69,3.866f},{82,3.988f},{98,5.157f},{106,4.67f},{114,3.528f},{124,3.53f},{143,4.68f}});
   float yaw=v.k({{0,-.157f},{23,-.096f},{47,.105f},{64,.094f},{79,-.063f},{95,-.211f},{106,-.412f},{114,-.546f},{132,-.656f},{143,-.817f}});
   float elevation=v.k({{0,.64f},{25,.322f},{49,-.473f},{67,-1.651f},{89,-1.431f},{101,-.314f},{113,1.71f},{127,.629f},{143,-.713f}});
   float roll=v.k({{0,.048f},{22,-.032f},{54,.113f},{75,.062f},{93,-.179f},{111,.061f},{128,-.073f},{143,.133f}});
   V target={x,y,.077f};
   V eye=target+ry(yaw)*V{0,elevation,6.839f};
   view(eye,target,span,v.S,16.27f,roll);
   sun({-.721f,.72f,-.54f},v.S,5.64f);
   key={1.123f,.789f,.496f};edge={1.079f,.527f,.316f};sky=rgb(0xd4b2db);ground=rgb(0xb45136);
   ambient=.309f;fill=.123f;grain=1.884f;keep=.824f;vignette=.365f;softness=.041f;bloom=.068f;
   fogColour=rgb(0xff9d72);fogStart=3.241f;fogEnd=18.65f;fogAmount=.421f;
   field();rod();athlete();
 }
 V background(float x,float y)override{
   V r=norm(ray(x,y));
   V far=cam.eye+r*21.f;
   V sun=norm(V{.683f,5.621f,-24}-cam.eye);
   float d=len(r-sun);
   float h=far.y*.057f;
   float wind=far.x*.421f+far.z*.072f;
   float cloud=noise2(wind*.269f,far.y*1.582f)+.596f*noise2(wind*.761f,far.y*3.76f);
   V sky=mix(rgb(0xffdb78),rgb(0xf07c6a),s(.267f,.68f,h));
   sky=mix(sky,rgb(0x6d466f),s(.612f,.94f,h));
   sky+=V{34,21,12}*(s(.451f,.892f,cloud));
   return sky+V{209,186,114}*(gauss(d,0,.269f)*.613f+s(.117f,.115f,d)*1.413f);
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   float rim=pow4(1-sat(dot(e,n)));
   float k=sat(dot(n,lamp)*.701f+.319f);
   if(m==GRAPHITE){
     float x=uv.x;
     float phase=x/.221f+.216f*sinf(x*2.471f);
     float fraction=.388f+.294f*gauss(uv.z,.536f,.213f)+.083f*cosf(uv.z*11.4f);
     float a=s(fraction*.5f+.016f,fraction*.5f-.016f,cyc(phase));
     if(control)a=s(.158f,.061f,cyc(uv.y*9/tau));
     float gloss=pow16(sat(dot(n,norm(e+lamp))));
     return mix(black,V{352,276,5},a)*(.701f+.277f*k+.037f*cosf(uv.x*116))+
      key*(gloss*142+13*rim)+V{21,16,19}*pow8(sat(dot(n,e)));
   }
   if(m==CROSS)return c*(.89f+.421f*k)+V{48,23,11}*rim;
   if(m==STUD||m==METAL){
     V r=reflect(-e,n);
     float glint=s(.022f,.003f,abs(r.y-.117f));
     return c*(.433f+.491f*s(.124f,.253f,r.y)+.876f*glint+.511f*rim)+V{63,45,27}*s(.011f,.28f,-r.y);
   }
   if(m==ROSTRUM||m==TRUSS||m==SEAT||m==FLAG){
     float y=s(0,5.814f,p.y);
     return mix(c*(.719f+.44f*k),rgb(0x9a4756),.278f+.151f*y)+V{18,9,17}*sq(cosf(p.x*.57f));
   }
   if(m==LANE)c=c*(1+.184f*noise(p*27)+.053f*noise(p*82));
   if(m==SKIN||m==SINGLET||m==LOCKS||m==STRIPE||m==WRAP){
     float light=shade(p,n),a=ao(x,y,n,z);
     float k=sat(dot(n,lamp)*.634f+.357f);
     float cut=s(.418f,.483f,k),v=s(.09f,.419f,k);
     float sheen=pow4(sat(dot(n,norm(e+lamp))));
     V base=c*(V{.647f,.582f,.801f}+key*(light*(.501f*cut+.271f*v+.151f*k)));
     V gold=V{234,108,41}*((.223f+.812f*light)*rim*.812f+sheen*light*.492f);
     gold+=V{42,49,96}*(pow4(sat(dot(n,norm(V{.943f,.327f,.274f}))))*.594f);
     if(m==LOCKS)gold=gold*.329f;
     return (base+gold+V{12,8,23})*(.571f+.429f*a);
   }
   return Stage::material(m==BRIGHT?BRIGHT:MATTE,p,n,e,c,uv,x,y,z);
 }
};
