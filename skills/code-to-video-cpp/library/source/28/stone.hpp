#pragma once
#include "tailor.hpp"
namespace incline{
using namespace tailor;
constexpr V paper=rgb(0xffebbe),chalk=rgb(0xfff0cf),brass=rgb(0xb68847),rust=rgb(0x9c3621),bark=rgb(0x975933),
            soot=rgb(0x382c2c),iron=rgb(0x403939),inkblack=rgb(0x241d25),olive=rgb(0x61604b),coat=rgb(0x424b50),brick=rgb(0xb76039),
            skin=rgb(0xf1b980),smoke=rgb(0xb6a78b),fog=rgb(0xe4cd9c);
constexpr float hill=.184f;
float radius(float z){return 379-63*sq(z/300);}
constexpr float bands[4]={-271,-111,111,271};
struct Rolling{
    float t,haul,travel,tilt,height;
    Frame drum;
    Rolling(float t):t(t),haul(S(36,69,t)){
        float run=pos(t-72);
        travel=61*g(t,20,9.2f)-24*g(t,35,5.1f)+189*haul-.69f*sq(run);
        tilt=.053f*sn(.16f*t)*g(t,19,18)+.354f*window(39,69,71,87,t)-.127f*g(t,91,4)+.081f*g(t,99,3);
        height=379;
        for(int j=-32;j<=32;j++){
            float p=j*9.375f;
            height=max(height,radius(p)*cs(tilt)+p*sn(tilt));
        }
        for(float z:bands){
            float w=abs(z)>201?18:26;
            for(int j=-8;j<=8;j++){
                float h=z+w*j/8;
                height=max(height,(radius(h)+10+2*cs(pi*j/16))*cs(tilt)+h*sn(tilt));
            }
        }
        V c=V(-545,height+1,-83)+yaw(X,-.49f)*travel;
        drum=pose(c,-.49f,tilt,-travel/379);
    }
    Frame grip(float d){
        float h=d*111,a=.88f+.121f*d,r=radius(h)+10;
        V n=V(sn(a),cs(a),0),e=V(cs(a),-sn(a),0);
        V y=unit(-e-n*.078f);
        return drum.child(poles(n*(r+26)+Z*h,y,n));
    }
    void draw(Stage&s){
        Local l(s,drum);
        // Crown each stave around a common rolling radius. Leave a fine sink
        // at each join. Its width stays visible across the turn.
        for(int i=0;i<24;i++){
            float a=i*tau/24;
            V c=mix(rgb(0xb36632),rgb(0xe7b869),noise(i,8));
            s.grid(8,23,PLANK,[&](float u,float v){
                float z=600*v-300,t=a+tau*u/24;
                float r=radius(z)-6*S(.34f,.49f,abs(u-.5f))+.81f*sn(u*29+5*v);
                return Point({r*sn(t),r*cs(t),z},c,u*99,v*600);
            });
            for(int j=0;j<3;j++)lace(s,16,LINE,bark,[&](float u){
                float z=567*u-281,t=a+.041f+j*.065f+.004f*sn(12*u+j);
                return V(sn(t),cs(t))*radius(z)+Z*z;
            },1.9f,5);
        }
        for(float d:{1.f,-1.f}){
            s.grid(103,20,PLANK,[&](float u,float v){
                float a=u*tau,x=316*v*sn(a),y=316*v*cs(a),line=ridge(y/55.f);
                V c=mix(rgb(0xce8d45),rgb(0xe0ab60),noise(int(floorf(y/55)),7));
                return Point({x,y,d*295},c,x,y);
            },true);
            for(int j=-5;j<=5;j++){
                float y=55*j,w=sqrt(311*311-y*y);
                s.stick({-w,y,d*296},{w,y,d*296},1.94f,soot,LINE,6);
            }
            for(float r:{283.f,307.f,318.f})ring(s,Z*(d*298),Z,r,r<300?6:8,r<300?bark:iron,r<300?PLANK:METAL,77,Y);
            // A turning cooper's mark, with a round bung at one end.
            for(int j=0;j<2;j++)ring(s,{0,0,d*299},Z,184-21*j,4.1f,soot,LINE,74,Y);
            for(int j=0;j<5;j++)for(int k=0;k<=j;k++){
                V p(48*(k-.5f*j),-108+42.f*j,d*301);
                s.egg(p,{21,23,4},soot,LINE,13,7);
            }
            for(float b:{1.f,-1.f})s.grid(12,4,LINE,soot,92,41,[&](float u,float v){
                return V(b*(4+89*u),75+52*u+41*(v-.5f)*sn(pi*u),301*d);
            });
            s.egg({131,-176,303*d},{37,37,21},iron,METAL,18,9);
            s.egg({131,-176,319*d},{23,23,9},paper,PLANK,17,9);
        }
        for(float z:bands){
            float w=abs(z)>201?18:26;
            s.grid(99,7,METAL,[&](float u,float v){
                float a=u*tau,h=z+(2*v-1)*w,r=radius(h)+10+2*sn(v*pi);
                return Point({r*sn(a),r*cs(a),h},iron,2044*u,v*2*w);
            },true);
            for(float d:{-1.f,1.f})ring(s,Z*(z+w*d),Z,radius(z+w*d)+9,3.7f,brass,METAL,84,Y);
            for(int i=0;i<19;i++){
                float a=tau*i/19;
                V p=V(sn(a),cs(a))*(radius(z)+13)+Z*z;
                s.egg(p,{9,9,9},brass,METAL,9,5);
            }
        }
    }
};
struct Porter{
 Stage&s;float t,haul,effort,crouch,loose,fall,thud,bounce,settle;
 Rolling cask;
 Frame chest,face;
 V root,head;
 Frame slope=pose({},0,0,hill);
 V loads[9];
 Porter(Stage&s):s(s),t(s.t),haul(S(35,68,t)),effort(.68f*g(t,20,9)+window(39,60,70,81,t)),crouch(g(t,35,9)),loose(S(71,89,t)),fall(sq(S(80,105,t))),thud(g(t,104,3.36f)),bounce(g(t,110,5)),settle(S(109,141,t)),cask(t){
    root={226+57*effort-68*crouch+154*loose+117*fall,422+45*effort-39*crouch-12*loose-296*fall-21*thud+47*bounce,66+25*haul+53*fall};
    float lean=.48f-.43f*effort+.16f*crouch-.86f*loose+.22f*fall+.44f*settle;
    V up=unit(V(-sn(lean),cs(lean),.13f+.13f*fall));
    chest=poles(root,up,unit(V(-.84f+.19f*fall,.1f,.43f+.27f*fall)));
    head=chest(1,510,68)+V(-35,13+17*sn(t*.166f),29);
    face=pose(head,-.94f+.21f*effort-.24f*loose+.81f*settle,.14f-.46f*effort+.12f*crouch-.39f*loose+.56f*fall+.18f*thud-.45f*settle,.17f*sn(t*.121f)-.24f*thud);
    loads[0]=root-Y*114;
    // Find the low edge of each iron band as it crosses the crown. The
    // steepest tip brings the outer hoop into play and unloads its neighbour.
    for(int i=0;i<4;++i){
        float z=bands[i],w=abs(z)>201?18:26;
        V low(0,1e4f);
        for(int j=-8;j<=8;j++){
            float h=z+w*j/8;
            V p=roll(V(0,-radius(h)-10-2*cs(pi*j/16),h),cask.travel/379);
            p=cask.drum(p);
            if(p.y<low.y)low=p;
        }
        loads[5+i]=low;
    }
 }
 void cap(){
    float leap=window(100,110,111,123,t),slip=window(114,124,128,137,t),tip=S(129,137,t);
    Frame hat=pose({-4-7*leap,58+80*leap+4*tip,-7+26*leap+2*slip},.16f*sn(t*.17f),-.054f+.58f*leap+.36f*slip-.069f*tip,-.11f+.48f*leap);
    Local l(s,hat);
    turn(s,{},{{-14,79},{-10,81},{2,84},{11,85},{18,94},{29,97,-4},{41,94,-7},{57,78,-17},{63,35,-20},{64,1,-21}},coat,CLOTH,51,{},.92f);
    ring(s,Y*8,Y,83,3.6f,soot,LINE,45,Z,.92f);
    ring(s,-Y*8,Y,80,3.1f,soot,LINE,45,Z,.92f);
    for(float side:{-1.f,1.f})s.egg({77*side,-2,18},{8,8,7},brass,METAL,14,7);
    s.egg({0,65,-13},{11,7,11},rust,CLOTH,14,7);
    for(int j=0;j<8;j++){
        float a=tau*j/8;
        lace(s,17,LINE,inkblack,[&](float u){
            return V(sn(a)*(96*cs(u*1.47f)),27+36*sn(1.5f*u),92*cs(a)*cs(u*1.47f)-16*u);
        },1.74f,5);
    }
    auto peak=[&](float u,float v){
        float x=u*2-1,h=sqrt(pos(1-x*x));
        return V(x*79,-7-17*v-5*x*x,19+56*h+54*v*h);
    };
    s.grid(42,10,PLANK,soot,175,68,peak);
    lace(s,45,LINE,soot,[&](float u){return peak(u,1.f);},1.9f,6);
 }
 void expression(){
    Player p{s};p.skull=face;p.wide=1.07f;p.bridge=1.23f;p.age=.76f;p.makeup=.1f;p.skin=skin;p.flush=rgb(0xbc5739);p.rouge=rgb(0x8e4232);p.brow=soot;p.iris=olive;p.sclera=chalk;
    p.gaze=mix(mix(cask.drum.p+V(107,212,143),V(-683,224,604),fall),V(0,461,2204),S(132,138,t));
    p.frown=.55f+.7f*effort-1.31f*loose+.84f*settle;
    p.arch=-.24f+.79f*loose+.33f*bounce-.71f*settle;
    p.smile=-.57f+.13f*effort-.29f*settle;
    p.open=1.11f-.74f*effort+.36f*loose-.15f*settle;
    p.pout=.08f+.65f*window(72,81,112,134,t);
    p.laugh=.07f+.22f*effort+.51f*window(73,81,106,118,t);
    p.blink=sat(g(t,25,2.2f)+g(t,64,4.31f)+g(t,104,3.21f)+g(t,126,2.73f));
    p.breath=.44f*effort;
    p.root=chest(0,293,44);p.neck(2.2f);
    Local l(s,sized(face,1.57f));
    p.head();
    for(float d:{-1.f,1.f}){
        for(int j=0;j<7;j++){
            lace(s,19,HAIR,soot,[&](float u){
                return cubic(p.front(d*4,-34-1.4f*j,5),V(27*d,-38-j*.68f,96),V(52*d,-52-j*.64f,74),V((43+2*j)*d,-45+10*sn(.224f*t)-6*j,49+2*j),u);
            },5.34f,6);
        }
        for(int j=0;j<6;j++){
            s.egg({d*(77+5*sn(j)),21-7.f*j,-10*j+14.f},{11,14,11},soot,HAIR,12,9);
        }
    }
    cap();
 }
 void body(){
    s.egg(root,{199,126,147},coat,CLOTH,26,14,chest);
    Local l(s,chest);
    auto jacket=[&](float a,float v){
        float w=section(v,{{0,.87f},{.22f,1},{.47f,.97f},{.83f,.88f},{.92f,.76f},{1,.39f}});
        float y=417*v-53;
        float q=sn(a*17+sn(7*v+a))+sn(21*v+3*cs(7*a));
        return V((213*w+7*q)*sn(a),y+9*sn(4*a+v),(158*w+9*q)*cs(a)+44*sn(v*pi));
    };
    s.grid(94,43,SILK,[&](float u,float v){
        float a=(u-.5f)*tau;
        V q=jacket(a,v);
        float placket=.061f+.22f*S(.55f,.99f,v);
        V c=abs(a)<placket?chalk:rust;
        return Point(q,c,a*181,v*419);
    },true);
    for(float d:{1.f,-1.f}){
        lace(s,27,CLOTH,chalk,[&](float u){return jacket(d*(.28f+.38f*u),1-u*.46f)+Z*6;},16,7);
        lace(s,37,LINE,inkblack,[&](float u){return jacket(d*(.063f+.22f*S(.54f,1,u)),u)+Z*4;},4.2f,5);
    }
    for(int i=0;i<5;i++)s.egg(jacket(.109f,.17f+i*.14f)+Z*6,{11,11,8},brass,METAL,11,7);
    band(s,{0,319,7},{0,373,26},103,chalk,soot,CLOTH);
    for(float d:{-1.f,1.f})s.egg({26*d,324,105},{39,24,31},inkblack,CLOTH,13,8,pose({},0,0,d*.24f));
    s.egg({0,329,124},{19,17,13},soot,CLOTH,11,6);
    s.tube(79,6,LINE,soot,[&](float u){return jacket(tau*u,.12f);},17);
 }
 void leg(int side){
    float d=side;
    V hip=root+chest.x*(d*102)-Y*21;
    float slide=S(80+(side>0?3:0),105,t);
    V foot(197-d*99+64*slide-49*fall,5+38*g(t,94+d*2,5),d*133+62+63*slide);
    foot.x-=d*58*slide;
    V ankle=foot+Y*82;
    V knee=elbow(hip,ankle,unit(V(-1,.55f,d*.36f)),252,228);
    V a=unit(knee-hip),b=unit(ankle-knee);
    sleeve(s,hip-a*59,knee+a*74,112,coat,CLOTH,.71f,Z);
    sleeve(s,knee-b*61,ankle+b*33,82,coat,CLOTH,.81f,Z);
    band(s,ankle-b*31,ankle+b*11,59,soot,inkblack,CLOTH);
    s.egg(knee,{73,78,74},coat,CLOTH,18,11);
    boot(s,foot,-1.03f-.12f*d,soot,.88f);
    loads[side>0?1:2]=foot;
 }
 // Shortest rotation of the entire palm. The fingers and the back of
 // the hand can point nearly opposite ways during the sweep to the visor.
 Frame rollWrist(Frame a,Frame b,float u){
    if(u<=0)return a;
    if(u>=1)return b;
    V spin=cross(a.x,b.x)+cross(a.y,b.y)+cross(a.z,b.z);
    float cosine=clamp((dot(a.x,b.x)+dot(a.y,b.y)+dot(a.z,b.z)-1)*.5f,-1.f,1.f);
    float angle=u*acosf(cosine);
    V axis=unit(spin);
    auto step=[&](V k){return k*cs(angle)+cross(axis,k)*sn(angle)+axis*(dot(k,axis)*(1-cs(angle)));};
    return {a.p,step(a.x),step(a.y),step(a.z)};
 }
 void arm(int d){
    V shoulder=chest(167*d,281,38);
    Frame pick=cask.grip(d);
    Frame old=Rolling(73).grip(d);
    float go=S(72,91,t);
    V high(145+278*d,932-30*d,291+286*d);
    V floor=d>0?V(870,52,328):V(103,225,-169);
    V p=mix(mix(pick.p,old.p,S(72,76,t)),high,go);
    p=mix(p,floor,fall)+V(0,41*bounce-11*settle,0);
    if(d>0)p+=V(116,0,157)*g(t,97,3.1f);
    float brush=d<0?S(113,126,t):0;
    p=mix(p,face(-140,-16+76*S(129,136,t),243),brush);
    V lift=mix(unit(V(-1,1,d*.4f)),unit(V(d*.85f,d>0?-.077f:-.52f,.65f)),fall);
    V y=unit(mix(pick.y,lift,S(72,86,t))),out=unit(mix(pick.z,unit(V(.1f,1,.48f)),S(72,95,t)));
    Frame salute=poles(p,face.dir(V(.77f,.67f,-.5f)),face.dir(V(-.28f,.39f,.87f)));
    Frame hand=rollWrist(poles(p,y,out),salute,brush);
    V bend=elbow(shoulder,p,unit(V(.26f-2.f*brush,-1,d*.83f)),282,253);
    V a=unit(bend-shoulder),b=unit(p-bend);
    sleeve(s,shoulder-a*41,bend+a*46,91,chalk,CLOTH,1.1f,Z,.09f);
    sleeve(s,bend-b*32,p-b*44,74,chalk,CLOTH,.89f,Z,.19f);
    band(s,p-b*90,p+b*5,51,rust,soot,EMBROIDERY);
    s.egg(p,{34,34,34},skin,FACE,16,9);
    Glove h{s,hand,skin,1.08f,float(d)};h.thumb=.68f-.21f*loose;h.spread=.096f+.22f*loose;
    float curl=.21f+.09f*effort+.22f*settle-.16f*loose;
    if(d>0){
        curl=mix(curl,.16f,fall);
        h.thumb=mix(h.thumb,.16f,fall);
        h.spread=mix(h.spread,.19f,fall);
    }
    h.poseHand({curl,curl+.03f,curl+.08f,curl+.14f});
    loads[d>0?3:4]=hand(0,106,-13);
 }
 void draw(){
    Local l(s,slope);
    cask.draw(s);leg(-1);leg(1);body();arm(-1);arm(1);expression();
 }
};
struct Lane{
 Stage&s;Porter actor;
 float t,push;
 Lane(Stage&s):s(s),actor(s),t(s.t),push(S(75,139,t)){}
 V onHill(float x,float h,float z){return actor.slope(x,h,z);}
 void paving(){
    Local grade(s,actor.slope);
    box(s,{0,-41,-73},{4413,29,1825},smoke,STONE);
    for(int i=0;i<16;i++)for(int j=-12;j<=11;j++){
        int key=i*31+j;
        float width=208;
        V p(width*(j+.5f*(i%2)),-1.5f+randpm(j,i)*1.96f,-916+i*123);
        V c=mix(rgb(0xb49872),fog,noise(j,i));
        s.grid(7,5,STONE,[&](float u,float v){
            float x=2*u-1,z=2*v-1;
            V a=p+V(x*(104-6*sq(z))+randpm(key,6)*2,-13*(sq(sq(sq(x)))+sq(sq(z)))+.88f*sn(x*7+z*4),z*(61-4*sq(x)));
            return Point(a,c,201*u+key,127*v);
        });
    }
    box(s,{0,129,-1001},{5100,183,149},rgb(0xb79868),ARCH);
    for(int j=-15;j<=15;j++){
        V p(j*279,303,-983);
        box(s,p,{139,52,177},mix(smoke,chalk,noise(j,91)),BLOCK);
        box(s,p+Y*52,{139,11,169},smoke,STONE);
        box(s,p-Y*83,{139,11,155},bark,STONE);
    }
    for(int i=-9;i<=9;i++){
        float x=i*334;
        turn(s,{x,334,-951},{{0,71},{11,69},{23,41},{54,29},{112,48},{139,47},{179,24},{208,33},{216,61}},smoke,ARCH,17);
    }
    box(s,{0,560,-951},{4320,21,92},smoke,ARCH);
    box(s,{0,583,-951},{4320,5,93},chalk,BLOCK);
 }
 void district(){
    s.grid(12,9,SKY,fog,6900,3100,[&](float u,float v){return V(15400*(u-.5f),-1739+6718*v,-7671);});
    for(int row=0;row<3;row++){
        float z=-5310+1417*row;
        for(int i=-6;i<=6;i++){
            int m=row*16+i;
            V p(i*835+389*randpm(row,5),-1495,z+143*randpm(m,7));
            float h=2170+170*row+621*noise(m,4)+.19f*p.x;
            V wall=mix(rgb(0xb59368),fog,noise(m,6));
            float dx=383+55*randpm(m,41);
            box(s,p+Y*(h*.5f),{dx,h*.5f,321},wall,ARCH);
            box(s,p+Y*h,{dx+21,46,354},olive,PLANK);
            for(float d:{-1.f,1.f}){
                s.grid(4,5,TILE,brick,678,697,[&](float u,float v){
                    return p+V(d*(dx+34)*(1-u),h+44+311*u,741*(v-.5f));
                });
            }
            box(s,p+V(-73,h+319,58),{46,143,67},wall,ARCH);
            box(s,p+V(-73,h+451,58),{58,33,71},olive,ARCH);
            for(int x=-1;x<=1;x++)for(int j=0;j<3;j++){
                V q=p+V(x*221,h-296-j*438,323);
                box(s,q,{73,138,16},j%2==0?olive:soot,GLASS);
                box(s,q-Y*132,{92,13,31},chalk,BLOCK);
                box(s,q+Z*18,{5,137,6},smoke,BLOCK);
                box(s,q+Z*18+Y*39,{76,9,4},smoke,BLOCK);
            }
        }
    }
    // A laundry line spans the gap between two streets.
    for(int i=0;i<2;i++){
        auto path=[&](float u){return V(-2991+5684*u,1784+i*179+231*u-706*sn(pi*u),-1791-372*i-164*sn(pi*u));};
        s.tube(29,6,LINE,soot,path,4.f);
        for(int j=0;j<12;j++){
            float h=.11f+j*.071f,width=.042f+.017f*noise(j,i),len=166+134*noise(i,j);
            s.grid(11,9,LINEN,j%2?chalk:smoke,width*5722,len,[&](float u,float v){
                float q=.059f*t+j+u*7-v*4;
                return path(h+width*u)+V(24*sn(q)*v,-len*v+17*sn(q)*v,38*sn(q*.55f)*v+8*sn(u*14+j));
            });
        }
    }
 }
 void lamps(){
    for(int i:{-1,1}){
        V p=onHill(i<0?-1794:1295,0,-733);
        turn(s,p,{{0,87},{47,89},{84,64},{215,52},{263,69},{278,55},{334,29},{1235,21},{1262,46},{1311,27},{1362,81},{1373,93}},iron,METAL,17);
        turn(s,p,{{1374,89},{1596,117}},paper,LAMP,6);
        for(int j=0;j<6;j++){
            float a=tau*j/6;
            V d(sn(a),0,cs(a));
            s.stick(p+Y*1374+d*89,p+Y*1596+d*117,7,inkblack,LINE,6);
        }
        turn(s,p,{{1594,131},{1627,138},{1703,32},{1729,27},{1751,1}},iron,METAL,8);
        s.egg(p+Y*1742,{23,37,23},brass,METAL,11,9);
    }
 }
 // Reticulation of an ink wash. Split the oily film into islands with a
 // jittered nearest-seed test and deposit ink where two fronts meet.
 float cells(float x,float y,float flux){
    x+=.31f*wash(x*.77f,y*1.1f)+.24f*flux;
    y+=.24f*wash(x*.86f+21,y*.69f)-.29f*flux;
    int u=floorf(x),v=floorf(y);
    x-=u;y-=v;
    float a=7,b=9;
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
        float du=x-i-.5f-.41f*randpm(u+i,v+j,3),dv=y-j-.5f-.41f*randpm(u+i,v+j,7);
        float q=du*du+dv*dv;
        b=min(b,max(a,q));a=min(a,q);
    }
    float seam=sqrt(b)-sqrt(a);
    return S(.227f,.039f,seam)+.26f*S(.056f,.012f,seam)-.39f*bell(a*2.9f);
 }
 V washstone(Surface a){
    auto[p,n,c,v,u,w,m]=a;
    if(m==SKY)return mix(chalk,rgb(0xe2cda7),S(312,2776,p.y));
    V L=unit(s.light.f.p-p);
    float key=pos(dot(n,L)),rim=1-pos(dot(n,v)),spec=pos(dot(n,unit(v+L)));
    float vis=key>0?s.pcf(p,n,2.73f,1.53f):0;
    float shade=1-(.13f+.72f*key*vis+.13f*key+.081f*pos(n.y));
    float far=S(-461,-2612,p.z);
    if(m==LAMP||m==GLINT)return chalk*1.11f;
    V a0=actor.slope.inverse(p);
    float pressure=0;
    V n0=actor.slope.inverse(n);
    for(int i=0;i<(a0.y<104?9:5);i++){
        V gap=a0-actor.loads[i];
        float near=sq(i<3?129:i<5?109:94);
        float dist=dot(gap,gap);
        if(dist>=near)continue;
        float weight=i<5?1:S(61,4,actor.loads[i].y);
        pressure=max(pressure,weight*(1-dist/near)*(.49f+.51f*abs(dot(n0,unit(gap)))));
    }
    float stroke=wash(.31f*u,.34f*w),broad=wash(.018f*u,.018f*w);
    float tooth=wash(.083f*u,.169f*w)+.41f*stroke;
    float grain=.51f+.28f*tooth+.24f*broad;
    float h=abs(sn(.41f*w+.24f*u+.87f*tooth));
    float crayon=pressure*S(.15f,.77f,h+.47f*grain)+S(.71f,.94f,rim+stroke*.067f)*.68f;
    crayon+=.31f*S(.81f,.94f,h+.089f*tooth)*S(.65f,.91f,shade);
    float colour=1-luma(c)/216.f;
    float darkness=.47f*shade+.59f*colour+.061f*tooth+.13f*rim;
    if(m==PLANK)darkness+=.091f*wash(.017f*u,.157f*w);
    if(m==STONE||m==ARCH)darkness-=.081f;
    if(m==CLOTH)darkness+=.048f*sn(.086f*u+.41f*sn(.17f*w));
    if(m==METAL)darkness-=.43f*powf(spec,17.f)*vis;
    if(m==LINE)darkness=.97f;
    if(!s.control){
        float x=u*.044f,y=w*.052f;
        float channel=cells(x,y,grain);
        float load=S(-.08f,.35f,darkness)*S(1.17f,.77f,darkness);
        if(m==FACE)load*=.49f;
        if(m==EYE||m==IRIS||m==LIPS)load=0;
        darkness+=load*(.205f*channel+.148f*broad+.109f*tooth);
    }
    if(m==FACE)darkness=darkness*.87f-.056f;
    darkness=sat(darkness+.34f*crayon);
    V out=mix(chalk,inkblack,darkness);
    V tint=c-white*luma(c);
    out+=tint*(.32f+.31f*(1-darkness));
    if(m==EYE||m==LIPS)out=mix(out,c,.56f);
    if(m==LASH||m==LINE)out=mix(out,inkblack,.66f);
    out=mix(out,paper,.74f*far+.25f*S(-453,-930,p.z)*(1-far));
    return out;
 }
 void print(){
    s.cam=View(s.W,s.H,{381+11*push,1067-463*push,2541-337*push},{-128+499*push,567-113*push-43*S(114,132,t),78},.972f+.168f*push-.059f*g(t,108,9));
    s.shadows(1360,{-1233,1824,1244},{-24,398,-84},.79f);
    s.def=paper;
    district();paving();lamps();actor.draw();
    s.proof([&](Surface a,int,int){return washstone(a);});
    auto p=s.blur(s.color,1,1);
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;
        float dark=0,z=s.z[i];
        if(x>1&&x<s.w-2&&y>1&&y<s.h-2){
            for(int d:{1,-1,s.w,-s.w}){
                float m=z-s.z[i+d];
                dark=max(dark,S(.026f,.074f,m/max(z,1e-6f)));
            }
        }
        float grain=randpm(x,y)+.57f*wash(x*.39f,y*.38f);
        V q=mix(s.color[i],p[i],.34f);
        q=mix(q,inkblack,dark*(.84f+.16f*grain)*S(.000265f,.000353f,z));
        s.color[i]=q*(1-.46f*s.contact(x,y))+V(7,6,5)*grain;
    }
 }
};
void run(Stage&s){Lane l(s);l.print();}
}
