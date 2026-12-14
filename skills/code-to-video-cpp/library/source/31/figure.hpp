#pragma once
#include "stage.hpp"
namespace art {
inline float knots(float x,std::initializer_list<float> values){
    float f=sat(x)*(values.size()-1);int j=min(int(f),int(values.size())-2);return mix(values.begin()[j],values.begin()[j+1],f-j);
}
struct Face {
    V skin=rgb(0xf3ae82),hair=rgb(0x522c32),blush=rgb(0xd86f60),iris=rgb(0x325659);
    int skinID=1,hairID=2,eyeID=3;
    bool femme=true;
    float grin=.45f,open=0,wide=.9f,look=0,lift=0,pitch=0,up=0;
    void sculpt(Stage&s,Frame f,int n=48){
        Local local(s,f);
        auto profile=[&](float a,float v){
            float h=mix(-.127f,.13f,v);
            float x=sn(a)*knots(v,{.019f,.050f,.069f,.076f,.081f,.083f,.082f,.08f,.075f,.061f,.005f});
            float z=cs(a)*knots(v,{.026f,.06f,.078f,.088f,.096f,.099f,.1f,.098f,.09f,.072f,.006f})+knots(v,{.051f,.031f,.016f,.007f,0.f,-.002f,-.004f,-.006f,-.008f,-.009f,-.008f});
            float nose=g(x,0,.011f)*(.022f*g(h,-.022f,.033f)+.016f*g(h,-.032f,.011f));
            float base=g(abs(x),.011f,.007f)*g(h,-.035f,.008f);
            float cheek=g(abs(x),.044f,.02f)*g(h,-.03f,.024f);
            float eye=g(abs(x),.033f,.019f)*g(h,.0f,.014f);
            float mouth=g(x,0,.034f)*g(h,-.063f,.027f);
            float brow=g(abs(x),.036f,.026f)*g(h,.02f,.01f);
            float front=S(.15f,.5f,cs(a));
            if(s.look=='b'){x*=1-.125f*g(h,-.111f,.033f);z-=front*(.008f*g(h,-.071f,.031f)+.001f*g(h,-.03f,.025f));nose*=.877f;}
            z+=front*(nose*(femme?.9f:1.07f)+.011f*base+.006f*cheek-.005f*eye+.007f*mouth+.004f*brow);
            V albedo=mix(skin,blush,front*(.58f*cheek+.4f*base+eye*.44f+g(h,-.038f,.009f)*g(x,0,.019f)*.28f));
            return Point({x,h,z},albedo,.54f*v,.55f*uFrom(a));
        };
        s.grid(n,n*2/3,skinID,[&](float u,float v){return profile(u*tau,v);},true);
        orb(s,{0,-.12f,.05f},{.025f,.008f,.025f},skin,skinID,12);
        for(int k:{-1,1}){
            float e=float(k);
            orb(s,{.079f*e,-.018f,-.006f},{.012f,.029f,.018f},skin,skinID,16,pose({},-.25f*e,.15f));
            orb(s,{.086f*e,-.017f,.001f},{.005f,.017f,.009f},blush*.84f,skinID,10);
            orb(s,{.010f*e,-.039f,s.look=='b'?.109f:.108f},{.004f,.0023f,.004f},skin*.51f,eyeID,8);
            // A flattened globe between two lifted lids. Outer corners retreat with the cheek.
            float w=.016f,a=.0065f*wide;
            auto lid=[&](float u,float v){
                float x=u*2-1;
                return V(e*(.032f+w*x),.0004f+.0016f*x+v*(1-x*x)*a-.002f*(1-wide),(s.look=='b'?.091f:.09f)-.007f*x+.001f*(1-x*x));
            };
            s.grid(14,6,eyeID,[&](float u,float v){
                V p=lid(u,v*1.7f-.72f);p.z+=.002f*sn(u*pi)*sn(v*pi);
                float d=len(V(p.x-e*.032f-look*.008f,p.y-up*.004f));
                V b=mix(rgb(0x24192a),iris,S(.003f,.004f,d));
                return Point(p,mix(b,rgb(0xffe5c3),S(.005f,.0065f,d)));
            });
            cord(s,[&](float u){return lid(u,1.f)+V(0,.0008f,.0015f);},.0022f,.0014f,hair*.64f,eyeID,12,6);
            cord(s,[&](float u){return lid(u,-.72f);},.0008f,.0006f,blush,eyeID,10,4);
            cord(s,[&](float u){V p=lid(u,0);p.y+=.016f+.009f*sn(pi*(.12f+.8f*u))+lift*.006f*(1-u);p.z+=.004f;return p;},.0042f,.0011f,hair,eyeID,12,6);
            orb(s,{.032f*e+look*.008f-.001f,.0016f+up*.004f,.094f-.0035f*e*look},V(.0016f,.0014f,.0017f)*S(.2f,.4f,wide),rgb(0xfff6de),eyeID,8);
        }
        float mouthWidth=.021f+.009f*grin;
        auto smile=[&](float t){return V(mouthWidth*t,-.065f+.010f*grin*t*t,(s.look=='b'?.099f:.097f)-.007f*t*t);};
        for(int k:{0,1,2})s.grid(16,4,eyeID,[&](float u,float v){
            float t=2*u-1; V p=smile(t);
            float gap=(1-t*t)*open*.014f;
            if(k==0){p.y-=gap*v;p.z+=.001f;return Point(p,v<.45f?rgb(0xffe5ce):rgb(0x6b3039));}
            p.y+=k==1?(s.look=='b'?.006f:.005f)*(1-t*t)*v*(1-.28f*g(t,0,.2f)):-gap-.006f*(1-t*t)*v;
            p.z+=.003f*sn(v*pi)*(1-t*t)+.0008f;
            return Point(p,k==1?blush*.72f:blush);
        });
        s.grid(38,16,hairID,[&](float u,float v){
            float a=tau*u,fade=S(-.45f,.75f,cs(a)),h=mix(-1.12f,.45f,fade)+.07f*sn(4*a)+.035f*cs(11*a);
            float b=mix(h,pi*.5f,v);
            V p=V((s.look=='b'?.094f:.089f)*sn(a)*cs(b),.142f*sn(b),(s.look=='b'?.116f:.112f)*cs(a)*cs(b)-.008f);
            return Point(p,hair*(1+.15f*sn(14*a+3*v)),u*.55f,v*.24f);
        },true);
    }
private:static float uFrom(float a){return a/tau;}
};
inline void hand(Stage&s,Frame f,V c,int m,float curl=0,float side=1,float spread=.14f){
    Local local(s,f);
    orb(s,{0,.028f,.003f},{.042f,.053f,.021f},c,m,16);
    for(int i=0;i<4;i++){
        float z=(i-1.5f)*side;
        float l=std::array<float,4>{.072f,.081f,.076f,.058f}[i],x=.019f*z;
        V a(x,.06f-.004f*abs(z),.002f),b=a+V(spread*z*.04f,l*cs(.72f*curl)*.52f,l*sn(.72f*curl)*.52f);
        V d=b+V(spread*z*.012f,l*cs(1.9f*curl)*.48f,l*sn(1.9f*curl)*.48f);
        cord(s,[&](float u){return mix(mix(a,b,u),mix(b,d,u),u);},.0105f,.0072f,c,m,8,7);
        orb(s,d,{.0072f,.0075f,.0072f},c,m,8);
    }
    V a(-.023f*side,.01f,.002f),b(-.055f*side,.044f,.022f),d((- .064f+curl*.025f)*side,.069f,.041f);
    cord(s,[&](float u){return mix(mix(a,b,u),mix(b,d,u),u);},.016f,.01f,c,m,8);
    orb(s,d,{.01f,.011f,.009f},c,m,8);
}
inline void limb(Stage&s,V a,V b,V side,float r0,float r1,float bulge,V col,int m,int n=14){
    loft(s,a,b,side,col,m,[&](float t,float u){
        float r=mix(r0,r1,t)+bulge*g(t,.35f,.26f);
        return V(r*sn(u),0,r*cs(u)*(.89f+.11f*sn(t*pi)));
    },n,10);
}
inline void barefoot(Stage&s,Frame f,float side,V col,int m){
    Local local(s,f);
    orb(s,{0,.043f,-.007f},{.037f,.043f,.058f},col,m,16);
    loft(s,{0,.042f,-.039f},{0,.024f,.163f},X,col,m,[&](float t,float u){
        float h=knots(t,{.016f,.042f,.038f,.028f,.026f,.018f});
        float r=knots(t,{.021f,.037f,.036f,.046f,.05f,.031f});
        return V(r*sn(u),0,h*cs(u));
    },16,14);
    for(int i=0;i<5;i++){
        float t=i/4.f;
        orb(s,{(t-.5f)*.081f*side,.015f,.17f-.034f*t*t},{.013f-.005f*t,.015f-.004f*t,.027f-.007f*t},col,m,10);
    }
}
}
