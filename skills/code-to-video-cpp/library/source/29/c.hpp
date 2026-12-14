#pragma once
#include "figure.hpp"
namespace hush{
using namespace art;
enum {Flesh=1,Wig,Rim,Kohl,Sclera,Rouge,Ear,Band,Faience,Pendant,Pupil,Cuff,Knuckle,
      Disc,Braid,Manchette,Tunic,Cup,Kernels,Lotus,Arm,Door=60,Flute,Curtain,Guest,Reed,Stool,Edge};
const V ochre=rgb(0xd99c5d),skin=rgb(0xd48751),sand=rgb(0xe5bc82),limestone=rgb(0xf1d6a0),carmine=rgb(0xb24723),
        red=rgb(0x993626),turquoise=rgb(0x258583),blue=rgb(0x214464),hair=rgb(0x252833),kohl=rgb(0x211a1b),brass=rgb(0xf6b336),whitewash=rgb(0xffe9b6);
Frame enlarge(Frame a,float scale){
    a.x*=scale;a.y*=scale;a.z*=scale;
    return a;
}
float hinge(float t){return window(.027f,.266f,.432f,.677f,t);}
struct Audience {
    Stage &s;
    int id;
    bool main,bob;
    float t,turn,look,scold,rise,blink;
    V glaze,powder;
    Frame head;
    Audience(Stage &s,int i,float when):s(s),id(i),main(i==0),bob(i%3==1),t(s.t){
        float duration=main?.192f:.137f;
        turn=S(when,when+duration,t);
        look=S(when-.031f,when+duration*.63f,t);
        rise=main?S(.672f,.887f,t):0;
        scold=S(when+duration*.624f,when+duration+.052f,t);
        blink=g(t,when+duration*.46f,.016f)+g(t,.943f+id*.029f,.013f);
        float nod=.037f+.062f*scold-.104f*sn(pi*turn)+.017f*sn(t*9+id*2);
        float tilt=.037f*sn(t*8+id)+.021f*look;
        float ang=mix(1.532f,-1.514f,turn);
        head=pose({-.017f*scold,-.021f*sn(pi*turn)-.008f*rise,.043f},ang,nod,tilt);
        powder=id%2?skin:ochre;
        glaze=main?blue:id%3==1?hair:id%3==2?turquoise:blue;
    }
    V face(float a,float y,float add=0)const{
        float v=(y+.124f)/.258f;
        float w=knots(v,{.021f,.054f,.073f,.084f,.09f,.091f,.09f,.085f,.077f,.062f,.003f});
        float z=knots(v,{.031f,.068f,.086f,.099f,.103f,.113f,.116f,.111f,.103f,.086f,.002f});
        float d=knots(v,{.064f,.039f,.023f,.011f,.002f,-.008f,-.011f,-.015f,-.017f,-.021f,-.014f});
        float x=w*sn(a);
        float front=S(.12f,.76f,cs(a));
        float bridge=g(x,0,.013f)*(.031f*g(y,-.023f,.036f)+.014f*g(y,-.035f,.009f));
        float nose=g(abs(x),.016f,.009f)*g(y,-.038f,.008f)*.014f;
        float lips=(.008f+.009f*rise)*g(x,0,.021f)*(g(y,-.067f,.006f)+.72f*g(y,-.076f,.006f));
        float cheek=g(y,-.041f,.021f)*g(abs(x),.047f,.025f)*.005f;
        return V((w+add)*sn(a),y,(z+add)*cs(a)+d+front*(bridge+nose+lips+cheek));
    }
    void eyes(int k){
        float spread=abs(1-2*turn);
        float left=.228f+.204f*spread,right=.733f+.628f*spread;
        float open=(.0175f+.0006f*sn(pi*turn))*(1-.926f*blink);
        auto path=[&](float u,float f,float lift=.002f){
            float a=mix(left,right,u),y=.001f+.0074f*u;
            float h=sn(u*pi);
            return face(k*a,y+f*open*h,lift);
        };
        s.grid(main?34:12,main?14:5,Sclera,[&](float u,float v){
            return Point(path(u,mix(-.74f,1.f,v),.003f+.003f*sn(pi*v)*sn(pi*u)),whitewash,u,v);
        });
        // A circular pupil cut to the almond, following the moving skull.
        float iris=mix(.452f+.061f*k,.53f-.084f*k,look);
        s.grid(main?24:12,10,Pupil,[&](float u,float v){
            float p=iris+(u-.5f)*.29f;
            float h=sqrt(pos(1-sq(2*u-1)));
            float q=clamp(.087f+(2*v-1)*h*(1+.42f*blink),-.723f,.981f);
            return Point(path(p,q,.008f),kohl,u,v);
        });
        for(int j:{-1,1})cord(s,[&](float u){return path(u,j==1?1.f:-.74f,.009f);},.0016f,j==1?.0041f:.0022f,kohl,Kohl,main?26:12,6);
        cord(s,[&](float u){return face(k*(right+u*(.394f+.143f*spread)),.008f+.003f*sn(pi*u)+.003f*u,.008f);},.0041f,.0012f,kohl,Kohl,14,6);
        cord(s,[&](float u){return face(k*(left+.016f+u*(right-left+.427f)),.027f+.016f*sn(pi*u)+.006f*u-.008f*scold*(1-u),.006f);},.006f,.0016f,kohl,Kohl,19,6);
    }
    void portrait(){
        Local local(s,head);
        if(id==1||id==5||id==14||id==18||id==21){
            bool ibis=id==1||id==18;
            // Bird masks interrupt the cadence of the human profiles.
            V plumage=ibis?whitewash:blue;
            orb(s,{0,-.014f,0},{.107f,.136f,.128f},plumage,Wig,26);
            for(int side:{-1,1}){
                for(int j=0;j<6;j++){
                    float z=-.117f+j*.026f;
                    V tip={side*.099f,-.173f+.091f*sn(.41f*j),z-.086f};
                    V q={side*.083f,.032f,z};
                    cord(s,[&](float u){return mix(q,tip,u);},.022f,.006f,j%2?glaze:turquoise,Reed,8,7);
                }
                V p={.089f*side,.019f,.053f};
                orb(s,p,{.021f,.042f,.049f},brass,Band,20);
                orb(s,p+X*(side*.009f),{.017f,.027f,.032f},kohl,Kohl,18);
                orb(s,p+X*(side*.021f),{.009f,.015f,.017f},red,Disc,12);
                cord(s,[&](float u){return p+V(side*.014f,.017f-.107f*u,-.021f-.095f*sn(u*1.59f));},.013f,.0021f,kohl,Kohl,13);
            }
            V bill=ibis?kohl:brass;
            cord(s,[&](float u){return cubic(V(0,-.009f,.081f),V(0,-.023f,.144f),V(0,-.039f,ibis?.211f:.175f),V(0,ibis?-.157f:-.101f,ibis?.227f:.154f),u);},.046f,.003f,bill,Rim,19,13);
            orb(s,{0,.113f,-.008f},{.044f,.074f,.072f},red,Disc,19);
            return;
        }
        if(id==2||id==7||id==9||id==19||id==20){
            powder=id%2?hair:blue;
            glaze=hair;
            orb(s,{0,-.016f,0},{.094f,.125f,.108f},powder,Wig,26);
            for(int k:{-1,1}){
                V tip={k*.086f,.18f,-.041f};
                cylinder(s,{k*.057f,.055f,-.024f},tip,.053f,.004f,hair,Wig,13);
                cylinder(s,{k*.063f,.062f,.011f},tip,.023f,.002f,red,Ear,12);
                orb(s,{k*.071f,.011f,.066f},{.024f,.022f,.04f},brass,Band,16);
                orb(s,{k*.093f,.011f,.066f},{.005f,.022f,.009f},kohl,Kohl,11);
                orb(s,{k*.018f,-.047f,.091f},{.036f,.031f,.038f},ochre,Flesh,18);
                cord(s,[&](float u){return V(k*.089f,-.055f+.026f*cs(tau*u),-.019f+.022f*sn(tau*u));},.004f,.004f,brass,Rim,14);
            }
            orb(s,{0,-.032f,.125f},{.022f,.013f,.012f},red,Disc,14);
            return;
        }
        s.grid(main?78:32,main?54:24,Flesh,[&](float u,float v){
            return Point(face(u*tau,-.124f+.258f*v),powder,u,v);
        },true);
        for(int k:{-1,1}){
            eyes(k);
            orb(s,face(.107f*k,-.043f,.003f),{.006f,.0029f,.006f},red,Kohl,9);
            V p(.091f*k,-.022f,-.017f);
            orb(s,p,{.016f,.035f,.019f},powder,Ear,16);
            cord(s,[&](float u){
                float a=5.67f*u;
                return p+V(.015f*k,.022f*cs(a),.012f*sn(a));
            },.0036f,.0013f,skin*.81f,Ear,18,5);
            V b=p+V(.013f*k,-.034f,.006f);
            cord(s,[&](float u){return b+V(.005f*sn(tau*u)*k,.024f*cs(tau*u)-.016f,.019f*sn(tau*u));},.004f,.0047f,brass,Band,20,7);
            orb(s,b,{.009f,.01f,.011f},turquoise,Pendant,12);
        }
        for(int j:{-1,1}){
            s.grid(16,6,Rouge,[&](float u,float v){
                float a=(2*u-1)*(.368f-.056f*rise);
                float middle=-.071f+.002f*(1-scold)*sq(2*u-1);
                return Point(face(a,middle+j*v*.009f*sn(pi*u),.004f+.004f*sn(pi*v)),j>0?red:carmine,u,v);
            });
        }
        cord(s,[&](float u){return face((2*u-1)*(.371f-.056f*rise),-.071f,.006f);},.0017f,.0012f,kohl,Kohl);
        coiffure();
    }
    void coiffure(){
        float end=bob?-.087f:main?-.212f:-.156f;
        auto wig=[&](float a,float v,float gap=0.f){
            float high=.062f+.006f*cs(a);
            float lower=mix(high,end,S(1.37f,1.91f,abs(a)));
            float y=mix(.167f,lower,v);
            float r=sqrt(pos(1-sq(max(0.f,(y-.018f)/.149f))));
            float flute=1+.014f*cs(54*a+2*y);
            float fan=1+.22f*S(-.013f,end,y);
            return V((.111f*fan*flute+gap)*r*sn(a),y,(.136f*fan*flute+gap)*r*cs(a)-.023f-.049f*S(0,end,y));
        };
        s.grid(main?164:52,main?33:16,Wig,[&](float u,float v){return Point(wig((2*u-1)*pi,v),glaze,u,v);},true);
        for(int k:{-1,1})for(int j=0;j<(main?23:13);j++){
            float a=k*(.035f+j*(main?.138f:.239f));
            cord(s,[&](float u){return wig(a,.03f+.969f*u,.0018f);},.0011f,.0027f,j%4==0?brass:hair,Braid,main?20:8,5);
        }
        auto strap=[&](float a,float y,float add=0.f){
            float r=sqrt(pos(1-sq((y-.018f)/.149f)));
            return V((.115f+add)*sn(a)*r,y,(.14f+add)*cs(a)*r-.023f);
        };
        s.grid(62,4,Band,[&](float u,float v){
            return Point(strap(u*tau,.064f+.021f*v),brass,u,v);
        },true);
        for(float h:{.064f,.085f})cord(s,[&](float u){return strap(u*tau,h,.002f);},.0027f,.0027f,red,Rim,48,6);
        for(int i=0;i<23;i++)orb(s,strap(tau*i/23,.0745f,.003f),gray(.0068f),i%2?turquoise:carmine,Pendant,8);
        if(main||id%3==0){
            // The flower sits in the diadem and nods with its wearer.
            for(int j=-5;j<=5;j++){
                float a=j*.178f;
                s.grid(9,5,Lotus,[&](float u,float v){
                    float h=(.093f+.026f*cs(a))*(1-.106f*abs(a));
                    float b=(2*v-1)*sn(pi*u)*.021f;
                    V p={b,.079f+u*h*cs(a)-b*sn(a),.116f+u*h*sn(a)+b*cs(a)-.018f*sn(u*pi)};
                    return Point(p,j%2?turquoise:limestone,u,v);
                });
            }
            orb(s,{0,.091f,.111f},{.024f,.019f,.028f},brass,Band,14);
            orb(s,{0,.088f,.134f},{.013f,.014f,.009f},red,Pendant,10);
        }
    }
    void cape(){
        V shoulder(.174f,-.222f,.011f);
        V n=head(0,-.079f,-.002f);
        limb(s,{0,-.247f,.018f},n,X,.086f,.057f,-.009f,powder,Flesh,26);
        auto body=[&](float a,float v){
            float w=knots(v,{.065f,.185f,.217f,.176f,.153f,.124f});
            float d=knots(v,{.052f,.086f,.106f,.099f,.087f,.106f});
            return V(w*sn(a),-.161f-.282f*v,d*cs(a));
        };
        s.grid(42,22,Tunic,[&](float u,float v){return Point(body(tau*u,v),main?whitewash:id%2?carmine:brass,u,v);},true);
        orb(s,{0,-.214f,.021f},{.172f,.058f,.075f},powder,Flesh,32);
        auto crescent=[&](float a,float v,float lift=0.f){
            float r=mix(.074f,.195f,v);
            return V(sn(a)*r,-.156f-.037f*v-cs(a)*(.036f+.107f*v),.014f+.021f*v+.089f*cs(a)+lift);
        };
        for(int j=0;j<6;j++){
            V c=std::array<V,6>{brass,red,turquoise,brass,blue,turquoise}[j];
            s.grid(main?56:24,4,Faience+j*100,[&](float u,float v){
                return Point(crescent((u-.5f)*pi,(j+v)/6),c,u,v);
            });
        }
        for(int j=0;j<7;j++)cord(s,[&](float u){return crescent((u-.5f)*pi,float(j)/6,.003f);},.0032f,.0032f,brass,Rim,main?44:24,5);
        for(int j=-12;j<=12;j++){
            float a=j*.124f;
            cord(s,[&](float u){return crescent(a,.103f+.896f*u,.004f);},.001f,.0026f,j%2?brass:hair,Braid,4,4);
            V q=crescent(a,1);
            orb(s,q-Y*.011f,{.0063f,.015f,.0063f},j%3?turquoise:carmine,Pendant,8);
        }
        orb(s,{0,-.32f,.128f},{.029f,.034f,.012f},brass,Disc,20);
        orb(s,{0,-.32f,.136f},{.021f,.024f,.008f},turquoise,Pendant,15);
        // Sloping back and painted armrest of a folding cinema chair.
        box(s,{0,-.322f,-.106f},{.226f,.117f,.035f},red,Stool);
        for(int side:{-1,1}){
            orb(s,{.218f*side,-.219f,-.106f},gray(.022f),brass,Disc,11);
            cylinder(s,{.218f*side,-.435f,-.106f},{.218f*side,-.216f,-.106f},.017f,.016f,brass,Stool,8);
        }
    }
    void popcorn(){
        Local local(s,pose({.152f,-.389f,.152f},0,.051f,-.068f));
        cylinder(s,{},Y*.121f,.046f,.065f,limestone,Cup,24);
        for(int i=0;i<8;i++)s.grid(5,4,Rim,[&](float u,float v){
            float a=tau*(i+u*.51f)/8;
            return Point(orient(a,v*.122f,.0466f+v*.019f),red,u,v);
        });
        cord(s,[&](float u){return orient(tau*u,.121f,.065f);},.006f,.006f,brass,Rim,28);
        R r{id*67+472};
        for(int i=0;i<32;i++){
            float d=r(0,.058f);
            V p=orient(r(0,tau),.139f+r(-.008f,.009f)-.28f*d,d);
            orb(s,p,gray(r(.0087f,.014f)),whitewash,Kernels,9);
        }
    }
    void shush(){
        V target=head(0,-.073f,.148f);
        float f=rise;
        V index=mix(V(.042f,-.361f,.211f),V(target.x+.0022f,target.y+.009f,.177f),f);
        index.x-=.147f*sn(pi*f);
        index.y+=.031f*sn(pi*f);
        float a=mix(-1.226f,.124f,f)-.146f*sn(pi*f);
        Frame palm=pose(index,0,.021f,a);
        palm.p=index-palm.dir({.022f,.165f,.012f});
        V wrist=palm.p;
        V shoulder={-.171f,-.219f,.01f};
        V elbow=ik(shoulder,wrist,{-1,-2.68f,.329f},.196f,.205f);
        limb(s,shoulder,elbow,X,.053f,.033f,.006f,powder,Arm,19);
        orb(s,shoulder,gray(.052f),powder,Arm,16);
        orb(s,elbow,gray(.034f),powder,Arm);
        limb(s,elbow,wrist,Z,.037f,.026f,.007f,powder,Arm,20);
        for(int i=0;i<5;i++){
            float a=.654f+.061f*i;
            cylinder(s,mix(elbow,wrist,a),mix(elbow,wrist,a+.062f),.04f,.039f,i%2?blue:brass,i%2?Cuff:Rim,19);
        }
        Local local(s,palm);
        orb(s,{0,.036f,0},{.041f,.058f,.024f},powder,Knuckle,22);
        // Broaden the exposed edge, keeping the contact edge on its original path.
        V tip(.0205f,.165f,.012f);
        cord(s,[&](float u){return cubic(V(.0198f,.053f,0),V(.02965f,.095f,.007f),V(.01752f,.136f,.011f),tip,u);},.0159f,.0096f,powder,Knuckle,22,12);
        orb(s,tip,gray(.0098f),powder,Knuckle,12);
        orb(s,tip+V(0,-.006f,.007f),{.0057f,.009f,.0037f},limestone,Kernels,12);
        for(int i=0;i<3;i++){
            V p={.001f-i*.018f,.069f-.009f*i,0};
            V q=p+V(.012f,.019f,.022f);
            float curl=.007f*rise;
            V end=q+V(.006f,-.022f-curl,.014f);
            cord(s,[&](float u){return cubic(p,p+Y*.031f,q+Y*.017f,end,u);},.012f,.0083f,powder,Knuckle+i*100,11,8);
            orb(s,end,gray(.0084f),powder,Knuckle+i*100,10);
        }
        cord(s,[&](float u){return cubic(V(.021f,.024f,.001f),V(.05f,.034f,.022f),V(.039f,.048f,.046f),V(.012f,.062f,.037f),u);},.019f,.012f,powder,Arm,12,8);
    }
    void model(V p,float scale){
        Local local(s,enlarge(pose(p),scale));
        cape();portrait();
        if(main)shush();
        if(main||id%3!=0)popcorn();
        if(id%2==1){
            V a={-.18f,-.213f,.016f},hand={-.059f,-.296f+.114f*scold,.162f};
            V b=ik(a,hand,-Y-X,.173f,.166f);
            limb(s,a,b,Z,.042f,.032f,.005f,powder,Arm);
            limb(s,b,hand,Z,.032f,.019f,.003f,powder,Arm);
            orb(s,b,gray(.031f),powder,Arm);
            orb(s,hand,{.037f,.036f,.023f},powder,Knuckle,12);
        }
    }
};
// All subjects occupy one master frieze. The bronze door swings around
// a vertical pivot in the same model that gives the relief its profile.
void auditorium(Stage &s,float x0,float x1){
    float t=s.t,open=hinge(t);
    float reach=.07f;
    auto seen=[&](float x,float r){return x+r>x0-reach&&x-r<x1+reach;};
    for(float y:{.378f,.968f,-.883f,-.459f}){
        float hi=y==-.459f?.392f:2.83f;
        box(s,{(hi-1.334f)*.5f,y,-.417f},{(hi+1.334f)*.5f,.012f,.013f},carmine,Edge);
        box(s,{(hi-1.334f)*.5f,y-.023f,-.417f},{(hi+1.334f)*.5f,.006f,.011f},brass,Reed);
    }
    for(int i=0;i<8;i++){
        float x=-1.11f+i*.471f;
        if(seen(x,.238f))Audience(s,i+1,.161f+.026f*i).model({x,.816f+.011f*sn(i),-.143f},.917f);
    }
    for(int i=0;i<7;i++){
        float x=-1.061f+.531f*i;
        if((i<=2||i>=5)&&seen(x,.291f))Audience(s,i+9,.296f+.032f*i).model({x,.152f+.014f*cs(3*i),-.03f},1.087f);
        if((i<=2||i>=5)&&seen(x,.274f))Audience(s,i+18,.376f+.027f*i).model({x,-.585f+.016f*sn(i),-.027f},.86f);
    }
    Audience(s,0,.446f).model({.789f,-.035f,.035f},1.867f);
    if(seen(-1.87f,.49f)){
        for(int k:{-1,1}){
            V p={-1.811f+.381f*k,-.009f,.017f};
            box(s,p,{.065f,.89f,.047f},blue,Door);
            for(int j=-2;j<=2;j++)cylinder(s,p+X*(j*.024f)-Y*.91f+Z*.047f,p+X*(j*.024f)+Y*.918f+Z*.047f,.011f,.011f,j%2?turquoise:brass,Flute,7);
            box(s,p+Y*.877f,{.086f,.038f,.071f},red,Edge);
        }
        box(s,{-1.811f,.978f,.051f},{.481f,.068f,.074f},blue,Door);
        orb(s,{-1.811f,.968f,.14f},{.069f,.069f,.026f},brass,Disc);
        for(int i=0;i<11;i++)for(int k:{-1,1}){
            float f=i/11.f;
            V p=V(-1.811f+k*(.089f+.306f*f),.971f+.033f*sn(f*pi),.133f);
            box(s,p,{.012f,.039f-.024f*f,.008f},i%2?brass:turquoise,Reed,pose({},0,0,k*.412f));
        }
        {
            float w=.634f;
            Local g(s,pose({-2.123f,-.015f,.094f},-open*1.467f));
            box(s,{w*.5f,0,0},{w*.5f,.904f,.027f},blue,Door);
            for(int j=0;j<13;j++)box(s,{.026f+.0483f*j,0,.027f},{.009f,.862f,.005f},turquoise,Reed);
            for(int j:{-1,0,1})box(s,{w*.5f,.68f*j,.04f},{w*.49f,.021f,.013f},brass,Rim);
            orb(s,{.566f,-.097f,.069f},gray(.042f),brass,Disc,16);
        }
        float u=S(.131f,.338f,t),h=S(.379f,.554f,t);
        V foot={-1.977f+.139f*u+.047f*h,-.891f,-.71f+.824f*S(.076f,.212f,t)};
        Frame f=pose(foot,1.262f,.018f);
        Local person(s,f);
        V hip={0,.584f+.036f*sn(t*31),0};
        for(int k:{-1,1}){
            float phase=sn(16*t)*k;
            V q={k*.065f,.041f+.073f*pos(cs(16*t)*k),.124f*phase};
            V b=ik(hip,q,Z,.31f,.309f);
            limb(s,hip,b,X,.073f,.044f,.012f,hair,Guest);
            limb(s,b,q,X,.045f,.029f,.003f,hair,Guest);
            orb(s,q+Z*.054f,{.048f,.052f,.11f},hair,Guest);
        }
        Frame body=pose(hip,-.181f,.094f+.271f*window(.173f,.316f,.363f,.527f,t));
        Local who(s,body);
        limb(s,{},Y*.358f,X,.137f,.115f,.009f,hair,Guest);
        s.grid(26,9,Guest,[&](float u,float v){
            return Point(orient(tau*u,.227f-.292f*v-.077f*v*pos(-cs(tau*u)),.119f+.054f*v*v),hair,u,v);
        },true);
        Face face;face.skin=hair;face.hair=kohl;face.blush=hair;
        face.skinID=face.hairID=face.eyeID=Guest;
        Frame fhat=pose({0,.462f,.046f},-.131f,-.149f);
        face.sculpt(s,fhat,24);
        orb(s,fhat(0,.078f,0),{.175f,.015f,.181f},hair,Guest,28,fhat);
        cylinder(s,fhat(0,.071f,0),fhat(0,.177f,-.013f),.114f,.083f,hair,Guest,22);
        cylinder(s,fhat(0,.081f,0),fhat(0,.109f,-.003f),.116f,.11f,ochre,Rim,17);
        orb(s,fhat(-.091f,.001f,.051f),{.021f,.017f,.026f},brass,Band,11,fhat);
        orb(s,fhat(-.103f,.002f,.056f),{.018f,.014f,.018f},kohl,Guest,10,fhat);
        for(int k:{-1,1}){
            V shoulder={.094f*k,.277f,0};
            V hand={.141f*k,k>0?.123f:.169f+.224f*u,.181f+.062f*sn(13*t)};
            if(k<0){
                box(s,hand+V(0,.047f,.044f),{.009f,.041f,.069f},brass,Band,pose({},.07f,-.344f));
                box(s,hand+V(-.006f,.081f,.079f),{.007f,.03f,.013f},red,Edge,pose({},.07f,-.344f));
            }
            V b=ik(shoulder,hand,X*k-Y,.187f,.218f);
            limb(s,shoulder,b,X,.049f,.038f,.013f,hair,Guest);
            limb(s,b,hand,X,.039f,.026f,.007f,hair,Guest);
            orb(s,hand,{.03f,.061f,.038f},hair,Guest);
        }
    }
}
struct Quarry{
    Stage&s;
    float t,span,px,mx,my,open,slant,alt,dist;
    View eye;
    int W,H;
    vector<float> z,major,minor;
    vector<V> pigment;
    vector<int> mat;
    static float sag(float x){return .059f*x*x;}
    Quarry(Stage&s):s(s),t(s.t),W(s.W),H(s.H),z(W*H),major(W*H,1e4f),minor(W*H,1e4f),pigment(W*H,sand),mat(W*H){
        float zoom=S(.189f,.876f,t),pan=S(.066f,.759f,t),skim=S(.631f,.984f,t);
        mx=mix(-.115f,.498f,pan)+.224f*skim;
        my=mix(.048f,-.089f,zoom)-.036f*skim;
        open=hinge(t);
        span=4.746f-1.941f*S(.14f,.536f,t)-1.531f*S(.478f,.923f,t);
        slant=-.136f+.292f*pan+.275f*skim;
        alt=.034f+.052f*sn(6*t);
        dist=span*1.591f;
        V centre={mx,my,sag(mx)};
        eye=View(W,H,centre+V(slant,alt,1)*dist,centre,dist/span);
        // Bound the visible patch after the dolly and oblique approach.
        float lo=99,hi=-99,bottom=99,top=-99;
        for(int j=0;j<=4;j++)for(int k=0;k<=6;k++){
            V ray=eye.f.dir({(k/6.f-.5f)*W/eye.lens,(.5f-j/4.f)*H/eye.lens,-1});
            V p=eye.f.p+ray*((sag(mx)-eye.f.p.z)/ray.z);
            for(int m=0;m<3;m++)p+=ray*((sag(p.x)-p.z)/(ray.z-.118f*p.x*ray.x));
            lo=min(lo,p.x);hi=max(hi,p.x);bottom=min(bottom,p.y);top=max(top,p.y);
        }
        mx=(lo+hi)*.5f;my=(bottom+top)*.5f;
        px=min((W-6)/(hi-lo+.071f),(H-6)/(top-bottom+.054f));
        float range=W*.5f/px;
        V origin={mx,my,0};
        s.cam=View(W,H,origin+Z*124,origin,124*px/W);
        auditorium(s,mx-range,mx+range);
    }
    void distance(vector<float>&a){
        for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++){
            int i=x+W*y;
            a[i]=min(a[i],min(1+min(a[i-W],a[i-1]),1.4142f+min(a[i-W-1],a[i-W+1])));
        }
        for(int y=H-2;y>0;y--)for(int x=W-2;x>0;x--){
            int i=x+W*y;
            a[i]=min(a[i],min(1+min(a[i+W],a[i+1]),1.4142f+min(a[i+W-1],a[i+W+1])));
        }
    }
    void chisel(){
        s.raster<false>();
        for(int i=0;i<W*H;i++)if(s.hits[i].t>=0)mat[i]=s.tri[s.hits[i].t].mat;
        for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++){
            int i=y*W+x;
            if(!mat[i])continue;
            for(int j:{i-1,i+1,i-W,i+W}){
                if(!mat[j])major[i]=.46f;
                else if(mat[i]!=mat[j]||abs(s.hits[i].depth-s.hits[j].depth)>.00000391f)minor[i]=.46f;
            }
        }
        distance(major);distance(minor);
        for(int i=0;i<W*H;i++)if(mat[i]){
            Surface a=s.surface(s.hits[i]);
            pigment[i]=a.c;
            float p=major[i]/px,q=minor[i]/px;
            // Coarse teeth and small nicks break the stone along the arris.
            // Sample them in the tablet's coordinates before either light pass.
            if(p<.024f){
                float x=mx+(i%W+.5f-W*.5f)/px,y=my-(i/W+.5f-H*.5f)/px;
                float tooth=.67f*n2(x*161,y*173)+.39f*n2(x*414,y*364);
                float chip=S(.396f,.768f,tooth);
                p=max(0.f,p+(.00036f*tooth+.00186f*chip)*S(.023f,.004f,p));
            }
            // The outer arris is worn into a shallow lip. A steep shoulder drops
            // from the lip to the floor. The long return to the centre is convex.
            float l=(mat[i]==Knuckle||mat[i]==Kernels)?.681f:mat[i]==Rouge?.734f:1.f;
            float lip=S(0,.0036f*l,p);
            float flank=S(.0021f*l,.0092f*l,p);
            float groove=.0047f*expf(-q/.0042f);
            float mass=.0086f*(1-a.n.z);
            float channel=.00247f+.0234f*l*expf(-pos(p-.008f*l)/(.0213f*l))+groove+mass;
            z[i]=s.control?S(0,.016f,p)*(.024f-1.34f*mass-1.43f*groove):-mix(.0023f*lip,channel,flank);
        }
        // Ease only the carved side of each lip to keep the intact field flat.
        vector<float> temp(z.size());
        float w=S(230,1250,px);
        if(w>0.f){
            auto filter=[&](const vector<float>&a,int i,int d){
                return (.375f*a[i]+.25f*(a[i-d]+a[i+d])+.0625f*(a[i-2*d]+a[i+2*d]));
            };
            for(int i=2;i<W*H-2;i++)temp[i]=mix(z[i],filter(z,i,1),w);
            for(int i=W*2;i<W*(H-2);i++)if(mat[i])z[i]=mix(temp[i],filter(temp,i,W),w);
        }
    }
    float floor(float x,float y)const{
        x=clamp(x,0.f,float(W-2));y=clamp(y,0.f,float(H-2));
        int i=int(y)*W+int(x);
        return mix(mix(z[i],z[i+1],frac(x)),mix(z[i+W],z[i+W+1],frac(x)),frac(y));
    }
    float visibility(int x,int y,int i,float side,float lift,float source,float slope)const{
        float reach=.147f*px;
        float vis=1;
        for(float u=1;u<reach;u=u*1.318f+.731f){
            float j=x+side*u,h=y-lift*u;
            if(j<0||h<0||j>=W-1||h>=H-1)break;
            float gap=(z[i]-floor(j,h))*px+u*(source-side*slope-.059f*u/px);
            vis=min(vis,sat(.613f+gap/(.297f+.084f*u)));
            if(vis<=.004f)break;
        }
        return vis;
    }
    float enclosure(int x,int y,int i)const{
        if(z[i]>=-.0002f)return 0;
        float occ=0;
        for(int axis:{-1,1,-W,W}){
            float peak=0;
            for(float d:{.003f,.009f,.022f,.041f}){
                int ds=max(1,int(px*d+.5f)),j=i+axis*ds;
                if((abs(axis)==1&&(x<ds||x>=W-ds))||j<0||j>=W*H)continue;
                peak=max(peak,(z[j]-z[i])*px/ds);
            }
            occ+=peak/sqrt(1+peak*peak);
        }
        return occ*.25f;
    }
    void rake(){
        float source=.222f-.047f*open;
        float lift=.285f-.314f*open;
        V key=unit({-1,lift,source});
        float warmth=.252f+.418f*S(.418f,.861f,t);
        float amberLift=.529f-.239f*S(.566f,.957f,t),amberZ=.293f+.197f*S(.657f,.951f,t);
        V amber=unit({1,amberLift,amberZ});
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=x+y*W;
            float a=mx+(x+.5f-W*.5f)/px,b=my-(y+.5f-H*.5f)/px;
            float r=.5f*px;
            float slope=.118f*a;
            float dx=x>0&&x<W-1?(z[i+1]-z[i-1])*r:0;
            float dy=y>0&&y<H-1?(z[i-W]-z[i+W])*r:0;
            float fleck=n2(246*a,219*b),grain=n2(a*541,b*509);
            float salt=.659f*n2(8*a,8*b)+.34f*n2(35*a,32*b)+.22f*n2(102*a,94*b);
            float rough=.19f*fleck+.061f*grain+.041f*n2(a*1193,b*1138);
            V normal=unit({-dx-slope+.19f*rough,-dy+.078f*grain,1});
            float k=dot(key,normal);
            float vis=1,second=1;
            float rim=dot(amber,normal);
            if(mat[i]||s.control){
                if(k>0)vis=visibility(x,y,i,-1,lift,source,slope);
                if(rim>.054f)second=visibility(x,y,i,1,amberLift,amberZ,slope);
            }
            // Soft skylight and a raking blade whose leading edge follows
            // the angular clearance past the moving door.
            float beam=S(-.095f,.067f,open-.112f*abs(b)-.134f*(a+1.64f)-.173f*abs(b+.111f*a));
            float house=.486f+.212f*S(.431f,.751f,t);
            float amount=house+.462f*beam;
            float trough=S(.008f,-.011f,z[i])*(mat[i]!=0);
            V base=sand*(1+salt*.097f);
            float wear=S(.39f,.683f,salt+rough);
            V local=mat[i]?mix(pigment[i],base,.139f+.57f*wear):base;
            if(mat[i]==Guest)local=kohl*1.25f;
            if(mat[i]==Kohl||mat[i]==Pupil)local=mix(pigment[i],base,.044f+.279f*wear);
            if(mat[i]==Knuckle||mat[i]==Arm)local=mix(local,limestone,.051f);
            float joint=abs(frac((b+.391f+.002f*salt)/.915f)-.004f);
            if(!mat[i]&&joint<.006f)local*=.733f+.096f*sn(231*a);
            float dusk=.77f+.22f*cs(a*.915f-b*.428f);
            float edge=mat[i]?S(.011f,.003f,major[i]/px):0;
            float cavity=enclosure(x,y,i);
            float exposed=edge*(.743f-.164f*wear);
            if(mat[i]==Rouge||mat[i]==Kohl)exposed*=.233f;
            if(mat[i]==Knuckle||mat[i]==Kernels)exposed*=.673f;
            local=mix(local,limestone*.931f,exposed);
            V ambient=V(.469f,.455f,.485f)*(.918f-.177f*trough)*(1-.941f*cavity);
            V direct=V(1.48f,1.317f,1.078f)*((.108f+pos(k))*vis*amount);
            V bounce=V(.114f,.079f,.062f)*pos(dot(normal,unit(V(.74f,.376f,.62f))))*(1-cavity);
            V gild=V(1.317f,.994f,.611f)*(warmth*second*pos(rim-.084f)*(.127f+.857f*edge));
            if(mat[i]==Rouge)ambient+=V(.331f,.077f,.041f);
            if(mat[i]==Knuckle||mat[i]==Kernels)ambient+=V(.145f,.091f,.059f);
            V col=local*(ambient+direct+bounce+gild)*(1+(.423f+.527f*edge)*rough+.058f*salt)*dusk;
            if(!mat[i]&&a>-2.122f&&a<-1.495f&&abs(b+.015f)<.899f&&open>.0005f)col=V(255,237,175)*(1.04f+.091f*sn(2*b));
            pigment[i]=col;
        }
    }
    void show(){
        s.color.assign(s.w*s.h,{});
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            V ray=eye.f.dir({(x+.5f-eye.w2)/eye.lens,(eye.h2-y-.5f)/eye.lens,-1});
            V p=eye.f.p+ray*((sag(mx)-eye.f.p.z)/ray.z);
            for(int k=0;k<2;k++)p+=ray*((sag(p.x)-p.z)/(ray.z-.118f*p.x*ray.x));
            V d=ray/(ray.z-.118f*p.x*ray.x);
            float tx=(p.x-mx)*px+W*.5f-.5f,ty=(my-p.y)*px+H*.5f-.5f;
            float sx=d.x*px,sy=-d.y*px;
            float h=floor(tx,ty);
            if(h!=0||s.control){
                float high=s.control?.024f:0,low=s.control?0:-.041f;
                // Trace the actual cut from the oblique camera, retaining the
                // near lip when the view is too shallow to see the bottom.
                float f=high, prev=high, old=0;
                float step=clamp(1.6f/(.0001f+max(abs(sx),abs(sy))),.0012f,.0078f);
                for(int j=0;j<38;j++){
                    float gap=f-floor(tx+sx*f,ty+sy*f);
                    if(gap<=.000025f){
                        if(j&&gap<0)f=mix(prev,f,old/max(.00001f,old-gap));
                        break;
                    }
                    prev=f;old=gap;
                    f=max(low,f-min(step,max(.00032f,.82f*gap)));
                }
                h=f;
            }
            V col=sample(pigment,W,H,tx+sx*h,ty+sy*h);
            float edge=sq((x-eye.w2)/W)+sq((y-eye.h2)/H);
            float flare=.123f*open*bell((p.x+1.782f)*2.66f)*bell(.81f*p.y);
            col=col*(1-.312f*edge)+V(255,203,92)*flare;
            s.color[x/s.ss+y/s.ss*s.w]+=col*(1.f/sq(float(s.ss)));
        }
    }
};
void run(Stage&s){Quarry q(s);q.chisel();q.rake();q.show();}
}
