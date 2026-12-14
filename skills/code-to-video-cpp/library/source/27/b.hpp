#pragma once
#include "figure.hpp"
namespace promenade{
using namespace art;
enum {Skin=1,Hair,Eye,Dress,Straw,Silk,Jewels,Petals,Wood,Brass,Linen,Shade,Trunk,Leaf,
      Sky=100,Town,Grass,Lake,Plant,Mast,Boat,Sand,Border};
const V sunlit=rgb(0xffe995),red=rgb(0xd63238),blue=rgb(0x184983),indigo=rgb(0x27224c),cream=rgb(0xfff2d2),teak=rgb(0xb56d39),skin=rgb(0xfaad80);
struct Noon {
    Stage&s;float t,drag1,drag2,shift,effort,relax,reach,tip,blink,peek;
    V hip,shoulder;
    Frame head,hat,torso;
    Noon(Stage&s):s(s),t(s.t){
        drag1=S(.029f,.151f,t);drag2=S(.169f,.308f,t);
        shift=.156f*(drag1+drag2);
        effort=window(.001f,.052f,.302f,.365f,t);
        relax=S(.31f,.448f,t);
        reach=S(.32f,.515f,t)-S(.577f,.682f,t);
        tip=S(.441f,.542f,t)-.16f*S(.55f,.623f,t);
        peek=S(.79f,.854f,t);
        blink=1-window(.363f,.44f,.786f,.842f,t)-.89f*g(t,.173f,.019f)-.82f*g(t,.897f,.014f);
        hip=V(0,.396f,-.173f);
        float bend=-.143f-.303f*relax+.37f*effort+.073f*sn(13*pi*t)*effort+.19f*peek;
        torso=pose(hip,0,bend);
        shoulder=torso(0,.481f,0);
        V eye=shoulder+pitch({0,.191f,.019f},bend*.48f+.16f*effort+.19f*peek);
        head=pose(eye,.034f-.306f*peek+.048f*sn(6*t),
                        .057f+.153f*effort-.289f*relax+.119f*peek,-.088f*peek-.041f*sn(9*t));
        hat=head.child(pose({0,.086f,-.017f},.052f,.119f-.635f*tip,-.088f-.045f*tip));
    }
    void seat(){
        for(int k:{-1,1}){
            V a=V(k*.292f,.018f,-.363f);
            V b=V(k*.292f,.433f,.259f),c=V(k*.292f,.018f,.369f),d=V(k*.292f,1.108f,-.562f);
            auto slat=[&](V u,V v,float w=.023f){box(s,mix(u,v,.5f),{w,len(u-v)*.5f,.029f},teak,Wood,axes({},X,v-u));};
            slat(a,b,.019f);slat(c,d);slat({k*.292f,.193f,.221f},{k*.292f,.636f,.213f});
            slat({k*.292f,.628f,-.248f},{k*.292f,.635f,.267f},.042f);
            orb(s,{k*.317f,.302f,.054f},gray(.024f),rgb(0xe3a339),Brass);
            orb(s,{k*.317f,.621f,.22f},gray(.013f),BrassMetal(),Brass);
        }
        for(V p:{V(0,1.093f,-.547f),V(0,.421f,.253f),V(0,.096f,-.249f),V(0,.087f,.309f)})
            cylinder(s,p-X*.309f,p+X*.309f,.021f,.021f,teak,Wood);
        for(int i=0;i<11;i++){
            s.grid(3,24,Linen,[&](float u,float v){
                float x=((i+u)/11.f-.5f)*.52f;
                V q=v<.55f?mix(V(x,1.087f,-.54f),V(x,.326f,-.207f),v/.55f):
                             mix(V(x,.326f,-.207f),V(x,.424f,.26f),(v-.55f)/.45f);
                q.z-=.062f*sn(pi*v)*(1-15*x*x);
                return Point(q,i%2?cream:rgb(0xc8322f));
            });
        }
    }
    V brim(float a,float u){
        float r=.104f+.176f*u;
        return hat(orient(a,(-.015f+ .028f*cs(3*a-.8f)+.116f*tip*pos(cs(a))-.012f*sn(a))*sq(u),r));
    }
    void bonnet(){
        s.grid(67,12,Straw,[&](float u,float v){return Point(brim(u*tau,v),sunlit);},true);
        cord(s,[&](float u){return brim(tau*u,1);},.005f,.005f,indigo,Silk,72);
        {
            Local local(s,hat);
            lathe(s,{},.114f,[](float u){return .111f*sqrt(pos(1-powf(u,4.f)));},sunlit,Straw,40);
            cylinder(s,{0,.012f,0},{0,.055f,0},.113f,.111f,blue,Silk,36);
        }
        for(int j=0;j<5;j++){
            float a=-1.53f+.317f*j;
            V p=hat(orient(a,.058f+.016f*cs(j*2),.122f));
            for(int k=0;k<7;k++){
                float angle=k*tau/7;
                V offset=hat.dir(V(0,sn(angle),cs(angle))*.019f);
                orb(s,p+offset,{.023f,.016f,.02f},mix(red,rgb(0xff7958),noise(j,k)),Petals,9,hat);
            }
            orb(s,p-hat.x*.025f,gray(.014f),rgb(0xffc63a),Petals,9);
        }
        for(int k=0;k<2;k++){
            s.grid(15,5,Silk,[&](float u,float v){
                V p=hat(-.103f+k*.034f+.04f*u*sn(17*t+6*u+k),.056f-(.205f+k*.103f)*u,-.08f-.12f*u);
                p+=hat.x*((v-.5f)*.048f)+hat.z*((v-.5f)*.019f*sn(7*u));
                return Point(p,blue);
            });
        }
    }
    void portrait(){
        V chocolate=rgb(0x7a311e);
        limb(s,shoulder-torso.y*.093f,head(0,-.067f,-.012f),X,.076f,.055f,.007f,skin,Skin);
        Face f;f.skin=skin;f.hair=chocolate;f.blush=rgb(0xe0473d);f.iris=blue;
        f.grin=.13f+.546f*relax-.682f*peek;
        f.lift=1.6f*peek-.54f*effort;
        f.open=.012f+.495f*peek+.126f*effort;
        f.look=.063f+.49f*peek;f.wide=.05f+.92f*blink;
        f.up=-.15f*effort+.79f*peek;
        f.sculpt(s,head,74);
        for(int i=0;i<34;i++){
            float angle=1.01f+(tau-2.02f)*i/33;
            float k=noise(i*31+12);
            V p=head(orient(angle,.017f+.014f*sn(5*angle)+.023f*k,.089f));
            orb(s,p,{.019f+.015f*k,.031f+.021f*k,.034f},chocolate*(.79f+.31f*k),Hair,12,head);
        }
        for(int k:{-1,1}){
            V ear=head(.085f*k,-.041f,.007f);
            V tip=ear+V(.004f*k,-.046f,.008f*sn(24*t));
            cylinder(s,ear,tip,.002f,.0017f,rgb(0xffc74c),Jewels,7);
            orb(s,ear,gray(.009f),cream,Jewels,12);
            orb(s,tip,{.011f,.017f,.011f},cream,Jewels,12);
            cord(s,[&](float u){return head(k*(.079f+.009f*sn(13*u)),.05f-.112f*u,.053f-.032f*u+.012f*cs(13*u));},.014f,.0017f,chocolate,Hair,18);
        }
        orb(s,head(.002f,-.046f,-.115f),{.103f,.083f,.091f},chocolate,Hair,24,head);
        bonnet();
    }
    void costume(){
        auto blouse=[&](float a,float u){
            float radius=knots(u,{.191f,.169f,.131f,.128f,.147f,.18f,.194f,.158f,.065f});
            float depth=knots(u,{.15f,.133f,.107f,.099f,.122f,.147f,.137f,.102f,.064f});
            float fold=1+.04f*sn(13*a+5*u);
            return torso(radius*sn(a)*fold,.534f*u,depth*cs(a)*fold+.024f*sn(pi*u));
        };
        s.grid(42,26,Dress,[&](float u,float v){return Point(blouse(tau*u,v),blue);},true);
        for(int j=0;j<2;j++)s.grid(48,8,Silk,[&](float u,float v){
            float a=tau*u,h=.702f+.15f*v+.071f*(1-cs(a))+.021f*j;
            return Point(blouse(a,h)+torso.dir(orient(a,0,.009f+j*.003f)),j?cream:red);
        },true);
        for(int k:{-1,1})orb(s,blouse(0,.755f)+torso.x*(k*.047f)+torso.z*.046f,{.059f,.031f,.017f},red,Silk,18,torso.child(pose({},0,0,k*.36f)));
        for(int k:{-1,1}){
            V knee=V(k*.113f,.414f,.241f+.051f*k);
            V foot=V(k*.126f,.066f,.449f+k*.077f+.122f*(1-drag1)-.15f*drag2);
            limb(s,knee,foot,X,.058f,.038f,.011f,skin,Skin);
            barefoot(s,pose(foot-Y*.066f,k*.21f),k,skin,Skin);
        }
        s.grid(76,34,Dress,[&](float u,float v){
            float a=tau*u,h=knots(v,{.122f,.143f,.208f,.226f,.277f,.32f,.339f}),b=cs(a);
            V pivot=cubic(torso(0,.188f,0),V(0,.418f,.34f),V(0,.427f,.268f),V(0,.219f,.382f),v);
            float r=.957f+.06f*sn(19*a+5*v)+.021f*sn(14*a-4*v);
            V p=pivot+V(h*sn(a),b*.089f*sn(pi*v),b*(.121f+.02f*v))*r;
            p.y+=.018f*sn(8*a)*v;
            return Point(p,v>.88f&&v<.96f?cream:blue);
        },true);
    }
    void arms(){
        for(int k:{-1,1}){
            V sh=shoulder+torso.x*(k*.167f);
            V grip=V(k*.302f,.67f,.155f-.03f*effort);
            float active=k<0?reach:0;
            V touch=brim(-1.043f,.964f);
            V w=mix(grip,touch+V(-.072f,-.076f,.013f),active)+V(-.124f,.071f,.114f)*sn(pi*active);
            V el=ik(sh,w,V(.59f*k,-.96f,.37f+.49f*active),.291f,.269f);
            limb(s,sh,el,Y+.55f*Z,.064f,.041f,.009f,skin,Skin);
            limb(s,el,w,X,.041f,.028f,.008f,skin,Skin);
            orb(s,el,gray(.042f),skin,Skin);orb(s,w,gray(.028f),skin,Skin,12);
            loft(s,sh+unit(sh-el)*.079f,mix(sh,el,.567f),X+Y*.43f,blue,Dress,[&](float u,float a){
                float r=.048f+.048f*sn(pi*u)+.014f*cs(12*a)*sq(sn(pi*u));
                return V(r*sn(a),0,r*cs(a));
            },27,16);
            cylinder(s,mix(sh,el,.517f),mix(sh,el,.611f),.062f,.057f,cream,Silk,20);
            hand(s,axes(w,Z+Y*.53f,mix(Z-Y*.3f,unit(touch-w),active)),skin,Skin,.59f-.36f*active,k,.17f);
        }
    }
    static V BrassMetal(){return rgb(0xc59338);}
    void draw(){
        Frame place=pose(V(-.584f,0,.087f),1.28f);place.p+=place.z*shift;
        Local local(s,place);seat();costume();portrait();arms();
    }
};
float awning(float t){return -1.71f+2.28f*S(.493f,.909f,t);}
void landscape(Stage&s){
    R r{2294};
    s.grid(15,9,Sky,[](float u,float v){return Point(V((u-.5f)*152,v*51-18,-46),cream);});
    s.grid(29,18,Sand,[](float u,float v){float x=(u-.5f)*12,z=-2+v*6;return Point({x,-.005f,z},sunlit);});
    s.grid(32,15,Lake,[](float u,float v){return Point({(u-.5f)*33,-.07f,-31.4f+v*30.f},blue);});
    for(int i=0;i<31;i++){
        float x=-16+i*1.081f,h=r(1.26f,2.73f);
        orb(s,{x,.1f,-22},{r(2,6),h,4},mix(rgb(0x588781),rgb(0x79a78a),r()),Town,10);
    }
    for(int i=0;i<55;i++){
        float x=r(-13,13),h=r(.523f,2.09f),w=r(.21f,.66f);
        if(i%5==0){h*=2;w*=.61f;}
        orb(s,{x,h*.274f,-15-r(0,2)},{w,h,w},mix(rgb(0x589662),rgb(0x226663),r()),Plant,12);
    }
    for(int k=-1;k<=2;k++){
        float x=k*4.92f+.82f,z=-13;
        box(s,{x,.32f,z},{1.28f,.31f,.63f},rgb(0xe89f61),Town);
        for(int i=0;i<8;i++)cylinder(s,{x-1.26f+i*.36f,.52f,z+.56f},{x-1.26f+i*.36f,1.45f,z+.56f},.047f,.034f,cream,Town,8);
        box(s,{x,1.42f,z},{1.52f,.088f,.69f},red,Town);
        orb(s,{x,1.431f,z},{1.311f,.403f,.76f},rgb(0x3f838a),Town,18);
        cylinder(s,{x,1.66f,z},{x,2.17f,z},.037f,.027f,indigo,Mast);
        s.grid(8,2,Mast,[&](float u,float v){return Point({x+.611f*u,2.174f-.166f*v+.057f*sn(7*u-23*s.t),z+.024f*sn(9*u)},red);});
    }
    for(int k=0;k<3;k++){
        float x=k*4.92f+.82f,z=-13.f;
        for(int i=0;i<7;i++){
            V q={x-1.083f+i*.36f,.42f,z+.671f};
            box(s,q,{.113f,.142f,.012f},indigo,Town);
            box(s,q+Y*.16f,{.132f,.028f,.026f},cream,Town);
            cylinder(s,q+Y*.55f-X*.18f,q+Y*.58f-X*.18f,.06f,.069f,teak,Town,7);
        }
        for(int i:{0,1})box(s,{x,.68f+.641f*i,z+.69f},{1.451f,.033f,.041f},i?sunlit:cream,Town);
        for(int j=-1;j<=1;j++)box(s,{x+j*.305f,.128f,z+.697f},{.091f,.18f,.031f},rgb(0xa04b32),Town);
    }
    for(int k:{0,1,2}){
        float x=1.06f+3.27f*k-.51f*s.t,z=-5.1f-2.f*k;
        s.grid(8,4,Boat,[&](float u,float v){
            float a=(u-.5f)*2.f;return Point({x+a*.73f,-.07f+.131f*(v+a*a*.43f),z+.211f*(1-a*a)*sn(v*pi)},k?indigo:rgb(0xcd582d));
        });
        arc(s,{x-.69f,.116f,z+.067f},{x,-.01f,z+.092f},{x+.702f,.116f,z+.082f},.013f,cream,Boat);
        cylinder(s,{x-.41f,.127f,z+.175f},{x+.33f,.117f,z-.205f},.011f,.013f,teak,Boat,6);
        if(k==0)continue;
        cylinder(s,{x,.01f,z},{x,1.64f,z},.011f,.011f,teak,Mast,6);
        s.grid(7,5,Boat,[&](float u,float v){return Point({x-.04f-.483f*u*(1-v),.135f+v*1.385f,z+.127f*sn(pi*u)*(1-v)},cream);});
    }
    for(int j=0;j<2;j++){
        float x=j?1.98f:-1.66f,z=-.97f;
        V bark=rgb(0x684338);
        cord(s,[&](float u){return V(x-.126f*sn(u*pi),u*2.56f,z+.098f*u);},.18f,.086f,bark,Trunk,12,13);
        for(int k:{-1,1}){
            V p={x-.103f,1.32f,z+.07f};
            cord(s,[&](float u){return p+V(k*.78f*u,1.25f*u+.106f*sn(6*u),.15f*u);},.115f,.032f,bark,Trunk,8,9);
            for(int i=0;i<18;i++){
                V q=p+V(r(.1f,1.11f)*k,r(.581f,1.367f),r(-.56f,.3f));
                orb(s,q,r.v(.11f,.38f),mix(rgb(0x256956),rgb(0x9da834),r()),Leaf,9);
            }
        }
        for(int i=0;i<42;i++){
            float h=r(.09f,.32f);
            V p={x+r(-.639f,.588f),0,z+r(-.334f,.617f)};
            V q=p+V(.071f*sn(5*s.t+i),h,r(-.08f,.08f));
            cylinder(s,p,q,.004f,.003f,rgb(0x468544),Plant,5);
            orb(s,q,gray(r(.016f,.041f)),i%3?red:cream,Petals,8);
        }
    }
    // The scalloped edge travels along the actual ray that shades the sitter.
    float e=awning(s.t);
    for(int j=0;j<19;j++){
        float z=j*.218f-1.97f;V c=j%2?cream:rgb(0x23729e);
        s.grid(9,4,Shade,[&](float u,float v){
            return Point({mix(-3.f,e,u),1.665f+.13f*(1-u)+.022f*sn(3*u+6*s.t),z+v*.218f},c);
        });
        s.grid(5,8,Shade,[&](float u,float v){
            return Point({e+.014f*sn(6*u+16*s.t),1.665f-.097f*u-.054f*sn(pi*v)*u,z+v*.218f},c);
        });
    }
}
struct Touch {
    Stage&s;
    V sun=unit(V(.925f,.824f,.328f));
    float scale(int m)const{
        switch(m){
        case Skin:return .0063f;case Hair:return .0085f;case Eye:return .0032f;
        case Dress:case Straw:case Silk:case Wood:return .0094f;
        case Sky:return .183f;case Town:return .075f;case Plant:return .06f;
        case Lake:return .045f;case Boat:case Mast:return .034f;
        case Sand:return .0137f;case Leaf:return .021f;
        default:return .0087f;
        }
    }
    float light(V p,V n,int m){
        float v=s.visibility(p,.008f);
        float lit=.26f+.74f*S(-.318f,.936f,dot(n,sun));
        if(m==Skin||m==Eye||m==Hair||m==Jewels){
            float open=S(.406f,.546f,s.t),edge=p.x+(1.66f-p.y)*sun.x/sun.y-awning(s.t);
            v=mix(v,S(-.018f,.021f,edge),.93f*open);
            lit=.15f+.85f*S(-.421f,.813f,dot(n,sun));
        }
        return sat(lit*(v*.93f+.07f));
    }
    V shade(Surface a){
        V p=a.p,n=a.n,c=a.c;
        int m=a.mat;float k=light(p,n,m);
        if(m==Sky){float cloud=fb(p.x*.134f,p.y*.29f)+.24f*cs(p.y*.81f)+.12f*sn(.28f*p.x);
            c=mix(rgb(0xffe4b0),rgb(0x53b2d3),S(-.13f,8.f,p.y));
            c=mix(c,rgb(0xffedcf),.82f*S(.19f,.66f,cloud));k=.73f+.115f*n2(p.x*.57f,p.y*1.5f);}
        if(m==Lake){
            float y=p.z*16;
            c=mix(rgb(0x237fb4),rgb(0x87dbcc),.51f+.44f*n2(3*p.x+.86f*s.t,y+s.t));
            k=.67f+.26f*n2(p.x+.73f*s.t,y*.6f);
        }
        if(m==Sand){
            float lane=abs(p.z-.96f*sn(p.x*1.3f));
            c=mix(rgb(0x8dbb33),rgb(0xffd188),S(.29f,.062f,lane-1.12f));
            k*=.86f+.16f*n2(3*p.x,4*p.z);
        }
        if(m==Town||m==Plant||m==Boat)k=.364f+.54f*S(-.33f,.94f,dot(n,sun));
        V garden=mix(rgb(0x251979),rgb(0x5988dc),sat(lum(c)/213.f));
        V cool=mix(c*V(.614f,.618f,.841f),garden,.368f);
        V hot=c*V(1.06f,.942f,.79f)+V(31,28,7);
        if(m==Skin){cool=V(132,88,126)*(c*V(.0041f,.0061f,.0082f));hot=c*V(1.04f,1.12f,.956f)+V(22,13,4);}
        if(m==Eye){cool=c*.824f;hot=c+V(13,8,7);}
        if(m==Skin||m==Hair||m==Eye){
            float diffuse=dot(n,unit(V(.939f,.311f,.32f)));
            cool*=.949f+.25f*diffuse;hot*=.946f+.183f*diffuse;
            if(m==Skin)cool+=V(23,14,18);
        }
        if(m==Sky){cool=c*V(.75f,.827f,1.21f);hot=c+V(13,7,0);}
        float f=scale(m);
        float u=a.u/f,v=a.v/f;
        u+=.294f*sn(v*.41f+u*.13f)+.221f*cs(u*.77f-v*.33f);
        v+=.316f*sn(u*.453f+v*.15f)+.13f*cs(u*.74f+v*.52f);
        int j=floorf(v);float base=u-.47f*(j&1);int i=floorf(base);
        float dx=frac(base)-.5f-.219f*randpm(i,j,1729),dy=frac(v)-.5f-.226f*randpm(i,j,923);
        float radius=.417f+.096f*randpm(i,j,237),rim=sq(dx)+sq(dy);
        float aa=clamp(len(p-s.cam.f.p)/(f*s.cam.lens),.023f,.35f);
        float dotMask=S(radius*radius+aa*.46f,radius*radius-aa*.46f,rim);
        V local=mix(cool,hot,k);
        if(s.control)return local;
        V ultramarine=rgb(0x35279c),citrine=rgb(0xffde39),madder=rgb(0xf13c27),malachite=rgb(0x32bf9c);
        float seed=noise(i,j,2478),h=noise(i,j,813),tint=noise(i,j,552);
        float sunRate=.07f+.81f*k;
        V dotColor=mix(cool,hot,S(seed-.115f,seed+.115f,sunRate));
        V pigment=h<.17f?ultramarine:h<.33f?citrine:h<.46f?madder:h<.68f?malachite:h<.84f?rgb(0xfffcde):rgb(0xea729a);
        float stroke=m==Skin?.307f:m==Eye?.046f:m==Jewels?.174f:.469f;
        dotColor=mix(dotColor,pigment,stroke*(.28f+.74f*tint));
        dotColor+=gray(24*randpm(i,j,954)-13*dx-18*dy);
        V ground=chroma(local,1.31f)*.934f+V(7,2,1);
        V res=mix(ground,dotColor,dotMask);
        return mix(res,local,.82f*S(.19f,.41f,aa));
    }
};
void run(Stage&s){
    Noon actor(s);
    float a=S(.052f,.811f,s.t),d=3.225f-2.062f*a;
    V focus=mix(V(-.357f,.563f,.061f),V(-.482f,.981f,.113f),a);
    V eye=focus+unit(V(.213f+.021f*a,-.084f+.099f*a,1))*d;
    s.cam=View(s.W,s.H,eye,focus,.983f);
    Touch paint{s};
    s.shadows(1520,paint.sun*16,V(0,.686f,0),3.414f);
    actor.draw();landscape(s);
    s.develop([&](Surface a,int,int){return paint.shade(a);});
}
}
