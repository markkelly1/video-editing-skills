#pragma once
#include "figure.hpp"
namespace dynamo{
using namespace art;
enum {Skin=1,Hair,Eye,Chrome,FrameTube,Chain,Rim,Tyre,Spoke,Crank,Shoe,Pedal,Tape,Seat,Kit,Zip,Bib,Panel,Cap,
    Goggles,Gum,Sock,Flesh,Glove,Bolt,Arm,Jaw,Pin,Seam,
    Track=100,Board,Pole,Riser,Rail,Crowd,Hatch,Canopy,Standard,Bulb,Sign,Infield,
    RimPlane=150,HubPlane,KneePlane,Trochanter,ShoePlane,Shoulder,RailPlane,Streak};
const V white=rgb(0xffefc4),light=rgb(0xf7da8e),zinc=rgb(0xc9d0b6),
    gold=rgb(0xf6b016),sulphur=rgb(0xffdc26),orange=rgb(0xff6915),red=rgb(0xe72f17),wine=rgb(0x972628),tan=rgb(0xd68a44),
    black=rgb(0x121322),ink=rgb(0x1a2337),slate=rgb(0x253553),blue=rgb(0x1f599d),cobalt=rgb(0x184caf),cyan=rgb(0x60a4b1),
    smoke=rgb(0x988273),brick=rgb(0x994126),violet=rgb(0x402551),bronze=rgb(0x783c29);
constexpr float radius=17.31f,bank=.611f,rim=.339f,duration=143/24.f;
inline float race(float t,bool inside){
    float n=t-.431f;
    return (t-.5f)*63.91f+(inside?-.891f+.28f*S(.535f,.662f,t)+2.945f*(n+sqrt(n*n+.00226f)):.546f);
}
inline float lane(bool in){return in?-.483f:.773f;}
inline Frame tangent(float along,float r){
    float a=along/radius;
    V out(-sn(a),0,cs(a)),forward(-cs(a),0,-sn(a));
    V across=out*cs(bank)+Y*sn(bank),up=Y*cs(bank)-out*sn(bank);
    return {out*radius+across*r,across,up,forward};
}
inline V wheel(float a){return V(0,cs(a),sn(a));}
inline float travelled(float t,bool in){return race(t,in)*(1+lane(in)*cs(bank)/radius);}
struct Rider{
    float t;
    bool inside;
    Frame road,bike,chest,head;
    float arc,spin,phase,lift,reach,effort;
    V hip,crank;
    V front,rear;
    struct LegRig{V hip,knee,ankle,pedal;Frame boot;} leg[2];
    struct ArmRig{V shoulder,elbow,wrist; } arm[2];
    Rider(float t,bool inside):t(t),inside(inside){
        arc=race(t,inside);
        road=tangent(arc,lane(inside));
        float metres=travelled(t,inside);
        spin=metres/rim;
        phase=(metres-travelled(.599f,true))/(rim*(inside?3.44f:3.271f))+pi*.5f+(inside?0:.471f);
        lift=inside?S(.299f,.479f,t):0;
        effort=sn(phase);
        float camber=.052f+.061f*S(.492f,.767f,t)+(inside?.097f:.069f)*cs(phase)*(.436f+.721f*lift);
        bike=road.child(pose({},0,0,camber));
        front=bike(0,rim,.557f);rear=bike(0,rim,-.487f);
        crank=bike(0,.278f,0);
        float stroke=.017f*cs(phase*2);
        hip=bike(.049f*cs(phase),1.016f+.083f*lift+stroke,-.181f+.169f*lift+.023f*sn(phase));
        float dip=.893f+.021f*lift+.052f*cs(2*phase);
        chest=pose({},0,dip,.051f*sn(phase));
        chest=bike.child(chest);chest.p=hip;
        V centre=chest(0,.619f,.013f);
        head=bike.child(pose({},inside?-.074f:-.171f-.913f*window(.286f,.432f,.552f,.696f,t),.314f+.044f*cs(phase)+.159f*lift,.021f*sn(phase)));
        head.p=centre;
        for(int j=0;j<2;j++){
            int k=j*2-1;
            auto &a=leg[j];
            float angle=phase+j*pi;
            a.hip=hip+bike.x*(.088f*k);
            a.pedal=crank+bike.dir(wheel(angle)*.175f+X*(.112f*k));
            a.boot=bike.child(pose({},-.024f*k,.131f+.176f*sn(angle-.369f)));
            a.boot.p=a.pedal-a.boot.dir({0,-.019f,.113f});
            a.ankle=a.boot(0,.061f,.023f);
            a.knee=ik(a.hip,a.ankle,bike.z+bike.x*(.116f*k),.475f,.459f);
            auto &b=arm[j];
            b.shoulder=chest(.179f*k,.438f,.017f);
            b.wrist=bike(.188f*k,.712f,.546f);
            b.elbow=ik(b.shoulder,b.wrist,-bike.z-Y*.233f+bike.x*k*.529f,.374f,.354f);
        }
    }
};
struct Peloton{
    Stage&s;
    const Rider&r;
    V base,flash,metal;
    Peloton(Stage&s,const Rider&r):s(s),r(r){
        base=r.inside?red:cobalt;flash=r.inside?sulphur:white;metal=r.inside?gold:cyan;
    }
    void cycleWheel(V p,bool front){
        Frame f=r.bike;f.p=p;
        Local mounted(s,f);
        auto hoop=[&](float major,float minor,int m,V c){
            s.grid(82,10,m,[&](float u,float v){
                float a=tau*u,b=tau*v;
                return Point(wheel(a)*(major+minor*cs(b))+X*minor*sn(b),c,u,v);
            },true,true);
        };
        hoop(rim-.017f,.017f,Tyre,black);hoop(rim-.044f,.014f,Rim,metal);
        for(int k:{-1,1})s.grid(74,3,Rim,[&](float u,float v){
            return Point(wheel(tau*u)*(.27f+.037f*v)+X*(k*(.009f+.007f*v)),v<.26f?white:slate,u,v);
        },true);
        for(int i=0;i<18;i++){
            float a=r.spin+tau*i/18;
            V p=wheel(a)*.023f+X*(i%2?.032f:-.032f);
            V q=wheel(a+.277f)*.289f;
            cylinder(s,p,q,.0021f,.0013f,i%3?slate:light,Spoke,5);
        }
        if(!front)for(int i=0;i<3;i++)s.grid(11,7,Panel,[&](float u,float v){
            float phi=r.spin+i*tau/3+.581f*v+u*(1.196f-.651f*v);
            return Point(wheel(phi)*(.032f+v*.239f),v<.71f?ink:base,u,v);
        });
        cylinder(s,-X*.069f,X*.069f,.029f,.029f,zinc,Chrome,16);
        orb(s,-X*.074f,gray(.022f),flash,Bolt,10);
    }
    void cycle(){
        cycleWheel(r.front,true);cycleWheel(r.rear,false);
        Local local(s,r.bike);
        V crank={0,.278f,0},tube={0,.821f,-.143f},head={0,.748f,.398f},rear={0,rim,-.487f},front={0,rim,.557f};
        cylinder(s,tube,crank,.024f,.036f,base,FrameTube,11);
        cylinder(s,tube,head,.028f,.022f,metal,FrameTube,11);
        cylinder(s,crank,head-Y*.079f,.033f,.027f,flash,FrameTube,11);
        cylinder(s,head+Y*.046f,head-Y*.117f,.028f,.024f,zinc,Chrome,10);
        cylinder(s,tube,{0,.923f,-.179f},.018f,.017f,zinc,Chrome,10);
        orb(s,{0,.934f,-.166f},{.071f,.022f,.134f},ink,Seat,16);
        cylinder(s,head+Y*.036f,{0,.833f,.527f},.019f,.015f,black,Chrome,10);
        cylinder(s,{-.203f,.833f,.526f},{.203f,.833f,.526f},.015f,.015f,black,Tape,11);
        for(int k:{-1,1}){
            V a=rear+X*(.061f*k);
            for(V q:{crank,tube})cylinder(s,a,q,.013f,.018f,metal,FrameTube,9);
            cord(s,[&](float u){return cubic(front+X*(.061f*k),{.052f*k,.397f,.479f},{.039f*k,.561f,.436f},head-Y*.097f,u);},.013f,.021f,base,FrameTube,15,9);
            cord(s,[&](float u){
                float a=4.519f*u;
                return V(.191f*k,.752f+.081f*cs(a),.526f+.078f*sn(a));
            },.018f,.018f,black,Tape,15,8);
            cylinder(s,crank+V(.074f*k,0,0),r.bike.inverse(r.leg[k>0].pedal),.016f,.012f,black,Crank,9);
            cylinder(s,r.bike.inverse(r.leg[k>0].pedal),r.bike.inverse(r.leg[k>0].pedal)+X*.061f*k,.021f,.019f,slate,Pedal,8);
            s.stick(crank+V(-.061f,.102f*k,0),rear+V(-.061f,.037f*k,0),.007f,ink,Chain,6);
        }
        for(int i=0;i<6;i++)s.stick(crank-X*.067f,crank-X*.067f+wheel(r.phase+i*tau/6)*.105f,.009f,metal,Crank,7);
        cord(s,[&](float u){return crank-X*.067f+wheel(tau*u)*.106f;},.009f,.009f,black,Chain,30,7);
    }
    void limbs(int i){
        int k=i*2-1;
        auto a=r.leg[i];auto b=r.arm[i];
        V hem=mix(a.hip,a.knee,.608f);
        limb(s,a.hip,hem,r.bike.x,.117f,.088f,.014f,ink,Bib,14);
        limb(s,hem,a.knee,r.bike.x,.084f,.061f,.006f,tan,Flesh,15);
        cylinder(s,mix(a.hip,hem,.819f),hem,.098f,.094f,base,Panel,15);
        cylinder(s,mix(a.hip,hem,.831f),mix(a.hip,hem,.884f),.101f,.1f,white,Seam,14);
        orb(s,a.knee,gray(.064f),tan,Flesh,17);
        limb(s,a.knee,a.ankle,r.bike.x,.057f,.031f,.019f,tan,Flesh,14);
        cylinder(s,a.ankle,mix(a.ankle,a.knee,.329f),.045f,.055f,white,Sock,13);
        cylinder(s,mix(a.ankle,a.knee,.279f),mix(a.ankle,a.knee,.327f),.055f,.055f,base,Seam,13);
        orb(s,a.boot(0,.018f,.071f),{.052f,.053f,.143f},black,Shoe,18,a.boot);
        orb(s,a.boot(0,-.021f,.083f),{.052f,.019f,.144f},metal,Chrome,13,a.boot);
        for(int j=0;j<3;j++)arc(s,a.boot(-.047f,.012f,.05f+.029f*j),a.boot(0,.107f,.053f+.029f*j),a.boot(.047f,.012f,.05f+.029f*j),.007f,flash,Tape,6);
        V cuff=mix(b.shoulder,b.elbow,.461f);
        orb(s,b.shoulder,gray(.081f),base,Kit,16);
        limb(s,b.shoulder,cuff,r.chest.z,.078f,.068f,.008f,base,Kit,14);
        cylinder(s,mix(b.shoulder,cuff,.726f),cuff,.076f,.073f,flash,Seam,13);
        limb(s,cuff,b.elbow,r.chest.x,.064f,.041f,.009f,tan,Arm,13);
        limb(s,b.elbow,b.wrist,r.chest.x,.042f,.026f,.009f,tan,Arm,14);
        orb(s,b.elbow,gray(.044f),tan,Arm,13);
        orb(s,b.wrist,{.047f,.044f,.057f},ink,Glove,14,r.bike);
        for(int j=0;j<4;j++){
            V p=r.bike(.19f*k,.719f+j*.019f,.591f);
            orb(s,p,{.038f,.011f,.016f},j%3?slate:flash,Tape,9,r.bike);
        }
    }
    void jersey(){
        Local local(s,r.chest);
        auto body=[&](float a,float v,float gap=0.f){
            float w=knots(v,{.089f,.178f,.17f,.147f,.133f,.139f,.169f,.203f,.224f,.162f,.073f});
            float d=knots(v,{.049f,.139f,.13f,.112f,.105f,.134f,.131f,.13f,.111f,.101f,.06f});
            return V((w+gap)*sn(a),-.089f+.611f*v,(d+gap)*cs(a)-.024f*sn(v*pi));
        };
        s.grid(29,24,Kit,[&](float u,float v){return Point(body(tau*u,v),v<.343f?ink:base,u,v);},true);
        for(int j=0;j<4;j++){
            s.grid(26,4,Panel,[&](float u,float v){
                float a=tau*u,h=.114f*j+.381f+.076f*cs(a)+v*(j==1?.098f:.045f);
                return Point(body(a,h,.004f),j==1?flash:j==3?white:ink,u,v);
            },true);
        }
        s.grid(4,13,Zip,[&](float u,float v){return Point(body(.044f*(2*u-1),.381f+.586f*v,.008f),ink,u,v);});
    }
    void masque(){
        limb(s,r.chest(0,.413f,0),r.head(0,-.034f,-.028f),r.bike.x,.091f,.068f,.005f,tan,Skin);
        Face racer;racer.femme=false;
        racer.hair=black;racer.skin=tan;racer.blush=brick;
        racer.grin=-.38f;racer.open=.47f+.144f*r.lift;racer.lift=-.75f;
        racer.sculpt(s,r.head,44);
        Local l(s,r.head);
        // The parted jaw pulls open a little at peak force.
        float breath=.009f+.008f*r.lift+.003f*cs(2*r.phase);
        s.grid(17,6,Jaw,[&](float u,float v){
            float q=2*u-1;
            V p(.023f*q,-.061f-.004f*q*q-breath*v*sqrt(pos(1-q*q)),.107f-.008f*q*q-.006f*v);
            return Point(p,v<.24f?white:v>.96f?brick:black,u,v);
        });
        for(int k:{-1,1}){
            orb(s,{.01f*k,-.041f,.117f},{.004f,.003f,.004f},black,Jaw,8);
            arc(s,{.019f*k,-.063f,.099f},{.028f*k,-.063f,.092f},{.03f*k,-.056f,.09f},.002f,bronze,Jaw,5);
        }
        // Racing leathers are built in overlapping gores. Each seam rides proud of the shell.
        auto casque=[&](float u,float v,float d){
            float a=u*tau;
            float h=mix(-.541f,.374f,S(-.887f,.987f,cs(a)))+.071f*cs(2*a);
            float b=mix(h,1.571f,v);
            float q=max(0.f,-cs(a)*cs(b));
            return V((.103f+d)*sn(a)*cs(b),(.163f+d)*sn(b)+.004f,(.137f+d)*cs(a)*cs(b)-.015f-.057f*q*q);
        };
        for(int i=0;i<14;i++)s.grid(7,14,Cap,[&](float u,float v){
            float d=.008f*sn(u*pi)*cs(v*1.571f);
            V c=(i==0||i==13||i==6||i==7)?flash:i==2||i==11?ink:base;
            return Point(casque((i+u)/14,v,d),u<.031f?black:c,u,v);
        });
        for(int k:{-1,1}){
            V p={k*.085f,.049f,.032f};
            cord(s,[&](float u){return cubic(p,{.071f*k,-.097f,.029f},{.044f*k,-.128f,.049f},{0,-.131f,.057f},u);},.008f,.007f,ink,Tape,11);
            cord(s,[&](float u){return cubic(V{.097f*k,.037f,-.037f},{.098f*k,-.021f,-.044f},{.066f*k,-.074f,-.009f},{.062f*k,-.084f,.03f},u);},.006f,.005f,ink,Tape,10);
        }
        s.grid(24,7,Goggles,[&](float u,float v){
            float x=2*u-1;
            float h=.041f-.074f*v+.018f*g(x,0,.138f)*v+.019f*x*x*v;
            V p((.104f-.009f*v)*sn(x*1.427f),h,.124f*cs(x*1.427f)+.011f*sn(v*pi));
            return Point(p,v<.07f||v>.937f?flash:ink,u,v);
        });
        for(int k:{-1,1})orb(s,{.092f*k,.023f,.023f},{.012f,.014f,.016f},metal,Bolt,12);
    }
    void draw(){
        cycle();jersey();limbs(0);limbs(1);masque();
    }
};
struct Car{
    View cam;
    float arc;
    V sun;
    Car(int w,int h,const Rider&a,const Rider&b){
        float t=a.t,drive=S(.163f,.59f,t),pass=S(.681f,.846f,t),dive=S(.803f,.949f,t),sprint=S(.844f,.987f,t);
        arc=a.arc+mix(mix(.796f,.371f,drive)-.684f*S(.557f,.713f,t),2.21f,pass)-sprint*2.098f;
        float crossTrack=mix(mix(-3.884f,-3.084f,drive),-.721f,pass)+.56f*sq(sn(pi*pass))*(-1.f);
        Frame c=tangent(arc,crossTrack);
        V eye=c.p+Y*(mix(-.054f+.595f*S(.408f,.619f,t)-.23f*cs(13.2f*t)*S(.512f,.289f,t),-.177f,pass)-c.p.y);
        Frame z=tangent(arc,lane(true));
        eye=mix(eye,z(-.209f,-.276f,0),dive);
        V focus=mix(a.road(0,.817f,.052f),b.road(0,.747f,.183f),.458f-.232f*drive-.226f*pass);
        focus=mix(focus,a.bike(0,.582f,.249f),dive);
        float lens=.628f-.118f*drive-.157f*window(.631f,.771f,.788f,.827f,t)-.017f*window(.315f,.536f,.754f,.82f,t)+.046f*pass-.144f*dive-.051f*window(.741f,.775f,.799f,.824f,t);
        V up=unit(mix(Y,z.y,.193f+.414f*pass+.393f*dive)+z.z*(1.164f*sprint-.174f*(1.f-pass)));
        cam=View(w,h,eye,focus,lens,up);
        sun=unit(a.road.y*.726f+Y*.428f+a.road.z*.558f+V(-.286f,.112f,.412f));
    }
};
struct Bank{
    Stage&s;
    float t;
    float arc;
    Bank(Stage&s,float arc):s(s),t(s.t),arc(arc){}
    void raceway(){
        // A glass window in the final stretch admits a view from below the boards.
        constexpr float start=22.72f,end=38.2f;
        auto sector=[&](float lo,float hi,float inner,float outer){
            s.grid(int((hi-lo)*4+1),6,Track,[&](float u,float v){
                float r=mix(inner,outer,v),l=mix(lo,hi,u);
                return Point(tangent(l,r).p,light,l,r);
            });
        };
        sector(-radius*pi,start,-4.31f,2.516f);
        sector(start,end,-4.31f,-1.498f);sector(start,end,.553f,2.516f);
        sector(end,radius*pi,-4.31f,2.516f);
        for(float r:{-1.498f,.553f}){
            s.grid(32,1,Hatch,[&](float u,float v){
                return Point(tangent(mix(start,end,u),r)(0,-.076f*v),slate,u,v);
            });
            cord(s,[&](float u){return tangent(mix(start,end,u),r)(0,-.061f,0);},.015f,.015f,white,Hatch,32);
        }
        for(float x:{start,end})s.stick(tangent(x,-1.498f)(0,-.031f),tangent(x,.553f)(0,-.031f),.033f,zinc,Hatch);
        for(int i:{0,1})s.grid(200,i?35:1,Infield,[&](float u,float v){
            V p=tangent((u-.5f)*radius*tau,-4.31f).p;
            V q=p*V(.000001f,1,.000001f);
            if(!i)q=p-Y*.097f;
            return Point(mix(p,q,v),i?ink:cyan,u,v);
        },true);
    }
    void rostrum(){
        auto path=[&](float x,float r,float h){
            Frame f=tangent(x,2.516f);
            V out=unit(f.p*V(1,0,1));
            return f.p+out*r+Y*h;
        };
        auto rim=[&](float r,float h,float r2,float h2,int m,V c){
            s.grid(200,1,m,[&](float u,float v){
                float x=(u-.5f)*radius*tau;
                return Point(path(x,mix(r,r2,v),mix(h,h2,v)),c,x,v);
            },true);
        };
        rim(0,0,0,.328f,Board,white);
        rim(0,.328f,0,.598f,Sign,red);
        rim(0,.598f,0,.701f,Board,slate);
        for(float y:{.774f,.977f})cord(s,[&](float u){return path((u-.5f)*radius*tau,0,y);},.029f,.029f,y>.8f?white:gold,Rail,208,7);
        for(int j=0;j<6;j++){
            float y=.173f+j*.329f,d=.11f+j*.612f;
            rim(d,y,d+.612f,y,Riser,j%2?ink:slate);
            rim(d+.612f,y,d+.612f,y+.329f,Riser,j%2?cyan:blue);
        }
        rim(3.782f,2.147f,3.782f,2.891f,Riser,blue);
        rim(3.782f,2.891f,3.782f,3.063f,Board,white);
        for(int i=0;i<36;i++){
            float w=radius*tau/36,x=w*i;
            s.stick(path(x,0,.659f),path(x,0,1.004f),.031f,slate,Rail,7);
            s.stick(path(x,-.028f,.652f),path(x,-.028f,.71f),.052f,gold,Rail,7);
            V p=path(x,3.783f,2.014f),q=path(x+.863f,3.783f,5.152f);
            s.stick(p,q,.079f,slate,Pole,6);
            s.stick(mix(p,q,.394f),path(x+.471f,1.382f,4.873f),.063f,blue,Pole,5);
            s.stick(q,path(x+.471f,1.382f,4.873f),.037f,white,Pole,6);
            s.grid(4,3,Canopy,[&](float u,float v){
                return Point(path(x+w*u+.471f+.392f*v,1.382f+2.401f*v,4.873f+.279f*v+.329f*sn(pi*u)*(1-v)),i%3==0?blue:cyan,u,v);
            });
            for(int j=0;j<2;j++){
                V k=path(x+w*j*.5f+.471f,1.382f,4.841f);
                orb(s,k,{.147f,.061f,.147f},white,Bulb,8);
            }
            if(i%2==0){
                V m=q+Y*(1.137f+1.263f*noise(i,8));
                s.stick(q,m,.023f,slate,Pole,6);
                s.grid(10,4,Standard,[&](float u,float v){
                    float y=(m-q).y+5.152f;
                    return Point(path(x+.863f-1.776f*u,3.783f+.244f*u*sn(7*u+t*27+i),y-.763f*v*(1-.82f*u)+.179f*sn(u*4+i)*u),i%4?red:gold,u,v);
                });
            }
        }
        for(int j=0;j<6;j++)for(int i=0;i<201;i++){
            float h=.173f+j*.329f,d=.362f+j*.612f,x=(i+.411f*noise(i,j))*radius*tau/201;
            float diff=abs(remainderf(x-arc,radius*tau));
            if(diff>29.f || i%12==0 ||noise(i,j,1)<.17f)continue;
            V p=path(x,d,h),e=unit(p*V(1,0,1)),z=tangent(x,0).z;
            float height=.63f+.219f*noise(i,j,2);
            V a=p+Y*height-e*.129f+z*(.117f*sn(i*j+2*t));
            V c=std::array<V,7>{ink,blue,slate,smoke,cyan,white,wine}[int(7*noise(i,j,3))];
            s.grid(6,3,Crowd,[&](float u,float v){
                float r=v<.25f?.151f:v<.5f?.177f:v<.86f?.236f:.069f;
                return Point(mix(p,a,v)+z*(r*sn(tau*u))+e*(r*.665f*cs(tau*u)),c,u,v);
            },true);
            orb(s,a+Y*.055f,{.093f,.142f,.091f},noise(i,j,4)<.8f?ink:gold,Crowd,6);
            if(noise(i,j,5)>.667f)for(int k:{-1,1}){
                V wrist=a+Y*(.218f+.121f*sn(t*19+i))+z*(.247f*k+.073f*sn(i+16*t))-e*.249f;
                V elbow=mix(a-Y*.198f+z*.118f*k,wrist,.487f)+z*.078f*k;
                s.stick(a-Y*.198f+z*.118f*k,elbow,.046f,c,Crowd,5);
                s.stick(elbow,wrist,.033f,c,Crowd,5);
                orb(s,wrist,{.057f,.071f,.053f},i%2?tan:ink,Crowd,5);
            }
        }
    }
};
// A point in each row is a material point at one older instant, not a duplicated rider.
// Subdividing across time lets the wheel leave a cycloid and the knee open a weighted fan.
struct Vortex{
    Stage&outer;Stage&inner;
    float time;
    Vortex(Stage&outer,Stage&inner,float t):outer(outer),inner(inner),time(t){}
    void wheels(const Rider&r){
        V jersey=r.inside?red:cobalt;
        V edge=r.inside?gold:cyan;
        constexpr int steps=12;
        for(int j=0;j<2;j++)for(int i=0;i<9;i++){
            float a=tau*i/9+.097f*j-.157f;
            float rate=abs(cs(.5f*a));
            float impulse=.644f+.356f*sq(r.effort);
            float dt=(.026f+.043f*rate)*(.883f+.112f*sn(i*21+j*3))*impulse;
            V pigment=std::array<V,9>{white,edge,jersey,blue,light,cyan,white,jersey,edge}[(i+2*j)%9];
            vector<Rider> past;
            for(int k=0;k<=steps;k++)past.emplace_back(time-dt*k/(steps*duration),r.inside);
            float span=(.167f+.625f*rate)*(.886f+.361f*sn(i*3+1.83f*j));
            float width=.571f+.337f*sn(7.67f*i+1.416f*j);
            outer.grid(9,steps,RimPlane,[&](float u,float v){
                auto&q=past[int(v*steps+.5f)];
                V p=j?q.rear:q.front;
                float b=a+(q.spin-r.spin)+width*(u-.5f)*(1.f-.914f*v);
                float radius=.315f+v*span*(.387f+u*.418f)*rate*impulse;
                float lean=-.03f-v*(.069f+.21f*rate);
                V l=p+q.bike.dir(wheel(b)*radius+X*lean);
                return Point(l,pigment,u,v);
            });
            // Stretch the hot upper tangent high enough to score the parapet.
            // The tensile extension follows the distance rolled by the rubber.
            if(i==2||i==1)inner.grid(8,steps,Streak,[&](float u,float v){
                auto&q=past[int(v*steps+.5f)];
                V p=j?q.rear:q.front;
                float shift=r.spin-q.spin;
                float b=a-shift+.511f*(u-.5f)*(1-.833f*v);
                float radial=.32f+shift*rim*(i==1?1.176f:2.617f)*(.761f+.437f*u);
                V pos=p+q.bike.dir(wheel(b)*radial+X*(.021f+.561f*v));
                return Point(pos,i==2?edge:jersey,u,v);
            });
            if(i==3||i==4||i==5)continue;
            inner.grid(4,steps,HubPlane,[&](float u,float v){
                auto&q=past[int(v*steps+.5f)];
                V p=j?q.rear:q.front;
                float b=a+(q.spin-r.spin)*.739f;
                float radial=.047f+.253f*u+v*(.183f+.114f*rate)*impulse;
                V l=p+q.bike.dir(wheel(b)*radial+X*(-.029f+.009f*u-.129f*v));
                return Point(l,i%2?white:edge,u,v);
            });
        }
    }
    void limbs(const Rider&r){
        V base=r.inside?red:cobalt;
        V edge=r.inside?sulphur:cyan;
        float flex=abs(r.effort);
        constexpr int n=8;
        for(int i=0;i<2;i++){
            float amt=flex*flex*(3-2*flex);
            float dt=(.069f+.032f*(i?-1:1)*r.effort)*amt;
            if(dt<.001f)continue;
            vector<Rider> past;
            for(int k=0;k<=n;k++)past.emplace_back(time-dt*k/(n*duration),r.inside);
            for(int w=0;w<3;w++)inner.grid(7,n,w==0?KneePlane:w==1?Trochanter:ShoePlane,[&](float u,float v){
                auto&q=past[int(v*n+.5f)];
                auto&b=q.leg[i];
                float k=i?1:-1;
                V start=w==0?b.knee:w==1?b.hip:b.ankle;
                V stop=w==0?b.ankle:w==1?b.knee:b.boot(0,.013f,.211f);
                V p=mix(start,stop,u*(1-v)+v*(w==0?.911f:w==1?.836f:.126f));
                p+=q.bike.x*k*((w==1?.089f:.059f)+v*.161f*amt);
                V c=w==2?white:w==1?base:edge;
                return Point(p,c,u,v);
            });
        }
        // Pressure over the back and the bent elbow runs on while each pedal changes direction.
        for(int j=0;j<4;j++){
            float dt=j==1?.052f:.083f-.011f*j;
            vector<Rider> past;
            for(int k=0;k<=n;k++)past.emplace_back(time-dt*k/(n*duration),r.inside);
            outer.grid(5,n,Shoulder,[&](float u,float v){
                auto&q=past[int(v*n+.5f)];
                V a=q.chest(-.148f,.451f,-.072f),b=q.chest(-.115f,.089f,-.095f);
                if(j==1){a=q.arm[0].elbow;b=q.arm[0].wrist;}
                if(j==2){a=q.head(-.037f,.126f,-.037f);b=q.head(-.068f,.027f,-.129f);}
                if(j==3){a=q.hip;b=q.leg[0].hip-q.bike.y*.119f;}
                V p=mix(a,b,u*(1-v)+v*.699f);
                p-=q.bike.x*(.047f+.116f*v);
                p+=q.bike.y*(v*(j==0?.483f:j==2?.111f:j==1?.047f:.158f));
                V c=std::array<V,4>{base,white,edge,slate}[j];
                return Point(p,c,u,v);
            });
        }
    }
    void boards(const Car&car){
        float dt=.129f;
        float last=time-dt/duration;
        Rider a(last,true),b(last,false);
        Car before(outer.W,outer.H,a,b);
        float travelled=car.arc-before.arc;
        for(int j=0;j<4;j++)for(int i=-10;i<11;i++){
            float r=std::array<float,4>{2.508f,1.445f,.09f,-1.637f}[j];
            float pitch=j==0?2.613f:2.024f;
            float offset=pitch*(i+.327f*j)+.489f*sn(.9f*j+i);
            float height=j==0?.464f:.004f;
            float width=.16f+.283f*noise(i,j,6);
            V c=std::array<V,4>{white,blue,orange,gold}[(j+33+abs(i))%4];
            outer.grid(2,7,RailPlane,[&](float u,float v){
                float step=offset-travelled*(v*(1.242f+noise(i,j,2))-.5f);
                float out=u*(1-v)*width;
                Frame h=tangent(car.arc+step,r-out);
                float rise=j==0?out+.977f*v:.017f*v;
                return Point(h(0,height+rise),c,u,v);
            });
        }
    }
    void make(const Car&car,const Rider&a,const Rider&b){
        outer.cam=car.cam;inner.cam=car.cam;
        for(auto r:{a,b}){wheels(r);limbs(r);}
        boards(car);
        outer.raster<false>();inner.raster<false>();
    }
    static V blade(const Stage&g,Hit d,V under){
        auto h=g.surface(d);
        float u=h.u,v=h.v;
        float w=abs(2*u-1);
        V pigment=h.c;
        float fold=u*.73f+v*.46f;
        float brushed=frac(v*7+.585f*u);
        float line=S(.92f,.966f,w);
        float flare=pos(dot(h.n,h.view));
        float alpha=.598f-.307f*v+.052f*flare;
        if(h.mat==Streak)alpha=.362f-.094f*v;
        if(h.mat==RailPlane)alpha=.386f-.227f*v;
        if(h.mat==HubPlane)alpha=.334f-.204f*v;
        if(h.mat==Shoulder)alpha=.683f-.261f*v;
        if(h.mat==RimPlane){
            if(u>.69f&&u<.77f)pigment=mix(pigment,ink,.434f);
            if(fold<.384f)pigment=mix(pigment,light,.247f);
        }
        pigment*=.83f+.286f*fold+.227f*flare+.081f*brushed;
        if(h.mat==KneePlane||h.mat==Trochanter||h.mat==ShoePlane){
            if(w<.76f&&w>.494f)pigment*=.693f;
            alpha+=.126f;
        }
        if(h.mat!=RailPlane){
            pigment=mix(pigment,u>.5f?white:slate,line*.817f);
            alpha+=.129f*line;
        }
        return mix(under,pigment,sat(alpha));
    }
    V glaze(Hit solid,int i,V c)const{
        Hit a=outer.hits[i],b=inner.hits[i];
        if(a.depth<=solid.depth&&b.depth<=solid.depth)return c;
        if(a.depth< b.depth){
            if(a.depth>solid.depth)c=blade(outer,a,c);
            c=blade(inner,b,c);
        }else{
            if(b.depth>solid.depth)c=blade(inner,b,c);
            c=blade(outer,a,c);
        }
        return c;
    }
};
// The painted mark has a direction. In the building it follows the velocity projected by
// the dolly. On the riders it turns with the dominant contour, splitting light and cool paint.
struct Division{
    Stage&s;
    int w,h;
    vector<int> kind;
    vector<V> motion;
    Division(Stage&s):s(s),w(s.w),h(s.h),kind(w*h,0),motion(w*h){}
    void travel(const Vortex&v){
        float t=s.t-.147f/143.f;
        Rider a(t,true),b(t,false);
        Car old(s.W,s.H,a,b);
        vector<V> orig=s.color;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int k=y*w+x;
            int j=(y*s.ss+1)*s.W+x*s.ss+1;
            Hit d=s.hits[j];
            if(!s.control&&(max(v.outer.hits[j].depth,v.inner.hits[j].depth)>d.depth)){
                kind[k]=RimPlane;
                continue;
            }
            if(d.t<0)continue;
            int m=s.tri[d.t].mat;
            kind[k]=m;
            if(m<100)continue;
            float xx=x*s.ss+1.5f,yy=y*s.ss+1.5f;
            V ray={(xx-s.cam.w2)/s.cam.lens,(s.cam.h2-yy)/s.cam.lens,-1};
            V at=s.cam.f(ray/d.depth);
            V q=old.cam.screen(at);
            V delta((q.x-xx)/s.ss,(q.y-yy)/s.ss);
            float travel=len(delta);
            if(travel<.67f)continue;
            motion[k]=delta/travel;
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int k=y*w+x;
            int m=kind[k];
            if(m<100||m>=150||dot(motion[k],motion[k])<.6f)continue;
            // A short exposure softens the passing seats. Keep the leading edge of the blade.
            V c=orig[k];float total=1;
            V step=motion[k]*(w/1024.f*(m==Track?1.46f:2.192f));
            for(int i=-5;i<=5;i++){
                if(!i)continue;
                float xx=x+i*step.x,yy=y+i*step.y;
                int px=int(xx+.5f),py=int(yy+.5f);
                if(px<0||px>=w||py<0||py>=h)continue;
                int z=px+py*w;
                if(kind[z]<100||kind[z]>=150)continue;
                float weight=.857f-.084f*abs(i);
                c+=orig[z]*weight;total+=weight;
            }
            s.color[k]=mix(orig[k],c/total,m==Track?.576f:.746f);
        }
    }
    void lay(float pitch,float blade,float width,int seed){
        float scale=w/1024.f;
        float cell=max(1.18f,pitch*scale);
        int a=w/cell+1,b=h/cell+1;
        vector<V> base=s.color;
        auto value=[&](int x,int y){return lum(base[clamp(x,0,w-1)+w*clamp(y,0,h-1)]);};
        for(int j=0;j<b;j++)for(int i=0;i<a;i++){
            int unique=j*9419+i+seed;
            float cx=(i+noise(unique,13))*cell,cy=(j+noise(unique,2))*cell;
            int x=int(cx),y=int(cy);
            if(x>=w||y>=h)continue;
            int z=y*w+x,m=kind[z];
            float angle=.33f+.28f*sn(cy*.019f/scale-cx*.003f/scale);
            V axis=motion[z];
            if(dot(axis,axis)<.47f){
                int k=max(1,int(cell*.592f));
                float dx=value(x+k,y)-value(x-k,y)+.41f*(value(x+2*k,y)-value(x-2*k,y));
                float dy=value(x,y+k)-value(x,y-k)+.41f*(value(x,y+2*k)-value(x,y-2*k));
                axis=unit(V(-dy+8*cs(angle),dx+8*sn(angle)));
            }
            if(axis.x<0)axis=-axis;
            axis=roll(axis,.224f*randpm(unique,14));
            V across(-axis.y,axis.x);
            bool detail=m<100&&m!=0;
            bool fine=m==Skin||m==Hair||m==Jaw||m==Goggles||m==Spoke||m==Shoe||m==Eye;
            float radius=max(.61f,blade*scale*(.83f+noise(unique,3)*.45f)*(fine?.49f:detail?.73f:1.f));
            float half=max(.501f,width*scale*(.716f+noise(unique,4)*.627f)*(fine?.628f:1.f));
            int dx=ceilf(abs(axis.x)*radius+half),dy=ceilf(abs(axis.y)*radius+half);
            float l=lum(base[z]);
            float strength=(detail?.493f:.689f)*(.796f+.341f*noise(unique,7));
            float d=randpm(unique,5);
            V warm=d>0?V(43,18,-5):V(7,21,48);
            V paint=chroma(base[z],1.038f)+warm*abs(d)*.594f+gray(randpm(unique,1)*22.9f-6.2f);
            float curl=randpm(unique,9)*.21f;
            float edge=.19f+.481f*noise(unique,8);
            for(int py=max(0,y-dy);py<=min(h-1,y+dy);py++)for(int px=max(0,x-dx);px<=min(w-1,x+dx);px++){
                V p(px+.5f-cx,py+.5f-cy);
                float u=dot(p,axis)/radius;
                if(abs(u)>1)continue;
                float v=dot(p,across)/half+curl*(1-u*u);
                float shape=1-.39f*u*u-abs(v);
                if(shape<-.08f)continue;
                int k=py*w+px;
                float t=abs(lum(base[k])-l);
                float opacity=strength*sat(2.38f*shape+.126f)*sat(1.12f-.81f*sq(u));
                opacity*=.077f+.879f*S(fine?29.f:67.f,4,t);
                float bristle=(v>=edge?5.f:v<-.292f?-9.f:0.f)+3.327f*sn(8*v+u);
                V drawn=paint+gray(bristle);
                s.color[k]=mix(s.color[k],drawn,opacity);
            }
        }
    }
    void paint(const Vortex&v){
        travel(v);
        lay(3.58f,8.21f,1.371f,12077);
        lay(2.42f,4.634f,.926f,74931);
    }
};
struct Enamel{
    Stage&s;
    const Car&car;
    V sun;
    float arcs[2];
    Frame f;
    Enamel(Stage&s,const Car&car,const Rider&a):s(s),car(car),sun(car.sun),arcs{race(s.t,false),race(s.t,true)},f(a.road){}
    V clear(int x,int y){
        V ray=unit(s.cam.f.dir(V(x+.5f-s.cam.w2,s.cam.h2-y-.5f,-s.cam.lens)));
        // The bank is a cone of revolution. Ray intersection keeps the transparent
        // inspection plate continuous exactly where the lens crosses the track.
        V eye=s.cam.f.p;
        float cot=cs(bank)/sn(bank),d0=radius+eye.y*cot,d1=ray.y*cot;
        float c=d0*d0-eye.x*eye.x-eye.z*eye.z;
        if(c>0 && s.t>.655f){
            float b=d0*d1-eye.x*ray.x-eye.z*ray.z,a=d1*d1-ray.x*ray.x-ray.z*ray.z;
            float det=b*b-a*c;
            if(det>0 && -b+sqrt(det)>.00001f){
                V p=eye+ray*(c/(-b+sqrt(det)));
                float x=-atan2f(p.x,p.z)*radius,r=p.y/sn(bank);
                if(x>22.716f&&x<38.204f&&r>-1.503f&&r<.558f){
                    V glass=wood({p,tangent(x,r).y,light,-ray,x,r,Track});
                    float shine=abs(dot(ray,tangent(x,r).y));
                    return mix(glass,cyan,.231f+.44f*S(.25f,0,shine));
                }
            }
        }
        V q=V(dot(f.z,ray),ray.y,dot(f.x,ray));
        float a=atan2f(q.x+.471f,q.z-.319f);
        float spoke=frac(2.397f*a);
        V sky=mix(white,cyan,S(.197f,.784f,q.y));
        sky=mix(sky,cobalt,S(.781f,1.09f,q.y));
        sky=mix(sky,light,spoke>.631f?.337f+.112f*spoke:.029f);
        sky=mix(sky,blue,S(.176f,-.091f,dot(f.y,ray))*S(.823f,.905f,s.t)*.821f);
        float flare=dot(ray,sun);
        return mix(sky,white*1.211f,S(.69f,.983f,flare));
    }
    V wood(Surface h){
        float x=h.u,r=h.v;
        int j=int(floorf(r*8.1f));
        float y=frac(r*8.1f),k=floorf(x*.214f+noise(j));
        float strip=frac(x*.214f+noise(j));
        float tint=.927f+.104f*randpm(j)+.045f*randpm(j,int(k),1);
        float scuff=.027f*sn(y*24.f+x*.769f+j)+.015f*sn(y*65.f+x*1.075f);
        V timber=mix(light,tan,.297f+.181f*sn(1.791f*r+.307f*x));
        timber=mix(timber,brick,S(.641f,.968f,frac(x*.0384f-.184f*r))*.316f);
        timber*=tint+scuff-.219f*S(.039f,0,y)-.135f*S(.005f,0,strip);
        if(r<-1.636f)timber=mix(cobalt,cyan,.461f+scuff);
        if(abs(r+.993f)<.032f)timber=black;
        if(abs(r-.09f)<.037f)timber=red;
        if(abs(r-1.45f)<.034f)timber=blue;
        if(abs(r+1.596f)<.036f||abs(r-2.392f)<.075f)timber=white;
        if(abs(x-17.58f)<.114f)timber=white;
        if(abs(x-17.58f)<.029f)timber=black;
        float sheen=pos(dot(-h.view+2*h.n*dot(h.n,h.view),sun));
        float shade=s.visibility(h.p,.031f);
        float seal=1.f;
        for(int i=0;i<2;i++){
            float y=r-lane(i);
            if(abs(y)>.231f)continue;
            float along=(x-arcs[i])*(1+lane(i)*cs(bank)/radius);
            float d=min(abs(along-.557f),abs(along+.487f));
            float dist=sq(d/.139f)+sq(y/.047f);
            seal-=.812f/(1+dist*dist);
        }
        return mix(timber*V(.389f,.403f,.631f),timber*1.083f+white*.24f*sq(sq(sheen)),shade)*seal;
    }
    V paint(Hit d,int x,int y){
        if(d.t<0)return clear(x,y);
        auto h=s.surface(d);int m=h.mat;
        V c=h.c;
        if(m==Track)return wood(h);
        if(m>=100){
            if(m==Sign)return frac(h.u*.377f+h.v*.336f)<.29f?light:c;
            if(m==Bulb)return white*1.397f;
            if(m==Board)return c*(.922f+.079f*h.v);
            if(m==Canopy)return mix(.538f*c,slate,S(.5f,1.f,h.v))+(h.u<h.v*.5f?zinc*.167f:V());
            if(m==Crowd)return mix(c,slate,.291f)*(.771f+.311f*pos(dot(sun,h.n)));
            if(m==Rail)return c*(.68f+.53f*pos(h.n.y));
            if(m==Standard)return mix(c,white,S(.414f,.489f,h.v)*S(.708f,.632f,h.v));
            return c;
        }
        Tri q=s.tri[d.t];
        V p=s.verts[q.a].p;
        V facet=unit(cross(s.verts[q.b].p-p,s.verts[q.c].p-p));
        if(dot(facet,h.n)<0)facet=-facet;
        V n=unit(.638f*facet+.362f*h.n);
        float vis=s.visibility(h.p,.018f);
        float key=dot(n,sun);
        float edge=1-pos(dot(h.view,n));
        V rr=n*(2*dot(n,h.view))-h.view;
        float shine=pos(dot(rr,sun));
        if(m==Jaw)return c*.964f;
        if(m==Goggles||m==Chrome||m==Rim||m==Bolt||m==Spoke){
            float b=rr.y+.214f*dot(rr,f.z);
            V metal=mix(ink,blue,S(.089f,.647f,b));
            if(b<-.373f)metal=mix(bronze,light,.467f+.476f*b);
            if(b>.573f)metal=white*(.733f+.548f*g(b,.673f,.109f));
            if(abs(b-.334f)<.096f)metal=cyan;
            if(abs(b+.226f)<.036f)metal=gold;
            if(m==Goggles)return metal*(.623f+.51f*edge)+white*(.53f*S(.827f,.946f,shine));
            return mix(metal,c,.311f)*(.688f+.487f*vis)+white*1.08f*sq(sq(shine));
        }
        float value=(.581f*key+.507f)*(.224f+.776f*vis);
        float band=.47f*value+.53f*(.1667f*floorf(value*6+.5f));
        V low=m==Flesh||m==Skin||m==Arm?mix(bronze,wine,.547f):mix(black,c*V(.266f,.296f,.563f),.597f);
        V lit=mix(low,c*1.032f,.144f+.923f*band);
        if(m==Tyre)return lit+cyan*(.15f*sq(edge)+.075f*sq(shine));
        if(m==Hair||m==Tape||m==Seat||m==Glove||m==Shoe||m==Chain||m==Bib)lit+=blue*sq(edge)*.416f;
        float lobe=S(.783f,.977f,shine)*vis;
        float val=(m==FrameTube||m==Cap||m==Panel)?.795f:.317f;
        lit+=white*(val*lobe+.383f*sq(edge)*S(.001f,.476f,key));
        lit+=cyan*(.266f*sq(edge)*pos(-key));
        return lit;
    }
    void dry(){
        bloom(s,.089f,198,7.5f);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;
            float a=(x+.5f)/s.w-.5f,b=(y+.5f)/s.h-.5f;
            float tooth=randpm(x,y,51)*6.11f+n2((a-b)*37.f,(a+.372f*b)*391.f)*5.1f;
            float vignette=1.021f-.39f*(sq(a)+sq(b));
            V c=s.color[i];
            s.color[i]=chroma(c,1.09f)*vignette+gray(tooth);
        }
    }
};
inline void run(Stage&s){
    Rider a(s.t,true),b(s.t,false);
    Car car(s.W,s.H,a,b);
    s.cam=car.cam;
    Peloton(s,a).draw();
    Peloton(s,b).draw();
    Bank bank(s,car.arc);
    bank.raceway();bank.rostrum();
    V centre=mix(a.crank,b.crank,.389f);
    s.shadows(1000,centre+car.sun*14.f,centre,3.39f);
    s.raster<true>();s.raster<false>();
    Enamel enamel(s,car,a);
    Stage outer(s.w,s.h,s.ss,s.t,'x'),inner(s.w,s.h,s.ss,s.t,'x');
    Vortex vortex(outer,inner,s.t);
    if(!s.control)vortex.make(car,a,b);
    s.color.assign(s.w*s.h,{});
    for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
        int u=y*s.W+x;
        Hit d=s.hits[u];
        V c=enamel.paint(d,x,y);
        if(!s.control){
            int m=d.t<0?0:s.tri[d.t].mat;
            float weight=1.f;
            if(m>=Skin&&m<=Cap)weight=.834f;
            if(m==Jaw||m==Skin||m==Hair||m==Goggles||m==Cap)weight=.392f;
            if(m==Flesh||m==Sock||m==Arm||m==Crank||m==Pedal||m==Shoe||m==Glove)weight=.448f;
            if(m==Tyre||m==Rim||m==FrameTube)weight=.576f;
            c=mix(c,vortex.glaze(d,u,c),weight);
        }
        s.color[(y/s.ss)*s.w+x/s.ss]+=c*(1.f/(s.ss*s.ss));
    }
    Division(s).paint(vortex);
    enamel.dry();
}
}
