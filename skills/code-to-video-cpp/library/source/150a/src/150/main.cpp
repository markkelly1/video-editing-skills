#include "light.hpp"
enum Material {Plaster=1,Glazing,Frame,Oak,Endgrain,Linen,Seat,Edge,Textile,Tassel,Birch,
               Bowl,Stem,Leaf,Inside};
constexpr float radius=1.574f,angle=-.658f;
struct Draft{
    float f,rock,gust,phase;
    V centre,eye,aim;
    Draft(float f):f(f){
        phase=ramp(-18,165,f);
        gust=ramp(3,43,f)-ramp(53,115,f);
        rock=.144f*sinf((f-11)*.106f)*(.417f+.591f*ramp(0,32,f))*(1-.949f*ramp(49,164,f));
        centre=V(.139f,0,-.067f);
        eye={1.077f-.725f*phase,1.021f-.083f*phase,4.453f-.162f*phase};
        aim={.039f+.04f*phase,.731f,-.112f};
    }
    V chair(V p)const{
        V hub(0,radius,0);
        return centre+ry(rx(p-hub,rock)+hub+V(0,0,radius*rock),angle);
    }
};
struct House:Mesh{
    Draft q;
    void walls(){
        box({.69f,1.268f,-1.328f},{4.142f,2.814f,.053f},Plaster);
        box({.69f,.068f,-1.275f},{4.138f,.127f,.068f},Frame);
        box({-1.254f,1.43f,.501f},{.162f,2.94f,3.944f},Glazing);
        for(float z:{-1.104f,.043f,1.258f}){
            box({-1.136f,1.32f,z},{.113f,2.66f,.066f},Frame);
        }
        for(float y:{.239f,1.303f,2.307f})
            box({-1.123f,y,.075f},{.1f,.079f,2.454f},Frame);
        box({-1.116f,.102f,.164f},{.174f,.219f,3.362f},Plaster);
        box({-1.07f,.242f,.086f},{.269f,.054f,2.492f},Birch);
        box({-1.077f,1.232f,-1.217f},{.247f,2.46f,.214f},Plaster);
        for(int j=0;j<22;j++){
            float x=-1.179f+.196f*j;
            box({x,-.035f,1.037f},{.195f,.069f,4.893f},Birch);
        }
        box({.83f,-.079f,1.032f},{4.31f,.047f,4.894f},Endgrain);
        s.patch(167,83,Linen,[&](float u,float v){
            float fall=1-v;
            float wind=fall*fall*q.gust;
            float lift=wind*(.19f+.043f*sinf(3.97f*u+.137f*q.f));
            float t=turn*3.345f*u+.368f*fall*sinf(6.24f*u+.089f*q.f);
            float x=-.851f+.053f*sinf(t)+.013f*cosf(2*t)+lift;
            float y=.034f+v*2.668f+.014f*fall*sinf(3*t)+lift*lift*1.811f;
            float z=.057f+u*1.013f-.086f*fall+.093f*sinf(t*.361f+.143f*q.f)*wind;
            return V(x,y,z);
        },false);
    }
    void rocker(){
        auto at=[&](V p){return q.chair(p);};
        auto pin=[&](V a,V b,float r,float d){rod(at(a),at(b),r,d,Oak,22);};
        Basis pose=Basis::rotated(angle,0,q.rock);
        for(float side:{-1.f,1.f}){
            s.patch(34,60,Oak,[&](float u,float v){
                float a=(v-.5f)*.883f;
                float w=.031f*copysignf(powf(fabsf(cosf(turn*u)),.398f),cosf(turn*u));
                float r=radius-.03f+.03f*copysignf(powf(fabsf(sinf(turn*u)),.397f),sinf(turn*u));
                return at({.309f*side+w,radius-r*cosf(a),r*sinf(a)});
            });
            for(float end:{-1.f,1.f}){
                float a=end*.4415f;
                V p=V(.309f*side,radius-(radius-.03f)*cosf(a),(radius-.03f)*sinf(a));
                s.ball(at(p),.03f,Oak,24,16);
                V bottom(.309f*side,.061f,end*.282f);
                pin(bottom,{.234f*side,.464f,.194f*end},.022f,.034f);
            }
            pin({.284f*side,.398f,.213f},{.333f*side,.74f,.184f},.021f,.027f);
            pin({.257f*side,.431f,-.198f},{.336f*side,.737f,-.252f},.024f,.019f);
        }
        for(float end:{-1.f,1.f}){
            pin({-.297f,.159f,end*.261f},{.297f,.159f,end*.261f},.016f,.016f);
        }
        V seat(0,.448f,-.016f);
        rounded(at(seat),{.657f,.078f,.631f},.037f,Oak,pose);
        rounded(at(seat+V(0,.059f)),{.621f,.067f,.591f},.032f,Seat,pose);
        auto arm=[&](float u){
            float a=u*turn*.5f;
            return V(.334f*cosf(a),.729f+.056f*sinf(a),-.128f-.232f*sinf(a));
        };
        tube([&](float t){return at(arm(t));},.033f,Oak,76,24,V(0,1,0));
        for(float side:{-1.f,1.f}){
            V a=arm(side<0?1:0);
            V d=V(.333f*side,.736f,.214f);
            pin(a,d,.033f,.037f);
            s.ball(at(d),.0367f,Oak,24,16);
        }
        for(int j=0;j<9;j++){
            float u=j/8.f,x=u*2-1;
            V foot(.266f*x,.475f,-.278f+.036f*sq(x));
            V top(.321f*x,1.228f-.066f*sq(x),-.462f+.132f*sq(x));
            pin(foot,top,j==0||j==8?.021f:.012f,j==0||j==8?.019f:.013f);
        }
        auto crest=[&](float x){return V(.341f*x,1.225f-.068f*sq(x),-.462f+.137f*sq(x));};
        s.patch(35,58,Oak,[&](float u,float v){
            float t=2*v-1;
            float y=.067f*copysignf(powf(fabsf(sinf(turn*u)),.487f),sinf(turn*u));
            float z=.024f*copysignf(powf(fabsf(cosf(turn*u)),.48f),cosf(turn*u));
            float round=.053f;
            float k=.988f-.977f*ramp(1-round,1,fabsf(t));
            return at(crest(t)+V(0,y*k,z*k));
        });
        blanket();
    }
    void blanket(){
        // The wool passes over the curved arm and hangs free on the outside.
        Profile drape{{.012f,.551f},{.124f,.558f},{.21f,.574f},{.281f,.724f},
                      {.302f,.768f},{.337f,.796f},{.381f,.774f},{.394f,.677f},
                      {.411f,.492f},{.416f,.282f}};
        auto point=[&](float u,float v){
            V a=drape(v);
            float out=ramp(.53f,.813f,v);
            float wave=.014f*sinf(18.37f*u+2*v)+.008f*sinf(32.17f*u+2.11f*v);
            float z=-.179f+.36f*u+.034f*sinf(v*2.71f)+.064f*sq(v)*(u-.5f);
            float swing=.021f*sinf(q.f*.106f-.32f)*out+.028f*q.gust*out;
            return q.chair({a.x+out*(wave+swing),a.y+wave*(1-out)*(.45f+.55f*ramp(0,.44f,v))+out*.018f*cosf(6*u),z});
        };
        s.patch(78,76,Textile,point,false);
        for(int i=0;i<22;i++){
            float u=(i+.5f)/22;
            V p=point(u,1);
            V d(.017f*sinf(i*6.7f)+.02f*sinf(.112f*q.f+i*.125f),-.057f-.009f*cosf(11.22f*i),.008f*cosf(i*1.82f));
            rod(p,p+d,.003f,.0047f,Tassel,8);
        }
    }
    void sideTable(){
        V base(1.214f,0,-.814f);
        lathe(base,{{.001f,.001f},{.218f,.001f},{.249f,.016f},{.251f,.032f},{.219f,.053f},
               {.064f,.081f},{.043f,.126f},{.043f,.413f},{.096f,.464f},{.315f,.474f},
               {.342f,.486f},{.34f,.512f},{.324f,.524f},{.001f,.524f}},Oak);
        base.y=.525f;
        lathe(base,{{.002f,.001f},{.085f,.001f},{.117f,.022f},{.126f,.112f},{.09f,.193f},{.049f,.231f},
                   {.043f,.312f},{.039f,.313f},{.036f,.289f},{.002f,.276f}},Bowl);
        for(int j=0;j<3;j++){
            float angle=(j-1)*.4f+.028f*cosf(.068f*q.f+j);
            float h=.541f+.103f*sinf(j*2.18f);
            auto path=[&](float t){return base+V(0,.278f)+rz({.041f*sinf(t*4.6f)*t,h*t,.073f*t*cosf(2.7f*j)},angle);};
            tube(path,.0034f,Stem,22,8);
            for(int i=1;i<9;i++){
                float t=(i+.873f)/10;
                float side=i%2?1:-1;
                s.patch(14,14,Leaf,[&](float u,float v){
                    float k=sinf(pi*v),a=turn*u;
                    V p(.031f*k*cosf(a),.126f*v,.007f*k*sinf(a)+.032f*v*v);
                    return path(t)+rz(ry(p,.831f*sinf(j*5.1f+i*3.8f)),angle+side*.87f);
                });
            }
        }
    }
    void build(bool room){
        if(room)walls();rocker();sideTable();
    }
};
struct Day {
    Draft q;
    float window(V p){
        float d=p.x+1.165f;
        float z=p.z+.441f*d,y=p.y+.703f*d;
        float frame=ramp(-1.17f,-.941f,z)*ramp(1.428f,1.136f,z)*ramp(.131f,.328f,y)*ramp(2.451f,2.184f,y);
        float beam=gauss((z-.047f)/.063f)+gauss((y-1.304f)/.082f);
        float curtain=ramp(-.126f,.153f,z-.093f*q.gust)*(1-ramp(.81f,1.02f,z));
        return frame*(1-.411f*beam)*(1-.388f*curtain);
    }
    void expose(int w,int h){
        int aa=2;
        Stage lens(w*aa,h*aa,Camera(q.eye,q.aim,3.528f));
        V sun=unit({-1,.703f,.441f});
        V look(.316f,.612f,-.181f);
        Stage lamp(1280,934,Camera(look+sun*18,look,4.389f));
        Stage dome(994,861,Camera(look+V(-2.9f,13,2.934f),look,4.45f));
        House{{lens},q}.build(true);House{{lamp},q}.build(false);House{{dome},q}.build(false);
        lens.develop(aa,[&](int m,V p,V n,V e,V uv){
            V diffuse(1.096f,1.059f,1.014f),glaze(.176f,.176f,.184f);
            V r=n*(2*dot(e,n))-e;
            float white=window(p);
            float top=clamp1(n.y);
            float k=clamp1(dot(n,sun));
            float fresnel=fres(clamp1(dot(e,n)));
            if(m==Glazing){
                float haze=ramp(.311f,1.07f,p.y);
                return mix(V(.866f,.922f,.879f),V(1.059f,1.086f,1.133f),haze+.081f*noise(p.z*7,p.y*5));
            }
            if(m==Linen){
                float valley=.189f*sq(fabsf(n.z));
                float hem=.053f*(1-ramp(.021f,.024f,uv.y));
                float pick=.013f*sinf(uv.x*1111)+.009f*sinf(uv.y*1661);
                return V(1.026f,1.024f,1.007f)+V(pick-valley-hem-.098f*n.z-.091f*(1-ramp(0,.171f,p.y)));
            }
            if(m==Plaster)diffuse=V(1.038f,1.003f,.928f)*(.994f+.023f*noise(257*p.x,261*p.y));
            if(m==Endgrain)return V(.459f,.312f,.182f);
            if(m==Oak||m==Birch){
                float u=m==Oak?uv.x*2.4f:p.x;
                float v=m==Oak?uv.y:p.z;
                float warp=.076f*noise(2*u,3*v)+.003f*sinf(v*9);
                float fibre=.055f*noise(124*(u+warp),5*v)+.032f*noise(352*u,14*v);
                if(m==Birch)fibre+=.053f*hash2(int((p.x+1.278f)/.196f),7);
                diffuse=(m==Oak?V(1.082f,.852f,.608f):V(1.028f,.902f,.767f))*(.972f+fibre);
                glaze=V(.112f,.076f,.047f);
            }
            if(m==Seat)diffuse=V(.941f,.851f,.687f)*(.973f+.055f*sinf(389*p.x)*sinf(413*p.z));
            if(m==Textile||m==Tassel){
                bool selvedge=m==Tassel||(.911f<uv.y&&uv.y<.942f)||(.969f<uv.y&&uv.y<.975f);
                float weave=.039f*sinf(586*uv.x)*sinf(1431*uv.y)+.087f*noise(219*uv.x,353*uv.y);
                diffuse=(selvedge?V(.936f,.842f,.706f):V(.232f,.421f,.374f))*(1+weave);
                glaze=V(.029f);
            }
            if(m==Bowl)diffuse=V(.727f,.727f,.641f)*(.991f+.044f*noise(79*p.x,81*p.y));
            if(m==Stem||m==Leaf)diffuse=m==Stem?V(.331f,.284f,.167f):V(.262f,.419f,.307f)*(.814f+.336f*uv.y);
            float shadow=white*k>.01f?shadeDepth(lamp,p,n,.042f):0;
            float cover=shadeDepth(dome,p,n,.073f,1.331f);
            float ao=1-.179f*cover;
            if(m==Birch){
                ao*=1-.191f*gauss((p.z+1.221f)/.14f)-.116f*gauss((p.x+1.148f)/.23f);
                V o=ry(p-q.centre,-angle);
                float hit=gauss((fabsf(o.x)-.309f)/.061f)*gauss((o.z-radius*q.rock)/.284f);
                float shadow=gauss(o.x/.527f)*gauss(o.z/.66f);
                float table=gauss(max(0.f,len(p-V(1.214f,0,-.814f))-.231f)/.141f);
                ao*=1-.343f*hit-.16f*shadow-.383f*table;
                ao*=1-.161f*gauss((p.x+.831f+.169f*q.gust)/.23f)*gauss((p.z-.244f)/.833f);
            }
            if(m==Plaster){
                ao*=1-.137f*gauss((p.y-.11f)/.211f)-.126f*gauss((p.x+1.061f)/.251f);
                ao*=1-.091f*gauss((p.x-1.56f)/.438f)*gauss((p.y-.69f)/.441f);
            }
            if(m==Bowl)ao*=1-.317f*gauss((p.y-.526f)/.03f);
            if(m==Oak&&p.x>.797f)ao*=1-.279f*gauss(len(p-V(1.214f,.527f,-.814f))/.134f);
            float skylight=.602f+.179f*top+.137f*clamp1(-n.x)+.073f*fresnel-.083f*clamp1(-n.y);
            if(m==Textile||m==Tassel)skylight+=.104f+.123f*clamp1(n.z);
            if(m==Leaf)skylight+=.134f*clamp1(n.x);
            float back=.084f*clamp1(n.z)*ramp(1.5f,-.4f,p.x);
            V soft=V(.982f,1.003f,1.042f)*(skylight+back);
            V sunlit=V(1.21f,1.129f,.979f)*(k*.327f*white*(1-shadow));
            float highlight=gauss((r.x+.836f)/.242f)*ramp(-.012f,.44f,r.y);
            return diffuse*(soft+sunlit)*ao+glaze*(.218f*fresnel+.381f*highlight);
        },[&](V,V){return V(.97f,.968f,.934f);});
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)Day{Draft(start+i)}.expose(w,h);
}
