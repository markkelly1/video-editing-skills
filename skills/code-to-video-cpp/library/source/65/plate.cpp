#include "studio.hpp"
namespace collodion {
using namespace studio;
void sitter(Stage& s,int k,float turn){
    bool man=k==0,mother=k==1,last=k==3;
    float q=last?turn:0;
    float x=std::array<float,4>{-331,-112,113,333}[k];
    V p(x-28*q,std::array<float,4>{79,51,21,-21}[k]+12*q,-115+k*71);
    V base(x,-55-29*k,-137+k*72);
    Frame top=pose(base,.27f-.17f*k-.26f*q,0,.023f*k+.08f*q);
    V coat=std::array<V,4>{ink,wine,jade,rgb(0x655042)}[k];
    Frame hip=pose(base-Y*386,top.z.x);
    jacket(s,top,hip,man?174:154,91,coat,CLOTH,mother?.84f:.73f);
    for(float d:{-1.f,1.f}){
        V a=top(129*d,-44,0),b=top(163*d,-261,24),c=top(72*d,-354,165);
        limb(s,a,b,c,man?61:69,48,26,coat,CLOTH,false,10);
    }
    Player a{s};a.skull=pose(p,.19f-.12f*k-1.08f*q,-.014f+.054f*k-.31f*q,.02f-.04f*k+.24f*q);
    a.root=base;a.gaze=mix(V(34,62,1544),V(114,22,101),q);
    a.skin=std::array<V,4>{rgb(0xc69169),rgb(0xe9a581),rgb(0xd69765),rgb(0xe3b58a)}[k];
    a.flush=rgb(0xbe654c);a.brow=ink;a.iris=man?jade:rgb(0x63442b);
    a.wrinkle=k<2?1:.1f;a.age=k<2?1:.17f;a.wide=man?.39f:mother?.34f:last?.04f:-.36f;
    a.makeup=man?.03f:.34f;a.bridge=1.14f-.094f*k;a.leanness=mother?.23f:.34f;
    a.open=(man?.77f:.94f)-.29f*q;a.arch=.1f*k+.21f*q;a.aside=.13f*k-.21f;
    a.smile=.04f*k+.84f*q;a.laugh=1.06f*q;a.frown=man?.43f:mother?.19f:0;
    a.light=true;a.neck(man?1.42f:1.09f);
    V hairColor=std::array<V,4>{rgb(0x625045),rgb(0x51372e),rgb(0x8f5436),rgb(0x34222c)}[k];
    dress(a,std::array<Cut,4>{CROPPED,CHIGNON,WAVES,BOB}[k],hairColor,91+k,0);
    collar(s,top,man?62:54,cream,brass);
    if(man){
        moustache(a,hairColor,1.66f);
        lapels(s,top,ash);
        Local l(s,a.skull);
        for(float d:{-1.f,1.f}){
            ring(s,{d*30,2,75},X*22,Y*19,1.56f,brass,METAL,33,5);
            s.stick({d*52,2,74},{d*72,8,0},1.4f,brass,METAL,6);
        }
        s.tube(14,5,METAL,brass,[&](float v){return V((v-.5f)*18,3+5*sn(v*pi),76+sn(v*pi)*3);},1.7f);
    }else{
        littlePearls(s,a.skull);
        Local l(s,top);
        for(int i=0;i<(last?0:26);i++){
            float h=i/25.f-.5f;
            V p(h*176,(mother?-116.f:-76.f)+53*sq(2*h),108-52*sq(2*h));
            s.egg(p,{5,5,5},cream,GEM,9,6);
        }
        for(int i=0;i<(last?42:mother?33:0);i++){
            float b=tau*i/(mother?33:42);
            s.tube(9,6,LINEN,cream,[&](float u){return V(sn(b)*(46+(mother?56:31)*u),9-32*u-(mother?41:19)*u*pos(cs(b)),cs(b)*(41+(mother?62:50)*u));},[&](float u){return 2.9f+4*sq(u);});
        }
        if(!last){
        s.egg({0,-111,106},{17,22,9},brass,METAL,19,12);
        s.egg({0,-111,114},{12,16,6},ink,GEM,16,9);
        }else{
            for(int i=0;i<3;i++){
                float y=-68-i*32,z=89+i*12;
                s.egg({0,y,z},{6,6,5},cream,GEM,9,6);
            }
        }
        if(k==2){
            for(float d:{-1.f,1.f})s.grid(10,15,SILK,cream,52,141,[&](float u,float v){
                return V(d*(39+45*u-31*v),11-104*v+15*u,43+67*sn(v*1.8f)-4*u);
            });
        }
        if(mother){
            Local h(s,pose({-66,201,83},0,0,.15f));
            for(int i=0;i<5;i++){
                float a=tau*i/5;
                s.egg({15*sn(a),15*cs(a),0},{9,16,7},wine,SILK,10,7,pose({},0,0,-a));
            }
            s.egg({},{11,11,8},cream,GEM,10,7);
        }
    }
}
void studioBackground(Stage& s){
    panel(s,{0,0,-685},X*1282,Y*810,rgb(0x816651),WALL,7,8);
    for(int k=-2;k<=2;k++){
        V mid(k*289,-173,-438);
        box(s,mid,{118,163,29},ink,WOOD);
        for(int j=0;j<4;j++)ring(s,mid+Y*118+Z*(2*j),X*(115+9*j),Y*(184+9*j),6,j==1?brass:ash,WOOD,38,5);
        for(float d:{-1.f,1.f}){
            cylinder(s,mid+V(d*134,-296,12),mid+V(d*134,176,12),21,ash,WOOD,13);
            s.egg(mid+V(d*134,187,12),{29,43,28},brass,METAL,13,9);
        }
    }
    for(int k=0;k<2;k++)s.grid(123,18,SILK,ash,812,514,[&](float u,float v){
        return V((k?1:-1)*(227+576*u+142*v),v*783-283,-471+104*sn(u*39+v)+35*sn(u*81));
    });
}
struct Negative{
    int w=984,h=554;vector<V> image;
    Negative():image(w*h){
        // Separate shutter contributions for the held pose, the turn and the
        // laugh. All faces are exposed in exactly the same world and lens.
        for(int k=0;k<4;++k){
            Stage b(w,h,1,0,'a');
            b.cam=View(w,h,{4,31,1878},{0,-39,0},1.651f);
            b.shadows(1120,{-1096,1762,1349},{0,21,0},1.47f);
            studioBackground(b);
            float phase=std::array<float,4>{0,.34f,.7f,1}[k];
            for(int j=0;j<4;j++)sitter(b,j,phase);
            Lighting l{b};
            l.sky={.21f,.224f,.253f};l.bounce={.076f,.047f,.04f};l.soft=1.76f;
            l.rim={.24f,.251f,.29f};l.key={1.26f,1.27f,1.38f};
            b.develop([&](Surface a,int x,int y){return l.shade(a,x,y);});
            for(int i=0;i<w*h;++i){
                V c=b.color[i]/255.f;
                float actinic=dot(c,V(.11f,.48f,.41f));
                image[i]+=gray(sq(actinic)*std::array<float,4>{.37f,.071f,.09f,.469f}[k]);
            }
        }
    }
    float density(float u,float v){
        float lum=read(image,w,h,u*w,v*h).x;
        float q=powf(max(.001f,lum),.65f);
        float fieldStop=1-.54f*(sq(2*u-1)+sq(2*v-1))*.54f;
        return sat((q*1.41f-.058f)*fieldStop);
    }
};
struct Glass{
    Stage& s;
    float t,push,slide;
    Frame pane;
    Glass(Stage& s):s(s),t(s.t),push(S(12,143,t)),slide(S(12,115,t)){
        pane=pose({12-13*push,1+4*sn(t*.045f),0},-.26f+.33f*push,.15f-.29f*push+.014f*sn(.1f*t),-.083f+.12f*push);
    }
    void workshop(){
        s.def=rgb(0x533322);
        panel(s,{0,-172,0},X*1534,Z*980,rgb(0x9b5630),WOOD,19,18);
        panel(s,{0,38,-597},X*1342,Y*578,rgb(0x463432),PLASTER);
        for(int j=-2;j<=2;j++){
            box(s,{j*188.f,144,-521},{84,245,21},rgb(0xfff9dd)*1.37f,LAMP);
            for(int i=-1;i<=2;i++)box(s,{j*188.f,i*153.f,-484},{96,5,11},ash,WOOD);
        }
        for(int j=0;j<8;j++){
            V p((j%2?1:-1)*(248+38*(j/2)),-172,-143-82*noise(j,1));
            float h=171+117*noise(j,6);
            cylinder(s,p,p+Y*h,41,j%2?wine:jade,GLASS,23);
            s.egg(p+Y*h,{41,22,41},wine,GLASS,17,12);
            cylinder(s,p+Y*h,p+Y*(h+42),19,wine,GLASS,14);
            cylinder(s,p+Y*(h+37),p+Y*(h+58),22,brass,METAL,17);
            cylinder(s,p+Y*(h*.23f),p+Y*(h*.56f),42,cream,LINEN,23);
        }
        {
            Local l(s,pane);
            box(s,{},{181,102,2.6f},rgb(0x8a9c95),STEEL,3);
            s.grid(42,26,PHOTO,cream,1,1,[](float u,float v){return V((u-.5f)*360,(.5f-v)*202,2.74f);});
            grip(s,{},V(-181,-72,0),-1,.81f);
            grip(s,{},V(181,-60,0),1,.88f);
            V q(-434+456*slide,0,-14);
            Local r(s,pose(q,0,0,.072f-.168f*slide));
            box(s,{},{208,133,4},s.control?cream:ink,SPECIAL1,6);
        }
    }
    void run(){
        static Negative negative;
        V at(23*push,-1-3*push,0);
        V eye(-43+113*push,56-41*push,513-126*push);
        s.cam=View(s.W,s.H,eye,at,1.085f+.082f*push);
        s.shadows(919,{-481,745,393},{},1.39f);
        Lighting l{s};l.sky={.21f,.26f,.29f};l.bounce={.172f,.078f,.051f};l.key={1.13f,.93f,.67f};
        l.rim={.38f,.35f,.19f};l.bias=.76f;
        s.develop([&](Surface a,int x,int y){
            if(a.mat!=PHOTO)return l.shade(a,x,y);
            V p=pane.inverse(a.p);V ray=pane.inverse(a.p-a.view)-p;
            V strike=p+ray*((-10-p.z)/ray.z);
            V local=roll(strike-V(-434+456*slide,0,-10),-.072f+.168f*slide);
            float u=a.u,v=a.v;
            float gouge=fBm(u*81,v*43);
            float stain=field(u*5,v*3)+.5f*field(u*11,v*7);
            float dust=field(u*682,v*371);
            float edge=min(min(u,1-u),min(v,1-v)*.56f)-.012f;
            edge+=.009f*stain+.006f*gouge+.004f*dust;
            float paint=S(.003f,.006f,edge);
            float velvet=S(-208.4f,-207.6f,local.x)*S(208,207.4f,local.x);
            if(s.control)velvet*=.09f;
            float exposure=negative.density(u,v);
            float fleck=S(.75f,.92f,dust)*(.16f+.49f*S(.074f,0,edge));
            float silver=sat(exposure*(.982f+.09f*stain+.044f*gouge)+.046f*dust+fleck+.091f*gouge*S(.042f,0,edge))*paint;
            float mirror=pow4(1-sat(dot(a.n,a.view)));
            V r=reflect(a.view,a.n);
            float frame=S(.17f,.08f,abs(r.x+.38f))*S(-.03f,.17f,r.y)*S(.89f,.73f,r.y);
            float sash=S(.043f,.081f,abs(frac(r.x*8.4f)-.5f))*S(.041f,.085f,abs(frac(r.y*6.6f)-.5f));
            float rim=g(edge,.003f,.0018f)+.23f*g(edge,.01f,.004f);
            V back=mix(V(246,230,194)*(1+.041f*stain),V(9,10,13)*(1+.25f*field(u*464,v*288)),velvet);
            V reflection=V(184,192,184)*(.36f*frame*sash+mirror+.031f*stain+.068f+rim*.82f);
            // The backing is visible through clear collodion. Silver removes
            // transmitted light and sends reflected light back to the lens.
            V c=back*sq(1-silver)+V(224,222,209)*(silver*(.58f+.41f*velvet+.071f*pos(-r.x)));
            c+=reflection+V(13,11,8)*(gouge*.29f+dust*.58f);
            return c;
        });
        focus(s,len(eye-at)-4,25,29);
        printFilm(s,2.14f,.089f,.61f,1.092f,1);
    }
};
}
void plate(Stage& s){collodion::Glass c(s);c.workshop();c.run();}
