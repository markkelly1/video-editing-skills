#pragma once
#include "tailor.hpp"
namespace tailorhouse{
using namespace tailor;
constexpr V amber=rgb(0xeaba62),silk=rgb(0xb31422),cream=rgb(0xffedc5),oak=rgb(0x703818),jade=rgb(0x28604f),jet=rgb(0x231316),gold=rgb(0xd39536),fur=rgb(0xb96227);
struct Shop{
 Stage&s;float t,rise,pull,resist,turnHead,turnBack;
 V pin,mark,muzzle,eye,pan;
 Frame sphere;
 Shop(Stage& q):s(q),t(s.t),rise(S(3,48,t)),pull(S(42,56,t)),resist(g(t,55,7)+.72f*g(t,76,6)),turnHead(S(81,113,t)),turnBack(S(121,143,t)){
    eye={-319+286*S(0,133,t),319+22*sinT(),1451-121*S(39,143,t)};
    pan={414,287,-366};
    mark={31,91,197};
    pin={-19-73*rise+105*resist,132+88*rise-62*resist-43*turnHead,261+17*resist};
    muzzle={645+63*resist,158+71*resist,734-51*resist};
    V n=unit(unit(V(-144,341,1439)-pan)+unit(V(635,222,734)-pan)),x=unit(cross(Y,n));
    sphere={pan,x,cross(n,x),n};
 }
 float sinT()const{return sn(.041f*t);}
 void panelling(){
    box(s,{0,-60,364},{1119,54,619},oak,PLANK);
    box(s,{0,237,-532},{703,811,47},rgb(0x88442a),WALL);
    for(int i=0;i<7;i++){
        V p(-690+i*223.f,354,-485);
        box(s,p,{9,754,24},oak,PLANK);
        for(int j=0;j<3;j++){
            V q=p+V(113,359-j*284,2);
            box(s,q,{93,131,7},rgb(0x84401d),PLANK);
            box(s,q+Z*7,{83,124,7},rgb(0x653523),PLANK);
        }
    }
    for(int j=0;j<4;j++)box(s,{0,-51+232.f*j,-452},{752,16,31},oak*1.25f,PLANK);
    box(s,{798,321,-381},{52,745,87},oak,PLANK);
    box(s,{918,410,-1847},{1171,1081,28},rgb(0xaaa873),WALL);
    for(int i=0;i<4;i++)box(s,{803+i*97.f,249,-1367},{31,991,31},rgb(0x63452d),PLANK);
    for(int i=0;i<6;i++)box(s,{915,38+178.f*i,-1365},{248,16,42},rgb(0xb78042),PLANK);
    // Reverse room, seen only in the pan.
    box(s,{0,223,1891},{2194,1247,29},rgb(0x325044),WALL);
    for(int i=0;i<18;i++)box(s,{-1105+167.f*i,233,1817},{11,769,27},oak,PLANK);
    for(int j=0;j<5;j++)box(s,{171,44+231.f*j,1797},{1481,17,28},oak,PLANK);
    for(int i=0;i<26;i++){
        float x=-560+noise(i,5)*1800;
        V p(x,288,1712);
        box(s,p+Y*71,{19,82,51},i%3?silk:jade,PLANK);
    }
    // Leaded lights in diagonal cells.
    Frame window=pose({-633,407,-57},1.22f);
    {
        Local w(s,window);
        box(s,{0,0,0},{421,558,16},rgb(0xd0cfb9),GLASS);
        for(int i=-3;i<=3;i++)box(s,{i*134.f,0,22},{8,572,18},oak,PLANK);
        for(int j=0;j<4;j++)box(s,{0,-451+302.f*j,22},{462,13,27},oak,PLANK);
        for(int j=-6;j<=6;j++)for(int k=-5;k<5;k++)for(float d:{-1.f,1.f}){
            V p(79*k,94*j,23);s.stick(p,p+V(79,94*d,0),2.16f,jet,METAL,5);
        }
    }
    for(int j=0;j<4;j++)box(s,{-714+j*126.f,279,767},{17,891,21},oak,PLANK);
    box(s,{-211,436,-410},{256,15,88},oak,PLANK);
    for(int i=0;i<15;i++){
        V p(-437+32.f*i,451,-388);
        float h=171+68*noise(i,19);
        V c=i%3==0?jade:i%2?silk*.74f:rgb(0x854d2b);
        box(s,p+Y*(h*.5f),{14,h*.5f,49},c,CLOTH);
        for(float v:{.12f,.76f,.83f})box(s,p+V(0,h*v,50),{14,2.5f,1.3f},gold,GOLD);
    }
 }
 void velvet(){
    s.grid(101,71,CLOTH,[&](float u,float v){
        float x=(u-.5f)*641,z=24+436*v;
        float y=8+76*g(x,34,184)*g(z,189,108)+18*sn(31*u+v*2)*sn(pi*v);
        y+=g(x,33,62)*g(z,197,48)*(11+13*rise+12*resist);
        return Point({x,max(.1f,y),z},silk,u*656,v*423);
    });
    for(int i=0;i<5;i++){
        V p(283+i*51,-4,113+61.f*noise(i,32));
        V c=i%2?jade:rgb(0x996831);
        turn(s,p,{{0,23},{5,26},{10,26},{14,20},{69,20},{72,25},{79,25},{79,.2f}},gold,GOLD,21);
        for(int j=0;j<18;j++)ring(s,p+Y*(16+2.86f*j),Y,20,1.79f,c,THREAD,23);
    }
    for(int j=0;j<3;j++){
        V p(-405+41.f*j,36,251+37.f*j);
        s.egg(p,{42,42,42},j==0?gold:j==1?jade:silk,THREAD,19,11);
        for(int k=0;k<7;k++)ring(s,p,unit(V(.7f+1.24f*sn(k),1,k*.42f)),42,1.25f,cream,GOLD,25);
    }
    V h(-267,-2,332);
    turn(s,h,{{0,23},{38,18},{46,12},{48,1}},amber,GOLD,21);
    for(int j=0;j<6;j++)ring(s,h+Y*(5+j*5),Y,22.5f-j*.65f,1,gold,GOLD,21);
    for(int j=0;j<7;j++){
        V p(-421+13.f*j,7,164);
        s.egg(p,{19,22,65},rgb(0x983823),CLOTH,10,8);
        s.stick(p,p+V(-5+j*3,94+11*sn(j),10),1.3f,cream,METAL);
        s.egg(p+V(-5+j*3,94+11*sn(j),10),{5,5,5},cream,PEARL,8,6);
    }
 }
 void cat(){
    V body=muzzle+V(119,-3,143);
    s.egg(body,{137,147,183},fur,FUR,31,18);
    s.tube(33,11,FUR,fur,[&](float u){return cubic(body+X*49,body+V(290,3,0),body+V(195,347,4),body+V(110+17*sinT(),201,11),u);},29);
    for(float d:{-1.f,1.f}){
        V paw=muzzle+V(d*87,32-muzzle.y,-39);if(d<0)paw+=V(-67,96,-117)*(S(31,46,t)-S(80,94,t));
        s.egg(paw,{52,39,71},cream,FUR,16,11);
        for(int i=-1;i<=1;i++)s.egg(paw+V(i*24.f,-6,-47),{19,24,34},cream,FUR,12,7);
        sleeve(s,body+X*d*56,paw+Y*3,58,fur,FUR,.13f);
    }
    float twist=.21f*sn(.12f*t)+.32f*resist+.27f*turnHead;
    Frame head=pose(muzzle,-2.923f-.11f*resist,.18f*pull-.11f*resist,twist);
    Local f(s,head);
    Local centre(s,pose({0,64,-103}));
    s.grid(61,42,FUR,[&](float u,float v){
        float a=u*tau,h=(v-.5f)*pi;
        V p=V(sn(a)*cs(h),sn(h),cs(a)*cs(h))*V(147,132,126);
        float stripe=sn(7*a+11*sn(h*1.6f));
        return Point(p,mix(fur*(.92f+.39f*stripe),cream,S(-23,-92,p.y)),a*133,h*144);
    },true);
    for(float d:{-1.f,1.f}){
        V ear(91*d,62,0);
        s.grid(21,18,FUR,[&](float u,float v){
            float a=tau*u,r=68*(1-v*.97f);
            V p=ear+V(sn(a)*r+d*51*v,138*v,cs(a)*r*.71f-14*v);
            return Point(p,cs(a)>.61f?rgb(0xe48964):fur,u*267,v*137);
        },true);
        V eye(d*58,13,111);
        float open=1-.88f*g(t,81,2.8f);
        s.egg(eye,{34,35*open,24},jet,PUPIL,21,13);
        s.egg(eye+Z*3,{31,32*open,25},rgb(0xbab85c),GEM,22,13);
        s.egg(eye+V(d*2,0,21),{14,28*open,12},jet,PUPIL,18,11);
        s.egg(eye+V(-7,11*open,32),{6,6*open,3},cream,GLINT,10,6);
        s.egg({d*29,-45,111},{46,39,33},cream,FUR,21,13);
        for(int i=0;i<5;i++)lace(s,16,FUR,cream,[&](float u){return V(d*(48+129*u),-44+9*i-24*sq(u)+i*9*u,126+23*sn(u*pi));},1.72f,5);
        for(int i=0;i<13;i++){
            V r(d*(75+i*4),-14+77*noise(i,d),74);
            lace(s,7,FUR,fur*1.34f,[&](float u){return r+V(d*44,-34+14*noise(d,i),31)*u;},2.36f,4);
        }
    }
    s.egg({0,-28,141},{19,11,12},rgb(0x7e2923),FACE,13,9);
    s.egg({0,-75,113},{51,12,19},jet,LIPS,14,7);
    s.egg({0,-84,106},{49,14,23},cream,FUR,18,8);
 }
 void stitch(){
    V hole=mark+Y*(3+14*rise+12*resist)+Z*11;
    V d=unit(V(.67f,-.58f,-.64f));
    V end=pin+d*61;
    s.stick(pin-d*32,end,1.74f,cream,METAL,9);
    ring(s,end,d,3.8f,1.26f,amber,GOLD,15);
    auto curve=[&](float u){
        return mix(end,hole,u)+V(62*(1-rise)+8*resist,-79*(1-rise)+17*resist,43*(1-rise))*sn(pi*u);
    };
    s.tube(32,8,THREAD,amber,curve,2.45f);
    for(int i=0;i<2;i++){
        V r=muzzle+V(0,-8,1);
        s.tube(59,9,THREAD,i?jet:amber,[&](float u){
            return mix(hole,r,u)+V(-58*(1-pull),-69*(1-pull)+8*sn(6*u+t*.22f)*(1-resist),37*(1-pull))*sn(pi*u)+V(0,-3*i,0);
        },i?1.33f:2.44f);
    }
 }
 void journeyman(){
    float bodyTwist=.35f+.44f*turnHead;
    V face(-181+64*resist+22*turnHead,337-31*resist+21*turnHead,31+22*resist-33*turnHead);
    Frame skull=pose(face,.37f+.14f*rise+.55f*turnHead-.19f*turnBack,.36f-.21f*rise+.27f*resist+.03f*turnHead,.08f*resist-.18f*turnHead);
    V neck=face+V(-35,-142,-39);
    Player p{s};p.skull=skull;p.root=neck-Y*35;p.makeup=0;p.skin=rgb(0xf8af78);p.brow=rgb(0x805e41);p.age=1.36f;p.leanness=.63f;p.wide=.17f;p.bridge=1.14f;
    p.iris=rgb(0x558887);p.open=.81f+.26f*turnHead;p.arch=turnHead*.76f;p.frown=resist*.61f+.29f*(1-turnHead);p.smile=.18f*turnBack-.41f*resist;
    p.blink=g(t,58,2.4f)+g(t,87,2.3f);p.laugh=.21f*turnHead;
    p.gaze=mix(pin,muzzle,S(77,84,t));p.neck(1.37f);
    {
        Local f(s,sized(skull,1.19f));p.head();
        beard(s,p,rgb(0xa4805c),57,51);
        for(float d:{-1.f,1.f}){
            for(int i=0;i<31;i++){
                float q=i/30.f;
                lace(s,15,HAIR,mix(rgb(0x815336),cream,noise(i,4)),[&](float u){
                    return V(d*(56+22*sn(pi*u)+q*9),62+11*q-86*u,-27+33*q+14*sn(3*u+q));
                },2.44f,4);
            }
            ring(s,{d*32,1,84},Z,28,1.67f,gold,GOLD,44,Y);
            s.stick({d*61,3,83},{d*73,6,5},1.66f,gold,GOLD,8);
            s.tube(11,5,HAIR,cream,[&](float u){return p.front(d*(17+29*u),29+3*sn(pi*u),3.2f);},.94f);
        }
        s.tube(11,6,GOLD,gold,[&](float u){return V((u-.5f)*14,2+7*sn(pi*u),84);},2.4f);
        for(int i=0;i<6;i++){
            V p(-3*i,55+9*i,-18-4*i);
            s.tube(47,10,CLOTH,silk*(.87f+.14f*sn(i)),[&](float u){float a=tau*u;return p+V(83*sn(a),11*sn(a*2+i*.62f)+3*sn(8*a),91*cs(a));},13.4f);
        }
        s.egg({-29,108,-38},{92,34,93},silk,CLOTH,28,14);
        s.grid(39,22,CLOTH,silk,131,216,[&](float u,float v){
            return V(-81+29*sn(7*u)-33*sn(4*v),92-212*v,-54+62*sn(4*u));
        });
    }
    torso(s,pose(neck-Y*529,bodyTwist),519,207,.38f,jade,gold,.17f);
    band(s,neck-Y*30,neck+Y*33,91,jet,gold);
    for(float d:{-1.f,1.f}){
        V shoulder=neck+yaw(X*174*d,bodyTwist)-Y*36;
        V wrist=d<0?pin-X*116-Z*31+Y*26:mark+V(104,32,-18);
        V bend=elbow(shoulder,wrist,V(d,-1,.47f),256,245);
        V dir=unit(wrist-bend);
        sleeve(s,shoulder+Y*46,bend+unit(bend-shoulder)*33,113,jade,CLOTH,1.03f);
        sleeve(s,bend-dir*17,wrist-dir*26,78,rgb(0x69321e),CLOTH,.86f);
        band(s,wrist-dir*56,wrist-dir*7,51,cream,gold,LINEN);
        s.egg(wrist-dir*3,{29,23,27},p.skin,FACE,17,9);
        Frame glove=poles(wrist,d<0?unit(V(1,.12f,.34f)):unit(V(-1,-.03f,.15f)),Y);
        Glove g1{s,glove,p.skin,.96f,-d};
        g1.spread=.092f;g1.thumb=.93f;
        if(d<0){
          // Thumb and index close across the needle. The three free digits
          // fold under the palm while its little-finger edge stays rounded.
          Local h(s,glove);
          s.grid(28,19,FACE,p.skin,185,117,[&](float u,float v){
            float a=tau*u,r=.68f+.39f*sn(v*pi)-.57f*S(.78f,1,v);
            return V(39*r*sn(a),v*105-14,23*r*cs(a));
          },true);
          V grip=glove.inverse(pin);
          for(int j=0;j<3;j++){
            float x=(1-j)*18+8;
            V a(x,65,3),b(x+3,93,-1),c(x+3,111,-21),e(x+3,102,-39);
            finger(s,a,b,c,e,11.4f-j*.59f,p.skin,-Y,FACE,true);
          }
          finger(s,{-28,67,1},{-29,102,9},grip+V(-8,14,27),grip+V(-2,5,7),10.6f,p.skin,Y,FACE,true);
          finger(s,{-22,26,-12},{-41,57,-33},grip+V(-15,-19,-8),grip+V(0,-5,-7),13.9f,p.skin,-Y,FACE,true);
        }else g1.poseHand({.21f,.27f,.31f,.44f});
    }
 }
 void build(){
    s.def=rgb(0x443021);
    s.cam=View(s.W,s.H,eye,{-36+91*S(0,133,t),235,97},1.088f);
    s.shadows(1280,{-812,704,478},{-102,216,243},1.116f);
    panelling();velvet();cat();stitch();journeyman();
 }
 V model(Surface a,bool second){
    auto [p,n,c,v,u,w,m]=a;
    if(m==GLINT)return V(255,245,221);
    if(m==GLASS)return mix(rgb(0xffffd5),rgb(0x9ed1d3),S(0,910,p.y));
    V d=unit(s.light.f.p-p);
    float key=pos(dot(n,d)),vis=second?1:key<=0?0:s.pcf(p,n,.93f,1.31f);
    float edge=1-sat(dot(v,n)),shine=powf(pos(dot(n,unit(d+v))),36);
    if(s.control)return c*(.43f+.57f*key*vis)+V(29,26,22)*shine;
    float grain=wash(u*.54f,w*.34f)+.46f*wash(u*.85f,w*1.44f);
    float dark=m==WALL||m==PLANK;
    if(dark)c*=.81f+.16f*wash(p.x*.057f+.15f*sn(p.y*.067f),p.y*.011f+p.z*.021f);
    if(m==CLOTH){
        float weft=.5f*sn(u*1.87f)+.41f*sn(w*1.53f);
        c*=1+weft*.078f;
        float arabesque=sinPattern(u,w);
        c=mix(c,amber,.39f*arabesque);
    }
    if(m==FUR||m==HAIR)c*=.89f+.15f*wash(u*.99f,w*.11f);
    float pigment=.28f+.74f*key*vis+.14f*pos(n.y)+.06f*edge;
    V gesso=c*(.76f+.22f*pigment)+cream*.16f;
    V lake=c*V(.89f,.69f,.71f);
    V out=mix(lake*gesso*(1.f/302),c,S(.10f,.83f,pigment))*(.75f+.29f*pigment)+V(10,4,4);
    out+=V(51,38,15)*pos(n.y)*(.18f+key)*vis;
    out+=V(24,18,11)*edge*edge*(.11f+.43f*key);
    out+=V(7,5,4)*grain;
    float metal=m==METAL||m==PEARL||m==GOLD||m==THREAD;
    if(metal||m==EYE||m==GEM){
        V refl=2*n*dot(n,v)-v;
        float pane=S(.1f,.064f,ridge(refl.z*2.41f)+.19f*ridge(refl.y*2.1f))*S(-.19f,-.4f,refl.x);
        out+=V(170,148,115)*pane+V(182,143,81)*shine;
    }
    if(m==THREAD)out+=V(35,19,7);
    if(m==FUR||m==HAIR)out+=V(121,103,66)*(S(.84f,.998f,edge)*key);
    return out;
 }
 float sinPattern(float u,float w){
    float x=u*.126f,y=w*.142f;
    return g(cs(x)*cs(y)+.33f*sn(x*2+y),.45f,.119f);
 }
 void develop(){
    // Render the reverse room once from the brass pole. The reflected ray
    // from each point on the spherical cap meets the kitten's depth plane.
    Stage r(477,477,2,t,'r');r.cam=View(r.W,r.H,pan,{397,244,672},.52f);
    r.verts=s.verts;r.tri=s.tri;r.def=rgb(0x675130);
    r.proof([&](Surface a,int x,int y){return model(a,true);});
    {
        Local l(s,sphere);
        turn(s,{0,273,-13},{{0,21},{41,22},{62,16},{349,12},{399,22},{444,8}},gold,GOLD,23);
        for(int j=0;j<5;j++)ring(s,Z*(-16),Z,258+8*j,7,j%2?amber:gold,GOLD,96,Y);
        for(int j=0;j<51;j++){
            float a=j*tau/51;
            s.egg({279*cs(a),279*sn(a),-5},{6,6,6},cream,GOLD,8,5);
        }
        s.grid(126,26,REFLECT,[&](float u,float v){
            float a=u*tau,d=262*v;
            return Point({d*sn(a),d*cs(a),sqrt(sq(2010)-d*d)-2010},gold,u,v);
        },true);
    }
    s.proof([&](Surface a,int x,int y){
        if(a.mat!=REFLECT)return model(a,false);
        V ray=2*a.n*dot(a.n,a.view)-a.view;
        V m=r.cam.screen(a.p+ray*((734-a.p.z)/max(.021f,ray.z)))*.5f;
        int i=clamp(int(m.x),0,r.w-2)+r.w*clamp(int(m.y),0,r.h-2);
        V colour=mix(mix(r.color[i],r.color[i+1],frac(m.x)),mix(r.color[i+r.w],r.color[i+r.w+1],frac(m.x)),frac(m.y));
        V brass=colour*V(1.07f,.98f,.78f)+V(16,8,1);
        if(!s.control)brass+=V(109,85,42)*g(a.v,.976f,.017f)+V(74,69,42)*g(ray.x,-.454f,.049f);
        return brass;
    });
    if(!s.control)grade(s,.046f,.116f,3.08f,.133f,.46f);
 }
};
void run(Stage&s){Shop shop(s);shop.build();shop.develop();}
}
