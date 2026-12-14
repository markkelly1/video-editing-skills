#include "light.hpp"
enum Material{Floor=1,Wall,Ink,Cream,Lilac,Melon,Blue,Mint,Lemon,Scarlet,Pattern,Eye,
              Shine,Shadow,Disk,Rose,Feather};
struct Noon{
    float f,orbit,tick,door,pop,peck,flutter;
    V eye,aim;
    Noon(float f):f(f){
        orbit=ramp(-12,161,f);
        tick=ramp(-8,45,f)+.012f*sinf((f-45)*.614f)*gauss((f-48)/6);
        door=ramp(39,70,f);
        pop=ramp(55,88,f)+.039f*sinf((f-88)*.451f)*gauss((f-93)/8);
        peck=gauss((f-94)/3.97f)+.918f*gauss((f-114)/4.12f);
        flutter=.81f*gauss((f-84)/5.31f)+.69f*gauss((f-104)/4.91f)+.451f*gauss((f-123)/4.213f);
        aim=V(-.024f+.186f*orbit,1.142f+.029f*orbit,0);
        eye=aim+ry({0,1.401f-.823f*orbit,8.542f},.402f-.598f*orbit);
    }
};
struct Furniture:Mesh{
    Noon q;
    void cabinet(){
        // An asymmetric set of feet makes the low shelf appear to balance.
        rounded({.057f,.467f,.024f},{3.628f,.116f,.931f},.026f,Ink);
        rounded({.057f,.421f,.019f},{3.604f,.041f,.919f},.011f,Blue);
        for(float z:{-.293f,.308f}){
            rod({-1.368f,.005f,z},{-1.191f,.417f,z},.103f,.103f,Scarlet);
            rod({-.78f,.01f,z},{-.879f,.408f,z},.069f,.072f,Scarlet);
        }
        box({-.97f,.034f,0},{1.214f,.066f,.863f},Ink);
        rod({1.238f,.006f,0},{1.238f,.146f,0},.327f,.327f,Mint,48);
        s.ball({1.238f,.247f,0},V(.256f,.187f,.256f),Lemon,44,24);
        rounded({-.437f,.786f,.01f},{2.439f,.531f,.835f},.026f,Pattern);
        rounded({1.139f,.739f,-.021f},{1.046f,.438f,.794f},.037f,Blue);
        rounded({1.506f,1.107f,.017f},{.342f,.332f,.72f},.019f,Mint);
        rounded({.339f,1.047f,.018f},{1.619f,.136f,.939f},.037f,Lemon);
        // A fat bent handle crosses the printed laminate.
        cable({{-.567f,.762f,.421f},{-.546f,.722f,.562f},{-.387f,.69f,.589f},
               {-.178f,.791f,.598f},{.024f,.774f,.596f},{.052f,.742f,.411f}},.047f,Scarlet);
        rounded({1.039f,.749f,.395f},{.668f,.244f,.112f},.057f,Lilac);
        s.ball({1.057f,.749f,.483f},.077f,Ink,28,18);
        // Rear wedge in a loud, plain laminate.
        V a(-1.641f,1.018f),b(-1.327f,2.325f),c(.319f,1.018f);
        for(float z:{-.331f,.119f})face(a+V(0,0,z),b+V(0,0,z),c+V(0,0,z),a+V(.011f,0,z),Rose);
        for(auto ends:{pair{a,b},pair{b,c},pair{c,a}})
            beam(ends.first+V(0,0,-.106f),ends.second+V(0,0,-.106f),.038f,.45f,Rose);
        s.ball({-1.319f,2.355f,-.054f},.118f,Mint,32,18);
    }
    void dial(){
        V c(-.901f,1.421f,.246f);
        auto drum=[&](float z,float l,float r,int m){
            rod(c+V(0,0,z),c+V(0,0,z+l),r,r,m,112);
        };
        drum(-.153f,.332f,.708f,Blue);
        drum(.168f,.064f,.672f,Lemon);
        drum(.223f,.037f,.609f,Disk);
        s.patch(12,112,Lemon,[&](float u,float v){
            float r=.648f+.039f*cosf(u*turn);
            return c+V(r*cosf(turn*v),r*sinf(turn*v),.229f+.039f*sinf(turn*u));
        });
        for(int i=0;i<12;i++){
            float a=i*turn/12;
            V p=c+V(.514f*cosf(a),.514f*sinf(a),.264f);
            if(i%3==0)rounded(p,{.129f,.053f,.022f},.011f,Ink,Basis::rotated(0,a));
            else rod(p,p+V(0,0,.021f),.024f,.024f,Ink,16);
        }
        auto hand=[&](float h,float t,float z,float rad,int m){
            V p=c+V(0,0,z);
            V d=V(-sinf(t),cosf(t));
            rounded(p+d*(.437f*h),{h*1.124f,rad,.032f},.013f,m,Basis::rotated(0,t+pi*.5f));
        };
        hand(.314f,.178f*(1-q.tick),.303f,.124f,Blue);
        hand(.489f,2.415f*(1-q.tick),.339f,.065f,Ink);
        hand(.396f,-.039f*(q.f-45),.379f,.014f,Scarlet);
        s.ball(c+V(0,0,.387f),V(.081f,.081f,.051f),Scarlet,36,18);
    }
    static constexpr float cx=.814f,cy=1.677f,r=.513f;
    void arch(){
        for(float side:{-1.f,1.f}){
            V c(cx+side*(r+.096f),1.364f,.024f);
            box(c,{.192f,.631f,.862f},Mint);
            for(int k=0;k<5;k++)box(c+V(0,(k-2.f)*.124f,.424f),{.195f,.124f,.054f},k%2?Cream:Ink);
        }
        // Alternating pieces turn the stripe through the arcade in real depth.
        for(int i=0;i<15;i++){
            int m=i%2?Ink:Cream;
            float a=i*pi/15,b=(i+1)*pi/15;
            auto p=[&](float t,float radius,float z){return V(cx+cosf(t)*radius,cy+sinf(t)*radius,z);};
            for(int j=0;j<6;j++){
                float t=a+(b-a)*j/6,u=a+(b-a)*(j+1)/6;
                face(p(t,r,.469f),p(t,r+.196f,.469f),p(u,r+.196f,.469f),p(u,r,.469f),m);
                face(p(t,r+.196f,-.42f),p(u,r+.196f,-.42f),p(u,r+.196f,.47f),p(t,r+.196f,.47f),Mint);
                face(p(t,r,-.421f),p(t,r,.47f),p(u,r,.47f),p(u,r,-.421f),Mint);
                face(p(t,r+.196f,-.419f),p(u,r+.196f,-.419f),p(u,.00001f,-.419f),p(t,.00001f,-.419f),Shadow);
            }
        }
        box({cx,1.364f,-.417f},{1.025f,.694f,.026f},Shadow);
        box({cx,1.082f,-.046f},{1.213f,.112f,.95f},Mint);
        for(float side:{-1.f,1.f}){
            V hinge(cx+side*r,cy,.475f);
            float yaw=side*1.757f*q.door;
            auto at=[&](V p){return hinge+ry(p,yaw);};
            auto panel=[&](float t,float top,float z){
                float d=.006f+t*(r-.018f);
                return at({side*(d-r),top*(sqrtf(max(.001f,r*r-d*d))+.542f)-.553f,z});
            };
            for(int i=0;i<34;i++){
                float a=i/34.f,b=(i+1)/34.f;
                for(float z:{-.022f,.022f})face(panel(a,0,z),panel(b,0,z),panel(b,1,z),panel(a,1,z),Rose);
                for(float t:{0.f,1.f})face(panel(a,t,-.022f),panel(a,t,.022f),panel(b,t,.022f),panel(b,t,-.022f),Scarlet);
            }
            for(float t:{0.f,1.f})face(panel(t,0,-.022f),panel(t,1,-.022f),panel(t,1,.022f),panel(t,0,.022f),Rose);
            for(float height:{-.414f,.062f}){
                V a=hinge+V(0,height,0);
                rod(a,a+V(0,.092f,0),.021f,.021f,Mint,18);
            }
            s.ball(at({-side*.411f,-.048f,.069f}),.064f,Lemon,24,14);
        }
    }
    void bird(){
        V seat(cx,1.149f,-.046f+q.pop*.854f);
        rounded(seat,{.624f,.05f,.579f},.018f,Blue);
        rounded(seat+V(0,-.051f,-.331f),{.086f,.069f,.961f},.016f,Ink);
        float turnBird=-.161f-.721f*ramp(67,88,q.f)+.193f*ramp(121,142,q.f);
        V center=seat+V(0,.325f-.029f*q.peck);
        auto at=[&](V p){return center+ry(p,turnBird);};
        for(float side:{-1.f,1.f}){
            rod(at({side*.081f,-.288f,0}),at({side*.081f,-.127f,.019f}),.018f,.018f,Ink);
            s.ball(at({side*.081f,-.291f,.042f}),{.04f,.028f,.071f},Ink,20,14);
        }
        s.patch(58,38,Lemon,[&](float u,float v){
            float a=(v-.5f)*(pi-.0001f);
            return at(V(.19f,.234f,.231f)*(ring(turn*u)*cosf(a)+V(0,sinf(a))));
        });
        for(float side:{-1.f,1.f}){
            V joint=at({side*.15f,.091f,.02f});
            s.patch(47,26,Feather,[&](float u,float v){
                float a=(v-.5f)*(pi-.0001f);
                V wing=V(.073f,.167f,.115f)*(ring(turn*u)*cosf(a)+V(0,sinf(a)));
                return joint+ry(rz(rx(wing+V(0,-.116f),.636f),side*(.327f+1.467f*q.flutter)),turnBird);
            });
        }
        V head=at({0,.195f-.052f*q.peck,.119f+.079f*q.peck});
        auto bob=[&](V p){return head+ry(rx(p,.289f*q.peck-.083f),turnBird);};
        s.ball(head,.182f,Lemon,44,26);
        for(float side:{-1.f,1.f}){
            V p=bob({side*.128f,.044f,.121f});
            s.ball(p,.039f,Ink,24,14);s.ball(p+V(0,.013f,.032f),.011f,Shine,12,8);
        }
        for(float side:{-1.f,1.f}){
            V base=bob({0,side*.015f,.133f}),end=bob({0,side*(.014f+.103f*q.peck),.337f});
            rod(base,end,.068f,.006f,Scarlet,8);
        }
    }
    void build(bool room){
        if(room){
            box({0,-.039f,.33f},{13.044f,.078f,7.109f},Floor);
            box({0,2.004f,-1.486f},{13.241f,5.373f,.083f},Wall);
        }
        cabinet();dial();arch();bird();
    }
};
struct Catalogue {
    Noon q;
    // A different crooked stroke in every cell of the printed laminate.
    float squiggles(float x,float y){
        x*=6.4f;y*=6.4f;
        int i=int(floorf(x)),j=int(floorf(y));
        V p=rz({x-i-.5f,y-j-.5f},turn*hash2(i,j));
        V a(-.32f,.184f),b(-.126f,-.107f),c(.131f,.124f),d(.311f,-.186f);
        auto dist=[&](V u,V v){
            V dir=v-u;float t=clamp1(dot(p-u,dir)/dot(dir,dir));
            return len(p-u-dir*t);
        };
        return ramp(.099f,.075f,min({dist(a,b),dist(b,c),dist(c,d)}));
    }
    void photograph(int w,int h){
        int aa=3;
        Stage lens(w*aa,h*aa,Camera(q.eye,q.aim,5.491f));
        V key=unit(V(-.869f,1.237f,.954f)),mid(0,1.223f,0);
        Stage lamp(1448,986,Camera(mid+key*23,mid,6.338f));
        Stage dome(1085,881,Camera(mid+V(3.4f,21,4.377f),mid,5.998f));
        Furniture{{lens},q}.build(true);Furniture{{lamp},q}.build(false);Furniture{{dome},q}.build(false);
        lens.develop(aa,[&](int m,V p,V n,V e,V uv){
            float k=clamp1(dot(n,key)),edge=fres(clamp1(dot(n,e)));
            float shadow=k>0?shadeDepth(lamp,p,n,.028f):0;
            float ambient=shadeDepth(dome,p,n,.083f,.998f);
            V r=n*(2*dot(n,e))-e;
            float spec=powf(clamp1(dot(r,key)),27)*(1-shadow);
            float rim=powf(clamp1(dot(r,unit({.811f,.266f,-.511f}))),14);
            V a(1,.966f,.852f);
            float gloss=.29f;
            switch(m){
                case Floor:{
                    float d=gauss((p.x+1.034f)/.798f)*gauss(p.z/.411f)+gauss((p.x-1.199f)/.447f)*gauss(p.z/.41f);
                    float occlusion=.39f*shadow+.29f*d+.133f*ambient;
                    return mix(V(1.04f,.644f,.431f),V(.348f,.216f,.331f),occlusion);
                }
                case Wall:return V(1.049f,.758f,.576f)*(.943f+.051f*p.y-.067f*sq((p.x+.891f)/3.4f))*(1-.319f*shadow);
                case Ink:a={.033f,.018f,.074f};gloss=.135f;break;
                case Cream:a={1.013f,.975f,.869f};break;
                case Lilac:a={.706f,.477f,1.023f};break;
                case Blue:a={.126f,.221f,.946f};break;
                case Mint:a={.014f,.878f,.767f};break;
                case Lemon:a={1.168f,.833f,.021f};break;
                case Scarlet:a={1.089f,.091f,.058f};break;
                case Pattern:a=mix(V(1.149f,1.069f,.921f),V(.043f,.026f,.071f),squiggles(p.x+.21f*p.z,p.y+.442f*p.z));break;
                case Shine:return V(1);
                case Shadow:a={.049f,.029f,.126f};break;
                case Disk:a={1.044f,1.019f,.921f};gloss=.088f;ambient*=.48f;break;
                case Rose:a={1.114f,.227f,.517f};break;
                case Feather:a={.091f,.279f,.877f};gloss=.466f;break;
            }
            V diffuse=a*(.694f+.124f*n.y+.342f*k*(1-shadow))*(1-.173f*ambient);
            return diffuse+gloss*(V(.979f,.923f,.871f)*spec+V(.879f,.971f,1)*(.347f*edge+.466f*rim));
        },[&](V,V){return V(.982f,.776f,.638f);});
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)Catalogue{Noon(start+i)}.photograph(w,h);
}
