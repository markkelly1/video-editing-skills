#pragma once
namespace revenant{
const V night=C(0x0b1420),soil=C(0x9e4c35),wet=C(0xc57751),rust=C(0x622d28),brass=C(0xe7ad53),jade=C(0x158780),coal=C(0x142638),skin=C(0xce7651),glaze=C(0x7bb4ac);
constexpr int columns=11;
constexpr float breaks[]={0,.302f,.514f,.714f,.873f,1};
float stroke(float t){return S(.078f,.436f,t)*S(.993f,.819f,t);}
float spin(float t){
 auto ramp=[](float t,float k,float h){float u=lin(k,k+h,t);return h*u*u*u*(1-u*.5f)+pos(t-k-h);};
 return 2.087f+9.13f*(t-.81f*ramp(t,.231f,.212f)+.69f*ramp(t,.784f,.155f));
}
float radius(float v){
 return profile({{.322,0},{.371,0},{.393,0},{.438,0},{.534,0},{.636,0},{.713,0},{.762,0},{.782,0},{.763,0},
    {.709,0},{.634,0},{.542,0},{.461,0},{.412,0},{.416,0},{.433,0},{.524,0},{.529,0}},v).x;
}
float mend(float t){return 1.149f-.927f*S(.381f,.806f,t);}
float fingerHeight(float t){return .422f+.112f*S(.23f,.62f,t)+.033f*sn(14*t);}
float age(float v,float a,bool control){return control?0.f:S(.279f,.514f,v+.017f*sn(a*5)+.009f*sn(17*a));}
float chip(float v,float a,float t,bool control){
 return age(v,a,control)*S(mend(t)+.048f,mend(t)-.037f,v+.044f*sn(a*3.0f));
}
struct Vessel{
 Salon& s;float t,rotation;
 float squeeze(float angle,float h)const{
   float d=cs(angle-.611f);
   float push=stroke(t)*g(h,fingerHeight(t),.109f);
   return -.089f*push*P16(pos(d))-.019f*push+.012f*stroke(t)*g(h,fingerHeight(t)-.126f,.072f);
 }
 Point at(int i,int j,float u,float v,float depth){
   float f=mix(breaks[j],breaks[j+1],v),raw=tau*(u+i)/columns;
   float a=raw+.038f*sn(5*raw+15*f)+.046f*sn(2*raw-23*f)+.019f*sn(6*raw+83*f)+.011f*sn(3*raw+167*f);
   if(s.control)a=raw;
   float am=age(f,a,s.control),broken=chip(f,a,t,s.control);
   float distortion=.034f*sn(5*a)+.021f*sn(11*a)+.013f*sn(18*a+1.1f)+.007f*sn(37*a-.243f);
   f+=distortion*window(.027f,.299f,.758f,1.f,f)*(s.control?0.f:1.f);
   float along=mix(.013f,.021f,noise(i,j));
   float rift=(1-2*u)*broken*along;
   a+=rift;
   f+=((v<.5f?.007f:-.007f)*S(.5f,.04f,min(v,1-v)))*broken*(1-S(.9f,1.f,f));
   float turn=a+rotation,royal=S(.826f,1.f,f);
   float h=1.64f*f,r=radius(f);
   float slip=sin(277*f+.455f*sn(3*a))*.0038f+.0036f*sn(123*f+a*2);
   r+=(slip+.005f*n2(sn(a)*7+32*f,cs(a)*4)+squeeze(turn,h))*(1-am*.89f);
   r+=.009f*am*sn(f*88)*(.55f+.45f*sn(a*3));
   r+=broken*(.024f*randpm(i,j+54)+royal*(.028f+.054f*noise(i,j)));
   h+=broken*(.017f*randpm(i,j+81)+royal*(.035f*randpm(i,64)+.013f*cs(a*9)+.007f*sn(a*21)));
   float d=min(min(u,1-u),min(v,1-v));
   r-=depth*(.046f+.015f*S(.946f,1,f))+.009f*broken*S(.064f,0,d);
   // Record the distance to a real shard boundary for a narrow metal repair on the same graph.
   float edge=min(min(u,1-u)*.351f,min(j==0?10.f:v,j==4?10.f:1-v)*(breaks[j+1]-breaks[j])*1.64f);
   return Point({sn(turn)*r,h+.016f,cs(turn)*r},{edge,depth,broken},a,f);
 }
 void throwVessel(){
   if(s.control){
      for(int m=0;m<=1;m++)s.grid(242,160,m?EDIT2:EDIT1,[&](float u,float v){
         int j=0;while(j<4&&v>breaks[j+1])j++;
         return at(0,j,u*columns,(v-breaks[j])/(breaks[j+1]-breaks[j]),float(m));
      },true);
      s.grid(242,2,EDIT3,[&](float u,float d){return at(0,4,u*columns,1,d);},true);
   }else for(int i=0;i<columns;i++)for(int j=0;j<5;j++){
      int n=23,k=j==0?51:27;
      s.grid(n,k,EDIT1,[&](float u,float v){return at(i,j,u,v,0);});
      s.grid(n,k,EDIT2,[&](float u,float v){return at(i,j,u,v,1);});
      for(float x:{0.f,1.f}){
         if(j>0&&mend(t)>breaks[j]-.12f)s.grid(2,k,EDIT3,[&](float d,float v){return at(i,j,x,v,d);});
         s.grid(n,3,EDIT3,[&](float u,float d){return at(i,j,u,x,d);});
      }
   }
   s.rod({0,.015,0},{0,.051,0},.329f,soil,EARTH,64);
 }
};
void potter(Salon& s,float t){
 float h=fingerHeight(t),w=stroke(t),pressure=S(.35f,.507f,t)*S(.857f,.786f,t);
 float r=radius(h/1.64f)-.102f*w+.108f;
 V thumb={.573f*r,h,.819f*r};
 V retreat=(1-w)*V(.949f,.063f,.182f)+X*(.252f*S(.865f,1.f,t));
 V a=thumb+retreat,dir=unit(V(-.896f,.201f,.455f));
 V joint=a-dir*.168f-V(0,.022f*pressure,0),heel=joint+V(.236f,-.03f+.068f*pressure,-.142f),base=heel+V(.205f,.031f,-.08f);
 V wrist=V(1.477f,h-.079f,-.162f)+retreat;
 // All four fingers curve around the far side. The thumb remains on the near wall of the pot.
 for(int i=0;i<4;i++){
    float q=.219f-.132f*i+.027f*cs(i*1.8f+6*t);
    V root=retreat+V(1.071f+.03f*i,h+q,-.001f);
    V m=root+V(-.188f+.011f*i,.071f-.016f*i,-.154f+.014f*i);
    V d=m+V(-.184f+.018f*i,.026f-.019f*i,-.108f+.011f*i);
    V end=d+V(-.147f+.016f*i-.026f*sn(2*i+t*14),-.048f-.014f*i,-.116f-.045f*(1-w));
    float k=1-.078f*i;
    s.sweep({root+X*.153f,root,mix(root,m,.5f),m,mix(m,d,.57f),d,mix(d,end,.56f),end,end+unit(end-d)*.041f},
       {{.062f,.069f},{.089f*k,.087f*k},{.077f*k,.079f*k},{.082f*k,.086f*k},{.073f*k,.068f*k},
        {.073f*k,.076f*k},{.067f*k,.064f*k},{.049f*k,.048f*k},{.007f,.008f}},skin,FACE,18,4,Y);
 }
 s.sweep({{wrist+X*1.06f},{wrist+X*.356f},wrist,{wrist+V(-.147,.083,.069)},{wrist+V(-.349,.079,.155)},{wrist+V(-.473,.111,.152)}},
   {{.298,.29},{.247,.247},{.253,.223},{.265,.225},{.27,.222},{.194,.199}},skin,FACE,27,5);
 s.sweep({base+V(.419f,-.027f,-.247f),base+V(.219f,-.018f,-.167f),base,heel,mix(heel,joint,.57f),joint,
           mix(joint,a,.512f),a,a+dir*.086f,a+dir*.128f},
       {{.103,.114},{.164,.188},{.162,.162},{.129,.156},{.101,.124},{.117,.132},
        {.113,.123},{.108,.116f-.014f*pressure},{.075,.084},{.012,.017}},skin,FACE,40,5,unit(V(.545,.21,.75)));
 // Domed nail and lighter edge of the cuticle, all in the thumb's moving frame.
 V z=unit(cross(dir,Y)),y=unit(cross(z,dir));if(z.z<0)z=-z;
 z=unit(z+.47f*y);y=unit(cross(dir,z));
 auto nail=[&](float u,float v){
    float x=2*u-1,b=(2*v-1)*sqrt(pos(1-.81f*P4(x)));
    return a+dir*(.106f*x-.025f)+y*(.076f*b)+z*(.127f-.026f*sq(x)-.027f*sq(b)-.01f*pressure);
 };
 s.grid(24,18,EDIT4,[&](float u,float v){return Point(nail(u,v),skin,u,v);});
 s.rope([&](float u){return nail(.016f,u);},.009f,C(0xae6046),FACE,15,6);
 s.rope([&](float u){return nail(.984f,u);},.006f,C(0xe9af84),FACE,15,6);
 for(float k:{.181f,.214f}){
   s.rope([&](float u){float q=u*1.164f-.57f;return joint+dir*(.165f-k+.021f*sq(q)+.002f*sn(u*17))+z*(.13f*cs(q))+y*(.114f*sn(q));},.0017f,C(0x813722),EARTH,15,4);
 }
}
void studio(Salon& s,float angle){
 // Wheel and rings of expelled slip.
 {
    Local o(s,pose({},angle));
    s.lathe({},{{.014,-.412},{.249,-.318},{.516,-.281},{1.02,-.192},{1.142,-.169},{1.153,-.052},{1.123,-.014},{1.062,-.004},{.77,-.001},{.18,.008},{.01,.011}},
       C(0x693224),EARTH,88,3);
    for(int i=0;i<17;i++){
       float r=.355f+.044f*i+.014f*randpm(i);
       s.rope([&](float u){float a=tau*u;float rad=r+.008f*sn(a*5+i);return V(rad*sn(a),.004f-.016f*r+.008f*cs(2*a+i),rad*cs(a));},
        .009f+.013f*noise(i,19),i%4?soil:wet,EARTH,56,5);
    }
    for(int i=0;i<72;i++){
       float ra=.482f+.579f*noise(i),a=tau*noise(i,4);
       float r=.009f+.029f*noise(i,7);
       s.ell({ra*sn(a),.011f,ra*cs(a)},{r,.71f*r,r},wet,EARTH,8);
    }
 }
 s.box({0,-.57,-1.02},{12,.153,5},night,WALL);
 s.box({0,1.23,-4.61},{14,8,.15},C(0x0b1b26),WALL);
 for(int i=0;i<4;i++){
   float y=-.32f+i*1.02f;
   s.box({0,y,-3.36f},{10,.083,.83},C(0x281b18),WALL);
   for(int j=-6;j<=6;j++){
     float x=j*.766f+.102f*randpm(i,j);
     float h=.371f+.451f*noise(i,j),r=.145f+.172f*noise(i+12,j);
     s.lathe({x,y+.038f,-3.296f},{{.123,0},{.193f,.052f},{r,h*.431f},{r*.804f,h*.77f},{.105f,h*.88f},{.123f,h},{.081f,h}},j%2?C(0x664737):C(0x364241),WALL,16,2);
   }
 }
 for(int i=0;i<10;i++){
   float x=-3.96f+.215f*i;
   s.box({x,1.395,-2.774},{.142,2.931,.132},V(103,178,204),LAMP);
 }
 // Arched kiln in the deep set.
 s.box({2.943,.986,-2.814},{2.17,3.41,.244},C(0x311718),WALL);
 s.grid(32,16,EDIT5,[&](float u,float v){
   float x=(u-.5f)*2;float y=-.492f+v*(1.624f+.81f*sqrt(pos(1-x*x)));
   return Point({2.91f+x*.758f,y,-2.662f},C(0xf3781e),u,v);
 });
 for(int i=0;i<13;i++){
    float a=(i+.5f)*pi/13;
    Local f(s,pose({2.91f+.862f*cs(a),1.133f+.86f*sn(a),-2.6f},0,0,a));
    s.box({},{.194,.189,.119},C(0x682c1d),WALL);
 }
 for(int i=0;i<3;i++)s.box({2.91f,.329f+i*.236f,-2.557f},{1.63,.049,.113},C(0x3d1d18),WALL);
 for(int i=0;i<7;i++)s.box({2.249f+.217f*i,.293f,-2.589f},{.036,1.6,.03},C(0x3d1d18),WALL);
 
}
float craquelure(float u,float v){
 int x=int(floorf(u)),y=int(floorf(v));
 float a=3,b=3;
 for(int i=x-1;i<=x+1;i++)for(int j=y-1;j<=y+1;j++){
    float d=sq(u-i-.5f-.344f*randpm(i,j))+sq(v-j-.5f-.354f*randpm(i+41,j));
    if(d<a){b=a;a=d;}else b=min(d,b);
 }
 return sqrt(b)-sqrt(a);
}
V glazeAt(Salon& s,Surface a,Light l,float t){
 float u=a.u,v=a.v,fire=age(v,u,s.control),crack=a.c.z,edge=a.c.x;
 float slip=n2(27*u,378*v),pool=n2(9*u,46*v);
 V mud=mix(soil,wet,.62f+.134f*slip+.161f*pool);
 mud*=.83f+.032f*sn(v*303+1.51f*sn(3*u))+.082f*sn(109*v+.3f*cs(u*4))+.061f*slip;
 float gold=0;
 V c=glaze;
 if(fire>.004f){
    float n=ridge(13*u,37*v)+.239f*slip;
    c=mix(C(0x055765),C(0x39cdbd),.51f+.44f*n+.22f*sn(9*u+v*11));
    float w=sn(12*u),wave=.683f+.058f*w,flower=abs(v-wave);
    float petal=S(.065f,.052f,flower+.024f*cs(24*u));
    float crest=.598f+.037f*cs(12*u);
    c=mix(c,coal,.856f*petal);
    c=mix(c,mix(C(0x102440),C(0x086779),.44f+.43f*cs(42*u)),window(.781f,.792f,.889f,.891f,v));
    c=mix(c,C(0x113746),S(.919f,.926f,v));
    gold+=S(.006f,.001f,abs(flower-.048f-.015f*cs(24*u)));
    gold+=S(.005f,.001f,abs(v-crest));
    gold+=S(.007f,.003f,abs(v-.773f))+S(.006f,.003f,abs(v-.901f))+S(.007f,.004f,abs(v-.978f));
    gold+=S(.005f,.001f,abs(v-.84f-.031f*sn(21*u)));
    gold+=S(.011f,.004f,abs(v-.94f)+.031f*sq(cs(42*u)));
    gold+=S(.012f,.006f,abs(v-wave)+.035f*sq(cs(12*u)));
    float lines=craquelure(10*u+pool*.054f,27*v+slip*.041f);
    c*=1-.49f*S(.049f,.006f,lines)*(.55f+.45f*crack);
    c*=.96f+.06f*slip+.12f*pool;
    if(a.mat==EDIT2){c*=.432f+.294f*S(.78,1,v);gold*=.34f;}
    float fill=S(.006f,.001f,edge)*(1-crack);
    gold+=fill;
 }
 a.c=mix(mud,mix(c,brass,sat(gold)),fire);
 a.mat=gold>.25f&&fire>.72f?BRASS:MATTE;
 V out=s.shade(a,l);
 float card=g(l.ref.x,-.717f,.124f)*S(-.37f,.13f,l.ref.y)+g(l.ref.x,-.91f,.056f)*S(-.33f,.2f,l.ref.y);
 float wetness=(.531f+.32f*fire)*(1-.495f*crack);
 out+=V(145,193,204)*(card*wetness*(.44f+.56f*l.sh));
 out+=V(123,92,55)*(P64(l.spec)*l.sh*(.74f+.17f*slip)+.48f*g(l.ref.x,.871f,.089f)*g(l.ref.y,.13f,.38f));
 out+=V(65,141,172)*(l.rim*l.ao);
 float wave=g(v+.044f*sn(u*3),mend(t),.052f)*fire;
 out+=V(536,218,37)*wave*(.056f+.95f*S(.013f,.001f,edge));
 out*=1-.56f*g(a.p.y,fingerHeight(t),.131f)*P32(pos(cs(u+spin(t)-.67f)))*stroke(t);
 return out;
}
}
void urn(Salon& s){
 using namespace revenant;
 float t=s.t,a=spin(t),in=window(.054f,.51f,.706f,1.12f,t);
 V aim(.072f+.164f*in,.844f+.077f*in-.128f*S(.54f,.827f,t)+.099f*S(.817f,1,t),.114f+.164f*in);
 V eye=aim+V(-.472f+.942f*t,1.018f+.362f*cs(t*5.46f),3.631f-.684f*in);
 s.cam=View(s.W,s.H,eye,aim,.969f);s.focus=len(aim-eye)-.272f;s.iris=5.66f;
 s.lamp({0,.853f,0},{-.976f,.681f,.616f},3.442f,1664);
 s.key={.61,.837,.921};s.fill={.548,.462,.409};s.sky={.098,.089,.119};s.glance={.13,.15,.17};
 s.glow=.219f;s.grain=2.32;s.threshold=181;s.vignette=.234;
 studio(s,a);Vessel{s,t,a}.throwVessel();potter(s,t);
 s.expose([&](Surface p,Light l,float d){
    if(p.mat==EDIT1||p.mat==EDIT2)return glazeAt(s,p,l,t);
    if(p.mat==EDIT5){
       float q=ridge(p.u*5+sn(t*4),p.v*3-t*13);
       return mix(C(0x591e13),V(342,142,30),S(1.04f,.536f,p.v+.228f*q))+V(83,95,33)*S(.29f,.74f,q+.256f);
    }
    if(p.mat==EDIT3){
       if(p.v>.988f)return s.shade(Surface{p.p,p.n,s.control?wet:brass,p.view,p.u,p.v,s.control?EARTH:BRASS},l);
       float wave=g(p.v+.044f*sn(p.u*3),mend(t),.049f);
       return mix(C(0x2a1713),V(504,238,84),wave*p.c.z);
    }
    if(p.mat==FACE||p.mat==EDIT4){
       float rough=n2(p.u*107,p.v*162),patch=.65f*n2(p.u*27,p.v*67)+.35f*n2(p.u*39,p.v*84);
       float clay=S(.17f,.67f,patch+.18f*rough);
       if(p.mat==FACE)p.c=mix(skin,C(0x9d452b),.41f*clay)*(.98f+.025f*rough+.041f*patch);
       else{
           p.c=mix(C(0xdf9872),C(0xeebf98),S(.79,.96,p.u)+.24f*S(.24,.09,p.u));
           p.c*=.90f+.025f*rough+.074f*S(.15,.52,p.u);
       }
       l.sh=.35f+.65f*l.sh;
       V c=s.shade(p,l);
       c+=V(109,44,14)*(sat(p.n.x)*.74f+.26f*l.rim)+V(14,8,4)*l.ao;
       c+=V(79,98,109)*(P32(l.spec)*l.sh*(p.mat==FACE?.312f:1.f));
       c*=.67f+.33f*S(.485f,.831f,p.p.z+.53f*p.p.x);
       return c;
    }
    V c=s.shade(p,l);
    if(p.mat==EARTH)c+=V(92,113,132)*P32(l.spec)*l.sh;
    if(p.mat==WALL)c*=.711f;
    c+=V(13,66,84)*S(3,7,d)*S(0,-3,p.p.x)+V(101,29,7)*S(3.4,6.4,d)*S(.7,3.2,p.p.x);
    return c;
 },[&](V){return night;});
 s.finish();
}
