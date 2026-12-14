#pragma once
#include "tailor.hpp"
namespace vow{
using namespace tailor;
constexpr V green=rgb(0x1e652f),copper=rgb(0xc04f18),carmine=rgb(0xab0f22),whitebud=rgb(0xfff5d9),cream=rgb(0xffd187),gold=rgb(0xd59a3c),steel=rgb(0x9da8b3),umber=rgb(0x502017),inkblack=rgb(0x1a1a21);
constexpr int links=24;
struct Vow{
 Stage&s;float t,close,cut,give,look;
 V shear{-28,106,166},head;
 Frame face;
 V cord[links+1];
 Vow(Stage& s):s(s),t(s.t),close(S(43,62,t)),cut(S(62,74,t)),give(S(89,132,t)),look(S(99,136,t)){
    head={-159+15*close,246-13*g(t,65,8)+13*look,4};
    face=pose(head,.581f-.14f*close+.33f*look,.284f+.14f*close-.55f*look,-.119f+.142f*look);
 }
 V hold(float k){
    return V(189+7*sn(.074f*k)+21*S(61,74,k)-52*S(93,123,k),109+9*sn(.089f*k)-36*S(76,110,k)+9*S(112,143,k),183+18*S(9,46,k));
 }
 V palm(float k){
    return V(625-497*S(16,58,k)+93*S(110,143,k),-49+59*S(22,58,k)-18*g(k,75,12)+22*S(110,140,k),204-24*S(72,140,k));
 }
 void settle(){
    // One endpoint remains in her fist until the gauntlet has taken the
    // weight. A slack line splits after the blades cross. One step = 1/96s.
    V previous[links+1];
    for(int i=0;i<=links;i++){
        float u=i/float(links);
        previous[i]=cord[i]=mix(shear,hold(0),u)-Y*sn(pi*u)*42;
    }
    for(int h=-64;h<=int(t+.5f)*4;h++){
        float q=max(0,h)*.25f;
        for(int i=0;i<=links;i++){
            V vel=cord[i]-previous[i];
            if(len(vel)>5.62f)vel=unit(vel)*5.62f;
            V next=cord[i]+vel*.879f+V(.021f,-1.06f,.003f);
            previous[i]=cord[i];cord[i]=next;
        }
        V a=hold(q),b=palm(q);
        for(int it=0;it<15;it++){
            if(q<62)cord[0]=shear;
            if(q<112)cord[links]=a;
            float grip=S(64,71,q);
            for(int j=0;j<=15;j++){
                float u=j/15.f;
                V onHand=b+V((j-15)*9.75f+21,48+8*sn(pi*u)+25*S(109,138,q)*(1-u),9+12*sn(pi*u));
                cord[j]=mix(cord[j],onHand,(.27f+.14f*u)*grip);
            }
            for(int i=1;i<=links;i++){
                V d=cord[i]-cord[i-1];
                V size=unit(d)*10.43f;
                cord[i]+=(size-d)*.5f;cord[i-1]-=(size-d)*.5f;
            }
            for(int i=1;i<links;i++){
                V d=(cord[i-1]+cord[i+1])*.5f-cord[i];cord[i]+=d*.17f;
            }
            for(int i=0;i<=links;i++){
                V p=cord[i]-b;
                float support=1-sq(p.x/122)-sq(p.z/51);
                if(support>0&&p.y>-19&&p.y<39+10*support){
                    cord[i].y=b.y+39+10*support;
                    previous[i].y=cord[i].y;
                    if(q>78)cord[i].x+=.94f*(b.x-palm(q-.25f).x)/15;
                }
            }
        }
    }
 }
 void plait(){
    auto spine=[&](float u){
        float x=clamp(u*links,0.f,float(links));
        int i=min(links-1,int(x));
        return spline(cord[max(i-1,0)],cord[i],cord[i+1],cord[min(links,i+2)],frac(x)+float(u==1));
    };
    for(int j=0;j<3;j++){
        auto knot=[&](float u){
            float angle=tau*(u*4.21f+j/3.f);
            V tangent=unit(spine(u+.001f)-spine(u-.001f)),perp=unit(cross(Z,tangent));
            return spine(u)+perp*(13*sn(angle))+Z*(7.41f*sn(2*angle));
        };
        V colour=copper*(.87f+.13f*j);
        strip(s,151,12,colour,HAIR,Z,1.09f,[&](float v){
            return Strip{knot(v),9.3f*(1-.43f*S(.86f,1,v))};
        });
        for(int h=-3;h<=3;h++)lace(s,149,HAIR,h%2?copper*.6f:mix(copper,cream,.46f),[&](float u){
            V perp=unit(cross(Z,knot(u+.001f)-knot(u-.001f)));
            return knot(u)+(Z*(8.93f-.55f*h*h)+perp*(2.47f*h))*(1-.43f*S(.86f,1,u));
        },h==0?1:.58f,4);
    }
    V root=cord[0];
    for(int i=0;i<31;i++){
        float d=randpm(i,9);
        lace(s,7,HAIR,copper*(1+.37f*d),[&](float u){return root+V(9*d-18*u,-u*(5+8*d)*cut+12*randpm(i,4),8*randpm(i,6));},1.07f*cut,5);
    }
    V end=cord[links];
    V direction=unit(end-cord[links-2]);
    band(s,end-direction*18,end,15,green,gold);
    for(int i=0;i<17;i++){
        V fan=unit(direction+V(.19f*randpm(i),.41f*randpm(i,7),.31f*randpm(i,16)));
        lace(s,7,HAIR,copper*(.9f+.37f*noise(i)),[&](float u){return end+fan*(34*u)+V(randpm(i,13)*6,-u*u*8,8*randpm(i,4));},2.33f,5);
    }
 }
 void tresses(){
    // Individual flowing locks over an amber foundation, gathered on one side.
    V end=mix(shear,shear+V(21,45,-43),cut)+V(8,-11,4)*g(t,80,8);
    V temple=face(62,63,16);
    for(int i=0;i<17;i++){
        float v=i/16.f;
        V start=face(61+4*sn(v*13),77-19*v,56-94*v);
        auto flow=[&](float u){
            return cubic(start,face(112+18*sn(pi*v),29,-69*v),end+V(-36,-1+51*v,-61*v),end,u)+V(6*sn(v*8+11*u),6*sn(8*v+5*u),7*cs(5*v+9*u));
        };
        lace(s,39,HAIR,copper*(.71f+.38f*noise(i)),flow,11.6f);
        for(int k=0;k<3;k++)lace(s,38,HAIR,k==0?cream*.91f:copper*.64f,[&](float u){return flow(u)+V(k*3-4,0,8.4f);},.72f,5);
    }
    for(int j=0;j<18;j++)lace(s,8,HAIR,copper*(.9f+.21f*sn(j)),[&](float u){return end+V(14*randpm(j,4)+u*12,11*randpm(j,6)-u*21*cut,11*randpm(j));},1.5f,5);
    Local h(s,sized(face,1.12f));
    s.egg({-4,47,-27},{83,75,86},copper*.81f,HAIR,34,18);
    s.egg({-10,9,-59},{87,99,64},copper*.65f,HAIR,35,15);
    for(float d:{-1.f,1.f})for(int i=0;i<22;i++){
        float v=i/21.f;
        auto flow=[&](float u){
            V start(-9+15*v,69+41*v,62-106*v);
            V p1(d*(46+38*v),81+47*v,87-109*v),p2(d*(85+13*v),44,-63*v+48);
            V endp(d*(71+30*sn(7*v)),d>0?-42.f:-239.f-67*sn(v*4),-48+69*v);
            return cubic(start,p1,p2,endp,u)+V(13*sn(v*9+u*12)*u,4*sn(v*17),11*sn(17*u+v*13)*u);
        };
        V hue=mix(rgb(0x853119),rgb(0xe37423),noise(i,int(d)));
        lace(s,34,HAIR,hue,flow,12.5f);
        for(int k=-1;k<2;k++)lace(s,33,HAIR,k==0?cream*.98f:copper*.62f,[&](float u){
            V q=flow(u);
            return q+unit(V(d*.76f*sn(pi*u),1-u,1))*(11.67f*sqrt(pos(sn(pi*u))))+X*(k*4);
        },k?.72f:.86f,5);
    }
    for(float d:{-1.f,1.f}){
        s.egg({75*d,-30,5},{5,8,5},cream,PEARL,10,7);
        for(int j=0;j<5;j++)lace(s,12,HAIR,copper,[&](float u){return V(d*(64+3*j+8*sn(6*u)),-9-71*u,26+13*sn(11*u));},1.13f);
    }
    for(int j=0;j<19;j++){
        float a=(j/18.f-.5f)*pi;
        V q(87*sn(a),68+11*cs(2*a),82*cs(a)-4);
        s.egg(q,{4,4,5},gold,GOLD,9,6);
        if(!(j%3))blossom(q+Z*7,10);
    }
 }
 void blossom(V p,float r){
    for(int j=0;j<5;j++){
        float a=j*tau/5;
        s.grid(5,4,PETAL,[&](float u,float v){
            float h=a+(v-.5f)*1.61f;
            float radial=r*(.1f+u*(1-.88f*sq(v-.5f)));
            return Point(p+V(sn(h)*radial,cs(h)*radial,r*(.4f*sq(u)+.11f*sn(pi*v))),mix(rgb(0xf1ad83),whitebud,S(.12f,.57f,u)),u*14,v*14);
        });
    }
    for(int j=0;j<6;j++){
        float a=tau*j/6;
        s.egg(p+V(sn(a),cs(a),1.7f)*r*.21f,V(.086f,.086f,.133f)*r,gold,GOLD,6,4);
    }
 }
 void hedge(){
    s.grid(6,5,SKY,rgb(0xa0c1be),120,101,[&](float u,float v){return V(2261*(u-.5f),1250*v-401,-1319);});
    for(int i=0;i<14;i++){
        V p(-821+i*122,-13,-463);
        box(s,p,{19,541,24},rgb(0x352822),PLANK);
        turn(s,p,{{478,22},{521,32},{549,7}},gold,GOLD,9);
    }
    for(int j=0;j<2;j++)box(s,{0,349-396.f*j,-423},{1000,27,31},umber,PLANK);
    for(int i=0;i<39;i++){
        float x=randpm(i,7)*819;
        V p(x,-221,-193+126*randpm(i,9));
        if(x<-357||x>391)p.z+=278;
        auto stem=[&](float u){
            float sway=sn(t*.049f+i);
            return p+V(117*sn(i+u*6)+16*sway*u,826*u,67*sn(7*u+i));
        };
        s.tube(34,7,PLANK,umber,stem,[&](float v){return 6-4*v;});
        for(int j=0;j<28;j++){
            int key=i*33+j;
            float u=(j+noise(i,j))/28.f;
            V a=stem(u),f=unit(V(randpm(i,j),randpm(i,j+3),randpm(i,j+7)+.41f));
            V g=unit(cross(f,Z)),h=unit(cross(g,f));
            float r=37+41*noise(key,1);
            auto leaf=[&](float u,float v){
                float edge=1+.131f*sn(51*u)+.22f*sn(17*u);
                return a+r*(f*u+g*((v-.5f)*sn(pi*u)*.86f*edge)+h*(.24f*sn(pi*u)+.11f*abs(v-.5f)));
            };
            V base=mix(rgb(0x125335),rgb(0x789023),noise(key,9));
            s.grid(22,4,LEAF,[&](float u,float v){return Point(leaf(u,v),base,u,v);});
            if(key%9==2)blossom(a+f*r*.61f+Z*17,16+7*noise(key,87));
            if(key%7==0)for(int q=0;q<3;q++){
                V b=a+V(9*q-17,27*sn(q*2.41f),19);
                s.egg(b,{8,10,8},carmine,GEM,10,7);
                s.stick(a,b,1,green,LEAF,4);
            }
        }
    }
 }
 void armour(){
    V p=palm(t);
    Frame grip=poles(p+X*61-Y*2,unit(-X+Y*.09f),-Y);
    Glove g1{s,grip,steel,1.24f,1,MAIL};g1.thumb=.36f;g1.spread=.16f;
    float curl=.12f+.073f*S(71,87,t)+.19f*S(105,133,t);
    g1.poseHand({curl-.03f,curl,curl+.04f,curl+.12f});
    V wrist=grip.p,end=wrist+V(477,-13,-52);
    sleeve(s,end,wrist-X*21,74,steel,MAIL,.18f);
    for(int j=0;j<6;j++){
        float h=j*22;
        band(s,wrist+X*h,wrist+X*(h+23),51+5*j,j%2?steel:steel*.89f,gold,STEEL);
        s.egg(wrist+V(h+9,0,53+5*j),{4,4,4},gold,GOLD,8,6);
    }
 }
 void dress(){
    V neck=head+V(-26,-141,-51);
    Player p{s};p.root=neck-Y*26;p.skull=face;p.age=.09f;p.makeup=.55f;p.iris=rgb(0x31765f);p.brow=rgb(0x812b14);
    p.skin=rgb(0xffd7b5);p.flush=rgb(0xe47960);p.rouge=rgb(0xb22430);p.open=.78f+.19f*look;p.arch=.19f*look+.23f*g(t,62,11);
    p.blink=g(t,58,3.1f)+g(t,107,2.34f);p.frown=.14f+.29f*close-.34f*look;p.laugh=.17f*look;p.smile=-.18f+.39f*look;
    p.gaze=mix(mix(shear,palm(t),S(55,72,t)),V(599,381,416),S(96,105,t));p.neck(1.08f);
    {Local h(s,sized(face,1.12f));p.head();}
    tresses();
    Frame body=pose(neck-Y*493,.26f);
    torso(s,body,475,172,.81f,carmine,gold,.1f,.71f,SILK);
    for(int i=0;i<2;i++){
        s.tube(53,6,GOLD,gold,[&](float u){return V(neck.x+258*(u-.5f),neck.y-11-(112+9*i)*sn(pi*u),neck.z+134*sn(pi*u)+9);},3);
    }
    for(int j=0;j<15;j++){
        float u=(j+.5f)/15.f;
        V p(neck.x+251*(u-.5f),neck.y-9-109*sn(pi*u),neck.z+139*sn(pi*u)+11);
        s.egg(p,{5,6,5},cream,PEARL,10,7);
    }
 }
 void sleeveTo(V shoulder,V wrist,V side){
    V bend=elbow(shoulder,wrist,side,264,232),axis=unit(wrist-bend);
    sleeve(s,shoulder+Y*38,bend+unit(bend-shoulder)*55,95,carmine,SILK,.95f,Z,.19f);
    sleeve(s,bend-axis*34,wrist-axis*21,61,green,CLOTH,.64f);
    band(s,wrist-axis*61,wrist-axis*2,43,carmine,gold,EMBROIDERY);
    s.egg(wrist,{27,26,24},rgb(0xf3b489),FACE,17,9);
 }
 void clasp(){
    float release=S(103,121,t);
    V p=hold(t),wrist=p+V(-62,-69,-42)+V(-96,-166,-123)*release;
    sleeveTo({-44,32,-41},wrist,V(1,-1,-.18f));
    Frame f=poles(wrist,unit(V(.74f,.73f,.36f)),-Z);
    Glove g1{s,f,rgb(0xffc6a0),1,-1};
    g1.thumb=.88f;g1.spread=.088f;
    float k=1.12f-.79f*release;
    g1.poseHand({k,k+.19f,k+.22f,k+.21f});
    V thumb=V(-43,43,-17)+unit(V(-.7f,1,-g1.thumb*2.3f))*31;
    V axis=unit(V(g1.thumb*1.54f-.48f,1,-g1.thumb*1.2f));
    s.egg(f(thumb+axis*20),{5.1f,5.1f,5.1f},g1.c,FACE,9,6);
 }
 void scissors(){
    float approach=S(0,38,t),retreat=S(68,102,t);
    V p=shear+V(-74-71*(1-approach)-117*retreat,-34*(1-approach)-139*retreat,9+48*retreat);
    Frame f=pose(p,.032f,-.13f,-.04f-.35f*(1-approach)+.41f*retreat);
    float angle=.45f-.48f*close+.069f*retreat;
    V wrist=f(-143,-13,19);
    sleeveTo({-313,41,12},wrist,V(-1,-1,.33f));
    Local grip(s,f);
    V skin=rgb(0xf8c09b);
    s.egg({-135,-11,12},{44,36,23},skin,FACE,22,14);
    for(float d:{-1.f,1.f}){
        Frame a=pose({0,0,d*3},0,0,angle*d);
        V centre=a(-69,-d*19,0);
        s.tube(43,8,GOLD,gold,[&](float u){return centre+a.dir(V(28*sn(tau*u),19*cs(tau*u),0));},4.63f);
        s.tube(17,8,METAL,steel,[&](float u){return cubic(centre+a.x*23,centre+a.x*42,V(-24,3*d,d*3),a.p,u);},5);
        s.grid(33,10,STEEL,[&](float u,float v){
            float t=v*tau,h=1-powf(u,1.91f);
            return Point(a(136*u,h*(cs(t)*9+1.8f*d),sn(t)*h*2.43f),silver(),u*131,v*27);
        },false,true);
        V start(-125,-8-d*17,17);
        finger(s,start,{-102,centre.y,22},centre+V(-9,0,21),centre+V(1,0,-14),d>0?11.8f:13.3f,skin,X,FACE,true);
    }
    for(int i=0;i<3;i++)finger(s,{-136,-17-6.f*i,17},{-109,-28-6.f*i,22},{-102,-26-8.f*i,3},{-111,-19-8.f*i,-8},9.6f-i*.64f,skin,Z,FACE,true);
    s.egg({0,0,7},{11,11,4},gold,GOLD,17,10);
    s.egg({0,0,11},{5,5,3},carmine,GEM,11,7);
 }
 V silver()const{return rgb(0xe7f2f5);}
 void build(){
    float push=S(0,133,t);
    s.cam=View(s.W,s.H,{81-64*push,204-29*push,1320-66*push},{-14+20*push,139-4*push,83},1.216f+.081f*push);
    s.shadows(1344,{-261,949,629},{-75,143,121},1.36f);
    s.def=rgb(0x263a20);
    settle();hedge();dress();clasp();scissors();armour();plait();
 }
 V paint(Surface a){
    auto [p,n,c,v,u,w,m]=a;
    V light=unit(s.light.f.p-p);
    float facing=pos(dot(n,light)),edge=1-pos(dot(n,v)),shine=pos(dot(n,unit(v+light)));
    float vis=facing>0?s.pcf(p,n,.87f,1.3f):0;
    float k=.33f+.69f*facing*vis+.073f*pos(n.y);
    if(m==GLINT)return c;
    if(m==SKY)return mix(rgb(0xcab97c),rgb(0x385a67),S(.05f,.84f,w/101));
    bool metal=m==GOLD||m==MAIL||m==STEEL||m==METAL;
    if(s.control)return c*k+white*(22*powf(shine,27.f)*(1+metal));
    bool hair=m==HAIR,leaf=m==LEAF;
    float stripe=wash(.13f*u,.94f*w);
    if(leaf){
        float vein=max(S(.041f,0,abs(w-.5f)),S(.043f,.01f,ridge((u+.38f*abs(w-.5f))*6)));
        c=mix(c,cream,.43f*vein);
        c*=.93f+.13f*sn(48*u);
    }
    if(hair)c=c*(1+.23f*stripe)+V(49,17,3)*S(.36f,.92f,stripe);
    if(m==EMBROIDERY||m==SILK||m==CLOTH){
        float band=cs(.153f*u+.27f*sn(.084f*w))*sn(.132f*w);
        float thread=(m==EMBROIDERY?.88f:.38f)*g(abs(band),.49f,.106f);
        c=mix(c,gold,thread);
    }
    if(m==MAIL){
        float ring=abs(sq(frac(u*.092f)-.5f)+sq(frac(w*.109f)-.5f)-.14f);
        c*=.67f+.43f*S(.102f,.016f,ring);
    }
    V chalk=white*243;
    V ground=mix(chalk,c,.9f);
    V glaze=c*(V(.78f,.68f,.66f)+c*.00131f);
    V out=mix(glaze*.58f,ground,S(.09f,.92f,k));
    out*=.87f+.34f*k;
    out+=V(27,23,14)*sq(edge)*(.5f+.62f*k);
    if(metal||m==GEM||m==PEARL){
        V r=n*(dot(n,v)*2)-v;
        out+=V(141,152,133)*g(r.x,-.43f,.18f)*S(-.22f,-.12f,r.y);
        out+=V(19,42,60)*pos(r.y)+V(111,96,77)*powf(shine,21.f);
        if(metal)out*=.74f+.26f*sat(4*r.y+.48f);
    }
    out+=V(78,48,21)*powf(shine,13.f)*float(hair||m==SILK)*vis;
    out+=V(7,5,4)*wash(u*.81f,w*1.93f);
    return out;
 }
 void finish(){
    s.proof([&](Surface a,int,int){return paint(a);});
    if(!s.control)grade(s,.064f,.18f,3.24f,.14f,.43f);
 }
};
void run(Stage&s){Vow v(s);v.build();v.finish();}
}
