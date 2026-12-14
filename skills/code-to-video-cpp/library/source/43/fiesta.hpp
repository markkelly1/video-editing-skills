#pragma once
#include "loom.hpp"
namespace fiesta {
constexpr V coral=rgb(0xfd1d62),azul=rgb(0x00bad0),marigold=rgb(0xffb409),violet=rgb(0x932583),leaf=rgb(0x358328),wood=rgb(0xcb652a),whitewash=rgb(0xffedcd);
constexpr V dyes[]={coral,azul,marigold,violet,rgb(0xff4928),rgb(0x008976)};
float dist(float x,float y,float ax,float ay,float bx,float by){
    float t=sat(((x-ax)*(bx-ax)+(y-ay)*(by-ay))/(sq(ax-bx)+sq(ay-by)));
    return rad(x-mix(ax,bx,t),y-mix(ay,by,t));
}
// Steel chisels through the entire stack. Distances are evaluated once in unrolled coordinates.
bool chisel(float u,float v){
    float x=frac(u*3)-.5f,ax=abs(x),y=v;
    if(y<.056f)return false;
    if(y>.906f+.076f*sqrt(pos(1-sq(2*saw(x*3.f)))))return true;
    if(y>.828f){
        float q=rad(saw(x*3)*.3333f,(y-.887f)*1.48f);
        if(q<.035f||abs(q-.091f)<.013f&&abs(saw(x*3))>.019f)return true;
        return false;
    }
    if(y<.123f)return rad(saw(u*24)*.123f,(y-.089f)*1.66f)<.039f;
    if(ax>.438f)return abs(saw(12*y))*.101f+abs(.47f-ax)<.041f;
    // Bellied pear with a narrow neck, centre pip, stalk and two punched leaves.
    float py=(y-.497f)*1.56f;
    float pear=min(rad(x,py-.085f)-.208f,rad(x*1.45f,py+.082f)-.178f);
    if(pear<0)return true;
    if(ax<.116f+.55f*(py+.168f)&&py>-.18f&&py<.096f)return true;
    if(dist(x,py,.011f,-.229f,-.053f,-.354f)<.024f)return true;
    auto petal=[](float a,float b,float ca,float sa,float w,float h){
        float p=(ca*a+sa*b)/w,q=(-sa*a+ca*b)/h;
        return sq(p)+abs(q)<1;
    };
    if(petal(x-.114f,py+.349f,.768f,-.64f,.138f,.075f))return true;
    if(petal(x+.17f,py+.313f,.868f,.496f,.123f,.068f))return true;
    // Rosettes and diamonds remain connected around the pear.
    float a=ax-.319f,b=(y-.479f)*1.56f;
    float r=rad(a,b);
    if(r<.041f)return true;
    if(r>.056f&&r<.168f){
        float c=atan2f(b,a)/tau;
        if(abs(saw(c*8))<.35f*sn(pi*(r-.056f)/.112f))return true;
    }
    if(ax>.225f&&ax<.406f){
        if(dist(ax,y,.268f,.592f,.39f,.713f)<.018f||dist(ax,y,.365f,.605f,.282f,.726f)<.018f)return true;
        if(abs(ax-.32f)+1.5f*abs(y-.236f)<.082f)return true;
    }
    if(abs(y-.767f)<.054f&&abs(y-.767f)*1.46f+abs(saw(6*x))*.164f<.063f)return true;
    if(abs(y-.161f)*1.55f+abs(saw(7*x))*.142f<.054f)return true;
    float a0=atan2f(py-.085f,x);
    if(abs(rad(x,py-.085f)-.248f)<.016f&&abs(saw(20*a0/tau))<.304f)return true;
    return false;
}
struct Blocks{
    static constexpr int W=1296,H=704;
    unsigned char data[W*H]{};
    Blocks(){for(int j=0;j<H;j++)for(int i=0;i<W;i++)data[j*W+i]=chisel((i+.5f)/W,(j+.5f)/H);}
};
inline float tear=0;
inline bool punch(float u,float v){
    static const Blocks b;
    if(u>=2&&tear>0&&v>.67f&&abs(abs(u-2.5f)-.174f)<.081f&&v>1-.31f*tear){
        float q=abs(abs(u-2.5f)-.174f-.021f*sn(13.f*v)-.0036f*sn(155*v));
        if(q<.018f*(v-.52f)*tear)return true;
    }
    if(u>=2)u=frac((u-2)*1.3333333f);
    return b.data[clamp(int(v*Blocks::H),0,Blocks::H-1)*Blocks::W+clamp(int(u*Blocks::W),0,Blocks::W-1)];
}
struct Street {
    Stage&s;float t,tumble,catching,tip,fall,post;
    V lime,cartPos;float rollAngle;
    static constexpr float edge=-1.46f,left=0.41f,base=1.36f;
    float place(float a)const{return left+.32f*sn((a-82)*.135f)*expf(-.024f*pos(a-82));}
    float sag(float f)const{return .27f+.96f*S(77,88,f)-.52f*S(88,99,f)+.27f*S(99,110,f)-.097f*S(110,121,f)+.03f*S(121,139,f);}
    float bias(float f)const{return -.092f+.189f*cs(.158f*f);}
    Street(Stage&s):s(s){
        t=s.t;tumble=S(2,53,t);catching=S(76,89,t);tip=.071f*sn(.237f*t)+.21f*g(t,34,7);fall=lin(48,77,t);post=pos(t-77);
        cartPos={edge-1.71f-2.28f*(1-S(-36,47,t))-1.11f*S(62,121,t),3.7f+.068f*sn(t*.35f)-.06f*g(t,33,4),-.023f};
        float travel=lin(17,48,t);
        float via=travel*travel;
        V local={-.157f+1.896f*via,.91f-.191f*via+.044f*sn(travel*3*pi),.42f};
        V q=cartPos+roll(local,-tip);
        V entry=cartPos+roll({1.739f,.719f,.42f},-tip);
        if(t<48)lime=q;
        else{
            float fx=mix(entry.x,place(77),fall);
            lime={fx,mix(entry.y,base-sag(77)+.516f,sq(fall)),mix(.417f,.025f,fall)};
            if(t>=77)lime={place(t),base-sag(t)+.516f,.025f+.071f*sn(post*.224f)};
        }
        rollAngle=.37f-3.64f*via-2.6f*fall-.49f*sn(post*.169f)*expf(-.026f*post);
    }
    void leafBlade(V a,float scale,float angle,float tilt){
        Local tree(s,pose(a,angle,0,tilt));
        auto loc=[&](float u,float v){
            float l=sn(u*pi);
            return V(u,.162f*l-.116f*.87f*u*u+.044f*l*abs(v),v*.242f*powf(max(0.f,l),.73f))*scale;
        };
        s.grid(16,10,CLOTH,[&](float u,float v){return Point(loc(u,v*2-1),mix(rgb(0x176635),rgb(0x81bb26),u*.83f),u,v);});
        s.tube(14,5,MATTE,rgb(0xb6ce43),[&](float u){return loc(u,0)+Y*.003f;},.0071f*scale,Z);
    }
    void fruit(){
        Local fruit(s,pose(lime,.28f+.16f*sn(.076f*t),.17f*cs(.105f*t),rollAngle));
        s.grid(64,38,FRUIT,[&](float u,float v){
            float a=tau*u,b=(v-.5f)*3.1414f;
            float r=.508f*(1+.018f*sn(6*a)*sq(sn(b))+.014f*sn(5*a+4*b))*cs(b);
            float y=.548f*sn(b)+.062f*g(b,1.25f,.228f)-.02f*g(b,1.49f,.085f);
            return Point({sn(a)*r,y,cs(a)*r},mix(rgb(0x6baf15),rgb(0xc8d71b),S(.15f,.95f,v)),u,v);
        },true);
        s.stick({0,.506f},{-.054f,.676f},.028f,rgb(0x385122),MATTE,10);
        for(int k=0;k<7;k++)s.egg(yaw({.057f,.554f,0},k*tau/7),{.06f,.019f,.032f},rgb(0x53721a),MATTE,8,4,pose({},k*tau/7));
        leafBlade({-.054f,.657f},.527f,-.51f,.094f+.14f*sn(.27f*t));
    }
    void cart(){
        Local orig(s,pose(cartPos,0,0,-tip));
        V iron=rgb(0x37374e);
        s.box({0,-2.939f,0},{1.75f,.089f,1.11f},iron,WOOD);
        for(int side:{-1,1})for(float x:{-1.3f,1.3f}){
            s.box({x,-5.f,.81f*side},{.072f,2.035f,.072f},rgb(0x1f555e),WOOD);
        }
        for(int k=0;k<3;k++){
            Local l(s,pose({0,-.987f*k,.013f*k},k*.022f));
            for(float i:{-1.f,1.f})for(float j:{-1.f,1.f}){
                s.box({1.625f*i,-.382f,.942f*j},{.073f,.492f,.084f},wood*.78f,WOOD);
            }
            for(float side:{-1.f,1.f}){
                for(int j=0;j<3;j++){
                    float y=-.118f-j*.311f;
                    s.box({0,y,1.02f*side},{1.71f,.133f,.041f},mix(wood,rgb(0xffbf58),noise(j,k)),WOOD);
                    s.box({1.706f*side,y,0},{.04f,.134f,.994f},wood*1.12f,WOOD);
                    for(float end:{-1.f,1.f})for(float sep:{-.072f,.072f})
                        s.egg({end*1.625f,y+sep,1.064f*side},{.027f,.027f,.009f},iron,METAL,8,4);
                }
            }
            if(k>0)continue;
            for(int m=-2;m<=2;m++)for(int n=-1;n<=1;n++){
                V a{.624f*m,.042f+.047f*randpm(m,n),.63f*n};
                s.egg(a,{.324f,.313f,.317f},mix(rgb(0xfd5d0f),rgb(0xffb013),noise(m,n)),MATTE,21,14);
                if(noise(n,m,90)>.36f)leafBlade(a+Y*.281f,.29f,2.44f*randpm(n,m),.35f);
            }
        }
    }
    void banner(Frame axis,float W,float H,V col,float id){
        Local local(s,axis);
        auto loc=[&](float u,float v){
            float wave=.092f*t+id+u*4.83f+v*1.85f;
            return V((u-.5f)*W+.092f*v*v*sn(wave),-v*H-.084f*sn(pi*u)+.11f*v*cs(wave),v*(.167f*cs(wave)+.047f*sn(22*u+t*.142f))+.54f*v*sn(t*.084f+id));
        };
        s.grid(32,19,HOLE,[&](float u,float v){return Point(loc(u,v),col,u,v);});
        s.tube(18,5,LINE,whitewash,[&](float u){return loc(u,0);},.009f);
        s.stick(loc(1,0),loc(1,0)+X*.23f,.008f,whitewash,LINE,5);
    }
    void bunting(){
        for(int row=0;row<3;row++)for(int j=-3;j<=2;j++){
            float x=1.83f+3.23f*j+.72f*row,y=1.72f+row*2.03f+.048f*x*x;
            banner(pose({x,y,-1.98f-1.73f*row-.16f*x},.16f,0,.082f*x),3.09f,1.67f,dyes[(row+17+j)%6],j+row*7.f);
        }
        // Sunward sheets throw the very same holes across the moving rind.
        for(int j=-3;j<=1;j++)if(j!=-1)banner(pose({.23f+3.67f*j,4.87f+.29f*sn(t*.092f),1.89f},-.21f,-.391f,-.046f),3.52f,1.56f,dyes[(9+j)%6],.83f*j+.082f*t);
        for(int j=-2;j<=1;j++)banner(pose({3.55f*j,7.11f+.103f*j,1.25f},.04f,-.31f,.043f),3.44f,1.42f,dyes[(j+8)%6],j*2.f);
    }
    void hammock(){
        auto loc=[&](float u,float v){
            float x=left+(u-.5f)*4.25f,z=1.95f*(v-.5f);
            float offset=x-place(t),load=sag(t-3.1f*abs(z)-1.41f*abs(offset));
            float span=1-sq((x-left)/2.125f);
            float dip=span*(.52f+.48f*g(offset,0,1.04f));
            float y=base-load*dip+.483f*sq(z)+.29f*pos(-z)-.38f*powf(pos(z),3.f);
            y+=.117f*sn(.179f*t+8*u+v)*sq(z)+.077f*cs(12*u+v+post*.23f)*pos(abs(z)-.32f);
            float flap=S(.08f,.0f,abs(abs(u-.5f)-.176f))*S(.63f,.94f,v)*tear;
            y-=.196f*flap;
            x+=.083f*sn(t*.14f)*sq(z);z+=.097f*sn(.129f*t)*span+.029f*cs(19*u+v);
            float radius=sq(x-lime.x)+sq(z-lime.z);
            if(radius<.55f*.55f){
                float under=lime.y-sqrt(.548f*.548f-min(.548f*.548f,radius));
                y=mix(min(y,under),under-.002f,S(76,82,t)*S(.153f,.005f,radius));
            }
            return V(x,y,z);
        };
        s.grid(80,42,HOLE,[&](float u,float v){return Point(loc(u,v),coral,2+u,v);});
        for(float i:{0.f,1.f}){
            s.tube(30,6,LINE,marigold,[&](float v){return loc(i,v);},.014f,Y);
            for(float v:{0.f,1.f})s.stick(loc(i,v),loc(i,v)+X*(2*i-1)*4+Y*1.41f,.017f,marigold,LINE,7);
        }
    }
    void facades(){
        s.box({0,-3.55f,-3.34f},{25,.21f,14.3f},rgb(0xcb7848),WALL);
        for(int j=-3;j<=3;j++){
            float x=4.86f*j;
            Local b(s,pose({x,0,-7.6f+noise(j)*.74f},.15f));
            V paint[]={rgb(0x01a2ae),rgb(0xff8a31),rgb(0xde3a53),rgb(0xffc24f)};
            float h=5.88f+randpm(j,21);
            s.box({0,h-6.f,0},{2.46f,6.f,1.1f},paint[(j+4)%4],WALL);
            s.box({0,h,0},{2.56f,.145f,1.38f},rgb(0x8d4139),WALL);
            for(int n=1;n<5;n++)for(float k:{-1.f,1.f}){
                V p{k*1.126f,h-2.91f*n+1.37f,1.16f};
                s.box(p,{.72f,1.076f,.08f},whitewash,WALL);
                s.box(p+Z*.098f,{.566f,.927f,.051f},rgb(0x183149),WALL);
                for(int m=-3;m<=3;m++)s.box(p+Z*.248f+X*(m*.186f)-Y*.38f,{.022f,.625f,.015f},rgb(0x4d3245),WALL);
                s.box(p+Z*.243f+Y*.116f,{.69f,.042f,.044f},rgb(0x4d3245),WALL);
                s.box(p+Z*.159f-Y*.923f,{.793f,.09f,.279f},whitewash,WALL);
            }
        }
    }
};
void run(Stage&s){
    Street a(s);float t=s.t;
    tear=S(83,89,t);s.cutout=s.control?nullptr:punch;
    V target=a.lime+V(.241f-.28f*S(48,104,t),-.052f-.081f*S(62,84,t),0);
    float pan=S(4,82,t),end=S(64,138,t);
    V eye=target+V(2.55f-3.84f*pan+2.82f*end,.784f-1.73f*pan+3.21f*end,4.28f-.77f*pan+.204f*end-.27f*g(t,106,16));
    s.cam=View(s.W,s.H,eye,target,.96f-.17f*S(29,68,t)+.18f*S(74,113,t),roll(Y,.032f+.147f*pan-.237f*end));
    s.shadows(1544,target+V(-3.53f,7.23f,5.13f),target,1.77f);
    a.fruit();a.cart();a.bunting();a.hammock();a.facades();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST)return mix(rgb(0xe2fcff),rgb(0x159ae3),S(-.1f,.58f,-v.y));
        V L=unit(s.light.f.p-pt),H=unit(L+v);float d=dot(L,n);
        float o=s.visibility(pt,.013f);
        V out;
        if(m==FRUIT){
            float pu=u*164,pv=w*82;
            float peel=tex(pu,pv),spot=tex(pu*.27f,pv*.27f);
            c+=V(18,14,11)*(peel+.51f*spot);
            float h=pos(dot(n,H));
            out=c*(V(.491f,.537f,.45f)+V(.129f,.131f,.135f)*n.y+V(.717f,.694f,.488f)*(o*pos(d)));
            out+=V(94,106,54)*o*sq(power16(h))*(1+.79f*peel)+V(80,62,12)*power4(1-pos(dot(n,v)));
            out+=V(55,8,22)*pos(-n.y)+V(18,21,11)*power8(pos(dot(unit(V(-.42f,.25f,.96f)),n)));
        }else if(m==HOLE){
            float sheen=abs(d)*(.27f+.21f*o)+.1f*n.y;
            out=c*(.677f+sheen)+V(27,18,19)*(pos(-d)*o)+V(6,5,4)*tex(u*170,w*420);
            if(u>=2)out*=.58f+.42f*S(.512f,.768f,len(pt-a.lime));
        }else{
            if(m==WOOD)c+=V(18,12,6)*(tex(pt.x*1.8f,pt.y*64)+tex(pt.x,pt.y*34));
            if(m==CLOTH){
                float veins=band(saw(8*u-abs(w-.5f)*1.56f),.015f,.048f);
                c+=V(45,29,9)*veins;
            }
            out=c*(V(.59f,.51f,.54f)+V(.112f,.118f,.174f)*n.y+V(.611f,.584f,.45f)*(o*pos(d)));
            if(m==WALL){
                if(pt.y< -3.28f){float x=pt.x*.61f,z=pt.z*.97f;c+=V(17,12,8)*tex(x*2,z*2);
                    out*=1-.224f*max(band(saw(x+.5f*floorf(z)),.009f,.019f),band(saw(z),.008f,.015f));}
                out=mix(out,rgb(0xffd3ad),.369f);
            }
        }
        return out;
    });
    s.finish(len(target-eye),8.4f,.097f,.11f,2.6f,.171f);
}
}
