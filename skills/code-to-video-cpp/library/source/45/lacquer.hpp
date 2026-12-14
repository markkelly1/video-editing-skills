#pragma once
#include "loom.hpp"
namespace lacquer {
constexpr V ink=rgb(0x170b15),red=rgb(0xc52316),cinnabar=rgb(0xf23812),gold=rgb(0xf9bf55),shell=rgb(0xffebc6),ochre=rgb(0xcd7641),brown=rgb(0x641b15);
struct Flake{float gap,dust,cell;};
Flake broken(float x,float y){
    x+=.079f*sn(1.8f*y)+.037f*tex(x*4,y*3,51);y+=.056f*cs(x*2.7f)+.021f*tex(x*3,y*4,13);
    int i=int(floorf(x)),j=int(floorf(y));
    float d1=20,d2=21,colour=0;
    for(int a=i-1;a<=i+1;a++)for(int b=j-1;b<=j+1;b++){
        float d=sq(x-a-.483f-.413f*randpm(a,b,17))+sq(y-b-.524f-.404f*randpm(b,a,7));
        if(d<d1){d2=d1;d1=d;colour=noise(a,b,88);}
        else if(d<d2)d2=d;
    }
    return {sqrt(d2)-sqrt(d1),d1,colour};
}
float rosette(float x,float y,int n){
    float a=atan2f(y,x);
    return rad(x,y)-(.794f+.152f*cs(n*a)-.039f*cs(2*n*a));
}
// A single broad lotus spans the face of the comb. The central petals
// overlap those farther from the stem. Below it a scalloped leaf lies on
// bands of torn leaf. Mask and relief both use this carving.
struct Carve {float d=1,edge=1,tone=.5f;int layer=0;};
Carve lotus(float u,float v){
    Carve a;
    float x=u-.508f,y=(v-.348f)*2.23f;
    auto leaf=[&](float b,float h,float radius,int ix){
        float q=x*sn(b)+y*cs(b);
        float l=q/h;
        float w=x*cs(b)-y*sn(b)+(.023f-.012f*ix)*sn(pi*l);
        float e=abs(w)-radius*powf(pos(sn(pi*sat(l))),.782f)*(.814f+.488f*(1-sat(l)));
        e=max(e,max(-q,q-h));
        a.d=min(e,a.d);
        if(e<.009f){a.edge=e;a.tone=.998f-.063f*abs(ix);a.layer=1;}
    };
    if(v<.76f&&v>.281f){
        for(int i=3;i>0;i--){
            float theta=.469f*i;
            float height=.807f-.123f*i;
            leaf(-theta,height,.167f-.013f*i,-i);
            leaf(theta,height,.167f-.013f*i,i);
        }
        leaf(-.082f,.781f,.186f,0);
        // Two scooping leaves turn the lip towards us.
        float old=y;y+=.068f;
        leaf(-.912f,.384f,.129f,-2);
        leaf( .931f,.376f,.131f,2);
        leaf( .044f,.326f,.115f,0);y=old;
    }
    if(v<.339f){
        float x=(u-.483f)/.421f,y=(v-.194f+.041f*(u-.5f))/.103f;
        float theta=atan2f(y,x);
        float d=rad(x,y)-.948f-.071f*sn(7*theta)-.038f*sn(13*theta);
        d=max(d,min(y*.782f-x*.331f-.022f,-y*.818f+x*.547f-.031f));
        a.d=min(a.d,d*.142f);
        if(d<.08f){a.edge=d*.142f;a.layer=2;a.tone=.914f;}
    }
    if(v>.68f){
        float x=u-.525f-.198f*(v-.814f);
        float y=v-.834f;
        float b=rosette(x/.414f,y/.112f,8)*.122f;
        a.d=min(a.d,b);
        if(b<.011f){a.edge=b;a.layer=3;a.tone=.987f;}
    }
    return a;
}
struct Dressing{
    Stage&s;float t,close,load,breath,release,rest,spring,swivel;
    V head;
    Dressing(Stage&s):s(s),t(s.t){
        close=S(-6,61,t);load=S(47,87,t);release=S(88,101,t);rest=S(104,138,t);
        spring=pos(t-87);breath=.034f*sn(t*.119f);swivel=.046f*sn(t*.090f)+.294f*sn(spring*.209f)*expf(-spring*.031f);
        head={0,1.322f+breath,0};
    }
    void chignon(){
        Local l(s,pose(head,swivel,.023f*sn(.184f*t),-.041f*sn(.082f*t)));
        // The back of the neck and raised standing collar stay visible under the knot.
        s.tube(19,28,FACE,ochre,[&](float u){return V(0,-1.82f+u*1.57f,-.076f+.18f*sn(pi*u));},[&](float u){return .437f+.157f*sq(2*u-1);});
        s.grid(64,19,CLOTH,[&](float u,float v){
            float a=tau*u,d=.484f+.227f*(1-v)+2.115f*sq(1-v);
            return Point({d*sn(a),-1.15f-(1-v)*.822f-.146f*sq(1-v),(.64f+.261f*sq(1-v))*cs(a)-.05f},red,u*4,v);
        },true);
        s.grid(60,8,CLOTH,[&](float u,float v){
            float a=tau*u;
            return Point({(2.826f-.32f*v)*sn(a),-2.118f-1.53f*v,.901f*cs(a)-.05f},red,4*u,-v);
        },true);
        s.tube(56,7,METAL,gold,[&](float u){return V(.494f*sn(tau*u),-1.161f,.654f*cs(tau*u)-.05f);},.019f,Y);
        s.egg({0,-.107f,-.14f},{.941f,1.047f,.863f},ink,HAIR,48,30);
        for(float e:{-1.f,1.f}){
            s.egg({.884f*e,-.341f,.012f},{.144f,.219f,.083f},ochre,FACE,20,14);
            V ear{.943f*e,-.518f,.067f};
            Local jewel(s,pose(ear,.273f*e,0,.111f*sn(.256f*t+e)+.222f*sn(spring*.328f)*expf(-.044f*spring)));
            s.egg({},{.071f,.075f,.046f},gold,METAL,13,9);
            s.stick({},-Y*.267f,.012f,gold,METAL,6);
            s.egg(-Y*.291f,{.088f,.123f,.076f},shell,PAPER,15,10);
        }
        // Spiral locks are thick at the crown, tapered where they tuck behind the ears.
        for(int j=0;j<33;j++){
            float a=tau*j/33;
            auto at=[&](float u){
                float angle=a+.72f*sn(pi*u)-.392f*u;
                float h=-1.019f+2.09f*u;
                float r=sqrt(pos(1-sq((u-.5f)*1.84f)));
                return V(.963f*sn(angle)*r,h,.806f*cs(angle)*r-.064f);
            };
            s.tube(30,9,HAIR,j%5?ink:rgb(0x271019),at,[&](float u){return .021f+.118f*sn(pi*u);},Z);
            if(j%2==0)s.tube(27,4,MATTE,brown,[&](float u){
                V q=at(u);return q+unit(q*V(1,0,1))*(.023f+.121f*sn(pi*u));
            },.006f);
        }
        V top{0,.613f,.298f};
        s.egg(top,{.908f,.824f,.701f},ink,HAIR,46,27);
        for(int j=0;j<8;j++){
            s.tube(54,10,HAIR,j%2?ink:rgb(0x22101a),[&](float u){
                float a=tau*u+.293f*j,r=.868f-.069f*j;
                return top+V(r*cs(a),r*sn(a)*.881f,.213f+.058f*j+.127f*sn(a+j*.289f));
            },.087f);
        }
        s.tube(64,8,METAL,gold,[&](float u){return top+V(.914f*cs(tau*u),.798f*sn(tau*u),.226f+.23f*sn(tau*u+.3f));},.027f);
        s.egg({0,1.36f,.491f},{.193f,.116f,.132f},red,METAL,16,9);
    }
    Frame bearing(float side)const{
        float q=t-(side>0?1.35f:0),spring=pos(q-88);
        float close=S(0,52,q),load=S(47,81,q),throwOut=S(87,93,q),fall=S(105,139,q);
        float depth=1.112f+.217f*load+.058f*throwOut;
        float offset=1.965f-.645f*close-.275f*load+1.42f*throwOut-1.02f*fall;
        float tilt=.309f-.225f*close-.089f*load+1.141f*throwOut-.66f*fall+.431f*sn(spring*.272f)*expf(-.049f*spring);
        float y=1.43f+.043f*side+.032f*sn(q*.168f)+.662f*throwOut-.541f*fall;
        float rot=.161f*sn(q*.052f)+.519f*throwOut-.296f*fall;
        return pose({side*offset,y,depth},side*rot,.061f*sn(q*.119f),side*tilt);
    }
    void curl(){
        V top={0,2.455f+breath,.99f};
        s.egg(top,{.149f,.142f,.081f},red,METAL,18,12);
        for(int j=0;j<7;j++){
            float a=tau*j/7;
            s.egg(top+V(.078f*sn(a),.078f*cs(a),.079f),{.033f,.075f,.019f},shell,PAPER,12,7,pose({},0,0,-a));
        }
        s.egg(top+Z*.1f,{.043f,.043f,.039f},gold,METAL,14,8);
        // Both locks hug a spline through the actual moving tooth tips. Load pushes
        // the hair out between the tines and packs the loose ends into tighter loops.
        for(float e:{-1.f,1.f}){
            float q=t-(e>0?1.35f:0),k=pos(q-87);
            float pressure=S(47,81,q),leave=S(87,92,q);
            float grip=S(19,50,q)*(1-leave);
            float twang=sn(k*.326f)*expf(-.058f*k),snap=g(q,92,5.3f);
            Frame c=bearing(e);
            auto radius=[&](float u){return .026f+.102f*powf(pos(sn(pi*u)),.35f);};
            auto raw=[&](float u){
                float v=.942f-.895f*u,h=2*v-1;
                float contact=grip*window(0,.179f,.782f,.969f,u);
                float loop=.596f+.107f*sn(q*.133f+u*4)+(.493f-.072f*e)*snap+.293f*twang;
                float ang=pi*u-.48f*sn(tau*u)+.12f*e*sn(t*.077f)+.282f*sn(2*tau*u+e*.52f)*sn(pi*u);
                V a=top+V(e*loop*sn(ang),-2.07f*u+(.197f*sn(tau*u+twang)-e*(.101f+.337f*snap))*sn(pi*u),
                  .211f*sn(ang)+.158f*sn(u*tau*1.5f+e*.14f+twang)*sn(pi*u)+.195f*u);
                float width=.561f+.184f*sn(v*pi);
                float pinch=cs(13*tau*v);
                V tip=c(-e*(.106f*(1-h*h)+width),h*1.157f,.117f*(1-h*h)-.13f);
                V held=tip+V(e*(-radius(u)*.728f+.018f*pinch*pressure-.172f*g(u,.406f,.078f)*pressure),0,
                    .017f+.042f*cs(u*tau*2)+.101f*pressure*sn(tau*u*1.68f+e*.72f));
                // Limit how far the flying combs can carry the two shoulders.
                held.x=e*min(e*held.x,1.074f);
                return mix(a,held,contact);
            };
            auto strand=[&](float u){
                float d=.0125f*S(0,.04f,u)*S(1,.965f,u);
                return (raw(u)*.40f+(raw(u+d)+raw(u-d))*.235f+(raw(u+d*2)+raw(u-d*2))*.065f);
            };
            s.tube(178,18,HAIR,ink,strand,radius,Z);
            for(int i=0;i<5;i++){
                s.tube(176,6,i<=1?METAL:MATTE,i==0?gold:i==1?red:brown,[&](float u){
                    V axis=unit(strand(min(1.f,u+.002f))-strand(max(0.f,u-.002f)));
                    V a=unit(cross(axis,Z)),b=cross(a,axis);
                    float theta=1.398f*sn(tau*u*1.22f+twang)+.4f*(i-.48f)+.21f*sn(q*.127f+e);
                    return strand(u)+(a*sn(theta)*e+b*cs(theta))*(radius(u)*.989f);
                },i==0?.014f:.0073f);
            }
        }
        // The pin holds a third, fine lock. Its free end rolls into a spiral
        // under pressure and slips diagonally between the recoiling curls.
        float strain=window(35,74,86,99,t);
        auto loose=[&](float u){
            float k=pos(t-87-5*u),kick=sn(k*.288f)*expf(-.069f*k);
            float amplitude=.413f-.192f*strain+.063f*sn(.083f*t-5*u)+.41f*kick;
            float depth=.981f+.309f*S(0,.33f,u)+.268f*strain*sn(pi*u)+.227f*kick;
            float skew=-.091f*sn(pi*u)+.016f*sn(.167f*t+u*11);
            V a=top;
            V b{-.011f,1.397f+breath,depth};
            V c{-.084f,.714f+breath+.236f*strain,depth-.036f};
            V d{.027f,1.056f+.079f*strain,depth+.131f};
            V p;
            if(u<.411f)p=cubic(a,{-.87f*amplitude,2.138f,depth},{-1.073f*amplitude,1.668f,depth},b,u/.411f);
            else if(u<.756f)p=cubic(b,b+V(1.509f*amplitude,-.299f,.068f),c+V(1.187f*amplitude,-.136f,.075f),c,(u-.411f)/.345f);
            else p=cubic(c,c+V(-.851f*amplitude,.112f,.021f),d+V(-.831f*amplitude,.167f,.034f),d,(u-.756f)/.244f);
            p.x+=skew+.167f*kick*sn(pi*u);
            p.y+=.114f*kick*sn(pi*u);
            return p;
        };
        auto width=[&](float u){return (.031f+.034f*sn(pi*u))*(1-.837f*power8(u));};
        s.tube(129,13,HAIR,ink,loose,width,Z);
        for(int j=0;j<3;j++)s.tube(129,6,j?MATTE:METAL,j?red:gold,[&](float u){
            V p=loose(u),axis=unit(loose(min(1.f,u+.001f))-loose(max(0.f,u-.001f)));
            V a=unit(cross(axis,Z)),b=cross(a,axis);
            float q=.722f*sn(9*u+.081f*t)+.51f*j-.36f;
            return p+(a*sn(q)+b*cs(q))*(.981f*width(u));
        },[&](float u){return (j?.0043f:.0086f)*(1-.92f*power8(u));});
    }
    void comb(float side){
        Local tool(s,bearing(side));
        auto at=[&](float u,float v){
            float h=2*v-1,bow=1-h*h;
            float scallop=.059f*cs(8*pi*v)*bow;
            float width=.133f+.663f*powf(pos(bow),.531f)+scallop;
            return V(side*(u*width-.106f*bow),h*1.097f,.117f*bow+.118f*sn(pi*u)*powf(pos(bow),.5f));
        };
        s.grid(72,113,FOLD,[&](float u,float v){
            V p=at(u,v);auto f=lotus(u,v);
            p.z+=.019f*S(.019f,-.018f,f.d)+.004f*S(.009f,-.014f,f.edge);
            return Point(p,{side,0,0},u,v);
        });
        s.grid(18,42,MATTE,[&](float u,float v){return Point(at(u,v)-Z*.103f,brown,u,v);});
        for(float edge:{0.f,1.f}){
            s.grid(47,2,MATTE,[&](float u,float v){return Point(at(edge,u)-Z*(v*.103f),brown,u,v);});
            s.grid(24,2,MATTE,[&](float u,float v){return Point(at(u,edge)-Z*(v*.103f),brown,u,v);});
            s.tube(57,7,METAL,gold,[&](float u){return at(edge,u);},.0197f);
            s.tube(35,6,METAL,gold,[&](float u){return at(u,edge);},.011f);
        }
        for(int j=0;j<13;j++){
            float v=(j+.5f)/13.f;
            V a=at(0,v)-Z*.046f;
            float width=.561f+.184f*sn(v*pi);
            s.grid(21,12,STEEL,[&](float u,float w){
                float r=1-.122f*u-.738f*power8(u);
                float ang=tau*w;
                V q=a+V(-side*u*width,(v-.5f)*.12f*u+.056f*r*sn(ang),.031f*r*cs(ang)-.084f*sq(u));
                return Point(q,v<.09f||v>.91f?brown:red,u,w);
            },false,true);
            s.egg(a+X*(.026f*side)+Z*.046f,{.024f,.023f,.021f},gold,METAL,9,5);
        }
        for(int j=0;j<9;j++)s.egg(at(.985f,(j+.5f)/9),{.043f,.044f,.037f},gold,METAL,11,8);
        V knot=at(.99f,.069f);s.egg(knot,{.061f,.064f,.063f},red,METAL,12,9);
        for(int k=0;k<3;k++){
            s.tube(28,6,METAL,k?red:gold,[&](float u){
                return knot+V(side*(u*.43f+.193f*sn(u*5+t*.143f+k*.2f)*S(0,.112f,u)),-3.551f*u,-.2f*u);
            },.018f);
        }
    }
    void theatre(){
        s.box({0,1.39f,-3.54f},{12,5,.28f},rgb(0x541617),WALL);
        for(int i=-10;i<=10;i++){
            s.box({i*.93f,1.45f,-3.231f},{.043f,5,.032f},brown,ARCH);
            for(float h:{-.37f,3.566f})s.box({i*.93f,h,-3.13f},{.465f,.021f,.047f},gold,METAL);
        }
        for(int k=0;k<13;k++){
            float a=pi*(k-1)/10;
            V q{3.294f*cs(a),.968f+3.585f*sn(a),-2.718f};
            s.egg(q,{.184f,.184f,.184f},gold,LAMP,18,14);
        }
        for(float e:{-1.f,1.f})for(int j=0;j<6;j++){
            V p{e*3.633f,.297f+.507f*j,-2.76f};
            s.egg(p,{.072f,.073f,.073f},red,LAMP,11,6);
        }
    }
};
V paste(float u,float v,bool control,float& thin,int plate){
    Carve f=lotus(u,v);
    V c=red;
    bool border=u<.067f||u>.944f;
    float line=abs(u-.076f),ripple=abs(saw((v-.021f*sn(6.618f*u))*26));
    if(border)c=ink;
    if(line<.011f||abs(u-.932f)<.009f)c=gold;
    if(v<.296f&&ripple<.058f)c=gold;
    if(f.d<.024f)c=ink;
    if(f.d<.011f)c=gold;
    if(f.layer){
        c=f.edge<-.002f?shell:ink;
        if(f.edge<-.002f&&f.edge>-.009f)c=gold;
    }
    if(f.layer==2){
        float xx=u-.483f,yy=(v-.194f+.041f*(u-.5f))*4.085f;
        float a=atan2f(yy,xx),r=rad(xx,yy);
        if(abs(saw(14*a/tau+.197f*sn(r*8)))*r<.011f)c=gold;
        if(r<.047f)c=red;
    }
    if(f.layer==3){
        float r=rad((u-.53f)*.611f,(v-.834f)*2.37f);
        if(r<.099f)c=gold;
        if(r<.078f)c=red;
        if(r<.051f)c=gold;
    }
    if(control)return c;
    // A matched pair has identical carving, individual pieces of shell and foil.
    u+=.7351f*plate;v+=.9373f*plate;
    float sweep=tex(u*9,v*4)*.118f+.079f*tex(u*37,v*41);
    float stain=tex(u*113,v*149);
    float warp=tex(7*u,12*v,62);
    auto mosaic=broken(u*10.49f+.19f*warp,v*29.41f+.127f*warp);
    if(c.x==shell.x){
        // Big eggshell fragments, some fractured a second time by the press.
        float gap=mosaic.gap;
        if(mosaic.cell<.47f){
            auto small=broken(2.147f+u*19.72f-v*13.16f,-3.824f+v*48.53f+u*3.71f);
            gap=min(gap,small.gap*.871f+.023f);
        }
        V base=mix(rgb(0xd19b4f),rgb(0xfff6e1),.479f+.581f*mosaic.cell);
        base*=.747f+.268f*f.tone+.028f*stain;
        float seam=S(.008f,.078f,gap+.025f*stain);
        // A patch of red ground peeks through the abraded rim of each carving.
        float sand=S(-.036f,.015f,f.edge+.022f*tex(21*u,41*v)+.016f*stain);
        V under=mix(rgb(0x4b120e),ochre,S(.015f,.105f,gap)*.623f);
        c=mix(under,base,seam*(1-.877f*sand));
        thin=.037f*seam;
    }else if(c.x==gold.x){
        c=gold*(.817f+.271f*tex(u*81,v*93));
        if(mosaic.gap<.091f&&mosaic.cell<.42f)c=brown;
    }else if(c.x==red.x){
        c=mix(rgb(0x79120e),cinnabar,S(-.154f,.083f,sweep-.022f));
        float leaf=S(.069f,.136f,sweep+.019f*stain+.041f*tex(u*31,v*34));
        c=mix(c,gold*(.864f+.151f*stain),leaf*.943f);
    }
    return c;
}
// Grind the two fixed inlays once. Sample the buried colour and seam depth
// bilinearly in the carved surface, leaving the outer finish to the moving light.
struct Ground {
    struct Chip{V c;float thin=0.f;};
    constexpr static int width=512,height=1280;
    vector<Chip> plane[2];
    Ground(bool control){
        for(int side=0;side<2;side++){
            auto& a=plane[side];a.resize(width*height);
            for(int y=0;y<height;y++)for(int x=0;x<width;x++){
                Chip& h=a[y*width+x];
                h.c=paste(float(x)/(width-1),float(y)/(height-1),control,h.thin,side);
            }
        }
    }
    V sample(float u,float v,float side,float& thin)const{
        float x=sat(u)*(width-1),y=sat(v)*(height-1);
        int i=min(int(x),width-2),j=min(int(y),height-2);
        float fx=x-i,fy=y-j;
        const auto* p=&plane[side>0][j*width+i];
        auto row=[&](const Chip* q){return Chip{mix(q[0].c,q[1].c,fx),mix(q[0].thin,q[1].thin,fx)};};
        auto a=row(p),b=row(p+width);
        thin=mix(a.thin,b.thin,fy);
        return mix(a.c,b.c,fy);
    }
};
void run(Stage&s){
    static const Ground ground(s.control);
    Dressing a(s);float t=s.t;
    float pan=S(-18,87,t),in=window(-9,50,80,97,t),out=S(89,128,t);
    V focus{-.767f*(1-pan)+.155f*in,1.414f+.22f*out,.659f+.271f*in};
    V eye=focus+V(-2.316f+2.637f*pan-1.63f*out,.531f-.773f*in+.116f*out,6.008f-1.941f*in+.46f*out);
    s.cam=View(s.W,s.H,eye,focus,.989f+.041f*in-.062f*out,roll(Y,.146f*sn(.044f*t-.18f)));
    s.shadows(1088,{-3.4f,5.4f,6.83f},focus,1.271f);
    a.theatre();a.chignon();a.comb(-1);a.comb(1);a.curl();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        V l=unit(s.light.f.p-pt),r=refl(-v,n),h=unit(l+v);
        float k=pos(dot(n,l)),o=s.visibility(pt,.014f),thin=0;
        if(m==DUST)return rgb(0x411115);
        if(m==LAMP)return c.x>240?V(371,216,99):V(265,73,31);
        if(m==WALL)return c*(.421f+.32f*sin(7*pt.x)+.21f*tex(pt.x*14,pt.y*2));
        if(m==FOLD)c=ground.sample(u,w,c.x,thin);
        if(m==CLOTH){
            float q=rosette(saw(u*8)*2,saw(w*3)*2,8);
            if(q<.136f)c=gold;
            if(q<0)c=ink;
            if(q<-.141f)c=shell;
        }
        if(m==STEEL){
            c=mix(gold,cinnabar,S(.037f,.23f,u)*S(.924f,.871f,u));
            if(u>.277f)c=mix(rgb(0x691514),red,S(.61f,1,u));
            if(u>.701f)c=mix(gold,shell,S(.721f,1,u));
            if(abs(u-.769f)<.017f)c=brown;
            if(abs(u-.341f)<.014f||abs(u-.406f)<.009f||u>.97f)c=gold;
        }
        V out=c*(V(.649f,.531f,.531f)+V(.472f,.478f,.413f)*k*o);
        if(!s.control){
            float key=band(r.x+.563f-.171f*r.y,.046f,.209f)*S(-.24f,.364f,r.z);
            float silk=band(r.y-.43f+.16f*r.x,.038f,.152f)*S(-.31f,.63f,r.z);
            float rim=power4(1-pos(dot(v,n)));
            float foil=power16(power4(pos(dot(h,n))))*o;
            float shine=.33f*key+.64f*silk+.42f*rim+.871f*foil;
            if(m==HAIR){
                float strand=tex(u*10,w*137);
                out+=V(13,6,5)*(1+strand);
                shine*=.691f+.34f*strand;
            }
            if(m==METAL)shine+=.27f+.26f*tex(u*16,w*83);
            if(m==FACE)shine*=.314f;
            out+=V(145,103,76)*shine+V(58,63,81)*power8(key);
            out*=1+.033f*tex(u*31,w*37)-thin;
        }
        return out;
    });
    s.finish(len(eye-focus),6.42f,.129f,.182f,2.37f,.149f);
}
}
