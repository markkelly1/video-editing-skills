#include "studio.hpp"
namespace brigade{
using namespace studio;
constexpr V copper=rgb(0xf29745),brown=rgb(0x633426),paper=rgb(0xfff4db),olive=rgb(0x475e4c),gold=rgb(0xf3cc69),red=rgb(0xc32c1e);
constexpr V origin(0,-49,1820);
constexpr float halfArc=.758f,theta=.593f;
void kitchen(Stage& s){
    s.def=olive;
    panel(s,{0,38,-789},X*3940,Y*1328,rgb(0xa9ae8c),PLASTER,31,19);
    for(int k=-5;k<=5;k++){
        float x=k*526;
        box(s,{x,-173,-703},{231,682,48},brown,WOOD);
        for(int i=0;i<3;i++)for(int j=0;j<2;j++){
            V p(x-100+j*200,-279+i*243,-642);
            box(s,p,{87,109,12},i==0?olive:rgb(0xffcc7f)*1.41f,LAMP);
            if(i)for(int m=0;m<5;m++)box(s,p+V(0,-92+m*43.f,24),{98,4,6},brown,WOOD);
        }
    }
    for(int i=0;i<3;i++){
        float y=-369+412*i;
        box(s,{0,y,-521},{2771,13,138},brown,WOOD);
        box(s,{0,y,-380},{2773,5,4},brass,METAL);
    }
    for(int i=-10;i<=10;i++){
        V p(i*201,305+17*randpm(i),-403+11*randpm(i,4));
        Local l(s,pose(p,.25f*randpm(i,13),-.07f,.24f*randpm(i,7)));
        float r=81+17*randpm(i,141);
        cylinder(s,Z*-22,Z*22,r,copper,METAL,23);
        s.egg(Z*19,{r*.96f,r*.96f,19},copper,METAL,17,8);
        ring(s,{},X*r,Y*r,4,gold,METAL,24,5);
        rail(s,Y*58,Y*189,11,7,brown,IRON);
        ring(s,Y*191,X*11,Y*20,4.6f,brown,IRON,13,4);
    }
    for(int i=-15;i<=15;i++){
        V p(i*128,-353,-344);
        for(int k=0;k<4+(i*i)%4;k++){
            V q=p+Y*(13*k);
            cylinder(s,q,q+Y*9,59,cream,GEM,14);
            ring(s,q+Y*6,X*58,Z*58,2.5f,jade,CLOTH,14,4);
        }
    }
    panel(s,{0,-1211,-48},X*3700,Z*1726,brown,FLOOR,19,21);
    // A curved end-grain counter hides the change in stance below the waist.
    s.grid(107,13,WOOD,[&](float u,float v){
        float a=(u-.5f)*2.31f,r=1492-482*v;
        return Point(origin+V(sn(a)*r,-408,-cs(a)*r),mix(rgb(0x895437),rgb(0x976443),v),u*2980,v*481);
    });
    s.grid(107,3,WOOD,brown,3153,230,[&](float u,float v){
        float a=(u-.5f)*2.31f;return origin+V(sn(a)*1010,-408-v*285,-cs(a)*1010);
    });
    s.tube(107,7,METAL,brass,[&](float u){
        float a=(u-.5f)*2.31f;return origin+V(sn(a)*1011,-410,-cs(a)*1011);
    },7.f);
}
void toque(Stage& s,Frame head,int chef,float run){
    Local l(s,head);
    V color=chef==5?paper:cream;
    float height=chef==5?148:chef==2?167:118+17*randpm(chef,2);
    s.grid(61,13,LINEN,[&](float u,float v){
        float a=tau*u,r=79+26*S(.26f,.63f,v)-8*sq(v)+(2+5*S(.31f,.57f,v))*sn(a*19+v*.8f);
        r*=1-.1f*S(.92f,1,v);
        V p(r*sn(a)+v*12*run,49+height*v+9*sq(v)*sn(3*a),r*cs(a));
        return Point(p,v<.32f&&chef==5?red:color,u*541,v*height);
    },true);
    s.egg({11*run,48+height,0},{91,17,94},color,LINEN,25,9);
    ring(s,Y*54,X*81,Z*81,3.9f,chef==5?red:cream,CLOTH,27,5);
}
void chef(Stage& s,int k,float t){
    bool runner=k==5;
    float progress=runner?S(20,60,t):0,run=runner?window(16,27,54,65,t):0;
    float angle=runner?theta*(2*progress-1):(k-2)*.196f;
    float r=1798+(runner?4+run*531:(k%2)*38);
    float bob=run*(-133+39*sn(t*.73f)-222*g(t,39,5.7f)),wag=run*sn(t*.42f);
    Frame mark=pose(origin+V(sn(angle)*r,49+31*sn(k*2.51f)+bob,-cs(angle)*r),-angle+.97f*run,0,-.079f*run+.062f*wag);
    Local l(s,mark);
    V coat=k==2?ash:cream,kerchief=runner?red:k%2?wine:jade;
    V skin=std::array<V,6>{rgb(0xbd7151),rgb(0xe4a976),rgb(0xdb9457),rgb(0x975b3f),rgb(0xeaaf85),rgb(0xc78756)}[k];
    Frame top=pose({0,-126,0}),hip=pose({0,-556,-61});
    jacket(s,top,hip,147,99,coat,CLOTH,.94f);
    s.grid(27,8,CLOTH,coat,830,632,[&](float u,float v){
        float x=sn(u*tau),z=cs(u*tau);return V(x*(134+29*v),-462-v*661,-51+z*(98+29*v));
    },true);
    Player a{s};a.light=true;a.skull=pose({0,0,0},.082f*randpm(k,1)-.18f*run,0,.073f*randpm(k,4)+.09f*wag);
    a.root=top.p;a.gaze=V(runner?0:229*randpm(k,22),26,1700);a.skin=skin;a.flush=rgb(0xb74f2b);a.brow=ink;a.iris=olive;a.makeup=k%2?.32f:0;
    a.wide=runner?.57f:.52f*randpm(k,7);a.leanness=.59f*randpm(k,419);a.age=k==2?1:.31f;
    a.bridge=1+.22f*randpm(k,36);a.arch=runner?.71f:.1f;a.frown=k==2?.49f:.01f;
    a.smile=runner?.91f:.22f+.18f*randpm(k,23);a.open=.89f+.1f*run;a.laugh=.13f+run*.41f;
    {
        Frame neck=vertical(top(0,-13,0),a.skull(0,-28,-7)-top(0,-13,0));
        Local q(s,neck);
        s.grid(27,12,FACE,skin,226,115,[&](float u,float v){
            float r=38+4*sq(v)+11*sq(1-v);
            return V(sn(u*tau)*r,116*v,cs(u*tau)*r*.87f);
        },true);
    }
    dress(a,k%2&&!runner?BOB:CROPPED,k==2?gray(107):brown,k,0);
    if(k==2||runner)moustache(a,k==2?gray(112):ink,runner?1.68f:.83f);
    toque(s,a.skull,k,wag);
    {
        Local l(s,top);
        s.grid(43,9,CLOTH,kerchief,312,58,[&](float u,float v){
            float r=55+11*v,ang=tau*u;
            return V(r*sn(ang),31-65*v+2*sn(4*ang),r*cs(ang));
        },true);
        ring(s,Y*30,X*56,Z*56,3.5f,kerchief,CLOTH,30);
    }
    s.egg({0,-161,81},{21,22,19},kerchief,CLOTH,11,7);
    for(float d:{-1.f,1.f}){
        s.tube(12,5,CLOTH,kerchief,[&](float v){return V(d*(7+33*v),-156-91*v,81+31*sn(v*pi*.58f));},[&](float v){return 11*sn(v*pi*.93f);});
        for(int i=0;i<4;i++)s.egg({d*52,-202-i*67.f,96},{9,9,6},k==2?brass:ash,LEATHER,9,6);
        V arm(133*d,-173,0),elbow(161*d,-371,45),wrist(57*d,-442+12*randpm(k,14),171);
        if(k==2){elbow=V(159*d,-376,71);wrist=V(-58*d,-302+23*d,157+22*d);}
        if(k==3||k==0){elbow=V(171*d,-364,5);wrist=V(165*d,-536,-27);}
        if(runner){elbow={193*d,-337,39};wrist={145*d,-326,183};}
        limb(s,arm,elbow,wrist,59,46,29,coat,CLOTH,false,11);
        cylinder(s,wrist,mix(wrist,elbow,.17f),39,kerchief,CLOTH,12);
        Frame palm=runner?pose(wrist,-d*.57f,0,.27f*d):pose(wrist,0,.14f,d*1.43f);
        if(k==2)palm=pose(wrist,.39f,0,d*1.29f);
        if(k==3||k==0)palm=vertical(wrist,wrist-elbow);
        hand(s,palm,skin,runner?.94f:.33f,.13f,.89f,.61f,0);
    }
    if(runner){
        Local p(s,pose({0,-313,230},0,.02f,.066f*wag));
        cylinder(s,-Y*95,Y*93,121,copper,METAL,38);
        ring(s,-Y*86,X*119,Z*119,7,brass,METAL,37);
        ring(s,Y*88,X*122,Z*122,10,gold,METAL,37);
        s.egg(Y*94,{124,23,124},copper,METAL,28,13);
        cylinder(s,Y*101,Y*136,17,ink,IRON,11);
        s.egg(Y*134,{25,8,25},gold,METAL,13,9);
        for(float d:{-1.f,1.f})ring(s,V(123*d,19,0),X*46,Y*26,8,brass,METAL,23,7);
        for(int i=0;i<3;i++)ring(s,Y*(-38+i*22.f),X*121,Z*121,2.1f,gold,METAL,32,6);
    }
}
void shade(Stage& s,bool photo){
    s.shadows(photo?672:1184,{-1317,1342,1857},{0,-114,0},.77f);
    Lighting l{s};l.sky={.28f,.31f,.39f};l.bounce={.21f,.111f,.071f};
    l.key={1.27f,.95f,.74f};l.rim={.37f,.31f,.25f};l.bias=photo?3:2.1f;l.soft=photo?.22f:1.46f;l.ao=photo?.61f:.91f;
    s.develop([&](Surface a,int x,int y){return l.shade(a,x,y);});
}
void camera(Stage& s){
    float theta=halfArc*(2*lin(5,73,s.t)-1);
    Local l(s,pose({0,-487,1430},-theta));
    cylinder(s,-Y*137,Y*58,228,ink,LEATHER,52);
    for(float d:{-1.f,1.f})cylinder(s,{0,51,d*129},{0,51,d*201},92,brass,METAL,33);
    cylinder(s,{0,51,191},{0,51,213},74,ink,STEEL,38);
    s.egg({0,51,214},{60,60,13},jade,GLASS,23,13);
    cylinder(s,{0,51,-176},{0,51,-275},92,brass,METAL,27);
    cylinder(s,{0,51,-263},{0,51,-291},78,ink,STEEL,27);
    for(int i=0;i<4;++i)ring(s,{0,53,168.f+10*i},X*89,Y*89,4,ink,METAL,29);
    for(float y:{-113.f,-61.f,57.f})ring(s,Y*y,X*228,Z*228,9,brass,METAL,47);
    box(s,{0,67,-7},{178,52,118},brown,WOOD);
    box(s,{0,83,107},{155,31,14},ink,LEATHER);
    box(s,{0,84,124},{57,22,5},brass,METAL);
    for(int i=-12;i<=12;i++)rail(s,{i*11.f,51,123},{i*11.f,59.f+(i%3==0?8:0),123},1.69f,2,cream,IRON);
    for(float d:{-1.f,1.f}){
        cylinder(s,{d*129,103,0},{d*129,176,0},23,brass,METAL,12);
        for(int j=0;j<3;j++)ring(s,{d*129,137+j*13.f,0},X*25,Z*25,3,ink,METAL,17);
    }
}
void live(Stage& s){
    kitchen(s);for(int k=0;k<6;k++)chef(s,k,s.t);
    camera(s);
    float move=S(4,73,s.t);
    V eye(-347+672*move,64+47*sn(pi*move),2887);
    V at(-192+389*move,-206-43*S(65,78,s.t),38);
    s.cam=View(s.W,s.H,eye,at,.986f);
    shade(s,false);
    focus(s,mix(2540.f,1380.f,S(66,79,s.t)),8,365);
    printFilm(s,2.66f,.074f,.43f,1.02f,2);
}
struct Sweep{
    static constexpr int n=68,step=20,W=n*step,H=486;
    static constexpr float lens=W/(2*halfArc);
    vector<V> paper;
    explicit Sweep(bool control):paper(W*H){
        // The posed row does not move. Reproject its perspective capture into
        // cylindrical coordinates once. Render the moving actor and his pot
        // through narrow rotating frusta with one new time sample per slit.
        Stage still(1824,758,1,8,'c');
        still.cam=View(still.W,still.H,origin,origin-Z,lens/still.W);
        kitchen(still);for(int k=0;k<5;k++)chef(still,k,8);
        shade(still,true);
        for(int i=0;i<n;++i){
            float yaw=(i+.5f)*2*halfArc/n-halfArc;
            float t=control?8.f:5.5f+i;
            Stage strip(step,H,1,t,'c');
            strip.cam=View(step,H,origin,origin+V(sn(yaw),0,-cs(yaw)),lens/step);
            chef(strip,5,t);shade(strip,true);
            for(int j=0;j<step;j++){
                int x=i*step+j;
                float a=((x+.5f)/W-.5f)*2*halfArc,inv=1/cs(a);
                float u=still.w*.5f+lens*sn(a)*inv;
                for(int y=0;y<H;y++){
                    float v=still.h*.5f+(y+.5f-H*.5f)*inv;
                    int s0=clamp(int(v),0,still.h-1)*still.w+clamp(int(u),0,still.w-1);
                    V c=read(still.color,still.w,still.h,u-.5f,v-.5f);
                    int k=y*step+j;
                    if(strip.z[k]>still.z[s0]*cs(a))c=strip.color[k];
                    paper[y*W+x]=c;
                }
            }
        }
    }
};
void open(Stage& s){
    static Sweep sweep(s.control);
    float t=s.t,q=S(77,130,t);
    Frame album=pose({0,0,0},.14f-.29f*q,.16f-.27f*q,.081f-.12f*q);
    float total=1.84f-1.63f*q,radius=216/total;
    auto paperPos=[&](float u,float v){
        float x=(u-.5f)*432,a=x/radius,y=(.5f-v)*163;
        return V(sn(a)*radius,y+4*sn(pi*u*2+.09f*t)*(1-q),radius*(1-cs(a))+4*sq(y/78)*cs(a)+1.7f*sn(t*.091f+u*8)*q);
    };
    {
        Local l(s,album);
        s.grid(152,27,PHOTO,[&](float u,float v){return Point(paperPos(u,v),cream,u,v);});
        for(float d:{-1.f,1.f}){
            float u=.5f+.5f*d;
            V p=paperPos(u,.69f);
            grip(s,pose(p,-d*min(1.26f,total)),{},d,.76f);
        }
    }
    panel(s,{0,-66,-158},X*882,Y*609,olive,BOARD,18,12);
    for(int i=0;i<9;i++){
        float x=-486+117*i;
        box(s,{x,0,-138},{4,624,7},brown,WOOD);
    }
    for(float d:{-1.f,1.f}){
        cylinder(s,{302*d,162,-129},{302*d,162,-96},123,copper,METAL,31);
        ring(s,{302*d,162,-93},X*118,Y*118,6,brass,METAL,39);
    }
    V eye(-83+108*q,51-62*q,689-128*q);
    s.cam=View(s.W,s.H,eye,{},1.26f-.17f*q);
    s.shadows(937,{-541,623,471},{},1.41f);
    Lighting l{s};l.bias=1.02f;l.key={1.11f,.93f,.76f};l.sky={.28f,.28f,.36f};l.bounce={.15f,.097f,.08f};
    s.develop([&](Surface a,int x,int y){
        if(a.mat!=PHOTO)return l.shade(a,x,y);
        float u=a.u,v=a.v;
        float angle=(u-.5f)*432/radius;
        float margin=min(min(u,1-u),min(v,1-v)*.377f);
        V c=cream;
        if(margin>.013f&&dot(a.view,album.dir({-sn(angle),0,cs(angle)}))>0){
            c=read(sweep.paper,Sweep::W,Sweep::H,((u-.013f)/.974f)*Sweep::W,((v-.0345f)/.931f)*Sweep::H);
            c=mix(c,gray(luma(c)),.44f)*V(1.01f,.96f,.81f)+V(9,5,5);
            c*=1+.053f*field(u*426,v*176);
        }
        V r=reflect(a.view,a.n);
        float pane=S(.15f,.029f,abs(r.x-.52f))*pos(r.z);
        return c*(.67f+.36f*sat(dot(a.view,a.n)))+V(87,97,103)*pane;
    });
    focus(s,len(eye)-13,11,52);
    printFilm(s,2.71f,.069f,.41f,1.06f,1);
}
}
void panorama(Stage& s){if(s.t<78)brigade::live(s);else brigade::open(s);}
