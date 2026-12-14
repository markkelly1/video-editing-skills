#pragma once
#include "tailoring.hpp"
namespace b{
using namespace venue;
using namespace clothes;
constexpr V bootWhite=rgb(0xf2f2ff),metal=rgb(0x7da8fa),frost=rgb(0xe4feff),lilac=rgb(0x9e70ff),ink=rgb(0x191145),berry=rgb(0xb222db),plum=rgb(0x8420ef),satin=rgb(0x5923d0),hair=rgb(0x190f35),face=rgb(0xffb18c);
constexpr float R=1900,rate=R*pi/(2*38);
float heading(float t){return lin(24,62,t)*pi*.5f;}
Frame heel(float t){
    float a=heading(t);
    return pose({-R*cs(a)+rate*pos(t-62),0,R*sn(a)-rate*pos(24-t)},a);
}
void skate(Stage&s,Frame f){
    Local k(s,f);
    rounded(s,{0,102,90},{46,46,130},.65f,bootWhite,CLOTH,23,16);
    rounded(s,{0,151,40},{46,69,61},.64f,bootWhite,CLOTH,24,18);
    rounded(s,{0,69,82},{45,18,132},.56f,ink,MATTE,18,9);
    for(int i=0;i<5;i++)rod(s,{-24,181-i*11.f,99+11.f*i},{24,180-i*11.f,99+11.f*i},3.4f,lilac,CLOTH,7);
    band(s,{0,203,40},X*46,Z*58,5,ink,SILK,32,6);
    for(float z:{27.f,163.f})box(s,{0,37,z},{7,21,22},metal,METAL);
    for(float i:{-1.f,1.f})s.grid(30,2,METAL,frost,289,23,[&](float u,float v){
        return V(5*i,1+22*v+18*p8(u),u*294-53);});
    stroke(s,{{0,17,-51},{0,17,104},{0,19,198},{0,32,225},{0,57,244}},5,frost,METAL);
    rounded(s,{0,50,-46},{19,23,13},.56f,frost,METAL,12,8);
}
void limb(Stage&s,V a,V b,V c,V colour,float upper,float lower,bool leg){
    auto path=[&](float u){
        float v=2*u;
        if(u<.37f)return mix(a,b,v);if(u>.63f)return mix(b,c,v-1);
        return cubic(mix(a,b,.74f),mix(a,b,.913f),mix(b,c,.087f),mix(b,c,.26f),(u-.37f)/.26f);
    };
    sweep(s,47,21,SILK,colour,path,[&](float u){
        float w=cue(u,{{0,.86f*upper},{.084f,upper},{.21f,.92f*upper},{.44f,.57f*upper},{.49f,.61f*upper},{.56f,.57f*upper},{.67f,lower},{.79f,lower*.86f},{.952f,lower*.56f},{1,lower*.58f}});
        return V(.92f*w,w*(leg?1.12f:1));},X);
    s.egg(a,V(.92f,.94f,1.f)*(.88f*upper),colour,SILK,19,10);
    Frame cuff=along(c-b);
    for(int j=0;j<2;j++)band(s,mix(c,b,.064f+.048f*j),cuff.x*(lower*.58f),cuff.z*(lower*.65f),3.8f,frost,SILK,22,5);
}
void wing(Stage&s,V wrist,V dir,V side,float i){
    V x=unit(cross(dir,side));
    Frame f={wrist,x,cross(dir,x),dir};
    Local k(s,f);
    s.egg({0,2,39},{36,19,53},lilac,SILK,19,12);
    for(int j=0;j<4;j++){
        float d=(j-1.5f)*15;
        digit(s,{{d,1,63},{d*1.13f,2,94},{d*1.24f,5,115},{d*1.5f,11,149-7.f*abs(j-1)}},9,lilac);
    }
    digit(s,{{16*i,1,27},{36*i,-2,47},{55*i,-6,75},{58*i,-2,82}},12,lilac);
}
void gown(Stage&s,Frame trunk,float t,float tilt,float balance,V kneecaps[2]){
    Local k(s,trunk);
    auto bust=[&](float u,float v){
        float a=tau*u;
        float w=cue(v,{{0,136},{.13f,156},{.35f,94},{.48f,108},{.71f,142},{.84f,157},{.9f,164},{.946f,140},{1,47}});
        float pleat=1+.015f*sn(a*6+v*13)+.025f*sn(a*3-62*v)*g(v,.35f,.13f);
        float y=509*v-45-17*sq(sn(a))*v;
        return V(w*sn(a)*pleat,y,w*.708f*cs(a)*pleat+18*g(v,.746f,.125f)*pos(cs(a)));};
    s.grid(58,54,SILK,[&](float u,float v){
        float band=v+.066f*sn(u*tau-.86f);
        return Point(bust(u,v),mix(ink,satin,1-S(.38f,.92f,band)),u,v);},true);
    for(int j=0;j<3;j++){
        s.tube(75,6,SILK,j==0?frost:lilac,[&](float u){
            float v=.6f+j*.082f+.11f*sn(tau*u-.61f);
            return bust(u,v)+V(2*sn(tau*u),0,2*cs(tau*u));
        },j==0?4.f:2.f,Y);
    }
    band(s,Y*426,X*83,Z*81,9,lilac,SILK);
    s.egg({0,14,0},{167,112,147},ink,SILK,25,19);
    band(s,Y*116,X*101,Z*79,8,lilac,SILK);
    // Fit the stiff yoke closely and trail the hem into a succession of loose flutes.
    for(int j=0;j<2;j++){
        auto skirt=[&](float u,float v){
            float a=tau*u+.32f*v;
            float wave=sn(10*a+.108f*t+1.22f*v)+.36f*cs(18*a+2*v-.079f*t);
            float w=95+45*S(0,.34f,v)+v*(113-10*j)+v*v*(78+23*tilt+27*wave);
            float y=112-(253+j*18)*v+sq(v)*(wave*15+42*tilt+17*sn(3*a+t*.15f));
            float train=S(51,93,t)-.43f*g(t,140,12);
            y+=v*v*(49*tilt+train*(75+244*sq(pos(-cs(a)))));
            V edge=V(w*sn(a)-v*v*tilt*46,y,.94f*w*cs(a)-v*v*23);
            V p=mix(trunk.dir(edge),edge,S(.02f,.88f,v));
            // Push out each ring against the two moving thighs.
            for(int i=0;i<2;i++){
                V h=trunk.dir({90.f*(i*2-1),0,0});
                V d=kneecaps[i]-trunk.p-h;
                float r=clamp((h.y-p.y)/max(128.f,-d.y),0.f,.54f);
                V w=h+d*r;
                V vec=V(p.x-w.x,0,p.z-w.z);
                float inner=111+24*tilt+4*(1-j);
                if(len(vec)<inner)p+=unit(vec)*(inner-len(vec))*S(.1f,.36f,v);
            }
            return trunk.inverse(trunk.p+p);};
        s.grid(115,19,SILK,j?berry:satin,1913,310,skirt,true);
        s.tube(115,6,SILK,j?plum:frost,[&](float u){return skirt(u,1);},5,Y);
    }
}
void dancer(Stage&s,float t){
    Local rink(s,heel(t));
    float turn=window(14,39,49,69,t),lift=S(48,88,t),balance=S(74,118,t);
    float under=g(t,44,8),pull=g(t,59,8),stretch=g(t,113,19),rise=g(t,138,15);
    float thigh=sn(.105f*t+.21f);
    float pitch=.22f+.14f*turn+.66f*balance-.51f*rise;
    V hips={90+317*turn,933-211*turn-41*under+22*pull+72*balance,21-49*turn+34*thigh+45*balance};
    Frame trunk=pose(hips,-.44f+.78f*turn-.43f*pull-.13f*lift,pitch,-.59f*turn-.07f*lift);
    V kneecaps[2];
    for(int i:{-1,1}){
        V hip=trunk({90.f*i,0,0});
        V ankle={0,145,40};
        Frame shoe=pose({});
        if(i>0){
            float a=-.91f-.26f*turn+.84f*lift+.27f*balance-.52f*rise;
            V spread=unit(V(.29f-.37f*turn+.23f*rise,sn(a),-cs(a)));
            ankle=hip+spread*(831-190*turn+15*lift);
            float angle=.84f+1.31f*lift-.59f*turn+.16f*stretch;
            ankle.y=max(145*cs(angle)+199*sn(angle)+16,ankle.y);
            shoe=pose({},.23f+.38f*turn,angle,.08f);
            shoe.p=ankle-shoe.dir({0,145,40});
        }
        skate(s,shoe);
        V knee=hinge(hip,ankle,V(.18f*turn,.08f,1),439,421);
        kneecaps[(i+1)/2]=knee;
        limb(s,hip,knee,ankle,i<0?rgb(0xc7afff):rgb(0x9585da),92,59,true);
    }
    gown(s,trunk,t,turn,balance,kneecaps);
    V neck=trunk({0,568,36});
    rod(s,trunk({0,418,0}),neck,44,face,FACE,21,39);
    Frame skull=pose(neck,-.23f+.61f*turn-1.06f*g(t,76,16),.11f+.39f*under-.28f*lift,.19f*turn-.16f*pull);
    person(s,skull,skull({-372,-71,1741}),1.06f,face,hair,.08f,.37f,g(t,47,1.3f),true,.62f*turn+.41f*sn(.19f*t));
    {
        Local crest(s,skull);
        band(s,{0,82,-64},X*58,Z*59,7,lilac,SILK);
        for(int j=-4;j<=4;j++){
            float a=j*6;
            s.tube(31,8,HAIR,j==-4||j==2?ink*2:hair,[&](float u){
                return cubic(V(a,96,-89),V(a,172,-196),V(a+55*turn,41+46*sn(.13f*t),-226),V(a+101*turn+31*sn(t*.11f),43+32*sn(t*.117f),-336),u);},
                [&](float u){return (16-7*u)*sqrt(sat(11*(1-u)));});
        }
    }
    for(int i:{-1,1}){
        V shoulder=trunk({146.f*i,389,8});
        V open=unit(V(.98f*i,-.18f+.29f*i+.19f*thigh,-.17f+.36f*i));
        V spin=i<0?V(-.81f,-.78f,.4f):V(.43f,.71f,-.89f);
        V flight=i<0?V(-.61f,.046f,-1):V(.39f,.39f,1);
        V reach=unit(mix(mix(open,unit(spin),turn),unit(flight),lift)+Y*(rise*(i>0?.98f:.58f)+.16f*stretch));
        V wrist=shoulder+reach*(569-153*under+16*lift);
        V elbow=hinge(shoulder,wrist,V(.14f*i,-1,-.3f),315,274);
        limb(s,shoulder,elbow,wrist,satin,50,41,false);
        wing(s,wrist,unit(wrist-elbow+Y*28),Y,i);
    }
}
struct Fleck{V p,w;float r;};
void tape(Stage&s,float t){
    constexpr int N=580;
    array<Fleck,N+1> a;
    auto unstick=[&](float l){return S(37+l*.81f,59+l*.81f,t);};
    auto wave=[&](float h){
        float tension=unstick(h);
        float root=S(0,19,h),u=h*.126f-t*.067f+3.11f;
        Frame old=heel(t-h*(1-.19f*tension));
        V n=old.p-old.z*50;
        float lift=tension*root;
        n+=old.x*(lift*(391*cs(.123f*h+.065f*t)-274));
        n.y=1.4f+42*g(h,0,1.12f)+lift*(887+783*sn(u)+206*sn(.087f*h+.23f));
        n.y=max(2.f,n.y);
        return n;
    };
    V across=heel(t).x;
    float angle=0;
    for(int j=0;j<=N;j++){
        float h=j*.25f;
        V p=wave(h),tangent=unit(wave(h+.01f)-wave(max(0.f,h-.01f)));
        V z=unit(cross(across,tangent));across=unit(cross(tangent,z));
        float r=unstick(h)*S(0,17,h);
        angle+=(.049f+.022f*sn(.133f*h-.12f*t))*r;
        float spin=angle+.38f*r*sn(.19f*h-.15f*t);
        V axis=across*cs(spin)+z*sn(spin);
        float w=18+S(0,9,h)*(84+46*r);
        axis.y=clamp(axis.y,-pos(p.y-1)/w,pos(p.y-1)/w);
        a[j]={p,axis*w,h};
    }
    if(s.control)s.tube(N,10,LINE,frost,[&](float u){return a[int(u*N+.5f)].p+Y*12;},15,Y);
    else s.grid(12,N,LINE,[&](float u,float v){
        auto [p,w,h]=a[int(v*N+.5f)];float z=u*2-1;
        return Point(p+w*z+Y*(S(2,200,p.y)*16*(1-z*z)),frost,u,h);
    });
    for(float i:{-1.f,1.f})s.grid(N,1,ARCH,ink,12300,30,[&](float v,float u){
        return heel(t-v*N*.25f)((104+17*u)*i,-1.8f+1*u,-50);});
}
V reactive(Surface q,float t,bool plain){
    if(plain)return V(82,338,113);
    V p=q.p;
    float a=p.x-.18f*p.y+.38f*p.z;
    float beam=S(.46f,.24f,abs(frac(a/3410+.21f)-.5f));
    float foot=S(2490,0,len(p-heel(t).p));
    float second=S(.5f,.20f,abs(frac(p.z*.00026f-.13f+p.x*.00008f)-.5f));
    float uv=sat(.86f*beam+.52f*second+.73f*foot);
    float side=abs(q.u-.5f)*2;
    float edge=S(.93f,.994f,side);
    float shine=.59f+.41f*abs(dot(q.n,unit(V(-.38f,.94f,.68f))));
    V dye=mix(V(9,365,111),V(180,387,49),S(.08f,.92f,q.u));
    dye=mix(dye,V(187,397,196),edge);
    dye*=1-.68f*window(.76f,.815f,.85f,.901f,side);
    return V(8,16,25)+dye*(shine*uv);
}
void boundaries(Stage&s){
    for(int i=-8;i<=11;i++){
        float x=i*1780;
        box(s,{x,253,-5790},{886,253,75},ink,WALL);
        for(float h:{83.f,448.f})box(s,{x,h,-5678},{884,5,12},h==83?rgb(0x8c32fb):rgb(0x504ff8),FLAME);
        box(s,{x-834,1280,-6170},{19,1020,19},ink,WALL);
        for(int j=0;j<3;j++)for(int h=0;h<2;h++)s.egg({x-700.f+j*171,1240.f+109*h,-6160},{24,21,23},rgb(0x4c57e8),FLAME,10,7);
    }
    for(int i=-7;i<=5;i++){
        float z=i*1820;
        box(s,{7760,279,z},{61,279,899},ink,WALL);
        for(float h:{41.f,485.f})box(s,{7680,h,z},{13,8,886},rgb(0x7331fb),FLAME);
        for(int j=0;j<4;j++)s.egg({7860,1320.f,z+103*j},{35,21,23},rgb(0x5649d1),FLAME,10,7);
    }
}
void run(Stage&s){
    float t=s.t,r=S(4,94,t),whip=S(35,81,t),back=S(108,143,t);
    V foot=heel(t).p;
    float turn=-1.1f+1.42f*r+.16f*sn(.052f*t);
    float tilt=.31f-.228f*whip+.19f*back;
    float distance=4420-884*g(t,38,22)+1162*whip-334*back;
    V aim=foot+Y*(837-173*g(t,43,16)-208*whip+229*back)-heel(t).z*(273+844*whip);
    V eye=aim+V(sn(turn)*cs(tilt),sn(tilt),cs(turn)*cs(tilt))*distance;
    s.cam=View(s.W,s.H,eye,aim,1.12f,{-.11f*g(t,46,19)+.046f*back,1,0});
    Set k{s};k.lamp(2960,foot+V(-1944,4777,2216),foot+Y*740,1.04f,1040);
    k.hot={.71f,.94f,1.19f};k.sky={.22f,.25f,.64f};k.kicker={.68f,.81f,1.96f};k.bounce={.13f,.55f,.44f};k.power=1.09f;
    s.def={10,6,32};
    dancer(s,t);tape(s,t);boundaries(s);
    Stage ghost(s.w,s.h,1,t,'b');
    ghost.cam=View(s.w,s.h,eye,aim,1.12f,{-.11f*g(t,46,19)+.046f*back,1,0});
    ghost.tri=s.tri;ghost.verts=s.verts;ghost.def={};
    for(auto& p:ghost.verts){p.p.y=-p.p.y;p.n.y=-p.n.y;}
    ghost.develop([&](Surface q,int x,int y){
        q.p.y=-q.p.y;q.n.y=-q.n.y;
        if(q.mat==LINE)return reactive(q,t,s.control)*.68f;
        if(q.mat==FLAME)return q.c*.23f;
        if(q.mat==WALL||q.mat==ARCH)return V();
        return q.c*V(.16f,.21f,.38f);});
    auto reflection=ghost.blur(ghost.color,max(1,s.w/359),2);
    s.grid(77,63,GLASS,ink,40000,25000,[&](float u,float v){return V(-17000+40000*u,-2,-15000+25000*v);});
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        if(q.mat==LINE)return reactive(q,t,s.control);
        if(q.mat==GLASS||q.mat==ARCH){
            V p=q.p;
            float reach=len(p-foot);
            float radius=cs(.0018f*p.x+.0002f*p.z);
            float pool=S(3660,346,reach);
            float crack=ns(p.x*.003f,p.z*.086f+.0015f*p.x);
            float ice=ns(.0014f*p.x,.0033f*p.z+crack*.155f);
            V c=V(9,8,32)+V(32,23,59)*(pool+.23f*radius+.18f*ice);
            c+=V(17,31,38)*(.33f*pool+S(.87f,1,crack)*.32f);
            c+=V(22,33,54)*g(reach,0,960);
            if(q.mat==ARCH)c*=.48f;
            int xi=clamp(x+int(crack*3),0,s.w-1),yi=clamp(y+int(ice*3+crack*2),0,s.h-1);
            return c*(.54f+.46f*vis)+reflection[yi*s.w+xi]*(.79f+.21f*crack);
        }
        if(q.mat==FLAME)return q.c*1.52f;
        if(q.mat==WALL)return q.c*V(.41f,.42f,.48f);
        float rim=p4(1-pos(dot(q.n,q.view)));
        V c=k.shade(q,q.c,vis,ao,q.mat==SILK?.265f:.17f,.11f,.23f);
        if(q.mat==FACE)c=mix(c,q.c*V(1.05f,1.f,1.07f),.21f);
        c+=V(78,123,180)*(rim+.32f*sq(pos(dot(q.n,unit(V(.51f,.77f,-.89f))))));
        return c;
    });
    k.lens(distance,distance*.226f,9,.026f,.074f);
    auto bloom=s.color;
    for(auto& c:bloom)c*=S(106,271,max(c.y,.62f*c.z));
    auto glow=s.blur(bloom,s.w/86,3);
    auto halo=s.blur(bloom,s.w/269,2);
    for(int i=0;i<s.w*s.h;i++)s.color[i]+=glow[i]*.44f+halo[i]*.16f;
}
}
