#pragma once
#include "loom.hpp"
namespace capiz {
constexpr V wood=rgb(0x784330),ebony=rgb(0x22141a),skin=rgb(0xc8764d),rose=rgb(0xdf6845),plum=rgb(0x301728),ecru=rgb(0xffdfab),gold=rgb(0xf99f2a),down=rgb(0xfddd50),sky=rgb(0x22435c);
// Cut square from a thin valve at a different angle and distance from
// the umbo each time. The shell keeps its radial rays and growth checks as
// the panel travels. An old, clouded valve scatters more of the cool sky.
struct Valve{
    float age,spin,ca,sa,offset,origin,aspect,pitch,phase,fog,clear,wash,warp,hue;
    void cut(int id){
        age=noise(id,17);
        spin=pi*randpm(id,5);
        ca=cs(spin);sa=sn(spin);
        offset=randpm(id,7)*.431f;
        origin=.416f+1.589f*noise(id,2);
        aspect=.719f+.469f*noise(id,8);
        pitch=9.671f+14.391f*age+7.219f*noise(id,3);
        phase=noise(id,21);
        clear=randpm(id,24);
        wash=randpm(id,26);
        warp=randpm(id,9);
        fog=randpm(id,18);
        hue=randpm(id,31);
    }
    V coordinates(float u,float v)const{
        float x=u-.5f,y=v-.5f;
        return {(ca*x-sa*y-offset)*aspect,sa*x+ca*y+origin};
    }
};
struct Night {
    Stage&s;float t,move,step,slide,peek,lean,kiss,run;
    V bulb{1.536f,.524f,-2.61f};
    std::array<Valve,244> shells;
    Night(Stage&s):s(s),t(s.t){
        for(int k=0;k<244;k++)shells[k].cut(k-22);
        step=S(-7,52,t);slide=S(53,94,t);move=2.892f*slide+.064f*g(t,94,2.8f);
        peek=S(31,69,t);lean=S(80,119,t);kiss=window(114,126,130,142,t);run=S(78,119,t);
    }
    void frame(int panel){
        float z=panel==0?.771f:.602f,x0=panel==0?move:3.48f*panel;
        Local f(s,pose({x0,.366f,z}));
        float d=.571f;
        for(int j=0;j<6;j++)for(int i=0;i<6;i++){
            int code=panel*43+j*6+i+77;
            float x=(i-3)*d,y=j*d;
            float a=.012f+.011f*noise(code);
            const Valve& shell=shells[code+22];
            s.grid(16,16,GAUZE,[&](float u,float v){
                V radial=shell.coordinates(u,v);
                float h=s.control?0:sn(pi*u)*sn(pi*v)*(
                  a*shell.warp+.0036f*sn(len(radial)*28+tau*shell.phase)+.0031f*tex(u*5,v*4,code));
                V p{x+u*d,y+v*d,h};
                return Point(p,ecru,u+2*code,v);
            });
            if(i==0||i==5)s.egg({x+.286f,y+.286f,-.052f},{.013f,.012f,.009f},gold,WALL,8,5);
        }
        for(int i=0;i<7;i++){
            float wide=i==0||i==6?.052f:.0185f;
            s.box({(i-3)*d,3*d,0},{wide,3*d+.04f,.041f},i%3?wood:ebony,WALL);
            s.box({0,i*d,.008f},{3*d+.018f,wide,.039f},i%3?wood:ebony,WALL);
            if(i==0||i==6)s.box({(i-3)*d,3*d,.048f},{.021f,3*d,.014f},wood,WALL);
        }
        for(int i=0;i<=6;i+=3)for(int j=0;j<=6;j+=3)s.egg({(i-3)*d,j*d,.059f},{.032f,.032f,.019f},gold,WALL,10,6);
        if(panel==0){
            s.box({-1.704f,.726f,.059f},{.067f,.253f,.029f},gold,WALL);
            s.stick({-1.704f,.571f,.139f},{-1.704f,.879f,.139f},.037f,wood,WALL,12);
            for(float y:{.571f,.879f})s.stick({-1.704f,y,.06f},{-1.704f,y,.14f},.031f,gold,WALL,10);
        }
    }
    void veranda(){
        for(int i=-2;i<=2;i++)frame(i);
        s.box({0,.174f,-.857f},{11,.151f,1.841f},wood,WOOD);
        s.box({0,.332f,.801f},{11,.014f,.128f},gold,WOOD);
        s.box({0,3.89f,.65f},{11,.128f,.208f},wood,WOOD);
        s.box({0,2.741f,-4.914f},{13,3,.165f},sky,ARCH);
        for(int i=-10;i<=10;i++){
            s.box({.919f*i,2.46f,-4.611f},{.038f,3,.053f},ebony,ARCH);
            V light{.502f*i,.75f+2.92f*noise(i,71),-4.668f};
            float r=.02f+.083f*noise(i,14);
            s.egg(light,{r,r,.011f},i%2?gold:rose,FLAME,13,6);
        }
        for(int i=0;i<14;i++){
            V p{2.476f,.37f,-1.63f};
            V d{1.71f*sn(2.4f*i),1.46f+noise(i,12),1.18f*cs(2.4f*i)};
            s.grid(22,6,ARCH,[&](float u,float v){
                return Point(p+d*u+V(.236f*(v-.5f)*sn(pi*u),.758f*sn(pi*u),.171f*abs(.5f-v)),rgb(0x186344),u,v);
            });
        }
        s.egg(bulb-Y*.145f,{.21f,.089f,.217f},wood,WALL,26,15);
        s.stick(bulb-Y*.092f,bulb,.102f,gold,WALL,20);
        s.egg(bulb+Y*.077f,{.126f,.185f,.123f},gold,FLAME,22,16);
        s.tube(39,7,WALL,wood,[&](float u){return bulb+Y*.131f+V(.221f*sn(tau*u),.262f*cs(tau*u));},.016f);
    }
    void chicken(){
        float phase=.338f*t,scare=window(36,48,59,72,t),hop=sn(pi*run);
        V p{.625f+.594f*step-.705f*run-.018f*kiss,.692f+.012f*sn(2*phase)+.023f*hop,-1.363f+2.014f*run};
        Local body(s,pose(p,.052f-.047f*step+.246f*run,.037f*sn(phase),.026f*sn(phase*2)));
        for(float side:{-1.f,1.f}){
            float stride=side*sn(phase);
            V hip{.032f,-.166f,.103f*side};
            V toe{.017f,-.351f-.012f*sn(2*phase)-.023f*hop+.022f*run+.067f*pos(stride)*(1-run),.117f*side+.102f*side*cs(phase)*(.19f+.72f*hop)*(1-run)};
            V knee=mix(hip,toe,.5f)+X*.054f;
            s.stick(hip,knee,.024f,gold,MATTE,8);s.stick(knee,toe,.021f,gold,MATTE,8);
            for(int j=-1;j<=1;j++)s.stick(toe,toe+V(-.128f,.005f,j*.056f),.017f,gold,MATTE,8);
            for(int j=-1;j<=1;j++)s.egg(toe+V(-.128f,.005f,j*.056f),{.017f,.017f,.017f},gold,MATTE,9,5);
        }
        s.egg({.074f,.018f,0},{.254f,.262f,.219f},down,HAIR,28,20);
        for(float e:{-1.f,1.f}){
            float flap=.18f+.192f*sn(phase)+scare*(.911f+.27f*sn(.654f*t))+.483f*hop;
            Local wing(s,pose({.021f,.061f,e*.162f},-.817f*e*flap,e*flap,flap*.78f));
            for(int k=0;k<3;k++)s.egg({.101f+.019f*k,-.034f*k,.056f*e},{.191f,.075f,.046f},mix(gold,down,.741f),HAIR,18,10,pose({},0,0,.144f-.138f*k));
        }
        for(int k=-1;k<2;k++)s.egg({.292f,.138f,.046f*k},{.132f,.066f,.042f},gold,HAIR,16,9,pose({},0,0,.74f+k*.217f));
        V pivot{-.094f-.021f*kiss,.223f+.046f*scare+.016f*sn(.274f*t),.012f};
        Local face(s,pose(pivot,.146f*sn(t*.094f),0,-.11f*sn(t*.133f)-.266f*scare+.31f*g(t,113,4)));
        s.egg({},{.246f,.229f,.218f},down,HAIR,35,24);
        float blink=1-.94f*max(g(t,95,1.54f),g(t,126,2.64f));
        for(float e:{-1.f,1.f}){
            V eye{-.122f,.041f,.181f*e};
            s.egg(eye,{.049f,.064f*blink,.035f},ebony,EYE,18,10,pose({},-.472f*e));
            if(e>0)s.egg(eye+V(-.019f,.023f*blink,.029f*e),{.013f,.016f*blink,.013f},ecru,GLINT,9,6);
            s.egg({-.137f,-.038f,.167f*e},{.044f,.024f,.024f},rose,FACE,13,7);
        }
        for(int k=0;k<3;k++){
            Local tuft(s,pose({.038f*k,.187f-.013f*k,0},0,0,-.45f-.215f*k));
            s.tube(11,8,HAIR,down,[&](float u){return V(.057f*u*u,(.161f-.008f*k)*u,.021f*sn(pi*u));},[&](float u){return .037f*sn(u*pi);});
        }
        for(float e:{-1.f,1.f}){
            float open=g(t,45,7)+g(t,137,4);
            V b{-.203f,-.001f,.003f};
            s.grid(11,15,MATTE,[&](float u,float v){
                float w=1-u;
                return Point(b+V(-.137f*u,e*(.041f*w*abs(sn(tau*v))+.049f*open*u),w*.071f*cs(tau*v)),rgb(0xfb7413),u,v);
            },false,true);
        }
    }
    void girl(){
        float blink=1-.976f*max({g(t,58,2.3f),g(t,98,1.8f),g(t,126,3.f)});
        float start=S(74,105,t);
        V center{-4.109f+2.696f*peek+.672f*lean,1.476f-.398f*lean,1.439f-.825f*lean};
        Frame angle=pose({},-.274f-.061f*sn(.14f*t),-.033f,-.141f+.093f*kiss);
        V contact=angle.dir(V(.606f,-.048f,.001f));
        float phase=.338f*t;
        Frame chicken=pose({.625f+.594f*step-.705f*run-.018f*kiss,.692f+.012f*sn(2*phase)+.023f*sn(pi*run),-1.363f+2.014f*run},.052f-.047f*step+.246f*run,.037f*sn(phase),.026f*sn(phase*2));
        Frame beak=chicken.child(pose({-.094f-.021f*kiss,.223f+.016f*sn(.274f*t),.012f},.146f*sn(.094f*t),0,-.11f*sn(.133f*t)+.31f*g(t,113,4)));
        center=mix(center,beak(-.34f,0,0)-contact,kiss);
        V grip=V(-1.706f+move,1.089f,.932f);
        V shoulder=center+V(-.331f,-.686f,.261f+.551f*lean);
        Local person(s,pose({}));
        s.egg(shoulder-Y*.371f,{.568f,.871f,.387f},sky,CLOTH,29,18);
        s.tube(16,23,FACE,skin*.832f,[&](float u){return quadbez(center-Y*.16f,center+V(-.09f,-.348f,.146f),shoulder-Y*.023f,u);},[&](float u){return .216f+.052f*sq(2*u-1);});
        V wrist=mix(center+V(.276f,-.654f,.449f+.162f*lean),grip+V(-.097f,-.048f,.016f),window(18,47,66,84,t));
        V elbow=mix(shoulder,wrist,.533f)+V(0,-.324f,.181f);
        s.tube(24,17,CLOTH,sky,[&](float u){return quadbez(shoulder,elbow,wrist,u);},[&](float u){return .168f-.066f*u;});
        s.egg(wrist,{.157f,.14f,.091f},skin,FACE,18,12);
        for(int k=0;k<4;k++){
            V a=wrist+V(.047f,.08f-.043f*k,.036f);
            s.tube(9,8,FACE,skin,[&](float u){return quadbez(a,a+V(.185f,.043f,.023f),a+V(.172f,-.012f,-.06f),u);},
              [&](float u){return .025f*(1-.377f*u);});
        }
        s.egg(wrist+V(.087f,-.052f,.057f),{.094f,.041f,.054f},skin,FACE,13,9,pose({},0,0,.441f));
        angle.p=center; Local skull(s,angle);
        // Combined cheek, socket, chin and nasal bridge in the silhouette of a turned face.
        auto facePoint=[&](float a,float y){
            float r=sqrt(pos(1-y*y)),front=cs(a),d=sn(a)*r;
            float wing=g(d,0,.173f);
            float nose=.089f*wing*g(y,-.082f,.16f)*pos(front);
            float x=.515f*front*r*(.99f+.053f*g(y,-.37f,.25f))+nose;
            x+=pos(front)*(.031f*g(y,-.43f,.077f)-.019f*g(y,.077f,.144f));
            return V(x,y*.582f,d*.461f);
        };
        s.grid(68,57,FACE,[&](float u,float v){
            float a=u*tau,y=sn(pi*(v-.5f));
            V q=facePoint(a,y);
            V col=mix(skin,rose,g(q.y,-.129f,.091f)*g(abs(q.z),.301f,.113f)*.76f*pos(cs(a)));
            return Point(q,col,u,v);
        },true);
        for(float e:{-1.f,1.f}){
            V q=facePoint(.633f*e,.067f)-X*.016f;
            Frame axis=pose({},.934f*e);
            s.egg(q,{.055f,.078f*blink,.093f},ecru,EYE,24,14,pose({},-.595f*e));
            V iris=q+V(.043f,.001f,.009f*e);
            s.egg(iris,{.032f,.075f*blink,.058f},ebony,EYE,22,14,pose({},-.583f*e));
            if(e>0&&blink>.24f)s.egg(iris+V(.023f,.032f*blink,.032f*e),{.015f,.018f*blink,.018f},ecru,GLINT,10,7);
            s.tube(16,5,HAIR,ebony,[&](float u){
                float a=.43f+.38f*u;
                return facePoint(e*a,.061f+.155f*sn(pi*u)*blink)+V(.011f,.005f,.014f*e);
            },[&](float u){return .006f+.003f*sn(pi*u);});
            s.tube(14,6,HAIR,ebony,[&](float u){
                V p=facePoint(e*(.352f+.52f*u),.276f+.073f*sn(pi*u)+.041f*kiss);
                return p+X*.007f;
            },[&](float u){return .004f+.014f*sn(pi*u);});
            s.egg({-.054f,-.054f,.459f*e},{.103f,.129f,.067f},skin,FACE,19,14);
            s.egg({-.047f,-.13f,.513f*e},{.031f,.032f,.03f},gold,METAL,12,8);
        }
        s.tube(18,6,FACE,brown(),[&](float u){
            return X*.0009f+facePoint((u-.5f)*.431f,-.377f+.073f*sq((u-.5f)*2)*lean);
        },[&](float u){return .01f+.006f*sn(pi*u);});
        s.grid(40,29,HAIR,[&](float u,float v){
            float a=tau*u,h0=-.86f+1.25f*S(-.21f,.876f,cs(a));
            float h=mix(h0,1.f,v),k=sqrt(pos(1-h*h));
            return Point({-.071f+.632f*k*cs(a),.088f+.633f*h,.551f*k*sn(a)},ebony,u,v);
        },true);
        s.egg({-.446f,.289f,0},{.396f,.387f,.39f},ebony,HAIR,29,19);
        for(int k=-3;k<=3;k++){
            float z=k*.131f;
            s.tube(16,13,HAIR,ebony,[&](float u){
                return quadbez(V(-.167f,.675f,z*.262f),V(.681f,.612f,z),V(.451f-.218f*sq(k/3.f),.236f+.026f*sn(k*3.89f),z),u);
            },[&](float u){return .119f*powf(pos(sn(pi*u)),.44f);});
        }
        s.egg({-.197f,.346f,.45f},{.214f,.044f,.038f},rose,MATTE,19,11,pose({},0,0,.524f));
        V shellpin{-.242f,.316f,.493f};
        for(int k=0;k<5;k++){
            float a=k*tau/5;
            s.egg(shellpin+V(.055f*cs(a),.055f*sn(a),0),{.055f,.028f,.012f},ecru,MATTE,12,7,pose({},0,0,a));}
        s.egg(shellpin+Z*.016f,{.032f,.032f,.014f},gold,METAL,12,7);
    }
    static V brown(){return rgb(0x671b17);}
    V shell(Surface p,V behind){
        auto [pt,n,c,v,u,w,m]=p;
        int code=int(floorf((u+.007f)*.5f));u-=2*code;
        float r=rad(pt.x-bulb.x,pt.y-bulb.y),vignette=1/(1+.127f*r*r);
        float visibility=s.soft(pt,.022f,3.52f);
        float lit=.164f+.854f*visibility;
        float opacity=1;
        V tint{1,1,1};
        V reflection{};
        if(!s.control){
            const Valve& valve=shells[code+22];
            V q=valve.coordinates(u,w);
            float x=q.x,y=q.y,d=rad(x,y);
            float angle=atan2f(x,y);
            float dust=tex(u*51,w*57,code);
            float chalk=tex(u*4.197f,w*4.933f,code+9);
            float layer=tex(u*9.63f,w*8.43f,code+14);
            float ray=tex(angle*124+.229f*layer,5.6f*d,code+5);
            float banding=tex(4.3f*angle+layer*.131f,6.711f*d+.37f*chalk,code+5);
            float offset=.021f*chalk+.007f*layer+.0018f*ray+.009f*banding;
            float r=d+offset+.024f*sn(3.71f*angle+3*valve.phase);
            // Uneven families of close-spaced checks with long quiet intervals.
            float phase=r*valve.pitch+valve.phase+.378f*sn(8.93f*r+valve.phase*tau);
            float dense=tex(3.37f*angle,2.786f*r,code+2);
            float incised=band(saw(phase),.012f,.171f);
            float lip=band(saw(phase-.18f),.004f,.195f);
            float ridge=(lip-.811f*incised)*(.437f+.44f*dense+.16f*valve.age);
            float rest=band(saw(phase*.147f+.081f*layer),.014f,.069f);
            float lobe=tex(angle*2.8f,r*6.42f,code+39);
            float cloud=S(.19f,.713f,.62f*chalk+.341f*layer+.312f*dust+.135f*valve.fog);
            float crescent=S(.124f,.371f,banding+.217f*valve.wash)*S(.413f,.084f,abs(saw(3.76f*r+.397f*lobe)));
            float mica=S(.172f,.762f,layer+.329f*dust-.063f*valve.age);
            float growth=tex(angle*66,r*24,code+11);
            float edge=min(min(u,1-u),min(w,1-w));
            float whitening=S(.157f,.013f,edge)*pos(.273f+.34f*dust+.414f*lobe);
            float crystal=pos(.429f*ray+.469f*growth+.367f*dust-.32f);
            float transmission=.961f+.183f*valve.clear-.108f*(valve.age-.56f)
                +.083f*lobe+.082f*layer+.028f*ray+.034f*dust+.149f*ridge-.068f*rest-.102f*crescent+.068f*mica
                -.117f*cloud-.136f*whitening+.096f*crystal;
            opacity=clamp(transmission,.514f,1.33f);
            float sheen=sn(8.817f*d+14.35f*valve.hue+.693f*lobe+2.84f*dot(n,v));
            float hue=valve.hue+.37f*sheen;
            tint=V(1+.072f*valve.wash+.041f*hue,1+.043f*chalk-.033f*hue,
                    1-.157f*valve.wash+.12f*sheen-.061f*hue);
            float reflected=.129f+.483f*cloud+.193f*whitening+.364f*crystal+.081f*valve.age+.022f*ray+.341f*crescent+.076f*mica;
            float glance=band(refl(-v,n).x+.204f*valve.warp-.074f,.036f,.417f);
            reflection=(V(61,66,84)+V(16,-3,-24)*sheen)*reflected*(.53f+glance*.628f);
        }
        float near=pt.z>.702f;
        bool both=near&&pt.x>1.731f;
        V warm=V(294,184,76)*vignette*lit;
        V sky=V(31,54,77)*(.44f+.31f*pt.y);
        V out=(warm+sky)*tint*opacity+reflection*(.412f+.588f*lit);
        if(both)out=mix(out,behind,.47f)*V(.811f,.725f,.693f)*opacity;
        return out;
    }
};
void run(Stage&s){
    Night a(s);float t=s.t;
    float scan=S(0,83,t),near=S(71,139,t);
    V target{-.675f+1.114f*scan-.429f*near,1.986f-.717f*scan-.285f*near,.662f};
    V eye=target+V(-1.042f+2.471f*scan-2.156f*near,.063f+.483f*scan-.317f*near,5.281f-1.038f*scan-1.839f*near);
    s.cam=View(s.W,s.H,eye,target,.909f+.123f*near,roll(Y,-.021f+.051f*scan));
    s.shadows(1120,a.bulb,{.19f,.891f,.27f},.443f);
    a.veranda();a.chicken();a.girl();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        V l=unit(a.bulb-pt),k=unit(V(.51f,.764f,.431f));
        float d=pos(dot(n,l)),r=power4(1-pos(dot(n,v)));
        if(m==DUST)return V(18,24,33);
        if(m==GLINT||m==FLAME)return c+V(164,96,44);
        if(m==ARCH)return c*.473f;
        if(m==WALL||m==WOOD){
            float grain=tex(pt.x*27,pt.y*5)+tex(pt.x*5,pt.y*71);
            V out=c*V(.421f,.46f,.537f)+V(16,10,7)*grain;
            out+=c*V(.44f,.23f,.107f)*(pos(n.y)+.118f);
            return out;
        }
        if(m==EYE)return c*.963f;
        if(m==HAIR)c+=V(12,9,8)*tex(u*188,w*55);
        if(m==CLOTH)c+=V(31,31,57)*band(saw(w*8),.011f,.097f);
        V out=c*(V(.533f,.497f,.573f)+V(.534f,.43f,.314f)*pos(dot(n,k))+V(.455f,.291f,.176f)*d);
        out+=V(184,99,31)*r*(.471f+.791f*d);
        return out;
    });
    s.layers([&](Surface p,V c){return a.shell(p,c);});
    s.finish(len(eye-target),7.95f,.138f,.149f,2.41f,.155f);
}
}
