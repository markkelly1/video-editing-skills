#pragma once
namespace grandprix {
const V red=C(0xef2d1e),wine=C(0x9d151b),coal=C(0x141d30),rubber=C(0x22212a),white=C(0xfff6e2),chrome=C(0xb5c8c7),yellow=C(0xffbf2e),pine=C(0x164a50),leaf=C(0x54843e),teal=C(0x077788),ocean=C(0x117b9c);
constexpr float L=24,step=.05f;
struct Boulevard{
 float t;
 V arc[481];
 Boulevard(float t,bool bypass):t(t){
    arc[0]={};
    for(int j=1;j<=480;j++){
       float q=(j-.5f)*step;
       float fold=(bypass?0.f:S(.066f+.071f*q/L,.319f+.064f*q/L,t)*S(.936f+.064f*q/L,.748f+.05f*q/L,t));
       float angle=1.329f*fold*tanhf(3.54f*sn(tau*q/8));
       arc[j]=arc[j-1]+roll(X*step,angle);
    }
 }
 V path(float q)const{
    if(q<=0)return X*q;
    if(q>=L)return arc[480]+X*(q-L);
    float u=q/step;int i=clamp(int(u),0,479);return mix(arc[i],arc[i+1],u-i);
 }
 Frame bend(float q)const{
    V x=unit(path(q+.065f)-path(q-.065f));return {path(q),x,cross(Z,x),Z};
 }
 Frame running(float t)const{
    float launch=.415f,land=.735f,edge=3.318f,speed=26.31f;
    float q=t<=launch?edge+speed*(t-launch):L-edge+speed*(t-land);
    auto grounded=[&](float q){
        V head=bend(q+.646f)(0,.223f,0),tail=bend(q-.646f)(0,.223f,0);
        V x=unit(head-tail),y=cross(Z,x);return Frame{(head+tail)*.5f-y*.221f,x,y,Z};
    };
    if(t<=launch||t>=land)return grounded(q);
    Frame f=grounded(edge),b=grounded(L-edge);
    float u=lin(launch,land,t),h=3.474f*4*u*(1-u)*(.643f+.357f*4*u*(1-u)),tilt=atan2f(f.x.y,f.x.x);
    float a=tilt*(1-2*u)+.104f*sn(tau*u);
    return pose(mix(f.p,b.p,u)+Y*h,0,.09f*sn(tau*u),a);
 }
};
void racer(Salon& s,float t,Frame vehicle,float air){
 Local o(s,vehicle);
 // Coachwork is a continuous loft with a standing nose, tucked waist and a cutaway cockpit.
 s.grid(40,58,EDIT1,[&](float u,float v){
    V h=profile({{-.984,.018,.017},{-.933,.195,.151},{-.754,.324,.239},{-.483,.373,.269},{-.19,.366,.226},{.095,.367,.274},{.452,.329,.246},{.77,.267,.197},{.915,.218,.17},{.96,.082,.066},{.968,.005,.006}},v);
    float y=.401f+h.z*cs(u*tau),z=h.y*sn(u*tau);
    y-=.098f*g(h.x,-.265f,.242f)*pos(cs(u*tau));
    return Point({h.x,y,z},red,y,z);
 },true);
 s.ell({-.234f,.584,0},{.294,.068,.328},coal,MATTE,28);
 for(float d:{-1.f,1.f}){
   s.beam({-.8f,.173,d*.26f},{.854f,.173,d*.26f},.086,.108,wine,METAL);
   s.rod({-.853f,.273f,d*.384f},{.338f,.273f,d*.384f},.045,chrome,STEEL,16);
   s.rod({-.857f,.274f,d*.384f},{-.647f,.274f,d*.384f},.061,coal,STEEL,12);
   for(int j=0;j<5;j++){
      s.beam({.19f+.062f*j,.434f,d*(.378f-.009f*j)},{.26f+.062f*j,.542f,d*(.318f-.014f*j)},.028,.027,wine,METAL);
   }
   for(float side:{-1.f,1.f}){
      V p(.646f*side,.228f,.469f*d);
      s.rod({p.x,p.y,0},p,.039f,chrome,STEEL);
      s.rod(p-Z*.089f,p+Z*.089f,.227f,rubber,RUBBER,36);
      s.hoop(p+Z*(.059f*d),.188,.047f,rubber,RUBBER,Z,32);
      s.rod(p+Z*(.086f*d),p+Z*(.112f*d),.158f,white,METAL,28);
      s.rod(p+Z*(.109f*d),p+Z*(.134f*d),.136f,wine,METAL,28);
      s.hoop(p+Z*(.135f*d),.124,.015f,chrome,STEEL,Z,28,6);
      for(int k=0;k<10;k++){
          V q=p+Z*(.14f*d);float b=tau*k/10-26.31f*t/.228f;
          s.stick(q+roll(X*.028f,b-.46f),q+roll(X*.12f,b),.008,chrome,STEEL,5);
      }
      s.rod(p+Z*(.139f*d),p+Z*(.178f*d),.042,yellow,BRASS,12);
   }
   V lamp(.796,.465,d*.293f);
   s.ell(lamp,{.114,.103,.106},red,METAL,18);
   s.rod(lamp+X*.037f,lamp+X*.084f,.089f,chrome,STEEL);
   s.rod(lamp+X*.084f,lamp+X*.095f,.072f,V(344,295,171),LAMP);
   s.rod({-.246,.393,d*.353f},{-.246,.393,d*.379f},.168,white,CHINA,32);
   for(int k=-1;k<=1;k++)s.beam({-.303f+.063f*k,.317f,d*.385f},{-.265f+.063f*k,.465f,d*.385f},.025,.016,coal);
 }
 s.ell({.944,.386,0},{.053,.173,.202},coal,METAL,24);
 for(int i=-5;i<=5;i++){
    float z=.031f*i,h=.143f*sqrt(pos(1-sq(i/5.9f)));
    s.stick({.993f-.002f*i*i,.39f-h,z},{.993f-.002f*i*i,.39f+h,z},.008f,chrome,STEEL,6);
 }
 // A leather flying helmet, visor and gloved hands follow the steering.
 float bend=.055f*sn(21*t)+.088f*air;
 s.ell({-.268,.646,0},{.163,.182,.216},pine,CLOTH,18);
 {
    Local h(s,pose({-.238f,.846f+bend*.24f,0},.203f*sn(t*7),0,-.137f+.245f*air));
    s.ell({},{.159,.172,.168},white,CHINA,26);
    s.grid(28,8,GLASS,[&](float u,float v){
       float a=(u-.5f)*3.341f,b=(v-.5f)*.686f-.061f;
       return Point({.169f*cs(a)*cs(b),.174f*sn(b),.173f*sn(a)*cs(b)},coal,u,v);
    });
    s.rope([](float u){return V(.16f*cs(u*pi),.18f*sn(u*pi),0);},.027,red,METAL,15,7);
    for(float z:{-.172f,.172f})s.ell({-.018,0,z},{.052,.057,.022},rubber,RUBBER,14);
 }
 s.hoop({-.012f,.669f,0},.153,.014,coal,RUBBER,unit({.94,.37,0}),24,6);
 for(float d:{-1.f,1.f}){
    V wrist(-.013,.696,.142f*d);
    s.sweep({{-.313f,.704f,.132f*d},{-.228f,.598f,.219f*d},wrist},{{.049,.052},{.044,.042},{.037,.031}},teal,CLOTH,12);
    s.ell(wrist,{.061,.052,.042},C(0x97512c),CLOTH,14);
 }
}
void house(Salon& s,int i,float w,float h){
 V paint[]={C(0xf2b270),C(0xef8161),C(0xf8de9e),C(0x83c3bd),C(0xe3a299)};
 V wall=paint[(i+125)%5],trim=mix(white,wall,.18f),shutter=i%3?pine:teal;
 s.box({0,h*.5f,-.641f},{w,h,1.279},wall,WALL);
 s.box({0,h,-.635f},{w+.083f,.127,1.414},trim,WALL);
 s.box({0,.077,.03},{w+.02f,.144,.08},trim,WALL);
 for(float d:{-1.f,1.f}){
   Local roof(s,pose({0,h+.201f,-.636f+d*.359f},0,d*.394f));
   s.box({},{w+.095f,.094f,.822f},C(0xb64d35),BARK);
   for(int j=0;j<11;j++)s.stick({w*(j*.1f-.5f),.049f,-.421f},{w*(j*.1f-.5f),.049f,.412f},.033,C(0xde6b3c),BARK,6);
 }
 s.box({w*.241f,h+.387f,-.454f},{.131,.466,.156},trim,WALL);
 int storeys=max(1,int(h/.804f));
 for(int k=0;k<storeys;k++){
    float y=(k+.481f)*h/storeys;
    for(float d:{-1.f,1.f}){
       V p(.234f*w*d,y,.044f);
       s.box(p,{w*.282f,.532,.052},trim,WALL);
       s.box(p+Z*.033f,{w*.216f,.453,.042},C(0x22314b),GLASS);
       s.box(p+Z*.063f,{.017,.46,.017},trim);
       s.box(p+Z*.063f+Y*.065f,{w*.22f,.022,.02},trim);
       for(float b:{-1.f,1.f})s.box(p+X*(b*w*.158f),{w*.079f,.51,.064},shutter);
    }
    if(k>0&&(i+k)%3==0){
       s.box({0,y-.262f,.137f},{w*.91f,.058,.29},trim,WALL);
       s.box({0,y-.016f,.274f},{w*.909f,.022,.028},coal,METAL);
       for(int j=0;j<10;j++)s.box({w*(j*.098f-.448f),y-.135f,.274f},{.017,.243,.021},coal,METAL);
    }
 }
 for(int j=0;j<10;j++){
    float x=w*(j-.5f*9)*.087f;
    V c=j%2?white:i%2?red:ocean;
    s.beam({x,.742f,.087f},{x,.608f,.425f},.048f,w*.0871f,c,CLOTH,X);
    s.box({x,.581f,.42f},{w*.0873f,.098,.023},c,CLOTH);
 }
}
void port(Salon& s,const Boulevard& b){
 // A single line integral drives the pavement, guardrail, house foundations and tape.
 auto strip=[&](float z,float w,float h,V c,Material m){
    s.grid(750,1,m,[&](float u,float v){float q=mix(-23,52,u);return Point(b.bend(q)(0,h,z+w*v),c,q,v);});
 };
 strip(-1.984f,3.968f,0,C(0x4d5865),SAND);
 strip(-3.473f,1.502f,-.015f,C(0xe0bf89),WALL);
 s.grid(750,1,WALL,[&](float u,float v){float q=mix(-23,52,u);return Point(b.bend(q)(0,-.104f*v,-3.473f),wine,q,v);});
 for(float d:{-1.f,1.f}){
    strip(1.84f*d-.061f,.122f,.009f,white,MATTE);
    strip(1.676f*d-.03f,.06f,.011f,yellow,BRASS);
    s.grid(750,3,WALL,[&](float u,float v){float q=mix(-23,52,u);return Point(b.bend(q)(0,-.192f*v,1.984f*d),mix(C(0xb26b4e),C(0xedaf73),1-v),q,v);});
    s.rope([&](float u){return b.bend(mix(-23,52,u))(0,-.057f,2.f*d);},.057f,white,WALL,420,6);
 }
 for(int i=-15;i<=33;i++){
    float q=i*1.575f;
    if(q<-17||q>42)continue;
    for(float z:{-1.026f,1.026f}){
       s.grid(5,1,MATTE,[&](float u,float v){return Point(b.bend(q+u*.671f)(0,.016f,z+v*.074f),white);});
    }
    if(q<0||q>24||i%3==1){
       Local f(s,b.bend(q));
       for(float z:{-1.819f,1.819f}){
          s.rod({0,0,z},{0,.227f,z},.041f,white,MATTE,7);
          s.ell({0,.245f,z},{.051,.051,.051},red,METAL,8);
       }
    }
 }
 for(int i=-9;i<=25;i++){
   float q=1.64f*i+.203f;
   if(q>-.945f&&q<24.951f)continue;
   Local f(s,b.bend(q));Local h(s,pose({0,0,-2.03}));
   house(s,i,1.578f,1.796f+1.92f*noise(i,4));
 }
 for(int j=0;j<3;j++){
    for(int i=-1;i<=1;i++){
       float q=4+j*8+i*1.41f;
       Local f(s,b.bend(q));Local h(s,pose({0,0,-2.03}));
       house(s,j*6+i,1.303f,.923f+.353f*noise(i,j)+.198f*(i==0));
    }
 }
 // Seaside lamps and parked taxis.
 for(int j=-2;j<6;j++){
    float q=4+j*8;
    Local f(s,b.bend(q));
    s.rod({-.653f,0,-1.673f},{-.653f,1.665f,-1.673f},.039,coal,METAL,10);
    s.ell({-.653f,1.732f,-1.673f},{.117,.161,.117},white,CHINA,12);
    V p(.004,.172,-1.426);
    V c=j%2?yellow:teal;
    s.box(p,{1.021,.207,.514},c,METAL);
    s.ell(p+X*.469f,{.118,.102,.258},c,METAL,10);
    s.ell(p-X*.469f,{.118,.102,.258},c,METAL,10);
    s.box(p+V(-.06,.191,0),{.628,.207,.43},C(0x25424e),GLASS);
    s.box(p+V(-.06,.302,0),{.674,.052,.481},white,WAX);
    for(float x:{-.364f,-.084f,.242f})s.box(p+V(x,.196f,.224f),{.031,.218,.021},c,METAL);
    for(float d:{-1.f,1.f}){
       float v=q>=0&&q<=24?.166f:.056f;
       V axle=p+V(d*.329f,-v,.223f);
       s.rod(axle,axle+Z*.078f,.118f,rubber,RUBBER,12);
       s.rod(axle+Z*.077f,axle+Z*.089f,.064f,chrome,STEEL,10);
       s.box(p+X*(.557f*d)-Y*.067f,{.062,.074,.544},chrome,STEEL);
       s.ell(p+V(.572f,.021f,.156f*d),{.036,.052,.046},white,LAMP,8);
    }
 }
}
// Lane paint gathers into a pair of hauling straps and springs flat on release.
void tension(Salon& s,const Boulevard& city,const Frame& rider,float t){
 float pull=window(.014f,.102f,.354f,.433f,t);
 float phase=3.318f+26.31f*(t-.415f);
 for(float side:{-1.f,1.f}){
    s.grid(750,3,SILK,[&](float u,float v){
       float q=-23+75*u;
       float d=q-phase;
       float contact=S(.44f,.89f,d)*S(5.018f,1.21f,d)*pull;
       float y=.018f+contact*(.361f+.046f*sn(3*d+36*t));
       float z=side*(.818f-.439f*contact)+.088f*(v-.5f);
       V p=city.bend(q)(0,y,z);
       if(d>.47f&&d<2.09f)p=mix(p,rider(d,.322f,z),pull*.794f*window(.47f,.86f,1.16f,2.09f,d));
       return Point(p,mix(yellow,V(353,227,81),contact),u,v);
    });
 }
}
void bay(Salon& s,float t){
 s.grid(155,71,EDIT2,[&](float u,float v){
    float x=106*u-44,z=-79+v*91;
    float k=ridge(x*.352f,z*1.741f+t*.636f);
    return Point({x,-2.701f+.282f*k,z},mix(C(0x178fb3),C(0x22748c),k+.45f),x,z);
 });
 for(int j=0;j<4;j++)s.grid(140,12,WALL,[&](float u,float v){
    float x=132*u-55,z=-57+j*7.7f+v*8;
    float h0=6.f+7.481f*ridge(x*.082f,j+.11f*v)+1.41f*ridge(x*.382f,j+v)-1.38f*j;
    return Point({x,-3.27f+(1-v)*h0,z},mix(C(0x63828c),C(0x659886),.237f*j),x,z);
 });
 for(int i=-7;i<=22;i++){
   float z=-7.416f-noise(i,39)*15.f;
   Local boat(s,pose({i*3.174f+.82f*randpm(i,43),-2.589f+.061f*sn(i+7*t),z},.485f*randpm(i,7),0,.042f*cs(t*6+i)));
   s.sweep({{-1.584,.083},{-.974,.004},{.627,0},{1.119,.082},{1.6,.207}},{{.012,.012},{.294,.368},{.277,.431},{.209,.266},{.011,.011}},i%3?white:red,WAX,10,2);
   s.ell({-.28,.248,0},{.45,.141,.255},teal,GLASS,10);
   s.rod({0,.15,0},{0,3.81,0},.041,white,MATTE,6);
   s.grid(8,8,CLOTH,[&](float u,float v){return Point({(.12f+1.455f*u)*(1-v),.51f+v*3.17f,.415f*sn(u*pi)*(1-v)},white);});
 }
}
void ribbon(Salon& s,const Boulevard& b,const Frame& f,float t){
 Frame arch=b.bend(26.475f);float hit=S(-.643f,.097f,f.p.x-arch.p.x);
 Local a(s,arch);
 for(float d:{-1.f,1.f}){
   s.rod({0,0,d*1.771f},{0,1.75,d*1.771f},.037,coal,METAL,10);
   s.ell({0,1.79,d*1.771f},{.077,.077,.077},yellow,BRASS,12);
   for(int j=0;j<6;j++)s.rod({0,j*.265f,d*1.771f},{0,.108f+j*.265f,d*1.771f},.042,white,MATTE,10);
   s.grid(54,7,CLOTH,[&](float u,float v){
      float dz=d*(1.771f*u+hit*(1-u)*.9f),lift=sn(u*9.1f-54*t);
      float push=clamp(f.p.x+.95f-arch.p.x,0.f,1.43f)*(1-u)*(1-u);
      V p(push+.043f*lift*sn(u*pi),.429f+.261f*v+.093f*u*u+hit*(1-u)*(.45f+.25f*lift),dz);
      return Point(p,(int(u*11)+int(v*2))%2?coal:white,u,v);
   });
   s.grid(16,7,CLOTH,[&](float u,float v){
      return Point({-.635f*u,1.729f-.304f*v+.058f*u*sn(19*t+u*5),d*(1.771f+.196f*u*sn(29*t+u*7))},v<.2f?white:red);
   });
 }
}
}
void riviera(Salon& s){
 using namespace grandprix;
 float t=s.t,up=window(.047f,.422f,.682f,.964f,t);
 Boulevard city(t,s.control),live(t,false);
 Frame f=live.running(t),vehicle=s.control?pose({f.p.x,0,0}):f;
 float air=window(.415f,.532f,.641f,.735f,t);
 V aim(f.p.x+.731f+.752f*up, .853f+up*(1.511f+.248f*f.p.y),-.242f);
 V eye=aim+V(2.556f-6.811f*sn(pi*t)+4.162f*S(.604f,.893f,t)-1.819f*S(.912f,1,t),1.127f+5.429f*up,4.124f+7.878f*up-1.226f*S(.75f,.948f,t));
 s.cam=View(s.W,s.H,eye,aim,.856f);
 s.lamp({f.p.x,1.44f,0},{-.644f,1,.537f},19.31f,1776);
 s.key={.74,.674,.527};s.fill={.659,.701,.79};s.glance={.287,.241,.154};s.sky={.114,.109,.128};
 s.focus=len(f.p-eye)-.22f;s.iris=3.045f;s.grain=2.18f;s.vignette=.147;s.glow=.146f;s.threshold=211;
 bay(s,t);port(s,city);tension(s,city,vehicle,t);racer(s,t,vehicle,air);ribbon(s,city,vehicle,t);
 s.expose([&](Surface a,Light l,float d){
    if(a.mat==EDIT1){
       a.c=mix(red,grandprix::white,S(.086f,.081f,abs(a.v-.019f))*S(.45,.52,a.u));a.mat=METAL;
    }
    V c=s.shade(a,l);
    if(a.mat==SAND){
       V rel=vehicle.inverse(a.p);
       c*=1+.088f*n2(a.u*42,a.v*177)-.616f*g(rel.x,0,1.117f)*g(rel.z,0,.614f)*g(rel.y,0,.356f);
    }
    if(a.mat==EDIT2)c+=V(108,144,156)*(S(.872f,.983f,l.spec)+S(.69f,.85f,n2(.89f*a.u,a.v*6+t*.89f)));
    if(a.mat==METAL||a.mat==STEEL)c+=V(83,115,138)*g(l.ref.y,.48f,.052f);
    if(a.mat==WALL)c*=1+.039f*n2(18*a.p.x,18*a.p.y);
    return mix(c,C(0xb9dce6),.887f*S(s.focus+2,s.focus+27,d));
 },[&](V q){return mix(C(0xf9e8c7),C(0x69bce0),S(-.061f,.316f,q.y));});
 s.finish();
}
