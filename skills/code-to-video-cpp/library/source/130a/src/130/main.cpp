// A single product on a pressed yellow sheet. All letters and shadows lie in the set.
#include "stage.hpp"
using namespace art;
enum {CARD=1,ENAMEL,STEEL,INSET,WOOL,THREAD,TYPE,CREST};
struct Pin{
    Stage&s;
    const float t;
    float open,angle,snap,close,settle,yawPin;
    V center={-1.893f,0,0};
    V pivot,direction,across;
    Frame orientation;
    Pin(Stage&st):s(st),t(st.t){
        float latch=S(.672f,.774f,t);
        close=.65f*S(.028f,.528f,t)+.35f*latch;
        snap=pos(t-.771f);
        settle=sn(66.f*snap)*expf(-13.f*snap);
        open=-.327f-.025f*sn(t*10)+.301f*close-.061f*bell((t-.615f)*15)+.092f*latch;
        angle=mix(open,.035f+.026f*settle,S(.762f,.808f,t));
        yawPin=.182f+.19f*S(-.085f,1.085f,t)+.035f*settle;
        direction=dir(angle);
        across={-direction.y,direction.x,0};
        pivot=center-.374f*across-Z*.144f;
        orientation=pose({.062f,.226f-.229f*close,.87f+.13f*sn(t*5)},.12f-.18f*S(0,1,t),-.11f+.33f*close-.095f*settle,yawPin);
        s.cam=View(s.W,s.H,{0,-.37f,13.2f},{0,.00f,0},1.94f+.067f*S(0,1,t));
        s.shadows(1536,{-3.32f,4.55f,18.f},{0,0,.36f},2.61f);
    }
    V pin(float q){
        float rise=.030f*sn(pi*q/4.07f);
        float depth=-.207f*(1-S(.713f,.769f,t))+.046f*settle;
        return pivot+direction*q+across*rise+Z*(depth*sq(q/4.07f));
    }
    void spring(){
        float rad=.374f;
        // Follow one continuous winding from the rotating tangent into the fixed limb.
        s.tube(184,32,ENAMEL,{},[&](float v){
            float a=-.5f*pi+angle-(3*pi+angle)*v;
            return center+rad*dir(a)+Z*mix(-.144f,.169f,v);
        },.077f);
        s.tube(84,28,ENAMEL,{},[&](float v){
            return center+V(3.878f*v-.018f,rad-.094f*bell((v-.16f)*14)-.018f*v,.169f);
        },.077f);
        s.tube(97,30,ENAMEL,{},[&](float u){return pin(3.43f*u);},.077f);
        s.tube(32,30,STEEL,{},[&](float u){return pin(3.422f+.658f*u);},
               [&](float u){return .0772f*(1-.993f*powf(u,1.6f));});
    }
    void guard(){
        // A trough of stamped steel and a smaller folded wall make a deep mouth for the point.
        auto profile=[](float u){
            float q=S(.48f,1.025f,u);
            float a=.328f+.125f*sn(pi*u);
            float e=sqrt(pos(1-q*q));
            return V(1.48f+.87f*u,.028f+.116f*sq(1-u),a*e);
        };
        s.grid(74,70,ENAMEL,[&](float u,float v){
            V e=profile(u);
            float ang=mix(-1.76f,1.67f,v);
            float h=.205f*(1-.8f*S(.81f,1.0f,u));
            V p={e.x-.11f*(1-u)*sn(ang),e.y+e.z*sn(ang),.134f+h*cs(ang)};
            return Point(p,{},u,v);
        });
        s.grid(70,62,ENAMEL,[&](float u,float v){
            V e=profile(u);
            float ang=mix(pi*1.5f,.5f*pi,v);
            float h=.133f*(1-.8f*S(.85f,1.f,u));
            V p={e.x-.12f*(1-u)*sn(ang),e.y+e.z*sn(ang),-.242f+h*cs(ang)};
            return Point(p,{},u,v);
        });
        s.grid(56,20,ENAMEL,[&](float u,float v){
            V e=profile(u);return Point({e.x-.11f*(1-u),e.y+e.z+.038f*sn(v*pi),mix(-.242f,.134f,v)},{},u,v);
        });
        s.grid(64,24,INSET,[&](float u,float v){
            V e=profile(u);
            return Point({e.x+.106f*(1-u),e.y-e.z+.091f*(1-v),mix(-.242f,.11f,v)},{},u,v);
        });
        s.tube(56,18,ENAMEL,{},[&](float u){
            V e=profile(u);return V(e.x+.106f*(1-u),e.y-e.z,.097f);
        },.031f);
        s.tube(55,16,INSET,{},[&](float u){
            V e=profile(u);return V(e.x+.106f*(1-u),e.y-e.z+.052f,.228f);
        },[&](float u){return .015f*S(.07f,.17f,u)*S(.94f,.77f,u);});
        s.tube(40,16,CREST,{},[&](float u){
            float a=mix(-1.54f,1.63f,u);V e=profile(.112f);return V(e.x-.099f*sn(a),e.y+e.z*sn(a),.14f+.208f*cs(a));
        },.026f);
        s.egg({2.257f,.065f,-.059f},{.070f,.118f,.211f},{},ENAMEL,42,30);
    }
    void cloth(float sign){
        // Both doubled hems ride on the rigid moving tangent. Matching torn edges take up the slack.
        float gather=.76f*S(.073f,.56f,t)+.24f*S(.585f,.787f,t);
        float gap=.37f*(1-gather)-.005f+.003f*abs(settle);
        float q=1.96f+.05f*sn(t*pi)+sign*(gap+.39f);
        auto scrap=[&](float a,float b){
            float slack=(1-gather)+gather*S(.0f,.42f,a);
            float loose=sn(t*8+sign)*.06f*slack+.15f*settle;
            float torn=.025f*n2(21*b,0)+.037f*sn(9*b);
            float v=(b-.72f)*.78f;
            float u=sign*a*.775f+torn*(1-a)-sign*.39f;
            float edge=.009f*n2(a*35,1+sign)+.016f*sn(a*11+sign);
            float dp=sn(10*u+6*t+sign)*.055f;
            float fold=.32f*bell((a-.49f)/.209f);
            float height=-.172f+fold+.047f*sn(v*9+2*t+4*a)+dp*(1-b)*slack;
            return pin(q)+direction*(u+loose*(1-b))+across*(v+edge*(1-b)+.052f*sn(t*7+sign)*(1-b)*slack)+Z*height;
        };
        s.grid(78,56,WOOL,[&](float a,float b){return Point(scrap(a,b),{sign,0,0},a,b);});
        for(int i=0;i<=22;i++){
            float y=(i+.02f)/23;
            V root=scrap(0,y);
            float f=(.027f+.055f*noise(i,int(sign)))*(1-.72f*gather);
            s.tube(6,6,THREAD,{},[&](float u){return root-direction*(sign*f*u)+across*(u*.025f*sn(i*4.47f+u))+Z*(.024f*u);},.004f);
        }
        for(int i=0;i<14;i++){
            s.tube(5,8,THREAD,{1,0,0},[&](float u){return scrap((i+.67f*u+.18f)/14,.11f)+Z*(.012f+.005f*sn(u*pi));},.006f);
        }
    }
    void title(){
        // A thick physical word pressed into the same paper that receives the cast shadow.
        Local scale(s,Frame{{-2.75f,.699f,.013f},.88f*X,.88f*Y,Z});
        auto slab=[&](float a,float b,float c,float d){box(s,{(a+c)*.5f,(b+d)*.5f,0},{(c-a)*.5f,(d-b)*.5f,.015f},{},TYPE);};
        slab(0,0,.255f,.913f);
        slab(.20f,.715f,.354f,.913f);
        slab(.19f,.315f,.354f,.514f);
        for(float z:{-.015f,.015f})s.grid(40,2,TYPE,[&](float u,float v){
            return Point(V(.354f,.614f,z)+dir((u-.5f)*pi)*mix(.10f,.299f,v),{});
        });
        for(float r:{.100f,.299f})s.grid(40,2,TYPE,[&](float u,float v){
            return Point(V(.354f,.614f,.03f*v-.015f)+dir((u-.5f)*pi)*r,{});
        });
        slab(.725f,0,.98f,.913f);
        slab(1.11f,0,1.332f,.913f);
        slab(1.603f,0,1.83f,.913f);
        for(float z:{-.015f,.015f})s.grid(1,1,TYPE,[&](float u,float v){
            return Point({1.11f+.243f*u+.477f*v,(1-v)*.913f,z},{});
        });
    }
    V shade(Surface h){
        V x=h.p,n=h.n;
        V key=unit(s.light.f.p-x);
        float incidence=dot(n,key);
        float g=n2(133*x.x,129*x.y),coarse=fb(x.x*6,x.y*6);
        float tooth=1.6f*g+coarse;
        float f=dot(n,h.view);
        float shine=dot(unit(key+h.view),n);
        float vis=s.visibility(x,.014f);
        V deep=rgb(0x16192b),card=rgb(0xffd04e);
        V c;
        if(h.mat==CARD){
            float shade=S(.26f,.77f,vis);
            c=mix(rgb(0x863b2d),card,shade);
            c+=V(12,18,20)*(.1f+.4f*x.y)+V(1,.86f,.59f)*tooth*3.8f;
        }else if(h.mat==TYPE)c=deep+white*(2.2f*tooth);
        else if(h.mat==WOOL){
            float a=h.u*34,b=h.v*34;
            float weft=sn(a*tau+sn(b*pi)*.27f),warp=sn(b*tau);
            float nap=.43f*weft+.41f*warp+.22f*cs(pi*a)*cs(pi*b);
            c=mix(rgb(0x0c1930),rgb(0x203957),S(-.06f,.60f,incidence));
            c=mix(c,rgb(0x345573),S(.76f,.91f,incidence));
            c+=V(1,1,1)*(12*nap+6*g);
            c*=.54f+.46f*vis;
        }else if(h.mat==THREAD)c=h.c.x>0?rgb(0xf0b951):rgb(0x15273b);
        else if(h.mat==INSET)c=deep;
        else{
            bool metal=h.mat==STEEL;
            float v=.48f*incidence+.18f*n.z+.31f*vis;
            V red=mix(rgb(0x771829),rgb(0xd4211c),S(.05f,.12f,v));
            red=mix(red,rgb(0xee2a1a),S(.64f,.69f,v));
            V steel=mix(rgb(0x203546),rgb(0x92a1a4),S(.03f,.15f,v));
            steel=mix(steel,rgb(0xfef1c9),S(.71f,.75f,v));
            c=metal?steel:red;
            if(h.mat==CREST)c*=.83f;
            c=mix(c,metal?rgb(0xffffff):rgb(0xff944b),S(.928f,.943f,shine)*vis);
            c=mix(c,rgb(0xffecd6),S(.989f,.994f,shine)*vis);
            c=mix(deep,c,S(.26f,.33f,f));
            c+=white*tooth*2.7f;
        }
        return c;
    }
    void make(){
        // Stage::develop intersects each uncovered sample with the yellow card.
        title();
        s.F=orientation;
        spring();guard();cloth(-1);cloth(1);
        s.develop([&](Surface h,int x,int y){return shade(h);});
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++)s.color[x+s.w*y]+=white*randpm(x,y)*3;
        // A small tooth of the real paper survives even in the broadest ink impressions.
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Pin(s).make();}
}
