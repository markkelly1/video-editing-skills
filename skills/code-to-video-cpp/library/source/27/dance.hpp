#pragma once
#include "figure.hpp"
namespace waltz {
using namespace art;
enum {SKIN=1,HAIR,FINE,GOWN,WOOL,SILK,STRAW,ROSE,BARK,LEAF,FLOWER,CAFE,POLE,BOAT,CLOTH,FEET,
    SKY=100,BANK,PAVING,RIVER,CLOUD,SAIL,LIGHT,STEM,FALLING,RAIN};
const V gauze=rgb(0xfff7e1),ivory=rgb(0xfff5cb),pink=rgb(0xf14b61),navy=rgb(0x242443),suit=rgb(0x292e50),gold=rgb(0xffca68);
void flower(Stage&s,V p,float r,V hue,int seed,int m=ROSE){
    Frame f=pose(p,.42f*randpm(seed),-.42f+.54f*randpm(seed,3));
    for(int j=0;j<5;j++){
        float a=tau*j/5+.31f*seed;
        orb(s,f(dir(a)*(.52f*r)),V(.57f,.38f,.38f)*r,hue*(1+.15f*cs(a)),m,6,f.child(pose({},0,0,a)));
    }
    orb(s,f({0,0,.3f*r}),gray(.34f*r),rgb(0xffc162),m,6);
}
inline float spin(float t){return -.2f+(.32f*t+.68f*S(.10f,.87f,t))*tau-.12f*S(.78f,1,t);}
inline float flare(float t){return S(.08f,.41f,t)*S(.89f,.63f,t);}
inline float dip(float t){return S(.77f,.946f,t)-.26f*S(.948f,1.04f,t);}
inline V center(float t){return {-.19f+.32f*t+.085f*sn(2*tau*t),0,.06f*sn(tau*t-.6f)+.26f*t};}
inline float spacing(float t){return .261f+.091f*flare(t)-.026f*dip(t);}
inline Frame core(float t,int k){
    float a=spin(t)+k*.024f;
    V origin=center(t)+yaw({k*spacing(t),0,.054f*k},a);
    return pose(origin,a-pi*.5f*k);
}
inline Frame sole(int k,int side,float plant){
    Frame r=core(plant,k);
    float open=S(.748f,.882f,plant);
    float retreat=(k>0?.098f:side<0?.112f:.047f)*open;
    return pose(r((.101f+.027f*open)*side,0,-.019f-.047f*side*k-retreat),spin(plant)-pi*.5f*k+side*(.15f+.121f*open));
}
Frame step(float t,int k,int side){
    float cadence=min(t*13.f,11.986f);
    float foot=cadence+(k*side==1?1.f:0.f),base=floorf(foot*.5f)*2-(k*side==1?1.f:0.f);
    float start=(base+.5f)/13,finish=(base+2.5f)/13;
    Frame a=sole(k,side,start),b=sole(k,side,finish);
    float f=S(.935f,1.984f,cadence-base),h=sn(f*pi),d=k>0&&side>0?dip(t):0;
    V p=mix(a.p,b.p,f)+Y*(h*.087f)+core(t,k).z*(-.088f*h);
    p=mix(p,core(t,k)(.129f,.335f,-.68f),d);
    float angle=mix(spin(start),spin(finish),f)-pi*.5f*k+side*.15f;
    float press=(k<0&&side<0?.159f:0.f)*dip(t);
    float roll=press+.158f*window(.677f,.99f,1.14f,1.49f,cadence-base)*(k>0&&side>0?0:1);
    p+=Y*(.163f*sn(roll))+yaw(Z,angle)*(.163f*(1-cs(roll)));
    return pose(p,angle,.29f*h+.974f*d+roll);
}
// Sole, arch and instep share a continuous section. Five pads curl independently
// towards the water, leaving the near heel free to rise against the last beat.
void danceFoot(Stage&s,Frame foot,int side,V skin,bool bride){
    Local local(s,foot);
    float scale=bride?.91f:1.f;
    s.grid(16,22,FEET,[&](float u,float v){
        float theta=u*tau;
        float heel=knots(v,{.036f,.005f,.001f,.003f,.013f,.017f,.01f,.003f,.001f,.003f,.008f});
        float bridge=knots(v,{.041f,.059f,.08f,.085f,.071f,.058f,.049f,.042f,.036f,.029f,.023f});
        float radius=knots(v,{.003f,.027f,.034f,.034f,.031f,.032f,.037f,.044f,.047f,.044f,.025f});
        float k=.5f+.5f*cs(theta),z=-.056f+.209f*v;
        float x=radius*sn(theta)+.005f*side*sn(v*tau);
        float arch=.01f*g(v,.51f,.136f)*pos(-sn(theta)*side);
        V c=mix(skin*V(.81f,.59f,.63f),skin,S(.016f,.752f,k));
        return Point({x*scale,mix(heel+arch,bridge,k),z*scale},c,u,v);
    },true);
    for(int j=0;j<5;j++)s.grid(10,5,FEET,[&](float u,float v){
        float a=j*.25f,theta=tau*u;
        float tip=knots(a,{.191f,.194f,.184f,.173f,.156f});
        float width=.0127f-.006f*a;
        float radius=width*(.64f+.362f*sn(4.23f*v))*sqrt(pos(1-sq(v*v*v)));
        float x=(-.036f+.073f*a+.003f*v*(a-.5f))*side+radius*sn(theta);
        float y=.015f-.005f*a+.002f*sn(pi*v)+radius*cs(theta);
        V c=skin*V(1.f,.934f,.892f)*(.874f+.117f*cs(theta));
        c=mix(c,rgb(0xffdfc0),S(.57f,.86f,v)*S(.34f,.94f,cs(theta)));
        return Point({x*scale,y,mix(.122f,tip,v)*scale},c,u,v);
    },true);
}
struct Dancer{
    int k;float t;bool bride;
    Frame root,body,head;
    V skin,hair,hip,shoulder;
    Dancer(float t,int k):k(k),t(t),bride(k>0),root(core(t,k)){
        float rise=.028f*sn(13*pi*t-.7f)-.021f*cs(4*pi*t);
        float d=dip(t),sway=.083f*sn(4*pi*t+.21f);
        hip=root(0,(bride?.866f:.908f)+rise-d*(bride?.138f:.108f),.018f);
        body=pose(hip,spin(t)-k*pi*.5f+.06f*sn(5*pi*t),
            (bride?-.062f:.073f)-.023f*flare(t)+.028f+.086f*flare(t)+(bride?-.566f:.389f)*d,sway*(bride?1.f:.4f));
        shoulder=body(0,bride?.505f:.536f,0);
        V eye=body(0,bride?.688f:.726f,.044f+.04f*S(.01f,.21f,t));
        head=pose(eye,spin(t)-k*pi*.5f+.13f*k+.065f*sn(5*pi*t),
            (bride?-.137f:.18f)+(bride?-.503f:.296f)*d,.107f*sn(tau*t+.3f)+k*.052f);
        skin=rgb(bride?0xffbb93:0xe29671);hair=rgb(bride?0x913931:0x4b2830);
    }
    V acromion(int side)const{return shoulder+body.x*(side*(bride?.156f:.183f));}
    void legs(Stage&s){
        for(int j:{1,-1}){
            auto ankle=step(t,k,j);
            V A=root.x*(.086f*j)+hip,B=ankle(0,.069f,0);
            V K=ik(A,B,root.z+root.x*(.15f*j),bride?.411f:.436f,bride?.419f:.432f);
            if(bride){
                limb(s,A,K,root.x,.084f,.052f,.018f,skin,SKIN);
                limb(s,K,B,root.x,.051f,.028f,.014f,skin,SKIN);
                orb(s,K,{.051f,.06f,.05f},skin,SKIN);
            }else{
                limb(s,A,K,root.x,.096f,.075f,.013f,navy,WOOL);
                orb(s,K,{.079f,.084f,.075f},navy,WOOL);
                V end=mix(K,B,.74f);
                limb(s,K,end,root.x,.076f,.074f,.008f,suit,WOOL);
                limb(s,end,B,root.x,.052f,.029f,.001f,skin,SKIN);
                limb(s,end,mix(end,K,.19f),root.x,.081f,.08f,.004f,rgb(0x3b4468),WOOL);
            }
            danceFoot(s,ankle,j,skin,bride);
        }
    }
    void headpiece(Stage&s){
        V n=head(0,-.083f,-.017f);
        limb(s,shoulder-body.y*.073f,n,body.x,.075f,.056f,.002f,skin,SKIN);
        Face a;a.skin=skin;a.hair=hair;a.femme=bride;
        a.grin=.62f+.316f*flare(t);a.open=.45f*flare(t);a.look=-k*.45f;
        a.wide=.61f-.48f*dip(t)-.55f*g(t,.16f,.019f);
        a.up=bride?.27f:-.25f;a.sculpt(s,head);
        if(bride){
            V chignon=head(0,.063f,-.11f);
            orb(s,chignon,{.098f,.096f,.092f},hair,HAIR,18,head);
            for(int i=0;i<30;i++){
                float e=tau*i/30;
                V p=head(orient(e,.069f+.022f*cs(e)+.014f*sn(e*3),.084f));
                orb(s,p,{.029f,.039f,.031f},mix(hair,rgb(0xd46c37),.4f*noise(i+65)),HAIR,10,head);
                if(i%2==0)flower(s,p+head.y*.03f+head.dir(orient(e,0,.013f)),.021f+.015f*noise(i),i%3?ivory:pink,i);
            }
            for(int side:{-1,1}){
                orb(s,head(.087f*side,-.052f,.004f),{.01f,.015f,.009f},ivory,FINE,9);
                cord(s,[&](float u){
                    return head((.084f+.009f*sn(14*u))*side,.064f-.151f*u,.045f+.013f*cs(13*u)-.096f*u*u);
                },.013f,.002f,hair,HAIR,13);
            }
            // Two silk ribbons trail the head with increasing phase lag.
            for(int j=0;j<3;j++)s.grid(26,5,SILK,[&](float u,float v){
                float a=spin(t-.086f*u),phase=9*u-23*t+j;
                float wide=j==0?.055f:.014f;
                V p=chignon+yaw(V((.14f+.37f*flare(t)+.26f*dip(t))*u+.076f*sn(phase)*u+.001f*j,
                    -.48f*u-.145f*u*u+.15f*sn(7*u-14*t+j*.64f)*u,
                    (.03f+.136f*j)*u-.22f*u*flare(t)),a);
                p+=yaw(V(.018f*sn(phase),wide*cs(phase),wide*sn(phase))*(2*v-1),a);
                return Point(p,j==0?gauze:j==1?pink:gold,u,v*.08f);
            });
        }else{
            Frame hat=head.child(pose({0,.083f,-.015f},-.025f,-.24f,-.13f));
            Local local(s,hat);
            cylinder(s,{0,-.008f,0},{0,.006f,0},.185f,.181f,rgb(0xfad597),STRAW,36);
            cylinder(s,{0,.002f,0},{0,.096f,0},.115f,.106f,ivory,STRAW,26);
            cylinder(s,{0,.011f,0},{0,.043f,0},.117f,.115f,rgb(0xa72d43),SILK,26);
        }
    }
    void torso(Stage&s){
        float height=bride?.534f:.566f;
        auto front=[&](float a,float u){
            float width=bride?knots(u,{.175f,.144f,.12f,.132f,.147f,.161f,.186f,.088f}):
                            knots(u,{.18f,.169f,.15f,.156f,.17f,.188f,.218f,.083f});
            float depth=bride?knots(u,{.135f,.109f,.093f,.099f,.124f,.145f,.111f,.08f}):
                            knots(u,{.137f,.126f,.114f,.118f,.131f,.136f,.122f,.096f});
            float pleat=1+.035f*sn(14*a+5*u)*sq(sn(pi*u));
            return body(width*sn(a)*pleat,u*height,depth*cs(a)*pleat+.017f*sn(u*pi));
        };
        s.grid(42,20,bride?GOWN:WOOL,[&](float u,float v){float a=u*tau;return Point(front(a,v),bride?gauze:suit,v*height,u*.86f);},true);
        if(bride){
            s.grid(38,6,SILK,[&](float u,float v){float h=.245f+.108f*v,a=u*tau;return Point(front(a,h)+body.dir(orient(a,.005f*sn(7*a),.008f)),pink,h,u);},true);
            for(int j:{-1,1}){
                orb(s,body(j*.068f,.163f,-.127f),{.09f,.048f,.035f},pink,SILK,12,body.child(pose({},0,0,j*.46f)));
            }
            for(int j=0;j<18;j++){
                float a=(j-8.5f)*.142f;
                orb(s,front(a,.844f+.099f*(1-cs(a)))+body.z*.006f,gray(.009f),ivory,FINE,8);
            }
        }else{
            s.grid(10,12,GOWN,[&](float u,float v){float a=(2*u-1)*(.05f+.75f*v),h=.54f+.451f*v;return Point(front(a,h)+body.z*.007f,ivory,h,u);});
            for(int j:{-1,1}){
                s.grid(5,10,WOOL,[&](float u,float v){float a=j*(v*.71f+u*.366f),h=.45f+.502f*v;return Point(front(a,h)+body.z*(.014f+.01f*u),rgb(0x3b3a54),h,u);});
                orb(s,body(.043f*j,.51f,.127f),{.045f,.032f,.016f},navy,WOOL,14,body);
                s.grid(13,14,WOOL,[&](float u,float v){
                    float a=j*(pi-.18f-.972f*u);
                    V p=body(.183f*sn(a)*(1+v*.51f),.108f-.395f*v+.103f*u*v,
                    .142f*cs(a)-.245f*(.39f+flare(t))*v+.031f*sn(14*u-18*t)*v);
                    return Point(p,suit*.89f,v,u);
                });
            }
            for(int j=0;j<3;j++)orb(s,front(0,.56f-j*.18f)+body.z*.012f,gray(.009f),gold,FINE,8);
            for(int i=0;i<5;i++)flower(s,front(-.82f+.16f*sn(4*i),.767f+.05f*cs(4*i))+body.z*.019f,.022f,i%2?ivory:pink,i);
        }
    }
    void skirt(Stage&s){
        if(!bride)return;
        struct Leg {V a,b,c;};
        std::array<Leg,2> legs;
        for(int j:{-1,1}){
            V A=root.x*(.086f*j)+hip,B=step(t,k,j)(0,.069f,0),K=ik(A,B,root.z+root.x*(.15f*j),.411f,.419f);
            legs[(j+1)/2]={root.inverse(A),root.inverse(K),root.inverse(B)};
        }
        auto silk=[&](float a,float u){
            float f=flare(t),d=dip(t),front=cs(a),rear=pos(-front);
            float twist=1.46f*f*u+sn(5*t)*.28f;
            float fold=.069f*sn(12*a+twist*1.62f)+.039f*cs(21*a+twist)+.022f*sn(34*a+9*u)+.053f*cs(5*a-14*t);
            float wind=sn(3*a+19*t);
            float r=(.146f+(.363f+.18f*f+.056f*wind)*powf(u,.78f))*(1+fold*sat(2*u));
            V p=body(0,.148f,0)+root.dir(V(r*sn(a)-.086f*u*u*f,-(.732f-.146f*f-.12f*d)*u,
                    r*front*(1-.42f*pos(front))-.038f*u-.04f*d*u-.159f*rear*u*f));
            p.y+=sq(u)*(.036f*sn(4*a+18*t)+.041f*cs(2*a-14*t)+.03f*fold+.073f*rear*f+.156f*d*rear-.014f*front);
            V q=root.inverse(p);
            float ceiling=0;
            for(auto& leg:legs){
                V a=leg.a,b=leg.b,c=leg.c;
                V knee=q.y>b.y?mix(a,b,lin(a.y,b.y,q.y)):mix(b,c,lin(b.y,c.y,q.y));
                float side=S(.229f,.042f,abs(q.x-knee.x)),h=knee.z+.104f;
                ceiling=max(ceiling,h*side);
            }
            p+=root.z*(pos(ceiling-q.z)*S(.15f,.55f,front)*S(.02f,.37f,u));
            q=root.inverse(p);
            float maxReach=.246f+.064f*flare(t)+.66f*pos(abs(q.x)-.279f);
            p-=root.z*pos(q.z-maxReach);
            p.y+=S(.7f,1.f,u)*(.031f+.038f*d+.082f*rear*d);
            
            
            return p;
        };
        s.grid(116,34,GOWN,[&](float u,float v){
            float a=tau*u;
            V c=mix(gauze,rgb(0xffcfca),.20f+.14f*cs(a*10-3*v));
            return Point(silk(a,v),c,v*.82f,u*2);
        },true);
        for(int j=0;j<3;j++){
            s.grid(160,6,j==2?SILK:GOWN,[&](float u,float v){
                float a=tau*u,h=(j==0?.875f:j==1?.74f:.815f)+(j==2?.013f:.154f)*v;
                V p=silk(a,h)+root.dir(orient(a,.01f*sn(36*a)*v,(.014f+.01f*sn(36*a+3*v)+.023f*v)*(1-.7f*pos(cs(a)))));
                return Point(p,j==2?rgb(0xff9e96):j?gauze:ivory,v*.12f,u*2.5f);
            },true);
        }
    }
    void arm(Stage&s,int side,V grip,V outside,float reach=0){
        V sh=acromion(side);
        V wrist=grip-unit(grip-sh)*.074f;
        V el=ik(sh,wrist,body.x*(side*.88f)-body.y*(reach?.25f:.8f),bride?.28f:.316f,bride?.254f:.286f);
        if(bride){
            limb(s,sh,el,body.z,.06f,.042f,.012f,skin,SKIN);
            limb(s,el,wrist,body.z,.042f,.026f,.008f,skin,SKIN);
            orb(s,el,gray(.044f),skin,SKIN);
            loft(s,sh+unit(sh-el)*.049f,mix(sh,el,.46f),body.z,gauze,GOWN,[&](float u,float a){
                float r=.038f+.068f*sn(pi*u)*(.89f+.091f*sn(11*a));
                return V(r*sn(a),0,r*cs(a));
            },24,14);
        }else{
            limb(s,sh,el,body.z,.093f,.064f,.015f,suit,WOOL);
            orb(s,el,gray(.066f),suit,WOOL);
            orb(s,sh,gray(.09f),suit,WOOL);
            limb(s,el,wrist,body.z,.067f,.051f,.005f,suit,WOOL);
            limb(s,mix(el,wrist,.91f),wrist,body.z,.054f,.051f,0,ivory,GOWN);
        }
        hand(s,axes(wrist,outside,grip-wrist),skin,SKIN,reach?.73f:.38f,side,.095f);
    }
};
void dance(Stage&s){
    Dancer girl(s.t,1),man(s.t,-1);
    for(auto d:{girl,man}){d.legs(s);d.torso(s);d.skirt(s);d.headpiece(s);}
    float t=s.t,d=dip(t);
    V grip=center(t)+yaw({-.008f+.017f*sn(t*tau),1.373f+.133f*sn(t*tau*2+.3f)-.175f*d,-.543f+.093f*d},spin(t));
    V side=yaw(X,spin(t));
    girl.arm(s,-1,grip+side*.013f,side,1);man.arm(s,1,grip-side*.013f,-side,1);
    girl.arm(s,1,man.acromion(-1)+man.body.y*.066f+man.body.z*.029f,girl.body.x);
    man.arm(s,-1,girl.body(.124f,.289f,-.046f),-girl.body.y);
}
}
