#include "atelier.hpp"
const V skin=rgb(0xffc79b),rose=rgb(0xf76c7d),shell=rgb(0xffebe1),ink=rgb(0x351c43),plum=rgb(0x6a3472),
 hair=rgb(0x4d388b),crown=rgb(0x8462d5),coral=rgb(0xe44e41),butter=rgb(0xffc939),leaf=rgb(0x86c929),
 mint=rgb(0x3cbe8a),glove=rgb(0x4265a6),brown=rgb(0x955039),cream=rgb(0xfff1c9),skyblue=rgb(0x79dbdb);
V Stage::background(float x,float y){
 V r=norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal});
 return mix(V{316,242,184},V{248,154,164},s(-.11f,.32f,r.y));
}
V Stage::material(int m,V p,V n,V v,V c,V uv,int x,int y,float z){
 if(m==INK||m==BRIGHT||m==SPECK)return c;
 if(dot(n,v)<0)n=-n;
 float h=dot(n,lamp),e=dot(n,v);
 if(m==IRIS){
   float r=len(V{uv.x,uv.y,0}),a=atan2f(uv.y,uv.x);
   V col=mix(rgb(0x8ce4c1),rgb(0x236694),s(-.786f,.427f,uv.y));
   col=col*(.976f+.053f*sinf(29*a)+.031f*cosf(74*a));
   col=mix(col,ink,s(.819f,.951f,r));
   col=mix(col,rgb(0x21163f),s(.679f,.591f,r));
   V finish=mix(col,shell,s(.979f,1.025f,r));
   finish+=V{511,565,657}*s(.271f,.196f,len(V{uv.x+.281f,uv.y-.464f,0}));
   finish+=V{473,537,661}*s(.152f,.107f,len(V{uv.x-.391f,uv.y+.169f,0}));
   finish+=V{119,129,239}*s(.236f,.064f,abs(uv.y-.188f+.197f*uv.x))*s(.967f,.86f,r);
   return finish;
 }
 if(m==PANE||m==DECOR){
    V q=c*(.856f+.123f*n.y+.067f*noise(p*2.41f));
    return mix(q,rgb(0xffcfbb),.527f*s(.4f,12,z-focus));
 }
 float k=shade(p,n);
 if(m==SET){
    V c=mix(rgb(0x84bd3f),rgb(0xcfe95e),s(-.473f,.996f,noise(p*2.45f)));
    c=mix(c,rgb(0x91b339),.27f*noise(p*17));
    float soil=s(.95f,.846f,len(V{(p.x-.491f)*1.031f,0,(p.z-.161f)*1.85f}));
    c=mix(c,rgb(0xc57845)*(.96f+.067f*noise(p*38)),soil);
    float hole=len(V{p.x-.327f,0,(p.z-.359f)*1.177f})+.033f*noise(p*19);
    c=mix(c,rgb(0x774335),.921f*s(.274f,.214f,hole));
    return c*(.666f+.334f*k)*(.336f+.664f*ao(x,y,n,z));
 }
 float direct=s(-.115f,.026f,h)*s(.284f,.487f,k);
 float lit=s(.288f,.783f,h)*k;
 float rim=s(.217f,.043f,e);
 V low=c*V{.711f,.589f,.739f}+V{13,4,19};
 if(m==SKIN)low=c*V{.891f,.641f,.713f}+V{7,5,9};
 V q=mix(low,c,direct*.72f+lit*.28f);
 if(m==HAIR){
   q+=V{66,44,113}*(.591f*s(.661f,.708f,h)+.493f*s(.091f,.026f,abs(uv.z-.448f-.081f*cosf(uv.x*13))));
   q+=V{112,82,51}*(rim*.63f);
 }
 if(m==GOLD||m==SILK)q+=V{66,47,35}*pow16(sat(dot(n,norm(v+lamp))));
 return (q+V{94,73,48}*(rim*.677f))*(.849f+.151f*ao(x,y,n,z));
}
struct Story{
 float f,air,pull,peel,sit,smile,blink,eyes,tug,impact,sway,lift,zoom;
 Space body,head,root;
 V grip,tip;
};
Story moveGardener(float f){
 Story a{};a.f=f;
 float pull=a.pull=pulse(2,24,27,33,f)*.681f+pulse(32,48,55,61,f);
 float air=a.air=4*sat((f-52)/26)*(1-sat((f-52)/26));
 float sit=a.sit=s(68,81,f);
 float bounce=a.impact=bell((f-81)/3.23f)+.231f*bell((f-91)/2.96f);
 float tug=a.tug=sin(1.81f*f)*pull*.015f;
 float rise=a.peel=s(51,61,f);
 float lift=a.lift=s(91,121,f);
 float smile=a.smile=s(86,108,f);
 float sway=a.sway=.098f*sin(f*.176f)*lift;
 float lean=.346f-.53f*pull-.206f*air-.404f*sit+.142f*lift;
 a.blink=sat(pulse(15,21,26,30,f)+pulse(44,47,54,57,f)+pulse(74,78,83,88,f)+pulse(108,112,126,133,f));
 a.eyes=.027f+.077f*s(53,59,f)-.126f*s(67,77,f)+.138f*lift;
 float h=.437f-.032f*pull+.583f*air-.201f*sit-.047f*bounce;
 V hip={-.446f-.013f*pull-.212f*rise+tug+.164f*lift,h,-.054f};
 a.body={hip,rz(-lean)*ry(.696f-.26f*rise-.131f*lift)};
 float nod=.206f+.124f*pull-.366f*air+.182f*bounce-.337f*lift;
 a.head={a.body(0,.518f,.014f)+V{-.051f-.043f*sit-.018f*lift,.549f-.057f*bounce,.036f},ry(.611f+.149f*pull-.494f*lift)*rx(nod)*rz(.092f+.079f*pull-.213f*lift+sway)};
 V grip=mix(V{.167f-.134f*pull,.311f+.112f*pull,.328f},V{.189f+.256f*lift,.887f+.547f*air-.127f*sit+.528f*lift-.026f*bounce,.412f-.176f*lift},rise);
 grip.x+=tug;
 a.grip=grip;
 float tilt=.364f+.246f*pull+.559f*air+.644f*sit-.596f*lift+.087f*smile;
 a.root={grip,rz(tilt)*ry(-.341f)*rx(-.189f)};
 a.tip=a.root(0,-1.139f,0);
 return a;
}
void sprout(Stage&d,const Story&p){
 Space r=p.root;
 // Dense white turnip, pale lime shoulder and a flexing rootlet.
 float pull=p.pull;
 vector<Sec> root={{-.988f,.021f,.019f},{-.871f,.094f,.097f},{-.749f,.196f,.191f},{-.527f,.284f,.281f},{-.328f,.277f,.261f},{-.201f,.207f,.217f},{-.172f,.077f,.098f}};
 d.grid(PAINT,39,34,[&](float u,float v){
   V q=profile(section(root,v),u*tau);
   return Vertex{r(q),mix(cream,rgb(0xbadc6b),s(.63f,1,v)),q};
 },true);
 d.stroke(PAINT,r(0,-.899f,0),r(.01f,-1.041f,0),r(-.091f,-1.136f,0),p.tip,cream,.043f,.005f,17);
 for(int j:{-1,1}){
    d.ell(INK,r(j*.101f,-.461f,.257f),{.029f,.047f,.021f},ink,r.B,15);
    d.ell(SKIN,r(j*.168f,-.534f,.236f),{.048f,.029f,.021f},rose,r.B,14);
 }
 flourish(d,r(-.054f,-.493f,.286f),r(-.03f,-.544f,.293f),r(.041f,-.545f,.291f),r(.056f,-.493f,.279f),ink,.012f);
 for(int i=-2;i<=2;i++){
   V a=r(.013f*i,-.213f,0),b=r(-.047f*i,.103f,.014f),c=r(i*.129f,.373f,-.059f);
   V end=r(i*.171f+.029f*sinf(p.f*.239f+i),.554f-.081f*i*i-.079f*pull,.028f+.107f*sinf(71*i));
   d.stroke(LEAF,a,b,b,c,leaf,.027f,.018f);
   lobe(d,LEAF,b,c,end+Y*.084f,end,i%2?mint:leaf,.098f,.042f,r.B.z,.691f,.169f,19);
 }
}
void limbs(Stage&d,const Story&p){
 Space A=p.body;
 for(int j:{-1,1}){
   V hip=A(.17f*j,0,0);
   V foot={-.518f+.241f*j,.132f+.478f*p.air+.064f*p.sit,.089f};
   foot=mix(foot,hip+V{j*.163f,-.103f,.378f},p.sit);
   foot+=V{-.167f,.042f*j,.11f}*p.air;
   V knee=knuckle(hip,foot,.26f,.267f,mix(Z+X*(j*.478f),Y+X*(j*.34f),p.sit));
   d.lens(CLOTH,hip+Y*.049f,knee-Y*.046f,.136f,.139f,glove,Z,.247f);
   d.ell(CLOTH,knee,gray(.117f),glove,{},17);
   d.solid(CLOTH,knee,foot,.113f,cream,.103f);
   M boot=ry(.421f+j*.346f-.431f*p.sit)*rx(-1.167f*p.sit-.192f*p.air);
   Space shoe={foot,boot};
   turn(d,SILK,shoe,butter,{{-.107f,.111f,.213f,.076f},{-.057f,.142f,.231f,.083f},{.017f,.138f,.213f,.061f},{.091f,.107f,.108f},{.177f,.123f,.136f}},22,18,.779f);
   turn(d,CLOTH,shoe,coral,{{-.131f,.111f,.216f,.079f},{-.102f,.141f,.231f,.08f},{-.068f,.128f,.226f,.086f}},21,7,.773f);
   d.ell(CLOTH,shoe(0,-.13f,.077f),{.112f,.021f,.217f},brown,boot,21);
 }
 d.ell(CLOTH,A(0,.016f,0),{.289f,.256f,.219f},glove,A.B,24);
 turn(d,CLOTH,A,glove,{{-.091f,.171f,.162f},{.026f,.294f,.217f},{.172f,.269f,.188f},{.331f,.273f,.19f},{.416f,.218f,.174f},{.501f,.113f,.1f}},31,27);
 for(int j:{-1,1}){
    d.ell(GOLD,A(.122f*j,.243f,.173f),{.037f,.041f,.017f},butter,A.B,15);
    d.solid(CLOTH,A(.127f*j,.233f,.163f),A(.18f*j,.448f,.103f),.047f,coral,-1,12);
    V q=A(.217f*j,.364f,0);
    V end=p.grip+V{.073f*j,.042f*j,-.082f*j};
    float wave=j<0?s(78,105,p.f):0;
    end=mix(end,q+V{-.516f+.052f*sinf((p.f-113)*.271f),-.153f+.341f*p.lift+.093f*sinf((p.f-115)*.271f),.191f},wave);
    end+=Y*(-.284f*bell((p.f-91)/6.03f)*float(j<0));
    V elbow=knuckle(q,end,.344f,.346f,-Y+Z*(-.471f*j));
    d.lens(CLOTH,q+Y*.062f,elbow-Y*.033f,.127f,.126f,butter,Z,.179f);
    d.ell(CLOTH,elbow,gray(.118f),butter,{},18);
    d.solid(CLOTH,elbow,end,.111f,butter,.076f,17);
    d.solid(SILK,mix(elbow,end,.549f),mix(elbow,end,.74f),.109f,coral,.114f,16);
    d.ell(CLOTH,end,{.139f,.102f,.123f},shell,p.root.B,21);
    d.ell(CLOTH,end+V{.014f,.076f,.083f},{.063f,.071f,.056f},cream,p.root.B,14);
 }
}
void head(Stage&d,const Story&p){
 Space H=p.head;
 auto shape=[&](float a,float b){
   float r=sqrtf(max(.0001f,1-b*b));
   return V{.689f*r*sinf(a)*(.977f+.116f*b),.632f*b,.639f*r*cosf(a)+.174f*sq(sat(-b))};
 };
 auto front=[&](float x,float y,float z=0.f){
   float b=y/.632f,sine=clamp(x/shape(pi*.5f,b).x,-.9999f,.9999f);
   return H(shape(asinf(sine),b)+Z*z);};
 d.grid(SKIN,76,55,[&](float u,float v){
    V q=shape(u*tau,v*2-1);
    float blush=bell((abs(q.x)-.383f)/.144f)*bell((q.y+.249f)/.082f);
    return Vertex{H(q),mix(skin,rose,.669f*blush),q};},true);
 for(int j:{-1,1}){
    float o=max(.008f,1-p.blink);
    auto eye=[&](float u,float v){
       float arc=powf(max(.0001f,1-u*u),.689f);
       float x=j*(.272f+u*.157f);
       float y=-.093f+u*.018f+arc*(.191f*o*v+.077f*(1-o));
       return front(x,y,.014f+.057f*arc*o*(1-v*v));
    };
    if(o>.039f)d.grid(IRIS,29,23,[&](float u,float v){
       float x=u*2-1,y=v*2-1;
       return Vertex{eye(x,y),cream,{1.271f*x*j-.136f+.069f*j,y*o*(1-x*x)-p.eyes,0}};
    });
    d.loft(INK,21,7,[&](float u){
       float w=.021f*powf(max(.0001f,sinf(pi*u)),.271f)*(.63f+.58f*u);
       return Vertex{eye(u*2-1,1)+H.B.z*.009f,ink,{w,w*.67f,0}};},H.B.z);
    if(o>.039f)d.tube(INK,22,6,[&](float u){return eye(2*u-1,-1);},plum,.009f);
    for(int i=0;i<2;i++){
       V q=eye(1-.154f*i,1);
       d.bar(INK,q,q+H.B*V{j*(.061f-.014f*i),.051f+.016f*i,-.018f},.012f,ink,6,.001f);
    }
    V b=front(.126f*j,.149f-.037f*p.pull,.017f);
    V top=front(.292f*j,.227f+.071f*p.pull,.026f),e=front(.387f*j,.131f+.066f*p.pull,.027f);
    flourish(d,b,b+Y*.041f,top,e,plum,.018f);
    for(int k=0;k<3;k++){
       float x=j*(.319f+.049f*k),y=-.273f+.012f*k;
       d.bar(INK,front(x,y,.009f),front(x+.024f,y+.047f,.007f),.0052f,rose);
    }
 }
 float surprise=bell((p.f-64)/9.16f);
 float open=surprise+.954f*p.smile;
 float y=-.321f-.017f*p.smile;
 float w=.076f+.049f*p.smile-.021f*surprise;
 d.grid(INK,25,12,[&](float u,float v){
    float t=u*2-1,s=1-t*t;
    float h=(.052f+.061f*p.smile)*open+.027f*p.pull;
    float r=y-h*s*(1-v)+.041f*s*p.pull-.015f*s+.068f*surprise*s;
    return Vertex{front(t*w,r,.011f),v<.39f?rose:ink,{}};
 });
 d.tube(INK,21,7,[&](float u){float t=u*2-1;return front(t*w,y+(.041f*p.pull-.015f+.068f*surprise)*(1-t*t),.013f);},ink,.009f);
 d.ell(HAIR,H(0,.063f,-.161f),{.749f,.694f,.636f},hair,H.B,41);
 auto lock=[&](V a,V b,V c,V e,float r,V pigment,V n){
    int v=d.verts.size();
    lobe(d,HAIR,a,b,c,e,pigment,r,.084f,n,.528f,-.459f,21);
    for(int u=0;u<22;u++)for(int i=0;i<14;i++)d.verts[v+14*u+i].uv={i/14.f,0,u/21.f};
 };
 for(int i=0;i<10;i++){
    float t=(i-4.5f)/4.56f;
    float x=.634f*t;
    V a=H(.091f-.124f*t,.582f,-.133f);
    V b=H(x,.871f-.169f*t*t,.574f-.131f*t*t);
    V c=H(x+.082f,.362f,.774f-.321f*t*t);
    V e=H(x-.029f+.061f*p.air,.169f+.084f*abs(t)-.061f*sinf(1.83f*i)-.033f*p.impact,.649f-.324f*t*t);
    lock(a,b,c,e,.139f,mix(hair,crown,.214f*rnd(i*71)),H.B.z);
 }
 for(int j:{-1,1}){
   float bob=.126f*p.air-.121f*p.impact+.038f*sinf(.179f*p.f);
   for(int i=0;i<7;i++){
      float t=i/6.f;
      V a=H(j*.33f,.477f,-.219f);
      V b=H(j*.734f,.432f,.297f-.766f*t);
      V c=H(j*(.728f+.036f*i),-.152f,.431f-.918f*t);
      V e=H(j*(.559f+.146f*sin(i*1.85f)),bob-.363f-.209f*rnd(i*314),.28f-.891f*t);
      lock(a,b,c,e,.17f,hair,H.B.x);
   }
   Space bun=H.child({j*.583f,.356f,-.294f});
   d.ell(HAIR,bun(),{.314f,.318f,.287f},hair,bun.B,25);
   d.ring(SILK,bun(0,-.129f,0),bun.B*rx(pi/2),.277f,.042f,coral,26,7);
   if(j<0){
      V q=H(-.573f,.261f,.493f);
      for(int i=0;i<5;i++){
        M b=H.B*ry(-.561f)*rz(tau*i/5);
        d.ell(PAINT,q+b.y*.096f,{.057f,.082f,.049f},cream,b,14);
      }
      d.ell(GOLD,q+H.B.z*.039f,gray(.076f),butter,{},15);
   }
 }
 V q=H(0,.658f,.037f);
 d.stroke(LEAF,q,q+Y*.063f,q+Y*.181f,q+Y*.236f,mint,.021f,.013f);
 for(int j:{-1,1})lobe(d,LEAF,q+Y*.18f,q+V{j*.126f,.361f,0},q+V{j*.282f,.349f,.019f},q+V{j*.397f,.251f,.028f},leaf,.083f,.057f,Z);
}
void patch(Stage&d,const Story&p){
 d.box(SET,{0,-.32f,-3.33f},{8,.321f,6.78f},leaf);
 for(int i=-9;i<=9;i++){
    float x=i*.86f;
    d.ell(PANE,{x,0,-4.46f},{1.799f,.849f+1.497f*rnd(i*37),.726f},mix(skyblue,mint,rnd(i*14)),{},27,.034f);
    V q={x,.371f,.15f*sinf(i*1.57f)-2.301f};
    d.box(PANE,q,{.077f,.564f,.061f},cream,rz(.114f*bipolar(i)));
    if(i%2)for(int j=0;j<3;j++){
       V o=q+V{.178f*(j-1),.119f+.271f*rnd(317*j+i),.16f};
       d.bar(PANE,o-Y,o,.016f,mint);
       for(int n=0;n<5;n++)bead(d,PANE,o+wheel(n*tau/5)*.082f,.066f,i%3?rose:cream,8);
       bead(d,PANE,o+Z*.052f,.047f,butter,8);
    }
 }
 for(int j=0;j<2;j++)d.box(PANE,{0,.287f+.365f*j,-2.34f},{8,.043f,.031f},cream);
 for(int i=0;i<117;i++){
    V q={4.79f*bipolar(i*1131),0,1.56f*bipolar(i*47)};
    if(abs(q.x)<1.78f)continue;
    for(int j=-1;j<2;j++)d.ell(PANE,q,{.031f,.063f+.079f*rnd(i*7),.028f},i%2?mint:leaf,rz(.481f*j),8);
 }
 for(int i=0;i<24;i++){
   float a=i*tau/24;
   V q=V{.327f,.003f,.359f}+cycle(a)*(.201f+.069f*rnd(i+413));
   d.ell(WOOD,q,V{.041f,.025f,.061f}*(.731f+.537f*rnd(i+712)),i%3?brown:rgb(0xda8a41),ry(a),9,.127f);
 }
 if(p.f>50){
   float t=(p.f-51)/24;
   for(int i=0;i<43;i++){
      float r=.016f+.037f*rnd(i+643);
      V v=V{bipolar(i*11)*1.713f,1.271f+rnd(i*73)*3.417f,bipolar(317*i)};
      V q=V{.533f,.028f,.221f}+v*t-Y*(4.563f*t*t);
      if(q.y<0)continue;
      d.ell(WOOD,q,gray(r),i%3?brown:rgb(0xe49942),ry(i),7,.357f);
   }
 }
}
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 auto p=moveGardener(fi);
 float travel=s(0,143,frame);
 V target={-.058f-.08f*travel,1.272f+.277f*p.air-.134f*p.sit,0};
 view(target+V{1.038f-.866f*travel,1.229f,7.61f},target,5.828f+.968f*p.air-.373f*p.sit,p.head.p,13.f);
 sun({-.361f,1,.621f},{0,1.161f,0},5.67f);keep=.791f;softness=.097f;aoStrength=.471f;
 grain=1.512f;vignette=.293f;exposure=1.042f;bloom=.027f;
 patch(*this,p);limbs(*this,p);head(*this,p);sprout(*this,p);
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('c',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
