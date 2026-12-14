#pragma once
namespace lobby{
const V onyx=C(0x161327),oil=C(0x193442),jade=C(0x147370),wood=C(0x4d1527),burnt=C(0x67212a),claret=C(0xa83237),silk=C(0xdd8873),gold=C(0xe3a34e),brass=C(0x9e582c),light=C(0xfdcd74),ivory=C(0xf8eae0),plum=C(0x31142c),star=V(434,313,195);
float door(float t){return 1.31f*S(.009f,.147f,t)*S(.898f,.571f,t);}
float wagon(float t){return -.168f+2.48f*(t-.646f)-3.22f*sq(pos(.629f-t))+5.85f*sq(pos(t-.806f));}
void panel(Salon& s,V p,float w,float h,V c,float bevel=.023f){
 Local o(s,pose(p));s.box({},{w,h,.086},c);
 for(float d:{-1.f,1.f}){
    s.box({w*.48f*d,0,.054f},{bevel,h*.971f,.028f},brass,BRASS);
    s.box({0,h*.483f*d,.054f},{w*.971f,bevel,.028f},gold,BRASS);
 }
}
void glasslamp(Salon& s,V p){
 Local o(s,pose(p));
 s.box({0,0,-.062},{.189,.786,.081},onyx,METAL);
 s.lathe({},{{.02,-.398},{.051,-.311},{.046,-.247},{.091,-.208},{.122,.187},{.124,.24},{.061,.27},{.041,.34},{.011,.398}},star,LAMP,18);
 for(float d:{-1.f,1.f}){
    s.hoop({0,.225f*d,0},.105f+.017f*d,.017f,gold,BRASS,Y,20,5);
    s.ell({0,.36f*d,0},{.045,.089,.045},gold,BRASS,12);
 }
 for(int i=-2;i<=2;i++){
    float a=i*.57f;
    s.stick({.097f*sn(a),-.227f,.097f*cs(a)},{.124f*sn(a),.235f,.124f*cs(a)},.007f,brass,BRASS,6);
 }
}
void foyer(Salon& s,float t){
 s.grid(24,32,EDIT5,[&](float u,float v){float x=(u-.5f)*16,z=(v-.82f)*18;return Point({x,0,z},plum,x,z);});
 // A row of nested windows recedes beyond the pivot.
 for(int j=0;j<7;j++){
    Local bay(s,pose({0,0,-1.53f-1.71f*j}));
    for(float d:{-1.f,1.f}){
       s.box({d*1.501f,1.91f,-.85f},{.175,3.85,1.8},j%2?wood:oil,WALL);
       s.box({d*1.317f,1.722f,0},{.195,3.494,.258},burnt);
       s.box({d*1.227f,1.722f,.125f},{.04,3.512,.047},gold,BRASS);
       for(float y:{.14f,.24f,.92f,2.78f,3.018f})s.box({d*1.309f,y,0},{.28,.054,.31},brass,BRASS);
       glasslamp(s,{d*1.164f,1.914f,.157f});
       s.box({d*.971f,.014f,-.88f},{.037,.011,1.72},brass,BRASS);
    }
    s.box({0,3.228,0},{2.696,.794,.244},plum,WALL);
    s.box({0,2.844,.12},{2.49,.062,.08},gold,BRASS);
    s.box({0,.007f,-.847f},{1.86,.008,1.71},claret,CLOTH);
    for(int i=-1;i<=1;i++){
       s.ell({.21f*i,2.679f+.105f*abs(i),-.19f},{.12,.152,.122},star,LAMP,14);
       s.hoop({.21f*i,2.71f+.105f*abs(i),-.19f},.125,.016,gold,BRASS,Y,16,6);
    }
 }
 s.box({0,1.71,-13.74},{4,3.49,.052},C(0xb58363),LAMP);
 for(int i=-2;i<=2;i++)s.box({.473f*i,1.64,-13.642},{.117,3.7,.11},wood,WALL);
 for(float h:{.733f,1.711f,2.744f})s.box({0,h,-13.642f},{4,.11,.11},wood,WALL);
 for(float d:{-1.f,1.f}){
    Local border(s,pose({1.362f*d,0,-.431f}));
    s.box({2*d,1.925f,-.155f},{4,3.914,.261},wood);
    for(int i=0;i<4;i++){
       V origin={(.532f+.897f*i)*d,1.68f,0};
       panel(s,origin,.82,2.96,oil);
       panel(s,origin+Z*.064f,.714f,2.818f,plum,.012f);
       for(int k=-2;k<=2;k++)s.box(origin+V(.092f*k,0,.126f),{.015,.94f+.373f*(2-abs(k)),.024},brass,BRASS);
       glasslamp(s,origin+Z*.203f);
       for(float f:{-1.f,1.f}){
          for(int k=0;k<3;k++){
             Local rose(s,pose(origin+V(0,f*(.792f+.131f*k),.124),0,0,pi*.25f));
             s.box({},{.172,.172,.052},k%2?gold:brass,BRASS);
             s.box({0,0,.032},{.124,.124,.032},jade,METAL);
          }
       }
    }
    for(float u:{.03f,.103f,.167f})s.box({d*u,1.761f,.122f},{.051f,3.627f,.123f},u>.09?brass:gold,BRASS);
    for(float h:{.06f,.18f,.94f,2.809f,3.046f})s.box({2*d,h,.057f},{4,.055,.132},gold,BRASS);
 }
 // Paired service doors withdraw, taking the brass shelf out from under the stack.
 for(float d:{-1.f,1.f}){
    Local leaf(s,pose({1.361f*d,0,-.324f},-d*door(t)));
    panel(s,{-d*.676f,1.534f,0},1.345,3.088,oil,.035f);
    panel(s,{-d*.682f,1.724f,.068f},1.101,2.433,jade,.016f);
    panel(s,{-d*.682f,.281f,.073f},1.081,.312,brass,.014f);
    for(int j=-4;j<=4;j++)s.box({-d*.681f+.071f*j,1.729f,.128f},{.014,2.182f-.14f*abs(j),.021f},C(0x2a9186));
    V p(-d*.679f,2.131f,.148);
    s.rod(p-Z*.016f,p+Z*.026f,.384f,oil,GLASS,48);
    s.hoop(p,.391,.043,gold,BRASS,Z,48);
    s.hoop(p+Z*.027f,.346,.012,light,BRASS,Z,40);
    for(int j=0;j<12;j++)s.ell(p+V(.391f*sn(j*tau/12),.391f*cs(j*tau/12),.041f),{.017,.017,.011},brass,BRASS,8);
    V knob(-d*1.107f,1.18f,.139f);
    s.rod(knob,knob+Z*.17f,.037,gold,BRASS);
    s.ell(knob+Z*.195f,{.11,.11,.079},gold,BRASS,24);
    s.hoop(knob+Z*.028f,.153,.014,brass,BRASS,Z);
    if(d<0){
       Local shelf(s,pose({0,1.837f,.122f},0,1.534f*S(.182f,.342f,t)));
       Local offset(s,pose({0,-1.837f,-.122f}));
       s.box({.682,1.837,.457},{.821,.041,.724},brass,BRASS);
       s.box({.682,1.849,.815},{.837,.037,.014},gold,BRASS);
       for(float x:{.333f,1.023f})s.beam({x,1.554,.124},{x,1.814,.717},.032,.042,gold,BRASS,X);
    }
 }
}
void trolley(Salon& s,float t){
 float x=wagon(t);Local cart(s,pose({x,0,.171f}));
 for(float side:{-1.f,1.f}){
   for(float w:{-1.f,1.f}){
      V p(1.014f*w,.121f,.273f*side);
      s.rod(p-Z*.041f,p+Z*.041f,.116f,onyx,RUBBER,20);
      s.rod(p-Z*.052f,p+Z*.052f,.091f,brass,BRASS,20);
      s.hoop(p+Z*.054f,.074f,.006f,gold,BRASS,Z,18,5);
      for(int i=0;i<5;i++)s.ell(p+roll(X*.053f,i*tau/5-x/.116f)+Z*.052f,{.016,.016,.009},oil,METAL,9);
      s.box(p+V(0,.276,.0),{.059,.37,.049},brass,BRASS);
      s.ell(p+Y*.533f,{.055,.063,.055},light,BRASS,14);
   }
   s.box({0,.347f,.316f*side},{2.301,.088,.033},gold,BRASS);
   s.box({0,.521f,.324f*side},{2.313,.039,.037},light,BRASS);
   s.box({0,.489f,.293f*side},{2.331,.142,.073},wood);
   s.rod({-1.142f,.58f,.124f*side},{1.142f,.58f,.124f*side},.021f,gold,BRASS,10);
   for(int j=0;j<=8;j++){
      float a=(j-4)*.246f;
      V q(a,.55f,.175f*side);
      s.rod(q,q+V(.021f,.258f,0),.018f,gold,BRASS,10);
      s.ell(q+V(.021f,.258f,0),{.022,.031,.022},light,BRASS,10);
   }
 }
 s.box({0,.386,0},{2.222,.069,.59},oil,METAL);
 s.box({0,.502,0},{2.297,.082,.66},oil,METAL);
 for(int i=-8;i<=8;i++){
   Local q(s,pose({i*.124f,.472,.34},0,0,.25f*pi));
   s.box({},{.071,.071,.027},gold,BRASS);
   s.box({0,0,.017},{.043,.043,.016},oil,METAL);
 }
 for(float d:{-1.f,1.f}){
    V p(-1.061f,.608f,d*.289f);
    s.rod(p,p+V(-.177,.46,0),.022,gold,BRASS,10);
    s.ell(p+V(-.177,.46,0),{.043,.058,.04},gold,BRASS,12);
 }
 s.rod({-1.238,1.068,-.293},{-1.238,1.068,.293},.025f,brass,BRASS);
 s.rod({-1.238,1.068,-.188},{-1.238,1.068,.188},.036f,plum,METAL);
}
void china(Salon& s,int index){
 // Doubling the rim leaves a channel for the gilding. The turned foot shares the same glaze.
 s.grid(94,46,EDIT1,[&](float u,float v){
    V p=profile({{.0001,-.004},{.064,-.004},{.094,-.006},{.102,-.018},{.109,-.021},{.118,-.018},{.122,-.006},{.154,.001},{.189,.015},
       {.207,.028},{.246,.035},{.263,.038},{.265,.043},{.258,.049},{.239,.046},{.203,.04},{.182,.027},{.151,.017},{.111,.013},{.063,.012},{.0001,.012}},v);
    float r=p.x+.0042f*S(.194,.25,p.x)*cs(u*tau*14);
    V c=index%3==2?C(0x187283):index%3==1?C(0x324c94):C(0x102758);
    return Point({sn(tau*u)*r,p.y,cs(tau*u)*r},c,u,p.x/.265f);
 },true);
 s.hoop({0,-.018f,0},.109,.002,brass,BRASS,Y,56,5);
}
float gate(float t,float k,float width=.021f){
 float u=lin(k-width*.5f,k+width*.5f,t);
 return width*(u*u*u-.5f*sq(sq(u)))+pos(t-k-width*.5f);
}
void tumble(Salon& s,int i,float t){
 float id=i/7.f,release=.041f+.058f*id;
 float D=.079f+.014f*id,entry=release+D*(.744f-.449f*id),resume=.596f+.121f*id;
 float land=release+D+(resume-entry)*.992f;
 float age=t-release;
 if(!s.control)age-=.992f*(gate(t,entry)-gate(t,resume));
 float u=sat(age/D),lock=S(.822f,1.f,u),soft=S(.092f,.93f,u);
 float xTarget=wagon(land)+(.861f-.246f*i);
 float dx=.861f-.246f*i;
 float swing=.027f*sn(69*pos(t-land))*expf(-44*pos(t-land));
 V p=mix(V(-.681f,1.879f+.04f*i,.171f),V(xTarget,.829,.171),u);
 p.y=1.879f+.04f*i+(.829f-1.887f-.068f*i)*u*u;
 p.z+=(.198f-.131f*id)*sn(u*pi);
 p.x+=(.311f-.293f*id)*sn(u*pi);
 
 if(!s.control){
   p.x=mix(p.x,wagon(t)+dx,lock);
   p.y+=swing;
 }
 float tilt=1.62f*soft+.26f*sn(pi*u),yaw=.443f+.11f*sn(i*1.724f)+.861f*lock;
 tilt=mix(tilt,pi*.5f+.052f+swing*-.94f,lock);
 yaw=mix(yaw,1.387f,lock);
 float spin=3.2f*u+.314f*i;
 if(s.control&&age>D){
   float a=S(0,.119,t-release-D);
   p.x+=a*(.348f+.281f*sn(1.314f*i));
   p.z+=a*(.884f+.262f*cs(i*2.889f));
   p.y=mix(.829f,.024f+.065f*(i%2),a)+.081f*abs(sn(a*pi*3))*sn(a*pi);
   tilt*=1-a;
 }
 Local dish(s,pose(p,-yaw,tilt));
 Local rot(s,pose({},spin));
 china(s,i);
}
V porcelain(Salon& s,Surface a,Light l){
    float r=abs(a.v),b=tau*a.u;
    V ink=a.c,glaze=C(0xf3f5ef);
    float paint=0,leaf=0;
    auto line=[&](float at,float width){return S(width+.008f,width-.003f,abs(r-at));};
    leaf=line(.979f,.019f)+line(.791f,.009f)+line(.66f,.008f);
    paint=line(.911f,.045f)+line(.739f,.017f);
    if(a.v>0){
       float wave=sn(14*b),petal=cs(7*b+.34f*sn(14*b));
       paint+=line(.853f+.041f*wave,.009f)+line(.334f+.157f*petal,.024f);
       paint+=S(.055f,.01f,abs(r-(.291f+.137f*petal)));
       paint+=S(.216f,.181f,r)*(1-.47f*sq(cs(6*b)));
       leaf+=line(.876f+.023f*wave,.007f)+line(.171f,.011f)+S(.084f,.071f,r);
       paint+=S(.078f,.052f,sqrt(sq(r-.571f)+sq(.315f*sn(7*b))))+line(.613f,.007f);
       leaf+=line(.401f+.143f*petal,.006f);
    }
    a.c=mix(glaze,ink,sat(paint));a.mat=CHINA;
    if(leaf>.21f){a.c=mix(a.c,light,sat(leaf));a.mat=BRASS;}
    V c=s.shade(a,l);
    float k=luma(c);
    if(k>192)c*=(193.f+42.f*(1-expf(-(k-192)/52.f)))/k;
    c+=V(17,21,24)*g(l.ref.y,.36,.29f)+V(36,21,9)*l.rim;
    return c*V(.946,.964,1.014);
}
}
void exposeSupper(Salon& s){
 using namespace lobby;
 float t=s.t,down=S(.663f,.861f,t);
 V aim(-.566f+.628f*S(.005f,.27f,t)+.532f*S(.73f,1.031f,t),2.026f-.517f*S(0,.177,t)-.756f*down,.165f);
 V eye=aim+V(.803f-2.67f*S(.036f,.86f,t),.291f+.384f*cs(t*5.93f),2.831f+.925f*S(.0f,.166f,t)-1.161f*down);
 s.cam=View(s.W,s.H,eye,aim,1.026f);
 s.lamp({0,1.27f,.14f},{-.612f,1,.682f},6,1450);
 s.key={.754,.656,.532};s.sky={.113,.11,.12};s.fill={.513,.478,.51};s.glance={.26,.191,.16};
 s.grain=2.05;s.vignette=.166;s.iris=3.17;s.focus=len(eye-aim);s.glow=.236;s.threshold=169;
 foyer(s,t);trolley(s,t);
 for(int i=7;i>=0;i--)tumble(s,i,t);
 s.expose([&](Surface a,Light l,float d){
    V c=s.shade(a,l);
    if(a.mat==EDIT1)c=porcelain(s,a,l);
    else if(a.mat==EDIT5){
       float u=(a.u+a.v)*1.28f,v=(a.v-a.u)*1.28f;
       int i=int(floorf(u)),j=int(floorf(v));
       V tile=(i+j)%2?C(0x5a323e):C(0x20192c);
       tile*=.938f+.158f*ridge(6*a.u,6*a.v);
       c=tile*(.613f+.48f*l.sh);
       c+=V(43,28,21)*(S(.012f,.001f,triwave(u))+S(.012f,.001f,triwave(v)));
       V p=a.p+l.ref*pos((a.p.z+.24f)/max(.001f,-l.ref.z));
       c+=V(135,77,49)*g(abs(p.x),1.931f,.117f)*g(p.y,1.726f,.551f);
       V q=a.p+l.ref*(.48f/max(.01f,l.ref.y));float on=S(1.2f,1.06f,abs(q.x-wagon(t)));
       c+=V(84,56,22)*g(q.z,.49f,.052f)*on;
       c*=1-.54f*g(a.p.z,.171f,.41f)*S(1.419f,1.013f,abs(a.p.x-wagon(t)));
    }
    if(a.mat==METAL||a.mat==BRASS)c+=V(89,57,26)*(g(l.ref.x,.55f,.116f)+g(l.ref.x,-.82f,.13f));
    if(a.mat==GLASS)c+=V(25,39,45)*g(l.ref.y,.25f,.14f);
    float fill=S(2.4,8,d);
    if(a.mat!=EDIT1&&a.mat!=LAMP)c*=1-.319f*fill;
    return mix(c,C(0xcf7964),S(4.47f,15.f,d)*.48f);
 },[&](V){return C(0x391722);});
 s.finish();
}

void supper(Salon& s){
 float t=s.t,k=window(.029f,.06f,.116f,.15f,t)+window(.58f,.614f,.778f,.802f,t);
 if(s.control)k=window(.029f,.06f,.278f,.329f,t);
 if(k<.025f){exposeSupper(s);return;}
 float h=k*.058f/143;
 s.t=t-h;exposeSupper(s);auto first=std::move(s.color);
 s.verts.clear();s.tri.clear();s.t=t;exposeSupper(s);
 for(int i=0;i<s.w*s.h;i++)first[i]=.244f*first[i]+.512f*s.color[i];
 s.verts.clear();s.tri.clear();s.t=t+h;exposeSupper(s);
 for(int i=0;i<s.w*s.h;i++)s.color[i]=first[i]+.244f*s.color[i];
}
