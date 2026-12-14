#pragma once
#include "tailor.hpp"
namespace arabesque{
using namespace tailor;
constexpr V gold=rgb(0xe4ae59),ivory=rgb(0xffefd0),rose=rgb(0xfc808d),green=rgb(0x375f58),sky=rgb(0x90d4df),dress=rgb(0x489da3),peach=rgb(0xffbc92),ink=rgb(0x451e27);
struct Day{
 Stage&s;float t,a,b,c,wave;
 Day(Stage&s):s(s),t(s.t),a(S(0,76,t)),b(S(45,88,t)),c(S(87,119,t)),wave(sn(t*.088f)){}
 void flower(V p,float r,V pigment,Frame frame={}){
    Local f(s,Frame(p,frame.x,frame.y,frame.z));
    for(int j=0;j<8;j++){
        float rot=j*2.403f,rad=1-.076f*j;
        s.grid(5,3,PETAL,[&](float u,float v){
            float h=(v-.5f)*1.56f+rot+u*.45f;
            float d=r*rad*(.1f+.92f*u*(1-.86f*sq(v-.5f)));
            return Point({d*sn(h),d*cs(h),r*(j*.039f+u*(.18f+.07f*j)+.15f*sn(pi*u))},mix(pigment*.74f,mix(pigment,ivory,.29f),u),u*r,v*r);
        });
    }
    s.egg(Z*r*.63f,{r*.21f,r*.21f,r*.18f},gold,PETAL,8,5);
 }
 void scroll(Frame f,float r,V pigment,float gauge){
    Local l(s,f);
    auto curve=[=](float u){
        float a=2.24f*pi*u;
        return V(r*(1-.94f*u)*sn(a),r*(1-.94f*u)*cs(a),r*.083f*sn(pi*u));
    };
    s.tube(43,8,METAL,pigment,curve,[&](float u){return gauge*(1-.52f*sn(pi*u));});
    s.tube(43,6,GOLD,gold,[&](float u){return curve(u)+Z*(gauge*(1-.52f*sn(pi*u)));},gauge*.19f);
    s.egg(curve(1),{gauge*1.5f,gauge*1.5f,gauge*1.3f},gold,GOLD,11,7);
 }
 void grotto(){
    // Pierced rocaille behind the stand. Each rib grows from the last spiral.
    Local arch(s,pose({-899,1166,-619},.24f,-.17f,-.23f));
    scroll(pose({-164,101,0},.23f,0,-.49f),293,green,24);
    scroll(pose({255,-151,0},-.16f,.1f,2.5f),266,green,19);
    auto vine=[&](float u){
        return cubic(V(-445,356,42),V(357,380,24),V(-206,-246,74),V(514,-234,18),u);
    };
    s.tube(62,12,METAL,green,vine,28);
    s.tube(61,7,GOLD,gold,[&](float v){return vine(v)+Z*28;},5.3f);
    for(int j=0;j<25;j++){
        float v=.02f+.038f*j;V p=vine(v);
        V along=unit(vine(v+.002f)-p),side=unit(cross(along,Z));
        for(float d:{-1.f,1.f}){
            float L=58+49*noise(j,182);
            auto fn=[&](float u,float v){return p+along*(u*L)+side*(d*(31*sn(pi*.69f*u)+49*u)+36*(v-.5f)*sn(pi*u))+Z*(19+26*sn(pi*u)-14*abs(v-.5f));};
            s.grid(7,4,LEAF,j%3==0?gold:rgb(0x89a362),2,2,fn);
            lace(s,8,GOLD,gold,[&](float u){return fn(u,.5f);},2.6f,4);
        }
        if(j%4==1)flower(p+Z*44,38+21*noise(j,5),j%8==1?rose:ivory);
    }
    auto shell=[&](float u,float v){
        float a=(u-.5f)*2.68f;
        float r=192*v*(1+.043f*cs(22*pi*u));
        return V(124+r*sn(a),-176+r*cs(a),37+v*42+v*11*cs(22*pi*u)-31*sn(pi*v));
    };
    s.grid(114,17,LINEN,ivory,211,191,shell);
    for(int i=0;i<=11;i++)lace(s,18,GOLD,gold,[&](float v){return shell(i/11.f,v)+Z*2;},4.5f);
    s.tube(99,6,GOLD,gold,[&](float u){return shell(u,1);},4);
    s.egg({124,-177,85},{21,21,21},ivory,PEARL,14,8);
 }
 void garden(){
    grotto();
    // The lower stair turns back on itself beneath a curled handrail.
    auto rail=[](float u){
        float a=u*pi*1.63f-1.36f;
        return V(-1359+sn(a)*1307,838-601*u,-922+1271*cs(a));
    };
    for(int i=0;i<33;i++){
        float u=i/32.f;
        V p=rail(u),q=rail(u+.001f);
        Frame f=lateral(p,q-p);
        box(s,p-Y*713+f.z*452,{116,83,455},ivory,BLOCK,f);
        if(i%2==0)turn(s,p,{{-669,94},{-627,93},{-602,61},{-542,46},{-482,66},{-446,69},{-348,38},{-167,27},{-95,55},{-85,61},{-57,50},{-24,81}},ivory,BLOCK,13);
    }
    s.tube(96,10,BLOCK,ivory,rail,59);
    for(float d:{-1.f,1.f})s.tube(96,7,GOLD,gold,[&](float u){return rail(u)+Y*(45*d);},9);
    // Curved front screen, including one large openwork shell in the approach.
    for(int j=0;j<6;j++){
        V p(-1020+407.f*j,371.f-38*j,731-68.f*j);
        Frame f=pose(p,.19f);
        scroll(f,202,green,18);
        scroll(f.child(pose({28,-256,0},0,0,pi)),146,green,13);
        flower(p+V(0,8,6),47,rose);
        for(int i=0;i<3;i++)s.tube(17,6,METAL,green,[&](float u){
            return f((-164+64*i)*sn(pi*u),128-462*u,7+61*sn(u*pi));
        },8);
    }
    scroll(pose({-1101,801,1180},.31f,-.06f,.32f),339,green,26);
    for(int j=0;j<4;j++)scroll(pose({-1426+177.f*j,538+53.f*j,1107},.16f,-.38f,.2f*j),128,green,14);
    for(int j=0;j<3;j++){
        float x=(j==0?-1680:j==1?1412:2530);
        V root(x,-128,-2196+431*j);
        s.tube(25,13,PLANK,rgb(0x775534),[&](float u){return root+V(247*sn(u*6+j),2641*u,197*sn(u*9));},[&](float u){return 181-137*u;});
        for(int i=0;i<11;i++){
            float u=.36f+.048f*i;
            V base=root+V(247*sn(u*6+j),2641*u,197*sn(u*9));
            V end=base+V(randpm(i,j)*1491,650+noise(i+34,j)*540,randpm(j*19,i)*701);
            auto branch=[&](float x){return mix(base,end,x)+V(41*sn(11*x+i),-127,44)*sn(pi*x);};
            s.tube(16,7,PLANK,rgb(0x604832),branch,[&](float v){return 47-42*v;});
            for(int k=0;k<5;k++){
                int seed=i+100*j+300*k;
                V at=branch(.52f+.12f*k)+V(randpm(seed,13)*247,randpm(seed,17)*271,243*randpm(seed,9));
                float r=194+197*noise(seed,86);
                V leaf=mix(rgb(0x16484a),rgb(0x98be6c),noise(seed,361));
                if(seed%7==0)leaf=mix(leaf,rose,.51f);
                s.grid(12,7,SHRUB,[&](float u,float v){
                    float a=u*tau,y=(v-.5f)*pi;
                    V surface(sn(a)*cs(y),sn(y),cs(a)*cs(y));
                    float scallop=1+.109f*sn(5*a+seed)*cs(y*13)+.175f*sn(11*y+3*a)*cs(y);
                    V p=at+surface*V(1.11f,.62f,.79f)*r*scallop+X*(wave*9*v);
                    return Point(p,mix(leaf,ivory,.21f*v),u*5,v*3);
                },true);
                for(int l=0;l<67;l++){
                    float rr=46+noise(l,seed)*124;
                    V off=unit(V(randpm(seed,45+l),randpm(seed,l+3),noise(seed,l+2)))*r;
                    V p=at+off*V(1.13f,.71f,1.32f)+X*(sn(t*.083f+l)*11);
                    V d=unit(V(randpm(l,seed),.86f,randpm(l+22,seed)*.58f));
                    V across=unit(cross(Z,d));
                    s.grid(4,2,LEAF,[&](float u,float v){
                        return Point(p+rr*(d*(u-.3f)+across*(.43f*(v-.5f)*sn(pi*u))+Z*(.21f*sn(pi*u))),mix(leaf*.61f,ivory,(.12f+.57f*noise(l,seed))*u),u,v);
                    });
                }
            }
        }
    }
    for(int j=0;j<5;j++){
        float x=-3313+j*1319;
        turn(s,{x,-760,-6200},{{0,450},{861,314},{918,342},{1370,223},{1580,355},{1630,324},{1871,277},{2233,231},{2646,138},{2810,23}},rgb(0x637e67),SHRUB,16);
    }
    for(int j=0;j<8;j++){
        V p(-3600+811.f*j,-1340,-4720);
        turn(s,p,{{0,180},{136,187},{223,121},{318,103},{2778,85},{2876,136},{2937,182}},ivory,BLOCK,16);
        box(s,p+Y*2981,{411,79,206},ivory,BLOCK);
        ring(s,p+Y*2857,Y,119,17,gold,GOLD,12);
    }
    s.grid(24,13,SKY,mix(ivory,sky,.74f),36,17,[&](float u,float v){return V((u-.5f)*31000,v*14100-4200,-10211);});
 }
 void wig(Frame skull,Player& p){
    Local space(s,sized(skull,1.055f));
    p.head();V powder=rgb(0xffe6cb);
    s.egg({-8,65,-28},{85,79,88},powder,HAIR,31,18);
    s.egg({8,131,-46},{75,43,83},powder,HAIR,28,17);
    for(float d:{-1.f,1.f})for(int j=0;j<10;j++){
        float a=.16f*j*d;
        V from(65*sn(a),59-19*abs(sn(a)),62*cs(a));
        auto path=[&](float u){
            return cubic(from,from+V(21*d,31,21),V(76*sn(a)+27*d,135+7*sn(a),66*cs(a)),V(59*sn(a),144,-42),u);
        };
        strip(s,15,9,powder*(.94f+.05f*sn(j*3)),HAIR,Z,.94f,[&](float u){return Strip{path(u),11+7*sn(pi*u)};});
        lace(s,17,HAIR,flax(),[&](float u){return path(u)+Z*15;},1.8f,5);
    }
    for(float d:{-1.f,1.f}){
        for(int i=0;i<4;i++){
            float x=d*(72+i*1.4f),y=53-21*i;
            s.tube(24,7,HAIR,powder,[&](float v){float a=tau*1.75f*v;return V(x+(1-v)*12*sn(a),y+(1-v)*11*cs(a),22+v*4);},4.6f);
            s.egg({x,y,-11},{16,14,35},powder,HAIR,18,9);
        }
        s.tube(42,8,HAIR,powder,[&](float v){float a=tau*3.6f*v;return V(d*(71+6*cs(a)+9*v*wave),-12-101*v,-26+7*sn(a));},5);
        s.egg({74*d,-31,7},{5.8f,8.2f,6},ivory,PEARL,12,8);
    }
    for(int j=0;j<5;j++)flower({46+j*9.f,132.f-18*j,42},20-j, j%2?ivory:rose);
    for(int i=0;i<25;i++){
        float a=(i/24.f-.5f)*pi;
        s.egg({81*sn(a),103+12*cs(a*2),69*cs(a)+11},{4.2f,4.5f,4.6f},flax(),PEARL,8,5);
    }
 }
 V flax()const{return V(255,248,230);}
 void frock(Frame f){
    Local space(s,f);
    auto drape=[&](float u,float v){
        float q=u*tau;
        float folds=sn(q*19+v*5+cs(q*3))+sn(q*33-7*v)*.41f;
        float wd=section(v,{{0,699},{.46f,481},{.65f,299},{.695f,129},{.81f,155},{.88f,197},{.959f,187},{1,102}});
        float radius=wd*(1+folds*(.071f-.048f*v));
        return V(sn(q)*radius+(1-v)*sn(v*5)*81+13*wave*(1-v),v*1260+11*sn(11*q+v*19),cs(q)*(.64f*radius)+16*sn(3*q+v*6));
    };
    s.grid(144,64,SILK,[&](float u,float v){
        float a=u*tau;
        V c=cs(a)>.85f?rgb(0xffb1af):dress;
        if(v>.944f)c=ivory;
        return Point(drape(u,v),c,911*u,v*1271);
    },true);
    for(int d:{-1,1})for(int j=0;j<3;j++)s.tube(62,6,j==2?GOLD:LINEN,j==2?gold:ivory,[&](float u){
        float v=.43f+.55f*u;
        return drape(d*(.085f+.004f*j+.009f*sn(47*v)),v)+Z*7;
    },j==1?10:3);
    for(int j=0;j<4;j++)flower({-44+33.f*j,1180+17.f*(j%2),129},27,j%2?rose:ivory);
    for(int i=0;i<23;i++){
        float a=(i/22.f-.5f)*pi;
        s.egg({92*sn(a),1259-33*cs(a),92*cs(a)+8},{6,6,7},ivory,PEARL,9,6);
    }
    for(int i=-1;i<2;i++)s.tube(83,7,GOLD,gold,[&](float u){return drape(u,.699f+.013f*i)+V(sn(tau*u),0,cs(tau*u))*8;},5);
 }
 void fiddle(Frame f){
    Local space(s,f);
    V maple=rgb(0xc24b1f),dark=rgb(0x552619);
    auto width=[&](float v){return section(v,{{0,.1f},{.03f,56},{.11f,93},{.22f,99},{.31f,90},{.371f,80},{.395f,87},{.43f,64},{.5f,52},{.56f,62},{.59f,82},{.612f,73},{.72f,84},{.83f,78},{.973f,39},{1,2}});};
    auto face=[&](float u,float v){float w=width(u);return V(354*u,w*v,19+17*(1-v*v)*sn(pi*u));};
    for(float d:{-1.f,1.f}){
        s.grid(67,23,PLANK,maple,354,194,[&](float u,float v){V p=face(u,v*2-1);p.z*=d;return p;});
        s.grid(67,1,PLANK,dark,354,40,[&](float u,float v){return V(354*u,width(u)*d,19*(v*2-1));});
        s.tube(65,6,GOLD,gold,[&](float u){return face(u,d*.94f)+Z*1.63f;},1.61f);
        s.tube(20,6,LINE,ink,[&](float t){return face(.31f+t*.22f,d*(.44f+.20f*sn(4.68f*t)))+Z*1.84f;},3.1f);
    }
    box(s,{424,0,10},{168,19,16},maple,PLANK);
    box(s,{388,0,32},{158,19,9},ink,PLANK);
    box(s,{154,0,46},{4,35,13},ivory,BLOCK);
    box(s,{49,0,39},{40,21,9},ink,PLANK);
    for(int i=0;i<4;i++){
        float y=(i-1.5f)*8;
        s.stick({49,y,47},{154,y,59},.9f,ivory,METAL,5);
        s.stick({154,y,59},{558,y,37},.83f,ivory,METAL,5);
        V p(523+i*15,(i%2?33.f:-33.f),6);
        s.stick(p,p*V(1,0,1),5,dark,PLANK);s.egg(p,{9,14,9},ink,PLANK,10,6);
    }
    scroll(pose({595,0,11}),21,maple,7);
 }
 void player(V hand,V tip){
    float tipOff=g(t,87,8),turn=S(103,124,t),rise=S(38,76,t);
    V centre(213+32*rise+16*wave,1413-21*tipOff+11*turn,16);
    Frame face=pose(centre,-.48f-.17f*rise+.77f*turn,.24f-.3f*rise+.13f*tipOff,-.21f+.39f*rise-.36f*turn);
    Player p{s};p.root=V(236,1209,-34);p.skull=face;p.skin=rgb(0xffd3b1);p.flush=rgb(0xf0756d);p.rouge=rgb(0xd64952);p.makeup=.63f;p.iris=rgb(0x517776);
    p.brow=rgb(0x67332d);p.age=.06f;p.open=.84f+.163f*rise-.13f*turn;p.arch=.43f*rise+.21f*turn;p.aside=.34f*turn;
    p.blink=g(t,29,2.3f)+g(t,94,2.8f);p.laugh=.14f*rise+.21f*turn;p.smile=.18f+.61f*turn;
    p.gaze=mix(tip,V(851,1430,561),S(97,104,t));p.neck(1.12f);
    wig(face,p);frock(pose({219,0,-31},-.182f,.015f,.024f));
    Frame fiddlePose=pose({243,1276,136},-.24f,-.43f,-.16f-.03f*rise);
    fiddle(fiddlePose);
    for(int d:{-1,1}){
        V shoulder(220+159*d,1182,2);
        V wrist=d<0?hand:fiddlePose(387,-94,18);
        V bend=elbow(shoulder,wrist,V(d,-2,.33f),296,272),axis=unit(wrist-bend);
        sleeve(s,shoulder+Y*38,bend+unit(bend-shoulder)*61,94,dress,SILK,1.22f,Z,.33f);
        sleeve(s,bend-axis*21,wrist+axis*21,47,p.skin,FACE,.08f);
        Frame f=poles(bend,axis,Z);
        auto laceLine=[&](float u,float v){
            float a=u*tau,r=69+43*v+sn(19*a)*9;
            return f(sn(a)*r,-48+v*115+sn(9*a)*20*v,cs(a)*r);
        };
        s.grid(99,13,LINEN,ivory,525,121,laceLine,true);
        for(float q:{.72f,.99f})s.tube(100,5,GOLD,gold,[&](float u){return laceLine(u,q);},1.75f);
        V dir=d<0?unit(cross(unit(tip-hand),Z)):unit(fiddlePose.y+Z*.52f);
        Frame palm=poles(wrist,dir,d<0?unit(tip-hand):Z);
        Glove g1{s,palm,p.skin,.93f,float(d)};g1.spread=.074f;g1.thumb=.81f;
        if(d<0)g1.poseHand({.87f,1.15f,1.2f,1.28f});else g1.poseHand({.56f,.43f,.46f,.56f});
        band(s,wrist-axis*21,wrist+axis*6,34,rose,gold,SILK);
    }
    V across=unit(cross(unit(tip-hand),Z));
    V start=hand+across*71,axis=unit(tip-start);
    s.stick(start-axis*37,tip,4.8f,rgb(0x602c1b),PLANK,10);
    s.stick(start+across*16,tip+across*9,2.5f,ivory,LINEN,7);
    box(s,start,{11,31,9},ink,PLANK,poles({},axis));
    s.egg(tip,{9,11,9},gold,GOLD,11,7);
 }
 void page(V tip){
    float lift=S(7,82,t),catchDown=S(78,89,t),hang=S(87,118,t);
    float swing=sn(lift*pi);
    V rest(-701,926,573);
    Frame f=pose(rest,-.38f,-.6f,.18f);
    s.stick(f(0,-108,-24),{-707,0,563},17,green,METAL);
    box(s,f(0,0,-18),{157,137,6},green*.73f,BLOCK,f);
    box(s,f(0,-131,4),{168,9,25},gold,GOLD,f);
    V centre=mix(cubic(rest+Z*54,{-352,1368,626},{-835,1580,266},tip,lift)+V(132*sn(2*pi*lift),65*swing,143*sn(2*pi*lift))+Y*(57*g(t,75,8)),tip,catchDown);
    float flutter=sn(.235f*t)*swing;
    Frame orient=pose(centre,-.38f+1.17f*swing+.36f*flutter+.82f*hang,-.6f+lift*.83f-.44f*hang-.4f*flutter,.18f+lift*5.98f-.33f*hang);
    s.grid(69,49,MUSIC,[&](float u,float v){
        float x=u-.5f,y=v-.49f;
        float z=16*sn(4*x+flutter*2)+5*sn(y*5+7*a)+flutter*22*sn(7*y+wave)+catchDown*(-39*x+29*y)+6*wave*hang;
        float drape=hang*(1-expf(-sq(x*5)))*(1+.12f*wave)*53;
        V p=orient(211*x,241*y-drape,z-3.2f-5.2f*catchDown);
        return Point(p,flax(),u,v);
    });
 }
 void build(){
    float rise=S(0,110,t),h=S(74,143,t);
    s.cam=View(s.W,s.H,{-927+901*rise,853+635*rise,2210-427*rise},{-382+329*rise+63*h,1137+314*rise+8*h+37*g(t,72,13),337-119*rise},.92f+.19f*rise);
    s.shadows(1200,{-1323,3317,2294},{108,1223,68},1.61f);
    garden();
    float play=(1-S(4,45,t))*sn(t*.19f);
    float caught=g(t,84,7);
    V hand(-87+114*(1-a)+37*wave,1081+24*wave+57*a-31*caught,268+43*a);
    float angle=.55f+.19f*play-1.26f*a+.14f*c;
    V tip=hand+unit(V(sn(angle),cs(angle),-.18f))*622;
    player(hand,tip);page(tip);
 }
 V render(Surface p,int x,int y){
    auto [world,n,c,v,u,w,m]=p;
    V light=unit(s.light.f.p-world);
    float key=pos(dot(n,light)),spec=pos(dot(n,unit(light+v))),edge=1-sat(dot(n,v));
    float vis=key>0?s.pcf(world,n,1.26f,1.68f):0;
    float faded=S(270,5600,-world.z);
    bool silk=m==SILK||m==HAIR||m==LINEN,metal=m==GOLD||m==PEARL;
    if(m==SKY)return mix(ivory,sky,S(.3f,.65f,w/17+::ink(u*.63f,w*.8f)*.21f));
    if(m==MUSIC){
        float line=w*5,staff=frac(line)*10;
        if(u>.082f&&u<.905f&&w>.106f&&w<.934f){
            float f=S(.22f,.04f,ridge(staff))*S(2.4f,2.65f,staff)*S(7.48f,7.19f,staff);
            float k=frac(u*7),row=3.1f+noise(int(u*7),int(line))*3.28f;
            float dot=sat(1.4f-sq((k-.42f)*6)-sq((staff-row)*2.5f));
            float stem=S(.058f,.004f,abs(k-.565f))*S(row+.1f,row,staff)*S(row-2.4f,row-2.3f,staff);
            c=mix(c,ink,max(dot,max(stem,f)));
        }
        if(ridge(u)<.012f||ridge(w)<.012f)c=gold;
        return c*(.81f+.28f*key);
    }
    if(m==GLINT)return c;
    float direct=.51f+.53f*key*vis+.06f*n.y;
    if(s.control)return mix(c*direct+V(41,43,48)*(powf(spec,silk?13.f:23.f)*(silk||metal)),ivory,faded*.62f);
    float cloth=silk?.95f:.49f;
    float size=m==LEAF||m==SHRUB||m==PETAL?6.f:m==BLOCK?.026f:.12f;
    float a=u*size,b=w*size;
    float feather=a+1.44f*sn(.63f*b)+.56f*sn(1.77f*b);
    float vein=wash(feather*1.51f,b*.53f)+.46f*wash(feather*3.9f,b*1.3f);
    float rise=spec+.134f*vein;
    V paint=mix(V(238,145,132),c,.891f);
    V out=paint*(V(.64f,.53f,.59f)+V(.55f,.54f,.43f)*(key*(.34f+.66f*vis)))+V(11,14,18);
    if(m==SHRUB||m==LEAF)out*=.73f;
    if(m==LEAF&&u<=1&&w<=1){out+=V(32,23,12)*S(.69f,1,u)*(.8f+.28f*vein);}
    out+=V(255,227,213)*((.14f+.28f*cloth)*S(.84f,1.09f,rise)*vis+(.04f+.22f*cloth)*sq(edge)*(.61f+.28f*vein));
    if(metal)out+=V(179,164,117)*powf(spec,31.f);
    out+=V(20,18,14)*vein*cloth;
    if(m==FACE)out=mix(out,peach,.1f);
    return mix(out,mix(ivory,sky,.49f),.52f*faded);
 }
 void brush(){
    s.proof([&](Surface a,int x,int y){return render(a,x,y);});
    if(s.control)return;
    grade(s,.107f,.41f,4.9f,.073f,.38f);
    vector<V> original=s.color;
    for(int y=4;y<s.h-4;y++)for(int x=4;x<s.w-4;x++){
        int i=x+y*s.w;
        float body=wash(.18f*x,.18f*y);
        int d=body>0?1:-1;
        float strength=.07f+.34f*S(1500,3500,1/max(s.z[i],1e-6f));
        V pulled=mix(original[i+2*d-2*s.w],original[i+d-3*s.w],.43f);
        s.color[i]=mix(original[i],pulled,strength*(.6f+abs(body)));
    }
 }
};
void run(Stage&s){Day d(s);d.build();d.brush();}
}
