#pragma once
#include "figure.hpp"
namespace express{
using namespace art;
enum {Cheek=1,Hair,Eye,Ink,Shine,Metal,Coal,Chain,FrameEdge,Award,Mark,Wood,Trim,Torn,Cord,Tie,Type,
    Head=21,Skin,Shirt,Coat,Suit,Gear,Stock,News,Handle,Rubber,Envelope,Seal,Desk,Pedestal,Red,Letter,FacePlate,ShoePlate,WorksPlate,
    Curtain=100,Screen,Spokes,Wall,Band,Shade};
const V red=rgb(0xe93319),cream=rgb(0xffedbb),paper=rgb(0xe5d8bc),sepia=rgb(0x756147),chrome=rgb(0xaca596),
    ink=rgb(0x191718),slate=rgb(0x484446),ruby=rgb(0x952b22),ochre=rgb(0xe7a646),petrol=rgb(0x367080),
    steel=rgb(0x6d7871),black=rgb(0x161515),ivory=rgb(0xfff8df);
void wheel(Stage&s,V p,float r,float spin,int teeth,int m,V color,bool through=false){
    Local clock(s,pose(p,0,0,spin));
    float inner=through?.694f:.469f;
    auto tire=[&](float u,float q,float d){
        float a=tau*u;
        float out=frac(u*teeth);
        float ty=S(.04f,.256f,out)*S(.786f,.55f,out);
        float rad=r*mix(inner,.871f+.132f*ty,q);
        return V(rad*cs(a),rad*sn(a),d*r);
    };
    for(float k:{-.044f,.038f})s.grid(teeth*6,4,m,[&](float u,float v){return Point(tire(u,v,k),color,u,v);},true);
    s.grid(teeth*6,2,Metal,[&](float u,float v){return Point(tire(u,1,mix(-.044f,.038f,v)),slate,u,v);},true);
    for(float k:{inner,.853f})cord(s,[&](float u){return r*V(k*cs(tau*u),k*sn(tau*u),.048f);},.017f*r,.017f*r,cream,Shine,teeth*2,5);
    for(int j=0;j<8;j++){
        float a=j*pi*.25f;
        V p=dir(a)*(.763f*r);
        orb(s,p+Z*r*.051f,gray(.043f*r),black,Ink,9);
        if(!through){
            cylinder(s,{},dir(a)*(.626f*r),.056f*r,.047f*r,color,Metal,7);
            orb(s,p+Z*.068f*r,gray(.019f*r),ivory,Shine,7);
        }
    }
    if(!through){
        cylinder(s,Z*(-.044f*r),Z*(.09f*r),.251f*r,.185f*r,ink,Metal,13);
        orb(s,Z*.091f*r,gray(.088f*r),chrome,Metal,9);
    }
}
void shoe(Stage&s,V p,float f,float phi){
    Frame axis=pose(p,-1.38f,.097f,phi);
    axis.x*=f;axis.y*=f;axis.z*=f;
    Local j(s,axis);
    orb(s,{0,-.024f,.026f},{.164f,.137f,.273f},slate,Coat,18);
    orb(s,{0,-.084f,.312f},{.174f,.104f,.269f},ink,Coal,19);
    box(s,{0,-.202f,-.09f},{.144f,.068f,.127f},ink,Coal);
    orb(s,{0,-.167f,.173f},{.179f,.049f,.439f},sepia,Metal,18);
    cylinder(s,{0,-.059f,-.051f},{0,.491f,-.084f},.213f,.189f,slate,Coat,17);
    cylinder(s,{0,.418f,-.084f},{0,.465f,-.084f},.197f,.198f,black,Ink,15);
    for(int i=0;i<8;i++){
        V p={.093f,.395f-i*.061f,.091f+i*.004f};
        for(int k:{-1,1}){
            V q={k*p.x,p.y,p.z};orb(s,q,gray(.028f),paper,Shine);
            s.stick(q,{-p.x*k,p.y-.052f,p.z+.021f},.009f,cream,Shine,7);
        }
    }
    cord(s,[&](float u){
        return V(.146f*cs(pi*u),.066f+.051f*sn(pi*u),.317f-.048f*sn(pi*u));
    },.016f,.013f,ivory,Shine,15);
}
// Print sources made with separate cameras and independent 3D objects.
// Nothing in a plate requires a photograph, font file or external texture.
struct Plates{
    static constexpr int N=544;
    vector<V> plate[3];
    Plates(){
        for(int i=0;i<3;i++){
            Stage q(N,N,1,0,'p');
            q.cam=View(N,N,{.04f,.143f,3.213f},{},2.733f);
            q.def=paper;
            if(i==0){
                Face f;f.skin=chrome;f.blush=sepia;f.hair=ink;f.grin=-.117f;f.look=-.481f;f.wide=1.071f;
                Frame portrait=pose({0,.11f,0},-.523f,.088f,-.196f);
                portrait.x*=2.86f;portrait.y*=2.86f;portrait.z*=2.86f;
                f.sculpt(q,portrait);
                cylinder(q,{0,-.51f,-.07f},{0,-.122f,0},.431f,.193f,black,Suit,32);
                for(int k:{-1,1}){
                    arc(q,portrait(0,-.054f,.109f),portrait(k*.067f,-.057f,.091f),portrait(k*.076f,-.041f,.049f),.031f,ink,Ink);
                    box(q,{k*.063f,-.282f,.219f},{.076f,.172f,.013f},cream,Shirt,pose({},0,0,k*.27f));
                }
            }else if(i==1)shoe(q,{.17f,-.117f,0},1.174f,.042f);
            else{
                wheel(q,{-.139f,-.097f,0},.391f,.267f,20,Metal,steel);
                wheel(q,{.233f,.319f,.029f},.214f,.391f,14,Metal,slate);
                wheel(q,{-.416f,.367f,.019f},.179f,.217f,13,Metal,ink);
                cylinder(q,{.117f,-.54f,-.06f},{.484f,.336f,-.061f},.103f,.087f,ink,Ink,15);
                for(int j=0;j<13;j++)cylinder(q,{.294f,.13f-.028f*j,.036f},{.458f,.073f-.028f*j,.033f},.006f,.006f,slate,Ink);
            }
            q.develop([&](Surface h,int x,int y){
                float light=.481f+.519f*dot(unit({-.39f,.731f,.627f}),h.n);
                float value=lum(h.c)*(.51f+.64f*light);
                float f=frac((x+.573f*y)*.142f);
                if(i!=0)value=(f<.143f+value/341.f)?value+23:16.f;
                return gray(value);
            });
            plate[i].swap(q.color);
        }
    }
    V get(int i,float u,float v)const{return sample(plate[i],N,N,sat(u)*(N-1),sat(1-v)*(N-1));}
};
template<class Fn>void scrap(Stage&s,int m,V color,float spring,Fn fn,int a=32,int b=24){
    if(s.control)return;
    // Each cut edge has its own raised fibres, exposed backing and shadow.
    s.grid(a,b,m,[&](float u,float v){
        int i=int(u*a+.5f),j=int(v*b+.5f);
        float x=u+(i==0||i==a?.038f*randpm(j,m):0),y=v+(j==0||j==b?.034f*randpm(i,m):0);
        float edge=sq(pos(2*x-1));
        V p=fn(x,y);
        V n=unit(cross(fn(x+.004f,y)-p,fn(x,y+.004f)-p));
        float curl=(.003f+.024f*edge*spring+.004f*sn(y*12+m)*edge);
        return Point(p+n*curl,color,x,y);
    });
    s.grid(3,b,Torn,[&](float u,float v){
        float x=1+.038f*randpm(int(v*b+.5f),m),y=v;
        V p=fn(x,y);
        V n=unit(cross(fn(x+.004f,y)-p,fn(x,y+.004f)-p));
        float h=.003f+.024f*sq(pos(2*x-1))*spring+.004f*sn(y*12+m);
        return Point(p+n*h+X*(u*.0023f)+n*(-.0043f*u),cream,u,v);
    });
}
struct Blow{
    float t,raise,impact,tilt,kick,recoil,stop,age,lift,breath;
    Frame table,stamp,body,head;
    V pivot={0,.672f,0};
    static constexpr float start=.472f,hit=.706f;
    static float angle(float t){
        float damp=pos(t-.493f);
        return t<.493f?.427f*S(.421f,.493f,t):.427f*cs(31*damp)*expf(-8.4f*damp);
    }
    Blow(float t):t(t){
        raise=S(.008f,.283f,t);
        impact=S(.309f,.425f,t);
        stop=S(.427f,.542f,t);
        lift=S(.504f,.648f,t);
        tilt=angle(t);
        kick=g(t,.46f,.061f)+g(t,.762f,.046f);
        recoil=window(.687f,.739f,.802f,.98f,t);
        age=lin(start,hit,t);
        breath=.037f*sn(9*t);
        table=pose(pivot,0,0,tilt);
        Frame contact=table.child(pose({-.541f,.153f,.069f},0,.031f));
        V up={-.576f-.091f*raise,.943f+.434f*raise,.117f+.097f*raise};
        stamp=pose(mix(up,contact.p,impact)+V(-.337f,.286f,.031f)*lift,
                   .091f*sn(11*t)*(1-impact),-.057f*(1-impact)+.024f*impact,
                   mix(-.14f-.141f*raise,tilt,impact)-.446f*lift-.014f*kick);
        body=pose({.232f,.878f,-.319f},-.142f-.129f*raise+.176f*lift,.067f-.257f*recoil,
                  .093f*raise-.134f*impact+.116f*recoil);
        head=body.child(pose({0,.641f+breath,.114f-.097f*recoil},
                    -.096f+.218f*lift,.152f*(1-raise)+.067f*impact-.39f*recoil,.073f*sn(12*t)+.12f*recoil));
    }
    Frame flower(){
        float release=angle(start);
        V initial=pose(pivot,0,0,release)(.742f,.248f,.04f);
        V target=head(0,.043f,.233f);
        if(t<start)return table.child(pose({.742f,.248f,.04f},0,-.914f));
        float time=.416f;
        V p=mix(initial,target,age)+Y*(4.905f*sq(time)*age*(1-age));
        Frame f=pose(p,.284f*sn(2*pi*age),mix(-.914f,0.f,age)+.627f*sn(pi*age),release+age*6.282f);
        if(t>=hit){
            f=head.child(pose({0,.043f,.233f},0,0,release+.171f*sn((t-hit)*29)*expf(-8*(t-hit))));
        }
        return f;
    }
};
void issue(Stage&s,V p,float r,V tint,float rollAngle){
    Local label(s,pose(p,0,0,rollAngle));
    auto dash=[&](V a,V b){
        V q=unit(b-a);float d=len(b-a);
        box(s,(a+b)*.5f*r,{r*.084f,d*r*.5f+.061f*r,.004f},tint,Type,axes({},cross(q,Z),q));
    };
    dash({-.46f,.362f},{-.266f,.494f});dash({-.266f,.497f},{-.266f,-.499f});
    for(float y:{.471f,0.f,-.477f})dash({.05f,y},{.417f,y});
    dash({.417f,.471f},{.417f,-.477f});
}
void medal(Stage&s,Blow&a){
    Frame place=a.flower();
    float radius=.846f+.097f*sn(pi*a.age);
    place.x*=radius;place.y*=radius;place.z*=radius;
    Local prize(s,place);
    float wobble=sn(a.age*pi)+a.recoil*.631f;
    for(int k:{-1,1})s.grid(7,23,Award,[&](float u,float v){
        float w=u*2-1;
        float gust=.113f*cs(v*3.337f+21*a.t)*wobble;
        V p={k*(.052f+.091f*v+.039f*v*a.age)+.034f*w+v*gust*.193f,-.069f-.163f*v+.029f*abs(w)*sq(v*v),-.011f+.009f*sn(10*u)+.046f*v*sn(4*v+26*a.t)*wobble};
        p.z+=.069f*v*(1-S(Blow::start,Blow::start+.06f,a.t));
        return Point(p,abs(w)>.64f?ochre:red,u,v);
    });
    s.grid(54,9,Award,[&](float u,float v){
        float w=tau*u;
        float r=.047f+v*(.082f+.009f*sn(5*w)+.006f*cs(27*w));
        return Point({r*cs(w),r*sn(w),.008f+.015f*cs(27*w)+.024f*wobble*v*sn(8*w+a.t*39)},red,u,v);
    },true);
    wheel(s,{0,0,.017f},.092f,a.t,15,Mark,ochre,true);
    cylinder(s,Z*.018f,Z*.043f,.063f,.068f,cream,Stock,28);
    issue(s,{0,0,.052f},.076f,ink,-.317f);
}
void bureaucracy(Stage&s,Blow&a){
    V p={-.05f,.12f,-.031f};
    cylinder(s,p,p+Y*.537f,.219f,.118f,slate,Pedestal,24);
    cylinder(s,a.pivot-Z*.246f,a.pivot+Z*.358f,.123f,.112f,ink,Coal,20);
    if(!s.control)wheel(s,a.pivot+Z*.396f,.212f,a.tilt,20,Gear,chrome);
    else cylinder(s,a.pivot+Z*.34f,a.pivot+Z*.378f,.151f,.148f,slate,Coal,24);
    Local desk(s,a.table);
    box(s,{0,.081f,0},{1.049f,.075f,.317f},slate,Desk);
    for(float k:{.023f,.138f})box(s,{0,k,.32f},{1.067f,.009f,.011f},ochre,Trim);
    for(int i=-7;i<=7;i++)orb(s,{i*.14f,.082f,.322f},gray(.017f),cream,Metal,8);
    for(int i=0;i<4;i++){
        scrap(s,i==1?ShoePlate:i==3?WorksPlate:News,paper,1+a.kick*2,[&](float u,float v){
            return V(-1.03f+i*.499f+.536f*u+.038f*v,-.043f+.181f*v+.009f*sn(i*31)*u,.328f+.004f*i+.009f*sn(u*5));
        });
    }
    box(s,{0,.156f,0},{1.071f,.005f,.337f},paper,Stock);
    V envelope={-.541f,.173f,.069f};
    Frame f=pose(envelope,-.137f,.031f);
    box(s,envelope,{.279f,.006f,.188f},ivory,Envelope,f);
    for(int k:{-1,1})s.stick(f(.273f*k,.008f,-.184f),f(0,.01f,.066f),.0031f,sepia,Ink,6);
    if(a.t>.421f){
        for(float r:{.079f,.102f})cord(s,[&](float u){return f(r*sn(tau*u),.01f,r*cs(tau*u));},.005f,.005f,ruby,Seal,25,6);
        for(int i=-3;i<=3;i++)s.stick(f(-.056f,.009f,.011f*i),f(.057f,.009f,.011f*i),.0029f,ruby,Seal,6);
    }
}
void notary(Stage&s,Blow&a){
    Local stamp(s,a.stamp);
    cylinder(s,{0,.027f,0},{0,.093f,0},.196f,.233f,ink,Rubber,36);
    cylinder(s,{0,.077f,0},{0,.156f,0},.241f,.221f,red,Red,36);
    lathe(s,{0,.141f,0},.378f,[&](float u){return knots(u,{.185f,.094f,.051f,.037f,.053f,.088f,.113f,.12f,.103f,.029f});},ink,Handle,34,23);
    cylinder(s,{0,.191f,0},{0,.246f,0},.098f,.061f,ochre,Metal,18);
    for(float y:{.08f,.142f})cord(s,[&](float u){return orient(tau*u,y,.241f);},.006f,.006f,cream,Trim,36);
    if(!s.control){
        scrap(s,News,paper,1+2*a.kick,[&](float u,float v){return orient((2*u-1)*1.39f,.069f+.096f*v+.021f*u,.245f);});
        wheel(s,{0,.121f,.266f},.082f,.53f,13,Gear,red);
    }
}
void official(Stage&s,Blow&a){
    Frame b=a.body;
    for(int k:{-1,1}){
        V hip=b(.127f*k,-.086f,-.061f),foot={.177f+.206f*k,.057f,-.536f};
        V knee=ik(hip,foot,{.227f*k,0,1},.39f,.423f);
        limb(s,hip,knee,b.x,.137f,.107f,.011f,ink,Suit);
        limb(s,knee,foot,b.x,.108f,.071f,.016f,slate,Coat);
        orb(s,knee,gray(.102f),slate,Coat);
        orb(s,foot+Z*.049f,{.094f,.069f,.191f},ink,Coal,14);
    }
    V n=b(0,.401f,.049f);
    limb(s,n,a.head(0,-.121f,-.019f),b.x,.103f,.083f,.012f,cream,Cheek);
    auto coat=[&](float u,float v,float gap=0.f){
        float phi=(u-.5f)*tau;
        float r=knots(v,{.278f,.315f,.288f,.289f,.329f,.311f,.164f});
        return b((r+gap)*sn(phi),-.207f+.713f*v,(r*.651f+gap)*cs(phi));
    };
    s.grid(37,24,Coat,[&](float u,float v){return Point(coat(u,v),slate,u,v);},true);
    s.grid(17,12,Shirt,[&](float u,float v){
        return Point(coat(.5f+(u-.5f)*(.142f*v+.032f),.433f+.563f*v,.009f),paper,u,v);
    });
    for(int k:{-1,1}){
        s.grid(8,13,Suit,[&](float u,float v){
            float w=k*(.012f+.071f*v+.071f*u);
            return Point(coat(.5f+w,.346f+.571f*v,.014f+.019f*u),ink,u,v);
        });
        cylinder(s,coat(.517f,.356f,.024f),coat(.479f,.826f,.024f),.019f,.027f,red,Tie,9);
    }
    scrap(s,WorksPlate,paper,2*a.kick+.81f,[&](float u,float v){
        return coat(.363f+.147f*u-.019f*v,.214f+.653f*v-.051f*u,.026f);
    },33,42);
    scrap(s,FacePlate,paper,.576f+a.kick*2,[&](float u,float v){
        return coat(.49f+.176f*u-.012f*v,.132f+.503f*v-.117f*u,.027f);
    });
    if(!s.control){
        Frame lapel=b.child(pose({.147f,.161f,.236f},-.144f,.071f,-.107f));
        Local pad(s,lapel);
        shoe(s,{},.41f,-.097f);
    }
    Frame f=a.head;f.x*=2.047f;f.y*=1.804f;f.z*=1.704f;
    Face face;face.skin=rgb(0xc6bcab);face.hair=ink;face.blush=sepia;
    face.wide=.879f+.587f*a.age;face.grin=-.28f;face.open=.134f+.631f*a.recoil;
    face.look=-.473f+.939f*a.age;face.up=-.57f+a.age*.799f;
    face.lift=1.336f*a.age;face.femme=false;face.sculpt(s,f,48);
    {
        Local skull(s,f);
        for(int k:{-1,1}){
            V p((.038f+.017f*a.age)*k,.011f-.011f*a.recoil,.092f);
            float y=.014f+.012f*a.age;
            orb(s,p,{.027f,y,.017f},ivory,Shine,18,pose({},k*.244f));
            orb(s,p+V(.008f*face.look,.008f*face.up,.013f),{.009f,.012f,.009f},ink,Eye,16);
            arc(s,p+V(-.029f,.022f,.004f),p+V(0,.036f+.011f*a.age,.016f),p+V(.029f,.024f,.004f),.0039f,ink,Hair,12);
        }
        if(!s.control){
            V centre={.041f+.029f*a.age,.003f-.028f*a.recoil,.111f};
            wheel(s,centre,.054f,.34f+7.1f*a.t,18,Gear,ochre,true);
            for(int i:{0,1}){
                float q=i?6.331f*a.t:18.63f*a.t;
                s.stick(centre,centre+dir(q)*(i?.038f:.025f),.002f,ink,Ink,6);
                cord(s,[&](float u){return centre+V(.039f+.043f*sn(pi*u),-.218f*u,-.011f*sn(5*u));},.0019f,.0019f,sepia,Chain,24,6);
            }
            // A lip torn from a very different portrait.
            scrap(s,Red,red,.234f+.433f*a.kick,[&](float u,float v){
                float w=2*u-1;
                return V(.057f*w-.012f,-.072f+.011f*w+.021f*sn(pi*u)*(2*v-1),.109f-.038f*w*w);
            });
            arc(s,{-.053f,-.075f,.099f},{-.016f,-.089f,.128f},{.039f,-.066f,.099f},.0038f,ivory,Shine,13);
            scrap(s,News,cream,.174f,[&](float u,float v){
                float theta=-1.428f+1.791f*u;
                return V(.089f*sn(theta),.052f+.047f*v-.023f*u,.1f*cs(theta)+.004f);
            });
        }
        Frame hat=pose({-.008f,.098f,.004f},.109f,-.091f,.156f+.326f*a.recoil);
        hat.p.y+=.026f*sn(pi*a.recoil);
        Local tilt(s,hat);
        orb(s,{},V(.147f,.009f,.144f),ink,Coal,26);
        cylinder(s,{0,.003f,0},{0,.121f,0},.093f,.105f,ink,Head,26);
        cylinder(s,{0,.011f,0},{0,.042f,0},.097f,.099f,red,Red,28);
        if(!s.control){
            scrap(s,Stock,ivory,1+a.kick,[&](float u,float v){return orient((u-.5f)*1.364f,.021f+.084f*v+.008f*u,.111f);});
            issue(s,{0,.07f,.127f},.064f,ink,.092f);
            for(int k:{-1,1})cord(s,[&](float u){return V(.024f*k+.023f*cs(tau*u),.157f+.021f*sn(tau*u),0);},.004f,.004f,ink,Coal,21,6);
            cylinder(s,{0,.105f,0},{0,.155f,0},.008f,.009f,ink,Coal,10);
        }
    }
    for(int k:{-1,1}){
        V sh=b(.253f*k,.367f,0);
        V handle=a.stamp(0,.309f,.026f);
        V wrist=k<0?handle+V(.111f,.023f,-.011f):b(.372f-.159f*a.kick,.272f+.209f*a.kick+.111f*a.recoil,.118f+.099f*a.recoil);
        V elbow=ik(sh,wrist,{-k*.641f,-1,-.041f},.384f,.357f);
        V v=unit(wrist-elbow);
        limb(s,sh,elbow,b.z,.109f,.077f,.024f,ink,Suit,18);
        orb(s,elbow,gray(.091f),ink,Suit);
        limb(s,elbow,wrist,b.x,.096f,.067f,.013f,slate,Coat,19);
        cylinder(s,mix(elbow,wrist,.763f),wrist,.083f,.071f,paper,Shirt,18);
        Frame palm=k<0?axes(wrist,Y,unit(handle-wrist+Z*.077f)):axes(wrist,X,unit(Y*.298f+Z*.166f));
        if(!s.control&&k<0){
            Frame fold=axes(elbow,Z,sh-elbow);
            float l=len(sh-elbow);
            scrap(s,FacePlate,paper,.54f+1.24f*a.kick,[&](float u,float v){
                float phi=(.5f-u)*2.372f;
                float r=.096f+.039f*v;
                return fold(r*cs(phi),l*(.123f+.738f*v+.048f*u),r*sn(phi));
            });
        }
        if(k<0){
            orb(s,wrist+V(-.036f,0,.013f),{.073f,.077f,.051f},paper,Cheek,15);
            arc(s,wrist-Y*.04f,handle+V(-.026f,-.082f,-.06f),handle+V(-.068f,-.057f,.012f),.024f,paper,Cheek,11);
            for(int j=0;j<4;j++){
                float y=(j-1.5f)*.026f;
                cord(s,[&](float u){
                    float a=u*3.491f;
                    return handle+V(.077f*cs(a),y-.014f*u,.074f*sn(a)+.007f*sn(3*a));
                },.018f,.014f,paper,Cheek,15,7);
            }
        }else hand(s,palm,paper,Cheek,.47f-a.recoil*.34f,k,.304f);
    }
}
void office(Stage&s,Blow&a){
    s.grid(18,8,Wall,[&](float u,float v){return Point({18*u-9,-3+11*v,-2.386f+.461f*cs(9*u)},cream,u,v);});
    s.grid(18,8,Wall,[&](float u,float v){return Point({18*u-9,0,17*v-8},chrome,u,v);});
    for(int i=-3;i<=3;i++){
        float a=i*.473f;
        V p={i*.712f,1.311f,-1.747f};
        Frame beam=pose(p,.26f*sn(a),.026f,cs(i*22)*.131f);
        box(s,p,{.397f,2.443f,.042f},i%2?paper:chrome,Wall,beam);
        box(s,p+Z*.044f,{.284f,2.19f,.037f},i%3?cream:petrol,Wall,beam);
    }
    if(!s.control){
        for(int j=-2;j<=2;j++){
            Frame f=pose({j*.875f,.941f+.18f*sn(j),-1.364f+.106f*cs(3*j)},.071f,.047f,.37f*cs(j*5));
            scrap(s,j==1?WorksPlate:j==-2?FacePlate:j==0?Stock:News,paper,.734f+a.kick,[&](float u,float v){
                return f((u-.5f)*1.078f,(v-.5f)*1.823f,.054f*sn(u*4+1.27f*v));
            },37,61);
        }
        for(int i=0;i<3;i++){
            V p={-.986f+.426f*i,1.684f+i*.287f,-1.004f-i*.041f};
            wheel(s,p,.371f-.054f*i,a.t*(i%2?3.7f:-2.4f),23,Metal,i%2?slate:sepia);
        }
        wheel(s,{1.426f,1.284f,-1.096f},.641f,.741f*a.t,26,Gear,petrol);
        Frame angled=pose({-.127f,1.33f,-1.143f},0,.01f,-.569f);
        for(int k:{-1,1}){
            box(s,angled(k*1.191f,0,0),{.714f,.083f,.029f},red,Red,angled);
            box(s,angled(k*1.124f,-.131f,0),{.711f,.019f,.018f},ink,Ink,angled);
        }
    }
}
struct Tabloid{
    Stage&s;
    Plates& atlas;
    V key=unit(V(-.725f,.859f,.61f));
    float dots(float u,float v,float value){
        float x=frac(.795f*u+.606f*v)-.5f;
        float y=frac(.795f*v-.606f*u)-.5f;
        return S(.017f,.077f,1.45f*(x*x+y*y)-.557f*(1-value)+.095f);
    }
    V develop(Surface h,int x,int y){
        V p=h.p,col=h.c;
        int m=h.mat;
        float u=h.u,v=h.v;
        float light=.561f+.439f*dot(h.n,key),vis=s.visibility(p,.011f);
        float l=.413f+.427f*light+.239f*vis;
        float fibre=n2(u*74,v*129);
        if(s.control)return col*l;
        if(m==FacePlate||m==ShoePlate||m==WorksPlate){
            int idx=m==FacePlate?0:m==ShoePlate?1:2;
            V plate=atlas.get(idx,u,v);
            float value=lum(plate)/245.f;
            if(!idx)value=mix(value,dots(51*u,51*v,value),.557f);
            col=mix(ink,mix(cream,paper,sat(u+v)),value);
            if(u>.979f+.011f*fibre||v>.982f+.021f*fibre)col=ivory;
        }
        if(m==News||m==Letter){
            float yy=v*(abs(p.z)>1?57.f:17.f);
            float line=floorf(yy);
            float xx=u*28;
            float glyph=floorf(xx);
            float r=noise(line,glyph);
            float inked=S(.13f,.07f,abs(frac(xx)-.373f));
            if(r>.47f)inked=max(inked,S(.12f,.063f,abs(frac(xx)-.647f)));
            if(r>.261f&&abs(frac(yy)-.412f)<.11f)inked=max(inked,S(.352f,.28f,abs(frac(xx)-.5f)));
            if(frac(yy)>.76f||frac(xx)>.876f||u<.054f||u>.918f-.183f*noise(line,23))inked=0;
            if(frac(u*2)<.085f)inked=0;
            if(fmodf(line+1,15.f)<1)inked=frac(yy)<.353f&&u>.049f&&u<.89f;
            col=mix(paper,ink,.766f*inked);
        }
        if(m==Cheek||m==Hair||m==Head||m==Suit||m==Coat||m==Metal||m==Wood){
            float shade=sat(lum(col)*l/241.f);
            float a=x*1024.f/s.W,b=y*1024.f/s.W;
            float t=dots(a*.236f,b*.236f,shade);
            float hatched=frac(.192f*a+.087f*b+.09f*sn(a*.35f))<shade?1:0;
            V warm=mix(ink,ivory,m==Cheek?mix(shade,t,.51f):mix(shade,hatched,.427f));
            col=mix(col,warm,.771f);
        }
        if(m==Award)l*=1.08f;
        if(m==Red)l=.724f+.293f*l;
        if(m==Wall)col=mix(col,cream,.243f);
        float rough=.031f*fibre+.042f*randpm(x,y)+.028f*n2(x*.17f,y*.21f);
        return col*(l+rough)+V(4,2,0);
    }
};
void run(Stage&s){
    static Plates atlas;
    Blow a(s.t);
    float t=s.t,arc=S(.377f,.737f,t);
    V focus={-.019f+.264f*arc,1.209f+.059f*a.raise+.256f*arc-.109f*g(t,.451f,.084f),-.043f};
    float d=2.911f+.153f*sn(5*t)-1.461f*S(.502f,.816f,t);
    V eye=focus+V(-.448f+.722f*S(.093f,.86f,t),.192f+.379f*sn(pi*t),d);
    s.cam=View(s.W,s.H,eye,focus,1.073f,Y+X*(.011f-.11f*a.kick));
    office(s,a);bureaucracy(s,a);notary(s,a);official(s,a);medal(s,a);
    Tabloid lab{s,atlas};s.shadows(1536,lab.key*14+Y,Y,3.431f);
    s.develop([&](Surface a,int x,int y){return lab.develop(a,x,y);});
}
}
