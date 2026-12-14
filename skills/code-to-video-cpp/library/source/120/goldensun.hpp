#pragma once
namespace evening{
const V dark=C(0x160f27),indigo=C(0x202040),rose=C(0xb93226),gold=C(0xf9ad47),light=C(0xffe5ae),teal=C(0x177f81),timber=C(0x572b29),brick=C(0x9e4333),leaf=C(0x1d2933),lamp=V(391,184,47);
constexpr float pole=4.74f,crest=3.472f,half=1.792f;
struct Sundown{
 Salon& s;float t,weight,drift,night,speed;V star;
 Sundown(Salon& s):s(s),t(s.t){
    drift=s.control?0:S(.271f,.799f,t);
    night=s.control?.081f*S(.721f,.975f,t):S(.678f,.974f,t);
    weight=load(t);speed=sn(16*t);
    float x=mix(3.929f,-.036f,drift)+.113f*sn(36*t)*window(.66f,.786f,.833f,.923f,t);
    float y=4.512f-.043f*drift-drop(x,-1.431f);
    V centre=cloth(.5f,.5f,0);
    star={mix(x,centre.x,night),mix(y,centre.y,night),-1.416f};
 }
 float load(float f)const{
    float q=pos(f-.493f);
    return .269f+2.073f*S(.119f,.518f,f)+.206f*sn(32*q)*expf(-6.1f*q)+.164f*S(.714f,.986f,f);
 }
 float shape(float x)const{
    float u=sqrt(sq(x)+.0625f);
    return pos(1-(u-.25f)/(sqrt(sq(pole)+.0625f)-.25f));
 }
 float drop(float x,float z)const{
    float scale=1-z*.0972f;
    return s.control?0:scale*weight*shape(x/scale);
 }
 V line(float x,float time)const{
    float k=shape(x);
    float y=crest-load(time)*k;
    float ripple=.071f*sn(time*16.12f-1.7f*x)*k;
    return {x,y+ripple,.116f*sn(time*11+2*x)*k};
 }
 V cloth(float u,float v,int group,int back=0)const{
    if(back){
       V p=cloth(.016f+.968f*u,v*.61f,group,0);
       return p-Z*(.087f+.077f*v);
    }
    float width=group<0?.642f:group>0?.813f:half,len=group<0?1.278f:group>0?.871f:2.146f;
    float phase=t*13.4f-4.36f*v+group*2.19f;
    float x=(u*2-1)*width+group*3.084f;
    V p=line(x,t-.047f*v);
    float billow=pos(1-S(.082f,.37f,t))*.392f;
    float wav=.214f*sn(phase)+.139f*sn(phase*.64f+7*u);
    p.x+=v*(.197f*sn(phase*.421f+group)+.186f*sn(pi*v+3.2f*u+group));
    p.x+=v*(u-.5f)*(.193f*cs(phase)+.471f*S(.242f,.621f,t));
    p.y-=v*(len*(back?.719f:1.f)-.101f*sn(phase+4*u)-.58f*billow*(.21f+.79f*sn(pi*u)));
    float texture=sn(tau*((group?3:5)*u+.081f*sn(3*v-6*t))+group);
    p.z+=(back?-1:1)*(.037f+.113f*v)+v*(.066f*texture+wav+billow*sn(pi*v*.692f))+.014f*cs(tau*(u*9+v*.11f));
    return p;
 }
 void drape(int group){
    for(int side=1;side>=0;side--){
       s.grid(group?58:141,group?27:69,group?EDIT2:EDIT1,[&](float u,float v){
          return Point(cloth(u,v,group,side),group<0?light:group>0?C(0xe98939):rose,u,v);
       });
    }
    s.grid(group?58:141,8,group?EDIT2:EDIT1,[&](float u,float v){
       V p=mix(cloth(u,0,group,0),cloth(u,0,group,1),v);
       p.y+=.039f*sn(pi*v);return Point(p,group<0?light:group>0?C(0xe98939):rose,u,0);
    });
    int n=group?42:96;
    for(int j=0;j<n;j++){
       float u=(j+.5f)/n,h=group?.084f:.128f+.059f*noise(j,36);
       V a=cloth(u,1,group),b=a+V(.057f*sn(t*14+u*9),-h,.067f*cs(t*17+4*u));
       V c=group?light:(j/4)%2?gold:rose;
       s.sweep({a,mix(a,b,.249f),mix(a,b,.762f)+X*.019f,b},{{.009,.007},{.016,.015},{.01,.009},{.006,.005}},c,CLOTH,5,2);
    }
    for(float x:{.033f,.952f}){
       V p=cloth(x,0,group);
       Local pin(s,pose(p,.233f*cs(t*11+x),.11f,.145f*sn(t*13+group)));
       s.box({0,.044,.078},{.054,.207,.042},C(0x9b5134),BARK);
       s.box({0,.044,-.057},{.054,.207,.042},timber,BARK);
       s.rod({-.039,.094,0},{.039,.094,0},.039,gold,BRASS,8);
    }
 }
 void support(){
    s.rope([&](float u){return line((2*u-1)*pole,t);},.021f,timber,BARK,145,7);
    for(float d:{-1.f,1.f}){
       Local base(s,pose({d*pole,0,0}));
       s.rod({0,-2.931f,0},{0,3.839f,0},.095,timber,BARK,12);
       for(float y:{3.315f,3.47f,3.57f,3.737f})s.hoop({0,y,0},.106,.027,gold,BRASS,Y,14,6);
       s.lathe({0,3.78f,0},{{.074,0},{.163,.103},{.127,.228},{.059,.292},{.011,.416}},timber,BARK,16,3);
       V start(-.216f*d,3.496f,0);
       s.beam({0,3.557,0},start,.041,.036,dark,METAL);
       Local q(s,pose(start,0,0,.102f*sn(12*t+d*3.1f)));
       s.rod({},{0,-.296,0},.013,dark,STEEL,7);
       s.lathe({0,-.54f,0},{{.009,-.318},{.143,-.202},{.178,-.102},{.178,.149},{.157,.192},{.023,.297}},lamp,LAMP,8,2);
       for(int i=0;i<8;i++)s.stick({.163f*sn(i*tau/8),-.738f,.163f*cs(i*tau/8)},{.173f*sn(i*tau/8),-.36f,.173f*cs(i*tau/8)},.0163,timber,METAL,6);
       for(float y:{-.731f,-.367f})s.hoop({0,y,0},.159,.029,timber,METAL,Y,8,6);
    }
 }
 void palm(V trunk,float scale,int seed){
    Local f(s,pose(trunk,.17f*seed,0,.145f*randpm(seed)).scale(scale));
    s.sweep({{0,0},{-.032,.731},{.216,1.548},{.33,2.34},{.191,3.13}},{{.113,.142},{.079,.084},{.089,.088},{.067,.069},{.089,.089}},dark,BARK,8,4);
    for(int j=0;j<15;j++){
       float a=j*2.39f;
       V dir(sn(a),0,cs(a)),z(cs(a),0,-sn(a));
       float reach=.737f+.646f*noise(j,seed),slope=.332f+.843f*noise(j,81);
       V root(.191f,3.134f,0);
       auto limb=[&](float u){return root+dir*(u*reach)+Y*(u*slope-1.278f*sq(u))+z*(sq(u)*.097f*sn(t*9+a));};
       s.rope(limb,.024f,leaf,MATTE,7,4);
       for(int side:{-1,1})for(int i=1;i<=20;i++){
          float v=i/21.f,d=.247f*sn(pi*v);
          V p=limb(v),q=limb(min(v+.051f,1.f));
          V tip=q+dir*.166f+z*(side*d)-Y*(.117f*sn(pi*v));
          s.grid(1,1,LEAF,[&](float u,float w){return Point(mix(mix(p,q,u),tip,w),leaf);});
       }
    }
 }
 void dunes(){
    // Build each crest at a different depth. Bend the full desert by the same angular drop as the sky.
    for(int j=0;j<12;j++){
       s.grid(176,17,EDIT3,[&](float u,float v){
          float z=-45.f+j*3.42f+2.49f*v,scale=1-z*.0972f;
          float x=(u-.5f)*23*scale,k=x/scale;
          float r=duneLine(k,j);
          float y=2.19f+(r-2.19f)*scale-drop(x,z)-v*(3.18f+.117f*k)*scale;
          return Point({x,y,z},mix(C(0xed8652),C(0x4a1c35),S(.0f,11.f,j)),k,j+v*.77f);
       });
    }
 }
 float duneLine(float x,int j){
    return 3.521f-.391f*j+.266f*sn(x*.887f+.911f*j)+.19f*sn(1.447f*x-1.614f*j)+.107f*ridge(.832f*x,j*3.0f);
 }
 void house(float x,float z,int seed){
    float scale=1-z*.0972f;
    float y=-.253f+1.6f*noise(seed,73);
    y=2.19f+(y-2.19f)*scale-drop(x*scale,z);
    Local h(s,pose({x*scale,y,z},.116f*randpm(seed)).scale(scale));
    float w=1.139f+.716f*noise(seed,3);
    V wall=mix(C(0x602538),brick,noise(seed,22));
    s.box({0,-1.776,0},{w,3.582,.887},wall,WALL);
    s.box({0,.025,0},{w+.124f,.116,1.016},timber,WALL);
    for(int j=-2;j<=2;j++)s.box({w*.189f*j,.121f,.391f},{w*.128f,.154,.155},wall,WALL);
    if(seed%3==0)s.ell({0,.032,0},{.428,.462,.397},wall,WALL,18);
    for(int k=0;k<3;k++)for(float side:{-1.f,1.f}){
       V p(w*.241f*side,-.481f-.958f*k,.451f);
       V c=noise(seed,k+(side==1?0:3))>.338f?lamp:dark;
       s.box(p,{.264,.321,.03},c,LAMP);
       s.ell(p+Y*.151f,{.131,.144,.017},c,LAMP,14);
       s.box(p+Z*.022f,{.024,.515,.019},timber);
    }
 }
 void village(){
    for(int j=-7;j<=7;j++){
       if(j==0)continue;
       house(1.462f*j,-9.614f+1.54f*randpm(j,2),j+22);
    }
    for(int j=-3;j<=3;j++){
       if(!j)continue;
       float z=-6.772f+.3f*randpm(j),q=1-.0972f*z;
       float x=(j*1.796f+.416f*sn(j))*q;
       palm({x,-2.644f-drop(x,z),z},q*(.712f+.349f*noise(j,6)),j+114);
    }
    for(float d:{-1.f,1.f}){
       Local inn(s,pose({d*5.61f,-.5f,-.22f}));
       s.box({0,-1.847,0},{3.64,3.387,3.147},timber,WALL);
       s.box({0,-.208,0},{3.912,.26,3.261},brick,WALL);
       s.box({0,-.048,0},{3.98,.136,3.331},C(0xbb6841),WALL);
       for(int i=-9;i<10;i++){
          Local tile(s,pose({i*.196f,-.241f,1.645f},0,0,pi*.25f));
          s.box({},{.128,.128,.026},i%2?teal:gold,CHINA);
       }
       for(int j=0;j<(d>0?2:3);j++){
          float h=.476f+.621f*noise(j+42,int(d));
          s.lathe({d*(j*.506f-1.294f),0,.756f-.196f*j},{{.121,0},{.194,.05},{.236,h*.48f},{.131,h*.76f},{.093,h*.924f},{.142,h},{.103,h*.987f},{.07,h*.811f}},(j+(d>0))%2?teal:brick,CHINA,20);
       }
    }
 }
};
V kilim(float u,float v){
 float x=abs(2*u-1),y=abs(2*v-1);
 float border=max(x,y);
 V c=mix(C(0xb2212a),C(0xf25028),.37f+.25f*sn(v*19));
 if(border>.772f){
    float along=x>y?v:u;
    float zig=abs(frac(along*(x>y?18:28))-.5f);
    c=indigo;
    if(border>.959f||border<.791f)c=gold;
    if(abs(border-.878f)<.031f+.054f*zig)c=teal;
    if(abs(border-.817f-.156f*zig)<.014f)c=light;
    if(abs(border-.934f)<.012f)c=rose;
    return c;
 }
 float d=x*1.19f+y*.961f;
 float step=.023f*sn(96*x);
 if(d<.756f+step)c=gold;
 if(d<.681f)c=indigo;
 if(d<.592f+step)c=teal;
 if(d<.477f)c=indigo;
 float diamond=abs(x-.593f)*1.414f+abs(y-.531f);
 if(diamond<.201f)c=indigo;
 if(diamond<.127f)c=gold;
 if(diamond<.056f)c=rose;
 float a=atan2f(y,1.46f*x),r=sqrt(sq(y)+sq(1.461f*x));
 if(r<.303f+.093f*cs(a*8))c=light;
 if(r<.247f+.087f*cs(a*8))c=rose;
 if(r<.155f)c=gold;
 if(r<.107f)c=indigo;
 if(abs(d-.561f)<.044f&&triwave(u*31)<.191f)c=light;
 if(abs(x-.68f)<.036f&&triwave(v*11)<.241f)c=gold;
 return c;
}
}
void goldensun(Salon& s){
 using namespace evening;
 Sundown e(s);float t=s.t,k=S(.094f,.818f,t),end=S(.743f,1,t);
 V aim(.363f*(1-k),2.426f-1.167f*k-.191f*end,0);
 V eye=aim+V(.689f-1.28f*k,.174f+.179f*sn(t*4),10.261f-.431f*k-.857f*end);
 s.cam=View(s.W,s.H,eye,aim,.882f+.054f*end);
 s.lamp({0,1.56,0},{.617f,.644f,.66f},12.6f,1433);
 s.glow=.269f;s.grain=2.114f;s.vignette=.174f;s.threshold=173;s.focus=len(aim-eye);s.iris=2.469f;
 s.key={.803,.39,.22};s.fill={.633,.382,.409};s.sky={.129,.106,.146};s.glance={.369,.153,.084};
 e.dunes();e.village();e.support();e.drape(-1);e.drape(1);e.drape(0);
 s.ell(e.star,{.843,.843,.843},V(583,371,146),LAMP,72);
 V sun=unit(e.star-eye);
 s.expose([&](Surface a,Light l,float depth){
    V c=s.shade(a,l);
    float d=len(e.star-a.p),bounce=1/(1+sq(d*1.119f));
    if(a.mat==EDIT1||a.mat==EDIT2){
       V delta=(e.star-a.p)*V(1.22f,1.14f,.261f);
       bounce=1/(1+sq(len(delta)*1.124f));
    }
    float dusk=e.night;
    if(a.mat==EDIT1||a.mat==EDIT2){
       V dye=a.mat==EDIT1?kilim(a.u,a.v):a.c;
       if(a.mat==EDIT2){
          float band=abs(a.v-.841f);
          dye=mix(dye,indigo,S(.013f,.006f,abs(band-.048f)));
          if(a.c.z<117)dye=mix(dye,rose,S(.024f,.012f,abs(a.v-.68f+.049f*sn(a.u*10*pi))));
       }
       float weave=1+.057f*sn(tau*(a.u*87.6f+.097f*sn(a.v*134)))+.079f*sn(a.v*tau*86)+.075f*n2(a.u*137,a.v*93);
       V fabric=dye*(V(.783,.602,.619)+V(.61,.331,.181)*l.sh*pos(l.nd))*(.73f+.28f*l.nv);
       c=fabric*(1-.417f*dusk)+dye*V(1.783f,1.464f,.635f)*bounce+V(142,51,5)*P4(bounce);
       if(a.mat==EDIT1){
          float medallion=sqrt(sq((a.u-.5f)*2.91f)+sq((a.v-.5f)*2));
          c+=V(301,168,24)*dusk*S(.514f,.026f,medallion);
          c+=V(98,57,9)*dusk*g(medallion,.318f,.089f);
       }
       c*=weave*l.ao;
    }else if(a.mat==EDIT3){
       float v=frac(a.v),j=floorf(a.v);
       V sand=mix(C(0xfea052),C(0x691d37),S(0,11,j));
       c=sand*(.984f-.38f*S(.003f,.28f,v)+.091f*n2(6*a.u,v*31))*(1-.53f*dusk);
       c=mix(c,indigo,dusk*.47f);
       c+=V(87,41,13)*P32(sat(dot(-a.view,sun)));
    }else if(a.mat==LAMP&&d<1){
       c=mix(V(379,213,63),V(529,371,138),S(.0f,.66f,l.nv));
    }else if(a.mat!=LAMP){
       c*=.758f-.226f*dusk;
       c+=V(178,79,23)*bounce*l.ao;
       c=mix(c,C(0xac4142),S(11,28,depth)*.42f*(1-dusk));
       if(a.mat==WALL)c*=.99f+.093f*n2(a.p.x*29,a.p.y*31);
    }
    return c;
 },[&](V r){
    float x=-10.26f*r.x/r.z,y=-10.26f*r.y/r.z+aim.y+(s.control?0:e.weight*e.shape(x));
    float q=S(3.213f,6.436f,y);
    V horizon=mix(C(0xffb565),C(0xeb4b39),S(3.34f,4.895f,y));
    V c=mix(horizon,C(0x4b244d),q);
    float cloud=ridge(x*.371f,y*4.591f+t*.135f);
    c=mix(c,C(0xea935f),S(.056f,.761f,cloud)*.56f);
    c=mix(c,mix(C(0xee5237),C(0x182153),S(2.728f,5.813f,y)),e.night);
    float glare=P32(sat(dot(sun,r)));
    return c+V(168,113,29)*sq(glare)*(1-e.night);
 });
 s.finish();
}
