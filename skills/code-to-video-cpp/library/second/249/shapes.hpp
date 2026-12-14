#pragma once
#include "paint.hpp"

// Refit of 27a for a backwater on the Seine. Metres, waterline at Y=0.
// Preserve a constant triangle order, including the wetted paddle and spray.
namespace harbour {
using namespace art;
enum {
 TIMBER=1, BOARD, PAINT, WICKER, BRASS, POLE, BLADE, TRIM, CANOPY, FRINGE,
 STONE, SOFFIT, IVY, FLOWER, LILY, SPRAY, RIBBON, 
 SKY=100, BANK, ROOF, POPLAR, SAIL, FLAG, RIVER
};
constexpr V ivory=rgb(0xfff1bf), ochre=rgb(0xc88748), gold=rgb(0xf4b947), zinc=rgb(0xd7f0f8),
 oxblood=rgb(0x8a3740), navy=rgb(0x24385a), marine=rgb(0x167783), pine=rgb(0x188273),
 straw=rgb(0xeeb157), scarlet=rgb(0xfa3121), rouge=rgb(0xb20b31), indigo=rgb(0x34305a);
inline V flat(V p){return {p.x,0,p.z};}

struct Drift {
    Frame f; V eye,aim; float t,ba; 
    Drift(float t):t(t){
        float surge=.045f*sn(11*t-.57f);
        // A wash from the bow imparts a list which dips the loose scull.
        float list=.021f*sn(14.9f*t-.7f)+.085f*g(t,.323f,.084f)-.043f*g(t,.48f,.075f);
        float lift=.022f*sn(12.1f*t-.25f)-.026f*g(t,.303f,.084f)+.015f*g(t,.48f,.079f);
        float trim=.015f*sn(13.3f*t+1.2f);
        ba=-.58f+.13f*t-.079f*sn(tau*(t-.1f));
        f=pose({-1.45f+2.84f*t+surge,lift,-1.58f+2.76f*t+.03f*sn(13*t)},ba,list,trim);
        eye={-.52f+1.41f*t,1.6f+.125f*S(.25f,.9f,t),6.2f+1.03f*t};
        aim={-.79f+1.55f*t,.30f+.035f*t,-1.07f+2.32f*t};
    }
    V spindle()const{return f(.56f,.422f,.572f);}
};
struct Scull{
    V pivot,dir,across,thick;
    Scull(Drift d){
        float t=d.t;
        pivot=d.spindle();
        float turn=d.ba+1.f-.075f*t-1.155f*S(.249f,.642f,t)+.033f*sn(16*t)-.247f*S(.52f,.836f,t);
        const float fall=S(.149f,.328f,t);
        float y=.18f-.238f*fall+.079f*S(.462f,.675f,t)+.022f*sn(t*19.5f-.52f);
        y+=.012f*S(.69f,.78f,t)*sn(45*t)+.022f*S(.60f,.78f,t);
        float h=(y-pivot.y)/2.19f;
        dir=orient(turn,h,sqrt(1-h*h));
        V right=unit(cross(Y,dir)),up=cross(dir,right);
        float feather=.23f+.31f*g(t,.412f,.142f);
        across=right*cs(feather)+up*sn(feather);
        thick=cross(dir,across);
    }
    V shaft(float a)const{return pivot+dir*a;}
    V skin(float b,float a)const{
        float r=.022f+.075f*S(.03f,.424f,b)+.018f*b-.021f*S(.937f,1,b);
        float z=1.503f+.684f*b+.021f*S(.87f,1,b)*cs(a)*cs(a);
        float acrossBlade=r*sn(a);
        return shaft(z)+across*acrossBlade+thick*((.03f-.024f*b)*cs(a)+.011f*sq(sn(a)));
    }
    V touch()const{
        float a=clamp((pivot.y-.021f)/-dir.y,1.47f,2.175f);
        return flat(shaft(a));
    }
    float force()const{return S(.03f,-.03f,shaft(2.15f).y-.025f);}
    void draw(Stage&s)const{
        cylinder(s,shaft(-.87f),shaft(.27f),.036f,.026f,ochre,POLE,15);
        cylinder(s,shaft(-.90f),shaft(-.655f),.03f,.038f,ivory,TRIM,12);
        cylinder(s,shaft(-.098f),shaft(.145f),.047f,.046f,oxblood,TRIM,12);
        for(float a:{.201f,1.32f,1.355f})cylinder(s,shaft(a),shaft(a+.027f),.042f,.04f,navy,TRIM,12);
        for(float a:{-.116f,.14f,1.435f,1.494f})
            cylinder(s,shaft(a),shaft(a+.011f),.043f,.043f,gold,BRASS,12);
        cylinder(s,shaft(.136f),shaft(1.604f),.037f,.032f,ivory,POLE,12);
        constexpr float bands[]={0,.19f,.64f,.688f,.78f,.90f,1};
        constexpr V colors[]={ochre,ivory,navy,ivory,scarlet,navy};
        for(int i=0;i<6;i++)s.grid(16,6,BLADE,[&](float u,float v){
            float b=mix(bands[i],bands[i+1],v);
            V col=colors[i]*(1.f+.087f*cs(tau*u*4));
            return Point(skin(b,u*tau),col,u,b);
        },true);
        for(int i=0;i<10;i++){
            float a=tau*i/10;
            s.stick(skin(1,a),shaft(2.179f),.006f,navy,BLADE,5);
        }
    }
};

inline float sheer(float x){return .308f+.18f*sq(x/1.86f)+.03f*sn(x*1.12f);}
inline float breadth(float x){float q=x/1.91f;return .636f*pos(1-.71f*q*q-.29f*sq(q*q));}
inline V plank(float x,float y,float side){
    return {x,sheer(x)-.57f*(1-y),side*breadth(x)*sqrt(pos(.11f+.95f*y-.06f*y*y))};
}
void wherry(Stage&s,Drift d){
    Local boat(s,d.f);
    // Lapstrake hull with separate curved inner skin, frames, twelve planks and three thwarts.
    for(float side:{-1.f,1.f}){
        constexpr V clinker[]={navy,marine,marine,pine,ivory,ivory};
        for(int k=0;k<6;k++){
            s.grid(45,4,PAINT,[&](float u,float v){
                float x=mix(-1.792f,1.91f,u),a=(k+v)/6.f;
                V p=plank(x,a,side)+Z*(side*.013f*(1-v)*(1-u*u));
                return Point(p,clinker[k]*(.947f+.083f*v),x,v);
            });
        }
        s.grid(40,8,TIMBER,[&](float u,float v){
            float x=mix(-1.792f,1.91f,u);
            return Point(plank(x,v,side*.924f),mix(rgb(0x442541),rgb(0x9c5437),v),x,v);
        });
        for(int j=0;j<14;j++){
            float x=mix(-1.66f,1.66f,j/13.f);
            cord(s,[&](float a){return plank(x,mix(.15f,.968f,a),side*.866f);},.013f,.013f,ochre,TIMBER,8);
        }
        for(float edge:{.34f,.63f,.695f,.96f,1.f}){
            V c=edge>.97f?ochre:edge>.91f?navy:edge<.65f?zinc:oxblood;
            float rr=edge>.97f?.038f:edge>.91f?.017f:.01f;
            cord(s,[&](float t){return plank(mix(-1.8f,1.91f,t),edge,side*1.015f);},rr,rr,c,TRIM,48);
        }
    }
    for(int k=0;k<8;k++){
        float z=(k-3.5f)*.102f;
        box(s,{0,.038f,z},{1.25f-sq(z)*5.42f,.019f,.048f},mix(ochre,straw,noise(k,87)),BOARD);
    }
    for(float x:{-1.04f,.02f,.984f}){
        float b=breadth(abs(x)+.155f)*.794f;
        box(s,{x,.254f,0},{.155f,.024f,b},rgb(0xe8a75c),BOARD);
        for(float side:{-1.f,1.f}){
            box(s,{x,.122f,b*.75f*side},{.124f,.109f,.021f},rgb(0x883f32),BOARD);
            box(s,{x+.127f*side,.278f,0},{.011f,.006f,b},gold,TRIM);
            for(float i:{-1.f,1.f})orb(s,{x+.10f*i,.281f,b*.82f*side},{.016f,.008f,.016f},gold,BRASS,8);
        }
    }
    box(s,{-1.80f,.182f,0},{.027f,.276f,.116f},marine,PAINT);
    s.grid(12,10,TIMBER,[&](float u,float v){
        float x=mix(1.395f,1.91f,u);
        return Point(plank(x,1.f,(2*v-1)),mix(ochre,ivory,.39f*v),u,v);
    });
    cord(s,[](float a){return V(1.77f+.185f*a,-.098f+.7f*a,0);},.026f,.043f,ochre,TRIM);
    orb(s,{1.944f,.595f,0},{.042f,.047f,.042f},gold,BRASS);
    s.stick({1.68f,.37f,0},{1.68f,.51f,0},.026f,navy,TRIM);
    s.stick({1.55f,.51f,0},{1.81f,.51f,0},.025f,gold,BRASS);
    cord(s,[&](float u){float a=tau*(u*4);return V(1.24f+.112f*sn(a),.306f-.073f*u,.237f*cs(a));},.016f,.016f,ivory,TRIM,80);
    arc(s,{1.69f,.49f,0},{1.41f,.307f,-.261f},{1.24f,.3f,.237f},.012f,ivory,TRIM);
    // Brass oarlock, shared with the long loose scull.
    float x=.56f,z=.572f;
    s.stick({x,.306f,z},{x,.398f,z},.027f,gold,BRASS);
    cord(s,[&](float t){float a=-.34f*pi+1.7f*pi*t;return V(x+.064f*cs(a),.422f-.064f*sn(a),z);},.012f,.012f,gold,BRASS);
}

void brolly(Stage&s,Drift d){
    Local boat(s,d.f);
    V base={-.918f,.22f,-.175f};
    float breath=.013f*sn(s.t*21.f)+.014f*sn(s.t*14.5f);
    Frame rod=pose(base,-.2f,.375f+breath,.102f+.016f*sn(14.f*s.t));
    rod.p={-.889f,.22f,-.119f};
    cylinder(s,rod.p-Y*.152f,rod.p+Y*.066f,.037f,.034f,gold,BRASS);
    Local tilt(s,rod);
    cylinder(s,{0,-.144f,0},{0,1.27f,0},.018f,.013f,rgb(0x894432),POLE);
    for(float h:{.11f,.62f,.83f,1.225f})
        cylinder(s,{0,h,0},{0,h+.046f,0},.025f,.022f,gold,BRASS);
    constexpr int n=14;
    constexpr float R=.877f,H=1.237f;
    auto cloth=[&](float a,float v){
        float wave=sn(pi*frac(a));
        float r=R*v*(1-.023f*wave);
        float y=H-.358f*(.46f*v+.54f*sq(v))-.029f*wave*v;
        return orient(tau*a/n+.31f,y,r);
    };
    for(int k=0;k<n;k++){
        V panel=k%2?rgb(0xff4c23):rgb(0xe9162c);
        s.grid(9,9,CANOPY,[&](float u,float v){
            float f=sn(u*pi);
            V c=mix(panel,rouge,.25f*sq(f))*(.938f+.09f*cs(u*pi)+.082f*v);
            return Point(cloth(k+u,v),c,u,v);
        });
        for(float r:{.208f,.665f,.894f,.961f,1.f}){
            float thick=r<.4f?.009f:r<.85f?.004f:r>.95f?.009f:.0065f;
            V color=r==1.f?gold:r<.4f?rouge:ivory;
            cord(s,[&](float u){return cloth(k+u,r)+Y*.003f;},thick,thick,color,TRIM,8,5);
        }
        cord(s,[&](float t){return cloth(k,t)+Y*.003f;},.006f,.003f,rgb(0xfbac5b),TRIM,10,5);
        cord(s,[&](float t){return cloth(k,t)-Y*.013f;},.011f,.005f,rgb(0x783533),TRIM,10,5);
        s.stick(Y*.818f,cloth(k,.535f)-Y*.012f,.007f,ochre,TRIM,5);
        s.grid(12,4,FRINGE,[&](float u,float v){
            float h=.041f+.057f*sn(pi*u)+.011f*sn(pi*8*u);
            float a=tau*(k+u)/n+.31f;
            V p=cloth(k+u,1)+orient(a,-h,.009f*sn(tau*5*u))*v;
            p+=V(-.031f,.007f,.005f)*v*(.5f+.5f*sn(s.t*22+k+u));
            return Point(p,mix(rouge,ivory,.15f+.77f*S(.44f,.91f,v)),u,v);
        });
        V p=cloth(k,1);
        orb(s,p,{.016f,.016f,.016f},gold,BRASS,8);
        for(int j=0;j<5;j++){
            float u=j/5.f;
            V q=cloth(k+u,1);
            V tail=q-Y*(.068f+.058f*sn(pi*u))-.021f*X*(1+sn(22*s.t+k+u));
            s.stick(q,tail,.004f,ivory,FRINGE,5);
        }
    }
    orb(s,{0,1.27f,0},{.043f,.058f,.043f},gold,BRASS);
    orb(s,{0,1.327f,0},{.018f,.03f,.018f},rouge,TRIM);
}
}
