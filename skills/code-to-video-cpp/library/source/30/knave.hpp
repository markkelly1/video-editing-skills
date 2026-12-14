#pragma once
#include "tailor.hpp"
namespace knave{
using namespace tailor;
constexpr V flax=rgb(0xfff4d8),skin=rgb(0xffb774),gold=rgb(0xdbaa59),umber=rgb(0x472112),velvet=rgb(0xb9190b),inkblack=rgb(0x24161c);
struct Deal{
 Stage&s;float t,reach,grip,tug,answer;V wrist;
 Deal(Stage&s):s(s),t(s.t){
    reach=S(0,52,t);grip=S(38,53,t);
    tug=S(53,66,t);answer=S(103,133,t);
    wrist=move(t);
 }
 V move(float t){
    float r=S(0,52,t),grab=S(53,66,t),recoil=g(t,65,8),settle=S(77,116,t);
    return V(-162+181*r+34*grab-24*settle,160-73*r+98*grab+55*recoil-20*settle,194+191*r-35*grab-71*recoil-15*settle);
 }
 void coin(V p,float r,float k){
    Local l(s,pose(p,k));
    turn(s,{},{{0,.01f},{0,r*.95f},{.61f,r},{3.3f,r},{4,r*.94f},{4,.05f}},gold,GOLD,24);
    ring(s,Y*4,Y,r*.86f,.56f,flax,GOLD,24);
    s.egg({0,4,0},{r*.49f,1,r*.54f},gold,GOLD,10,5);
 }
 void table(){
    box(s,{0,-46,290},{1070,44,637},rgb(0x6e3921),PLANK);
    s.grid(33,25,CLOTH,rgb(0x254234),1410,930,[&](float u,float v){
        float x=1410*u-705,z=930*v-200;
        return V(x,-.8f+(1.3f+cs(41*v+12*u))*S(187,427,abs(x))*(2+sn(x*.067f)),z);
    });
    for(int j=0;j<4;j++)box(s,{0,.1f,505+6.f*j},{705,.62f,j%2?1.f:2.f},gold*.88f,EMBROIDERY);
    for(int i=0;i<8;i++){
        float x=143+91*noise(i,3),z=286+121*noise(i,13);
        int n=i<2?i*4+6:1;
        if(i<2){x=174+i*44;z=309+i*26;}
        for(int j=0;j<n;j++)coin({x+randpm(i,j),j*4.02f,z+randpm(j,i)},18,i*4+j*.72f);
    }
    for(int i=0;i<9;i++)coin({-127+49*randpm(i,11),0,337+108*randpm(i,21)},15+noise(i)*5,i+1.66f);
    for(int i=0;i<3;i++){
        Local l(s,pose({-214+8.f*i,2+i*1.68f,345+i*4.f},-.31f+i*.33f));
        box(s,{},{39,.75f,58},flax,LINEN);
        for(int j=0;j<i+2;j++){
            V p(j%2?16:-16,.9f,j*18-27);
            for(float a:{-.77f,.77f})s.egg(p+X*a*3,{5.4f,.43f,8},velvet,PAINT,10,5,pose({},a));
        }
    }
    V lathe(-342,2,244);
    turn(s,lathe,{{0,51},{3,53},{10,43},{12,20},{24,10},{52,7},{59,17},{66,16},{74,8},{82,20},{99,52},{120,68},{161,77},{175,75},{178,79},{180,74},{175,70},{158,67},{116,62},{95,1}},gold,GOLD,44);
    for(int i=0;i<3;i++)ring(s,lathe+Y*(121+i*13),Y,67+3*i,2,flax,GOLD);
    box(s,{0,300,-628},{2500,1300,32},rgb(0x67321b),WALL);
    for(int i=0;i<13;i++)box(s,{-1040+170.f*i,300,-580},{13,900,29},rgb(0x5d3021),PLANK);
    s.grid(110,21,CLOTH,rgb(0x8f1512),1200,1400,[&](float u,float v){
        float a=48*u+6*sn(2*v+u);
        return V(311+1200*u-128*v,-100+1400*v,-419+69*sn(a)+32*sn(a*2.12f));
    });
    // Spun brass candlestick and the spill on the panel behind it.
    for(int j=0;j<2;j++){
        V p(481+208.f*j,0,-246+32.f*j);float h=273-106*j;
        turn(s,p,{{0,69},{9,68},{21,47},{29,29},{43,15},{68,9},{76,23},{86,19},{97,13},{123,37},{129,38},{136,19}},gold,GOLD,21);
        turn(s,p,{{130,16},{h,15},{h+7,8}},flax,WAX,18);s.stick(p+Y*h,p+Y*(h+19),1.9f,inkblack,LINE);
        s.grid(14,14,FLAME,[&](float u,float v){
            float q=tau*u,r=10*sn(pi*powf(v,.56f));
            return Point(p+V(sn(q)*r+sn(t*.09f+2*v)*8*v,h+13+v*(38+4*sn(t*.31f)),cs(q)*r),mix(V(255,243,190),V(250,143,53),v));
        },true);
    }
 }
 void feather(V base,V dir,float k){
    V axis=unit(dir),side=unit(cross(Z,axis));
    auto stem=[&](float u){return base+dir*u+side*(k*37*sn(pi*u))+Z*(41*sn(2*u));};
    lace(s,28,FEATHER,gold,stem,2.5f);
    for(int i=0;i<63;i++)for(float d:{-1.f,1.f}){
        float u=i/69.f,w=k*(18+11*noise(i,int(d)))*sqrt(pos(sn(pi*u)));
        lace(s,6,FEATHER,mix(flax,gold,noise(i,8)*.36f),[&](float q){return stem(u+.11f*q)+side*(d*w*q)+axis*(13*sn(pi*q))+Z*(8*sn(pi*q)*sn(i));},1.36f,5);
    }
 }
 void cavalier(V shoulder){
    float shock=S(49,62,t),astonish=S(67,81,t),recoil=g(t,65,9),breath=sn(t*.0874f);
    V face(-111+30*reach-71*shock-24*answer,321-29*reach+48*shock+18*recoil+3*breath,-23+89*reach-88*shock);
    Frame skull=pose(face,.28f+.15f*reach-.18f*shock+.31f*answer,.16f+.12f*reach-.23f*shock+.17f*astonish-.32f*answer,.084f-.24f*recoil+.083f*answer);
    Player p{s};p.skull=skull;p.root=face+V(-29,-192,-48);p.skin=skin;p.brow=rgb(0x371709);p.iris=rgb(0x56876a);
    p.flush=rgb(0xd25933);p.rouge=rgb(0x9f3324);p.makeup=.06f;p.age=.63f;p.leanness=.56f;
    p.smile=.33f-.32f*shock-.29f*answer;p.arch=.91f*shock-.61f*answer;p.frown=.32f-.22f*shock+.52f*answer;
    p.open=.79f+.43f*shock-.17f*answer;p.laugh=.57f*shock-.25f*answer;p.pout=.22f*astonish;
    p.aside=.17f*sn(.131f*t);p.blink=g(t,52,2.2f)+g(t,107,2.35f);
    p.gaze=mix(mix(V(164,20,314),wrist,S(45,51,t)),V(525,318,458),S(98,105,t));
    p.neck(1.37f);
    {
        Local l(s,sized(skull,1.12f));p.head();
        V mahogany=rgb(0x5e280c);
        locks(s,p,mahogany,rgb(0xa04b17),51);
        for(int d:{-1,1})for(int i=0;i<8;i++)lace(s,18,HAIR,mahogany*(.78f+.14f*i),[&](float u){
            return cubic(p.front(3*d,-39-i*.51f,4),V(19*d,-45,82),V(30*d,-55-i*.91f,64),V(36*d+i*d*.69f,-39+.92f*i,58),u);
        },2.25f);
        for(int i=0;i<17;i++)lace(s,12,HAIR,mahogany*(.71f+.41f*noise(i)),[&](float u){
            return cubic(p.front(i-8,-68,2),V((i-8)*1.58f,-84,78),V(i-8,-99,70),V(i*.61f-9,-117+abs(i-9)*.95f,66),u);
        },3.04f,5);
        ring(s,{-75,-29,6},Z,12,2.24f,gold,GOLD,27,Y);
        Local q(s,pose({0,66,-17},-.21f,-.14f,.17f));
        turn(s,{},{{0,91},{13,99},{69,101},{88,82},{89,0}},inkblack,CLOTH,48,{},.94f);
        s.grid(63,9,CLOTH,inkblack,860,125,[&](float u,float v){
            float a=tau*u,r=72+91*v;
            return V(sn(a)*r,5+13*cs(a)+v*v*(14*sn(2*a)+24*pos(sn(a))),cs(a)*r);
        },true);
        ring(s,{0,22,0},Y,101,6.1f,velvet,SILK,47,Z,.95f);
        feather({-82,14,41},{-127-17*recoil,104,-38},1.4f);
    }
    V root=face+V(-21,-131,-27);
    Frame f=pose(root-Y*478,.27f,.11f);
    torso(s,f,479,215,1.1f,rgb(0x383537),gold,.05f);
    s.grid(77,17,LINEN,[&](float u,float v){
        float a=u*tau,r=54+v*(95+31*sn(a*3)+7*cs(18*a));
        return Point(root+V(sn(a)*r,2-71*v-9*cs(11*a)-23*cs(a),cs(a)*r+9),flax,u*700,v*103);
    },true);
    for(int i=0;i<6;i++)s.egg(root+V(12,-74-i*28,143),{7,8,8},gold,GOLD,8,6);
 }
 void fingers(V bend){
    V forward=unit(wrist-bend);
    // Wide scallops, knife pleats and three threads of couched gold.
    Frame cuff=poles(wrist,forward,Y);
    auto edge=[&](float a,float v){
        float pinch=grip*g(cs(a),1,.16f);
        float r=47+19*v+(6*sn(14*a)+4*sn(19*a+v))*sqrt(v)-8*pinch;
        return cuff(r*sn(a),-74+92*v+12*v*sn(9*a)+10*pinch,r*cs(a));
    };
    s.grid(125,19,LINEN,[&](float u,float v){
        return Point(edge(tau*u,v),flax,u*355,v*93);
    },true);
    for(float v:{.13f,.21f,.82f,.93f,1.f})s.tube(136,5,GOLD,v==1.f?flax:gold,[&](float u){return edge(tau*u,v);},1.54f);
    for(int j=0;j<22;j++){
        float a=tau*j/22;
        s.tube(14,4,EMBROIDERY,gold,[&](float u){return edge(a+sn(tau*u)*.092f,.51f+cs(tau*u)*.26f);},1.1f);
    }
    V dir=unit(V(.91f,-.16f-.09f*reach+.28f*tug,.58f));
    Frame hand=poles(wrist,dir,Y);
    Glove g1{s,hand,skin,1.08f,-1};g1.spread=.14f+.14f*tug;
    float f=.56f-.22f*reach-.17f*tug;
    g1.poseHand({f-.08f,f,f+.06f,f+.18f});
    float leap=S(19,51,t);
    V target=edge(.22f,.43f)+V(108,39,45);
    V hold=mix(V(542,126,365),target,leap)+Y*(69*sn(pi*leap));
    Frame hook=poles(hold,unit(V(-1,-.16f,-.11f)),Y);
    Glove g2{s,hook,rgb(0xe59864),1.09f,-1};
    g2.thumb=.64f;g2.spread=.083f;
    g2.poseHand({.23f+grip,.26f+grip,.25f+grip,.28f+grip});
    V p=hook(11,92,0);
    ring(s,p,unit(hook.y-hook.z*.57f),12,2.12f,gold,GOLD,23,Z);
    s.egg(p+V(0,10,0),{8,5,7},rgb(0x4f865d),GEM,16,8);
    V rear=hold+V(367,67+17*tug,-19);
    sleeve(s,rear,hold+X*23,76,velvet,SILK,1.01f,Z,.12f);
    band(s,hold+X*62,hold,47,inkblack,gold);
    for(int j=0;j<3;j++)ring(s,hold+X*(53-j*17),X,50,2.45f,gold,GOLD,28);
 }
 void die(V p,Frame axes,float r){
    Local pose(s,Frame{p,axes.x,axes.y,axes.z});
    int i=0;
    for(V n:{Y,X,Z,-Z,-X,-Y}){
        V x=abs(n.x)<.9f?X:Z,y=cross(n,x);
        int k=++i;
        s.grid(20,20,CREAM,[&](float u,float v){
            float a=2*u-1,b=2*v-1;
            V q=x*a+y*b+n;
            V d=x*clamp(a,-.816f,.816f)+y*clamp(b,-.816f,.816f)+n*.816f;
            return Point((d+unit(q-d)*.184f)*r,flax,u*2*r,v*2*r);
        });
        auto pip=[&](int a,int b){s.egg((x*a*.48f+y*b*.48f+n*.997f)*r,{r*.149f,r*.149f,r*.042f},k==1?velvet:V(20,11,9),PAINT,12,7,Frame{{},x,y,n});};
        if(k&1)pip(0,0);
        if(k>1){pip(-1,-1);pip(1,1);}
        if(k>3){pip(-1,1);pip(1,-1);}
        if(k==6){pip(-1,0);pip(1,0);}
    }
 }
 void spill(int j){
    float start=j?65:62;
    if(t<start)return;
    float u=t-start,hit=j?12.f:13.f;
    float roll=min(u,hit)+min(pos(u-hit),10.f)*.46f+min(pos(u-hit-10),8.f)*.18f;
    V startPt=move(start)+V(-9,-37,13);
    float r=18;
    V p=startPt+V(j?3.9f*roll:-5.3f*roll,0,(j?4.5f:5.6f)*roll);
    float air=sat(u/hit);
    float jump=u<hit?mix(startPt.y-18,0.f,.23f*air+.77f*air*air):u<hit+10?58*4*lin(hit,hit+10,u)*(1-lin(hit,hit+10,u)):u<hit+17?14*4*lin(hit+10,hit+17,u)*(1-lin(hit+10,hit+17,u)):0;
    float phi=(j?1.f:-1.f)*roll*.345f;
    Frame a=pose({},phi*.38f+.71f,mix(phi+.3f,j*pi*.5f,S(hit+10,hit+17,u)),mix(.71f+phi*.88f,pi*.5f,S(hit+9,hit+17,u)));
    float support=(abs(a.x.y)+abs(a.y.y)+abs(a.z.y))*.816f+.184f;
    p.y=jump+support*r-1;
    die(p,a,r);
 }
 void build(){
    float slide=S(0,143,t);
    s.cam=View(s.W,s.H,{178-123*slide,355-53*slide,1280-96*slide},{9,179-18*slide,119},.978f);
    s.shadows(1408,{-771,711,1151},{-80,194,184},1.48f);
    table();
    V shoulder=V(-278+14*reach-32*tug,197-23*reach+21*tug,12+34*reach-19*tug);
    V bend=elbow(shoulder,wrist,V(-.76f,-1.64f,.37f),263,273);
    cavalier(shoulder);
    V dir=unit(wrist-bend);
    sleeve(s,shoulder+Y*41,bend+unit(bend-shoulder)*44,87,rgb(0x8f2415),CLOTH,1.13f,Z,.29f);
    sleeve(s,bend-dir*31,wrist-dir*55,76,inkblack,CLOTH,1.11f,Z,.14f);
    band(s,wrist-dir*87,wrist-dir*61,60,velvet,gold);
    for(int j=0;j<3;j++)ring(s,mix(shoulder,bend,.44f+j*.089f),bend-shoulder,89,4,gold,GOLD,33);
    fingers(bend);spill(0);spill(1);
 }
 V glaze(Surface hit,int x,int y){
    auto [p,n,c,v,u,w,m]=hit;
    if(m==FLAME||m==GLINT)return c;
    V key=unit(s.light.f.p-p);
    float facing=pos(dot(n,key)),view=pos(dot(v,n));
    float shadow=facing>0?s.pcf(p,n,.72f,1.77f):0;
    float q=dot(p-V(-94,302,114),V(.65f,.72f,.117f));
    float shaft=.047f+.953f*S(211,72,abs(q));
    float bounced=pos(dot(n,unit(V(.64f,-.61f,.33f))));
    float cloth=m==LINEN||m==CREAM;
    float warm=m==FACE||m==LIPS;
    float metal=m==GOLD||m==EMBROIDERY||m==GEM;
    float spec=powf(pos(dot(n,unit(key+v))),metal?23.f:cloth?8.f:16.f);
    if(m==CLOTH||m==PLANK)c*=.96f+.11f*wash(u*.042f,w*.179f);
    if(s.control){
        float a=.49f+.51f*pos(n.y)*.34f+.53f*facing*mix(.64f,1.f,shadow);
        return c*a+V(28,25,20)*spec*(.33f+metal);
    }
    V ground(13,7,7);
    V l=V(1.21f,.96f,.74f);
    float f=powf(facing,.94f)*shadow*shaft;
    V under=c*V(.155f,.104f,.095f)+ground*.74f;
    V colour=under+c*(l*(f*1.03f)+V(.17f,.095f,.062f)*(bounced*shaft))+V(21,11,4)*(warm*shaft);
    colour+=V(255,214,128)*(spec*(.18f+.73f*metal+.25f*cloth)*shaft*shadow);
    colour+=V(35,18,9)*sq(1-view)*(.37f+shaft);
    if(warm||m==EYE)colour+=c*V(.16f,.096f,.06f)*g(q,0,90)*view;
    if(m==GOLD||m==GEM)colour+=V(212,149,51)*g(dot(n,v),.43f,.045f)*(.48f+.52f*shaft);
    for(int j=0;j<2;j++){
        V d=V(481+208.f*j,292-106.f*j,-246+32.f*j)-p;
        colour+=c*V(.92f,.38f,.15f)*pos(dot(n,unit(d)))/(1+dot(d,d)*.000023f);
    }
    // Bristle skips over ridges, especially on the lead-white scallops.
    float dry=wash(.26f*u+sn(w*.087f),w*1.08f)+.44f*wash(u*.71f,w*1.74f);
    colour+=V(18,14,9)*(dry*(f+cloth*.31f));
    if(cloth)colour+=V(37,31,22)*S(.44f,.87f,f+.13f*dry);
    float peak=luma(colour);if(peak>201)colour*=((201+62*(1-expf((201-peak)*.019f)))/peak);
    return colour;
 }
 void paint(){
    s.proof([&](Surface a,int x,int y){return glaze(a,x,y);});
    if(s.control)return;
    grade(s,.075f,.29f,5.91f,.24f,.49f);
    vector<V> glow=s.color;
    for(V& c:glow)c*=S(132,229,luma(c));
    glow=s.blur(glow,int(s.w*.014f),2);
    for(int i=0;i<s.w*s.h;i++)s.color[i]+=glow[i]*V(.17f,.114f,.067f);
 }
};
void run(Stage& s){Deal d(s);d.build();d.paint();}
}
