#include "studio.hpp"
namespace photomat {
using namespace studio;
constexpr V navy=rgb(0x171537),cherry=rgb(0xc42532),marigold=rgb(0xfabb36),pool=rgb(0x0a7982),enamel=rgb(0x6dd1bc),velvet=rgb(0x70285b),ivory=rgb(0xfff1cd);
constexpr int times[]={10,35,61,88};
struct Pair{
    Stage& s;
    float t,flash,bump,fall,tip,recover;
    Pair(Stage& s,float frame):s(s),t(frame){
        flash=0;
        for(auto f:times)flash+=g(t,f,1.11f);
        bump=window(15,27,31,43,t);recover=window(32,47,49,58,t);
        fall=S(48,80,t);tip=S(55,87,t);
    }
    V curtain(float u,float v){
        float x=(u-.5f)*1470;
        float fold=sn(65*u+v*.69f)+.39f*sn(130*u+1.21f*v);
        return V(x,(v-.5f)*1590,38*fold-289+4*sn(v*9+u*12+.13f*t));
    }
    void cubby(){
        s.grid(220,19,SILK,[&](float u,float v){
            float y=sn(65*u+v*.69f);
            V c=mix(velvet,cherry,.5f+.42f*y);
            return Point(curtain(u,v),c,u*1540,v*1700);
        });
        for(float d:{-1.f,1.f}){
            box(s,{664*d,0,0},{36,811,416},pool,PAINT);
            box(s,{636*d,0,401},{42,810,34},silver,STEEL);
            for(int j=0;j<6;j++)box(s,{653*d,0,-192+j*81.f},{31,800,6},enamel,PAINT);
            box(s,{298*d,0,472},{31,671,22},pool,PAINT);
            cylinder(s,{271*d,-664,489},{271*d,677,489},6,silver,STEEL,17);
            s.grid(53,18,SILK,cherry,315,1234,[&](float u,float v){
                return V(d*(289+213*u+26*sn(v*5)+11*sn(t*.11f+v*2)),(v-.5f)*1234,446+27*sn(u*31+v*4));
            });
        }
        s.grid(51,15,LEATHER,navy,1528,231,[&](float u,float v){
            float a=tau*u,r=powf(pos(sn(pi*v)),.27f);
            float press=(1-fall)*29*g(sn(a),-.1f,.57f);
            return V(r*274*sn(a),-551-54*cs(pi*v)-press,54+r*176*cs(a));
        },true);
        cylinder(s,{0,-643,64},{0,-522,64},66,silver,STEEL,19);
        box(s,{0,-384,436},{441,26,89},navy,LEATHER);
        s.stick({-436,-361,433},{436,-361,433},7,silver,STEEL,17);
    }
    void friendAt(float d){
        bool left=d<0;
        float phase=left?0:6;
        float stagger=S(23+phase,33+phase,t),down=S(48+phase,81+phase,t),off=S(63+phase,85+phase,t);
        float laugh=window(22+phase,35+phase,75,92,t),chuckle=sn(t*.55f+phase)*laugh;
        float sway=(left?.12f:-.48f)*bump+.25f*recover-.66f*down;
        float slide=65*bump+22*stagger-34*recover+257*down+226*off;
        V seat(112*d+slide,-526-447*off,25+41*d);
        Frame pelvis=pose(seat,-.11f*d);
        V shoulders=seat+V(-17*d+22*chuckle+60*bump-24*recover+119*down,377+11*chuckle-21*bump-133*down,12);
        Frame top=pose(shoulders,-.3f*d+.12f*stagger,-.14f*down,.18f*d+sway);
        V cheek=top(0,123,12)+V(d*7+7*chuckle,6+14*d-12*bump,15);
        Frame head=pose(cheek,-.06f*d-d*.23f*stagger+.25f*recover,.01f-.19f*laugh+.13f*chuckle,.03f*d+sway-.14f*stagger);
        V complexion=left?rgb(0xf0ad85):rgb(0xa96b44),outfit=left?marigold:pool,hair=left?rgb(0x421b20):rgb(0x1a1420);
        Material fabric=left?SPECIAL1:SPECIAL2;
        jacket(s,top,pelvis,134,86,outfit,fabric,.79f);
        Player a{s};
        a.skull=head;a.root=top.p;a.skin=complexion;a.flush=left?rgb(0xe07455):rgb(0xad453a);
        a.brow=hair;a.iris=left?rgb(0x39768b):rgb(0x482917);a.rouge=cherry;
        a.wide=left?-.31f:.25f;a.leanness=left?.11f:.1f;a.age=.21f;a.bridge=left?.91f:.76f;a.makeup=.79f;
        a.gaze=mix(V(0,1,1123),V(-d*186,18,71),window(15,22,36,48,t));
        a.smile=.18f+.77f*laugh+.13f*chuckle;a.laugh=.05f+.89f*laugh+.23f*chuckle;
        a.arch=.13f+.48f*bump+.14f*recover;a.aside=.24f*d;
        a.open=.91f+.22f*bump-.43f*laugh;a.blink=window(11,13,14,18,t)+window(34+phase,37+phase,41+phase,45+phase,t)+window(58,62,69,77,t);
        a.light=s.w<400;
        V pivot=head(0,-39,-9),root=top(0,-9,0);
        Frame neck=vertical(root,pivot-root);
        s.grid(29,14,FACE,complexion,213,97,[&](float u,float v){
            float r=33+12*sq(1-v)-3*sn(v*pi);return neck(sn(tau*u)*r,v*(len(pivot-root)+8),cs(tau*u)*r);
        },true);
        {
            Local c(s,neck);
            s.grid(52,8,CLOTH,navy,346,51,[&](float u,float v){
                float h=tau*u,r=49+14*v;
                return V(sn(h)*r,16-37*v+3*sn(h*3),cs(h)*r);
            },true);
            s.tube(48,6,CLOTH,ivory,[&](float u){
                float a=tau*u;return V(sn(a)*49,16+3*sn(3*a),cs(a)*49);
            },1.74f);
        }
        int mark=s.tri.size();
        dress(a,left?BOB:CURLS,hair,left?12:53,s.w>=400,chuckle);
        if(left){
            // Tie the bob under the ribbon. Trim stray low ends at the jaw.
            int first=s.verts.size();
            for(int i=mark;i<int(s.tri.size());i++)if(s.tri[i].mat==HAIR)first=min(first,s.tri[i].a);
            for(int i=first;i<int(s.verts.size());i++){
                auto& v=s.verts[i];V p=head.inverse(v.p);
                if(p.y< -64&&p.z>15&&abs(p.x)<64)v.p-=head.z*(S(-64,-96,p.y)*67);
                float band=window(35,44,70,74,p.y)*S(-3,23,p.z);
                v.p-=head.dir(unit(V(p.x,0,p.z))*band*17);
            }
        }
        littlePearls(s,head);
        {
            Local l(s,head);
            if(left){
                s.grid(46,9,CLOTH,cherry,517,22,[&](float u,float v){
                    float h=u*tau;
                    return V(92*sn(h),42+v*29+8*sn(h),93*cs(h)-8);
                },true);
                for(float k:{-1.f,1.f})s.egg({-42+24*k,86,73},{29,18,11},cherry,CLOTH,14,9,pose({},0,0,.38f*k));
                s.egg({-42,86,82},{14,13,11},ivory,GEM,12,8);
            }else{
                for(float k:{-1.f,1.f}){
                    ring(s,V(k*33,4,76),X*27,Y*23,3.8f,marigold,LEATHER,29,7);
                    s.stick({k*58,7,77},{k*82,0,7},3.4f,marigold,LEATHER,9);
                }
                s.tube(14,8,LEATHER,marigold,[&](float u){return V((u-.5f)*17,9+4*sn(pi*u),79);},2.7f);
            }
        }
        for(float k:{-1.f,1.f}){
            V root=top(k*112,-51,9),elbow=top(k*151,-237,58);
            V wrist=top(k*63,-286,171);
            float hold=left?window(32,49,57,71,t):window(23,37,55,73,t);
            if(k==d)wrist=mix(wrist,head(118*d,-64,111),hold);
            elbow=hinge(root,wrist,V(k,-.71f,.22f),192,168);
            limb(s,root,elbow,wrist,49,40,29,outfit,fabric,false,12);
            cylinder(s,wrist,mix(wrist,elbow,.15f),34,navy,CLOTH,13);
            hand(s,pose(wrist,.12f*d,-.11f,.72f*k-.38f*hold),complexion,.34f+.31f*hold,.25f,.81f,.69f,0);
            V hip=pelvis(70*k,24,0),knee=pelvis(93*k,35,243);
            limb(s,hip,knee,knee+V(0,-241,-34),77,56,45,navy,CLOTH,true,11);
        }
    }
    void expose(bool snapshot){
        float intensity=snapshot?1:flash;
        V eye=snapshot?V(0,-3,1305):V(-123+177*S(0,93,t),52-48*fall,1435);
        V at=snapshot?V(0,-37,0):V(22*fall,-61-31*fall,14);
        s.cam=View(s.W,s.H,eye,at,snapshot?2.15f:1.64f);
        s.shadows(snapshot?739:1198,{-148,228,971},{0,-83,0},.743f);
        Lighting light{s};
        light.key=mix(V(.62f,.47f,.36f),V(1.79f,1.71f,1.63f),intensity);
        light.sky={.21f,.28f,.39f};light.bounce={.19f,.097f,.09f};
        light.rim={.43f,.23f,.16f};light.bias=1.49f;light.soft=mix(3.31f,.46f,intensity);
        s.develop([&](Surface a,int x,int y){
            if(a.mat==SPECIAL1){
                a.mat=CLOTH;
                float u=frac(a.u/43)-.5f,v=frac(a.v/37)-.5f;
                a.c=mix(a.c,ivory,S(.049f,.037f,u*u+v*v));
            }
            if(a.mat==SPECIAL2){
                a.mat=SILK;
                a.c=mix(pool,enamel,.3f+.24f*sn(a.u*.23f)+.23f*sn(a.v*.29f));
            }
            V c=light.shade(a,x,y);
            return c;
        });
        if(!snapshot){
            focus(s,len(eye-at)-47,9,102);
            printFilm(s,3.3f,.14f+.39f*flash,.61f,1.12f+flash*.23f,3+flash*54);
        }
    }
    void poseBoth(bool snapshot){
        cubby();friendAt(-1);friendAt(1);expose(snapshot);
    }
};
struct Strip{
    static constexpr int n=315;
    vector<V> cells[4];
    Strip(bool control){
        for(int i=0;i<4;i++){
            if(i&&control){cells[i]=cells[0];continue;}
            Stage b(n,n,2,times[i],'d');Pair p(b,b.t);p.poseBoth(true);cells[i].swap(b.color);
        }
    }
    V develop(float u,float v){
        float x=u*4;int k=clamp(int(x),0,3);x=frac(x);
        if(x<.041f||x>.959f||v<.056f||v>.94f)return ivory;
        V c=read(cells[k],n,n,(x-.041f)/.918f*n,(v-.056f)/.884f*n);
        float g=luma(c),lum=S(21,287,g);
        return mix(V(17,24,34),V(247,241,217),lum)*.78f+c*.22f;
    }
};
void dispense(Stage& s){
    static Strip strip(s.control);
    float t=s.t,q=S(92,134,t),turn=S(111,143,t);
    float total=341,draw=71+270*q;
    auto sheet=[&](float u,float v){
        float x=u*total-draw,z=-x;
        float arc=sin(pi*z/draw),bow=18+27*(1-q);
        float y=(.5f-v)*91+arc*13+z*(.042f+.066f*turn);
        return V(156+x,y,19+bow*arc+3*sn(v*pi)+z*.073f);
    };
    box(s,{0,0,-99},{1314,613,67},pool,PAINT,4);
    for(int j=0;j<7;j++){
        box(s,{0,-223.f+77*j,-27},{621,3,4},enamel,WOOD);
    }
    for(float d:{-1.f,1.f}){
        box(s,{0,118*d,-6},{613,29,17},navy,LEATHER);
        s.stick({-615,88*d,14},{615,88*d,14},6.3f,silver,STEEL,13);
        for(int i=0;i<27;i++){
            s.egg({i*41.f-510,121*d,16},{10,11,7},mix(cherry,marigold*2.3f,pow4(.5f+.5f*cs((i+t/3.f)*pi*.5f))),LAMP,10,7);
        }
    }
    s.grid(112,22,PHOTO,[&](float u,float v){return Point(sheet(u,v),ivory,u,v);});
    box(s,{385,0,13},{229,88,13},navy,LEATHER);
    for(int i=0;i<2;i++){
        V p(168+i*31,0,38);
        cylinder(s,p-Y*69,p+Y*69,19,silver,STEEL,31);
        for(float d:{-1.f,1.f})ring(s,p+Y*(d*59),X*19,Z*19,4,brass,METAL);
    }
    box(s,{229,0,51},{17,89,14},enamel,PAINT);
    for(int i=0;i<4;i++)s.egg({228,-54+i*36.f,68},{7,7,4},brass,METAL,9,7);
    V edge=sheet(0,.62f);
    grip(s,pose(edge,.24f,-.04f,.23f),{},-1,.81f,rgb(0xb46b48));
    V eye(153-211*q,93-65*q,317+221*q);
    V at(122-124*q,7+7*q,43);
    s.cam=View(s.W,s.H,eye,at,1.28f-.21f*q,Y+X*(-.12f+.16f*q));
    s.shadows(913,{-322,421,337},{},1.15f);
    Lighting l{s};l.bias=.72f;l.key={1.31f,.86f,.62f};l.sky={.25f,.33f,.38f};
    s.develop([&](Surface a,int x,int y){
        if(a.mat!=PHOTO)return l.shade(a,x,y);
        V c=strip.develop(a.u,a.v);
        V r=reflect(a.view,a.n);
        return c*(.76f+.26f*pos(dot(a.n,a.view))+.037f*field(a.u*470,a.v*129))*mix(.57f,1.f,s.visibility(a.p,.9f))+V(37,46,69)*S(.132f,.04f,abs(r.x+.42f));
    });
    focus(s,len(eye-at),13,29);
    printFilm(s,2.34f,.09f,.52f,1.08f,2);
}
}
void booth(Stage& s){if(s.t<93){photomat::Pair p(s,s.t);p.poseBoth(false);}else photomat::dispense(s);}
